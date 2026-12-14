#pragma once
#include <WiFi.h>

namespace Config {
    // Access Point
    constexpr char WIFI_SSID[] = "Plotter-AP";
    constexpr char WIFI_PASSWORD[] = "";
    const IPAddress IP(4, 3, 2, 1);
    const IPAddress gatewayIP(4, 3, 2, 1);
    const IPAddress subnetMask(255, 255, 255, 0);

    constexpr bool AccessPoint = true;
    constexpr bool CaptivePortal_Android = false;
    constexpr bool CaptivePortal_iPhone = false;
    constexpr bool CaptivePortal_Windows = false;

    // Dimensiones Hoja
    constexpr bool A3_A4 = false;        // Tipo de hoja: true = A3, false = A4
    constexpr float Margenes = 0.90f;
    constexpr float Ancho_Hoja = (A3_A4 ? 297.0f : 210.0f) * Margenes;
    constexpr float Alto_Hoja = (A3_A4 ? 420.0f : 297.0f) * Margenes;
    constexpr int ajustarHoja = 0;      //0 = no ajustar, 1 = ajustar si no entra, 2 = expandir

    // Resolución
    constexpr int Ancho = 128;
    constexpr int Alto  = 160;

    // Dibujo
    const int SC_Lineas     = 80;
    const int SC_Frecuencia = 100;
    const int SC_Amplitud   = 1.3;

    constexpr char direccionImagen[] = "/img.bin";
}