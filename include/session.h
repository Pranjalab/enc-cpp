#pragma once
#include <string>
#include <map>
#include <iostream>

class Session {
public:
    Session();
    std::string createNew(const std::string& sessionName, const std::string& runMasterPath);
    bool save(const std::string& filePath);
    bool load(const std::string& filePath);
    void end();
    bool isActive() const;

    void setIsLoggedIn(bool loggedIn);
    bool isLoggedIn() const;
    void setCurrentProject(const std::string& projectName);
    std::string currentProject() const;
    void setLogFilePath(const std::string& path);
    std::string logFilePath() const;
    bool serializeToOstream(std::ostream* output) const;
    bool parseFromIstream(std::istream* input);

    std::string sessionId;
    std::map<std::string, std::string> projectDict;
    std::string sessionName;
    long loginTime;

private:
    bool active;
    bool loggedIn = false;
    std::string currentProjectName;
    std::string logFile;
};