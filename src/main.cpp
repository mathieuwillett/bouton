#include <Arduino.h>

#include <FastLED.h>

#include <MicroOscSlip.h>
// Le nombre 128 entre les < > ci-dessous est le nombre maximal d'octets réservés pour les messages entrants.
// Les messages sortants sont écrits directement sur la sortie et ne nécessitent pas de réservation d'octets supplémentaires.
MicroOscSlip<128> monOsc(&Serial);

#define MA_BROCHE_BOUTON 39

#define MA_BROCHE_ANGLE 32

CRGB pixelAtom;

void setup() {
  pinMode( MA_BROCHE_BOUTON , INPUT );
  FastLED.addLeds<WS2812, 27, GRB>(&pixelAtom, 1); 
  Serial.begin(115200);
}

void loop() {
  int maLectureAngle = analogRead(MA_BROCHE_ANGLE);
  int maLectureBouton = digitalRead( MA_BROCHE_BOUTON );
  monOsc.sendInt("/angle" , maLectureAngle);
  monOsc.sendInt("/bouton" , maLectureBouton);
  //Serial.println(maLectureBouton);
  FastLED.show();
  pixelAtom = CRGB(0, millis() % 255, 0);
}
