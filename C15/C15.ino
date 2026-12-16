#include "UltraSoundSensor.h"
#include "Control.h"
#include "Ping.h"
#include "Idle.h"
#include "Config.h"

void setup() {

  Serial.begin(9600);

//TAREA IDLE
  xTaskCreate(idleTask,
              "idleTask",
              100,
              NULL,
              0,
              &handle_idle);
//TAREA PING
  xTaskCreate(pingTask,
              "pingTask",
              100,
              NULL,
              1,
              &handle_ping);

//TAREA ULTRASONIDO
  xTaskCreate(ultraSonicTask,
              "ultraSonicTask",
              100,
              NULL,
              2,
              &handle_us);
//TAREA CONTROL
  xTaskCreate(controlTask,
              "controlTask",
              192,
              NULL,
              3,
              &handle_control);
  
  //Ultrasonido
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(TRIG_PIN, HIGH);
  digitalWrite(TRIG_PIN, LOW);

  //Infrarrojo
  pinMode(PIN_ITR20001_LEFT, INPUT);
  pinMode(PIN_ITR20001_MIDDLE, INPUT);
  pinMode(PIN_ITR20001_RIGHT, INPUT);

  //Motor
  pinMode(PIN_Motor_STBY, OUTPUT);
  pinMode(PIN_Motor_AIN_1, OUTPUT);
  pinMode(PIN_Motor_PWMA, OUTPUT);
  pinMode(PIN_Motor_BIN_1, OUTPUT);
  pinMode(PIN_Motor_PWMB, OUTPUT);
  
  digitalWrite(PIN_Motor_STBY, HIGH);
  analogWrite(PIN_Motor_PWMA, 0);
  analogWrite(PIN_Motor_PWMB, 0);

  //LED RGB
  FastLED.addLeds<NEOPIXEL, PIN_RBG>(leds, 1);
  FastLED.setBrightness(20);

}

void loop() {
  //Free RTOS
  if(has_stopped) {
    vTaskSuspend(handle_control);
    vTaskSuspend(handle_us);
    vTaskSuspend(handle_ping);
    analogWrite(PIN_Motor_PWMA, 0);
    analogWrite(PIN_Motor_PWMB, 0);
  }
}
