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
    constexpr float Ancho_Hoja = 210.0f * 0.95f;
    constexpr float Alto_Hoja = 297.0f * 0.95f;
}