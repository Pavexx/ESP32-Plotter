#pragma once

#include <Arduino.h>

class Joystick {
public:
    void iniciar();
    bool direccion(int8_t& lr, int8_t& ud);
    bool valoresXY(int16_t& x, int16_t& y);
    bool inputUI(bool& UD);
    bool boton1Presionado();
    bool boton1();
    bool boton2();
    void monitorear();
private:
    bool _lastBtn1;
    bool _lastBtn2;
    uint32_t _lastDir;
    inline int8_t mapearADC(int16_t value, int16_t v1, int16_t v2);
    static const int ValorCentralX = 1865;
    static const int ValorCentralY = 1850;
    static const int Tolerancia = 20;
};