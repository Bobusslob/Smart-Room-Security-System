
#include <ESP8266WiFi.h>

const char* ssid = "BPstudent";
const char* pass = "studentuse";
const char* host = "10.30.1.11";
const int port = 5000;
bool lastpir = false;
bool lastreed = false;
bool reed = false;
bool here = false;
WiFiClient client;

const int REED_SWITCH_PIN = 14;
const unsigned long DEBOUNCE_MS = 1000;
const unsigned long PIR_MS = 1000;
bool lastState = HIGH;
bool currentState = HIGH;
unsigned long lastDebounceTime = 0;
// Define the pin number for the PIR sensor
const int pirPin = 16;
// Declare and initialize the state variable
int state = 0;


void setup() {
  pinMode(pirPin, INPUT);  // Set the PIR pin as an input
  pinMode(REED_SWITCH_PIN, INPUT_PULLUP);
  Serial.begin(9600);  // Start serial communication with a baud rate of 9600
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
  
  
  int lastnum = 0;
  int lastpirnum = 0;
  if (reading != lastState) {
    lastDebounceTime = millis();
  }

  
  lastState = reading;

  state = digitalRead(pirPin);  
  if ((millis() - lastDebounceTime) > DEBOUNCE_MS) {
    lastpirnum+=1;
    lastnum+=1;
    if (reading != currentState) {
      currentState = reading;

      if (currentState == LOW) {
        Serial.println("reed on");
        reed = true;
      } else {
        Serial.println("reed off");
        reed = false;
      }
      
    }
    if (state == HIGH) {         
      Serial.println("pir on");
      here = true;      

    } else {
      Serial.println("pir off");
      here = false;
    }
    if (lastreed!=reed || lastpir!=here){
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
    if (lastpir == false && here == true && lastpirnum==1) {
          lastpirnum=0;
          lastpir=true;
        }
    if (lastpir == true && here == false && lastpirnum==1) {
      lastpirnum=0;
      lastpir=false;
    }
    if (lastreed == true && reed == false && lastnum==1) {
        lastnum=0;
        lastreed=false;
      }
      if (lastreed == false && reed == true && lastnum==1) {

        lastnum=0;
        lastreed=true;
      }
  
  
  }
  lastDebounceTime=millis();
  }
}
  
  // Build the body first so we can measure it for Content-Length
  
  
 
