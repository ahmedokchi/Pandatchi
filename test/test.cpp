#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>

const int boutonGauche = 2;
const int boutonMilieu = 4;
const int boutonDroite = 16;
int etatBoutonGauche;
int etatBoutonDroite;
int etatBoutonMilieu;

void setup() {
  Serial.begin(9600);
  pinMode(boutonDroite, INPUT_PULLUP);
  pinMode(boutonGauche, INPUT_PULLUP);
  pinMode(boutonMilieu, INPUT_PULLUP);
}

void loop() {
  etatBoutonGauche = digitalRead(boutonGauche);
  etatBoutonDroite = digitalRead(boutonDroite);
  etatBoutonMilieu = digitalRead(boutonMilieu);
// Test boutons 
  if (etatBoutonGauche == LOW)
  {
    Serial.println("bouton droite appuyé");
  } else
  {
    Serial.println("bouton droite relaché");
  }
  delay(1000);
// Fin du test boutons
  
  
}

