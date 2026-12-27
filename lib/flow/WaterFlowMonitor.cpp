#include "WaterFlowMonitor.h"
#include <string.h>

WaterFlowMonitor *WaterFlowMonitor::s_instance = nullptr;

WaterFlowMonitor::WaterFlowMonitor() {}

void WaterFlowMonitor::begin(uint8_t sensorPin,
                             uint8_t pumpPin,
                             int pumpDefaultValue,
                             uint32_t flowLow,
                             unsigned long checkIntervalMs,
                             uint8_t maxFailCount,
                             unsigned long cooldownMs,
                             int interruptMode)
{
    _sensorPin = sensorPin;
    _pumpPin = pumpPin;
    _pumpDefaultValue = pumpDefaultValue;
    _flowLow = flowLow;
    _checkIntervalMs = (checkIntervalMs == 0) ? 1000UL : checkIntervalMs;
    _maxFailCount = (maxFailCount == 0) ? 1 : maxFailCount;
    _cooldownMs = cooldownMs;

    pinMode(_sensorPin, INPUT_PULLUP);
    pinMode(_pumpPin, OUTPUT);

    s_instance = this;
    if (_attached)
    {
        detachInterrupt(digitalPinToInterrupt(_sensorPin));
    }
    attachInterrupt(digitalPinToInterrupt(_sensorPin), WaterFlowMonitor::isrHandler, interruptMode);
    _attached = true;

    _failCount = 0;
    _cooldownUntilMs = 0;
    _monitoring = false;
    _runEndMs = 0;
    strlcpy(_lastEvent, "ready", sizeof(_lastEvent));
}

void WaterFlowMonitor::stopPump()
{
    if (_pumpPin != 255)
    {
        digitalWrite(_pumpPin, _pumpDefaultValue);
    }
    _monitoring = false;
    _runEndMs = 0;
}

void WaterFlowMonitor::notifyRunStarted(uint8_t pin, unsigned long runDurationMs)
{
    if (pin != _pumpPin)
        return;

    unsigned long now = millis();

    // 1) ถ้าติด cooldown ให้บล็อกและบังคับปิดทันที
    if (isInCooldown())
    {
        stopPump();
        strlcpy(_lastEvent, "blocked_by_cooldown", sizeof(_lastEvent));
        return;
    }

    // 2) ถ้าไม่ได้กำลัง monitor อยู่ (เริ่มรอบใหม่จริง) ค่อยล้าง window และตั้งรอบเช็กแรก
    if (!_monitoring)
    {
        noInterrupts();
        _windowPulses = 0;
        interrupts();

        _monitoring = true;
        _nextCheckMs = now + _checkIntervalMs;
        strlcpy(_lastEvent, "monitoring_started", sizeof(_lastEvent));
    }
    else
    {
        // กำลัง monitor อยู่แล้ว: ไม่รีเซ็ต _windowPulses และไม่เลื่อน _nextCheckMs ออกไป
        strlcpy(_lastEvent, "monitoring_extended", sizeof(_lastEvent));
    }

    // 3) ขยายเวลาจบงานออกไปตามคำสั่งใหม่ (ไม่ทำให้สั้นลงกว่าเดิม)
    if (runDurationMs > 0)
    {
        unsigned long newEndMs = now + runDurationMs;
        if (_runEndMs == 0 || (long)(newEndMs - _runEndMs) > 0)
        {
            _runEndMs = newEndMs;
        }
    }
}

void WaterFlowMonitor::notifyRunStopped(uint8_t pin)
{
    if (pin != _pumpPin)
        return;
    _monitoring = false;
    _runEndMs = 0;
    strlcpy(_lastEvent, "run_stopped", sizeof(_lastEvent));
}

