
#include <WiFi.h>
#include <PubSubClient.h>

const char* WIFI_SSID = "HUY_HOANG_Lau2_3";
const char* WIFI_PASSWORD = "06112007";

const char* MQTT_HOST = "192.168.88.157";
const int MQTT_PORT = 1883;

WiFiClient espClient;
PubSubClient mqttClient(espClient);

void setup() {
  Serial.begin(115200);

  // 1. Connect WiFi
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected!");

  Serial.print("ESP32 IP: ");
  Serial.println(WiFi.localIP());

  Serial.print("Gateway: ");
  Serial.println(WiFi.gatewayIP());

  // 2. Test TCP
  Serial.println("\nTesting TCP connection...");

  WiFiClient testClient;

  if (testClient.connect(MQTT_HOST, MQTT_PORT)) {
    Serial.println("TCP connection SUCCESS!");
    testClient.stop();
  } else {
    Serial.println("TCP connection FAILED!");
  }

  // 3. Configure MQTT
  mqttClient.setServer(MQTT_HOST, MQTT_PORT);
  mqttClient.setKeepAlive(60);
  mqttClient.setSocketTimeout(5);

  Serial.println("\nConnecting to HiveMQ...");

  if (mqttClient.connect("ESP32_CAR")) {
    Serial.println("HiveMQ connected!");
  } else {
    Serial.print("MQTT error: ");
    Serial.println(mqttClient.state());
    Serial.println(mqttClient.state() == -2
                   ? "MQTT connection failed"
                   : "Check MQTT authentication or broker");
  }
}

void loop() {
  if (!mqttClient.connected()) {
    delay(2000);

    Serial.println("Reconnecting MQTT...");

    if (mqttClient.connect("ESP32_CAR")) {
      Serial.println("MQTT reconnected!");
    } else {
      Serial.print("MQTT error: ");
      Serial.println(mqttClient.state());
    }
  }

  mqttClient.loop();
}
