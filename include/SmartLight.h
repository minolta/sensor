#ifndef SMART_LIGHT_H
#define SMART_LIGHT_H

#include <Arduino.h>

class ISensorReader {
public:
  virtual ~ISensorReader() {}
  virtual bool readMotion(uint8_t pirPin) = 0;
  virtual int readLight(uint8_t ldrPin) = 0;
};

class HardwareSensorReader : public ISensorReader {
public:
  bool readMotion(uint8_t pirPin) override {
    return digitalRead(pirPin) == HIGH;
  }

  int readLight(uint8_t ldrPin) override {
    return analogRead(ldrPin);
  }
};

class MockSensorReader : public ISensorReader {
public:
  MockSensorReader(bool motion = false, int lightValue = 500)
      : _motion(motion), _lightValue(lightValue) {}

  void setMotion(bool motion) { _motion = motion; }
  void setLight(int lightValue) { _lightValue = lightValue; }

  bool readMotion(uint8_t /*pirPin*/) override { return _motion; }
  int readLight(uint8_t /*ldrPin*/) override { return _lightValue; }

private:
  bool _motion;
  int _lightValue;
};

class SmartLight {
public:
  /**
   * @param pirPin              ขาที่ต่อ PIR Sensor (เช่น D5)
   * @param ldrPin              ขาที่ต่อเซนเซอร์แสง (เช่น A0)
   * @param relayPin            ขาควบคุมหลอดไฟ/รีเลย์/LED
   * @param lightThreshold      ค่าแสงสูงสุดที่ถือว่า "มืดพอจะเปิดไฟ" (0 - 1023)
   * @param holdDurationMs      ระยะเวลาที่ให้ไฟติดค้างหลังเปิดแล้ว (หน่วยมิลลิวินาที เช่น 15 นาที = 900000UL)
   * @param activeLow           true ถ้า Relay/LED ติดเมื่อสั่ง LOW, false ถ้าสั่ง HIGH
   * @param darkIsHigh          true ถ้ามืดแล้วค่า A0 สูงขึ้น (>= threshold), false ถ้ามืดแล้วค่า A0 ต่ำลง (< threshold)
   * @param presenceDelayMs     ระยะเวลาที่ต้องตรวจจับการเคลื่อนไหวต่อเนื่องก่อนจึงจะสั่งเปิดไฟ (หน่วย ms เช่น 10 วิ = 10000UL)
   * @param sensorReader        ตัวอ่านค่าเซนเซอร์ (nullptr = ใช้ฮาร์ดแวร์จริง)
   */
  SmartLight(uint8_t pirPin,
             uint8_t ldrPin,
             uint8_t relayPin,
             int lightThreshold = 400,
             unsigned long holdDurationMs = 30000,
             bool activeLow = false,
             bool darkIsHigh = false,
             unsigned long presenceDelayMs = 0,
             ISensorReader* sensorReader = nullptr)
      : _pirPin(pirPin),
        _ldrPin(ldrPin),
        _relayPin(relayPin),
        _lightThreshold(constrain(lightThreshold, 0, 1023)),
        _holdDurationMs(holdDurationMs),
        _activeLow(activeLow),
        _darkIsHigh(darkIsHigh),
        _presenceDelayMs(presenceDelayMs),
        _enabled(true),
        _sensorReader(sensorReader ? sensorReader : &_defaultReader),
        _isLightOn(false),
        _presenceTracking(false),
        _presenceStartTime(0),
        _lastTriggerTime(0),
        _lastLightValue(0) {}

  void begin() {
    pinMode(_relayPin, OUTPUT);
    if (_sensorReader == &_defaultReader) {
      pinMode(_pirPin, INPUT);
    }
    _presenceTracking = false;
    setLightState(false);
  }

  void update() {
    updateAt(millis());
  }

  void updateAt(unsigned long now) {
    _lastLightValue = _sensorReader->readLight(_ldrPin);

    if (!_enabled) {
      _presenceTracking = false;
      return;
    }

    bool motionDetected = _sensorReader->readMotion(_pirPin);
    bool isDarkEnough = _darkIsHigh
                            ? (_lastLightValue >= _lightThreshold)
                            : (_lastLightValue < _lightThreshold);

    // นับเวลาต่อเนื่องเฉพาะเมื่อ "มีคนเข้ามาใกล้" และ "แสงมืดพอ"
    if (motionDetected && isDarkEnough) {
      if (!_presenceTracking) {
        _presenceTracking = true;
        _presenceStartTime = now;
      }

      if ((now - _presenceStartTime) >= _presenceDelayMs) {
        _lastTriggerTime = now;
        if (!_isLightOn) {
          setLightState(true);
        }
      }
    } else {
      // หากขาดช่วงการตรวจจับหรือแสงสว่างเกินเกณฑ์ก่อนครบเวลา ให้เริ่มนับเวลาเข้าใกล้ใหม่
      _presenceTracking = false;
    }

    if (_isLightOn) {
      if (now - _lastTriggerTime >= _holdDurationMs) {
        setLightState(false);
      }
    }
  }