void WaterFlowMonitor::update()
{
    if (!_attached || _pumpPin == 255)
        return;

    unsigned long now = millis();

    // 1) คุมช่วง cooldown
    if (isInCooldown())
    {
        if (digitalRead(_pumpPin) != _pumpDefaultValue)
        {
            digitalWrite(_pumpPin, _pumpDefaultValue);
        }
        _monitoring = false;
        return;
    }

    if (!_monitoring)
        return;

    // 2) ถ้าครบเวลาของรอบ run ที่ตั้งไว้ ให้หยุดติดตาม (เฉพาะกรณีไม่ได้ต่ออายุด้วย flow_ok)
    if (_runEndMs > 0 && (long)(now - _runEndMs) >= 0)
    {
        _monitoring = false;
        _runEndMs = 0;
        strlcpy(_lastEvent, "run_completed", sizeof(_lastEvent));
        return;
    }

    // 3) ยังไม่ครบ 1 รอบการตรวจ flow
    if ((long)(now - _nextCheckMs) < 0)
        return;

    // 4) อ่านและรีเซ็ต window pulses
    noInterrupts();
    uint32_t pulses = _windowPulses;
    _windowPulses = 0;
    interrupts();

    _lastWindowPulses = pulses;
    _nextCheckMs = now + _checkIntervalMs;

    if (pulses < _flowLow)
    {
        stopPump();
        _failCount++;
        strlcpy(_lastEvent, "low_flow_stopped", sizeof(_lastEvent));

        if (_failCount >= _maxFailCount)
        {
            _cooldownUntilMs = now + _cooldownMs;
            _failCount = 0;
            strlcpy(_lastEvent, "cooldown_triggered", sizeof(_lastEvent));
        }
    }
    else
    {
        _failCount = 0;
        _cooldownUntilMs = 0;
        // เลื่อนเส้นตายออกไปให้พ้นรอบตรวจถัดไป เพื่อไม่ให้ตัดเองระหว่าง flow ยังดี
        if (_runEndMs > 0)
        {
            unsigned long keepAliveEnd = now + _checkIntervalMs + 5000UL;
            if ((long)(keepAliveEnd - _runEndMs) > 0)
            {
                _runEndMs = keepAliveEnd;
            }
        }
        strlcpy(_lastEvent, "flow_ok", sizeof(_lastEvent));
    }
}

void WaterFlowMonitor::setFlowLow(uint32_t flowLow) { _flowLow = flowLow; }

void WaterFlowMonitor::setCheckInterval(unsigned long checkIntervalMs)
{
    _checkIntervalMs = (checkIntervalMs == 0) ? 1000UL : checkIntervalMs;
}

void WaterFlowMonitor::resetTotals()
{
    noInterrupts();
    _totalPulses = 0;
    _windowPulses = 0;
    interrupts();
    _lastWindowPulses = 0;
}

void WaterFlowMonitor::clearCooldown()
{
    _cooldownUntilMs = 0;
    _failCount = 0;
    strlcpy(_lastEvent, "cooldown_cleared", sizeof(_lastEvent));
}

uint32_t WaterFlowMonitor::getWindowPulses() const
{
    noInterrupts();
    uint32_t v = _windowPulses;
    interrupts();
    return v;
}

uint32_t WaterFlowMonitor::getTotalPulses() const
{
    noInterrupts();
    uint32_t v = _totalPulses;
    interrupts();
    return v;
}

uint8_t WaterFlowMonitor::getFailCount() const { return _failCount; }

WaterFlowMonitor::State WaterFlowMonitor::getState() const
{
    if (isInCooldown())
        return State::COOLDOWN;
    if (_monitoring)
        return State::MONITORING;
    return State::IDLE;
}

bool WaterFlowMonitor::isMonitoring() const { return _monitoring; }

bool WaterFlowMonitor::isInCooldown() const
{
    return _cooldownUntilMs != 0 && (long)(millis() - _cooldownUntilMs) < 0;
}

unsigned long WaterFlowMonitor::cooldownRemainingMs() const
{
    unsigned long now = millis();
    if (_cooldownUntilMs == 0 || (long)(now - _cooldownUntilMs) >= 0)
        return 0;
    return _cooldownUntilMs - now;
}

const char *WaterFlowMonitor::lastEvent() const { return _lastEvent; }

void IRAM_ATTR WaterFlowMonitor::isrHandler()
{
    if (s_instance != nullptr)
    {
        s_instance->handlePulse();
    }
}

void IRAM_ATTR WaterFlowMonitor::handlePulse()
{
    _windowPulses++;
    _totalPulses++;
    _isrHits++;
}

void WaterFlowMonitor::toJson(JsonObject out) const
{
    unsigned long now = millis();
    State st = getState();

    out["state"] = (st == State::COOLDOWN) ? "cooldown" : (st == State::MONITORING ? "monitoring" : "idle");
    out["last_event"] = _lastEvent;
    out["sensor_pin"] = _sensorPin;
    out["pump_pin"] = _pumpPin;
    out["pump_level"] = (_pumpPin != 255) ? digitalRead(_pumpPin) : -1;
    out["attached"] = _attached;
    out["flow_window"] = getWindowPulses();
    out["last_window_pulses"] = _lastWindowPulses;
    out["total_flow"] = getTotalPulses();
    out["flow_low"] = _flowLow;
    out["check_interval_ms"] = _checkIntervalMs;
    out["next_check_remaining_ms"] = (_monitoring && (long)(_nextCheckMs - now) > 0) ? (_nextCheckMs - now) : 0;
    out["fail_count"] = _failCount;
    out["max_fail_count"] = _maxFailCount;
    out["cooldown_active"] = isInCooldown();
    out["cooldown_remaining_ms"] = cooldownRemainingMs();
    out["isr_hits"] = _isrHits;
    out["update_checks"] = _updateChecks;
    out["monitoring"] = _monitoring;
}