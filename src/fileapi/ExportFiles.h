#pragma once
#include "Files.h"
#include <vector>
#include <string>
#include <ostream>
#include <boost/optional.hpp>
#include "Progress.h"

#include <boost/filesystem.hpp>
namespace bfs = boost::filesystem;

#pragma GCC visibility push(default)
namespace stgcore { namespace FileAPI {
    struct CopyPair
    {
        bfs::path             from, to;
        Encryption::StreamKey key;
        Flags                 flags;
    };

    // toDirectory must be empty or not exist to prevent accidental overwrites
    // Will throw std::runtime_error's for problems
    void ExportFiles(Files const& from, std::string const& toDirectory, boost::optional<std::ostream&> strm = boost::none, Progress* progress = nullptr, bool checkToPath = true, bool finish = true);
    // Checks if the "to" directory can be used (& empty)
    // Throws an exception if not
    // CheckToPath is called by ExportFiles but some functionality requires a 'precheck'
    // before calling ExportFiles.
    void CheckToPath(bfs::path const& toPath);

    std::vector<CopyPair> GetFilesToCopy(Files const& from, bfs::path const& toPath);
    void                  CopyPermissions(bfs::path const& from, bfs::path const& to, boost::optional<std::ostream&> strm, Progress* progress);

}}
#pragma GCC visibility pop
