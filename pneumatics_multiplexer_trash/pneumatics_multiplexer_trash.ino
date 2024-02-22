// setup 1 analog input pin, 4 digital output pins

#define inputPin 6
#define pneumatics1 2
#define pneumatics2 3
#define pneumatics3 4
#define pneumatics4 5




void setup() {
  delay(6000);
  digitalWrite(pneumatics1, LOW);
  digitalWrite(pneumatics2, LOW);
  digitalWrite(pneumatics3, LOW);
  digitalWrite(pneumatics4, LOW);
  // put your setup code here, to run once:
  pinMode(inputPin, INPUT);
  pinMode(pneumatics1, OUTPUT);
  pinMode(pneumatics2, OUTPUT);
  pinMode(pneumatics3, OUTPUT);
  pinMode(pneumatics4, OUTPUT);
  Serial.begin(9600);

}

int in_program = 0;
void loop() { 

  delay(1);
  double v = pulseIn(inputPin, HIGH);
  if(v > 3000) {
    Serial.println("nope");
    return;
  }
  double analog_value = (v - 1475.0) * (127 - 0) / (2016.0 - 1475.0) + 4.75;
/*
  Serial.print("analog value: " );
  Serial.print(analog_value);
  Serial.print(" | v: ");
  Serial.print(v);
  Serial.print("\n");
  */
  //return;
  bool p1 = false;
  bool p2 = false;
  bool p3 = false;
  bool p4 = false;
  //Serial.print("analog value: ");
  //Serial.print(analog_value);
  //Serial.println(" | end");
  //return;
  if(analog_value > 63.5) {
    digitalWrite(pneumatics1, HIGH);
    p1=true;
    analog_value -= 63.5;
  } else {
    digitalWrite(pneumatics1, LOW);
  }

  if(analog_value > 31.75) {
    digitalWrite(pneumatics2, HIGH);
    p2=true;
    analog_value -= 31.75;
  } else {
    digitalWrite(pneumatics2, LOW);
  }

  if(analog_value > 15.875) {
    digitalWrite(pneumatics3, HIGH);
    p3=true;
    analog_value -= 15.875;
  } else {
    digitalWrite(pneumatics3, LOW);
  }

  if(analog_value > 7.9375) {
    digitalWrite(pneumatics4, HIGH);
    p4=true;
    analog_value -= 7.9375;
  } else {
    digitalWrite(pneumatics4, LOW);
  }

  Serial.print(p1 ? "H|" : "L|");
  Serial.print(p2 ? "H|" : "L|");
  Serial.print(p3 ? "H|" : "L|");
  Serial.println(p4 ? "H" : "L");
  
}
