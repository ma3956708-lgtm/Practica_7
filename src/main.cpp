#include <Arduino.h>
#include <ESP32Servo.h>
#include <DFRobotDFPlayerMini.h>

#define led1 16
#define led2 17

#define PRENDE_LED digitalWrite(led1, HIGH)
#define PRENDE_LED2 digitalWrite(led2, HIGH)
#define APAGA_LED digitalWrite(led1, LOW)
#define APAGA_LED2 digitalWrite(led2, LOW)

// Definicion de pines
const int PIR_PIN = 27;
const int SERVO_PIN = 18;
const int DF_RX_ESP = 32;  // recibe lo que sale del TX del DFPlayer
const int DF_TX_ESP = 33;  // va al RX del DFPlayer (con resistencia de 1k)

// Posiciones del servomotor
const int ANGULO_REPOSO = 0;
const int ANGULO_MOVIMIENTO = 90;

Servo servo;
HardwareSerial dfSerial(2);
DFRobotDFPlayerMini player;
bool dfListo = false;

int estadoPIR = LOW;
int ultimoEstadoPIR = LOW;

void setup() {
  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT);
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);

  // Configuracion del servomotor
  servo.setPeriodHertz(50);
  servo.attach(SERVO_PIN, 500, 2400);
  servo.write(ANGULO_REPOSO);

  // Configuracion del DFPlayer
  dfSerial.begin(9600, SERIAL_8N1, DF_RX_ESP, DF_TX_ESP);
  delay(1000);  // el modulo necesita un momento para arrancar
  if (player.begin(dfSerial)) {
    dfListo = true;
    player.volume(20);  // 0 a 30
    Serial.println("DFPlayer listo");
  } else {
    Serial.println("DFPlayer no detectado, el sistema sigue sin sonido");
  }

  Serial.println("Sistema PIR + Servo + Sonido iniciado");
  Serial.println("Esperando movimiento...");
}

void loop() {
  estadoPIR = digitalRead(PIR_PIN);

  // Detectar cambios en el estado del PIR
  if (estadoPIR != ultimoEstadoPIR) {

    if (estadoPIR == HIGH) {
      servo.write(ANGULO_MOVIMIENTO);
      PRENDE_LED;
      PRENDE_LED2;
      if (dfListo) player.play(1);  // reproduce 0001.mp3

      Serial.println("Movimiento detectado");
      Serial.println("Servo: 90 grados");
    } else {
      servo.write(ANGULO_REPOSO);
      APAGA_LED;
      APAGA_LED2;
      if (dfListo) player.stop();   // corta el sonido

      Serial.println("Sin movimiento");
      Serial.println("Servo: 0 grados");
    }

    ultimoEstadoPIR = estadoPIR;
  }

  delay(50);
}