#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ArduinoOTA.h>
#include <Servo.h>

// --- Motor Pins ---
int in1 = D5;
int in2 = D6;
int in3 = D7;
int in4 = D8;

// --- Smart Irrigation Pins ---
const int soilPin = A0;
const int relayPin = D1;
const int ledPin = D2;
const int servoPin = D3;
const int buzPin = D0;       // (Not used anymore but still initialized)
const int wifiLedPin = D2;

int SPEED = 122;
int speed_Coeff = 3;
int threshold = 700;

int moistureVal = 0;
bool isWatering = false;

ESP8266WebServer server(80);
Servo myServo;

String command;
String sta_ssid = "YOUR_WIFI_SSID";          // Replace with your WiFi Network SSID
String sta_password = "YOUR_WIFI_PASSWORD";  // Replace with your WiFi Network Password

void setup() {
  Serial.begin(115200);
  Serial.println("\n*Booting Manual Smart Irrigation Car*");

  pinMode(in1, OUTPUT); pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT); pinMode(in4, OUTPUT);
  pinMode(relayPin, OUTPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(buzPin, OUTPUT); // Buzzer still initialized safely
  pinMode(wifiLedPin, OUTPUT);

  digitalWrite(relayPin, HIGH);  // Pump OFF
  digitalWrite(ledPin, LOW);
  digitalWrite(buzPin, LOW);
  digitalWrite(wifiLedPin, HIGH);
  Stop();

  myServo.attach(servoPin);
  myServo.write(0);

  WiFi.mode(WIFI_STA);
  WiFi.begin(sta_ssid.c_str(), sta_password.c_str());
  Serial.print("Connecting");
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 10000) {
    Serial.print(".");
    delay(500);
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nConnected! IP: " + WiFi.localIP().toString());
    digitalWrite(wifiLedPin, LOW);
  } else {
    WiFi.mode(WIFI_AP);
    WiFi.softAP("IrrigationCar");
    Serial.println("\nStarted AP Mode. IP: " + WiFi.softAPIP().toString());
  }

  // Routes
  server.on("/", HTTP_handleRoot);
  server.on("/moisture", []() {
    moistureVal = analogRead(soilPin);
    server.send(200, "text/plain", String(moistureVal));
  });
  server.on("/dip", []() {
    myServo.write(90);
    delay(800);
    myServo.write(0);
    server.send(200, "text/plain", "Sensor Dipped");
  });
  server.on("/water", []() {
    digitalWrite(relayPin, LOW);
    digitalWrite(ledPin, HIGH);
    isWatering = true;
    server.send(200, "text/plain", "Watering Started");
  });
  server.on("/stopwater", []() {
    digitalWrite(relayPin, HIGH);
    digitalWrite(ledPin, LOW);
    isWatering = false;
    server.send(200, "text/plain", "Watering Stopped");
  });

  server.onNotFound(HTTP_handleRoot);
  server.begin();
  ArduinoOTA.begin();
}

void loop() {
  ArduinoOTA.handle();
  server.handleClient();

  command = server.arg("State");
  if (command == "F") { Forward(); sendStatus("Moving Forward"); }
  else if (command == "B") { Backward(); sendStatus("Moving Backward"); }
  else if (command == "L") { TurnLeft(); sendStatus("Turning Left"); }
  else if (command == "R") { TurnRight(); sendStatus("Turning Right"); }
  else if (command == "G") { ForwardLeft(); sendStatus("Forward Left"); }
  else if (command == "H") { BackwardLeft(); sendStatus("Backward Left"); }
  else if (command == "I") { ForwardRight(); sendStatus("Forward Right"); }
  else if (command == "J") { BackwardRight(); sendStatus("Backward Right"); }
  else if (command == "S") { Stop(); sendStatus("Stopped"); }
  else if (command >= "0" && command <= "q") sendStatus("Speed Changed"); 
}

void sendStatus(String msg) {
  server.send(200, "text/plain", msg);
}

// ========== Web Interface ==========

