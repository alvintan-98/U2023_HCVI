#include "process.h"

#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#include <sstream>
#include <string>
#include <vector>
#include <iostream>
#include <mutex>
#include <atomic>

#include <boost/foreach.hpp>


namespace stgcore { namespace LSP {

    struct Process::Data
    {
        Data()
            : pid {}
            , exitStatus {-1}
            , descriptors {-1, -1, -1}
        {
        }
        ~Data()
        {
            close();
        }

        void open(std::vector<std::string> const& args);
        void close();

        bool running();
        void wait();

        mutable std::recursive_mutex mtx;

        pid_t            pid;
        std::atomic<int> exitStatus;

        struct FileDescriptors
        {
            int in, out, err;
        } descriptors;
    };

    // Cleans up resources
    static void closePipes(int p1[], int p2[], int p3[])
    {
        ::close(p1[0]);
        ::close(p1[1]);
        ::close(p2[0]);
        ::close(p2[1]);
        ::close(p3[0]);
        ::close(p3[1]);
    }

    // Creates inputs/output pipes, forks, exec's args
    void Process::Data::open(std::vector<std::string> const& args)
    {
        // Create pipes for talking with the fork'd process streams
        // Note that pipe creates explicit read and write pipes in 0 and 1 so the
        // index used below for dup2 etc is important
        int pipeIn[2] {}, pipeOut[2] {}, pipeErr[2] {};
        if (::pipe(pipeIn) != 0 || ::pipe(pipeOut) != 0 || ::pipe(pipeErr) != 0)
        {
            // If they fail, throw and close them
            std::stringstream strm;
            strm << "pipe() failed: " << strerror(errno);
            closePipes(pipeIn, pipeOut, pipeErr);
            throw std::runtime_error(strm.str());
        }

        pid_t tmpPid = ::fork();
        // Failed:
        if (tmpPid == -1)
        {
            std::stringstream strm;
            strm << "fork() failed: " << strerror(errno);
            closePipes(pipeIn, pipeOut, pipeErr);
            throw std::runtime_error(strm.str());
        }

        // Child:
        if (tmpPid == 0)
        {
            // Using 0 for read, 1 for write
            TEMP_FAILURE_RETRY(::close(pipeIn[1]));  // Close read for stdin
            TEMP_FAILURE_RETRY(::close(pipeOut[0])); // Close write for stdout/err
            TEMP_FAILURE_RETRY(::close(pipeErr[0]));

            TEMP_FAILURE_RETRY(::dup2(pipeIn[0], STDIN_FILENO));   // Dup STDIN to write
            TEMP_FAILURE_RETRY(::dup2(pipeOut[1], STDOUT_FILENO)); // Dup STDOUT/ERR to read
            TEMP_FAILURE_RETRY(::dup2(pipeErr[1], STDERR_FILENO));

            // Close the child sides of the pipes
            TEMP_FAILURE_RETRY(::close(pipeIn[0]));
            TEMP_FAILURE_RETRY(::close(pipeOut[1]));
            TEMP_FAILURE_RETRY(::close(pipeErr[1]));

            std::vector<char*> argv;
            argv.reserve(args.size() + 1);
            BOOST_FOREACH (auto& arg, args)
            {
                argv.push_back(const_cast<char* const>(arg.data()));
            }
            argv.push_back(0);

            ::execvp(argv[0], argv.data());

            _exit(errno);
        }

        std::lock_guard<std::recursive_mutex> lock {mtx};

        // Parent
        pid = tmpPid;

        descriptors.in  = pipeIn[1];
        descriptors.out = pipeOut[0];
        descriptors.err = pipeErr[0];

        TEMP_FAILURE_RETRY(::close(pipeIn[0]));
        TEMP_FAILURE_RETRY(::close(pipeOut[1]));
        TEMP_FAILURE_RETRY(::close(pipeErr[1]));
    }

    // Close all the streams and kill the child
    void Process::Data::close()
    {
        std::lock_guard<std::recursive_mutex> lock {mtx};
        if (pid == -1)
            return;

        TEMP_FAILURE_RETRY(::close(descriptors.in));
        TEMP_FAILURE_RETRY(::close(descriptors.out));
        TEMP_FAILURE_RETRY(::close(descriptors.err));

        // Reap child if necessary
        TEMP_FAILURE_RETRY(::waitpid(pid, 0, WNOHANG));
        pid_t tmpPid = pid;
        if (!running())
            return;

        TEMP_FAILURE_RETRY(::kill(tmpPid, SIGINT));
        for (size_t it = 0; it < 5 && running(); ++it)
            usleep(10000);

        TEMP_FAILURE_RETRY(::kill(tmpPid, SIGKILL));
    }

    // Test if the child is running
    bool Process::Data::running()
    {
        std::lock_guard<std::recursive_mutex> lock {mtx};
        pid_t                                 tmpPid = pid;
        if (tmpPid == -1)
            return false;
        int   status;
        pid_t retPid = TEMP_FAILURE_RETRY(::waitpid(tmpPid, &status, WNOHANG));
        // Maybe do something else on waitpid error
        if (retPid == -1)
            return false;
        if (WIFEXITED(status))
        {
            exitStatus = status;
            pid        = -1;
        }

        if (TEMP_FAILURE_RETRY(::kill(tmpPid, 0)) == -1 && errno == ESRCH)
            return false;
        return true;
    }

    // Wait for the child to exit
    void Process::Data::wait()
    {
        std::lock_guard<std::recursive_mutex> lock {mtx};
        if (pid == -1)
            return;
        int   status;
        pid_t retPid = TEMP_FAILURE_RETRY(::waitpid(pid, &status, 0));
        // Maybe do something else on waitpid error
        if (retPid == -1)
            return;
        if (WIFEXITED(status))
        {
            exitStatus = status;
            pid        = -1;
        }
    }


    Process::Process(std::vector<std::string> const& argv)
        : data(new Process::Data {})
    {
        data->open(argv);
    }

    Process::~Process()
    {
    }

    void Process::waitUntilExit() const
    {
        data->wait();
    }

    int Process::stdin() const
    {
        return data->descriptors.in;
    }

    int Process::stdout() const
    {
        return data->descriptors.out;
    }

    int Process::stderr() const
    {
        return data->descriptors.err;
    }

    bool Process::isRunning() const
    {
        return data->running();
    }

    int Process::getExitStatus() const
    {
        return data->exitStatus;
    }

    pid_t Process::pid() const
    {
        std::lock_guard<std::recursive_mutex> lock {data->mtx};
        return data->pid;
    }

}}