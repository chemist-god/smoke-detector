#include <Arduino.h>
#include <dotenv.h>

#define BLYNK_TEMPLATE_ID "TMPL2uu2tvKnl"
#define BLYNK_TEMPLATE_NAME "Smoke Detection"
#define ssid ""
#define password ""

void setup() {
  // Load environment variables from .env file
  dotenv::loadDefaults("<your_project_name>");

  // Get the Blynk authentication token from the environment variable
  const char* auth_token = dotenv::getenv("BLYNK_AUTH_TOKEN");

  // Get the WiFi network credentials from the environment variables
  const char* ssid = dotenv::getenv("WIFI_SSID");
  const char* password = dotenv::getenv("WIFI_PASSWORD");

  // Use the environment variables in your code
  Blynk.begin(auth_token, ssid, password);

  // Set up LEDC PWM channel for the buzzer (needed on newer ESP32 Arduino cores)
  ledcSetup(0, 1000, 8); // channel, frequency (Hz), resolution (bits)
  ledcAttachPin(25, 0);

  pinMode(26, OUTPUT);
  Serial.begin(115200);
}

void loop() {
  Blynk.run();
  int gasValue = analogRead(34);
  Serial.print("Gas Value: ");
  Serial.println(gasValue);

  // Send data to Blynk
  Blynk.virtualWrite(V0, gasValue);

  // Trigger local alarm
  if (gasValue > 1500) {
    digitalWrite(26, HIGH);
    ledcWriteTone(0, 1000); // play 1kHz tone
  } else {
    digitalWrite(26, LOW);
    ledcWriteTone(0, 0); // silence
  }

  delay(1000);
}