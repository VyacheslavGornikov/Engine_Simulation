#include "../../include/tests/TestStand.hpp"
#include "../../include/tests/OverheatTest.hpp"
#include "../../include/tests/MaxPowerTest.hpp"

namespace EngineSimulator {

    TestStand::TestStand(const EngineConfig& cfg, double ambientTemp,
        EngineFactory::Type eType)
        : config(cfg), ambientTemperature(ambientTemp), engineType(eType)
    {
        if (ambientTemp < -50 || ambientTemp > 100) {
            throw std::invalid_argument("Ambient temperature out of reasonable range");
        }
    }

    void TestStand::addTest(std::shared_ptr<ITest> test) {
        tests.push_back(test);
    }

    void TestStand::runAllTests() {
        for (size_t i = 0; i < tests.size(); ++i) {
            auto& test = tests[i];

            try {
                // Создаем двигатель через фабрику
                auto engine = EngineFactory::createEngine(engineType, config, ambientTemperature);
                test->run(engine);
                test->printResults();

            }
            catch (const std::exception& e) {
                std::cout << "Test failed: " << e.what() << "\n";
            }

            if (i < tests.size() - 1) {
                std::cout << "\n"; // разделитель между тестами
            }
        }
    }

    TestStand TestStand::createStandardTestSuite(const EngineConfig& cfg, double ambientTemp) {
        TestStand stand(cfg, ambientTemp);
        stand.addTest(std::make_shared<OverheatTest>());
        stand.addTest(std::make_shared<MaxPowerTest>());
        return stand;
    }

} // namespace EngineSimulator