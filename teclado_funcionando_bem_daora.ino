/**
 * @file teclado_funcionando_bem_daora.ino
 * @brief Transforma dois joysticks e um encoder em comandos de teclado e mídia via Bluetooth Low Energy.
 *
 * Projeto: Teclado BLE com Dois Joysticks e Encoder
 * Hardware alvo: ESP32
 * Autor/Mantenedor do portfólio: Lizardino1
 * Nota: Credenciais e identificadores sensíveis devem permanecer fora do controle de versão.
 */

#include <ESP32Encoder.h>
#include <SimpleRotary.h>
#include <BleKeyboard.h>


// Configuração do Encoder Rotativo
#define ROTARY_ENCODER_CLK 13  // Pino do CLK
#define ROTARY_ENCODER_DT  27  // Pino do DT
#define ROTARY_ENCODER_SW  14  // Pino do botão

ESP32Encoder encoder;
SimpleRotary rotary(ROTARY_ENCODER_CLK, ROTARY_ENCODER_DT, ROTARY_ENCODER_SW);

// Configuração dos Joysticks
const int xPin1 = 34; // Joystick 1: eixo X
const int yPin1 = 35; // Joystick 1: eixo Y
const int swPin1 = 25; // Joystick 1: botão

const int xPin2 = 32; // Joystick 2: eixo X
const int yPin2 = 33; // Joystick 2: eixo Y
const int swPin2 = 26; // Joystick 2: botão

bool flagX1 = false, flagY1 = false, flagDiag1 = false;
bool flagX2 = false, flagY2 = false, flagDiag2 = false;

// Objeto para teclado BLE
BleKeyboard bleKeyboard;

void setup() {
  Serial.begin(115200);

  // Configuração do encoder rotativo com ESP32Encoder
  ESP32Encoder::useInternalWeakPullResistors = puType::up; // Habilitar resistores pull-up internos
  encoder.attachSingleEdge(ROTARY_ENCODER_DT, ROTARY_ENCODER_CLK);
  encoder.clearCount();

  // Inicialização das flags
  flagX1 = flagY1 = flagDiag1 = false;
  flagX2 = flagY2 = flagDiag2 = false;

  // Configuração dos pinos do joystick
  pinMode(swPin1, INPUT_PULLUP);
  pinMode(swPin2, INPUT_PULLUP);

  // Inicialização do teclado BLE
  Serial.println("Inicializando BLE Keyboard...");
  bleKeyboard.begin();

  Serial.println("Sistema inicializado!");
}

