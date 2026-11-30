
#include <SoftwareSerial.h>
#include <TinyGPSPlus.h>

// -------- Pin configuration --------
#define ACC_X A0
#define ACC_Y A1
#define ACC_Z A2

#define BUTTON_PIN 2
#define BUZZER_PIN 9

// GPS: Arduino RX, TX
SoftwareSerial gpsSerial(4, 3);
TinyGPSPlus gps;

// GSM: Arduino RX, TX
SoftwareSerial gsmSerial(7, 8);

// -------- Settings --------
const int IMPACT_THRESHOLD = 75; // Calibrate after testing
const unsigned long ALERT_COOLDOWN = 60000;

int baseX, baseY, baseZ;
unsigned long lastAlertTime = 0;

String emergencyNumber = "+91XXXXXXXXXX"; // Replace with emergency contact

// -------- Accelerometer calibration --------
void calibrateAccelerometer() {
  long xTotal = 0, yTotal = 0, zTotal = 0;

  Serial.println("Keep the sensor stationary...");
  delay(2000);

  for (int i = 0; i < 100; i++) {
    xTotal += analogRead(ACC_X);
    yTotal += analogRead(ACC_Y);
    zTotal += analogRead(ACC_Z);
    delay(10);
  }

  baseX = xTotal / 100;
  baseY = yTotal / 100;
  baseZ = zTotal / 100;

  Serial.println("Accelerometer calibrated.");
}

// -------- GPS reading --------
String getGPSLocation() {
  String location = "GPS location unavailable";

  gpsSerial.listen();

  unsigned long startTime = millis();

  while (millis() - startTime < 15000) {
    while (gpsSerial.available()) {
      gps.encode(gpsSerial.read());
    }

    if (gps.location.isValid() && gps.location.age() < 5000) {
      location = "https://maps.google.com/?q=";
      location += String(gps.location.lat(), 6);
      location += ",";
      location += String(gps.location.lng(), 6);
      return location;
    }
  }

  return location;
}

// -------- GSM SMS function --------
void sendSMS(String message) {
  gsmSerial.listen();

  gsmSerial.println("AT");
  delay(1000);

  gsmSerial.println("AT+CMGF=1");
  delay(1000);

  gsmSerial.print("AT+CMGS=\"");
  gsmSerial.print(emergencyNumber);
  gsmSerial.println("\"");
  delay(1500);

  gsmSerial.print(message);
  delay(500);

  gsmSerial.write(26); // Ctrl+Z to send SMS
  delay(5000);

  Serial.println("SMS command sent.");
}

// -------- Emergency alert --------
void triggerAlert() {
  if (millis() - lastAlertTime < ALERT_COOLDOWN &&
      lastAlertTime != 0) {
    return;
  }

  lastAlertTime = millis();

  Serial.println("EMERGENCY ALERT TRIGGERED!");

  digitalWrite(BUZZER_PIN, HIGH);

  String location = getGPSLocation();

  String message = "Vehicle accident alert! Please check immediately. Location: ";
  message += location;

  sendSMS(message);

  digitalWrite(BUZZER_PIN, LOW);
}

// -------- Setup --------
void setup() {
  Serial.begin(9600);

  gpsSerial.begin(9600);
  gsmSerial.begin(9600);

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);

  calibrateAccelerometer();

  Serial.println("Vehicle Accident Alert System Ready.");
}

// -------- Main loop --------
void loop() {
  gpsSerial.listen();

  // Read accelerometer
  int x = analogRead(ACC_X);
  int y = analogRead(ACC_Y);
  int z = analogRead(ACC_Z);

  int dx = abs(x - baseX);
  int dy = abs(y - baseY);
  int dz = abs(z - baseZ);

  // Simple impact detection
  if (dx > IMPACT_THRESHOLD ||
      dy > IMPACT_THRESHOLD ||
      dz > IMPACT_THRESHOLD) {

    Serial.println("Possible accident detected!");
    triggerAlert();
    delay(1000);
  }

  // Manual emergency button
  if (digitalRead(BUTTON_PIN) == LOW) {
    Serial.println("Manual emergency button pressed!");
    triggerAlert();
    delay(500);
  }

  // Continuously process GPS data
  while (gpsSerial.available()) {
    gps.encode(gpsSerial.read());
  }

  delay(20);
}
