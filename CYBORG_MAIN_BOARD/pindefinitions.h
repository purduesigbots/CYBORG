// pins 0/1 are UART with V5 Brain
#pragma once
#include <SoftwareSerial.h>
#include <Wire.h>

// SoftwareSerial Serial1(0, 1);
#define BRAIN_SERIAL Serial

// pins 2-6 & 9 are encoder pins A/B
// #define ENCODER_1_A 2
// #define ENCODER_1_B 3
// #define ENCODER_2_A 4
// #define ENCODER_2_B 5
// #define ENCODER_3_A 6
// #define ENCODER_3_B 9

// pin 7 receives from ODOM module
// pin 8 sends to ODOM module
// #define ODOM_RX 7
// #define ODOM_TX 8

// #define ODOM_SERIAL Serial2


// pin 10 is unused

// Solenoid pins: 12 11 18 19
// #define SOLENOID_1 12
// #define SOLENOID_2 11
// #define SOLENOID_3 18
// #define SOLENOID_4 19

// generic UART2 is on 14/15
// #define UART2_TX 14
// #define UART2_RX 15
// #define GEN_UART2 Serial3

// generic UART1 is on 20/21
// #define UART1_TX 20
// #define UART1_RX 21
// #define GEN_UART1 Serial5


// pins 16-17 are SCL/SDA for the IMU
#define I2C_SCL 19
#define I2C_SDA 18
#define I2C_COMMS Wire


// led pins on 13 and 22
// #define LED_1 13
// #define LED_2 22

// pin 23 is for the direction pin on the MAX 3485 chip.
// when it is low, we are transmitting, when it is high, we are receiving

#define BRAIN_SERIAL_DIR 23

