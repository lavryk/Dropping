#include <Servo.h>
Servo servo; // servo controller (multiple can exist)

int servo1_pin = 9; // PWM pin for servo control
int servo2_pin = 10; // PWM pin for servo control
int current_servo_pin = servo1_pin;
int servo_silent_pos = 0;    // servo starting position
int servo_trigger_pos = 180;
int resistor_trigger = 800;
int resistor_pin = 14;
bool triggered = false;
bool fail_trigger = true;

void setupServo(int pin) {
  
  if(servo.attached()) {
    servo.detach();
  }

  servo.attach(pin); // start servo control
  servo.write(servo_silent_pos);
  delay(100);
}

void switchServo() {

  if(current_servo_pin == servo1_pin) {
    current_servo_pin = servo2_pin; 
  } else {
    current_servo_pin = servo1_pin;
  }
  setupServo(current_servo_pin);
}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  setupServo(servo2_pin);
  setupServo(servo1_pin);
  
  for (int i = 0; i < 30; i++) {
    digitalWrite(LED_BUILTIN, HIGH);  // turn the LED on (HIGH is the voltage level)
    delay(250);                      // wait for a second
    digitalWrite(LED_BUILTIN, LOW);   // turn the LED off by making the voltage LOW
    delay(250);
  }

 // Serial.begin(9600);
}

void loop() {
  int value = analogRead(resistor_pin);
   //Serial.println(value); 

  if (value > resistor_trigger && fail_trigger) {
    value = 0;
  } else if (value < resistor_trigger && fail_trigger){
    fail_trigger = false;
  }

  if ( !triggered && value > resistor_trigger) {   
    servo.write(servo_trigger_pos);
    delay(1500);
    servo.write(servo_silent_pos);

    triggered = true;
    delay(100);

    switchServo();
  }

  if (triggered && value < resistor_trigger) {
    triggered = false;
  }

  delay(500);
}