your-project-folder/
├── src/
│   └── main.cpp
├── lib/
├── include/
├── platformio.ini
└── .pio/


# Personalized Health Monitoring System for Elderly Care

## Overview
This project is a **Personalized Health Monitoring System** designed to track vital health parameters for elderly individuals, particularly those living alone. It uses a combination of sensors (heart rate, oxygen levels, body temperature, and accelerometer for fall detection) to continuously monitor the user's health and send notifications via **SMS** and **ThingSpeak Cloud**. 

### Features:
- **Health Parameter Monitoring**: Measures heart rate, SpO2 (oxygen levels), and body temperature.
- **Fall Detection**: Monitors accelerometer data to detect sudden movements indicative of a fall.
- **Anomaly Detection**: Sends SMS alerts if any health parameters fall outside safe thresholds (e.g., abnormal heart rate, low oxygen levels, abnormal body temperature).
- **Cloud Integration**: Logs the data in **ThingSpeak** for real-time monitoring and analysis.
- **SMS Alerts**: Notifies caregivers or family members in case of abnormal readings or detected falls.

### Components:
- **ESP32**: The microcontroller used to handle the sensor data and send SMS alerts.
- **MAX30100 Pulse Oximeter**: Measures heart rate and SpO2.
- **DHT22 Temperature Sensor**: Measures the body temperature.
- **MPU6050 Accelerometer**: Detects falls based on sudden movement.
- **GSM Module (SIM800L)**: Sends SMS alerts to caregivers or family members.
- **ThingSpeak**: Cloud platform to store and visualize health data in real time.

### Requirements:
- **Hardware**:
  - ESP32 Dev Board
  - MAX30100 Pulse Oximeter Sensor
  - DHT22 Temperature Sensor
  - MPU6050 Accelerometer
  - SIM800L GSM Module
  - Jumper Wires, Breadboard

- **Software**:
  - Arduino IDE or PlatformIO (VSCode)
  - Libraries: `MAX30100_PulseOximeter`, `DHT`, `MPU6050`, `SoftwareSerial`, `WiFi`, `ThingSpeak`

### Installation Steps:
1. **Set up the hardware**: 
   - Connect the MAX30100 Pulse Oximeter, DHT22, and MPU6050 to the ESP32.
   - Connect the GSM module to the ESP32.
   
2. **Install Libraries**:
   - Install the following libraries in Arduino IDE or PlatformIO:
     - `MAX30100_PulseOximeter`
     - `DHT`
     - `MPU6050`
     - `SoftwareSerial`
     - `WiFi`
     - `ThingSpeak`

3. **Set up ThingSpeak**:
   - Create a ThingSpeak account at [ThingSpeak](https://thingspeak.com).
   - Create a new channel and note down the **Channel ID** and **Write API Key**.

4. **Wi-Fi Credentials**:
   - Update the `ssid` and `password` variables in the code with your Wi-Fi credentials.

5. **GSM Module Setup**:
   - Replace the phone number in the `sendSMS()` function with your caregiver's phone number.

6. **Upload the Code**:
   - Upload the provided code to the ESP32 using the Arduino IDE or PlatformIO.
   
7. **Monitoring**:
   - Once uploaded, the system will start sending health data to ThingSpeak.
   - Any detected anomalies (e.g., falls, abnormal readings) will trigger SMS alerts.

### Features Walkthrough:
1. **Health Monitoring**: The system monitors heart rate, SpO2, and body temperature in real time.
2. **Fall Detection**: The accelerometer data is analyzed to detect sudden movements (possible falls).
3. **Cloud Logging**: Health data is uploaded to ThingSpeak for real-time analysis and visualization.
4. **Alerts**: SMS alerts are triggered if an anomaly (fall or abnormal readings) is detected.

### Power Management:
- **Low Power Mode**: The system is designed for continuous operation with low power consumption by putting the ESP32 into deep sleep mode after every reading (wakes up every 30 seconds).

### Troubleshooting:
- **Sensor Initialization Failures**: If any sensor fails to initialize, the system will stop, and an SMS alert will be sent to notify the user or caregiver.
- **Wi-Fi Connectivity Issues**: Ensure the Wi-Fi credentials are correct and the ESP32 is within range of the network.

### License:
This project is open source and available for modification under the MIT License.

---

### Contact:
For any issues, suggestions, or improvements, feel free to reach out to me at [your_email@example.com].
