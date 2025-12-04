#include <Servo.h>

Servo meuServo;

int pinoChuva = A0; // Entrada analógica do módulo MH-RD
int pinoBuzzer = 10; // Buzzer
int posSemChuva = 0; // Posição normal
int posComChuva = 180; // Posição quando detectar água

void setup() {
  Serial.begin(9600);

  meuServo.attach(9); // Servo no pino 9
  pinMode(pinoBuzzer, OUTPUT);
  pinMode(pinoChuva, INPUT);

  meuServo.write(posSemChuva); 
}

void loop() {
  int valor = analogRead(pinoChuva); // Lê o sensor
  Serial.println(valor);

  // Para sensores MH-RD: quanto MAIS água, MENOR o valor lido
  if (valor < 200) { // Ajuste o valor conforme o seu sensor
    // --- CHUVA DETECTADA ---
    meuServo.write(posComChuva);
    digitalWrite(pinoBuzzer, HIGH);
  } 
  else {
    // --- SEM CHUVA ---
    meuServo.write(posSemChuva);
    digitalWrite(pinoBuzzer, LOW);
  }

  delay(2000);
}