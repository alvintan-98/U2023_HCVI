////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      thread_index.hxx
// Created:     Jan 31, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              01/31/07  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/primitives/thread_name.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(THREAD_INDEX_HXX)
#define THREAD_INDEX_HXX
#include <evxa/EVX_Types.hxx>

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

#define  MAX_BE_THREADS  16

// ThreadIndex indexes into thread_name and ThreadInfo arrays
enum ThreadIndex {
    // BETs use indexes 0 to MAX_BE_THREADS - 1
    TOP_TINDEX = MAX_BE_THREADS,
    MAIN_TINDEX,
    SIG_TINDEX,
    EXEC_TINDEX,
    PPU_TINDEX,
    WAIT_TM_SIMS_TINDEX,
    // Put new entries here
    NUM_TINDEXS  // Must be last and follow the largest thread index
};

// Number of background threads
extern int num_be_threads;
extern const char* UTLThreadNames[];  // name for each thread, is in thread_name.cxx
extern const char* CADThreadNames[];  // name for each thread, is in thread_name.cxx

// Returns an ASCII name for a thread (removes "evtc_")
inline const char* ThreadShortName(int tindex, EVX_SESSION_TYPE sessionType)
{
if (sessionType == EVX_UNISON_SESSION_TYPE)
    return (UTLThreadNames[tindex] + 6);  // + 6 removes "utlrt_"
if (sessionType == EVX_NO_SESSION_TYPE)
    return (CADThreadNames[tindex] + 5);  // + 6 removes "evtc_"
return "";
}

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // THREAD_INDEX_HXX
