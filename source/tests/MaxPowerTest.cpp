#include "../../include/tests/MaxPowerTest.hpp"
#include <iostream>

namespace EngineSimulator {

    std::string MaxPowerTest::getName() const {
        return "Maximum Power Test";
    }

    std::string MaxPowerTest::getDescription() const {
        return "Finds maximum power output and corresponding velocity";
    }

    void MaxPowerTest::run(std::shared_ptr<BaseEngine> engine) {
        engine->reset();
        maxPower = 0.0;
        velocityAtMaxPower = 0.0;
        timeToStop = 0.0;

        const auto& config = engine->getConfig();

        while (engine->isAccelerating() && timeToStop < config.maxSimulationTime) {
            engine->simulateStep();
            timeToStop += config.simulationTimeStep;

            double currentPower = engine->getPower();
            if (currentPower > maxPower) {
                maxPower = currentPower;
                velocityAtMaxPower = engine->getAngularVelocity();
            }
        }

        finalVelocity = engine->getAngularVelocity();
        finalTemperature = engine->getTemperature();
    }

    void MaxPowerTest::printResults(std::ostream& output) const {
        output << "=== MAXIMUM POWER TEST RESULTS ===\n";
        output << "Maximum power: " << maxPower << " kW\n";
        output << "At velocity: " << velocityAtMaxPower << " rad/s\n";
    }

} // namespace EngineSimulator