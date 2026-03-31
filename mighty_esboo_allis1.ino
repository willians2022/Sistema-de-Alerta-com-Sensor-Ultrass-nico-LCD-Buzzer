#include <Wire.h>                      // Biblioteca para comunicação I2C
#include <Adafruit_LiquidCrystal.h>    // Biblioteca do display LCD da Adafruit

Adafruit_LiquidCrystal lcd(0);         // Cria o objeto do LCD (endereço automático)

#define trigPin 7     // Define o pino TRIG do sensor ultrassônico
#define echoPin 8     // Define o pino ECHO do sensor ultrassônico
#define buzzer 13     // Define o pino do buzzer

long duracao;         // Variável para armazenar o tempo do pulso
int distancia;        // Variável para armazenar a distância em cm

void setup() {                         // Função que roda uma vez ao iniciar
  Serial.begin(9600);                 // Inicia comunicação serial (monitor)

  pinMode(trigPin, OUTPUT);           // Define TRIG como saída
  pinMode(echoPin, INPUT);            // Define ECHO como entrada
  pinMode(buzzer, OUTPUT);            // Define buzzer como saída

  lcd.begin(16, 2);                   // Inicializa o display LCD (16 colunas x 2 linhas)
  lcd.setBacklight(1);                // Liga a luz de fundo do LCD

  lcd.setCursor(0,0);                 // Posiciona cursor na linha 1 coluna 1
  lcd.print("Sistema ON");            // Mostra mensagem inicial
  delay(2000);                        // Espera 2 segundos
  lcd.clear();                        // Limpa o display
}

void loop() {                         // Função que roda em loop infinito

  digitalWrite(trigPin, LOW);         // Garante que o TRIG começa desligado
  delayMicroseconds(2);               // Pequena pausa para estabilidade

  digitalWrite(trigPin, HIGH);        // Envia pulso ultrassônico
  delayMicroseconds(10);              // Mantém o pulso por 10 microssegundos
  digitalWrite(trigPin, LOW);         // Desliga o pulso

  duracao = pulseIn(echoPin, HIGH);   // Lê o tempo que o eco levou para voltar

  distancia = duracao / 58;           // Converte o tempo em distância (cm)

  Serial.print("Distancia: ");        // Escreve texto no monitor serial
  Serial.println(distancia);          // Mostra o valor da distância

  lcd.setCursor(0,0);                 // Vai para linha 1
  lcd.print("Dist: ");                // Escreve texto
  lcd.print(distancia);               // Mostra a distância
  lcd.print(" cm   ");                // Espaços para limpar caracteres antigos

  // ALERTA 3 (muito perto)
  if (distancia > 0 && distancia < 10) {   // Se distância for menor que 10 cm

    lcd.setCursor(0,1);                   // Vai para linha 2
    lcd.print("ALERTA MAXIMO!");          // Mostra alerta máximo

    for (int f = 800; f < 1500; f += 50) { // Loop para criar efeito de sirene
      tone(buzzer, f);                    // Emite som com frequência variável
      delay(20);                          // Pequeno tempo entre sons
    }
  }

  // ALERTA 2 (distância média)
  else if (distancia >= 10 && distancia < 20) { // Entre 10 e 20 cm

    lcd.setCursor(0,1);                   // Vai para linha 2
    lcd.print("Alerta Medio ");           // Mostra alerta médio

    tone(buzzer, 1000);                   // Liga buzzer com frequência fixa
    delay(200);                           // Tempo ligado
    noTone(buzzer);                       // Desliga buzzer
    delay(200);                           // Tempo desligado
  }

  //ALERTA 1 (distância maior)
  else if (distancia >= 20 && distancia < 30) { // Entre 20 e 30 cm

    lcd.setCursor(0,1);                   // Vai para linha 2
    lcd.print("Alerta Leve  ");           // Mostra alerta leve

    tone(buzzer, 800);                    // Som mais suave
    delay(500);                           // Tempo ligado
    noTone(buzzer);                       // Desliga buzzer
    delay(500);                           // Tempo desligado
  }

  // ÁREA SEGURA
  else {                                  // Se distância maior que 30 cm ou inválida

    lcd.setCursor(0,1);                   // Vai para linha 2
    lcd.print("Area Segura  ");           // Mostra mensagem de segurança

    noTone(buzzer);                       // Garante buzzer desligado
  }
}