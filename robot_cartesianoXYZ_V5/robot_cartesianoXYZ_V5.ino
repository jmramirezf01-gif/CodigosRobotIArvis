#include "AccelStepper.h"
#include "Configuracion.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

AccelStepper stepperX1(motorInterfaceType, stepX1, dirX1); 
AccelStepper stepperX2(motorInterfaceType, stepX2, dirX2);
AccelStepper stepperY(motorInterfaceType, stepY, dirY);
AccelStepper stepperZ(motorInterfaceType, stepZ, dirZ); // Nuevo motor

int ledR = 2;
int ledA = 3;
int ledAm = 4;
int ledV = 5; 

void setup() {
  Serial.begin(9600);

  // Inicializando LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("IArvis");
  lcd.setCursor(0,1);
  lcd.print("INICIALIZANDO");

  pinMode(ledR, OUTPUT);
  pinMode(ledA, OUTPUT);
  pinMode(ledAm, OUTPUT);
  pinMode(ledV, OUTPUT);

  configurarHardware();

  
  /*// Prueba rápida de salud del motor Z
  Serial.println("Prueba motor Z...");
  stepperZ.runToNewPosition(800); 
  stepperZ.runToNewPosition(0);*/
  
  ejecutarHoming();
  lcd.clear();
  lcd.print("Sistema Listo");     
  //Serial.println("Robot listo.");
}

void loop() {
  // Ejecuta la secuencia
  //teclearPIN(1, 2, 3, 0);

  ejecutarPagoNFC();
  
  // Espera 10 segundos antes de repetir para que no se sobrecalienten los drivers
  Serial.println("Esperando 10 segundos...");
  delay(10000);
  //teclearPIN(2, 7, 0, 5);
}