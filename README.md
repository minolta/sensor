# ESP8266 Multi-Sensor & Control Firmware (Version 249)

เฟิร์มแวร์สำหรับบอร์ด **NodeMCU / ESP8266** ที่ออกแบบมาเพื่อใช้ในระบบ **Smart Farm (SiriFarm)** และ **IoT Home Automation** รองรับการเชื่อมต่อเซนเซอร์หลากหลายชนิด การควบคุมรีเลย์/ปั๊มน้ำ ระบบแสงสว่างอัตโนมัติ การสั่งงานแอร์ (IR Midea) รวมถึงการตั้งค่าผ่าน Web UI และการอัปเดตเฟิร์มแวร์แบบไร้สาย (OTA)

---

## ✨ ความสามารถหลัก (Features)

* **การเชื่อมต่อและเครือข่าย**
  * รองรับการเชื่อมต่อ Wi-Fi สูงสุด 5 เครือข่าย (`ESP8266WiFiMulti`)
  * มีระบบ **AP Mode** อัตโนมัติหากเชื่อมต่อ Wi-Fi ไม่สำเร็จ
  * รองรับ **Standalone Mode** ทำงานแบบออฟไลน์ร่วมกับ GPS Time และตารางงาน (Job Scheduling)
  * ระบบ **Check-in** ส่งสถานะอุปกรณ์ไปยัง Server และตรวจสอบการเชื่อมต่อ (Ping & Auto-Reconnect)
  * รองรับ **OTA (Over-The-Air)** อัปเดตเฟิร์มแวร์ผ่าน HTTP
* **การอ่านค่าเซนเซอร์**
  * **SHT Sensor**: วัดอุณหภูมิและความชื้นสัมพัทธ์ (I2C)
  * **Soil Moisture Sensor**: วัดความชื้นในดิน พร้อมฟังก์ชัน Calibrate ค่าแห้ง/เปียก (`airvalue` / `wetvalue`)
  * **PZEM-004T v3.0**: วัดค่าพลังงานไฟฟ้า (V, I, P, E, F, PF, TDE)
  * **PM2.5 Sensor**: วัดค่าฝุ่น PM1.0, PM2.5, PM10
  * **Analog A0 / Pressure Sensor**: อ่านค่าแรงดัน (PSI / Bar) พร้อมระบบจูนค่า (`A0TUNE`)
  * **Ultrasonic Sensor**: วัดระยะทาง
  * **GPS**: ดึงค่าพิกัดและซิงค์เวลา
* **ระบบควบคุมและสั่งงานอัตโนมัติ**
  * **Water Flow & Pump Protection**: ตรวจจับการไหลของน้ำ ป้องกันปั๊มทำงานเมื่อไม่มีน้ำไหล (Dry-run protection) พร้อมระบบ Cooldown และตัดการทำงานเมื่อใช้น้ำเกินกำหนด (Water Limit)
  * **Port Timer Controller**: ควบคุมพอร์ต IO (Relay) แบบตั้งเวลาเปิด-ปิด
  * **Auto Light Control**: เปิด-ปิดไฟอัตโนมัติด้วยเซนเซอร์ PIR และระดับแสง (A0)
  * **IR AC Control (Midea)**: สั่งงานเปิด-ปิด ปรับอุณหภูมิ โหมด พัดลม สวิง และตั้งเวลาปิดแอร์ผ่านอินฟราเรด
  * **Fast Port**: ตรวจจับสัญญาณอินพุตค้างตามเวลาที่กำหนด
* **การแสดงผลและระบบบันทึก**
  * **OLED Display (SSD1306)**: แสดงสถานะการทำงาน IP อุณหภูมิ ความชื้น ระยะทาง และข้อความแจ้งเตือน
  * **TM1637 (4-Digit 7-Segment)**: แสดงเวลาปัจจุบันหรือปริมาณน้ำ
  * **Memory Log**: บันทึก Log การทำงานและ Error ไว้ในหน่วยความจำ พร้อมหน้าเว็บสำหรับเรียกดู
  * **Web Config**: หน้าเว็บจัดการไฟล์ `/config.cfg` (LittleFS) โดยไม่ต้องแก้โค้ด

---

## 📌 การกำหนดขาพอร์ต (Default Pinout)

| ขา (Pin) | หน้าที่หลัก / การใช้งาน |
| :--- | :--- |
| **D1 / D2** | I2C สำหรับจอ OLED (`0x3c`) และ SHT Sensor / หรือ Ultrasonic (`pingPin` / `inPin`) |
| **D3** | สถานะไฟ (Light Status) หรือ DHT Sensor |
| **D4** | IR LED สำหรับสั่งงานแอร์ (Midea) |
| **D5** | Water Flow Sensor / ปั๊มน้ำ / PIR / Soil Enable Pin |
| **D6** | Relay ควบคุมไฟ (Light Port) / TM1637 CLK / PM Sensor RX |
| **D7** | Relay ตัดน้ำ (`REALYPORT`) / TM1637 DIO / GPS RX |
| **D8** | GPS TX |
| **A0** | Analog Input (Soil Moisture / Pressure Sensor / Light Sensor) |
| **GPIO 2 (LED)** | On-board Status LED |

*(หมายเหตุ: พอร์ตต่างๆ สามารถปรับเปลี่ยนโหมด `INPUT`/`OUTPUT` และค่าเริ่มต้น `HIGH`/`LOW` ได้ผ่านหน้าตั้งค่า `/setconfigwww`)*

---

## 🌐 HTTP REST API Endpoints

