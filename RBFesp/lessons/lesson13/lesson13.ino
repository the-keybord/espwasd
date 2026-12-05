/****************************************************************
 *  ==============================================================
 *   RBFesp - ESP32 Remote Controller Core (Lecția 13)
 *   Senzori IR: Evitare Bordură Ring Sumo ("Don't Fall Mode")
 *   Driver Motoare: TB6612FNG | Senzori IR Analogici: GPIO 34 & 35
 *  ==============================================================
 *   NOTE FOR STUDENTS:
 *   Setați-vă parola secretă mai jos la linia ROBOT_PASSWORD!
 *   Edit your code in: ButtonHandler.h, p1.h, p2.h, p3.h, p4.h
 *  ==============================================================
 ****************************************************************/

#include <BLE2902.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>

#include "RemoteCore.h"

void _sendRemotePacket(const String &text);
void _sendRemoteRaw(const String &packet);

RemoteMonitor monitor;
RemoteController remote;

#define BLUETOOTH_NAME "Obsydian_Terminator"
#define SERVICE_UUID "6e400001-b5a3-f393-e0a9-e50e24dcca9e"
#define CHARACTERISTIC_UUID_RX "6e400002-b5a3-f393-e0a9-e50e24dcca9e"
#define CHARACTERISTIC_UUID_TX "6e400003-b5a3-f393-e0a9-e50e24dcca9e"

// ==============================================================
//  SECURITATE: Parola Robotului (Doar proprietarul se poate conecta!)
// ==============================================================
#define ROBOT_PASSWORD "1234"

BLEServer *pServer = NULL;
BLECharacteristic *pTxCharacteristic = NULL;
bool isConnected = false;
bool isProgramRunning = false;
volatile char pendingProgram = '\0';
volatile bool stopProgramRequested = false;

// Stări pentru autentificare cu parolă
bool isAuthorized = false;
String enteredPassword = "";
int authAttempts = 0;
const int MAX_AUTH_ATTEMPTS = 3;
unsigned long authStartTime = 0;
const unsigned long AUTH_TIMEOUT_MS = 30000; // 30 secunde timeout

void _sendRemoteRaw(const String &packet) {
  if (isConnected && pTxCharacteristic != NULL) {
    pTxCharacteristic->setValue(packet.c_str());
    pTxCharacteristic->notify();
    delay(10); // Oferă timp stivei BLE să transmită pachetul fără pierderi
  }
}

void _sendRemotePacket(const String &text) {
  Serial.print(text);
  _sendRemoteRaw("M:" + text);
}

#include "ButtonHandler.h"
#include "p1.h"
#include "p2.h"
#include "p3.h"
#include "p4.h"

void executeProgram(char programKey) {
  isProgramRunning = true;
  stopProgramRequested = false;

  Serial.print(">>> Program ");
  Serial.print(programKey);
  Serial.println(" STARTING <<<");

  _sendRemoteRaw("LOCK:P" + String(programKey));
  monitor.println(">>> RUNNING P" + String(programKey) + " <<<");
  delay(50);

  if (programKey == '1')
    p1();
  else if (programKey == '2')
    p2();
  else if (programKey == '3')
    p3();
  else if (programKey == '4')
    p4();

  stopMotors();

  Serial.print(">>> Program ");
  Serial.print(programKey);
  Serial.println(" FINISHED <<<");

  monitor.println(">>> P" + String(programKey) + " Oprit / Gata.");
  _sendRemoteRaw("UNLOCK");
  isProgramRunning = false;
  stopProgramRequested = false;
}

class MyServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer *pServer) {
    isConnected = true;
    remote._setConnected(true);
    isAuthorized = false;
    enteredPassword = "";
    authAttempts = 0;
    authStartTime = millis();
    stopMotors();

    Serial.println(">>> RBFesp Connected! Awaiting Password... <<<");
    monitor.println("================================");
    monitor.println("🔒 ROBOT SECURIZAT CU PAROLA!");
    monitor.println("Apasati cele 4 taste secrete:");
    monitor.println("================================");
  }

  void onDisconnect(BLEServer *pServer) {
    isConnected = false;
    remote._setConnected(false);
    isAuthorized = false;
    enteredPassword = "";
    authAttempts = 0;
    stopProgramRequested = true;
    stopMotors();
    Serial.println("<<< RBFesp Disconnected! >>>");
    pServer->startAdvertising();
  }
};

class MyRxCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *pCharacteristic) {
    String message = pCharacteristic->getValue().c_str();
    if (message.length() >= 2) {
      char action = message[0];
      char key = message[1];
      bool isPressed = (action == '+');

      // Dacă un program rulează deja, orice apăsare de tastă poate cere oprirea lui
      if (isProgramRunning) {
        if (isPressed) {
          stopProgramRequested = true;
          monitor.println("Oprire program solicitata...");
        }
        return;
      }

      // --- FILTRU DE SECURITATE (PAROLA OBLIGATORIE) ---
      if (!isAuthorized) {
        if (isPressed) {
          enteredPassword += key;
          monitor.print("* ");

          if (enteredPassword.length() >= String(ROBOT_PASSWORD).length()) {
            if (enteredPassword == ROBOT_PASSWORD) {
              isAuthorized = true;
              enteredPassword = "";
              Serial.println(">>> Authentication SUCCESS! Robot unlocked. <<<");
              monitor.println("\n🔓 PAROLA CORECTA! Acces autorizat.");
              monitor.println("Bun venit, Comandant! Spor la lupta!");
              _sendRemoteRaw("UNLOCK");
            } else {
              authAttempts++;
              enteredPassword = "";
              Serial.println(">>> Authentication FAILED! <<<");
              monitor.println("\n❌ PAROLA INCORECTA!");

              if (authAttempts >= MAX_AUTH_ATTEMPTS) {
                monitor.println("Prea multe incercari! Deconectare intrus...");
                delay(800);
                pServer->disconnect(pServer->getConnId());
              } else {
                monitor.print("Mai aveti ");
                monitor.print(String(MAX_AUTH_ATTEMPTS - authAttempts));
                monitor.println(" incercari. Reintroduceti:");
              }
            }
          }
        }
        return;
      }

      // --- DUPĂ AUTENTIFICARE: CONTROL NORMAL ---
      remote._setKeyState(key, isPressed);

      // Programe 1-4: transmitem către loop() pentru a NU bloca task-ul BLE!
      if (isPressed && (key >= '1' && key <= '4')) {
        pendingProgram = key;
        return;
      }
      if (!isPressed && (key >= '1' && key <= '4'))
        return;

      KeyEvent event(key, isPressed);
      onButton(event);
    }
  }
};

void setup() {
  Serial.begin(115200);
  Serial.println("Starting RBFesp Remote Controller (Lesson 13 - Sumo Ring IR Border Detection)...");

  BLEDevice::init(BLUETOOTH_NAME);
  pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());

  BLEService *pService = pServer->createService(SERVICE_UUID);

  pTxCharacteristic = pService->createCharacteristic(
      CHARACTERISTIC_UUID_TX, BLECharacteristic::PROPERTY_NOTIFY);
  pTxCharacteristic->addDescriptor(new BLE2902());

  BLECharacteristic *pRxCharacteristic = pService->createCharacteristic(
      CHARACTERISTIC_UUID_RX,
      BLECharacteristic::PROPERTY_WRITE | BLECharacteristic::PROPERTY_WRITE_NR);
  pRxCharacteristic->setCallbacks(new MyRxCallbacks());

  pService->start();
  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->start();

  Serial.println("RBFesp Ready! Open index.html and press Connect.");
  userSetup();
}

void loop() {
  // Deconectare automată dacă nu se introduce parola în timp util
  if (isConnected && !isAuthorized) {
    if (millis() - authStartTime > AUTH_TIMEOUT_MS) {
      monitor.println("\n⏰ TIMEOUT! Nicio parola valida. Deconectare...");
      delay(500);
      pServer->disconnect(pServer->getConnId());
    }
  }

  // Execută programul selectat pe thread-ul principal Arduino (loopTask).
  // Astfel task-ul BLE NU este blocat, iar monitor.println funcționează perfect în timp real!
  if (pendingProgram != '\0') {
    char prog = pendingProgram;
    pendingProgram = '\0';
    executeProgram(prog);
  }

  delay(10);
}
