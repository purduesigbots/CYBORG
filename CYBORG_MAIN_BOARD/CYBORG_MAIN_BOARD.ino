// include our pin definitions
#include "pindefinitions.h"
#include "comms.h"

// #include "odommodule.h"
#include "sparkfun_odom.hpp"

#include <SparkFun_Qwiic_OTOS_Arduino_Library.h>
#include <sfeQwiicOtos.h>

// include WIRE for I2C
#include <Wire.h>

inline QwiicOTOS sparkfun_odom;

void setup() {
  // setup brain serial
  BRAIN_SERIAL.begin(115200);
  pinMode(BRAIN_SERIAL_DIR, OUTPUT);
  setMode(MODE_RECEIVE);

  // setup odom serial
  // ODOM_SERIAL.begin(115200);
  // pinMode(ENCODER_1_A, INPUT);
  // pinMode(ENCODER_1_B, INPUT);
  // pinMode(ENCODER_2_A, INPUT);
  // pinMode(ENCODER_2_B, INPUT);
  // pinMode(ENCODER_3_A, INPUT);
  // pinMode(ENCODER_3_B, INPUT);

  // pinMode(SOLENOID_1, OUTPUT);
  // pinMode(SOLENOID_2, OUTPUT);
  // pinMode(SOLENOID_3, OUTPUT);
  // pinMode(SOLENOID_4, OUTPUT);

  // make a generic UART on pins 14/15
  // GEN_UART1.begin(115200);
  // make a generic UART on pins 20/21
  // GEN_UART2.begin(115200);

  I2C_COMMS.begin();

  sparkfun_odom.begin(I2C_COMMS);
  // calibrate_sparkfun_imu();

  // pinMode(LED_1, OUTPUT);
  // pinMode(LED_2, OUTPUT);
}

char waitReadChar(int timeout=0, float interval=2) {
  double tm = 0;
  while(BRAIN_SERIAL.available() == 0 && ((timeout && (interval)*(tm++) < timeout) || !timeout)) {
    delay(1);
  }
  return BRAIN_SERIAL.read();
}

void loop() {

  updatereadmessage();
  // updateodommodule();
  sparkfun_update();
//updateodomsensors(); IMPLEMENT LATER
//updateuart1(); IMPLEMENT LATER
//updateuart2(); IMPLEMENT LATER
//updateled(); IMPLEMENT LATER
}
