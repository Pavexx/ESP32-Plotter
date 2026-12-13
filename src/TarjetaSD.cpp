#include "TarjetaSD.h"
#include "GCodes.h"
#include "Pines.h"

//SPIClass sdSPI(VSPI);

GCodes gcodes;

bool TarjetaSD::iniciar() {
    Serial.println("Iniciando SD...");
    SPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);    SPI.setDataMode(SPI_MODE0);
    if (!SD.begin(SD_CS, SPI, 4000000)) {
        Serial.println("ERROR iniciando SD");
        return false;
    }
    Serial.println("SD iniciada correctamente");
    return true;
}

void TarjetaSD::listarGcodes(Stream& salida) {
    File raiz = SD.open("/");               //abre el directorio raiz
    File item;                              //archivo a analizar
    while ((item = raiz.openNextFile())) {
        if (!item.isDirectory() && esGcode(item.name())) {
            salida.println(item.name());   
            //envia el nombre por stream, se puede usar con Serial o GFX
        }
        item.close();
    }
    raiz.close();
}

bool TarjetaSD::abrir(const char* direccion) {
    cerrar();
    _readFile = SD.open(direccion, FILE_READ);
    return (bool)_readFile;
}

void TarjetaSD::cerrar() {
    if (_readFile) _readFile.close();
    if (_newFile) _newFile.close();
}

bool TarjetaSD::leerSiguienteLinea(char *out, size_t outSize) {
    if (out == nullptr || outSize == 0) return false;
    out[0] = '\0';

    if (!_readFile.available()) return false;   // no more data

    size_t i = 0;
    while (_readFile.available()) {
        int c = _readFile.read();
        if (c < 0) break;                  // read error or EOF
        if (c == '\r') continue;           // ignore CR in CRLF files
        if (c == '\n') break;              // end of line
        if (i < outSize - 1) out[i++] = (char)c;
    }
    out[i] = '\0';
    return true;
}

bool TarjetaSD::esGcode(const char* nombre) {
    const char* extension = strrchr(nombre, '.');
    if (!extension) {
        return false;
    }
    return strcasecmp(extension, ".gcode") == 0;
}

bool TarjetaSD::esGcode(const char* nombre) {
    const char* extension = strrchr(nombre, '.');
    if (!extension) {
        return false;
    }
    return strcasecmp(extension, ".gcode") == 0;
}

bool TarjetaSD::crear(const String direccion) {
    if (SD.exists(direccion)) SD.remove(direccion);
    _newFile = SD.open(direccion, FILE_WRITE);
    return _newFile;
}

bool TarjetaSD::escribir(const uint8_t *data, size_t dataSize) {
    if (_newFile) {
        _newFile.write(data, dataSize);
        return false;
    } 
    Serial.print("Error escribiendo a la SD");
    return true;
}

void TarjetaSD::dryRun(const char* direccion) {
    if (!abrir(direccion)) {
        return;
    }
    bool fin = false;
    Serial.println("iniciando dry run");
    for (int16_t i = 0; !fin; i++) {
        char* salida;
        fin = !leerLinea(_readFile, i, salida, 128);
        Serial.println(salida);
    }
    Serial.println("finalizado");

    cerrar();
}
bool TarjetaSD::abrir(const char* direccion) {
    if (!iniciar()) {
        return false;
    }
    
    _readFile.close();
    _readFile = SD.open(direccion, FILE_READ);
    return (bool)_readFile;
}

void TarjetaSD::cerrar() {
    if (_readFile) _readFile.close();
    SD.end();
}

bool TarjetaSD::leerSiguienteLinea(char *out, size_t outSize) {
    if (out == nullptr || outSize == 0) return false;
    out[0] = '\0';

    if (!_readFile.available()) return false;   // no more data

    size_t i = 0;
    while (_readFile.available()) {
        int c = _readFile.read();
        if (c < 0) break;                  // read error or EOF
        if (c == '\r') continue;           // ignore CR in CRLF files
        if (c == '\n') break;              // end of line
        if (i < outSize - 1) out[i++] = (char)c;
    }
    out[i] = '\0';
    return true;
}

bool TarjetaSD::esGcode(const char* nombre) {
    const char* extension = strrchr(nombre, '.');
    if (!extension) {
        return false;
    }
    return strcasecmp(extension, ".gcode") == 0;
}

uint32_t TarjetaSD::dryRun(const char* direccion, float& Xmax, float& Ymax, float& Xmin, float& Ymin) {
    if (!abrir(direccion)) {
        return 0;
    }

    Serial.println("iniciando dry run");

    char linea[128];
    uint32_t numero = 0;
    bool primero = true;

    while (leerSiguienteLinea(linea, sizeof(linea))) {
        
        numero++;
        // Serial.print(numero++);
        // Serial.print(": ");
        // Serial.println(linea);

        if (gcodes.obtenerComando(linea) == CMD_G0_G1) {
            float X, Y;
            gcodes.obtenerXY(linea, X, Y);

            if (primero) {
                Xmax = Xmin = X;
                Ymax = Ymin = Y;
                primero = false;
            }

            Xmax = max(Xmax, X);
            Ymax = max(Ymax, Y);
        }
    }

    Serial.println("finalizado");
    cerrar();
    Serial.print("Cant de lineas: ");
    Serial.println(numero);
    return numero;
}