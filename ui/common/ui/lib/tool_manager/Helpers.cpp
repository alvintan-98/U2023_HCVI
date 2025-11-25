#include "UnisonPlugin.h"
#include "boost/filesystem/config.hpp"
#include "boost/filesystem/convenience.hpp"
#include <string>
#include "boost/filesystem/operations.hpp"
#include <stdexcept>

namespace fs = boost::filesystem;

namespace ToolManagerHelpers
{
    fs::path GetTesterDirectory()
    {
        const char * utPath = getenv("TOOLMANAGER_TESTER_DIR");
        fs::path dir;
        if (utPath)
        {
            dir = utPath;
            if (!fs::is_directory(dir))
            {
                throw std::runtime_error("TOOLMANAGER_TESTER_DIR set but does not exist");
            }
        }
        else
        {
            dir = UTL::Plugin::GetTesterDirectory();
        }
        return dir;
    }

    fs::path GetTesterSubdirPath(std::string const & subdir, bool create)
    {
        fs::path dir = GetTesterDirectory();
        if (fs::is_directory(dir))
        {
            dir /= subdir;
            
            if (create && !fs::is_directory(dir))
                fs::create_directory(dir);
            
            if (fs::is_directory(dir))
            {
                auto status = fs::status(dir);
                auto perms = status.permissions();

                if (perms != fs::all_all)
                {
                    try
                    {
                        // Ensure dir has 777 permissions, this will throw if it can't set the permissions
                        fs::permissions(dir,fs::all_all);
                    }
                    catch(std::exception & ex)
                    {
                        throw std::runtime_error(std::string("Permissions of directory are not correct, expected 0777 for:") + dir.string());
                    }
                }
                return dir;
            }
            else if (create)
            {
                throw std::runtime_error(std::string("Could not create directory: ") + dir.string());
            }
            return dir;
        }
        else
        {
            throw std::runtime_error(std::string("Tester directory not found: ") + dir.string());
        }
    }
}
