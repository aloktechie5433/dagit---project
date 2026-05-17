#include "commands/hash_object_command.hpp"
#include "core/object_store.hpp"

#include <fstream>
#include <iostream>
#include <sstream>

void HashObjectCommand::setup(CLI::App &app) {

    auto filename =
        std::make_shared<std::string>();

    auto *sub = app.add_subcommand(
        "hash-object",
        "Hash file and store object"
    );

    sub->add_option(
        "file",
        *filename
    )->required();

    sub->callback([filename]() {

        std::ifstream in(*filename);

        std::stringstream buffer;

        buffer << in.rdbuf();

        std::string content =
            buffer.str();

        std::string hash =
            store_object(content);

        std::cout
            << hash
            << "\n";
    });
}