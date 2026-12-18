#include <WiFi.h>
#include <HTTPClient.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "time.h"
#include <HardwareSerial.h>

// ===== WIFI CONFIG =====
const char* WIFI_SSID = "JK";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";
const char* GOOGLE_SCRIPT_URL = "YOUR_GOOGLE_SCRIPT_URL";

// ===== RFID PINS =====
#define SS_PIN 5
#define RST_PIN 4

// ===== BUZZER =====
#define BUZZER_PIN 25

// ===== LCD CONFIG =====
LiquidCrystal_I2C lcd(0x27, 16, 2);
MFRC522 rfid(SS_PIN, RST_PIN);

// ===== NTP TIME =====
const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 19800; // IST +5:30
const int daylightOffset_sec = 0;

// ===== GSM CONFIG =====
HardwareSerial sim800(2); // use UART2 on ESP32
#define SIM800_TX 17
#define SIM800_RX 16
#define PHONE_NUMBER "+91XXXXXXXXXX" // change to your phone number

// ===== VARIABLES =====
String lastUID = "";
unsigned long lastScanTime = 0;

// ===== HELPER FUNCTIONS =====
String getDateTime() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo, 5000)) {
    Serial.println("Failed to get time from NTP");
    return "00/00/0000 00:00:00";
  }
  char buff[25];
  strftime(buff, sizeof(buff), "%d/%m/%Y %H:%M:%S", &timeinfo);
  return String(buff);
}

String getName(String uid) {
  if(uid=="63941B65") return "B.Veeraswami";// change 
  else if(uid=="03A31B65") return "B.Sravan";// change
  else if(uid=="83F71865") return "C.Nissi";// change
  else if(uid=="239B1D65") return "D.Vishnu";// change
  else if(uid=="C3B61165") return "D.Srinu";// change
  else if(uid=="93430F65") return "G.Lokaraju";// change
  else if(uid=="F3A40D65") return "J.Kruparam";// change
  else if(uid=="23961F65") return "M.Rajesh";// change
  else if(uid=="43961F65") return "M.Vijay";// change
  else if(uid=="F3FD1865") return "M.Pradeep";// change
  else if(uid=="13981D65") return "M.Rajesh(12)";// change
  else if(uid=="D3FD1865") return "M.Eshwar";// change
  else if(uid=="63961F65") return "N.Pavan";// change
  else if(uid=="33420F65") return "P.Gurusanjay";// change
  else if(uid=="33410F65") return "P.Udaychandu";// change
  else if(uid=="E3B91165") return "SK.Shasha";// change
  else if(uid=="E3B71165") return "S.Vamshi";// change
  else if(uid=="A3B71165") return "S.Venkatesh";// change
  else if(uid=="93A01F65") return "S.Ravi";// change
  else if(uid=="E3A21B65") return "S.Krishna";// change
  else if(uid=="C3A21B65") return "S.Sukshem";// change
  else if(uid=="83941B65") return "Y.Chetanram";// change
  else if(uid=="A3A21B65") return "HY.Raghu";// change
  else if(uid=="A3941B65") return "M.Shivaji";// change
  else return "Unknown";// change
}

String urlEncodeMinimal(String s) {
  s.replace(" ", "%20");
  s.replace(":", "%3A");
  s.replace("#", "%23");
  s.replace("%", "%25");
  s.replace("&", "%26");
  s.replace("?", "%3F");
  s.replace("=", "%3D");
  s.replace("+", "%2B");
  s.replace("\"", "%22");
  s.replace("(", "%28");
  s.replace(")", "%29");
  return s;
}

bool sendToGoogleSheets(String name, String uid, String datetime) {
  if(WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi not connected - skipping upload");
    return false;
  }

  HTTPClient http;
  String safeName = urlEncodeMinimal(name);
  String safeUID  = urlEncodeMinimal(uid);
  String safeDT   = urlEncodeMinimal(datetime);

  String url = String(GOOGLE_SCRIPT_URL) + "?uid=" + safeUID + "&name=" + safeName + "&status=Present&datetime=" + safeDT;

  Serial.println("Sending URL:");
  Serial.println(url);

  http.begin(url);
  int httpCode = http.GET();

  if (httpCode > 0) {
    String resp = http.getString();
    Serial.print("HTTP code: "); Serial.println(httpCode);
    Serial.print("Response: "); Serial.println(resp);
  } else {
    Serial.print("HTTP request failed, error: ");
    Serial.println(http.errorToString(httpCode));
  }

  http.end();
  return (httpCode == 200);
}

