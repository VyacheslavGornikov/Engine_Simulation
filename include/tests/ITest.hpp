#pragma once
#include "../engines/BaseEngine.hpp"
#include <memory>
#include <string>
#include <iostream>

namespace EngineSimulator {

    class ITest {
    public:
        virtual ~ITest() = default;

        virtual std::string getName() const = 0;
        virtual std::string getDescription() const = 0;
        virtual void run(std::shared_ptr<BaseEngine> engine) = 0;
        virtual void printResults(std::ostream& output = std::cout) const = 0;
    };

} // namespace EngineSimulator