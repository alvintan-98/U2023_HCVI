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
// Module: MPT_ComparatorSearch.h
//
// Purpose: Level Search function for use by MP1 diags.
//
// History:
//   20131022 LMullen   Created
//
//////////////////////////////////////////////////////////////////////////


#include "utl_PinML.h"                                          // For utl_IPinML

//*************************************************************************
// MPT_ComparatorSearch()
//   - Finds the hotzone using binary search,
//     then gets the per-pin values using linear search.
//   - Replaces RunCompSearch()
//
// Parameters
//   - iPins    : in  : pins to be searched
//   - startVal : in  : start voltage for searching
//   - stopVal  : in  : stop voltage for searching
//   - result   : out : per-pin values

bool MPT_ComparatorSearch(const utl_IPinML &iPins, double startVal, double stopVal, UTL::FloatS1D &srch_result);
