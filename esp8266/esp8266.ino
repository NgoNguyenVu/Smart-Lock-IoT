#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <Keypad.h>
#include <SoftwareSerial.h>
#include <ESP8266WebServer.h>

ESP8266WebServer server(80);

const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_PASS_WIFI";

// Keypad config
const byte ROWS = 4; 
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {5,4,0,2};    // D1, D2, D3, D4
byte colPins[COLS] = {14,12,13,15}; // D5, D6, D7, D8

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);


String inputPassword = "";
const int passwordLength = 6;
String passwords[3] = {"123456", "", ""}; 
void handleRoot() {
  String html = R"rawliteral(
    <html>
      <head><title>Password Manager</title></head>
      <body>
        <h2>Update Passwords</h2>
        <form action="/update" method="POST">
          Password 1: <input type="text" name="password1"><br>
          Password 2: <input type="text" name="password2"><br>
          <input type="submit" value="Update">
        </form>
      </body>
    </html>
  )rawliteral";

  server.send(200, "text/html", html);
}

void handleUpdate() {
  if (server.hasArg("password1")) {
    passwords[1] = server.arg("password1");
  }
  if (server.hasArg("password2")) {
    passwords[2] = server.arg("password2");
  }

  String response = "Passwords updated: ";
  response += passwords[0] + ", " + passwords[1] + ", " + passwords[2];
  server.send(200, "text/plain", response);

  for (int i = 0; i < 3; i++) {
    Serial.print("PASS:");
    Serial.println(passwords[i]);
  }
}

void setup(){
  Serial.begin(9600);
  
   WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("WiFi connected!");

  server.on("/", handleRoot);
  server.on("/update", HTTP_POST, handleUpdate);

  server.begin();
  Serial.println("HTTP server started");
  Serial.println("ESP8266 Keypad Ready...");

}

void loop(){
    server.handleClient();
  char key = keypad.getKey();
  if (key) {
    if (key == '#') {
      if (inputPassword.length() == passwordLength) {
        Serial.println();         inputPassword = "";
      }
    } else if (key == '*') {
      inputPassword = "";
      Serial.println("*");  
      Serial.println("Password cleared");
    } else {
      if (inputPassword.length() < passwordLength) {
        inputPassword += key;
        Serial.print(key); 
      }
    }
  }

}


