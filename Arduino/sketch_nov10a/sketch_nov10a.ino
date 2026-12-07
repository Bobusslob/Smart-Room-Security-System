
#include <ESP8266WiFi.h>

const char* ssid = "BPstudent";
const char* pass = "studentuse";
const char* host = "from flask import Flask, request

app = Flask(__name__)

@app.route("/hello", methods=["POST"])
def hello():
   data = request.get_json(silent=True) or {}
   fname = data.get("firstname", "(not provided)")
   lname = data.get("lastname", "(not provided)")
   print(f"POST received {fname} {lname}")
   return {"Full Name": f"{fname} {lname}"}, 200

if __name__ == "__main__":
   app.run(host="0.0.0.0", port=3000, debug=True);
const int port = 5000;

WiFiClient client;

const int REED_SWITCH_PIN = 14;
const unsigned long DEBOUNCE_MS = 50;

bool lastState = HIGH;
bool currentState = HIGH;
unsigned long lastDebounceTime = 0;
// Define the pin number for the PIR sensor
const int pirPin =16;
// Declare and initialize the state variable
int state = 0;


void setup() {
  pinMode(pirPin, INPUT);  // Set the PIR pin as an input
  pinMode(REED_SWITCH_PIN, INPUT_PULLUP);
  Serial.begin(9600);      // Start serial communication with a baud rate of 9600
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    Serial.println(WL_CONNECTED);
    Serial.println(WiFi.status());
    Serial.println("Connecting to WiFi...");
    delay(3000);
  }
  Serial.print("Connected, IP: ");
  Serial.println(WiFi.localIP());

  while (WiFi.localIP() == IPAddress(0, 0, 0, 0)) {
    delay(100);
  }

  // Build the body first so we can measure it for Content-Length
  String body = "{\"pir\":\"True\",\"magnet\":\"True\"}";

  if (client.connect(host, port)) {
    client.println("POST /hello HTTP/1.1");
    client.print("Host: ");
    client.println(host);
    client.println("Content-Type: application/json");
    client.print("Content-Length: ");
    client.println(body.length());
    client.println("Connection: close");
    client.println();     
    client.print(body);     
  }

 
}


void loop() {
  int reading = digitalRead(REED_SWITCH_PIN);
  bool here=false;
  bool reed=false;
  if (reading != lastState) {
   lastDebounceTime = millis();
 }
  if ((millis() - lastDebounceTime) > DEBOUNCE_MS) {
   if (reading != currentState) {
     currentState = reading;
    
     if (currentState == LOW) {
       reed=true;
     } else {
       reed=false;
     }
   }
 }
 lastState = reading;
 state = digitalRead(pirPin);         // Read the state of the PIR sensor
 if (state == HIGH) {                 // If the PIR sensor detects movement (state = HIGH)
   here=true;  // Print "Somebody here!" to the serial monitor
 } else {
   here=false;
   
 }
 while (client.available()) {
    Serial.write(client.read());
  }
}


