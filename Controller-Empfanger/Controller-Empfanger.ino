#include <WiFi.h>
#include <esp_now.h>

#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>

#define TFT_CS  1
#define TFT_RST 3
#define TFT_DC  2

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

volatile bool newData = false;

typedef struct { // sendete daten
  int pwmValueForwards = 0;
  int pwmValueBackwards = 0;
  int yMitte = 90;
} motorData;
motorData mdata;

void onReceive(const esp_now_recv_info_t *info, const uint8_t *incomingData, int len) {
  if (len == sizeof(mdata)) {
    memcpy(&mdata, incomingData, sizeof(mdata));
    newData = true;
  }
}

void setup() {
  Serial.begin(115200);
  tft.initR(INITR_BLACKTAB);
  tft.setRotation(1);
  tft.fillScreen(ST77XX_BLACK);
  tft.setCursor(10,10);
  tft.setTextColor(ST77XX_GREEN, ST77XX_BLACK);
  tft.setTextSize(2);
  tft.println("ESP-NOW DATA");
  
  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW Init FAIL");
    return;
  }
  esp_now_register_recv_cb(onReceive);
}

void loop() {
  if (newData) {
    newData = false;
    int pVF = mdata.pwmValueForwards;
    int pVB = mdata.pwmValueBackwards;
    int lenk = mdata.yMitte;
    String pVFText = "";
    String pVBText = "";
    String lenkText = "";

    tft.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
    tft.setCursor(10,40);
    tft.print("FWD: ");
    if (pVF >= 100) {
      pVFText += String(pVF);
    } else if (pVF >= 10 && pVF <= 99) {
      pVFText += "0"+String(pVF);
    } else if (pVF >= 0  && pVF <= 9 ) {
      pVFText += "00"+String(pVF);
    }
    tft.println(pVFText);

    tft.setCursor(10,70);
    tft.print("BWD: ");
    if (pVB >= 100) {
      pVBText += String(pVB);
    } else if (pVB >= 10 && pVB <= 99) {
      pVBText += "0"+String(pVB);
    } else if (pVB >= 0  && pVB <= 9 ) {
      pVBText += "00"+String(pVB);
    }
    tft.println(pVBText);
    
    tft.setCursor(10,100);
    tft.print("LENK: ");
    if (lenk >= 100) {
      lenkText += String(lenk);
    } else if (lenk >= 10 && lenk <= 99) {
      lenkText += "0"+String(lenk);
    } else if (lenk >= 0  && lenk <= 9 ) {
      lenkText += "00"+String(lenk);
    }
    tft.println(lenkText);



    Serial.print("Forward: "); Serial.print(mdata.pwmValueForwards);
    Serial.print(" Backwards: "); Serial.print(mdata.pwmValueBackwards);
    Serial.print(" Lenkung: "); Serial.println(mdata.yMitte);
  }
}
