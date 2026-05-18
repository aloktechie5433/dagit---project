#include "core/commit.hpp"
#include "core/tree.hpp"
#include "core/object_store.hpp"

#include <filesystem>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

std::string get_head() {

    std::ifstream in(".dagit/HEAD");

    if (!in.is_open()) {
        return "";
    }

    std::string oid;

    std::getline(in, oid);

    return oid;
}

void set_head(
    const std::string &oid
) {

    std::ofstream out(".dagit/HEAD");

    out << oid;

    out.close();
}

std::string create_commit(
    const std::string &message
) {

    std::string treeHash =
        write_tree();

    std::string parent =
        get_head();

    std::stringstream commitContent;

    commitContent
        << "tree "
        << treeHash
        << "\n";

    if (!parent.empty()) {

        commitContent
            << "parent "
            << parent
            << "\n";
    }

    commitContent
        << "\n"
        << message;

    std::string commitHash =
        store_object(
            commitContent.str()
        );

    set_head(commitHash);

    return commitHash;
}