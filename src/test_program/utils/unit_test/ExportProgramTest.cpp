#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>
#include <memory>
#include <set>
#include <boost/filesystem.hpp>
#include "Files.h"
namespace bfs = boost::filesystem;

#include <iostream>

#include "../ExportProgram.h"

using namespace stgcore::TestProgram;

BOOST_AUTO_TEST_SUITE(ExportProgramTest)

std::vector<std::string> output;
bool                     onlyStopOnError = false;
struct test_progress : stgcore::FileAPI::Progress
{
    void BeginFileCopy(std::string const& filename, bool runningTar) const override
    {
    }
    void EndFileCopy(std::string const& filename, bool runningTar) const override
    {
    }
    void Warning(std::string const& string) const override
    {
        output.push_back(string);
        if (!onlyStopOnError)
            throw stgcore::FileAPI::Cancel();
    }
    void Info(std::string const& string) const override
    {
        output.push_back(string);
        if (!onlyStopOnError)
            throw stgcore::FileAPI::Cancel();
    }
};

BOOST_AUTO_TEST_CASE(Errors)
{
    std::string error;
    try
    {
        stgcore::TestProgram::GetFilesForProgram("/dev/null");
    }
    catch (std::exception const& e)
    {
        if (std::string(e.what()).find("Parsing Unison program failed:") != std::string::npos)
            error = e.what();
    }
    BOOST_REQUIRE(!error.empty());

    const std::string                  unaFile = "../Programs/coverage/Program/TestProg.una";
    stgcore::TestProgram::ProgramFiles files   = stgcore::TestProgram::GetFilesForProgram(unaFile);

    std::set<std::string> csvFiles;
    for (const auto& file : files.files)
    {
        BOOST_REQUIRE(file.exists == true);
        std::string ext = bfs::path(file.path).extension().string();
        BOOST_TEST_INFO(file.path);
        // these extensions will be required if directly referenced by the una, or not if they were not directly referenced
        if (ext != ".so" && ext != ".unl")
        {
            if ((ext == ".una" || ext == ".so" || ext == ".uno" || ext == ".csv" || ext == ".upf" || ext == ".unl") && file.path.find("Patterns/PatternSource/") == std::string::npos)
                BOOST_REQUIRE(file.required == true);
            else
                BOOST_REQUIRE(file.required == false);
        }
        if (file.encrypted && (ext == ".una" || ext == ".unl" || ext == ".uno" || ext == ".upf" || ext == ".csv"))
            BOOST_REQUIRE(file.key == stgcore::Encryption::StreamKey::Program);
        else if (file.encrypted && (ext == ".so" || ext == ".cpp" || ext == ".h"))
            BOOST_REQUIRE(file.key == stgcore::Encryption::StreamKey::CPPSource);

        if (ext == ".csv")
            csvFiles.insert(bfs::path(file.path).is_absolute() ? file.path : (bfs::path(files.basePath) / file.path).string());
    }

    BOOST_TEST(files.csvPrivateLimitTable.size() == csvFiles.size());
    for (auto const& csv : files.csvPrivateLimitTable)
    {
        BOOST_TEST(csvFiles.count(csv.first) > 0);
        BOOST_TEST(csv.second == false);
    }

    output.clear();
    stgcore::TestProgram::ExportManifest manifest;
    manifest.outputDirectory = "/dev/null";

    manifest.files = files;

    try
    {
        auto expProgData = std::make_shared<ExportProgData>(manifest);
        auto prog        = std::make_shared<test_progress>();
        if (GetExportProgData(manifest, expProgData, prog))
            ExportProgramExecute(manifest, expProgData, prog);
    }
    catch (std::exception const& e)
    {
        output.push_back(e.what());
    }

    BOOST_REQUIRE(output.size() == 1);
    BOOST_REQUIRE(output[0].find("File is required but is located outside the program") != std::string::npos);

    output.clear();
    manifest.files.files.clear();
    stgcore::TestProgram::ProgramFiles::ProgramFile file {};
    file.path           = "localPath";
    file.localToProgram = true;
    file.required       = true;
    manifest.files.files.push_back(file);

    try
    {
        auto expProgData = std::make_shared<ExportProgData>(manifest);
        auto prog        = std::make_shared<test_progress>();
        if (GetExportProgData(manifest, expProgData, prog))
            ExportProgramExecute(manifest, expProgData, prog);
    }
    catch (std::exception const& e)
    {
        output.push_back(e.what());
    }

    BOOST_REQUIRE(output.size() == 1);
    BOOST_REQUIRE(output[0].find("File is required but doesn't exist") != std::string::npos);

    output.clear();
    manifest.files.files.clear();
    file                = {};
    file.path           = "localPath";
    file.localToProgram = true;
    file.required       = true;
    file.excluded       = true;
    file.exists         = true;
    manifest.files.files.push_back(file);

    try
    {
        auto expProgData = std::make_shared<ExportProgData>(manifest);
        auto prog        = std::make_shared<test_progress>();
        if (GetExportProgData(manifest, expProgData, prog))
            ExportProgramExecute(manifest, expProgData, prog);
    }
    catch (std::exception const& e)
    {
        output.push_back(e.what());
    }

    BOOST_REQUIRE(output.size() == 1);
    BOOST_REQUIRE(output[0].find("File is required but is being excluded") != std::string::npos);

    output.clear();
    manifest.files.files.clear();
    manifest.files.unaFileName = "EncryptedV1.una";
    manifest.encryptionFlag    = true;
    file                       = {};
    file.path                  = "EncryptedV1.una";
    file.localToProgram        = true;
    file.required              = true;
    file.exists                = true;
    manifest.files.files.push_back(file);
    manifest.files.basePath = bfs::current_path().string();
    manifest.encryptionFlag = true;
    try
    {
        auto expProgData = std::make_shared<ExportProgData>(manifest);
        auto prog        = std::make_shared<test_progress>();
        if (GetExportProgData(manifest, expProgData, prog))
            ExportProgramExecute(manifest, expProgData, prog);
    }
    catch (std::exception const& e)
    {
        output.push_back(e.what());
    }
    manifest.encryptionFlag = false;

    BOOST_TEST_INFO(output.size());
    BOOST_REQUIRE(output.size() == 1);
    BOOST_TEST_INFO(output[0]);
    BOOST_REQUIRE(output[0].find("Failed to read file - unsupported encryption version while reading file") != std::string::npos);


    output.clear();
    manifest.files.files.clear();
    manifest.files.unaFileName = "EncryptedV2.una";
    manifest.encryptionFlag    = true;
    file                       = {};
    file.path                  = "EncryptedV2.una";
    file.localToProgram        = true;
    file.required              = true;
    file.exists                = true;
    manifest.files.files.push_back(file);
    manifest.files.basePath = bfs::current_path().string();
    manifest.encryptionFlag = true;
    try
    {
        auto expProgData = std::make_shared<ExportProgData>(manifest);
        auto prog        = std::make_shared<test_progress>();
        if (GetExportProgData(manifest, expProgData, prog))
            ExportProgramExecute(manifest, expProgData, prog);
    }
    catch (std::exception const& e)
    {
        output.push_back(e.what());
    }
    manifest.encryptionFlag = false;

    BOOST_TEST_INFO(output.size());
    BOOST_REQUIRE(output.size() == 1);
    BOOST_TEST_INFO(output[0]);
    BOOST_REQUIRE(output[0].find("Cannot export an already encrypted file") != std::string::npos);

    output.clear();
    onlyStopOnError            = true;
    manifest.files.unaFileName = files.files[0].path;
    manifest.files             = files;
    manifest.encryptionFlag    = false;

    try
    {
        auto expProgData = std::make_shared<ExportProgData>(manifest);
        auto prog        = std::make_shared<test_progress>();
        if (GetExportProgData(manifest, expProgData, prog))
            ExportProgramExecute(manifest, expProgData, prog);
    }
    catch (std::exception const& e)
    {
        output.push_back(e.what());
    }

    for (auto str : output)
        std::cout << str << std::endl;
    BOOST_REQUIRE(output.size() == 11);
    for (int i = 0; i < output.size() - 1; ++i)
        BOOST_REQUIRE(output[i].find("File is required") != std::string::npos);
    BOOST_REQUIRE(output[output.size() - 1].find("Expected a directory:") != std::string::npos);

    output.clear();
    stgcore::TestProgram::ExportManifest cleanmanifest;
    cleanmanifest.outputDirectory = "cleanmanifest";

    cleanmanifest.files = stgcore::TestProgram::GetFilesForProgram(unaFile);

    try
    {
        auto expProgData = std::make_shared<ExportProgData>(cleanmanifest);
        auto prog        = std::make_shared<test_progress>();
        if (GetExportProgData(cleanmanifest, expProgData, prog))
        {
            stgcore::FileAPI::Files::File otherManifest;
            otherManifest.relativeToBasePath = "someother_manifest.xml";
            expProgData->files.files.push_back(otherManifest);
            stgcore::FileAPI::Files::File anotherManifest;
            otherManifest.relativeToBasePath = "another_manifest.xml";
            expProgData->files.files.push_back(anotherManifest);
            ExportProgramExecute(cleanmanifest, expProgData, prog);
        }
    }
    catch (std::exception const& e)
    {
        output.push_back(e.what());
    }

    BOOST_REQUIRE(output.size() == 11);
    BOOST_REQUIRE(output[10].find("_manifest.xml files may not be included in an Export Program package. Only the one created automatically is allowed.") != std::string::npos);
}

