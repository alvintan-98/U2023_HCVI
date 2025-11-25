


////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jennifer Luo
// Module:      GXScanPatternLoaderEUT.cpp
//
// Description:
//	Hardware unit test for testing GX scan pattern and burst loader operation.
//
////////////////////////////////////////////////////////////////////////////////

#include "unit_test/LtxEutMacros.h"



#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>

#endif

//#include <UTL_ModelInterface.h>
#include <dev/UTLDigitalSupport.h>
#include <UnisonDriver.h>



const char *SetupNames[] = {
	"ScanVLSISetup",
};


//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup(void)
{

	CompilePatterns("GXScanPatternLoaderEUT.una", "GX");

	EVM_PinModes::InitializeEnum();

	return true;
}

bool PostSetup(void)
{
	UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();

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

	return true;

}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("GXScanPatternLoaderEUTLIB.utso", "GXScanPatternLoaderEUT.una", PreSetup, PostSetup);
