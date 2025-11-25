#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MODULE ExecutableTest

#include <boost/test/unit_test.hpp>
#include <boost/filesystem.hpp>
#include <boost/filesystem/path.hpp>

#include <cstdlib>
#include <vector>
#include <string>
#include <stdlib.h>
#include <iostream>
#include <fstream>

BOOST_AUTO_TEST_SUITE(ExecutableTest)

namespace fs = boost::filesystem;

fs::path testPath       = fs::read_symlink("/proc/self/exe").parent_path();
std::string target      = std::getenv("TARGET_NAME")?:"";
fs::path basePath       = "/opt/ltx/releases/" + std::string(std::getenv("TARGET_NAME")?:"");
fs::path executablePath = basePath / "common" / "scripts" / "executable.py";
std::string archName    = std::getenv("ARCH_NAME")?:"";
std::vector<std::string> updates = {"000000" , "123456", "999999"};
fs::path fakeExecutable = testPath / "../TestExecutable.py";


std::string exec(const fs::path &cmd, const std::string &args = "")
{
    std::array<char, 128> buffer;
    std::string result;
    std::shared_ptr<FILE> pipe(popen((cmd.string() + " " + args).c_str(), "r"), pclose);
    if (!pipe) throw std::runtime_error("popen() failed!");
    while (!feof(pipe.get())) {
        if (fgets(buffer.data(), 128, pipe.get()) != NULL)
            result += buffer.data();
    }
    return result;
}

void SetupFakeTPRA(bool withTarget = true, bool withError = false)
{
    if(fs::exists(testPath / (target + "Default.tpra")))
        fs::remove_all(testPath / (target + "Default.tpra"));
    std::string tpraFile = "<ReleaseAssociation>\n";
    tpraFile += "   <QualifiedRelease>\n";
    tpraFile += "        <Version>"+(withTarget?target:"U9999")+"</Version>\n";
    tpraFile += "        <BuildNumber>000000</BuildNumber>\n";
    if (!withError)
    {
        tpraFile += "   </QualifiedRelease>\n";
    }
    
    tpraFile += "</ReleaseAssociation>";

    std::ofstream file;
    file.open((testPath / (target + "Default.tpra")).string());
    file << tpraFile;
    file.close();
}

void SetupFakeLatestBuild()
{
    std::string fileStr = fs::path(testPath / target / "tpra_files" / "LatestBuild.tpra").string();
    if(fs::exists(fileStr))
        fs::remove_all(fileStr);
    std::string tpraFile = "<ReleaseAssociation>\n";
    tpraFile += "   <QualifiedRelease>\n";
    tpraFile += "        <Version>"+target+")"+"</Version>\n";
    tpraFile += "        <BuildNumber>999999</BuildNumber>\n";
    tpraFile += "   </QualifiedRelease>\n";  
    tpraFile += "</ReleaseAssociation>";

    std::ofstream file;
    file.open(fileStr);
    file << tpraFile;
    file.close();
}

bool CleanFakeBuild()
{
    if(fs::exists(testPath / target))
        fs::remove_all(testPath / target);
    return !fs::exists(testPath / target);
}

void SetupFakeBuild()
{
    fs::create_directory(testPath / target);

    fs::create_directory(testPath / target / "working");
    fs::create_directory(testPath / target / "working" / archName);
    fs::create_directory(testPath / target / "working" / archName / "bin");
    fs::create_directory_symlink(testPath / target / "common" / "scripts" / "executable.py", testPath / target / "working" / archName / "bin" / "realTimeStats");
    

    fs::create_directory(testPath / target / "common");
    fs::create_directory(testPath / target / "common" / "scripts");
    fs::copy_file(executablePath, testPath / target / "common" / "scripts" / "executable.py", fs::copy_options::overwrite_existing);

    fs::create_directory(testPath / target / "tpra_files");
    SetupFakeLatestBuild();

    fs::create_directory(testPath / target / "updates");
    for( unsigned i = 0; i < updates.size(); ++i)
    {
        fs::create_directory(testPath / target / "updates" / updates[i]);
        fs::create_directory(testPath / target / "updates" / updates[i] / "common");
        fs::create_directory(testPath / target / "updates" / updates[i] / "common" / "scripts");
        fs::copy_file(fakeExecutable , testPath / target / "updates" / updates[i] / "common" / "scripts" / "evxrun" );
        fs::create_directory(testPath / target / "updates" / updates[i]/ archName);
        fs::create_directory(testPath / target / "updates" / updates[i] / archName / "bin");
        fs::create_directory(testPath / target / "updates" / updates[i] / archName / "com");
        fs::copy_file(fakeExecutable, testPath / target / "updates" / updates[i] / archName / "bin" / "realTimeStats");
        fs::copy_file(fakeExecutable , testPath / target / "updates" / updates[i] / archName / "com" / "cex");
        
    }

    fs::create_directory(testPath / target / archName);
    fs::create_directory(testPath / target / archName / "bin");
    fs::create_directory(testPath / target / archName / "com");

    fs::create_directory_symlink(testPath / target / "common" / "scripts" / "executable.py", testPath / target / "common" / "scripts" / "evxrun");
    fs::create_directory_symlink(testPath / target / "common" / "scripts" / "executable.py", testPath / target / archName / "bin" / "realTimeStats");
    fs::create_directory_symlink(testPath / target / "common" / "scripts" / "executable.py", testPath / target / archName / "com" / "cex");
}

