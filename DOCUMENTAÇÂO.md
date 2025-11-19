# 📘 Documentação Técnica Completa
## GreenShift PRO - Monitor Inteligente de Eficiência Energética

**Versão:** 2.1  
**Data:** Novembro 2025  
**Equipe:** Gustavo Hiruo RM: 567625, Gabriel Amparo RM:568274 e Enrico RM:566824 
**Instituição:** FIAP - Global Solution 2025

## 1. Visão Geral do Sistema

### 1.1 Objetivo

O GreenShift PRO é um sistema embarcado de monitoramento ambiental projetado para reduzir desperdício energético em micro-escritórios através de **Edge Computing**, processando dados localmente sem dependência de internet.

### 1.2 Princípios de Design

- **Autonomia**: Operação 100% offline
- **Eficiência**: Uso otimizado de recursos computacionais limitados
- **Robustez**: Tratamento de falhas e validação de dados
- **Usabilidade**: Interface clara e intuitiva
- **Escalabilidade**: Arquitetura modular para futuras expansões

### 1.3 Requisitos do Sistema

#### Requisitos Funcionais

| ID | Requisito | Prioridade |
|----|-----------|------------|
| RF01 | Monitorar temperatura ambiente (±0.5°C) | Alta |
| RF02 | Monitorar umidade relativa (±2%) | Alta |
| RF03 | Detectar luminosidade ambiente | Alta |
| RF04 | Detectar presença humana | Alta |
| RF05 | Calcular economia energética | Média |
| RF06 | Exibir dados em display LCD | Alta |
| RF07 | Emitir alertas visuais (LEDs) | Alta |
| RF08 | Emitir alertas sonoros (buzzer) | Média |
| RF09 | Registrar logs via Serial | Baixa |

#### Requisitos Não-Funcionais

| ID | Requisito | Especificação |
|----|-----------|---------------|
| RNF01 | Tempo de resposta | < 2 segundos |
| RNF02 | Disponibilidade | 99.5% (falhas tratadas) |
| RNF03 | Consumo energético | < 500mA @ 5V |
| RNF04 | Uso de RAM | < 75% (1536/2048 bytes) |
| RNF05 | Uso de Flash | < 90% (29KB/32KB) |
| RNF06 | Estabilidade de dados | Sem oscilações > 1°C |

---

## 2. Especificações Técnicas

### 2.1 Hardware

#### Microcontrolador

```
Modelo: Arduino UNO R3
Processador: ATmega328P
Clock: 16 MHz
Arquitetura: AVR 8-bit
Flash: 32 KB (0.5KB para bootloader)
SRAM: 2 KB
EEPROM: 1 KB
Tensão operação: 5V
Corrente por pino I/O: 20mA (máx 40mA)
```

#### Sensores

**DHT22 (AM2302)**
```
Tipo: Temperatura + Umidade
Interface: Single-Wire (protocolo proprietário)
Temperatura:
  - Range: -40°C a 80°C
  - Precisão: ±0.5°C
  - Resolução: 0.1°C
Umidade:
  - Range: 0-100% RH
  - Precisão: ±2% RH
  - Resolução: 0.1%
Taxa atualização: 0.5 Hz (uma leitura a cada 2s)
Tensão: 3.3-5V DC
Corrente: 1-1.5mA
```

**PIR HC-SR501**
```
Tipo: Passivo Infravermelho
Alcance: 3-7 metros (ajustável)
Ângulo: 120°
Delay: 5-200s (ajustável por potenciômetro)
Bloqueio: Single/Repeat (jumper)
Tensão: 4.5-20V DC
Corrente: < 50µA (standby), < 1mA (ativo)
Saída: 3.3V (HIGH) / 0V (LOW)
```

**LDR (Fotoresistor)**
```
Tipo: Resistor Dependente de Luz
Material: Sulfeto de Cádmio (CdS)
Resistência escuro: ~1MΩ
Resistência luz: ~1-10kΩ
Espectro: 540nm (pico sensibilidade)
Tempo resposta: 20-30ms (luz→escuro)
```

