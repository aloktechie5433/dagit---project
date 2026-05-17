#include "commands/commit_command.hpp"
#include "core/commit.hpp"

#include <iostream>

void CommitCommand::setup(CLI::App &app) {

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

        std::string hash =
            create_commit(*message);

        std::cout
            << "Stored commit object "
            << hash
            << "\n";
    });
}