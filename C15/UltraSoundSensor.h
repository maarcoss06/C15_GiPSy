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
        if(us_distance < 8) {
            has_stopped = true;
            colorRed();
            Serial.println("OBSTACLE_DETECTED");
            Serial.println("END_LAP");
        }
      } else {
        us_distance = 999;
      }

      xTaskDelayUntil(&xLastWakeTime, 4);
    }
  }

#endif