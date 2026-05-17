#include "core/tree.hpp"
#include "core/object_store.hpp"
#include "core/hash_utils.hpp"

#include <filesystem>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

std::string write_tree() {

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

    return store_object(treeData);
}