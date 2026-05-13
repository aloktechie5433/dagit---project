#pragma once

#include "icommand.hpp"

#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

class StatusCommand : public ICommand {
public:

    void setup(CLI::App &app) override {

        auto *sub = app.add_subcommand(
            "status",
            "Show repository status"
        );

        sub->callback([]() {

            if (!fs::exists(".dagit")) {
                std::cout << "Not a DAGit repository\n";
                return;
            }

            std::cout << "On branch main\n\n";

            std::cout << "Untracked files:\n";

            for (const auto &entry : fs::directory_iterator(".")) {

                std::string name =
                    entry.path().filename().string();

                if (name == ".dagit") {
                    continue;
                }

                std::cout << "    "
                          << name
                          << "\n";
            }
        });
    }
};