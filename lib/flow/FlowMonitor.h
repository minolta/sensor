#pragma once
#include <Arduino.h>

class FlowMonitor
{
public:
    enum SkipReason : uint8_t
    {
        SKIP_NONE = 0,
        SKIP_DISABLED,
        SKIP_PORT_NOT_RUNNING,
        SKIP_IN_COOLDOWN,
        SKIP_NOT_DUE
    };

    struct Config
    {
        bool enabled = false;
        int flowLow = 10;
        unsigned long checkIntervalSec = 5;
        int failLimit = 3;
        unsigned long waitAfterFailSec = 1200;
    };

    struct CheckResult
    {
        bool checked = false;
        bool flowOk = false;
        bool trippedLongStop = false;
        SkipReason skipReason = SKIP_NONE;
        int pulses = 0;
        unsigned long failCount = 0;
        unsigned long blockUntilMs = 0;
        unsigned long nextCheckMs = 0;
        String message;
        String error;
    };

    // ใช้ int แทน MemLogType เพื่อไม่ต้องพึ่ง memlog.h ใน .h
    using LogFn = void (*)(int level, int value, const String &msg);
    using TaskLogFn = void (*)(const char *tag, int value);

    void begin(uint8_t flowPin, int interruptMode = FALLING);
    void attachWaterLimitPin(uint8_t limitPin, int interruptMode = FALLING);

    void setConfig(const Config &cfg);
    const Config &config() const { return _cfg; }
    void setLogCallbacks(LogFn errLog, TaskLogFn taskLog);

    void armPort(unsigned long nowMs, unsigned long &ioFlowCheckTimeMs);
    int getCuurentUse(void);
    int getCuurentToitalUse(void);
    CheckResult checkPort(int portIndex,
                          bool portRunning,
                          unsigned long nowMs,
                          unsigned long &ioFlowCheckTimeMs,
                          unsigned long &ioFlowFailCount,
                          unsigned long &ioFlowFailTimeMs,
                          bool &outStopPort);

    int consumePulses();
    unsigned long totalPulses() const;
    int consumeWaterUse();
    void resetIdleWater() { _idleWaterFlag = 0; }
    bool isWaterIdle() const { return _idleWaterFlag != 0; }
    // ใน FlowMonitor.h (เพิ่มใน public:)
    bool isPortBlocked(unsigned long nowMs, unsigned long flowFailTimeMs) const;
    unsigned long remainingBlockSec(unsigned long nowMs, unsigned long flowFailTimeMs) const;
    static FlowMonitor *instance() { return _instance; }

private:
    static void IRAM_ATTR onFlowIsr();
    static void IRAM_ATTR onWaterLimitIsr();

    static FlowMonitor *_instance;

    Config _cfg;
    LogFn _errLog = nullptr;
    TaskLogFn _taskLog = nullptr;

    volatile unsigned long _pulseWindow = 0;
    volatile unsigned long _pulseTotal = 0;
    volatile int _waterUse = 0;
    volatile int _idleWaterFlag = 0;
};