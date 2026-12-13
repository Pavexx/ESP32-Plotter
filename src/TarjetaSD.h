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
    bool escribirLinea(const char* direccion, const char* linea);
    bool crearVacio(const char* direccion);
    uint32_t dryRun(const char* direccion, float& Xmax, float& Ymax, float& Xmin, float& Ymin);
private:
    File _readFile;
    bool esGcode(const char* nombre);
};