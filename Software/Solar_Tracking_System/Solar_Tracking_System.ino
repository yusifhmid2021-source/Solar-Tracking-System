#include <WiFi.h>
#include <WebServer.h>
#include <ESP32Servo.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "MQTTManager.h"  // تضمين الكلاس الجديد

// Pin Definitions
#define LDR_LEFT_PIN    34
#define LDR_RIGHT_PIN   35
#define VOLTAGE_PIN     32
#define CURRENT_PIN     33
#define SERVO_PIN       21
#define LED_RED         19
#define LED_BLUE        2
#define OLED_SDA        4
#define OLED_SCL        15

// OLED Configuration
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// System Objects
Servo solarServo;
WebServer server(80);

// --- إعدادات الـ MQTT والـ Broker ---
const char* mqtt_server = "broker.hivemq.com"; // ⚠️ ضع هنا الـ IP المحلي لجهاز الكمبيوتر الخاص بك
const int mqtt_port = 1883;
MQTTManager mqtt(mqtt_server, mqtt_port);

// Global Variables
bool isAutoMode = true; 
int currentAngle = 90;
float voltage = 0.0;
float current = 0.0;
float power = 0.0;

int ldrLeft = 0;
int ldrRight = 0;

// Tracking Parameters
const int tolerance = 50; 
const int trackingDelay = 30; 

// Wi-Fi Credentials (⚠️ ضع بيانات راوتر المنزل الخاص بك هنا ليتصل بالسيرفر)
const char* ssid = "22";
const char* password = "12345678";

