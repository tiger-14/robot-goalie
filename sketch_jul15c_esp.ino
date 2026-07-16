/*
 * ESP32-2432S028 (CYD) - Goalie Scoreboard Display
 * EXACT WIRING:
 * IO27 -> Connected to RP2040 D6 (Trigger)
 * IO22 -> Connected to Downward IR Sensor OUT (Goal Line)
 */

#include <TFT_eSPI.h> 

TFT_eSPI tft = TFT_eSPI();

// --- YOUR LOCKED-IN PINS ---
const int TRIGGER_IN   = 27; // Signal from RP2040
const int GOAL_SENSOR  = 22; // Downward IR Sensor OUT 

void showReadyScreen() {
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextDatum(MC_DATUM); // Center text
  tft.drawString("READY FOR SHOT", 160, 120, 4); 
}

void setup() {
  Serial.begin(115200);

  // Configure Pins
  pinMode(TRIGGER_IN, INPUT);
  
  // Internal pull-up ensures it stays HIGH until the sensor pulls it LOW
  pinMode(GOAL_SENSOR, INPUT_PULLUP); 

  // Init Screen
  tft.init();
  tft.setRotation(1); // Landscape mode
  showReadyScreen();
}

void loop() {
  // Wait for the RP2040 to report a shot
  if (digitalRead(TRIGGER_IN) == HIGH) {
    Serial.println("Shot detected! Monitoring goal line...");
    
    // Switch to Defending Mode
    tft.fillScreen(TFT_BLUE);
    tft.setTextColor(TFT_WHITE, TFT_BLUE);
    tft.drawString("DEFENDING!", 160, 120, 4);

    bool goalScored = false;
    unsigned long startTime = millis();

    // Monitor the goal line for 1.5 seconds (1500 milliseconds)
    while (millis() - startTime < 1500) {
      if (digitalRead(GOAL_SENSOR) == LOW) { // Ball detected under sensor!
        goalScored = true;
        break; // Exit loop immediately
      }
      delay(5); // Fast polling to never miss the ball
    }

    // Display the result
    if (goalScored) {
      Serial.println("GOAL!");
      tft.fillScreen(TFT_RED);
      tft.setTextColor(TFT_WHITE, TFT_RED);
      tft.drawString("GOALLL!", 160, 120, 4);
    } else {
      Serial.println("BLOCKED!");
      tft.fillScreen(TFT_GREEN);
      tft.setTextColor(TFT_WHITE, TFT_GREEN);
      tft.drawString("BLOCKEDD!", 160, 120, 4);
    }

    delay(2000); // Hold the result on screen for 2 seconds
    showReadyScreen(); // Reset back to waiting mode
  }
  
  delay(10); // Stability pause
}