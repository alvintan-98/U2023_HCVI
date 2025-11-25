#include <boost/test/unit_test.hpp>
#include "cosmlib/file/FileUtil.h"
#include <iostream>
#include <sys/utsname.h>
#include "boost/filesystem.hpp"

namespace fs = boost::filesystem;
using namespace LTXC::Cosmos;
using namespace std;

BOOST_AUTO_TEST_SUITE(FileUtilUnitTest);

BOOST_AUTO_TEST_CASE(FileUtilUnitTestA)
{
    string arch;
    utsname buf;
    if (uname(&buf) == 0)
        arch = buf.machine;
    string arch_name = getenv("ARCH_NAME") ?: "";
    string arch_name_bits = arch_name + "_64";
    string target_name = getenv("TARGET_NAME") ?: "";
    string build_number = getenv("UTL_TPRA_BUILD_NUMBER") ?: "";
    fs::path expected_base_path = fs::path("/opt/ltx/releases") / target_name;
    fs::path expected_target_path = expected_base_path / "updates" / build_number;
    fs::path expected_arch_path = expected_target_path / arch_name;
    fs::path expected_working_path = expected_base_path / "working" / arch_name;
    fs::path expected_unit_test_path = expected_base_path / "updates" / build_number / "sqa_tests" / arch_name;
    BOOST_TEST(FileUtil::getAbsoluteExePath() == fs::current_path() / "cosmLibUnitTest.ut");
    BOOST_TEST(FileUtil::getArch() == arch);
    BOOST_TEST(FileUtil::getArchName() == arch_name);
    BOOST_TEST(FileUtil::getArchPath() == expected_arch_path);
    BOOST_TEST(FileUtil::getTargetName() == target_name);
    BOOST_TEST(FileUtil::getBuildNumber() == build_number);
    BOOST_TEST(FileUtil::getTargetPath() == expected_target_path);    
	FileUtil::setSessionName("");
    BOOST_TEST(FileUtil::getSessionName() == "");    
	FileUtil::setSessionName("test_session_id"); // Some unique name, used when applicable.
    BOOST_TEST(FileUtil::getSessionName() == "test_session_id");    
	FileUtil::setSessionId(0); // Some unique id, used when applicable.
    BOOST_TEST(FileUtil::getSessionId() == 0);    
	FileUtil::setSessionId(1234); // Some unique id, used when applicable.
    BOOST_TEST(FileUtil::getSessionId() == 1234);    
    BOOST_TEST(FileUtil::getVersionString() == target_name + "@" + build_number);    
    BOOST_TEST(FileUtil::getWorkingPath() == expected_working_path);    
    BOOST_TEST(FileUtil::getUnitTestPath() == expected_unit_test_path);    

    string releaseName, buildNumber;
    BOOST_TEST(FileUtil::parsePath("/opt/ltx/releases/U1909/updates/1234", releaseName, buildNumber) == true);
    BOOST_TEST(releaseName == "U1909");
    BOOST_TEST(buildNumber == "1234");
    BOOST_TEST(FileUtil::parsePath("/opt/ltx/releases/U1909/updates/1234/extra/stuff", releaseName, buildNumber) == true);
    BOOST_TEST(releaseName == "U1909");
    BOOST_TEST(buildNumber == "1234");
    BOOST_TEST(FileUtil::parsePath("/opt/ltx/releases/U1909/no/build/number", releaseName, buildNumber) == true);
    BOOST_TEST(releaseName == "U1909");
    BOOST_TEST(buildNumber == "");
    BOOST_TEST(FileUtil::parsePath("/not/a/legal/path", releaseName, buildNumber) == false);
    BOOST_TEST(releaseName == "");
    BOOST_TEST(buildNumber == "");


    BOOST_TEST(FileUtil::getReleaseTargetBase("some_release") == fs::path("/opt/ltx/releases") / "some_release");
    BOOST_TEST(FileUtil::getReleaseDefaultBuildNumber(releaseName) == buildNumber);
    BOOST_TEST(FileUtil::getReleaseDefaultBuildNumber("some_release") == "");
    BOOST_TEST(FileUtil::getReleaseTargetPath("some_release", "1234") == fs::path("/opt/ltx/releases") / "some_release" / "updates" / "1234");
    BOOST_TEST(FileUtil::getReleaseTargetPath(target_name, "") == fs::path("/opt/ltx/releases") / target_name / "updates" / build_number);
    BOOST_TEST(FileUtil::getReleaseTargetPath("some_release", "") == fs::path("/opt/ltx/releases") / "some_release");
    BOOST_TEST(FileUtil::getReleaseArchPath("some_release", "1234") == fs::path("/opt/ltx/releases") / "some_release" / "updates" / "1234" / arch_name); // e.g. /opt/ltx/releases/U1909/updates/buildNumber
    BOOST_TEST(FileUtil::getReleaseArchPath("some_release", "") == fs::path("/opt/ltx/releases") / "some_release" / arch_name); // e.g. /opt/ltx/releases/U1909/updates/buildNumber
    BOOST_TEST(FileUtil::getReleaseWorkingPath("some_release") == fs::path("/opt/ltx/releases") / "some_release" / "working" / arch_name); // e.g. /opt/ltx/releases/U1909/updates/buildNumber
    BOOST_TEST(FileUtil::getReleaseUnitTestPath("some_release", "1234") == fs::path("/opt/ltx/releases") / "some_release" / "updates" / "1234" / "sqa_tests" / arch_name); // e.g. /opt/ltx/releases/U1909/updates/buildNumber

    BOOST_TEST(FileUtil::getLatestArchPath() == expected_arch_path);
    
    vector<pair<string,string>> test_ld_library_paths = { 
        {"/opt/ltx/releases/development/working/" + arch_name + "/customer/lib/DNT/DNT:/opt/ltx/releases/development/working/" + arch_name + "/customer/lib/DNT:/opt/ltx/releases/development/working/" + arch_name + "/customer/lib:/opt/ltx/releases/development/" + arch_name + "/lib:/opt/ltx/releases/development/" + arch_name + "/lib/sim:/usr/openwin/lib",
         "/opt/ltx/releases/some_release/updates/1234/" + arch_name + "/customer/lib/DNT/DNT:/opt/ltx/releases/some_release/updates/1234/" + arch_name + "/customer/lib/DNT:/opt/ltx/releases/some_release/updates/1234/" + arch_name + "/customer/lib:/opt/ltx/releases/some_release/updates/1234/" + arch_name + "/lib:/opt/ltx/releases/some_release/updates/1234/" + arch_name + "/lib/sim:/usr/openwin/lib"}, 
    // target U1909
        {"/opt/ltx/releases/U1909/updates/185200/" + arch_name + "/lib/DNT/DNT:/opt/ltx/releases/U1909/updates/185200/" + arch_name + "/lib/DNT:/opt/ltx/releases/U1909/updates/185200/" + arch_name + "/lib:/opt/ltx/releases/U1909/" + arch_name + "/lib:/opt/ltx/releases/U1909/" + arch_name + "/lib/sim:/usr/openwin/lib",
         "/opt/ltx/releases/some_release/updates/1234/" + arch_name + "/lib/DNT/DNT:/opt/ltx/releases/some_release/updates/1234/" + arch_name + "/lib/DNT:/opt/ltx/releases/some_release/updates/1234/" + arch_name + "/lib:/opt/ltx/releases/some_release/updates/1234/" + arch_name + "/lib:/opt/ltx/releases/some_release/updates/1234/" + arch_name + "/lib/sim:/usr/openwin/lib"},
    // from optool xterm
        {"/opt/ltx/releases/U1909/updates/185200/" + arch_name + "/lib64:/opt/ltx/releases/U1909/updates/185200/" + arch_name + "/lib/DNT/DNT:/opt/ltx/releases/U1909/updates/185200/" + arch_name + "/lib/DNT:/opt/ltx/releases/U1909/updates/185200/" + arch_name + "/lib:/opt/ltx/releases/U1909/updates/185200/" + arch_name + "/lib:/opt/ltx/releases/U1909/updates/185200/" + arch_name + "/lib/sim:/usr/openwin/lib",
        "/opt/ltx/releases/some_release/updates/1234/" + arch_name + "/lib64:/opt/ltx/releases/some_release/updates/1234/" + arch_name + "/lib/DNT/DNT:/opt/ltx/releases/some_release/updates/1234/" + arch_name + "/lib/DNT:/opt/ltx/releases/some_release/updates/1234/" + arch_name + "/lib:/opt/ltx/releases/some_release/updates/1234/" + arch_name + "/lib:/opt/ltx/releases/some_release/updates/1234/" + arch_name + "/lib/sim:/usr/openwin/lib"},
    // leading colon
        {":/opt/ltx/releases/U4.4.5/" + arch_name + "/lib64:/tmp/libdir:/opt/ltx/releases/U4.4.5/" + arch_name + "/lib64/bin",
        "/opt/ltx/releases/some_release/updates/1234/" + arch_name + "/lib64:/tmp/libdir:/opt/ltx/releases/some_release/updates/1234/" + arch_name + "/lib64/bin"},
    // trailing colon and /opt/ltx/ltx_os
        {"/opt/ltx/ltx_os/lib64:/tmp/libdir:/opt/ltx/ltx_os/lib64/bin:",
        "/opt/ltx/releases/some_release/updates/1234/" + arch_name + "/lib64:/tmp/libdir:/opt/ltx/releases/some_release/updates/1234/" + arch_name + "/lib64/bin:"}
    };
    string newReleaseArchPath = FileUtil::getReleaseArchPath("some_release", "1234");
    for (auto ld_library_path : test_ld_library_paths)
    {
        std::string path = FileUtil::updatePathForRelease(ld_library_path.first, newReleaseArchPath);
        BOOST_TEST(FileUtil::updatePathForRelease(ld_library_path.first, newReleaseArchPath) == ld_library_path.second);
    }
}

BOOST_AUTO_TEST_SUITE_END()