### ข้อมูลสถานะและการตั้งค่า
* `GET /` — ดึงสถานะทั้งหมดของอุปกรณ์เป็น JSON (WiFi, Heap, Sensor, IO Status, Water Status)
* `GET /config` — ดึงข้อมูลการตั้งค่าปัจจุบันทั้งหมดจาก `/config.cfg`
* `GET /configdesc.json` — ดึงคำอธิบายพารามิเตอร์สำหรับการตั้งค่า
* `GET /setconfigwww` หรือ `/setwwwconfig` — เปิดหน้า Web UI สำหรับตั้งค่าอุปกรณ์
* `GET /setconfig?configname=<key>&value=<val>` — เพิ่มหรือแก้ไขค่า config
* `GET /removeconfig?configname=<key>` — ลบค่า config
* `GET /resetconfig` — รีเซ็ตการตั้งค่ากลับเป็นค่าเริ่มต้นและรีสตาร์ท

### ระบบและการเชื่อมต่อ
* `GET /scanwifi` — สแกนหาเครือข่าย Wi-Fi รอบข้าง
* `GET /ping?host=<ip>&reconnect=<0|1>` — ทดสอบการเชื่อมต่อ (Ping)
* `GET /checkin` — สั่งให้อุปกรณ์ Check-in ไปยัง Server ทันที
* `GET /ota` หรือ `/update` — สั่งอัปเดตเฟิร์มแวร์ OTA
* `GET /restart` หรือ `/reset` — รีสตาร์ทอุปกรณ์
* `GET /settimestamp?t=<unix_timestamp>` — ตั้งเวลาให้กับอุปกรณ์

### ระบบจัดการ Log
* `GET /logs` — เปิดหน้าเว็บดู Log การทำงาน
* `GET /logs.json` — ดึงข้อมูล Log เป็น JSON
* `GET /logs/clear` — ล้างข้อมูล Log ในหน่วยความจำ

### การควบคุมพอร์ต IO และระบบน้ำ
* `GET /run?port=<D1..D8|test>&value=<0|1>&delay=<sec>` — สั่งงานพอร์ต IO ตามเวลาที่กำหนด
* `GET /timer?time=<sec>&closetime=<msg>&l=<0|1>` — ตั้งเวลาทำงานผ่าน `Ktimer`
* `GET /api/water/status` — ดูสถานะระบบน้ำ การไหล และ Cooldown
* `GET /openwater?w=<liters>` — สั่งเปิดน้ำตามปริมาณลิตร
* `GET /stopfill` — หยุดการเติมน้ำ

### การ Calibrate ความชื้นในดิน
* `GET /findair` — บันทึกค่าความชื้นในอากาศ (0% - Dry)
* `GET /findwet` — บันทึกค่าความชื้นในน้ำ (100% - Wet)
* `GET /findsoi` — เริ่มโหมด Calibrate อัตโนมัติ (ทั้งค่าเปียกและแห้ง)

### การควบคุมแอร์ (Midea IR)
* `GET /ac` (หรือ `/midea`, `/setair`, `/settemp`) — ควบคุมแอร์ด้วยพารามิเตอร์:
  * `power`: `0` (ปิด), `1` (เปิด)
  * `temp`: `17` - `30`
  * `mode`: `0` (Auto), `1` (Cool), `2` (Dry), `3` (Fan), `4` (Heat)
  * `fan`: `0` (Auto), `1` (Low), `2` (Med), `3` (High)
  * `swing`: `0` (ปิด), `1` (เปิด)
  * `timer`: นาทีสำหรับตั้งเวลาปิด
* `GET /ac/on` หรือ `/onair` — เปิดแอร์ (รองรับ `temp`, `swing`, `timer`)
* `GET /ac/off` หรือ `/offair` — ปิดแอร์

### โหมด Standalone (Job Scheduling)
* `GET /addjob` — หน้าเว็บเพิ่ม/จัดการตารางงาน (Jobs)
* `GET /jobs` — ดูรายการ Job ทั้งหมด
* `GET /savejob` — บันทึก Job ใหม่ลง `/job.job`
* `GET /deletejob?id=<id>` — ลบ Job ตาม ID
* `GET /time` — ดูเวลาปัจจุบันจาก GPS และค่าอุณหภูมิ/ความชื้น

---

## ⚙️ การตั้งค่าที่สำคัญ (Configuration Keys)

ตัวอย่าง Key ที่สามารถตั้งค่าได้ผ่าน `/setconfigwww` หรือ `/setconfig`:

* **Wi-Fi**: `ssid`, `password` (รองรับถึง `ssid5`, `password5`), `wifitimeout`, `apmodetimeout`, `pinghost`
* **Server & OTA**: `checkinurl`, `checkintoken`, `otaurl`, `updatetimestampurl`, `checkintime`, `otatime`
* **เปิด/ปิดโมดูล (`0` หรือ `1`)**: `havesht`, `havedht`, `haveds`, `havea0`, `havepzem`, `havepmsensor`, `havegps`, `havesonic`, `haveoled`, `havetm`, `havesoisensor`, `havewater`, `havewaterlimit`, `haveir`, `havelight`, `havefastport`, `stanalone`
* **ระบบน้ำ**: `flowlow`, `flowchecktime`, `flowfailcount`, `flowwaittimes`, `waterlimitvalue`, `waterlimittime`, `wateridletime`
* **ระบบไฟอัตโนมัติ**: `lightpir`, `lightport`, `lightauto`, `lightdetectime`, `lightopentime`, `lightLightthreshold`