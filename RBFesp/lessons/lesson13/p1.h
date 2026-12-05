#pragma once
#include "RemoteCore.h"

// Variabilă externă definită în lesson13.ino pentru cererea de oprire
extern volatile bool stopProgramRequested;

// ==============================================================
//  PROGRAM 1 (p1) - Modul "Mers pe ALB - Evitare Bordură NEAGRĂ"
// ==============================================================
//  Funcționalitate:
//  - Robotul merge înainte cât timp suprafața este ALBĂ.
//  - În primele 3 secunde, așezați robotul pe suprafața ALBĂ.
//    Robotul măsoară valoarea de ALB (0 sau 4000).
//  - Când oricare senzor detectează BORDURA NEAGRĂ (sau marginea mesei):
//      1. Se oprește instant.
//      2. Dă cu spatele (moveBackward) pentru a reveni pe alb.
//      3. Se rotește către interiorul suprafeței albe.
//      4. Continuă mersul înainte pe alb.
//  - Se poate opri oricând apăsând din nou o tastă sau deconectând BLE.
// ==============================================================

void p1() {
  monitor.println("========================================");
  monitor.println(">>> P1: MERS PE ALB - EVITARE NEGRU <<<");
  monitor.println("Suprafata: ALBA | Bordura: NEAGRA");
  monitor.println("Senzori IR: GPIO 34 (Stg) & GPIO 35 (Dr)");
  monitor.println("========================================");
  monitor.println("Asezati robotul pe suprafata ALBA!");
  monitor.println("Calibrare automata nivel ALB...");

  long sumL = 0;
  long sumR = 0;
  const int SAMPLES = 3;

  for (int i = SAMPLES; i > 0; i--) {
    int l = analogRead(PIN_LINE_LEFT);
    int r = analogRead(PIN_LINE_RIGHT);
    sumL += l;
    sumR += r;

    monitor.print("Start in ");
    monitor.print(String(i));
    monitor.print("s | Citire pe ALB: Stg(34)=");
    monitor.print(l > 2000 ? "4000" : "0");
    monitor.print(" | Dr(35)=");
    monitor.println(r > 2000 ? "4000" : "0");
    delay(1000);
  }

  // Valoarea medie de pe ALB (pe care este așezat robotul acum)
  int whiteAvgL = sumL / SAMPLES;
  int whiteAvgR = sumR / SAMPLES;

  // Bordura NEAGRĂ este opusul nivelului de pe alb:
  // Dacă pe alb a citit ~4000 (> 2000), bordura neagră va fi ~0 (< 2000)
  // Dacă pe alb a citit ~0 (< 2000), bordura neagră va fi ~4000 (> 2000)
  bool blackIsLowL = (whiteAvgL > 2000);
  bool blackIsLowR = (whiteAvgR > 2000);

  monitor.println("----------------------------------------");
  monitor.print("Baza ALBA confirmata: Stg=");
  monitor.print(whiteAvgL > 2000 ? "4000" : "0");
  monitor.print(" | Dr=");
  monitor.println(whiteAvgR > 2000 ? "4000" : "0");

  monitor.print("Tinta BORDURA NEAGRA: Stg=");
  monitor.print(blackIsLowL ? "0 (LOW)" : "4000 (HIGH)");
  monitor.print(" | Dr=");
  monitor.println(blackIsLowR ? "0 (LOW)" : "4000 (HIGH)");
  monitor.println("----------------------------------------");

  monitor.println("🚀 START: Robotul inainteaza pe ALB!");

  // Parametri de deplasare și manevră
  const int SPEED_WALK   = 190; // Viteză înaintare pe alb
  const int SPEED_ESCAPE = 210; // Viteză retragere din bordură
  const int TIME_BACK    = 450; // Timp retragere înapoi (ms)
  const int TIME_TURN    = 450; // Timp rotire laterală (ms)
  const int TIME_TURN180 = 700; // Timp rotire frontală (ms)

  unsigned long lastLogTime = 0;

  while (!stopProgramRequested) {
    int curL = analogRead(PIN_LINE_LEFT);
    int curR = analogRead(PIN_LINE_RIGHT);

    // Detecție bordură NEAGRĂ (când valoarea nu mai este alb):
    bool leftBlackBorder  = blackIsLowL ? (curL < 2000) : (curL > 2000);
    bool rightBlackBorder = blackIsLowR ? (curR < 2000) : (curR > 2000);

    // CAZUL 1: AMBII SENZORI AU ATINS BORDURA NEAGRĂ (Impact Frontal)
    if (leftBlackBorder && rightBlackBorder) {
      stopMotors();
      monitor.println("⚠️ BORDURA NEAGRA FRONTALA! Retragere + intoarcere...");
      delay(50);

      moveBackward(SPEED_ESCAPE);
      delay(TIME_BACK + 150);
      stopMotors();
      delay(50);

      turnRight(SPEED_ESCAPE);
      delay(TIME_TURN180);
      stopMotors();
      delay(50);

      monitor.println(">> Reluare mers pe alb...");
    }
    // CAZUL 2: SENZORUL STÂNGA A ATINS BORDURA NEAGRĂ
    else if (leftBlackBorder) {
      stopMotors();
      monitor.println("⚠️ BORDURA NEAGRA STANGA! Retragere + rotire dreapta...");
      delay(50);

      moveBackward(SPEED_ESCAPE);
      delay(TIME_BACK);
      stopMotors();
      delay(50);

      turnRight(SPEED_ESCAPE);
      delay(TIME_TURN);
      stopMotors();
      delay(50);

      monitor.println(">> Reluare mers pe alb...");
    }
    // CAZUL 3: SENZORUL DREAPTA A ATINS BORDURA NEAGRĂ
    else if (rightBlackBorder) {
      stopMotors();
      monitor.println("⚠️ BORDURA NEAGRA DREAPTA! Retragere + rotire stanga...");
      delay(50);

      moveBackward(SPEED_ESCAPE);
      delay(TIME_BACK);
      stopMotors();
      delay(50);

      turnLeft(SPEED_ESCAPE);
      delay(TIME_TURN);
      stopMotors();
      delay(50);

      monitor.println(">> Reluare mers pe alb...");
    }
    // CAZUL 4: AMBII SENZORI PE ALB (ZONĂ SIGURĂ)
    else {
      moveForward(SPEED_WALK);

      // Afișează periodic pe ecran la fiecare 2.5 secunde
      if (millis() - lastLogTime > 2500) {
        lastLogTime = millis();
        monitor.println("✓ Pe ALB (Zona sigura). Inainte...");
      }

      delay(15);
    }
  }

  stopMotors();
  monitor.println("⏹️ P1 Oprit!");
}
