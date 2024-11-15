#pragma once
#include <Arduino.h>
#include "pindefinitions.h"
#include <SparkFun_Qwiic_OTOS_Arduino_Library.h>
#include <sfeQwiicOtos.h>

inline sfe_otos_pose2d_t pos;
inline sfe_otos_pose2d_t vel;
inline sfe_otos_pose2d_t acc;

extern QwiicOTOS sparkfun_odom;

void sparkfun_update() {
  sparkfun_odom.getPosition(pos);
  sparkfun_odom.getVelocity(vel);
  sparkfun_odom.getAcceleration(acc);
}

void calibrate_sparkfun_imu() {
  sparkfun_odom.calibrateImu();
  sparkfun_odom.resetTracking();
  // sparlfun_odom.setLinearScalar(1);
  // sparlfun_odom.setAngularScalar(1);
}
