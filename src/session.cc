#include "session.h"
#include <fstream>
#include <ctime>
#include <filesystem>
#include <uuid/uuid.h>
#include <google/protobuf/util/time_util.h>
#include "session.pb.h"

namespace fs = std::filesystem;

Session::Session() : active(false), loginTime(0) {}

std::string Session::createNew(const std::string& sessionName, const std::string& runMasterPath) {
    uuid_t uuid;
    char uuid_str[37];
    uuid_generate(uuid);
    uuid_unparse(uuid, uuid_str);

    sessionId = uuid_str;
    this->sessionName = sessionName;
    loginTime = std::time(nullptr);
    active = true;

    // Ensure the session directory exists under the provided runMaster path
    const std::string sessionDir = runMasterPath + "/session";
    fs::create_directories(sessionDir);

    // Compose session file path and persist the current session state
    const std::string sessionFile = sessionDir + "/session_" + std::to_string(loginTime) + ".bin";
    if (!save(sessionFile)) {
        return std::string();
    }
    return sessionFile;
}

bool Session::save(const std::string& filePath) {
    SessionProto proto;
    proto.set_session_id(sessionId);
    proto.set_session_name(sessionName);
    proto.set_login_time(loginTime);

    for (auto &p : projectDict) {
        (*proto.mutable_project_dict())[p.first] = p.second;
    }

    std::ofstream out(filePath, std::ios::binary);
    if (!out) return false;
    return proto.SerializeToOstream(&out);
}

bool Session::load(const std::string& filePath) {
    std::ifstream in(filePath, std::ios::binary);
    if (!in) return false;

    SessionProto proto;
    if (!proto.ParseFromIstream(&in)) return false;

    sessionId = proto.session_id();
    sessionName = proto.session_name();
    loginTime = proto.login_time();
    projectDict.clear();
    for (auto &p : proto.project_dict()) {
        projectDict[p.first] = p.second;
    }
    active = true;
    return true;
}

void Session::end() {
    active = false;
}

bool Session::isActive() const {
    return active;
}

void Session::setIsLoggedIn(bool loggedInVal) {
    loggedIn = loggedInVal;
}

bool Session::isLoggedIn() const {
    return loggedIn;
}

void Session::setCurrentProject(const std::string& projectName) {
    currentProjectName = projectName;
}

std::string Session::currentProject() const {
    return currentProjectName;
}

void Session::setLogFilePath(const std::string& path) {
    logFile = path;
}

std::string Session::logFilePath() const {
    return logFile;
}

bool Session::serializeToOstream(std::ostream* output) const {
    SessionProto proto;
    proto.set_session_id(sessionId);
    proto.set_session_name(sessionName);
    proto.set_login_time(loginTime);
    proto.set_logged_in(loggedIn);
    proto.set_current_project(currentProjectName);


    for (auto &p : projectDict) {
        (*proto.mutable_project_dict())[p.first] = p.second;
    }

    return proto.SerializeToOstream(output);
}

bool Session::parseFromIstream(std::istream* input) {
    SessionProto proto;
    if (!proto.ParseFromIstream(input)) return false;

    sessionId = proto.session_id();
    sessionName = proto.session_name();
    loginTime = proto.login_time();
    loggedIn = proto.logged_in();
    currentProjectName = proto.current_project();
    projectDict.clear();
    for (auto &p : proto.project_dict()) {
        projectDict[p.first] = p.second;
    }
    active = true;
    return true;
}