#include "Fuse.h"
#include <thread>
#include <chrono>
#include <unistd.h>
#include <string>
#include <filesystem>
#include <boost/process.hpp>
#include <valgrind/valgrind.h>

using namespace std;
namespace fs = std::filesystem;
namespace bp = boost::process;

using namespace std::chrono_literals;

namespace {
    struct Globals
    {
        Globals() { }
        std::string mountPath;
    };

    Globals& globals()
    {
        static Globals* instance = new Globals();
        return *instance;
    }
}

namespace stgcore { namespace RestrictedFileAccessFuse {
    void Mount(const string& path)
    {
        if (path.empty())
            throw runtime_error("Cannot attempt Fuse mount with empty string");

        auto& data = globals();
        if (!data.mountPath.empty())
            return;

        data.mountPath = path;

        string command = getenv("CUSTOMER_DIR") != NULL ? getenv("CUSTOMER_DIR") : "";
        if (command.empty())
            throw runtime_error("Could not find ev_fmon executable, CUSTOMER_DIR not set");

        command += "/bin/ev_fmon";
        if (!fs::exists(command))
            throw runtime_error("Could not find ev_fmon executable, CUSTOMER_DIR not set");

        try
        {
            // We're assuming trace-children was set to yes, which we normally set
            struct ValgrindContext
            {
                ValgrindContext()
                {
                    VALGRIND_CLO_CHANGE("--trace-children=no");
                }
                ~ValgrindContext()
                {
                    VALGRIND_CLO_CHANGE("--trace-children=yes");
                }
            } vgCtx {};
            // In case we end up with a mount that already exists, clean it up before attempting to read a file from under it
            // Note that fusermount3 can not be ran under valgrind due to setuid
            bp::system("/usr/bin/fusermount3", "-quz", data.mountPath, bp::std_out > bp::null, bp::std_err > bp::null);
            fs::remove(data.mountPath);
        }
        catch (std::exception& ex)
        {
            throw runtime_error("Could not clean up previous mount directory: " + data.mountPath + " - error: " + ex.what());
        }

        auto fmonChild = bp::child(command, data.mountPath, bp::std_out > bp::null, bp::std_err > bp::null, bp::std_in.close(), bp::limit_handles);

        std::error_code ec;
        std::string     readyFile = (fs::path(path) / ".ready").string();
        for (size_t it = 0; it < 600 && fmonChild.running(); ++it)
        {
            try
            {
                if (fs::exists(readyFile, ec))
                    break;
            }
            catch (std::exception&)
            {
            }
            std::this_thread::sleep_for(100ms);
        }

        if (!fmonChild.running())
        {
            fmonChild.wait();
            int code = fmonChild.exit_code();
            throw runtime_error("ev_fmon service exited early with error code " + std::to_string(code));
        }
        else
        {
            fmonChild.detach();
        }
    }

}}