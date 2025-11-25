////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX CORPORATION 2001
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jonathan H Jones (jhj)
// Module:      EVO_ETest_Stage3.cxx
// Created:     2 09, 2001
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              02/09/01       Initial implementation by jhj
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Test.hxx>
#include <RunTimeData.hxx>

#if PHASE_EXEC_LIB
#include <etic/EVe_Sites.hxx>
#endif

// CONSTANT DECLARATION ********************************************************

// MACRO DECLARATION ***********************************************************

// CLASS IMPLEMENTATION ********************************************************

#if PHASE_EXEC_LIB

void EVO_ETest::SetActiveSites (ev_SiteInfo& sites)
{
    set_active_sites (sites);
}

#endif
