#include "core/object_store.hpp"
#include "core/hash_utils.hpp"

#include <filesystem>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

std::string store_object(
    const std::string &content
) {

    std::string hash =
        sha1_hash(content);

    std::string dir =
        ".dagit/objects/" +
        hash.substr(0, 2);

    std::string path =
        dir + "/" +
        hash.substr(2);

    fs::create_directories(dir);

    std::ofstream out(path);

    out << content;

    out.close();

    return hash;
}

std::string read_object(
    const std::string &hash
) {

    std::string path =
        ".dagit/objects/" +
        hash.substr(0, 2) +
        "/" +
        hash.substr(2);

    std::ifstream in(path);

    std::stringstream buffer;

    buffer << in.rdbuf();

    return buffer.str();
}