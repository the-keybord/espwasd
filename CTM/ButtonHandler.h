#pragma once
#include "RemoteCore.h"
#include <ESP32Servo.h>

// ==============================================================
//  CTM - Control Direct Motoare DC & Servomotor
// ==============================================================
//  Pini:
//  - ENA: 14  |  IN1: 27  |  IN2: 26
//  - ENB: 32  |  IN3: 25  |  IN4: 33
//  - SERVO: 13 (0° - 180°)
// ==============================================================

const int PIN_ENA = 14;
const int PIN_IN1 = 27;
const int PIN_IN2 = 26;

const int PIN_IN3 = 25;
const int PIN_IN4 = 33;
const int PIN_ENB = 32;

const int PIN_SERVO = 13;
Servo s1;

const int SPEED = 200;

void userSetup() {
  pinMode(PIN_ENA, OUTPUT);
  pinMode(PIN_IN1, OUTPUT);
  pinMode(PIN_IN2, OUTPUT);
  pinMode(PIN_IN3, OUTPUT);
  pinMode(PIN_IN4, OUTPUT);
  pinMode(PIN_ENB, OUTPUT);

  // Oprire motoare la pornire
  analogWrite(PIN_ENA, 0);
  analogWrite(PIN_ENB, 0);
  digitalWrite(PIN_IN1, LOW);
  digitalWrite(PIN_IN2, LOW);
  digitalWrite(PIN_IN3, LOW);
  digitalWrite(PIN_IN4, LOW);

  // Inițializare servo pe pinul 13
  s1.attach(PIN_SERVO);
  s1.write(90); // 90 = STOP pentru servo continuu

  monitor.println("CTM Ready! WASD + Servo (E: 0°, R: 180° | C/V: Continuu)");
}

void onButton(KeyEvent event) {
  // --- INAINTE (W) ---
  if (event.key == 'W') {
    if (event.pressed) {
      digitalWrite(PIN_IN1, LOW);
      digitalWrite(PIN_IN2, HIGH);
      analogWrite(PIN_ENA, SPEED);

      digitalWrite(PIN_IN3, LOW);
      digitalWrite(PIN_IN4, HIGH);
      analogWrite(PIN_ENB, SPEED);

      monitor.println("▲ INAINTE");
    } else {
      analogWrite(PIN_ENA, 0);
      analogWrite(PIN_ENB, 0);
      digitalWrite(PIN_IN1, LOW);
      digitalWrite(PIN_IN2, LOW);
      digitalWrite(PIN_IN3, LOW);
      digitalWrite(PIN_IN4, LOW);

      monitor.println("■ STOP");
    }
  }

  // --- INAPOI (S) ---
  else if (event.key == 'S') {
    if (event.pressed) {
      digitalWrite(PIN_IN1, HIGH);
      digitalWrite(PIN_IN2, LOW);
      analogWrite(PIN_ENA, SPEED);

      digitalWrite(PIN_IN3, HIGH);
      digitalWrite(PIN_IN4, LOW);
      analogWrite(PIN_ENB, SPEED);

      monitor.println("▼ INAPOI");
    } else {
      analogWrite(PIN_ENA, 0);
      analogWrite(PIN_ENB, 0);
      digitalWrite(PIN_IN1, LOW);
      digitalWrite(PIN_IN2, LOW);
      digitalWrite(PIN_IN3, LOW);
      digitalWrite(PIN_IN4, LOW);

      monitor.println("■ STOP");
    }
  }

  // --- ROTIRE STANGA (A) ---
  else if (event.key == 'A') {
    if (event.pressed) {
      digitalWrite(PIN_IN1, HIGH);
      digitalWrite(PIN_IN2, LOW);
      analogWrite(PIN_ENA, SPEED);

      digitalWrite(PIN_IN3, LOW);
      digitalWrite(PIN_IN4, HIGH);
      analogWrite(PIN_ENB, SPEED);

      monitor.println("◄ STANGA");
    } else {
      analogWrite(PIN_ENA, 0);
      analogWrite(PIN_ENB, 0);
      digitalWrite(PIN_IN1, LOW);
      digitalWrite(PIN_IN2, LOW);
      digitalWrite(PIN_IN3, LOW);
      digitalWrite(PIN_IN4, LOW);

      monitor.println("■ STOP");
    }
  }

  // --- ROTIRE DREAPTA (D) ---
  else if (event.key == 'D') {
    if (event.pressed) {
      digitalWrite(PIN_IN1, LOW);
      digitalWrite(PIN_IN2, HIGH);
      analogWrite(PIN_ENA, SPEED);

      digitalWrite(PIN_IN3, HIGH);
      digitalWrite(PIN_IN4, LOW);
      analogWrite(PIN_ENB, SPEED);

      monitor.println("► DREAPTA");
    } else {
      analogWrite(PIN_ENA, 0);
      analogWrite(PIN_ENB, 0);
      digitalWrite(PIN_IN1, LOW);
      digitalWrite(PIN_IN2, LOW);
      digitalWrite(PIN_IN3, LOW);
      digitalWrite(PIN_IN4, LOW);

      monitor.println("■ STOP");
    }
  }

  // --- SERVO 0 GRADE (E) ---
  else if (event.key == 'E') {
    if (event.pressed) {
      s1.write(0);
      monitor.println("Servo: 0° [E]");
    }
  }

  // --- SERVO 180 GRADE (R) ---
  else if (event.key == 'R') {
    if (event.pressed) {
      s1.write(180);
      monitor.println("Servo: 180° [R]");
    }
  }

  // --- SERVO CONTINUU (C & V) ---
  else if (event.key == 'C') {
    if (event.pressed) {
      s1.write(0); // Rotație continuă înainte / CCW
      monitor.println("Servo Continuu: << [C]");
    } else {
      s1.write(90); // Stop la eliberare (90 = neutru / oprire)
      monitor.println("Servo Continuu: STOP");
    }
  }
  else if (event.key == 'V') {
    if (event.pressed) {
      s1.write(180); // Rotație continuă înapoi / CW
      monitor.println("Servo Continuu: >> [V]");
    } else {
      s1.write(90); // Stop la eliberare (90 = neutru / oprire)
      monitor.println("Servo Continuu: STOP");
    }
  }
}
