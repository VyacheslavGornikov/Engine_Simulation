#pragma once
#include "ITest.hpp"

namespace EngineSimulator {

    class MaxPowerTest : public ITest {
    private:
        double maxPower = 0.0;
        double velocityAtMaxPower = 0.0;
        double timeToStop = 0.0;
        double finalVelocity = 0.0;
        double finalTemperature = 0.0;

    public:
        std::string getName() const override;
        std::string getDescription() const override;
        void run(std::shared_ptr<BaseEngine> engine) override;
        void printResults(std::ostream& output = std::cout) const override;
        

        // Геттеры для дополнительного анализа
        double getMaxPower() const { return maxPower; }
        double getVelocityAtMaxPower() const { return velocityAtMaxPower; }
        double getTimeToStop() const { return timeToStop; }
    };

} // namespace EngineSimulator