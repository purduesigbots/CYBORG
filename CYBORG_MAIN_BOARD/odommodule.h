#include "pindefinitions.h"
#pragma once

static union {
    uint8_t date[24];
    float ActVal[6];
} posture;
  
static float pos_x=0;
static float pos_y=0;
static float zangle=0;
static float xangle=0;
static float yangle=0;
static float w_z=0;

struct posture_t {
  uint8_t date[24];
  float ActVal[6];
};

static uint8_t count=0;
static uint8_t i=0;

void updateodommodule() {
  // print current X | Y | heading
  /*
  Serial.print("X: ");
  Serial.print(pos_x);
  Serial.print(" | Y: ");
  Serial.print(pos_y);
  Serial.print(" | Heading: ");
  Serial.println(zangle);
  //*/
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
}
