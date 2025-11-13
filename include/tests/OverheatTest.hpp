#pragma once
#include "ITest.hpp"

namespace EngineSimulator {

    class OverheatTest : public ITest {
    private:
        double timeToOverheat = 0.0;
        bool overheated = false;
        bool simulationTimeout = false;

    public:
        std::string getName() const override;
        std::string getDescription() const override;
        void run(std::shared_ptr<BaseEngine> engine) override;
        void printResults(std::ostream& output = std::cout) const override;

        double getTimeToOverheat() const { return timeToOverheat; }
        bool isOverheated() const { return overheated; }
    };

} // namespace EngineSimulator