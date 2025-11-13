#include "../../include/engines/EngineFactory.hpp"

namespace EngineSimulator {

    std::shared_ptr<BaseEngine> EngineFactory::createEngine(
        Type type,
        const EngineConfig& config,
        double ambientTemperature
    ) {
        switch (type) {
        case Type::INTERNAL_COMBUSTION:
            return std::make_shared<InternalCombustionEngine>(config, ambientTemperature);
        case Type::ELECTRIC:
            // Пока возвращаем ДВС, но можно добавить ElectricEngine
            return std::make_shared<InternalCombustionEngine>(config, ambientTemperature);
        default:
            throw std::invalid_argument("Unknown engine type");
        }
    }

    std::string EngineFactory::typeToString(Type type) {
        switch (type) {
        case Type::INTERNAL_COMBUSTION: return "Internal Combustion Engine";
        case Type::ELECTRIC: return "Electric Engine";
        default: return "Unknown Engine Type";
        }
    }

} // namespace EngineSimulator