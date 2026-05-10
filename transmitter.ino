#include <WebServer.h>
#include <WiFi.h>

#define RXD2 15
#define TXD2 14
#define LED_PIN 4

// ===== WIFI =====
const char* ssid = "estrella";
const char* password = "MiaLuna2025";

// ===== TCP (PuTTY) =====
WiFiServer tcpServer(23);
WiFiClient tcpClient;

// ===== WEB =====
WebServer server(80);

// Buffer para mostrar en web
String serialMonitor = "";

void handleRoot() {

  String html = R"rawliteral(
  <!DOCTYPE html>
  <html>
  <head>
    <meta charset="utf-8">
    <title>ESP32 Serial Monitor</title>

    <style>
      body{
        background:#111;
        color:#0f0;
        font-family:monospace;
        padding:20px;
      }

      #terminal{
        background:black;
        border:1px solid #0f0;
        padding:10px;
        height:500px;
        overflow:auto;
        white-space:pre-wrap;
      }
    </style>
  </head>

  <body>

    <h2>ESP32 WiFi Serial Monitor</h2>

    <div id="terminal"></div>

    <script>
      async function updateTerminal() {
        const response = await fetch('/data');
        const text = await response.text();

        document.getElementById('terminal').textContent = text;

        // auto scroll
        const term = document.getElementById('terminal');
        term.scrollTop = term.scrollHeight;
      }

      setInterval(updateTerminal, 500);
    </script>

  </body>
  </html>
  )rawliteral";

  server.send(200, "text/html", html);
}

void handleData() {
  server.send(200, "text/plain", serialMonitor);
}

void setup() {

  Serial.begin(115200);


  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  // UART STM32
  Serial2.begin(115200, SERIAL_8N1, RXD2, TXD2);

  Serial.println("Conectando WiFi...");

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi conectado");

  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  // ===== TCP =====
  tcpServer.begin();

  // ===== WEB =====
  server.on("/", handleRoot);
  server.on("/data", handleData);

  server.begin();

  Serial.println("Servidor WEB iniciado");
  Serial.println("Abre navegador con la IP del ESP32");
    digitalWrite(LED_PIN, HIGH);
}

void loop() {

  server.handleClient();

  // Esperar cliente PuTTY
  if (!tcpClient || !tcpClient.connected()) {
    tcpClient = tcpServer.available();
  }

  // ===== STM32 -> WiFi =====
  while (Serial2.available()) {

    char c = Serial2.read();

    blinkLed();
    // PuTTY
    if (tcpClient && tcpClient.connected()) {
      tcpClient.write(c);
    }

    // WEB
    serialMonitor += c;

    // Serial IDE
    Serial.write(c);
  }

  // ===== PuTTY -> STM32 =====
  while (tcpClient.available()) {

    char c = tcpClient.read();

    Serial2.write(c);
    blinkLed();
  }

  // Limitar tamaño buffer
  if (serialMonitor.length() > 4000) {
    serialMonitor.remove(0, 2000);
  }
}

void blinkLed() {
  digitalWrite(LED_PIN, HIGH);
  delay(20);
  digitalWrite(LED_PIN, LOW);
}