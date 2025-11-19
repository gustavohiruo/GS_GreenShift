
/*
 * GreenShift PRO - Monitor Inteligente de Eficiência Energética
 * FIAP Global Solution 2025 
 *
 * Integrantes: 
 * Gustavo Hiruo RM:567625
 * Gabriel Amparo RM:568274
 * Enrico RM:566824
 * 
 * Funcionalidades:
 * - Monitoramento de luz, temperatura, umidade e ocupação
 * - Display LCD com feedback em tempo real
 * - Cálculo de economia energética
 * - Média móvel de 10 leituras
 * - Índice de conforto térmico
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// ===== CONFIGURAÇÃO DE PINOS =====
#define PIN_LDR A0
#define PIN_DHT 5
#define PIN_PIR 2
#define PIN_BTN_MENU 3
#define PIN_BTN_CALIB 4
#define PIN_LED_LUZ 6
#define PIN_LED_VAZIO 7
#define PIN_LED_TEMP 8
#define PIN_LED_ECO 9
#define PIN_BUZZER 10

// ===== SENSORES =====
#define DHTTYPE DHT22
DHT dht(PIN_DHT, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ===== LIMITES =====
int limLuzEsc = 600;
int limLuzClr = 300;
float tMin = 18.0;
float tMax = 26.0;
float hMin = 30.0;
float hMax = 60.0;

// ===== ESTADOS =====
bool ocupada = false;
bool luzOK = false;
bool conforto = true;
unsigned long tVazio = 0;
unsigned long tLeitura = 0;

// ===== ESTATÍSTICAS =====
float economia = 0.0;
byte alertas = 0;

// ===== SENSORES (valores atuais) =====
float temp = 23.0;
float umid = 50.0;
float indice = 23.0;
byte falhas = 0;

// ===== MÉDIA MÓVEL =====
#define BUF_SIZE 10
float bufT[BUF_SIZE];
float bufH[BUF_SIZE];
byte idxBuf = 0;
byte numLeit = 0;

// ===== MENU =====
byte tela = 0;
unsigned long tBotao = 0;

// ===== FUNÇÕES =====

void setup() {
  Serial.begin(9600);
  
  dht.begin();
  delay(2000);
  
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.print("GreenShift");
  lcd.setCursor(0, 1);
  lcd.print("Iniciando...");
  
  pinMode(PIN_PIR, INPUT);
  pinMode(PIN_BTN_MENU, INPUT_PULLUP);
  pinMode(PIN_BTN_CALIB, INPUT_PULLUP);
  pinMode(PIN_LED_LUZ, OUTPUT);
  pinMode(PIN_LED_VAZIO, OUTPUT);
  pinMode(PIN_LED_TEMP, OUTPUT);
  pinMode(PIN_LED_ECO, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  
  testarLEDs();
  beep(2, 100);
  
  // Inicializa buffers
  for (byte i = 0; i < BUF_SIZE; i++) {
    bufT[i] = 23.0;
    bufH[i] = 50.0;
  }
  
  delay(1000);
  lcd.clear();
  
  Serial.println(F("GreenShift"));
  Serial.println(F("Monitor de Eficiencia"));
  Serial.println();
}

void loop() {
  unsigned long agora = millis();
  
  if (agora - tLeitura >= 2000) {
    tLeitura = agora;
    
    int luz = analogRead(PIN_LDR);
    bool dhtOK = lerDHT();
    bool pir = digitalRead(PIN_PIR);
    
    if (dhtOK) {
      falhas = 0;
      processarLuz(luz);
      processarConforto();
      processarOcupacao(pir);
      calcularEconomia();
      atualizarDisplay(luz, pir);
      
      // Log simplificado
      if (numLeit % 5 == 0) {
        Serial.print(F("T:"));
        Serial.print(temp);
        Serial.print(F(" H:"));
        Serial.print(umid);
        Serial.print(F(" L:"));
        Serial.print(luz);
        Serial.print(F(" E:R$"));
        Serial.println(economia);
      }
    } else {
      falhas++;
      if (falhas <= 3) {
        lcd.clear();
        lcd.print(F("Erro DHT22!"));
      }
    }
  }
  
  verificarBotoes();
}

// ===== LEITURA DHT22 COM MÉDIA =====
bool lerDHT() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  
  // Validação
  if (isnan(h) || isnan(t) || t < -40 || t > 80 || h < 0 || h > 100) {
    return false;
  }
  
  // Adiciona ao buffer
  bufT[idxBuf] = t;
  bufH[idxBuf] = h;
  idxBuf = (idxBuf + 1) % BUF_SIZE;
  
  if (numLeit < BUF_SIZE) numLeit++;
  
  // Calcula média
  float somaT = 0, somaH = 0;
  for (byte i = 0; i < numLeit; i++) {
    somaT += bufT[i];
    somaH += bufH[i];
  }
  
  temp = somaT / numLeit;
  umid = somaH / numLeit;
  
  // Índice de calor simplificado
  if (temp >= 27.0) {
    indice = temp + (0.1 * umid);
  } else {
    indice = temp;
  }
  
  return true;
}

// ===== PROCESSAMENTO =====
void processarLuz(int v) {
  if (v < limLuzClr) {
    luzOK = true;
    digitalWrite(PIN_LED_LUZ, HIGH);
    if (!ocupada) digitalWrite(PIN_LED_ECO, HIGH);
  } else {
    luzOK = false;
    digitalWrite(PIN_LED_LUZ, LOW);
    digitalWrite(PIN_LED_ECO, LOW);
  }
}

void processarConforto() {
  bool tOK = (temp >= tMin && temp <= tMax);
  bool hOK = (umid >= hMin && umid <= hMax);
  conforto = (tOK && hOK);
  
  digitalWrite(PIN_LED_TEMP, !conforto);
  
  if (!conforto && (temp > tMax + 3 || temp < tMin - 3)) {
    beep(1, 50);
  }
}

void processarOcupacao(bool p) {
  if (p) {
    ocupada = true;
    tVazio = 0;
    digitalWrite(PIN_LED_VAZIO, LOW);
  } else {
    if (ocupada) {
      tVazio = millis();
      alertas++;
      beep(3, 100);
    }
    ocupada = false;
    digitalWrite(PIN_LED_VAZIO, HIGH);
  }
}

// ===== ECONOMIA =====
void calcularEconomia() {
  float e = 0;
  if (luzOK && ocupada) e += 0.15;
  if (!ocupada && millis() - tVazio > 60000) e += 0.50;
  if (conforto) e += 0.25;
  if (umid >= hMin && umid <= hMax) e += 0.10;
  economia += (e / 3600.0) * 2.0;
}

// ===== DISPLAY =====
void atualizarDisplay(int luz, bool p) {
  lcd.clear();
  
  switch (tela) {
    case 0:
      lcd.print(F("T:"));
      lcd.print(temp, 1);
      lcd.print(F("C "));
      if (numLeit < BUF_SIZE) {
        lcd.print(F("CAL"));
      } else {
        lcd.print(p ? F("OCUP") : F("VAZIO"));
      }
      lcd.setCursor(0, 1);
      lcd.print(F("U:"));
      lcd.print(umid, 0);
      lcd.print(F("% "));
      lcd.print(luzOK ? F("LUZ OK") : F("LUZ-A"));
      break;
      
    case 1:
      lcd.print(F("Indice:"));
      lcd.setCursor(0, 1);
      lcd.print(indice, 1);
      lcd.print(F("C "));
      lcd.print(conforto ? F("OK") : F("ALERT"));
      break;
      
    case 2:
      lcd.print(F("Econ: R$"));
      lcd.setCursor(0, 1);
      lcd.print(economia, 2);
      lcd.print(F(" ["));
      lcd.print(alertas);
      lcd.print(F("]"));
      break;
      
    case 3:
      lcd.print(F("L:"));
      lcd.print(limLuzEsc);
      lcd.print(F(" T:"));
      lcd.print((int)tMax);
      lcd.setCursor(0, 1);
      lcd.print(F("U:"));
      lcd.print((int)hMin);
      lcd.print(F("-"));
      lcd.print((int)hMax);
      lcd.print(F("% M:"));
      lcd.print(BUF_SIZE);
      break;
  }
}

// ===== BOTÕES =====
void verificarBotoes() {
  unsigned long agora = millis();
  if (agora - tBotao < 300) return;
  
  if (digitalRead(PIN_BTN_MENU) == LOW) {
    tela = (tela + 1) % 4;
    beep(1, 50);
    tBotao = agora;
  }
  
  if (digitalRead(PIN_BTN_CALIB) == LOW) {
    economia = 0;
    alertas = 0;
    idxBuf = 0;
    numLeit = 0;
    beep(2, 100);
    lcd.clear();
    lcd.print(F("Reset OK!"));
    delay(1000);
    tBotao = agora;
  }
}

// ===== AUXILIARES =====
void beep(byte n, int d) {
  for (byte i = 0; i < n; i++) {
    digitalWrite(PIN_BUZZER, HIGH);
    delay(d);
    digitalWrite(PIN_BUZZER, LOW);
    delay(d);
  }
}

void testarLEDs() {
  byte leds[] = {PIN_LED_LUZ, PIN_LED_VAZIO, PIN_LED_TEMP, PIN_LED_ECO};
  for (byte i = 0; i < 4; i++) {
    digitalWrite(leds[i], HIGH);
    delay(150);
    digitalWrite(leds[i], LOW);
  }
}