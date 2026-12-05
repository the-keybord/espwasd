#pragma once
#include "RemoteCore.h"

// Program 2 (Lecția 10): Traseu Pătrat (Square Maneuver)
void p2() {
  monitor.println(">>> P2: Manevră Pătrat <<<");
  for (int latura = 1; latura <= 4; latura++) {
    monitor.print("Latura ", latura);
    moveForward(200);
    delay(1000);

    stopMotors();
    delay(200);

    turnRight(200);
    delay(500);

    stopMotors();
    delay(200);
  }
  monitor.println(">>> P2: Manevră Pătrat Finalizată! <<<");
}
