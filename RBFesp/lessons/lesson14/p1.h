#pragma once
#include "RemoteCore.h"

// Motor A pins
const int IN1  = 32;
const int IN2  = 33;
const int PWMA = 25;

// Motor B pins
const int IN3  = 14;
const int IN4  = 27;
const int PWMB = 26;

// Converts two motor speeds (-255 to 255) into direction & PWM signals
void move(int speed_a, int speed_b) {
  speed_a = constrain(speed_a, -255, 255);
  speed_b = constrain(speed_b, -255, 255);
  // Motor A
  if (speed_a > 0) {
    digitalWrite(IN1, HIGH);digitalWrite(IN2, LOW);analogWrite(PWMA, speed_a);
  } else if (speed_a < 0) {
    digitalWrite(IN1, LOW);digitalWrite(IN2, HIGH);analogWrite(PWMA, -speed_a);
  } else {
    digitalWrite(IN1, LOW);digitalWrite(IN2, LOW);analogWrite(PWMA, 0);
  }
  // Motor B
  if (speed_b > 0) {
    digitalWrite(IN3, HIGH);digitalWrite(IN4, LOW);analogWrite(PWMB, speed_b);
  } else if (speed_b < 0) {
    digitalWrite(IN3, LOW);digitalWrite(IN4, HIGH);analogWrite(PWMB, -speed_b);
  } else {digitalWrite(IN3, LOW);digitalWrite(IN4, LOW);analogWrite(PWMB, 0);
  }
}

void p1() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(PWMA, OUTPUT);

  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(PWMB, OUTPUT);

  move(0, 0);
  pinMode(4,INPUT)

  while(1)
  {
    if (digitalRead(4)==0)
    {
      move(200,200);
    }
    else
    {
      move(0,0);
    }
  }
}






