#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

  
// PIN DEFINITIONS
#define RST_PIN 4
#define SS_PIN 5
#define BUZZER 27
#define RED_LED 32
#define GREEN_LED 33


// NETWORK & CLOUD SETTINGS
const char* WIFI_SSID = "xxxxxxx";
const char* WIFI_PASSWORD = "xxxxxx";

// Your exact Google Web App URL
String webhookUrl = "https://script.google.com/macros/s/xxxxxx/exec";


// APPROVED STUDENT WHITELIST
struct Student {
  String uid;
  String name;
};

// Array of the 3 accepted students
Student whitelist[3] = {
  {"CDA2CC7A", "xxxx"},
  {"4D2ACD7A", "xxxx"},
  {"8D40C07A", "xxxx"}
};

String currentScannedName = "";

// Function to check if a UID is in the whitelist
bool isCardApproved(String scannedUID) {
  for (int i = 0; i < 3; i++) {
    if (whitelist[i].uid == scannedUID) {
      currentScannedName = whitelist[i].name;
      return true;
    }
  }
  return false;
}


// HARDWARE INITIALIZATION
MFRC522 mfrc522(SS_PIN, RST_PIN);
Adafruit_SH1106G display(128, 64, &Wire, -1);

void setup() {
  Serial.begin(115200);
  
  // Pin Setup
  pinMode(BUZZER, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  digitalWrite(RED_LED, HIGH); // Standby mode
  digitalWrite(GREEN_LED, LOW);
  
  // Initialize SPI and RFID
  SPI.begin();
  mfrc522.PCD_Init();
  mfrc522.PCD_DumpVersionToSerial();
  
  // Initialize OLED
  Wire.begin(21, 22);
  if (!display.begin(0x3C, true)) {
    Serial.println("OLED FAILED!");
    while (true);
  }
  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);
  
  // Connect to Wi-Fi
  connectToWiFi();
}

void loop() {
  // 1. Check if a new card is present
  if (!mfrc522.PICC_IsNewCardPresent()) {
    return;
  }
  // 2. Read the card's data
  if (!mfrc522.PICC_ReadCardSerial()) {
    return;
  }

  // 3. Extract the UID into a readable String
  String cardUID = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    cardUID += String(mfrc522.uid.uidByte[i] < 0x10 ? "0" : "");
    cardUID += String(mfrc522.uid.uidByte[i], HEX);
  }
  cardUID.toUpperCase();
  
  Serial.print("Card Scanned: ");
  Serial.println(cardUID);

  // 4. Check if the card is in our whitelist
  if (isCardApproved(cardUID)) {
    beep(100); 
    showStatus("Access Granted", currentScannedName);
    
    // Replace spaces with %20 for the HTTP URL
    String urlName = currentScannedName;
    urlName.replace(" ", "%20"); 
    
    // Send data to Google Sheets
    bool success = sendToGoogleSheets(cardUID + "&name=" + urlName);
    
    if (success) {
      digitalWrite(RED_LED, LOW);
      digitalWrite(GREEN_LED, HIGH);
      showStatus("Attendance Logged", currentScannedName);
      beep(500); 
    } else {
      showStatus("Network Error", cardUID);
      for(int i = 0; i < 3; i++) { beep(100); delay(100); } 
    }
  } 
  else {
    // REJECTED CARD SEQUENCE
    Serial.println("ACCESS DENIED: Unregistered Card");
    showStatus("Access Denied", "Unknown Card");
    
    // Blink red LED and sound error buzzer 3 times
    for (int i = 0; i < 3; i++) {
      digitalWrite(RED_LED, HIGH);
      beep(150);
      digitalWrite(RED_LED, LOW);
      delay(150);
    }
  }
  
  // 5. Reset for the next scan
  delay(2000); 
  digitalWrite(RED_LED, HIGH);
  digitalWrite(GREEN_LED, LOW);
  showStatus("Ready to Scan", "Waiting...");
  
  // Tell the RFID reader to stop reading this specific card to prevent spamming
  mfrc522.PICC_HaltA();
}


// HELPER FUNCTIONS
void connectToWiFi() {
  showStatus("Connecting...", "Wi-Fi");
  Serial.print("Connecting to Wi-Fi");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to Wi-Fi!");
  showStatus("Ready to Scan", "Waiting...");
}

bool sendToGoogleSheets(String uid) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Wi-Fi disconnected.");
    return false;
  }

  // Setup secure client to bypass Google's changing SSL certificates
  WiFiClientSecure client;
  client.setInsecure(); 
  HTTPClient http;

  // Append the scanned UID and Name to your Web App URL
  String fullUrl = webhookUrl + "?uid=" + uid;
  Serial.println("Sending data to Google...");
  
  http.begin(client, fullUrl);
  
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  
  int httpResponseCode = http.GET();
  
  bool success = false;
  if (httpResponseCode > 0) {
    Serial.print("HTTP Response code: ");
    Serial.println(httpResponseCode);
    String payload = http.getString();
    Serial.println(payload);
    success = true;
  } else {
    Serial.print("Error code: ");
    Serial.println(httpResponseCode);
  }
  
  http.end();
  return success;
}

void showStatus(String title, String subtitle) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 10);
  display.println("ESP32 Attendance");
  display.drawLine(0, 22, 128, 22, SH110X_WHITE);
  
  display.setTextSize(2);
  display.setCursor(0, 30);
  display.println(title);
  
  display.setTextSize(1);
  display.setCursor(0, 52);
  display.println(subtitle);
  display.display();
}

void beep(int duration) {
  // Generate a 2000Hz tone for a passive buzzer
  tone(BUZZER, 2000);
  delay(duration);
  noTone(BUZZER);
}
