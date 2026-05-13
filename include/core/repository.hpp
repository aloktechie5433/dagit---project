#pragma once

#include <string>

namespace core {

class Repository {

public:

    static bool init(
        const std::string &path = "."
    );
};

}