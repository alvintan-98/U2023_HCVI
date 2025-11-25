#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MODULE TpraTest
#include <boost/test/unit_test.hpp>
#include <boost/filesystem.hpp>
#include <fstream>
#include "TpraDetails.h"
#include "tpra.h"

namespace fs = boost::filesystem;

const std::string localConfigFile = "local_options.cfg";
const std::string archName = getenv("ARCH_NAME");
const std::string target = getenv("TARGET_NAME")?:"";

void createLocalConfigFile(bool value)
{
    std::ofstream lCfg;
    lCfg.open(localConfigFile.c_str());
    lCfg << "[user_controls]\n";
    lCfg << "force_tpra_to_defined_arch = " << (value?"true":"false") << "\n";
    lCfg.close();
}

void MakeTpraFile(std::string name, bool buildNumber, bool withUna)
{
    if(fs::exists(name+".tpra"))
         fs::remove(name+".tpra");
    std::ofstream file;
    file.open(name+".tpra");
    file << "<ReleaseAssociation>\n";
    file << "  <QualifiedRelease>\n";
    file << "      <Version>"+target+"</Version>\n";
    if (buildNumber)
    {
        file << "      <BuildNumber>123456</BuildNumber>\n";
    }
    file << "  </QualifiedRelease>\n";
    file << "</ReleaseAssociation>\n";
    file.close();
    if (!withUna && fs::exists(name+".una"))
        fs::remove(name+".una");
    else if (withUna && !fs::exists(name+".una"))
    {
        file.open(name+".una");
        file << " ";
        file.close();
    }
}

BOOST_AUTO_TEST_CASE(ReadXML)
{

  std::string expectedRelease("U1.2.3");
  UTL::TPRA::TpraDetails tpraInfo("./TpraTest.tpra");
  BOOST_TEST(expectedRelease == tpraInfo.GetVersion());

  // this should replace the file extension with tpra and still work
  tpraInfo = UTL::TPRA::TpraDetails("./TpraTest.una");
  BOOST_TEST(expectedRelease == tpraInfo.GetVersion());

  // this should not work because it has a bad extension
  tpraInfo = UTL::TPRA::TpraDetails("./TpraTest.bad");
  BOOST_TEST(!tpraInfo.Valid());

  tpraInfo = UTL::TPRA::TpraDetails("./TpraTest.tpra");
  BOOST_TEST(4 == tpraInfo.GetAddons().size());


  std::string expectedAddonInfo = "/opt/something/NIGHTHAWK/U1.2.3/Rev1";
  BOOST_TEST(expectedAddonInfo == tpraInfo.GetAddons()[0].path);

  expectedAddonInfo = "/opt/something/BirdName/U1.2.3/Rev2";
  BOOST_TEST(expectedAddonInfo == tpraInfo.GetAddons()[1].path);


  // set the name of the test program because that is what it uses to determine what
  // the tpra name is -- note that this una file does not exist but that is ok
  // because it doesn't check that
  tpraInfo = UTL::TPRA::TpraDetails("TpraTest.una"); 
  BOOST_TEST(4 == tpraInfo.GetAddons().size());
}

BOOST_AUTO_TEST_CASE(GetCalRevisionPaths)
{
  // old path
  UTL::TPRA::TpraDetails tpraInfo("./TpraTest.tpra");
  std::vector<std::string> paths = tpraInfo.GetCalRevisionPaths();

  std::string diag =  std::string("/") + UTL::TPRA::GetArchName()  + "/diagnostics";
  BOOST_TEST(tpraInfo.GetAddons().size() + 1  == paths.size());
  auto addonInfo = tpraInfo.GetAddons();
  for (unsigned i = 0; i+1 < paths.size(); ++i)
      BOOST_TEST(addonInfo[i].path + diag  == paths[i]);
  BOOST_TEST(std::string("/opt/ltx/releases/U1.2.3") + diag == paths[4]);

  // U1709 path
  paths =UTL::TPRA::TpraDetails("TpraTest2.tpra").GetCalRevisionPaths();
  BOOST_TEST(paths.size() == 2);
  BOOST_TEST(paths[0] == "/opt/something/plugins/diagnostics/tasks/awghb/1.0.0");
  BOOST_TEST(paths[1] == "/opt/something/plugins/diagnostics/tasks/gx1/1.0.0");

  // old release return CUSTOMER_DIR/diagnostics
  /*std::vector<std::string> relpaths = UTL::TPRA::GetCalRevisionPaths("U4.3.2");
  std::string path = std::string("/opt/ltx/releases/U4.3.2/")
                     + UTL::TPRA::GetArchName() + "/diagnostics";
  BOOST_TEST(relpaths.size() == 1);
  BOOST_TEST(relpaths[0] == path);
  */
}

BOOST_AUTO_TEST_CASE(Validate)
{
  std::vector<std::string> errorMsgs = UTL::TPRA::TpraDetails("./TpraTest.tpra").GetErrors();
  BOOST_TEST(errorMsgs.size() == 5);
  BOOST_TEST(errorMsgs[0] == "Tpra file contains an Addon entry without the Rev field, Name, Rev and Path are all required.");
  BOOST_TEST(errorMsgs[1] == "Tpra file Addon entry contains path /opt/something/NIGHTHAWK/U1.2.3/Rev1 and this path does not exist.");
  BOOST_TEST(errorMsgs[2] == "Tpra file Addon entry contains path /opt/something/BirdName/U1.2.3/Rev2 and this path does not exist.");
  BOOST_TEST(errorMsgs[3] == "Tpra file Addon entry contains path /opt/something/NIGHTHAWK2/U1.2.3/Rev1 and this path does not exist.");
  BOOST_TEST(errorMsgs[4] == "Tpra file Addon entry contains path /opt/something/BirdName2/U1.2.3/Rev2 and this path does not exist.");

  UTL::TPRA::TpraDetails tpraInfo = UTL::TPRA::TpraDetails("DoesntExist.tpra");
  BOOST_TEST(!tpraInfo.Valid());
  BOOST_TEST(tpraInfo.GetErrors().size() == 0);

  tpraInfo = UTL::TPRA::TpraDetails("DoesntExist.una");
  BOOST_TEST(!tpraInfo.Valid());
  BOOST_TEST(tpraInfo.GetErrors().size() == 0);


  tpraInfo = UTL::TPRA::TpraDetails("BadFileName.foo");
  BOOST_TEST(!tpraInfo.Valid());
  BOOST_TEST(tpraInfo.GetErrors().size() == 1);
}

