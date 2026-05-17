#include "commands/read_tree_command.hpp"
#include "core/read_tree.hpp"

#include <iostream>

void ReadTreeCommand::setup(CLI::App &app) {

    auto hash =
        std::make_shared<std::string>();

    auto *sub = app.add_subcommand(
        "read-tree",
        "Restore files from tree object"
    );

    sub->add_option(
        "hash",
        *hash,
        "Tree hash"
    )->required();

    sub->callback([hash]() {

        read_tree(*hash);

        std::cout
            << "Tree restored\n";
    });
}