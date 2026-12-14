#include <Arduino.h>
#include "HC_SR04.h"

static unsigned long lastMeasurement = 0;
static float lastDistance = 0;

float medirDistancia(const int trigger, const int echo) {

  if (millis() - lastMeasurement < 60) return lastDistance;

  lastMeasurement = millis();
  
  // Enviar pulso ultrasónico
  digitalWrite(trigger, LOW);
  delayMicroseconds(2);
  digitalWrite(trigger, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigger, LOW);

  long duracion = pulseIn(echo, HIGH, 30000);
  lastDistance = duracion * 0.0343 / 2;

  return lastDistance;
}