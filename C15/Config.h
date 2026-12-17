#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>
#include "FastLED.h"
#include <Arduino_FreeRTOS.h>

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
#define KP 0.13
#define KD 0.25

const float V_SOUND_AIR = 0.0343f;

const int BLACK_THRESHOLD = 700;
const int MAX_SPEED = 240;
const int BASE_SPEED = 140;
const int SEARCH_SPEED = 80;
const int SEARCH_LEN_START = 5;
const int SEARCH_LEN_STEP = 4;
const int SEARCH_LEN_MAX = 40;

int search_dir = 1;
int search_count = 0;
int search_len = SEARCH_LEN_START;

volatile long start_time;

volatile long us_distance;

float obstacle_dist = 0;

int ir_val_sum;

long right_val, middle_val, left_val;
int  error, derivative, last_error = 0, correction;

volatile bool has_stopped = false;
volatile bool lost_line = false;
bool first_see_line = false;

TaskHandle_t handle_control = NULL;
TaskHandle_t handle_us = NULL;
TaskHandle_t handle_ping = NULL;
TaskHandle_t handle_idle = NULL;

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

void colorBlue() {
  r = 0;
  g = 0;
  b = 255;
  FastLED.showColor(Color(r, g, b));
}

#endif