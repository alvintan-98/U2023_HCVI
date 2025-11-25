/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "JTagEepLoader.h" // Assure can compile standalone.

using namespace LTXC;
using Core::JTagEepLoader;

//---------------------------------------------------
JTagEepLoader::JTagEepLoader() : JTagLoader("")
{
}

JTagEepLoader::~JTagEepLoader()
{
}

//----------------------------------------------------
bool JTagEepLoader::loadFpga(Core::HWContext &cxt, Core::FpgaList &fpgaList, Core::FpgaList &withErrors)
{
	// FPGA loading triggered from basic JTagLoader with the loadAssist interface.
	//  JTagEepLoader maintained as separate object simply to assure a loader Type diff from the base class JTagLoader.
	return JTagLoader::loadFpga(cxt, fpgaList, withErrors);
}

//-----------------------------------------------------------------------------
