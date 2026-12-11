#include <AFMotor.h>


// MOTORES

AF_DCMotor motor_esquerdo(1);
AF_DCMotor motor_direito(2);


// PINOS

#define PINO_TRIG 9
#define PINO_ECHO 10

#define IR_ESQUERDO A0
#define IR_DIREITO A1


// CONFIG

int distancia = 0;
int distancia_limite = 20;

// ajuste esse valor conforme seu sensor
int limite_borda = 500;


// LER DISTÂNCIA

int lerDistancia() {
  digitalWrite(PINO_TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(PINO_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PINO_TRIG, LOW);

  long duracao = pulseIn(PINO_ECHO, HIGH, 30000);

  if (duracao == 0) {
    return 999;
  }

  int dist = duracao / 58;
  return dist;
}


// DETECTAR INIMIGO

int inimigoDetectado() {
  distancia = lerDistancia();

  if (distancia > 0 && distancia < distancia_limite) {
    return 1;
  } else {
    return 0;
  }
}


// DETECTAR BORDA

int bordaDetectada() {
  int valor_esq = analogRead(IR_ESQUERDO);
  int valor_dir = analogRead(IR_DIREITO);

  if (valor_esq < limite_borda || valor_dir < limite_borda) {
    return 1;
  } else {
    return 0;
  }
}


// MOVIMENTOS

void girar() {
  motor_esquerdo.setSpeed(200);
  motor_direito.setSpeed(200);

  motor_esquerdo.run(FORWARD);
  motor_direito.run(BACKWARD);
}

void atacar() {
  motor_esquerdo.setSpeed(255);
  motor_direito.setSpeed(255);

  motor_esquerdo.run(FORWARD);
  motor_direito.run(FORWARD);
}

void recuar() {
  motor_esquerdo.setSpeed(255);
  motor_direito.setSpeed(255);

  motor_esquerdo.run(BACKWARD);
  motor_direito.run(BACKWARD);
}

void parar() {
  motor_esquerdo.run(RELEASE);
  motor_direito.run(RELEASE);
}


// SETUP

void setup() {
  pinMode(PINO_TRIG, OUTPUT);
  pinMode(PINO_ECHO, INPUT);

  pinMode(IR_ESQUERDO, INPUT);
  pinMode(IR_DIREITO, INPUT);

  delay(5000);
}


// LOOP

void loop() {
  if (bordaDetectada()) {
    recuar();
    delay(250);

    girar();
    delay(350);
  }

  else if (inimigoDetectado()) {
    atacar();
  }

  else {
    girar();
  }
}