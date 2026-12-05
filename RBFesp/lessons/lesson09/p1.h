#pragma once
#include "RemoteCore.h"

// Program 1 (Lecția 09): Melodie Automată
void p1() {
  monitor.println(">>> Autonom P1: Cantec demonstrativ <<<");
  int notes[] = {262, 294, 330, 262}; // Do - Re - Mi - Do
  for (int i = 0; i < 4; i++) {
    tone(23, notes[i]);
    delay(300);
    noTone(23);
    delay(50);
  }
}
