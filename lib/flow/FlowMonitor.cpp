#include "FlowMonitor.h"

// รหัสระดับ log สำหรับส่งต่อให้ callback ฝั่ง main.cpp (ไม่ต้องพึ่ง memlog.h โดยตรง)
constexpr int FLOW_LOG_ERROR = 1;

// ตัวชี้ singleton สำหรับให้ ISR (ฟังก์ชัน static) เข้าถึง instance ของคลาสได้
FlowMonitor *FlowMonitor::_instance = nullptr;

/**
 * @brief Interrupt Service Routine สำหรับเซ็นเซอร์วัดอัตราการไหล (Flow Sensor)
 * ถูกเรียกทุกครั้งที่เกิดพัลส์ตาม interruptMode เพื่อบวกตัวนับทั้งรอบปัจจุบันและสะสมทั้งหมด
 */
void IRAM_ATTR FlowMonitor::onFlowIsr()
{
    if (_instance)
    {
        _instance->_pulseWindow++;
        _instance->_pulseTotal++;
    }
}
int FlowMonitor::getCuurentToitalUse()
{
    return _instance->_pulseTotal;
}
int FlowMonitor::getCuurentUse()
{
    return _instance->_waterUse;
}
/**
 * @brief Interrupt Service Routine สำหรับขาจำกัดการใช้น้ำ (Water Limit)
 * นับจำนวนพัลส์การใช้น้ำ และล้างสถานะว่าไม่มีการใช้น้ำ (_idleWaterFlag = 0)
 */
void IRAM_ATTR FlowMonitor::onWaterLimitIsr()
{
    if (_instance)
    {
        _instance->_waterUse++;
        _instance->_idleWaterFlag = 0;
    }
}

/**
 * @brief เริ่มต้นใช้งานเซ็นเซอร์วัดการไหลบนขาที่กำหนด
 * ตั้งค่าขาเป็น INPUT_PULLUP และผูก interrupt เข้ากับ onFlowIsr
 *
 * @param flowPin ขา GPIO ที่ต่อสัญญาณพัลส์จาก flow sensor
 * @param interruptMode โหมดของ interrupt (เช่น FALLING, RISING, CHANGE)
 */
void FlowMonitor::begin(uint8_t flowPin, int interruptMode)
{
    _instance = this;
    pinMode(flowPin, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(flowPin), onFlowIsr, interruptMode);
}

/**
 * @brief ผูก interrupt เพิ่มเติมสำหรับขาตรวจจับ/จำกัดการใช้น้ำ
 *
 * @param limitPin ขา GPIO ของเซ็นเซอร์จำกัดน้ำ
 * @param interruptMode โหมดของ interrupt
 */
void FlowMonitor::attachWaterLimitPin(uint8_t limitPin, int interruptMode)
{
    _instance = this;
    pinMode(limitPin, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(limitPin), onWaterLimitIsr, interruptMode);
}

/**
 * @brief กำหนดค่าคอนฟิกของ FlowMonitor พร้อมปรับค่าขั้นต่ำให้ปลอดภัย
 * ป้องกันค่า failLimit, checkIntervalSec หรือ waitAfterFailSec เป็น 0 หรือติดลบ
 *
 * @param cfg โครงสร้างการตั้งค่าจากฝั่ง main/configdata
 */
void FlowMonitor::setConfig(const Config &cfg)
{
    _cfg = cfg;
    if (_cfg.failLimit <= 0)
        _cfg.failLimit = 3;
    if (_cfg.checkIntervalSec == 0)
        _cfg.checkIntervalSec = 5;
    if (_cfg.waitAfterFailSec == 0)
        _cfg.waitAfterFailSec = 1200;
}

/**
 * @brief ลงทะเบียน callback สำหรับบันทึก log และ task log โดยไม่ต้องผูกกับ memlog.h
 *
 * @param errLog ฟังก์ชันรับ log ข้อผิดพลาด (level, value, msg)
 * @param taskLog ฟังก์ชันรับ log การทำงานของงาน/พอร์ต (tag, value)
 */
void FlowMonitor::setLogCallbacks(LogFn errLog, TaskLogFn taskLog)
{
    _errLog = errLog;
    _taskLog = taskLog;
}

/**
 * @brief เตรียมเริ่มตรวจ flow ของพอร์ตเมื่อเปิดปั๊ม
 * ล้างพัลส์รอบเก่า (_pulseWindow) และตั้งเวลาตรวจรอบถัดไปตาม checkIntervalSec
 *
 * @param nowMs เวลาปัจจุบันจาก millis()
 * @param ioFlowCheckTimeMs ตัวแปรเก็บเวลาตรวจ flow ถัดไปของพอร์ต (อัปเดตให้)
 */
