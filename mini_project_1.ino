#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x20, 16, 2);

int LEFT_BTN  = 4;
int RIGHT_BTN = 3;
int BUZZER    = 5;
int LED       = 10;
int LDR_PIN   = A0;
int THRESHOLD = 500;

byte myChar[8] = {
  B00100, B01110, B11111, B01110,
  B00100, B01010, B11111, B00000
};

int col = 0;
int dir = 1;
bool inAutoMode = false;

unsigned long lastDebounceTimeLeft  = 0;
unsigned long lastDebounceTimeRight = 0;
const unsigned long debounceDelay   = 50;
int lastLeftState  = HIGH;
int lastRightState = HIGH;

void moveCharacter(int newCol) {
  lcd.setCursor(col, 0);
  lcd.print(" ");
  col = newCol;
  lcd.setCursor(col, 0);
  lcd.write(byte(0));
}

void showMode(String name) {
  lcd.setCursor(0, 1);
  lcd.print("Mode:" + name + "     ");
}

void beepAndBlink() {
  for (int i = 0; i < 3; i++) {
    digitalWrite(BUZZER, HIGH);
    digitalWrite(LED, HIGH);
    delay(300);
    digitalWrite(BUZZER, LOW);
    digitalWrite(LED, LOW);
    delay(300);
  }
}

void buttonControl() {
  int readingLeft  = digitalRead(LEFT_BTN);
  int readingRight = digitalRead(RIGHT_BTN);

  if (readingLeft != lastLeftState) {
    lastDebounceTimeLeft = millis();
  }
  if ((millis() - lastDebounceTimeLeft) > debounceDelay) {
    static int leftBtnStable = HIGH;
    if (readingLeft != leftBtnStable) {
      leftBtnStable = readingLeft;
      if (leftBtnStable == LOW && col > 0) {
        moveCharacter(col - 1);
      }
    }
  }
  lastLeftState = readingLeft;

  if (readingRight != lastRightState) {
    lastDebounceTimeRight = millis();
  }
  if ((millis() - lastDebounceTimeRight) > debounceDelay) {
    static int rightBtnStable = HIGH;
    if (readingRight != rightBtnStable) {
      rightBtnStable = readingRight;
      if (rightBtnStable == LOW && col < 15) {
        moveCharacter(col + 1);
      }
    }
  }
  lastRightState = readingRight;
}

void autoBounce() {
  if (col >= 15) {
    dir = -1;
  } else if (col <= 0) {
    dir = 1;
  }
  moveCharacter(col + dir);
  delay(300);
}

void setup() {
  pinMode(LEFT_BTN, INPUT_PULLUP);
  pinMode(RIGHT_BTN, INPUT_PULLUP);
  pinMode(BUZZER, OUTPUT);
  pinMode(LED, OUTPUT);

  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  lcd.createChar(0, myChar);
  lcd.clear();

  moveCharacter(0);
  showMode("MANUAL");
}

void loop() {
  int light = analogRead(LDR_PIN);
  Serial.println(light);
  if (light >= THRESHOLD) {
    if (!inAutoMode) {
      showMode("AUTO");
      beepAndBlink();
      inAutoMode = true;
    }
    autoBounce();
  } else {
    if (inAutoMode) {
      showMode("MANUAL");
      inAutoMode = false;
    }
    buttonControl();
  }
}