# Versiuni Lecții RBFesp (Robot Factory: Evolution)

Acest director conține versiunile evolutive ale programului **RBFesp** pentru fiecare lecție. Fiecare folder de lecție este un sketch Arduino complet, gata de deschis direct în Arduino IDE (`lesson09.ino`, `lesson10.ino`, `lesson11.ino`, `lesson12.ino`, `lesson13.ino`).

---

## Structura Lecțiilor

### 📁 `lesson09/` — Pianul Wireless BLE & Acustica Buzzer-ului
* **Sketch**: [`lesson09.ino`](lesson09/lesson09.ino)
* **Temă**: Conectarea primilor senzori și pianul wireless Bluetooth prin buzzer pasiv.
* **Hardware**:
  * Buzzer Pasiv pe **`GPIO 23`**
* **Funcționalitate**:
  * Tastele **W, S, A, D** generează frecvențe muzicale (`tone()`) cât timp sunt ținute apăsate și opresc sunetul la eliberare (`noTone()`).
  * Mesajele de notă și frecvență sunt trimise wireless în browser prin `monitor.println()`.
  * [`p1.h`](lesson09/p1.h): Rutină automată demonstrativă (cântă o secvență de note).

---

### 📁 `lesson10/` — Control Tracțiune Motoare DC cu Driver TB6612FNG
* **Sketch**: [`lesson10.ino`](lesson10/lesson10.ino)
* **Temă**: Controlul de forță și manevrele de deplasare ale robotului folosind driverul dual **TB6612FNG** și `analogWrite()`.
* **Mapare Pini Hardware**:
  * **Motor A (Stânga)**:
    * `AIN1` $\to$ **`GPIO 32`**
    * `AIN2` $\to$ **`GPIO 33`**
    * `PWMA` $\to$ **`GPIO 25`** (`analogWrite`)
  * **Motor B (Dreapta)**:
    * `BIN1` $\to$ **`GPIO 14`**
    * `BIN2` $\to$ **`GPIO 27`**
    * `PWMB` $\to$ **`GPIO 26`** (`analogWrite`)
* **Funcționalitate**:
  * Funcții modulare pentru elevi: `setMotors(speedLeft, speedRight)`, `moveForward()`, `moveBackward()`, `turnLeft()`, `turnRight()`, `pivotLeft()`, `pivotRight()`, `stopMotors()`.
  * Comenzi WASD teleoperate din browser via Web Bluetooth.
  * [`p1.h`](lesson10/p1.h): Test diagnostic pe banc (înainte, înapoi, viraje).
  * [`p2.h`](lesson10/p2.h): Manevră autonomă în pătrat (Square pattern).

---

### 📁 `lesson11/` — Validarea Tracțiunii în Arenă (Sprint Racing & Robot Sumo)
* **Sketch**: [`lesson11.ino`](lesson11/lesson11.ino)
* **Temă**: Calibrarea robotului pentru competiția din arenă, teste de viteză maximă și luptă tactică Sumo.
* **Mapare Pini Hardware**: Aceeași ca la Lecția 10 (TB6612FNG).
* **Funcționalitate**:
  * Control teleoperat WASD cu viteză de arenă (`DEFAULT_SPEED = 220`).
  * [`p1.h`](lesson11/p1.h): Rutină de calibrare Sprint Racing (Full speed 255, frână de urgență, retragere).
  * [`p2.h`](lesson11/p2.h): Manevră tactică Sumo (Rotire 360° scanare + atac frontal în forță).

---

### 📁 `lesson12/` — Securitate BLE cu Parolă Privată (Acces Exclusiv Proprietar)
* **Sketch**: [`lesson12.ino`](lesson12/lesson12.ino)
* **Temă**: Protejarea robotului împotriva preluării comenzilor de către alți elevi în arena aglomerată de Bluetooth.
* **Singura diferență față de Lecția 11**:
  * Adăugarea mecanismului de autentificare cu parolă secretă (`#define ROBOT_PASSWORD "1234"`).
