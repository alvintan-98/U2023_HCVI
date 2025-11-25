//-----------------------------------------------------------------------------
// TestHSIO.cpp
//-----------------------------------------------------------------------------
//#include "IDrivers.h"
//#include "InitTester.h"

#include "unit_test/LtxEutMacros.h"
#include "symtab.hxx"
#include "set"
#include "iosfwd"
#include "expr.hxx"
#include "stage_dependencies.h"
#include "dev/UTLDriverManager.h"

bool isEUT;

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup(void)
{
    return true;
}


bool PostSetup(void)
{
	isEUT = true;
	return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("TestHsioPpmuLIB.utso", "TestHsioPpmuEUT.uno", PreSetup, PostSetup);
