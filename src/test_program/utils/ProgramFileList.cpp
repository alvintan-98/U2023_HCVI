#include "ProgramFileList.h"
#include "ReadExportConfig.h"

#include "encryption/EncryptionStreamKey.h"
#include "program_data/Visitor.h"
#include "program_data/BaseObject.h"
#include "program_data/ApplicationLibrary.h"
#include "program_data/ExternalReference.h"
#include "program_data/LimitTable.h"
#include "program_data/PatternSetup.h"
#include "program_data/Expression.h"
#include "program_data/TestProgram.h"

#include <sys/utsname.h>
#include <fstream>
#include <sstream>

#include <boost/regex.hpp>
#include <boost/filesystem.hpp>
namespace bfs = boost::filesystem;

namespace stgcore {
namespace TestProgram {
    namespace {
        ProgramFiles::ProgramFile MakeSpecialProgramFile(const bfs::path& path, const bfs::path& basePath)
        {
            ProgramFiles::ProgramFile programFile {};
            bfs::path                 fullPath = bfs::absolute(path).lexically_normal();
            programFile.exists = true;

            programFile.required    = true;
            programFile.encrypted   = false;

            if (fullPath.string().find(basePath.string()) == 0)
            {
                programFile.localToProgram = true;
                programFile.path           = fullPath.string().substr(basePath.string().size() + 1); // FIX_ME need to find a way to make it a relative path without expanding the soft links
            }
            else
            {
                programFile.excluded = true;
                programFile.path     = fullPath.string();
            }

            programFile.key = Encryption::StreamKey::Program;

            return programFile;
        }
        ProgramFiles::ProgramFile MakeProgramFile(const bfs::path& path, const bfs::path& basePath, Encryption::StreamKey key, bool skipRequired = false, bool encrypt = false)
        {
            ProgramFiles::ProgramFile programFile {};
            bfs::path                 fullPath = bfs::absolute(path).lexically_normal();
            if (bfs::exists(fullPath))
                programFile.exists = true;

            if (path.has_extension() && !skipRequired)
            {
                std::string extension = path.extension().string();
                if (RequiredEncryptedFiles.count(extension))
                {
                    programFile.required = true;
                    programFile.encrypted = true;
                }
            }

            if (encrypt)
                programFile.encrypted = true;

            if (fullPath.string().find(basePath.string()) == 0)
            {
                programFile.localToProgram = true;
                programFile.path           = fullPath.string().substr(basePath.string().size() + 1); // FIX_ME need to find a way to make it a relative path without expanding the soft links
            }
            else
            {
                programFile.excluded = true;
                programFile.path     = fullPath.string();
            }

            programFile.key = key;

            return programFile;
        }
        // Borrowed from cosmlib FileUtil
        std::string getArchNameImpl()
        {
            std::string archName;

            utsname buf {};
            if (uname(&buf) == 0)
            {
                // Reformat the parts to match the format we want.

                for (char* ptr = buf.sysname; *ptr; ++ptr)
                    *ptr = tolower(*ptr);

                for (char* ptr = buf.release; *ptr; ++ptr)
                {
                    if (*ptr == '-')
                    {
                        *ptr = 0;
                        break;
                    }
                }

                // Put all the parts together.

                archName = buf.machine;
                archName += "_";
                archName += buf.sysname;
                archName += "_";
                archName += buf.release;
            }
            return archName;
        }
        std::string const& getArchName()
        {
            static std::string* archName = new std::string(getArchNameImpl());
            return *archName;
        }
        bfs::path normalizePath(bfs::path const& file, bfs::path const& filePath, bfs::path const& base)
        {
            bfs::path ret;
            // If the file itself is absolute, return it
            if (file.is_absolute())
            {
                ret = file;
                return ret;
            }
            // If the file path was absolute, use it
            else if (filePath.is_absolute())
            {
                ret = filePath / file;
                return ret;
            }
            // Otherwise, create the path and remove ./ and ../'s from it
            ret = bfs::absolute(base / file).lexically_normal();
            return ret;
        }

        typedef std::map<std::string, std::vector<ProgramData::LimitTable const*>> CSVFileData;

