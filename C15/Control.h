#include "Config.h"

#ifndef CONTROL_H
#define CONTROL_H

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

void readSensor(){
  right_val = analogRead(PIN_ITR20001_RIGHT);
  middle_val = analogRead(PIN_ITR20001_MIDDLE);
  left_val = analogRead(PIN_ITR20001_LEFT);
  if(right_val < 0) {right_val = 0;}
  if(middle_val < 0) {middle_val = 0;}
  if(left_val < 0) {left_val = 0;}
  ir_val_sum = middle_val + right_val + left_val;
}

void adjustMotors(int left, int right) {
  if(left >= 0) {
    digitalWrite(PIN_Motor_AIN_1, HIGH);
  }
  else {
    digitalWrite(PIN_Motor_AIN_1, LOW);
    left = -left;
  }
  if(left > MAX_SPEED) {
    left = MAX_SPEED;
  }
  if(right >= 0) {
    digitalWrite(PIN_Motor_BIN_1, HIGH);
  }
  else {
    digitalWrite(PIN_Motor_BIN_1, LOW);
    right = -right;
  }
  if(right > MAX_SPEED) {
    right = MAX_SPEED;
  }
  analogWrite(PIN_Motor_PWMA,left);
  analogWrite(PIN_Motor_PWMB,right);
}

static void controlTask(void* pvParameters) {
  TickType_t xLastWakeTime = xTaskGetTickCount();

  while(1) {
    readSensor();

    if(left_val >= BLACK_THRESHOLD || middle_val >= BLACK_THRESHOLD || right_val >= BLACK_THRESHOLD) {
      colorGreen();
      if(lost_line){Serial.print("RECUPERO LINEA"); lost_line = false;}
      see_line = true;
      error = 1000 * (left_val - right_val) / ir_val_sum;
      derivative = error - last_error;
      correction = KP * error + KD * derivative;
      last_error = error;
      adjustMotors(MAX_SPEED + correction, MAX_SPEED - correction);
    }
    else {
      colorRed();
      Serial.print("PIERDO LINEA");
      lost_line = true;
      see_line = false;
    }
    xTaskDelayUntil(&xLastWakeTime, 1);
  }
}

#endif