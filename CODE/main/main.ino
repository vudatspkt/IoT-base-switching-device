#define BLYNK_TEMPLATE_ID "TMPL6Wr_bvq4B" // co the thay doi tren Blynk Cloud
#define BLYNK_DEVICE_NAME "HoaHoeVer2"// co the thay doi tren Blynk Cloud


#define BLYNK_FIRMWARE_VERSION        "0.1.0"
#define BLYNK_PRINT Serial
#define APP_DEBUG
#define USE_NODE_MCU_BOARD

#include <ESP8266WiFi.h>
#include "BlynkEdgent.h"
#include "DHTesp.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <WiFiManager.h>
#include <ArduinoJson.h>
#include <NTPtimeESP.h>
#include <SoftwareSerial.h>
#include <NTPClient.h>
#include <WiFiUdp.h>
#include <string.h>

WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org");
SoftwareSerial s(3, 1);

NTPtime NTPch("ch.pool.ntp.org");
#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 32 // OLED display height, in pixels
#define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS 0x3C ///< See datasheet for Address; 0x3D for 128x64, 0x3C for 128x32
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
DHTesp dht;
unsigned long timeShowOled=millis();

float temperature, humidity;
String myStr, myStr1, myStr2;
strDateTime dateTime;
 

BlynkTimer timer;
#define   NHIETDO     V1
#define   DOAM        V2
WidgetLED LedConnect(V0);
unsigned long timeUpdate=millis();
const char * ssid = "Dat";
const char * pass = "123456798";


BLYNK_CONNECTED(){
  Blynk.syncAll();
}

BLYNK_WRITE(V3){
  int p=param.asInt();
  digitalWrite(D5,p);
}
BLYNK_WRITE(V4){
  int p=param.asInt();
  digitalWrite(D6,p);
}

void updateBlynk(){
  Blynk.virtualWrite(NHIETDO,temperature);
  Blynk.virtualWrite(DOAM,humidity);
}

// Ham in thong tin ra man hinh OLED
void showOled(float t, float h){ 
  display.clearDisplay();
  display.setTextSize(2);                     // Normal 1:2 pixel scale
  display.setTextColor(SSD1306_WHITE);        // Draw white text
  display.setCursor(0,0);        // Start at top-left corner
  display.print("T: ");
  display.print(t,1);
  display.print((char)247); 
  display.println("C");
  display.print("H: ");
  display.print(h,0);
  display.println("%");
  display.display();
}

void setup()
{
  Serial.begin(115200);
  s.begin(115200);
  delay(100);
  WiFi.begin(ssid, pass);
  BlynkEdgent.begin();

  pinMode(D5,OUTPUT);
  pinMode(D6,OUTPUT);

  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Don't proceed, loop forever
  }
  display.display();
  delay(2000); // Pause for 2 seconds
  dht.setup(16, DHTesp::DHT11);
  timer.setInterval(1000L,updateBlynk);
}

void loop() {
  BlynkEdgent.run();
  timer.run();

  dateTime = NTPch.getNTPtime(7.0, 0);

  if(millis()-timeUpdate>1000){
      if(LedConnect.getValue()){
          LedConnect.off();
      }else{
          LedConnect.on();
      }
      timeUpdate=millis();
      if(millis()-timeShowOled>dht.getMinimumSamplingPeriod()){
          float t = dht.getTemperature();
          float h = dht.getHumidity();
          if(dht.getStatusString()=="OK"){
            temperature=t;
            humidity=h;
            showOled(temperature,humidity);
          }
          timeShowOled=millis();
          if( t > 38)
          {
              digitalWrite(D6,0);
              digitalWrite(D5,0);
              Blynk.virtualWrite(V4, 0);
              Blynk.virtualWrite(V3, 0);
          }
          else
          {
              BLYNK_WRITE(V4);
              BLYNK_WRITE(V3);
          }
    }
  }
  if(dateTime.valid){
                NTPch.printDateTime(dateTime);
                int actualHour = dateTime.hour;      // Gio
                int actualMinute = dateTime.minute;  // Phut
                Serial.println(actualHour);
                Serial.println(actualMinute);
                myStr = String(actualHour);
                myStr1 = String(actualMinute);
                myStr += myStr1 ;
                Serial.println(myStr);
                s.println(myStr);
              }
}
