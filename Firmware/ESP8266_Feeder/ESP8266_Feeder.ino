#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClient.h>
#include <Servo.h>

// --- configuration ---
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// REPLACE with your computer's IP address (e.g., 192.168.1.100)
// Ensure your firewall allows incoming connections on the port (usually 5000 or 5001 for .NET)
const char* serverIp = "192.168.1.X"; 
const int serverPort = 5000; // Use the HTTP port of your .NET app

const int servoPin = D1; // GPIO 5
const int ledPin = D2;   // GPIO 4 (Built-in LED is often D4, but using D2 for external LED)

Servo myServo;
WiFiClient wifiClient;

void setup() {
  Serial.begin(115200);
  delay(100);

  // Hardware Setup
  myServo.attach(servoPin);
  myServo.write(0); // Initial position
  
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW); // OFF (assuming active HIGH for external LED)

  // WiFi Connection
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    
    // Construct URL: http://<IP>:<PORT>/api/device/commands
    String url = "http://" + String(serverIp) + ":" + String(serverPort) + "/api/device/commands";

    // Begin connection
    if (http.begin(wifiClient, url)) { // Use WiFiClient for HTTP (not HTTPS)
      int httpCode = http.GET();

      if (httpCode > 0) {
        if (httpCode == HTTP_CODE_OK) {
          String payload = http.getString();
          Serial.println("Received: " + payload);
          
          // Simple string check for the command (JSON parsing is robust, but string search is lighter)
          // Payload format expected: {"command":"FEED"} or {"command":"NONE"}
          if (payload.indexOf("\"command\":\"FEED\"") >= 0) {
            performFeed();
            sendAck("FEED_DONE", "Feeding cycle completed");
          }
        }
      } else {
        Serial.printf("[HTTP] GET failed, error: %s\n", http.errorToString(httpCode).c_str());
      }
      http.end();
    } else {
       Serial.printf("[HTTP] Unable to connect\n");
    }
  }

  delay(2000); // Poll every 2 seconds
}

void performFeed() {
  Serial.println("Feeding...");
  
  // LED On
  digitalWrite(ledPin, HIGH); 
  
  // Servo Move 90 degrees
  myServo.write(90);
  delay(1000); // Wait 1 second (dispense time)
  
  // Servo Return
  myServo.write(0);
  delay(500);
  
  // LED Off
  digitalWrite(ledPin, LOW);
  
  Serial.println("Feed Complete");
}

void sendAck(String status, String message) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String url = "http://" + String(serverIp) + ":" + String(serverPort) + "/api/device/ack";
    
    http.begin(wifiClient, url); // Correctly pass WiFiClient
    http.addHeader("Content-Type", "application/json");
    
    String json = "{\"status\":\"" + status + "\",\"message\":\"" + message + "\"}";
    int httpCode = http.POST(json);
    
    if(httpCode > 0) {
      Serial.printf("[HTTP] ACK sent code: %d\n", httpCode);
    } else {
      Serial.printf("[HTTP] ACK failed, error: %s\n", http.errorToString(httpCode).c_str());
    }
    http.end();
  }
}
