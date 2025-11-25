#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>

#include <pugixml.hpp>
#include <boost/filesystem.hpp>
namespace bfs = boost::filesystem;

#include <iostream>

#include "ascii_io/AsciiIO.h"
#include "../ExportManifest.h"
#include "../ReadExportConfig.h"
#include "../WatermarkFile.h"

using namespace stgcore::TestProgram;

namespace {
    // Returns a lambda for the BOOST_*_EXCEPTION predicate
    // to compare the exception string and add context in case it fails
    inline auto expectThrow(const std::string& str)
    {
        return [str](std::exception const& ex) {
            BOOST_TEST_INFO(std::string("Actual: \"") + ex.what() + '"');
            return std::string(ex.what()) == str;
        };
    }

    void clearManifests(std::string directory)
    {
        bfs::path manifestDir(directory);
        boost::system::error_code ec;  
        bfs::directory_iterator end_itr;
        for (bfs::directory_iterator itr(manifestDir, ec); itr != end_itr; ++itr)
        {
            if (bfs::is_directory(itr->status())) 
                continue;
            if (((itr->path().string().size()) >= 13) && 
                (itr->path().string().compare(itr->path().string().size()-13, std::string::npos, "_manifest.xml") == 0))
                bfs::remove(itr->path(), ec);
        }
    }
}

BOOST_AUTO_TEST_SUITE(ExportManifestTest)

namespace {
    void Compare(ExportManifest one, ExportManifest two)
    {
        BOOST_TEST(one.outputDirectory == two.outputDirectory);
        BOOST_TEST(one.logFilePath == two.logFilePath);
        BOOST_TEST(one.tarFilePath == two.tarFilePath);
        BOOST_TEST(one.encryptionFlag == two.encryptionFlag);

        // BOOST_TEST(one.files.basePath == two.files.basePath);
        BOOST_TEST(one.files.unaFileName == two.files.unaFileName);
        BOOST_TEST(one.files.files.size() == two.files.files.size());
        if (one.files.files.size() != two.files.files.size())
            return;

        for (int i = 0; i < one.files.files.size(); ++i)
        {
            auto file1 = one.files.files[i];
            auto file2 = two.files.files[i];
            BOOST_TEST(one.files.files[i].path == two.files.files[i].path);
            BOOST_TEST(one.files.files[i].exists == two.files.files[i].exists);
            BOOST_TEST(one.files.files[i].required == two.files.files[i].required);
            BOOST_TEST(one.files.files[i].excluded == two.files.files[i].excluded);
            BOOST_TEST(one.files.files[i].encrypted == two.files.files[i].encrypted);
            BOOST_REQUIRE(one.files.files[i].key == two.files.files[i].key);
            BOOST_TEST(one.files.files[i].localToProgram == two.files.files[i].localToProgram);
        }
    }
}

BOOST_AUTO_TEST_CASE(ReadWriteManifest)
{
    bfs::path testDir = bfs::read_symlink("/proc/self/exe").parent_path();

    ExportManifest empty {};
    WriteExportManifest(empty, (testDir / "empty.una").string());
    ExportManifest emptyRead {};
    emptyRead = ReadExportManifest((testDir / "empty.una").string());
    Compare(empty, emptyRead);

    ExportManifest full {};
    full.outputDirectory    = "outputDirectory";
    full.logFilePath        = "logFilePath";
    full.tarFilePath        = "tarFilePath";
    full.encryptionFlag     = true;

    full.files.basePath    = testDir.string();
    full.files.unaFileName = "full.una";

    ProgramFiles::ProgramFile file {};
    file.localToProgram = false;
    file.required       = true;

    file.path = "/Watermark.txt";
    file.key = stgcore::Encryption::StreamKey::Program;
    full.files.files.push_back(file);

    file.localToProgram = true;
    file.path = "filesToExport1";
    full.files.files.push_back(file);

    file.encrypted = true;
    file.path      = "filesToExport2";
    full.files.files.push_back(file);

    file.path      = "UserData.csv";
    file.key       = stgcore::Encryption::StreamKey::UserData;
    full.files.files.push_back(file);

    file                = {};
    file.localToProgram = true;
    file.excluded       = true;
    file.required       = false;
    file.key            = stgcore::Encryption::StreamKey::CPPSource;

    file.path = "excludedFiles1";
    full.files.files.push_back(file);
    file.path = "excludedFiles2";
    full.files.files.push_back(file);
    file.path = "excludedFiles3";
    full.files.files.push_back(file);

    WriteExportManifest(full, (testDir / "full.una").string());
    ExportManifest fullRead {};
    fullRead = ReadExportManifest((testDir / "full.una").string());
    if (full.encryptionFlag)
    {
        BOOST_TEST(!fullRead.watermarkId.empty()); // watermark must have something
        WatermarkFile w("./");
        // WatermarkId is encrypted each time using active context (should be program key)
        // so it changes each time...just check if it matches the file context.
        BOOST_TEST(w.WatermarkIdMatches(fullRead.watermarkId));
    }

    // now check the written and read data
    Compare(full, fullRead);
    BOOST_TEST(fullRead.files.files.size() == 7);
}

