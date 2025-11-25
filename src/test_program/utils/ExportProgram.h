#pragma once
#include <memory>
#include <string>
#include <sstream>
#include "ProgramFiles.h"
#include "ExportManifest.h"
#include "fileapi/Progress.h"
#include "fileapi/Files.h"

#pragma GCC visibility push(default)
namespace stgcore { namespace TestProgram {
    struct ExportProgData
    {
        ExportManifest    writtenManifest;
        FileAPI::Files    files;
        FileAPI::Files    csvFiles;
        std::stringstream logString;

        ExportProgData(ExportManifest const& orig)
            : writtenManifest(orig)
        {
        }
    };
    ProgramFiles GetFilesForProgram(std::string const& unaFile);
    // return bool is false if operation was cancelled, true to continue to execute the export
    bool GetExportProgData(ExportManifest const& manifest, std::shared_ptr<ExportProgData> gatheredData, std::shared_ptr<FileAPI::Progress> prog, bool decrypt = false);
    void ExportProgramExecute(ExportManifest const& manifest, std::shared_ptr<ExportProgData> gatheredData, std::shared_ptr<FileAPI::Progress> prog);
}}
#pragma GCC visibility pop
