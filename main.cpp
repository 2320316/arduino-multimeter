#include <Arduino.h>

// ============================================
// MULTIMETER ARDUINO PROJECT - 2-WIRE SHORT DETECTION
// ============================================
// Features: Simplified 2-wire short circuit detection
// Display: Serial Monitor with configurable menu
// Alert: LED + Buzzer with user options

// ============================================
// MEASUREMENT PINS (Analog Inputs):
// ============================================
#define SENSOR_PIN_1     A0    // Test point 1 (Wire 1)
#define SENSOR_PIN_2     A1    // Test point 2 (Wire 2)
#define VOLTAGE_PIN_1    A2    // Additional voltage measurement (optional)
#define VOLTAGE_PIN_2    A3    // Additional voltage measurement (optional)
#define CURRENT_PIN      A4    // Current sensor (optional)

// ============================================
// ALERT PINS (Digital Outputs):
// ============================================
#define WARNING_LED      13    // LED Alert pin (HIGH = Alert)
#define BUZZER_PIN       12    // Buzzer/Audio Alarm pin (HIGH = Sound)

// ============================================
// CALIBRATION CONSTANTS
// ============================================
#define ADC_RESOLUTION   1023.0  // 10-bit ADC
#define REFERENCE_VOLTAGE 5.0    // Arduino reference voltage

// ============================================
// CONFIGURATION VARIABLES (User Configurable)
// ============================================
float resistance_threshold = 1.0;      // Alert if R < this value (Ohms)
bool use_led_alert = true;             // Enable LED alert
bool use_buzzer_alert = true;          // Enable Buzzer alert
bool auto_shutdown = false;            // Auto-reset after short detected
int shutdown_delay = 5000;             // Time to reset (milliseconds)
int known_resistor = 10000;            // Known resistor value (10k)

// ============================================
// MEASUREMENT VARIABLES
// ============================================
float resistance = 0.0;
float voltage1 = 0.0;
float voltage2 = 0.0;
bool isShortCircuit = false;
bool wasShortBefore = false;
unsigned long shortDetectTime = 0;

// ============================================
// FUNCTION DECLARATIONS
// ============================================
void showMainMenu();
void showConfigMenu();
void readSerialInput();
void measureResistance();
void detectShortCircuit();
void displayStatus();
void activateAlarm();
void deactivateAlarm();

