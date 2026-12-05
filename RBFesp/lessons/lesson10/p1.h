#pragma once
#include "RemoteCore.h"

// Program 1 (Lecția 10): Test Diagnostic Tracțiune Autonomă pe Banc
void p1() {
  monitor.println(">>> P1: Start Test Motoare TB6612FNG <<<");

  monitor.println("1. Înainte (1.5 secunde)");
  moveForward(180);
  delay(1500);

  stopMotors();
  delay(500);

  monitor.println("2. Înapoi (1.5 secunde)");
  moveBackward(180);
  delay(1500);

  stopMotors();
  delay(500);

  monitor.println("3. Rotire Stânga (0.8 secunde)");
  turnLeft(180);
  delay(800);

  stopMotors();
  delay(500);

  monitor.println("4. Rotire Dreapta (0.8 secunde)");
  turnRight(180);
  delay(800);

  stopMotors();
  monitor.println(">>> P1: Test Diagnostic Complet! <<<");
}
