#pragma once
#include <Arduino.h>
#include <ArduinoJson.h>

class WaterFlowMonitor
{
public:
    enum class State
    {
        IDLE,
        MONITORING,
        COOLDOWN
    };

    WaterFlowMonitor();

    void begin(uint8_t sensorPin,
               uint8_t pumpPin,
               int pumpDefaultValue,
               uint32_t flowLow,
               unsigned long checkIntervalMs,
               uint8_t maxFailCount,
               unsigned long cooldownMs,
               int interruptMode = FALLING);

    // เรียกเมื่อมีการ Add run เข้า PortTimerController
    void notifyRunStarted(uint8_t pin, unsigned long runDurationMs = 0);

    // เรียกเมื่อสั่งปิด/ยกเลิก run ของปั๊มจากภายนอก
    void notifyRunStopped(uint8_t pin);

    // เรียกใน loop() แทน portcheck()
    void update();

    // อัปเดต config แบบ runtime
    void setFlowLow(uint32_t flowLow);
    void setCheckInterval(unsigned long checkIntervalMs);
    void resetTotals();
    void clearCooldown();

    // อ่านค่าสถานะ
    uint32_t getWindowPulses() const;
    uint32_t getTotalPulses() const;
    uint8_t getFailCount() const;
    State getState() const;
    bool isMonitoring() const;
    bool isInCooldown() const;
    unsigned long cooldownRemainingMs() const;
    const char *lastEvent() const;

    // รองรับ ArduinoJson v6 (ใช้ใน makestatus() และ REST endpoint)
    void toJson(JsonObject out) const;

private:
    static void IRAM_ATTR isrHandler();
    void IRAM_ATTR handlePulse();
    void stopPump();
    volatile uint32_t _isrHits = 0;
    uint32_t _updateChecks = 0;
    static WaterFlowMonitor *s_instance;

    uint8_t _sensorPin = 255;
    uint8_t _pumpPin = 255;
    int _pumpDefaultValue = LOW;
    bool _attached = false;

    volatile uint32_t _windowPulses = 0;
    volatile uint32_t _totalPulses = 0;
    uint32_t _lastWindowPulses = 0;

    uint32_t _flowLow = 10;
    unsigned long _checkIntervalMs = 5000;
    unsigned long _nextCheckMs = 0;
    unsigned long _runEndMs = 0;

    uint8_t _failCount = 0;
    uint8_t _maxFailCount = 3;
    unsigned long _cooldownMs = 1200000UL;
    unsigned long _cooldownUntilMs = 0;

    bool _monitoring = false;
    char _lastEvent[48] = "init";
};