#include "../include/enc.h"
#include <iostream>
#include <fstream>
#include <sys/stat.h>
#include <unistd.h> // For rmdir
#include <string>
#include <filesystem>
#include <sys/wait.h>
#include "../include/context.h"


namespace fs = std::filesystem;

Enc::Enc() {
    // You can initialize session_ here if needed
}

bool Enc::setup() {
    std::cout << "🔧 Setting up ENC vault..." << std::endl;

    Context ctx;
    if (!ctx.setup()) {
        std::cout << "⚠️ ENC project already set up or failed to set up.\n";
        return false;
    }

    std::string vaultMaster, runMaster;
    ctx.getMasterPaths(vaultMaster, runMaster);

    // 1) Pre-flight: ensure gocryptfs is available
    {
        int status = system("gocryptfs -version > /dev/null 2>&1");
        if (!(WIFEXITED(status) && WEXITSTATUS(status) == 0)) {
            std::cerr << "❌ gocryptfs not found. Please install it and re-run setup." << std::endl;
            return false;
        }
    }

    try {
        std::cout << "🔒 Initializing ENC vault using gocryptfs..." << std::endl;

        std::cout << "📁 Vault master path: " << vaultMaster << std::endl;

        // 2) Initialize the encrypted vault directory (forward mode)
        if (!run_gocryptfs(std::string("-init \"") + vaultMaster + "\"")) {
            throw std::runtime_error("gocryptfs init failed");
        }

        // 3) Mount vault → run to seed initial config.json
        std::cout << "📁 Seeding initial master config..." << std::endl;

        // Ensure the mountpoint exists (must exist & be empty for gocryptfs)
        fs::create_directories(runMaster);
        std::cout << "📁 Created master run dir !" << std::endl;


        if (!run_gocryptfs(std::string("\"") + vaultMaster + "\" \"" + runMaster + "\"")) {
            throw std::runtime_error("failed to mount vault to seed config");
        }

        // Create runMaster/config.json with minimal structure if missing
        {
            const std::string cfg = runMaster + "/config.json";
            if (!fs::exists(cfg)) {
                std::ofstream out(cfg, std::ios::out | std::ios::trunc);
                out << "{ \"project\": {} }\n";
                out.close();
            }
        fs::create_directories(runMaster + "/session");
        std::cout << "📁 Created runMaster/session !" << std::endl;
        }

        // 4) Unmount after seeding
        if (!run_fusermount(runMaster)) {
            std::cerr << "⚠️ Warning: failed to unmount after seeding. You may need to unmount manually." << std::endl;
        }

        std::cout << "✅ Setup complete." << std::endl;
        return true;

    } catch (const std::exception &ex) {
        std::cerr << "❌ Setup failed: " << ex.what() << std::endl;
        // Attempt cleanup
        run_fusermount(runMaster);
        fs::remove_all(runMaster);
        fs::remove_all(vaultMaster);
        return false;
    }
}



bool Enc::login() {
    Context ctx;

    // 1) Check master mount point availability
    if (!ctx.check_master_dir()) {
        std::cout << "⚠️  Master mount point is not available. Run 'enc setup' first.\n";
        return false;
    }

    // 2) Ensure context.bin exists
    if (!ctx.check_context_file()) {
        std::cerr << "❌ Context file not found. Please run 'enc setup' first.\n";
        return false;
    }

    // 3) Load context file
    if (!ctx.load_from_file()) {
        std::cerr << "❌ Failed to load context file.\n";
        return false;
    }

    // 4) If master_session already present, inform the user and exit
    if (!ctx.get_master_session().empty()) {
        std::cout << "⚠️  Master session is already running: " << ctx.get_master_session() << "\n";
        return false;
    }

    // 5) Get master vault & run paths and mount
    std::string vaultMaster, runMaster;
    ctx.getMasterPaths(vaultMaster, runMaster);
    if (vaultMaster.empty() || runMaster.empty()) {
        std::cerr << "❌ Context missing master paths. Please re-run 'enc setup'.\n";
        return false;
    }

    if (!run_gocryptfs("\"" + vaultMaster + "\" \"" + runMaster + "\"")) {
        std::cerr << "❌ Failed to mount master vault.\n";
        return false;
    }

    // 6) Create a master session and persist it under runMaster/session; get path back
    std::string sessionFile = session_.createNew("MasterSession", runMaster);
    session_.setIsLoggedIn(true);
    if (sessionFile.empty()) {
        std::cerr << "❌ Failed to create or save session file.\n";
        return false;
    }

    // 7) Update context with the session file path and persist
    ctx.set_session_path(sessionFile);
    ctx.set_current_context("master");
    if (!ctx.save_to_file()) {
        std::cerr << "❌ Failed to update context with session info.\n";
        return false;
    }

    std::cout << "🔓 Master login successful. Session: " << "\n";
    return true;
}

