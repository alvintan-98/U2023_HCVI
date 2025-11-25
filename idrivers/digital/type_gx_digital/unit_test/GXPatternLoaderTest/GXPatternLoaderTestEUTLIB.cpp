////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jennifer Luo
// Module:      GXPatternLoaderTestEUTLIB.cpp
//
// Description:
//  Hardware unit test for testing GX pattern loader operation.
//
////////////////////////////////////////////////////////////////////////////////

//#include <unit_test/LtxSutMacros.h>
#include <TIPattern.hxx>

#include <testerbus/manager/TesterBusIf.h>

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>

#endif

//#include <dev/UTLDigitalSupport.h>
#include <UnisonDriver.h>
#include "UTL_CosmosExceptions.h"

#include <unit_test/LtxUtso.h>


#include <fstream>		// std::ofstream

using namespace std;

const char *SetupNames[] = {
	"MSDSetup1",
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


TEST(GXPatternLoaderTestEUT)
{
    try {
        std::string testName("GXPatternLoaderTestEUT");
        std::string extFile("debug_dump");

        std::streambuf *psbuf, *backup;
        std::ofstream filestr;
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

        UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

	UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
	CHECK(setupObjects.Valid());

	std::cout.rdbuf(backup);        // restore cout's original streambuf
	filestr.close();
	
	char buff[512];
	sprintf(buff, "diff -q %s.%s.gold %s.%s", testName.c_str(), extFile.c_str(), testName.c_str(), extFile.c_str());
	CHECK(system(buff) == 0);
	//system("unsetenv GX_PAT_LOAD_DEBUG");
	unsetenv("GX_PAT_LOAD_DEBUG");
	unsetenv("GX_BURST_LOADER_DEBUG");
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
}

void printPathInfo(EVO_TIPattern *tipat){
    std::cout << "GetAioFileName: \""   << tipat->GetAioFileName()  << "\"" << std::endl;
    std::cout << "GetAioPathName: \""   << tipat->GetAioPathName()  << "\"" << std::endl;
    std::cout << "GetAioPathEvc: \""    << tipat->GetAioPathEvc()   << "\"" << std::endl;
    std::cout << "GetEvoPathName: \""   << tipat->GetEvoPathName()  << "\"" << std::endl;
    std::cout << "GetEpfPath: \""       << tipat->GetEpfPath()      << "\"" << std::endl << std::endl;
}

TEST(NoDefaultPath)
{
    try {
        std::string testName("NoDefaultPath");
        std::cout << "------------Test: " << testName << "------------" << std::endl;

        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "RefPatternSetup");
        CHECK(setupObjects.Valid());
        
        if(setupObjects.Valid()){
            TMResultM resultM;
            
            EVO_TIPattern *tipat = (EVO_TIPattern*) TR_FindSymbol ( "Pattern_0", EV_TI_PATTERN);
            CHECK(tipat != NULL);
            PatternLV* generic_patlv = tipat->GetGenericPatternLVI(0);
            CHECK(generic_patlv != NULL);
            
            printPathInfo(tipat);
            
            tipat->SetFileNames("Pattern_0", "", "", "NoDefault__pg");
            generic_patlv->SetMicroInst(3,"RPT 12");
            DIGITAL.TestPattern("Pattern_0", true, TM_PASS);

            printPathInfo(tipat);
            
            tipat->SetFileNames("Pattern_0", ".", ".", "NoDefault__pg");
            generic_patlv->SetMicroInst(3,"RPT 10");
            DIGITAL.TestPattern("Pattern_0", true, TM_PASS);

            printPathInfo(tipat);
            
            tipat->SetFileNames("Pattern_0", "", "", "NoDefault__pg");
            generic_patlv->SetMicroInst(3,"");
            DIGITAL.TestPattern("Pattern_0", true, TM_PASS);

            printPathInfo(tipat);

        }   
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
}


