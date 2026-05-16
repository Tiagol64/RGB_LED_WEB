#include <LittleFS.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* ssid = "PXnet Guest";
const char* password = "julietacorneta";

ESP8266WebServer server(80);

const int rPin = D1;
const int gPin = D2;
const int bPin = D6;

void handleSet() {
  int r = server.arg("r").toInt();
  int g = server.arg("g").toInt();
  int b = server.arg("b").toInt();

  analogWrite(rPin, 255 - r);
  analogWrite(gPin, 255 - g);
  analogWrite(bPin, 255 - b);

  Serial.print("R: " + String(r));
  Serial.print(" G: " + String(g));
  Serial.print(" B: " + String(b));
  Serial.print("\n");

  server.send(200, "text/plain", "OK");
}

void setup() {
  Serial.begin(115200);

  pinMode(rPin, OUTPUT);
  pinMode(gPin, OUTPUT);
  pinMode(bPin, OUTPUT);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected!");
  Serial.println(WiFi.localIP());

  LittleFS.begin();

  server.serveStatic("/", LittleFS, "/index.html");
  server.serveStatic("/style.css", LittleFS, "/style.css");
  server.serveStatic("/script.js", LittleFS, "/script.js");

  server.on("/set", handleSet);

  server.begin();
}

void loop() {
  server.handleClient();
}