bool Enc::logout() {
    std::string vaultMaster, runMaster;
    Context ctx;
    ctx.getMasterPaths(vaultMaster, runMaster);

    std::string sessionDir = runMaster + "/session";

    // Check if session file exists
    bool hasSession = false;
    std::string sessionFile;
    if (fs::exists(sessionDir)) {
        for (auto &p : fs::directory_iterator(sessionDir)) {
            if (p.is_regular_file() && p.path().extension() == ".bin") {
                sessionFile = p.path();
                hasSession = true;
                break;
            }
        }
    }

    if (!hasSession) {
        // No session file, unmount directly
        if (!run_fusermount(runMaster)) {
            std::cerr << "\033[31mFailed to unmount master vault.\033[0m" << std::endl;
        }
        // Remove context.txt if present
        fs::remove(runMaster + "/context.txt");
        std::cout << "\033[32mMaster vault unmounted (no session found).\033[0m" << std::endl;
        return true;
    }

    // Load session file
    if (!session_.load(sessionFile)) {
        std::cerr << "\033[31mFailed to load session file.\033[0m" << std::endl;
        return false;
    }

    // Deactivate active project if any
    if (!session_.currentProject().empty()) {
        std::cout << "\033[32mDeactivating project " << session_.currentProject() << "\033[0m" << std::endl;
        session_.setCurrentProject("");
        // Add project deactivation time if needed
    }

    // Save final session state
    session_.setIsLoggedIn(false);
    session_.save(sessionFile);

    // Unmount master vault
    if (!run_fusermount(runMaster)) {
        std::cerr << "\033[31mFailed to unmount master vault.\033[0m" << std::endl;
    }

    // Delete context.txt
    fs::remove(runMaster + "/context.txt");

    std::cout << "\033[32mLogout complete. Master vault unmounted.\033[0m" << std::endl;
    return true;
}

bool Enc::project(const std::string& projectName) {
    if (session_.isLoggedIn()) {
        session_.setCurrentProject(projectName);
        save_session();
        std::cout << "\033[32mDecrypting project " << projectName << "\033[0m" << std::endl;
        return true;
    } else {
        std::cout << "\033[31mYou need to be logged in to select a project.\033[0m" << std::endl;
        return false;
    }
}

bool Enc::deactivate() {
    // must be logged in to deactivate a project
    if (!session_.isLoggedIn()) {
        std::cout << "\033[31mYou need to be logged in to deactivate a project.\033[0m" << std::endl;
        return false;
    }
    // must have a current project
    if (session_.currentProject().empty()) {
        std::cout << "\033[31mNo active project to deactivate.\033[0m" << std::endl;
        return false;
    }
    // deactivate current project
    std::cout << "\033[32mEncrypting project " << session_.currentProject() << "\033[0m" << std::endl;
    session_.setCurrentProject("");
    save_session();
    return true;
}

void Enc::save_session() {
    // Create .temp directory if it doesn't exist
    mkdir(".temp", 0700);
    std::fstream output(session_file_, std::ios::out | std::ios::trunc | std::ios::binary);
    if (!session_.serializeToOstream(&output)) {
        std::cerr << "\033[31mFailed to write session.\033[0m" << std::endl;
    }
}



void Enc::clear_session() {
    if (remove(session_file_.c_str()) != 0) {
        // It's okay if the file doesn't exist
    }
    // Also remove the temp directory if it's empty
    rmdir(".temp");
}

bool Enc::is_logged_in() const {
    return session_.isLoggedIn();
}

std::string Enc::current_project() const {
    // Return the current project if any (from session_.currentProject or blank)
    return session_.currentProject();
}

bool Enc::run_gocryptfs(const std::string& args) {
    std::string command = "gocryptfs " + args;
    int status = system(command.c_str());
    return WIFEXITED(status) && WEXITSTATUS(status) == 0;
}

// Run fusermount to unmount a FUSE mount
bool Enc::run_fusermount(const std::string& target) {
    std::string command = "fusermount -u \"" + target + "\"";
    int status = system(command.c_str());
    return WIFEXITED(status) && WEXITSTATUS(status) == 0;
}
