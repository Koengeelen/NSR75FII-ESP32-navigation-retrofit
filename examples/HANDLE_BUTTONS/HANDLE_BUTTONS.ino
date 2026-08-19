#define BTN1_PIN  41  // Previous
#define BTN2_PIN  40  // Action (placeholder)
#define BTN3_PIN  39  // Next

void setup() {
  Serial.begin(115200);
  Serial.println("🔍 Button test starting...");

  pinMode(BTN1_PIN, INPUT_PULLUP);
  pinMode(BTN2_PIN, INPUT_PULLUP);
  pinMode(BTN3_PIN, INPUT_PULLUP);
}

void loop() {
  static bool lastBTN1 = HIGH;
  static bool lastBTN2 = HIGH;
  static bool lastBTN3 = HIGH;

  bool btn1 = digitalRead(BTN1_PIN);
  bool btn2 = digitalRead(BTN2_PIN);
  bool btn3 = digitalRead(BTN3_PIN);

  if (lastBTN1 == HIGH && btn1 == LOW) {
    Serial.println("🟡 BTN1 pressed");
  }
  if (lastBTN2 == HIGH && btn2 == LOW) {
    Serial.println("🔵 BTN2 pressed");
  }
  if (lastBTN3 == HIGH && btn3 == LOW) {
    Serial.println("🟢 BTN3 pressed");
  }

  lastBTN1 = btn1;
  lastBTN2 = btn2;
  lastBTN3 = btn3;

  delay(50);  // Basic debounce
}
