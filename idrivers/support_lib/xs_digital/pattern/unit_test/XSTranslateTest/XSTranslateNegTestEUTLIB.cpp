//-----------------------------------------------------------------------------
// XSTranslateNegTestLIB.cpp
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------

#include <RunTimeData.hxx>

// Unison includes
#include <UnisonDriver.h>
#include <dev/UTLDigitalSupport.h>

#define  UNIT_TEST 
//#include <GX_Opcode.h>
//#include "GX_PatternLV.h"
//#include <MP_Opcode.h>
//#include "MP_PatternLV.h"
//#include <DMD_PatternLV.h>
//#include "CSCDPIN96PVB.h"

#include "XDB/Phoenix/derived/registers/PHX_MP1.h"

class MP_PatternLV;
class GX_PatternLV;
 using namespace std;

#include <unit_test/LtxUtso.h>

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // <add local helpers here>
}


TEST(XSPatternTranslationNegtiveTest)
{

    BoolM flags;
    BoolM status = true;

    cout << "---------------------------------------------" << endl;
    cout << " Start of XS Pattern Translation Negtive Test " << endl;
    cout << "---------------------------------------------" << endl;
	char buff[256];

	sprintf(buff, "diff -q XSTranslateNegTestCompileOutput.txt.gold XSTranslateNegTestCompileOutput.txt");
	if (system(buff) != 0 )
		status = false;
	cout << "--------------------------------------------" << endl;
	cout << "-----------End------------------------------" << endl;
	CHECK( status == true);
	if ( status == true ) {
		system( "rm -rf XSTranslateNegTestCompileOutput.txt");
	}
}

