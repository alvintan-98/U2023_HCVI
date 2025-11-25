////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      PCtrlSkeleton.cxx
// Created:     Jan 31, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              01/31/07  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Profiler/Region_Info.hxx>

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************
bool ProfilerControl::toPresentInWFCBinary( void ) { return false; }
bool ProfilerControl::updatePathnameNwfName( void ) { return true; }

//------------------------------------------------------------------------------
void ProfilerControl::updateShmemSegment( void ) {}
void ProfilerControl::doneWprofiler( const std::pair<int, EV_RefString> & the_data, EVX_PROFILER_MODE, bool, double ) {}
void ProfilerControl::cleanupProfiler( void ) {}

//------------------------------------------------------------------------------
RT_List* ProfilerControl::RTList( void )
{
   if( my_info[0] == NULL )
      my_info.insert_pointer_address( 0, new PCtrlHelper( 0 ), true );
   return my_info[0]->my_list;
}

//------------------------------------------------------------------------------
unsigned int ProfilerControl::updateInstanceNumber( void )
{
   static unsigned int instance = 0;
   instance++;
   return instance;
}

//------------------------------------------------------------------------------
std::pair<int, EV_RefString> ProfilerControl::doingStartup( const char the_filename[],
                                            EVX_PROFILER_MODE )
{
   return std::make_pair(-1, the_filename);
}

//------------------------------------------------------------------------------
void ProfilerControl::getRegionInfo( ProfilerControl& the_profiler )
{
   updateProfilerPresent( the_profiler, "tpa" );
}

//------------------------------------------------------------------------------
void ProfilerControl::profilerPresent( ProfilerControl& the_profiler )
{
   if( whereToProfile( TPA_TINDEX )) updateProfilerPresent( RTList(), NULL );
   getRegionInfo( the_profiler );
}

//==============================================================================
bool ProfilerPresent::showWFCBinary( const EV_RefString&, bool ) const
{
   return false;
}

//==============================================================================
