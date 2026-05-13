#include "core/repository.hpp"

#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

namespace core {

bool Repository::init(
    const std::string &path
) {

    try {

        fs::path repoPath =
            fs::path(path) / ".dagit";

        if (fs::exists(repoPath)) {

            std::cout
                << "Repository already exists\n";

            return false;
        }

        fs::create_directory(repoPath);

        fs::create_directory(
            repoPath / "objects"
        );

        fs::create_directory(
            repoPath / "staging"
        );

        fs::create_directory(
            repoPath / "commits"
        );
        

        std::cout
            << "Initialized empty DAGit repository in "
            << repoPath
            << "\n";

        return true;

    } catch (
        const fs::filesystem_error &e
    ) {

        std::cerr
            << "Error: "
            << e.what()
            << "\n";

        return false;
    }
}

}