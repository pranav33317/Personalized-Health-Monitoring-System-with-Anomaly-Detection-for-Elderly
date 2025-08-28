#include <Wire.h>
#include <MAX30100_PulseOximeter.h>
#include <DHT.h>
#include <MPU6050.h>
#include <SoftwareSerial.h>
#include <WiFi.h>
#include <ThingSpeak.h>

// Define pins for sensors
#define DHTPIN 15      // Pin for DHT22 sensor
#define DHTTYPE DHT22  // Define DHT type

// Wi-Fi credentials
const char* ssid = "your_SSID";    // Replace with your Wi-Fi SSID
const char* password = "your_Password";  // Replace with your Wi-Fi password

// ThingSpeak credentials
unsigned long myChannelNumber = your_channel_number;  // Replace with your ThingSpeak channel number
const char* myWriteAPIKey = "your_write_API_key";  // Replace with your Write API Key

// Initialize the sensors
DHT dht(DHTPIN, DHTTYPE);         // DHT22 temperature sensor
MAX30100_PulseOximeter pox;       // MAX30100 pulse oximeter
MPU6050 accel;                    // Accelerometer for fall detection
SoftwareSerial gsmSerial(16, 17); // GSM module (RX, TX)

WiFiClient client; // Wi-Fi client for ThingSpeak

// Thresholds for anomaly detection
const float minHeartRate = 50.0;    // Minimum heart rate (BPM)
const float maxHeartRate = 120.0;   // Maximum heart rate (BPM)
const float minSpO2 = 90.0;         // Minimum SpO2 (percent)
const float minTemperature = 36.0;  // Minimum body temperature (Celsius)
const float maxTemperature = 38.0;  // Maximum body temperature (Celsius)

// Variables to store sensor readings
float heartRate = 0.0;
float spo2 = 0.0;
float temperature = 0.0;
Vector accelData;  // Acceleration data from the accelerometer

void setup() {
  Serial.begin(115200);      // Start Serial Monitor
  gsmSerial.begin(9600);     // Initialize GSM serial communication

  // Initialize Wi-Fi connection
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");

  // Initialize ThingSpeak client
  ThingSpeak.begin(client);

  // Initialize Pulse Oximeter (MAX30100)
  if (!pox.begin()) {
    Serial.println("MAX30100 not found. Exiting...");
    sendSMS("Error: MAX30100 not detected!");
    while (1); // Halt the program if sensor is not connected
  }

  // Initialize DHT22 sensor for temperature
  dht.begin();

  // Initialize the MPU6050 accelerometer
  if (!accel.initialize()) {
    Serial.println("Error: Accelerometer not initialized!");
    sendSMS("Error: Accelerometer not initialized!");
    while (1); // Halt the program if accelerometer fails
  }

  sendSMS("System Initialized: Health Monitoring Active");

  // Set up deep sleep for power management
  esp_sleep_enable_timer_wakeup(30000000); // ESP32 will wake up every 30 seconds
}

void loop() {
  // Update pulse oximeter readings
  pox.update();
  heartRate = pox.getHeartRate();
  spo2 = pox.getSpO2();

  // Error handling for Pulse Oximeter
  if (heartRate == 0 || spo2 == 0) {
    Serial.println("Error: Failed to read Pulse Oximeter data!");
    sendSMS("Error: Failed to read Pulse Oximeter data!");
  }

  // Read temperature from DHT22 sensor
  temperature = dht.readTemperature();  // Celsius
  if (isnan(temperature)) {
    Serial.println("Error: DHT22 sensor failed to read temperature!");
    sendSMS("Error: DHT22 sensor failed to read temperature!");
  }

  // Read accelerometer for fall detection (raw values)
  accelData = accel.getAcceleration();
  if (isnan(accelData.x) || isnan(accelData.y) || isnan(accelData.z)) {
    Serial.println("Error: MPU6050 accelerometer failed to read data!");
    sendSMS("Error: MPU6050 accelerometer failed to read data!");
  }

  // Fall detection: simple threshold check for sudden movement
  if (accelData.x > 2 || accelData.y > 2 || accelData.z > 2) {
    sendSMS("Fall detected, please check!");
  }

  // Anomaly detection: Check if any health parameter exceeds or goes below safe thresholds
  if (heartRate < minHeartRate || heartRate > maxHeartRate) {
    sendSMS("Warning: Abnormal heart rate detected!");
  }

  if (spo2 < minSpO2) {
    sendSMS("Warning: Low oxygen levels detected!");
  }

  if (temperature < minTemperature || temperature > maxTemperature) {
    sendSMS("Warning: Abnormal body temperature detected!");
  }

  // Send data to ThingSpeak for cloud logging
  ThingSpeak.setField(1, heartRate);
  ThingSpeak.setField(2, spo2);
  ThingSpeak.setField(3, temperature);

  int statusCode = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);
  if (statusCode == 200) {
    Serial.println("Data successfully sent to ThingSpeak");
  } else {
    Serial.print("Error sending data to ThingSpeak. Status code: ");
    Serial.println(statusCode);
  }

  // Print the readings to Serial Monitor for debugging
  Serial.print("Heart Rate: ");
  Serial.print(heartRate);
  Serial.print(" BPM | SpO2: ");
  Serial.print(spo2);
  Serial.print("% | Temperature: ");
  Serial.print(temperature);
  Serial.println(" °C");

  // Put the ESP32 into deep sleep mode
  Serial.println("Entering deep sleep...");
  esp_deep_sleep_start();  // ESP32 will enter deep sleep and wake up after the specified time
}

// Function to send SMS alert
void sendSMS(String message) {
  gsmSerial.println("AT+CMGF=1");  // Set SMS format to text mode
  delay(100);
  gsmSerial.println("AT+CMGS=\"+1234567890\"");  // Replace with the caregiver's phone number
  delay(100);
  gsmSerial.println(message);  // Message content
  gsmSerial.write(26);        // Send Ctrl+Z to send the message
  delay(100);
}
