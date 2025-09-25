// Traffic Light Set 1
#define RED1 2
#define YELLOW1 3
#define GREEN1 4

// Traffic Light Set 2
#define RED2 8
#define YELLOW2 7
#define GREEN2 6


   

void setup() {
  // Traffic Light 1
  pinMode(RED1, OUTPUT);
  pinMode(YELLOW1, OUTPUT);
  pinMode(GREEN1, OUTPUT);
  
  // Traffic Light 2
  pinMode(RED2, OUTPUT);
  pinMode(YELLOW2, OUTPUT);
  pinMode(GREEN2, OUTPUT);
  
  
  // Initialize all LEDs to OFF
  digitalWrite(RED1, LOW);
  digitalWrite(YELLOW1, LOW);
  digitalWrite(GREEN1, LOW);
  digitalWrite(RED2, LOW);
  digitalWrite(YELLOW2, LOW);
  digitalWrite(GREEN2, LOW);
}

void loop() {

    
    // State 1: Light1=Red, Light2=Green
    digitalWrite(RED1, HIGH);    // Traffic 1: Red ON
    digitalWrite(YELLOW1, LOW);
    digitalWrite(GREEN1, LOW);
    
    digitalWrite(RED2, LOW);     // Traffic 2: Green ON
    digitalWrite(YELLOW2, LOW);
    digitalWrite(GREEN2, HIGH);
    
    delay(4000); // Green time (4 seconds)
    
    // State 2: Light1=Red, Light2=Amber
    digitalWrite(RED1, HIGH);    // Traffic 1: Still Red
    digitalWrite(YELLOW1, LOW);
    digitalWrite(GREEN1, LOW);
    
    digitalWrite(RED2, LOW);     // Traffic 2: Amber ON
    digitalWrite(YELLOW2, HIGH);
    digitalWrite(GREEN2, LOW);
    
    delay(1000); // Amber time (1 second)
    
    // State 3: Light1=Green, Light2=Red
    digitalWrite(RED1, LOW);     // Traffic 1: Green ON
    digitalWrite(YELLOW1, LOW);
    digitalWrite(GREEN1, HIGH);
    
    digitalWrite(RED2, HIGH);    // Traffic 2: Red ON
    digitalWrite(YELLOW2, LOW);
    digitalWrite(GREEN2, LOW);
    
    delay(4000); // Green time (4 seconds)
    
    // State 4: Light1=Amber, Light2=Red
    digitalWrite(RED1, LOW);     // Traffic 1: Amber ON
    digitalWrite(YELLOW1, HIGH);
    digitalWrite(GREEN1, LOW);
    
    digitalWrite(RED2, HIGH);    // Traffic 2: Still Red
    digitalWrite(YELLOW2, LOW);
    digitalWrite(GREEN2, LOW);
    
    delay(1000); // Amber time (1 second)
    
  
}


