void teclearPIN(int n1, int n2, int n3, int n4) {
  int pin[] = {n1, n2, n3, n4};
  
  for(int i = 0; i < 4; i++) {
    // Si el número es 0, podrías saltarlo o procesarlo según tu lógica
    Serial.print("Paso "); Serial.print(i+1);
    Serial.print(": Yendo a numero "); Serial.println(pin[i]);
    
    // 1. Va a la tecla destino
    irANumero(pin[i]);
    delay(200); 
    
    // 2. Presiona y sube Z
    presionarTecla();
    delay(300);
    
    // 3. REGRESO A REFERENCIA (Tecla 1)
    Serial.println("Regresando a posicion de referencia (Tecla 1)...");
    irANumero(1); 
    delay(500); // Pausa opcional en el centro
  }
}

void presionarTecla() {
  Serial.println("Z: Bajando...");
  stepperZ.moveTo(Z_PRESIONAR); // Baja al teclado
  esperarMotores();
  delay(300); 

  Serial.println("Z: Subiendo...");
  stepperZ.moveTo(Z_SEGURIDAD); // Sube a altura de vuelo
  esperarMotores();
}



void irANumero(int numero) {
  // Con microstepping 1/32 y tornillo 0808:
  // 1 vuelta = 8mm = 6400 pasos.
  // 1mm = 800 pasos.
  // Si la distancia entre teclas es de 15mm: 15 * 800 = 12000 pasos.
  long OFFSET = 2000; 
  
  long targetX = 0;
  long targetY = 0;

  switch (numero) {
    // Fila 1 (Superior)
    case 1: targetX = 0;              targetY = 0;             break; // REFERENCIA DE LA TECLA 1 
    case 2: targetX = 0;              targetY = OFFSET;        break;
    case 3: targetX = 0;              targetY = OFFSET*2;      break;
    
    //Fila 2 (Media)
    case 4: targetX = OFFSET;         targetY = 0;             break;
    case 5: targetX = OFFSET;         targetY = OFFSET;        break;
    case 6: targetX = OFFSET;         targetY = OFFSET*2;      break;
    
    // Fila 3 (Inferior)
    case 7: targetX = OFFSET*1.4;     targetY = 0;             break;
    case 8: targetX = OFFSET*1.4;     targetY = OFFSET;        break;
    case 9: targetX = OFFSET*1.4;     targetY = OFFSET*2;      break;
    
    // Fila 4
    case 0: targetX = OFFSET*2;       targetY = OFFSET*2;      break;
  }
  
  stepperX1.moveTo(DIST_SEGURIDAD + targetX);
  stepperX2.moveTo(DIST_SEGURIDAD + targetX);
  stepperY.moveTo(DIST_SEGURIDAD_Y + targetY);
  esperarMotores();
}