#include <AFMotor.h>

// motores
AF_DCMotor motor_esq(1);
AF_DCMotor motor_dir(2);

// pinos
#define TRIG 9
#define ECHO 10

#define IR_ESQ A0
#define IR_DIR A1

// config
int dist = 0;
int dist_limite = 40;

// func distancia
int lerDistancia() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duracao = pulseIn(ECHO, HIGH, 20000);
  return duracao / 58;
}

// deteccoes
bool inimigoDetectado() {
  dist = lerDistancia();
  return (dist > 0 && dist < dist_limite);
}

bool bordaDetectada() {
  return (digitalRead(IR_ESQ) == LOW || digitalRead(IR_DIR) == LOW);
}

// movimentos
void frente(int vel){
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

void re(int vel){
  motor_esq.setSpeed(vel);
  motor_dir.setSpeed(vel);
  motor_esq.run(BACKWARD);
  motor_dir.run(BACKWARD);
}

void parar() {
  motor_esq.run(RELEASE);
  motor_dir.run(RELEASE);
}

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  pinMode(IR_ESQ, INPUT);
  pinMode(IR_DIR, INPUT);

  delay(5000);
}

void loop() {
  // prioridade: borda
  if (bordaDetectada()) {
    re(255);
    delay(200);

    girar(200, 200);
    delay(300);
    return;
  }

  // ataque
  if (inimigoDetectado()) {
    girar(180, 180);
    delay(50);

    frente(255);
    return;
  }

  // busca
  girar(200, 180);
}