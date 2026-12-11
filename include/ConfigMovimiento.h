#pragma once

#include <Arduino.h>

// Velocidad y Aceleración
constexpr int VelocidadMaximaPasoPSeg = 1500;
constexpr int AceleracionMaxima = 1000;

// Dimensiones de montaje
constexpr float Distancia_Motores = 590.0f;
constexpr float Desfase_Gondola_X = 0.0f;
constexpr float Desfase_Gondola_Y = 0.0f;

// Posición inicial
constexpr float Yinicio = 200.0f;
constexpr float Xinicio = 295.0f;

// Propiedades de la Polea y la Correa
constexpr float Radio_Polea = 9.55f;
constexpr int PasosPorVuelta = 200;
constexpr int MICROSTEPS = 8;
constexpr int GT2_Dientes = 30;
constexpr float GT2_PasoMM = 2.0f;

// Largo maximo de segmentos para el planner
constexpr float SegmentoMaximo = 2.0f;

// Valores de cinematica precalculados
constexpr float PasosPorMM = (PasosPorVuelta * MICROSTEPS) / (GT2_Dientes * GT2_PasoMM);
constexpr float Radio_Polea_sq = Radio_Polea * Radio_Polea;
const float Izq0 = sqrtf(Xinicio*Xinicio+Yinicio*Yinicio);
const float Der0 = sqrtf((Xinicio-Distancia_Motores)*(Xinicio-Distancia_Motores)+Yinicio*Yinicio);