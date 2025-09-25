#define REDLED 2
#define YELLOWLED 3
#define GREENLED 4
#define BUTTONPIN 5

// Variables will change:
int order = 0; // 0 = green-red & 1 = red-green
int buttonState;            // the current reading from the input pin
int lastButtonState = LOW;  // the previous reading from the input pin

// the following variables are unsigned longs because the time, measured in
// milliseconds, will quickly become a bigger number than can be stored in an int.
unsigned long lastDebounceTime = 0;  // the last time the output pin was toggled
unsigned long debounceDelay = 50;    // the debounce time; increase if the output flickers

// Non-blocking LED timing variables
unsigned long previousMillis = 0;
int ledStep = 0;  // 0=green, 1=yellow, 2=red, 3=wait
unsigned long stepDurations[] = {500, 1000, 2000, 500}; // durations for each step

void setup() {
  pinMode(REDLED, OUTPUT);
  pinMode(YELLOWLED, OUTPUT);
  pinMode(GREENLED, OUTPUT);
  pinMode(BUTTONPIN, INPUT);
  
  // Turn off all LEDs initially
  digitalWrite(REDLED, LOW);
  digitalWrite(YELLOWLED, LOW);
  digitalWrite(GREENLED, LOW);
}

void loop() {
  // Check button state every loop iteration
  checkButton();
  
  // Handle LED sequence with non-blocking timing
  updateLEDs();
}

void checkButton() {
  // read the state of the switch into a local variable:
  int reading = digitalRead(BUTTONPIN);

  // If the switch changed, due to noise or pressing:
  if (reading != lastButtonState) {
    // reset the debouncing timer
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    // whatever the reading is at, it's been there for longer than the debounce
    // delay, so take it as the actual current state:

    // if the button state has changed:
    if (reading != buttonState) {
      buttonState = reading;

      // only toggle the direction if the new button state is HIGH
      if (buttonState == HIGH) {
        order = 1 - order; // switches direction
      }
    }
  }

  // save the reading. Next time through the loop, it'll be the lastButtonState:
  lastButtonState = reading;
}

void updateLEDs() {
  unsigned long currentMillis = millis();
  
  // Check if it's time to move to the next step
  if (currentMillis - previousMillis >= stepDurations[ledStep]) {
    previousMillis = currentMillis;
    
    // Turn off all LEDs first
    digitalWrite(REDLED, LOW);
    digitalWrite(YELLOWLED, LOW);
    digitalWrite(GREENLED, LOW);
    
    // Turn on the appropriate LED based on order and step
    if (order == 0) {
      // Normal order: Green -> Yellow -> Red -> Wait
      switch (ledStep) {
        case 0: // Green
          digitalWrite(GREENLED, HIGH);
          break;
        case 1: // Yellow
          digitalWrite(YELLOWLED, HIGH);
          break;
        case 2: // Red
          digitalWrite(REDLED, HIGH);
          break;
        case 3: // Wait (all off)
          // All LEDs already turned off above
          break;
      }
    } else {
      // Reverse order: Red -> Yellow -> Green -> Wait
      switch (ledStep) {
        case 0: // Red (first in reverse order)
          digitalWrite(REDLED, HIGH);
          break;
        case 1: // Yellow
          digitalWrite(YELLOWLED, HIGH);
          break;
        case 2: // Green (last in reverse order)
          digitalWrite(GREENLED, HIGH);
          break;
        case 3: // Wait (all off)
          // All LEDs already turned off above
          break;
      }
    }
    
    // Move to next step
    ledStep++;
    if (ledStep > 3) {
      ledStep = 0; // Reset to beginning of sequence
    }
  }
}