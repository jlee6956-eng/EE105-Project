#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

long num1 = 0;
long num2 = 0;
char op = 0;
int state = 0;

// Display buffer to show expression being built
String displayExpr = "";

void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("Enter expr:");
}

void loop() {
  if (Serial.available() > 0) {
    char c = Serial.read();

    // ENTER → calculate
    if (c == '\n') {
      if (state == 2 && num2 != -1) {
        calculate();
      } else {
        showError("Incomplete");
      }
      resetAll();
      return;
    }

    // DELETE → remove last entry
    if (c == 'D') {  // 'D' for DEL
      handleDelete();
      return;
    }

    // STATE 0: waiting for first number
    if (state == 0) {
      if (isdigit(c)) {
        num1 = c - '0';
        displayExpr = String(c);
        state = 1;
        updateDisplay();
      } else {
        showError("Need number 1st");
      }
    }

    // STATE 1: waiting for operator
    else if (state == 1) {
      if (c == '+' || c == '-' || c == '*' || c == '/') {
        op = c;
        displayExpr += String(c);
        state = 2;
        updateDisplay();
      } else {
        showError("Need operator");
      }
    }

    // STATE 2: waiting for second number
    else if (state == 2) {
      if (isdigit(c)) {
        num2 = c - '0';
        displayExpr += String(c);
        updateDisplay();
      } else {
        showError("Need number 2nd");
      }
    }
  }
}

void updateDisplay() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Expr: " + displayExpr);
  lcd.setCursor(0, 1);

  // Show what's expected next
  if (state == 1) lcd.print("Next: operator");
  else if (state == 2 && num2 == -1) lcd.print("Next: number");
  else if (state == 2) lcd.print("Next: enter/more");
}

void handleDelete() {
  if (state == 2 && num2 != -1) {
    // Delete second number
    num2 = -1;
    displayExpr.remove(displayExpr.length() - 1);
    updateDisplay();
  } else if (state == 2) {
    // Delete operator
    op = 0;
    state = 1;
    displayExpr.remove(displayExpr.length() - 1);
    updateDisplay();
  } else if (state == 1) {
    // Delete first number
    num1 = 0;
    state = 0;
    displayExpr = "";
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Enter expr:");
  }
}

void calculate() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(displayExpr + "=");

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

  lcd.setCursor(0, 1);
  if (valid) {
    lcd.print(result);
    Serial.println(result);
  } else {
    lcd.print("Error: Div/0");
  }
  delay(3000);  // show result for 3 seconds
}

void showError(const char* msg) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Error:");
  lcd.setCursor(0, 1);
  lcd.print(msg);
  delay(1500);
  updateDisplay();  // go back to showing current expression
}

void resetAll() {
  num1 = 0;
  num2 = 0;
  op = 0;
  state = 0;
  displayExpr = "";
  delay(1500);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Enter expr:");
}