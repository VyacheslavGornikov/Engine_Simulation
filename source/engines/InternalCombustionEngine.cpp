#include "../../include/engines/InternalCombustionEngine.hpp"

namespace EngineSimulator {

    InternalCombustionEngine::InternalCombustionEngine(const EngineConfig& cfg, double ambientTemp)
        : BaseEngine(cfg, ambientTemp) {
    }

    double InternalCombustionEngine::getTorque() const {
        return config.getTorqueForVelocity(angularVelocity);
    }

    double InternalCombustionEngine::calculateHeating() const {
        double torque = getTorque();
        return torque * config.heatingTorqueCoefficient +
            angularVelocity * angularVelocity * config.heatingVelocityCoefficient;
    }

    double InternalCombustionEngine::calculateCooling() const {
        return config.coolingCoefficient * (ambientTemperature - temperature);
    }

    void InternalCombustionEngine::simulateStep() {
        // Расчет ускорения и обновление скорости
        double acceleration = getTorque() / config.momentOfInertia;
        angularVelocity += acceleration * config.simulationTimeStep;

        // Расчет и обновление температуры
        double heating = calculateHeating();
        double cooling = calculateCooling();
        temperature += (heating + cooling) * config.simulationTimeStep;

        // Температура не может быть ниже окружающей
        if (temperature < ambientTemperature) {
            temperature = ambientTemperature;
        }

        // Защита от отрицательной скорости
        if (angularVelocity < 0) {
            angularVelocity = 0;
        }
    }

} // namespace EngineSimulator