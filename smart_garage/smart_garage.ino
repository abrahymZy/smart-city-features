#include <WiFi.h>
#include <WebServer.h>
#include <ESP32Servo.h>

// ================== السيرفر ==================
WebServer server(80);

// بيانات الشبكة
const char* ssid = "ESP32-Control-Servo";
const char* password = "12121212";

// ================== المحركات ==================
Servo s;


// ==================================================
// 🌐 z الويب
// ==================================================

String getHTML() {
  return R"rawliteral(
  <!DOCTYPE html>
<html lang="ar" dir="rtl">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>Smart Garage</title>

<style>
:root {
  --bg: #0f172a;
  --card: rgba(30, 41, 59, 0.75);
  --primary: #38bdf8;
  --primary-dark: #0ea5e9;
  --text: #f1f5f9;
  --muted: #94a3b8;
}

* { box-sizing: border-box; }

body {
  margin: 0;
  font-family: 'Segoe UI', sans-serif;
  background: linear-gradient(135deg, #0f172a, #020617);
  color: var(--text);
  height: 100vh;
  display: flex;
  align-items: center;
  justify-content: center;
}

.container {
  width: 90%;
  max-width: 350px;
  padding: 25px;
  border-radius: 25px;
  background: var(--card);
  backdrop-filter: blur(15px);
  box-shadow: 0 10px 40px rgba(0,0,0,0.5);
  text-align: center;
}

.title {
  font-size: 20px;
  margin-bottom: 10px;
}

.status {
  font-size: 14px;
  color: var(--muted);
  margin-bottom: 20px;
}

.joystick {
  display: flex;
  flex-direction: column;
  gap: 15px;
  align-items: center;
}

.btn {
  width: 80px;
  height: 80px;
  border-radius: 20px;
  border: none;
  font-size: 28px;
  background: #1e293b;
  color: white;
  cursor: pointer;
  transition: 0.2s;
  box-shadow: 0 5px 0 #020617;
}

.btn:active {
  transform: translateY(4px);
  box-shadow: none;
  background: var(--primary);
}

.btn:hover {
  background: var(--primary-dark);
}

.footer {
  margin-top: 15px;
  font-size: 12px;
  color: var(--muted);
}

</style>
</head>

<body>

<div class="container">
  <div class="title"> باب الكراج الذكي</div>

  <div class="joystick">
    <a href="/up"><button class="btn">▲</button></a>
    <a href="/down"><button class="btn">▼</button></a>
  </div>

  <div class="footer">Smart Control System</div>
</div>

</body>
</html>

  )rawliteral";
}

// ==================================================
// 🌐 أوامر السيرفر (فقط تستدعي الحركة)
// ==================================================

void handleRoot() {
  server.send(200, "text/html", getHTML());
}

void handleUp() {
  s.write(100);
  server.send(200, "text/html", getHTML());
}

void handleDown() {
  s.write(10);
  server.send(200, "text/html", getHTML());
}


// ==================================================
// ⚙️ الإعداد
// ==================================================

void setup() {
  Serial.begin(115200);
  s.attach(2);

  // WiFi
  WiFi.softAP(ssid, password);
  Serial.println(WiFi.softAPIP());

  // ربط الأوامر
  server.on("/", handleRoot);
  server.on("/up", handleUp);
  server.on("/down", handleDown);

  server.begin();
}

// ==================================================
// 🔁 الحلقة الرئيسية
// ==================================================




void loop() {
s.write(100);
  // server.handleClient();
}