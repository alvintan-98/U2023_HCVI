#pragma once
#include "TarFiles.h"
#include "Files.h"
#include <vector>
#include <string>
#include <boost/optional.hpp>
#include "Progress.h"

#pragma GCC visibility push(default)
namespace stgcore { namespace FileAPI {
    enum class TarCompressionType
    {
        GZip,
        BZip2,
        XZ
    };

    // Data struct returned by SupportedTarExtensions
    struct TarExtensionData
    {
        std::string        extension;
        TarCompressionType type;
    };
    // Returns all supported TAR extensions
    // ex. tbz, tgz, txz, tar.bz2, tar.gz, tar.xz
    // Plus the enum value to pass to TarFiles
    std::vector<TarExtensionData> SupportedTarExtensions();

    // Will check type of compression file is based on file archivefile extension. Defaults to GZip
    TarCompressionType FileCompressionType(std::string archiveFile, Progress *progress = nullptr);

    // Will compress the package files into the toFile
    // Will throw std::runtime_error's for problems
    void TarFiles(Files const& from, std::string const& toFile, TarCompressionType compressionType, boost::optional<std::ostream&> strm = boost::none, Progress *progress = nullptr);
    void TarFiles(Files const& from, std::string const& toFile, boost::optional<std::ostream&> strm = boost::none, Progress *progress = nullptr);
}}
#pragma GCC visibility pop
