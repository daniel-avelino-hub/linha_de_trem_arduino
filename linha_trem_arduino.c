#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

LiquidCrystal_I2C lcd(0x20, 16, 2);

int echoPin = 7;  
int trigPin = 6; 
int buzzer = 10;  
int led = 9;      
Servo myservo;

long duration;
int distanceCm;

void setup() {
  lcd.init();
  lcd.backlight();
  
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(led, OUTPUT);
  
  myservo.attach(13); 
  myservo.write(0);
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  duration = pulseIn(echoPin, HIGH);
  distanceCm = (duration * 0.034 / 2);

  Serial.print("Distancia cm: ");
  Serial.println(distanceCm);
  
  lcd.setCursor(0, 0);
  lcd.print("Dist: ");
  lcd.print(distanceCm);
  lcd.print(" cm   ");

   if (distanceCm > 0 && distanceCm < 30) {
    myservo.write(72);
    noTone(buzzer);
    digitalWrite(led, HIGH);
    
    lcd.setCursor(0, 1);
    lcd.print("TREM PASSANDO!  ");
    delay(100);
  }
   else if (distanceCm >= 30 && distanceCm < 200) {
    myservo.write(72);
    
    lcd.setCursor(0, 1);
    lcd.print("ATENCAO: TREM!  ");
    
    tone(buzzer, 1500);
    digitalWrite(led, HIGH);
    delay(150);
    
    noTone(buzzer);
    digitalWrite(led, LOW);
    delay(200);
  }
   else {
    myservo.write(0);
    noTone(buzzer);
    digitalWrite(led, LOW);
    
    lcd.setCursor(0, 1);
    lcd.print("VIA LIVRE       ");
    delay(100);
  }
}