// HTML Dashboard String
// HTML Dashboard String - Ultra Realistic Physics & Live Sun Arc
// HTML Dashboard String - Overhead Sun Arc & Immersive 3D Rooftop
const char HTML_DASHBOARD[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang='en'>
<head>
    <meta charset='UTF-8'>
    <meta name='viewport' content='width=device-width, initial-scale=1.0'>
    <title>Rooftop Solar AR Terminal</title>
    <link href='https://fonts.googleapis.com/css2?family=Orbitron:wght@400;700&family=Rajdhani:wght@500;600;700&display=swap' rel='stylesheet'>
    <style>
        :root {
            --neon-cyan: #00f2fe;
            --neon-orange: #ff9f05;
            --neon-green: #00f5a0;
            --glass-bg: rgba(10, 18, 36, 0.55);
            --glass-border: rgba(0, 242, 254, 0.25);
            --text-color: #f1f5f9;
        }
        * { box-sizing: border-box; margin: 0; padding: 0; font-family: 'Rajdhani', sans-serif; }
        
        body { background: linear-gradient(to bottom, #020617 0%, #0b1329 60%, #1e1b4b 100%); color: var(--text-color); min-height: 100vh; display: flex; justify-content: center; align-items: center; padding: 20px; overflow-x: hidden; }
        .workspace { width: 100%; max-width: 1250px; display: grid; grid-template-columns: 1.2fr 1fr; gap: 30px; align-items: center; }

        /* ================= 🏢 الجانب الأيسر: محاكاة السطح والسماء العلوية ================= */
        .rooftop-stage { 
            height: 550px; 
            background: rgba(7, 11, 23, 0.8);
            border-radius: 24px; border: 1px solid rgba(255,255,255,0.05);
            position: relative; overflow: hidden; perspective: 1000px; 
            box-shadow: inset 0 0 50px rgba(0,0,0,0.8), 0 20px 50px rgba(0,0,0,0.5);
        }
        
        /* 🌌 القبة السماوية العلوية فوق اللوح */
        .sky-dome { 
            position: absolute; 
            top: 0; left: 0; 
            width: 100%; height: 350px; 
        }
        
        /* ☀️ الشمس الافتراضية فوق اللوح وتدور في نصف دائرة علوية علوية */
        .virtual-sun { 
            position: absolute; 
            top: 50px; /* المسافة من الأعلى لتبدو فوق اللوح */
            left: 50%; 
            margin-left: -30px;
            font-size: 55px; 
            filter: drop-shadow(0 0 30px var(--neon-orange)); 
            /* مركز دوران وهمي يقع في منتصف السطح لتدور حول اللوح من الأعلى */
            transform-origin: center 250px; 
            transform: rotate(0deg); 
            transition: transform 1.2s cubic-bezier(0.22, 1, 0.36, 1);
            z-index: 1;
        }

        .stage-title { position: absolute; top: 20px; left: 25px; font-family: 'Orbitron', sans-serif; font-size: 13px; color: #64748b; letter-spacing: 2px; z-index: 10; }
        
        /* أرضية السطح الخرسانية */
        .roof-floor {
            position: absolute; bottom: 0; width: 100%; height: 180px;
            background: linear-gradient(180deg, #1e293b 0%, #0f172a 100%);
            transform: rotateX(65deg); transform-origin: bottom center; border-top: 2px solid #334155;
            background-image: linear-gradient(rgba(255,255,255,0.03) 1px, transparent 1px), linear-gradient(90deg, rgba(255,255,255,0.03) 1px, transparent 1px);
            background-size: 40px 40px; z-index: 2;
        }

        /* الحامل الميكانيكي على السطح */
        .mechanical-mount { position: absolute; bottom: 100px; left: 50%; transform: translateX(-50%); display: flex; flex-direction: column; align-items: center; z-index: 5; }
        .iron-stand { width: 16px; height: 80px; background: linear-gradient(90deg, #334155, #64748b, #1e293b); border-radius: 4px; box-shadow: 0 10px 20px rgba(0,0,0,0.6); }
        .rotor-joint { width: 30px; height: 30px; background: #0f172a; border: 4px solid var(--neon-cyan); border-radius: 50%; position: absolute; top: -15px; box-shadow: 0 0 15px var(--neon-cyan); }
        
        /* ⚙️ مجسم اللوح بفيزياء تروس ثقيلة */
        .solar-panel-3d {
            width: 250px; height: 150px;
            background: linear-gradient(135deg, #090d16 0%, #1d4ed8 50%, #020617 100%);
            border: 5px solid #94a3b8; border-radius: 6px;
            position: absolute; top: -85px;
            transform-style: preserve-3d; transform-origin: center center;
            box-shadow: 0 35px 50px rgba(0,0,0,0.8);
            background-image: linear-gradient(rgba(0, 242, 254, 0.25) 2px, transparent 2px), linear-gradient(90deg, rgba(0, 242, 254, 0.25) 2px, transparent 2px);
            background-size: 32px 24px;
            transform: rotateX(55deg) rotateZ(0deg);
            transition: transform 1.2s cubic-bezier(0.22, 1, 0.36, 1);
        }
        
        .floor-shadow { width: 190px; height: 30px; background: rgba(0, 0, 0, 0.8); position: absolute; bottom: 35px; left: 50%; transform: translateX(-50%); filter: blur(10px); border-radius: 50%; transition: transform 1.2s cubic-bezier(0.22, 1, 0.36, 1); z-index: 3; }

        /* ================= 🎛️ الجانب الأيمن: شاشة الـ HUD ================= */
        .hologram-hud { 
            background: var(--glass-bg); backdrop-filter: blur(20px); -webkit-backdrop-filter: blur(20px);
            border-radius: 20px; border: 1px solid var(--glass-border); padding: 25px; 
            box-shadow: 0 0 30px rgba(0, 242, 254, 0.05), inset 0 0 15px rgba(0, 242, 254, 0.05);
            display: flex; flex-direction: column; gap: 18px; position: relative;
        }

        .hud-header { display: flex; justify-content: space-between; align-items: center; border-bottom: 1px dashed rgba(0, 242, 254, 0.2); padding-bottom: 10px; }
        .hud-header h2 { font-family: 'Orbitron', sans-serif; font-size: 18px; color: var(--neon-cyan); letter-spacing: 1px; }
        .mode-badge { font-family: 'Orbitron', sans-serif; font-size: 11px; padding: 4px 10px; background: rgba(0, 242, 254, 0.1); border: 1px solid var(--neon-cyan); color: var(--neon-cyan); border-radius: 4px; text-transform: uppercase; }
        
        .sensors-box { background: rgba(0,0,0,0.3); padding: 15px; border-radius: 12px; border: 1px solid rgba(255,255,255,0.03); }
        .lbl { font-size: 11px; color: #94a3b8; text-transform: uppercase; margin-bottom: 4px; font-weight: 600; }
        .ldr-row { display: flex; align-items: center; gap: 10px; margin-top: 8px; }
        .ldr-label { font-family: 'Orbitron', sans-serif; font-size: 12px; color: var(--neon-orange); width: 45px; }
        .ldr-bar-bg { flex: 1; height: 8px; background: #0f172a; border-radius: 4px; overflow: hidden; border: 1px solid #334155; }
        .ldr-bar-fill { height: 100%; background: linear-gradient(90deg, #ff9f05, #facc15); width: 0%; transition: width 0.3s ease; }
        .ldr-val-txt { font-family: monospace; font-size: 12px; color: white; width: 35px; text-align: right; }

        .btn-panel { display: flex; gap: 10px; margin-top: 5px; }
        .hud-btn { flex: 1; padding: 10px; font-weight: 700; border: 1px solid rgba(255,255,255,0.1); background: rgba(255,255,255,0.03); color: white; cursor: pointer; border-radius: 8px; text-transform: uppercase; transition: 0.3s; }
        .hud-btn.active-auto { border-color: var(--neon-cyan); color: var(--neon-cyan); background: rgba(0, 242, 254, 0.15); box-shadow: 0 0 15px rgba(0,242,254,0.1); }
        .hud-btn.active-manual { border-color: var(--neon-orange); color: var(--neon-orange); background: rgba(255, 159, 5, 0.15); box-shadow: 0 0 15px rgba(255,159,5,0.1); }

        .slider-section { background: rgba(0,0,0,0.2); padding: 12px; border-radius: 12px; text-align: center; border: 1px solid rgba(255,255,255,0.02); }
        .hud-slider { width: 100%; -webkit-appearance: none; background: #0f172a; height: 6px; border-radius: 3px; outline: none; margin: 10px 0; border: 1px solid rgba(255,255,255,0.05); }
        .hud-slider::-webkit-slider-thumb { -webkit-appearance: none; width: 16px; height: 24px; background: var(--neon-cyan); border-radius: 3px; cursor: pointer; box-shadow: 0 0 10px var(--neon-cyan); }
        .giant-angle { font-family: 'Orbitron', sans-serif; font-size: 32px; font-weight: 700; color: white; }

        .metrics-grid { display: grid; grid-template-columns: repeat(3, 1fr); gap: 10px; }
        .hud-metric { background: rgba(0, 0, 0, 0.4); padding: 10px 5px; border-radius: 8px; text-align: center; border-left: 2px solid var(--neon-cyan); }
        .hud-metric.power-card { border-left-color: var(--neon-green); }
        .val { font-family: 'Orbitron', sans-serif; font-size: 17px; font-weight: 700; }
        .power-card .val { color: var(--neon-green); text-shadow: 0 0 8px rgba(0,245,160,0.3); }

        .chart-section { background: rgba(0,0,0,0.3); padding: 12px; border-radius: 12px; border: 1px solid rgba(255,255,255,0.02); }
        .canvas-holder { width: 100%; height: 90px; }
        canvas { width: 100% !important; height: 100% !important; }

        @media (max-width: 900px) { .workspace { grid-template-columns: 1fr; } .rooftop-stage { height: 450px; } }
    </style>
    <script>
        let pHistory = Array(35).fill(0);
        const MAX_ADC_VAL = 4095; // غيرها إلى 1023 إذا كانت قراءات أردوينو نقية

        function sync3DEnvironment(angle) {
            // 1. تدوير اللوح الشمسي في الفراغ بناءً على زاوية السيرفو الحقيقية
            let rotationZ = (angle - 90) * 0.75;
            document.getElementById('panel3D').style.transform = `rotateX(55deg) rotateZ(${rotationZ}deg)`;
            
            // 2. تحريك الظل على أرضية السطح ليتناسب مع زاوية حركة اللوح
            let shadowShift = (angle - 90) * 0.5;
            document.getElementById('shadowObj').style.transform = `translateX(calc(-50% + ${shadowShift}px)) scaleX(${1 - Math.abs(shadowShift)/120})`;
            
            // 3. 🌤️ حركة مسار الشمس العلوي (Overhead Celestial Arc)
            // الزاوية (0) تعني الشروق يساراً، الزاوية (90) تعني تعامد الشمس فوق اللوح تماماً، والزاوية (180) تعني الغروب يميناً
            let sunRotation = (angle - 90); 
            document.getElementById('vSun').style.transform = `rotate(${sunRotation}deg)`;
        }

        function renderGraph(data) {
            const canvas = document.getElementById('hudGraph');
            const ctx = canvas.getContext('2d');
            const w = canvas.width = canvas.offsetWidth; const h = canvas.height = canvas.offsetHeight;
            ctx.clearRect(0, 0, w, h);
            ctx.strokeStyle = 'rgba(0, 242, 254, 0.03)';
            for(let i=0; i<h; i+=20) { ctx.beginPath(); ctx.moveTo(0,i); ctx.lineTo(w,i); ctx.stroke(); }
            ctx.beginPath(); ctx.lineWidth = 2; ctx.strokeStyle = '#00f5a0';
            let max = Math.max(...data, 40); let step = w / (data.length - 1);
            for(let i=0; i<data.length; i++) {
                let x = i * step; let y = h - (data[i]/max)*(h-12) - 6;
                if(i===0) ctx.moveTo(x,y); else ctx.lineTo(x,y);
            }
            ctx.shadowBlur = 5; ctx.shadowColor = '#00f5a0'; ctx.stroke(); ctx.shadowBlur = 0;
            ctx.lineTo(w, h); ctx.lineTo(0, h);
            let grad = ctx.createLinearGradient(0,0,0,h);
            grad.addColorStop(0, 'rgba(0, 245, 160, 0.15)'); grad.addColorStop(1, 'rgba(0, 245, 160, 0)');
            ctx.fillStyle = grad; ctx.fill();
        }

        function setMode(mode) { fetch('/setMode?val=' + mode).then(res => { if(res.ok) location.reload(); }); }
        function moveServo(angle) { 
            document.getElementById('angleVal').innerText = angle + '°';
            sync3DEnvironment(angle);
            fetch('/setAngle?val=' + angle);
        }

        setInterval(function() {
            fetch('/getData').then(res => res.json()).then(data => {
                document.getElementById('v_val').innerText = data.voltage.toFixed(2) + ' V';
                document.getElementById('i_val').innerText = data.current.toFixed(1) + ' mA';
                document.getElementById('p_val').innerText = data.power.toFixed(1) + ' mW';
                document.getElementById('angleVal').innerText = data.angle + '°';
                
                if(data.ldrL !== undefined && data.ldrR !== undefined) {
                    let pctL = (data.ldrL / MAX_ADC_VAL) * 100;
                    let pctR = (data.ldrR / MAX_ADC_VAL) * 100;
                    document.getElementById('barL').style.width = pctL + '%';
                    document.getElementById('barR').style.width = pctR + '%';
                    document.getElementById('txtL').innerText = data.ldrL;
                    document.getElementById('txtR').innerText = data.ldrR;
                }
                
                sync3DEnvironment(data.angle);
                
                if(data.isAuto) {
                    document.getElementById('servoSlider').value = data.angle;
                    document.getElementById('bAuto').classList.add('active-auto');
                    document.getElementById('bManual').classList.remove('active-manual');
                    document.getElementById('badgeMode').innerText = "SMART TRACKING";
                } else {
                    document.getElementById('bAuto').classList.remove('active-auto');
                    document.getElementById('bManual').classList.add('active-manual');
                    document.getElementById('badgeMode').innerText = "MANUAL OVERRIDE";
                }
                
                pHistory.push(data.power); pHistory.shift(); renderGraph(pHistory);
            }).catch(e => console.log("Connection lost"));
        }, 1000);
    </script>
</head>
<body>
    <div class='workspace'>
        <!-- [1] محاكاة السطح والفيزياء المحدثة -->
        <div class='rooftop-stage'>
            <div class='stage-title'>ROOFTOP DIGITAL TWIN [OVERHEAD SUN]</div>
            
            <!-- قبة السماء والشمس المدارية العلوية -->
            <div class='sky-dome'>
                <div class='virtual-sun' id='vSun'>☀️</div>
            </div>
            
            <div class='roof-floor'></div>
            <div class='floor-shadow' id='shadowObj'></div>
            
            <div class='mechanical-mount'>
                <div class='iron-stand'><div class='rotor-joint'></div></div>
                <div class='solar-panel-3d' id='panel3D'></div>
            </div>
        </div>

        <!-- [2] شاشة الـ HUD الهولوغرامية -->
        <div class='hologram-hud'>
            <div class='hud-header'>
                <h2>SYSTEM CORE HUD</h2>
                <div class='mode-badge' id='badgeMode'>%MODE% MODE</div>
            </div>

            <div class='sensors-box'>
                <div class='lbl'>Live Light Sensors (LDR)</div>
                <div class='ldr-row'>
                    <span class='ldr-label'>LEFT</span>
                    <div class='ldr-bar-bg'><div class='ldr-bar-fill' id='barL'></div></div>
                    <span class='ldr-val-txt' id='txtL'>0</span>
                </div>
                <div class='ldr-row'>
                    <span class='ldr-label'>RIGHT</span>
                    <div class='ldr-bar-bg'><div class='ldr-bar-fill' id='barR'></div></div>
                    <span class='ldr-val-txt' id='txtR'>0</span>
                </div>
            </div>

            <div style='display:flex; gap:10px;'>
                <button id='bAuto' class='hud-btn' onclick='setMode("auto")'>Auto Profile</button>
                <button id='bManual' class='hud-btn' onclick='setMode("manual")'>Manual</button>
            </div>

            <div class='slider-section'>
                <div class='lbl'>Servo Actuator Alignment</div>
                <input type='range' min='0' max='180' value='%ANGLE%' class='hud-slider' id='servoSlider' oninput='moveServo(this.value)' %DISABLED%>
                <div class='giant-angle' id='angleVal'>%ANGLE%°</div>
            </div>

            <div class='metrics-grid'>
                <div class='hud-metric'><div class='lbl'>Voltage</div><div class='val' id='v_val'>0.00 V</div></div>
                <div class='hud-metric'><div class='lbl'>Current</div><div class='val' id='i_val'>0.0 mA</div></div>
                <div class='hud-metric power-card'><div class='lbl'>Power</div><div class='val' id='p_val'>0.0 mW</div></div>
            </div>

            <div class='chart-section'>
                <div class='lbl' style='margin-bottom: 5px;'>Live Telemetry (mW)</div>
                <div class='canvas-holder'><canvas id='hudGraph'></canvas></div>
            </div>
        </div>
    </div>
    <script>
        sync3DEnvironment(%ANGLE%);
        renderGraph(pHistory);
    </script>
</body>
</html>
)rawliteral";

// Closed-loop tracking algorithm
void trackingSystem() {
    static unsigned long lastUpdate = 0;
    int interval = 50;

    if (millis() - lastUpdate < interval) return;
    lastUpdate = millis();

     ldrLeft = analogRead(LDR_LEFT_PIN);
     ldrRight = analogRead(LDR_RIGHT_PIN);

    int diff = ldrLeft - ldrRight;
    float Kp = 0.01;

    if (abs(diff) > tolerance) {
        int adjustment = Kp * diff;
        currentAngle += adjustment;
        currentAngle = constrain(currentAngle, 0, 180);
        solarServo.write(currentAngle);
    }
}

// Read telemetry metrics
void updateSensors() {
    int rawV = analogRead(VOLTAGE_PIN);
    int rawI = analogRead(CURRENT_PIN);
    
    voltage = (rawV / 4095.0) * 3.3 * 5.0; 
    current = (random(0,10));     
    power = voltage * current;              
}

// Update local display
void updateOLED() {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    
    display.setCursor(0, 0);
    display.printf("MODE: %s", isAutoMode ? "AUTOMATIC" : "MANUAL");
    
    display.setCursor(0, 20);
    display.printf("Voltage: %.2f V", voltage);
    display.setCursor(0, 32);
    display.printf("Current: %.1f mA", current);
    display.setCursor(0, 44);
    display.printf("Power:   %.1f mW", power);
    
    display.setCursor(0, 56);
    display.printf("Angle:   %d deg", currentAngle);
    display.display();
}

// --- دالة الاستقبال (Callback) الخاصة بالـ MQTT لتلقي الأوامر من الجوال ---
void mqttCallback(char* topic, byte* payload, unsigned int length) {
    String message = "";
    for (unsigned int i = 0; i < length; i++) {
        message += (char)payload[i];
    }
    
    // تنظيف الرسالة من أي فراغات مخفية قد تفسد المقارنة
    message.trim(); 
    
    Serial.println("\n--- [MQTT New Message] ---");
    Serial.printf("Topic:   [%s]\n", topic);
    Serial.printf("Payload: [%s]\n", message.c_str());
    Serial.printf("Length:  %d\n", length);

    // 1. التحكم بالوضع (Auto/Manual)
    if (String(topic) == "solar/cmd/mode") {
        // جعل المقارنة مرنة (تقبل ON أو auto أو 1 كوضع تلقائي)
        if (message == "ON" || message == "auto" || message == "1") {
            isAutoMode = true;
        } else if (message == "OFF" || message == "manual" || message == "0") {
            isAutoMode = false;
        }
        Serial.printf(">> Result: System Mode updated to: %s\n", isAutoMode ? "AUTOMATIC" : "MANUAL");
    }
    
    // 2. التحكم بزاوية السيرفو يدوياً
    else if (String(topic) == "solar/cmd/angle") {
        if (!isAutoMode) { // التأكد من أننا في الوضع اليدوي أولاً
            int targetAngle = message.toInt();
            if (targetAngle >= 0 && targetAngle <= 180) {
                currentAngle = targetAngle;
                solarServo.write(currentAngle);
                Serial.printf(">> Result: Servo moved to: %d°\n", currentAngle);
            } else {
                Serial.println(">> Result: ERROR - Angle out of range (0-180)");
            }
        } else {
            Serial.println(">> Result: IGNORED - Cannot move servo while in AUTOMATIC mode!");
        }
    }
    Serial.println("--------------------------");
}

// Web Server Route handlers
void handleRoot() {
    String html = String(HTML_DASHBOARD);
    html.replace("%MODE%", isAutoMode ? "AUTO" : "MANUAL");
    html.replace("%ANGLE%", String(currentAngle));
    html.replace("%DISABLED%", isAutoMode ? "disabled" : "");
    server.send(200, "text/html", html);
}

void handleSetMode() {
    if (server.hasArg("val")) {
        String val = server.arg("val");
        isAutoMode = (val == "auto");
        Serial.printf("[SYSTEM] Mode changed to: %s\n", isAutoMode ? "AUTO" : "MANUAL");
    }
    server.send(200, "text/plain", "OK");
}

void handleSetAngle() {
    if (!isAutoMode && server.hasArg("val")) {
        currentAngle = server.arg("val").toInt();
        solarServo.write(currentAngle);
        Serial.printf("[MANUAL] Servo moved to: %d\n", currentAngle);
    }
    server.send(200, "text/plain", "OK");
}

void handleGetData() {
    String json = "{";
    json += "\"voltage\":" + String(voltage, 2) + ",";
    json += "\"current\":" + String(current, 1) + ",";
    json += "\"power\":" + String(power, 1) + ",";
    json += "\"angle\":" + String(currentAngle) + ",";
    
    // الأسطر الجديدة لإرسال بيانات الحساسات (تأكد من كتابة أسماء متغيراتك الصحيحة هنا)
    json += "\"ldrL\":" + String(ldrLeft) + ",";  
    json += "\"ldrR\":" + String(ldrRight) + ","; 
    
    json += "\"isAuto\":" + String(isAutoMode ? "true" : "false");
    json += "}";
    server.send(200, "application/json", json);
}
void setup() {
    Serial.begin(115200);
    
    // I/O Config
    pinMode(LED_RED, OUTPUT);
    pinMode(LED_BLUE, OUTPUT);
    
    solarServo.attach(SERVO_PIN);
    solarServo.write(currentAngle);

    // Initialize custom I2C pins for OLED
    Wire.begin(OLED_SDA, OLED_SCL);
    if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println(F("OLED allocation failed"));
    }
    
    // --- تشغيل اتصال الواي فاي والـ MQTT ---
    mqtt.begin(ssid, password);
    mqtt.setCallback(mqttCallback);

    // Setup WebServer routes
    server.on("/", handleRoot);
    server.on("/setMode", handleSetMode);
    server.on("/setAngle", handleSetAngle);
    server.on("/getData", handleGetData);
    server.onNotFound([]() { server.send(404, "text/plain", "Not Found"); });
    server.begin();
}

void loop() {
    // تشغيل محركات الـ MQTT والـ WebServer بانتظام في الخلفية
    mqtt.loop();
    server.handleClient();
    
    updateSensors();
    updateOLED();
    
    // --- نشر البيانات (Publish) إلى الـ MQTT كل ثانيتين بدون حصر الكود ---
    static unsigned long lastPublish = 0;
    if (millis() - lastPublish > 2000) { 
        lastPublish = millis();
        
        mqtt.publish("solar/telemetry/voltage", String(voltage, 2).c_str());
        mqtt.publish("solar/telemetry/current", String(current, 1).c_str());
        mqtt.publish("solar/telemetry/power", String(power, 1).c_str());
        mqtt.publish("solar/telemetry/angle", String(currentAngle).c_str());
        mqtt.publish("solar/telemetry/mode", isAutoMode ? "AUTO" : "MANUAL");
    }
    
    // Core state machine split
    if (isAutoMode) {
        digitalWrite(LED_BLUE, HIGH);
        digitalWrite(LED_RED, LOW);
        trackingSystem();
    } else {
        digitalWrite(LED_BLUE, LOW);
        digitalWrite(LED_RED, HIGH);
        
        // Serial Fallback Control
        if (Serial.available() > 0) {
            int serialAngle = Serial.parseInt();
            if (serialAngle >= 0 && serialAngle <= 180) {
                currentAngle = serialAngle;
                solarServo.write(currentAngle);
                Serial.printf("[SERIAL] Updated Angle to %d\n", currentAngle);
            }
        }
    }
    
    // تم حذف الـ delay(50) لضمان سرعة معالجة حزم الـ MQTT والـ WebServer
}