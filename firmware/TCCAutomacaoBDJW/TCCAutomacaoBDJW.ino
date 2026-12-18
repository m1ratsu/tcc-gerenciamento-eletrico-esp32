#define BLYNK_TEMPLATE_ID "TMPL2_b_4MFFd"            // Em NOSSO protótipo (Não idêntico)
#define BLYNK_TEMPLATE_NAME "ESP32 DevKit V1 TCC"    // Em NOSSO protótipo
#define BLYNK_FIRMWARE_VERSION "0.1.0"               // Em NOSSO protótipo
#define BLYNK_PRINT Serial
#define APP_DEBUG

#include "BlynkEdgent.h"
#include <ServoEasing.hpp>

#define LED_PIN_1 2
#define LED_PIN_2 4
#define LED_PIN_3 5
#define LED_PIN_4 18
#define LED_PIN_5 19
#define LED_PIN_6 21
#define PINO_PORT 13
#define PINO_TRANK1 12
#define PINO_TRANK2 14
#define PINO_RELE 23

ServoEasing portao;
ServoEasing t1;
ServoEasing t2;
BlynkTimer timer;

int posPortao = 0;
int dirPortao = 1;
int ultimoEstadoV7 = -1;
bool PortaoAtivo = false;
bool paradoNoMeio = false;
bool releLigado = false;

BLYNK_CONNECTED() {
  Blynk.syncVirtual(V0, V1, V2, V3, V4, V5, V6, V7, V8, V9, V10);
}

BLYNK_WRITE(V1){
  int value = param.asInt();
  if (value == 1) {
    digitalWrite(LED_PIN_1, HIGH);
    Serial.println("L1 = ligada");
  } else {
    digitalWrite(LED_PIN_1, LOW);
    Serial.println("L1 = desligada");
  }
}
BLYNK_WRITE(V2){
  int value = param.asInt();
  if (value == 1) {
    digitalWrite(LED_PIN_2, HIGH);
    Serial.println("L2 = ligada");
  } else {
    digitalWrite(LED_PIN_2, LOW);
    Serial.println("L2 = desligada");
  }
}
BLYNK_WRITE(V3){
  int value = param.asInt();
  if (value == 1) {
    digitalWrite(LED_PIN_3, HIGH);
    Serial.println("L3 = ligada");
  } else {
    digitalWrite(LED_PIN_3, LOW);
    Serial.println("L3 = desligada");
  }
}
BLYNK_WRITE(V4){
  int value = param.asInt();
  if (value == 1) {
    digitalWrite(LED_PIN_4, HIGH);
    Serial.println("L4 = ligada");
  } else {
    digitalWrite(LED_PIN_4, LOW);
    Serial.println("L4 = desligada");
  }
}
BLYNK_WRITE(V5){
  int value = param.asInt();
  if (value == 1) {
    digitalWrite(LED_PIN_5, HIGH);
    Serial.println("L5 = ligada");
  } else {
    digitalWrite(LED_PIN_5, LOW);
    Serial.println("L5 = desligada");
  }
}
BLYNK_WRITE(V6){
  int value = param.asInt();
  if (value == 1) {
    digitalWrite(LED_PIN_6, HIGH);
    Serial.println("L6 = ligada");
  } else {
    digitalWrite(LED_PIN_6, LOW);
    Serial.println("L6 = desligada");
  }
}
BLYNK_WRITE(V7) {
  int valorAtual = param.asInt();

  if (ultimoEstadoV7 == -1) {
    ultimoEstadoV7 = valorAtual;
    return;
  }

  if (valorAtual != ultimoEstadoV7) {
    ultimoEstadoV7 = valorAtual;

    if (portao.isMoving()) {
      portao.stop();
      posPortao = portao.getCurrentAngle();
      PortaoAtivo = false;
      paradoNoMeio = true;
      Serial.println("Portao = Parado no meio");
    } else {
      posPortao = portao.getCurrentAngle();

      if (paradoNoMeio) {
        dirPortao = -dirPortao;
        paradoNoMeio = false;
        Serial.println(dirPortao == 1 ? "Portao = Voltando (Abrindo)..." : "Portao = Voltando (Fechando)...");
      } else if (posPortao <= 0) {
        dirPortao = 1;
        Serial.println("Portao = Abrindo...");
      } else {
        dirPortao = -1;
        Serial.println("Portao = Fechando...");
      }

      PortaoAtivo = true;
      portao.startEaseTo(dirPortao == 1 ? 89 : 0, 30);
    }
  }
}
BLYNK_WRITE(V8) {
  int valorAtual = param.asInt();

  if (valorAtual == 1) {
    t1.write(180);
    Serial.println("Tranca 1 = Aberta");
  } else {
    t1.write(0);
    Serial.println("Tranca 1 = Fechada");
  }
}
BLYNK_WRITE(V9) {
  int valorAtual = param.asInt();

  if (valorAtual == 1) {
    t2.write(210);
    Serial.println("Tranca 2 = Aberta");
  } else {
    t2.write(30);
    Serial.println("Tranca 2 = Fechada");
  }
}
BLYNK_WRITE(V10){
  int value = param.asInt();
  if (value == 1) {
    pinMode(PINO_RELE, OUTPUT);
    digitalWrite(PINO_RELE, LOW); // Liga o relé
    releLigado = true;
    Serial.println("Lampada Real (Rele) = ligada");
  } else {
    pinMode(PINO_RELE, INPUT); // Desliga a porta para apagar o relé
    releLigado = false;
    Serial.println("Lampada Real (Rele) = desligada");
  }
}

