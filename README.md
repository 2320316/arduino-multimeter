# 🔌 2-Wire Short Circuit Detector with Configurable Features

An Arduino-based short circuit detection system that monitors two test points for electrical shorts and alerts the user with visual and audio indicators.

---

## 📋 Project Overview

This project simplifies short circuit detection to **just two wires**. When the wires touch (creating a short), the system:

- 🔴 Lights an LED on Pin 13
- 🔊 Sounds an alarm/buzzer on Pin 12
- 📊 Reports status via Serial Monitor

**All features are configurable through an interactive Serial menu!**

---

## ✨ Features

✅ **Simple 2-Wire Detection** - Just measure resistance between two points  
✅ **Configurable Threshold** - Set custom sensitivity (0.1Ω - 10Ω)  
✅ **Flexible Alerts** - Enable/disable LED and Buzzer independently  
✅ **Auto-Shutdown Option** - Automatically reset after detecting a short (optional)  
✅ **Interactive Serial Menu** - Configure settings on the fly  
✅ **Real-time Monitoring** - Live resistance readings

---

## 🔧 Hardware Requirements

### Components:

- **Arduino Uno / Nano / Mega** (or compatible board)
- **10kΩ Resistor** (known resistor for voltage divider)
- **LED** (5mm, red or any color)
- **220Ω Resistor** (for LED current limiting)
- **Active Buzzer** (5V DC)
- **Jumper Wires**
- **Breadboard** (optional)

### Optional:

- USB cable for programming
- Serial Monitor (Arduino IDE or PlatformIO)

---

## 🔌 Wiring Diagram

```
MEASUREMENT CIRCUIT (Voltage Divider):
────────────────────────────────────

         +5V
          │
        [10kΩ Resistor]
          │
    ──→ Arduino A0 (SENSOR_PIN_1)
          │
    [Unknown Resistance] ← Thing to test
          │
         GND


ALERT CIRCUIT:
──────────────

LED (Pin 13):
   +5V ──[LED]──[220Ω Resistor]──┐
                                  ├── Arduino Pin 13
   [220Ω Resistor]────────────────┘
          │
         GND


BUZZER (Pin 12):
   +5V ──[BUZZER]──┐
                   ├── Arduino Pin 12
   GND ────────────┘


SENSOR POINTS:
──────────────

Test Point 1 ──[Wire 1]──→ Arduino A0
Test Point 2 ──[Wire 2]──→ Arduino A1


PIN SUMMARY:
────────────

| Pin | Function         | Type          |
|-----|------------------|---------------|
| A0  | Sensor Point 1   | Analog Input  |
| A1  | Sensor Point 2   | Analog Input  |
| 13  | LED Alert        | Digital Out   |
| 12  | Buzzer Alert     | Digital Out   |
| GND | Ground (common)  | Common        |
```

---

## 📱 Serial Menu Commands

### Main Menu

```
Press 'm' - Start Monitoring Mode (begin detection)
Press 'c' - Open Configuration Menu
Press 's' - Show current settings
```

### Configuration Menu (after pressing 'c')

```
1. Set Resistance Threshold
2. Toggle LED Alert (ON/OFF)
3. Toggle Buzzer Alert (ON/OFF)
4. Toggle Auto-Shutdown (ON/OFF)
5. Return to Main Menu
```

---

## ⚙️ Configuration Options

### 1. **Resistance Threshold** (Default: 1.0Ω)

- **Range:** 0.1Ω to 10Ω
- **What it does:** Alert triggers when resistance falls BELOW this value
- **Lower value** = More sensitive to shorts
- **Higher value** = Less sensitive, requires lower resistance

**Example:**

- Threshold = 0.5Ω → Detects shorts with very low resistance
- Threshold = 5.0Ω → Only alerts for very conductive paths

### 2. **LED Alert** (Default: ON)

- **ON:** Pin 13 LED lights up when short detected
- **OFF:** LED disabled (silent operation)

### 3. **Buzzer Alert** (Default: ON)

- **ON:** Pin 12 buzzer sounds when short detected
- **OFF:** Buzzer disabled (silent operation)

### 4. **Auto-Shutdown** (Default: OFF)

- **OFF:** Manual detection (alert stays on until wires separate)
- **ON:** Automatically resets after 5 seconds of detecting a short

---

## 🚀 Getting Started

### Step 1: Connect Hardware

1. Connect the 10kΩ resistor between +5V and Arduino A0 (voltage divider)
2. Connect your test points to A0 and GND (or A1)
3. Connect LED to Pin 13 (with 220Ω current-limiting resistor)
4. Connect Buzzer to Pin 12

### Step 2: Upload Code

```bash
# Using PlatformIO
platformio run --target upload

# Or use Arduino IDE
# Open main.cpp in Arduino IDE
# Select Board: Arduino Uno
# Select Port: (your COM port)
# Click Upload
```

### Step 3: Open Serial Monitor

```
Baud Rate: 9600
```

### Step 4: Start Monitoring

```
Type 'm' in Serial Monitor
Press Enter
→ System ready to detect shorts!
```

---

## 📊 How It Works

### Detection Process:

1. **Measurement**
   - Arduino reads analog voltage from A0 and A1
   - Calculates resistance using voltage divider formula:

   ```
   R = R_known × (V_ref - V_out) / V_out
   ```

2. **Comparison**
   - If R < threshold → SHORT DETECTED
   - If R ≥ threshold → NORMAL

