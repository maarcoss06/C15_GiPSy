#include "FastLED.h"

#define PIN_RBGLED 4
#define NUM_LEDS 1
CRGB leds[NUM_LEDS];
int r = 0, g = 0, b = 0;

#define TRIG_PIN 13  
#define ECHO_PIN 12

#define PIN_ITR20001_LEFT A2
#define PIN_ITR20001_MIDDLE A1
#define PIN_ITR20001_RIGHT A0

#define PIN_Motor_STBY 3
#define PIN_Motor_AIN_1 7
#define PIN_Motor_PWMA 5
#define PIN_Motor_BIN_1 8
#define PIN_Motor_PWMB 6

#define KP 0.245
#define KD 0.32

const float V_SOUND_AIR = 0.0343f;

const int BLACK_THERSHOLD = 500;
const int VELOCIDAD = 120;
float distance = 0.0f; 
long duration  = 0; 

int right_val, middle_val, left_val;
int  error, derivativo, error_anterior, velocidad, anterior;

void readSensor() {
  right_val = analogRead(PIN_ITR20001_RIGHT);
  middle_val = analogRead(PIN_ITR20001_MIDDLE);
  left_val = analogRead(PIN_ITR20001_LEFT);
}


uint32_t Color(uint8_t r, uint8_t g, uint8_t b)
{
  return (((uint32_t)r << 16) | ((uint32_t)g << 8) | b);
}

void colorGreen() {
  r = 0;
  g = 255;
  b = 0;
  FastLED.showColor(Color(r, g, b));
}

void colorRed() {
  r = 255;
  g = 0;
  b = 0;
  FastLED.showColor(Color(r, g, b));
}

void setup() {
  
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, HIGH);
  digitalWrite(TRIG_PIN, LOW);

  FastLED.addLeds<NEOPIXEL, PIN_RBGLED>(leds, NUM_LEDS);
  FastLED.setBrightness(20);

}

void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(TRIG_PIN, HIGH);
  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH);
  distance = (duration * V_SOUND_AIR) / 2.0f;
  readSensor();
  Serial.println(right_val);
  Serial.println(middle_val);
  Serial.println(left_val);

  error = abs(left_val - right_val);
  derivativo = error - error_anterior;
  velocidad = KP * error + KD * derivativo;
  error_anterior = error;

}
