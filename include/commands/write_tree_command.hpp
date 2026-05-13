#pragma once

#include "icommand.hpp"
#include "core/hash_utils.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

namespace fs = std::filesystem;

class WriteTreeCommand : public ICommand {

public:

    void setup(CLI::App &app) override {

        auto *sub = app.add_subcommand(
            "write-tree",
            "Create tree object"
        );

        sub->callback([]() {

            if (!fs::exists(".dagit")) {

                std::cout
                    << "Not a DAGit repository\n";

                return;
            }

            std::stringstream treeContent;

            for (const auto &entry :
                 fs::directory_iterator(".dagit/staging")) {

                std::string filename =
                    entry.path().filename().string();

                std::ifstream in(entry.path());

                std::stringstream buffer;

                buffer << in.rdbuf();

                std::string content =
                    buffer.str();

                std::string blobHash =
                    sha1_hash(content);

                treeContent
                    << "blob "
                    << blobHash
                    << " "
                    << filename
                    << "\n";
            }

            std::string treeData =
                treeContent.str();

            std::string treeHash =
                sha1_hash(treeData);

            std::string dir =
                ".dagit/objects/" +
                treeHash.substr(0, 2);

            std::string objectPath =
                dir + "/" +
                treeHash.substr(2);

            fs::create_directories(dir);

            std::ofstream out(objectPath);

            out << treeData;

            out.close();

            std::cout
                << "Stored tree object "
                << treeHash
                << "\n";
        });
    }
};