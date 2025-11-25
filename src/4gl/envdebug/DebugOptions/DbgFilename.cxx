////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      DbgFilename.cxx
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

#include "DbgFilename.hxx"

// CONSTANT DECLARATION ********************************************************

const char*  DbgFilename::my_command  = "filename";
DbgFilename* DbgFilename::my_instance = NULL;


// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************

ENVDebugOptionCallback DbgFilenameCallback( DbgFilename::CommandName(),
                                            DbgFilename::EnableFeature,
                                            DbgFilename::Parse,
                                            DbgFilename::EnableFeature,
                                            DbgFilename::HelpOptions,
                                            DbgFilename::HelpDescription,
                                            DbgFilename::HelpDetails,
                                            DbgFilename::Status,
                                            NULL,
                                            DbgFilename::Reset );


//==============================================================================
EV_RefString DbgFilename::HelpOptions( void )
{
   return "<off | name>";
} // DbgFilename::HelpOptions */

//------------------------------------------------------------------------------
EV_RefString DbgFilename::HelpDescription( void )
{
   return "save the report output to a filename";
} // DbgFilename::Help */

//------------------------------------------------------------------------------
EV_RefString DbgFilename::HelpDetails( void )
{
   EV_RefString str( "The filename feature enables the user to save the "
                     "report into a filename given.\n" +
                     ENVDebugOptionCallback::TabChar +
                     ENVDebugOptionCallback::OptLine +
                     "off  to turn off the feature" +
                     ENVDebugOptionCallback::TabChar +
                     ENVDebugOptionCallback::OptLine +
                     "name name of the file where the report is to be stored" );
   return str;
} // DbgFilename::Help */

//------------------------------------------------------------------------------
bool DbgFilename::EnableFeature( ENVDebugOptionData& the_option )
{
   DbgFilenameCallback.SetEnabled();
   DbgFilename::instance();
   return ( my_instance ? Parse( the_option, OptionStartup ) : false );
} // DbgFilename::EnableFeature */

//------------------------------------------------------------------------------
bool DbgFilename::Parse( ENVDebugOptionData&     the_option,
                         ENVDebugOptionParseMode the_mode )
{
   const char* argv = the_option.GetArg();
   if( argv == NULL ) // missing filename
   {
      the_option.AppendError( "Error -- missing filename" );
      return false;
   }

   the_option.IncArg();
   if( the_mode != OptionSyntaxCheck ) instance()->reset();
   if( strcmp( argv, "off" ))
      if( the_mode != OptionSyntaxCheck ) instance()->set( argv );
   return true;
}

//------------------------------------------------------------------------------
bool DbgFilename::Status( EV_RefString& the_status )
{
   // No feature enable, so it is empty
   if( !isEnabled() ) return false;
   the_status = instance()->my_filename;
   return( the_status.isEmpty() ? false : true );
} // DbgFilename::status */

//------------------------------------------------------------------------------
bool DbgFilename::isEnabled( void )
{
   return instance() && my_instance->enabled();
}

//------------------------------------------------------------------------------
DbgFilename* DbgFilename::instance( void )
{
   if( my_instance == NULL )
   {
      my_instance = ( DbgFilename* )EV_DebugShmemCore::FindSection( CommandName() );

      if( my_instance == NULL )
         my_instance = ( DbgFilename* )EV_DebugShmemCore::SetSection( CommandName(),
                                                                      new DbgFilename() );
   }

   return my_instance;
}

//------------------------------------------------------------------------------
void DbgFilename::reset( void )
{
   memset( my_filename, 0, sizeof( my_filename ));
}

//------------------------------------------------------------------------------
void DbgFilename::set( const char* the_file )
{
   if( the_file )
   {
      strcpy( my_filename, the_file );
      if( strlen( the_file ) >=  PATH_MAX ) my_filename[PATH_MAX-1] = 0;
   }
}

//------------------------------------------------------------------------------
bool ENVDebugOption::displayResult( const EV_RefString& the_str, bool the_file )
{
   if( the_str.isEmpty() ) return true;

   bool written = false;
   if( DbgFilename::isEnabled() )
   {
      FILE* file = fopen( DbgFilename::instance()->filename(), "ab+" );
      if( file )
      {
         written = true;
         fprintf( file, "%s\n", the_str.getSafeString() );
         fclose( file );
      }
   }

   // If not written and not going to a file
   if( !written && !the_file )
   {
      fprintf( stdout, "%s\n", the_str.getSafeString() );
      written = true;
   }

   return written;
}
