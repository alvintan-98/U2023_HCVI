////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      ProfilerTimer.cxx
// Created:     Mar 03, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              03/03/07  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Profiler/ProfilerTimer.hxx>

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

bool ProfilerTimer::my_unique_enable_flag = false;

namespace LTXC
{
    __thread bool bProfilerTimerEnabled = false;
}

//------------------------------------------------------------------------------
void ProfilerTimer::add_an_event_to_list( bool the_entry, const char*, bool, int )
{
   if( my_comment && !the_entry )
   {
      free( my_comment );
      my_comment = NULL;
   }
}


//==============================================================================
