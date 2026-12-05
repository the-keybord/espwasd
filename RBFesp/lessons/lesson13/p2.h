#pragma once
#include "RemoteCore.h"

extern volatile bool stopProgramRequested;

// ==============================================================
//  PROGRAM 2 (p2) - Test Diagnostic Senzori (Pini 34, 35)
// ==============================================================
//  Afișează valorile (0 sau 4000) în timp real la fiecare 250ms pe ecran.
//  Observați ce valoare apare pe NEGRU și ce valoare apare pe ALB!
// ==============================================================

void p2() {
  monitor.println("========================================");
  monitor.println(">>> P2: TEST DIAGNOSTIC SENZORI IR <<<");
  monitor.println("Pini: GPIO 34 (Stanga) & GPIO 35 (Dreapta)");
  monitor.println("Miscati robotul peste NEGRU si ALB!");
  monitor.println("Apasati orice tasta pentru a opri testul.");
  monitor.println("========================================");

  stopMotors();

  unsigned long startTime = millis();

  // Rulează timp de 45 secunde sau până la oprire
  while (!stopProgramRequested && (millis() - startTime < 45000)) {
    int valLeft  = analogRead(PIN_LINE_LEFT);  // 34
    int valRight = analogRead(PIN_LINE_RIGHT); // 35

    String stateL = (valLeft > 2000) ? "4000 (HIGH)" : "0 (LOW)   ";
    String stateR = (valRight > 2000) ? "4000 (HIGH)" : "0 (LOW)   ";

    String msg = "Senzori -> Stanga(34): " + stateL + " | Dreapta(35): " + stateR;

    monitor.println(msg);
    delay(250);
  }

  monitor.println(">>> P2: Test Diagnostic Incheiat! <<<");
}
