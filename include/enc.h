#ifndef CLI_H
#define CLI_H


#include <string>
#include <fstream>
#include <sys/stat.h>
#include <unistd.h>
#include "session.h"

class Enc {
public:
    Enc();
    bool login();
    bool logout();
    bool project(const std::string& projectName);
    bool deactivate();
    bool setup();
    bool is_logged_in() const;
    std::string current_project() const;
    Session session_;

private:
    void save_session();
    void load_session();
    void clear_session();
  
    std::string session_file_ = ".temp/session.dat";

    bool run_gocryptfs(const std::string& args);
    bool run_fusermount(const std::string& target);
};

#endif // CLI_H
