#include "ExportProgram.h"
#include "ProgramFileList.h"
#include "ascii_io/AsciiIO.h"
#include "fileapi/ExportFiles.h"
#include "fileapi/TarFiles.h"
#include "encryption/IsEncryptedFile.h"
#include "program_data/LimitTable.h"
#include "EncryptContext.h"

#include <fstream>
#include <stdlib.h>
#include <fstream>
#include <iostream>

#include <boost/optional.hpp>
#include <boost/filesystem.hpp>

namespace fs = boost::filesystem;
using namespace std;

namespace stgcore { namespace TestProgram {
    ProgramFiles GetFilesForProgram(string const& unaFile)
    {
        // Make main manifest file
        ExportManifest masterManifest;
        //Get program files
        AsciiIO::UnisonProgramData programData = AsciiIO::ParseUnisonSyntax(unaFile);
        if (!programData.successful)
        {
            ostringstream errors;
            errors << "Parsing Unison program failed: " << endl;
            for (auto error : programData.errors)
                errors << "Error: " << error.location << "- " << error.message << endl;
            throw runtime_error(errors.str().c_str());
        }
        return GetFileForProgramExport(programData.objects, unaFile);
    }

    bool GetExportProgData(ExportManifest const& manifest, std::shared_ptr<ExportProgData> gatheredData, std::shared_ptr<FileAPI::Progress> prog, bool decrypt)
    {
        try // Cancel catch
        {
            gatheredData->files.basePath = manifest.files.basePath;
            for (const auto& file : manifest.files.files)
            {
                // Do some extra checking for required files
                if (file.required)
                {
                    if (!file.exists)
                    {
                        gatheredData->logString << "Warning: file is required but doesn't exist: " + file.path;
                        if (prog)
                            prog->Warning("File is required but doesn't exist: " + file.path);
                    }
                    if (!file.localToProgram)
                    {
                        gatheredData->logString << "Warning: file is required but is located outside the program: " + file.path;
                        if (prog)
                            prog->Warning("File is required but is located outside the program: " + file.path);
                    }
                    if (file.excluded)
                    {
                        gatheredData->logString << "Warning: file is required but is being excluded: " + file.path;
                        if (prog)
                            prog->Warning("File is required but is being excluded: " + file.path);
                    }
                }

                if (file.exists && file.localToProgram && !file.excluded)
                {
                    fs::path fullPath = fs::path(gatheredData->files.basePath) / file.path;
                    if (Encryption::IsEncryptedFile(fullPath.string()))
                    {
                        if (manifest.encryptionFlag == true && decrypt == false)
                        {
                            throw runtime_error("Cannot export an already encrypted file: " + fullPath.string());
                        }
                    }

                    FileAPI::Files::File fileToAdd {};
                    fileToAdd.relativeToBasePath = file.path;
                    if (file.required || file.encrypted)
                    {
                        if (file.required && !file.encrypted)
                            fileToAdd.flags |= FileAPI::Flags::Decrypt;
                        else if (manifest.encryptionFlag)
                            fileToAdd.flags |= FileAPI::Flags::Encrypt;
                        else if (decrypt)
                            fileToAdd.flags |= FileAPI::Flags::Decrypt;

                        fileToAdd.key = file.key;
                    }
                    if (file.required && fullPath.extension() == ".csv" && (decrypt || manifest.files.csvPrivateLimitTable.count(fullPath.string()) > 0))
                        gatheredData->csvFiles.files.push_back(fileToAdd);
                    else
                        gatheredData->files.files.push_back(fileToAdd);
                }
            }

            if (!gatheredData->csvFiles.files.empty())
                gatheredData->csvFiles.basePath = manifest.files.basePath;

            // check that we can write the manifest file in the existing program
            std::string origProgManifestPath = UnaToManifest((fs::path(gatheredData->writtenManifest.files.basePath) / gatheredData->writtenManifest.files.unaFileName).string());
            // don't think this should ever happen since it should be the una directory
            if (!fs::exists(fs::path(origProgManifestPath).parent_path()))
                throw std::runtime_error("Failed to find directory: \"" + (fs::path(origProgManifestPath).parent_path().string()) + "\".");
            if (fs::exists(fs::path(origProgManifestPath)))
            {
                if (::access(origProgManifestPath.c_str(), W_OK) != 0)
                    throw std::runtime_error("Cannot overwrite existing manifest file: " + origProgManifestPath);
            }
            else if (::access(fs::path(origProgManifestPath).parent_path().string().c_str(), W_OK) != 0)
                throw std::runtime_error("Cannot write manifest file into existing program: " + origProgManifestPath);

            FileAPI::Files::File fileToAdd {};
            fileToAdd.relativeToBasePath = fs::relative(UnaToManifest((fs::path(manifest.files.basePath) / manifest.files.unaFileName).string()), manifest.files.basePath).string();
            gatheredData->files.files.push_back(fileToAdd);

            // check that we can create/write tarfile if that's what we're doing
            if (!manifest.tarFilePath.empty())
            {
                fs::path to = fs::absolute(manifest.tarFilePath).lexically_normal();
                // make sure parent exists and we can write it, or we can create it
                if (fs::exists(to.parent_path()))
                {
                    if (fs::exists(to))
                    {
                        if (::access(to.string().c_str(), W_OK) != 0)
                            throw runtime_error("Permissions do not allow writing: " + to.string());
                    }
                    else if (::access(to.parent_path().string().c_str(), W_OK) != 0)
                    {
                        throw runtime_error("Permissions do not allow writing: " + to.parent_path().string());
                    }
                }
                else
                {
                    fs::create_directories(to.parent_path());
                }
            }

            // toPath is used if using outputDirectory.
            // We have to validate permissions etc on files/dirs before we go off and
            // register with the server (tar file output permissions already checked above)
            // All the files we're copying should have been checked above for read permissions
            // by the 'IsEncrypted' check which opens the file.
            fs::path toPath;
            if (!manifest.outputDirectory.empty())
            {
                toPath = fs::path(manifest.outputDirectory);
                FileAPI::CheckToPath(toPath);
            }
        }
        catch (FileAPI::Cancel const& c)
        {
            return false;
        }
        return true;
    }

