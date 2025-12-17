#include <Servo.h>
Servo servo_1; // servo controller (multiple can exist)

int servo_pin = 9; // PWM pin for servo control
int servo_silent_pos = 90;    // servo starting position
int servo_trigger_pos = 40;
int resistor_trigger = 800;
int resistor_pin = 21;
bool triggered = false;
bool fail_trigger = true;

void setup() {
  servo_1.attach(servo_pin); // start servo control  servo_1.write(servo_silent_pos);
  pinMode(LED_BUILTIN_TX , OUTPUT);
  pinMode(LED_BUILTIN_RX, OUTPUT);
  pinMode(LED_BUILTIN, OUTPUT);

  digitalWrite(LED_BUILTIN_TX, HIGH);
  digitalWrite(LED_BUILTIN, LOW); 
  
  for (int i = 0; i < 60; i++) {
    digitalWrite(LED_BUILTIN_TX, LOW);  // turn the LED off 
    delay(250);                      // wait for a 250 miliseconds
    digitalWrite(LED_BUILTIN_TX, HIGH);   // turn the LED on
    delay(250);
  }

  // Serial.begin(9600);
}

void loop() {
  digitalWrite(LED_BUILTIN_RX, HIGH);
  int value = analogRead(resistor_pin);
  // Serial.println(value); 

  if (value > resistor_trigger && fail_trigger) {
    value = 0;
  } else if (value < resistor_trigger && fail_trigger){
    fail_trigger = false;
  }

  if ( !triggered && value > resistor_trigger) {   
    servo_1.write(servo_trigger_pos);
    delay(2000);
    servo_1.write(servo_silent_pos);
    triggered = true;
  }

  if (triggered && value < resistor_trigger) {
    triggered = false;
  }

  delay(500);
}