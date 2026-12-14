#pragma once

#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>

enum EstadoTFT {
    TFT_Inicio      = 0,
    TFT_GCodes      = 1,
    TFT_Preview     = 2,
    TFT_Calibracion = 3,
    TFT_Dibujando   = 4,
    TFT_Pausado     = 5,
    TFT_Terminado   = 6,
    TFT_Parada      = 7,
    TFT_Dryrun      = 8,
    TFT_Iniciando   = 9,
    TFT_ErrorSD     = 10,
    TFT_Info        = 11
    
};

namespace Color {
  constexpr uint16_t Azul    = 0x0014;
  constexpr uint16_t Blanco  = 0xFFFF;
  constexpr uint16_t Naranja = 0xFC00;
}

class DisplayTFT {
public:
    DisplayTFT();
    void iniciar();
    void dibujarUI(int8_t estado, uint32_t i = 0, uint32_t tot = 1, const char* msj = {});
    void dibujarPreview();

private:
    void boton(bool selecc, uint8_t i);
    bool posJoystick(int L, int R, int8_t& dx, int8_t& dy);
    Adafruit_ST7735 tft;
    const uint8_t alto = 160;
    const uint8_t ancho = 128;
    int8_t _estadoAnterior = 0;
    uint32_t _valorAnterior = 0;
    uint32_t _tiempoInicio = 0;
    int8_t _posAnterior = -100; //valor arbitrario al que no llega el "hash"
};