#pragma once

#include "icommand.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>
#include <algorithm>

namespace fs = std::filesystem;

class LogCommand : public ICommand {
public:

    void setup(CLI::App &app) override {

        auto *sub = app.add_subcommand(
            "log",
            "Show commit history"
        );

        sub->callback([]() {

            if (!fs::exists(".dagit")) {
                std::cout << "Not a DAGit repository\n";
                return;
            }

            std::vector<fs::path> commits;

            for (const auto &entry :
                 fs::directory_iterator(".dagit/commits")) {

                commits.push_back(entry.path());
            }

            std::sort(
                commits.rbegin(),
                commits.rend()
            );

            for (const auto &commit : commits) {

                std::ifstream in(commit);

                std::cout << "====================\n";
                std::cout << commit.filename().string()
                          << "\n";
                std::cout << "====================\n";

                std::string line;

                while (std::getline(in, line)) {
                    std::cout << line << "\n";
                }

                std::cout << "\n";
            }
        });
    }
};