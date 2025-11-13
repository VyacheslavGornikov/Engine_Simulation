#pragma once
#include "ITest.hpp"
#include "../engines/EngineFactory.hpp"
#include <vector>
#include <memory>
#include <iostream>
#include <stdexcept>

namespace EngineSimulator {

    class TestStand {
    private:
        std::vector<std::shared_ptr<ITest>> tests;
        EngineConfig config;
        double ambientTemperature;
        EngineFactory::Type engineType;

    public:
        TestStand(const EngineConfig& cfg, double ambientTemp,
            EngineFactory::Type eType = EngineFactory::Type::INTERNAL_COMBUSTION);

        void addTest(std::shared_ptr<ITest> test);
        void runAllTests();

        // Статические методы для удобства
        static TestStand createStandardTestSuite(const EngineConfig& cfg, double ambientTemp);
    };

} // namespace EngineSimulator