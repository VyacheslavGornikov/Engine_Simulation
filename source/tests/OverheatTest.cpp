#include "../../include/tests/OverheatTest.hpp"

namespace EngineSimulator {

    std::string OverheatTest::getName() const {
        return "Overheat Test";
    }

    std::string OverheatTest::getDescription() const {
        return "Measures time until engine reaches overheat temperature";
    }

    void OverheatTest::run(std::shared_ptr<BaseEngine> engine) {
        engine->reset();
        timeToOverheat = 0.0;

        const auto& config = engine->getConfig();
 
        while (!engine->isOverheated() && timeToOverheat < config.maxSimulationTime) {
            engine->simulateStep();
            timeToOverheat += config.simulationTimeStep;
        }

        overheated = engine->isOverheated();
        simulationTimeout = (timeToOverheat >= config.maxSimulationTime);
    }

    void OverheatTest::printResults(std::ostream& output) const {
        output << "=== OVERHEAT TEST RESULTS ===\n";
        if (simulationTimeout) {
            output << "Engine did not overheat within " << timeToOverheat << " seconds\n";
        }
        else {
            output << "Time to overheat: " << timeToOverheat << " seconds\n";
        }
    }

} // namespace EngineSimulator