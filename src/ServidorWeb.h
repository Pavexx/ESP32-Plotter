#pragma once

#include <WiFi.h>
#include <Arduino.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <DNSServer.h>
#include <LittleFS.h>

void _recibirArchivo(AsyncWebServerRequest *request, const String &filename,
                    size_t index, uint8_t *data, size_t dataSize, bool final);

namespace Archivo {
    extern bool gCode;
    extern bool imagen;
    extern String direccionGcode;

    void reset();
}

class ServidorWeb {
public:
    void iniciar();
    void crearAP();
    void crearServidorDNS();
    void actualizar();
private:
    AsyncWebServer server{80};
    DNSServer ServidorDNS;
};