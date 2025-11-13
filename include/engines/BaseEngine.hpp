#pragma once
#include "IEngine.hpp"
#include <algorithm>

namespace EngineSimulator {

    class BaseEngine : public IEngine {
    protected:
        EngineConfig config;
        double angularVelocity = 0.0;
        double temperature = 0.0;
        double ambientTemperature = 0.0;

    public:
        BaseEngine(const EngineConfig& cfg, double ambientTemp);
        virtual ~BaseEngine() = default;

        // Реализация IEngine методов
        double getAngularVelocity() const override { return angularVelocity; }
        double getTemperature() const override { return temperature; }
        double getAmbientTemperature() const override { return ambientTemperature; }
        const EngineConfig& getConfig() const override { return config; }

        double getPower() const override { return (getTorque() * angularVelocity) / 1000.0; }

        bool isOverheated() const override;
        bool isAccelerating() const override;

        void setAngularVelocity(double velocity) override;
        void setTemperature(double temp) override;
        void setAmbientTemperature(double temp) override;

        void reset() override;

        // Чисто виртуальные методы - должны быть реализованы в потомках
        virtual double getTorque() const = 0;
        virtual double calculateHeating() const = 0;
        virtual double calculateCooling() const = 0;
        virtual void simulateStep() = 0;
    };

} // namespace EngineSimulator