// ===== GSM HELPER =====
void waitSIM800LNetwork() {
  Serial.println("Checking SIM800L network...");
  String resp = "";
  unsigned long start = millis();
  while (millis() - start < 15000) { // 15 seconds max wait
    sim800.println("AT+CREG?");
    delay(500);
    while (sim800.available()) {
      resp += (char)sim800.read();
    }
    if (resp.indexOf(",1") > 0 || resp.indexOf(",5") > 0) {
      Serial.println("SIM800L network ready");
      return;
    }
  }
  Serial.println("SIM800L network not ready!");
}

void sendSMS(String msg) {
  waitSIM800LNetwork();
  sim800.println("AT+CMGF=1");
  delay(500);
  sim800.print("AT+CMGS=\"");
  sim800.print(PHONE_NUMBER);
  sim800.println("\"");
  delay(500);
  sim800.print(msg);
  sim800.write(26); // CTRL+Z
  Serial.println("SMS sent: " + msg);
  delay(5000); // give time to send properly
}

// ===== SETUP =====
void setup() {
  Serial.begin(115200);
  sim800.begin(9600, SERIAL_8N1, SIM800_RX, SIM800_TX);
  delay(1000);

  Wire.begin(21,22);
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0,0); lcd.print("Starting...");

  SPI.begin();
  rfid.PCD_Init();
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  // WiFi Connect
  lcd.clear();
  lcd.setCursor(0,0); lcd.print("WiFi connecting");
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  int retries = 0;
  while (WiFi.status() != WL_CONNECTED && retries < 40) {
    delay(250);
    Serial.print(".");
    retries++;
  }
  lcd.clear();
  if (WiFi.status() == WL_CONNECTED) {
    lcd.setCursor(0,0); lcd.print("WiFi Connected");
    lcd.setCursor(0,1); lcd.print(WiFi.localIP().toString());
    Serial.println("\nWiFi connected: " + WiFi.localIP().toString());
  } else {
    lcd.setCursor(0,0); lcd.print("WiFi Failed!");
    lcd.setCursor(0,1); lcd.print("Check creds");
  }

  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
  delay(1000);

  lcd.clear();
  lcd.setCursor(0,0); lcd.print("Scan Card...");
  lcd.setCursor(0,1); lcd.print("-- Ready --");
}

// ===== MAIN LOOP =====
void loop() {
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) return;

  String uidStr = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) uidStr += "0";
    uidStr += String(rfid.uid.uidByte[i], HEX);
  }
  uidStr.toUpperCase();

  if (uidStr == lastUID && (millis() - lastScanTime < 2000)) {
    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();
    return;
  }
  lastUID = uidStr;
  lastScanTime = millis();

  String name = getName(uidStr);
  String datetime = getDateTime();
  Serial.println("UID: " + uidStr + " Name: " + name + " Time: " + datetime);

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print(name.length() > 16 ? name.substring(0,16) : name);
  lcd.setCursor(0,1);
  lcd.print(datetime.substring(0,16));

  digitalWrite(BUZZER_PIN, HIGH); delay(120); digitalWrite(BUZZER_PIN, LOW);

  bool success = sendToGoogleSheets(name, uidStr, datetime);
  String smsText = "Attendance: " + name + " UID: " + uidStr + " Time: " + datetime;
  sendSMS(smsText);

  lcd.setCursor(0,1);
  if (success) lcd.print("Attendance OK   ");
  else lcd.print("Upload Failed   ");

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  delay(1500);
  lcd.clear();
  lcd.setCursor(0,0); lcd.print("Scan Card...");
  lcd.setCursor(0,1); lcd.print("-- Ready --");
}
