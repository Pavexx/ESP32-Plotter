#pragma once

#include <Arduino.h>

class App {
public:
    void iniciar();
    void ciclo();
    void calibrar();
    void dibujarGcode(const char* direccion);
    void ejecutarComando(char* comando);
    void ajustarEscala(const char* direccion);
    bool revisarParada();
    void dibujarImagen();
private:
    int8_t _estado = 0;
    bool _parada = false;
    uint32_t _lineas = 1;
    uint32_t _i = 0;
    uint8_t _ui = 0;
    bool _sd = false;
};