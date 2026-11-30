#include <WiFi.h>
#include <PubSubClient.h>

//=============== DEFINE chan pin cho L298N
#define IN1_pin 14
#define IN2_pin 27
#define IN3_pin 26
#define IN4_pin 25

// =================================
// 1. WIFI CONFIGURATION
// =================================

const char* WIFI_SSID = "HUY_HOANG_Lau_2_3";
const char* WIFI_PASSWORD = "06112007";

// =================================
// 2. TAGO TIP MQTT CONFIGURATION
// =================================

const char* MQTT_HOST = "mqtt.tip.us-e1.tago.io";
const int MQTT_PORT = 1883;

// First 8 characters of Token Hash
const char* MQTT_USER = "9c9081ea";

// Last 8 characters of Token Hash
const char* MQTT_PASS = "49ede391";

// Must match TagoIO Serial Number
const char* SERIAL_N = "esp32car01";

// =================================
// 3. MQTT TOPICS
// =================================

char pushTopic[64];
char ackTopic[64];

// =================================
// 4. MQTT CLIENT
// =================================

WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

// =================================
// 5. HANDLE MQTT MESSAGE
// =================================

void mqttCallback(char* topic, byte* payload, unsigned int length) {

  char message[256];

  unsigned int n = length;

  if (n >= sizeof(message)) {
    n = sizeof(message) - 1;
  }

  memcpy(message, payload, n);
  message[n] = '\0';

  Serial.println();
  Serial.println("===== MQTT MESSAGE =====");

  Serial.print("Topic: ");
  Serial.println(topic);

  Serial.print("Message: ");
  Serial.println(message);

  // Check ACK response
  if (strncmp(message, "ACK|OK|", 7) == 0) {
    Serial.println("TagoTiP: DATA ACCEPTED");
  }

  // Check server command
  else if (strncmp(message, "ACK|CMD|", 8) == 0) {
    Serial.println("TagoTiP: COMMAND RECEIVED");
  }

  // Check error
  else if (strncmp(message, "ACK|ERR|", 8) == 0) {
    Serial.println("TagoTiP: PAYLOAD ERROR");
  }

  Serial.println("========================");
}

// =================================
// 6. CONNECT WIFI
// =================================

void connectWiFi() {

  Serial.print("Connecting to WiFi");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi connected!");

  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

// =================================
// 7. CONNECT MQTT
// =================================

void reconnectMQTT() {

  while (!mqtt.connected()) {

    Serial.println("Connecting to TagoTiP MQTT...");

    // Unique MQTT Client ID
    String clientID = "ESP32_Car_";
    clientID += WiFi.macAddress();

    if (mqtt.connect(
          clientID.c_str(),
          MQTT_USER,
          MQTT_PASS)) {

      Serial.println("MQTT connected successfully!");

      // Subscribe ACK topic
      if (mqtt.subscribe(ackTopic, 1)) {
        Serial.println("Subscribed to ACK topic!");
      } else {
        Serial.println("Subscribe failed!");
      }

    } else {

      Serial.print("MQTT connection failed. State: ");
      Serial.println(mqtt.state());

      Serial.println("Retrying in 5 seconds...");
      delay(5000);
    }
  }
}

// =================================
// 8. PUBLISH STATUS
// =================================

void publishStatus() {

  const char* payload = "[status:=online]";

  Serial.println();
  Serial.println("Publishing status...");

  if (mqtt.publish(pushTopic, payload)) {

    Serial.println("Publish successful!");
    Serial.println(payload);

  } else {

    Serial.println("Publish failed!");
  }
}
void setup() {
  Serial.begin(115200);

  delay(1000);

  Serial.println();
  Serial.println("===== ESP32 TAGOTIP MQTT =====");

  // Build topics
  snprintf(
    pushTopic,
    sizeof(pushTopic),
    "$tip/%s/push",
    SERIAL_N);

  snprintf(
    ackTopic,
    sizeof(ackTopic),
    "$tip/%s/ack",
    SERIAL_N);

  Serial.print("Push Topic: ");
  Serial.println(pushTopic);

  Serial.print("ACK Topic: ");
  Serial.println(ackTopic);

  // WiFi
  connectWiFi();

  // MQTT
  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setCallback(mqttCallback);
  mqtt.setKeepAlive(60);
  mqtt.setSocketTimeout(10);
}

// Forward
void forward() {

  digitalWrite(IN1_pin, LOW);
  digitalWrite(IN2_pin, HIGH);

  digitalWrite(IN3_pin, HIGH);
  digitalWrite(IN4_pin, LOW);
}

// Backward
void backward() {

  digitalWrite(IN1_pin, HIGH);
  digitalWrite(IN2_pin, LOW);

  digitalWrite(IN3_pin, LOW);
  digitalWrite(IN4_pin, HIGH);
}

// Turn left
void turnLeft() {

  digitalWrite(IN1_pin, LOW);
  digitalWrite(IN2_pin, LOW);

  digitalWrite(IN3_pin, HIGH);
  digitalWrite(IN4_pin, LOW);
}

// Turn right
void turnRight() {

  digitalWrite(IN1_pin, LOW);
  digitalWrite(IN2_pin, HIGH);

  digitalWrite(IN3_pin, LOW);
  digitalWrite(IN4_pin, LOW);
}

// Stop
void stopCar() {

  digitalWrite(IN1_pin, LOW);
  digitalWrite(IN2_pin, LOW);

  digitalWrite(IN3_pin, LOW);
  digitalWrite(IN4_pin, LOW);
}
void loop() {
  // put your main code here, to run repeatedly:
}
