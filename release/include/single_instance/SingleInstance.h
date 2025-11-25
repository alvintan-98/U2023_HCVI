#pragma once
#include <memory>
#include <vector>
#include <string>

#pragma GCC visibility push(default)
namespace stgcore {
    /// This class uses a Unix Abstract socket with the provided name to enforce a single instance of the process
    /// It is up to the caller on how they want to enforce this (ie. with a for loop + sleeping, or exiting with an error, etc.)
    /// Example usage:
    /// SingleInstance singleInstance;
    /// singleInstance.setName("single-instance-program");
    /// for(size_t it = 0; it < 60; ++it)
    /// {
    ///     if (singleInstance.IsSingle())
    ///         break;
    ///     sleep(1);
    /// }
    /// To see the abstract sockets, use: lsof -U
    struct SingleInstance
    {
        SingleInstance();
        SingleInstance(std::string const& name);
        ~SingleInstance();

        /// Sets the shared name for this instance
        /// Must be set either by the constructor or here before calling isSingle
        void setName(std::string const& name);
        /// Returns true if we are a single instance
        /// Must be called at least once to ensure a single instance
        bool isSingle();

        struct Process
        {
            std::string name;
            pid_t       pid;
        };
        /// This returns a list of the processes currently holding onto the abstract socket with the same name
        std::vector<Process> conflictingProcesses() const;

    private:
        struct Data;
        std::unique_ptr<Data> data;
    };
}
#pragma GCC visibility pop
