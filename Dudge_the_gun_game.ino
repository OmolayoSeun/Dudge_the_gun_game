#include <IRremote.h>
#include <LiquidCrystal.h>

#define rs 12
#define en 11
#define d4 5
#define d5 4
#define d6 3
#define d7 2


LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

bool showGame() {
  lcd.clear();

  lcd.print("DODGE THE BULLET");
  lcd.setCursor(2, 1);
  lcd.print("Press Enter");

  if (IrReceiver.decode()) {
    delay(200);
    IrReceiver.resume();

    switch (IrReceiver.decodedIRData.command) {
        //enter
      case 85:
        return true;
    }
  }
  delay(200);
  return false;
}

void game() {
  int level = 1;
  long z = 0;

  int score = 0;
  byte pos = 0;
  long time;
  byte d = 0;
  long prev;
  char a[2][16] = { "                ", "                " };

  while (true) {

    if ((millis() - prev) > time) {
      time = millis() % 4000;
      if (time < 750) time + 750;
      prev = millis();

      pos = prev % 2;
      if (a[(pos + 1) % 2][14] != '<') {
        a[pos][15] = '<';
      }
    }

    lcd.clear();
    lcd.print(a[0]);
    lcd.setCursor(0, 1);
    lcd.print(a[1]);

    if (IrReceiver.decode()) {
      delay(200);
      IrReceiver.resume();

      switch (IrReceiver.decodedIRData.command) {
          //up
        case 70:
          d = 0;
          break;
          // down
        case 22:
          d = 1;
          break;
          //left
        case 71:

          break;
          //right
        case 21:

          break;
          //enter
        case 85:

          break;
      }
    }

    for (byte i = 1; i < 16; i++) {
      a[0][i - 1] = a[0][i];
      a[1][i - 1] = a[1][i];
    }

    // condition to check if the position has the bullet
    if (a[d][0] == '<') {
      lcd.clear();
      lcd.setCursor(2, 0);
      lcd.print("GAME OVER!");

      lcd.setCursor(0, 1);
      lcd.print("Score: ");

      lcd.setCursor(7, 1);
      lcd.print(score);

      return;
    } else {
      a[d][0] = 'D';
    }
    a[pos][15] = ' ';
    //*
    if ((millis() / 1000) - z >= 1) {
      level++;
      z = (millis() / 1000);
    }
    if (a[0][0] == '<' || a[1][0] == '<') {
      score = 2 + level;
    }
    delay(200);
  }
}


void setup() {
  lcd.begin(16, 2);

  IrReceiver.begin(6);
}
void loop() {

  if (!showGame()) showGame();
  else {
    for (byte a = 0; a < 3; a++) {
      lcd.clear();
      lcd.print("Starting game");

      for (byte i = 0; i <= 3; i++) {
        lcd.setCursor(13 + i, 0);
        delay(300);
        lcd.print(".");
      }
    }

    game();
    delay(3000);
  }
}