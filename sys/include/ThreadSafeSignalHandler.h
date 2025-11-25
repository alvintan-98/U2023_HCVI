#pragma once
#include <signal.h>
#include <unistd.h>
#include <functional>
#include <vector>
#include <thread>
#include <sys/wait.h>


namespace LTXC {
    // Uses sigwaitinfo for thread safe signal handling
    // It works by blocking the signals we want to handle
    // and instead wait on those signals in another thread to handle them
    struct ThreadSafeSignalHandler
    {
        ThreadSafeSignalHandler(
            std::function<void(siginfo_t const&)> cb,
            std::vector<int> const&               signals)
            : callback(cb)
        {
            // setup for sigwait
            // This creates a set of signals we will be blocking
            // We block them so that sigwaitinfo will get them instead
            sigemptyset(&sigset);
            for (int sigNum : signals)
                sigaddset(&sigset, sigNum);
            pthread_sigmask(SIG_BLOCK, &sigset, NULL); // block the signal to wait with sigwait
            // start itself in a thread and detach the thread so we don't need to join it
            // when we exit.
            detachedThread = std::thread(std::ref(*this));
            detachedThread.detach();
        }
        void unblock() const
        {
            pthread_sigmask(SIG_UNBLOCK, &sigset, NULL);
        }
        void operator()()
        {
            while (1)
            {
                siginfo_t info;
                int       sigNum;

                TEMP_FAILURE_RETRY(sigNum = sigwaitinfo(&sigset, &info));
                if (sigNum == -1)
                    continue;

                if (callback)
                    callback(info);
            }
        }

    private:
        std::function<void(siginfo_t const&)> callback;
        std::thread detachedThread;

        sigset_t sigset;
    };
}