void energiaCalcEnvia() {
  float consumoAtual = 0.0;
  if (digitalRead(LED_PIN_1) == HIGH) consumoAtual += 15;
  if (digitalRead(LED_PIN_2) == HIGH) consumoAtual += 15;
  if (digitalRead(LED_PIN_3) == HIGH) consumoAtual += 15;
  if (digitalRead(LED_PIN_4) == HIGH) consumoAtual += 15;
  if (digitalRead(LED_PIN_5) == HIGH) consumoAtual += 15;
  if (digitalRead(LED_PIN_6) == HIGH) consumoAtual += 15;
  if (releLigado) consumoAtual += 60;
  Blynk.virtualWrite(V0, consumoAtual);
  Serial.print("|---> Consumo atual: ");
  Serial.print(consumoAtual);
  Serial.println(" W");
}

void setup(){
  pinMode(LED_PIN_1, OUTPUT);
  pinMode(LED_PIN_2, OUTPUT);
  pinMode(LED_PIN_3, OUTPUT);
  pinMode(LED_PIN_4, OUTPUT);
  pinMode(LED_PIN_5, OUTPUT);
  pinMode(LED_PIN_6, OUTPUT);
  pinMode(PINO_RELE, INPUT);

  portao.attach(PINO_PORT, posPortao, 500, 2400);
  portao.setSpeed(30); // Velocidade 30 graus/segundo
  portao.setEasingType(EASE_LINEAR);

  t1.attach(PINO_TRANK1, 0, 500, 2400);
  t2.attach(PINO_TRANK2, 0, 500, 2400);

  Serial.begin(115200);
  delay(100);
  BlynkEdgent.begin();
  timer.setInterval(10000L, energiaCalcEnvia);
}

void loop() {
  BlynkEdgent.run();

  if (PortaoAtivo && !portao.isMoving()) {
    posPortao = portao.getCurrentAngle();
    PortaoAtivo = false;
    paradoNoMeio = false;

    if (posPortao >= 89) {
      Serial.println("Portao = Aberto (Limite)");
    } else if (posPortao <= 0) {
      Serial.println("Portao = Fechado (Limite)");
    }
  }

  timer.run();
}
