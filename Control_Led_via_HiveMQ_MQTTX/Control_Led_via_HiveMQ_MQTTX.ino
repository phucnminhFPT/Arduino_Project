#include <WiFi.h>
#include <PubSubClient.h>

/*-------- Cau Hinh Chan pin cho led -----------*/
#define Led_pin 15

/*--------- Cau hinh WiFi va mat khau ----------*/
const char *WiFi_Name = "HUY_HOANG_Lau2_3";
const char *WiFi_Password = "06112007";

/*-------- Cau hinh MQTT va Topic --------------*/
const char *MQTT_Host_IPv4 = "192.168.88.157";
short int MQTT_Port = 1883;
const char *MQTT_Topic = "esp32/led";

/*--------- Khoi tao doi tuong cho MQTT---------*/
WiFiClient espClient;
PubSubClient mqttClient(espClient);


/*--------- 1. Ket noi ESP32 toi MQTT-------*/
void Connect_to_MQTT() {
  while (!mqttClient.connected()) {  // Kiem tra trang thai ket noi

    Serial.println("Connecting HiveMQ...");

    if (mqttClient.connect("esp32/led")) {  // Connect toi esp32/led dinh danh

      Serial.println("HiveMQ connected!");

      // Subscribe to LED topic
      mqttClient.subscribe(MQTT_Topic);

      Serial.println("Subscribed: esp32/led");

    } else {

      Serial.print("MQTT error: ");
      Serial.println(mqttClient.state());  // Tra ve ma trang thai neu ket noi that bai

      delay(2000);
    }
  }
}

/*-------- 2. Setup va ket noi wifi ----------------*/
void setup_WiFi() {

  WiFi.begin(WiFi_Name, WiFi_Password);

  Serial.print("Connecting WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected!");
  Serial.println(WiFi.localIP());
}

/*-------- 3. Nhan va xu ly tin nhan MQTT ---------*/
void callback(char *topic, byte *payload, unsigned int length) {
  // Nhan tin nhan va decode payload thanh lenh
  String message = "";
  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }

  // Thuc hien lenh
  if (message == "ON") {
    digitalWrite(Led_pin, HIGH);
    Serial.println("LED ON");
  } else if (message == "OFF") {
    digitalWrite(Led_pin, LOW);
    Serial.println("LED OFF");
  } else {
    Serial.println("Unknown command");
  }
}


void setup() {
  Serial.begin(115200);

  pinMode(Led_pin, OUTPUT);
  digitalWrite(Led_pin, LOW);

  setup_WiFi();

  mqttClient.setServer(MQTT_Host_IPv4, MQTT_Port);
  mqttClient.setCallback(callback);

  Connect_to_MQTT();
}

/*-------------- Duy tri cho esp32 nhan lenh de xu ly lien tuc ----------*/
void Maintain_MQTT() {

  // Kiểm tra kết nối
  if (!mqttClient.connected()) {
    Connect_to_MQTT();  // reconnect lai toi MQTT
  }

  // Xử lý dữ liệu MQTT
  mqttClient.loop();
}
void loop() {
  Maintain_MQTT();
}