    std::string EncryptStr(const std::string& str)
    {
        if (GetEncryptContext().toBase64)
            return GetEncryptContext().toBase64(str, Encryption::StreamKey::Program);
        return str;
    }
    std::string DecryptStr(const std::string& str)
    {
        if (GetEncryptContext().toBase64)
            return GetEncryptContext().fromBase64(str, Encryption::StreamKey::Program);
        return str;
    }

    void ExportCSVFiles(TestProgram::ProgramFiles const& progFiles, FileAPI::Files const& from, std::string const& toDirectory, boost::optional<std::ostream&> strm, FileAPI::Progress* progress)
    {
        bfs::path toPath = toDirectory;

        try
        {
            // Get the files to copy
            std::vector<FileAPI::CopyPair> filesToCopy = FileAPI::GetFilesToCopy(from, toPath);

            // Copy the files
            boost::system::error_code ec;
            int                       idx = 0;
            for (auto& pair : filesToCopy)
            {
                bool encrypt = FileAPI::TestFlag(pair.flags, FileAPI::Flags::Encrypt);
                if (progress)
                    progress->BeginFileCopy("Processing: " + bfs::weakly_canonical(pair.from).string() + (encrypt ? " (Encrypt)" : ""), false);

                if (bfs::is_directory(pair.from))
                    continue;

                // If the from was a file, get the directory for it
                bfs::path toPath = pair.to.parent_path();

                // And if it isn't a directory, make it
                if (!bfs::is_directory(toPath, ec))
                    bfs::create_directories(toPath);

                if (strm)
                    *strm << "Copying " << bfs::weakly_canonical(pair.from).string()
                          << "  to " << bfs::weakly_canonical(pair.to).string()
                          << (encrypt ? " (Encrypt)" : "") << std::endl;

                ProgramData::LimitTable limitTable;
                bool                    isPrivate = false;
                if (encrypt)
                {
                    auto itr = progFiles.csvPrivateLimitTable.find(pair.from.string());
                    if (itr == progFiles.csvPrivateLimitTable.end()) // should not happen
                        throw runtime_error("No LimitTable data for CSV file: " + pair.from.string());
                    isPrivate = itr->second;
                }

                // read csv file
                AsciiIO::LimitCSVResult res = (encrypt ? AsciiIO::ReadLimitCSVFile(limitTable, pair.from.string())
                                                       : AsciiIO::ReadLimitCSVFile(limitTable, pair.from.string(), DecryptStr));
                if (!res.successful)
                    throw runtime_error("Failed to read limit CSV file: " + pair.from.string() + "\n" + res.message);

                // save partially encrypted file if encrypt
                res = (encrypt ? AsciiIO::WriteLimitCSVFile(limitTable, pair.to.string(), isPrivate, EncryptStr)
                               : AsciiIO::WriteLimitCSVFile(limitTable, pair.to.string()));
                if (!res.successful)
                    throw runtime_error("Failed to write limit CSV file: " + pair.from.string() + "\n" + res.message);

                if (progress)
                    progress->EndFileCopy("Finished processing: " + bfs::weakly_canonical(pair.from).string(), false);
                ++idx;
            }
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

        // Copy the permissions
        FileAPI::CopyPermissions(from.basePath, toPath, strm, progress);

        if (progress)
            progress->Info("Finished with " + toDirectory);
    }

    void ExportProgramExecute(ExportManifest const& manifest, std::shared_ptr<ExportProgData> gatheredData, std::shared_ptr<FileAPI::Progress> prog)
    {
        try // Cancel catch
        {
            // Check that there is only 1 _manifest.xml files in the export file list since the primary shows up here
            vector<string> foundManifests;
            if (gatheredData)
                for (auto &file : gatheredData->files.files)
                {
                    if ((file.relativeToBasePath.size() >= 13)
                        && (file.relativeToBasePath.compare(file.relativeToBasePath.size()-13, string::npos, "_manifest.xml") == 0)
                        && (find(foundManifests.begin(), foundManifests.end(), file.relativeToBasePath) == foundManifests.end())
                    )
                        foundManifests.push_back(file.relativeToBasePath);
                }
            if (foundManifests.size() > 1)
            {
                stringstream err;
                err << "_manifest.xml files may not be included in an Export Program package. Only the one created automatically is allowed. Found:";
                for (auto && man : foundManifests)
                    err << "\n" << man;
                throw runtime_error(err.str());
            }

            boost::optional<ostream&> strm = boost::none;
            if (!manifest.logFilePath.empty())
                strm = gatheredData->logString;
            // Do all the writing to disk stuff
            WriteExportManifest(gatheredData->writtenManifest);

            // Copy and encrypt files to output's location
            // We already performed the checkToPath previously for outputDirectory, though, so skip it
            if (!manifest.outputDirectory.empty())
            {
                bool hasCsvFiles = !gatheredData->csvFiles.files.empty();
                FileAPI::ExportFiles(gatheredData->files, manifest.outputDirectory, strm, prog.get(), false, !hasCsvFiles);
                if (hasCsvFiles)
                    ExportCSVFiles(manifest.files, gatheredData->csvFiles, manifest.outputDirectory, strm, prog.get());
            }

            // Package up files if tarfile is set
            if (!manifest.tarFilePath.empty())
            {
                if (!manifest.outputDirectory.empty())
                {
                    // Use the work done by ExportFiles so we dont need to encrypt the same file twice
                    gatheredData->files.basePath = manifest.outputDirectory;
                    // Clear encrypt flag because the files have been already encrypted by ExportFiles
                    for (auto& file : gatheredData->files.files)
                        file.flags &= ~(FileAPI::Flags::Encrypt);
                }
                FileAPI::TarFiles(gatheredData->files, manifest.tarFilePath, strm, prog.get());
            }
            ofstream filestream;
            if (!manifest.logFilePath.empty())
            {
                // Write log file last incase its located in the output dir
                ofstream filestream;
                fs::path logPath = fs::absolute(manifest.logFilePath);
                if (logPath.has_parent_path() && !fs::exists(logPath.parent_path()))
                    fs::create_directories(logPath.parent_path());
                filestream.open(logPath.string());
                if (filestream.is_open())
                {
                    filestream << gatheredData->logString.str();
                    filestream.close();
                }
                else
                    runtime_error("Failed to write log file: \"" + logPath.string() + "\".");
            }
        }
        catch (FileAPI::Cancel const&)
        {
        }
    }
}}
