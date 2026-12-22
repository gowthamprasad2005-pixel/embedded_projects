int count = 0;

void lcdNibble(byte n) {
  PORTC = (PORTC & 0xF0) | (n & 0x0F);
  PORTB |= (1 << PB1);
  delayMicroseconds(2);
  PORTB &= ~(1 << PB1);
  delayMicroseconds(100);
}

void lcdCmd(byte c) {
  PORTB &= ~(1 << PB0);
  lcdNibble(c >> 4);
  lcdNibble(c & 0x0F);
  delay(2);
}

void lcdChar(char ch) {
  PORTB |= (1 << PB0);
  lcdNibble(ch >> 4);
  lcdNibble(ch & 0x0F);
}

void lcdText(const char *s) {
  while (*s) {
    lcdChar(*s++);
  }
}

void lcdInit() {
  DDRB |= (1 << PB0) | (1 << PB1);
  DDRC |= 0x0F;

  delay(50);

  PORTB &= ~(1 << PB0);

  lcdNibble(0x03);
  delay(5);

  lcdNibble(0x03);
  delay(1);

  lcdNibble(0x03);
  lcdNibble(0x02);

  lcdCmd(0x28);
  lcdCmd(0x0C);
  lcdCmd(0x06);
  lcdCmd(0x01);
}

void show(const char *msg) {
  lcdCmd(0x01);

  lcdCmd(0x80);
  lcdText(msg);

  lcdCmd(0xC0);
  lcdText("Count: ");

  lcdChar('0' + count / 10);
  lcdChar('0' + count % 10);
}

void beep(int ms) {
  for (int i = 0; i < ms; i++) {
    PORTD |= (1 << PD5);
    delayMicroseconds(500);

    PORTD &= ~(1 << PD5);
    delayMicroseconds(500);
  }
}

bool g1() {
  return PIND & (1 << PD2);
}

bool g2() {
  return PIND & (1 << PD3);
}

void updateLeds() {
  if (g1()) {
    PORTD |= (1 << PD4);
  } else {
    PORTD &= ~(1 << PD4);
  }

  if (g2()) {
    PORTD |= (1 << PD6);
  } else {
    PORTD &= ~(1 << PD6);
  }
}

bool waitForG1() {
  unsigned long t = millis();

  while (millis() - t < 500) {
    updateLeds();

    if (g1()) {
      return true;
    }
  }

  return false;
}

bool waitForG2() {
  unsigned long t = millis();

  while (millis() - t < 5000) {
    updateLeds();

    if (g2()) {
      return true;
    }
  }

  return false;
}

void waitUntilClear() {
  while (g1() || g2()) {
    updateLeds();
  }

  updateLeds();
}

void setup() {
  DDRD &= ~((1 << PD2) | (1 << PD3));

  DDRD |= (1 << PD4) | (1 << PD5) | (1 << PD6);

  lcdInit();

  show("Ready");
}

void loop() {
  updateLeds();

  if (g1()) {
    if (waitForG2()) {
      count++;

      show("Entry");

      beep(200);

      waitUntilClear();
    }
  }
  else if (g2()) {
    if (waitForG1()) {
      if (count > 0) {
        count--;
      }

      show("Exit");

      beep(100);
      delay(100);
      beep(100);

      waitUntilClear();
    }
  }
}