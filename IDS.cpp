Arduino Code:
#define BLYNK_TEMPLATE_ID "the template ID that we chose"
#define BLYNK_TEMPLATE_NAME "Intrusion Detection System"
#define BLYNK_AUTH_TOKEN "An Unique Auth token given by Blynk Web"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

char ssid[] = "wifi SSID that we use";
char pass[] = "and it’s password";

#define pirPin D6
#define buzzerPin D1

BlynkTimer timer;

void setup() {
  Serial.begin(9600);
  
  pinMode(pirPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW);
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    Serial.println("Connecting to WiFi.....");
    delay(500);
  }
  Serial.println("WiFi connected.");
  Blynk.config(BLYNK_AUTH_TOKEN);
  Blynk.connect();

  timer.setInterval(500L, checkMotion);
}

void loop() {
  if (Blynk.connected()) {
    Blynk.run();
  }
  timer.run();
}

void checkMotion() {
  int motion = digitalRead(pirPin);

  if (motion == HIGH) {
    Serial.println("motion detected!!!!!!");
    digitalWrite(buzzerPin, LOW);
    if (Blynk.connected()) {
    Blynk.logEvent("intrusion_detection", "Motion Detected!");
    Serial.println("Sent Blynk Event!");
    }else{
      Serial.println("Blynk not connected, Skipping logEvent.");
    }
    delay(500);
    digitalWrite(buzzerPin, LOW);
  } else {
    digitalWrite(buzzerPin, HIGH);
    Serial.println("No motion.");
  }
}
