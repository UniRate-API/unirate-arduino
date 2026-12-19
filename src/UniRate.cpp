// UniRate: currency exchange rates for ESP32 / ESP8266
// https://unirateapi.com  (MIT License)
#include "UniRate.h"

#include <math.h>
#include <stdlib.h>
#include <WiFiClientSecure.h>
#if defined(ESP8266)
#include <ESP8266HTTPClient.h>
#else
#include <HTTPClient.h>
#endif

static const char* UNIRATE_HOST = "https://api.unirateapi.com";

UniRate::UniRate(const char* apiKey) : _apiKey(apiKey) {}

void UniRate::setCACert(const char* rootCA) { _rootCA = rootCA; }

void UniRate::setTimeout(uint16_t ms) { _timeout = ms; }

static bool validCode(const char* c) {
  if (c == nullptr) return false;
  size_t n = strlen(c);
  if (n < 2 || n > 10) return false;
  for (size_t i = 0; i < n; i++) {
    if (!isalnum((unsigned char)c[i])) return false;
  }
  return true;
}

double UniRate::rate(const char* from, const char* to) {
  if (!validCode(from) || !validCode(to)) {
    _lastStatus = -1;
    _lastError = "invalid currency code";
    return NAN;
  }
  return fetchNumber(String("/api/rates?from=") + from + "&to=" + to, "rate");
}

double UniRate::convert(double amount, const char* from, const char* to) {
  if (!validCode(from) || !validCode(to) || isnan(amount)) {
    _lastStatus = -1;
    _lastError = "invalid argument";
    return NAN;
  }
  return fetchNumber(String("/api/convert?from=") + from + "&to=" + to +
                         "&amount=" + String(amount, 6),
                     "result");
}

double UniRate::fetchNumber(const String& path, const char* key) {
  _lastError = "";
  WiFiClientSecure client;
  if (_rootCA != nullptr) {
#if defined(ESP8266)
    static BearSSL::X509List cert(_rootCA);
    client.setTrustAnchors(&cert);
#else
    client.setCACert(_rootCA);
#endif
  } else {
    client.setInsecure();
  }

  HTTPClient http;
  http.setTimeout(_timeout);
  String url = String(UNIRATE_HOST) + path + "&api_key=" + _apiKey;
  if (!http.begin(client, url)) {
    _lastStatus = 0;
    _lastError = "could not open connection";
    return NAN;
  }
  http.addHeader("Accept", "application/json");
  http.setUserAgent("UniRate-Arduino/0.1.0");

  int status = http.GET();
  _lastStatus = status;
  if (status <= 0) {
    _lastError = http.errorToString(status);
    http.end();
    return NAN;
  }
  String body = http.getString();
  http.end();

  if (status != 200) {
    if (status == 401) _lastError = "invalid API key";
    else if (status == 403) _lastError = "endpoint needs a paid plan";
    else if (status == 429) _lastError = "rate limit reached";
    else _lastError = String("HTTP ") + status;
    return NAN;
  }

  double value;
  if (!parseNumber(body, key, value)) {
    _lastStatus = -1;
    _lastError = "unexpected response";
    return NAN;
  }
  return value;
}

bool UniRate::parseNumber(const String& json, const char* key, double& out) {
  String needle = String("\"") + key + "\"";
  int i = json.indexOf(needle);
  if (i < 0) return false;
  i = json.indexOf(':', i + needle.length());
  if (i < 0) return false;
  i++;
  while (i < (int)json.length() && (json[i] == ' ' || json[i] == '\t' || json[i] == '"')) i++;
  const char* start = json.c_str() + i;
  char* end = nullptr;
  double v = strtod(start, &end);
  if (end == start) return false;
  out = v;
  return true;
}
