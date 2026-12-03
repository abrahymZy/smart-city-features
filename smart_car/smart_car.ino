#include <WiFi.h>
#include <WebServer.h>
#include <ESP32Servo.h>

// ================== السيرفر ==================
WebServer server(80);

// بيانات الشبكة
const char* ssid = "ESP32-Control";
const char* password = "12345678";

// ================== المحركات ==================
const int in1 = 23;
const int in2 = 22;
const int in3 = 2;
const int in4 = 4;


// ================== وضع القيادة ==================
bool autoMode = false;

// ================== الحساسات ==================

// Obstacle
const int spaceCenter = 35;
const int spaceRight = 32;
const int spaceLeft = 34;

// ==================================================
// 🧠 دوال الحركة (مفصولة تماماً عن السيرفر)
// ==================================================

void moveForward() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void moveBackward() {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
}

void moveLeft() {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void moveRight() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
}

void stopMotors() {
  // cover 1
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  // cover 2
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}

// ==================================================
// 🌐 z الويب
// ==================================================

String getHTML() {
  return R"rawliteral(
  <!DOCTYPE html>
    <html lang="ar">
    <head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no">
    <title>Smart AI Control</title>
    <style>
      :root {
        --bg-color: #0f172a;
        --card-bg: rgba(30, 41, 59, 0.7);
        --accent-blue: #38bdf8;
        --accent-auto: #17a8e6; /* لون أزرق للوضع الآلي */
        --text-color: #f8fafc;
      }

      body {
        margin: 0;
        font-family: 'Segoe UI', system-ui, sans-serif;
        background: radial-gradient(circle at center, #1e293b 0%, #0f172a 100%);
        height: 100vh;
        display: flex;
        flex-direction: column;
        align-items: center;
        justify-content: center;
        color: var(--text-color);
        overflow: hidden;
      }

      .main-container {
        background: var(--card-bg);
        backdrop-filter: blur(15px);
        padding: 25px;
        border-radius: 40px;
        border: 1px solid rgba(255, 255, 255, 0.1);
        box-shadow: 0 25px 50px -12px rgba(0, 0, 0, 0.5);
        display: flex;
        flex-direction: column;
        align-items: center;
        gap: 20px;
        transition: 0.5s;
        box-shadow: 0px 0px 25px 5px #272d3d;

      }

      /* وضع القيادة الآلية */
      .auto-mode-container {
        display: flex;
        align-items: center;
        gap: 15px;
        background: rgba(255,255,255,0.05);
        padding: 10px 20px;
        border-radius: 50px;
        margin-bottom: 10px;
      }

      .switch {
        position: relative;
        display: inline-block;
        width: 60px;
        height: 30px;
      }

      .switch input { opacity: 0; width: 0; height: 0; }

      .slider {
        position: absolute;
        cursor: pointer;
        top: 0; left: 0; right: 0; bottom: 0;
        background-color: #334155;
        transition: .4s;
        border-radius: 34px;
      }

      .slider:before {
        position: absolute;
        content: "";
        height: 22px; width: 22px;
        left: 4px; bottom: 4px;
        background-color: white;
        transition: .4s;
        border-radius: 50%;
      }

      input:checked + .slider { background-color: var(--accent-auto); box-shadow: 0 0 15px var(--accent-auto); }
      input:checked + .slider:before { transform: translateX(30px); }

      /* تعطيل لوحة التحكم */
      .controls-section {
        display: flex;
        flex-direction: column;
        align-items: center;
        gap: 25px;
        transition: all 0.4s ease;
      }

      .disabled-overlay {
        opacity: 0.3;
        filter: grayscale(1);
        pointer-events: none; /* يمنع الضغط */
        transform: scale(0.95);
      }

      /* تنسيق الأزرار (نفس السابق مع تحسينات) */
      .joystick-container {
        display: grid;
        grid-template-columns: repeat(3, 70px);
        grid-template-rows: repeat(3, 70px);
        gap: 10px;
        background: rgba(0,0,0,0.2);
        padding: 15px;
        border-radius: 50%;
        box-shadow: 0px 0px 25px 5px #0000005c inset;
      }

      .btn-nav {
        width: 100%; height: 100%;
        border: none; border-radius: 18px;
        background: #334155; color: white;
        font-size: 22px; cursor: pointer;
        transition: 0.2s;
        box-shadow: 0 4px 0 #1e293b;
      }

      .btn-nav:active { transform: translateY(3px); box-shadow: none; background: var(--accent-blue); }

      .btn-stop { background: #ef4444; border-radius: 50%; box-shadow: 0 4px 0 #991b1b; }

      .water-panel {
        display: flex; gap: 15px; background: rgba(0,0,0,0.2);
        padding: 12px; border-radius: 30px;
        box-shadow: 0px 0px 25px 5px #0000005c inset;
      }

      .btn-water {
        width: 55px; height: 55px; border: none; border-radius: 50%;
        background: linear-gradient(135deg, #0ea5e9, #2563eb);
        color: white; font-size: 20px; cursor: pointer;
      }

      .label { font-size: 11px; color: #94a3b8; text-transform: uppercase; margin-bottom: 5px; }

      #status-text { font-size: 14px; color: var(--accent-auto); font-weight: bold; height: 20px; }

    </style>
    </head>
    <body>

    <div class="main-container">
      <div class="auto-mode-container">
        <span>القيادة الآلية</span>
        <label class="switch">
          <input type="checkbox" id="autoToggle" onchange="toggleAutoMode(this)">
          <span class="slider"></span>
        </label>
      </div>

      <div id="status-text" dir="rtl"></div>

      <div id="controlsWrapper" class="controls-section">
        <div>
          <div class="label" style="text-align:center">توجيه السيارة</div>
          <div class="joystick-container">
            <div></div><a href="/up"><button class="btn-nav">▲</button></a><div></div>
            <a href="/left"><button class="btn-nav">◀</button></a>
            <a href="/stop"><button class="btn-nav btn-stop">✖</button></a>
            <a href="/right"><button class="btn-nav">▶</button></a>
            <div></div><a href="/down"><button class="btn-nav">▼</button></a><div></div>
          </div>
        </div>
      </div>
    </div>

    <script>
      function toggleAutoMode(element) {
        const wrapper = document.getElementById('controlsWrapper');
        const status = document.getElementById('status-text');
        
        if(element.checked) {
          wrapper.classList.add('disabled-overlay');
          status.innerText = "الذكاء الاصطناعي قيد التشغيل...";
          fetch('/auto_on'); // إرسال أمر التفعيل للمتحكم
        } else {
          wrapper.classList.remove('disabled-overlay');
          status.innerText = "";
          fetch('/auto_off'); // إرسال أمر الإيقاف للمتحكم
        }
      }

      document.addEventListener('contextmenu', e => e.preventDefault());
    </script>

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
  moveForward();
  server.send(200, "text/html", getHTML());
}

void handleDown() {
  moveBackward();
  server.send(200, "text/html", getHTML());
}

void handleLeft() {
  moveLeft();
  server.send(200, "text/html", getHTML());
}

void handleRight() {
  moveRight();
  server.send(200, "text/html", getHTML());
}

void handleStop() {
  stopMotors();
  server.send(200, "text/html", getHTML());
}


void handleAutoOn() {
  autoMode = true;
  server.send(200, "text/html", getHTML());
}

void handleAutoOff() {
  autoMode = false;
  stopMotors();
  server.send(200, "text/html", getHTML());
}

// ==================================================
// 🤖 الذكاء (القيادة الآلية)
// ==================================================
void autoDrive() {

  int spaceC = digitalRead(spaceCenter);
  int spaceR = digitalRead(spaceRight);
  int spaceL = digitalRead(spaceLeft);

  Serial.print("Space: ");
  Serial.print(spaceC);
  Serial.print(" ");
  Serial.print(spaceR);
  Serial.print(" ");
  Serial.println(spaceL);

  // ===============================
  // LOW = يوجد عائق
  // HIGH = الطريق فاضي
  // ===============================

  // 🚧 في عائق أمامي
  if (spaceC == LOW) {

    stopMotors();
    delay(200);

    // 🔙 ارجع للخلف شوي
    moveBackward();
    delay(300);

    stopMotors();
    delay(150);

    // 👇 اختيار الاتجاه الأفضل
    if (spaceR == HIGH && spaceL == LOW) {
      moveRight();
      delay(400);

    } else if (spaceL == HIGH && spaceR == LOW) {
      moveLeft();
      delay(400);

    } else if (spaceR == HIGH && spaceL == HIGH) {
      // الاثنين فاضي → اختر أي واحد
      moveRight();
      delay(400);

    } else {
      // 🚫 كل الاتجاهات فيها عوائق
      moveBackward();
      delay(500);
    }

  }
  // ✅ الطريق أمامك فاضي
  else {
    moveForward();
  }
}

// ==================================================
// ⚙️ الإعداد
// ==================================================

void setup() {
  Serial.begin(115200);

  // المحركات
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);


  pinMode(spaceCenter, INPUT_PULLUP);
  pinMode(spaceRight, INPUT_PULLUP);
  pinMode(spaceLeft, INPUT_PULLUP);

  // WiFi
  WiFi.softAP(ssid, password);
  Serial.println(WiFi.softAPIP());

  // ربط الأوامر
  server.on("/", handleRoot);
  server.on("/up", handleUp);
  server.on("/down", handleDown);
  server.on("/left", handleLeft);
  server.on("/right", handleRight);
  server.on("/stop", handleStop);
  server.on("/auto_on", handleAutoOn);
  server.on("/auto_off", handleAutoOff);

  server.begin();
}

// ==================================================
// 🔁 الحلقة الرئيسية
// ==================================================

void loop() {
  server.handleClient();

  if (autoMode) {
    autoDrive();  // تشغيل الذكاء
  }
}