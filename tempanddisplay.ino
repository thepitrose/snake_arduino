#include <WiFi.h>
#include <WebServer.h>

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include <OneWire.h>
#include <DallasTemperature.h>

/* ====== WIFI SETTINGS ====== */
const char* ssid = "ssd";
const char* password = "password";

/* ====== OLED ====== */
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
#define OLED_ADDRESS  0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

/* ====== TEMPERATURE ====== */
const int oneWireBus = 4;
OneWire oneWire(oneWireBus);
DallasTemperature sensors(&oneWire);

/* ====== SERVER ====== */
WebServer server(80);

void handleTemperaturePost() {
  sensors.requestTemperatures();
  float tempC = sensors.getTempCByIndex(0);

  server.send(
    200,
    "text/plain",
    String(tempC, 1)
  );
}

void setup() {
  Serial.begin(115200);

  /* I2C */
  Wire.begin(21, 22);

  /* OLED */
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println("SSD1306 allocation failed");
    while (true);
  }

  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);

  /* Temperature sensor */
  sensors.begin();

  /* WiFi */
  WiFi.begin(ssid, password);
  display.setCursor(0, 0);
  display.println("WiFi...");
  display.display();

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected");
  Serial.println(WiFi.localIP());

  /* Server */
  server.on("/temperature", HTTP_POST, handleTemperaturePost);
  server.begin();

  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();

  sensors.requestTemperatures();
  float temperatureC = sensors.getTempCByIndex(0);

  display.clearDisplay();
  display.setCursor(0, 20);
  display.print(temperatureC, 1);
  display.print(" C");
  display.display();

  delay(1000);
}