BOOST_AUTO_TEST_CASE(DisabledSubstituteArchTest)
{
    setenv("LTXC_TPRA_UNIT_TEST", "1", 1);
    createLocalConfigFile(true);
    UTL::TPRA::TpraDetails tpraInfo = UTL::TPRA::TpraDetails("TpraTest.3.4.tpra"); 

    BOOST_TEST("U1729" == tpraInfo.GetVersion());
    BOOST_TEST(5       == tpraInfo.GetAddons().size());

    BOOST_TEST(tpraInfo.GetAddons()[0].path == "/opt/something/plugins/config/x86_64_linux_6.6.10/required/DMD/1.0.0");
    BOOST_TEST(tpraInfo.GetAddons()[1].path == "/opt/something/plugins/config/x86_64_linux_6.6.10/optional/PHX/awghr/1.0.0");
    BOOST_TEST(tpraInfo.GetAddons()[2].path == "/opt/something/plugins/config/x86_64_linux_6.6.10/optional/Xseries/awghr/1.0.0");
    BOOST_TEST(tpraInfo.GetAddons()[3].path == "/opt/something/plugins/diagnostics/x86_64_linux_6.6.10/tasks/awghb/1.0.0");
    BOOST_TEST(tpraInfo.GetAddons()[4].path == "/opt/something/plugins/diagnostics/tasks/gx1/1.0.0");
    remove(localConfigFile.c_str());
    unsetenv("LTXC_TPRA_UNIT_TEST");
}

/* Stoppped SubstituteArch as this  would cause issues with U1709 addons and finding the Cal Revision files
BOOST_AUTO_TEST_CASE(SubstituteArchTest)
{
    setenv("LTXC_TPRA_UNIT_TEST", "1", 1);
    createLocalConfigFile(false);
    UTL::TPRA::TpraDetails tpraInfo = UTL::TPRA::TpraDetails("TpraTest.3.4.tpra"); 

    BOOST_TEST("U1729" == tpraInfo.GetVersion());
    BOOST_TEST(5       == tpraInfo.GetAddons().size());

    BOOST_TEST(tpraInfo.GetAddons()[0].path == "/opt/something/plugins/config/" + archName + "/required/DMD/1.0.0");
    BOOST_TEST(tpraInfo.GetAddons()[1].path == "/opt/something/plugins/config/" + archName + "/optional/PHX/awghr/1.0.0");
    BOOST_TEST(tpraInfo.GetAddons()[2].path == "/opt/something/plugins/config/" + archName + "/optional/Xseries/awghr/1.0.0");
    BOOST_TEST(tpraInfo.GetAddons()[3].path == "/opt/something/plugins/diagnostics/" + archName + "/tasks/awghb/1.0.0");
    BOOST_TEST(tpraInfo.GetAddons()[4].path == "/opt/something/plugins/diagnostics/tasks/gx1/1.0.0");
    remove(localConfigFile.c_str());
    unsetenv("LTXC_TPRA_UNIT_TEST");
}
*/

BOOST_AUTO_TEST_CASE(GetTPRAFileList)
{
    auto files = UTL::TPRA::GetTPRAFileList(target);
    BOOST_TEST(files.size() == 2);
}

BOOST_AUTO_TEST_CASE(GetDefaultTPRAFile)
{
    auto file = UTL::TPRA::GetDefaultTPRAFile(target);
    BOOST_TEST(file == "/opt/ltx/releases/" + target + "/tpra_files/LatestBuild.tpra");
}

BOOST_AUTO_TEST_CASE(ReadBuildNumber)
{
    UTL::TPRA::TpraDetails info = UTL::TPRA::TpraDetails("./LatestBuild.tpra");
    BOOST_TEST(info.GetVersion() == "U1909");
    BOOST_TEST(info.GetBuildNumber() == "123456");
    BOOST_TEST(!info.Valid());
}

BOOST_AUTO_TEST_CASE(OnlyVersion)
{
    MakeTpraFile("temp", false, false);
    UTL::TPRA::TpraDetails info = UTL::TPRA::TpraDetails("./temp.tpra");
    BOOST_TEST(info.GetVersion() == target);
    BOOST_TEST(!info.GetBuildNumber().empty());
    BOOST_TEST(info.Valid());
    MakeTpraFile("temp", false, true);
    info = UTL::TPRA::TpraDetails("./temp.tpra");
    BOOST_TEST(info.GetVersion() == target);
    BOOST_TEST(!info.GetBuildNumber().empty());
    BOOST_TEST(info.Valid());
}BOOST_AUTO_TEST_CASE(ReadXmlEncrypted)
{
  UTL::TPRA::TpraDetails tpraInfo = UTL::TPRA::TpraDetails("TpraTestEnc.tpra");
  
  BOOST_TEST("U1910" == tpraInfo.GetVersion());
  BOOST_TEST(1       == tpraInfo.GetAddons().size());
}