void HTTP_handleRoot() {
  String page = R"====(
    <!DOCTYPE html>
    <html>
    <head>
      <meta name="viewport" content="width=device-width, initial-scale=1">
      <title>Manual Irrigation Car</title>
      <style>
        body { font-family: Arial; text-align: center; background: #f0f0f0; padding: 10px; }
        button {
          width: 45%; max-width: 180px; height: 50px;
          margin: 8px 5px; font-size: 16px;
          border-radius: 10px; border: none;
          background-color: #4CAF50; color: white;
        }
        #statusBox, #moistureBox {
          margin-top: 15px; font-size: 18px;
          background: #fff; padding: 10px;
          border-radius: 8px;
          box-shadow: 0 2px 5px rgba(0,0,0,0.2);
          display: inline-block;
        }
        h2 { color: green; }
      </style>
    </head>
    <body>
      <h2>AGRIBOT</h2>
      <div>
        <button onclick="sendCommand('F')">Forward</button><br>
        <button onclick="sendCommand('L')">Left</button>
        <button onclick="sendCommand('S')">Stop</button>
        <button onclick="sendCommand('R')">Right</button><br>
        <button onclick="sendCommand('B')">Backward</button><br><br>
        <button onclick="dipSensor()">Dip Sensor</button><br>
        <button onclick="water()">Start Watering</button>
        <button onclick="stopWater()">Stop Watering</button>
      </div>
      <div id="statusBox">Status: Ready</div><br>
      <div id="moistureBox">Soil Moisture: ---</div>

      <script>
        function sendCommand(cmd) {
          var xhttp = new XMLHttpRequest();
          xhttp.onreadystatechange = function() {
            if (this.readyState == 4 && this.status == 200) {
              document.getElementById("statusBox").innerText = "Status: " + this.responseText;
            }
          };
          xhttp.open("GET", "/?State=" + cmd, true);
          xhttp.send();
        }

        function dipSensor() {
          fetch("/dip").then(res => res.text()).then(text => {
            document.getElementById("statusBox").innerText = "Status: " + text;
          });
        }

        function water() {
          fetch("/water").then(res => res.text()).then(text => {
            document.getElementById("statusBox").innerText = "Status: " + text;
          });
        }

        function stopWater() {
          fetch("/stopwater").then(res => res.text()).then(text => {
            document.getElementById("statusBox").innerText = "Status: " + text;
          });
        }

        function updateMoisture() {
          fetch("/moisture").then(res => res.text()).then(data => {
            document.getElementById("moistureBox").innerText = "Soil Moisture: " + data;
          });
        }

        setInterval(updateMoisture, 2000);
      </script>
    </body>
    </html>
  )====";

  server.send(200, "text/html", page);
}

// ========== Motor Control ==========

void Forward() {
  analogWrite(in1, SPEED); digitalWrite(in2, LOW);
  analogWrite(in3, SPEED); digitalWrite(in4, LOW);
}
void Backward() {
  digitalWrite(in1, LOW); analogWrite(in2, SPEED);
  digitalWrite(in3, LOW); analogWrite(in4, SPEED);
}
void TurnLeft() {
  analogWrite(in1, SPEED); digitalWrite(in2, LOW);
  digitalWrite(in3, LOW); analogWrite(in4, SPEED);
}
void TurnRight() {
  digitalWrite(in1, LOW); analogWrite(in2, SPEED);
  analogWrite(in3, SPEED); digitalWrite(in4, LOW);
}
void ForwardLeft() {
  analogWrite(in1, SPEED); digitalWrite(in2, LOW);
  analogWrite(in3, SPEED / speed_Coeff); digitalWrite(in4, LOW);
}
void BackwardLeft() {
  digitalWrite(in1, LOW); analogWrite(in2, SPEED);
  digitalWrite(in3, LOW); analogWrite(in4, SPEED / speed_Coeff);
}
void ForwardRight() {
  analogWrite(in1, SPEED / speed_Coeff); digitalWrite(in2, LOW);
  analogWrite(in3, SPEED); digitalWrite(in4, LOW);
}
void BackwardRight() {
  digitalWrite(in1, LOW); analogWrite(in2, SPEED / speed_Coeff);
  digitalWrite(in3, LOW); analogWrite(in4, SPEED);
}
void Stop() {
  digitalWrite(in1, LOW); digitalWrite(in2, LOW);
  digitalWrite(in3, LOW); digitalWrite(in4, LOW);
}
