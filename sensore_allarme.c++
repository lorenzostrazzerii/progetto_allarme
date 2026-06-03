#include <LiquidCrystal.h>

// Pulsante inserimento/disinserimento allarme
const int allarme = 6;

// Sensori dell'impianto
const int sensori[] = {7, 8, 9};

// Numero di sensori (primo sizeof = dimensione totale array secondo sizeof= dimensione di un elemento)
const int NUM_SENSORI = sizeof(sensori) / sizeof(sensori[0]);

// LED che simula la sirena
const int led = 13;

// Stato dell'allarme (variabile boolean inserita)
bool allarmeInserito = false;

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

    for (int i = 0; i < NUM_SENSORI; i++)
    {
        pinMode(sensori[i], INPUT);
    }

    pinMode(led, OUTPUT);
}

void loop()
{
    // Controllo pulsante allarme
    if (digitalRead(allarme) == HIGH)
    {
        allarmeInserito = !allarmeInserito;

        lcd.clear();
        lcd.setCursor(4, 0);
        lcd.print("ALLARME:");

        if (allarmeInserito)
        {
            lcd.setCursor(4, 1);
            lcd.print("INSERITO");
        }
        else
        {
            lcd.setCursor(2, 1);
            lcd.print("NON INSERITO");
            digitalWrite(led, LOW);
        }

        delay(300);

        while (digitalRead(allarme) == HIGH)
        {
        }
    }

    // Controllo di tutti i sensori
    bool intrusione = false;

    for (int i = 0; i < NUM_SENSORI; i++)
    {
        if (digitalRead(sensori[i]) == HIGH)
        {
            intrusione = true;
            break;
        }
    }

    // Allarme attivo e sensore scattato
    if (allarmeInserito && intrusione)
    {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("INTRUSIONE!");

        while (allarmeInserito)
        {
            digitalWrite(led, HIGH);
            delay(200);

            digitalWrite(led, LOW);
            delay(200);

            if (digitalRead(allarme) == HIGH)
            {
                allarmeInserito = false;

                lcd.clear();
                lcd.setCursor(4, 0);
                lcd.print("ALLARME:");
                lcd.setCursor(2, 1);
                lcd.print("NON INSERITO");

                digitalWrite(led, LOW);

                delay(300);

                while (digitalRead(allarme) == HIGH)
                {
                }
            }
        }
    }
}
