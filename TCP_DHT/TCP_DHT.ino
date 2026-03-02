#include <WiFi.h>
#include <DHT.h>
#define DHTPIN 4
#define DHTTYPE DHT11
const char* ssid = "IOT";       
const char* password = "gasc@1968";  
WiFiServer server(5000);   
DHT dht(DHTPIN, DHTTYPE);
void setup() {
  Serial.begin(115200);
  dht.begin();
  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
  server.begin();
  Serial.println("TCP Server Started (Port 5000)");
}
void loop() {
  WiFiClient client = server.available();
  if (client) {
    Serial.println("Client Connected");
    while (client.connected()) {
      if (client.available()) {
        String request = client.readStringUntil('\n');
        request.trim();
        Serial.print("Request: ");
        Serial.println(request);
        if (request == "HUM") {
          float humidity = dht.readHumidity();
          if (isnan(humidity)) {
            client.println("Sensor Error");
          } else {
            client.print("Humidity: ");
            client.print(humidity);
            client.println(" %");
          }
        } else {
          client.println("Invalid Request");
        }
        break;
      }
    }
    client.stop();
    Serial.println("Client Disconnected");
  }
}
