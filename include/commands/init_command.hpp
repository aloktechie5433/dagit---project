#pragma once

#include "icommand.hpp"
#include "core/repository.hpp"

class InitCommand : public ICommand {
public:
    void setup(CLI::App &app) override {

        auto *sub = app.add_subcommand(
            "init",
            "Initialize a DAGit repository"
        );

        sub->callback([]() {
            core::Repository::init();
        });
    }
};