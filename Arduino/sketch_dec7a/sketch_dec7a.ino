

const int REED_SWITCH_PIN = 14;
const unsigned long DEBOUNCE_MS = 50;
const int sensor = 16;
int val = 0;  
int state = LOW;  

bool lastState = HIGH;
bool currentState = HIGH;
unsigned long lastDebounceTime = 0;


void setup() {
 Serial.begin(9600);
 pinMode(REED_SWITCH_PIN, INPUT_PULLUP);
 pinMode(sensor, INPUT);
 Serial.println("Reed Switch Monitoring Active");
}


void loop() {
  int reading = digitalRead(REED_SWITCH_PIN);
  val = digitalRead(sensor);  
  if (val == HIGH) {   
    delay(500); 
    if (state == LOW) { 
      Serial.println(" Motion detected");  
      state = HIGH;  
    } 
    }  
  else { 
    delay(500);  
    if (state == HIGH){ 
      Serial.println("The action/ motion has stopped"); 
      state = LOW;  
    } 
  } 
   

  if (reading != lastState) {
   lastDebounceTime = millis();
 }
  if ((millis() - lastDebounceTime) > DEBOUNCE_MS) {
   if (reading != currentState) {
     currentState = reading;
    
     if (currentState == LOW) {
       Serial.println("REED: CLOSED - Magnetic field detected");
     } else {
       Serial.println("REED: OPEN - No magnetic field");
     }
   }
 }
  lastState = reading;
}