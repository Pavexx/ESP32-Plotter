#pragma once
#include <WiFi.h>

namespace Config {
    constexpr char WIFI_SSID[] = "Plotter-AP";
    constexpr char WIFI_PASSWORD[] = "";
    const IPAddress IP(4, 3, 2, 1);
    const IPAddress gatewayIP(4, 3, 2, 1);
    const IPAddress subnetMask(255, 255, 255, 0);

    constexpr bool AccessPoint = true;
    constexpr bool CaptivePortal_Android = false;
    constexpr bool CaptivePortal_iPhone = false;
    constexpr bool CaptivePortal_Windows = false;
}