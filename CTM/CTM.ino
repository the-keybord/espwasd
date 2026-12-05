/****************************************************************
 *  ==============================================================
 *   CTM - ESP32 Remote Controller Core
 *  ==============================================================
 *   NOTE:
 *   This file connects to Bluetooth and manages communication.
 *
 *   Where to write your code:
 *   - Setup & Buttons: "ButtonHandler.h"
 *   - Programs 1 to 4: "p1.h", "p2.h", "p3.h", "p4.h"
 *  ==============================================================
 ****************************************************************/

#include <BLE2902.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>

#include "RemoteCore.h"

// Forward declaration of internal transmitter packet functions
void _sendRemotePacket(const String &text);
void _sendRemoteRaw(const String &packet);

// Global instances available throughout the project
RemoteMonitor monitor;
RemoteController remote;

// Bluetooth Configuration
#define BLUETOOTH_NAME "ESP32_ValentinMetodii"
#define SERVICE_UUID "6e400001-b5a3-f393-e0a9-e50e24dcca9e"
#define CHARACTERISTIC_UUID_RX "6e400002-b5a3-f393-e0a9-e50e24dcca9e"
#define CHARACTERISTIC_UUID_TX "6e400003-b5a3-f393-e0a9-e50e24dcca9e"

// Bluetooth State
BLEServer *pServer = NULL;
BLECharacteristic *pTxCharacteristic = NULL;
bool isConnected = false;
bool isProgramRunning = false;

// Send raw BLE packet to remote
void _sendRemoteRaw(const String &packet) {
  if (isConnected && pTxCharacteristic != NULL) {
    pTxCharacteristic->setValue(packet.c_str());
    pTxCharacteristic->notify();
  }
}

// Internal packet sender for monitor stream
void _sendRemotePacket(const String &text) {
  Serial.print(text);
  _sendRemoteRaw("M:" + text);
}

// Include user button handler and programs 1-4
#include "ButtonHandler.h"
#include "p1.h"
#include "p2.h"
#include "p3.h"
#include "p4.h"

// Program Runner: Pauses screen interaction until finished
void executeProgram(char programKey) {
  isProgramRunning = true;

  Serial.print(">>> Program ");
  Serial.print(programKey);
  Serial.println(" STARTING <<<");

  _sendRemoteRaw("LOCK:P" + String(programKey));
  monitor.println(">>> RUNNING P",
                  String(programKey) + " (Interaction Paused) <<<");
  delay(50);

  if (programKey == '1')
    p1();
  else if (programKey == '2')
    p2();
  else if (programKey == '3')
    p3();
  else if (programKey == '4')
    p4();

  Serial.print(">>> Program ");
  Serial.print(programKey);
  Serial.println(" FINISHED <<<");

  monitor.println(">>> P", String(programKey) + " Done! Ready.");
  _sendRemoteRaw("UNLOCK");

  isProgramRunning = false;
}

// Bluetooth Connection Callbacks
class MyServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer *pServer) {
    isConnected = true;
    remote._setConnected(true);
    Serial.println(">>> CTM Connected! <<<");
    monitor.println("CTM Connected! Ready.");
    _sendRemoteRaw("UNLOCK");
  }

  void onDisconnect(BLEServer *pServer) {
    isConnected = false;
    remote._setConnected(false);
    Serial.println("<<< CTM Disconnected! >>>");
    pServer->startAdvertising();
  }
};

// Bluetooth Incoming Message Callbacks (Remote Buttons -> ESP32)
class MyRxCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *pCharacteristic) {
    if (isProgramRunning)
      return;

    String message = pCharacteristic->getValue().c_str();

    if (message.length() >= 2) {
      char action = message[0]; // '+' for pressed, '-' for released
      char key =
          message[1]; // The character ('1'-'4', 'Q'-'R', 'A'-'F', 'Z'-'V')

      bool isPressed = (action == '+');
      remote._setKeyState(key, isPressed);

      // Buttons 1-4 launch programs p1-p4
      if (isPressed && (key >= '1' && key <= '4')) {
        executeProgram(key);
        return;
      }
      if (!isPressed && (key >= '1' && key <= '4'))
        return;

      // Other buttons pass to ButtonHandler
      KeyEvent event(key, isPressed);
      onButton(event);
    }
  }
};

void setup() {
  Serial.begin(115200);
  Serial.println("Starting CTM Controller...");

  // Initialize Bluetooth
  BLEDevice::init(BLUETOOTH_NAME);
  pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());

  BLEService *pService = pServer->createService(SERVICE_UUID);

  // Setup TX Characteristic (ESP32 -> Web monitor & lock events)
  pTxCharacteristic = pService->createCharacteristic(
      CHARACTERISTIC_UUID_TX, BLECharacteristic::PROPERTY_NOTIFY);
  pTxCharacteristic->addDescriptor(new BLE2902());

  // Setup RX Characteristic (Web buttons -> ESP32)
  BLECharacteristic *pRxCharacteristic = pService->createCharacteristic(
      CHARACTERISTIC_UUID_RX,
      BLECharacteristic::PROPERTY_WRITE | BLECharacteristic::PROPERTY_WRITE_NR);
  pRxCharacteristic->setCallbacks(new MyRxCallbacks());

  // Start Bluetooth advertising
  pService->start();
  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->start();

  Serial.println("CTM Ready! Open index.html and press Connect.");

  // Call user setup from ButtonHandler.h
  userSetup();
}

void loop() { delay(10); }
/