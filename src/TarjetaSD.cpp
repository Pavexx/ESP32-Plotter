#include "TarjetaSD.h"
#include "Pines.h"

//SPIClass sdSPI(VSPI);

void TarjetaSD::iniciar() {
    Serial.println("Iniciando SD...");
    SPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);
    SPI.setDataMode(SPI_MODE0);
    if (!SD.begin(SD_CS)) {
        Serial.println("ERROR iniciando SD");
        return;
    }
    Serial.println("SD iniciada correctamente");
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

bool TarjetaSD::leerLinea(File &file, uint32_t linea, char *out, size_t outSize) {
    file.seek(0);

    uint32_t currentLine = 0;
    size_t i = 0;
    bool inTarget = false;

    while (file.available()) {
        char c = file.read();
        if (c == '\r') continue;
        if (c == '\n') {
            if (inTarget) {
                out[i] = '\0';
                return true;
            }
            currentLine++;
            continue;
        }
        if (currentLine == linea) {
            inTarget = true;
            if (i < outSize - 1) out[i++] = c;
        }
    }
    if (inTarget) {
        out[i] = '\0';
        return true;
    }
    return false;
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