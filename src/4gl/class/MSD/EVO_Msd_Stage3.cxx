////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jim Panopulos (panop)
// Module:      EVO_Msd.cxx
// Created:     01 25, 2005
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              01/25/05       Initial implementation by panop
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <EVO_Msd.hxx>
#include <TestProg_TRIL.hxx>

#if defined (PHASE_EXEC_LIB)
#include <RunTimeData.hxx>



#endif  // defined PHASE_EXEC_LIB

//------------------------------------------------------------------------------

#if defined (PHASE_EXEC_LIB)

boolean EVO_MSD::
Execute__vtl ()
{
    return Execute ();
    
} // EVO_MSD:Execute__vtl */

//------------------------------------------------------------------------------

boolean EVO_MSD::
Execute ()
{
    return TRUE;

} // EVO_MSD::Execute */

#endif //defined PHASE_EXEC_LIB


//------------------------------------------------------------------------------

//------------------------------------------------------------------------------

void EVO_MSD::
ClearResourceUsage()
{
}

void EVO_MSD::
SwitchMsdShadow()
{
}

//------------------------------------------------------------------------------

void EVO_MSD::
ClearStoredStates()
{
}

//------------------------------------------------------------------------------

void EVO_MSD::
RestoreDigitalStates()
{
}

//------------------------------------------------------------------------------

void EVO_MSD::
SaveDigitalStates()
{
}


//------------------------------------------------------------------------------
boolean EVO_MSD::
SavingDigitalStatesDisabled()
{
  return 0;
}

//------------------------------------------------------------------------------

void EVO_MSD::
CreateLocalExprs ()
{
    // Add entry to MCL to abort the continous pattern execution
    // Alexei: removed to allow pattern to keep running between flow nodes using
    //         the same MSD object (SPR 107067)
    //MasterCellList.AddHwCell (NULL, NULL, (int) SWABORTPAT);
}

//------------------------------------------------------------------------------

void EVO_MSD::
SetupSegmentConfig ()
{
}

//------------------------------------------------------------------------------

boolean EVO_MSD::
SetDigitalContext__vtl ()
{
    return TRUE;
}

//------------------------------------------------------------------------------

//==============================================================================
