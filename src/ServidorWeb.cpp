#include "Configuracion.h"
#include "ServidorWeb.h"

void ServidorWeb::iniciar(){
    if (Config::AccessPoint) crearAP();
    crearServidorDNS();
}

void ServidorWeb::crearAP() {
    Serial.println("\nCreando Access Point...");
    WiFi.mode(WIFI_AP);
    bool result = WiFi.softAP(Config::WIFI_SSID, Config::WIFI_PASSWORD);
    
    if (!result) {
        Serial.println("ERROR creando Access Point");
        return;
    }
    WiFi.softAPConfig(Config::IP, Config::gatewayIP, Config::subnetMask);
    
    Serial.print("-----------------\n  ACCESS POINT\n IP: ");
    Serial.println(WiFi.softAPIP());
    Serial.println("-----------------");
}

void ServidorWeb::crearServidorDNS() {
    LittleFS.begin();

    ServidorDNS.start(53, "*", Config::IP);

    // Main page
    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
        Serial.println("GET /");
        request->send(LittleFS, "/index.html", "text/html");
    });
    
    if (Config::CaptivePortal_Android) {
        // Android captive portal - generates 204 response code
        server.on("/generate_204", HTTP_GET, [](AsyncWebServerRequest *request) {
            Serial.println("Android captive portal check detected");
            // Don't redirect here - return 200 to trigger the system to open browser
            request->send(200, "text/plain", "");
        });
        // Catch all non-matching requests and serve the page
        server.onNotFound([](AsyncWebServerRequest *request) {
            Serial.print("Unmatched request: ");
            Serial.println(request->url());
            
            // Serve the HTML page for any unmatched request
            request->send(LittleFS, "/index.html", "text/html");
        });
    }
    
    if (Config::CaptivePortal_iPhone) {
        // iPhone captive portal check
        server.on("/hotspot-detect.html", HTTP_GET, [](AsyncWebServerRequest *request) {
            Serial.println("iPhone captive portal check detected");
            request->send(LittleFS, "/index.html", "text/html");
        });
    }
    
    if (Config::CaptivePortal_Windows) {
        // Windows captive portal check
        server.on("/ncsi.txt", HTTP_GET, [](AsyncWebServerRequest *request) {
            Serial.println("Windows captive portal check detected");
            request->send(200, "text/plain", "Microsoft NCSI");
        });

        server.on("/redirect", HTTP_GET, [](AsyncWebServerRequest *request) {
            Serial.println("Windows redirect check");
            request->send(LittleFS, "/index.html", "text/html");
        });

        // Firefox captive portal check
        server.on("/success.txt", HTTP_GET, [](AsyncWebServerRequest *request) {
            Serial.println("Firefox captive portal check detected");
            request->send(200, "text/plain", "success");
        });
    }

    server.on("/style.css", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(LittleFS, "/style.css", "text/css");
    });

    server.on("/script.js", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(LittleFS, "/script.js", "text/javascript");
    });

    server.begin();
    Serial.println("Servidor web iniciado");
}

void ServidorWeb::actualizar() {
    ServidorDNS.processNextRequest();
}