# Teclado BLE com Dois Joysticks e Encoder

Transforma dois joysticks e um encoder em comandos de teclado e mídia via Bluetooth Low Energy.

> **Hardware alvo presumido:** ESP32. A identificação foi inferida a partir das APIs, bibliotecas e pinagem usadas no código; valide a fiação antes de energizar o circuito.

## Hardware

- ESP32
- 2 joysticks analógicos com botão
- Encoder rotativo com botão

## Dependências

### Bibliotecas externas
- `ESP32Encoder.h` — ESP32Encoder
- `SimpleRotary.h` — SimpleRotary
- `BleKeyboard.h` — ESP32 BLE Keyboard (BleKeyboard)

## Como executar

1. Instale o suporte de placa para **ESP32** na Arduino IDE 2.x ou ambiente compatível.
2. Instale as bibliotecas externas listadas acima, quando houver.
3. Abra `teclado_funcionando_bem_daora.ino` na Arduino IDE.
4. Selecione a placa e a porta serial corretas.
5. Compile e faça o upload do firmware.
6. Abra o Monitor Serial em **115200 baud** para acompanhar logs e diagnóstico.

## Estrutura do projeto

- `teclado_funcionando_bem_daora.ino` — firmware principal.

## Boas práticas

- Mantenha SSIDs, senhas, tokens, chaves de API, endereços de dispositivos e endpoints privados fora do Git.
- Revise limites elétricos, níveis lógicos, alimentação e pinagem antes de conectar sensores, motores ou módulos.
- Para uso contínuo, considere mover configurações sensíveis para um arquivo local ignorado pelo Git ou para armazenamento seguro em runtime.

## Status

Código organizado para portfólio a partir de um protótipo Arduino existente. Dependências e hardware foram inferidos estaticamente; recomenda-se uma compilação e teste em bancada com o hardware real.