* **Cum Funcționează**:
  1. Când oricine se conectează prin Bluetooth din browser, robotul intră în mod securizat (`isAuthorized = false`), iar motoarele sunt oprite forțat (`stopMotors()`).
  2. În consola Serial Monitor din browser apare solicitarea de introducere a parolei:
     ```
     ================================
     🔒 ROBOT SECURIZAT CU PAROLA!
     Apasati cele 4 taste secrete:
     ================================
     ```
  3. Butoanele apăsate de utilizator pe gamepad (1-4, WASD, etc.) sunt interceptate ca introducere de parolă și afișează `* * * *` pe monitor.
  4. **Parolă corectă**: Robotul se deblochează (`🔓 PAROLA CORECTA! Robot deblocat.`), iar comenzile WASD și programele P1-P4 devin active instantaneu.
  5. **Parolă greșită / Intrus**: Utilizatorul primește mesaj de avertizare (`❌ PAROLA INCORECTA!`). După 3 încercări eșuate sau după expirarea timpului (timeout 30s), robotul **deconectează automat intrusul** (`pServer->disconnect(...)`) și reîncepe să emită semnal Bluetooth pentru adevăratul proprietar.

---

### 📁 `lesson13/` — Senzori IR Evitare Bordură Sumo ("Don't Fall from the Table Mode")
* **Sketch**: [`lesson13.ino`](lesson13/lesson13.ino)
* **Temă**: Autonomia robotului în ringul de Sumo (Dohyo negru cu bordură albă) folosind senzori optici IR pentru a preveni căderea de pe masă / ieșirea din ring.
* **Mapare Pini Hardware**:
  * Motoare TB6612FNG: la fel ca în Lecțiile 10-12
  * **Senzor IR Analogic Stânga**: **`GPIO 34`** (ADC1_CH6)
  * **Senzor IR Analogic Dreapta**: **`GPIO 35`** (ADC1_CH7)
* **Funcționalitate**:
  * **Control Manual Teleoperat (WASD)**: Neschimbat pe telecomandă pentru deplasare liberă.
  * **Programul P1 (Mod Test: "Nu cădea de pe masă")**:
    * Robotul începe deplasarea înainte pe suprafața neagră a ringului.
    * La întâlnirea bordurii albe (senzor stânga, dreapta sau amândoi):
      1. Se oprește frânând brusc.
      2. Dă cu spatele (`moveBackward`) pentru a reveni în siguranță pe negru.
      3. Se rotește (`turnRight` sau `turnLeft`) către interiorul ringului.
      4. Continuă patrularea înainte.
    * Se repetă continuu în buclă infinită până când robotul este oprit de la butonul de alimentare (`repeat until turned off`).
  * **Programul P2 (Test Calibrare Senzori IR)**:
    * Afișează valorile live ale senzorilor pe ecran/monitor timp de 10 secunde pentru calibrarea sensibilității optice din potențiometre pe alb și negru.

---

## Utilizare în Arduino IDE

1. **Deschidere directă**:
   * Deschideți [`lesson09/lesson09.ino`](lesson09/lesson09.ino), [`lesson10/lesson10.ino`](lesson10/lesson10.ino), [`lesson11/lesson11.ino`](lesson11/lesson11.ino), [`lesson12/lesson12.ino`](lesson12/lesson12.ino) sau [`lesson13/lesson13.ino`](lesson13/lesson13.ino) direct în Arduino IDE. Numele fișierului se potrivește exact cu folderul, deci se deschide fără nicio avertizare.
2. **Personalizare Parolă (Lecția 12)**:
   * În `lesson12.ino`, schimbați linia:
     ```cpp
     #define ROBOT_PASSWORD "1234"
     ```
     cu propriul cod secret din 4 taste (ex: `"1423"`, `"WASD"` etc.).
3. **Conectare Web Bluetooth**:
   * Deschideți [`index.html`](../../index.html) în browser (Chrome / Edge), apăsați **Connect** și selectați robotul (`Obsydian_Terminator`).
