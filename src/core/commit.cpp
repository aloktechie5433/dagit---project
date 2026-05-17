#include "core/commit.hpp"
#include "core/tree.hpp"
#include "core/object_store.hpp"

std::string create_commit(
    const std::string &message
) {

    std::string treeHash =
        write_tree();

    std::string commitData =
        "tree " +
        treeHash +
        "\n\n" +
        message;

    return store_object(commitData);
}