        struct Visitor : ProgramData::ConstVisitor
        {
            Visitor(std::set<ProgramFiles::ProgramFile>& files, bfs::path const& relativeToProgramPath, bfs::path const& topProgramPath, bfs::path const& basePath, bool& defaultPrivate, CSVFileData& csvFileData)
                : relativeToProgramPath(relativeToProgramPath)
                , topProgramPath(topProgramPath)
                , files(files)
                , basePath(basePath)
                , defaultPrivate(defaultPrivate)
                , csvFileData(csvFileData)
            {
            }
            void visit(ProgramData::BaseObject const&) override {}
            void visit(ProgramData::AdapterBoard const&) override {}
            void visit(ProgramData::AliasMap const&) override {}
            void visit(ProgramData::ApplicationLibrary const& obj) override
            {
                boost::system::error_code ec;
                // Path to where the .d files will be
                bfs::path normalDepPath, buildPath;
                if (obj.buildPath)
                {
                    // This logic depends on the current behavior of MethodCompiler and may break if it changes
                    // At worst, we won't list all the header files (Which the customer should have put in their applib anyway)
                    buildPath            = obj.buildPath.value();
                    bfs::path makeDepDir = bfs::path("build") / obj.name.value_or("") / getArchName();
                    normalDepPath        = normalizePath(makeDepDir, buildPath, topProgramPath / relativeToProgramPath / buildPath);
                }
                // Find source/header files
                for (auto& sourceFileObj : obj.sourceFiles)
                {
                    if (!sourceFileObj)
                        continue;
                    auto& file = sourceFileObj->file;
                    if (!file)
                        continue;
                    bfs::path normalPath = normalizePath(file.value(), ".", topProgramPath / relativeToProgramPath);

                    files.insert(MakeProgramFile(normalPath.string(), basePath, Encryption::StreamKey::CPPSource, false, true));

                    // Find the .d file for this cpp file
                    if (normalDepPath.empty())
                        continue;
                    bfs::path relativeToBuild = bfs::relative(file.value(), obj.buildPath.value_or("."));

                    bfs::path dependPath = normalDepPath / relativeToBuild;
                    dependPath += ".d";
                    // If it doesn't exist, go to the next file
                    if (!bfs::exists(dependPath, ec))
                        continue;

                    // Ignore any exceptions that may come from std::ifstream
                    try
                    {
                        std::ifstream strm(dependPath.string());
                        if (!strm)
                            continue;

                        // Read the .d file
                        std::string line;
                        while (std::getline(strm, line))
                        {
                            // Look for indented lines
                            // This depends on the format gcc outputs
                            if (line.size() < 2 || line[0] != ' ')
                                continue;

                            auto pos = line.rfind("\\");
                            if (pos != std::string::npos)
                                line = line.substr(0, pos - 1);

                            pos = line.find_last_of(' ');
                            if (pos != std::string::npos)
                                line = line.substr(pos + 1);

                            bfs::path path = line;
                            if (path.is_absolute())
                                continue;

                            bfs::path normalPath = normalizePath(path, ".", topProgramPath / relativeToProgramPath);
                            files.insert(MakeProgramFile(normalPath, basePath, Encryption::StreamKey::CPPSource, false, true));
                        }
                    }
                    catch (std::exception&)
                    {
                    }
                }

                // Find the .so
                if (obj.libraryPath)
                {
                    std::string libName     = "lib" + obj.name.value_or("") + ".un.so";
                    bfs::path   libraryPath = bfs::path(obj.libraryPath.value()) / getArchName() / libName;

                    bfs::path normalLibraryPath = normalizePath(libraryPath, ".", topProgramPath / relativeToProgramPath);
                    files.insert(MakeProgramFile(normalLibraryPath, basePath, Encryption::StreamKey::CPPSource));
                }
            }
            void visit(ProgramData::Axis const&) override {}
            void visit(ProgramData::Bin const&) override {}
            void visit(ProgramData::BinMap const&) override {}
            void visit(ProgramData::Breakpoint const&) override {}
            void visit(ProgramData::Calibration const&) override {}
            void visit(ProgramData::ConcurrentTestGroup const&) override {}
            void visit(ProgramData::ExternalInterface const&) override {}
            void visit(ProgramData::ExternalReference const& obj) override
            {
                boost::system::error_code ec;
                bfs::path                 objPath = obj.path ? obj.path.value() : obj.cachePath.value_or(".");
                bfs::path                 relativePath, newTopProgramPath = topProgramPath;
                // If objPath is relative, correct it to be relative to our current directory
                if (objPath.is_relative())
                    relativePath = relativeToProgramPath / objPath;
                else
                {
                    // Otherwise, move the program directory for the visitor below
                    relativePath      = ".";
                    newTopProgramPath = objPath;
                }

                for (auto& file : obj.files)
                {
                    if (!file)
                        continue;
                    bfs::path normalPath = normalizePath(file.value(), objPath, topProgramPath / relativePath);
                    files.insert(MakeProgramFile(normalPath, basePath, Encryption::StreamKey::Program));
                }
                // Visit the children objects
                Visitor visitor(files, relativePath, newTopProgramPath, basePath, defaultPrivate, csvFileData);
                visitor.processObjectList(obj.childObjects);
            }
            void visit(ProgramData::Flow const&) override {}
            void visit(ProgramData::FlowNode const&) override {}
            void visit(ProgramData::FormatSet const&) override {}
            void visit(ProgramData::FunctionCall const&) override {}
            void visit(ProgramData::GraphicalDebug const&) override {}
            void visit(ProgramData::ImmediateMode const&) override {}
            void visit(ProgramData::Levels const&) override {}
            void visit(ProgramData::LimitTable const& obj) override
            {
                boost::system::error_code ec;
                if (!obj.csvFileStr && !obj.csvFile)
                    return;
                std::string csvFileStr = obj.csvFileStr ? obj.csvFileStr.value() : obj.csvFile->inputString.value_or("");
                bfs::path   filePath   = topProgramPath / relativeToProgramPath / csvFileStr;
                bfs::path   normalPath = normalizePath(csvFileStr, ".", topProgramPath / relativeToProgramPath);
                files.insert(MakeProgramFile(normalPath, basePath, Encryption::StreamKey::Program));

                auto itr = csvFileData.find(normalPath.string());
                if (itr == csvFileData.end())
                    csvFileData.emplace(normalPath.string(), std::vector<ProgramData::LimitTable const*> {&obj});
                else
                    itr->second.push_back(&obj);
            }
            void visit(ProgramData::Margin const&) override {}
            void visit(ProgramData::Mask const&) override {}
            void visit(ProgramData::MemoryBitMap const&) override {}
            void visit(ProgramData::MemoryDescriptor const&) override {}
            void visit(ProgramData::OperatorVariable const&) override {}
            void visit(ProgramData::PatternDebug const&) override {}
            void visit(ProgramData::PatternSetup const& obj) override
            {
                // Do our best to find the .uno and .upf files for patterns
                // by analyzing the pattern setup object
                boost::system::error_code ec;
                bfs::path                 defaultSourcePath = obj.defaultSourcePath.value_or("");
                bfs::path                 defaultBinaryPath = obj.defaultBinaryPath.value_or("");

                bfs::path relativePath = topProgramPath / relativeToProgramPath;

                for (auto& row : obj.patternListRows)
                {
                    if (!row)
                        continue;

                    // If the row is an expression, then there will be SubRow's to
                    // describe the potential outcomes of that expression
                    if (row->subRows.empty())
                    {
                        // Skip this row if it doesn't have a filename expression
                        if (!row->fileName || !row->fileName->inputString)
                            continue;
                        // Or if it's not a plain string
                        if (row->fileName->mode || row->fileName->type)
                            continue;

                        bfs::path fileName = row->fileName->inputString.value();

                        bfs::path sourcePath, binaryPath;
                        if (row->sourcePath && row->sourcePath->inputString)
                        {
                            // If the sourcePath is an expression instead of a string, skip this entry
                            if (row->sourcePath->mode || row->sourcePath->type)
                                continue;
                            sourcePath = row->sourcePath->inputString.value();
                        }
                        else
                            sourcePath = defaultSourcePath;

                        if (row->binaryPath && row->binaryPath->inputString)
                        {
                            // If the binaryPath is an expression instead of a string, skip this entry
                            if (row->binaryPath->mode || row->binaryPath->type)
                                continue;
                            binaryPath = row->binaryPath->inputString.value();
                        }
                        else
                            binaryPath = defaultBinaryPath;

                        bfs::path normalSourceFilePath = normalizePath(fileName, sourcePath, relativePath / sourcePath);
                        normalSourceFilePath.replace_extension(".uno");
                        if (!bfs::exists(normalSourceFilePath))
                            normalSourceFilePath.replace_extension(".uno.gz"); // Can't find uno so try uno.gz

                        if (bfs::exists(normalSourceFilePath))
                            files.insert(MakeProgramFile(normalSourceFilePath, basePath, Encryption::StreamKey::Program, true, true)); // Force uno files from pattern setup to not be required

                        bfs::path binaryFileName = fileName;
                        binaryFileName.replace_extension(".upf");
                        bfs::path normalBinaryFilePath = normalizePath(binaryFileName, binaryPath, relativePath / binaryPath);
                        files.insert(MakeProgramFile(normalBinaryFilePath, basePath, Encryption::StreamKey::Program));
                    }

                    // If we have sub rows, they should be the results of the row expression
                    // And should be plain strings for the paths
                    for (auto& subrow : row->subRows)
                    {
                        if (!subrow)
                            continue;

                        if (!subrow->file)
                            continue;

                        bfs::path fileName = subrow->file.value();
                        bfs::path sourcePath, binaryPath;

                        if (subrow->path)
                            sourcePath = subrow->path.value();
                        else
                            sourcePath = defaultSourcePath;

                        if (subrow->cachePath)
                            binaryPath = subrow->cachePath.value();
                        else
                            binaryPath = defaultBinaryPath;

                        bfs::path normalSourceFilePath = normalizePath(fileName, sourcePath, relativePath / sourcePath);
                        normalSourceFilePath.replace_extension(".uno");
                        if (!bfs::exists(normalSourceFilePath))
                            normalSourceFilePath.replace_extension(".uno.gz"); // Can't find uno so try uno.gz

                        if (bfs::exists(normalSourceFilePath))
                            files.insert(MakeProgramFile(normalSourceFilePath, basePath, Encryption::StreamKey::Program, true, true)); // Force uno files from pattern setup to not be required

                        bfs::path binaryFileName = fileName;
                        binaryFileName.replace_extension(".upf");
                        bfs::path normalBinaryFilePath = normalizePath(binaryFileName, binaryPath, relativePath / binaryPath);
                        files.insert(MakeProgramFile(normalBinaryFilePath, basePath, Encryption::StreamKey::Program));
                    }
                }
            }
            void visit(ProgramData::PinGroup const&) override {}
            void visit(ProgramData::PinState const&) override {}
            void visit(ProgramData::PinType const&) override {}
            void visit(ProgramData::Shmoo const&) override {}
            void visit(ProgramData::Spec const&) override {}
            void visit(ProgramData::SubFlow const&) override {}
            void visit(ProgramData::SuspendState const&) override {}
            void visit(ProgramData::SyncTable const&) override {}
            void visit(ProgramData::TestGroup const&) override {}
            void visit(ProgramData::TestProgram const& obj) override 
            {
                if (obj.privacyDefault.has_value())
                    defaultPrivate = obj.privacyDefault.value() == ProgramData::BaseObject_Privacy::Private;
            }
            void visit(ProgramData::WaferDescriptor const&) override {}
            void visit(ProgramData::WaveformCapture const&) override {}
            void visit(ProgramData::WaveformTable const&) override {}

