#include <Wire.h>
#include <MAX30100_PulseOximeter.h>
#include <DHT.h>
#include <MPU6050.h>
#include <SoftwareSerial.h>

// Define pins for sensors
#define DHTPIN 15      // Pin for DHT22 sensor
#define DHTTYPE DHT22  // Define DHT type

// Initialize the sensors
DHT dht(DHTPIN, DHTTYPE);         // DHT22 temperature sensor
MAX30100_PulseOximeter pox;       // MAX30100 pulse oximeter
MPU6050 accel;                    // Accelerometer for fall detection
SoftwareSerial gsmSerial(16, 17); // GSM module (RX, TX)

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

  // Initialize Pulse Oximeter (MAX30100)
  if (!pox.begin()) {
    Serial.println("MAX30100 not found. Exiting...");
    while (1); // Halt the program if sensor is not connected
  }

  // Initialize DHT22 sensor for temperature
  dht.begin();

  // Initialize the MPU6050 accelerometer
  accel.initialize();
  
  // Send system initialized message via GSM
  sendSMS("System Initialized: Health Monitoring Active");
}

void loop() {
  // Update pulse oximeter readings
  pox.update();
  heartRate = pox.getHeartRate();
  spo2 = pox.getSpO2();

  // Read temperature from DHT22 sensor
  temperature = dht.readTemperature();  // Celsius
  
  // Read accelerometer for fall detection (raw values)
  accelData = accel.getAcceleration();
  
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

  // Print the readings to Serial Monitor for debugging
  Serial.print("Heart Rate: ");
  Serial.print(heartRate);
  Serial.print(" BPM | SpO2: ");
  Serial.print(spo2);
  Serial.print("% | Temperature: ");
  Serial.print(temperature);
  Serial.println(" °C");

  delay(5000);  // Wait for 5 seconds before the next update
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
