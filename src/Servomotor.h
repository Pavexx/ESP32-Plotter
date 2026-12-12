#pragma once

#include <ESP32Servo.h>

class Servomotor {
public:
    void iniciar();
    void probar();
    void bajarLapiz();
    void subirLapiz();

private:
    Servo servo;
    const int max = 60;
    const int min = 30;
    const bool arribaMax = true;   
    //true = maximo arriba y mínimo abajo
};