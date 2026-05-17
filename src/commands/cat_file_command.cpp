#include "commands/cat_file_command.hpp"
#include "core/object_store.hpp"

#include <iostream>

void CatFileCommand::setup(CLI::App &app) {

    auto hash =
        std::make_shared<std::string>();

    auto *sub = app.add_subcommand(
        "cat-file",
        "Display object contents"
    );

    sub->add_option(
        "hash",
        *hash,
        "Object hash"
    )->required();

    sub->callback([hash]() {

        std::string content =
            read_object(*hash);

        std::cout
            << content
            << "\n";
    });
}