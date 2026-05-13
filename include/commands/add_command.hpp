#pragma once

#include "icommand.hpp"
#include "core/hash_utils.hpp"

#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

class AddCommand : public ICommand {
public:

    void setup(CLI::App &app) override {

        auto filename = std::make_shared<std::string>();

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
                std::cout << "Not a DAGit repository\n";
                return;
            }

            if (!fs::exists(*filename)) {
                std::cout << "File not found\n";
                return;
            }

            std::ifstream in(*filename);

std::stringstream buffer;

buffer << in.rdbuf();

std::string content = buffer.str();

in.close();

std::string hash =
    sha1_hash(content);

std::string dir =
    ".dagit/objects/" +
    hash.substr(0, 2);

std::string objectPath =
    dir + "/" +
    hash.substr(2);

fs::create_directories(dir);

std::ofstream out(objectPath);

out << content;

out.close();
fs::copy_file(
    *filename,
    ".dagit/staging/" + *filename,
    fs::copy_options::overwrite_existing
);

std::cout << "Stored object "
          << hash
          << "\n";

            std::cout << "Added "
                      << *filename
                      << " to staging area\n";
        });
    }
};