# # Smart Irrigation System Project

**Team Members:**
* **Emir Çelik** (Department of Electrical & Electronics Engineering)
* **Harun Berk Avşar** (Department of Electrical & Electronics Engineering)
* **Selhan Coşkun** (Department of Electrical & Electronics Engineering)

## 1. Project Overview
This project focuses on designing an embedded smart irrigation system to address water waste and inefficient manual irrigation practices. The system utilizes an STM32 microcontroller to monitor real-time environmental data—specifically soil moisture, ambient temperature, and humidity—and automatically controls water pumps based on these readings.

## 2. System Objectives
The primary goals of the project are to:
* **Monitor Environment:** Accurately measure soil moisture via ADC and ambient temperature/humidity via I2C sensors.
* **Automated Control:** Implement a closed-loop system that activates a solenoid valve/pump when soil moisture drops below a pre-set threshold.
* **User Interface:** Display live data and system status on an SSD1306 OLED screen.
* **Manual Override:** Include a push-button mechanism to manually activate the pump using GPIO interrupts.
* **Connectivity:** Transmit data to a PC or cloud via UART/GSM for remote monitoring and debugging.

## 3. Hardware Architecture
The system is built around the **STM32F407 Discovery** microcontroller acting as the master unit.

| Component | Function | Interface |
| :--- | :--- | :--- |
| **STM32 MCU** | Main control logic and protocol management | Master |
| **Soil Moisture Sensor** | Measures volumetric water content | Analog (ADC) |
| **BME280 Sensor** | Measures temperature & humidity | I2C |
| **SSD1306 OLED** | Displays real-time status | I2C |
| **Solenoid Valve** | Controls water flow | Digital GPIO (Relay/MOSFET) |
| **Push Button** | Manual irrigation trigger | Digital Input (Interrupt) |
| **GSM Module** | IoT Data Transmission | UART |

### Detailed Pin Connections & Interfaces

| Component | Signal Name | STM32 Pin (F407) | Interface Type | Direction (ref. MCU) | Description |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Soil Moisture Sensor** | Analog Out | **PA1** | ADC1_IN1 | Input | Reads analog voltage proportional to soil moisture level. |
| **BME280 Sensor** | SCL | **PB8** | I2C1 | Output (Clock) | Serial Clock Line for T/H sensor communication. |
| **BME280 Sensor** | SDA | **PB9** | I2C1 | Bidirectional | Serial Data Line for T/H sensor communication. |
| **OLED Display** | SCL | **PB8** | I2C1 | Output (Clock) | Shared clock line with BME280. |
| **OLED Display** | SDA | **PB9** | I2C1 | Bidirectional | Shared data line for displaying system status. |
| **Relay / Valve** | CTRL_SIG | **PD12** | **Digital GPIO** | **Output** | **Controlled via Register Level Code.** Activates the water valve. |
| **Push Button** | BTN_SIG | **PA0** | **Digital GPIO** | **Input** | **Controlled via Register Level Code.** Triggers manual irrigation interrupt. |
| **GSM Module** | RX (Module) | **PA9** | USART1_TX | Output | Transmits data from MCU to GSM module. |
| **GSM Module** | TX (Module) | **PA10** | USART1_RX | Input | Receives command responses from GSM module. |
| **Power Supply** | VCC | 5V / 3.3V | Power | Input | Main power supply from regulator. |
| **Power Supply** | GND | GND | Power | - | Common ground reference for all components. |

## 4. System Line Diagram
Below is the line diagram showing the external devices and communication interfaces:
```mermaid
graph TD
 
    classDef mcu fill:#ffe0b2,stroke:#e65100,stroke-width:3px,color:black,font-weight:bold;
    classDef input fill:#e1f5fe,stroke:#0277bd,stroke-width:2px,color:black;
    classDef output fill:#fff9c4,stroke:#fbc02d,stroke-width:2px,color:black;
    classDef comm fill:#e0f2f1,stroke:#00695c,stroke-width:2px,color:black;
    classDef power fill:#eeeeee,stroke:#616161,stroke-width:1px,stroke-dasharray: 5 5,color:#616161;

    MCU("STM32F407 Discovery<br/>(Master Controller)"):::mcu


    Power["Power Supply<br/>5V & 3.3V Regulated"]:::power

 
    subgraph Inputs [Input Peripherals]
        direction TB
        Soil("Soil Moisture Sensor<br/>(Capacitive Probe)"):::input
        Btn("Push Button<br/>(User Interface)"):::input
    end


    subgraph Outputs [Output Actuators]
        direction TB
        Relay("Relay Module<br/>(Solenoid Valve)"):::output
        OLED("OLED Display<br/>(SSD1306)"):::output
    end

    subgraph IoT [Connectivity]
        GSM("GSM Module<br/>(Remote Data)"):::comm
    end

    Soil -->|Analog Signal 0-3.3V<br/>Interface: ADC1_IN1 Pin PA1| MCU


    Btn -->|Digital Input Active High<br/>Pin PA0 Register Level| MCU
    MCU -->|Digital Output Active High<br/>Pin PD12 Register Level| Relay

    MCU <-->|I2C1 Bus SCL: PB8 SDA: PB9<br/>Shared Clock & Data Line| OLED
    MCU -.->|I2C1 Internal Sensor| BME("BME280<br/>(Temp/Hum)"):::input

  
    MCU <-->|USART1 9600 Baud<br/>TX: PA9 RX: PA10| GSM

    Power -.-> MCU
    Power -.-> Relay
    Power -.-> GSM

   
    linkStyle 1,2 stroke:#d50000,stroke-width:3px,color:#d
