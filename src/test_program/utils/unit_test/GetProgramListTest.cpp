#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>

#include <boost/filesystem.hpp>
namespace bfs = boost::filesystem;

#include <iostream>

#include "test_program/utils/ProgramFileList.h"
#include "ascii_io/AsciiIO.h"
#include "../ExportManifest.h"
#include "../ReadExportConfig.h"

using namespace stgcore;
using namespace stgcore::TestProgram;

BOOST_AUTO_TEST_SUITE(GetProgramListTest)

BOOST_AUTO_TEST_CASE(Basic)
{
    const std::string          unaFile     = "../Programs/coverage/Program/TestProg.una";
    AsciiIO::UnisonProgramData programData = AsciiIO::ParseUnisonSyntax(unaFile);
    BOOST_TEST_REQUIRE(programData.successful);
    BOOST_TEST_REQUIRE(programData.errors.empty());

    auto files = GetFilesReferencedByProgram(programData.objects, unaFile);

    bfs::recursive_directory_iterator it("../Programs/coverage"), end;
    std::set<std::string>             expectedExtensions {".una", ".uno", ".upf", ".csv", ".cpp", ".so", ".unl", ".gpdb", ".h", ".hpp", ".hxx", "hh"};

    std::set<std::string>             expectedFiles;
    for (; it != end; ++it)
    {
        bfs::path path = it->path();
        if (expectedExtensions.count(path.extension().string()))
            expectedFiles.insert(bfs::relative("/vobs/src/test_program/utils/unit_test" + path.string().substr(2), "/vobs/sys/unit_test/common/test_programs/coverage").string());
    }

    // Make a copy before we add the absolute paths so we can test GetCommonBasePath below
    std::vector<std::string> expectedFilesCopy(expectedFiles.begin(), expectedFiles.end());

    // These are in an application library that is not referenced by the TestProg.una
    expectedFiles.erase("Libraries/DependentAppLib/DependentAppLib.cpp");
    // This is a separate una for compiling the dependent library
    expectedFiles.erase("Program/TestProg_compile.una");

    expectedFiles.erase("ObjectsSubdir1/Symlink.uno");
    expectedFiles.erase("ObjectsSubdir1/Symlink.uno");
    expectedFiles.erase("Program/UserFile.csv");
    expectedFiles.insert("ObjectsSubdir1/ObjectsSubdir2/Symlink.uno");

    auto expectedFiltered = expectedFiles;

    expectedFiles.insert("/vobs/sys/unit_test/common/test_programs/coverage/Limits/LimitTable.csv");
    expectedFiles.insert("/vobs/sys/unit_test/common/test_programs/coverage/ObjectsSubdir1/Empty.uno");
    expectedFiles.insert("/vobs/sys/unit_test/common/test_programs/coverage/ObjectsSubdir1/ObjectsSubdir2/Empty.uno");
    expectedFiles.insert("/vobs/sys/unit_test/common/test_programs/coverage/ObjectsSubdir1/ObjectsSubdir2/SubObjects.uno");
    expectedFiles.insert("/vobs/sys/unit_test/common/test_programs/coverage/ObjectsSubdir1/SubObjects.uno");


    std::vector<std::string> filesStr;

    for (auto& file : files.files)
    {
        auto it = expectedFiles.find(file.path);
        BOOST_TEST_INFO(file.path);
        BOOST_REQUIRE(it != expectedFiles.end());
        expectedFiles.erase(it);
    }
    std::string unexpectedFiles;
    for (auto& file : expectedFiles)
    {
        unexpectedFiles += file + ", ";
    }
    BOOST_TEST_INFO(unexpectedFiles);
    BOOST_TEST(expectedFiles.empty());
}

