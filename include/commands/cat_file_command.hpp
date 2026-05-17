#pragma once

#include "icommand.hpp"

class CatFileCommand : public ICommand {

public:

    void setup(CLI::App &app) override;
};