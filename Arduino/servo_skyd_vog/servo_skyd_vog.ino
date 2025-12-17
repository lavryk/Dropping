#include <Servo.h>
Servo servo_1; // servo controller (multiple can exist)

int servo_pin = 9; // PWM pin for servo control
int servo_silent_pos = 80;    // servo starting position
int servo_trigger_pos1 = 30;
int servo_trigger_pos2 = 130;
int next_trigger_pos = servo_trigger_pos1;
int resistor_trigger = 800;
int resistor_pin = 17;
bool triggered = false;
bool fail_trigger = true;

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  servo_1.attach(servo_pin); // start servo control
  servo_1.write(servo_silent_pos);
  for (int i = 0; i < 60; i++) {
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
    servo_1.write(next_trigger_pos);
    delay(1500);
    servo_1.write(servo_silent_pos);
    triggered = true;

    if (next_trigger_pos == servo_trigger_pos1) {
      next_trigger_pos = servo_trigger_pos2;
    } else {
      next_trigger_pos = servo_trigger_pos1;
    }
  }

  if (triggered && value < resistor_trigger) {
    triggered = false;
  }

  delay(500);
}