3. **Alert**
   - If short detected:
     - LED on Pin 13 → HIGH (turns on) 🔴
     - Buzzer on Pin 12 → HIGH (sounds) 🔊
   - Alert continues until short clears

4. **Recovery**
   - When wires separate → resistance rises
   - System deactivates alarm
   - Returns to NORMAL state

---

## 💡 Usage Examples

### Example 1: Detecting a Wire Short

```
Monitor Mode Running...

Resistance: 1.50 Ω  |  ✓ NORMAL
Resistance: 1.00 Ω  |  ✓ NORMAL
Resistance: 0.10 Ω  |  ⚠️ SHORT DETECTED! [LED ON] [BUZZER ON]
Resistance: 0.05 Ω  |  ⚠️ SHORT DETECTED! [LED ON] [BUZZER ON]
Resistance: 1.20 Ω  |  ✓ Short circuit cleared
```

### Example 2: Configuring Sensitivity

```
Input: c
→ Configuration Menu opens

Input: 1
→ Enter new resistance threshold in Ohms (0.1-10): 0.5
✓ Threshold set to: 0.5 Ω

Result: System now detects lower resistances
```

### Example 3: Disabling Buzzer

```
Input: c
→ Configuration Menu opens

Input: 3
→ Buzzer Alert: OFF

Result: LED still activates, but buzzer stays silent
```

---

## 🔧 Calibration & Troubleshooting

### LED not lighting up?

- Check Pin 13 connection
- Verify LED polarity (longer leg to Pin 13)
- Check 220Ω resistor is connected

### Buzzer not sounding?

- Check Pin 12 connection
- Verify buzzer polarity
- Test with `digitalWrite(12, HIGH)` command

### False shorts detected?

- **Increase threshold:** Set to higher value (e.g., 2.0Ω instead of 1.0Ω)
- **Check connections:** Ensure wires aren't partially touching
- **Test calibration:** Use known resistor to verify measurements

### Not detecting shorts?

- **Decrease threshold:** Set to lower value (e.g., 0.5Ω instead of 1.0Ω)
- **Check voltage divider:** Verify 10kΩ resistor is properly connected
- **Test pins:** Monitor raw ADC values in Serial Monitor

---

## 📋 Default Configuration

```
┌─────────────────────────────────────────┐
│     DEFAULT SETTINGS                    │
├─────────────────────────────────────────┤
│ Threshold:       1.0 Ω                  │
│ LED Alert:       ON                     │
│ Buzzer Alert:    ON                     │
│ Auto-Shutdown:   OFF                    │
│ Known Resistor:  10,000 Ω               │
│ Baud Rate:       9600                   │
└─────────────────────────────────────────┘
```

---

## 📝 Pin Configuration Reference

```cpp
#define SENSOR_PIN_1     A0    // Test point 1 (Wire 1)
#define SENSOR_PIN_2     A1    // Test point 2 (Wire 2)
#define WARNING_LED      13    // LED Alert pin
#define BUZZER_PIN       12    // Buzzer/Alarm pin
```

---

## 🎯 Project Files

```
multimeter/
├── src/
│   └── main.cpp          ← Arduino sketch
├── platformio.ini        ← PlatformIO config
├── README.md            ← This file
└── .gitignore
```

---

## 📚 Technical Specifications

| Parameter             | Value                  |
| --------------------- | ---------------------- |
| **Operating Voltage** | 5V DC                  |
| **ADC Resolution**    | 10-bit (0-1023)        |
| **Reference Voltage** | 5.0V                   |
| **Known Resistor**    | 10kΩ                   |
| **Measurement Range** | 0.1Ω - 1000kΩ          |
| **Serial Baud Rate**  | 9600                   |
| **Update Frequency**  | 2 Hz (500ms)           |
| **LED Indicator**     | Pin 13 (HIGH = Active) |
| **Buzzer Indicator**  | Pin 12 (HIGH = Active) |

---

## 🚨 Safety Notes

⚠️ **Always disconnect test wires before**:

- Uploading new code
- Changing hardware connections
- Testing high-voltage circuits

⚠️ **Do NOT connect**:

- More than 5V to analog pins
- Test voltages above the voltage divider limits
- AC current without proper conversion circuit

---

## 📖 How to Use Step-by-Step

1. **Connect hardware** according to wiring diagram
2. **Upload code** using PlatformIO or Arduino IDE
3. **Open Serial Monitor** (9600 baud)
4. **Press 'm'** to start monitoring
5. **Touch your test wires together** to simulate a short
6. **Watch LED light up** and **hear buzzer sound** 🔴🔊
7. **Separate wires** to clear the alert
8. **Press 'c'** anytime to configure settings

---

## 💻 Supported Arduino Boards

✅ Arduino Uno  
✅ Arduino Nano  
✅ Arduino Mega  
✅ Arduino Pro Mini  
✅ Arduino Due  
✅ Any Arduino-compatible board with:

- Analog inputs (A0, A1)
- Digital outputs (Pin 12, Pin 13)
- Serial communication

---

## 📄 License

This project is open source and free to use, modify, and distribute.

---

## 👤 Author

Created for Arduino electronics education and prototyping.

---

## 📞 Support

For issues or questions:

1. Check the **Troubleshooting** section above
2. Verify hardware connections match the wiring diagram
3. Test each component individually
4. Check Serial Monitor output for error messages

---

**Happy Prototyping! 🚀**
