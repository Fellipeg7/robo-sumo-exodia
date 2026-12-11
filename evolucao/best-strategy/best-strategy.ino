#include <AFMotor.h>

// MOTORES

AF_DCMotor motor_esq(1);
AF_DCMotor motor_dir(2);


// PINOS

#define TRIG 9
#define ECHO 10

#define IR_ESQ A0
#define IR_DIR A1


// CONFIG

int dist = 0;
int dist_limite = 40;
int limite_borda = 500;


// DISTÂNCIA

int lerDistancia() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duracao = pulseIn(ECHO, HIGH, 20000);

  if (duracao == 0) {
    return 999;
  }

  return duracao / 58;
}


// DETECÇÕES

int inimigoDetectado() {
  dist = lerDistancia();

  if (dist > 0 && dist < dist_limite) {
    return 1;
  } else {
    return 0;
  }
}

int bordaDetectada() {
  int valor_esq = analogRead(IR_ESQ);
  int valor_dir = analogRead(IR_DIR);

  if (valor_esq < limite_borda || valor_dir < limite_borda) {
    return 1;
  } else {
    return 0;
  }
}


// MOVIMENTOS

void frente(int vel) {
  motor_esq.setSpeed(vel);
  motor_dir.setSpeed(vel);

  motor_esq.run(FORWARD);
  motor_dir.run(FORWARD);
}

void girar(int vel_esq, int vel_dir) {
  motor_esq.setSpeed(vel_esq);
  motor_dir.setSpeed(vel_dir);

  motor_esq.run(FORWARD);
  motor_dir.run(BACKWARD);
}

void re(int vel) {
  motor_esq.setSpeed(vel);
  motor_dir.setSpeed(vel);

  motor_esq.run(BACKWARD);
  motor_dir.run(BACKWARD);
}

void parar() {
  motor_esq.run(RELEASE);
  motor_dir.run(RELEASE);
}


// SETUP

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  pinMode(IR_ESQ, INPUT);
  pinMode(IR_DIR, INPUT);

  delay(5000);
}


// LOOP

void loop() {
  // PRIORIDADE: BORDA
  if (bordaDetectada()) {
    re(255);
    delay(250);

    girar(200, 200);
    delay(350);

    return;
  }

  // ATAQUE
  if (inimigoDetectado()) {
    girar(180, 180);
    delay(50);

    frente(255);

    return;
  }

  // BUSCA
  girar(200, 180);
}