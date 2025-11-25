//******************************************************************************
//
//  Module : dvm_registry.cxx
//  Purpose: Set up the diag registry pointer (aka Dlog pointer) for FX1
//  DVM check and cal.
//
//  Created:  2008-06-02   P. Kasiecki
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

/*
#include <tm_globals.hxx>
#include <TMMid.hxx>
#include <IDrivers/LTXdiags.hxx>
*/

//#include "EV_String.hxx"
#include "IDrivers.h"                 // Needed by InitTester.h
//#include "InitTester.h"               // For GetIDriverPointer()
//#include "breakOnFail.hxx"


#include "diagCriteria.hxx"               // useRegistry 
// #include <IDrivers.h>

DiagRegistry localRegistry[]
= {
//////////////////////////////////////////////////////////////////////////
// Title                                                          First     Last+1
// ------------------------------------------                    --------  --------
{ "DVM 3458A Chk",                                                  0,  1000000 },
{ "DVM 3458A Cal",                                            1000000,  2000000 },
{ "DVM 3458A Cleanup",                                        4000000,  5000000 },
//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};

void setDcvDlogPntrs(DiagRegistry *testID_Registry)
{
   DCV::DiagCriteria::useRegistry(testID_Registry);
}

// unsetDcvDlogPntrs() is now handled by DiagController case "EndFlow".
// extern void unsetDcvDlogPntrs ();


//------------------------------------------------------------------------------
CCV_STATE DvmRegistry()
{
	CCV_STATE result = CCV_PASSED;

	setDcvDlogPntrs(localRegistry);

	return result;
} // DvmRegistry */