  // --- Runtime Configuration Setters ---

  void setHoldDuration(unsigned long durationMs) {
    _holdDurationMs = durationMs;
  }

  void setPresenceDelay(unsigned long delayMs) {
    _presenceDelayMs = delayMs;
    _presenceTracking = false;
  }

  void setLightThreshold(int threshold) {
    _lightThreshold = constrain(threshold, 0, 1023);
  }

  void setDarkIsHigh(bool darkIsHigh) {
    _darkIsHigh = darkIsHigh;
  }

  void setActiveLow(bool activeLow) {
    if (_activeLow != activeLow) {
      _activeLow = activeLow;
      setLightState(_isLightOn);
    }
  }

  void setEnabled(bool enabled) {
    _enabled = enabled;
    if (!_enabled) {
      _presenceTracking = false;
      if (_isLightOn) {
        setLightState(false);
      }
    }
  }

  void setPins(uint8_t pirPin, uint8_t ldrPin, uint8_t relayPin) {
    if (_relayPin != relayPin) {
      setLightState(false);
      _relayPin = relayPin;
      pinMode(_relayPin, OUTPUT);
      setLightState(false);
    }
    _pirPin = pirPin;
    _ldrPin = ldrPin;
    if (_sensorReader == &_defaultReader) {
      pinMode(_pirPin, INPUT);
    }
  }

  void setSensorReader(ISensorReader* reader) {
    _sensorReader = reader ? reader : &_defaultReader;
  }

  // --- Getters ---

  bool isLightOn() const { return _isLightOn; }
  bool isEnabled() const { return _enabled; }
  bool isActiveLow() const { return _activeLow; }
  bool isDarkIsHigh() const { return _darkIsHigh; }
  bool isTrackingPresence() const { return _presenceTracking; }
  int getLastLightValue() const { return _lastLightValue; }
  int getLightThreshold() const { return _lightThreshold; }
  unsigned long getHoldDuration() const { return _holdDurationMs; }
  unsigned long getPresenceDelay() const { return _presenceDelayMs; }
  uint8_t getPirPin() const { return _pirPin; }
  uint8_t getLdrPin() const { return _ldrPin; }
  uint8_t getRelayPin() const { return _relayPin; }

  unsigned long getPresenceElapsedTime(unsigned long now) const {
    if (!_presenceTracking) return 0;
    return now - _presenceStartTime;
  }

  unsigned long getPresenceElapsedTime() const {
    return getPresenceElapsedTime(millis());
  }

  unsigned long getRemainingTime(unsigned long now) const {
    if (!_isLightOn) return 0;
    unsigned long elapsed = now - _lastTriggerTime;
    return (elapsed >= _holdDurationMs) ? 0 : (_holdDurationMs - elapsed);
  }

  unsigned long getRemainingTime() const {
    return getRemainingTime(millis());
  }

  // --- Manual Control ---

  void forceOn(unsigned long durationMs = 0) {
    setLightState(true);
    unsigned long now = millis();
    if (durationMs > 0 && durationMs < _holdDurationMs) {
      _lastTriggerTime = now - (_holdDurationMs - durationMs);
    } else {
      _lastTriggerTime = now;
    }
  }

  void forceOff() {
    _presenceTracking = false;
    setLightState(false);
  }

private:
  uint8_t _pirPin;
  uint8_t _ldrPin;
  uint8_t _relayPin;
  int _lightThreshold;
  unsigned long _holdDurationMs;
  bool _activeLow;
  bool _darkIsHigh;
  unsigned long _presenceDelayMs;
  bool _enabled;

  HardwareSensorReader _defaultReader;
  ISensorReader* _sensorReader;

  bool _isLightOn;
  bool _presenceTracking;
  unsigned long _presenceStartTime;
  unsigned long _lastTriggerTime;
  int _lastLightValue;

  void setLightState(bool on) {
    _isLightOn = on;
    uint8_t level = on ? (_activeLow ? LOW : HIGH)
                       : (_activeLow ? HIGH : LOW);
    digitalWrite(_relayPin, level);
  }
};

#endif // SMART_LIGHT_H