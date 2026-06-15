#include <esp_now.h>
#include <WiFi.h>
#include <esp_wifi.h>
#include <macAddress.h>

#define joyX 1
#define joyY 2
#define joyBtn 3

uint8_t peerAddress[6];

esp_now_peer_info_t peerInfo;

typedef struct {
  int x;
  int y;
  bool btn;
} JoyPacket;
JoyPacket data;

void setup() {
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW Init FAIL");
    return;
  }

  memcpy(peerAddress, macAddress[ESP32USBC], 6);
  
  memcpy(peerInfo.peer_addr, peerAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.print("Peer ADD Fail");
    return;
  }

  pinMode(joyX, INPUT);
  pinMode(joyY, INPUT);
  pinMode(joyBtn, INPUT_PULLUP); 
}

void loop() {
  data.x = analogRead(joyX);
  data.y = analogRead(joyY);
  data.btn = digitalRead(joyBtn);

  esp_now_send(peerAddress, (uint8_t*)&data, sizeof(data));
  Serial.print("X: "); Serial.print(data.x);
  Serial.print(" Y: "); Serial.print(data.y);
  Serial.print(" btn:"); Serial.println(data.btn);
}

