// include our pin definitions
#include "pindefinitions.h"
#include "comms.h"
// include WIRE for I2C
#include <Wire.h>



void setup() {
  // setup brain serial
  BRAIN_SERIAL.begin(115200);
  pinMode(BRAIN_SERIAL_DIR, OUTPUT);
  setMode(MODE_RECEIVE);

  // setup odom serial
  ODOM_SERIAL.begin(115200);
  pinMode(ENCODER_1_A, INPUT);
  pinMode(ENCODER_1_B, INPUT);
  pinMode(ENCODER_2_A, INPUT);
  pinMode(ENCODER_2_B, INPUT);
  pinMode(ENCODER_3_A, INPUT);
  pinMode(ENCODER_3_B, INPUT);

  pinMode(SOLENOID_1, OUTPUT);
  pinMode(SOLENOID_2, OUTPUT);
  pinMode(SOLENOID_3, OUTPUT);
  pinMode(SOLENOID_4, OUTPUT);

  // make a generic UART on pins 14/15
  GEN_UART1.begin(115200);
  // make a generic UART on pins 20/21
  GEN_UART2.begin(115200);

  IMU_COMMS.begin();

  pinMode(LED_1, OUTPUT);
  pinMode(LED_2, OUTPUT);
  

}

char waitReadChar(int timeout=0, float interval=2) {
  double tm = 0;
  while(BRAIN_SERIAL.available() == 0 && ((timeout && (interval)*(tm++) < timeout) || !timeout)) {
    delay(1);
  }
  return BRAIN_SERIAL.read();
}

void sendChar(char c) {
  // set the direction to transmit (HIGH)
  setMode(MODE_TRANSMIT);
  //delayMicroseconds(2);
  BRAIN_SERIAL.write(c);
  BRAIN_SERIAL.flush();
  // set the direction to receive (LOW)
  setMode(MODE_RECEIVE);
  //delayMicroseconds(1);
}



uint8_t DATABUFFER[MAX_DATA_LEN];

void loop() {

/*
  if(BRAIN_SERIAL.available() <= 0) {
    return;
  }
  uint8_t ch = BRAIN_SERIAL.read();
  Serial.println(ch, HEX);
  return;
  
  */
  setMode(MODE_RECEIVE);
  Serial.println("WAITING FOR DATA");
  char startr = waitReadChar();
  Serial.print(startr, HEX);
  Serial.println();
  if (startr != START_CHAR) return;
  Serial.println("GOOD START BYTE");

  char cmd = waitReadChar();
  char receivedDatalen = waitReadChar();
  Serial.println(cmd, HEX);
  Serial.println(receivedDatalen, HEX);
  HandshakeProtocol_s_t *handshake = NULL;
  for(int i = 0; i < COMMANDS_LEN; i++) {
    if (commands[i].cmd == cmd) {
      handshake = &commands[i];
      break;
    }
  }

  if(handshake == NULL) {
    Serial.println("BAD CMD");
    sendChar(NACK_INVALID_CMD);
  } else if (receivedDatalen != handshake->datalen) {
    
    Serial.println("BAD LENGTH");
    sendChar(NACK_INVALID_DATALEN);
  } else {
    
    Serial.println("GOOD CMD");
    sendChar(ACK_CODE);
  }


  

  Serial.println("----------");
  for(int i = 0; i < handshake->datalen; i++) {
    DATABUFFER[i] = waitReadChar();
    Serial.print(DATABUFFER[i]);
  }
  Serial.println();

  handshake->callback.function(DATABUFFER, handshake->datalen);
}
