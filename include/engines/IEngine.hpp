#pragma once
#include "../config/EngineConfig.hpp"
#include <memory>
#include <string>

namespace EngineSimulator {

    class IEngine {
    public:
        virtual ~IEngine() = default;

        // Геттеры состояния
        virtual double getAngularVelocity() const = 0;
        virtual double getTemperature() const = 0;
        virtual double getAmbientTemperature() const = 0;
        virtual const EngineConfig& getConfig() const = 0;

        // Расчетные свойства
        virtual double getTorque() const = 0;
        virtual double getPower() const = 0;

        // Состояние двигателя
        virtual bool isOverheated() const = 0;
        virtual bool isAccelerating() const = 0;

        // Сеттеры
        virtual void setAngularVelocity(double velocity) = 0;
        virtual void setTemperature(double temp) = 0;
        virtual void setAmbientTemperature(double temp) = 0;

        // Основные методы
        virtual double calculateHeating() const = 0;
        virtual double calculateCooling() const = 0;
        virtual void simulateStep() = 0;
        virtual void reset() = 0;
    };

} // namespace EngineSimulator