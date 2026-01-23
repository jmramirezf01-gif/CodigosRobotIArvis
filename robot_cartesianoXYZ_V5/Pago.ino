void ejecutarPagoNFC() {
  // 1. Posicionar X e Y sobre el lector 
  //Serial.println("Posicionando tarjeta sobre el lector...");
  lcd.clear();
  lcd.print("PAGANDO...");
  digitalWrite(ledR, LOW);
  digitalWrite(ledA, LOW);
  digitalWrite(ledAm, HIGH);
  digitalWrite(ledV, LOW);

  // Suponiendo que el lector está en la posición que antes era la tecla 5
  irANumero(4);
  delay(200);

  // 2. Acercar tarjeta al lector (Bajar Z)
  //Serial.println("Acercando para escaneo NFC...");

  lcd.setCursor(0, 1);
  lcd.print("ACERCANDO TARJETA");

  digitalWrite(ledR, LOW);
  digitalWrite(ledA, LOW);
  digitalWrite(ledAm, HIGH);
  digitalWrite(ledV, LOW);

  
  // Ajustar según altura del terminal
  stepperZ.moveTo(Z_CONTACTO);
  delay(200);
  esperarMotores();

  // 3. Mantener la tarjeta fija para que el chip sea leído
  //Serial.println("Procesando pago... mantenga la tarjeta.");
  lcd.clear();
  lcd.print("LECTURA NFC...");
  lcd.setCursor(0, 1);
  lcd.print("ESPERE 3 SEG");
  digitalWrite(ledR, LOW);
  digitalWrite(ledA, HIGH);
  digitalWrite(ledAm, LOW);
  digitalWrite(ledV, LOW);
  delay(3000);

  // 4. Retirar tarjeta
  //Serial.println("Pago finalizado. Retirando...");
  lcd.clear();
  lcd.print("PAGO EXITOSO");
  digitalWrite(ledR, LOW);
  digitalWrite(ledA, LOW);
  digitalWrite(ledAm, LOW);
  digitalWrite(ledV, HIGH);
  stepperZ.moveTo(Z_SEGURIDAD);
  esperarMotores();

  // Regresar a referencia
  irANumero(1);
}