BOOST_AUTO_TEST_CASE(BinChecker)
{
    bfs::path   customerDir = getenv("CUSTOMER_DIR") ?: "";
    std::string archName    = getenv("ARCH_NAME") ?: "";
    BOOST_TEST_REQUIRE(!customerDir.empty());
    BOOST_TEST_REQUIRE(!archName.empty());

    bfs::path                  binCheckerDir     = bfs::weakly_canonical(customerDir / "test_programs/BinChecker");
    bfs::path                  binCheckerProgram = binCheckerDir / "Program/BinChecker.una";
    AsciiIO::UnisonProgramData programData       = AsciiIO::ParseUnisonSyntax(binCheckerProgram.string());
    BOOST_TEST_REQUIRE(programData.successful);
    BOOST_TEST_REQUIRE(programData.errors.empty());

    std::set<std::string> expectedFiles {
        "Libraries/AppsLib/BinChecker.cpp",
        "Libraries/AppsLib/" + archName + "/libBinCheckerAppLib.un.so",
        "Program/BinChecker.una"};

    auto                     files = GetFilesReferencedByProgram(programData.objects, binCheckerProgram.string());
    std::vector<std::string> filesStr;
    for (const auto& file : files.files)
    {
        if (file.localToProgram)
            filesStr.push_back(bfs::absolute(bfs::path(files.basePath) / file.path).lexically_normal().string());
        else
            filesStr.push_back(bfs::absolute(file.path).lexically_normal().string());
    }
    for (auto& file : filesStr)
    {
        BOOST_TEST_INFO(file);
        bfs::path relativePath = bfs::relative(file, binCheckerDir);
        auto      it           = expectedFiles.find(relativePath.string());
        BOOST_CHECK(it != expectedFiles.end());
        expectedFiles.erase(it);
    }
    for (auto& file : expectedFiles)
        BOOST_TEST_INFO(file);
    BOOST_TEST(expectedFiles.empty());
}

BOOST_AUTO_TEST_CASE(OtherSpecialFiles)
{
    // use the ExportHeaderDir
    const std::string  unaFile = "ExportHeaderDir/PlusOne.una";
    AsciiIO::UnisonProgramData programData       = AsciiIO::ParseUnisonSyntax(unaFile);
    BOOST_TEST_REQUIRE(programData.successful);
    BOOST_TEST_REQUIRE(programData.errors.empty());

    stgcore::TestProgram::ProgramFiles files   = GetFilesReferencedByProgram(programData.objects, unaFile);
    // enVisionCoords.def file handled by BinChecker above
    std::set<std::string> expectedFiles {
        "PlusOne.una",
        "PlusOne.tpra",
        "Watermark.txt"};

    for (const auto& file : files.files)
    {
        std::string fileStr;
        if (file.localToProgram)
            fileStr = bfs::absolute(bfs::path(files.basePath) / file.path).lexically_normal().string();
        else
            fileStr = bfs::absolute(file.path).lexically_normal().string();
        BOOST_TEST_INFO(fileStr);

        bfs::path relativePath = bfs::relative(fileStr, "ExportHeaderDir");
        // if (relativePath.string() != "PlusOne.una" && relativePath.string() != "PlusOne.tpra")
        BOOST_CHECK(file.required == true); // special files are included, not required
        auto      it           = expectedFiles.find(relativePath.string());
        BOOST_CHECK(it != expectedFiles.end());
        expectedFiles.erase(it);
    }
    for (auto& file : expectedFiles)
        BOOST_TEST_INFO(file);
    BOOST_TEST(expectedFiles.empty());
}

namespace {
    struct ChangeDirCxt
    {
        ChangeDirCxt(const bfs::path& dir)
            : curPath(bfs::current_path())
        {
            bfs::current_path(dir);
        }
        ~ChangeDirCxt() { bfs::current_path(curPath); }

        bfs::path curPath;
    };

    struct SetEnvCxt
    {
        SetEnvCxt(const char* env, const char* value)
            : envName(env)
        {
            setenv(env, value, 1);
        }
        ~SetEnvCxt() { unsetenv(envName.c_str()); }

        std::string envName;
    };

