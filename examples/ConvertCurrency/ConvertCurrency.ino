// Convert 100 USD to JPY, GBP and CHF.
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
  while (WiFi.status() != WL_CONNECTED) delay(500);

  const char* targets[] = {"JPY", "GBP", "CHF"};
  for (const char* to : targets) {
    double v = unirate.convert(100.0, "USD", to);
    Serial.print("100 USD = ");
    if (isnan(v)) Serial.println(unirate.lastError());
    else { Serial.print(v, 2); Serial.print(' '); Serial.println(to); }
  }
}

void loop() {}
