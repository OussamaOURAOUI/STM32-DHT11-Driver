# DHT11 Driver for STM32 Nucleo-G071RB

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)
[![STM32](https://img.shields.io/badge/STM32-G071RB-blue.svg)](https://www.st.com/en/microcontrollers-microprocessors/stm32g071rb.html)
[![HAL](https://img.shields.io/badge/HAL-STM32Cube-orange.svg)](https://www.st.com/en/development-tools/stm32cubeide.html)

## 📌 Overview

A professional **DHT11 temperature and humidity sensor driver** for the **STM32 Nucleo-G071RB** board.

- 🔌 **One-wire communication** with microsecond timing precision
- ⏱️ **Hardware timer (TIM6)** for accurate delays (1 µs resolution)
- 📡 **UART output** at 115200 baud for easy debugging
- 🧩 **Clean, modular API** - reusable across multiple projects
- ✅ **Checksum verification** for data integrity

## 🛠️ Hardware Requirements

| Component | Reference |
|-----------|-----------|
| Board | STM32 Nucleo-G071RB |
| Sensor | DHT11 (3-pin module) |
| Pull-up resistor | 4.7kΩ (if your module lacks one) |
| Cables | Dupont (female-female) |

## 🔌 Wiring Diagram

| DHT11 | Nucleo-G071RB | Connector |
|-------|---------------|-----------|
| VCC   | 3.3V          | CN7 pin 1  |
| DATA  | PA1           | CN7 pin 11 |
| GND   | GND           | CN7 pin 8  |


> **Note:** If your DHT11 module doesn't have a built-in pull-up resistor, add a 4.7kΩ resistor between VCC and DATA.

## 💻 Installation

### 1. Clone the repository
```bash
git clone https://github.com/OussamaOURAOUI/STM32-DHT11-Driver


### 2. Open with STM32CubeIDE
File → Open Projects from File System

Select the project folder

Click Finish


### 3. Build and Flash
Project → Build All (or Ctrl+B)

Run → Run (green play button)

------------------------------------------

💡 Usage Example

#include "dht11.h"

int main(void)
{
    int temperature = 0;
    int humidity = 0;
    
    // Initialize peripherals (HAL, Clock, GPIO, UART, TIM6)
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_USART2_UART_Init();
    MX_TIM6_Init();
    
    // Start the timer for microsecond delays
    HAL_TIM_Base_Start(&htim6);
    
    // Initialize the DHT11 sensor
    DHT11_Init();
    
    while (1)
    {
        if (DHT11_Read_Int(&temperature, &humidity) == DHT11_OK)
        {
            printf("Temperature: %d°C  |  Humidity: %d%%\r\n", 
                   temperature, humidity);
        }
        else
        {
            printf("Error: Failed to read DHT11 sensor!\r\n");
        }
        
        HAL_Delay(2000);  // DHT11 requires at least 1 second between reads
    }
}



//---------------------------------------------------------------

Serial Output (115200 baud) : I used TeraTerm in my case :

=======================================
   DHT11 TEMPERATURE & HUMIDITY SENSOR
         STM32 NUCLEO-G071RB
=======================================
Driver version - Ready!

>> T: 23°C  |  H: 55%
>> T: 23°C  |  H: 55%
>> T: 24°C  |  H: 55%

*******************************************
🐛 Troubleshooting
Issue				Solution
DHT11_ERROR			Check wiring, add 4.7kΩ pull-up resistor
No serial output		Verify UART baudrate (115200) and COM port
Values are 255			Check TIM6 prescaler (must be 7)
LED not blinking		Verify your code is flashed and running




*********************************************
👨‍💻 Author
Oussama OURAOUI

GitHub: @OussamaOURAOUI


⭐ Show your support
If this project helped you, please give it a ⭐ on GitHub!
