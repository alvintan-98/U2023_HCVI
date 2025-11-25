#include "TarFiles.h"

#include "archive.h"
#include "archive_entry.h"

#include <sys/stat.h>
#include <fcntl.h>
#include <stdexcept>
#include <boost/filesystem.hpp>
#include <boost/algorithm/string/predicate.hpp>
#include <iostream>
#include <fstream>

#include "encryption/EncryptionInterface.h"

namespace bfs = boost::filesystem;

namespace {
    inline bool ends_with(std::string const& value, std::string const& ending)
    {
        if (ending.size() > value.size())
            return false;
        return std::equal(ending.rbegin(), ending.rend(), value.rbegin());
    }
}

namespace stgcore { namespace FileAPI {
    namespace {
        void ApplyCompression(struct archive* arc, TarCompressionType type)
        {
            switch (type)
            {
            case TarCompressionType::BZip2:
                archive_write_add_filter_bzip2(arc);
                break;
            case TarCompressionType::GZip:
                archive_write_add_filter_gzip(arc);
                break;
            case TarCompressionType::XZ:
                archive_write_add_filter_xz(arc);
                break;
            }
        }

        struct Archive
        {
            Archive(std::string const& toFile, TarCompressionType compressType)
                : arc(archive_write_new())
                , entry(nullptr)
            {
                // Choose the compression
                ApplyCompression(arc, compressType);
                archive_write_set_format_pax_restricted(arc);
            }
            ~Archive()
            {
                if (entry)
                    archive_entry_free(entry);
                archive_write_close(arc);
                archive_write_free(arc);
            }

            // Adds the file "actualFilePath" to the TAR file using the "tarPath" as the
            // path in the TAR file. ie. actualFilePath is the root+relative path, tarPath
            // is the relative path
            void addFile(std::string const& tarPath, std::string const& basePath, std::string const& relativeFilePath, bool encrypt, Encryption::StreamKey key, boost::optional<std::ostream&> strm, Progress* progress)
            {
                struct stat st;
                char        buff[8192];
                int         fail;

                std::string const actualFilePath = (bfs::path(basePath) / relativeFilePath).string();
                if (strm)
                    *strm << "Compressing " << bfs::weakly_canonical(actualFilePath).string()
                          << "  to " << bfs::weakly_canonical(tarPath).string() << std::endl;

                if (progress)
                    progress->BeginFileCopy("Processing: " + bfs::weakly_canonical(actualFilePath).string(), true);

                if (stat(actualFilePath.c_str(), &st))
                    throw std::runtime_error("Failed to find file: " + actualFilePath);

                if (encrypt)
                    st.st_size += 32; // TODO: Fill this in

                entry = archive_entry_new();
                // Sets the path to file
                auto path = bfs::path(basePath).filename().string() + "/" + relativeFilePath;
                archive_entry_set_pathname(entry, path.c_str());
                // Sets the file permissions
                archive_entry_copy_stat(entry, &st);

                fail = archive_write_header(arc, entry);

                if (fail != ARCHIVE_OK)
                    throw std::runtime_error("Failed to write header for: " + actualFilePath);

                std::ifstream fileStream;
                fileStream.open(actualFilePath, std::ifstream::binary);
                if (fileStream.is_open())
                {
                    if (encrypt)
                    {
                        if (fileStream)
                        {
                            Encryption::ReadWrite(
                                [&](char* buff, std::streamsize len) {
                                    fileStream.read(buff, len);
                                    return fileStream.gcount();
                                },
                                [&](const char* buff, std::streamsize len) {
                                    if (archive_write_data(arc, buff, len) == -1)
                                        throw std::runtime_error("Failed to write content for: " + actualFilePath + "\n" + archive_error_string(arc));
                                }, key);
                            fileStream.close();
                        }
                    }
                    else
                    {
                        fileStream.read(buff, sizeof(buff));
                        int len = fileStream.gcount();
                        while (len > 0)
                        {
                            if (archive_write_data(arc, buff, sizeof(buff)) == -1)
                                throw std::runtime_error("Failed to write content for: " + actualFilePath + "\n" + archive_error_string(arc));
                            fileStream.read(buff, sizeof(buff));
                            len = fileStream.gcount();
                        }
                    }
                    fileStream.close();
                }

                archive_entry_free(entry);
                entry = nullptr;

                if (progress)
                    progress->EndFileCopy("Finished processing: " + bfs::weakly_canonical(actualFilePath).string(), true);
            }

            int openTarFile(std::string const& tarPath)
            {
                return archive_write_open_filename(arc, tarPath.c_str());
            }

            struct archive*       arc;
            struct archive_entry* entry;
        };
    }

    TarCompressionType FileCompressionType(std::string archiveFile, Progress* progress)
    {

        std::vector<TarExtensionData> extTypes = SupportedTarExtensions();

        for (auto& extType : extTypes)
        {
            if (boost::algorithm::ends_with(archiveFile, extType.extension))
                return extType.type;
        }

        // default to GZip
        if (progress)
            progress->Info("Unknown extension; defaulting to GZip");
        return TarCompressionType::GZip;
    }

    std::vector<TarExtensionData> SupportedTarExtensions()
    {
        return {
            {"tbz", TarCompressionType::BZip2},
            {"tar.bz2", TarCompressionType::BZip2},
            {"tgz", TarCompressionType::GZip},
            {"tar.gz", TarCompressionType::GZip},
            {"txz", TarCompressionType::XZ},
            {"tar.xz", TarCompressionType::XZ}};
    }


    void TarFiles(Files const& from, std::string const& toFile, boost::optional<std::ostream&> strm, Progress* progress)
    {
        TarFiles(from, toFile, FileCompressionType(toFile), strm, progress);
    }

    void TarFiles(Files const& from, std::string const& toFile, TarCompressionType compressType, boost::optional<std::ostream&> strm, Progress* progress)
    {
        if (strm)
            *strm << "Transcript for Program Compression." << std::endl
                  << "Compressing from " << from.basePath << " to " << toFile << std::endl;

        if (progress)
            progress->Info("Compressing from " + from.basePath + " to " + toFile);

        bfs::path to = bfs::absolute(toFile).lexically_normal();
        if (!bfs::exists(to.parent_path()))
            bfs::create_directories(to.parent_path());

        Archive arc(toFile, compressType);

        if (arc.openTarFile(toFile) != ARCHIVE_OK)
            throw std::runtime_error("Failed to open tar file: " + toFile);

        if (strm)
            *strm << "Opened tar file: " << toFile << std::endl;

        if (progress)
            progress->Info("Opened tar file: " + toFile);

        for (Files::File file : from.files)
            arc.addFile(toFile, from.basePath, file.relativeToBasePath, TestFlag(file.flags, Flags::Encrypt), file.key, strm, progress);

        if (progress)
            progress->Info("Finished with " + toFile);
    }
}}
