# UniRate for Arduino (ESP32 / ESP8266)

Live currency exchange rates and conversion on ESP32 and ESP8266 boards, using the [UniRate exchange-rate API](https://unirateapi.com). Build a desk display that shows today's EUR/USD rate, a price tag that shows prices in the visitor's currency, or a travel gadget that converts on the spot.

- No extra libraries: uses the board core's `HTTPClient` + `WiFiClientSecure` and a tiny built-in JSON number parser.
- Two calls: `rate(from, to)` and `convert(amount, from, to)`.
- 170+ fiat currencies plus crypto. The free tier covers current rates and conversion; get a key at [unirateapi.com](https://unirateapi.com).

## Install

Arduino IDE: **Library Manager**, search for **UniRate**. Or download this repository as a ZIP and use *Sketch → Include Library → Add .ZIP Library*.

## Usage

```cpp
#include <WiFi.h>
#include <UniRate.h>

UniRate unirate("YOUR_API_KEY");

void setup() {
  Serial.begin(115200);
  WiFi.begin("ssid", "password");
  while (WiFi.status() != WL_CONNECTED) delay(500);

  double r = unirate.rate("USD", "EUR");          // NAN on error
  double v = unirate.convert(100.0, "USD", "JPY");
  if (isnan(r)) Serial.println(unirate.lastError());
  else Serial.println(r, 4);
}

void loop() {}
```

See `examples/` for complete sketches.

## TLS

By default the library uses `setInsecure()` (encrypted, but the server certificate is not verified), which is the usual trade-off on microcontrollers. To verify the certificate, pass a root CA in PEM form with `unirate.setCACert(rootCA)` (on ESP8266 the first CA passed is kept for the lifetime of the sketch).

## Errors

`rate()` and `convert()` return `NAN` on failure. `lastStatus()` gives the HTTP status (0 = network error, -1 = bad input or response) and `lastError()` a short description such as `invalid API key` or `endpoint needs a paid plan`.

## API reference

Endpoint documentation: [unirateapi.com/apidocs](https://unirateapi.com/apidocs/). Client libraries for other languages: [unirate-api.github.io](https://unirate-api.github.io/).

## License

MIT