BOOST_AUTO_TEST_CASE(Basic)
{
    const std::string                  unaFile = "ExportHeaderDir/Header.una";
    stgcore::TestProgram::ProgramFiles files   = stgcore::TestProgram::GetFilesForProgram(unaFile);

    output.clear();
    stgcore::TestProgram::ExportManifest manifest;
    bfs::path                            exeDir = bfs::read_symlink("/proc/self/exe").parent_path();
    manifest.outputDirectory                    = (exeDir / "ExportHeaderDir/exported").string();
    if (bfs::exists(exeDir / "ExportHeaderDir/exported"))
        bfs::remove_all(exeDir / "ExportHeaderDir/exported");

    manifest.files                                       = files;
    stgcore::TestProgram::ProgramFiles::ProgramFile file = {};
    file.path                                            = "Header.una";
    file.localToProgram                                  = true;
    file.required                                        = true;
    file.exists                                          = true;
    file.key                                             = stgcore::Encryption::StreamKey::Program;
    manifest.files.files.push_back(file);

    // make sure the exported una doesn't exist
    BOOST_REQUIRE(!(bfs::exists(bfs::path(manifest.outputDirectory) / file.path)));

    auto expProgData = std::make_shared<ExportProgData>(manifest);
    auto prog        = std::make_shared<test_progress>();
    if (GetExportProgData(manifest, expProgData, prog))
        ExportProgramExecute(manifest, expProgData, prog);

    // and now it should
    BOOST_TEST_INFO(file.path);
    BOOST_REQUIRE(bfs::exists(bfs::path(manifest.outputDirectory) / file.path));

    /////////////////////////////////////////////////////////////////////////////////////
    // now check that we can't export again if we can't overwrite the manifest
    output.clear();
    bfs::path  srcManPath(exeDir / "ExportHeaderDir/Header_manifest.xml");
    bfs::perms oldPerms = bfs::status(srcManPath).permissions();
    bfs::permissions(srcManPath, bfs::perms::owner_read);

    try
    {
        auto expProgData = std::make_shared<ExportProgData>(manifest);
        auto prog        = std::make_shared<test_progress>();
        if (GetExportProgData(manifest, expProgData, prog))
            ExportProgramExecute(manifest, expProgData, prog);
    }
    catch (std::exception const& e)
    {
        output.push_back(e.what());
    }
    bfs::permissions(srcManPath, oldPerms);

    BOOST_REQUIRE(output.size() == 1);
    BOOST_REQUIRE(output[0].find("Cannot overwrite existing manifest file") != std::string::npos);


    /////////////////////////////////////////////////////////////////////////////////////
    // now check that we can't export again if we have no manifest and can't write to src dir
    output.clear();
    bfs::remove(srcManPath);
    oldPerms = bfs::status(exeDir / "ExportHeaderDir").permissions();
    bfs::permissions(exeDir / "ExportHeaderDir", bfs::perms::owner_read | bfs::perms::owner_exe);

    try
    {
        auto expProgData = std::make_shared<ExportProgData>(manifest);
        auto prog        = std::make_shared<test_progress>();
        if (GetExportProgData(manifest, expProgData, prog))
            ExportProgramExecute(manifest, expProgData, prog);
    }
    catch (std::exception const& e)
    {
        output.push_back(e.what());
    }
    bfs::permissions(exeDir / "ExportHeaderDir", oldPerms);

    BOOST_REQUIRE(output.size() == 1);
    BOOST_REQUIRE(output[0].find("Cannot write manifest file into existing program") != std::string::npos);
}

