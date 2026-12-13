#pragma once

#include <Arduino.h>
#include <SD.h>

class TarjetaSD {
public:
    void iniciar();
    void listarGcodes(Stream& salida);
    bool abrir(const char* direccion);
    void cerrar();
    bool leerLinea(File &file, uint32_t linea, char *out, size_t outSize);
    bool crear(const String direccion);
    bool escribir(const uint8_t *data, size_t dataSize);
    bool escribirLinea(const char* direccion, const char* linea);
    void dryRun(const char* direccion);
private:
    File _readFile;
    File _newFile;
    bool esGcode(const char* nombre);
};