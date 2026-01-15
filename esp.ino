#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* ssid = "Fergus WiFi";
const char* password = "RogersFergus"; // change this since you posted it earlier

ESP8266WebServer server(80);

void sendCmd(const char* cmd) {
  Serial.print(cmd);
  Serial.print("\n"); // newline so Uno can parse full command
}

String page() {
  return R"HTML(
<!doctype html><html><head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<style>
body{font-family:system-ui;margin:40px;}
button{font-size:20px;padding:14px 18px;margin:8px 8px 0 0;}
.small{opacity:.7;margin-top:14px}
</style></head>
<body>
<h2>Smart Switch</h2>
<button onclick="fetch('/on')">ON</button>
<button onclick="fetch('/off')">OFF</button>
<button onclick="fetch('/toggle')">TOGGLE</button>
<div class="small" id="s"></div>
<script>
document.getElementById('s').textContent="Ready";
</script>
</body></html>
)HTML";
}


void setup() {
  Serial.begin(9600); // serial to Uno

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(200);

  // Routes
  server.on("/", [](){ server.send(200, "text/html", page()); });

  server.on("/on", [](){
    sendCmd("ON");
    server.send(200, "text/plain", "OK");
  });

  server.on("/off", [](){
    sendCmd("OFF");
    server.send(200, "text/plain", "OK");
  });

  server.on("/toggle", [](){
    sendCmd("TOGGLE");
    server.send(200, "text/plain", "OK");
  });

  server.on("/ping", [](){
    server.send(200, "text/plain", "pong");
  });

  server.begin();

  // Print URL for you
  Serial.print("ESP IP: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  server.handleClient();
}
