#include <Arduino.h>
#ifndef CONFIGHTML_H
#define CONFIGHTML_H
const char configfile_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
  <head>
    <meta charset="UTF-8" />
    <title>Sensor Telemetry</title>
    <meta name="viewport" content="width=device-width,initial-scale=1" />
    <style>
      * {
        box-sizing: border-box;
      }
      body {
        font-family: Segoe UI, Roboto, Arial, sans-serif;
        margin: 0;
        padding: 20px;
        font-size: 14px;
        color: #e2e8f0;
        background: #0a0e1a;
        min-height: 100vh;
      }
      .page {
        max-width: 1200px;
        margin: 0 auto;
      }
      .topbar {
        margin-bottom: 20px;
      }
      .title-row {
        display: flex;
        flex-wrap: wrap;
        align-items: center;
        gap: 12px;
        margin-bottom: 18px;
      }
      .title-row h1 {
        margin: 0;
        font-size: 1.5rem;
        font-weight: 600;
        color: #22d3ee;
        letter-spacing: 0.01em;
      }
      .badge {
        display: inline-flex;
        align-items: center;
        gap: 6px;
        padding: 4px 12px;
        border-radius: 999px;
        font-size: 0.75rem;
        font-weight: 600;
      }
      .badge.online {
        background: rgba(34, 197, 94, 0.15);
        color: #4ade80;
        border: 1px solid rgba(74, 222, 128, 0.35);
      }
      .badge.offline {
        background: rgba(239, 68, 68, 0.15);
        color: #f87171;
        border: 1px solid rgba(248, 113, 113, 0.35);
      }
      .badge:before {
        content: "";
        width: 8px;
        height: 8px;
        border-radius: 50%;
        background: currentColor;
      }
      .btn-logs {
        margin-left: auto;
        padding: 8px 16px;
        background: #7c3aed;
        color: #fff;
        text-decoration: none;
        border-radius: 8px;
        font-size: 0.82rem;
        font-weight: 600;
      }
      .btn-logs:hover {
        background: #6d28d9;
      }
      .meta-row {
        display: grid;
        grid-template-columns: repeat(auto-fit, minmax(150px, 1fr));
        gap: 14px;
        padding: 16px 18px;
        background: #121826;
        border: 1px solid #1e293b;
        border-radius: 12px;
      }
      .meta-row label {
        display: block;
        font-size: 0.65rem;
        color: #64748b;
        letter-spacing: 0.06em;
        margin-bottom: 4px;
      }
      .meta-row span {
        font-size: 1rem;
        font-weight: 600;
        color: #f1f5f9;
        word-break: break-word;
      }
      .meta-ip {
        font-family: Consolas, monospace;
        color: #22d3ee !important;
      }
      .meta-ssid {
        font-family: Consolas, monospace;
        color: #38bdf8 !important;
      }
      .main-grid {
        display: grid;
        grid-template-columns: 1fr 1.4fr;
        gap: 20px;
        align-items: start;
      }
      .panel {
        background: #121826;
        border: 1px solid #1e293b;
        border-radius: 12px;
        padding: 18px;
      }
      .panel h2 {
        margin: 0 0 14px;
        font-size: 1rem;
        font-weight: 600;
        color: #f8fafc;
        display: flex;
        align-items: center;
        gap: 8px;
      }
      .panel h2:before {
        content: "";
        width: 4px;
        height: 18px;
        background: #3b82f6;
        border-radius: 2px;
      }
      .tel-grid {
        display: grid;
        grid-template-columns: 1fr 1fr;
        gap: 12px;
      }
      .tel-card {
        position: relative;
        background: #151c2e;
        border: 1px solid #1e293b;
        border-left: 3px solid #3b82f6;
        border-radius: 10px;
        padding: 14px 14px 12px;
        min-height: 88px;
      }
      .tel-card .lbl {
        font-size: 0.62rem;
        color: #64748b;
        letter-spacing: 0.05em;
        margin-bottom: 6px;
      }
      .tel-card .val {
        font-size: 1.35rem;
        font-weight: 700;
        color: #f8fafc;
        line-height: 1.2;
      }
      .tel-card .ico {
        position: absolute;
        top: 12px;
        right: 12px;
        font-size: 1.1rem;
        opacity: 0.85;
      }
      .tbl-wrap {
        overflow-x: auto;
        border-radius: 10px;
        border: 1px solid #1e293b;
      }
      table {
        width: 100%;
        border-collapse: collapse;
        font-size: 0.8rem;
      }
      #customers thead th,
      #powerTbl thead th,
      #portsTbl thead th {
        background: #0f172a;
        color: #64748b;
        font-weight: 600;
        font-size: 0.68rem;
        text-transform: uppercase;
        letter-spacing: 0.05em;
        padding: 10px 10px;
        text-align: left;
        border-bottom: 1px solid #1e293b;
      }
      #powerTbl thead th:last-child,
      #powerTbl tbody td:last-child,
      #portsTbl thead th:last-child,
      #portsTbl tbody td:last-child {
        text-align: right;
      }
      #powerTbl tbody td,
      #portsTbl tbody td {
        padding: 9px 10px;
        border-bottom: 1px solid #1e293b;
        color: #cbd5e1;
      }
      #powerTbl tbody tr:last-child td,
      #portsTbl tbody tr:last-child td {
        border-bottom: none;
      }
      #powerTbl tbody tr:hover,
      #portsTbl tbody tr:hover {
        background: rgba(59, 130, 246, 0.06);
      }
      .port-name {
        font-family: Consolas, monospace;
        font-weight: 700;
        color: #f8fafc;
      }
      .logic-tag {
        display: inline-block;
        padding: 2px 8px;
        border-radius: 6px;
        font-family: Consolas, monospace;
        font-size: 0.72rem;
        font-weight: 700;
      }
      .logic-high {
        background: rgba(34, 197, 94, 0.16);
        color: #4ade80;
        border: 1px solid rgba(74, 222, 128, 0.35);
      }
      .logic-low {
        background: rgba(148, 163, 184, 0.12);
        color: #94a3b8;
        border: 1px solid rgba(148, 163, 184, 0.25);
      }
      .rem-sec {
        font-family: Consolas, monospace;
        font-weight: 700;
        color: #38bdf8;
      }
      .pwr-key {
        font-family: Consolas, monospace;
        color: #94a3b8;
        font-size: 0.75rem;
      }
      .pwr-val {
        font-family: Consolas, monospace;
        font-weight: 700;
        font-size: 0.92rem;
        color: #22d3ee;
      }
      .pwr-unit {
        color: #64748b;
        font-size: 0.75rem;
        margin-left: 4px;
      }
      #customers tbody td {
        padding: 8px;
        border-bottom: 1px solid #1e293b;
        vertical-align: middle;
        color: #cbd5e1;
      }
      #customers tbody tr:hover {
        background: rgba(59, 130, 246, 0.06);
      }
      #customers tbody td:first-child {
        font-weight: 600;
        color: #e2e8f0;
        white-space: nowrap;
        font-family: Consolas, monospace;
        font-size: 0.78rem;
      }
      .cfg-val {
        color: #38bdf8;
        font-family: Consolas, monospace;
        font-size: 0.78rem;
        word-break: break-all;
      }
      input[type="text"] {
        width: 100%;
        padding: 7px 10px;
        border: 1px solid #334155;
        border-radius: 6px;
        font-size: 0.78rem;
        background: #0f172a;
        color: #e2e8f0;
        min-width: 80px;
      }
      input[type="text"]:focus {
        outline: none;
        border-color: #3b82f6;
        box-shadow: 0 0 0 2px rgba(59, 130, 246, 0.25);
      }
      .toolbar {
        display: flex;
        flex-wrap: wrap;
        align-items: center;
        gap: 10px;
        margin-top: 14px;
        padding: 12px;
        background: #0f172a;
        border-radius: 8px;
        border: 1px dashed #334155;
      }
      .toolbar span {
        font-weight: 600;
        color: #94a3b8;
        font-size: 0.82rem;
      }
      .btn {
        display: inline-block;
        padding: 6px 12px;
        border: none;
        border-radius: 6px;
        cursor: pointer;
        font-size: 0.75rem;
        font-weight: 600;
        margin: 0;
      }
      .btn-add {
        background: #2563eb;
        color: #fff;
      }
      .btn-add:hover {
        background: #1d4ed8;
      }
      .btn-set {
        background: #2563eb;
        color: #fff;
        padding: 5px 14px;
      }
      .btn-set:hover {
        background: #1d4ed8;
      }
      .btn-rm {
        background: transparent;
        color: #f87171;
        border: 1px solid #7f1d1d;
        padding: 5px 12px;
      }
      .btn-rm:hover {
        background: rgba(239, 68, 68, 0.12);
      }
      .btn-reset {
        background: transparent;
        color: #fca5a5;
        border: 1px solid #7f1d1d;
        padding: 8px 18px;
      }
      .btn-reset:hover {
        background: rgba(239, 68, 68, 0.12);
      }
      .footer-actions {
        margin-top: 16px;
        display: flex;
        justify-content: flex-end;
      }
      .navlinks {
        margin-top: 10px;
        font-size: 0.78rem;
      }
      .navlinks a {
        color: #64748b;
        margin-right: 12px;
        text-decoration: none;
      }
      .navlinks a:hover {
        color: #38bdf8;
      }
      .sub-h {
        margin: 18px 0 10px;
        font-size: 0.9rem;
        font-weight: 600;
        color: #f8fafc;
        display: flex;
        align-items: center;
        gap: 8px;
      }
      .sub-h:before {
        content: "";
        width: 4px;
        height: 16px;
        background: #3b82f6;
        border-radius: 2px;
      }
      #status {
        width: 100%;
        border-collapse: collapse;
        font-size: 0.78rem;
      }
      #status td {
        padding: 7px 8px;
        border-bottom: 1px solid #1e293b;
        vertical-align: top;
      }
      #status td:first-child {
        color: #64748b;
        font-weight: 600;
        white-space: nowrap;
        width: 42%;
      }
      #status .sv {
        color: #38bdf8;
        font-family: Consolas, monospace;
        word-break: break-all;
      }
      @media (max-width: 900px) {
        .main-grid {
          grid-template-columns: 1fr;
        }
        .meta-row {
          grid-template-columns: repeat(2, 1fr);
        }
        .tel-grid {
          grid-template-columns: 1fr;
        }
      }
      @media (max-width: 520px) {
        body {
          padding: 12px;
        }
        .meta-row {
          grid-template-columns: 1fr;
        }
        .title-row h1 {
          font-size: 1.2rem;
        }
        .btn-logs {
          margin-left: 0;
        }
      }
    </style>

    <script>
      function deleteallconfig() {
        var xhr = new XMLHttpRequest();
        xhr.open("GET", "/resetconfig", true);
        xhr.send();
      }
      function reset() {
        var xhr = new XMLHttpRequest();
        xhr.open("GET", "/restart", true);
        xhr.send();
      }
      function remove(config) {
        var xhr = new XMLHttpRequest();
        xhr.open("GET", "/removeconfig?configname=" + config, true);

        xhr.addEventListener("readystatechange", () => {
          console.log(xhr.readystate);
          if (xhr.readyState === 4 && xhr.status === 200) {
            console.log(xhr.responseText);
            location.reload();
          }
        });
        xhr.send();
      }
      function escHtml(s) {
        return String(s)
          .replace(/&/g, "&amp;")
          .replace(/"/g, "&quot;")
          .replace(/'/g, "&#39;")
          .replace(/</g, "&lt;");
      }
      function makeConfigRow(k, v, desc) {
        k = String(k);
        v = String(v);
        desc = desc || "";
        var tr = document.createElement("tr");
        var td0 = document.createElement("td");
        td0.textContent = k;
        if (desc) td0.title = desc;
        var tdDesc = document.createElement("td");
        tdDesc.textContent = desc;
        var td1 = document.createElement("td");
        var lbl = document.createElement("span");
        lbl.className = "cfg-val";
        lbl.id = k + "value";
        lbl.textContent = v;
        td1.appendChild(lbl);
        var td2 = document.createElement("td");
        var inp = document.createElement("input");
        inp.id = k;
        inp.type = "text";
        inp.value = v;
        td2.appendChild(inp);
        var td3 = document.createElement("td");
        var btnSave = document.createElement("button");
        btnSave.className = "btn btn-set";
        btnSave.type = "button";
        btnSave.textContent = "Set";
        btnSave.onclick = function () {
          setvalue(this, k, "");
        };
        td3.appendChild(btnSave);
        var td4 = document.createElement("td");
        var btnDel = document.createElement("button");
        btnDel.className = "btn btn-rm";
        btnDel.type = "button";
        btnDel.textContent = "Remove";
        btnDel.onclick = function () {
          remove(k);
        };
        td4.appendChild(btnDel);
        tr.appendChild(td0);
        tr.appendChild(tdDesc);
        tr.appendChild(td1);
        tr.appendChild(td2);
        tr.appendChild(td3);
        tr.appendChild(td4);
        return tr;
      }
      function insertConfigRow(k, v, desc) {
        var rows = document.getElementById("cfgrows");
        if (!rows) return;
        rows.appendChild(makeConfigRow(k, v, desc));
      }
      function add() {
        var xhr = new XMLHttpRequest();
        var input = document.getElementById("newconfigname");
        var value = document.getElementById("newvalue");
        xhr.open(
          "GET",
          "/setconfig?configname=" +
            encodeURIComponent(input.value) +
            "&value=" +
            encodeURIComponent(value.value),
          true
        );
        xhr.addEventListener("readystatechange", () => {
          console.log(xhr.readystate);
          if (xhr.readyState === 4 && xhr.status === 200) {
            console.log(xhr.responseText);
            var o = JSON.parse(xhr.responseText);
            insertConfigRow(o.setconfig, o.value, "Custom config key");
            input.value = "";
            value.value = "";
          }
        });
        xhr.send();
      }
      function setvalue(element, configname, value) {
        console.log("Call", element);
        var xhr = new XMLHttpRequest();
        var input = document.getElementById(configname);

        xhr.open(
          "GET",
          "/setconfig?configname=" + configname + "&value=" + input.value,
          true
        );
        xhr.addEventListener("readystatechange", () => {
          console.log(xhr.readystate);
          if (xhr.readyState === 4 && xhr.status === 200) {
            console.log(xhr.responseText);
            var o = JSON.parse(xhr.responseText);
            var showvalue = document.getElementById(configname + "value");
            console.log("Showvalue", showvalue);
            console.log("O", o);
            showvalue.innerHTML = o.value;
          } else if (xhr.readyState === 4) {
            console.log("could not fetch the data");
          }
        });
        xhr.send();
      }

      function exportConfig() {
        fetch("/config")
          .then(function (r) {
            return r.blob();
          })
          .then(function (b) {
            var a = document.createElement("a");
            a.href = URL.createObjectURL(b);
            a.download = "config.json";
            a.click();
          })
          .catch(function (e) {
            alert("Export failed: " + e);
          });
      }
      function importConfig(evt) {
        var file = evt.target.files[0];
        if (!file) return;
        var reader = new FileReader();
        reader.onload = function (e) {
          try {
            var data = JSON.parse(e.target.result);
            var keys = Object.keys(data);
            var promises = keys.map(function (k) {
              return fetch(
                "/setconfig?configname=" +
                  encodeURIComponent(k) +
                  "&value=" +
                  encodeURIComponent(data[k])
              );
            });
            Promise.all(promises)
              .then(function () {
                alert("Config imported successfully");
                loadConfigTable();
              })
              .catch(function (err) {
                alert("Import error: " + err);
              });
          } catch (err) {
            alert("Invalid JSON file format");
          }
        };
        reader.readAsText(file);
      }

      function triggerOTA() {
        if (!confirm("Trigger Direct OTA update now?")) return;
        fetch("/ota")
          .then(function (r) {
            return r.json();
          })
          .then(function (d) {
            alert("OTA triggered: " + (d.message || "Started"));
          })
          .catch(function (e) {
            alert("OTA request failed: " + e);
          });
      }
      function triggerrestart() {
        if (!confirm("Restart now?")) return;
        fetch("/restart")
          .then(function (r) {
            return r.json();
          })
          .then(function (d) {
            alert("Restart: " + (d.message || "Started"));
          })
          .catch(function (e) {
            alert("Restart failed: " + e);
          });
      }
      function loadConfigTable() {
        var rows = document.getElementById("cfgrows");
        if (!rows) return;
        fetch("/config")
          .then(function (r) {
            if (!r.ok) throw new Error("config " + r.status);
            return r.text();
          })
          .then(function (text) {
            if (!text || !text.trim()) throw new Error("empty config response");
            var cfg = JSON.parse(text);
            return fetch("/configdesc.json")
              .then(function (r) {
                return r.ok ? r.json() : {};
              })
              .catch(function () {
                return {};
              })
              .then(function (desc) {
                var keys = Object.keys(cfg).sort(),
                  i,
                  k,
                  v;
                rows.innerHTML = "";
                for (i = 0; i < keys.length; i++) {
                  k = keys[i];
                  v = String(cfg[k]);
                  rows.appendChild(makeConfigRow(k, v, desc[k]));
                }
              });
          })
          .catch(function (e) {
            rows.innerHTML =
              '<tr><td colspan="6">Failed to load config (' +
              escHtml(String(e)) +
              " )</td></tr>";
          });
      }
      function fmtVal(v, unit) {
        if (v === null || v === undefined || v === "") return "—";
        if (typeof v === "number" && isNaN(v)) return "—";
        return unit ? v + " " + unit : String(v);
      }
      function fmtNum(v, dec) {
        if (v === null || v === undefined || v === "") return "—";
        var n = Number(v);
        if (isNaN(n)) return String(v);
        return n.toFixed(dec);
      }
      function fmtLogicBadge(v) {
        var s = v === null || v === undefined || v === "" ? "—" : String(v);
        var cls = s.toUpperCase() === "HIGH" ? "logic-high" : "logic-low";
        return '<span class="logic-tag ' + cls + '">' + escHtml(s) + "</span>";
      }
      function fmtUptime(sec) {
        sec = Number(sec) || 0;
        var d = Math.floor(sec / 86400);
        sec %= 86400;
        var h = Math.floor(sec / 3600);
        sec %= 3600;
        var m = Math.floor(sec / 60);
        var s = sec % 60;
        var p = [];
        if (d > 0) p.push(d + "d");
        if (h > 0 || d > 0) p.push(h + "h");
        if (m > 0 || h > 0 || d > 0) p.push(m + "m");
        p.push(s + "s");
        return p.join(" ");
      }
      function buildTelemetry() {
        var g = document.getElementById("telGrid");
        if (!g) return;
        var items = [
            { k: "t", lbl: "TEMPERATURE", u: "°C", i: "🌡" },
            { k: "h", lbl: "HUMIDITY", u: "%", i: "💧" },
            { k: "psi", lbl: "PRESSURE", u: "psi", i: "🎈" },
            { k: "volts", lbl: "VOLTAGE", u: "V", i: "⚡" },
            { k: "currentflow", lbl: "FLOW RATE", u: "Hz", i: "🌊" },
            { k: "totalflow", lbl: "TOTAL FLOW", u: "", i: "📊" },
            { k: "pm25", lbl: "PM 2.5", u: "", i: "🌫" },
            { k: "signal", lbl: "WIFI RSSI", u: "dBm", i: "📶" },
          ],
          h = "",
          i;
        for (i = 0; i < items.length; i++) {
          h +=
            '<div class="tel-card"><div class="lbl">' +
            items[i].lbl +
            '</div><div class="val" id="tel_' +
            items[i].k +
            '">—</div><div class="ico">' +
            items[i].i +
            "</div></div>";
        }
        g.innerHTML = h;
      }
      function buildPowerTable() {
        var p = document.getElementById("powerRows");
        if (!p) return;
        var items = [
            { k: "v", lbl: "Voltage (แรงดันไฟฟ้า)", u: "V" },
            { k: "i", lbl: "Current (กระแสไฟฟ้า)", u: "A" },
            { k: "p", lbl: "Power (กำลังไฟฟ้า)", u: "W" },
            { k: "e", lbl: "Total Energy (พลังงานสะสม)", u: "kWh" },
            { k: "tde", lbl: "Today Energy (พลังงานวันนี้)", u: "kWh" },
          ],
          h = "",
          i;
        for (i = 0; i < items.length; i++) {
          h +=
            "<tr><td>" +
            items[i].lbl +
            '</td><td class="pwr-key">' +
            items[i].k +
            '</td><td><span class="pwr-val" id="pwr_' +
            items[i].k +
            '">—</span><span class="pwr-unit">' +
            items[i].u +
            "</span></td></tr>";
        }
        p.innerHTML = h;
      }
      function updatePortsTable(o) {
        var tb = document.getElementById("portsRows");
        if (!tb) return;
        var list =
          o &&
          o.ports_status &&
          Array.isArray(o.ports_status.ports)
            ? o.ports_status.ports
            : [];
        var validPorts = list.filter(function (item) {
          return item && item.port !== null && item.port !== undefined && String(item.port).trim() !== "";
        });
        if (!validPorts.length) {
          tb.innerHTML = '<tr><td colspan="4" style="color:#64748b;text-align:center;">No active ports</td></tr>';
          return;
        }
        var h = "",
          i,
          item,
          rem;
        for (i = 0; i < validPorts.length; i++) {
          item = validPorts[i];
          rem =
            item.remaining_sec !== null && item.remaining_sec !== undefined
              ? item.remaining_sec + " s"
              : "—";
          h +=
            '<tr><td class="port-name">' +
            escHtml(item.port) +
            "</td><td>" +
            fmtLogicBadge(item.init_logic) +
            "</td><td>" +
            fmtLogicBadge(item.logic) +
            '</td><td class="rem-sec">' +
            escHtml(rem) +
            "</td></tr>";
        }
        tb.innerHTML = h;
      }
      function buildStatusTable() {
        var s = document.getElementById("statusRows");
        if (!s) return;
        var fields = [
            ["name", "name"],
            ["ip", "ip"],
            ["ssid", "ssid"],
            ["version", "version"],
            ["heap", "heap"],
            ["uptime", "uptime"],
            ["d1", "d1"],
            ["d2", "d2"],
            ["d3", "d3"],
            ["d4", "d4"],
            ["d5", "d5"],
            ["d6", "d6"],
            ["d7", "d7"],
            ["d8", "d8"],
            ["a0", "a0"],
            ["t", "t"],
            ["h", "h"],
            ["flow", "flow"],
            ["message", "message"],
            ["errormessage", "errormessage"],
            ["timestamp", "localtimestamp"],
            ["fd", "fulldate"],
          ],
          h = "",
          i;
        for (i = 0; i < fields.length; i++) {
          h +=
            "<tr><td>" +
            fields[i][0] +
            '</td><td><span class="sv" id="lv_' +
            fields[i][0] +
            '">—</span></td></tr>';
        }
        s.innerHTML = h;
      }
      function extractIp(o) {
        if (!o || typeof o !== "object") return "";
        var keys = ["ip", "local_ip", "sta_ip", "wifi_ip"],
          i;
        for (i = 0; i < keys.length; i++) {
          if (keys[i] in o && o[keys[i]] !== null && o[keys[i]] !== undefined && String(o[keys[i]]).trim() !== "") {
            return String(o[keys[i]]);
          }
        }
        return "";
      }
      function extractSsid(o) {
        if (!o || typeof o !== "object") return "";
        var keys = ["ssid", "wifi_ssid", "sta_ssid"],
          i;
        for (i = 0; i < keys.length; i++) {
          if (keys[i] in o && o[keys[i]] !== null && o[keys[i]] !== undefined && String(o[keys[i]]).trim() !== "") {
            return String(o[keys[i]]);
          }
        }
        return "";
      }
      function updateStatus(o) {
        var el,
          n = document.getElementById("devName"),
          ipEl = document.getElementById("devIp"),
          ssidEl = document.getElementById("devSsd"),
          v = document.getElementById("devVersion");
        var u = document.getElementById("devUptime"),
          h = document.getElementById("devHeap");
        var b = document.getElementById("onlineBadge");
        if (n)
          n.textContent =
            "name" in o && o.name !== ""
              ? o.name
              : "description" in o
              ? o.description
              : "—";
        var ipVal = extractIp(o);
        if (ipEl && ipVal) ipEl.textContent = ipVal;
        var ssidVal = extractSsid(o);
        if (ssidEl && ssidVal) ssidEl.textContent = ssidVal;
        if (v && "version" in o) v.textContent = o.version;
        if (u && "uptime" in o) u.textContent = fmtUptime(o.uptime);
        if (h && "heap" in o) h.textContent = o.heap;
        if (b) {
          b.className = "badge online";
          b.textContent = "Online";
        }
        var tel = [
            { k: "t", u: "°C" },
            { k: "h", u: "%" },
            { k: "psi", u: "psi" },
            { k: "volts", u: "V" },
            { k: "currentflow", u: "Hz" },
            { k: "totalflow", u: "" },
            { k: "pm25", u: "" },
            { k: "signal", u: "dBm" },
          ],
          i;
        for (i = 0; i < tel.length; i++) {
          el = document.getElementById("tel_" + tel[i].k);
          if (el && tel[i].k in o)
            el.textContent = fmtVal(o[tel[i].k], tel[i].u);
        }
        var pwr = [
          { k: "v", d: 2 },
          { k: "i", d: 3 },
          { k: "p", d: 2 },
          { k: "e", d: 3 },
          { k: "tde", d: 3 },
        ];
        for (i = 0; i < pwr.length; i++) {
          el = document.getElementById("pwr_" + pwr[i].k);
          if (el && pwr[i].k in o) {
            el.textContent = fmtNum(o[pwr[i].k], pwr[i].d);
          }
        }
        updatePortsTable(o);
        var live = [
          ["name", "name"],
          ["ip", "ip"],
          ["ssid", "ssid"],
          ["version", "version"],
          ["heap", "heap"],
          ["uptime", "uptime"],
          ["d1", "d1"],
          ["d2", "d2"],
          ["d3", "d3"],
          ["d4", "d4"],
          ["d5", "d5"],
          ["d6", "d6"],
          ["d7", "d7"],
          ["d8", "d8"],
          ["a0", "a0"],
          ["t", "t"],
          ["h", "h"],
          ["flow", "flow"],
          ["message", "message"],
          ["errormessage", "errormessage"],
          ["timestamp", "localtimestamp"],
          ["fd", "fulldate"],
        ];
        for (i = 0; i < live.length; i++) {
          el = document.getElementById("lv_" + live[i][0]);
          if (el) {
            if (live[i][0] === "ip" && ipVal) {
              el.textContent = ipVal;
            } else if (live[i][0] === "ssid" && ssidVal) {
              el.textContent = ssidVal;
            } else if (live[i][1] in o) {
              var val = o[live[i][1]];
              if (live[i][0] === "uptime") val = fmtUptime(val);
              el.textContent = String(val);
            }
          }
        }
      }
      function pollStatus() {
        var x = new XMLHttpRequest();
        x.open("GET", "/", true);
        x.onload = function () {
          if (x.status !== 200) {
            setOffline();
            return;
          }
          try {
            updateStatus(JSON.parse(x.responseText));
          } catch (e) {
            setOffline();
          }
        };
        x.onerror = setOffline;
        x.send();
      }
      function sendOnAir() {
        var tmp = document.getElementById("ac_tmp").value || 25;
        var timer = document.getElementById("ac_timer").value || 0;
        var swing = document.getElementById("ac_swing").value || 0;
        var url =
          "/onair?tmp=" +
          encodeURIComponent(tmp) +
          "&timer=" +
          encodeURIComponent(timer) +
          "&swing=" +
          encodeURIComponent(swing);
        var msg = document.getElementById("ac_status_msg");
        if (msg) msg.textContent = "Sending ON AIR...";
        fetch(url)
          .then(function (r) {
            return r.json();
          })
          .then(function (d) {
            if (msg)
              msg.textContent =
                "ON AIR sent! Temp: " +
                d.temp +
                "°C | Timer: " +
                d.timer +
                "m | Swing: " +
                (d.swing ? "ON" : "OFF");
          })
          .catch(function (e) {
            if (msg) msg.textContent = "Error: " + e;
          });
      }
      function sendOffAir() {
        var url = "/offair";
        var msg = document.getElementById("ac_status_msg");
        if (msg) msg.textContent = "Sending OFF AIR...";
        fetch(url)
          .then(function (r) {
            return r.json();
          })
          .then(function (d) {
            if (msg) msg.textContent = "OFF AIR sent successfully!";
          })
          .catch(function (e) {
            if (msg) msg.textContent = "Error: " + e;
          });
      }
      function setOffline() {
        var b = document.getElementById("onlineBadge");
        if (b) {
          b.className = "badge offline";
          b.textContent = "Offline";
        }
      }
      function initPage() {
        buildTelemetry();
        buildPowerTable();
        updatePortsTable({});
        buildStatusTable();
        loadConfigTable();
        pollStatus();
        setInterval(pollStatus, 3000);
      }
      if (document.readyState === "loading")
        document.addEventListener("DOMContentLoaded", initPage);
      else initPage();
    </script>
  </head>
  <body>
    <div class="page">
      <header class="topbar">
        <div class="title-row">
          <h1>ESP8266 Sensor Telemetry</h1>
          <span class="badge online" id="onlineBadge">Online</span>
          <a class="btn-logs" href="/logs">View Full Logs</a>
        </div>
        <div class="meta-row">
          <div><label>DEVICE NAME</label><span id="devName">—</span></div>
          <div><label>IP ADDRESS</label><span class="meta-ip" id="devIp">—</span></div>
          <div><label>WIFI SSID</label><span class="meta-ssid" id="devSsd">—</span></div>
          <div><label>VERSION</label><span id="devVersion">—</span></div>
          <div><label>UPTIME</label><span id="devUptime">—</span></div>
          <div><label>FREE HEAP</label><span id="devHeap">—</span></div>
        </div>
        <div class="navlinks">
          <a href="/">Status JSON</a><a href="/ping">Ping test</a
          ><a href="#" onclick="triggerOTA();return false;">Direct OTA</a>
          <a href="#" onclick="triggerrestart();return false;">restart</a>
        </div>
      </header>
      <div class="main-grid">
        <section class="panel telemetry">
          <h2>Live Telemetry</h2>
          <div class="tel-grid" id="telGrid"></div>

          <h2 class="sub-h">Power Meter</h2>
          <div class="tbl-wrap">
            <table id="powerTbl">
              <thead>
                <tr>
                  <th>Parameter</th>
                  <th>Key</th>
                  <th>Value</th>
                </tr>
              </thead>
              <tbody id="powerRows"></tbody>
            </table>
          </div>

          <h2 class="sub-h">Ports Status</h2>
          <div class="tbl-wrap">
            <table id="portsTbl">
              <thead>
                <tr>
                  <th>Port</th>
                  <th>Init Logic</th>
                  <th>Logic</th>
                  <th>Remaining</th>
                </tr>
              </thead>
              <tbody id="portsRows"></tbody>
            </table>
          </div>

          <h2 class="sub-h">All Live Values</h2>
          <div class="tbl-wrap">
            <table id="status">
              <tbody id="statusRows"></tbody>
            </table>
          </div>
        </section>
        <section class="panel config">
          <h2>Air Conditioner Control (Midea IR)</h2>
          <div
            class="toolbar"
            style="
              margin-top: 0;
              margin-bottom: 16px;
              display: flex;
              flex-wrap: wrap;
              gap: 12px;
              align-items: flex-end;
            "
          >
            <div>
              <label
                style="
                  display: block;
                  font-size: 0.65rem;
                  color: #64748b;
                  margin-bottom: 4px;
                "
                >Target Temp (°C)</label
              >
              <input id="ac_tmp" type="text" value="25" style="width: 75px" />
            </div>
            <div>
              <label
                style="
                  display: block;
                  font-size: 0.65rem;
                  color: #64748b;
                  margin-bottom: 4px;
                "
                >Off-Timer (Mins)</label
              >
              <input
                id="ac_timer"
                type="text"
                value="0"
                placeholder="0=off"
                style="width: 85px"
              />
            </div>
            <div>
              <label
                style="
                  display: block;
                  font-size: 0.65rem;
                  color: #64748b;
                  margin-bottom: 4px;
                "
                >Swing</label
              >
              <select
                id="ac_swing"
                style="
                  padding: 7px 10px;
                  border: 1px solid #334155;
                  border-radius: 6px;
                  background: #0f172a;
                  color: #e2e8f0;
                  font-size: 0.78rem;
                "
              >
                <option value="0">OFF</option>
                <option value="1">ON</option>
              </select>
            </div>
            <button
              class="btn"
              style="background: #10b981; color: #fff; padding: 8px 16px"
              type="button"
              onclick="sendOnAir()"
            >
              ON AIR
            </button>
            <button
              class="btn"
              style="background: #ef4444; color: #fff; padding: 8px 16px"
              type="button"
              onclick="sendOffAir()"
            >
              OFF AIR
            </button>
          </div>
          <div
            id="ac_status_msg"
            style="
              margin-bottom: 14px;
              font-size: 0.78rem;
              color: #38bdf8;
              font-family: Consolas, monospace;
            "
          ></div>
          <h2>System Configuration</h2>
          <div class="tbl-wrap">
            <table id="customers">
              <thead>
                <tr>
                  <th>Config</th>
                  <th>Description</th>
                  <th>Value</th>
                  <th>Edit</th>
                  <th>Set</th>
                  <th>Remove</th>
                </tr>
              </thead>
              <tbody id="cfgrows">
                <tr>
                  <td colspan="6">Loading config...</td>
                </tr>
              </tbody>
            </table>
          </div>
          <div class="toolbar">
            <span>Add key</span>
            <input id="newconfigname" placeholder="configname" type="text" />
            <input id="newvalue" placeholder="value" type="text" />
            <button class="btn btn-add" type="button" onClick="add()">
              + Add
            </button>
            <button class="btn btn-add" type="button" onClick="exportConfig()">
              Export Config
            </button>
            <button
              class="btn btn-add"
              type="button"
              onClick="document.getElementById('importFile').click()"
            >
              Import Config
            </button>
            <button
              class="btn btn-add"
              style="background: #7c3aed; color: #fff"
              type="button"
              onClick="triggerOTA()"
            >
              Direct OTA
            </button>
            <button
              class="btn btn-add"
              style="background: #7c3aed; color: #fff"
              type="button"
              onClick="triggerrestart()"
            >
              Restart
            </button>
            <input
              type="file"
              id="importFile"
              style="display: none"
              accept=".json,.cfg,.txt"
              onChange="importConfig(event)"
            />
          </div>
          <div class="footer-actions">
            <button
              class="btn btn-reset"
              type="button"
              onClick="deleteallconfig()"
            >
              Reset all
            </button>
          </div>
        </section>
      </div>
    </div>
  </body>
</html>


)rawliteral";

#endif
