#include <Arduino.h>
#include <ESP8266WiFi.h>

// 函数声明
void connectToWiFi();
void handleServerClient();
void sendClientData();

// WiFi配置
const char* ssid = "DHYSBSBSBSB";
const char* password = "12345678";

// 服务器配置
const int serverPort = 80;
WiFiServer server(serverPort);

// 客户端配置
const char* serverIP = "192.168.1.100";
const int serverPortClient = 80;

void setup() {
  // Configure serial port
  Serial.begin(115200);
  Serial.println("ESP8266 WiFi Communication Example");
  
  // Connect to WiFi
  connectToWiFi();
  
  // Start server
  server.begin();
  Serial.print("Server started, port: ");
  Serial.println(serverPort);
}

void loop() {
  // Handle server client connections
  handleServerClient();
  
  // Send data as client
  // sendClientData();
  
  // Handle serial input
  if(Serial.available()){
    String input = Serial.readString();
    Serial.println("Received serial input: " + input);
    
    // Simple command handling
    if (input.indexOf("wifi") >= 0) {
      Serial.println("WiFi status: ");
      Serial.print("SSID: ");
      Serial.println(WiFi.SSID());
      Serial.print("IP address: ");
      Serial.println(WiFi.localIP());
      Serial.print("Signal strength: ");
      Serial.println(WiFi.RSSI());
    } else if (input.indexOf("restart") >= 0) {
      Serial.println("Restarting device...");
      ESP.restart();
    }
  }
  
  delay(1000);
}

// Connect to WiFi network
void connectToWiFi() {
  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);
  
  WiFi.begin(ssid, password);
  
  unsigned long startAttemptTime = millis();
  const unsigned long maxAttemptTime = 30000; // 30 seconds timeout
  
  while (WiFi.status() != WL_CONNECTED) {
    if (millis() - startAttemptTime > maxAttemptTime) {
      Serial.println("");
      Serial.println("WiFi connection timeout");
      return;
    }
    
    delay(500);
    Serial.print(".");
    
    // Print detailed status
    switch (WiFi.status()) {
      case WL_CONNECTED:
        Serial.println("Connected");
        break;
      case WL_IDLE_STATUS:
        // Idle status, normal
        break;
      case WL_NO_SSID_AVAIL:
        Serial.println("SSID not found");
        break;
      case WL_SCAN_COMPLETED:
        // Scan completed, normal
        break;
      case WL_CONNECT_FAILED:
        Serial.println("Connection failed");
        break;
      case WL_CONNECTION_LOST:
        Serial.println("Connection lost");
        break;
      case WL_DISCONNECTED:
        // Disconnected, normal
        break;
      case WL_NO_SHIELD:
        Serial.println("No WiFi shield");
        break;
      case WL_WRONG_PASSWORD:
        Serial.println("Wrong password");
        break;
      default:
        Serial.print("Unknown status: ");
        Serial.println(WiFi.status());
        break;
    }
  }
  
  Serial.println("");
  Serial.println("WiFi connected successfully");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
}

// Handle server client connections
void handleServerClient() {
  WiFiClient client = server.available();
  
  if (client) {
    Serial.println("New client connected");
    
    // Read client data completely
    String request = "";
    unsigned long startTime = millis();
    while (client.available() && (millis() - startTime) < 1000) {
      char c = client.read();
      request += c;
      delay(1); // Small delay to allow more data to arrive
    }
    Serial.println(request);
    
    // Send response
    client.println("HTTP/1.1 200 OK");
    client.println("Content-Type: text/html");
    client.println("Connection: close");
    client.println("Cache-Control: no-cache");
    client.println();
    client.println("<!DOCTYPE html>");
    client.println("<html>");
    client.println("<head>");
    client.println("<title>ESP8266 Server</title>");
    client.println("</head>");
    client.println("<body>");
    client.println("<h1>ESP8266 WiFi Server</h1>");
    client.println("<p>Hello, World!</p>");
    client.println("<p>IP Address: " + WiFi.localIP().toString() + "</p>");
    client.println("<p>Current time: " + String(millis() / 1000) + " seconds</p>");
    client.println("</body>");
    client.println("</html>");
    
    // Wait for data to be sent
    client.flush();
    delay(10);
    client.stop();
    Serial.println("Client disconnected");
  }
}

// Send data as client
void sendClientData() {
  WiFiClient client;
  
  if (client.connect(serverIP, serverPortClient)) {
    Serial.println("Connected to server successfully");
    
    // Send data
    client.println("GET / HTTP/1.1");
    client.println("Host: " + String(serverIP));
    client.println("Connection: close");
    client.println();
    
    // Read response
    while (client.available()) {
      String line = client.readStringUntil('\r');
      Serial.println(line);
    }
    
    client.stop();
  } else {
    Serial.println("Failed to connect to server");
  }
}