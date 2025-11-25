#include "ExportManifest.h"
#include "ProgramFileList.h"
#include "WatermarkFile.h"
#include "EncryptContext.h"

#include <pugixml.hpp>
#include <boost/filesystem.hpp>
#include <iostream>
#include <sstream>
#include <fstream>

namespace fs = boost::filesystem;

namespace stgcore { namespace TestProgram {
    std::string EnumToKeyString(const Encryption::StreamKey key)
    {
        if (key == Encryption::StreamKey::Program)
            return "Program";
        else if (key == Encryption::StreamKey::CPPSource)
            return "CPPSource";
        else if (key == Encryption::StreamKey::Datalog)
            return "Datalog";

        return "UserData";
    }
    Encryption::StreamKey KeyStringToEnum(const std::string& keyString)
    {
        if (keyString == "Program")
            return Encryption::StreamKey::Program;
        else if (keyString == "CPPSource")
            return Encryption::StreamKey::CPPSource;
        else if (keyString == "Datalog")
            return Encryption::StreamKey::Datalog;

        return Encryption::StreamKey::UserData;
    }
    std::string GetRelBasePath(const std::string& unaFile)
    {
        fs::path base = fs::absolute(unaFile).lexically_normal().parent_path();

        // get parent directory if name starts with program (case insensitive)
        std::string dir = base.filename().string();
        std::transform(dir.begin(), dir.end(), dir.begin(), ::tolower);
        if (dir.find("program") == 0)
            return "..";
        return ".";
    }

    void WriteFile(const std::string& path, const pugi::xml_document& doc)
    {
        std::ofstream file;
        if (!path.empty())
        {
            if (!fs::exists(fs::path(path).parent_path()))
                throw std::runtime_error("Failed to find directory: \"" + (fs::path(path).parent_path().string()) + "\".");
            // fs::create_directories(fs::path(path).parent_path());
            file.open(path);
        }
        if (file.is_open())
        {
            doc.print(file);
            file.close();
        }
        else
            throw std::runtime_error("Failed to write file: \"" + path + "\".");
    }

    std::string ToString(bool value)
    {
        return value ? "true" : "false";
    }

    void UpdateLocalAndExists(ProgramFiles& programFiles)
    {
        for (ProgramFiles::ProgramFile& file : programFiles.files)
        {
            if (file.path.empty())
                continue;
            fs::path fullPath;
            if (file.path[0] == '/')
            {
                file.localToProgram = false;
                fullPath            = file.path;
            }
            else
            {
                file.localToProgram = true;
                fullPath            = fs::path(programFiles.basePath) / file.path;
            }
            if (fs::exists(fullPath))
                file.exists = true;
            else
                file.exists = false;
        }
    }

    void AddChild(pugi::xml_node& root, const std::string& name, const std::string& value)
    {
        if (!value.empty())
        {
            pugi::xml_node from = root.append_child(name.c_str());
            from.append_child(pugi::node_pcdata).set_value(value.c_str());
        }
    }

    void AddChild(pugi::xml_node& root, const std::string& name, bool value)
    {
        if (value)
        {
            pugi::xml_node from = root.append_child(name.c_str());
            from.append_child(pugi::node_pcdata).set_value(ToString(value).c_str());
        }
    }

    std::string PickString(const std::string& primaryString, const std::string& secondaryString)
    {
        return primaryString.empty() ? secondaryString : primaryString;
    }

    std::string UnaToManifest(std::string unaPath)
    {
        if (!unaPath.empty())
        {
            fs::path fullUnaPath = fs::absolute(unaPath);
            fs::path unaDir = fs::path(fullUnaPath).parent_path();
            fs::path preferredManifest = (unaDir / (fs::path(unaPath).stem().string() + "_manifest.xml")).lexically_normal();
            if (fs::exists(preferredManifest)) 
                return preferredManifest.string();

            // if preferred doesn't exist, maybe they encrypted multiple una files in one package and are loading a secondary una file, so 
            // check for another manifest
            std::vector<std::string> manifestFiles;
            boost::system::error_code ec;
            fs::directory_iterator end_itr;
            for (fs::directory_iterator itr(unaDir, ec); itr != end_itr; ++itr)
            {
                // There can be instances where a permissions error can occurr.
                // Use a try/catch method to keep crash from happening
                try
                {
                    if (fs::is_directory(itr->status()))
                        continue;
                    if (((itr->path().string().size()) >= 13) && 
                        (itr->path().string().compare(itr->path().string().size()-13, std::string::npos, "_manifest.xml") == 0))
                        manifestFiles.push_back((itr->path().lexically_normal()).string());
                }
                catch (const boost::filesystem::filesystem_error&) {}
            }
            if (manifestFiles.size() == 1)
            {
                return manifestFiles[0];
            }
            if (manifestFiles.size() > 1)
            {
                // should we throw error, or just pick one?
                std::stringstream ss;
                ss << "Manifest file matching una file name could not be found. There are " << manifestFiles.size();
                ss << " _manifest.xml files found adjacent to una file. Could not choose file due to ambiguity.\n";
                ss << "Export Program packages should only have one _manifest.xml file.";
                throw std::runtime_error(ss.str());
                return manifestFiles[0];
            }
            // no pre-existing manifest, so likely generating new file name
            return preferredManifest.string();
        }
        return std::string();
    }

