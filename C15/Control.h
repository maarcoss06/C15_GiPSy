#include "Config.h"

#ifndef CONTROL_H
#define CONTROL_H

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

void searchLine() {
  if(last_error >= 0) {
    adjustMotors(SEARCH_SPEED, -SEARCH_SPEED);
  } else {
    adjustMotors(-SEARCH_SPEED, SEARCH_SPEED);
  }
}

static void controlTask(void* pvParameters) {
  TickType_t xLastWakeTime = xTaskGetTickCount();

  while(1) {
    readSensor();

    if(left_val >= BLACK_THRESHOLD || middle_val >= BLACK_THRESHOLD || right_val >= BLACK_THRESHOLD) {
      if(!first_see_line) {
        start_time = millis();
        Serial.print("START_LAP");
        Serial.print('}');
        first_see_line = true;
        }
      colorGreen();
      if(lost_line){
        Serial.print("LINE_FOUND");
        Serial.print('}');
        Serial.print("STOP_LINE_SEARCH");
        Serial.print('}');
        lost_line = false;
        last_error = 0;
        }
      error = 1000 * (left_val - right_val) / ir_val_sum;
      derivative = error - last_error;
      correction = KP * error + KD * derivative;
      last_error = error;
      adjustMotors(BASE_SPEED + correction, BASE_SPEED - correction);
    }
    else {
      colorRed();
      if(!lost_line) {
        Serial.print("LINE_LOST");
        Serial.print('}');
        lost_line = true;
        Serial.print("INIT_LINE_SEARCH");
        Serial.print('}');
      }
      searchLine();
    }
    xTaskDelayUntil(&xLastWakeTime, 1);
  }
}

#endif