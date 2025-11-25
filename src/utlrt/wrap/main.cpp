#include <unistd.h>
#include <pwd.h>
#include <string>
#include <sstream>
#include <iostream>
#include <boost/filesystem.hpp>
namespace bfs = boost::filesystem;

#include <boost/algorithm/string/split.hpp>
#include <boost/algorithm/string/classification.hpp>

#include <boost/utility/string_view.hpp>

#include "single_instance/SingleInstance.h"

namespace
{
    // Search for utlrtmain in LTX_PATH followed by the same directory as this exe
    std::string search()
    {
        const bfs::path UTLRT_NAME = "utlrtmain";
        const char * LTXPATH = getenv("LTXPATH");
        if (LTXPATH)
        {
            std::vector<bfs::path> paths;
            boost::split(paths, LTXPATH, boost::is_any_of(":"), boost::token_compress_on);

            for(auto & path : paths)
            {
                bfs::path exePath = path / UTLRT_NAME;
                if (::access(exePath.c_str(), R_OK|X_OK) == 0)
                {
                    return exePath.string();
                }
            }
        }

        const bfs::path self = bfs::read_symlink("/proc/self/exe").parent_path();
        bfs::path path = self / UTLRT_NAME;
        if (::access(path.c_str(), R_OK|X_OK) == 0)
            return path.string();

        throw std::runtime_error("Could not locate utlrtmain");
    }

    // Get the username
    std::string getUserName()
    {
        auto bufsize = sysconf(_SC_GETPW_R_SIZE_MAX);
        if (bufsize == -1)          /* Value was indeterminate */
            bufsize = 16384;        /* Should be more than enough */

        std::vector<char> buffer(bufsize);
        struct passwd pwd;
        struct passwd *result = NULL;

        std::string name = "nobody";
        getpwuid_r(getuid(), &pwd, &buffer.front(), bufsize, &result);
        if (result)
            name = result->pw_name;
        return name;
    }

    // Get the /tmp/unison_username pas
    bfs::path getTmpPath()
    {
        bfs::path tmp = bfs::temp_directory_path();
        bfs::path parentPath = tmp;
        parentPath /= "unison_" + getUserName();
        return parentPath;
    }

    // Make a unique dir name
    bfs::path getLibDirName()
    {
        return "/mounts/" + std::to_string(getpid());
    }
}

int main(int argc, char * argv[])
{
    std::string path;
    try
    {
        path = search();
    }
    catch(std::exception & ex)
    {
        std::cerr << ex.what() << "\n";
        return 1;
    }

    std::string newLD_LIBRARY_PATH;
    const char * LD_LIBRARY_PATH = getenv("LD_LIBRARY_PATH");
    if(LD_LIBRARY_PATH)
    {
        newLD_LIBRARY_PATH = LD_LIBRARY_PATH;
        newLD_LIBRARY_PATH += ':';
    }

    // LD_LIBRARY_PATH entries need to exist before dlopen is called
    // otherwise the dynamic linker will remove them from the path
    auto tmpPath = getTmpPath();
    auto libPath = tmpPath / getLibDirName();
    try
    {
        boost::system::error_code ec;
        bfs::create_directories(libPath, ec);
        bfs::permissions(tmpPath, bfs::all_all, ec);
        bfs::permissions(libPath, bfs::all_all, ec);
    }
    catch(std::exception&)
    {
    }
    newLD_LIBRARY_PATH += libPath.string();
    // Update LD_LIBRARY_PATH
    setenv("LD_LIBRARY_PATH", newLD_LIBRARY_PATH.c_str(), 1);
    // Store the UNSO path for utlrt to use
    setenv("UNISON_UNSO_PATH", libPath.c_str(), 1);

    // Due to EVXA allowing for utlrt to start while a previous utlrt for a tester is still unloading,
    // we'll use a named semaphore with timeout to wait for that previous utlrt to exit
    // Search for the tester name in argv
    const char * testerName = nullptr;
    for(int it = 1; it < argc; ++it)
    {
        boost::string_view sv(argv[it] ? : "");
        if (sv == "-tname" && (it+1) < argc)
        {
            testerName = argv[it+1];
            break;
        }
    }

    // This object needs to live forever (ie. up to the execv where is is never destroyed)
    // so that the abstract socket can be inherited by utlrtmain
    stgcore::SingleInstance singleInstance;
    try
    {
        // With the tester name above, use SingleInstance to wait until any previous
        // utlrt's (and subprocesses) with the same tester name have all exited
        if (testerName)
        {
            std::stringstream strm;
            strm << "single-utlrt-" << testerName;
            singleInstance.setName(strm.str());

            constexpr size_t count = 15;
            for(size_t it = 0; it < count; ++it)
            {
                if (singleInstance.isSingle())
                    break;
                sleep(1);
                if (it == (count-1))
                {
                    std::cerr << "Waited " << count << " seconds for previous Unison session to exit, continuing\n";
                    auto procs = singleInstance.conflictingProcesses();
                    if (!procs.empty())
                    {
                        std::cerr << "The following processes were still running from the previous session and may need to be manually killed:\n";
                        for(auto & proc : procs)
                        {
                            std::cerr << "    " << proc.name << " (pid: " << proc.pid << ")\n";
                        }
                    }
                }
            }
        }
    }
    // Ignore any error conditions and just continue loading unison
    catch(std::exception&)
    {}

    char ** args = new char*[argc+1]();
    for(int it = 0; it < argc; ++it)
        args[it] = argv[it];
    args[argc] = nullptr;

    return execv(path.c_str(), args);
}
