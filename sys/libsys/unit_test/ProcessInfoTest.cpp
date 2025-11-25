#include "unit_test_plus_plus/UnitTest++.h"
#include "unit_test/UTL_UnitTestSutMacros.h"
#include "cosmlib/file/FileUtil.h"
#include <vector>
#include <string>
#include "cosmlib/process/ProcessInfo.h"

using namespace std;
using namespace LTXC::Cosmos;


TEST(ProcessInfoTest)
{
	cout << "User name  = " << ProcessInfo::getUserName() << endl;
	cout << "Host name  = " << ProcessInfo::getHostName() << endl;
	cout << "Process Id = " << ProcessInfo::getProcessId() << endl;
	cout << "Parent Id  = " << ProcessInfo::getParentId() << endl;
	cout << "User Id    = " << ProcessInfo::getUserId() << endl;

	string archName = FileUtil::getArchName();
	CHECK((archName == "x86_64_linux_4.18.0") ||
              (archName == "x86_64_linux_5.14.0"));

	string exePath = "/vobs/sys/libsys/unit_test/";
	exePath += archName;
#ifdef __x86_64__
        exePath += "_64";
#endif
	exePath += "/ProcessInfoTest.ut";

	CHECK(FileUtil::getAbsoluteExePath() == exePath);

	CHECK(ProcessInfo::getProcessName() == "ProcessInfoTest.ut");

	string archPath = FileUtil::getTargetPath() + "/" + archName;
	CHECK(FileUtil::getArchPath() == archPath);

	string customerDir = getenv("CUSTOMER_DIR");
	CHECK(customerDir.find(FileUtil::getTargetName()) != string::npos);
}

SIMPLE_RUN_ALL();

