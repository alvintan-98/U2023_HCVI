#pragma once
#include <set>
#include <vector>
#include <memory>
#include <string>
#include "fileapi/Files.h"
#include "ProgramFiles.h"
#include "ReadExportConfig.h"

#pragma GCC visibility push(default)

namespace stgcore {}
namespace stgcore { 
    namespace ProgramData {
        class BaseObject;
    }
    namespace TestProgram {
        // Find all the files used by the unaFile including .cpp, .h, .so, .cvs etc
        ProgramFiles GetFilesReferencedByProgram(std::vector<std::shared_ptr<ProgramData::BaseObject>> const& objects, const std::string& unaFile);

        // Calls GetProgramFileList() to get all program files.
        // Read options.cfg to include or execlude files and also find the files to encrypt.
        ProgramFiles GetFileForProgramExport(std::vector<std::shared_ptr<ProgramData::BaseObject>> const& objects, const std::string& unaFile);

        // Build the package data from the given files and the config data (for unit test)
        ProgramFiles GetAdditionalFilesFromConfig(const ProgramFiles& files, const ExportConfig& config);

        std::string GetBasePath(const std::string& unaFile);

        // use to check if passing file path is a special file or not
        // currently only checks for *.tpra and Watermark.txt
        bool IsSpecialFile(const std::string & filePath);

        Encryption::StreamKey GetKeyForExtension(const std::string& extension);
    }
}
#pragma GCC visibility pop