#### Atuadores

**LEDs 5mm**
```
Tensão direta: 2.0-3.3V
Corrente nominal: 20mA
Resistor limitador: 220Ω
Cores utilizadas: Verde, Vermelho, Azul, Amarelo
```

**Buzzer Ativo 5V**
```
Tipo: Piezo ativo
Frequência: ~2.5kHz
Tensão: 5V DC
Corrente: 20-30mA
SPL: ~85dB @ 10cm
```

**Display LCD 1602 I2C**
```
Tamanho: 16 colunas x 2 linhas
Interface: I2C (PCF8574T)
Endereço I2C: 0x27 (padrão)
Backlight: LED azul
Contraste: Ajustável via potenciômetro
Tensão: 5V DC
```

### 2.2 Software

#### Ambiente de Desenvolvimento

```
IDE: Arduino IDE 2.x
Linguagem: C++ (Arduino)
Compilador: AVR-GCC 7.3.0
Bootloader: Optiboot
Upload: AVR109 Protocol
Taxa Serial: 115200 bps
```

#### Bibliotecas

```cpp
// Bibliotecas utilizadas
#include <Wire.h>              // v1.0 (nativa Arduino)
#include <LiquidCrystal_I2C.h> // v1.1.2
#include <DHT.h>               // v1.4.4 (Adafruit)
```

---

## 3. Arquitetura de Hardware

### 3.1 Diagrama de Blocos

```
┌─────────────────────────────────────────────────────┐
│                  ALIMENTAÇÃO 5V                     │
└──────────┬──────────────────────────────────────────┘
           │
           ├──────→ Arduino UNO (ATmega328P)
           │          ↓
           │          ├─→ Digital I/O (D0-D13)
           │          ├─→ Analog Input (A0-A5)
           │          ├─→ PWM (D3,D5,D6,D9,D10,D11)
           │          ├─→ I2C (A4-SDA, A5-SCL)
           │          └─→ Serial (D0-RX, D1-TX)
           │
           ├──────→ DHT22 (D5 + Pull-up 10kΩ)
           ├──────→ PIR HC-SR501 (D2)
           ├──────→ LDR + 10kΩ (A0 - divisor tensão)
           ├──────→ LCD 1602 I2C (A4-SDA, A5-SCL)
           ├──────→ LEDs + 220Ω (D6, D7, D8, D9)
           └──────→ Buzzer (D10)
```

### 3.2 Esquema Elétrico Detalhado

#### Conexão DHT22
```
DHT22          Arduino UNO
┌─────┐        ┌─────────┐
│  1  │───────→│   5V    │  (VCC)
│  2  │───┬───→│   D5    │  (DATA)
│  3  │   │    │         │  (NC - não conectar)
│  4  │───┼───→│   GND   │  (GND)
└─────┘   │    └─────────┘
          │
        [10kΩ]  ← Pull-up resistor
          │
          └────→ 5V

Nota: Resistor de 10kΩ entre DATA e VCC é OBRIGATÓRIO
```

#### Conexão LDR (Divisor de Tensão)
```
        5V
         │
         ▼
      [LDR]  ← Resistência varia com luz
         │
         ├────→ A0 (Arduino)
         │
       [10kΩ] ← Resistor fixo
         │
         ▼
        GND

Tensão em A0 = 5V × (10kΩ / (R_LDR + 10kΩ))

Escuro: R_LDR ≈ 1MΩ  → V_A0 ≈ 0.05V  → ADC ≈ 10
Claro:  R_LDR ≈ 1kΩ  → V_A0 ≈ 4.54V  → ADC ≈ 930
```

