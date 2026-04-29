///
/// Example project to control a X9C102 digital potentiometer.
///

#include <FastX9CXXX.h>

#define X9_CS_PIN 3
#define X9_UD_PIN 4
#define X9_INC_PIN 5
unsigned long TimerCount; 
unsigned long previousTimerCount;
unsigned long speedCheckTime;

int sensorPin = 8;
int magnetNumber = 12;
int pinState = LOW;
int oldpinState = LOW;
int pedalRPMs = 0;
int sawPulse = 1;

int throttle_position;

int digitalPotVal = 0;

FastX9C102 Potentiometer;

void setup() {

 

  Serial.begin(9600);
  Potentiometer.Setup(X9_CS_PIN, X9_UD_PIN, X9_INC_PIN);
  Serial.print("Initializing");
  // Reset potentiometer to known position (Step == 0).
  Potentiometer.Reset();

  pinMode(sensorPin, INPUT);

  // Gives TimerCount a millisecond value to start with. millis() is the current
  // time in milliseconds since the Arduino booted up
  TimerCount = millis();
  
  // Gives previousTimerCount a millisecond value to start with 
  previousTimerCount = millis(); 

}

void loop() {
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


    pedalRPMs = (((1000/(TimerCount - previousTimerCount))/magnetNumber)*60); 

    //limit RPM values to human-useful range
    pedalRPMs= constrain(pedalRPMs, 20, 80);

    //set throttle position according to how fast pedals are going
    throttle_position = map(pedalRPMs, 20,80, 0, 30); 
    Potentiometer.JumpToStep(throttle_position);




    // Sets a flag that we can use to tell if the speed has dropped
    // to zero
    sawPulse = 1; 

    // Sets previousTimerCount to whatever value was recorded for
    // TimerCount before math was calculated
    previousTimerCount = TimerCount; 

  }

  // Checks to see if speedCheckTime is less than current time in
  // milliseconds. this is so the LCD only updates once a second
  if (speedCheckTime <= millis()){ 

   
    if (sawPulse == 1){ 


      // Resets sawPulse to zero in preparation for the else statement
      // below
      sawPulse = 0; 
    }


    // Checks the time, adds 1 millisecond to it, and
    // records it. this value is compared against the time in
    // milliseconds above to see if a second has elapsed.
    speedCheckTime = (millis()+10); 

  }


  // Sets oldpinState to the last measured state from the sensor so it can be
  // used to see if that state has changed next time the loop runs
  oldpinState = pinState;
     //print shit for diagnostics
  Serial.print("RPMs = ");Serial.print(pedalRPMs);
  Serial.print(" Throttle position = ");Serial.println(throttle_position); 
  
}
