#pragma once

#include "icommand.hpp"

class ReadTreeCommand : public ICommand {

public:

    void setup(CLI::App &app) override;
};