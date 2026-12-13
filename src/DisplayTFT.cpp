#include "DisplayTFT.h"
#include "Pines.h"
#include "Fonts/FreeSansBold9pt7b.h"
#include "Fonts/FreeSansBold12pt7b.h"
#include "Dibujo.h"

DisplayTFT::DisplayTFT()
    : tft(TFT_CS, TFT_DC, TFT_RST) {
}

void DisplayTFT::iniciar() {
    Serial.println("Iniciando TFT...");
    tft.initR(INITR_BLACKTAB);
    tft.fillScreen(Color::Blanco);
    tft.setTextWrap(true);
    tft.setTextSize(1);
    Serial.println("Display TFT Iniciado");
    dibujarUI(TFT_Inicio);
}
void DisplayTFT::dibujarPreview() {
    Serial.println("Dibujando...");
    uint8_t fila, columna;
    for (fila = 0; fila < alto; fila++) {
            for (columna = 0; columna < ancho; columna++) {
            tft.drawPixel(columna, fila, obtenerPixel(ancho, columna, fila));
        }
    }
}
void DisplayTFT::dibujarUI(int8_t estado, uint32_t i, uint32_t tot, const char* msj) {
    static int p;

    if (estado != _estadoAnterior ) {
        tft.fillScreen(Color::Blanco);
    }

    switch (estado) {
    case TFT_Inicio:
        tft.setFont(&FreeSansBold12pt7b);
        tft.setTextColor(Color::Azul);
        tft.setCursor(26, 26);
        tft.print("Plotter");
        boton(i==0, 0);
        boton(i==1, 1);
        boton(i==2, 2);
        break;
        
    case TFT_GCodes:
        /* code */
        break;
    
    case TFT_Preview:
        dibujarPreview();
        break;

    case TFT_Calibracion:   //provisorio
        tft.setFont(&FreeSansBold9pt7b);
        tft.setTextColor(Color::Azul);
        tft.setCursor(9, 30);
        tft.print("Calibrando...");
        break;

    case TFT_Dibujando:
        p = (i * 100 / tot);
        tft.setFont(&FreeSansBold9pt7b);
        tft.setTextColor(Color::Azul);
        tft.fillRect(13, 71, 82, 13, Color::Blanco);
        tft.setCursor(13, 83);
        tft.print(i);
        tft.fillRoundRect(14, 121, p, 23, 3, Color::Naranja);
        if (p < 5) tft.drawRoundRect(12, 119, 104, 27, 7, Color::Azul);

        if (estado == _estadoAnterior && i != _valorAnterior) break;

        tft.setCursor(15, 63);
        tft.print("Linea:");
        tft.setCursor(13, 100);
        tft.print("de ");
        tft.print(tot);

        tft.setFont(&FreeSansBold12pt7b);
        tft.setCursor(4, 30);
        tft.print("Dibujando");
        
        tft.drawRoundRect(13, 120, 102, 25, 5, Color::Azul);
        tft.drawRoundRect(12, 119, 104, 27, 7, Color::Azul);
        break;
    
    case TFT_Pausado:
        p = (i * 100 / tot);
        tft.setTextColor(Color::Azul);
        tft.setFont(&FreeSansBold12pt7b);
        tft.setCursor(11, 30);
        tft.print("Pausado");
        tft.setFont(&FreeSansBold9pt7b);
        tft.setTextColor(Color::Naranja);
        tft.setCursor(8, 67);
        tft.print(msj);
        tft.fillRoundRect(14, 121, p, 23, 3, Color::Naranja);
        tft.drawRoundRect(13, 120, 102, 25, 5, Color::Azul);
        tft.drawRoundRect(12, 119, 104, 27, 7, Color::Azul);
        break;

    case TFT_Terminado: //TODO: añadir tiempo total en vez de cant de lineas
        uint32_t mins = (millis() - _tiempoInicio)/60000;
        float horas = mins/60.0f;
        tft.setTextColor(Color::Azul);
        tft.setFont(&FreeSansBold12pt7b);
        tft.setCursor(4, 30);
        tft.print("Finalizado");
        tft.setFont(&FreeSansBold9pt7b);
        tft.setCursor(4, 63);
        tft.print("Tiempo total:");
        tft.setCursor(13, 83);
        tft.print((mins > 120) ? horas : mins);
        tft.setCursor(13, 100);
        tft.print((mins > 120) ? "horas" : "minutos");
        tft.fillRoundRect(14, 121, 100, 23, 3, Color::Naranja);
        tft.drawRoundRect(13, 120, 102, 25, 5, Color::Azul);
        tft.drawRoundRect(12, 119, 104, 27, 7, Color::Azul);
        break;

    case TFT_Parada:   //provisorio
        tft.setFont(&FreeSansBold9pt7b);
        tft.setTextColor(Color::Naranja);
        tft.setCursor(9, 30);
        tft.print("Deteniendo...");
        break;
    }
    if (estado == TFT_Dibujando && i > 18) {
        _tiempoInicio = millis();
    }
    
    _estadoAnterior = estado;
    _valorAnterior = i;
}

void DisplayTFT::boton(bool selecc, uint8_t n) {
    if (select) {
        tft.fillRoundRect(5, 33+n*41, 120, 40, 7, Color::Naranja);
    } else if (n = _valorAnterior){
        tft.drawRoundRect(5, 33, 120, 40, 7, Color::Blanco);
        tft.drawRoundRect(6, 34, 118, 38, 8, Color::Blanco);
        tft.drawRoundRect(5, 33, 120, 40, 9, Color::Blanco);
        tft.drawRoundRect(5, 33, 120, 40, 10, Color::Blanco);
    }
    
    tft.fillRoundRect(7, 35+n*41, 114, 36, 7, Color::Azul);
    tft.setFont(&FreeSansBold9pt7b);
    tft.setTextColor(selecc ? Color::Naranja : Color::Blanco);
    switch (n) {
    case 0:
        tft.setCursor(33, 58);
        tft.print("Dibujar");
        break;
    case 1:
        tft.setCursor(33, 99);
        tft.print("Probar");
        break;
    default:
        tft.setCursor(12, 140);
        tft.print("Informacion");
        break;
    }
}