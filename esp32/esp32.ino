#include  <WiFi.h>
#include "Adafruit_MQTT.h"
#include "Adafruit_MQTT_Client.h"

#define EAP_ANONYMOUS_IDENTITY "20220719anonymous@urjc.es" // leave as it is
#define EAP_IDENTITY "i.garciaol.2024@alumnos.urjc.es"    // Use your URJC email
#define EAP_PASSWORD "Pelucho3009##"            // User your URJC password
#define EAP_USERNAME "i.garciaol.2024@alumnos.urjc.es"    // Use your URJC email

#define RXD2 33
#define TXD2 4

#define MQTT_SERVER "193.147.79.117"
#define MQTT_USERNAME ""
#define MQTT_KEY ""

uint16_t MQTT_PORT = 21883;
WiFiClient client;
Adafruit_MQTT_Client mqtt(&client, MQTT_SERVER, MQTT_PORT, MQTT_USERNAME, MQTT_KEY);


//SSID NAME
const char* ssid = "eduroam"; // eduroam SSID

const char *team_name = "C15-GiPSy";
const char *team_id = "10";
const char *topic  = "/SETR/2026/10/";
Adafruit_MQTT_Publish publisher(&mqtt, topic);

char message[236];

unsigned long final_time;
int distance = 0, final_time_ping = 0;
String dist = "";
String lap_time = "";
String time_ping = "";

void connectWifi() {
  WiFi.disconnect(true);
  WiFi.begin(ssid, WPA2_AUTH_PEAP, EAP_IDENTITY, EAP_USERNAME, EAP_PASSWORD); 
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(F("."));
  }
  Serial.print("WiFi is connected!");
  Serial.println(F("IP address set: "));
  Serial.println(WiFi.localIP());
  connectToMQTT();
  Serial2.print("READY");
}

void connectToMQTT()
{
  Serial.println("Connecting to MQTT...");

  int8_t ret;
  while ((ret = mqtt.connect()) != 0)
  {
    Serial.println(mqtt.connectErrorString(ret));
    Serial.println("Retrying MQTT connection in 5 seconds...");
    mqtt.disconnect();
    delay(5000);
  }
  Serial2.print("CONNECTED");
  Serial.println("MQTT Connected!");
}

void publishData(const char *data)
{
  if (!publisher.publish(data)) {
    Serial.println("Error al publicar");
  }

}
void setup() {
  Serial.begin(9600);
  Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);
  connectWifi();
}

String receive_buff;

void loop() {
  if (Serial2.available()) {
    char c = Serial2.read();
    receive_buff += c;
    Serial.println(receive_buff);
    if (c == '}')  {
      if (receive_buff.startsWith("START_LAP")) {
        sprintf(message, "{\n\t\"team_name\": \"%s\",\n\t\"id\":\"%s\",\n\t\"action\": \"START_LAP\"\n}", team_name, team_id);
        publishData(message);
      }
      else if (receive_buff.startsWith("LINE_LOST")) {
        sprintf(message, "{\n\t\"team_name\": \"%s\",\n\t\"id\":\"%s\",\n\t\"action\": \"LINE_LOST\"\n}", team_name, team_id);
        publishData(message);
      }
      else if (receive_buff.startsWith("OBSTACLE_DETECTED:")) {
        distance = receive_buff.substring(18).toFloat();
        sprintf(message, "{\n\t\"team_name\": \"%s\",\n\t\"id\": \"%s\",\n\t\"action\": \"OBSTACLE_DETECTED\",\n\t\"distance\": %d\n}", team_name, team_id, distance);
        publishData(message);
      }
      else if (receive_buff.startsWith("PING:")) {
        final_time_ping = receive_buff.substring(5).toInt();
        sprintf(message, "{\n\t\"team_name\": \"%s\",\n\t\"id\": \"%s\",\n\t\"action\": \"PING\",\n\t\"time\": %ld\n}", team_name, team_id, final_time_ping);
        publishData(message);
      }
      else if (receive_buff.startsWith("INIT_LINE_SEARCH")) {
        sprintf(message, "{\n\t\"team_name\": \"%s\",\n\t\"id\": \"%s\",\n\t\"action\": \"INIT_LINE_SEARCH\"\n}", team_name, team_id);
        publishData(message);
      }
      else if (receive_buff.startsWith("STOP_LINE_SEARCH")) {
        sprintf(message, "{\n\t\"team_name\": \"%s\",\n\t\"id\": \"%s\",\n\t\"action\": \"STOP_LINE_SEARCH\"\n}", team_name, team_id);
        publishData(message);
      }
      else if (receive_buff.startsWith("LINE_FOUND")) {
        sprintf(message, "{\n\t\"team_name\": \"%s\",\n\t\"id\": \"%s\",\n\t\"action\": \"LINE_FOUND\"\n}", team_name, team_id);
        publishData(message);
      }
      else if (receive_buff.startsWith("END_LAP:")) {
        final_time = receive_buff.substring(8).toInt();
        sprintf(message, "{\n\t\"team_name\": \"%s\",\n\t\"id\": \"%s\",\n\t\"action\": \"END_LAP\",\n\t\"time\": %ld\n}", team_name, team_id, final_time);
        publishData(message);
      }
      receive_buff = "";  
    }
  }
}
