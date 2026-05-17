#pragma once

#include "icommand.hpp"

class AddCommand : public ICommand {

public:

    void setup(CLI::App &app) override;
};