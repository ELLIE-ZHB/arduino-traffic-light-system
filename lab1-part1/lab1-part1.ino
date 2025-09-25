#define REDLED 2
#define YELLOWLED 3
#define GREENLED 4
#define BUTTONPIN 5


void setup() {
  pinMode(REDLED, OUTPUT);
  pinMode(YELLOWLED, OUTPUT);
  pinMode(GREENLED, OUTPUT);
  pinMode(BUTTONPIN, INPUT);
}

void loop() {

  if (digitalRead(BUTTONPIN) == HIGH) {

    // Green on 1/2 sec
  digitalWrite(GREENLED, HIGH);
  delay(500);
  digitalWrite(GREENLED, LOW);

  // Yellow on 1 sec
  digitalWrite(YELLOWLED, HIGH);
  delay(1000);
  digitalWrite(YELLOWLED, LOW);

  // Red on 2 sec
  digitalWrite(REDLED, HIGH);
  delay(2000);
  digitalWrite(REDLED, LOW);

  //1/2 sec wait
  delay(500);
  }

  else{

    // Red on 2 sec
  digitalWrite(REDLED, HIGH);
  delay(2000);
  digitalWrite(REDLED, LOW);

  // Yellow on 1 sec
  digitalWrite(YELLOWLED, HIGH);
  delay(1000);
  digitalWrite(YELLOWLED, LOW);

    // Green on 1/2 sec
  digitalWrite(GREENLED, HIGH);
  delay(500);
  digitalWrite(GREENLED, LOW);


  //1/2 sec wait
  delay(500);
  
  };
}
