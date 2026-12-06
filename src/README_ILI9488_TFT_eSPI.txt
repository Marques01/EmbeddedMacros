PROJETO ESP32 + ILI9488 (SPI) + TFT_eSPI
========================================

Este projeto foi migrado da biblioteca Adafruit_ILI9341 para TFT_eSPI.
A interface foi reorganizada para a tela em paisagem, 480x320.

1) BIBLIOTECA
Instale a biblioteca "TFT_eSPI" pelo Library Manager da Arduino IDE.

2) CONFIGURAÇÃO DA TFT_eSPI
A TFT_eSPI usa um arquivo de configuração próprio na pasta da biblioteca.
No User_Setup.h (ou no setup selecionado pelo User_Setup_Select.h), configure:

    #define ILI9488_DRIVER
    #define TFT_MISO 19
    #define TFT_MOSI 23
    #define TFT_SCLK 18
    #define TFT_CS   15
    #define TFT_DC    2
    #define TFT_RST   4

Garanta que apenas o driver ILI9488 esteja habilitado (não ILI9341).
Para começar com estabilidade em SPI, use uma frequência moderada, por exemplo:

    #define SPI_FREQUENCY  27000000

Se o seu módulo tiver limitações de frequência, reduza para 20000000.

3) ORIENTAÇÃO E RESOLUÇÃO
O código chama tft.setRotation(3), esperando 480x320 em paisagem.
A própria TFT_eSPI inicializa o ILI9488 conforme a configuração acima.

4) BACKGROUND
O arquivo original é 240x320 RGB565. Para preencher 480x320 sem alocar um
bitmap gigante em RAM, o código duplica cada pixel horizontalmente, linha a linha.
Isso mantém a altura e preenche a largura; estrelas/elementos ficam mais largos.

5) PINO AUXILIAR
GPIO 26 continua configurado como entrada com pull-up, como no projeto original.

OBSERVAÇÃO
Não foi possível compilar/validar eletricamente nesta sessão, pois isso depende
 da instalação local do Arduino/ESP32 e da configuração real da sua TFT_eSPI.
Se a tela ficar branca, confira primeiro o driver, os pinos e a frequência no
User_Setup da TFT_eSPI.