#### Conexão PIR
```
PIR HC-SR501    Arduino UNO
┌──────────┐    ┌─────────┐
│   VCC    │───→│   5V    │
│   OUT    │───→│   D2    │
│   GND    │───→│   GND   │
└──────────┘    └─────────┘

Saída:
  HIGH (3.3V) = Movimento detectado
  LOW  (0V)   = Sem movimento
```

#### Conexão LEDs
```
Arduino  Resistor   LED      GND
┌─────┐           ┌───┐
│ D6  │───[220Ω]──│►│──────→ GND  (Verde)
│ D7  │───[220Ω]──│►│──────→ GND  (Vermelho)
│ D8  │───[220Ω]──│►│──────→ GND  (Azul)
│ D9  │───[220Ω]──│►│──────→ GND  (Amarelo)
└─────┘           └───┘

Cálculo do resistor:
R = (V_arduino - V_led) / I_led
R = (5V - 2V) / 0.020A = 150Ω
Usamos 220Ω por segurança (mais comum)
```

#### Conexão LCD I2C
```
LCD I2C       Arduino UNO
┌─────────┐   ┌─────────┐
│  GND    │──→│  GND    │
│  VCC    │──→│  5V     │
│  SDA    │──→│  A4     │
│  SCL    │──→│  A5     │
└─────────┘   └─────────┘

Endereço I2C: 0x27 (padrão)
Protocolo: I2C 100kHz
```

### 3.3 Consumo Energético

| Componente | Corrente Típica | Corrente Pico |
|------------|----------------|---------------|
| Arduino UNO | 50mA | 200mA |
| DHT22 | 1.5mA | 2.5mA |
| PIR HC-SR501 | 0.05mA | 1mA |
| LDR | 0.5mA | 0.5mA |
| LCD I2C | 20mA | 80mA |
| 4x LEDs | 80mA | 80mA |
| Buzzer | 0mA (off) | 30mA |
| **TOTAL** | **~152mA** | **~394mA** |

**Fonte de alimentação recomendada:** 5V @ 500mA (2.5W)

---

## 4. Arquitetura de Software

### 4.1 Estrutura do Código

```cpp
// Organização modular
┌────────────────────────────────────┐
│         greenshift_pro.ino         │
├────────────────────────────────────┤
│                                    │
│  [CONFIGURAÇÕES]                   │
│  • Defines de pinos                │
│  • Constantes globais              │
│  • Limites ajustáveis              │
│                                    │
│  [VARIÁVEIS GLOBAIS]               │
│  • Estados do sistema              │
│  • Buffers de média móvel          │
│  • Contadores e flags              │
│                                    │
│  [FUNÇÕES PRINCIPAIS]              │
│  • setup()                         │
│  • loop()                          │
│                                    │
│  [FUNÇÕES DE LEITURA]              │
│  • lerDHT()                        │
│                                    │
│  [FUNÇÕES DE PROCESSAMENTO]        │
│  • processarLuz()                  │
│  • processarConforto()             │
│  • processarOcupacao()             │
│  • calcularEconomia()              │
│                                    │
│  [FUNÇÕES DE SAÍDA]                │
│  • atualizarDisplay()              │
│  • verificarBotoes()               │
│  • beep()                          │
│  • testarLEDs()                    │
│                                    │
└────────────────────────────────────┘
```

### 4.2 Máquina de Estados

```
┌─────────────┐
│   INICIO    │
└──────┬──────┘
       │
       ▼
┌─────────────────┐
│ INICIALIZANDO   │
│ • Testa hardware│
│ • Calibra LCD   │
│ • Init buffers  │
└────────┬────────┘
         │
         ▼
┌─────────────────┐
│  CALIBRANDO     │◄────┐
│ (10 leituras)   │     │
│ Buffer < 10     │     │
└────────┬────────┘     │
         │              │
         ▼              │
┌─────────────────┐     │
│   OPERACIONAL   │     │
│ • Lê sensores   │     │
│ • Processa      │     │
│ • Atualiza UI   │     │
└────────┬────────┘     │
         │              │
         ├─→ Botão RESET┘
         │
         ▼
┌─────────────────┐
│     ERRO        │
│ • Falha DHT22   │
│ • Modo degradado│
│ • Auto-recovery │
└─────────────────┘
```

