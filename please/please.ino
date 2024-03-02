
// we have a UART port on teensy 4.0 pins 7 and 8 communicating to a MAX3232 chip (TTL)

// initialize the serial port

#include <Arduino.h>
#include <SoftwareSerial.h>

// create a software serial port
void setup() {
  // setup communication to laptop
  Serial.begin(115200);

  // pins 7 and 8 are the RX and TX, which is Serial2
  // we are using MAX3232 TTL, which is at a baud rate of 9600
  Serial2.begin(115200);

  // setup communication to the other microcontroller
  //Serial1.begin(9600); // this is on pins 0 and 1, labeled RX and TX on the arduino
  pinMode(11, OUTPUT);

}


void rs485write(uint8_t byte) {
  // we need a second digital pin that is the opposite of the TX pin
  // how can we ensure that a pin is the opposite of another pin?
  // we can use the NOT operator to invert the value of a pin

  // we also need to clear the rx buffer, as the tx and rx pins are connected

  // write the byte to serial port
  //Serial1.write(byte);
  // invert the value of the second pin
  digitalWrite(11, !digitalRead(11));

}

uint8_t a2counter = 0;

static union
  {
    uint8_t date[24];
    float ActVal[6];
  }posture;
  
float pos_x=0;
float pos_y=0;
float zangle=0;
float xangle=0;
float yangle=0;
float w_z=0;

struct posture_t {
  uint8_t date[24];
  float ActVal[6];
};

static uint8_t count=0;
static uint8_t i=0;

int bigreset = 0;
void loop() {
  delayMicroseconds(100);

  // if there is "ZERO" in the Serial read buffer, send the command Serial2.print("ACT0");

  if(Serial.available() > 0) {
    char c = Serial.read();
    if(c == '0') {
      
      Serial.print("Resetting");
      for(int i=0; i<10; i++) {
      Serial2.print("ACT0");
      delay(1);
      }
      return;
    }
  }

  //Serial2.print("ACT0");
  //delay(10);
  //return;
  if(bigreset) {
    delay(10000);
    Serial2.print("ACTR");

    while(true) {
      if(Serial2.available() > 0) {
        Serial.println(Serial2.read(), HEX);
      }
    }
  }

  if(Serial2.available()<=0) {
    return;
  }
  
  uint8_t ch = Serial2.read();
  
  switch(count)
  {
    case 0:
      if(ch==0x0d){
        count++;
        //Serial.print("\n0!");
      } else
        count=0;
      break;
    case 1:
      if(ch==0x0a)
      {
        i=0;
        count++;
        ///Serial.print("-1!");
      }
      else if(ch==0x0d);
      else
        count=0;
      break;
    case 2:
      posture.date[i]=ch;
      i++;
      if(i>=24)
      {
        i=0;
        count++;
      }
      break;
    case 3:
      if(ch==0x0a){
        count++;
        //Serial.print("-2!");
      } else
        count=0;
      break;
    case 4:
      if(ch==0x0d)
      {
        zangle=posture.ActVal[0];
        xangle=posture.ActVal[1];
        yangle=posture.ActVal[2];
        pos_x=posture.ActVal[3];
        pos_y=posture.ActVal[4];
        w_z=posture.ActVal[5];
      }
      count=0;
      break;
    default:
      count=0;
    break;
  }

  Serial.print(pos_x);
  Serial.print(" | ");
  Serial.print(pos_y);
  Serial.print(" | ");
  Serial.println(zangle);
 

  return;


}