            void processObjectList(std::vector<std::shared_ptr<ProgramData::BaseObject>> const& objects)
            {
                boost::system::error_code ec;
                for (auto& object : objects)
                {
                    object->accept(*this);
                    //if (!object->sourceFile)
                    //    continue;
                    //bfs::path sourceFilePath = normalizePath(object->sourceFile.value(), ".", topProgramPath / relativeToProgramPath);
                    //    files.insert(MakeProgramFile(sourceFilePath, basePath);
                }
            }

            bfs::path                            relativeToProgramPath;
            bfs::path                            topProgramPath;
            std::set<ProgramFiles::ProgramFile>& files;
            bfs::path                            basePath;
            bool&                                defaultPrivate;
            CSVFileData&                         csvFileData;
        };
    }

    std::string GetBasePath(const std::string& unaFile)
    {
        bfs::path base = bfs::absolute(unaFile).lexically_normal().parent_path();

        // get parent directory if name starts with program (case insensitive)
        std::string dir = base.filename().string();
        std::transform(dir.begin(), dir.end(), dir.begin(), ::tolower);
        if (dir.find("program") == 0)
            base = base.parent_path();

        return base.string();
    }

    bool IsSpecialFile(const std::string & filePath)
    {
        if (filePath.empty())
            return false;

        bfs::path file = bfs::path(filePath).filename();
        if (file.extension().string() == ".tpra")
            return true;
        else if (SpecialFiles.count(file.string()))
            return true;

        return false;
    }

