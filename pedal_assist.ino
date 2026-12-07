///
/// Example project to control a X9C102 digital potentiometer.
///

#include <FastX9CXXX.h>
#include <movingAvg.h>

#define X9_CS_PIN 3
#define X9_UD_PIN 4
#define X9_INC_PIN 5
unsigned long TimerCount; 
unsigned long previousTimerCount;
float timeBetweenPulses;

int sensorPin = 8;
int magnetNumber = 5;
int pinState = LOW;
int oldpinState = LOW;
float pedalRPMs = 0;
int sawPulse = 1;

int throttle_position;

int digitalPotVal = 0;

FastX9C102 Potentiometer;

//rolling average of 10 to stabilize throttle
movingAvg throttle(10);   

void setup() {

 
  Serial.begin(9600);
  Serial.println();
  Serial.print(F("X9C102 Digital Potentiometer setup..."));
  Potentiometer.Setup(X9_CS_PIN, X9_UD_PIN, X9_INC_PIN);
  //Serial.print("Initializing");
  // Reset potentiometer to known position (Step == 0).
  Potentiometer.Reset();
  pinMode(sensorPin, INPUT);
  //set throttle to lowest position to start (throttle position and potentiometer postion are =/=)
  Potentiometer.JumpToStep(5);
 
 //initialize rolling average function
  throttle.begin();
 
  // Gives TimerCount a millisecond value to start with. millis() is the current
  // time in milliseconds since the Arduino booted up
  TimerCount = millis();
  
  // Gives previousTimerCount a millisecond value to start with 
  previousTimerCount = millis(); 
//Serial.println(F(" complete."));
}



void loop() {
 //serial monitor stuff for troubleshooting 
 // Serial.print("time between pulses = "); Serial.println(timeBetweenPulses);
  Serial.print("pedal rpms = "); Serial.println(pedalRPMs);
 //Serial.print("throttle position = "); Serial.println(throttle_position);

  pinState = digitalRead(sensorPin); 

  // Checks to see if the sensor is reading high and if that's
  // different than the last time it checked. if both are true, it
  //means a pulse from the sensor is being received
  if (pinState == HIGH && pinState != oldpinState){ 

    // Records the time in milliseconds so we know when the pulse was
    // received
    TimerCount = millis();

    // Subtracts the time the last pulse was received from the time the newest
    // pulse was receieved to determine the milliseconds between each pulse.
    // Fewer milliseconds between pulses mean the wheel is turning faster. 1000
    // divided by the milliseconds between pulses to get the number of pulses
    // per second. That number is divided by magnetNumber to get the number of
    //r evolutions per second, which is multiplied by 60 to get RPMS


    timeBetweenPulses = (TimerCount - previousTimerCount); 





    //convert time between pulses into RPMs
    pedalRPMs= (60/((timeBetweenPulses*magnetNumber)/1000));

  

   //set throttle position according to how fast pedals are going
   throttle_position = map(pedalRPMs, 30, 90, 5, 27); 
    
   //ebike throttles output 0.8-3.8V in normal operation. this constrain tries to keep the digital pot in that range
   throttle_position = constrain(throttle_position, 5, 25);
   int avg_throttle_position = throttle.reading(throttle_position);     // calculate the moving average
   Potentiometer.JumpToStep(avg_throttle_position);

    // Sets a flag that we can use to tell if the speed has dropped
    // to zero
    sawPulse = 1; 

    // Sets previousTimerCount to whatever value was recorded for
    // TimerCount before math was calculated
    previousTimerCount = TimerCount; 

  }
  //set throttle to lowest position if pedaling drops below minimum speed
  else if (timeBetweenPulses>350){
  Potentiometer.JumpToStep(4);
  Serial.println("Pedaling has stopped.");

}



  // Sets oldpinState to the last measured state from the sensor so it can be
  // used to see if that state has changed next time the loop runs
  oldpinState = pinState;
     //print shit for diagnostics

  //Serial.print("RPMs = ");Serial.print(pedalRPMs);
  //Serial.print(" Throttle position = ");Serial.println(throttle_position); 

}
