#pragma once
#include <Arduino.h>
#include "pindefinitions.h"
#define START_CHAR 0x41
#define MAX_DATA_LEN 16
#define ACK_CODE 0x01
#define NACK_INVALID_CMD 0x02
#define NACK_INVALID_DATALEN 0x03


typedef struct HandshakeCallback {
  void (*function)(uint8_t* data, int datalen);
} HandshakeCallback_s_t;

typedef struct HandshakeProtocol {
  char cmd;
  HandshakeCallback_s_t callback;
  uint8_t datalen;
} HandshakeProtocol_s_t;

#define COMMANDS_LEN 1

#define MODE_RECEIVE  LOW
#define MODE_TRANSMIT HIGH

void setMode(int mode) {
  digitalWrite(BRAIN_SERIAL_DIR, mode);
  delayMicroseconds(10);
}

//void callbacktest(uint8_t* data, int datalen) {
//      Serial.println("hi");
//      delay(2);
//      setMode(MODE_TRANSMIT);
//      BRAIN_SERIAL.write("hi");
//      BRAIN_SERIAL.flush();
//
//}
HandshakeProtocol_s_t commands[COMMANDS_LEN] = {
  {
    0x99, 
    [](uint8_t* data, int datalen){
        Serial.println("hi");
        delay(2);
        setMode(MODE_TRANSMIT);
        BRAIN_SERIAL.write("hi");
        BRAIN_SERIAL.flush();
        },
    5
  }
};