#ifndef HTML_H
#define HTML_H
#include <Arduino.h>

const char addjob_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML>
<html>
<style>
#customers{border-collapse:collapse;width:100%%}#customers td,#customers th{border:1px solid #ddd;padding:6px}#customers th{background:#4CAF50;color:#fff}#btn,.button{background:#4CAF50;color:#fff;border:none;padding:8px;cursor:pointer;font-size:14px}
body{font-family:Arial;max-width:600px;margin:auto;text-align:center}
</style>
<script>
function deleteallconfig()
{
    var xhr = new XMLHttpRequest();
    xhr.open("GET", "/resetconfig", true); 
    xhr.send();
}
function remove(config)
{
    var xhr = new XMLHttpRequest();
    xhr.open("GET", "/removeconfig?configname="+config, true); 

     xhr.addEventListener("readystatechange", () => {
     console.log(xhr.readystate);
    if (xhr.readyState === 4 && xhr.status === 200) {
     console.log(xhr.responseText);
     location.reload();
     }
 });
    xhr.send();
}
function add()
{
  var xhr = new XMLHttpRequest();
  var input = document.getElementById('newconfigname');
  var value = document.getElementById('newvalue');
  xhr.open("GET", "/setconfig?configname="+input.value+"&value="+value.value, true); 
  xhr.addEventListener("readystatechange", () => {
     console.log(xhr.readystate);
    if (xhr.readyState === 4 && xhr.status === 200) {
     console.log(xhr.responseText);
     var o =  JSON.parse(xhr.responseText);
     var t = document.getElementById('customers');
     var row = t.insertRow();
     row.innerHTML = "<td>"+o.setconfig+"</td><td>"+o.value+"</td><td><input value="+o.value+"></td>";
     }
 });
  xhr.send();
}
function setvalue(element,configname,value) {
  console.log("Call",element);
  var xhr = new XMLHttpRequest();
  var input = document.getElementById(configname);

  xhr.open("GET", "/setconfig?configname="+configname+"&value="+input.value, true); 
  xhr.addEventListener("readystatechange", () => {
     console.log(xhr.readystate);
    if (xhr.readyState === 4 && xhr.status === 200) {
     console.log(xhr.responseText);
    var o =  JSON.parse(xhr.responseText);
  var showvalue = document.getElementById(configname+'value');  
  console.log('Showvalue',showvalue);
  console.log('O',o);
  showvalue.innerHTML = o.value
    } else if (xhr.readyState === 4) {
     console.log("could not fetch the data");
     }
        });
  xhr.send();
}

function deletejob(id)
{
   var xhr = new XMLHttpRequest();

let url ="/deletejob?id="+id;
console.log('deleteurl',url);

  xhr.open("GET",url , true); 
  xhr.addEventListener("readystatechange", () => {
    if (xhr.readyState === 4 && xhr.status === 200) {
        location.reload();
        console.log('delete id',xhr.responseText);
        }
        });
  xhr.send();
}

function savejob() {
  var xhr = new XMLHttpRequest();
  var hlow = document.getElementById('hlow');
  var hhigh = document.getElementById('hhigh');
var output = document.getElementById('output');
var port = document.getElementById('port');
var runtime = document.getElementById('runtime');
var waittime = document.getElementById('waittime');
var stime = document.getElementById('stime');
var etime = document.getElementById('etime');

let url ="/savejob?hlow="+hlow.value+"&hhigh="+hhigh.value+"&output="+output.value+"&port="+port.value+"&runtime="+runtime.value+"&waittime="+waittime.value+"&enable=1&stime="+stime.value+"&etime="+etime.value;


  xhr.open("GET",url , true); 
  xhr.addEventListener("readystatechange", () => {
    if (xhr.readyState === 4 && xhr.status === 200) {
        // location.reload();
      //  setTimeout(function(){location.reload(); }, 2000);
        hlow.innerHTML = "";
        hhigh.innerHTML = "";
        runtime.innerHTML = "";
        waittime.innerHTML="";
        console.log('saveurl',url);
        console.log('save',xhr.responseText);
        }
        });
  xhr.send();
}



