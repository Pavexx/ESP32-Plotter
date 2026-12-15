#include "app.h"
#include "ServidorWeb.h"
#include "DisplayTFT.h"
#include "Joystick.h"
#include "Steppers.h"
#include "Servomotor.h"
#include "TarjetaSD.h"
#include "GCodes.h"
#include "Cinematica.h"
#include "Dibujo.h"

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
    calibrar();
    _sd = sd.iniciar();
    Serial.println("SETUP TERMINADO");
    _estado = 1;
    tft.dibujarUI(TFT_Inicio, _ui);
}

void App::ciclo() {

    if (!_sd) {
        tft.dibujarUI(TFT_ErrorSD);
        digitalWrite(2, HIGH);
        sleep(1);
        digitalWrite(2, LOW);
        sleep(1);
        return;
    }

    bool ud;
    if (jstk.inputUI(ud)) {
        _ui = (_ui + 3 + (ud ? 1 : -1)) % 3;
        tft.dibujarUI(TFT_Inicio, _ui);
    }

    if (jstk.boton1Presionado()) {
        // if (_ui == 0 && Archivo::direccionGcode != "") {
        //     String s = Archivo::direccionGcode;
        //     dibujarGcode(s.c_str());
        // } 
        if (_ui == 0) {
            tft.dibujarUI(TFT_Info, 0);
            while (!jstk.inputUI(ud)) {
                web.actualizar();
            }
            tft.dibujarUI(TFT_Info, 1);
        } 

        else if (_ui == 1) {
            steppers.cero();
            calibrar();
        } 

        else if (_ui == 2) {
            steppers.dibujarPrueba();
        }
    }
    
    web.actualizar();
    revisarParada();

    if (Archivo::gCode) {
        String s = Archivo::direccionGcode;
        dibujarGcode(s.c_str());
        Archivo::reset();
    } 
    if (Archivo::imagen) {
        dibujarImagen();
        Archivo::reset();
    }
}

void App::calibrar() {
    Serial.println("Iniciando cereado");
    while (!jstk.boton1Presionado()) {
        jstk.monitorear();
        int16_t velX, velY;
        jstk.valoresXY(velX, velY);
        steppers.controlManual(steppers.stepperL, velX);
        steppers.controlManual(steppers.stepperR, velY);
        tft.dibujarUI(TFT_Calibracion, velX/127, velY/127);
        if (revisarParada()) return;
        usleep(100000);
    }
    steppers.cero();
    Serial.println("calibracion terminada, activando planner");
}


void App::dibujarGcode(const char* direccion) {
    ajustarEscala(direccion);

    if (!sd.abrir(direccion)) {
        _sd = true;
        return;
    }

    digitalWrite(2, HIGH);
    Serial.print("Empezando a dibujar: ");
    Serial.println(direccion);

    char linea[128];
    _i = 0;
    while (sd.leerSiguienteLinea(linea, sizeof(linea))) {
        steppers.pumpear();
        tft.dibujarUI(TFT_Dibujando, _i, _lineas);
        Serial.print(_i++);
        Serial.print(": ");
        Serial.println(linea);
        ejecutarComando(linea);
        if (revisarParada()) return;
    }
    sd.cerrar();
    digitalWrite(2, LOW);

    char G28[] = "G28";     // Guasada absoluta, peeero funciona
    ejecutarComando(G28);
    steppers.terminarTrazo();

    tft.dibujarUI(TFT_Terminado);
    Serial.println("finalizado");
}

void App::ejecutarComando(char* linea) {
    float xy[2] = {0};
    int32_t lr[2] = {0};
    int16_t segmentos;
    steppers.pumpear();
    uint8_t cmd = gcode.obtenerComando(linea);

    if (cmd>1) {    //si no es un comando de movimiento espera a que termine
        steppers.terminarTrazo();
     }
    
    switch (cmd) {
        case CMD_G0_G1:
            gcode.obtenerXY(linea, xy[0], xy[1]);

            Serial.print("Yendo a X:");
            Serial.print(xy[0]);
            Serial.print(" | Y:");
            Serial.println(xy[1]);
            
            
            // XYaPasos(xy[0], xy[1], lr[0], lr[1]);
            // steppers.sumarPlaner(lr);

            segmentos = CantSegmentos(xy[0], xy[1]);

            for (int a = 1; a <= segmentos; a++) {
                steppers.pumpear();
                PasosIntermedio(a, lr[0], lr[1]);
                if (!steppers.sumarPlaner(lr)) {
                    Serial.print("# fallo en waypoint, terminando trazo y reintentando #");
                    steppers.terminarTrazo();
                    steppers.sumarPlaner(lr);
                } 
                if (revisarParada()) return;
            }
        break;

        case CMD_G28:
            Serial.println("Yendo a home");
            servo.subirLapiz();
            steppers.sumarPlaner(lr);
        break;

        case CMD_M0:
            Serial.println("Esperando a presionar B1");
            servo.subirLapiz();
            usleep(100000);
            tft.dibujarUI(TFT_Pausado, _i, _lineas, gcode.obtenerTexto(linea));
            jstk.boton1Presionado();
            while (!jstk.boton1Presionado()) {
                Serial.print(".");
                usleep(100000);
                if (revisarParada()) return;
            }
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
    tft.dibujarUI(TFT_Dryrun);
    float Xmax, Ymax, Xmin, Ymin;
    _lineas = sd.dryRun(direccion, Xmax, Ymax, Xmin, Ymin);
    gcode.ajustar(Xmax, Ymax, Xmin, Ymin);
    Serial.print("Cant de lineas: ");
    Serial.println(_lineas);
}

// Activar parada de emergencia si el boton 2 fué presionado
bool App::revisarParada() {
    if (jstk.boton2()) {
        sd.cerrar();
        tft.dibujarUI(TFT_Parada);
        steppers.detener();
        Serial.println("\n- PARADA DE EMERGENCIA -");
        digitalWrite(2, LOW);
        _parada = true;
    }
    return _parada;
}

void App::dibujarImagen() {
    tft.dibujarUI(TFT_Preview);
    sleep(2);
    const String nombre ="/SC_L" + String(Config::SC_Lineas) + 
                "_A" + String(Config::SC_Amplitud) + 
                "_F" + String(Config::SC_Frecuencia) + 
                "_" + String(millis()) + ".gcode";

    Serial.println("Creando GCode de imagen:");
    Serial.println(nombre);

    if (!crearGcodeImagen(nombre)) {
        Serial.println("Error en creacion de gcode");
        tft.dibujarUI(TFT_Inicio, _ui);
        return;
    }
    dibujarGcode(nombre.c_str());
}