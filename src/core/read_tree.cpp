#include "core/read_tree.hpp"
#include "core/object_store.hpp"

#include <fstream>
#include <sstream>

void read_tree(
    const std::string &treeHash
) {

    std::string treeContent =
        read_object(treeHash);

    std::stringstream ss(treeContent);

    std::string type;
    std::string hash;
    std::string filename;

    while (ss >> type >> hash >> filename) {

        std::string blobContent =
            read_object(hash);

        std::ofstream out(filename);

        out << blobContent;

        out.close();
    }
}