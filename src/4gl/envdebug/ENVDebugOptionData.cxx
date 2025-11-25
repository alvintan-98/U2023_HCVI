////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      ENVDebugOptionData.cxx
// Created:     Feb 12, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              02/12/07  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <envdebug/ENVDebugOptionData.hxx>
#include <StrForFormat.hxx>

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// these are the only functions from this class that would not inline
ENVDebugOptionData::ENVDebugOptionData()
   : args(NULL),
     numArgs(0),
     nextArg(-1)
{}

ENVDebugOptionData::ENVDebugOptionData(int argc, const char **argv)
   : args(argv), numArgs(argc), nextArg(0)
{}

void ENVDebugOptionData::Reset( void )
{
   args = NULL;
   numArgs = 0;
   nextArg = -1;
   errorMsg.destroy();
   report.destroy();
   my_unknownArgs.destroy();
   my_help.destroy();
}

void ENVDebugOptionData::AppendUnknownArgs( const char* the_args )
{
   if( !my_unknownArgs.isEmpty() ) my_unknownArgs += SPACE;
   my_unknownArgs += the_args;
} // ENVDebugOptionData::AppendUnknownArgs */

void ENVDebugOptionData::AppendUnknownArgs( const EV_RefString the_args )
{
   if( !my_unknownArgs.isEmpty() ) my_unknownArgs += SPACE;
   my_unknownArgs += the_args;
} // ENVDebugOptionData::AppendUnknownArgs */


void ENVDebugOptionData::AppendHelp( const EV_RefString the_help )
{
   my_help += the_help;
} // ENVDebugOptionData::AppendHelp */

//==============================================================================
