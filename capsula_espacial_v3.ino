#include <Wire.h>
#include <Adafruit_LiquidCrystal.h>

// LCD I2C baseado em MCP23008 - endereço 0
Adafruit_LiquidCrystal lcd(0);

// Pinos dos sensores
const int pinoTemp = A0;  // TMP36 - temperatura
const int pinoLuz  = A1;  // Fotorresistor - luminosidade
const int pinoVib  = A2;  // Potenciômetro - vibração (simulado)

// Limites de segurança da cápsula espacial
const float TEMP_MIN = 18.0;  // °C - abaixo: risco de hipotermia
const float TEMP_MAX = 35.0;  // °C - acima: risco de superaquecimento
const int   LUZ_MAX  = 80;   // % - acima: exposição solar excessiva
const int   VIB_MAX  = 70;   // % - acima: impacto ou turbulência

// Controle de alternância entre alertas
int  indiceAlerta  = 0;       // qual alerta está sendo exibido agora
long tempoAnterior = 0;       // controle de tempo sem usar delay()
const int INTERVALO = 1500;   // ms entre cada alerta exibido

void setup() {
  lcd.begin(16, 2);
  lcd.setBacklight(HIGH);

  lcd.setCursor(0, 0);
  lcd.print("Capsula IoT");
  lcd.setCursor(0, 1);
  lcd.print("Iniciando...");
  delay(2000);
  lcd.clear();
}

void loop() {
  // =====================
  // LEITURA DOS SENSORES
  // =====================
  int leituraTemp = analogRead(pinoTemp);
  float tensao     = leituraTemp * (5.0 / 1023.0);
  float temperatura = (tensao - 0.5) * 100.0;

  int leituraLuz   = analogRead(pinoLuz);
  int luminosidade = map(leituraLuz, 0, 1023, 0, 100);

  int leituraVib   = analogRead(pinoVib);
  int vibracao     = map(leituraVib, 0, 1023, 0, 100);

  // =====================
  // MONTA LISTA DE ALERTAS
  // =====================
  // Cada alerta ativo é armazenado em um array de strings
  String alertas[4];   // máximo 4 alertas possíveis
  int totalAlertas = 0;

  if (temperatura < TEMP_MIN) {
    alertas[totalAlertas++] = "TEMP BAIXA     ";
  }
  if (temperatura > TEMP_MAX) {
    alertas[totalAlertas++] = "TEMP ALTA      ";
  }
  if (luminosidade > LUZ_MAX) {
    alertas[totalAlertas++] = "LUZ ALTA       ";
  }
  if (vibracao > VIB_MAX) {
    alertas[totalAlertas++] = "VIBRACAO ALTA  ";
  }

  // =====================
  // LINHA 1: T e L
  // =====================
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temperatura, 1);
  lcd.print(" L:");
  lcd.print(luminosidade);
  lcd.print("% ");

  // =====================
  // LINHA 2: alertas ou OK
  // =====================
  lcd.setCursor(0, 1);

  if (totalAlertas == 0) {
    // Nenhum alerta: exibe vibração com OK
    lcd.print("V:");
    lcd.print(vibracao);
    lcd.print("% OK      ");
    indiceAlerta = 0;  // reseta o índice para próxima vez

  } else if (totalAlertas == 1) {
    // Apenas 1 alerta: exibe direto
    lcd.print(alertas[0]);

  } else {
    // Múltiplos alertas: alterna entre eles a cada INTERVALO ms
    long agora = millis();
    if (agora - tempoAnterior >= INTERVALO) {
      tempoAnterior = agora;
      indiceAlerta = (indiceAlerta + 1) % totalAlertas;
    }
    // Garante que o índice não ultrapasse o total atual
    if (indiceAlerta >= totalAlertas) indiceAlerta = 0;

    lcd.print(alertas[indiceAlerta]);
  }

  delay(500);  // atualiza sensores a cada 500ms
}
