#include "test_program/utils/ExportManifest.h"
#include "ascii_io/AsciiIO.h"
#include "test_program/utils/ProgramFileList.h"
#include "test_program/utils/ExportProgram.h"
#include "test_program/utils/EncryptContext.h"
#include "encryption/EncryptionInterface.h"
#include <boost/program_options.hpp>
#include <boost/filesystem.hpp>
#include <boost/algorithm/string/predicate.hpp>
#include <boost/optional.hpp>
#include <iostream>
#include "test_program/utils/export_program_cli/CliCommon.h"
#include "stgcore/licensing/client/Licensing.h"
#include "CompileTimeStringStuff.h"
#include "fileapi/FileStream.h"

namespace po = boost::program_options;
namespace fs = boost::filesystem;
using namespace stgcore;

int main(int argc, char* argv[])
{
    po::options_description desc("Usage: DecryptProgram [-o <path>] [-l <path>] <filename>\nOptions");

    // clang-format off
    desc.add_options()
        ("output,o", po::value<std::string>()->default_value(""), "copy path for output directory (default no output)")
        ("logfile,l", po::value<std::string>()->default_value(""), "output transcript file for export operation (default, don’t generate logfile)")
        ("help,h", "output help");
    // clang-format on

    po::options_description hiddenDesc("Hidden Options");
    std::string             unittest;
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

        std::string fileName = vm["filename"].as<std::string>();
        std::string output   = vm["output"].as<std::string>();
        std::string logFile  = vm["logfile"].as<std::string>();

        if (!fs::exists(fileName))
            throw std::runtime_error("'" + fileName + "' does not exist");

        //Check if the path passed in are valid and write permission
        output = fs::absolute(output).string();
        checkPermissions(output);

        if (!vm["logfile"].defaulted())
        {
            if (logFile.empty())
                throw std::runtime_error("logfile is passed in but is empty");
            else
                checkPermissions(logFile);
            logFile = fs::absolute(logFile).string();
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
        if (fs::path(fileName).extension() == ".log")
        {
            std::unique_ptr<std::istream> logFile = stgcore::FileAPI::IFileStream(fileName, stgcore::Encryption::StreamKey::Global);
            std::ofstream writeFile(output);
            writeFile << logFile->rdbuf();
            writeFile.close();
            return true;
        }

        TestProgram::SetEncryptContext({.toBase64   = &Encryption::ToBase64,
                                        .fromBase64 = &Encryption::FromBase64});
        // we are decrypting the program, open the manifest file and read the file names from it
        const std::string file = TestProgram::UnaToManifest(fileName);
        if (!fs::exists(file))
            throw std::runtime_error("Manifest file does not exist");

        TestProgram::ExportManifest masterManifest = TestProgram::ReadExportManifest(fileName);

        std::string key;
        try
        {
            key = GetSiteTrustedKey(false);
        }
        catch (const std::exception& e)
        {
            std::cerr << "Error: " << e.what() << std::endl;
            return 0;
        }
        try
        {
            Encryption::ImportTrusted(key);
            try
            {
                Encryption::Import(masterManifest.programKey);
            }
            catch (std::exception const& e)
            {
                throw std::runtime_error(e.what());
            }
        }
        catch (const std::exception &ex)
        {
            std::string what = ex.what();
            if (!what.empty())
            {
                std::cerr << "Decryption Error: " << what << std::endl;
                return 0;
            }
            // errors thrown by ImportTrusted/Generate might be a bit more sensitive, so show the user
            // something generic and/or easier to understand
            std::cerr << "Encryption key import failed.\nWas \"" + Encryption::TrustedKeyFilename();
            std::cerr << "\" properly generated with the GenerateTrustedKey program?" << std::endl;
            return 0;
        }

        // There is no distinction between the Writing of the manifest file between ExportProgram and DecryptProgram
        // Added variable to ensure that the file is correctly written with the encrypted manifest version
        masterManifest.fromDecrypt = std::make_pair<bool, bool>(true, (bool)masterManifest.encryptionFlag);

        masterManifest.encryptionFlag  = false;
        masterManifest.outputDirectory = output;
        masterManifest.logFilePath     = logFile;

        try
        {
            if (!Encryption::EnableRemoteDebugWithPassword("")) // ImportTrusted makes any code pass
            {
                throw std::runtime_error("DecryptProgram failed - likely due to " + Encryption::TrustedKeyFilename() + " changing after program was encrypted.");        
            }
            auto expProgData = std::make_shared<TestProgram::ExportProgData>(masterManifest);
            auto prog        = std::make_shared<cli_progress>();
            TestProgram::GetExportProgData(masterManifest, expProgData, prog, true);
            TestProgram::ExportProgramExecute(masterManifest, expProgData, prog);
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
