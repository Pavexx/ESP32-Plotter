#include "DisplayTFT.h"
#include "Pines.h"
#include "Imagen.h"
#include "Fonts/FreeSansBold9pt7b.h"
#include "Fonts/FreeSansBold12pt7b.h"

DisplayTFT::DisplayTFT()
    : tft(TFT_CS, TFT_DC, TFT_RST) {
}

void DisplayTFT::iniciar() {
    Serial.println("Iniciando TFT...");
    tft.initR(INITR_BLACKTAB);
    tft.fillScreen(Color::Blanco);
    //tft.setRotation(1);
    tft.setTextWrap(false); //texto por defecto (se puede cambiar)
    tft.setTextSize(1);
    tft.setTextColor(Color::Azul);
    Serial.println("Display TFT Iniciado");
}
void DisplayTFT::dibujarPreview() {
    Serial.println("Dibujando...");
    uint8_t fila, columna;
    for (fila = 0; fila < alto; fila++) {
            for (columna = 0; columna < ancho; columna++) {
            tft.drawPixel(columna, fila, img[(fila*ancho)+columna]);
        }
    }
}
void DisplayTFT::dibujarUI(int8_t estado, int8_t i) {
    if (estado != _estadoAnterior) {
        tft.fillScreen(Color::Blanco);
        _estadoAnterior = estado;
    }
    switch (estado) {
    case 1:
        tft.setFont(&FreeSansBold12pt7b);
        tft.setTextColor(Color::Azul);
        tft.setCursor(26, 26);
        tft.print("Plotter");
        boton(i==0, 0);
        boton(i==1, 1);
        boton(i==2, 2);
        break;
    case 2:
        /* code */
        break;
    case 3:
        /* code */
        break;
    default:
        break;
    }
}
void DisplayTFT::boton(bool selecc, uint8_t n) {
    //tft.fillRoundRect(5, 33+i*41, 120, 40, 7, selecc ? 0xFC00 : 0xFFFF);
    if (select)
    {
        tft.fillRoundRect(5, 33+n*41, 120, 40, 7, Color::Naranja);
    } else {
        tft.drawRoundRect(5, 33, 120, 40, 7, Color::Blanco);
        tft.drawRoundRect(6, 34, 118, 38, 8, Color::Blanco);
        tft.drawRoundRect(5, 33, 120, 40, 9, Color::Blanco);
        tft.drawRoundRect(5, 33, 120, 40, 10, Color::Blanco);
    }
    
    tft.fillRoundRect(7, 35+n*41, 116, 36, 7, Color::Azul);
    tft.setFont(&FreeSansBold9pt7b);
    tft.setTextColor(selecc ? Color::Naranja : Color::Blanco);
    switch (n) {
    case 0:
        tft.setCursor(33, 58);
        tft.print("Dibujar");
        break;
    case 1:
        tft.setCursor(33, 99);
        tft.print("Manual");
        break;
    default:
        tft.setCursor(12, 140);
        tft.print("Prueba Hoja");
        break;
    }
}