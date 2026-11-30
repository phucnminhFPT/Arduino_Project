
#include <WiFi.h>
#include <WebServer.h>

// ===============================
// L298N MOTOR PINS
// ===============================
#define IN1 14
#define IN2 27
#define IN3 26
#define IN4 25

// ===============================
// WIFI ACCESS POINT
// ===============================
const char* ssid = "ESP32_CAR";
const char* password = "12345678";

WebServer server(80);

// ===============================
// FUNCTION DECLARATIONS
// ===============================
void forward();
void backward();
void turnLeft();
void turnRight();
void stopCar();
void handleControl();

// ===============================
// SETUP
// ===============================
void setup() {

  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  stopCar();

  // Start WiFi Access Point
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);

  Serial.println();
  Serial.println("========================");
  Serial.println("ESP32 CAR STARTING");
  Serial.println("========================");

  Serial.print("WiFi SSID: ");
  Serial.println(ssid);

  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());

  // ===============================
  // MAIN WEBPAGE
  // ===============================
  server.on("/", HTTP_GET, []() {
    String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>

<meta name="viewport"
content="width=device-width, initial-scale=1">

<title>ESP32 CAR</title>

<style>

body {
  text-align: center;
  font-family: Arial;
  background: #202124;
  color: white;
  margin: 0;
}

h2 {
  margin-top: 30px;
}

.status {
  margin-top: 15px;
  color: #4CAF50;
}

.controls {
  display: grid;
  grid-template-columns: 90px 90px 90px;
  gap: 12px;
  justify-content: center;
  margin-top: 40px;
}

button {
  width: 90px;
  height: 75px;
  font-size: 20px;
  border: none;
  border-radius: 15px;
  background: #2196F3;
  color: white;
  touch-action: none;
  user-select: none;
  -webkit-user-select: none;
}

button:active {
  background: #0b5394;
}

.stop {
  background: #e53935;
}

</style>
</head>

<body>

<h2>ESP32 CAR CONTROL</h2>

<div class="status" id="status">
Connected to ESP32
</div>

<div class="controls">

  <div></div>

  <button
    onpointerdown="start(event, 'F')"
    onpointerup="stop()"
    onpointerleave="stop()"
    onpointercancel="stop()">
    UP
  </button>

  <div></div>

  <button
    onpointerdown="start(event, 'L')"
    onpointerup="stop()"
    onpointerleave="stop()"
    onpointercancel="stop()">
    LEFT
  </button>

  <button class="stop" onclick="stop()">
    STOP
  </button>

  <button
    onpointerdown="start(event, 'R')"
    onpointerup="stop()"
    onpointerleave="stop()"
    onpointercancel="stop()">
    RIGHT
  </button>

  <div></div>

  <button
    onpointerdown="start(event, 'B')"
    onpointerup="stop()"
    onpointerleave="stop()"
    onpointercancel="stop()">
    DOWN
  </button>

  <div></div>

</div>

<script>

let activeCommand = null;

function sendCommand(cmd) {

  fetch('/control?cmd=' + cmd)
    .then(response => {
      if (!response.ok) {
        throw new Error("Command failed");
      }

      return response.text();
    })
    .then(data => {
      document.getElementById("status").innerText =
        "Command: " + cmd;
    })
    .catch(error => {
      document.getElementById("status").innerText =
        "Connection error";
    });
}

function start(event, cmd) {

  event.preventDefault();

  if (activeCommand === cmd) return;

  activeCommand = cmd;

  sendCommand(cmd);
}

function stop() {

  if (activeCommand === null) return;

  activeCommand = null;

  sendCommand('S');
}

// Handle pointer release outside the button
document.addEventListener('pointerup', stop);
document.addEventListener('pointercancel', stop);

</script>

</body>
</html>
)rawliteral";

    server.send(200, "text/html", html);
  });

  // Motor command endpoint
  server.on("/control", HTTP_GET, handleControl);

  server.begin();

  Serial.println("Web Server Started!");
  Serial.println("Open: http://192.168.4.1");
}

// ===============================
// HANDLE COMMAND
// ===============================
void handleControl() {

  if (!server.hasArg("cmd")) {
    server.send(400, "text/plain", "Missing command");
    return;
  }

  String cmd = server.arg("cmd");

  Serial.println("------------------------");
  Serial.print("Received command: ");
  Serial.println(cmd);

  if (cmd == "F") {
    Serial.println("ACTION: FORWARD");
    forward();
  } else if (cmd == "B") {
    Serial.println("ACTION: BACKWARD");
    backward();
  } else if (cmd == "L") {
    Serial.println("ACTION: LEFT");
    turnLeft();
  } else if (cmd == "R") {
    Serial.println("ACTION: RIGHT");
    turnRight();
  } else if (cmd == "S") {
    Serial.println("ACTION: STOP");
    stopCar();
  } else {
    Serial.println("UNKNOWN COMMAND");
    server.send(400, "text/plain", "Unknown command");
    return;
  }

  server.send(200, "text/plain", "OK");
}

// ===============================
// MOTOR FUNCTIONS
// ===============================

void forward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void backward() {



  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnLeft() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void stopCar() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

// ===============================
// MAIN LOOP
// ===============================
void loop() {

  server.handleClient();
}
