#pragma once
#include <WiFi.h>

namespace Config {
    // Access Point
    constexpr char WIFI_SSID[] = "Plotter-AP";
    constexpr char WIFI_PASSWORD[] = "";
    const IPAddress IP(4, 3, 2, 1);
    const IPAddress gatewayIP(4, 3, 2, 1);
    const IPAddress subnetMask(255, 255, 255, 0);

    // Dimensiones Hoja
    constexpr float Ancho_Hoja = 210.0f;
    constexpr float Alto_Hoja = 297.0f;

    // Escala y desplazamiento usado para los gcodes
    constexpr float GCODE_EscalaX = 1.0f;
    constexpr float GCODE_EscalaY = 1.0f;
    constexpr float GCODE_DesplazamientoX = 0.0f;
    constexpr float GCODE_DesplazamientoY = 297.0f/2;
}