    Encryption::StreamKey GetKeyForExtension(const std::string& extension)
    {
        if (CPPSourceExtensions.count(extension))
            return Encryption::StreamKey::CPPSource;
        else if (ProgramExtensions.count(extension))
            return Encryption::StreamKey::Program;
        else
            return Encryption::StreamKey::UserData;
    }

    // Find additional files that might not be directly referenced by the una, but will be included by default
    void GetExtraIncludeFiles(std::set<ProgramFiles::ProgramFile>& files, const bfs::path& basePath)
    {
        if (!bfs::exists(basePath))
            return;

        auto reg = boost::regex("/\\.");

        bfs::recursive_directory_iterator endit;
        for (bfs::recursive_directory_iterator it(basePath); it != endit; ++it)
        {
            try
            {
                bool isHidden = boost::regex_search(it->path().string(), reg);
                if (bfs::is_regular_file(*it) && it->path().has_extension() && !isHidden)
                {
                    std::string extension = it->path().extension().native();
                    if (ExtraIncludedFiles.count(extension))
                        files.insert(MakeProgramFile(it->path().string(), basePath, GetKeyForExtension(extension), true, true));
                }
            }
            catch (const std::exception& e)
            {
            }
        }
    }

    void ProcessCSVFiles(ProgramFiles& files, bool defaultPrivacyIsPrivate, const CSVFileData& csvFileData)
    {
        std::string name;
        for (auto& file : csvFileData)
        {
            bool isPrivate = false;
            for (auto limitTbl : file.second)
            {
                if (name.empty())
                    name = *limitTbl->name;
                ProgramData::BaseObject_Privacy privacy = ProgramData::BaseObject_Privacy::Inherit;
                if (limitTbl->privacy)
                    privacy = *limitTbl->privacy;
                switch (privacy)
                {
                case ProgramData::BaseObject_Privacy::Private:
                    isPrivate = true;
                    break;
                case ProgramData::BaseObject_Privacy::Inherit:
                    isPrivate = defaultPrivacyIsPrivate;
                    break;
                default:
                    break;
                }
                if (isPrivate)
                    break;
            }
            files.csvPrivateLimitTable.emplace(file.first, isPrivate);
        }
    }

