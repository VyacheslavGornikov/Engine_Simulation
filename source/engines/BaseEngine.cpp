#include "../../include/engines/BaseEngine.hpp"
#include <stdexcept>

namespace EngineSimulator {

    BaseEngine::BaseEngine(const EngineConfig& cfg, double ambientTemp)
        : config(cfg), ambientTemperature(ambientTemp)
    {
        if (!config.isValid()) {
            throw std::invalid_argument("Invalid engine configuration");
        }
        reset();
    }

    bool BaseEngine::isOverheated() const {
        return temperature >= config.overheatTemperature;
    }

    bool BaseEngine::isAccelerating() const {
        double acceleration = getTorque() / config.momentOfInertia;
        return acceleration > config.accelerationEpsilon;
    }

    void BaseEngine::setAngularVelocity(double velocity) {
        angularVelocity = velocity;
    }

    void BaseEngine::setTemperature(double temp) {
        temperature = std::max(temp, ambientTemperature);
    }

    void BaseEngine::setAmbientTemperature(double temp) {
        ambientTemperature = temp;
        if (temperature < ambientTemperature) {
            temperature = ambientTemperature;
        }
    }

    void BaseEngine::reset() {
        angularVelocity = 0.0;
        temperature = ambientTemperature;
    }

} // namespace EngineSimulator