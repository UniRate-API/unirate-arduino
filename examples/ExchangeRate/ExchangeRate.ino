// Print the USD -> EUR exchange rate once a minute.
// Get a free API key at https://unirateapi.com
#if defined(ESP8266)
#include <ESP8266WiFi.h>
#else
#include <WiFi.h>
#endif
#include <UniRate.h>

const char* WIFI_SSID = "your-ssid";
const char* WIFI_PASS = "your-password";
UniRate unirate("YOUR_API_KEY");

void setup() {
  Serial.begin(115200);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print('.');
  }
  Serial.println(" connected");
}

void loop() {
  double r = unirate.rate("USD", "EUR");
  if (isnan(r)) {
    Serial.print("error: ");
    Serial.println(unirate.lastError());
  } else {
    Serial.print("1 USD = ");
    Serial.print(r, 4);
    Serial.println(" EUR");
  }
  delay(60000);
}
