#include "FastLED.h"
#include <WiFi.h>

#define PIN_RBGLED 4
#define NUM_LEDS 1
CRGB leds[NUM_LEDS];

#define TRIG_PIN 13  
#define ECHO_PIN 12

#define PIN_Motor_STBY 3
#define PIN_Motor_AIN_1 7
#define PIN_Motor_PWMA 5
#define PIN_Motor_BIN_1 8
#define PIN_Motor_PWMB 6

#define EAP_ANONYMOUS_IDENTITY "20220719anonymous@urjc.es" // leave as it is
#define EAP_IDENTITY "m.morenor.2024@alumnos.urjc.es"    // Use your URJC email
#define EAP_PASSWORD "PASSWORD"            // User your URJC password
#define EAP_USERNAME "USER@urjc.es" 

const float V_SOUND_AIR = 0.0343f;

const int UMBRAL_NEGRO = 500;
const int VELOCIDAD = 120;
float distance = 0.0f; 
long duration  = 0; 
const char* ssid = "eduroam";

void setup() {
  
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, HIGH);
  digitalWrite(TRIG_PIN, LOW);

  FastLED.addLeds<NEOPIXEL, PIN_RBGLED>(leds, NUM_LEDS);
  FastLED.setBrightness(20);

  delay(10);
  Serial.print(F("Connecting to network: "));
  Serial.println(ssid);
  WiFi.disconnect(true); 

  WiFi.begin(ssid, WPA2_AUTH_PEAP, EAP_IDENTITY, EAP_USERNAME, EAP_PASSWORD); 

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(F("."));
  }
  Serial.println("");
  Serial.println(F("WiFi is connected!"));
  Serial.println(F("IP address set: "));
  Serial.println(WiFi.localIP()); //print LAN IP
}


uint32_t Color(uint8_t r, uint8_t g, uint8_t b)
{
  return (((uint32_t)r << 16) | ((uint32_t)g << 8) | b);
}

void myColor()
{
  int r=255,g=0,b=0;
    for(int i=0;i<255;i++)
    {
      FastLED.showColor(Color(r, g, b));
      r-=1;
      g+=1;
      delay(10);
    }
    r=0,g=0,b=255;
    
    for(int i=0;i<255;i++)
    {
      FastLED.showColor(Color(r, g, b));
      r+=1;
      b-=1;
      delay(10);
    }
    r=0,g=255,b=0;

    for(int i=0;i<255;i++)
    {
      FastLED.showColor(Color(r, g, b));
      g-=1;
      b+=1;
      delay(10);
    }
    r=0,g=0,b=0;
}


void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(TRIG_PIN, HIGH);
  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH);
  distance = (duration * V_SOUND_AIR) / 2.0f;

  myColor();
  
  yield();
}
