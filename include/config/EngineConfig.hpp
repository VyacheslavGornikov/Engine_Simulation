#pragma once
#include <vector>
#include <stdexcept>

namespace EngineSimulator {

    struct TorquePoint {
        double velocity;    // рад/сек
        double torque;      // Н·м

        TorquePoint(double v, double t) : velocity(v), torque(t) {}
    };

    class EngineConfig {
    public:
        // Основные параметры двигателя
        double momentOfInertia = 10.0;           // I (кг·м²)
        double overheatTemperature = 110.0;      // Tперегрева (°C)

        // Коэффициенты тепловой модели
        double heatingTorqueCoefficient = 0.01;  // HM
        double heatingVelocityCoefficient = 0.0001; // HV
        double coolingCoefficient = 0.1;         // C

        // Параметры симуляции
        double simulationTimeStep = 0.01;        // шаг времени (сек)
        double accelerationEpsilon = 0.001;      // точность определения ускорения
        double maxSimulationTime = 3600.0;       // максимальное время симуляции (сек)

        // Кривая момента
        std::vector<TorquePoint> torqueCurve;

        EngineConfig();

        bool isValid() const;
        double getTorqueForVelocity(double velocity) const;
    };

} // namespace EngineSimulator