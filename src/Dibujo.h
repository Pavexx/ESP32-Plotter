#pragma once
#include <Arduino.h>

uint16_t obtenerPixel(uint16_t X, uint16_t Y);
bool crearGcodeImagen(const String nombre);
int obtenerTono(int x, int y);
bool escribirG1(const float x, const float y);
bool squiggleCam();

namespace textoGcode {
    constexpr char Inicio[] = 
    "; Generado con algoritmo basado en SquiggleCam y SquiggleDraw localmente"
    "\n; Plotter Vertical con ESP32 compatible con Makelangelo"
    "\n; Inicio de programa \n";
    constexpr char Centrar[] = "\nM280 P0 S90.0 T250.0\nG28 X Y";
    constexpr char Mensaje[] = "\nM0 Listo para iniciar";
    constexpr char BajarLapiz[] ="\nM280 P0 S25.0 T150.0";
    constexpr char G1A[] = "\nG1 X";
    constexpr char G1B[] = " Y";
}