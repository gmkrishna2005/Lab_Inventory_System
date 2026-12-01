#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <map>

// --------- User Config ---------
const char* ssid     = "YOUR_HOTSPOT_SSID";
const char* password = "YOUR_HOTSPOT_PASSWORD";

LiquidCrystal_I2C lcd(0x27, 16, 2); // adjust I2C address if needed

const int ADD_BTN    = 14;
const int REMOVE_BTN = 27;
const int LED_PIN    = 2;

WebServer server(80);

// Inventory store
std::map<String, int> stock;
// Barcode → Item name map
std::map<String, String> nameByCode = {
  {"8901234567890", "Solder Wire"},
  {"9781234567897", "Multimeter"},
  {"12345670", "Resistor Kit"},
};

String lastItem = "";
String statusMsg = "";

// HTML page
String htmlPage() {
  String page = "<!doctype html><html><head><meta charset='utf-8'>"
                "<meta http-equiv='refresh' content='5'>"
                "<title>Lab Inventory</title>"
                "<style>body{font-family:sans-serif} table,td,th{border:1px solid #aaa;border-collapse:collapse;padding:6px}</style>"
                "</head><body>";
  page += "<h2>Lab Inventory (ESP32)</h2>";
  page += "<p><b>Last:</b> " + lastItem + " &nbsp; <b>Status:</b> " + statusMsg + "</p>";
  page += "<table><tr><th>Item</th><th>Count</th></tr>";
  for (auto &kv : stock) {
    page += "<tr><td>" + kv.first + "</td><td>" + String(kv.second) + "</td></tr>";
  }
  page += "</table></body></html>";
  return page;
}

// Handle GET /
void handleRoot() {
  server.send(200, "text/html", htmlPage());
}

// Handle POST /scan with body: code=BARCODE
void handleScan() {
  if (server.hasArg("code")) {
    String code = server.arg("code");
    String item = nameByCode.count(code) ? nameByCode[code] : ("Unknown(" + code + ")");
    lastItem = item;

    // Show on LCD
    lcd.clear();
    lcd.setCursor(0,0); lcd.print(item.substring(0,16));
    lcd.setCursor(0,1); lcd.print("Scan OK");
    statusMsg = "Scan OK";
    server.send(200, "text/plain", "OK");
  } else {
    server.send(400, "text/plain", "Missing 'code'");
  }
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(ADD_BTN, INPUT_PULLUP);
  pinMode(REMOVE_BTN, INPUT_PULLUP);

  Wire.begin();
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0); lcd.print("Booting...");

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(400);
    digitalWrite(LED_PIN, !digitalRead(LED_PIN));
  }
  digitalWrite(LED_PIN, LOW);

  lcd.clear();
  lcd.setCursor(0,0); lcd.print("IP:");
  lcd.setCursor(3,0); lcd.print(WiFi.localIP().toString());

  server.on("/", HTTP_GET, handleRoot);
  server.on("/scan", HTTP_POST, handleScan);
  server.begin();
}

void loop() {
  server.handleClient();

  // Button logic (active LOW because INPUT_PULLUP)
  static uint32_t t = 0;
  if (millis() - t > 80) { // debounce
    if (!digitalRead(ADD_BTN) && lastItem.length()) {
      stock[lastItem]++;
      lcd.setCursor(0,1); lcd.print("Added          ");
      statusMsg = "Added";
      t = millis();
    } else if (!digitalRead(REMOVE_BTN) && lastItem.length()) {
      stock[lastItem] = max(0, stock[lastItem]-1);
      lcd.setCursor(0,1); lcd.print("Removed        ");
      statusMsg = "Removed";
      t = millis();
    }
  }
}
