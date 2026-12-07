
#include <ESP8266WiFi.h>

const char* ssid = "BPstudent";
const char* pass = "studentuse";
const char* host = "10.30.1.11";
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

  // Build the body first so we can measure it for Content-Length
  String body = String("{\"pir\":\"") + here + "\",\"magnet\":\"" + reed + "\"}";


  if (client.connect(host, port)) {
    client.println("POST /sensors HTTP/1.1");
    client.print("Host: ");
    client.println(host);
    client.println("Content-Type: application/json");
    client.print("Content-Length: ");
    client.println(body.length());
    client.println("Connection: close");
    client.println();     
    client.print(body);     
  }
 while (client.available()) {
    Serial.write(client.read());
  }

}


