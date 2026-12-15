#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

#define PIN_RBG 4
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

const int BLACK_THRESHOLD = 500;
const int MAX_SPEED = 120;

long us_distance;

int ir_val_sum;

int right_val, middle_val, left_val;
int  error, derivative, last_error = 0, correction;

bool see_line = false;
bool has_stopped = false;
bool lost_line = false;

TaskHandle_t handle_control = NULL;
TaskHandle_t handle_us = NULL;
#endif