setInterval(()=>{
  
  var xhr = new XMLHttpRequest();
  xhr.open("GET", "/time", true); 
  xhr.addEventListener("readystatechange", () => {
    if (xhr.readyState === 4 && xhr.status === 200) {
    // console.log(xhr.responseText);
    var o =  JSON.parse(xhr.responseText);
    console.debug('O',o);
    
    var uptime = document.getElementById("devicedatetime"); 
     
    uptime.innerHTML = new Date(o.timestamp  * 1000).toLocaleString();

    uptime = document.getElementById("uptime"); 
    uptime.innerHTML = " Uptime:"+o.uptime

        uptime = document.getElementById("heap"); 
    uptime.innerHTML = " Heap:"+o.heap

var ht = document.getElementById("ht");
    ht.innerHTML = "T: "+o.t+" H: "+o.h;
    } else if (xhr.readyState === 4) {
     console.debug("could not fetch the data");
     }
    });
  xhr.send();
  // console.log('Call refresh');
}
, 500);



//for task
setInterval(()=>{
  
  var xhr = new XMLHttpRequest();
  xhr.open("GET", "/task", true); 
  xhr.addEventListener("readystatechange", () => {
    if (xhr.readyState === 4 && xhr.status === 200) {
    // console.log(xhr.responseText);
    var o =  JSON.parse(xhr.responseText);
    console.debug('task list',o);
    
    var tasktable = document.getElementById("tasklist"); 
    let b = "<tr><td><h1>Task</h1></td></tr><tr><td>id</td><td>runtime</td><td>waittim</td><td>hlow</td><td>hhigh</td><td>run</td></tr>";
    for(let task of o)
     b+= "<tr><td>"+task.id+"</td><td>"+task.runtime+"</td><td>"+task.waittime+"</td><td>"+task.hlow+"</td><td>"+task.hhigh+"</td><td>"+task.status+"</td></tr>";
  tasktable.innerHTML = b;
    } else if (xhr.readyState === 4) {
     console.debug("could not fetch the data");
     }
    });
  xhr.send();
  // console.log('Call refresh');
}
, 1000);




</script>

<head>
    <title>Add job</title>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <meta charset="UTF-8">
</head><body>
<button id=btn onClick="reset()">Reset </button>
<b><lable id=devicedatetime>Datetime</lable></b> <i><label id=uptime>0</label></i> <i><label id=ht>0</label></i> <i><label id=heap>0</label></i>
<br>
<h1>New Job</h1>
<table id=customers>

<tr>
<td>PORT</td>
<td>
  <select name="port" id=port>
    <option value="D4">D4</option>
    <option value="D5">D5</option>
    <option value="D6">D6</option>
    <option value="D7">D7</option>
  </select>
  </td>
</tr>
<tr><td>Output</td><td>
  <select name="output" id=output>
    <option value="0">0</option>
    <option value="1">1</option>
  </select>
  </td>
  </tr>
  
  <tr><td>ความชื้นขั้นตำที่จะทำงาน </td><td><label> <input id=hlow type='number'  name="hlow"></label></td></tr>


 <tr><td>ความชื้นสูงสุดที่จะทำงาน</td><td> <label> <input id=hhigh type="number" name="hhigh"></td></tr>

 <tr><td>เวลาในการทำงาน </td><td><label><input id=runtime type="number" name="runtime"></label></td></tr>

 <tr><td>เวลาหยุดพัก </td><td><label><input id=waittime  type="number" name="waittime"></label></td></tr>
 <tr><td>เวลาเริ่มช่วงการทำงาน</td><td><input id=stime type="time"  value="00:00" name="stime"></td></tr>
 <tr><td>เวลาสิ้นสุดช่วงการทำงาน</td><td> <input id=etime type="time" value="00:00" nmae="etime"></td></tr>
  <tr><td colspan="2" align=right><button onClick='savejob()'>Add</button></td></tr>

  </table>

<h1>Config</h1>
<table id='customers'>
%CONFIG%
</table>