    ProgramFiles GetFilesReferencedByProgram(std::vector<std::shared_ptr<ProgramData::BaseObject>> const& objects, const std::string& unaFile)
    {
        ProgramFiles                        files;
        std::set<ProgramFiles::ProgramFile> filesSet;
        files.basePath    = GetBasePath(unaFile);
        files.unaFileName = bfs::relative(unaFile, files.basePath).string();

        if (objects.empty())
            return files;

        boost::system::error_code ec;
        // The object list is a recursive structure where we are making the assumption
        // that the top level is the parent file (the una for example) which we can
        // use as the "parent path" to find everything else relative to.
        bfs::path firstFile = bfs::absolute(unaFile).lexically_normal();
        filesSet.insert(MakeProgramFile(firstFile, files.basePath, Encryption::StreamKey::Program));

        bfs::path   parentPath              = firstFile.parent_path();
        bool        defaultPrivacyIsPrivate = false;
        CSVFileData csvFileData;
        Visitor     visitor(filesSet, ".", parentPath, files.basePath, defaultPrivacyIsPrivate, csvFileData);
        visitor.processObjectList(objects);

        ProcessCSVFiles(files, defaultPrivacyIsPrivate, csvFileData);

        GetExtraIncludeFiles(filesSet, files.basePath);

        // Look for other unison specific files that may exist in the parent path
        std::string            tpraFile = firstFile.filename().stem().string() + ".tpra";
        std::vector<bfs::path> specialFiles {tpraFile, "Watermark.txt"};
        for (auto& file : specialFiles)
        {
            bfs::path filePath = parentPath / file;
            if (bfs::exists(filePath, ec))
                filesSet.insert(MakeSpecialProgramFile(filePath, files.basePath));
        }

        files.files.reserve(filesSet.size());
        files.files.insert(files.files.end(), filesSet.begin(), filesSet.end());
        return files;
    }