BOOST_AUTO_TEST_CASE(CheckBuild)
{ 
    BOOST_REQUIRE(fs::exists(basePath));
    BOOST_REQUIRE(fs::exists(executablePath));
}

BOOST_AUTO_TEST_CASE(CheckScript)
{
    BOOST_REQUIRE(CleanFakeBuild());
    SetupFakeBuild();
    unsetenv("UTL_TPRA_BUILD_NUMBER_UNIT_TEST");
    unsetenv("UTL_TPRA_BUILD_NUMBER");
    BOOST_REQUIRE(getenv("UTL_TPRA_BUILD_NUMBER_UNIT_TEST") == NULL);
    BOOST_REQUIRE(getenv("UTL_TPRA_BUILD_NUMBER") == NULL);


    // Should find and run the newest update
    BOOST_CHECK(exec(testPath / target / "common" / "scripts" / "evxrun").find("/updates/999999/common/scripts/evxrun") != std::string::npos);
    BOOST_CHECK(exec(testPath / target / archName / "bin" / "realTimeStats").find("/updates/999999/" + archName + "/bin/realTimeStats") != std::string::npos);
    BOOST_CHECK(exec(testPath / target / archName / "com" / "cex").find("/updates/999999/" + archName + "/com/cex") != std::string::npos);
    BOOST_CHECK(exec(testPath / target / "common" / "scripts" / "evxrun", "arg1 arg2 arg3").find("['arg1', 'arg2', 'arg3']") != std::string::npos);

    // Should fail due to filename not matching Version
    SetupFakeTPRA(false);
    setenv("UTL_TPRA_BUILD_NUMBER_UNIT_TEST", testPath.string().c_str() , 1);
    std::cout << exec(testPath / target / "common" / "scripts" / "evxrun") <<  std::endl;
    BOOST_CHECK(exec(testPath / target / "common" / "scripts" / "evxrun").find("Version in file doesn't match the filename in") != std::string::npos);
    BOOST_CHECK(exec(testPath / target / archName / "bin" / "realTimeStats").find("Version in file doesn't match the filename in") != std::string::npos);
    BOOST_CHECK(exec(testPath / target / archName / "com" / "cex").find("Version in file doesn't match the filename in") != std::string::npos);
    BOOST_CHECK(exec(testPath / target / "common" / "scripts" / "evxrun", "arg1 arg2 arg3").find("Version in file doesn't match the filename in") != std::string::npos);

    // Should fail due to bad xml file
    SetupFakeTPRA(true, true);
    BOOST_REQUIRE(getenv("UTL_TPRA_BUILD_NUMBER_UNIT_TEST") == (testPath).string());
    BOOST_CHECK(exec(testPath / target / "common" / "scripts" / "evxrun").find("Failed to parse") != std::string::npos);
    BOOST_CHECK(exec(testPath / target / archName / "bin" / "realTimeStats").find("Failed to parse") != std::string::npos);
    BOOST_CHECK(exec(testPath / target / archName / "com" / "cex").find("Failed to parse") != std::string::npos);
    BOOST_CHECK(exec(testPath / target / "common" / "scripts" / "evxrun", "arg1 arg2 arg3").find("Failed to parse") != std::string::npos);

    // Should run the build number from the tpra file
    SetupFakeTPRA(true);
    BOOST_REQUIRE(getenv("UTL_TPRA_BUILD_NUMBER_UNIT_TEST") == (testPath).string());
    BOOST_CHECK(exec(testPath / target / "common" / "scripts" / "evxrun").find(target + "/updates/000000/common/scripts/evxrun") != std::string::npos);
    BOOST_CHECK(exec(testPath / target / archName / "bin" / "realTimeStats").find(target + "/updates/000000/" + archName + "/bin/realTimeStats") != std::string::npos);
    BOOST_CHECK(exec(testPath / target / archName / "com" / "cex").find(target + "/updates/000000/" + archName + "/com/cex") != std::string::npos);
    BOOST_CHECK(exec(testPath / target / "common" / "scripts" / "evxrun", "arg1 arg2 arg3").find("['arg1', 'arg2', 'arg3']") != std::string::npos);

    // Should use the environment variable
    setenv("UTL_TPRA_BUILD_NUMBER", "123456" , 1);
    BOOST_CHECK(exec(testPath / target / "common" / "scripts" / "evxrun").find(target + "/updates/123456/common/scripts/evxrun") != std::string::npos);
    BOOST_CHECK(exec(testPath / target / archName / "bin" / "realTimeStats").find(target + "/updates/123456/" + archName + "/bin/realTimeStats") != std::string::npos);
    BOOST_CHECK(exec(testPath / target / archName / "com" / "cex").find(target + "/updates/123456/" + archName + "/com/cex") != std::string::npos);
    BOOST_CHECK(exec(testPath / target / "common" / "scripts" / "evxrun", "arg1 arg2 arg3").find("['arg1', 'arg2', 'arg3']") != std::string::npos);

    // Should get an error
    setenv("UTL_TPRA_BUILD_NUMBER", "654321", 1);
    BOOST_CHECK(exec(testPath / target / "common" / "scripts" / "evxrun").find("Cannot find excutable:") != std::string::npos);
    BOOST_CHECK(exec(testPath / target / archName / "bin" / "realTimeStats").find("Cannot find excutable:") != std::string::npos);
    BOOST_CHECK(exec(testPath / target / archName / "com" / "cex").find("Cannot find excutable:") != std::string::npos);
    BOOST_CHECK(exec(testPath / target / "common" / "scripts" / "evxrun", "arg1 arg2 arg3").find("Cannot find excutable:") != std::string::npos);
}