### 4.3 Fluxograma Principal (loop)

```
START loop()
    │
    ▼
┌──────────────────┐
│ Tempo >= 2000ms? │─NO─┐
└────┬─────────────┘    │
     YES                │
     │                  │
     ▼                  │
┌──────────────────┐    │
│  Ler Sensores    │    │
│  • LDR           │    │
│  • DHT22         │    │
│  • PIR           │    │
└────┬─────────────┘    │
     │                  │
     ▼                  │
┌──────────────────┐    │
│   DHT22 OK?      │    │
└────┬─────────────┘    │
     │                  │
   YES│    NO           │
     │    │             │
     │    ▼             │
     │  Incrementa      │
     │  falhas          │
     │    │             │
     ▼    │             │
┌──────────┴──────┐     │
│  Processar      │     │
│  • Luz          │     │
│  • Conforto     │     │
│  • Ocupação     │     │
│  • Economia     │     │
└────┬────────────┘     │
     │                  │
     ▼                  │
┌──────────────────┐    │
│ Atualizar Display│    │
└────┬─────────────┘    │
     │                  │
     ▼                  │
┌──────────────────┐    │
│  Verificar       │    │
│  Botões          │    │
└────┬─────────────┘    │
     │                  │
     └──────────────────┘
     │
     ▼
  END loop()
```

---

## 5. Sensores e Componentes

### 5.1 DHT22 - Sensor de Temperatura e Umidade

#### Princípio de Funcionamento

O DHT22 utiliza:
- **Termistor NTC** para temperatura
- **Sensor capacitivo** para umidade
- **MCU interno** para conversão A/D e comunicação

#### Protocolo de Comunicação

```
Single-Wire Protocol (propriedade Aosong)

Sequência de inicialização:
1. Host envia START (LOW por 1-10ms)
2. DHT responde ACK (LOW por 80µs, HIGH por 80µs)
3. DHT envia 40 bits de dados
4. DHT vai para standby

Formato dos dados (40 bits = 5 bytes):
┌─────────┬─────────┬─────────┬─────────┬──────────┐
│ Umid_H  │ Umid_L  │ Temp_H  │ Temp_L  │ Checksum │
└─────────┴─────────┴─────────┴─────────┴──────────┘

Checksum = (Umid_H + Umid_L + Temp_H + Temp_L) & 0xFF
```

#### Código de Leitura (biblioteca DHT)

```cpp
bool lerDHT() {
  float h = dht.readHumidity();    // Lê umidade
  float t = dht.readTemperature(); // Lê temperatura
  
  // Validação
  if (isnan(h) || isnan(t)) {
    return false; // Erro de leitura
  }
  
  // Range válido do sensor
  if (t < -40.0 || t > 80.0) return false;
  if (h < 0.0 || h > 100.0) return false;
  
  // Armazena no buffer de média móvel
  bufferTemp[idxBuf] = t;
  bufferUmid[idxBuf] = h;
  
  // Calcula média
  // ... (ver seção 7.1)
  
  return true;
}
```

### 5.2 PIR HC-SR501 - Sensor de Movimento

#### Princípio de Funcionamento

1. **Detector PIR** (Piroelétrico) detecta radiação infravermelha (calor)
2. **Lente Fresnel** divide campo de visão em zonas
3. **Amplificador** + **Comparador** geram sinal digital
4. **Circuito de temporização** (ajustável) mantém saída HIGH

#### Configurações de Hardware

```
Potenciômetros:
  • Sx: Sensibilidade (3-7m)
  • Tx: Tempo de delay (5-200s)

Jumper de modo:
  • H (Repeatable): Retriggering ativado
  • L (Non-repeatable): Single trigger
```

