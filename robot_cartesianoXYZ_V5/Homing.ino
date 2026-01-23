void configurarHardware() {
  stepperX1.setMaxSpeed(VEL_MAX);  stepperX1.setAcceleration(ACEL); 
  stepperX2.setMaxSpeed(VEL_MAX);  stepperX2.setAcceleration(ACEL);
  stepperY.setMaxSpeed(VEL_MAX);   stepperY.setAcceleration(ACEL);
  
  // Z más lento para ganar torque en el tornillo y calentar menos el driver
  stepperZ.setMaxSpeed(2200);       
  stepperZ.setAcceleration(1800); 

  pinMode(limitPinX, INPUT);
  pinMode(limitPinY, INPUT);
  pinMode(limitPinZ, INPUT); 
}

void ejecutarHoming() {
  lcd.clear();
  lcd.print("CALIBRANDO ROBOT");
  digitalWrite(ledR, HIGH);
  digitalWrite(ledA, LOW);
  digitalWrite(ledAm, LOW);
  digitalWrite(ledV, LOW);
  //Serial.println("--- Iniciando Homing Secuencial ---");

  // PASO 1: EJE Z (SUBIR)
  //Serial.println("1. Calibrando Z...");
  stepperZ.moveTo(-280000); // Sube buscando el botón // -10000 ----> -9000 * 32 = 288000
  while (digitalRead(limitPinZ) == HIGH) { 
    stepperZ.run();
  }
  stepperZ.setSpeed(0);
  stepperZ.setCurrentPosition(0); 
  
  // RETROCEDE (Baja a altura de vuelo)
  stepperZ.moveTo(Z_SEGURIDAD);
  esperarMotores(); 
  //Serial.println("Z listo.");

  // PASO 2: EJE X
  //Serial.println("2. Calibrando X...");
  stepperX1.moveTo(480000); stepperX2.moveTo(480000); // 15000 * 32 = 480000
  while (digitalRead(limitPinX) == HIGH) {
    stepperX1.run(); stepperX2.run();
  }
  stepperX1.setCurrentPosition(0); stepperX2.setCurrentPosition(0);
  stepperX1.moveTo(DIST_SEGURIDAD); stepperX2.moveTo(DIST_SEGURIDAD);
  esperarMotores();

  // PASO 3: EJE Y
  //Serial.println("3. Calibrando Y...");
  stepperY.moveTo(480000);
  while (digitalRead(limitPinY) == HIGH) {
    stepperY.run();
  }
  stepperY.setCurrentPosition(0);
  stepperY.moveTo(DIST_SEGURIDAD_Y); // Tu ajuste personalizado
  esperarMotores();
  
  lcd.setCursor(0,1);
  lcd.print("X, Y, Z OK");
  digitalWrite(ledR, LOW);
  digitalWrite(ledA, LOW);
  digitalWrite(ledAm, LOW);
  digitalWrite(ledV, HIGH);
  delay(2000);
  //Serial.println("--- Sistema Calibrado ---");


}

void esperarMotores() {
  // AHORA SÍ VIGILA A LOS 4 MOTORES
  while (stepperX1.distanceToGo() != 0 || stepperX2.distanceToGo() != 0 || 
         stepperY.distanceToGo() != 0 || stepperZ.distanceToGo() != 0) {
    stepperX1.run();
    stepperX2.run();
    stepperY.run();
    stepperZ.run();
  }
}