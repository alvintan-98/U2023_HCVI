#include "ExportFiles.h"

#include <sstream>
#include <utility>
#include <iostream>

#include "CopyFile.h"

namespace stgcore { namespace FileAPI {
    // Gets a vector of from -> to path pairs
    // Throws an exception if any of the from files are not R_OK (readable)
    std::vector<CopyPair> GetFilesToCopy(Files const& from, bfs::path const& toPath)
    {
        // Pair of from -> to full paths.
        std::vector<CopyPair> filesToCopy;
        filesToCopy.reserve(from.files.size());

        // Check for files we don't have R_OK permissions to read
        // and fill in the filesToCopy array above
        {
            bfs::path                fromBasePath = from.basePath;
            std::vector<std::string> invalidFiles;
            for (auto& file : from.files)
            {
                bfs::path fromFilePath = fromBasePath / file.relativeToBasePath;
                if (::access(fromFilePath.string().c_str(), R_OK) != 0)
                {
                    invalidFiles.push_back(fromFilePath.string());
                    continue;
                }

                bfs::path toFilePath = toPath / file.relativeToBasePath;
                filesToCopy.push_back({.from = fromFilePath, .to = toFilePath, .key = file.key, .flags = file.flags});
            }
            // If we had any files we could not read, throw an exception about them
            if (!invalidFiles.empty())
            {
                std::stringstream strm;
                strm << "File permissions do not allow read: ";
                bool first = true;
                for (auto& file : invalidFiles)
                {
                    if (!first)
                        strm << ", ";
                    else
                        first = false;
                    strm << file;
                }
                throw std::runtime_error(strm.str());
            }
        }
        return filesToCopy;
    }

    namespace {
        void CopyFiles(std::vector<CopyPair> const& filesToCopy, boost::optional<std::ostream&> strm, Progress* progress)
        {
            boost::system::error_code ec;
            for (auto& pair : filesToCopy)
            {
                if (progress)
                    progress->BeginFileCopy("Processing: " + bfs::weakly_canonical(pair.from).string() + (TestFlag(pair.flags, Flags::Encrypt) ? " (Encrypt)" : ""), false);

                // If the from was a directory, make it
                if (bfs::is_directory(pair.from))
                {
                    bfs::create_directories(pair.to);
                    continue;
                }
                // If the from was a file, get the directory for it
                bfs::path toPath = pair.to.parent_path();
                // And if it isn't a directory, make it
                if (!bfs::is_directory(toPath, ec))
                    bfs::create_directories(toPath);

                if (strm)
                    *strm << "Copying " << bfs::weakly_canonical(pair.from).string()
                          << "  to " << bfs::weakly_canonical(pair.to).string()
                          << (TestFlag(pair.flags, Flags::Encrypt) ? " (Encrypt)" : "") << std::endl;

                // CopyFile will throw if there are additional errors
                CopyFile(pair.from.string(), pair.to.string(), pair.key, pair.flags);

                if (progress)
                    progress->EndFileCopy("Finished processing: " + bfs::weakly_canonical(pair.from).string(), false);
            }
        }
    }

    void CopyPermissions(bfs::path const& from, bfs::path const& to, boost::optional<std::ostream&> strm, Progress* progress)
    {
        boost::system::error_code ec;
        try
        {
            // We use a recursive iterator here so we get all directories
            // ie. if a package file was "a/b/c/d.una" we want to copy
            // permissions for a/, a/b/, a/b/c/, and a/b/c/d.una
            bfs::recursive_directory_iterator it(to), end;
            for (; it != end; ++it)
            {
                bfs::path const& path = it->path();
                try
                {
                    // Get the relative path from the "to", ignore errors
                    bfs::path relativePath = bfs::relative(path, to, ec);
                    if (ec != boost::system::error_code())
                        continue;
                    // Get the "from" file path using the relative path
                    bfs::path fromPath = from / relativePath;
                    // Try to get the status of the from path, ignore errors
                    bfs::file_status fromStatus = bfs::status(fromPath, ec);
                    if (ec != boost::system::error_code())
                        continue;
                    // Get the from permissions
                    bfs::perms fromPermissions = fromStatus.permissions();
                    // Copy them to the to file, ignore errors
                    bfs::permissions(path, fromPermissions, ec);
                }
                catch (std::exception& exp)
                {
                    throw std::runtime_error(path.string() + " " + exp.what());
                }
            }
        }
        catch (std::exception& exp)
        {
            // Ignore exceptions due to permission copying
            if (strm)
                *strm << "Error copying permissions: " << exp.what() << std::endl;
            if (progress)
                progress->Warning("Failed copying permissions: " + std::string(exp.what()));
        }
    }

    // Checks if the "to" directory can be used
    // Throws an exception if not
    void CheckToPath(bfs::path const& toPath)
    {
        boost::system::error_code ec;
        // Check if toDirectory either does not exist or is an empty directory
        if (bfs::exists(toPath, ec))
        {
            if (bfs::is_directory(toPath, ec))
            {
                if (::access(toPath.string().c_str(), W_OK) != 0)
                    throw std::runtime_error("Directory permissions do not allow writing: " + toPath.string());

                bool isEmpty = false;
                try
                {
                    // is_empty can throw for permission issues
                    // We'll say it's not empty in that case.
                    isEmpty = bfs::is_empty(toPath, ec);
                }
                catch (std::exception&)
                {
                    isEmpty = false;
                }

                if (!isEmpty)
                    throw std::runtime_error("Expected an empty directory: " + toPath.string());
            }
            else
                throw std::runtime_error("Expected a directory: " + toPath.string());
        }
        else
        {
            if (!bfs::create_directories(toPath, ec))
                throw std::runtime_error("Failed to create directory: " + toPath.string());
        }
    }

    void ExportFiles(Files const& from, std::string const& toDirectory, boost::optional<std::ostream&> strm, Progress* progress, bool checkToPath, bool finish)
    {
        if (strm)
            *strm << "Transcript for Program Export." << std::endl
                  << "Exporting from " << from.basePath << " to " << toDirectory << std::endl;

        if (progress)
            progress->Info("Exporting from " + from.basePath + " to " + toDirectory);

        bfs::path toPath = toDirectory;

        try
        {
            // Check that we can create/use the toDirectory
            if (checkToPath)
                CheckToPath(toPath);

            // Get the files to copy
            std::vector<CopyPair> filesToCopy = GetFilesToCopy(from, toPath);

            // Copy the files
            CopyFiles(filesToCopy, strm, progress);
        }
        catch (FileAPI::Cancel const& c)
        {
            throw;
        }
        catch (std::exception& exp)
        {
            if (strm)
                *strm << "Error: " << exp.what() << std::endl;
            throw;
        }

        if (!finish)
            return;

        // Copy the permissions
        CopyPermissions(from.basePath, toPath, strm, progress);

        if (progress)
            progress->Info("Finished with " + toDirectory);
    }
}}