    void WriteExportManifest(const ExportManifest& data, const std::string& path)
    {
        fs::path           pathToUna      = fs::path(data.files.basePath) / data.files.unaFileName;
        std::string        manifestPath   = UnaToManifest(path.empty() ? pathToUna.string() : path);
        bool               encryptionFlag = data.fromDecrypt.first ? data.fromDecrypt.second : data.encryptionFlag;
        pugi::xml_document doc;
        pugi::xml_node     decl           = doc.prepend_child(pugi::node_declaration);
        decl.append_attribute("version")  = "1.0";
        decl.append_attribute("encoding") = "UTF-8";
        pugi::xml_node root               = doc.append_child("root");

        // Fill the doc with the data structure data

        AddChild(root, "program_data", data.programKey);
        // watermarkId is encrypted, too, but with the program key - and only encrypted files are watermarked
        // we also don't know until below if we have a watermark file...
        AddChild(root, "output_directory", data.outputDirectory);
        AddChild(root, "log_file_path", data.logFilePath);
        AddChild(root, "tar_file_Path", data.tarFilePath);
        AddChild(root, "encryption", encryptionFlag);

        bool        watermarkFileExported = false;
        std::string relWatermarkPath;
        if (!data.files.unaFileName.empty())
        {
            std::stringstream ss;
            ss << fs::path(data.files.unaFileName).parent_path().c_str() << '/' << WatermarkFile::GetFilename();
            relWatermarkPath = ss.str();
        }

        if (data.files.files.size() || !data.files.basePath.empty() || !data.files.unaFileName.empty())
        {

            pugi::xml_node from = root.append_child("files");
            if (!data.files.basePath.empty())
                from.append_attribute("base") = GetRelBasePath(data.files.basePath + "/" + data.files.unaFileName).c_str();

            if (!data.files.unaFileName.empty())
                from.append_attribute("una") = data.files.unaFileName.c_str();

            for (ProgramFiles::ProgramFile const& file : data.files.files)
            {
                if (!file.path.empty())
                {
                    pugi::xml_node fileXml = from.append_child("file");
                    fileXml.append_child(pugi::node_pcdata).set_value(file.path.c_str());
                    if (file.exists)
                        fileXml.append_attribute("exists") = true;
                    if (file.required)
                        fileXml.append_attribute("require") = true;
                    if (file.excluded)
                        fileXml.append_attribute("exclude") = true;
                    if (file.encrypted)
                        fileXml.append_attribute("encrypt") = true;
                    fileXml.append_attribute("key") = EnumToKeyString(file.key).c_str();
                    if (!file.excluded && !watermarkFileExported && !relWatermarkPath.empty() && (relWatermarkPath == file.path))
                        watermarkFileExported = true;
                }
            }
        }

        // only encrypted programs are watermarked
        if (encryptionFlag)
        {
            WatermarkFile waterFile;
            if (watermarkFileExported)
            {
                waterFile.SetDirectory(pathToUna.parent_path().c_str());
            }
            AddChild(root, "watermark_id", waterFile.GetWatermarkIdText(watermarkFileExported));
        }

        WriteFile(manifestPath, doc);
    }

