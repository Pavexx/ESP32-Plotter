#include "DisplayTFT.h"
#include "Pines.h"
#include "Fonts/FreeSansBold9pt7b.h"
#include "Fonts/FreeSansBold12pt7b.h"
#include "Dibujo.h"
#include "Configuracion.h"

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
    dibujarUI(TFT_Iniciando);
}
void DisplayTFT::dibujarPreview() {
    Serial.println("Dibujando...");
    uint8_t fila, columna;
    for (fila = 0; fila < Config::Alto; fila++) {
            for (columna = 0; columna < Config::Ancho; columna++) {
            tft.drawPixel(columna, fila, obtenerPixel(columna, fila));
        }
    }
}
void DisplayTFT::dibujarUI(int8_t estado, uint32_t i, uint32_t tot, const char* msj) {
    static int p;
    uint32_t mins;
    float horas;

    if (estado != _estadoAnterior ) {
        tft.fillScreen(Color::Blanco);
    }

    switch (estado) {
    case TFT_Inicio:
        tft.setFont(&FreeSansBold12pt7b);
        tft.setTextColor(Color::Azul);
        tft.setCursor(26, 26);
        tft.print("Plotter");
        if (estado == _estadoAnterior){
            boton(true, i);
            boton(false, _valorAnterior);
            break;
        }
        boton(i==0, 0);
        boton(i==1, 1);
        boton(i==2, 2);
        break;
        
    case TFT_GCodes:
        /* code */
        break;
    
    case TFT_Preview:
        if (estado != _estadoAnterior) {
            dibujarPreview();
            break;
        }

        tft.setFont(&FreeSansBold9pt7b);
        tft.setTextColor(Color::Blanco);
        tft.setCursor(0, 0);
        tft.print("Procesando imagen, puede tardar unos minutos");
        break;

    case TFT_Calibracion:
        int8_t dy, dx;
        
        if (!posJoystick(i, tot, dx, dy)) break;

        tft.fillCircle(64, 80, 29, Color::Blanco);
        tft.fillCircle(64+dx, 80+dy, 15, Color::Azul);
        tft.drawCircle(64, 80, 20, Color::Azul);

        if (estado == _estadoAnterior) break;

        tft.setFont(&FreeSansBold9pt7b);
        tft.setTextColor(Color::Azul);
        tft.setCursor(17, 30);
        tft.print("Calibrando");
        tft.setCursor(3, 138);
        tft.print("mueva el lapiz");
        tft.setCursor(0, 155);
        tft.print("hasta el centro");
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
        mins = (millis() - _tiempoInicio)/60000;
        horas = mins/60.0f;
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

    case TFT_Parada:
        tft.setFont(&FreeSansBold9pt7b);
        tft.setTextColor(Color::Naranja);
        tft.setCursor(9, 30);
        tft.print("Deteniendo...");
        break;

    case TFT_Dryrun:
        tft.setFont(&FreeSansBold9pt7b);
        tft.setTextColor(Color::Azul);
        tft.setCursor(12, 26);
        tft.print("Procesando");
        tft.setCursor(31, 43);
        tft.print("Archivo");
        tft.setCursor(6, 80);
        tft.print("puede tardar");
        tft.setCursor(6, 98);
        tft.print("un minuto");
        tft.drawRoundRect(13, 120, 102, 25, 5, Color::Azul);
        tft.drawRoundRect(12, 119, 104, 27, 7, Color::Azul);
        break;

    case TFT_Iniciando:
        tft.setFont(&FreeSansBold9pt7b);
        tft.setTextColor(Color::Azul);
        tft.setCursor(9, 30);
        tft.print("Iniciando...");
        break;

    case TFT_ErrorSD:
        tft.setFont(&FreeSansBold12pt7b);
        tft.setTextSize(2);
        tft.setTextColor(Color::Naranja);
        tft.setCursor(52, 104);
        tft.print("!");
        tft.setTextSize(1);
        tft.setCursor(19, 30);
        tft.print("ERROR");
        tft.setCursor(27, 55);
        tft.print("de SD");
        tft.setFont(&FreeSansBold9pt7b);
        tft.setTextColor(Color::Azul);
        tft.setCursor(9, 132);
        tft.print("reinicie el ");
        tft.setCursor(9, 148);
        tft.print("plotter");

        break;
    case TFT_Info:
        tft.setFont(&FreeSansBold9pt7b);
        tft.setTextColor(Color::Azul);
        if (i == 0) {
            tft.setCursor(5, 20);
            tft.print("Access Point");
            tft.drawBitmap(14, 40, bmp_wifi, 103, 103, 0x0000);
        } else {
            tft.fillScreen(Color::Blanco);
            tft.setCursor(14, 20);
            tft.print("http://4.3.2.1");
            tft.drawBitmap(12, 40, bmp_ip, 105, 105, 0x0000);
        }
    }

    if (estado == TFT_Dibujando && i > 18) {
        _tiempoInicio = millis();
    }
    
    _estadoAnterior = estado;
    _valorAnterior = i;
}

void DisplayTFT::boton(bool selecc, uint8_t n) {
    // if (select) {
    //     tft.fillRoundRect(5, 33+n*41, 120, 40, 7, Color::Naranja);
    // } else if (n = _valorAnterior){
    //     tft.drawRoundRect(5, 33, 120, 40, 7, Color::Blanco);
    //     tft.drawRoundRect(6, 34, 118, 38, 8, Color::Blanco);
    //     tft.drawRoundRect(5, 33, 120, 40, 9, Color::Blanco);
    //     tft.drawRoundRect(5, 33, 120, 40, 10, Color::Blanco);
    // }
    
    tft.fillRoundRect(7, 35+n*41, 114, 36, 7, Color::Azul);
    tft.setFont(&FreeSansBold9pt7b);
    tft.setTextColor(selecc ? Color::Naranja : Color::Blanco);
    switch (n) {
    case 0:
        tft.setCursor(32, 58);
        tft.print("Conectar");
        break;
    case 1:
        tft.setCursor(32, 99);
        tft.print("Centrar");
        break;
    default:
        tft.setCursor(14, 140);
        tft.print("Probar hoja");
        break;
    }
}

// Mueve la posición del dibujo del joystick
// L==0, R==1 -> dx = -10, dy = 10
// L==0, R==-1 -> dx = 10, dy = -10
// L==0, R==0 -> dx = 0, dy = 0

// L==1, R==0 -> dx = 10, dy = 10
// L==1, R==1 -> dx = 0, dy = 14
// L==1, R==-1 -> dx = 14, dy = 0

// L==-1, R==-1 -> dx = 0, dy = -14
// L==-1, R==1 -> dx = -14, dy = 0
// L==-1, R==0 -> dx = -10, dy = -10
bool DisplayTFT::posJoystick(int L, int R, int8_t& dx, int8_t& dy) {

    if (_posAnterior == L+(R*10)) return false; // crea una especie de "hash" para la dirección

    if (L == 0) {
        dx = -R * 10;
        dy = R * 10;
    } 
    else if (L == 1) {
        dx = (R == 1) ? 0 : 10;
        dy = (R == -1) ? 0 : 10;
    }
    else if (L == -1) {
        dx = (R == -1) ? 0 : -10;
        dy = (R == 1) ? 0 : -10;
    }
    if (R != 0 && L != 0) {
        dx = dx * 1.4f;
        dy = dy * 1.4f;
    }
    
    _posAnterior = L+(R*10);
    return true;
}