#include <WiFi.h>
#include <esp_now.h>
#include <ESP32Servo.h>
#include <macAddress.h>

#define PWM_PIN_FORWARDS 32
#define PWM_PIN_BACKWARDS 33
#define irSensor1 34 // stoppen
#define irSensor2 35 // bemsen

uint8_t peerAddress[6];
esp_now_peer_info_t peerInfo;

typedef struct { // bekommende daten
  int x;
  int y;
  bool btn;
} JoyPacket;
JoyPacket joydata;

typedef struct { // sendete daten
  int pwmValueForwards = 0;
  int pwmValueBackwards = 0;
  int yMitte = 90;
} motorData;
motorData mdata;


Servo lenkung;

volatile bool newData = false;
volatile int irMessurement1 = 1;
volatile int irMessurement2 = 1;
int xData = 2048;
const int yWerte = 12;
int yData[yWerte];
int indexWert = 0;



void onReceive(const esp_now_recv_info_t *info, const uint8_t *incomingData, int len) {
  if (len == sizeof(joydata)) {
    memcpy(&joydata, incomingData, sizeof(joydata));
    newData = true;
  }
}

void setup() {
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW Init FAIL");
    return;
  }
  esp_now_register_recv_cb(onReceive);

  memcpy(peerAddress, macAddress[ESP32C3WHITE], 6);

  memcpy(peerInfo.peer_addr, peerAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.print("Peer ADD Fail");
    return;
  }

  lenkung.setPeriodHertz(50);
  lenkung.attach(12,500,2400);

  pinMode(irSensor1, INPUT);
  pinMode(irSensor2, INPUT);
}

void loop() {
  irMessurement1 = digitalRead(irSensor1);
  irMessurement2 = digitalRead(irSensor2);
  if (newData) {
    newData = false;

    int rawValue;
    if (joydata.y < 2048) {
      rawValue = map(joydata.y, 0, 2048, 180, 60);
    } else {
      rawValue = map(joydata.y, 2048, 4095, 60, 0);
    }
    yData[indexWert] = constrain(rawValue, 0, 180);
    indexWert++;
    if (indexWert >= yWerte) {
      indexWert = 0;
    }
    int summe = 0;
    for (int i = 0; i < yWerte; i++) {
      summe += yData[i];
    }
    mdata.yMitte = (summe / yWerte);

    lenkung.write(mdata.yMitte);



    xData = joydata.x;
    if (xData >= 2200 && xData <= 2400) {
      mdata.pwmValueForwards = 0;
      mdata.pwmValueBackwards = 0;
    }
    else if (xData < 2200 ) {
      mdata.pwmValueForwards = 0;
      mdata.pwmValueBackwards = map(xData, 0 , 2200, 255, 0);
      mdata.pwmValueBackwards = constrain(mdata.pwmValueBackwards, 0 , 255);
    }
    else if (xData > 2400 ) {
      mdata.pwmValueBackwards = 0;
      mdata.pwmValueForwards = map(xData, 2400 , 4095, 0, 255);
      mdata.pwmValueForwards = constrain(mdata.pwmValueForwards, 0 , 255);
    }
    if (irMessurement2 == 0) {
      mdata.pwmValueForwards /= 2;
    }
    if (irMessurement1 == 0) {
      mdata.pwmValueForwards = 0;
    }
    analogWrite(PWM_PIN_FORWARDS, mdata.pwmValueForwards);
    analogWrite(PWM_PIN_BACKWARDS, mdata.pwmValueBackwards);
    Serial.print("Forward: ");
    Serial.print(mdata.pwmValueForwards);
    Serial.print(" Backwards: ");
    Serial.print(mdata.pwmValueBackwards);
    Serial.print( "Lenkung: ");
    Serial.println(mdata.yMitte);
  }
  esp_now_send(peerAddress, (uint8_t*)&mdata, sizeof(mdata));
}