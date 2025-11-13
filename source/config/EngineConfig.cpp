#include "../../include/config/EngineConfig.hpp"

namespace EngineSimulator {

    EngineConfig::EngineConfig() {
        // Инициализация кривой момента по умолчанию
        torqueCurve = {
            {0, 20}, {75, 75}, {150, 100},
            {200, 105}, {250, 75}, {300, 0}
        };
    }

    bool EngineConfig::isValid() const {
        if (momentOfInertia <= 0) return false;
        if (overheatTemperature <= 0) return false;
        if (simulationTimeStep <= 0) return false;
        if (maxSimulationTime <= 0) return false;
        if (torqueCurve.size() < 2) return false;
        return true;
    }

    double EngineConfig::getTorqueForVelocity(double velocity) const {
        if (torqueCurve.empty()) {
            throw std::runtime_error("Torque curve is empty");
        }

        // Если скорость меньше минимальной
        if (velocity <= torqueCurve.front().velocity) {
            return torqueCurve.front().torque;
        }

        // Если скорость больше максимальной
        if (velocity >= torqueCurve.back().velocity) {
            return torqueCurve.back().torque;
        }

        // Линейная интерполяция
        for (size_t i = 0; i < torqueCurve.size() - 1; ++i) {
            if (velocity >= torqueCurve[i].velocity &&
                velocity <= torqueCurve[i + 1].velocity) {

                double t = (velocity - torqueCurve[i].velocity) /
                    (torqueCurve[i + 1].velocity - torqueCurve[i].velocity);
                return torqueCurve[i].torque +
                    t * (torqueCurve[i + 1].torque - torqueCurve[i].torque);
            }
        }

        return torqueCurve.back().torque;
    }

} // namespace EngineSimulator