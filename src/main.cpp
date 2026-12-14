#include <Arduino.h>
#include "HC_SR04.h"

// Sensor ultrasónico HC-SR04
// const int echoPin = A0;
// const int trigPin = A1;

// // Controlador L298N
// const int ENB = 9;
// const int IN2 = 3;
// const int IN4 = 4;
// const int IN1 = 5;
// const int IN3 = 6;
// const int ENA = 10;

const int echoPin = 3;
const int trigPin = 5;

// Controlador L298N
const int ENB = 11;
const int IN2 = 8;
const int IN4 = 10;
const int IN1 = 7;
const int IN3 = 9;
const int ENA = 6;

float distancia = 0;

const int rotacion = 100;

unsigned long timerMov = 0;
unsigned long timerStop = 0;
bool timerActive;
bool timerStopActive = 0;

enum ESTADOS {
  BUSQUEDA,
  ATAQUE
};

ESTADOS currentState = BUSQUEDA;
void immediateStop();
void busqueda();
void ataque();
void turnRight(int pwm);

void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  void immediateStop();
  delay(3000);
}

void loop() {
  switch(currentState) {
    case BUSQUEDA: busqueda();
      break;

    case ATAQUE: ataque();
      break;
  }
}

void immediateStop() {
  digitalWrite(ENA, HIGH);
  digitalWrite(ENB, HIGH);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, HIGH);
}

void setRightMotorFwd(int pwm) {
  analogWrite(ENB, pwm);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}


void setRightMotorBwd(int pwm) {
  analogWrite(ENB, pwm);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void setLeftMotorFwd(int pwm) {
  analogWrite(ENA, pwm);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
}


void setLeftMotorBwd(int pwm) {
  analogWrite(ENA, pwm);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
}

void busqueda() {
  distancia = medirDistancia(trigPin, echoPin);

  if (distancia < 20) {
    currentState = ATAQUE;
    return;
  }

  if (!timerActive) {
    timerActive = true;
    timerMov = millis();
  }

  float time = millis();

  if (time - timerMov < rotacion) {
    turnRight(100);
  }
  else if (time - timerMov < 500 && time - timerMov >= rotacion) {
    immediateStop();
  }
  else timerActive = false;
}

void ataque() {
  if (medirDistancia(trigPin, echoPin) >= 20) {
    currentState = BUSQUEDA;
    return;
  }
  setLeftMotorFwd(255);
  setRightMotorFwd(255);
}

void turnRight(int pwm) {
  setLeftMotorFwd(pwm);
  setRightMotorBwd(pwm);
}