// TODO: Runt his test in the other branch
// BOOST_AUTO_TEST_CASE(DecryptGlobalKeyFields)
// {
//     using namespace stgcore::Encryption;
//     bfs::path testDir = bfs::read_symlink("/proc/self/exe").parent_path();

//     // check that the written key server and program id were obfuscated
//     pugi::xml_document doc;
//     doc.load_file((testDir / "full_manifest.xml").string().c_str());

//     pugi::xml_node root = doc.child("root");
//     std::string    progid(root.child("program_id").first_child().value());
//     std::string    keyserver(root.child("key_server").first_child().value());

//     std::string encrProgId("dFhkf2RQQ716NTjm/unF6E7jh8+6Nxpv3Q");
//     std::string encrKeyServer("rJ6J5sg0M5OFp7Z9U4GoLN0jS1hBtYlLFn4N+Mcn");
//     std::string info = "The tests in DecryptGlobalKeyFields uses hardcoded encrypted values and is to let the developer know that if they ";
//     info += "change the global key (or KeyContext code) it may break EVERY PROTECTED PROGRAM! So be careful.\n";
//     info += "If this test fails, you likely changed the Unison Global encryption key. Know that that means no encrypted ";
//     info += "program from an older release will load. Be careful - you've been warned.\nIf you really meant to make the change that ";
//     info += "breaks this, you'll need to get a new valid program_id/keyserver encrypted pair from full_manifest.xml file.\n";
//     BOOST_TEST_INFO(info);
//     auto ctx = EncryptionKeyContext::Global();

//     BOOST_TEST(EncryptedBytes::decryptFromBase64(encrProgId) == EncryptedBytes::decryptFromBase64(progid));
//     BOOST_TEST(EncryptedBytes::decryptFromBase64(encrKeyServer) == EncryptedBytes::decryptFromBase64(encrKeyServer));
// }

