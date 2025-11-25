#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MODULE Encryption_e2e
#include <boost/test/unit_test.hpp>
#include "KeyServerFixture.hpp"
#include <boost/filesystem.hpp>
namespace fs = boost::filesystem;

#include <iostream>
#include <fstream>

#include "curlpp/cURLpp.hpp"
#include "curlpp/Easy.hpp"
#include "curlpp/Options.hpp"
#include "curlpp/Infos.hpp"

#include "rapidjson/document.h"
#include "rapidjson/stringbuffer.h"
#include "rapidjson/prettywriter.h"

#include "include/pstream.h"
#include "unit_test/LtxUnitTestUtils.h"
#include "include/TestProg.hxx"
#include "include/TIPattern.hxx"
#include "object_load.hxx"
#include "encryption/EncryptedHeader.h"
#include "UTL_OA_Pattern.h"
#include <vector>
#include <map>
using namespace std;

extern bool    LtxSoftwareUnitTest;
extern boolean tr_suppress_errors;

fs::path    testDir       = fs::read_symlink("/proc/self/exe").parent_path();
std::string cutomerDir    = std::getenv("CUSTOMER_DIR") ?: "";
std::string executable    = cutomerDir + "/bin/ExportProgram ";
std::string unaFile       = fs::path(testDir / "BinChecker" / "Program" / "BinChecker.una").string();
std::string outputDir     = fs::path(testDir / "output").string() + "/";
std::string outputProgram = (fs::path(outputDir) / "Basic/").string();

const std::string programName      = "MyProgram";
const std::string programVersion   = "1.0.0";
const std::string programPackageId = "1.2.3.4";

// rapidjson::Document GetURL(std::string const& URL)
// {
//     static bool isInitialized = false;
//     if (!isInitialized)
//     {
//         curlpp::initialize(CURL_GLOBAL_ALL);
//         isInitialized = true;
//     }
//     rapidjson::Document rval;
//     curlpp::Easy        req;
//     std::stringstream   fullURL;
//     fullURL << KeyServerFixture::keyServerInfo << URL;
//     req.setOpt<curlpp::options::Url>(fullURL.str());

//     std::ostringstream strm;
//     req.setOpt<curlpp::options::WriteStream>(&strm);

//     req.perform();
//     if (curlpp::infos::ResponseCode::get(req) != 200)
//         throw runtime_error("Failed request to " + URL);

//     rval.Parse(strm.str().c_str());
//     cout << strm.str() << endl;

//     return rval;
// }

BOOST_GLOBAL_FIXTURE(KeyServerFixture);

BOOST_AUTO_TEST_SUITE(ExportProgramTest)

BOOST_AUTO_TEST_CASE(Setup)
{
    string file = (testDir / "BinChecker" / "Program" / "BinChecker.una").string();
    CompilePatterns(file.c_str(), "GX", nullptr, true);

    if (fs::exists(outputDir))
        fs::remove_all(outputDir);
}

BOOST_AUTO_TEST_CASE(ExportProgram)
{
    cout << KeyServerFixture::serverInfo << endl;

    if (fs::exists(outputProgram))
        fs::remove_all(outputProgram);
    BOOST_ASSERT(!fs::exists(outputProgram));

    std::string command = executable + "-e -N -n " + programName + " -v " + programVersion + " -p " + programPackageId + " -u " + KeyServerFixture::serverInfo + " -o " + outputProgram + "BinChecker -a user -w pass " + unaFile;
    std::cout << command << std::endl;
    system(command.c_str());

    BOOST_ASSERT(fs::exists(fs::path(outputProgram) / "BinChecker" / "Program" / "BinChecker.una"));
    BOOST_ASSERT(fs::exists(fs::path(outputProgram) / "BinChecker" / "Libraries" / "AppsLib" / "BinChecker.cpp"));
    BOOST_ASSERT(fs::exists(fs::path(outputProgram) / "BinChecker" / "Program" / "enVisionCoords.def"));
    BOOST_ASSERT(fs::exists(fs::path(outputProgram) / "BinChecker" / "Program" / "BinChecker_manifest.xml"));
}