    bool Compair(const ProgramFiles& lhs, const ProgramFiles& rhs)
    {
        if (lhs.basePath != rhs.basePath)
            return false;
        if (lhs.unaFileName != rhs.unaFileName)
            return false;
        if (lhs.files.size() != rhs.files.size())
            return false;
        for (unsigned int idx = 0; idx < lhs.files.size(); ++idx)
        {
            if (lhs.files[idx].exists != rhs.files[idx].exists)
                return false;
            if (lhs.files[idx].required != rhs.files[idx].required)
                return false;
            if (lhs.files[idx].excluded != rhs.files[idx].excluded)
                return false;
            if (lhs.files[idx].encrypted != rhs.files[idx].encrypted)
                return false;
            if (lhs.files[idx].localToProgram != rhs.files[idx].localToProgram)
                return false;
        }
        return true;
    }

}

BOOST_AUTO_TEST_CASE(RelativePath)
{
    bfs::path   customerDir = getenv("CUSTOMER_DIR") ?: "";
    std::string archName    = getenv("ARCH_NAME") ?: "";
    BOOST_TEST_REQUIRE(!customerDir.empty());
    BOOST_TEST_REQUIRE(!archName.empty());

    bfs::path binCheckerDir = bfs::weakly_canonical(customerDir / "test_programs/BinChecker");

    // cd to the BinChecker directory
    ChangeDirCxt cdir(binCheckerDir);
    BOOST_TEST_REQUIRE(bfs::current_path() == binCheckerDir);

    bfs::path                  binCheckerProgram = "Program/BinChecker.una";
    AsciiIO::UnisonProgramData programData       = AsciiIO::ParseUnisonSyntax(binCheckerProgram.string());
    BOOST_TEST_REQUIRE(programData.successful);
    BOOST_TEST_REQUIRE(programData.errors.empty());

    std::set<std::string> expectedFiles {
        "Libraries/AppsLib/BinChecker.cpp",
        "Libraries/AppsLib/" + archName + "/libBinCheckerAppLib.un.so",
        "Program/BinChecker.una"};

    auto filelist = GetFilesReferencedByProgram(programData.objects, binCheckerProgram.string());
    {
        BOOST_TEST(expectedFiles.size() == filelist.files.size());
        for (auto& file : filelist.files)
        {
            bfs::path relativePath = bfs::relative(file.path, binCheckerDir);
            auto      it           = expectedFiles.find(relativePath.string());
            BOOST_CHECK(it != expectedFiles.end());
        }
    }

    binCheckerProgram = "./Program/BinChecker.una";
    programData       = AsciiIO::ParseUnisonSyntax(binCheckerProgram.string());
    BOOST_TEST_REQUIRE(programData.successful);
    BOOST_TEST_REQUIRE(programData.errors.empty());

    {
        auto files = GetFilesReferencedByProgram(programData.objects, binCheckerProgram.string());
        BOOST_TEST(Compair(filelist, files));
    }

    // cd to the BinChecker/Program directory
    binCheckerDir /= "Program";
    bfs::current_path(binCheckerDir);
    BOOST_TEST_REQUIRE(bfs::current_path() == binCheckerDir);
    binCheckerProgram = "BinChecker.una";
    programData       = AsciiIO::ParseUnisonSyntax(binCheckerProgram.string());
    BOOST_TEST_REQUIRE(programData.successful);
    BOOST_TEST_REQUIRE(programData.errors.empty());

    {
        auto files = GetFilesReferencedByProgram(programData.objects, binCheckerProgram.string());
        BOOST_TEST(Compair(filelist, files));
    }

    binCheckerProgram = "./BinChecker.una";
    programData       = AsciiIO::ParseUnisonSyntax(binCheckerProgram.string());
    BOOST_TEST_REQUIRE(programData.successful);
    BOOST_TEST_REQUIRE(programData.errors.empty());

    {
        auto files = GetFilesReferencedByProgram(programData.objects, binCheckerProgram.string());
        BOOST_TEST(Compair(filelist, files));
    }
}

