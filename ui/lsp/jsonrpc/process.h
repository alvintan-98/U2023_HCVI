#pragma once

#include <string>
#include <vector>
#include <memory>

#pragma GCC visibility push(default)
namespace stgcore { namespace LSP {

    struct Process
    {
        Process(std::vector<std::string> const& argv);
        ~Process();

        void waitUntilExit() const;

        int stdin() const;
        int stdout() const;
        int stderr() const;

        bool isRunning() const;
        int  getExitStatus() const;

        pid_t pid() const;

    private:
        struct Data;
        std::unique_ptr<Data> data;
    };

}}
#pragma GCC visibility pop