BOOST_AUTO_TEST_CASE(Tar)
{
    const std::string                  unaFile = "ExportHeaderDir/Header.una";
    stgcore::TestProgram::ProgramFiles files   = stgcore::TestProgram::GetFilesForProgram(unaFile);

    output.clear();
    stgcore::TestProgram::ExportManifest manifest;
    bfs::path                            exeDir = bfs::read_symlink("/proc/self/exe").parent_path();

    /////////////////////////////////////////////////////////////////////////////////////
    // now check to a bad tar file path (can't write to dir)
    manifest.files                                       = files;
    stgcore::TestProgram::ProgramFiles::ProgramFile file = {};
    file.path                                            = "Header.una";
    file.localToProgram                                  = true;
    file.required                                        = true;
    file.exists                                          = true;
    file.key                                             = stgcore::Encryption::StreamKey::Program;
    manifest.files.files.push_back(file);
    manifest.encryptionFlag = true;
    output.clear();
    manifest.tarFilePath = (exeDir / "ExportHeaderDir/exported/out.tgz").string();
    bfs::path tarDir     = exeDir / "ExportHeaderDir/exported";
    auto      oldPerms   = bfs::status(tarDir).permissions();
    bfs::permissions(tarDir, bfs::perms::owner_read | bfs::perms::owner_exe);

    try
    {
        auto expProgData = std::make_shared<ExportProgData>(manifest);
        auto prog        = std::make_shared<test_progress>();
        if (GetExportProgData(manifest, expProgData, prog))
            ExportProgramExecute(manifest, expProgData, prog);
    }
    catch (std::exception const& e)
    {
        output.push_back(e.what());
    }
    bfs::permissions(tarDir, oldPerms);
    BOOST_REQUIRE(output.size() == 1);
    BOOST_REQUIRE(output[0].find("Permissions do not allow writing") != std::string::npos);

    /////////////////////////////////////////////////////////////////////////////////////
    // now check a good tar
    output.clear();
    auto tarfile = bfs::path(manifest.tarFilePath);
    BOOST_REQUIRE(!bfs::exists(tarfile));
    try
    {
        auto expProgData = std::make_shared<ExportProgData>(manifest);
        auto prog        = std::make_shared<test_progress>();
        if (GetExportProgData(manifest, expProgData, prog))
            ExportProgramExecute(manifest, expProgData, prog);
    }
    catch (std::exception const& e)
    {
        output.push_back(e.what());
    }
    BOOST_REQUIRE(output.size() > 0);
    BOOST_REQUIRE(bfs::exists(tarfile));

    /////////////////////////////////////////////////////////////////////////////////////
    // now check a bad tar (can't overwrite existing file)
    output.clear();
    oldPerms = bfs::status(tarfile).permissions();
    bfs::permissions(tarfile, bfs::perms::owner_read);
    try
    {
        auto expProgData = std::make_shared<ExportProgData>(manifest);
        auto prog        = std::make_shared<test_progress>();
        if (GetExportProgData(manifest, expProgData, prog))
            ExportProgramExecute(manifest, expProgData, prog);
    }
    catch (std::exception const& e)
    {
        output.push_back(e.what());
    }
    bfs::permissions(tarfile, oldPerms);

    BOOST_REQUIRE(output.size() == 1);
    BOOST_REQUIRE(output[0].find("Permissions do not allow writing") != std::string::npos);
}

BOOST_AUTO_TEST_SUITE_END()
