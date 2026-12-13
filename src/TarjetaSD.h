#pragma once

#include <Arduino.h>
#include <SD.h>

class TarjetaSD {
public:
    bool iniciar(); //No se inicia en el setup, solo cuando es necesario
    void listarGcodes(Stream& salida);
    bool abrir(const char* direccion);
    void cerrar();
    bool leerSiguienteLinea(char *out, size_t outSize);
    bool crear(const String direccion);
    bool escribir(const uint8_t *data, size_t dataSize);
    bool escribirLinea(const char* direccion, const char* linea);
    uint16_t obtenerPixel(const char* direccion, uint16_t ancho, uint16_t X, uint16_t Y);
    uint32_t dryRun(const char* direccion, float& Xmax, float& Ymax, float& Xmin, float& Ymin);

private:
    File _readFile;
    File _newFile;
    bool esGcode(const char* nombre);
};