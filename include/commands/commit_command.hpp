#pragma once

#include "icommand.hpp"
#include "core/hash_utils.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

namespace fs = std::filesystem;

class CommitCommand : public ICommand {

public:

    void setup(CLI::App &app) override {

        auto message =
            std::make_shared<std::string>();

        auto *sub = app.add_subcommand(
            "commit",
            "Create commit object"
        );

        sub->add_option(
            "-m",
            *message,
            "Commit message"
        )->required();

        sub->callback([message]() {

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

            std::string commitData =
                "tree " +
                treeHash +
                "\n\n" +
                *message;

            std::string commitHash =
                sha1_hash(commitData);

            std::string dir =
                ".dagit/objects/" +
                commitHash.substr(0, 2);

            std::string objectPath =
                dir + "/" +
                commitHash.substr(2);

            fs::create_directories(dir);

            std::ofstream out(objectPath);

            out << commitData;

            out.close();

            std::cout
                << "Stored commit object "
                << commitHash
                << "\n";
        });
    }
};