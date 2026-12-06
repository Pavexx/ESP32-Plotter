#include "app.h"
#include "ServidorWeb.h"
#include "DisplayTFT.h"
#include "Joystick.h"
#include "Steppers.h"
#include "Servomotor.h"
#include "TarjetaSD.h"
#include "GCodes.h"
#include "Cinematica.h"

ServidorWeb web;
DisplayTFT tft;
Joystick jstk;
Steppers steppers;
Servomotor servo;
TarjetaSD sd;
GCodes gcode;

void App::iniciar() {
    Serial.begin(115200);
    pinMode(2, OUTPUT); //iniciar led integrado, comentar para desactivar
    web.iniciar();
    tft.iniciar();
    jstk.iniciar();
    servo.iniciar();
    steppers.iniciar();
    sd.iniciar();
    Serial.println("SETUP TERMINADO");
    _estado = 1;
    //calibrar();
    steppers.cero();
    ajustarEscala("/A4.gcode");
    dibujarGcode("/A4.gcode");
}

void App::ciclo() {
    servo.bajarLapiz();
    digitalWrite(2, LOW);
    sleep(1);
    servo.subirLapiz();
    digitalWrite(2, HIGH);
    sleep(2);

}

void App::calibrar() {
    Serial.println("Iniciando cereado");
    tft.dibujarUI(TFT_Calibracion);
    while (!jstk.boton1Presionado()) {
        jstk.monitorear();
        int16_t velL, velR;
        jstk.valoresXY(velL, velR);
        steppers.controlManual(steppers.stepperL, velL);
        steppers.controlManual(steppers.stepperR, velR);
        revisarParada();
        if (_parada) return;
        usleep(100000);
    }
    steppers.cero();
    Serial.println("calibracion terminada, activando planner");
}

void App::dibujarGcode(const char* direccion) {
    if (!sd.abrir(direccion)) {
        return;
    }
    Serial.print("Empezando a dibujar: ");
    Serial.println(direccion);

    char linea[128];
    uint32_t i = 0;
    while (sd.leerSiguienteLinea(linea, sizeof(linea))) {
        Serial.print(i++);
        Serial.print(": ");
        Serial.println(linea);
        steppers.pumpear();
        tft.dibujarUI(TFT_Dibujando, i, _lineas);
        ejecutarComando(linea);
        if (revisarParada()) return;
    }
    steppers.terminarTrazo();
    Serial.println("finalizado");
    sd.cerrar();
}

void App::ejecutarComando(char* linea) {
    float xy[2] = {0};
    int32_t lr[2] = {0};
    int16_t segmentos;
    steppers.pumpear();
    uint8_t cmd = gcode.obtenerComando(linea);

    if (cmd>2) {    //si no es un comando de movimiento espera a que termine
        steppers.terminarTrazo();
    }
    
    switch (cmd) {
        case CMD_G0_G1:
            gcode.obtenerXY(linea, xy[0], xy[1]);

            // Serial.print("Yendo a X:");
            // Serial.print(xy[0]);
            // Serial.print(" | Y:");
            // Serial.println(xy[1]);
            
            
            XYaPasos(xy[0], xy[1], lr[0], lr[1]);
            steppers.sumarPlaner(lr);

            // segmentos = CantSegmentos(xy[0], xy[1]);

            // for (int a = 1; a <= segmentos; a++) {
            //     steppers.pumpear();
            //     PasosIntermedio(a, lr[0], lr[1]);
            //     steppers.sumarPlaner(lr);
            //     if (revisarParada()) return;
            // }
            // Serial.println("- terminó");
        break;

        case CMD_G28:
            Serial.println("Yendo a home");
            servo.subirLapiz();
            steppers.sumarPlaner(lr);

        break;

        case CMD_M0:
            Serial.println("Esperando a presionar B1");
            servo.subirLapiz();
            jstk.boton1Presionado();
            // while (!jstk.boton1Presionado()) {
            //     Serial.print(".");
            //     usleep(300000);
            //     if (revisarParada()) return;
            // }
        break;

        case CMD_Subir:
            Serial.println("Subiendo Lapiz");
            servo.subirLapiz();
        break;

        case CMD_Bajar:
            Serial.println("Bajando Lapiz");
            servo.bajarLapiz();
        break;
    }
}

void App::ajustarEscala(const char* direccion) {
    Serial.println("Ajustando escala");
    float Xmax, Ymax;
    _lineas = sd.dryRun(direccion, Xmax, Ymax);
    gcode.ajustar(Xmax, Ymax);
    Serial.print("Cant de lineas: ");
    Serial.println(_lineas);
}

// Activar parada de emergencia si el boton 2 fué presionado
bool App::revisarParada() {
    if (jstk.boton2Presionado()) {
        Serial.println("- PARADA DE EMERGENCIA -");
        tft.dibujarUI(TFT_Parada);
        sd.cerrar();
        steppers.detener();
        _parada = true;
        return true;
    }
    return false;
}