    ExportManifest ReadExportManifest(const std::string& testProgram)
    {
        // Validate that we can find and read the manifest file.
        std::string path = UnaToManifest(testProgram);
        if (!fs::exists(path))
            return ExportManifest {};

        pugi::xml_document     doc;
        pugi::xml_parse_result result = doc.load_file(path.c_str());

        if (!result)
            throw std::runtime_error("Failed to read file: \"" + path + "\".");

        ExportManifest rval {};

        // Fill data structure with data
        pugi::xml_node root  = doc.child("root");
        rval.programKey      = root.child("program_data").first_child().value();
        rval.outputDirectory = root.child("output_directory").first_child().value();
        rval.logFilePath     = root.child("log_file_path").first_child().value();
        rval.tarFilePath     = root.child("tar_file_Path").first_child().value();
        rval.encryptionFlag  = std::string(root.child("encryption").first_child().value()) == "true" ? true : false;
        rval.watermarkId     = root.child("watermark_id").first_child().value();

        pugi::xml_node filesNode = root.child("files");
        rval.files.basePath      = GetBasePath(testProgram);
        rval.files.unaFileName   = filesNode.attribute("una").value();
        for (pugi::xml_node_iterator it = filesNode.begin(); it != filesNode.end(); ++it)
        {
            std::string path = it->first_child().value();
            if (!path.empty())
            {
                ProgramFiles::ProgramFile file {};
                file.path                   = path;
                file.exists                 = std::string(it->attribute("exists").value()) == "true" ? true : false;
                file.required               = std::string(it->attribute("require").value()) == "true" ? true : false;
                file.excluded               = std::string(it->attribute("exclude").value()) == "true" ? true : false;
                file.encrypted              = std::string(it->attribute("encrypt").value()) == "true" ? true : false;
                file.key                    = KeyStringToEnum(it->attribute("key").value());
                file.localToProgram         = (file.path.empty() || file.path[0] != '/');
                rval.files.files.push_back(file);
            }
        }
        return rval;
    }

    ExportManifest CleanManifestFiles(ExportManifest const& manifest)
    {
        ExportManifest rval = manifest;

        auto it = rval.files.files.begin();
        while (it != rval.files.files.end())
        {
            it->required = false;
            if (it->localToProgram)
                it->exists = fs::exists(fs::path(rval.files.basePath) / it->path);
            else // Remove all non local files
                it->exists = false;
            if (!it->exists)
                it = rval.files.files.erase(it);
            else
                ++it;
        }
        return rval;
    }

    ExportManifest MergeManifest(ProgramFiles const& filesFromUna)
    {
        ExportManifest fileManifest = CleanManifestFiles(ReadExportManifest((fs::path(filesFromUna.basePath) / filesFromUna.unaFileName).string()));
        ExportManifest unaManifest {};
        unaManifest.files = filesFromUna;
        return MergeManifest(fileManifest, unaManifest);
    }

    ExportManifest MergeManifest(const ExportManifest& filesFromDisk, const ExportManifest& filesFromUna)
    {
        ExportManifest rval {};
        //Disk info takes precedence
        rval.outputDirectory = PickString(filesFromDisk.outputDirectory, filesFromUna.outputDirectory);
        rval.logFilePath     = PickString(filesFromDisk.logFilePath, filesFromUna.logFilePath);
        rval.tarFilePath     = PickString(filesFromDisk.tarFilePath, filesFromUna.tarFilePath);
        rval.encryptionFlag  = filesFromDisk.encryptionFlag; // bool value
        // merge means we haven't registered the program so we shouldn't re-use any encryption stuff
        // as such, the manifest returned will ALWAYS have an empty programKey & watermarkId
        rval.programKey  = "";
        rval.watermarkId = "";

        // Una/Config info takes precedence
        rval.files.basePath    = PickString(filesFromUna.files.basePath, filesFromDisk.files.basePath);
        rval.files.unaFileName = PickString(filesFromUna.files.unaFileName, filesFromDisk.files.unaFileName);

        // Add disk files
        rval.files.files = filesFromDisk.files.files;
        // Files may have been removed so update existing flags
        UpdateLocalAndExists(rval.files);

        // Add una/config info
        for (const ProgramFiles::ProgramFile& unaFile : filesFromUna.files.files)
        {
            auto it = std::find_if(rval.files.files.begin(), rval.files.files.end(),
                                   [&](const ProgramFiles::ProgramFile& x) { return x.path == unaFile.path; });

            if (it == rval.files.files.end())
                // New file so add it to the vector
                rval.files.files.push_back(unaFile);
            else
            {
                // if not a special file, nothing to see here and carry on
                if (!IsSpecialFile(unaFile.path))
                    it->required = unaFile.required; // We found it but we trust the new required flag from the una/config file
                else
                {
                    // else is a special file, force required and non encrypted regardless of what comes from the manifest(filesFromDisk)
                    it->required = true;
                    it->encrypted = false;
                }

                // Also trust the new key attribute for file
                it->key = unaFile.key;
            }
        }
        rval.files.csvPrivateLimitTable = filesFromUna.files.csvPrivateLimitTable;

        return rval;
    }
}}
