#pragma once

#include "icommand.hpp"

class HashObjectCommand : public ICommand {

public:

    void setup(CLI::App &app) override;
};