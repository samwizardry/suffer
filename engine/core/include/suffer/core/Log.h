#pragma once

// std
#include <string_view>

namespace suffer::core {

class Log {
public:
    static void Message(double delta);
    static void Info(std::string_view message);
};

}
