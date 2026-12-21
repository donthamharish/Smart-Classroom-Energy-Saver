/************************************************************
 * PROJECT: Smart Classroom Energy Saver and Safety Monitor
 * BOARD: ESP8266 NodeMCU
 * IDE: Arduino IDE
 * IoT PLATFORM: Blynk
 *
 * FEATURES:
 * 1. Motion detection using PIR sensor
 * 2. Smoke and gas detection using MQ-2
 * 3. Automatic relay control
 * 4. Mobile notifications through Blynk IoT
 ************************************************************/

// ---------------- BLYNK CONFIGURATION ----------------

#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "YOUR_TEMPLATE_NAME"
#define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN"

#define BLYNK_PRINT Serial

// ---------------- LIBRARIES ----------------

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

// ---------------- WIFI CREDENTIALS ----------------

char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";

// ---------------- PIN CONFIGURATION ----------------

#define PIR_PIN D5
#define MQ2_PIN A0
#define RELAY_PIN D1

// ---------------- GLOBAL VARIABLES ----------------

bool motionSent = false;
bool smokeSent = false;

int smokeThreshold = 300;

unsigned long previousMillis = 0;
const unsigned long interval = 200;

// ---------------- SETUP FUNCTION ----------------

void setup() {

  Serial.begin(115200);

  // Configure sensor and relay pins
  pinMode(PIR_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);

  // Initially switch OFF the relay
  digitalWrite(RELAY_PIN, HIGH);

  Serial.println();
  Serial.println("Smart Classroom System Starting...");

  // Connect to WiFi and Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  Serial.println("Blynk Connected Successfully!");
}

// ---------------- MAIN LOOP ----------------

void loop() {

  Blynk.run();

  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {

    previousMillis = currentMillis;

    // Read sensor values
    int motion = digitalRead(PIR_PIN);
    int smoke = analogRead(MQ2_PIN);

    // Display readings in Serial Monitor
    Serial.print("Motion: ");
    Serial.print(motion);

    Serial.print(" | Smoke: ");
    Serial.println(smoke);

    // -------- MOTION DETECTION --------

    if (motion == HIGH) {

      // Activate relay
      digitalWrite(RELAY_PIN, LOW);

      if (!motionSent) {

        Serial.println("Motion Detected!");

        Blynk.logEvent(
          "theft_alert",
          "Motion detected in classroom"
        );

        motionSent = true;
      }

    } else {

      // Deactivate relay
      digitalWrite(RELAY_PIN, HIGH);

      motionSent = false;
    }

    // -------- SMOKE DETECTION --------

    static int count = 0;

    if (smoke > smokeThreshold) {

      count++;

    } else {

      count = 0;
      smokeSent = false;
    }

    // Trigger alert after continuous high readings
    if (count > 5 && !smokeSent) {

      Serial.println("Smoke Detected!");

      Blynk.logEvent(
        "smoke_alert",
        "Smoke detected in classroom"
      );

      smokeSent = true;
    }
  }
}
