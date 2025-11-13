#pragma once
#include "BaseEngine.hpp"

namespace EngineSimulator {

    class InternalCombustionEngine : public BaseEngine {
    public:
        InternalCombustionEngine(const EngineConfig& cfg, double ambientTemp);

        double getTorque() const override;
        double calculateHeating() const override;
        double calculateCooling() const override;
        void simulateStep() override;
    };

} // namespace EngineSimulator