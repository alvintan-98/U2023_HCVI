#include <iostream>
#include <sstream>
#include "ReadExportConfig.h"
#include "include/cfg_profile.hxx"
#include <boost/filesystem.hpp>

namespace bfs = boost::filesystem;

namespace {
    // ex) additional_files = ["*.una", "*.uno", "*.upf", "*.so"]
    std::vector<std::string> parseArray(const std::string& org, const std::string& var)
    {
        // remove spaces
        std::string str = org;
        str.erase(std::remove_if(str.begin(), str.end(), isspace), str.end());

        // check and remove brackets
        if (str.front() != '[' || str.back() != ']')
            throw std::runtime_error("Missing bracket: " + var + " = " + org);
        str = str.substr(1, str.size() - 2);

        // split by ','
        std::vector<std::string> list;
        std::stringstream        strm(str);
        std::string              line;
        while (getline(strm, line, ','))
            list.push_back(line);

        std::vector<std::string> files;
        files.reserve(list.size());
        for (auto& file : list)
        {
            if (file.front() != '"' || file.back() != '"')
                throw std::runtime_error("Missing '\"' in the string: " + var + " = " + org);
            files.push_back(file.substr(1, file.size() - 2)); // remove quotes
        }
        return files;
    }

    void readConfigFile(stgcore::TestProgram::ExportConfig& exportConfig, CfgProfile& cfg)
    {
        std::string addFiles = cfg.GetStr("additional_files");
        if (!addFiles.empty())
            exportConfig.additionalFiles = parseArray(addFiles, "additional_files");

        std::string excFiles = cfg.GetStr("excluded_files");
        if (!excFiles.empty())
            exportConfig.excludedFiles = parseArray(excFiles, "excluded_files");

        std::string encFiles = cfg.GetStr("encrypted_files");
        if (!encFiles.empty())
            exportConfig.encryptedFiles = parseArray(encFiles, "encrypted_files");

        std::string unencFiles = cfg.GetStr("unencrypted_files");
        if (!unencFiles.empty())
            exportConfig.unencryptedFiles = parseArray(unencFiles, "unencrypted_files");
    }
}

namespace stgcore { namespace TestProgram {
    ExportConfig ReadExportConfig(const std::string& unaPath)
    {
        ExportConfig exportConfig;
        const char*  section = "export";
        const char*  env     = getenv("EXPORT_CONFIG_OVERRIDE");

        std::string cfgFile = (env ?: "/opt/ltx/site/options.cfg");
        try
        {
            CfgProfile cfg(cfgFile.c_str());
            if (cfg.IsOpen() && cfg.SetSection(section))
                readConfigFile(exportConfig, cfg);

            if (!env)
            {
                cfgFile = (unaPath.empty() ? "." : unaPath) + "/local_options.cfg";
                CfgProfile localCfg(cfgFile.c_str());
                if (localCfg.IsOpen() && localCfg.SetSection(section))
                    readConfigFile(exportConfig, localCfg);
            }
        }
        catch (std::exception& ex)
        {
            throw std::runtime_error("Failed to parse " + cfgFile + ": " + ex.what());
        }

        return exportConfig;
    }
}}
