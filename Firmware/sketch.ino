#include <WiFi.h>
#include <HTTPClient.h>

// Wokwi's built-in virtual Wi-Fi (do not change these two lines)
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// Paste your IFTTT Webhooks API Key between the quotes below
const char* iftttEvent = "motion_detected";
const char* iftttKey = "eftlbDOletElxuVaszAllcBoJCnez9JDb39UqkpZhYS";

// Pin numbers matching your Wokwi wiring
const int pirPin = 4;  // Connected to D4
const int ledPin = 5;  // Connected to D5

// 30-second cooldown timer (30000 milliseconds) to stop email spam
unsigned long lastTriggerTime = 0;
const unsigned long cooldownPeriod = 30000;

void setup() {
  Serial.begin(115200);
  pinMode(pirPin, INPUT);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  Serial.print("Connecting to Wokwi Wi-Fi");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to Wi-Fi! System Ready.");
}

void loop() {
  int motionState = digitalRead(pirPin);

  if (motionState == HIGH) {
    digitalWrite(ledPin, HIGH); // Turn ON the LED

    // Send email only if 30 seconds have passed since the last alert
    if (millis() - lastTriggerTime > cooldownPeriod || lastTriggerTime == 0) {
      Serial.println("Motion detected! Triggering IFTTT email...");
      sendIFTTTAlert();
      lastTriggerTime = millis();
    }
  } else {
    digitalWrite(ledPin, LOW); // Turn OFF the LED
  }

  delay(200);
}

void sendIFTTTAlert() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String url = "http://maker.ifttt.com/trigger/" + String(iftttEvent) + "/with/key/" + String(iftttKey);
    
    http.begin(url);
    int httpCode = http.GET();

    if (httpCode > 0) {
      Serial.print("IFTTT Response Code: ");
      Serial.println(httpCode); // 200 means success
    } else {
      Serial.print("Error sending request: ");
      Serial.println(httpCode);
    }
    http.end();
  }
}
