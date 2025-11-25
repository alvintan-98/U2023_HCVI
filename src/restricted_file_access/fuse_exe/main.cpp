#include "uipc/UipcRemoteServer.h"
#include "restricted_file_access/uipc/RestrictedFileAccess.h"
#include "crash_handler/CrashHandler.h"
#include "include/ThreadSafeSignalHandler.h"
#include "fileapi/FileStream.h"
#include "encryption/EncryptionInterface.h"
#include "encryption/IsEncryptedFile.h"


#include <sys/prctl.h>
#include <fcntl.h>

#include <filesystem>
#include <chrono>
#include <string>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <atomic>

#include "fuselib.h"
#include "debug.h"

namespace fs = std::filesystem;
using namespace std::chrono_literals;

using namespace stgcore::RestrictedFileAccess;
using namespace stgcore::RestrictedFileAccessFuse;

namespace {

    std::atomic<bool> receivedExitSignal {false};


    struct NotificationsImpl : NotificationsServant
    {
        NotificationsImpl(std::function<void(std::string const&)>&& addFileCb, std::function<void(std::string const&)>&& removeFileCb)
            : addFileCb(std::move(addFileCb))
            , removeFileCb(std::move(removeFileCb))
        {
        }

        std::function<void(std::string const&)> addFileCb;
        std::function<void(std::string const&)> removeFileCb;

        virtual ~NotificationsImpl()
        {
        }

        void AddFile(std::string&& filename) override
        {
            addFileCb(filename);
        }

        void RemoveFile(std::string&& filename) override
        {
            removeFileCb(filename);
        }
    };

    std::mutex              waitMutex;
    std::condition_variable waitCv;

    void exitSignalHandler(siginfo_t const& info)
    {
        debug("got signal " + std::to_string(info.si_signo) + " from pid " + std::to_string(info.si_pid));
        receivedExitSignal = true;
        waitCv.notify_one();
    }
}


int main(int argc, char* argv[])
{
    // For uipc, ensure file descriptors for stdout, stderr, and stdout point to dev null
    {
        close(0);
        close(1);
        close(2);
        int fd = open("/dev/null", O_RDWR);
        if (fd == -1)
        {
            error("could not open /dev/null");
            // This will at least use up 3 fds to make sure uipc doesn't grab 0, 1, or 2
            dup(0);
            dup(0);
            dup(0);
        }
        else
        {
            dup2(fd, 0);
            dup2(fd, 1);
            dup2(fd, 2);
        }
        if (fd > 2)
            close(fd);
    }

    // If our parent process thread (whichever thread we were forked from - make sure it's the main thread) exits, we'll get a SIGINT:
    prctl(PR_SET_PDEATHSIG, SIGINT);

    stgcore::CommUtils::CrashHandler::getInstance()->setToolName("ev_fmon");

    int                           ret = 0;
    LTXC::ThreadSafeSignalHandler sigHandler {exitSignalHandler, {SIGTERM, SIGINT, SIGQUIT}};
    signal(SIGCHLD, SIG_DFL);

    info("ev_fmon mounting '" + std::string(argv[1]) + "' started from parent pid " + std::to_string(getppid()));
    if (argc < 2)
        return 1;
    fs::path path = argv[1];
    try
    {
        stgcore::Encryption::StartClient();
        Mount mount(
            path.string(),
            [](pid_t pid) {
                try
                {
                    return stgcore::Encryption::IsAllowedPid(pid) || stgcore::Encryption::IsAllowedPgid(getpgid(pid));
                }
                catch (std::exception& ex)
                {
                    error(ex.what());
                    return false;
                }
            },
            [](std::string const& filename, std::ios_base::openmode mode) {
                return stgcore::Encryption::CreateIOStream(filename, mode, stgcore::Encryption::StreamKey::CPPSource);
            },
            [](std::string const& filename) {
                return stgcore::Encryption::ActualFileSize(filename);
            });

        // Scope our LocalServer and Notifications object, they need to go away before the mount
        {
            // Serve our notifications object
            LTXC::Uipc::LocalServer localServer;
            auto                    notifications = std::make_shared<NotificationsImpl>(
                [&mount](std::string const& filename) {
                    mount.AddFile(filename);
                },
                [&mount](std::string const& filename) {
                    mount.RemoveFile(filename);
                });
            localServer.serve(notifications);

            stgcore::CommUtils::CrashHandler::getInstance()->addAction("connect to publisher");
            // Try connecting to the publisher
            stgcore::RestrictedFileAccess::Publisher publisher;
            std::string                              publisherConnectError; // Non-empty if we connected
            for (size_t it = 0; it < 100; ++it)
            {
                try
                {
                    publisherConnectError.clear();
                    std::string              testerName = (getenv("LTX_TESTER") ? getenv("LTX_TESTER") : "");
                    LTXC::Uipc::RemoteServer server(testerName, "stgcore_fileaccess");
                    server.resetBuffers();
                    publisher = stgcore::RestrictedFileAccess::Publisher(server, "top");
                    publisher.Subscribe(*notifications);
                    // We set the mount to ready only if we have a publisher connected
                    // If something goes wrong with the publisher, this'll cause Fuse.cpp's Mount to timeout after 60 seconds with an error
                    // We could stop the mount as well, but we want to avoid cases of utlrt trying to access files in the mount and hanging
                    mount.SetReady();
                    break;
                }
                catch (std::exception& ex)
                {
                    publisherConnectError = ex.what();
                }
                std::this_thread::sleep_for(100ms);
            }

            if (!publisherConnectError.empty())
            {
                error("failed to connect to publisher: " + publisherConnectError);
                return 1;
            }

            while (1)
            {
                std::unique_lock<std::mutex> cvLock(waitMutex);
                waitCv.wait_for(cvLock, 100ms);
                if (receivedExitSignal)
                {
                    stgcore::CommUtils::CrashHandler::getInstance()->addAction("got exit signal or parent exited");
                    debug("exiting main process run loop");
                    break;
                }
            }
        }

        stgcore::CommUtils::CrashHandler::getInstance()->addAction("cleanup");
        // Mount destructor will run here
    }
    catch (std::exception& ex)
    {
        error(ex.what());
        ret = 1;
    }

    info("exiting ev_fmon");
    return ret;
}
