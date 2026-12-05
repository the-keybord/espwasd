#pragma once
#include "RemoteCore.h"

// Program 2 (Lecția 12): Sumo Maneuver - Spin & Ram
void p2() {
  monitor.println(">>> P2: Sumo Attack Maneuver <<<");

  // Rotație rapidă pentru scanare/derutare
  monitor.println("Sumo Spin (Rotire 360)...");
  turnRight(240);
  delay(700);

  stopMotors();
  delay(200);

  // Atac frontal în forță
  monitor.println("Atac in forta!");
  moveForward(255);
  delay(1200);

  stopMotors();
  monitor.println(">>> P2: Manevra Sumo Finalizata! <<<");
}