BOOST_AUTO_TEST_CASE(ArgTest)
{
    // BOOST_REQUIRE(CleanFakeBuild());
    // SetupFakeBuild();
    unsetenv("UTL_TPRA_BUILD_NUMBER_UNIT_TEST");
    unsetenv("UTL_TPRA_BUILD_NUMBER");
    BOOST_REQUIRE(getenv("UTL_TPRA_BUILD_NUMBER_UNIT_TEST") == NULL);
    BOOST_REQUIRE(getenv("UTL_TPRA_BUILD_NUMBER") == NULL);

    BOOST_CHECK(exec(testPath / target / "common" / "scripts" / "evxrun", "arg1 arg2 arg3").find("['arg1', 'arg2', 'arg3']") != std::string::npos);
    BOOST_CHECK(exec(testPath / target / "common" / "scripts" / "evxrun", "arg1 \"arg2 arg3\"").find("['arg1', 'arg2 arg3']") != std::string::npos);
}


BOOST_AUTO_TEST_CASE(LinkIssue)
{
    // BOOST_REQUIRE(CleanFakeBuild());
    // SetupFakeBuild();
    unsetenv("UTL_TPRA_BUILD_NUMBER_UNIT_TEST");
    unsetenv("UTL_TPRA_BUILD_NUMBER");
    BOOST_REQUIRE(getenv("UTL_TPRA_BUILD_NUMBER_UNIT_TEST") == NULL);
    BOOST_REQUIRE(getenv("UTL_TPRA_BUILD_NUMBER") == NULL);
    if(fs::is_symlink(fs::symlink_status(testPath / "evxrun")))
        fs::remove(testPath / "evxrun");
    fs::create_directory_symlink(testPath / target / "common" / "scripts" / "evxrun", testPath / "evxrun");

    if(fs::is_symlink(fs::symlink_status(testPath / "ltx")))
        fs::remove(testPath / "ltx");
    fs::create_directory_symlink(testPath / "opt" / "ltx" / "ltx_os", testPath / "ltx");

    if (fs::exists(testPath / "opt"))
        fs::remove_all(testPath / "opt");
    fs::create_directory(testPath / "opt");
    fs::create_directory(testPath / "opt" / "ltx");
    fs::create_directory_symlink(testPath / target / archName, testPath / "opt" / "ltx" / "ltx_os");

    BOOST_CHECK(exec(testPath / target / "common" / "scripts" / "evxrun").find("/updates/999999/common/scripts/evxrun") != std::string::npos);
    // Test that we remove the `working` from the path
    BOOST_CHECK(exec(testPath / target / "working" / archName / "bin" / "realTimeStats") == exec(testPath / target / archName / "bin" / "realTimeStats"));

    BOOST_CHECK(exec(testPath / "opt" / "ltx" / "ltx_os" / "bin" / "realTimeStats") == exec(testPath / target / archName / "bin" / "realTimeStats"));
    BOOST_CHECK(exec(testPath / "ltx" / "bin" / "realTimeStats") == exec(testPath / target / archName / "bin" / "realTimeStats"));
}
BOOST_AUTO_TEST_SUITE_END()
