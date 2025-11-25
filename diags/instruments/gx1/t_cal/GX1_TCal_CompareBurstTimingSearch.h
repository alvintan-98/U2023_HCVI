#pragma once
/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: GX1_TCal_CompareBurstTimingSearch.h
//
// Purpose: Search function for use by GX1 Timing Calibration
//
// History:
//	20131112 Sam Kirk   Created
//	Based on:
//   	/vobs/diags/instruments/mpt/MPT_ComparatorSearch.h
//   as the timing search equivalent of that levels search
//
//////////////////////////////////////////////////////////////////////////


#include "utl_PinML.h"                            // for utl_IPinML
#include "core/testerbus/hwaccess/HWContext.h"	  // for HWContext and Register

//*************************************************************************
// GX1_TCal_CompareSearch()
//   - Finds the hotzone of one given FB slice using binary search;
//     then gets the per-pin values using linear search.
//   - Replaces the prototype, HybridSearch(), in previous GX1 timing cal code.
//
// Parameters
//   - iPins        : pins to be searched
//   - HWC          : the hardware context whose content refers to ONLY those pins over which the pattern is to be burst
//   			  	  I.e., iPins is a subset (in fact, a slice) of HWC
//   - thePattern   : which pattern is to be burst 
//   - sliceIndex   : which FB slice of that pattern is burst
//   - edgePolarity : true  == rising edge (EH, EH2)
//                    false == falling edge (EL, EL2)
//   - calOrVfy     : true  == use search window for Calibration
//                    false == use search window for Verify
//   - result       : per-pin values
// All const parameters plus HWC are inputs.
// result is the output.

bool GX1_TCal_CompareSearch(
		const utl_IPinML            &iPins, 
		      LTXC::Core::HWContext &HWC,
		const std::string            thePattern, 
		const int                    sliceIndex, 
		const bool                   edgePolarity,
		const bool                   calOrVfy,
		      UTL::FloatS1D         &result
		);
// NOTE_LEW - sliceIndex and edgePolarity can be switched here, disagreeing with the .cpp file
// and you won't see the error until load time!

//*************************************************************************/
// GX1_TCal_GetEarliestAndLatestData()
//   - Return the earliest and the latest transition per pin and slot (in a map);
//   - used in Vref mode only
//
typedef std::map<int, double>  transitionData;

void GX1_TCal_GetEarliestAndLatestData(const utl_IPinML            &iPins,  transitionData &driveEarliest, transitionData &driveLatest);
