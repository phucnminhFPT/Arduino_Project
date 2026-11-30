#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>

// WiFi
const char* WIFI_SSID = "HUY_HOANG_Lau2_3";
const char* WIFI_PASSWORD = "06112007";

// EMQX Cloud
const char* MQTT_HOST = "iee2e1b7.ala.us-east-1.emqxsl.com";
const int MQTT_PORT = 8883;
const char* MQTT_USER = "emqx_online_test_e65c081c";
const char* MQTT_PASSWORD = "6M476}Y387S.9L5a42$Te33af16cefa1";

// MQTT Topic
const char* MQTT_TOPIC = "esp32/led";

// LED
#define LED_PIN 15

WiFiClientSecure espClient;
PubSubClient mqttClient(espClient);

// Nhận dữ liệu MQTT
void callback(char* topic, byte* payload,
              unsigned int length) {

  String message = "";

  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }

  Serial.print("Received: ");
  Serial.println(message);

  if (message == "ON") {
    digitalWrite(LED_PIN, HIGH);
    Serial.println("LED ON");
  }

  else if (message == "OFF") {
    digitalWrite(LED_PIN, LOW);
    Serial.println("LED OFF");
  }
}

// Kết nối MQTT
void reconnectMQTT() {

  while (!mqttClient.connected()) {

    Serial.print("Connecting MQTT...");

    String clientId = "ESP32_Client";

    if (mqttClient.connect(
          clientId.c_str(),
          MQTT_USER,
          MQTT_PASSWORD)) {

      Serial.println("Connected!");

      mqttClient.subscribe(MQTT_TOPIC);

      Serial.println("Subscribed!");
    }

    else {
      Serial.print("Failed, state = ");
      Serial.println(mqttClient.state());

      delay(3000);
    }
  }
}

void setup() {

  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  // Connect WiFi
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Connecting WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");

  // TLS
  // Chỉ dùng để thử nghiệm ban đầu.
  espClient.setInsecure();

  mqttClient.setServer(MQTT_HOST, MQTT_PORT);
  mqttClient.setCallback(callback);
}

void loop() {

  if (!mqttClient.connected()) {
    reconnectMQTT();
  }

  mqttClient.loop();
}
