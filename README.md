# Bitcoin and Gold Tracker

An ESP32-based project that tracks Bitcoin and gold prices in real time using online APIs. It displays current prices, price changes, historical trends, and basic statistics on a 0.96-inch OLED display.

The project combines embedded programming, API integration, and PCB design. A custom PCB was designed using KiCad to bring the different hardware components together into a single setup.

## Features

- Fetches live Bitcoin prices and 24-hour percentage changes using the CoinGecko API.
- Retrieves gold prices using the Gold API.
- Displays market information on a 128×64 OLED display.
- Maintains price history and displays graphical trends.
- Includes separate screens for price information and statistics.
- Uses an RGB LED to provide visual indications based on configured price thresholds.
- Includes a buzzer for audible alerts.
- Uses physical pushbuttons to switch between tracking modes and display screens.
- Features a custom-designed PCB for integrating the hardware components.

## Hardware Components

| Component | Quantity |
|---|---:|
| ESP32 DevKit V1 (38-pin) | 1 |
| 0.96-inch OLED Display (128×64, I2C) | 1 |
| RGB LED (Common Cathode) | 1 |
| Piezo Buzzer | 1 |
| Pushbuttons | 3 |
| Current-limiting resistors | As required |
| Custom PCB | 1 |
| Power supply | 1 |

## Pin Configuration

| Component | ESP32 GPIO |
|---|---:|
| RGB LED - Red | GPIO 12 |
| RGB LED - Green | GPIO 13 |
| RGB LED - Blue | GPIO 14 |
| Buzzer | GPIO 16 |
| OLED SDA | GPIO 18 |
| OLED SCL | GPIO 17 |
| Pushbutton 1 | GPIO 19 |
| Pushbutton 2 | GPIO 15 |

## APIs Used

**Bitcoin – CoinGecko API**

Retrieves:
- Current Bitcoin price in USD.
- 24-hour percentage price change.

API endpoint:

`https://api.coingecko.com/api/v3/simple/price?ids=bitcoin&vs_currencies=usd&include_24hr_change=true`

**Gold – Gold API**

Retrieves the current gold price in USD.

API endpoint:

`https://api.gold-api.com/price/XAU`

The ESP32 sends HTTP requests to these APIs and processes the returned JSON data using ArduinoJson.

## Software Requirements

- Arduino IDE
- ESP32 board package
- USB data cable
- Wi-Fi connection

### Libraries

Install the following libraries through the Arduino IDE Library Manager:

- Adafruit GFX
- Adafruit SSD1306
- ArduinoJson

WiFi, Wire, HTTPClient, and WiFiClientSecure are available through the ESP32 Arduino core.

## Setting Up the Project

### 1. Clone the Repository

```bash
git clone YOUR_REPOSITORY_URL
```

Alternatively, download and extract the repository.

### 2. Open the Firmware

Open the main `.ino` file from the Firmware folder using Arduino IDE.

### 3. Configure Wi-Fi

Enter your Wi-Fi credentials in the source code:

```cpp
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
```

Do not upload your actual Wi-Fi credentials to a public repository.

### 4. Install the Libraries

Install all the required libraries mentioned above.

### 5. Configure the Board

In Arduino IDE:

- Select ESP32 Dev Module.
- Select the appropriate COM port.
- Connect the ESP32 using a USB data cable.

### 6. Upload the Code

Compile and upload the sketch to the ESP32. Once uploaded, open Serial Monitor at 115200 baud to check the connection and API responses.

## Using the Custom PCB

The project includes a PCB designed in KiCad to connect the ESP32, OLED display, RGB LED, buzzer, pushbuttons, and other supporting components.

To use the PCB:

1. Mount the ESP32 development board using the appropriate headers.
2. Connect the OLED display to its designated connector.
3. Install the RGB LED and its current-limiting resistors.
4. Connect the buzzer and pushbuttons.
5. Connect a compatible power supply.
6. Verify the connections before powering on the circuit.

The PCB design files are included in the repository for reference and further modifications.

**Note:** For rechargeable 3.7V battery operation, use a properly designed power-management circuit with suitable voltage regulation and charging protection.

## Repository Structure

```text
Bitcoin-Gold-Tracker/
│
├── Firmware/
│   └── Bitcoin_Gold_Tracker.ino
│
├── PCB/
│   ├── Schematic/
│   ├── PCB_Layout/
│   └── 3D_Models/
│
├── Images/
│   ├── PCB_Design.png
│   └── PCB_3D_View.png
│
├── README.md
└── LICENSE
```

The folder structure can be adjusted according to the actual repository contents.

## Future Improvements

- Battery-level monitoring.
- Support for additional cryptocurrencies and precious metals.
- More detailed market statistics.
- Improved price-history visualisation.
- Better power management and battery optimisation.
- Further PCB improvements.

## Technologies Used

- ESP32
- Embedded C++
- Arduino IDE
- KiCad
- I2C Communication
- HTTP and REST APIs
- ArduinoJson

## License

See the LICENSE file for information about using and modifying this project.