void setup() {
  // Initialize serial communication
  Serial.begin(9600);
  
  // Configure measurement pins as inputs
  pinMode(SENSOR_PIN_1, INPUT);
  pinMode(SENSOR_PIN_2, INPUT);
  pinMode(VOLTAGE_PIN_1, INPUT);
  pinMode(VOLTAGE_PIN_2, INPUT);
  pinMode(CURRENT_PIN, INPUT);
  
  // Configure alert pins as outputs
  pinMode(WARNING_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  
  // Ensure alarm is off initially
  digitalWrite(WARNING_LED, LOW);
  digitalWrite(BUZZER_PIN, LOW);
  
  // Print startup message
  delay(1000);
  Serial.println("\n========================================");
  Serial.println("  2-WIRE SHORT CIRCUIT DETECTOR");
  Serial.println("  with Configurable Features");
  Serial.println("========================================\n");
  
  // Show main menu
  delay(500);
  showMainMenu();
}

void loop() {
  // Check for menu input
  readSerialInput();
  
  // Take resistance measurement
  measureResistance();
  
  // Detect short circuit
  detectShortCircuit();
  
  // Display current status
  displayStatus();
  
  // Handle auto-shutdown if enabled
  if (auto_shutdown && isShortCircuit) {
    if (millis() - shortDetectTime > shutdown_delay) {
      deactivateAlarm();
      isShortCircuit = false;
      wasShortBefore = false;
      Serial.println("\nAuto-reset completed. Monitoring resumed...\n");
    }
  }
  
  // Delay before next measurement
  delay(500);
}



/**
 * Measure resistance between two sensor points
 * Uses voltage divider: R_x = R_known * (V_ref - V_out) / V_out
 * Pins: SENSOR_PIN_1 (A0) and SENSOR_PIN_2 (A1)
 */
void measureResistance() {
  // Read analog values from both sensor pins
  int raw1 = analogRead(SENSOR_PIN_1);
  int raw2 = analogRead(SENSOR_PIN_2);
  
  // Convert to voltage
  float v_out1 = (raw1 / ADC_RESOLUTION) * REFERENCE_VOLTAGE;
  float v_out2 = (raw2 / ADC_RESOLUTION) * REFERENCE_VOLTAGE;
  
  // Calculate resistance using voltage divider formula
  // R_x = R_known * (V_ref - V_out) / V_out
  if (v_out1 > 0.05) {
    resistance = known_resistor * ((REFERENCE_VOLTAGE - v_out1) / v_out1);
  } else if (v_out2 > 0.05) {
    resistance = known_resistor * ((REFERENCE_VOLTAGE - v_out2) / v_out2);
  } else {
    resistance = 0.0;  // Open circuit or invalid reading
  }
  
  // Clamp negative values
  if (resistance < 0) {
    resistance = 0.0;
  }
}

/**
 * Display current short circuit status
 */
void displayStatus() {
  Serial.print("Resistance: ");
  Serial.print(resistance, 2);
  Serial.print(" Ω  |  ");
  
  if (isShortCircuit) {
    Serial.print("⚠️  SHORT DETECTED!");
    if (use_led_alert) Serial.print(" [LED ON]");
    if (use_buzzer_alert) Serial.print(" [BUZZER ON]");
  } else {
    Serial.print("✓ NORMAL");
  }
  
  Serial.println();
}

/**
 * Show main menu in Serial Monitor
 */
void showMainMenu() {
  Serial.println("========================================");
  Serial.println("           MAIN MENU");
  Serial.println("========================================");
  Serial.println("Press 'm' - Monitoring Mode (START)");
  Serial.println("Press 'c' - Configure Settings");
  Serial.println("Press 's' - Show Status");
  Serial.println("========================================\n");
}

/**
 * Show configuration menu
 */
void showConfigMenu() {
  Serial.println("\n========================================");
  Serial.println("         CONFIGURATION MENU");
  Serial.println("========================================");
  Serial.println("1. Set Resistance Threshold (default: 1.0 Ω)");
  Serial.println("2. Toggle LED Alert (current: " + String(use_led_alert ? "ON" : "OFF") + ")");
  Serial.println("3. Toggle Buzzer Alert (current: " + String(use_buzzer_alert ? "ON" : "OFF") + ")");
  Serial.println("4. Toggle Auto-Shutdown (current: " + String(auto_shutdown ? "ON" : "OFF") + ")");
  Serial.println("5. Return to Main Menu");
  Serial.println("========================================");
  Serial.println("Enter choice (1-5): ");
}

/**
 * Read serial input for menu control
 */
void readSerialInput() {
  if (Serial.available() > 0) {
    char input = Serial.read();
    
    switch (input) {
      case 'm':
      case 'M':
        Serial.println("\n>>> Monitoring Mode - Detecting shorts...\n");
        break;
        
      case 'c':
      case 'C':
        showConfigMenu();
        break;
        
      case 's':
      case 'S':
        Serial.println("\n--- Current Settings ---");
        Serial.println("Threshold: " + String(resistance_threshold) + " Ω");
        Serial.println("LED Alert: " + String(use_led_alert ? "ON" : "OFF"));
        Serial.println("Buzzer Alert: " + String(use_buzzer_alert ? "ON" : "OFF"));
        Serial.println("Auto-Shutdown: " + String(auto_shutdown ? "ON" : "OFF"));
        Serial.println("---------------------\n");
        break;
        
      case '1':
        Serial.println("Enter new resistance threshold in Ohms (0.1-10): ");
        handleThresholdInput();
        break;
        
      case '2':
        use_led_alert = !use_led_alert;
        Serial.println("LED Alert: " + String(use_led_alert ? "ON" : "OFF"));
        showConfigMenu();
        break;
        
      case '3':
        use_buzzer_alert = !use_buzzer_alert;
        Serial.println("Buzzer Alert: " + String(use_buzzer_alert ? "ON" : "OFF"));
        showConfigMenu();
        break;
        
      case '4':
        auto_shutdown = !auto_shutdown;
        Serial.println("Auto-Shutdown: " + String(auto_shutdown ? "ON" : "OFF"));
        if (auto_shutdown) {
          Serial.println("Shutdown delay: " + String(shutdown_delay) + " ms");
        }
        showConfigMenu();
        break;
        
      case '5':
        showMainMenu();
        break;
    }
  }
}

/**
 * Handle resistance threshold input from user
 */
void handleThresholdInput() {
  while (!Serial.available()) {
    delay(100);
  }
  
  String input = Serial.readStringUntil('\n');
  float newThreshold = input.toFloat();
  
  if (newThreshold > 0.1 && newThreshold <= 10.0) {
    resistance_threshold = newThreshold;
    Serial.println("✓ Threshold set to: " + String(resistance_threshold) + " Ω");
  } else {
    Serial.println("✗ Invalid value! Please enter between 0.1 and 10.");
  }
  
  showConfigMenu();
}

/**
 * Detect short circuit when wires touch (low resistance)
 * Checks if resistance < threshold value
 */
void detectShortCircuit() {
  // Check if resistance is below threshold
  if (resistance < resistance_threshold && resistance > 0) {
    
    if (!isShortCircuit) {
      isShortCircuit = true;
      shortDetectTime = millis();
      activateAlarm();
      
      Serial.println("\n╔═══════════════════════════════════════╗");
      Serial.println("║  ⚠️  SHORT CIRCUIT DETECTED!  ⚠️     ║");
      Serial.println("╚═══════════════════════════════════════╝");
      if (use_led_alert) Serial.println("→ LED activated on Pin 13");
      if (use_buzzer_alert) Serial.println("→ Buzzer activated on Pin 12");
      Serial.println();
    }
    wasShortBefore = true;
    
  } else {
    // Short circuit cleared
    if (wasShortBefore && !auto_shutdown) {
      isShortCircuit = false;
      deactivateAlarm();
      Serial.println("\n✓ Short circuit cleared");
      Serial.println();
      wasShortBefore = false;
    }
  }
}

/**
 * Activate alarm based on user configuration
 * Controls LED (Pin 13) and/or Buzzer (Pin 12)
 */
void activateAlarm() {
  if (use_led_alert) {
    digitalWrite(WARNING_LED, HIGH);    // Turn ON warning LED (Pin 13)
  }
  if (use_buzzer_alert) {
    digitalWrite(BUZZER_PIN, HIGH);     // Turn ON buzzer (Pin 12)
  }
}

/**
 * Deactivate alarm (turn off LED and Buzzer)
 */
void deactivateAlarm() {
  digitalWrite(WARNING_LED, LOW);       // Turn OFF warning LED
  digitalWrite(BUZZER_PIN, LOW);        // Turn OFF buzzer
}

// ============================================
// 2-WIRE SHORT CIRCUIT DETECTION SYSTEM
// WIRING & PIN REFERENCE
// ============================================
//
// CIRCUIT CONNECTIONS:
// ────────────────────
//
//  Test Point 1 ──[Wire 1]──→ Arduino A0 (SENSOR_PIN_1)
//  Test Point 2 ──[Wire 2]──→ Arduino A1 (SENSOR_PIN_2)
//
//  IF WIRES TOUCH → LOW RESISTANCE DETECTED → LED LIGHTS UP
//
// MEASUREMENT CIRCUIT (Voltage Divider):
// ──────────────────────────────────────
//
//         +5V
//          │
//        [R_known = 10kΩ]
//          │
//    ──→ A0/A1 (ADC Input)
//          │
//    [Unknown Resistance]  ← This is what we measure
//          │
//         GND
//
// ALERT PINS (Digital Output):
// ────────────────────────────
//
// Pin 13 (WARNING_LED):
//   Anode (+) → Arduino Pin 13
//   Cathode (-) → 220Ω resistor → GND
//   Function: Lights up when SHORT detected
//
// Pin 12 (BUZZER):
//   Positive (+) → Arduino Pin 12
//   Negative (-) → GND
//   Function: Sounds alarm when SHORT detected
//
// SENSOR PINS (Analog Input):
// ───────────────────────────
//
// A0 (SENSOR_PIN_1):
//   Voltage divider junction (between R_known and R_unknown)
//   Input: 0-5V
//
// A1 (SENSOR_PIN_2):
//   Alternative or second sensor point
//   Input: 0-5V
//
// CONFIGURABLE FEATURES (via Serial Menu):
// ─────────────────────────────────────────
//
// 1. Resistance Threshold:
//    Default: 1.0 Ω
//    Range: 0.1 - 10.0 Ω
//    Action: Alert triggers when R < threshold
//
// 2. LED Alert:
//    Default: ON
//    Toggle: Can be disabled if not needed
//
// 3. Buzzer Alert:
//    Default: ON
//    Toggle: Can be disabled for silent operation
//
// 4. Auto-Shutdown:
//    Default: OFF
//    When ON: Automatically resets after 5 seconds
//
// DETECTION LOGIC:
// ────────────────
//
// When TWO WIRES TOUCH:
//   1. Resistance between them drops to near 0Ω
//   2. System measures R < threshold (default 1.0Ω)
//   3. Comparison: if (resistance < resistance_threshold)
//   4. Alert activates: LED on Pin 13 + Buzzer on Pin 12
//   5. Serial output: "SHORT CIRCUIT DETECTED!"
//
// When WIRES SEPARATE:
//   1. Resistance rises above threshold
//   2. Comparison: if (resistance >= resistance_threshold)
//   3. Alert deactivates: LED and Buzzer turn off
//   4. Serial output: "Short circuit cleared"
//
// MENU COMMANDS (Serial Monitor):
// ────────────────────────────────
//
// 'm' - Start Monitoring Mode (begin detecting shorts)
// 'c' - Open Configuration Menu
// 's' - Show current settings
// '1' - Set resistance threshold
// '2' - Toggle LED alert
// '3' - Toggle Buzzer alert
// '4' - Toggle Auto-Shutdown
// '5' - Return to main menu
//
// ============================================