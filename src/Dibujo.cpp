#include "Dibujo.h"
#include "TarjetaSD.h"

TarjetaSD sd;

// MODULO DE DIBUJADO
// este modulo se encarga del algoritmo de dibujo
// también de obtener los colores a partir de los bits

uint16_t obtenerPixel(uint16_t ancho, uint16_t X, uint16_t Y) {
    return sd.obtenerPixel(direccionImagen, ancho, X, Y);
}
