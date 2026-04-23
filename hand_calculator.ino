#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

long num1 = 0;
long num2 = 0;
char op = 0;

int state = 0; 

void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2);
  lcd.print("Enter expr:");
}

void loop() {
  if (Serial.available() > 0) {
    char c = Serial.read();


    // ENTER → calculate
    if (c == '\n') {
      if (state == 2) {
        calculate();
      } else {
        showError("Incomplete");
      }
      resetAll();
      return;
    }

    // STATE 0: first number
    if (state == 0) {
      if (isdigit(c)) {
        num1 = c - '0';
        state = 1;
      } else {
        showError("Not a number!");
      }
    }
    
    else if (state == 1) {
      if (c == '+' || c == '-' || c == '*' || c == '/') {
        op = c;
        state = 2;  // move to second number
      } else {
        showError("Invalid Operation");
      }
    }

    // STATE 2: second number
    else if (state == 2) {
      if (isdigit(c)) {
        num2 = c - '0';
      } else {
        showError("Not a number!");
      }
    }
  }
}

void calculate() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(num1);
  lcd.print(op);
  lcd.print(num2);

  lcd.setCursor(0, 1);

  long result;
  bool valid = true;

  switch (op) {
    case '+': result = num1 + num2; break;
    case '-': result = num1 - num2; break;
    case '*': result = num1 * num2; break;
    case '/':
      if (num2 == 0) valid = false;
      else result = num1 / num2;
      break;
    default:
      valid = false;
  }

  if (valid) {
    lcd.print("= ");
    lcd.print(result);
    Serial.println(result);
  } else {
    lcd.print("Error");
  }
}


void showError(const char* msg) {
  lcd.clear();
  lcd.print(msg);
  delay(1500);
}

void resetAll() {
  num1 = 0;
  num2 = 0;
  op = 0;
  state = 0;

  delay(1500);
  lcd.clear();
  lcd.print("Enter expr:");
}