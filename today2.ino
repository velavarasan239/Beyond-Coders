
#include <WiFi.h>
#include <WebServer.h>
#include "DHT.h"
#include <ESP32Servo.h>

// ======================================
// 1. WIFI CONFIGURATION
// ======================================

const char* ssid = "Ela";
const char* password = "elavu2008";

// ======================================
// 2. SENSOR PIN CONFIGURATION
// ======================================

#define DHTPIN 16
#define DHTTYPE DHT11

#define MQ3_PIN 39
#define SPEAKER_PIN 23
#define SERVO_PIN 13

DHT dht(DHTPIN, DHTTYPE);

Servo myServo;
WebServer server(80);

// ======================================
// 3. SETTINGS
// ======================================

const float TEMP_LIMIT = 30.0;

int alcoholThreshold = 1800;

bool speakerOn = false;
int servoAngle = 0;

// ======================================
// 4. WEBSITE DASHBOARD
// ======================================

void handleRoot() {

  String page = R"rawliteral(
<!DOCTYPE html>
<html>
<head>

<meta name="viewport" content="width=device-width, initial-scale=1">

<title>Smart Medicine Safety</title>

<style>

* {
  box-sizing: border-box;
}

body {
  margin: 0;
  padding: 20px;
  font-family: Arial, sans-serif;
  background: #eef2ff;
  color: #172554;
}

.container {
  max-width: 950px;
  margin: auto;
}

.header {
  background: linear-gradient(135deg, #172554, #2563eb);
  color: white;
  padding: 28px;
  border-radius: 18px;
  text-align: center;
  box-shadow: 0 5px 18px rgba(0,0,0,0.12);
}

.header h1 {
  margin: 0;
  font-size: 27px;
}

.header p {
  color: #dbeafe;
  margin-bottom: 0;
}

.connection {
  margin-top: 15px;
  font-size: 13px;
  color: #bbf7d0;
}

.section-title {
  margin: 30px 0 15px;
  font-size: 20px;
}

.grid {
  display: grid;
  grid-template-columns: repeat(2, 1fr);
  gap: 15px;
}

.card {
  background: white;
  padding: 22px;
  border-radius: 16px;
  box-shadow: 0 3px 12px rgba(0,0,0,0.06);
}

.card h3 {
  margin: 0;
  color: #64748b;
  font-size: 14px;
}

.value {
  font-size: 32px;
  font-weight: bold;
  margin: 15px 0;
}

.temperature {
  color: #ea580c;
}

.humidity {
  color: #0284c7;
}

.alcohol {
  color: #7c3aed;
}

.status {
  padding: 9px;
  border-radius: 9px;
  text-align: center;
  font-size: 13px;
  font-weight: bold;
  background: #dcfce7;
  color: #15803d;
}

.warning {
  background: #fee2e2;
  color: #dc2626;
}

.neutral {
  background: #f1f5f9;
  color: #475569;
}

.control-card {
  background: white;
  padding: 25px;
  border-radius: 16px;
  text-align: center;
  box-shadow: 0 3px 12px rgba(0,0,0,0.06);
}

button {
  border: none;
  padding: 14px 28px;
  border-radius: 10px;
  color: white;
  font-size: 15px;
  font-weight: bold;
  cursor: pointer;
  margin: 8px;
  transition: 0.2s;
}

button:active {
  transform: scale(0.96);
}

button:disabled {
  opacity: 0.5;
  cursor: not-allowed;
}

.open-btn {
  background: #16a34a;
}

.close-btn {
  background: #dc2626;
}

.servo-status {
  font-weight: bold;
  margin-top: 15px;
  color: #2563eb;
}

.alert-card {
  background: white;
  padding: 20px;
  border-radius: 15px;
  margin-top: 15px;
  box-shadow: 0 3px 12px rgba(0,0,0,0.06);
}

.alert-text {
  padding: 14px;
  border-radius: 10px;
  background: #dcfce7;
  color: #15803d;
  font-weight: bold;
  text-align: center;
  margin-top: 10px;
}

.footer {
  text-align: center;
  color: #64748b;
  font-size: 12px;
  margin-top: 30px;
}

@media(max-width:550px) {

  .grid {
    grid-template-columns: 1fr;
  }

  .header h1 {
    font-size: 22px;
  }

}

</style>

</head>

<body>

<div class="container">

  <div class="header">

    <h1>MEDICARE SMART BOX</h1>

    <p>IoT Medicine Safety Monitoring System</p>

    <div class="connection" id="connection">
      ● Connecting to ESP32...
    </div>

  </div>


  <h2 class="section-title">Live Sensor Monitoring</h2>

  <div class="grid">

    <div class="card">

      <h3> TEMPERATURE</h3>

      <div class="value temperature">
        <span id="temp">--</span> °C
      </div>

      <div class="status" id="tempStatus">
        Checking...
      </div>

    </div>


    <div class="card">

      <h3> HUMIDITY</h3>

      <div class="value humidity">
        <span id="hum">--</span> %
      </div>

      <div class="status">
        DHT11 Sensor
      </div>

    </div>


    <div class="card">

      <h3> MQ-3 ALCOHOL SENSOR</h3>

      <div class="value alcohol" id="alcohol">
        --
      </div>

      <div class="status" id="alcoholStatus">
        Checking...
      </div>

    </div>


    <div class="card">

      <h3> SPEAKER STATUS</h3>

      <div class="value" id="speaker">
        OFF
      </div>

      <div class="status" id="speakerStatus">
        Speaker Ready
      </div>

    </div>

  </div>


  <h2 class="section-title">Medicine Safety Alerts</h2>

  <div class="alert-card">

    <h3>Temperature Alert</h3>

    <div class="alert-text" id="tempAlert">
      Waiting for sensor...
    </div>

  </div>


  <div class="alert-card">

    <h3> Medicine Leakage Alert</h3>

    <div class="alert-text" id="medicineAlert">
      Waiting for sensor...
    </div>

  </div>


  <h2 class="section-title">Medicine Box Control</h2>

  <div class="control-card">

    <h3>Servo Motor – Automatic Box Lock Control</h3>

    <p>Control your medicine box remotely.</p>

    <button class="open-btn"
      id="openBtn"
      onclick="controlServo('open')">
       OPEN BOX
    </button>

    <button class="close-btn"
      id="closeBtn"
      onclick="controlServo('close')">
       CLOSE BOX
    </button>

    <div class="servo-status" id="servoStatus">
      Box Closed | 0°
    </div>

  </div>


  <div class="footer">

    <p>SMART MEDICINE SAFETY SYSTEM</p>

    <p>ESP32 | DHT11 | MQ-3 | SERVO MOTOR</p>

    <p>Live monitoring updates every 2 seconds</p>

  </div>

</div>


<script>

// ======================================
// UPDATE SENSOR DATA
// ======================================

function updateData() {

  fetch('/data')

  .then(response => {

    if (!response.ok) {
      throw new Error("Server error");
    }

    return response.json();

  })

  .then(data => {

    document.getElementById('connection').innerText =
      "● ESP32 Connected";

    document.getElementById('connection').style.color =
      "#bbf7d0";

    if (data.error) {

      document.getElementById('tempAlert').innerText =
        "DHT11 Sensor Error!";

      document.getElementById('tempAlert').className =
        "alert-text warning";

      return;
    }

    // Temperature

    document.getElementById('temp').innerText =
      data.temperature;

    // Humidity

    document.getElementById('hum').innerText =
      data.humidity;

    // Alcohol sensor

    document.getElementById('alcohol').innerText =
      data.alcoholValue;


    // TEMPERATURE ALERT

    if (data.temperature > 30) {

      document.getElementById('tempStatus').innerText =
        "HIGH TEMPERATURE";

      document.getElementById('tempStatus').className =
        "status warning";

      document.getElementById('tempAlert').innerText =
        " WARNING! Temperature Above 30°C!";

      document.getElementById('tempAlert').className =
        "alert-text warning";

    }

    else {

      document.getElementById('tempStatus').innerText =
        "NORMAL";

      document.getElementById('tempStatus').className =
        "status";

      document.getElementById('tempAlert').innerText =
        "✓ Temperature is Normal";

      document.getElementById('tempAlert').className =
        "alert-text";
    }


    // ALCOHOL DETECTION

    if (data.alcoholDetected) {

      document.getElementById('alcoholStatus').innerText =
        "ALCOHOL VAPOUR DETECTED";

      document.getElementById('alcoholStatus').className =
        "status warning";

      document.getElementById('medicineAlert').innerText =
        " POSSIBLE MEDICINE LEAKAGE DETECTED!";

      document.getElementById('medicineAlert').className =
        "alert-text warning";

    }

    else {

      document.getElementById('alcoholStatus').innerText =
        "NORMAL";

      document.getElementById('alcoholStatus').className =
        "status";

      document.getElementById('medicineAlert').innerText =
        "✓ No Alcohol Vapour Alert";

      document.getElementById('medicineAlert').className =
        "alert-text";
    }


    // SPEAKER STATUS

    if (data.speakerOn) {

      document.getElementById('speaker').innerText =
        "ON";

      document.getElementById('speaker').style.color =
        "#dc2626";

      document.getElementById('speakerStatus').innerText =
        "Temperature Warning Active";

      document.getElementById('speakerStatus').className =
        "status warning";

    }

    else {

      document.getElementById('speaker').innerText =
        "OFF";

      document.getElementById('speaker').style.color =
        "#16a34a";

      document.getElementById('speakerStatus').innerText =
        "Speaker Ready";

      document.getElementById('speakerStatus').className =
        "status";
    }

  })

  .catch(error => {

    document.getElementById('connection').innerText =
      "● ESP32 Disconnected";

    document.getElementById('connection').style.color =
      "#fecaca";

  });

}


// ======================================
// SERVO CONTROL
// ======================================

function controlServo(action) {

  const openBtn = document.getElementById('openBtn');
  const closeBtn = document.getElementById('closeBtn');

  openBtn.disabled = true;
  closeBtn.disabled = true;

  document.getElementById('servoStatus').innerText =
    "Sending command...";

  fetch('/servo/' + action)

  .then(response => {

    if (!response.ok) {
      throw new Error("Servo command failed");
    }

    return response.text();

  })

  .then(data => {

    if (action === 'open') {

      document.getElementById('servoStatus').innerText =
        " Box Opened | 70°";

    }

    else {

      document.getElementById('servoStatus').innerText =
        " Box Closed | 0°";

    }

  })

  .catch(error => {

    document.getElementById('servoStatus').innerText =
      "Servo Connection Error!";

  })

  .finally(() => {

    openBtn.disabled = false;
    closeBtn.disabled = false;

  });

}


// ======================================
// AUTOMATIC REFRESH
// ======================================

updateData();

setInterval(updateData, 2000);

</script>

</body>
</html>
)rawliteral";

  server.send(200, "text/html", page);
}


