#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <DHT_U.h>
#include <WiFi.h>

// Pin for signal input
#define DHTPIN 2
#define DHTTYPE DHT22

DHT_Unified dht(DHTPIN, DHTTYPE);

const char* ssid = "";
const char* password = "";

WiFiServer server(80);

typedef struct {
  float temperature;
  float humidity;
} weather;

weather currentWeather(sensors_event_t info);
String weatherJson(weather curWeather);

void setup() {
  Serial.begin(115200);
  dht.begin();
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(100);
    Serial.print(".");
  }
  Serial.println("Connected");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  sensors_event_t event;
  weather current = currentWeather(event);
  WiFiClient client = server.available();
  if (client) {
    Serial.println("Client connected.");
    while (client.connected()) {
      if (client.available()) {
        client.println("HTTP/1.1 200 OK");
        client.println("Content-type:application/json");
        client.print(weatherJson(current));
      }
      else {
        client.println("HTTP/1.1 500 SERVER ERROR");
      }
    }
  client.stop();
  Serial.println("Client Disconnected.");
  }
}

weather currentWeather(sensors_event_t info) {
  weather newWeather;
  dht.temperature().getEvent(&info);
  newWeather.temperature = info.temperature;
  dht.humidity().getEvent(&info);
  newWeather.humidity = info.relative_humidity;
  return newWeather;
}

String weatherJson(weather curWeather) {
  String json = "{";
  json += "\"temperature\": ";
  if (isnan(curWeather.temperature)) {
    json += "error";
  } else {
    json += curWeather.temperature;
  }
  json += ",";
  json += "\"humidity\": ";
  if (isnan(curWeather.humidity)) {
    json += "error";
  } else {
    json += curWeather.humidity;
  }
  json += "}";
  return json;
}