#### Código de Leitura

```cpp
void processarOcupacao(bool presenca) {
  if (presenca) {
    // Movimento detectado
    ocupada = true;
    tVazio = 0;
    digitalWrite(PIN_LED_VAZIO, LOW);
  } else {
    // Sem movimento
    if (ocupada) {
      // Transição: ocupada → vazia
      tVazio = millis();  // Marca timestamp
      alertas++;
      beep(3, 100);       // Alerta sonoro
    }
    ocupada = false;
    digitalWrite(PIN_LED_VAZIO, HIGH);
    
    // Pisca LED se vazio por > 5min
    if (millis() - tVazio > 300000) {
      digitalWrite(PIN_LED_VAZIO, (millis() / 500) % 2);
    }
  }
}
```

### 5.3 LDR - Fotoresistor

#### Princípio de Funcionamento

```
Material semicondutor (CdS) altera resistência com luz:

Escuro: Elétrons presos   → Alta resistência (~1MΩ)
Claro:  Fótons liberam e⁻ → Baixa resistência (~1kΩ)
```

#### Circuito Divisor de Tensão

```
V_out = V_in × (R2 / (R1 + R2))

Onde:
  V_in = 5V
  R1 = LDR (variável)
  R2 = 10kΩ (fixo)
  V_out = A0

ADC (10 bits): 0-1023
Conversão: ADC_value = (V_out / 5V) × 1023
```

#### Código de Leitura

```cpp
void processarLuz(int valorADC) {
  // valorADC: 0 (escuro) a 1023 (muito claro)
  
  if (valorADC < limLuzClr) {  // < 300 = claro
    luzOK = true;
    digitalWrite(PIN_LED_LUZ, HIGH);
    
    if (!ocupada) {
      digitalWrite(PIN_LED_ECO, HIGH); // Economia ativa
    }
  } else if (valorADC > limLuzEsc) {  // > 600 = escuro
    luzOK = false;
    digitalWrite(PIN_LED_LUZ, LOW);
    digitalWrite(PIN_LED_ECO, LOW);
  }
  // Zona intermediária: mantém estado anterior
}
```

### 5.4 Display LCD 1602 I2C

#### Protocolo I2C

```
Endereço: 0x27 (7 bits)
Clock: 100 kHz (standard mode)
Pinos: SDA (A4), SCL (A5)

Expansor I2C: PCF8574T
  • Converte I2C → Parallel (8 bits)
  • Controla: RS, RW, E, D4-D7, Backlight
```

#### Comandos Básicos

```cpp
// Inicialização
lcd.init();        // Configura comunicação I2C
lcd.backlight();   // Liga backlight

// Escrita
lcd.clear();              // Limpa tela
lcd.setCursor(col, row);  // Posiciona cursor (0-15, 0-1)
lcd.print("Texto");       // Escreve texto
lcd.print(valor, casas);  // Escreve número

// Caracteres especiais
lcd.write(byte(0xDF));    // ° (grau)
```

---

## 6. Fluxo de Dados

### 6.1 Pipeline de Processamento

```
┌──────────────┐
│   SENSORES   │
└──────┬───────┘
       │
       ▼ Aquisição (a cada 2s)
┌──────────────────────────────┐
│ LDR → ADC (10-bit)           │
│ DHT22 → Single-Wire Protocol │
│ PIR → Digital Read           │
└──────┬───────────────────────┘
       │
       ▼ Validação
┌──────────────────────────────┐
│ • Range check                │
│ • NaN detection              │
│ • Timeout handling           │
└──────┬───────────────────────┘
       │
       ▼ Filtragem
┌──────────────────────────────┐
│ Média Móvel (10 amostras)    │
│ • Buffer circular            │
│ • Suavização temporal        │
└──────┬───────────────────────┘
       │
       ▼ Processamento
┌──────────────────────────────┐
│ • Cálculo índice de calor    │
│ • Detecção de desperdícios   │
│ • Estimativa de economia     │
└──────┬───────────────────────┘
       │
       ▼ Decisão
┌──────────────────────────────┐
│ • Ativar/desativar LEDs      │
│ • Emitir alertas sonoros     │
│ • Atualizar display          │
└──────┬───────────────────────┘
       │
       ▼ Saída
┌──────────────────────────────┐
│ • Display LCD (4 telas)      │
│ • LEDs indicadores           │
│ • Buzzer (eventos)           │
│ • Serial Monitor (debug)     │
└──────────────────────────────┘
```

