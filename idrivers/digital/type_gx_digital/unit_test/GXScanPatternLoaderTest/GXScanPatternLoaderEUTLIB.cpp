////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jennifer Luo
// Module:      GXScanPatternLoaderEUTLIB.cpp
//
// Description:
//  Hardware unit test for testing GX scan pattern anf burst loader operation.
//
////////////////////////////////////////////////////////////////////////////////

//#include <unit_test/LtxSutMacros.h>


#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>

#endif

//#include <dev/UTLDigitalSupport.h>

#include <unit_test/LtxUtso.h>

#include <UTLErrorHandlerSA.hxx>
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"
#include "GX_BurstLoader.h"

#include <fstream>		// std::ofstream

using namespace std;

const char *SetupNames[] = {
	"ScanVLSISetup",
};

// *****************************************************************************

static unsigned int hut_debug_code = 0;
// Set the environment variable HUT_DEBUG before executing the test. (e.g., $ setenv HUT_DEBUG 0x1; GXPatternLoaderTestLIB.ut)

// ---------------------------------------------------------------------------

static unsigned int htoi(const char* s)
{
	unsigned int code;
	std::istringstream(s) >> std::hex >> code;
	return (code);
}

// ---------------------------------------------------------------------------

// This should be the 1st TEST to ensure these variables gets set correctly
TEST (SetGlobalDebugEnvironment)
{
	const char *HUT_DEBUG_STRING = getenv("HUT_DEBUG");
	if (HUT_DEBUG_STRING != NULL) {
		hut_debug_code = htoi(HUT_DEBUG_STRING);
		std::cout << "HUT_DEBUG (input string) : " << HUT_DEBUG_STRING << " - hut_debug_code : " << hut_debug_code << " (0x" << std::hex << hut_debug_code << std::dec << ")" << std::endl;
	} // if (HUT_DEBUG_STRING != NULL)
} // TEST (SetGlobalDebugEnvironment)

bool IsBreakpointSet(const char* BPName, unsigned int hut_debug)
{
	bool brk = FALSE;
	if ((hut_debug_code & hut_debug) || (RunTime.BreakpointActive(BPName)))
		brk = TRUE;
	return (brk);
}

void Breakpoint(const char* BPName)
{
	if (RunTime.BreakpointActive(BPName)) {
		StringS UserStr = "At Breakpoint: ";
		UserStr += BPName;
		RunTime.Breakpoint(BPName, UserStr);
	}
}

void Breakpoint(const char* BPName, unsigned int hut_debug)
{
	if (hut_debug_code & hut_debug)
		EV_BreakPoint(BPName);
	else
		Breakpoint(BPName);
}

//----------------------------------------------------------------------------
bool IsDebug() {
	static bool debug = !!::getenv("DIGITAL_DEBUG");
	return debug;
}

//----------------------------------------------------------------------------
bool IsSim() {
    static bool isSim = LTXC::Core::TesterBusIf().isSimMode();
    return isSim;
}


TEST(GXScanPatternLoaderEUT)
{
	std::string testName("GXScanPatternLoaderEUT");
	std::string extFile("debug_dump");

	std::streambuf *psbuf, *backup;
	std::ofstream filestr;
	if ( IsSim() ) {
		// redirect std::cout
		std::string str = testName;
		str += ".";
		str += extFile;
		filestr.open (str.c_str());
		backup = std::cout.rdbuf();     // back up cout's streambuf
		psbuf = filestr.rdbuf();        // get file's streambuf
		std::cout.rdbuf(psbuf);         // assign streambuf to cout
		setenv("GX_PAT_LOAD_DEBUG", "1", true);
		setenv("GX_BURST_LOADER_DEBUG", "1", true);
	}

	std::cout << "Executing " << testName << " ......" << std::endl;

	bool onTester = evc_RunTime::ConnectedToTester();
	UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

	PinML pins("AllPins");
	DIGITAL.SetTimeout(2);

	// connect
	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

	int setupNum = 0;
	//string patSetupName(SetupNames[setupNum]);
	UTL::PatternSetup usetup(SetupNames[setupNum]);
	CHECK(usetup.Valid());
	EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setupNum]);

	int numPatterns = usetup.GetNumberOfPatterns();

	UnitTestSetupObjects setupObjects("ScanVLSISetup");
	CHECK(setupObjects.Valid());
	if (setupObjects.Valid()) 

	{

		unsigned int wfc_id = usetup.GetIdentifier();
		UTLWFCompilerSupport wfc1(wfc_id);
		CHECK(wfc1.Valid() && (patsetup != NULL));
		if (wfc1.Valid()) {
			GX::WFCompilerManager *WCM = GX::WFCompilerManager::instance();
			CHECK(WCM != NULL );
			if ( WCM != NULL ) {
				CHECK(WCM->ProcessEvent(wfc_id, UTL_WFC_RESOLVE_EVENT) == true);
				CHECK(WCM->ProcessEvent(wfc_id, UTL_WFC_COMPILE_EVENT) == true);
				CHECK(WCM->ProcessEvent(wfc_id, UTL_WFC_EXECUTE_EVENT) == true);
				CHECK(WCM->ProcessEvent(wfc_id, UTL_WFC_CARRY_EVENT) == true);

				GX_BurstLoader Ldr(0);
				Ldr.ExecuteEvent(UTL_BL_ALLOCATE);
				patsetup->LoadPatterns();
			}
		}
	}

	if ( IsSim() ) {
		std::cout.rdbuf(backup);        // restore cout's original streambuf
		filestr.close();

		char buff[512];
		sprintf(buff, "diff -q %s.%s.gold %s.%s", testName.c_str(), extFile.c_str(), testName.c_str(), extFile.c_str());
		CHECK(system(buff) == 0);
		//system("unsetenv GX_PAT_LOAD_DEBUG");
		unsetenv("GX_PAT_LOAD_DEBUG");
		unsetenv("GX_BURST_LOADER_DEBUG");
	}
}
