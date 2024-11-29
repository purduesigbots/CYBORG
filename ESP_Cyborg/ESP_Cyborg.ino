#include <WireCrc.h>
#include <WirePacker.h>
#include <WireSlave.h>
#include <WireSlaveRequest.h>
#include <WireUnpacker.h>

#include <SparkFun_Qwiic_OTOS_Arduino_Library.h>
#include <sfeQwiicOtos.h>

#include <Wire.h>

#define I2C_SDA 21
#define I2C_SCL 22
#define I2C_COMMS Wire

#define LED 2


inline QwiicOTOS sparkfun_odom;

inline sfe_otos_pose2d_t pos;
inline sfe_otos_pose2d_t vel;
inline sfe_otos_pose2d_t acc;

sfe_otos_pose2d_t offset = {0, 0, 45};

void sparkfun_update() {
  sparkfun_odom.getPosition(pos);
  sparkfun_odom.getVelocity(vel);
  sparkfun_odom.getAcceleration(acc);
}

void calibrate_sparkfun_imu() {
  sparkfun_odom.calibrateImu();
  sparkfun_odom.resetTracking();
  sparkfun_odom.setOffset(offset);
}

void write_sparkfun_data() {
  char buf[12];
  float pos_arr[3] = {pos.x, pos.y, pos.h};
  memcpy(buf, &pos_arr, 12);//12
  Serial.write(buf);
  // float x, y, h;
  // memcpy(&x, buf, 4);
  // memcpy(&y, buf + 4, 4);
  // memcpy(&h, buf + 8, 4);
  // Serial.print(x);
  // Serial.print(y);
  // Serial.println(h);
}


void setup() {
  Serial.begin(115200);
  I2C_COMMS.begin(I2C_SDA, I2C_SCL);

  sparkfun_odom.begin(I2C_COMMS);

  pinMode(LED, OUTPUT);
}

void loop() {
  if(Serial.available() > 0) {
    char read_byte = Serial.read();
    if(read_byte == 0x21) {
      calibrate_sparkfun_imu();
    }
  }
  sparkfun_update();
  Serial.write(0x0a);
  Serial.write(0x05);
  write_sparkfun_data();
  Serial.write(0x04);
  Serial.write(0x00); // null terminate
  Serial.flush();
}
