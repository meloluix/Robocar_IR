//Biblioteca Infravermelho
#include <Arduino.h>
#include <IRremote.h>

//Pino do Infravermelho
#define PINO_IR 8

// Motores
#define FRENTE_ESQ 11
#define TRAS_ESQ 10
#define FRENTE_DIR 9
#define TRAS_DIR 5

// Códigos IR
#define CODIGO_FRENTE  0xFF629D
#define CODIGO_TRAS    0xFFA857
#define CODIGO_ESQ     0xFF22DD
#define CODIGO_DIR     0xFFC23D
#define CODIGO_PARAR   0xFF02FD

IRrecv receptor(PINO_IR);
decode_results resultados;

void setup() {
  Serial.begin(9600);
  receptor.enableIRIn();

  pinMode(FRENTE_ESQ, OUTPUT);
  pinMode(TRAS_ESQ, OUTPUT);
  pinMode(FRENTE_DIR, OUTPUT);
  pinMode(TRAS_DIR, OUTPUT);
}

void loop() {
  if (receptor.decode()) {
    unsigned long codigo = receptor.decodedIRData.decodedRawData;
    Serial.println(codigo, HEX);

    switch (codigo) {
      case CODIGO_FRENTE:
        digitalWrite(TRAS_DIR, LOW);
        digitalWrite(TRAS_ESQ, LOW);
        analogWrite(FRENTE_DIR, 150);
        analogWrite(FRENTE_ESQ, 150);
        break;

      case CODIGO_TRAS:
        digitalWrite(FRENTE_DIR, LOW);
        digitalWrite(FRENTE_ESQ, LOW);
        analogWrite(TRAS_DIR, 150);
        analogWrite(TRAS_ESQ, 150);
        break;

      case CODIGO_ESQ:
        digitalWrite(TRAS_DIR, LOW);
        digitalWrite(FRENTE_ESQ, LOW);
        analogWrite(FRENTE_DIR, 130);
        analogWrite(TRAS_ESQ, 130);
        break;

      case CODIGO_DIR:
        digitalWrite(FRENTE_DIR, LOW);
        digitalWrite(TRAS_ESQ, LOW);
        analogWrite(TRAS_DIR, 130);
        analogWrite(FRENTE_ESQ, 130);
        break;

      case CODIGO_PARAR:
        digitalWrite(FRENTE_DIR, LOW);
        digitalWrite(TRAS_DIR, LOW);
        digitalWrite(FRENTE_ESQ, LOW);
        digitalWrite(TRAS_ESQ, LOW);
        break;

      default:
        // Nenhum comando conhecido recebido
        break;
    }

    receptor.resume();
  }
}
