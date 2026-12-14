#include "Dibujo.h"
#include "TarjetaSD.h"
#include "Configuracion.h"

TarjetaSD tSD;

// MODULO DE DIBUJADO
// este modulo se encarga del algoritmo de dibujo
// también de obtener los colores a partir de los bits

bool dibujarImagen(){

    String nombre ="/SC_L" + String(Config::SC_Lineas) + 
                    "_A" + String(Config::SC_Amplitud) + 
                    "_F" + String(Config::SC_Frecuencia) + 
                    "_" + String(millis()) + ".gcode";

    if (!tSD.crear(nombre)) return false;
    
    if (tSD.escribir(textoGcode::Inicio, sizeof(textoGcode::Inicio) - 1))  return false;
    if (tSD.escribir(textoGcode::Centrar, sizeof(textoGcode::Centrar) - 1))  return false;
    if (tSD.escribir(textoGcode::Mensaje, sizeof(textoGcode::Mensaje) - 1))  return false;

    if (squiggleCam()) return false;

    if (tSD.escribir(textoGcode::Mensaje, sizeof(textoGcode::Mensaje) - 1))  return false;
    if (tSD.escribir(textoGcode::Centrar, sizeof(textoGcode::Centrar) - 1))  return false;

    Serial.printf("sorprendentemente funciono el sc");
    return false;
}

uint16_t obtenerPixel(uint16_t X, uint16_t Y) {
    return tSD.obtenerPixel(Config::direccionImagen, Config::Ancho, X, Y);
}

int obtenerTono(int x, int y) {
    int pixel = obtenerPixel(x, y);

    int red   = (pixel >> 11) & 0x1F;
    int green = (pixel >> 5)  & 0x3F;
    int blue  = pixel & 0x1F;
    
    int r8 = red * 255 / 31;
    int g8 = green * 255 / 63;
    int b8 = blue * 255 / 31;
    
    int y8 = (3 * r8 + 10 * g8 + b8) / 14;
    return 255 - y8;
}

bool squiggleCam() {

    const float incrementoY = Config::Alto / Config::SC_Lineas;
    const float incrementoX = 0.5;
    const int samplesEnX = Config::Ancho / incrementoX;

    bool adelante = false;
    for (float y = 0; y < Config::Alto; y += incrementoY) {

        adelante = !adelante;   // alternar dirección
        
        const float XdeInicio = adelante ? 0.0f : (samplesEnX - 1) * incrementoX;
        
        float fase = 0; //posición actual de la fase

        float ultimaFase = 0;   // fase en ultimo vertice
        float ultimaX = XdeInicio;  // x en ultimo vertice, ahora es el inicio
        float ultimaAmpl = Config::SC_Amplitud * obtenerTono(XdeInicio, y) / 255; // amplituden en ultimo vertice, en base al tono

        for (float sample = 0; sample < samplesEnX; sample++) { // avanza un sample (una medición de brillo)
            
            const float x = incrementoX * (adelante ? (sample) : (samplesEnX-1-sample));
            // dependiendo de la dirección calcula la x
            
            const int tono = obtenerTono(x, y);
            float amplitud = Config::SC_Amplitud * tono / 255; // amplitud en base al tono (otra vez)
            float df = tono/Config::SC_Frecuencia; // cambio de fase en base al tono

            fase += df; // se acumula la fase
            
            // se miden las diferencias desde el último vertice
            float dx = x - ultimaX;           // de x
            float da = amplitud - ultimaAmpl; // de ampl
            float dfs = fase - ultimaFase;   // de fase

            if (dfs > HALF_PI) {    // si la fase avanzó medio PI (un cuarto de onda):
                int vertices = floor(dfs / (HALF_PI)); // calcula cuantos vertices necesita

                float fraccionCubierta = ((vertices * (HALF_PI)) / dfs); // que fracción de la fase fué cubierta por pasos enteros

                float distanciaCubierta = dx * fraccionCubierta;    // distancia en x cubierta por pasos enteros (vertices)

                float xPorVertice = distanciaCubierta / vertices;   // cuanto avanza en x por cada vertice
                float amplPorVertice = (fraccionCubierta * da) / vertices;   // cambio de amplitud

                // añadir los vertices, se suman los valores
                for (int i = 0; i < vertices; i++) {
                    ultimaX += xPorVertice;
                    ultimaFase += HALF_PI;
                    ultimaAmpl += amplPorVertice;
                    
                    float ySalida = y + sin(ultimaFase) * ultimaAmpl; // Calcula la y resultante

                    if (escribirG1(ultimaX/10.0f, ySalida/10.0f)) return true;
                }
            }
        }
    }
    return false;
}

    // horrible pero debería funcionar
bool escribirG1(const float x, const float y) {
    char buffer[48];

    int length = snprintf(buffer, sizeof(buffer), "%.3f\n", x);

    if (length < 0 || static_cast<size_t>(length) >= sizeof(buffer)) {
        return false;
    } else if (tSD.escribir(buffer, static_cast<size_t>(length))) {
        return false;
    }
    if (tSD.escribir(textoGcode::G1A, sizeof(textoGcode::G1A) - 1))  return false;

    length = snprintf(buffer, sizeof(buffer), "%.3f\n", y);

    if (length < 0 || static_cast<size_t>(length) >= sizeof(buffer)) {
        return false;
    } else if (tSD.escribir(buffer, static_cast<size_t>(length))) {
        return false;
    }
    if (tSD.escribir(textoGcode::G1B, sizeof(textoGcode::G1B) - 1))  return false;

    return true;
}