void FlowMonitor::armPort(unsigned long nowMs, unsigned long &ioFlowCheckTimeMs)
{
    noInterrupts();
    _pulseWindow = 0;
    interrupts();
    ioFlowCheckTimeMs = nowMs + (_cfg.checkIntervalSec * 1000UL);
}

/**
 * @brief อ่านและรีเซ็ตจำนวนพัลส์ที่นับได้ในช่วงเวลาตรวจสอบล่าสุด (atomic)
 *
 * @return จำนวนพัลส์สะสมตั้งแต่รอบก่อน
 */
int FlowMonitor::consumePulses()
{
    noInterrupts();
    int v = (int)_pulseWindow;
    _pulseWindow = 0;
    interrupts();
    return v;
}

/**
 * @brief อ่านจำนวนพัลส์สะสมทั้งหมดตั้งแต่เริ่มทำงาน (atomic)
 *
 * @return จำนวนพัลส์ทั้งหมด
 */
unsigned long FlowMonitor::totalPulses() const
{
    noInterrupts();
    unsigned long v = _pulseTotal;
    interrupts();
    return v;
}

/**
 * @brief อ่านและรีเซ็ตตัวนับการใช้น้ำจากขา water limit (atomic)
 *
 * @return จำนวนพัลส์การใช้น้ำที่สะสมไว้
 */
int FlowMonitor::consumeWaterUse()
{
    noInterrupts();
    int v = _waterUse;
    _waterUse = 0;
    interrupts();
    return v;
}

/**
 * @brief ตรวจสอบว่าพอร์ตยังติดช่วงพัก (cooldown) จากการที่น้ำไม่ไหลอยู่หรือไม่
 * ใช้ผลต่างแบบ signed long เพื่อรองรับกรณี millis() วนรอบ (wrap-around)
 *
 * @param nowMs เวลาปัจจุบันจาก millis()
 * @param flowFailTimeMs เวลาสิ้นสุดช่วงพักของพอร์ต
 * @return true ถ้ายังอยู่ในช่วงพัก, false ถ้าเปิดใช้งานได้
 */
bool FlowMonitor::isPortBlocked(unsigned long nowMs, unsigned long flowFailTimeMs) const
{
    return flowFailTimeMs != 0 && (long)(flowFailTimeMs - nowMs) > 0;
}

/**
 * @brief คำนวณเวลาพักที่เหลืออยู่เป็นวินาที (ปัดขึ้นเป็นวินาทีเต็ม)
 *
 * @param nowMs เวลาปัจจุบันจาก millis()
 * @param flowFailTimeMs เวลาสิ้นสุดช่วงพักของพอร์ต
 * @return จำนวนวินาทีที่เหลือ (0 ถ้าไม่ได้ติดพัก)
 */
unsigned long FlowMonitor::remainingBlockSec(unsigned long nowMs,
                                             unsigned long flowFailTimeMs) const
{
    if (!isPortBlocked(nowMs, flowFailTimeMs))
        return 0;
    return (flowFailTimeMs - nowMs + 999UL) / 1000UL;
}

/**
 * @brief ตรวจสถานะการไหลของน้ำสำหรับพอร์ตที่กำหนด
 * จัดการเงื่อนไขปิดใช้งาน, พอร์ตไม่ได้รัน, ติดช่วงพัก, arm รอบแรก,
 * นับจำนวนครั้งที่น้ำไม่ไหล, ตั้งเวลาพักยาวเมื่อครบ failLimit และตั้งรอบตรวจถัดไปเมื่อไหลปกติ
 *
 * @param portIndex ดัชนีของพอร์ตในอาร์เรย์ ports[]
 * @param portRunning สถานะว่าพอร์ตกำลังเปิดทำงานอยู่หรือไม่
 * @param nowMs เวลาปัจจุบันจาก millis()
 * @param ioFlowCheckTimeMs เวลาตรวจรอบถัดไป (อัปเดตให้)
 * @param ioFlowFailCount ตัวนับจำนวนครั้งที่น้ำไม่ไหล (อัปเดตให้)
 * @param ioFlowFailTimeMs เวลาสิ้นสุดช่วงพักยาว (อัปเดตให้)
 * @param outStopPort เอาต์พุตบอกผู้เรียกให้สั่งปิดพอร์ตทันทีหาก flow ผิดปกติ
 * @return CheckResult รายละเอียดผลการตรวจและข้อความแจ้งเตือน/error
 */
