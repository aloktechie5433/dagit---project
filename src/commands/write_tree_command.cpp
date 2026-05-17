#include "commands/write_tree_command.hpp"
#include "core/tree.hpp"

#include <iostream>

void WriteTreeCommand::setup(CLI::App &app) {

    auto *sub = app.add_subcommand(
        "write-tree",
        "Create tree object"
    );

    sub->callback([]() {

        std::string hash =
            write_tree();

        std::cout
            << "Stored tree object "
            << hash
            << "\n";
    });
}