    namespace {
        std::string getRegex(const std::vector<std::string>& array)
        {
            const std::string special = "^$\\.+?()[]{}|";
            std::string       reg;

            for (auto& str : array)
            {
                std::ostringstream strm;

                // always directory boundary
                strm << "/";

                int size = str.size();
                for (int idx = 0; idx < size; ++idx)
                {
                    char ch = str[idx];
                    if (ch == '*')
                    {
                        // /**/ : zero or more sub directories
                        // /*/  : one sub directory
                        if (idx + 1 < size && str[idx + 1] == '*') // **
                        {
                            ++idx;
                            if (idx + 1 < size && str[idx + 1] == '/') // **/
                            {
                                strm << "(?:.*/)?";
                                ++idx;
                            }
                            else
                                strm << ".*";
                        }
                        else
                            strm << "[^/]*";
                    }
                    else if (special.find(ch) != special.npos) // escape special chars
                        strm << "\\" << ch;
                    else
                        strm << ch;
                }

                if (!reg.empty())
                    reg += "|";
                reg += strm.str();
            }

            // ?: match but do not capture for performance
            reg = "(?:" + reg + ")$";
            return reg;
        }

        void addFiles(ProgramFiles& files, const std::string& regStr)
        {
            auto reg = boost::regex(regStr);

            // search basePath directory recursively and find files maching reg
            bfs::recursive_directory_iterator endItr;
            for (bfs::recursive_directory_iterator itr(files.basePath); itr != endItr; ++itr)
            {
                if (!bfs::is_regular_file(itr->status()))
                    continue;

                // add if maches reg and not already in the files
                auto file    = itr->path();
                auto relPath = "/" + bfs::relative(file, files.basePath).string();
                if (boost::regex_search(relPath, reg))
                {
                    auto key       = GetKeyForExtension(file.extension().native());
                    auto fileToAdd = MakeProgramFile(file.string(), files.basePath, key, true); // Files are not required by default
                    if (std::find_if(files.files.begin(), files.files.end(),
                                     [&](const ProgramFiles::ProgramFile& x) { return x.path == fileToAdd.path; })
                        == files.files.end())
                    {
                        files.files.push_back(fileToAdd);
                    }
                }
            }
        }
    }

    ProgramFiles GetAdditionalFilesFromConfig(const ProgramFiles& files, const ExportConfig& config)
    {
        ProgramFiles programFiles = files;
        // add additional files
        auto basePath = programFiles.basePath;
        if (!config.additionalFiles.empty())
            addFiles(programFiles, getRegex(config.additionalFiles));

        bool exclude    = !config.excludedFiles.empty();
        bool encrypt    = !config.encryptedFiles.empty();
        bool unencrypt  = !config.unencryptedFiles.empty();

        if (exclude || encrypt || unencrypt)
        {
            std::string  tpraFile       = bfs::path(files.unaFileName).filename().stem().string() + ".tpra";
            boost::regex excludeReg     = (exclude ? boost::regex(getRegex(config.excludedFiles)) : boost::regex());
            boost::regex encryptReg     = (encrypt ? boost::regex(getRegex(config.encryptedFiles)) : boost::regex());
            boost::regex unencryptReg   = (unencrypt ? boost::regex(getRegex(config.unencryptedFiles)) : boost::regex());
            for (auto & file : programFiles.files)
            {
                if (!file.localToProgram)
                    continue;

                // do additional checks to ensure the special file are skipped over
                if (IsSpecialFile(file.path))
                    continue;

                auto relPath = "/" + file.path;
                if (encrypt && boost::regex_search(relPath, encryptReg))
                    file.encrypted = true;

                if (unencrypt && boost::regex_search(relPath, unencryptReg))
                    file.encrypted = false;

                if (exclude)
                {
                    if (file.required) // can't filter out required files
                        continue;
                    if (boost::regex_search(relPath, excludeReg))
                        file.excluded = true;
                }
                
            }
        }

        return programFiles;
    }

    ProgramFiles GetFileForProgramExport(std::vector<std::shared_ptr<ProgramData::BaseObject>> const& objects, const std::string& unaFile)
    {
        // get all the files used by unaFile
        auto files = GetFilesReferencedByProgram(objects, unaFile);

        // read options.cfg file
        ExportConfig config = ReadExportConfig(bfs::path(unaFile).parent_path().string());

        // filter files using the config info
        return GetAdditionalFilesFromConfig(files, config);
    }
}}
