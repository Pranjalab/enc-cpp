#ifndef CONTEXT_H
#define CONTEXT_H

#include <string>
#include <ctime>
#include "context.pb.h"

class Context {
public:
    Context();

    bool setup();

    bool check_work_dir();
    bool check_master_dir();
    bool check_context_file();
    bool load_from_file();
    bool save_to_file() const;
    std::string get_master_session() const;
    void getMasterPaths(std::string &vaultMaster, std::string &runMaster) const;
    void set_session_path(const std::string& path);
    std::time_t get_setup_time() const;
    std::string get_setup_user() const;
    std::string get_context_file() const;
    void set_current_context(const std::string &ctx);
    std::string get_current_context() const;

private:
    std::string master_session_;
    std::string vault_master_path_;
    std::string run_master_path_;
    std::string session_path_;
    std::time_t setup_time_;
    std::string setup_user_;
    std::string context_;


    ContextProto data_;
};

#endif // CONTEXT_H
