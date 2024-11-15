#pragma once
#include <Arduino.h>
#include "pindefinitions.h"
#include "odommodule.h"
#include "sparkfun_odom.hpp"
#include <SparkFun_Qwiic_OTOS_Arduino_Library.h>
#include <sfeQwiicOtos.h>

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


#define MODE_RECEIVE  LOW
#define MODE_TRANSMIT HIGH

void setMode(int mode) {
  delayMicroseconds(2);
  digitalWrite(BRAIN_SERIAL_DIR, mode);
  delayMicroseconds(3);
}
void setModeFast(int mode) {
  digitalWrite(BRAIN_SERIAL_DIR, mode);
}

void Stract(char dest[], char src[], int len) {
  int i = 0, j = 0;
  while(dest[i] != '\0') i++;

  for(j = 0; j < len; j++) {
    dest[i++] = src[j];
  }
}



void completeSend() {

  while(Serial.availableForWrite() < 1536) {
    // delayNanoseconds(30);
    delayMicroseconds(1);
  }
}


void callbacktest(uint8_t* data, int datalen) {
      Serial.println("hi");
      setMode(MODE_TRANSMIT);
      BRAIN_SERIAL.write("hi");
      BRAIN_SERIAL.flush();
}

extern QwiicOTOS sparkfun_odom;

void sparkfun_calibrate_callback(uint8_t* dataIn, int datalen) {
  // Serial.println("imu calibrade cmd get");
  calibrate_sparkfun_imu();
}

void sparkfun_get_datas_callback(uint8_t* dataIn, int datalen) {
  // Serial.println("get data cmd get");
  char buf[36];
  Serial.printf("%f, %f, %f\n", pos.x, pos.y, pos.h);
  float pos_arr[3] = {pos.x, pos.y, pos.h};
  float vel_arr[3] = {vel.x, vel.y, vel.h};
  float acc_arr[3] = {acc.x, acc.y, acc.h};

  memcpy(buf, &pos_arr, 12);//12
  memcpy(buf + 12, &vel_arr, 12);//24
  memcpy(buf + 24, &acc_arr, 12);//36

  setMode(MODE_TRANSMIT);
  BRAIN_SERIAL.write(buf, 36);
  BRAIN_SERIAL.flush();
  // Serial.println("get data cmd flushed");
}


#define COMMANDS_LEN 6
HandshakeProtocol_s_t commands[COMMANDS_LEN] = {
  { // test command
    0x99,
    &callbacktest,
    5
  },
  {
    0x20,
    &sparkfun_calibrate_callback,
    0
  },
  {
    0x21,
    &sparkfun_get_datas_callback,
    0
  }
};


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


static int rxstate = 0;
static int rxdatacounter = 0;

static char startr;
static char cmd;
static char receivedDatalen;
static HandshakeProtocol_s_t *handshake = NULL;

uint8_t DATABUFFER[MAX_DATA_LEN];

void updatereadmessage() {
  //Serial.println(rxstate);
  char cchar;
  if(rxstate==3 && handshake != NULL && handshake->datalen==0) {

  } else if(BRAIN_SERIAL.available() <= 0) {
    //Serial.println("h");
    return;
  } else {
    cchar = BRAIN_SERIAL.read();
  }




  if(rxstate == 0) {
    char startr = cchar;
    // Serial.println(startr, HEX);
    if (startr != START_CHAR) {
      rxstate = 0;
      return;
    }
    rxstate++;
  } else if (rxstate == 1) {
    cmd = cchar;
    // Serial.println(cmd, HEX);
    rxstate++;
  } else if (rxstate == 2) {
    receivedDatalen = cchar;
    // Serial.println(receivedDatalen, HEX);
    for(int i = 0; i < COMMANDS_LEN; i++) {
      if (commands[i].cmd == cmd) {
        handshake = &commands[i];
        break;
      }
    }

    if(handshake == NULL) {
      // Serial.println("BAD CMD");
      sendChar(NACK_INVALID_CMD);
      rxstate = 0;
      return;
    } else if (receivedDatalen != handshake->datalen) {
      // Serial.println("BAD LENGTH");
      sendChar(NACK_INVALID_DATALEN);
      rxstate = 0;
      return;
    } else {
      // Serial.println("GOOD CMD");
      sendChar(ACK_CODE);
      rxstate++;
    }
  } else if (rxstate == 3) {
    if( rxdatacounter < handshake->datalen - 1) {
      DATABUFFER[rxdatacounter] = cchar;
      // Serial.println(cchar);
      rxdatacounter++;
    } else {
      if(handshake->datalen != 0) {
        DATABUFFER[rxdatacounter] = cchar;
        // Serial.println(cchar);
      }
      handshake->callback.function(DATABUFFER, handshake->datalen);
      setMode(MODE_RECEIVE);
      rxstate = 0;
      rxdatacounter = 0;
      startr = 0;
      cmd = 0;
      receivedDatalen = 0;
      handshake = NULL;
      for(int i=0; i<MAX_DATA_LEN; i++) {
        DATABUFFER[i]=0;
      }
      // Serial.println("FINISHED PROCESSING COMMAND");
    }
  }
}

