#define Trig_pin 2
#define Echo_pin 3

void setup() {
  // put your setup code here, to run once:
  pinMode(Trig_pin, OUTPUT);
  pinMode(Echo_pin, INPUT);
  Serial.begin(9600);
}

void loop() {
  // Phát xung Trigger
  digitalWrite(Trig_pin, LOW);
  delayMicroseconds(2);

  digitalWrite(Trig_pin, HIGH);
  delayMicroseconds(10);

  digitalWrite(Trig_pin, LOW);

  // Đọc thời gian Echo
  unsigned long duration = pulseIn(Echo_pin, HIGH);

  // Tính khoảng cách (cm)
  float distance = duration * 0.0343 / 2;

  // In kết quả Serial
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  delay(500);
}
