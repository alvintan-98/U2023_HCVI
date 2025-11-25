#pragma once
#include <string>

#pragma GCC visibility push(default)
namespace stgcore { namespace FileAPI {
    struct Progress
    {
       virtual void BeginFileCopy (std::string const& filename, bool runningTar) const {};
       virtual void EndFileCopy(std::string const& filename, bool runningTar) const {};
       //Errors will be thrown
       virtual void Warning(std::string const&) const {};
       virtual void Info(std::string const&) const {};
    };

    // Throw to cancel excution when call back is called.
    struct Cancel : public std::exception
    {
    };
}}
#pragma GCC visibility pop
