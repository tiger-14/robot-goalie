// ================================
// GlintX - Phone Cleaning Station
// Arduino Uno + L298P 4-Channel Motor Shield V1.0
// ================================

// --- MOTOR SHIELD PINS ---
#define MOT_A_EN  6
#define MOT_A_DIR 3
#define MOT_B_EN  5
#define MOT_B_DIR 4
#define MOT_C_EN  10
#define MOT_C_DIR 7
#define MOT_D_EN  9
#define MOT_D_DIR 8

// --- OTHER PINS ---
#define BUTTON_PIN     2
#define BUTTON_LED     13
#define LIMIT_BOTTOM_A 11
#define LIMIT_BOTTOM_B 12
#define DISC_PIN       A0
#define UV_PIN         A1

// --- TUNABLE SETTINGS ---
#define CARRIAGE_SPEED_DOWN  180
#define CARRIAGE_SPEED_UP    230
#define ROLLER_SPEED         200
#define PUMP_DURATION        1000
#define PUMP_INTERVAL        8000
#define TOTAL_CYCLE_TIME     60000
#define BUFFING_TIME         15000  // last 15 seconds = no spray, dry buff
#define UP_TIME              9500   // TUNE THIS until carriage reaches top

void setup() {
  Serial.begin(9600);

  pinMode(MOT_A_EN,  OUTPUT);
  pinMode(MOT_A_DIR, OUTPUT);
  pinMode(MOT_B_EN,  OUTPUT);
  pinMode(MOT_B_DIR, OUTPUT);
  pinMode(MOT_C_EN,  OUTPUT);
  pinMode(MOT_C_DIR, OUTPUT);
  pinMode(MOT_D_EN,  OUTPUT);
  pinMode(MOT_D_DIR, OUTPUT);

  pinMode(BUTTON_PIN,     INPUT_PULLUP);
  pinMode(BUTTON_LED,     OUTPUT);
  pinMode(LIMIT_BOTTOM_A, INPUT_PULLUP);
  pinMode(LIMIT_BOTTOM_B, INPUT_PULLUP);
  pinMode(DISC_PIN,       OUTPUT);
  pinMode(UV_PIN,         OUTPUT);

  stopAll();

  for (int i = 0; i < 3; i++) {
    digitalWrite(BUTTON_LED, HIGH);
    delay(200);
    digitalWrite(BUTTON_LED, LOW);
    delay(200);
  }

  Serial.println("GlintX ready. Press button to start.");
}

void loop() {
  if (digitalRead(BUTTON_PIN) == LOW) {
    delay(50);
    if (digitalRead(BUTTON_PIN) == LOW) {
      runCleaningCycle();
    }
  }
}

bool bottomReached() {
  return (digitalRead(LIMIT_BOTTOM_A) == LOW || digitalRead(LIMIT_BOTTOM_B) == LOW);
}

void runCleaningCycle() {
  Serial.println("=== Cycle started ===");
  digitalWrite(BUTTON_LED, HIGH);
  digitalWrite(UV_PIN, HIGH);
  digitalWrite(DISC_PIN, HIGH);
  startRoller();

  unsigned long cycleStart     = millis();
  unsigned long lastSpray      = millis();
  unsigned long directionStart = millis();
  bool goingDown = true;
  bool printedBuffing = false;

  carriageDown();

  while (millis() - cycleStart < TOTAL_CYCLE_TIME) {

    // Spray logic — disabled during buffing phase
    bool inBuffingPhase = (millis() - cycleStart >= TOTAL_CYCLE_TIME - BUFFING_TIME);

    if (!inBuffingPhase) {
      if (millis() - lastSpray >= PUMP_INTERVAL) {
        sprayFluid();
        lastSpray = millis();
      }
    } else if (!printedBuffing) {
      Serial.println(">>> Dry buffing phase. Pump disabled. <<<");
      printedBuffing = true;
    }

    // Direction logic
    if (goingDown) {
      // Wait for limit switch — instant reversal
      if (bottomReached()) {
        Serial.println("Limit hit. Reversing up instantly.");
        carriageUp();
        goingDown = false;
        directionStart = millis();
      }
    } else {
      // Going up — reverse after UP_TIME
      if (millis() - directionStart >= UP_TIME) {
        Serial.println("Top reached. Reversing down.");
        carriageDown();
        goingDown = true;
        directionStart = millis();
      }
    }
  }

  // Cycle done — center carriage
  Serial.println("Centering carriage...");
  stopCarriage();
  carriageDown();

  while (!bottomReached()) {}

  carriageUp();
  delay(UP_TIME / 2);
  stopCarriage();

  Serial.println("=== Done. Carriage centered. ===");
  stopAll();
  delay(500);
  digitalWrite(BUTTON_LED, LOW);
}

void carriageDown() {
  digitalWrite(MOT_A_DIR, HIGH);
  analogWrite(MOT_A_EN, CARRIAGE_SPEED_DOWN);
  digitalWrite(MOT_B_DIR, HIGH);
  analogWrite(MOT_B_EN, CARRIAGE_SPEED_DOWN);
}

void carriageUp() {
  digitalWrite(MOT_A_DIR, LOW);
  analogWrite(MOT_A_EN, CARRIAGE_SPEED_UP);
  digitalWrite(MOT_B_DIR, LOW);
  analogWrite(MOT_B_EN, CARRIAGE_SPEED_UP);
}

void stopCarriage() {
  analogWrite(MOT_A_EN, 0);
  analogWrite(MOT_B_EN, 0);
}

void startRoller() {
  digitalWrite(MOT_C_DIR, HIGH);
  analogWrite(MOT_C_EN, ROLLER_SPEED);
}

void sprayFluid() {
  Serial.println("Spraying...");
  digitalWrite(MOT_D_DIR, LOW);
  analogWrite(MOT_D_EN, 255);
  delay(PUMP_DURATION);
  analogWrite(MOT_D_EN, 0);
}

void stopAll() {
  analogWrite(MOT_A_EN, 0);
  analogWrite(MOT_B_EN, 0);
  analogWrite(MOT_C_EN, 0);
  analogWrite(MOT_D_EN, 0);
  digitalWrite(DISC_PIN, LOW);
  digitalWrite(UV_PIN,   LOW);
}

void errorBlink() {
  for (int i = 0; i < 10; i++) {
    digitalWrite(BUTTON_LED, HIGH);
    delay(100);
    digitalWrite(BUTTON_LED, LOW);
    delay(100);
  }
}