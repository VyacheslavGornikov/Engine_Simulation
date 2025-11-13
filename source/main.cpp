#include <iostream>
#include <memory>
#include <iomanip>
#include "config/EngineConfig.hpp"
#include "tests/TestStand.hpp"

using namespace EngineSimulator;

void printWelcome();
void printConfiguration(const EngineConfig& config);
double getAmbientTemperature();

int main() {
    try {
        printWelcome();

        // Конфигурация двигателя по умолчанию
        EngineConfig config;
        printConfiguration(config);

        // Ввод температуры окружающей среды
        double ambientTemperature = getAmbientTemperature();
        std::cout << "\n";

        // Создание и запуск тестового стенда
        auto testStand = TestStand::createStandardTestSuite(config, ambientTemperature);
        testStand.runAllTests();

        std::cout << "\nTesting completed successfully!\n";

    }
    catch (const std::exception& e) {
        std::cerr << "\nFATAL ERROR: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}

void printWelcome() {
    std::cout << "=========================================\n";
    std::cout << "    ENGINE SIMULATION TEST SUITE\n";
    std::cout << "=========================================\n";
    std::cout << "This program simulates internal combustion\n";
    std::cout << "engine behavior and runs performance tests.\n";
    std::cout << "=========================================\n\n";
}

void printConfiguration(const EngineConfig& config) {
    std::cout << "Engine Configuration:\n";
    std::cout << "----------------------\n";
    std::cout << "Moment of inertia: " << config.momentOfInertia << " kg*m2\n";
    std::cout << "Overheat temperature: " << config.overheatTemperature << " C\n";
    std::cout << "Heating coefficients: HM=" << config.heatingTorqueCoefficient
        << ", HV=" << config.heatingVelocityCoefficient << "\n";
    std::cout << "Cooling coefficient: C=" << config.coolingCoefficient << "\n";
    std::cout << "Simulation time step: " << config.simulationTimeStep << " s\n";
    std::cout << "Max simulation time: " << config.maxSimulationTime << " s\n";
    std::cout << "Torque curve points: " << config.torqueCurve.size() << "\n";

    std::cout << "Torque curve:\n";
    for (const auto& point : config.torqueCurve) {
        std::cout << "  V=" << point.velocity << " rad/s -> M="
            << point.torque << " N*m\n";
    }
    std::cout << "----------------------\n\n";
}

double getAmbientTemperature() {
    double temp;
    while (true) {
        std::cout << "Enter ambient temperature (C): ";
        std::cin >> temp;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input. Please enter a number.\n";
        }
        else if (temp < -50 || temp > 100) {
            std::cout << "Temperature out of range (-50 to 100 C). Please try again.\n";
        }
        else {
            break;
        }
    }
    return temp;
}