#include "servers.h"

#include <sstream>
#include <iostream>

#include <sys/sysinfo.h>

#include <boost/filesystem.hpp>
namespace bfs = boost::filesystem;

namespace stgcore { namespace LSP {
    namespace {
        bfs::path getLspServersDir()
        {
            std::string CUSTOMER_DIR = getenv("CUSTOMER_DIR") ?: "";
            if (CUSTOMER_DIR.empty())
            {
                std::string ARCH_NAME = getenv("ARCH_NAME") ?: "";
                CUSTOMER_DIR          = "/vobs/release/" + ARCH_NAME;
            }
            return CUSTOMER_DIR + "/vendor/lsp_servers/";
        }
    }

    std::string getDefaultServer()
    {
        return "clangd";
    }

    // Searches for the provided command under the build vendor location
    std::string getServerCommand(std::string const& cmd)
    {
        boost::system::error_code ec;
        if (bfs::exists(cmd, ec))
            return cmd;
        return (getLspServersDir() / "bin" / cmd).string();
    }
    // Gets the clang resource dir (contains builtin headers required for clangd/ccls/etc)
    std::string getClangResourceDir()
    {
        return (getLspServersDir() / "resourcedir/").string();
    }

    std::vector<std::string> getDefaultArgs(std::string const& cmd)
    {
        std::string fullCmd = getServerCommand(cmd);

        bfs::path                path     = cmd;
        bfs::path                filename = path.filename();
        std::vector<std::string> args;
        if (filename == "clangd")
        {
            std::stringstream nprocs;
            nprocs << get_nprocs();
            args = {
                fullCmd,
                "--query-driver=/usr/bin/g++",
                "--recovery-ast",
                "--recovery-ast-type",
                "-log=verbose",
                "--pretty",
                "--ranking-model=decision_forest",
                "--background-index",
                "-j", nprocs.str()
            };
        }

        else if (filename == "ccls")
        {
            std::stringstream strm;
            strm << R"(--init={"clang": {"extraArgs": ["-resource-dir=)";
            strm << getClangResourceDir();
            strm << R"("]} })";
            args = {fullCmd, "-v=1", strm.str()};
        }

        return args;
    }
}}
