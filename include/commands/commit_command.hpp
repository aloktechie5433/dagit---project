#pragma once

#include "icommand.hpp"

class CommitCommand : public ICommand {

public:

    void setup(CLI::App &app) override;
};