#include <Servo.h>

Servo meuServo;

int pinoChuva = A0;
int pinoBuzzer = 10;

int posSemChuva = 0;
int posComChuva = 180; 
bool estadoChuva = false;

void setup() {
  Serial.begin(9600);
  pinMode(6, OUTPUT); // LED VERDE
  pinMode(7, OUTPUT); // LED VERMELHO
  meuServo.attach(9);
  pinMode(pinoChuva, INPUT);

  meuServo.write(posSemChuva);
}

void loop() {
  int valor = analogRead(pinoChuva);
  Serial.println(valor);

  // --- ABAIXO DE 450 = COMEÇOU A CHOVER ---
  if (valor < 450 && estadoChuva == false) {

    estadoChuva = true;

    // Antes de chover → verde desliga, vermelho liga
    digitalWrite(6, LOW);
    digitalWrite(7, HIGH);

    // 3 bipes + piscar vermelho
    for (int i = 0; i < 3; i++) {
      tone(pinoBuzzer, 364);
      digitalWrite(7, HIGH);
      delay(300);

      noTone(pinoBuzzer);
      digitalWrite(7, LOW);
      delay(200);
    }

    // Led vermelho fica ligado indicando CHUVA
    digitalWrite(7, HIGH);

    // Servo vai para 180°
    meuServo.write(posComChuva);
  }

  // --- ACIMA DE 450 = PAROU DE CHOVER ---
  else if (valor >= 450 && estadoChuva == true) {

    estadoChuva = false;

    // pisca verde diferente + vermelho apaga
    digitalWrite(7, LOW);

    tone(pinoBuzzer, 800);
    delay(600);
    noTone(pinoBuzzer);

    // Verde acende forte por 1 segundo
    digitalWrite(6, HIGH);
    delay(1000);
    // Depois fica ligado fixo indicando normal
    digitalWrite(6, HIGH);

    // Servo volta para 0°
    meuServo.write(posSemChuva);
  }

  delay(500);
}