BOOST_AUTO_TEST_CASE(MergeExportManifestTest)
{
    ExportManifest main {};
    ExportManifest other {};
    ExportManifest merge {};

    //Main
    main.outputDirectory   = "outputDirectoryMain";
    main.logFilePath       = "logFilePathMain";
    main.tarFilePath       = "tarFilePathMain";
    main.encryptionFlag    = true;
    main.files.basePath    = "..";
    main.files.unaFileName = "tets.una";
    main.watermarkId       = "doNotReuse";

    ProgramFiles::ProgramFile file = {};
    file.localToProgram            = true;
    file.excluded                  = true;

    file.path = "excludedFiles1";
    main.files.files.push_back(file);

    file.path = "excludedFiles2";
    main.files.files.push_back(file);

    file.path = "excludedFiles3";
    main.files.files.push_back(file);

    file.excluded = false;
    file.path     = "relativeToBasePath";
    main.files.files.push_back(file);

    file.excluded = false;
    bfs::path testDir = bfs::read_symlink("/proc/self/exe").parent_path();
    file.path     = testDir.string();
    main.files.files.push_back(file);


    // Other
    other.encryptionFlag     = false;
    other.files.basePath     = ".";
    other.watermarkId        = "doNotReuseEither";

    file.excluded = true;
    file.path     = "excludedFiles1";
    other.files.files.push_back(file);
    file.path = "filesToExport1";
    other.files.files.push_back(file);

    file.excluded = false;
    file.path     = "relativeToBasePath";
    other.files.files.push_back(file);

    merge = MergeManifest(main, other);

    BOOST_TEST(merge.watermarkId.empty());
    BOOST_TEST(merge.outputDirectory == "outputDirectoryMain");
    BOOST_TEST(merge.logFilePath == "logFilePathMain");
    BOOST_TEST(merge.tarFilePath == "tarFilePathMain");
    BOOST_TEST(merge.encryptionFlag == true);

    BOOST_TEST(merge.files.basePath == ".");

    BOOST_TEST(merge.files.files[0].path == "excludedFiles1");
    BOOST_TEST(merge.files.files[1].path == "excludedFiles2");
    BOOST_TEST(merge.files.files[2].path == "excludedFiles3");
    BOOST_TEST(merge.files.files[3].path == "relativeToBasePath");
    BOOST_TEST(merge.files.files[4].path == "/vobs/src/test_program/utils/unit_test/x86_64_linux_5.14.0_64");
    BOOST_TEST(merge.files.files[5].path == "filesToExport1");

    BOOST_TEST(merge.files.files.size() == 6);
}

BOOST_AUTO_TEST_CASE(UnaToManifestTest)
{
    clearManifests(".");
    BOOST_TEST(UnaToManifest("test") == "/vobs/src/test_program/utils/unit_test/x86_64_linux_5.14.0_64/test_manifest.xml");
    BOOST_TEST(UnaToManifest("/tmp/test") == "/tmp/test_manifest.xml");
    BOOST_TEST(UnaToManifest("test.una") == "/vobs/src/test_program/utils/unit_test/x86_64_linux_5.14.0_64/test_manifest.xml");
    BOOST_TEST(UnaToManifest("/tmp/test.una") == "/tmp/test_manifest.xml");
    BOOST_TEST(UnaToManifest("test.uno") == "/vobs/src/test_program/utils/unit_test/x86_64_linux_5.14.0_64/test_manifest.xml");
    BOOST_TEST(UnaToManifest("/tmp/test.uno") == "/tmp/test_manifest.xml");
    BOOST_TEST(UnaToManifest("../test") == "/vobs/src/test_program/utils/unit_test/test_manifest.xml");
    BOOST_TEST(UnaToManifest("../test.uno") == "/vobs/src/test_program/utils/unit_test/test_manifest.xml");
    BOOST_TEST(UnaToManifest("home/test") == "/vobs/src/test_program/utils/unit_test/x86_64_linux_5.14.0_64/home/test_manifest.xml");
    BOOST_TEST(UnaToManifest("home/test.uno") == "/vobs/src/test_program/utils/unit_test/x86_64_linux_5.14.0_64/home/test_manifest.xml");
    
    // check that we pick up adjacent xmls
    ExportManifest emptyMan {};
    WriteExportManifest(emptyMan, "empty.una");
    BOOST_TEST(UnaToManifest("test.una") == "/vobs/src/test_program/utils/unit_test/x86_64_linux_5.14.0_64/empty_manifest.xml");
    // now ambiguous on manifest throws error
    boost::system::error_code ec;
    bfs::copy("empty_manifest.xml", "full_manifest.xml", ec);
    BOOST_REQUIRE_EXCEPTION(UnaToManifest("test.una"), std::runtime_error,
                            expectThrow("Manifest file matching una file name could not be found. There are 2 _manifest.xml files found adjacent to una file. Could not choose file due to ambiguity.\nExport Program packages should only have one _manifest.xml file."));
    clearManifests(".");
}

BOOST_AUTO_TEST_SUITE_END()
