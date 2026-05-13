#pragma once

#include "icommand.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>

namespace fs = std::filesystem;

class CatFileCommand : public ICommand {

public:

    void setup(CLI::App &app) override {

        auto hash =
            std::make_shared<std::string>();

        auto *sub = app.add_subcommand(
            "cat-file",
            "Display object content"
        );

        sub->add_option(
            "hash",
            *hash,
            "Object hash"
        )->required();

        sub->callback([hash]() {

            if (hash->size() < 3) {

                std::cout
                    << "Invalid hash\n";

                return;
            }

            std::string dir =
                ".dagit/objects/" +
                hash->substr(0, 2);

            std::string objectPath =
                dir + "/" +
                hash->substr(2);

            if (!fs::exists(objectPath)) {

                std::cout
                    << "Object not found\n";

                return;
            }

            std::ifstream in(objectPath);

            std::cout
                << in.rdbuf();
        });
    }
};