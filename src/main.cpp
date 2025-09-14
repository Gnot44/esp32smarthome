#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <DHT.h>
#include "env.h"   // ต้องมีไฟล์ env.h กำหนด WIFI_SSID, WIFI_PASSWORD, AUTH_USER, AUTH_PASS

// ==================== LED ====================
#define LED_PIN 2
bool ledState = false;  // true = ON, false = OFF

// ==================== DHT22 ====================
#define DHTPIN 4
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);
String temperature = "--";
String humidity = "--";

// ==================== Web Server ====================
AsyncWebServer server(80);

// ==================== Setup ====================
void setup() {
  Serial.begin(115200);
  
  // LED
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH); // Active LOW, เริ่ม OFF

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

  // ==================== Web Server ====================
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    if(!request->authenticate(AUTH_USER, AUTH_PASS)){
      return request->requestAuthentication();
    }

    // อ่านค่า DHT
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    if (isnan(t) || isnan(h)) {
      temperature = "--";
      humidity = "--";
    } else {
      temperature = String(t);
      humidity = String(h);
    }

    // สร้าง HTML หน้าเว็บ
    String html = "<!DOCTYPE html><html><head><meta charset='UTF-8'><title>ESP32 Web Server</title></head><body>";
    html += "<h1>ESP32 Web Server</h1>";
    html += "<p>LED is " + String(ledState ? "ON" : "OFF") + "</p>";
    html += "<p>Temperature: " + temperature + " °C</p>";
    html += "<p>Humidity: " + humidity + " %</p>";
    html += "<a href='/on'><button>Turn ON</button></a> ";
    html += "<a href='/off'><button>Turn OFF</button></a>";
    html += "</body></html>";

    request->send(200, "text/html", html);
  });

  server.on("/on", HTTP_GET, [](AsyncWebServerRequest *request){
    if(!request->authenticate(AUTH_USER, AUTH_PASS)){
      return request->requestAuthentication();
    }
    digitalWrite(LED_PIN, LOW); // Active LOW
    ledState = true;
    request->redirect("/");
  });

  server.on("/off", HTTP_GET, [](AsyncWebServerRequest *request){
    if(!request->authenticate(AUTH_USER, AUTH_PASS)){
      return request->requestAuthentication();
    }
    digitalWrite(LED_PIN, HIGH); // Active LOW
    ledState = false;
    request->redirect("/");
  });

  server.begin();
  Serial.println("Web server started with Basic Auth");
}

void loop() {
  // ไม่ต้องทำอะไรใน loop สำหรับ AsyncWebServer
}
