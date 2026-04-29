///
/// Example project to control a X9C102 digital potentiometer.
///

#include <FastX9CXXX.h>

#define X9_CS_PIN 3
#define X9_UD_PIN 4
#define X9_INC_PIN 5


int throttle_position;


int analogPotWiperPin= A2;
int digitalPotWiperPin = A0;
int analogPotVal = 0;
int digitalPotVal = 0;

FastX9C102 Potentiometer;

void setup() {

 

  Serial.begin(9600);
  Serial.println();
  Serial.print(F("X9C102 Digital Potentiometer setup..."));

  Potentiometer.Setup(X9_CS_PIN, X9_UD_PIN, X9_INC_PIN);

  // Reset potentiometer to known position (Step == 0).
  Potentiometer.Reset();

  Serial.println(F(" complete."));
}

void loop() {
  analogPotVal = analogRead(analogPotWiperPin);


  throttle_position = map(analogPotVal, 0, 1023, 0, 30); 
  Potentiometer.JumpToStep(throttle_position);
  digitalPotVal = analogRead(digitalPotWiperPin);
  Serial.print("analog pot value=");Serial.println(analogPotVal);
  Serial.print("throttle position=");Serial.println(throttle_position);
  Serial.print("digital pot value=");Serial.println(digitalPotVal);
  delay(1);    // wait for a second
}
