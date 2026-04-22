// ============================================================
//  CARRO BOMBEIRO AUTÓNOMO — com servo na mangueira
//  3 sensores IR | 2 motores (L298N) | bomba peristáltica | servo
// ============================================================
#include <Servo.h>

// ---------- Sensores de chama ----------
#define SENSOR_ESQ   A0
#define SENSOR_CENT  A1
#define SENSOR_DIR   A2

// ---------- Motor ESQUERDO (L298N) ----------
#define M_ESQ_IN1   2
#define M_ESQ_IN2   3
#define M_ESQ_ENA   5   // PWM

// ---------- Motor DIREITO (L298N) ----------
#define M_DIR_IN3   4
#define M_DIR_IN4   7
#define M_DIR_ENB   6   // PWM

// ---------- Bomba peristáltica (relé) ----------
#define BOMBA_PIN   8

// ---------- Servo da mangueira ----------
#define SERVO_PIN   9

// ---------- Parâmetros ----------
#define VEL_NORMAL    180
#define VEL_VIRAR     150
#define DELAY_LOOP    80

Servo servoMangueira;

// ============================================================
void setup() {
  pinMode(SENSOR_ESQ,  INPUT);
  pinMode(SENSOR_CENT, INPUT);
  pinMode(SENSOR_DIR,  INPUT);

  pinMode(M_ESQ_IN1, OUTPUT);
  pinMode(M_ESQ_IN2, OUTPUT);
  pinMode(M_ESQ_ENA, OUTPUT);

  pinMode(M_DIR_IN3, OUTPUT);
  pinMode(M_DIR_IN4, OUTPUT);
  pinMode(M_DIR_ENB, OUTPUT);

  pinMode(BOMBA_PIN, OUTPUT);
  digitalWrite(BOMBA_PIN, LOW);

  servoMangueira.attach(SERVO_PIN);
  servoMangueira.write(94);

  parar();
  Serial.begin(9600);
  Serial.println("Carro bombeiro com servo iniciado!");
}

// ============================================================
void loop() {
  bool sE = (digitalRead(SENSOR_ESQ)  == LOW);
  bool sC = (digitalRead(SENSOR_CENT) == LOW);
  bool sD = (digitalRead(SENSOR_DIR)  == LOW);

  Serial.print("ESQ="); Serial.print(sE);
  Serial.print("  CENT="); Serial.print(sC);
  Serial.print("  DIR="); Serial.println(sD);

  if (sE && sC && sD) {
    // Fogo em frente — para, aponta ao centro e dispara
    parar();
    ligar_bomba();
    ligarServo();
  } else if (sC && !sE && !sD) {
    // Só central — avança, mangueira ao centro
    ligar_bomba();
    frente(VEL_NORMAL); 
    ligarServo();
  } else if (sE && sC) {
    // Esquerdo + central — vira esquerda, mangueira acompanha
    desligar_bomba();
    virar_esquerda(VEL_VIRAR);
    ligarServo();

  } else if (sC && sD) {
    // Central + direito — vira direita, mangueira acompanha
    ligar_bomba();
    virar_direita(VEL_VIRAR);
    ligarServo();

  } else if (sE && !sC && !sD) {
    // Só esquerdo — roda no lugar, mangueira para a esquerda
    ligar_bomba();
    rodar_esquerda(VEL_VIRAR);
    ligarServo();

  } else if (!sE && !sC && sD) {
    // Só direito — roda no lugar, mangueira para a direita
    ligar_bomba();
    rodar_direita(VEL_VIRAR);
    ligarServo();

  } else if (sE && sD && !sC) {
    ligar_bomba();
    frente(VEL_NORMAL);
    ligarServo();

  } else {
    // Nenhum sensor — para, mangueira regressa ao repouso
    desligar_bomba();
    parar();
  }

  delay(DELAY_LOOP);
}

// ============================================================
//  SERVO
// ============================================================

void ligarServo() {
  servoMangueira.write(90);
  delay(750);
  servoMangueira.write(97);
  delay(1500);
  servoMangueira.write(90);
  delay(1500);
  servoMangueira.write(97);
  delay(1500);
  servoMangueira.write(90);
  delay(750);
  servoMangueira.write(94);
}

// ============================================================
//  MOVIMENTO
// ============================================================

void frente(int vel) {
  digitalWrite(M_ESQ_IN1, HIGH); digitalWrite(M_ESQ_IN2, LOW); analogWrite(M_ESQ_ENA, vel);
  digitalWrite(M_DIR_IN3, HIGH); digitalWrite(M_DIR_IN4, LOW); analogWrite(M_DIR_ENB, vel);
}

void virar_esquerda(int vel) {
  digitalWrite(M_ESQ_IN1, HIGH); digitalWrite(M_ESQ_IN2, LOW); analogWrite(M_ESQ_ENA, vel / 2);
  digitalWrite(M_DIR_IN3, HIGH); digitalWrite(M_DIR_IN4, LOW); analogWrite(M_DIR_ENB, vel);
}

void virar_direita(int vel) {
  digitalWrite(M_ESQ_IN1, HIGH); digitalWrite(M_ESQ_IN2, LOW); analogWrite(M_ESQ_ENA, vel);
  digitalWrite(M_DIR_IN3, HIGH); digitalWrite(M_DIR_IN4, LOW); analogWrite(M_DIR_ENB, vel / 2);
}

void rodar_esquerda(int vel) {
  digitalWrite(M_ESQ_IN1, LOW);  digitalWrite(M_ESQ_IN2, HIGH); analogWrite(M_ESQ_ENA, vel);
  digitalWrite(M_DIR_IN3, HIGH); digitalWrite(M_DIR_IN4, LOW);  analogWrite(M_DIR_ENB, vel);
}

void rodar_direita(int vel) {
  digitalWrite(M_ESQ_IN1, HIGH); digitalWrite(M_ESQ_IN2, LOW);  analogWrite(M_ESQ_ENA, vel);
  digitalWrite(M_DIR_IN3, LOW);  digitalWrite(M_DIR_IN4, HIGH); analogWrite(M_DIR_ENB, vel);
}

void parar() {
  digitalWrite(M_ESQ_IN1, LOW); digitalWrite(M_ESQ_IN2, LOW); analogWrite(M_ESQ_ENA, 0);
  digitalWrite(M_DIR_IN3, LOW); digitalWrite(M_DIR_IN4, LOW); analogWrite(M_DIR_ENB, 0);
}

// ============================================================
//  BOMBA
// ============================================================

void ligar_bomba() {
  digitalWrite(BOMBA_PIN, HIGH);
  Serial.println(">>> BOMBA LIGADA!");
}

void desligar_bomba() {
  digitalWrite(BOMBA_PIN, LOW);
}