FlowMonitor::CheckResult FlowMonitor::checkPort(int portIndex,
                                                bool portRunning,
                                                unsigned long nowMs,
                                                unsigned long &ioFlowCheckTimeMs,
                                                unsigned long &ioFlowFailCount,
                                                unsigned long &ioFlowFailTimeMs,
                                                bool &outStopPort)
{
    CheckResult res;
    outStopPort = false;

    // ข้ามถ้าไม่ได้เปิดใช้งานระบบตรวจ flow
    if (!_cfg.enabled)
    {
        res.skipReason = SKIP_DISABLED;
        return res;
    }

    // ข้ามถ้าพอร์ตไม่ได้เปิดอยู่
    if (!portRunning)
    {
        res.skipReason = SKIP_PORT_NOT_RUNNING;
        return res;
    }

    // ข้ามและส่งเวลาที่ถูกบล็อกกลับไป หากยังอยู่ในช่วงพักจากการ fail
    if (isPortBlocked(nowMs, ioFlowFailTimeMs))
    {
        res.skipReason = SKIP_IN_COOLDOWN;
        res.blockUntilMs = ioFlowFailTimeMs;
        return res;
    }

    // ถ้ายังไม่เคยตั้งเวลาตรวจรอบแรก ให้ arm ก่อนเพื่อให้น้ำมีเวลาไหล
    if (ioFlowCheckTimeMs == 0)
    {
        armPort(nowMs, ioFlowCheckTimeMs);
        res.skipReason = SKIP_NOT_DUE;
        res.nextCheckMs = ioFlowCheckTimeMs;
        return res;
    }

    // ยังไม่ถึงรอบเวลาตรวจสอบถัดไป
    if ((long)(ioFlowCheckTimeMs - nowMs) > 0)
    {
        res.skipReason = SKIP_NOT_DUE;
        res.nextCheckMs = ioFlowCheckTimeMs;
        return res;
    }

    res.checked = true;
    if (_taskLog)
        _taskLog("flow", portIndex);

    int pulses = consumePulses();
    res.pulses = pulses;

    // กรณีพัลส์น้อยกว่าหรือเท่ากับเกณฑ์ขั้นต่ำ -> ถือว่าน้ำไม่ไหล/ไหลผิดปกติ
    if (pulses <= _cfg.flowLow)
    {
        outStopPort = true;
        res.flowOk = false;
        ioFlowFailCount++;

        if ((int)ioFlowFailCount >= _cfg.failLimit)
        {
            // ครบจำนวนครั้งที่กำหนด -> ตั้งเวลาหยุดพักยาวและรีเซ็ตตัวนับรอบ
            res.trippedLongStop = true;
            res.error = "Flow fail count is  " + String(ioFlowFailCount) +
                        " spend " + String(_cfg.waitAfterFailSec);
            ioFlowFailTimeMs = nowMs + (_cfg.waitAfterFailSec * 1000UL);
            ioFlowFailCount = 0;
            if (_errLog)
                _errLog(FLOW_LOG_ERROR, _cfg.failLimit, res.error);
        }
        else
        {
            // ยังไม่ครบเกณฑ์พักยาว -> แจ้งปิดปั๊มรอบนี้และเก็บ log
            res.message = "Open pump but no flow off pump";
            res.error = "Have flow " + String(pulses) + " < " +
                        String(_cfg.flowLow) + " off pump ";
            if (_errLog)
                _errLog(FLOW_LOG_ERROR, pulses, res.error);
        }

        res.failCount = ioFlowFailCount;
        res.blockUntilMs = ioFlowFailTimeMs;
        ioFlowCheckTimeMs = 0; // รอ arm ใหม่เมื่อเปิดพอร์ตครั้งถัดไป
        return res;
    }

    // กรณีน้ำไหลปกติ -> ล้างตัวนับ fail/เวลาพัก และนัดเวลาตรวจรอบถัดไป
    res.flowOk = true;
    res.message = "Have flow " + String(pulses) + " > " +
                  String(_cfg.flowLow) + " runok set next check ";
    ioFlowFailCount = 0;
    ioFlowFailTimeMs = 0;
    ioFlowCheckTimeMs = nowMs + (_cfg.checkIntervalSec * 1000UL);
    res.nextCheckMs = ioFlowCheckTimeMs;
    return res;
}