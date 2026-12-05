#pragma once
#include "RemoteCore.h"

// Program 1: Test Autonom Direct Motoare CTM
void p1() {
  monitor.println(">>> P1: Start Test Autonom Motoare CTM <<<");

  // Înainte 2 secunde
  digitalWrite(27, LOW);
  digitalWrite(26, HIGH);
  analogWrite(14, 200);

  digitalWrite(25, LOW);
  digitalWrite(33, HIGH);
  analogWrite(32, 200);
  delay(2000);

  // Stop 0.5s
  analogWrite(14, 0);
  analogWrite(32, 0);
  digitalWrite(27, LOW);
  digitalWrite(26, LOW);
  digitalWrite(25, LOW);
  digitalWrite(33, LOW);
  delay(500);

  // Înapoi 1.5 secunde
  digitalWrite(27, HIGH);
  digitalWrite(26, LOW);
  analogWrite(14, 200);

  digitalWrite(25, HIGH);
  digitalWrite(33, LOW);
  analogWrite(32, 200);
  delay(1500);

  // Stop final
  analogWrite(14, 0);
  analogWrite(32, 0);
  digitalWrite(27, LOW);
  digitalWrite(26, LOW);
  digitalWrite(25, LOW);
  digitalWrite(33, LOW);

  monitor.println(">>> P1: Test Autonom CTM Finalizat! <<<");
}
