void setup() {
  Serial.begin(9600);
  // set pin 12 to output
  pinMode(18, OUTPUT);
}

void loop() {
  // every second alternate the state of pin 12
  digitalWrite(18, HIGH);
  delay(1000);
  digitalWrite(18, LOW);
  delay(1000);
}
