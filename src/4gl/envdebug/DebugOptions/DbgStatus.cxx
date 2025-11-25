////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      DbgStatus.cxx
// Created:     May 03, 2005
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              05/03/05  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <envdebug/ENVDebugOption.hxx>
#include "mtplib/evx_typedefs.hxx"

// CLASS DECLARATION ***********************************************************
class DbgStatus
{
   public:
      DbgStatus( void );
      ~DbgStatus( void );

      static const char* CommandName() { return my_command; }

      static bool ReportFeature( ENVDebugOptionData& the_data );
      static bool Parse( ENVDebugOptionData&, ENVDebugOptionParseMode )
         { return true; }

      static EV_RefString HelpOptions( void ) { return ""; }
      static EV_RefString HelpDescription( void );
      static EV_RefString HelpDetails( void );

      // This feature can never be on, only for displaying
      static bool Status( EV_RefString& ) { return false; }

   private:
      static const char* my_command;
};

// CONSTANT DECLARATION ********************************************************

const char* DbgStatus::my_command  = "status";
ENVDebugOptionCallback StatusCallback( DbgStatus::CommandName(),
                                       DbgStatus::ReportFeature,
                                       DbgStatus::Parse,
                                       DbgStatus::ReportFeature,
                                       DbgStatus::HelpOptions,
                                       DbgStatus::HelpDescription,
                                       DbgStatus::HelpDetails,
                                       DbgStatus::Status,
                                       NULL );

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************
bool DbgStatus::ReportFeature( ENVDebugOptionData& the_data )
{
   StatusCallback.ResetEnabled();  // status is never enabled, just for reporting only
   EV_RefString str = ENVDebugOptionCallback::AcquireStatus( the_data );
   if( !str.isEmpty() )
      the_data.AppendReport( "EnVision Debug Features:\n" + str );
   return ( !str.isEmpty() );
}

//------------------------------------------------------------------------------
EV_RefString DbgStatus::HelpDescription( void )
{
   return( "Display the list of debug features currently enabled and their settings" );
}

//------------------------------------------------------------------------------
EV_RefString DbgStatus::HelpDetails( void )
{
   return( "The status debug feature displays the list of features currently "
           "enabled in the system, along with their option setting" );
}

//==============================================================================
