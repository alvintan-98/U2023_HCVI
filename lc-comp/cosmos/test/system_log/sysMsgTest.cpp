#include "cosmlib/unit_test/UnitTest.h"
#include "cosmlib/system_message/SystemMessage.h"

#include <iomanip>
#include <iostream>

using namespace LTXC;

//----------------------------------------------------------------------------------
class SysMsgTest : public Cosmos::UnitTest
{
public:
	SysMsgTest(int argc, char *argv[]);
	~SysMsgTest() {}
	void Run();

private:
	SysMsgTest(const SysMsgTest&);
	SysMsgTest &operator=(const SysMsgTest&);

	bool processInput(int argc, char *argv[]);
	void printHelp();

	bool diffForce;
	bool skipTest;
};

//----------------------------------------------------------------------------------
SysMsgTest::SysMsgTest(int argc, char *argv[]):
	diffForce(false), skipTest(false)
{
	try {
		skipTest = processInput(argc, argv);
	}
	catch (char *str) {
		std::cout << "Err caught in processing Input args" << std::endl;
		std::cout << " " << str << std::endl;
		skipTest = 1;
	}
	if (skipTest)
		printHelp();
}

bool SysMsgTest::processInput(int argc, char *argv[])
{
	bool error = false;
	for (int i = 1; ((i < argc) && (!error)); i++) {
		char c, *cptr = argv[i];
		if ((c = *cptr++) != '-') return (1);

		std::string token;
		while (((c = *cptr++) != 0) && (c != '='))
			token += tolower(c);	// Force input tokens to lowercase.

		if      (token == "forcediff") diffForce = 1;
		else if (token == "pause") {
			std::cout << "Pausing, waiting for return::";
			std::string tmpIn;
			std::cin >> tmpIn;
			std::cout << std::endl;
		}
	}
	return (error);
}

//------------------------------------------------------------------------------------------------
void SysMsgTest::printHelp()
{
	std::cout << std::endl
			  << " SysMsgTest parameters: "                           << std::endl
			  << "  -forceDiff  :: Force output diff for comparison display." << std::endl
			  << "  -pause      :: Pause with CIN for attaching debugger." << std::endl
			  << std::endl;
}

//----------------------------------------------------------------------------------
void SysMsgTest::Run()
{
	if (skipTest) {
		UT_FAIL("Tests Skipped.");
		return;
	}
	
	Cosmos::SystemMessage::output(Cosmos::SystemMessage::SysLog_Information, "UnitTest:InfoMsg", "This is a test infoMsg");
	Cosmos::SystemMessage::output(Cosmos::SystemMessage::SysLog_Warning,     "UnitTest:WarnMsg", "This is a test warnMsg");
	Cosmos::SystemMessage::output(Cosmos::SystemMessage::SysLog_Error,       "UnitTest:ErrMsg",  "This is a test errMsg");

	std::stringstream sstr;
	sstr<< "This is a 5line multiline info output"<<std::endl
		<< " Multiline [1] output"<<std::endl
		<< " Multiline [2] output"<<std::endl
		<< " Multiline [3] output"<<std::endl
		<< " Multiline [4] output"<<std::endl
		<< " Multiline [5] output";
	Cosmos::SystemMessage::output(Cosmos::SystemMessage::SysLog_Information, "UnitTest:InfoMsg", sstr.str());

	UT_PASS("Logged System messages");
	if (diffForce) std::cout << std::endl
							 << "xxxx Forcing Diff for unitTesting compare dump. xxxx"<<std::endl;
}

//----------------------------------------------------------------------------------
int main(int argc, char *argv[])
{
	SysMsgTest test(argc, argv);
	test.DoRun();
}

