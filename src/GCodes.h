#pragma once

#include <Arduino.h>
#include <GCodeParser.h>
#include "Configuracion.h"

enum Comando {
    CMD_UNKNOWN = 0,
    CMD_G0_G1   = 1,    //mover
    CMD_G28     = 2,    //ir a 0, 0
    CMD_M0      = 3,    //pausar y mostrar texto
    CMD_Subir   = 4,    //subir servo
    CMD_Bajar   = 5     //bajar texto
};

class GCodes {
public:
    int obtenerComando(char* line);
    bool obtenerXY(char* line, float& x, float& y);
    const char* obtenerTexto(char* line);
    void ajustar(float Xmax, float Ymax, float Xmin, float Ymin);

private:
    GCodeParser parser;
    // Escala y desplazamiento usado para los gcodes
    float GCODE_Escala = 1.0f;
    float GCODE_DesplazamientoX = 0.0f;
    float GCODE_DesplazamientoY = 0.0f;
    bool GCODE_InvertidoEnY = true; // si arriba es negativo
};