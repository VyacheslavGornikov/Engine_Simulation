#pragma once
#include "IEngine.hpp"
#include "BaseEngine.hpp"
#include "InternalCombustionEngine.hpp"
#include <memory>
#include <stdexcept>
#include <string>

namespace EngineSimulator {

    class EngineFactory {
    public:
        enum class Type {
            INTERNAL_COMBUSTION,
            ELECTRIC
        };

        static std::shared_ptr<BaseEngine> createEngine(
            Type type,
            const EngineConfig& config,
            double ambientTemperature
        );

        static std::string typeToString(Type type);
    };

} // namespace EngineSimulator