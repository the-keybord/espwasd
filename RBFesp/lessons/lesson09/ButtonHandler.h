#pragma once
#include "RemoteCore.h"

// ==============================================================
//  RBFesp - Lectia 09: Pianul Wireless BLE cu Buzzer Pasiv
// ==============================================================
//  Hardware:
//  - Buzzer Pasiv conectat pe pinul GPIO 23 (+ la GPIO 23, - la GND)
// ==============================================================

const int PIN_BUZZER = 23;

// Frecventele notelor muzicale in Hz (Gama DO Major)
const int NOTA_DO  = 262; // C4
const int NOTA_RE  = 294; // D4
const int NOTA_MI  = 330; // E4
const int NOTA_FA  = 349; // F4
const int NOTA_SOL = 392; // G4
const int NOTA_LA  = 440; // A4
const int NOTA_SI  = 494; // B4
const int NOTA_DO2 = 523; // C5

void userSetup() {
  pinMode(PIN_BUZZER, OUTPUT);
  monitor.println("Lectia 09: Pian Wireless Buzzer (GPIO 23) Ready!");
}

void onButton(KeyEvent event) {
  // Clapa 1: Tasta W -> DO (262 Hz)
  if (event.key == 'W') {
    if (event.pressed) {
      tone(PIN_BUZZER, NOTA_DO);
      monitor.println("♪ Nota: DO (262 Hz)");
    } else {
      noTone(PIN_BUZZER);
    }
  }
  // Clapa 2: Tasta S -> RE / MI (320-330 Hz)
  else if (event.key == 'S') {
    if (event.pressed) {
      tone(PIN_BUZZER, 320);
      monitor.println("♪ Nota: MI (320 Hz)");
    } else {
      noTone(PIN_BUZZER);
    }
  }
  // Clapa 3: Tasta A -> Nota Inalta (650 Hz)
  else if (event.key == 'A') {
    if (event.pressed) {
      tone(PIN_BUZZER, 650);
      monitor.println("♪ Nota: 650 Hz");
    } else {
      noTone(PIN_BUZZER);
    }
  }
  // Clapa 4: Tasta D -> Nota Acuta (1500 Hz)
  else if (event.key == 'D') {
    if (event.pressed) {
      tone(PIN_BUZZER, 1500);
      monitor.println("♪ Nota: 1500 Hz");
    } else {
      noTone(PIN_BUZZER);
    }
  }
}