void loop() {
  if (bleKeyboard.isConnected()) {


    // Atualizar e usar o valor do encoder rotativo para controle de volume
    int32_t encoderValue = encoder.getCount();
    static int32_t lastEncoderValue = 0;
    if (encoderValue > lastEncoderValue) {
      bleKeyboard.write(KEY_MEDIA_VOLUME_UP); // Aumentar volume
    } else if (encoderValue < lastEncoderValue) {
      bleKeyboard.write(KEY_MEDIA_VOLUME_DOWN); // Diminuir volume
    }
    lastEncoderValue = encoderValue;

    // Verificar se o botão do encoder foi pressionado
    bool push = rotary.push(); // Atualizar estado do botão
    if (push) {
      bleKeyboard.write(KEY_DELETE); // Enviar tecla DELETE
      Serial.println("Tecla DELETE enviada!");
    }


    // Joystick 1: Eixo X e Y + Diagonais
    int x1 = analogRead(xPin1);
    int y1 = analogRead(yPin1);

    // Diagonais para Joystick 1
    if (x1 < 1000 && y1 < 1000) {
      if (!flagDiag1) {
        bleKeyboard.press('a');
        bleKeyboard.press('w');
        flagDiag1 = true;
        Serial.println("Diagonal Superior Esquerda - Joystick 1");
      }
    } else if (x1 > 3000 && y1 < 1000) {
      if (!flagDiag1) {
        bleKeyboard.press('d');
        bleKeyboard.press('w');
        flagDiag1 = true;
        Serial.println("Diagonal Superior Direita - Joystick 1");
      }
    } else if (x1 < 1000 && y1 > 3000) {
      if (!flagDiag1) {
        bleKeyboard.press('a');
        bleKeyboard.press('s');
        flagDiag1 = true;
        Serial.println("Diagonal Inferior Esquerda - Joystick 1");
      }
    } else if (x1 > 3000 && y1 > 3000) {
      if (!flagDiag1) {
        bleKeyboard.press('d');
        bleKeyboard.press('s');
        flagDiag1 = true;
        Serial.println("Diagonal Inferior Direita - Joystick 1");
      }
    } else {
      // Caso não esteja em uma diagonal
      if (flagDiag1) {
        bleKeyboard.release('a');
        bleKeyboard.release('w');
        bleKeyboard.release('d');
        bleKeyboard.release('s');
        flagDiag1 = false;
        Serial.println("Diagonais Soltas - Joystick 1");
      }

      // Eixos normais do Joystick 1
      if (x1 < 1000 && !flagX1) {
        bleKeyboard.press('a');
        flagX1 = true;
        Serial.println("Esquerda - Joystick 1");
      } else if (x1 > 3000 && !flagX1) {
        bleKeyboard.press('d');
        flagX1 = true;
        Serial.println("Direita - Joystick 1");
      } else if (x1 > 1000 && x1 < 3000 && flagX1) {
        bleKeyboard.release('a');
        bleKeyboard.release('d');
        flagX1 = false;
      }

      if (y1 < 1000 && !flagY1) {
        bleKeyboard.press('w');
        flagY1 = true;
        Serial.println("Cima - Joystick 1");
      } else if (y1 > 3000 && !flagY1) {
        bleKeyboard.press('s');
        flagY1 = true;
        Serial.println("Baixo - Joystick 1");
      } else if (y1 > 1000 && y1 < 3000 && flagY1) {
        bleKeyboard.release('w');
        bleKeyboard.release('s');
        flagY1 = false;
      }
    }

    // Joystick 2: Eixo X e Y + Diagonais (mesma lógica do Joystick 1)
    int x2 = analogRead(xPin2);
    int y2 = analogRead(yPin2);

    if (x2 < 1000 && y2 < 1000) {
      if (!flagDiag2) {
        bleKeyboard.press(KEY_LEFT_ARROW);
        bleKeyboard.press(KEY_UP_ARROW);
        flagDiag2 = true;
        Serial.println("Diagonal Superior Esquerda - Joystick 2");
      }
    } else if (x2 > 3000 && y2 < 1000) {
      if (!flagDiag2) {
        bleKeyboard.press(KEY_RIGHT_ARROW);
        bleKeyboard.press(KEY_UP_ARROW);
        flagDiag2 = true;
        Serial.println("Diagonal Superior Direita - Joystick 2");
      }
    } else if (x2 < 1000 && y2 > 3000) {
      if (!flagDiag2) {
        bleKeyboard.press(KEY_LEFT_ARROW);
        bleKeyboard.press(KEY_DOWN_ARROW);
        flagDiag2 = true;
        Serial.println("Diagonal Inferior Esquerda - Joystick 2");
      }
    } else if (x2 > 3000 && y2 > 3000) {
      if (!flagDiag2) {
        bleKeyboard.press(KEY_RIGHT_ARROW);
        bleKeyboard.press(KEY_DOWN_ARROW);
        flagDiag2 = true;
        Serial.println("Diagonal Inferior Direita - Joystick 2");
      }
    } else {
      // Caso não esteja em uma diagonal
      if (flagDiag2) {
        bleKeyboard.release(KEY_LEFT_ARROW);
        bleKeyboard.release(KEY_UP_ARROW);
        bleKeyboard.release(KEY_RIGHT_ARROW);
        bleKeyboard.release(KEY_DOWN_ARROW);
        flagDiag2 = false;
        Serial.println("Diagonais Soltas - Joystick 2");
      }

      // Eixos normais do Joystick 2
      if (x2 < 1000 && !flagX2) {
        bleKeyboard.press(KEY_LEFT_ARROW);
        flagX2 = true;
        Serial.println("Esquerda - Joystick 2");
      } else if (x2 > 3000 && !flagX2) {
        bleKeyboard.press(KEY_RIGHT_ARROW);
        flagX2 = true;
        Serial.println("Direita - Joystick 2");
      } else if (x2 > 1000 && x2 < 3000 && flagX2) {
        bleKeyboard.release(KEY_LEFT_ARROW);
        bleKeyboard.release(KEY_RIGHT_ARROW);
        flagX2 = false;
      }

      if (y2 < 1000 && !flagY2) {
        bleKeyboard.press(KEY_UP_ARROW);
        flagY2 = true;
        Serial.println("Cima - Joystick 2");
      } else if (y2 > 3000 && !flagY2) {
        bleKeyboard.press(KEY_DOWN_ARROW);
        flagY2 = true;
        Serial.println("Baixo - Joystick 2");
      } else if (y2 > 1000 && y2 < 3000 && flagY2) {
        bleKeyboard.release(KEY_UP_ARROW);
        bleKeyboard.release(KEY_DOWN_ARROW);
        flagY2 = false;
      }
    }

  int z1 = digitalRead(swPin1);
  int z2 = digitalRead(swPin2);

  if (z1 == LOW) {
      bleKeyboard.write(' '); // Botão do Joystick 1 -> Barra de espaço
      Serial.print("botão do joystick 1");
      delay(30);
    }

  if (z2 == LOW) {
      bleKeyboard.write(KEY_RETURN); // Botão do Joystick 2 -> Enter
      Serial.print("botão do joystick 2 apertado");
      delay(30);
    }


  }
  else {
  Serial.println("Desconexão");
  delay(1000);
  }
  delay(50); // Pequeno atraso para evitar saturação
}
