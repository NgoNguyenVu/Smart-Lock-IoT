#include <Wire.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>
#include <Adafruit_Fingerprint.h>
#include <SoftwareSerial.h>
#include <LiquidCrystal_I2C.h>

#define SS_PIN 9
#define RST_PIN 8
#define SERVO_PIN 10

// RFID
MFRC522 rfid(SS_PIN, RST_PIN);

// Servo
Servo doorLock;

#define BUZZER_PIN 6

// LCD I2C
LiquidCrystal_I2C lcd(0x27, 16, 2); 


// Fingerprint
SoftwareSerial fingerSerial(2, 3); // RX, TX
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&fingerSerial);

// ESP8266 
#define espSerial Serial  

String receivedPassword = "";
String correctPasswords[] = {"123456", "111111", "555555"};
const int numCorrectPasswords = sizeof(correctPasswords) / sizeof(correctPasswords[0]);
const int passwordLength = 6;

bool rfidGranted = false;
bool fingerprintGranted = false;
bool passwordGranted = false;

bool doorIsOpen = false;


int wrongPasswordCount = 0;
int wrongFingerprintCount = 0;
const int maxWrongAttempts = 5;

void setup() {
  Serial.begin(9600);            
  fingerSerial.begin(57600);   

  while (espSerial.available()) espSerial.read();
  delay(2000);

  SPI.begin();
  rfid.PCD_Init();

  if (finger.verifyPassword()) {
    Serial.println("Fingerprint module found!");
  } else {
    Serial.println("Fingerprint module not found!");
    while (1);
  }


  doorLock.attach(SERVO_PIN);
  doorLock.write(180); 

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Halo Halo");
  delay(2000);
  lcd.clear();

  Serial.println("System ready!");
  delay(1000);
}

void buzzShort() {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(300);  
  digitalWrite(BUZZER_PIN, LOW);
  delay(100);  
}

void buzzAlarm() {
  Serial.println("Alarm! Too many wrong attempts.");
  digitalWrite(BUZZER_PIN, HIGH);
  delay(3000);  
  digitalWrite(BUZZER_PIN, LOW);
  wrongPasswordCount = 0;
  wrongFingerprintCount = 0;
}



void openDoor() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Opening door...");
  delay(2000);

  doorLock.write(0); 
  doorIsOpen = true;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Welcome!!");
  delay(3000);

  doorLock.write(90); 
  doorIsOpen = false;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Halo Halo");

  Serial.println("Door closed.");

  rfidGranted = false;
  fingerprintGranted = false;
  passwordGranted = false;
  wrongPasswordCount = 0;
  wrongFingerprintCount = 0;
}


void handleRFID() {
  if (rfid.PICC_IsNewCardPresent()) {
    if (rfid.PICC_ReadCardSerial()) {
      Serial.println("RFID card detected!");
      rfidGranted = true;
      rfid.PICC_HaltA();
    }
  }
}

void handleFingerprint() {
  int fingerID = finger.getImage();
  if (fingerID == FINGERPRINT_OK) {
    Serial.println("Fingerprint image taken");
    fingerID = finger.image2Tz();
    if (fingerID == FINGERPRINT_OK) {
      Serial.println("Fingerprint image converted");
      fingerID = finger.fingerFastSearch();
      if (fingerID == FINGERPRINT_OK) {
        Serial.println("Fingerprint matched!");
        fingerprintGranted = true;
        wrongFingerprintCount = 0; 
      } else {
        Serial.println("Fingerprint NOT recognized");
        wrongFingerprintCount++;
        buzzShort();
        if (wrongFingerprintCount >= maxWrongAttempts) {
          buzzAlarm();
        }
      }
    } else {
      Serial.println("Fingerprint image conversion failed");
    }
  }
}

void handleSerial() {
  while (espSerial.available()) {
    char c = espSerial.read();

    if (!isAlphaNumeric(c) && c != '\n' && c != '*') {
      continue;
    }

    if (c == '\n') {
      receivedPassword.trim();
      Serial.println("[Password received]: " + receivedPassword);

      bool isCorrect = false;

      for (int i = 0; i < numCorrectPasswords; i++) {
        if (receivedPassword == correctPasswords[i]) {
          isCorrect = true;
          break;
        }
      }

      if (isCorrect) {
        Serial.println("Password correct!");
        passwordGranted = true;
        wrongPasswordCount = 0;
      } else {
        Serial.println("Password incorrect!");
        wrongPasswordCount++;
        buzzShort();
        if (wrongPasswordCount >= maxWrongAttempts) {
          buzzAlarm();
        }
      }

      lcd.clear();
      receivedPassword = "";
    } 
    else if (c == '*') {
      lcd.clear();
      receivedPassword = "";
    } 
    else {
      if (receivedPassword.length() < passwordLength) {
        receivedPassword += c;
        lcd.setCursor(receivedPassword.length() - 1, 1); // Dòng 2
        lcd.print(c);
      }
    }
  }
}

void loop() {
  handleRFID();
  handleFingerprint();
  handleSerial();

  if (rfidGranted || fingerprintGranted || passwordGranted) {
    openDoor();
  }

  if (!doorIsOpen) {
  static unsigned long lastUpdate = 0;
  if (millis() - lastUpdate > 10000) { 
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Halo Halo");
    lastUpdate = millis();
  }
}

}
