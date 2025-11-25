//-----------------------------------------------------------------------------
// MPMicroInstrTestLIB.cpp
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------

#include <RunTimeData.hxx>

// Unison includes

#define  UNIT_TEST 
#include <DMD_PatternLV.h>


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

bool IsEUT()
{
    static bool eut(UTL::SYS.GetProgramFileName().Length() == 0);
    return eut;
}

void Breakpoint (const char* BPName)
{
    if (RunTime.BreakpointActive(BPName)) 
    {
        StringS UserStr = "At Breakpoint: ";
        UserStr += BPName;
        RunTime.Breakpoint(BPName, UserStr);
    }
}

TEST(DPIN_GX_MP_LoopKapMatchNeg)
{

    BoolM flags;
    BoolM status = true;

    cout << "---------------------------------------------" << endl;
    cout << " Start of Micro Instruction  Negative Tests (VLD) - DPIN_GX_MP " << endl;
    cout << "---------------------------------------------" << endl;
	char buff[256];

	sprintf(buff, "diff -q LoopKapMatchCompileOutput.txt.gold LoopKapMatchCompileOutput.txt");
	if (system(buff) != 0 )
		status = false;
	cout << "--------------------------------------------" << endl;
	cout << "-----------End------------------------------" << endl;
	CHECK( status == true);
	if ( status == true ) {
		system( "rm -rf LoopKapMatchCompileOutput.txt");
	}
}