BOOST_AUTO_TEST_CASE(GetFiles)
{
    const std::string          unaFile     = "../Programs/coverage/Program/TestProg.una";
    AsciiIO::UnisonProgramData programData = AsciiIO::ParseUnisonSyntax(unaFile);
    BOOST_TEST_REQUIRE(programData.successful);
    BOOST_TEST_REQUIRE(programData.errors.empty());

    SetEnvCxt cxt("EXPORT_CONFIG_OVERRIDE", "../local_options.cfg");
    auto      package = GetFileForProgramExport(programData.objects, unaFile);
    BOOST_TEST(package.basePath == "/vobs/src/test_program/utils/unit_test/Programs/coverage");
    BOOST_TEST(package.unaFileName == "Program/TestProg.una");
    std::string filesString;
    for (auto file : package.files)
        filesString += file.path + ", ";
    BOOST_TEST_INFO(filesString);
    BOOST_TEST(package.files.size() == 56);

    auto basePath = package.basePath;

    // additional_files
    std::string           archName = getenv("ARCH_NAME") ?: "";
    std::set<std::string> expected = {
        "Libraries/AppsLib/build/Applib1/x86_64_linux_5.14.0/AppLib.cpp.d",
        "Libraries/AppsLib2/build/Applib2/x86_64_linux_5.14.0/AppLib.cpp.d",
        "Libraries/DependentAppLib/build/DependentAppLib/x86_64_linux_5.14.0/DependentAppLib.cpp.d",
        "Program/TestProg_compile.una",
        "README"
    };
    auto size = package.files.size();

    for (auto idx = size - 3; idx < size; ++idx)
    {
        auto& file = package.files[idx].path;
        BOOST_TEST_INFO(file);
        BOOST_CHECK(expected.find(file) != expected.end());
    }

    for (auto file : package.files)
    {
        BOOST_TEST_INFO(file.path);
        bfs::path path = file.path;
        if (file.localToProgram)
            BOOST_TEST(path.is_relative());
        else
            BOOST_TEST(!path.is_relative());

        // excluded_files
        BOOST_TEST_INFO(file.path);
        auto ext = path.extension().string();
        if (path.string().find("Patterns/") != std::string::npos)
        {
            if (ext == ".uno")
                BOOST_TEST(file.excluded == true);
        }

        // paths that are not within the programs base path are excluded
        if (path.string().find("/vobs/sys/unit_test/common/test_programs/coverage/") != std::string::npos)
        {
            // paths that fail here
            // path.string(): "/vobs/sys/unit_test/common/test_programs/coverage/"
            // program base path: "/vobs/src/test_program/utils/unit_test/Programs/coverage"
            BOOST_TEST(file.excluded == true);
        }

        // encrypted_files
        BOOST_TEST_INFO(file.path);
        // local_options.cfg
        // [export]
        // additional_files = ["*.una", "README*", "*.cpp.d"]
        // excluded_files = ["Patterns/**/*.uno"]
        // encrypted_files = ["*.uno", "*.una"]
        // unencrypted_files = ["ObjectsSubdir1/**", "*.h"]
        if (stgcore::TestProgram::RequiredEncryptedFiles.count(ext) && ext == ".una")
        {
            // based on local_options.cfg
            // program being exported is always encrypted/required
            if (file.path == "Program/TestProg.una")
            {
                BOOST_TEST(file.encrypted == true);
                BOOST_TEST(file.required == true);
            }
            else
            {
                // additional una file is encrypted but is not required
                // based on config file
                BOOST_TEST(file.encrypted == true);
                BOOST_TEST(file.required == false);
            }
        }
        else if (stgcore::TestProgram::RequiredEncryptedFiles.count(ext) && path.string().find("libDependentAppLib.un.so") != std::string::npos)
        {
            // un.so's are normally required && encrypted with the exception of dependent libraries.
            // these un.so's are not required but are encrypted.
            BOOST_TEST(file.encrypted == true);
            BOOST_TEST(file.required == false);
        }
        else if (stgcore::TestProgram::RequiredEncryptedFiles.count(ext) && path.string().find("ObjectsSubdir1") == std::string::npos)
        {
            if (!file.excluded)
            {
                // unl files are normally required/encrypted but this one isn't referenced by the una/uno files
                // thus leads to an encrypted file but not required
                if (file.path == "Program/test.unl")
                {
                    BOOST_TEST(file.encrypted == true);
                    BOOST_TEST(file.required == false);
                }
                else
                    BOOST_TEST((file.encrypted && file.required));
            }
            else
            {
                if (path.string().find("/vobs/sys/unit_test/common/test_programs/coverage/") == std::string::npos)
                {
                    BOOST_TEST(file.encrypted == true);
                    BOOST_TEST(file.required == false);   
                }
                else
                {
                    // to handle: "/vobs/sys/unit_test/common/test_programs/coverage/Limits/LimitTable.csv"
                    BOOST_TEST(file.encrypted == true);
                    BOOST_TEST(file.required == true);  
                }
            }

        }
        else if (stgcore::TestProgram::RequiredEncryptedFiles.count(ext) && path.string().find("ObjectsSubdir1") != std::string::npos)
        {
            if (!file.excluded)
            {
                BOOST_TEST(file.required == true);
                BOOST_TEST(file.encrypted == false);
            }
            else
            {
                BOOST_TEST(file.required == true);
                BOOST_TEST(file.encrypted == true);
            }
        }
        else if (stgcore::TestProgram::CPPSourceExtensions.count(ext))
        {
            if (ext != ".h")
                BOOST_TEST(file.encrypted == true); // cpp source files are automatically encrypted
            else
                BOOST_TEST(file.encrypted == false); // .h files are not encrypted because of config file
        }
    }
}

