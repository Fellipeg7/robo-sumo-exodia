#define AIN1 4
#define AIN2 5
#define PWMA 3

#define BIN1 7
#define BIN2 8
#define PWMB 6

#define STBY 9

#define TRIG_ESQ 10
#define ECHO_ESQ 11

#define TRIG_DIR 12
#define ECHO_DIR 13

#define QRE_ESQ A0
#define QRE_DIR A1

#define BOTAO 2
#define BUZZER A2

int velocidadeBusca = 140;
int velocidadeAtaque = 255;
int velocidadeRe = 180;

int distanciaAtaque = 35;

int limiteBrancoEsq = 200;
int limiteBrancoDir = 200;

int tempoRe = 350;
int tempoGiro = 300;

bool roboLigado = false;

void motorEsquerdo(int vel) {
  if (vel > 0) {
    digitalWrite(AIN1, HIGH);
    digitalWrite(AIN2, LOW);
    analogWrite(PWMA, vel);
  } 
  else if (vel < 0) {
    digitalWrite(AIN1, LOW);
    digitalWrite(AIN2, HIGH);
    analogWrite(PWMA, -vel);
  } 
  else {
    digitalWrite(AIN1, LOW);
    digitalWrite(AIN2, LOW);
    analogWrite(PWMA, 0);
  }
}

void motorDireito(int vel) {
  if (vel > 0) {
    digitalWrite(BIN1, HIGH);
    digitalWrite(BIN2, LOW);
    analogWrite(PWMB, vel);
  } 
  else if (vel < 0) {
    digitalWrite(BIN1, LOW);
    digitalWrite(BIN2, HIGH);
    analogWrite(PWMB, -vel);
  } 
  else {
    digitalWrite(BIN1, LOW);
    digitalWrite(BIN2, LOW);
    analogWrite(PWMB, 0);
  }
}

void pararMotores() {
  motorEsquerdo(0);
  motorDireito(0);
}

void frente(int vel) {
  motorEsquerdo(vel);
  motorDireito(vel);
}

void tras(int vel) {
  motorEsquerdo(-vel);
  motorDireito(-vel);
}

void girarDireita(int vel) {
  motorEsquerdo(vel);
  motorDireito(-vel);
}

void girarEsquerda(int vel) {
  motorEsquerdo(-vel);
  motorDireito(vel);
}

long medirDistancia(int trig, int echo) {
  long duracao;
  long distancia;

  digitalWrite(trig, LOW);
  delayMicroseconds(2);

  digitalWrite(trig, HIGH);
  delayMicroseconds(10);

  digitalWrite(trig, LOW);

  duracao = pulseIn(echo, HIGH, 30000);

  if (duracao == 0) {
    return -1;
  }

  distancia = duracao * 0.034 / 2;
  return distancia;
}

void contagemInicial() {
  pararMotores();

  Serial.println("Botao pressionado.");
  Serial.println("Aguardando 5 segundos...");

  for (int i = 5; i > 0; i--) {
    Serial.print("Comecando em: ");
    Serial.println(i);

    tone(BUZZER, 1000);
    delay(200);
    noTone(BUZZER);

    delay(800);
  }

  tone(BUZZER, 2000);
  delay(400);
  noTone(BUZZER);

  Serial.println("ROBO INICIADO!");
}

void setup() {
  Serial.begin(9600);

  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(PWMA, OUTPUT);

  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);
  pinMode(PWMB, OUTPUT);

  pinMode(STBY, OUTPUT);
  digitalWrite(STBY, HIGH);

  pinMode(TRIG_ESQ, OUTPUT);
  pinMode(ECHO_ESQ, INPUT);

  pinMode(TRIG_DIR, OUTPUT);
  pinMode(ECHO_DIR, INPUT);

  pinMode(QRE_ESQ, INPUT);
  pinMode(QRE_DIR, INPUT);

  pinMode(BOTAO, INPUT_PULLUP);
  pinMode(BUZZER, OUTPUT);

  pararMotores();

  Serial.println("Robo pronto.");
  Serial.println("Aperte o botao para iniciar.");
}

void loop() {
  if (!roboLigado) {
    if (digitalRead(BOTAO) == LOW) {
      delay(50);

      if (digitalRead(BOTAO) == LOW) {
        contagemInicial();
        roboLigado = true;
      }
    }

    return;
  }

  long distEsq = medirDistancia(TRIG_ESQ, ECHO_ESQ);
  long distDir = medirDistancia(TRIG_DIR, ECHO_DIR);

  int qreEsq = analogRead(QRE_ESQ);
  int qreDir = analogRead(QRE_DIR);

  Serial.print("HC Esq: ");
  Serial.print(distEsq);
  Serial.print(" cm | HC Dir: ");
  Serial.print(distDir);
  Serial.print(" cm | QRE Esq: ");
  Serial.print(qreEsq);
  Serial.print(" | QRE Dir: ");
  Serial.println(qreDir);

  if (qreEsq < limiteBrancoEsq || qreDir < limiteBrancoDir) {
    Serial.println("BORDA BRANCA DETECTADA!");

    tras(velocidadeRe);
    delay(tempoRe);

    if (qreEsq < limiteBrancoEsq) {
      girarDireita(velocidadeBusca);
    } 
    else if (qreDir < limiteBrancoDir) {
      girarEsquerda(velocidadeBusca);
    }

    delay(tempoGiro);
    pararMotores();
    return;
  }

  bool inimigoEsq = distEsq > 0 && distEsq <= distanciaAtaque;
  bool inimigoDir = distDir > 0 && distDir <= distanciaAtaque;

  if (inimigoEsq || inimigoDir) {
    Serial.println("INIMIGO DETECTADO! ATACANDO!");
    frente(velocidadeAtaque);
  }
  else {
    Serial.println("Procurando inimigo... SPIN SEARCH");
    girarDireita(velocidadeBusca);
  }

  delay(50);
}