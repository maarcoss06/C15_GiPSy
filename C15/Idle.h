#ifndef IDLE_H
#define IDLE_H

static void idleTask(void* pvParameters) {
  TickType_t xLastWakeTime = xTaskGetTickCount();
  while(1) {
    colorBlue();
    xTaskDelayUntil(&xLastWakeTime, 35);
  }
}

#endif