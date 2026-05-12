#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* ssid = "realme";
const char* password = "1213121314";

ESP8266WebServer server(80);

// ================= SEND COMMAND =================
void sendCmd(String c){
  Serial.println(c);   // send to Arduino Mega
}

// ================= WEB PAGE =================
void handleRoot() {

String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">

<style>
body { text-align:center; font-family:Arial; }
button {
  width:80px;
  height:60px;
  font-size:16px;
  margin:5px;
}
#mode {
  font-size:22px;
  font-weight:bold;
  color:blue;
}
</style>

</head>
<body>

<h2 id="mode">Mode: MANUAL</h2>



<button onclick="setMode('AUTO')">AUTO</button>
<button onclick="setMode('MANUAL')">MANUAL</button><br><br>

<!-- MOTOR -->
<button ontouchstart="send('F')" ontouchend="send('STOP')" 
        onmousedown="send('F')" onmouseup="send('STOP')">F</button><br>

<button ontouchstart="send('L')" ontouchend="send('STOP')" 
        onmousedown="send('L')" onmouseup="send('STOP')">L</button>

<button ontouchstart="send('R')" ontouchend="send('STOP')" 
        onmousedown="send('R')" onmouseup="send('STOP')">R</button><br>

<button ontouchstart="send('B')" ontouchend="send('STOP')" 
        onmousedown="send('B')" onmouseup="send('STOP')">B</button><br><br>

<!-- SERVO -->
<button ontouchstart="send('BL')" ontouchend="send('STOP')" 
        onmousedown="send('BL')" onmouseup="send('STOP')">BL</button>

<button ontouchstart="send('BR')" ontouchend="send('STOP')" 
        onmousedown="send('BR')" onmouseup="send('STOP')">BR</button><br>

<button ontouchstart="send('HU')" ontouchend="send('STOP')" 
        onmousedown="send('HU')" onmouseup="send('STOP')">HU</button>

<button ontouchstart="send('HD')" ontouchend="send('STOP')" 
        onmousedown="send('HD')" onmouseup="send('STOP')">HD</button><br><br>

<!-- LASER -->
<button onclick="send('LASER')">LASER</button>

<!-- STOP -->
<button onclick="send('STOP')">STOP</button>

<script>
function send(cmd){
  fetch("/cmd?c=" + cmd);
}

function setMode(m){
  fetch("/cmd?c=" + m);
  document.getElementById("mode").innerHTML = "Mode: " + m;
}
</script>

</body>
</html>
)rawliteral";

  server.send(200, "text/html", html);
}

// ================= HANDLE COMMAND =================
void handleCmd() {
  String c = server.arg("c");
  Serial.println(c);   // send to Arduino Mega
  server.send(200, "text/plain", "OK");
}

// ================= SETUP =================
void setup() {
  Serial.begin(9600);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected!");
  Serial.print("ESP8266 IP Address: ");
  Serial.println(WiFi.localIP());   // ⭐ IMPORTANT

  server.on("/", handleRoot);
  server.on("/cmd", handleCmd);

  server.begin();
  Serial.println("Server started");
}

// ================= LOOP =================
void loop() {
  server.handleClient();
}