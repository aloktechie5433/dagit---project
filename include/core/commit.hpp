#pragma once

#include <string>

std::string get_head();

void set_head(
    const std::string &oid
);

std::string create_commit(
    const std::string &message
);