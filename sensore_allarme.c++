#include <LiquidCrystal.h>

int allarme = 6;
int porta = 7;
int finestra = 8;
int balcone = 9;
int led = 13;
int stato = LOW;

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

void setup()
{
  lcd.begin(16, 2);

  lcd.print("Configurazione");
  lcd.setCursor(0, 1);
  lcd.print("in corso...");
  delay(3000);

  lcd.clear();
  lcd.setCursor(4, 0);
  lcd.print("ALLARME:");
  lcd.setCursor(2, 1);
  lcd.print("NON INSERITO");

  pinMode(allarme, INPUT);
  pinMode(porta, INPUT);
  pinMode(finestra, INPUT);
  pinMode(balcone, INPUT);
  pinMode(led, OUTPUT);
}

void loop()
{
  if (digitalRead(allarme) == HIGH)
  {
    stato = !stato;

    lcd.clear();
    lcd.setCursor(4, 0);
    lcd.print("ALLARME:");

    if (stato == HIGH)
    {
      lcd.setCursor(4, 1);
      lcd.print("INSERITO");
    }

    if (stato == LOW)
    {
      lcd.setCursor(2, 1);
      lcd.print("NON INSERITO");
    }

    while (digitalRead(allarme) == HIGH)
    {
      // attende il rilascio del pulsante
    }
  }

  if ((stato == HIGH && digitalRead(porta) == HIGH) ||
      (stato == HIGH && digitalRead(balcone) == HIGH) ||
      (stato == HIGH && digitalRead(finestra) == HIGH))
  {
    while (digitalRead(allarme) == LOW)
    {
      digitalWrite(led, HIGH);
      delay(200);

      digitalWrite(led, LOW);
      delay(200);
    }
  }
}