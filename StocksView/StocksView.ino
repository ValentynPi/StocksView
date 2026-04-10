#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <TFT_eSPI.h>
#include <ArduinoJson.h>
#include <SPI.h>
#include "../secrets.h"

TFT_eSPI tft = TFT_eSPI();

const unsigned long WIFI_TIMEOUT_MS = 20000;
const unsigned long UPDATE_INTERVAL_MS = 60000;
const unsigned long USD_EUR_REFRESH_MS = 10UL * 60UL * 1000UL;

unsigned long nextUpdateAt = 0;
unsigned long usdEurRefreshedAt = 0;
float usdEurRate = 0.92f;

float qqqm = 0;
float ttwo = 0;
float ttd = 0;
float iwda = 0;
float vwce = 0;
float portfolio = 0;

static bool httpsGet(const String& url, String& outBody, int& outCode) {
  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;
  http.setTimeout(20000);
  if (!http.begin(client, url)) {
    outCode = -1;
    return false;
  }
  outCode = http.GET();
  if (outCode == 200) {
    outBody = http.getString();
  }
  http.end();
  return outCode == 200;
}

float getFinnhubPrice(const String& symbol) {
  String url =
      "https://finnhub.io/api/v1/quote?symbol=" + symbol + "&token=" + apiKey;
  String payload;
  int httpCode = 0;
  if (!httpsGet(url, payload, httpCode)) {
    return 0;
  }
  DynamicJsonDocument doc(1024);
  if (deserializeJson(doc, payload)) {
    return 0;
  }
  float price = doc["c"];
  if (price <= 0) {
    price = doc["pc"];
  }
  return price;
}

float getYahooPrice(const String& symbol) {
  String url =
      "https://query1.finance.yahoo.com/v7/finance/quote?symbols=" + symbol;
  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;
  http.setTimeout(20000);
  if (!http.begin(client, url)) {
    return 0;
  }
  http.addHeader("User-Agent", "Mozilla/5.0 (compatible; ESP32/1.0)");
  int httpCode = http.GET();
  if (httpCode != 200) {
    http.end();
    return 0;
  }
  String payload = http.getString();
  http.end();

  DynamicJsonDocument doc(4096);
  if (deserializeJson(doc, payload)) {
    return 0;
  }
  if (!doc["quoteResponse"]["result"].is<JsonArray>()) {
    return 0;
  }
  JsonArray results = doc["quoteResponse"]["result"].as<JsonArray>();
  if (results.size() == 0) {
    return 0;
  }
  JsonObject item = results[0].as<JsonObject>();
  float price = item["regularMarketPrice"] | 0.0f;
  if (price <= 0) {
    price = item["postMarketPrice"] | 0.0f;
  }
  if (price <= 0) {
    price = item["preMarketPrice"] | 0.0f;
  }
  if (price <= 0) {
    price = item["regularMarketPreviousClose"] | 0.0f;
  }
  if (price <= 0) {
    price = item["bid"] | 0.0f;
  }
  if (price <= 0) {
    price = item["ask"] | 0.0f;
  }
  return price;
}

float getYahooChartPrice(const String& symbol) {
  String url =
      "https://query1.finance.yahoo.com/v8/finance/chart/" + symbol +
      "?interval=1d&range=5d";
  String payload;
  int httpCode = 0;
  if (!httpsGet(url, payload, httpCode)) {
    return 0;
  }

  DynamicJsonDocument doc(12288);
  if (deserializeJson(doc, payload)) {
    return 0;
  }

  JsonArray result = doc["chart"]["result"].as<JsonArray>();
  if (result.size() == 0) {
    return 0;
  }

  JsonObject meta = result[0]["meta"].as<JsonObject>();
  float price = meta["regularMarketPrice"] | 0.0f;
  if (price <= 0) {
    price = meta["previousClose"] | 0.0f;
  }
  return price;
}

