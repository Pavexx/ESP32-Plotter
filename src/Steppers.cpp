#include "Steppers.h"
#include "ConfigMovimiento.h"
#include "Cinematica.h"
#include "Pines.h"
#include "Configuracion.h"

FastAccelStepperEngine engine = FastAccelStepperEngine();
FastAccelStepper* NaxesAFAP_s[2] = {NULL};
FasNAxis<2, 32> planner(FasNAxisConfig{}, engine);

Steppers::Steppers() : stepperL(nullptr), stepperR(nullptr) {}

void Steppers::iniciar() {
    engine.init();

    stepperL = engine.stepperConnectToPin(PIN_LEFT_STEP);
    stepperR = engine.stepperConnectToPin(PIN_RIGHT_STEP);
    if (!stepperL || !stepperR) {
        Serial.println("Error connecting steppers");
        return;
    }
    stepperL->setDirectionPin(PIN_LEFT_DIR);
    stepperR->setDirectionPin(PIN_RIGHT_DIR);
    stepperL->setSpeedInHz(VelocidadMaximaPasoPSeg);
    stepperL->setAcceleration(AceleracionMaxima);
    stepperR->setSpeedInHz(VelocidadMaximaPasoPSeg);
    stepperR->setAcceleration(AceleracionMaxima);

    planner.addAxis(0, stepperL);
    planner.addAxis(1, stepperR);
    planner.setLimitsFromSteppers();

    Serial.println("Steppers and planner initialized");
}

void Steppers::controlManual(FastAccelStepper *stepper, int16_t valorJoystick) {
    int velocidad = abs(map(valorJoystick, -254, 254, -800, 800));
    stepper->setSpeedInHz(velocidad);
    if (valorJoystick > 0) {
    stepper->runForward();   // Positive = forward
    } else if (valorJoystick < 0) {
    stepper->runBackward();   // Negative = backward
    } else {
    stepper->forceStop();     // Zero = stop
    }
}

void Steppers::cero() {
    int32_t origen[2] = {0, 0};
    planner.setCurrentPosition(origen);
}

void Steppers::detener() {
    planner.emergencyStop();
}

//https://github.com/gin66/FastAccelStepper/blob/master/examples/NaxesAFAP/NaxesAFAP.ino
bool Steppers::sumarPlaner(int32_t* objetivo, uint16_t& in, uint16_t total) {
    if (in < total) {
        if (planner.addWaypoint(objetivo)) {
            Serial.println("yendo a l:"+String(objetivo[0])+" r:"+String(objetivo[1])+" | paso "+String(in));
            in++;    //si el planner acepta nuevo punto pasa al siguiente
            if (in >= total) {
            planner.endPath();
            }
        }
    }
    pumpear();
    return (!planner.isBusy() && in >= total);   //true si el planner terminó
}

bool Steppers::sumarPlaner(int32_t* objetivo) {
    pumpear();

    // Serial.print("bloques: ");
    // Serial.println(_bloques);

    if (_terminado) {
        planner.syncFromSteppers();
        _terminado = false;
        _bloques = 0;
    }

    uint8_t lastCont = planner.block_count();
    uint32_t lastContT = millis();

    while (!planner.addWaypoint(objetivo)) {
        
        if (pumpear() == PumpStatus::Error  || planner.isFaulted()) {
            Serial.print("# ERROR");
            return false;
        }

        uint8_t C = planner.block_count();

        if (C != lastCont) {          // the queue is moving, so reset the watchdog
            lastCont = C;
            lastContT = millis();
        }

        if (millis() - lastContT > 2000) {
            Serial.println("# timeout: sin progreso en la cola");
            return false;
        }
    }

    _bloques++;
    return true;
}

PumpStatus Steppers::pumpear() {
    static uint32_t lastTick = 0;
    uint32_t now = micros();
    uint32_t gap = now - lastTick;
    if (gap > _maxGapUs) _maxGapUs = gap;
    lastTick = now;
    return planner.pump();
}

void Steppers::terminarTrazo() {
    Serial.println("banca que termine");

    if (_terminado) return;

    _terminado = true;
    if (_bloques == 0) return;   // nothing was queued, so nothing to end

    planner.endPath();
    _bloques = 0;
    uint32_t start = millis();

    while (millis() - start < 30000) {
        PumpStatus estado = pumpear();
        if (estado == PumpStatus::Idle && !planner.isBusy()) {
            Serial.println("TRAZO FINALIZADO");
            return;
        }
        if (estado == PumpStatus::Stopped) {
            Serial.println("TRAZO DETENIDO");
            return;
        }
        if (estado == PumpStatus::Error) {
            Serial.println("TRAZO CON ERROR");   
            break;
        }
        if (estado == PumpStatus::Underrun) {
            Serial.println("TRAZO UNDERRUN");
            Serial.print("MAX PUMP TIME: ");
            Serial.println(_maxGapUs);
            _maxGapUs = 0;
            break;
        }
    }

    Serial.println("timeout o error");
    Serial.print("bloques: ");
    Serial.println(_bloques);
    
    planner.emergencyStop();               // timeout: stop everything, then re-syn
    uint32_t t = millis();
    while (planner.isBusy() && millis() - t < 1000) {
        pumpear();
    }
    planner.syncFromSteppers();
    _terminado = false;
}

// https://github.com/gin66/FastAccelStepper#multi-axis-planner-fasnaxis
void Steppers::dibujarPrueba() {
    const float trazo[][2] = {{-Config::Ancho_Hoja/2, 0}, {-Config::Ancho_Hoja/2, -Config::Alto_Hoja}, {Config::Ancho_Hoja/2, -Config::Alto_Hoja}, {Config::Ancho_Hoja/2, 0}, {0, 0}};
    int32_t lr[2];
    uint8_t i = 0;
    while (i <= 5) {
        XYaPasos(trazo[i][0], trazo[i][1], lr[0], lr[1]);
        pumpear();
        if (sumarPlaner(lr)) {
            i++;
        }
    }
    terminarTrazo();
}