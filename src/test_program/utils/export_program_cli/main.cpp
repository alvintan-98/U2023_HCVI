#include "test_program/utils/ExportManifest.h"
#include "ascii_io/AsciiIO.h"
#include "test_program/utils/ProgramFileList.h"
#include "test_program/utils/ExportProgram.h"
#include "test_program/utils/EncryptContext.h"
#include "encryption/EncryptionInterface.h"
#include "stgcore/licensing/client/Licensing.h"
#include "CompileTimeStringStuff.h"

#include <boost/program_options.hpp>
#include <boost/filesystem.hpp>
#include <boost/algorithm/string/predicate.hpp>
#include <boost/optional.hpp>

#include <future>
#include <chrono>
#include <mutex>
#include <termios.h>

namespace po = boost::program_options;
namespace fs = boost::filesystem;
using namespace stgcore;

#include <sstream>
#include <iostream>
#include "test_program/utils/export_program_cli/CliCommon.h"

int main(int argc, char* argv[])
{
    std::string password;

    po::options_description desc("Usage: ExportProgram [-o <path>] [-t <path>] [-e] [-p <password>] [-N] [-l <path>] <filename>\nOptions");

    // clang-format off
    desc.add_options()
        ("output,o", po::value<std::string>()->default_value(""), "copy path for output directory (default no output)")
        ("tarfile,t", po::value<std::string>()->default_value(""), "file name and path for generated tarfile (default no tarfile)")
        ("encrypt,e", "encrypt program if set (default false)")
        ("password,p", po::value<std::string>(&password), "remote debug password (only used for encrypted programs - will be prompted if not supplied)")
        ("nomanifest,N", "don't use the manifest file, generate config from scratch (default, use manifest if available)")
        ("logfile,l", po::value<std::string>()->default_value(""), "output transcript file for export operation (default, don't generate logfile)")
         ("help,h", "output help");
    // clang-format on

    po::options_description hiddenDesc("Hidden Options");

    std::string serverinfo;
    std::string unittest;
    hiddenDesc.add_options()("filename", po::value<std::string>(), "input test program filename (required)");
    hiddenDesc.add_options()("unittest", po::value<std::string>(&unittest), "unit test");

    po::positional_options_description positional;
    positional.add("filename", -1);

    po::options_description finalOptions;
    finalOptions.add(desc).add(hiddenDesc);
    try
    {
        po::variables_map vm;
        po::store(po::command_line_parser(argc, argv)
                      .options(finalOptions)
                      .positional(positional)
                      .run(),
                  vm);

        if (vm.count("help"))
        {
            std::cerr << desc << "\n";
            return 1;
        }

        // Notify about any errors (such as required fields)
        po::notify(vm);

        if (!vm.count("filename"))
            throw po::error("input test program filename option missing");

        std::string fileName     = vm["filename"].as<std::string>();
        std::string output       = vm["output"].as<std::string>();
        std::string tarFile      = vm["tarfile"].as<std::string>();
        bool        encrypt      = vm.count("encrypt");
        bool        skipManifest = vm.count("nomanifest");
        std::string logFile      = vm["logfile"].as<std::string>();

        //Check if the path passed in are valid and write permission
        if (fileName.empty())
            throw po::error("input test program filename option is empty");

        if (!vm["output"].defaulted())
        {
            output = fs::absolute(output).string();
            checkPermissions(output);
        }

        if (!vm["tarfile"].defaulted())
        {
            if (tarFile.empty())
                throw std::runtime_error("tarfile is passed in but is empty");
            else
                checkPermissions(tarFile);
        }

        if (tarFile.empty() && (output.empty()))
            throw std::runtime_error("tarFile and output are both empty");

        if (!vm["logfile"].defaulted())
        {
            if (logFile.empty())
                throw std::runtime_error("logfile is passed in but is empty");
            else
                checkPermissions(logFile);
        }

        Encryption::StartStandalone();

        // Will throw an exception in EnableRemoteDebugWithPassword or Import
        // if licensing check fails
        Encryption::SetLicenseCheckoutCallback([&](bool development) {
            std::string feature;
            if (development)
                feature = Licensing::details::obfuscate("Encrypt-Dev").str();
            else
                feature = Licensing::details::obfuscate("Encrypt-Prod").str();

            return Licensing::TestAndCheckout(feature, 1, true);
        });

        TestProgram::SetEncryptContext({.toBase64   = &Encryption::ToBase64,
                                        .fromBase64 = &Encryption::FromBase64});
        TestProgram::ExportManifest masterManifest;
        std::string                 output_dir = vm["output"].defaulted() ? "" : fs::absolute(output).string();

        //Get program files
        TestProgram::ProgramFiles programFiles = TestProgram::GetFilesForProgram(fileName);
        // Make main manifest file
        if (!skipManifest)
            masterManifest = TestProgram::MergeManifest(programFiles);
        else
            masterManifest.files = programFiles;

        if (!vm["encrypt"].defaulted())
            masterManifest.encryptionFlag = encrypt;

        masterManifest.outputDirectory = output_dir;
        masterManifest.tarFilePath     = tarFile.empty() ? "" : fs::absolute(tarFile).string();
        masterManifest.logFilePath     = logFile.empty() ? "" : fs::absolute(logFile).string();

        try
        {
            auto expProgData = std::make_shared<TestProgram::ExportProgData>(masterManifest);
            auto prog        = std::make_shared<cli_progress>();
            if (GetExportProgData(masterManifest, expProgData, prog))
            {
                if (masterManifest.encryptionFlag)
                {
                    std::string key;
                    try
                    {
                        key = GetSiteTrustedKey(true);
                    }
                    catch (const std::exception& e)
                    {
                        throw std::runtime_error(e.what());
                    }
                    try
                    {
                        getPassword(password, "remote debug");
                        Encryption::ImportTrusted(key);
                        try
                        {
                            expProgData->writtenManifest.programKey = Encryption::Generate(password);
                        }
                        catch (const std::exception& e)
                        {
                            throw std::runtime_error(e.what());
                        }
                    }
                    catch (const std::exception &ex)
                    {
                        std::string what = ex.what();
                        if (!what.empty())
                            throw std::runtime_error(what.c_str());

                        // errors thrown by ImportTrusted/Generate might be a bit more sensitive, so show the user
                        // something generic and/or easier to understand
                        std::string err = "Encryption key generation failed.\nWas \"" + Encryption::TrustedKeyFilename();
                        err += "\" properly generated with the GenerateMasterKey program?";
                        throw std::runtime_error(err);
                    }
                }
                ExportProgramExecute(masterManifest, expProgData, prog);
            }
        }
        catch (std::exception const& e)
        {
            std::cerr << "Error: " << e.what() << "\n";
        }
    }
    catch (std::exception const& e)
    {
        std::cerr << "Error: " << e.what() << "\n";
        std::cerr << desc << "\n";
    }
}
