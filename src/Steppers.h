#pragma once

#include <Arduino.h>
#include <FastAccelStepper.h>
#include <FasNAxis.h>
#include "Joystick.h"
#include "DisplayTFT.h"

class Steppers {
public:
    Steppers(); //aca se inicia una parte
    void iniciar();
    void controlManual(FastAccelStepper *stepper, int16_t valorJoystick);
    void cero();
    void detener();
    bool sumarPlaner(int32_t* objetivo, uint16_t& i, uint16_t total);
    bool sumarPlaner(int32_t* objetivo);
    PumpStatus pumpear();
    void terminarTrazo();
    void dibujarPrueba();
    FastAccelStepper *stepperL;
    FastAccelStepper *stepperR;
private:
    bool _terminado = true;
    uint16_t _bloques = 0;
    uint32_t _maxGapUs = 0;
};