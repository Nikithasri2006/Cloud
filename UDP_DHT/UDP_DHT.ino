#include <WiFi.h>
#include <WiFiUdp.h>
#include <DHT.h
#define DHTPIN 4
#define DHTTYPE DHT11
const char* ssid = "IOT";
const char* password = "gasc@1968";
WiFiUDP udp;
DHT dht(DHTPIN, DHTTYPE);
void setup() {
  Serial.begin(115200);
  dht.begin();
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(1000);
  udp.begin(4210);   
}
void loop() {
  if (udp.parsePacket()) {
    float h = dht.readHumidity();
    if (!isnan(h)) {
      udp.beginPacket(udp.remoteIP(), udp.remotePort());
      udp.print(h);     // Send only humidity value
      udp.endPacket();
    }
  }
}