float getUsdToEur() {
  String url =
      String("https://finnhub.io/api/v1/forex/rates?base=USD&token=") + apiKey;
  String payload;
  int httpCode = 0;
  if (!httpsGet(url, payload, httpCode)) {
    return 0.92f;
  }
  DynamicJsonDocument doc(4096);
  if (deserializeJson(doc, payload)) {
    return 0.92f;
  }
  float eur = doc["quote"]["EUR"];
  if (eur <= 0) {
    eur = 0.92f;
  }
  return eur;
}

void showStatus(const char* line1, const char* line2 = nullptr) {
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE);
  tft.setTextSize(2);
  tft.setCursor(10, 100);
  tft.println(line1);
  if (line2) {
    tft.setCursor(10, 130);
    tft.println(line2);
  }
}

void showPriceLine(int y, const String& label, float value) {
  tft.setCursor(10, y);
  if (value > 0) {
    tft.println(label + ": " + String(value, 2));
  } else {
    tft.println(label + ": No data");
  }
}

void drawScreen() {
  tft.fillScreen(TFT_BLACK);

  tft.setTextColor(TFT_CYAN);
  tft.setTextSize(2);
  tft.setCursor(10, 10);
  tft.println("MY PORTFOLIO");

  tft.setTextColor(TFT_GREEN);
  tft.setTextSize(3);
  tft.setCursor(10, 40);
  tft.println(String(portfolio, 2) + " EUR");

  tft.setTextColor(TFT_WHITE);
  tft.setTextSize(2);
  showPriceLine(90, "QQQM", qqqm);
  showPriceLine(110, "TTWO", ttwo);
  showPriceLine(130, "TTD x2", ttd);
  showPriceLine(150, "IWDA", iwda);
  showPriceLine(170, "VWCE", vwce);
}

void setup() {
  Serial.begin(115200);
  tft.init();
  tft.setRotation(1);
  showStatus("Connecting WiFi...");

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED &&
         (millis() - start) < WIFI_TIMEOUT_MS) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  if (WiFi.status() != WL_CONNECTED) {
    showStatus("WiFi failed", "Check SSID/password");
    return;
  }
  showStatus("WiFi OK", "Loading prices...");
  nextUpdateAt = millis();
  usdEurRefreshedAt = 0;
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    showStatus("WiFi lost", "Reconnecting...");
    WiFi.disconnect();
    WiFi.begin(ssid, password);
    delay(2000);
    return;
  }

  unsigned long now = millis();
  if ((long)(now - nextUpdateAt) < 0) {
    return;
  }

  showStatus("Updating prices...", "Please wait");

  if ((now - usdEurRefreshedAt) >= USD_EUR_REFRESH_MS || usdEurRate <= 0) {
    usdEurRate = getUsdToEur();
    usdEurRefreshedAt = now;
  }

  float newQqqm = getFinnhubPrice("QQQM") * usdEurRate;
  if (newQqqm > 0) {
    qqqm = newQqqm;
  }

  float newTtwo = getFinnhubPrice("TTWO") * usdEurRate;
  if (newTtwo > 0) {
    ttwo = newTtwo;
  }

  float newTtd = getFinnhubPrice("TTD") * 2 * usdEurRate;
  if (newTtd > 0) {
    ttd = newTtd;
  }

  float newIwda = getYahooPrice("IWDA.AS");
  if (newIwda <= 0) {
    newIwda = getYahooChartPrice("IWDA.AS");
  }
  if (newIwda > 0) {
    iwda = newIwda;
  }

  float newVwce = getYahooPrice("VWCE.DE");
  if (newVwce <= 0) {
    newVwce = getYahooChartPrice("VWCE.DE");
  }
  if (newVwce > 0) {
    vwce = newVwce;
  }

  portfolio = qqqm + ttwo + ttd + iwda + vwce;
  drawScreen();
  nextUpdateAt = now + UPDATE_INTERVAL_MS;
}
