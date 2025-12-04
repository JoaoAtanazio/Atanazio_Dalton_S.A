#include <Servo.h>  
// Inclui a biblioteca Servo.h para controlar motores servo

Servo portao;  
// Cria um objeto "portao" para controlar o servo

// ------ Pinos do sensor ultrassônico ------
const int trigPin = 8;  
// Pino que envia os pulsos ultrassônicos

const int echoPin = 7;  
// Pino que recebe o eco do pulso

const int pinoServo = 9;  
// Pino onde o servo está conectado

// Variáveis usadas para calcular a distância
long duracao;    
// Guarda o tempo que o pulso demora para voltar

int distancia;   
// Distância calculada em centímetros

bool portaoAberto = false;  
// Variável que armazena o estado atual do portão (aberto = true / fechado = false)


void setup() {
  portao.attach(pinoServo);  
  // Conecta o objeto servo ao pino físico

  pinMode(trigPin, OUTPUT);  
  // Define o pino TRIG como saída

  pinMode(echoPin, INPUT);   
  // Define o pino ECHO como entrada

  Serial.begin(9600);        
  // Inicia a porta serial para mostrar dados no monitor

  portao.write(0);           
  // Coloca o servo na posição 0°, ou seja, portão fechado
}


void loop() {
  // ----------- Leitura do sensor ultrassônico -----------

  digitalWrite(trigPin, LOW);  
  // Garante que o TRIG começa em LOW
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH); 
  // Envia um pulso por 10 microssegundos
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);  
  // Interrompe o pulso

  duracao = pulseIn(echoPin, HIGH);  
  // Mede o tempo que o pulso levou para voltar

  distancia = duracao * 0.034 / 2;  
  /* Calcula a distância:
     0.034 cm/us é a velocidade do som
     Divide por 2 pois o pulso vai e volta */

  Serial.print("Distancia: ");
  Serial.print(distancia);
  Serial.println(" cm");
  // Exibe a distância no monitor serial


  // -------------- Lógica com histerese ----------------
  /* A histerese evita que o portão fique abrindo e fechando sem parar
     quando a distância ficar próxima do limite */

  if (distancia <= 15 && !portaoAberto) {
    // Se um objeto estiver perto (<=15 cm) e o portão estiver fechado...
    abreLento();            // ...abre suavemente
    portaoAberto = true;    // Atualiza estado
  }

  if (distancia >= 20 && portaoAberto) {
    // Se o objeto se afastou (>=20 cm) e o portão estiver aberto...
    fechaLento();           // ...fecha suavemente
    portaoAberto = false;   // Atualiza estado
  }

  delay(2000);  
// intervalo antes da próxima leitura
}


// --------- Função para abrir o portão lentamente ---------
void abreLento() {
  for (int p = 0; p <= 90; p++) {  
    // Move o servo da posição 0° até 90°
    portao.write(p);
    delay(15);  
    // Pequeno delay para suavizar o movimento
  }
}


// --------- Função para fechar o portão lentamente ---------
void fechaLento() {
  for (int p = 90; p >= 0; p--) {  
    // Move o servo de 90° de volta para 0°
    portao.write(p);
    delay(15);  
    // Novamente, delay para suavidade
  }
}