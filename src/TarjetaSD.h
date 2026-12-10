#pragma once

#include <Arduino.h>
#include <SD.h>

void _recibirArchivo(AsyncWebServerRequest *request, const String &filename,
                    size_t index, uint8_t *data, size_t dataSize, bool final);

class TarjetaSD {
public:
    void iniciar();
    void listarGcodes(Stream& salida);
    bool abrir(const char* direccion);
    void cerrar();
    bool leerLinea(File &file, uint32_t linea, char *out, size_t outSize);
    bool escribirLinea(const char* direccion, const char* linea);
    bool crear(const String direccion);
    void escribirRaw(const uint8_t *data, size_t dataSize);
    void dryRun(const char* direccion);
private:
    File _readFile;
    File _newFile;
    bool esGcode(const char* nombre);
};