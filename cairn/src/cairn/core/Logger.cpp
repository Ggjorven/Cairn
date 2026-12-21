#include "Logger.hpp"

#include <iostream>

namespace cairn::core
{

    Logger::Logger()
    {
        std::cout << "Logger created!" << '\n';
    }

    Logger::~Logger() {}
}