BOOST_AUTO_TEST_CASE(RegExp)
{
    const std::string unaFile = "/Temp/Program/Temp.una";
    {
        ProgramFiles programFiles {};
        programFiles.basePath    = "/Temp";
        programFiles.unaFileName = "Program/Temp.una";

        ProgramFiles::ProgramFile programFile {};
        programFile.required       = true;
        programFile.localToProgram = true;

        programFile.path = "Program/xyz.uno";
        programFiles.files.push_back(programFile);
        programFile.path = "Program/xyz.una";
        programFiles.files.push_back(programFile);
        programFile.path = "Program/xyzabc.uno";
        programFiles.files.push_back(programFile);
        programFile.path = "Program/abc/xyzab.uno";
        programFiles.files.push_back(programFile);
        programFile.path = "Program/abcxyz.uno";
        programFiles.files.push_back(programFile);
        programFile.path = "Program/xyz/test1.uno";
        programFiles.files.push_back(programFile);
        programFile.path = "Program/xyz/abc/test2.uno";
        programFiles.files.push_back(programFile);
        programFile.path = "xyz.uno";
        programFiles.files.push_back(programFile);
        programFile.required = false;
        programFile.path     = "xyzExclude.uno";
        programFiles.files.push_back(programFile);
        programFile.path = "NotRequired/xyz.uno";
        programFiles.files.push_back(programFile);
        programFile.path = "NotRequired/xyz.una";
        programFiles.files.push_back(programFile);
        programFile.path = "NotRequired/xyzabc.uno";
        programFiles.files.push_back(programFile);
        programFile.path = "NotRequired/abc/xyzab.uno";
        programFiles.files.push_back(programFile);
        programFile.path = "NotRequired/abcxyz.uno";
        programFiles.files.push_back(programFile);
        programFile.path = "NotRequired/xyz/test1.uno";
        programFiles.files.push_back(programFile);
        programFile.path = "NotRequired/xyz/abc/test2.uno";
        programFiles.files.push_back(programFile);

        ExportConfig config;
        config.excludedFiles.push_back("xyz*.uno");
        config.encryptedFiles.push_back("Program/*/*.uno"); // matching one level directories

        auto package = GetAdditionalFilesFromConfig(programFiles, config);
        auto pfiles  = package.files;
        BOOST_TEST(pfiles.size() == 16);
        BOOST_TEST(pfiles[0].path == "Program/xyz.uno");
        BOOST_TEST(pfiles[1].path == "Program/xyz.una");
        BOOST_TEST(pfiles[2].path == "Program/xyzabc.uno");
        BOOST_TEST(pfiles[3].path == "Program/abc/xyzab.uno");
        BOOST_TEST(pfiles[4].path == "Program/abcxyz.uno");
        BOOST_TEST(pfiles[5].path == "Program/xyz/test1.uno");
        BOOST_TEST(pfiles[6].path == "Program/xyz/abc/test2.uno");
        BOOST_TEST(pfiles[7].path == "xyz.uno");
        BOOST_TEST(pfiles[8].path == "xyzExclude.uno");
        BOOST_TEST(pfiles[9].path == "NotRequired/xyz.uno");
        BOOST_TEST(pfiles[10].path == "NotRequired/xyz.una");
        BOOST_TEST(pfiles[11].path == "NotRequired/xyzabc.uno");
        BOOST_TEST(pfiles[12].path == "NotRequired/abc/xyzab.uno");
        BOOST_TEST(pfiles[13].path == "NotRequired/abcxyz.uno");
        BOOST_TEST(pfiles[14].path == "NotRequired/xyz/test1.uno");
        BOOST_TEST(pfiles[15].path == "NotRequired/xyz/abc/test2.uno");

        BOOST_TEST(pfiles[0].encrypted == false);
        BOOST_TEST(pfiles[1].encrypted == false);
        BOOST_TEST(pfiles[2].encrypted == false);
        BOOST_TEST(pfiles[3].encrypted == true);
        BOOST_TEST(pfiles[4].encrypted == false);
        BOOST_TEST(pfiles[5].encrypted == true);
        BOOST_TEST(pfiles[6].encrypted == false);
        BOOST_TEST(pfiles[7].encrypted == false);
        BOOST_TEST(pfiles[8].encrypted == false);
        BOOST_TEST(pfiles[9].encrypted == false);
        BOOST_TEST(pfiles[10].encrypted == false);
        BOOST_TEST(pfiles[11].encrypted == false);
        BOOST_TEST(pfiles[12].encrypted == false);
        BOOST_TEST(pfiles[13].encrypted == false);
        BOOST_TEST(pfiles[14].encrypted == false);
        BOOST_TEST(pfiles[15].encrypted == false);

        BOOST_TEST(pfiles[0].excluded == false);
        BOOST_TEST(pfiles[1].excluded == false);
        BOOST_TEST(pfiles[2].excluded == false);
        BOOST_TEST(pfiles[3].excluded == false);
        BOOST_TEST(pfiles[4].excluded == false);
        BOOST_TEST(pfiles[5].excluded == false);
        BOOST_TEST(pfiles[6].excluded == false);
        BOOST_TEST(pfiles[7].excluded == false);
        BOOST_TEST(pfiles[8].excluded == true);
        BOOST_TEST(pfiles[9].excluded == true);
        BOOST_TEST(pfiles[10].excluded == false);
        BOOST_TEST(pfiles[11].excluded == true);
        BOOST_TEST(pfiles[12].excluded == true);
        BOOST_TEST(pfiles[13].excluded == false);
        BOOST_TEST(pfiles[14].excluded == false);
        BOOST_TEST(pfiles[15].excluded == false);
    }
    {
        ProgramFiles programFiles {};
        programFiles.basePath    = "/Temp";
        programFiles.unaFileName = "Program/Temp.una";

        ProgramFiles::ProgramFile programFile {};
        programFile.required       = true;
        programFile.localToProgram = true;
        programFile.path           = "Program/test.una";
        programFiles.files.push_back(programFile);
        programFile.required = false;
        programFile.path     = "Program/test1.uno";
        programFiles.files.push_back(programFile);
        programFile.path = "Program/test2.uno";
        programFiles.files.push_back(programFile);
        programFile.path = "Program/abc/test3.uno";
        programFiles.files.push_back(programFile);
        programFile.path = "Program/xyz/test4.uno";
        programFiles.files.push_back(programFile);
        programFile.path = "Program/xyz/tmp/test5.uno";
        programFiles.files.push_back(programFile);

        ExportConfig config;
        config.excludedFiles.push_back("Program/**/*.uno"); // matching no sub & all sub directories

        auto package = GetAdditionalFilesFromConfig(programFiles, config);
        BOOST_TEST(package.files.size() == 6);
        BOOST_TEST(package.files[0].path == "Program/test.una");
        BOOST_TEST(package.files[0].excluded == false);
        for (int i = 1; i < package.files.size(); ++i)
            BOOST_TEST(package.files[i].excluded == true);
    }
    {
        ProgramFiles programFiles {};
        programFiles.basePath    = "/Temp";
        programFiles.unaFileName = "Program/Temp.una";

        ProgramFiles::ProgramFile programFile {};
        programFile.required       = true;
        programFile.localToProgram = true;
        programFile.path           = "Program/abcd/test.uno";
        programFiles.files.push_back(programFile);
        programFile.path = "Program/abttcd/test1.uno";
        programFiles.files.push_back(programFile);
        programFile.path = "Program/abttcd/tesst1.uno";
        programFiles.files.push_back(programFile);
        programFile.path = "Program/ab/cd/test2.uno";
        programFiles.files.push_back(programFile);
        programFile.path = "Program/abc/d/test3.uno";
        programFiles.files.push_back(programFile);

        ExportConfig config;
        config.excludedFiles.push_back("Program/ab*cd/test*.uno");
        config.encryptedFiles.push_back("*.uno");
        config.unencryptedFiles.push_back("*tt*/*.uno");

        auto package = GetAdditionalFilesFromConfig(programFiles, config);
        auto pfiles  = package.files;
        BOOST_TEST(pfiles.size() == 5);
        BOOST_TEST(pfiles[0].path == "Program/abcd/test.uno");
        BOOST_TEST(pfiles[1].path == "Program/abttcd/test1.uno");
        BOOST_TEST(pfiles[2].path == "Program/abttcd/tesst1.uno");
        BOOST_TEST(pfiles[3].path == "Program/ab/cd/test2.uno");
        BOOST_TEST(pfiles[4].path == "Program/abc/d/test3.uno");
        BOOST_TEST(pfiles[0].encrypted == true);
        BOOST_TEST(pfiles[1].encrypted == false);
        BOOST_TEST(pfiles[2].encrypted == false);
        BOOST_TEST(pfiles[3].encrypted == true);
        BOOST_TEST(pfiles[4].encrypted == true);
    }
    {
        ProgramFiles programFiles {};
        programFiles.basePath    = "/Temp";
        programFiles.unaFileName = "Program/Temp.una";

        ProgramFiles::ProgramFile programFile {};
        programFile.required       = false;
        programFile.localToProgram = true;
        programFile.path           = "Program/test.uno";
        programFiles.files.push_back(programFile);
        programFile.path = "Program/Program/test1.uno";
        programFiles.files.push_back(programFile);
        programFile.path = "Program/xyz/Program/test2.uno";
        programFiles.files.push_back(programFile);

        ExportConfig config;
        config.excludedFiles.push_back("Program/*.uno");

        auto package = GetAdditionalFilesFromConfig(programFiles, config);
        BOOST_TEST(package.files.size() == 3);
        auto pfiles = package.files;
        BOOST_TEST(pfiles[0].excluded == true);
        BOOST_TEST(pfiles[1].excluded == true);
        BOOST_TEST(pfiles[2].excluded == true);
    }
}

BOOST_AUTO_TEST_SUITE_END()
