# ESP32-Based QR/Barcode Lab Inventory Management System

A smart lab inventory management prototype developed using ESP32 to simplify equipment tracking and inventory management through QR/barcode identification, Wi-Fi connectivity, and a web-based dashboard.

## Project Overview

Traditional laboratory inventory management involves manually recording equipment check-ins and check-outs. This project introduces a simple digital inventory management solution using ESP32.

The system identifies equipment using QR/barcode values, updates inventory counts through physical buttons, displays information on an LCD, and provides a web dashboard accessible through a connected device.

## Key Features

- QR/barcode-based equipment identification.
- ESP32-based inventory management.
- Wi-Fi connectivity using a mobile hotspot.
- Web-based inventory dashboard hosted on ESP32.
- Real-time inventory updates through ADD and REMOVE buttons.
- 16x2 I2C LCD for displaying scanned item information and status.
- Automatic dashboard refresh.

## Hardware Requirements

| Component | Quantity |
|---|---:|
| ESP32 Development Board | 1 |
| 16x2 I2C LCD | 1 |
| Push Buttons | 2 |
| LED | 1 |
| Breadboard | 1 |
| Jumper Wires | As required |
| USB Cable | 1 |

A phone or another scanning client is also required to send barcode/QR values to the ESP32.

## Software Requirements

- Arduino IDE
- ESP32 Board Package
- C++ / Arduino Framework
- WiFi.h
- WebServer.h
- Wire.h
- LiquidCrystal_I2C.h

## Pin Configuration

| Component | ESP32 GPIO |
|---|---|
| ADD Button | GPIO 14 |
| REMOVE Button | GPIO 27 |
| LED | GPIO 2 |
| LCD SDA | GPIO 21 |
| LCD SCL | GPIO 22 |

Both buttons use INPUT_PULLUP configuration and should be connected between their respective GPIO pins and GND.

## Working Principle

1. ESP32 connects to a Wi-Fi network or mobile hotspot.
2. The ESP32 starts a local web server.
3. A scanning client sends a QR/barcode value through an HTTP POST request.
4. ESP32 identifies the corresponding equipment using a predefined barcode-to-item mapping.
5. The scanned equipment name is displayed on the LCD.
6. The ADD button increases the equipment count.
7. The REMOVE button decreases the equipment count.
8. The web dashboard displays the inventory list and current stock counts.

## System Architecture

```text
QR/Barcode Scanning Client
          |
          | HTTP POST Request
          v
       ESP32
          |
    Barcode Identification
          |
     +----+-----+
     |          |
   I2C LCD   Item Selection
                |
          +-----+-----+
          |           |
       ADD Button  REMOVE Button
          |           |
          +-----+-----+
                |
         Inventory Update
                |
        ESP32 Web Server
                |
       Web-Based Dashboard
```

## Web Dashboard

The ESP32 hosts a web dashboard that displays:

- Last scanned equipment.
- Current operation status.
- Equipment names.
- Available inventory counts.

Connect a phone or computer to the same Wi-Fi network and enter the ESP32 IP address in a browser to access the dashboard.

## Barcode Integration

The firmware provides an HTTP endpoint:

- Method: POST
- Endpoint: `/scan`
- Parameter: `code`

Example request:

```bash
curl -X POST http://192.168.1.100/scan \
-H "Content-Type: application/x-www-form-urlencoded" \
-d "code=8901234567890"
```

The example firmware includes sample mappings for Solder Wire, Multimeter, and Resistor Kit.

Note: The current firmware receives barcode values through an HTTP request. A phone-based scanning application or another scanning client must send the request to the ESP32.

## Technical Concepts Used

- Embedded C++ Programming
- ESP32 Microcontroller
- Wi-Fi Communication
- HTTP Client-Server Communication
- GPIO Interfacing
- I2C Communication
- Barcode-Based Identification
- Web Server Development
- Inventory Management Logic

## Limitations

- Inventory counts are stored in RAM and reset when the ESP32 restarts.
- Barcode mappings are predefined in the source code.
- The current web server does not include authentication.
- A separate scanning client is required to send barcode values.

## Future Improvements

- Persistent inventory storage.
- Database integration.
- Dedicated mobile scanning interface.
- User authentication and access control.
- Inventory reports and analytics.
- Multi-user inventory management.

## Achievement

**Second Prize - Tech Expo 2025**

This project secured Second Prize at Tech Expo 2025, organized by the Department of Electronics and Communication Engineering, Annamacharya University, Rajampet.


### LinkedIn: https://www.linkedin.com/in/murali-krishna-goli-724531348/
