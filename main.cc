#include <iostream>
#include <map>
#include <functional>
#include "include/enc.h"

int main(int argc, char* argv[]) {
    Enc enc; // Create an instance of the Enc class to manage ENC operations

    // Check if at least one argument (the command) is provided
    if (argc < 2) {
        std::cout << "Usage: enc <command> [args]" << std::endl;
        return 1;
    }

    std::string cmd = argv[1]; // Store the command provided by the user

    // Command map for better management: maps command strings to lambda functions
    std::map<std::string, std::function<int()>> commands;

    // Define the "prompt" command: prints current ENC context
    commands["prompt"] = [&]() {
        if (enc.is_logged_in()) {
            std::string project = enc.current_project();
            std::cout << (project.empty() ? "enc" : project) << std::endl;
            return 0;
        }
        return 1; // Return error code if not logged in
    };

    // Define the "login" command: logs into ENC master session
    commands["login"] = [&]() { enc.login(); return 0; };

    // Define the "logout" command: logs out from ENC master session
    commands["logout"] = [&]() { enc.logout(); return 0; };

    // Define the "project" command: selects a project by name
    commands["project"] = [&]() {
        if (argc < 3) {
            std::cerr << "Error: project name required" << std::endl;
            return 1;
        }
        enc.project(argv[2]);
        return 0;
    };

    // Define the "deactivate" command: deactivates the current project
    commands["deactivate"] = [&]() { enc.deactivate(); return 0; };

    // Define the "init" command: initializes encryption for a given project path
    commands["init"] = [&]() {
        if (argc < 3) {
            std::cerr << "Error: path required" << std::endl;
            return 1;
        }
        std::cout << "Initialising encryption for project " << argv[2] << std::endl;
        return 0;
    };

    // Define the "setup" command: performs the initial ENC setup (vault and config creation)
    commands["setup"] = [&]() { 
        bool result = enc.setup(); 
        if (!result) {
            std::cerr << "❌ ENC setup failed! Please check the error messages above." << std::endl;
        }
        return result ? 0 : 1; 
    };

    // Define the "--help" command: shows available commands and usage
    commands["--help"] = [&]() {
        std::cout << "ENC Command Line Tool\n\n"
                  << "Usage:\n"
                  << "  enc setup               Setup ENC vault and config\n"
                  << "  enc login               Login to ENC master\n"
                  << "  enc logout              Logout from ENC master\n"
                  << "  enc project <name>      Select a project\n"
                  << "  enc deactivate          Deactivate the current project\n"
                  << "  enc init <path>         Initialise encryption for a project\n"
                  << "  enc prompt              Output the current ENC context\n"
                  << "  enc --help              Show this help message\n";
        return 0;
    };

    // Execute the matched command
    auto it = commands.find(cmd);
    if (it != commands.end()) {
        return it->second(); // Call the command's associated function
    } else {
        // If the command is unknown, display an error and usage suggestion
        std::cout << "Unknown command: " << cmd << std::endl;
        std::cout << "Use 'enc --help' to see available commands." << std::endl;
        return 1;
    }
}