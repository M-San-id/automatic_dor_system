#include <Servo.h>
#include <Wire.h> 
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2); 
Servo s1;

const int trigPin = 2;
const int echoPin = 3;
long duration;
int distanceCm;

void setup() {
  Serial.begin(9600);
  
  lcd.init();
  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  s1.attach(4); 
  s1.write(0); 
  
  lcd.setCursor(0, 0);
  lcd.print("  Selamat Datang  ");
  lcd.setCursor(0, 1);
  lcd.print(" DI SMK Yadika 13 ");
  delay(2000);
  lcd.clear();
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  duration = pulseIn(echoPin, HIGH);
  distanceCm = duration * 0.034 / 2;
  
  if(distanceCm > 0 && distanceCm < 17) { 
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(" SMK YADIKA 13! ");
    lcd.setCursor(0, 1);
    lcd.print(" Silahkan Masuk ");
    
    s1.write(90);  
    delay(1000);   
    lcd.clear();   
  } 
  else {

    s1.write(0);   
    
    lcd.setCursor(0, 0);
    lcd.print(" Selamat Datang ");
    lcd.setCursor(0, 1);
    lcd.print("di SMK Yadika 13");
  }

  delay(100); 
}