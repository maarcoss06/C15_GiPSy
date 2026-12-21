#include <Arduino_FreeRTOS.h>
#include "Config.h"

#ifndef ULTRASONICSENSOR_H
#define ULTRASONICSENSOR_H

static void ultraSonicTask(void* pvParameters) {
    TickType_t xLastWakeTime = xTaskGetTickCount();

    while(1) {
      digitalWrite(TRIG_PIN, LOW);
      delayMicroseconds(2);
      digitalWrite(TRIG_PIN, HIGH);
      delayMicroseconds(10);
      digitalWrite(TRIG_PIN, LOW);

      long duration = pulseIn(ECHO_PIN, HIGH, 25000);

      if (duration > 0) {
        us_distance = (duration * V_SOUND_AIR) / 2;
        if (us_distance < 8) {
          analogWrite(PIN_Motor_PWMA, 0);
          analogWrite(PIN_Motor_PWMB, 0);
          has_stopped = true;
          colorRed();
          long end_time = millis() - start_time;

          Serial.print("OBSTACLE_DETECTED:");
          Serial.print((float)us_distance);
          Serial.print('}');

          Serial.print("END_LAP:");
          Serial.print((long)end_time);
          Serial.print('}');
          vTaskSuspend(NULL);
          vTaskSuspend(handle_control);
          vTaskSuspend(handle_ping);
        }
      } else {
        us_distance = 999;
      }

      xTaskDelayUntil(&xLastWakeTime, 4);
    }
  }

#endif