#include "commands/add_command.hpp"
#include "core/object_store.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

namespace fs = std::filesystem;

void AddCommand::setup(CLI::App &app) {

    auto filename =
        std::make_shared<std::string>();

    auto *sub = app.add_subcommand(
        "add",
        "Add file to staging area"
    );

    sub->add_option(
        "file",
        *filename,
        "File to add"
    )->required();

    sub->callback([filename]() {

        if (!fs::exists(".dagit")) {

            std::cout
                << "Not a DAGit repository\n";

            return;
        }

        if (!fs::exists(*filename)) {

            std::cout
                << "File not found\n";

            return;
        }

        std::ifstream in(*filename);

        std::stringstream buffer;

        buffer << in.rdbuf();

        std::string content =
            buffer.str();

        in.close();

        std::string hash =
            store_object(content);

        fs::create_directories(
            ".dagit/staging"
        );

        fs::copy_file(
            *filename,
            ".dagit/staging/" + *filename,
            fs::copy_options::overwrite_existing
        );

        std::cout
            << "Stored object "
            << hash
            << "\n";

        std::cout
            << "Added "
            << *filename
            << " to staging area\n";
    });
}