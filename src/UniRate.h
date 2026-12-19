// UniRate: currency exchange rates for ESP32 / ESP8266
// https://unirateapi.com  (MIT License)
#ifndef UNIRATE_H
#define UNIRATE_H

#include <Arduino.h>

class UniRate {
 public:
  explicit UniRate(const char* apiKey);

  // Optional: pin the server certificate (PEM, ESP32) instead of the default
  // insecure TLS mode. Pass nullptr to go back to insecure mode.
  void setCACert(const char* rootCA);
  void setTimeout(uint16_t ms);

  // Current rate: 1 unit of `from` in `to`. Returns NAN on error.
  double rate(const char* from, const char* to);
  // Convert `amount` of `from` to `to`. Returns NAN on error.
  double convert(double amount, const char* from, const char* to);

  // HTTP status of the last call (0 = network error, -1 = parse error).
  int lastStatus() const { return _lastStatus; }
  // Human-readable description of the last error ("" when the last call worked).
  const String& lastError() const { return _lastError; }

  // Parse the number that follows "key": in a JSON object. Public for tests.
  static bool parseNumber(const String& json, const char* key, double& out);

 private:
  double fetchNumber(const String& path, const char* key);
  String _apiKey;
  const char* _rootCA = nullptr;
  uint16_t _timeout = 10000;
  int _lastStatus = 0;
  String _lastError;
};

#endif
