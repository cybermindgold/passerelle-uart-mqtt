#include <WiFi.h>
#include <PubSubClient.h>
#include "secrets.h"   // WIFI_SSID et WIFI_PASSWORD

const char* ssid        = WIFI_SSID;
const char* password    = WIFI_PASSWORD;
const char* mqtt_server = "broker.hivemq.com";
const int   mqtt_port   = 1883;

WiFiClient espClient;
PubSubClient client(espClient);

#define RXD2     16    // UART2 reception (depuis Arduino)
#define TXD2     17    // UART2 emission
#define LED_DATA  2    // Vert : donnee publiee
#define LED_WIFI  4    // Vert : WiFi connecte
#define LED_ERR   5    // Rouge : erreur MQTT

unsigned long lastMsg = 0;

void setup_wifi() {
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    digitalWrite(LED_WIFI, !digitalRead(LED_WIFI));
  }
  digitalWrite(LED_WIFI, HIGH);
}

void reconnect() {
  while (!client.connected()) {
    String clientId = "ESP32Client_" + String(random(0xffff));
    if (client.connect(clientId.c_str()))
      digitalWrite(LED_ERR, LOW);
    else {
      digitalWrite(LED_ERR, HIGH);
      delay(2000);
    }
  }
}

void setup() {
  pinMode(LED_DATA, OUTPUT);
  pinMode(LED_WIFI, OUTPUT);
  pinMode(LED_ERR,  OUTPUT);
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) setup_wifi();
  if (!client.connected()) reconnect();
  client.loop();

  if (millis() - lastMsg > 5000) {         // Heartbeat 5s
    lastMsg = millis();
    client.publish("balima/robot/status", "ESP32 connecte");
  }

  if (Serial2.available()) {               // Lecture UART
    String data = Serial2.readStringUntil('\n');
    data.trim();
    int idx = data.indexOf(',');
    if (idx > 0) {
      String dist  = data.substring(0, idx);
      String smoke = data.substring(idx + 1);
      client.publish("balima/robot/distance",
                     ("Obstacle: " + dist + " cm").c_str());
      client.publish("balima/robot/smoke",
                     ("Fumee: "    + smoke).c_str());
      digitalWrite(LED_DATA, HIGH); delay(50);
      digitalWrite(LED_DATA, LOW);
    }
  }
}
