// ==============================================================
//  RBFesp - RemoteCore.h (Lecția 11)
// ==============================================================
#pragma once
#include <Arduino.h>

void _sendRemotePacket(const String &text);
void _sendRemoteRaw(const String &packet);

class RemoteMonitor : public Print {
public:
  RemoteMonitor() {}

  size_t write(uint8_t c) override {
    _sendRemotePacket(String((char)c));
    return 1;
  }

  size_t write(const uint8_t *buffer, size_t size) override {
    if (size == 0) return 0;
    String s = "";
    for (size_t i = 0; i < size; i++)
      s += (char)buffer[i];
    _sendRemotePacket(s);
    return size;
  }

  // Moștenește toate supraîncărcările de bază din Arduino Print (int, float, char, etc.)
  using Print::print;
  using Print::println;

  // Metode optimizate pentru trimiterea pachetelor complete prin BLE
  void print(const String &text) {
    _sendRemotePacket(text);
  }
  void print(const char *text) {
    _sendRemotePacket(String(text));
  }

  void println(const String &text) {
    _sendRemotePacket(text + "\n");
  }
  void println(const char *text) {
    _sendRemotePacket(String(text) + "\n");
  }
  void println() {
    _sendRemotePacket("\n");
  }

  // Metode ajutătoare cu 2 parametri pentru mesaje compuse
  void print(const String &s1, const String &s2) {
    _sendRemotePacket(s1 + s2);
  }
  void println(const String &s1, const String &s2) {
    _sendRemotePacket(s1 + s2 + "\n");
  }
  void print(const String &s, int val) {
    _sendRemotePacket(s + String(val));
  }
  void println(const String &s, int val) {
    _sendRemotePacket(s + String(val) + "\n");
  }

  template <typename T1, typename T2>
  void print(const T1 &prefix, const T2 &value) {
    _sendRemotePacket(String(prefix) + String(value));
  }
  template <typename T1, typename T2>
  void println(const T1 &prefix, const T2 &value) {
    _sendRemotePacket(String(prefix) + String(value) + "\n");
  }

  void clear() {
    _sendRemoteRaw("CLEAR");
  }
};

class KeyEvent {
public:
  char key;
  bool pressed;
  bool released;
  char action;

  KeyEvent(char k = ' ', bool isPress = true) {
    key = k;
    pressed = isPress;
    released = !isPress;
    action = isPress ? '+' : '-';
  }

  operator char() const { return key; }
  bool operator==(char c) const { return key == c; }
  bool operator!=(char c) const { return key != c; }

  bool is(char k) const { return key == k; }
  bool isPressed(char k) const { return key == k && pressed; }
  bool isReleased(char k) const { return key == k && released; }
};

class RemoteController {
private:
  bool _connected;
  bool _keyState[256];

public:
  RemoteController() : _connected(false) {
    for (int i = 0; i < 256; i++)
      _keyState[i] = false;
  }

  bool isConnected() const { return _connected; }
  bool isKeyDown(char key) const { return _keyState[(unsigned char)key]; }
  bool isPressed(char key) const { return isKeyDown(key); }

  void _setConnected(bool conn) {
    _connected = conn;
    if (!conn) {
      for (int i = 0; i < 256; i++)
        _keyState[i] = false;
    }
  }

  void _setKeyState(char key, bool pressed) {
    _keyState[(unsigned char)key] = pressed;
  }

  void lock(const String &name = "PROGRAM") { _sendRemoteRaw("LOCK:" + name); }
  void unlock() { _sendRemoteRaw("UNLOCK"); }
};

extern RemoteMonitor monitor;
extern RemoteController remote;
