📌 Funcionalidades
📏 Medição de distância em tempo real
📟 Exibição no display LCD (16x2)
🔔 3 níveis de alerta com buzzer:
🟢 Área segura (sem som)
🟡 Alerta leve (beep lento)
🟠 Alerta médio (beep rápido)
🔴 Alerta máximo (sirene)
💻 Monitoramento via Serial (Arduino IDE)
🧰 Componentes Utilizados
Arduino UNO
Sensor Ultrassônico HC-SR04
Display LCD 16x2 com módulo I2C
Buzzer
Jumpers
Protoboard
🔌 Esquema de Ligação
Sensor Ultrassônico
VCC → 5V
GND → GND
TRIG → Pino 7
ECHO → Pino 8
Buzzer
Positivo → Pino 13
Negativo → GND
Display LCD I2C
VCC → 5V
GND → GND
SDA → A4
SCL → A5
⚙️ Funcionamento

O sensor envia um pulso ultrassônico e mede o tempo de retorno do eco. Com isso, calcula a distância em centímetros.

Dependendo da distância detectada, o sistema executa:

Distância	Status	Ação
> 30 cm	Área segura	Sem som
20 – 30 cm	Alerta leve	Beep lento
10 – 20 cm	Alerta médio	Beep rápido
< 10 cm	Alerta máximo	Sirene
💻 Código

O código utiliza as seguintes bibliotecas:

#include <Wire.h>
#include <Adafruit_LiquidCrystal.h>
▶️ Como usar
Monte o circuito conforme o esquema
Instale a biblioteca:
Adafruit LiquidCrystal
Conecte o Arduino ao computador
Envie o código pela Arduino IDE
Abra o Monitor Serial (9600 baud)
Observe a distância e os alertas no display
⚠️ Observações
Caso o display não funcione:
Verifique o endereço I2C
Ajuste o contraste (potenciômetro)
Certifique-se de que as conexões estão corretas
🚀 Melhorias Futuras
🔴🟡🟢 LEDs indicativos por nível
📱 Envio de alerta via Bluetooth
📊 Interface gráfica
🔊 Sons personalizados
👨‍💻 Autor

Willys Tecnologia IoT

Projeto desenvolvido para fins educacionais e portfólio na área de sistemas embarcados.

📄 Licença

Este projeto é de uso livre para estudos e melhorias.
