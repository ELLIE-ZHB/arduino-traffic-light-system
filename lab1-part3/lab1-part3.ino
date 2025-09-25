// Traffic Light Set 1 (W-E Street)
#define RED1 2
#define YELLOW1 3
#define GREEN1 4

// Traffic Light Set 2 (N-S Street)  
#define RED2 8
#define YELLOW2 7
#define GREEN2 6

#define BUTTON 5

// normal cycle variables
int currentState = 1; // 1=Light1 Red & Light2 Green
// 2=Light1 Red & Light2 Yellow
// 3=Light1 Green & Light2 Red
// 4=Light1 Yellow & Light2 Red
unsigned long stateStartTime = 0;
unsigned long stateDurations[] = {0, 4000, 1000, 4000, 1000}; // Index 0 won't be used cause cases starts from 1, so we have 1-4

// the button control variables
bool buttonRequested = false; // to check if the button has already been pushed
bool processingButtonRequest = false; // if we're already processing it
int buttonState = LOW;
int lastButtonState = LOW;
unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 50; // to cancelout the noise in the physical button structure

void setup() {

  // Traffic Light 1
  pinMode(RED1, OUTPUT);
  pinMode(YELLOW1, OUTPUT);
  pinMode(GREEN1, OUTPUT);
  
  // Traffic Light 2
  pinMode(RED2, OUTPUT);
  pinMode(YELLOW2, OUTPUT);
  pinMode(GREEN2, OUTPUT);
  
  // Button setup
  pinMode(BUTTON, INPUT);
  
  // set all LEDs to off 
  digitalWrite(RED1, LOW);
  digitalWrite(YELLOW1, LOW);
  digitalWrite(GREEN1, LOW);
  digitalWrite(RED2, LOW);
  digitalWrite(YELLOW2, LOW);
  digitalWrite(GREEN2, LOW);
  
  // Start with state 1: Light1=Red & Light2=Green
  currentState = 1;
  stateStartTime = millis();
  updateLights(); // make sure the system immediately updates not after 4s
}

void loop() {
  // Check the button
  checkButton();
  
  // check the button request
  if (buttonRequested && !processingButtonRequest) {
    handleButtonPress();
  }
  
  // Normal traffic light operation
  if (!processingButtonRequest) {
    normalTrafficOperation();
  }
}

void checkButton() {
  int reading = digitalRead(BUTTON);
  
  // Debounce the button and check if it's not in the same state as before
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }
  
  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != buttonState) {
      buttonState = reading;
      
      // Button pressed (HIGH) and we're not already processing a request
      if (buttonState == HIGH && !processingButtonRequest) {
        buttonRequested = true;
      }
    }
  }
  
  lastButtonState = reading;
}

void handleButtonPress() {
  // Only act on button request if Traffic Light 1 (W-E street) is currently GREEN
  if (currentState == 3) { // if in State 3: Light1=Green, Light2=Red
    processingButtonRequest = true;
    buttonRequested = false;
    
    // Immediately change Light1 from Green to Yellow
    currentState = 4; // Light1=Yellow, Light2=Red
    stateStartTime = millis();
    updateLights();
  } else {
    // If Light1 is not green then ignore the button request and go as normal
    buttonRequested = false;
  }
}

void normalTrafficOperation() {
  unsigned long currentTime = millis();
  
  // Check if it's time to move to the next state
  if (currentTime - stateStartTime >= stateDurations[currentState]) { // makes sure the given times in the assignment are respected
    // Move to next state
    currentState++;
    if (currentState > 4) {
      currentState = 1; // Reset to beginning of cycle 
      processingButtonRequest = false; // Reset the button processing flag
    }
    
    stateStartTime = currentTime;
    updateLights();
  }
}

void updateLights() {
  // Turn off all lights first to make sure the write case is showing and we don't have any conflict between lights
  digitalWrite(RED1, LOW);
  digitalWrite(YELLOW1, LOW);
  digitalWrite(GREEN1, LOW);
  digitalWrite(RED2, LOW);
  digitalWrite(YELLOW2, LOW);
  digitalWrite(GREEN2, LOW);
  
  // Turn on the appropriate lights based on current state
  switch (currentState) {
    case 1: // Light1=Red & Light2=Green
      digitalWrite(RED1, HIGH);
      digitalWrite(GREEN2, HIGH);
      break;
      
    case 2: // Light1=Red & Light2=Yellow
      digitalWrite(RED1, HIGH);
      digitalWrite(YELLOW2, HIGH);
      break;
      
    case 3: // Light1=Green & Light2=Red
      digitalWrite(GREEN1, HIGH);
      digitalWrite(RED2, HIGH);
      break;
      
    case 4: // Light1=Yellow & Light2=Red
      digitalWrite(YELLOW1, HIGH);
      digitalWrite(RED2, HIGH);
      break;
  }
}