### 6.2 Latência do Sistema

| Operação | Tempo Típico | Tempo Máximo |
|----------|--------------|--------------|
| Leitura LDR | 0.1ms | 0.2ms |
| Leitura DHT22 | 20ms | 30ms |
| Leitura PIR | 0.01ms | 0.02ms |
| Cálculo média móvel | 0.5ms | 1ms |
| Atualização LCD | 50ms | 100ms |
| **Total (1 ciclo)** | **~71ms** | **~131ms** |

**Taxa de atualização**: 0.5 Hz (uma vez a cada 2 segundos)

---

## 7. Algoritmos Implementados

### 7.1 Média Móvel (Moving Average)

#### Objetivo
Eliminar ruído e estabilizar leituras dos sensores.

#### Implementação

```cpp
// Buffer circular de tamanho fixo
#define BUF_SIZE 10
float bufT[BUF_SIZE];  // Temperatura
float bufH[BUF_SIZE];  // Umidade
byte idxBuf = 0;       // Índice atual
byte numLeit = 0;      // Leituras acumuladas

// Adiciona nova leitura
bufT[idxBuf] = novaTemp;
bufH[idxBuf] = novaUmid;
idxBuf = (idxBuf + 1) % BUF_SIZE;  // Circular
if (numLeit < BUF_SIZE) numLeit++;

// Calcula média
float somaT = 0, somaH = 0;
for (byte i = 0; i < numLeit; i++) {
  somaT += bufT[i];
  somaH += bufH[i];
}
temp = somaT / numLeit;
umid = somaH / numLeit;
```

#### Análise de Desempenho

```
Complexidade temporal: O(n) onde n = BUF_SIZE
Complexidade espacial: O(n)

Tamanho buffer: 10 amostras
Memória usada: 10 × 4 bytes × 2 buffers = 80 bytes

Tempo de estabilização: 10 × 2s = 20 segundos
```

#### Resposta ao Degrau

```
Entrada: Mudança instantânea 20°C → 25°C

Saída (média):
t=0s:  20.0°C
t=2s:  20.5°C  (1 amostra nova)
t=4s:  21.0°C  (2 amostras novas)
t=6s:  21.5°C
...
t=20s: 25.0°C  (totalmente estabilizado)
```

### 7.2 Índice de Conforto Térmico (Heat Index)

#### Fórmula Simplificada

```cpp
if (temp >= 27.0) {
  // Fórmula de Rothfusz (simplificada)
  indice = temp + (0.1 * umid);
} else {
  // Abaixo de 27°C, temperatura = sensação
  indice = temp;
}
```

#### Tabela de Referência

| Índice | Sensação | Ação Recomendada |
|--------|----------|------------------|
| < 27°C | Confortável | Nenhuma |
| 27-32°C | Cautela | Hidratação |
| 32-41°C | Extrema cautela | Reduzir atividade |
| > 41°C | Perigo | Evitar exposição |

### 7.3 Cálculo de Economia Energética

#### Modelo Matemático

```cpp
float economiaPorHora = 0.0;

// 1. Iluminação
if (luzOK && ocupada) {
  economiaPorHora += 0.15;  // R$ 0.15/h
  // Estimativa: Lâmpada 60W economizada
  // 0.060 kW