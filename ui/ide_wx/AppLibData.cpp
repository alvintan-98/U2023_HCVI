#include "AppLibData.h"
#include "UTL_ApplicationLibrary.h"
#include "UnisonFramework.h"

#include "lsp/CompileCommands.h"
#include "cosmos/cosmlib/process/ProcessInfo.h"
#include "cosmos/cosmlib/file/FileUtil.h"

#include <boost/algorithm/string.hpp>
#include <boost/filesystem.hpp>

#include <sstream>
#include <mutex>

namespace bfs = boost::filesystem;

namespace stgcore { namespace LSP {
    namespace {
        bfs::path const& globalTemporaryPath();

        void cleanup()
        {
            try
            {
                boost::system::error_code ec;
                bfs::remove_all(globalTemporaryPath(), ec);
                // TODO: Clean up old PIDs here
            }
            catch (std::exception&)
            {
            }
        }

        bfs::path generatePath()
        {
            std::stringstream strm;
            strm << "/tmp/unison_" << LTXC::Cosmos::ProcessInfo::getUserName() << "/compile_commands/" << getpid();
            bfs::path ret = strm.str();

            std::atexit(&cleanup);

            return ret;
        }

        bfs::path const& globalTemporaryPath()
        {
            static bfs::path* instance = new bfs::path(generatePath());
            return *instance;
        }
    }

    std::string GetTemporaryDir()
    {
        return globalTemporaryPath().string();
    }


    void WriteCompileCommandsFile()
    {
        if (!UnisonCanAccessSharedMemory())
            return;

        SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
        if (!tryShmLock)
            return;

        std::vector<CompileEntry> entries;

        AppLibList list = UTL_ApplicationLibrary::getAllLibraries();
        // Iterate all applibs
        for (auto* ptr : list)
        {
            if (!ptr)
                continue;
            auto& lib  = *ptr;
            auto  info = lib.getCompileInfo();

            CompileEntry baseEntry {};

            // Set the base directory that compile commands are ran from
            try
            {
                baseEntry.directory = bfs::canonical(info.workingDir).native();
            }
            catch(std::exception&)
            {
            }

            boost::algorithm::split(baseEntry.arguments, info.flags, boost::algorithm::is_space(), boost::token_compress_on);
            for (auto& arg : baseEntry.arguments)
            {
                // Resolve any symlinks or the LSP server won't recognize
                // the paths.
                try
                {
                    if (arg.substr(0, 2) == "-I")
                        arg = "-I" + bfs::canonical(arg.substr(2)).native();
                }
                catch(std::exception&)
                {
                }
            }
            baseEntry.arguments.insert(baseEntry.arguments.begin(), "/usr/bin/g++");
            baseEntry.arguments.push_back("-stdlib=libstdc++");                 // Tell clang based tools to use GCC headers
            baseEntry.arguments.push_back("-Wno-unknown-warning-option");       // Ignore unknown warning options
            baseEntry.arguments.push_back("-Wno-unused-command-line-argument"); // Ignore other unknown options
            baseEntry.arguments.push_back("-fsyntax-only");
            baseEntry.arguments.push_back("-std=c++1y"); // TODO: Remove this if SPR182533 is fixed
            baseEntry.arguments.push_back("-ferror-limit=0");


            // Generate an entry per source file (as per compile_commands.json)
            for (auto& source : info.sources)
            {
                CompileEntry sourceEntry = baseEntry;
                sourceEntry.file         = source;
                sourceEntry.arguments.push_back(source);

                entries.push_back(std::move(sourceEntry));
            }
        }

        try
        {
            bfs::path                 outDir  = globalTemporaryPath();
            bfs::path                 outFile = outDir / "compile_commands.json";
            boost::system::error_code ec;
            bfs::create_directories(outDir, ec);

            std::string   json = GenerateCompileCommands(entries);
            std::ofstream strm(outFile.string(), std::fstream::out | std::fstream::trunc);
            strm << json << "\n";
        }
        catch (std::exception&)
        {
        }
    }

    std::vector<std::string> GetExtraFlags()
    {
        std::stringstream strm;
        // Unison include path
        strm << "-I" << LTXC::Cosmos::FileUtil::getArchPath() << "/unison/ltx/include";

        return {
            strm.str(),
            "-stdlib=libstdc++"};
    }
}}
