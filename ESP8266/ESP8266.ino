#include <ESP8266WiFi.h>
#include <SoftwareSerial.h>

const char* ssid     = "agusjn";
const char* password = "12345678";

WiFiServer server(80);

// Chân kết nối với STM32
#define STM32_RX  5   
#define STM32_TX  4   
SoftwareSerial STM32(STM32_RX, STM32_TX);

String dist = "0";
String rain = "NO";
String relay = "OFF";

unsigned long previousTime = 0;
const long timeoutTime = 2000;

void setup() {
  Serial.begin(115200);
  STM32.begin(9600);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");
  Serial.print("IP Address: http://");
  Serial.println(WiFi.localIP());

  server.begin();
}

void loop() {
  WiFiClient client = server.available();
  if (client) {
    String currentLine = "";
    unsigned long currentTime = millis();
    previousTime = currentTime;

    while (client.connected() && currentTime - previousTime <= timeoutTime) {
      currentTime = millis();
      if (client.available()) {
        char c = client.read();
        if (c == '\n') {
          if (currentLine.length() == 0) {
            sendHTML(client);
            break;
          } else {
            currentLine = "";
          }
        } else if (c != '\r') {
          currentLine += c;
        }
      }
    }
    client.stop();
  }

  // Nhận dữ liệu từ STM32
  while (STM32.available()) {
    String data = STM32.readStringUntil('\n');
    data.trim();
    if (data.startsWith("DIST:")) dist = data.substring(5);
    else if (data.startsWith("RAIN:")) rain = data.substring(5);
    else if (data.startsWith("RELAY:")) relay = data.substring(6);
  }
}

void sendHTML(WiFiClient client) {
  client.println("HTTP/1.1 200 OK");
  client.println("Content-type:text/html");
  client.println("Connection: close");
  client.println();

  client.println("<!DOCTYPE html><html>");
  client.println("<head><meta charset=\"UTF-8\"><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">");
  client.println("<meta http-equiv=\"refresh\" content=\"3\">");
  client.println("<title>Cảnh Báo Ngập Lụt</title>");
  client.println("<style>body{font-family:Arial;text-align:center;background:#f0f0f0;margin:0;padding:20px;}");
  client.println(".container{max-width:400px;margin:0 auto;background:white;padding:20px;border-radius:15px;box-shadow:0 0 15px rgba(0,0,0,0.2);}");
  client.println("h1{color:#2c3e50;} .status{margin:15px 0;padding:15px;border-radius:10px;color:white;font-size:1.4em;}");
  client.println(".dist{background:#3498db;} .rain{background:#e74c3c;} .relay{background:#2ecc71;}");
  client.println(".btn{display:inline-block;padding:15px 30px;margin:10px;font-size:1.3em;color:white;border-radius:10px;text-decoration:none;}");
  client.println(".on{background:#27ae60;} .off{background:#c0392b;}</style></head>");

  client.println("<body><div class=\"container\">");
  client.println("<h1>CẢNH BÁO NGẬP LỤT</h1>");
  client.println("<div class=\"status dist\">Khoảng cách: <strong>" + dist + " cm</strong></div>");
  client.println("<div class=\"status rain\">Trạng thái mưa: <strong>" + rain + "</strong></div>");
  client.println("<div class=\"status relay\">Relay: <strong>" + relay + "</strong></div>");
  client.println("<a href=\"/relay/on\"><div class=\"btn on\">BẬT RELAY</div></a>");
  client.println("<a href=\"/relay/off\"><div class=\"btn off\">TẮT RELAY</div></a>");
  client.println("</div></body></html>");
  client.println();
}