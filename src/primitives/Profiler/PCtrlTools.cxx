////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      PCtrl_PhsEV.cxx
// Created:     Feb 01, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              02/01/07  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Profiler/ProfilerControl.hxx>
#include <GhostExec.hxx>
#include <array_typedefs.hxx>
//#include <BaseSharedPrimitives.hxx>

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************

bool ProfilerControl::toEnable( void )
{
   EV_Command( EXEC_AUTOPROFILER,
               BaseSharedObjectPtr::SHMNULL(),
               true,
               0,
               0,
               0 );
   return true;
}

//------------------------------------------------------------------------------
bool ProfilerControl::toDisable( void )
{
   EV_Command( EXEC_AUTOPROFILER,
               BaseSharedObjectPtr::SHMNULL(),
               0,
               true,
               0,
               0 );
   return true;
}

//------------------------------------------------------------------------------
bool ProfilerControl::toReset( void )
{
   EV_Command( EXEC_AUTOPROFILER,
               BaseSharedObjectPtr::SHMNULL(),
               0,
               0,
               true,
               0 );
   return true;
}

//------------------------------------------------------------------------------
bool ProfilerControl::toPresent( void )
{
   EV_String name;
   name.sprintf( "%0.10f %0.10f", my_time_frame.get_start(), my_time_frame.get_stop() );
   if( my_ascending ) name += ReverseString;

   BaseSharedString* tmp = NULL;
   if( whereToProfile( 0 ) ) tmp = new( BASE_SHMINFO )BaseSharedString( name );

   EV_Command( EXEC_AUTOPROFILER,
               tmp,
               0,
               0,
               0,
               my_how );
   return true;
}

//==============================================================================
