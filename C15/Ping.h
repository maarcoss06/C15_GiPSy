#ifndef PING_H
#define PING_H

static void pingTask(void* pvParameters) {
  TickType_t xLastWakeTime = xTaskGetTickCount();
  while(1) {
    long actual_time = millis() - start_time;
    Serial.print("TIEMPO: ");
    Serial.println(actual_time);
    xTaskDelayUntil(&xLastWakeTime, 26);
  }
}

#endif