

const int REED_SWITCH_PIN = 14;
const unsigned long DEBOUNCE_MS = 50;




bool lastState = HIGH;
bool currentState = HIGH;
unsigned long lastDebounceTime = 0;


void setup() {
 Serial.begin(9600);
 pinMode(REED_SWITCH_PIN, INPUT_PULLUP);
 Serial.println("Reed Switch Monitoring Active");
}


void loop() {
 int reading = digitalRead(REED_SWITCH_PIN);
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
