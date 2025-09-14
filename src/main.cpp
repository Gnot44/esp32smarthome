#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <DHT.h>
#include "env.h" // มี WIFI_SSID, WIFI_PASSWORD

// ==================== LED ====================
#define LED_PIN 2
bool ledState = false;

// ==================== DHT22 ====================
#define DHTPIN 4
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);
String temperature = "--";
String humidity = "--";

// ==================== Web Server ====================
AsyncWebServer server(80);

void setup() {
  Serial.begin(115200);

  // LED
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  // DHT
  dht.begin();

  // WiFi
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting WiFi");
  while(WiFi.status() != WL_CONNECTED){
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected: " + WiFi.localIP().toString());

  // Web Server
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    String ledColor = ledState ? "green" : "red";
    String html = "<!DOCTYPE html><html><head><title>ESP32 Smart Home</title>";
    html += "<meta http-equiv='refresh' content='2'>";
    html += "<style>";
    html += "body{font-family:Arial;text-align:center;padding:20px;}";
    html += ".led{width:50px;height:50px;border-radius:50%;margin:auto;background:" + ledColor + ";}";
    html += "button{padding:10px 20px;font-size:18px;margin:5px;}";
    html += "</style></head><body>";
    html += "<h2>ESP32 Smart Home Dashboard</h2>";
    html += "<div class='led'></div>";
    html += "<p>LED is " + String(ledState?"ON":"OFF") + "</p>";
    html += "<a href='/on'><button>Turn ON</button></a>";
    html += "<a href='/off'><button>Turn OFF</button></a>";
    html += "<p>Temperature: " + temperature + " &#8451;</p>";
    html += "<p>Humidity: " + humidity + " %</p>";
    html += "</body></html>";
    request->send(200,"text/html",html);
  });

  server.on("/on", HTTP_GET, [](AsyncWebServerRequest *request){
    digitalWrite(LED_PIN,HIGH);
    ledState = true;
    request->redirect("/");
  });

  server.on("/off", HTTP_GET, [](AsyncWebServerRequest *request){
    digitalWrite(LED_PIN,LOW);
    ledState = false;
    request->redirect("/");
  });

  server.begin();
  Serial.println("Web server started");
}

void loop() {
  // อ่าน DHT ทุก 2 วินาที
  static unsigned long lastRead = 0;
  if(millis() - lastRead > 2000){
    lastRead = millis();
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    if(!isnan(t)) temperature = String(t,1);
    if(!isnan(h)) humidity = String(h,1);
  }
}
