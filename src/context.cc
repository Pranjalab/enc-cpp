#include "context.h"

#include <iostream>
#include <filesystem>
#include <cstdlib>

#include <chrono>
#include <ctime>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <unistd.h>
#include <pwd.h>

#include "context.pb.h"

namespace {
static inline std::string default_home() {
    const char* home = std::getenv("HOME");
    return home ? (std::string(home) + "/.local/share/enc") : std::string();
}
}


Context::Context() : setup_time_(0) {}

bool Context::setup() {
    // Try to get home dir from secret
    std::string workDir;
    if (check_work_dir()) {
        std::cerr << "⚠️ ENC project is already set up.\n";
        return false;
    }

    // Compute and create the ENC home directory
    const char* home = getenv("HOME");
    if (!home) {
        std::cerr << "❌ HOME environment variable not set.\n";
        return false;
    }
    workDir = std::string(home) + "/.local/share/enc";

    vault_master_path_ = workDir + "/vault/master";
    run_master_path_ = workDir + "/.run/master";

    // Persist ENC home within this process via environment
    if (setenv("ENC_HOME", workDir.c_str(), 1) != 0) {
        std::cerr << "❌ Failed to set ENC_HOME environment variable." << std::endl;
        return false;
    }

    try {
        namespace fs = std::filesystem;
        fs::create_directories(vault_master_path_);
        fs::create_directories(run_master_path_);
        std::string setupDir = workDir + "/.run/setup";
        fs::create_directories(setupDir);
        std::string contextFile = setupDir + "/context.bin";

        // Set setup time
        setup_time_ = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());

        // Set user
        struct passwd *pw = getpwuid(geteuid());
        setup_user_ = pw ? std::string(pw->pw_name) : "unknown";

        // Store context.bin using protobuf
        ContextProto proto;
        proto.set_vault_master(vault_master_path_);
        proto.set_run_master(run_master_path_);
        proto.set_username(setup_user_);
        char buf[64];
        std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", std::localtime(&setup_time_));
        proto.set_setup_time(buf);

        std::ofstream out(contextFile, std::ios::binary | std::ios::trunc);
        if (out.is_open()) {
            std::string serialized;
            proto.SerializeToString(&serialized);
            out.write(serialized.data(), serialized.size());
            out.close();
            data_ = proto;
        } else {
            std::cerr << "❌ Failed to write context.bin\n";
            return false;
        }

    } catch (const std::exception& ex) {
        std::cerr << "❌ Setup failed: " << ex.what() << "\n";
        return false;
    }

    // Populate cached members from parsed proto
    vault_master_path_ = data_.vault_master();
    run_master_path_   = data_.run_master();
    setup_user_        = data_.username();
    master_session_    = data_.master_session();

    // Parse setup_time (stored as "%Y-%m-%d %H:%M:%S") back to time_t if available
    const std::string &ts = data_.setup_time();
    if (!ts.empty()) {
        std::tm tm{};
        std::istringstream ss(ts);
        ss >> std::get_time(&tm, "%Y-%m-%d %H:%M:%S");
        if (!ss.fail()) {
            setup_time_ = std::mktime(&tm);
        }
    }

    return true;
}

std::string Context::get_master_session() const {
    return master_session_;
}

void Context::getMasterPaths(std::string &vaultMaster, std::string &runMaster) const {
    vaultMaster = vault_master_path_;
    runMaster = run_master_path_;
}

void Context::set_session_path(const std::string &path) {
    master_session_ = path;
}

std::time_t Context::get_setup_time() const {
    return setup_time_;
}

std::string Context::get_setup_user() const {
    return setup_user_;
}

bool Context::check_work_dir() {
    const char* env = std::getenv("ENC_HOME");
    std::string workDir = env ? std::string(env) : default_home();
    if (workDir.empty()) return false;
    return std::filesystem::exists(workDir);
}

bool Context::check_master_dir() {
    const char* env = std::getenv("ENC_HOME");
    std::string workDir = env ? std::string(env) : default_home();
    if (workDir.empty()) return false;
    return std::filesystem::exists(workDir + "/.run/master");
}

bool Context::check_context_file() {
    const char* env = std::getenv("ENC_HOME");
    std::string workDir = env ? std::string(env) : default_home();
    if (workDir.empty()) return false;
    std::string contextPath = workDir + "/.run/setup/context.bin";
    return std::filesystem::exists(contextPath);
}

std::string Context::get_context_file() const {
    const char* env = std::getenv("ENC_HOME");
    std::string workDir = env ? std::string(env) : default_home();
    if (workDir.empty()) return "";
    return workDir + std::string("/.run/setup/context.bin");
}

bool Context::load_from_file() {
    std::string contextPath = get_context_file();
    std::ifstream input(contextPath, std::ios::binary);
    if (!input.is_open()) {
        std::cerr << "Failed to open context file: " << contextPath << std::endl;
        return false;
    }

    std::string serialized((std::istreambuf_iterator<char>(input)), std::istreambuf_iterator<char>());
    input.close();

    if (!data_.ParseFromString(serialized)) {
        std::cerr << "Failed to parse context file: " << contextPath << std::endl;
        return false;
    }

    return true;
}

bool Context::save_to_file() const {
    std::string contextPath = get_context_file();
    std::ofstream output(contextPath, std::ios::binary | std::ios::trunc);
    if (!output.is_open()) {
        std::cerr << "Failed to open context file for writing: " << contextPath << std::endl;
        return false;
    }

    ContextProto out;

    out.set_vault_master(vault_master_path_);
    out.set_run_master(run_master_path_);
    out.set_username(setup_user_);
    if (!master_session_.empty()) {
        out.set_master_session(master_session_);
    }
    char buf[64];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", std::localtime(&setup_time_));
    out.set_setup_time(buf);

    std::string serialized;
    if (!out.SerializeToString(&serialized)) {
        std::cerr << "Failed to serialize context data." << std::endl;
        return false;
    }

    output.write(serialized.data(), serialized.size());
    output.close();
    return true;
}


void Context::set_current_context(const std::string &ctx) {
    context_ = ctx;
}

std::string Context::get_current_context() const {
    return context_;
}