// ======================================
// 5. SENSOR DATA API
// ======================================

void handleData() {

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  int alcoholValue = analogRead(MQ3_PIN);

  if (isnan(temperature) || isnan(humidity)) {

    digitalWrite(SPEAKER_PIN, LOW);
    speakerOn = false;

    server.send(200, "application/json",
                "{\"error\":true}");

    return;
  }

  // Speaker ON above 30 degrees

  speakerOn = (temperature > TEMP_LIMIT);

  digitalWrite(SPEAKER_PIN, speakerOn ? HIGH : LOW);

  // MQ-3 alcohol detection

  bool alcoholDetected =
    alcoholValue > alcoholThreshold;

  // Create JSON response

  String json = "{";

  json += "\"temperature\":" + String(temperature, 1) + ",";
  json += "\"humidity\":" + String(humidity, 1) + ",";
  json += "\"alcoholValue\":" + String(alcoholValue) + ",";

  json += "\"alcoholDetected\":";
  json += alcoholDetected ? "true" : "false";
  json += ",";

  json += "\"speakerOn\":";
  json += speakerOn ? "true" : "false";

  json += "}";

  server.send(200, "application/json", json);
}


// ======================================
// 6. SERVO OPEN FUNCTION
// ======================================

void handleOpen() {

  myServo.write(70);

  servoAngle = 70;

  Serial.println("Medicine Box OPENED");

  server.send(200, "text/plain", "Box Opened");
}


