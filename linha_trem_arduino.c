#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

const int PIN_TRIG = 6;
const int PIN_ECHO = 7;
const int PIN_LED = 9;
const int PIN_BUZZER = 10;
const int PIN_SERVO = 13;

LiquidCrystal_I2C lcd(0x20, 16, 2);
Servo myservo;

unsigned long tempoAnteriorAlerta = 0;
unsigned long tempoAnteriorLeitura = 0;
bool estadoAlerta = false;
int distanceCm = 999;

void setup() {
  lcd.init();
  lcd.backlight();
  Serial.begin(9600);
  
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_LED, OUTPUT);
  
  myservo.attach(PIN_SERVO);
  myservo.write(0);
}

void loop() {
  unsigned long tempoAtual = millis();

  // Lê o sensor a cada 80ms sem travar o resto do código
  if (tempoAtual - tempoAnteriorLeitura >= 80) {
    tempoAnteriorLeitura = tempoAtual;
    
    digitalWrite(PIN_TRIG, LOW);
    delayMicroseconds(2);
    digitalWrite(PIN_TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(PIN_TRIG, LOW);
    
    long duration = pulseIn(PIN_ECHO, HIGH, 25000);
    distanceCm = (duration == 0) ? 999 : (duration * 0.034 / 2);

    lcd.setCursor(0, 0);
    lcd.print("Dist: ");
    lcd.print(distanceCm);
    lcd.print(" cm    ");
  }

  // Lógica de estados
  if (distanceCm > 0 && distanceCm < 30) {
    myservo.write(72);
    noTone(PIN_BUZZER);
    digitalWrite(PIN_LED, HIGH);
    lcd.setCursor(0, 1);
    lcd.print("TREM PASSANDO!  ");
  }
  else if (distanceCm >= 30 && distanceCm < 200) {
    myservo.write(72);
    lcd.setCursor(0, 1);
    lcd.print("ATENCAO: TREM!  ");

    // Pisca LED e Buzzer a cada 180ms sem usar delay()
    if (tempoAtual - tempoAnteriorAlerta >= 180) {
      tempoAnteriorAlerta = tempoAtual;
      estadoAlerta = !estadoAlerta;
      
      digitalWrite(PIN_LED, estadoAlerta);
      if (estadoAlerta) {
        tone(PIN_BUZZER, 1500);
      } else {
        noTone(PIN_BUZZER);
      }
    }
  }
  else {
    myservo.write(0);
    noTone(PIN_BUZZER);
    digitalWrite(PIN_LED, LOW);
    lcd.setCursor(0, 1);
    lcd.print("VIA LIVRE       ");
  }
}
