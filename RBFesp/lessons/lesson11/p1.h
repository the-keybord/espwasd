#pragma once
#include "RemoteCore.h"

// Program 1 (Lecția 11): Sprint Racing - Calibrare Viteză Maximă pe Punctaj
void p1() {
  monitor.println(">>> P1: Sprint Racing Test <<<");

  monitor.println("Accelerare la 255 (Full Speed)...");
  moveForward(255);
  delay(2000);

  monitor.println("Frana de urgenta!");
  stopMotors();
  delay(500);

  monitor.println("Retragere rapida...");
  moveBackward(255);
  delay(1000);

  stopMotors();
  monitor.println(">>> P1: Sprint Test Finalizat! <<<");
}