// ======================================
// 7. SERVO CLOSE FUNCTION
// ======================================

void handleClose() {

  myServo.write(0);

  servoAngle = 0;

  Serial.println("Medicine Box CLOSED");

  server.send(200, "text/plain", "Box Closed");
}


// ======================================
// 8. SETUP
// ======================================

void setup() {

  Serial.begin(115200);

  // Start DHT11

  dht.begin();

  // MQ-3 ADC configuration

  analogReadResolution(12);

  // Speaker setup

  pinMode(SPEAKER_PIN, OUTPUT);

  digitalWrite(SPEAKER_PIN, LOW);

  // Servo setup

  myServo.setPeriodHertz(50);

  myServo.attach(SERVO_PIN, 500, 2400);

  myServo.write(0);

  Serial.println();
  Serial.println("==============================");
  Serial.println("SMART MEDICINE SAFETY SYSTEM");
  Serial.println("==============================");

  // WiFi connection

  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {

    delay(500);

    Serial.print(".");

  }

  Serial.println();

  Serial.println("WiFi Connected!");

  Serial.print("IP Address: ");

  Serial.println(WiFi.localIP());


  // Website routes

  server.on("/", handleRoot);

  server.on("/data", handleData);

  server.on("/servo/open", handleOpen);

  server.on("/servo/close", handleClose);


  // Start server

  server.begin();

  Serial.println("Web Server Started!");

  Serial.println("==============================");

}


// ======================================
// 9. MAIN LOOP
// ======================================

void loop() {

  server.handleClient();

}
