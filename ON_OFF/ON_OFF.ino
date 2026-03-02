#define BLYNK_TEMPLATE_ID "TMPL3c5hr3ydt"
#define BLYNK_TEMPLATE_NAME "arun"
#define BLYNK_AUTH_TOKEN "0p8Vsb4QDqBrQ6vH1gkwMJNjHXyiNQ0M"
#define BLYNK_PRINT Serial
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
char ssid[] = "GASC";
char pass[] = "9597116044";
#define LED_PIN 2   // ESP32 onboard LED
void setup()
{
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}
void loop()
{
  Blynk.run();
}

BLYNK_WRITE(V0)
{
  int value = param.asInt();  // 0 or 1
  if (value == 1)
  {
    digitalWrite(LED_PIN, HIGH);   // LED ON
    Serial.println("LED ON");
  }
  else
  {
    digitalWrite(LED_PIN, LOW);    // LED OFF
    Serial.println("LED OFF");
  }
}