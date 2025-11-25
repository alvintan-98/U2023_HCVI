


////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jennifer Luo
// Module:      GXPatternLoaderTestEUT.cpp
//
// Description:
//	Hardware unit test for testing GX pattern loader operation.
//
////////////////////////////////////////////////////////////////////////////////

#include "unit_test/LtxEutMacros.h"
#include "UTL_ModelInterface.h" // for UTL_ProcessEvent(UTL_PRE_LOAD_EVENT)

#include <TIPattern.hxx>

#include <Unison.h>
#include <testerbus/manager/TesterBusIf.h>

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>

#endif

//#include <UTL_ModelInterface.h>
#include <dev/UTLDigitalSupport.h>
#include <UnisonDriver.h>

#include <dev/UTLDriverManager.h>

#include "GX_PatternLV.h"

const char *SetupNames[] = {
	"MSDSetup1",
};


//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup(void)
{
/*    bool status = CompilePatterns("GXPatternLoaderTest.una");
    return status;
*/
	{

		CompilePatterns("GXPatternLoaderTestEUT.una", "GX", NULL);

		EVM_PinModes::InitializeEnum();
	}
	return true;
}

bool PostSetup(void)
{
/*    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT); // creates wfcompiler TranslationTables
    return true;*/


	UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
	{
		SharedMemory::lock shmLock;			// not referenced
		EV_CURTP->SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
		//UTL_GateModelDriverCalls(true);
		Loadboard* lb = (Loadboard *)TR_FindSymbol("Site3", EV_LOADBOARD);
		if ( lb != NULL )
			EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );

		EVO_PatSetup::CheckAndBindPatterns(TRUE);

		for (int ii = 0; ii < (sizeof(SetupNames) / sizeof(SetupNames[0])); ii++) {
			EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[ii], EV_PAT_SETUP);
			if (setup != NULL)
				setup -> ClearPatterns();		// causes PatternTranslate to happen
		}
		//gx_LoadTT();
	}
	return true;

}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("GXPatternLoaderTestEUTLIB.utso", "GXPatternLoaderTestEUT.una", PreSetup, PostSetup);
