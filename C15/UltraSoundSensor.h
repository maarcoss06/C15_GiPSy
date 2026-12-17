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
            duration = pulseIn(ECHO_PIN, HIGH, 25000);
            obstacle_dist = (duration * V_SOUND_AIR) / 2;
            Serial.print("OBSTACLE_DETECTED:");
            Serial.println(obstacle_dist);
            Serial.print("END_LAP:");
            long end_time = millis() - start_time;
            Serial.println(end_time);

        }
      } else {
        us_distance = 999;
      }

      xTaskDelayUntil(&xLastWakeTime, 4);
    }
  }

#endif