BOOST_AUTO_TEST_CASE(CheckKeyServerEntriesAfterExport)
{
    // cout << "checking program entries" << endl;
    // vector<map<string, string>> programExpectData = {
    //     {{"name", programName},
    //      {"version", programVersion},
    //      {"packageId", programPackageId}}};
    // rapidjson::Document programResponse(GetURL("/v1/private/program"));
    // BOOST_ASSERT(programResponse.IsArray());
    // BOOST_ASSERT(programResponse.GetArray().Size() == programExpectData.size());
    // auto programExpectDataIterator = programExpectData.begin();
    // for (auto const& record : programResponse.GetArray())
    // {
    //     for (auto field : *programExpectDataIterator)
    //     {
    //         const char* fieldName = field.first.c_str();
    //         BOOST_TEST(record[fieldName].GetString() == field.second);
    //     }
    //     programExpectDataIterator++;
    // }

    // cout << "Checking log entries" << endl;
    // vector<map<string,string>> logExpectData = {
    //     {
    //         { "operation", "Created" },
    //         { "itemType", "Program" },
    //         { "objectName", programName }
    //     }
    // };
    // rapidjson::Document logResponse(GetURL("/v1/private/log"));
    // BOOST_ASSERT(logResponse.IsArray());
    // BOOST_ASSERT(logResponse.GetArray().Size() == logExpectData.size());
    // auto logExpectDataIterator = logExpectData.begin();
    // for (auto const& record : logResponse.GetArray())
    // {
    //     for (auto field : *logExpectDataIterator)
    //     {
    //         const char* fieldName = field.first.c_str();
    //         BOOST_TEST(record[fieldName].GetString() == field.second);
    //     }
    //     logExpectDataIterator++;
    // }
}


BOOST_AUTO_TEST_CASE(LoadEncryptedProgram)
{
    LtxSoftwareUnitTest           = true;
    static string      stringPath = (fs::path(outputProgram) / "BinChecker" / "Program" / "BinChecker.una").string();
    static const char* unaPath[]  = {stringPath.c_str(), nullptr};
    // Test that the load was successful
    BOOST_TEST(UTSetupEnvision("EncryptedProgramLoad", unaPath));

    {
        SharedMemory::lock shmLock;
        // to have patterns saved in the right paths
        SetAIODefaultPath(fs::path(stringPath).parent_path().string().c_str());

        // modify pattern to force file save
        UTL::Pattern pat("Pat_01");
        pat.SetAliasData(1, "H");
    }

    // to return yes for "Do you want to save" from tr_error_handler
    tr_suppress_errors = true;

    string savePath = outputDir + "/save/";
    if (fs::exists(savePath))
        fs::remove_all(savePath);

    // save as encrypted
    string saveFile = savePath + "Program/BinChecker.una";
    string args     = "-justSave -s " + saveFile;
    ExecObjectProcessor(args.c_str());

    BOOST_TEST(fs::exists(saveFile));
    BOOST_TEST(stgcore::Encryption::IsEncryptedFile(saveFile));

    string patUno = savePath + "Patterns/PatternSource/Pat_01.uno";
    BOOST_TEST(fs::exists(patUno));
    BOOST_TEST(stgcore::Encryption::IsEncryptedFile(patUno));

    string patUpf = savePath + "Patterns/PatternBinary/Pat_01.upf";
    BOOST_TEST(fs::exists(patUpf));
    BOOST_TEST(stgcore::Encryption::IsEncryptedFile(patUpf));

    UTCleanupEnvision();
}

// TODO: Enable this when logging it in the key server
// BOOST_AUTO_TEST_CASE(CheckKeyServerEntriesAfterLoad)
// {
//     vector<map<string,string>> expectData = {
//         {
//             { "operation", "ProgramLoad" },
//             { "itemType", "Program" },
//             { "objectName", programName }
//         },
//         {
//             { "operation", "Created" },
//             { "itemType", "Program" },
//             { "objectName", programName }
//         }
//     };
//     cout << "Checking log entries after load" << endl;
//     rapidjson::Document logResponse(GetURL("/v1/log"));
//     BOOST_ASSERT(logResponse.IsArray());
//     BOOST_ASSERT(logResponse.GetArray().Size() == expectData.size());

//     auto expectDataIterator = expectData.begin();
//     for (auto const& record : logResponse.GetArray())
//     {
//         for (auto field : *expectDataIterator)
//         {
//             const char* fieldName = field.first.c_str();
//             BOOST_TEST(record[fieldName].GetString() == field.second);
//         }
//         expectDataIterator++;
//     }
// }

BOOST_AUTO_TEST_SUITE_END()
