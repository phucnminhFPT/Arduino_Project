#include <WiFi.h>
#include <PubSubClient.h>

// 1. WiFi
const char* WIFI_SSID = "HUY_HOANG_Lau2_3";
const char* WIFI_PASSWORD = "06112007";

// 2. MQTT
const char* MQTT_HOST = "192.168.88.157";
const int MQTT_PORT = 1883;

const char* MQTT_TOPIC = "esp32/led";

// 3. LED
#define LED_PIN 14

WiFiClient espClient;
PubSubClient mqttClient(espClient);

// 4. Receive MQTT messages
void callback(char* topic, byte* payload, unsigned int length) {

  String message = "";

  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }

  Serial.println("--------------------");
  Serial.print("Topic: ");
  Serial.println(topic);

  Serial.print("Payload: ");
  Serial.println(message);

  if (message == "ON") {
    digitalWrite(LED_PIN, HIGH);
    Serial.println("LED ON");
  } else if (message == "OFF") {
    digitalWrite(LED_PIN, LOW);
    Serial.println("LED OFF");
  } else {
    Serial.println("Unknown command");
  }
}

// 5. Connect WiFi
void setup_wifi() {
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Connecting WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected!");
  Serial.println(WiFi.localIP());
}

// 6. Connect MQTT
void reconnect() {
  while (!mqttClient.connected()) {

    Serial.println("Connecting HiveMQ...");

    if (mqttClient.connect("ESP32_CAR")) {

      Serial.println("HiveMQ connected!");

      // Subscribe to LED topic
      mqttClient.subscribe(MQTT_TOPIC);

      Serial.println("Subscribed: esp32/led");

    } else {

      Serial.print("MQTT error: ");
      Serial.println(mqttClient.state());

      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  setup_wifi();

  mqttClient.setServer(MQTT_HOST, MQTT_PORT);
  mqttClient.setCallback(callback);

  reconnect();
}

void loop() {

  if (!mqttClient.connected()) {
    reconnect();
  }

  mqttClient.loop();
}