<h1>Job List</h1>
<table id='customers'>
    <tr>
        <td colspan="11">Jobs</td>
    </tr>
    <tr>
      <td>ID</td>
      <td>H low</td>    
      <td>H high</td>
      <td>Port</td>  
      <td>Runtime</td>    
      <td>Waittime</td>    
      <td>Out</td>    
      <td>Enable</td>
      <td>Stime</td>
      <td>Etime</td>

      <td>option</td>


    </tr>
    <tr>
        %list%
    </tr>
</table>

<table id="tasklist">
</table>
</body>)rawliteral";
const char indexstanalone_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML><html><head>
  <title>ESP WIFI </title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  </head><body>
  <a href='/addjob'>Add job</a>
  <hr>
  <a href='/setconfigwww'>config</a>
  <hr>
  <a href='/logs'>logs</a>
  <hr>
  <a href='/restart'>restart</a>
 <br> contract ky@pixka.me 
</body></html>)rawliteral";
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML><html><head>
  <title>ESP WIFI </title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  </head><body>
  <form action="/get">
    SSID: <input type="text" name="ssid">
    PASSWORD: <input type="password" name="password">
    <input type="submit" value="Submit">
  </form><br> contract ky@pixka.me 
</body></html>)rawliteral";

const char logs_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML><html><head>
<meta charset="UTF-8">
<title>Logs</title>
<meta name="viewport" content="width=device-width,initial-scale=1">
<style>
body{font-family:Arial,sans-serif;font-size:12px;margin:8px;max-width:640px}
table{border-collapse:collapse;width:100%}td,th{border:1px solid #ccc;padding:3px 5px;font-size:11px;text-align:left}
th{background:#4CAF50;color:#fff}.c{color:#060}.e{color:#c00}.o{color:#06c}.s{color:#684}.h{color:#609}.t{color:#666}
#btn{font-size:11px;padding:3px 8px;margin:4px 0}
#refresh{font-size:11px;color:#666}
</style>
</head><body>
<h3>Device logs</h3>
<a href="/setconfigwww">config</a> | <a href="/">status</a>
<p id=info></p>
<p id=refresh>auto refresh every 3s</p>
<table><tr><th>uptime s</th><th>type</th><th>code</th><th>message</th></tr>
<tbody id=rows></tbody></table>
<button id=btn onclick="clearLogs()">clear</button>
<script>
var refreshSec=3;
function logClass(t){if(t==='checkin')return 'c';if(t==='ota')return 'o';if(t==='soi')return 's';if(t==='sht')return 'h';if(t==='task')return 't';return 'e';}
function loadLogs(){
 fetch('/logs.json').then(function(r){return r.json()}).then(function(o){
  var h='',i,logs=Array.isArray(o.logs)?o.logs:[];
  for(i=0;i<logs.length;i++){
   var x=logs[i];
   h+='<tr><td>'+x.t+'</td><td class="'+logClass(x.type)+'">'+x.type+'</td><td>'+x.code+'</td><td>'+x.msg+'</td></tr>';
  }
  document.getElementById('rows').innerHTML=h||'<tr><td colspan=4>(empty)</td></tr>';
  var cnt=(o.count!=null)?o.count:logs.length;
  var mx=(o.max!=null)?o.max:'?';
  var hp=(o.heap!=null)?o.heap:'?';
  var ver=(o.version!=null&&o.version!=='')?o.version:'?';
  document.getElementById('info').innerHTML='fw '+ver+' &mdash; count '+cnt+' / '+mx+' &mdash; heap '+hp+' B &mdash; updated '+new Date().toLocaleTimeString();
 }).catch(function(){
  document.getElementById('info').innerHTML='load failed';
  document.getElementById('rows').innerHTML='<tr><td colspan=4>load failed</td></tr>';
 });
}
function clearLogs(){fetch('/logs/clear').then(loadLogs);}
loadLogs();
setInterval(loadLogs, refreshSec*1000);
</script>
</body></html>)rawliteral";
#endif