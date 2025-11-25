////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      DbgHelp.cxx
// Created:     May 17, 2005
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              05/17/05  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <envdebug/ENVDebugOption.hxx>
#include "mtplib/evx_typedefs.hxx"

// CLASS DECLARATION ***********************************************************
class DbgHelp
{
   public:
      DbgHelp( void ) {}
      ~DbgHelp( void ) {}

      static const EV_RefString& CommandName( void ) { return ENVDebugOptionCallback::HelpStr; }
      static bool Parse( ENVDebugOptionData&, ENVDebugOptionParseMode )
         { return true; }

      static EV_RefString HelpOptions( void );
      static EV_RefString HelpDescription( void );
      static EV_RefString HelpDetails( void );

      static bool Status( EV_RefString& ) { return false; }
};

// CONSTANT DECLARATION ********************************************************

// This HelpStr needs to be in here for the HelpCallback to be able to use it
const EV_RefString ENVDebugOptionCallback::HelpStr( "help" );
ENVDebugOptionCallback HelpCallback( ENVDebugOptionCallback::HelpStr,
                                     NULL,
                                     DbgHelp::Parse,
                                     NULL,
                                     DbgHelp::HelpOptions,
                                     DbgHelp::HelpDescription,
                                     DbgHelp::HelpDetails,
                                     DbgHelp::Status,
                                     NULL );

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************
EV_RefString DbgHelp::HelpOptions( void )
{
   return "provide a brief description of each command";
}

//------------------------------------------------------------------------------
EV_RefString DbgHelp::HelpDescription( void )
{
   return "provide a detailed description of each command";
}

//------------------------------------------------------------------------------
EV_RefString DbgHelp::HelpDetails( void )
{
   return "";
}

//==============================================================================
