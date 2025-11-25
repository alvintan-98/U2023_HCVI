////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      DbgSummary.cxx
// Created:     May 05, 2005
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              05/05/05  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "DbgSummary.hxx"
#include <StrForFormat.hxx>

using namespace std;

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

const char*                   DbgSummary::my_command = "summary";
PointerKeeper<DbgSummaryData> DbgSummary::my_summary( PointerKeeper<DbgSummaryData>::NO_DELETE,
                                                      "DbgSummaryData" );

ReportStatus ReportStatus::StatusAllOn( ReportStatus::ALL_REPORT_STATUS );
ReportStatus ReportStatus::StatusAllOff;

ENVDebugOptionCallback DbgSummaryCallback( DbgSummary::CommandName(),
                                           DbgSummary::EnableFeature,
                                           DbgSummary::Parse,
                                           DbgSummary::EnableFeature,
                                           DbgSummary::HelpOptions,
                                           DbgSummary::HelpDescription,
                                           DbgSummary::HelpDetails,
                                           DbgSummary::Status,
                                           NULL,
                                           DbgSummary::Reset );

// EnVision Debug Summary Registration *****************************************
// Type of summary to be registered.  Because of shared memory segment is not
// yet present, so I cannot instantiate a global object of type DbgSummary.
// Please, insert alphabetical order
DbgSummaryData summaryData[] =
{
   DbgSummaryData( "display",
                   "display the performance summary at the time of request.",
                   true ),
   DbgSummaryData( "program",
                   "display the performance summary at the end of the program execution" ),
   DbgSummaryData( "test",
                   "display the performance summary at the end of the individual test execution" ),
   NULL
};

PointerKeeper<DbgSummary> summaryObj( "DbgSummary" );
static bool regSummary = false;

static bool registerDbgSummary( void )
{
   if( !regSummary )
   {
      int ii = 0;
      while( summaryData[ii].hasCommand() )
      {
         summaryObj.add_pointer_address( new DbgSummary( summaryData[ii] ));
         ii++;
      }
      regSummary = true;
   }
   return regSummary;
}

// CLASS IMPLEMENTATION ********************************************************
void ENVDebugOption::EOTestSummary( void )
{
   EV_RefString str = DbgSummary::runReport( "test" );
   displayResult( str );
}

//------------------------------------------------------------------------------
void ENVDebugOption::EOProgSummary( void )
{
   EV_RefString str = DbgSummary::runReport( "program" );
   displayResult( str );
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
DbgSummary::DbgSummary( const DbgSummaryData& the_data )
   : my_data( NULL )
{
   EV_String name( CommandName() );
   name += "_";
   name += the_data.command();

   DbgSummaryData* ptr
      = (DbgSummaryData*)EV_DebugShmemCore::FindSection( name.getSafeString() );

   if( !ptr )
      ptr = (DbgSummaryData*)EV_DebugShmemCore::SetSection( name.getSafeString(),
                                                            new DbgSummaryData( the_data ));

   // Lookup to see if there is already on in my_summary, since no duplication
   // is allowed
   my_summary.add_pointer_address( ptr );
   my_data = ptr;
}

//------------------------------------------------------------------------------
DbgSummary::~DbgSummary( void )
{
   if( my_data ) my_summary.remove_pointer_address( my_data );
   my_data = NULL;
}

//------------------------------------------------------------------------------
EV_RefString DbgSummary::HelpOptions( void )
{
   registerDbgSummary();

   bool option = false;
   EV_RefString help;
   if( my_summary.get_last() < 0 ) return help;

   help = "<";
   for( int ii = 0; ii <= my_summary.get_last(); ii++ )
   {
      const DbgSummaryData* ptr = my_summary[ii];
      if( ptr )
      {
         if( option ) help += " | ";
         help += ptr->command();
         option = true;
      }
   }
   help += "> " + ReportStatus::HelpOptions();
   return help;
}

//------------------------------------------------------------------------------
EV_RefString DbgSummary::HelpDescription( void )
{
   return( "Display performance summary." );
}

//------------------------------------------------------------------------------
EV_RefString DbgSummary::HelpDetails( void )
{
   registerDbgSummary();

   EV_RefString help;
   if( my_summary.get_last() < 0 ) return help;

   help = "The feature displays summary for the following commands:\n";
   int max = getMaxOptionName();

   for( int ii = 0; ii <= my_summary.get_last(); ii++ )
   {
      const DbgSummaryData* ptr = my_summary[ii];
      if( ptr )
      {
         const char* name = ptr->command();
         int         len  = strlen( name );
         help += ( ENVDebugOptionCallback::TabChar +
                   ENVDebugOptionCallback::OptLine + name );
         help.concat( BLANK, max - len );
         help += ptr->help();// + ENVDebugOptionCallback::ReqLine;
      }
   }

   help += ( EOLINE + "With the following options:\n" +
             ReportStatus::HelpDetails());
   return help;
}

//------------------------------------------------------------------------------
bool DbgSummary::Status( EV_RefString& the_str )
{
   registerDbgSummary();

   bool success = false;
   if( my_summary.get_last() < 0 ) return success;

   for( int ii = 0; ii <= my_summary.get_last(); ii++ )
   {
      const DbgSummaryData* ptr = my_summary[ii];
      if( ptr && ptr->isEnabled() )
      {
         if( success ) the_str += EOLINE;
         the_str += ptr->Status();
         success = true;
      }
   }

   return success;
}

//------------------------------------------------------------------------------
bool DbgSummary::Reset( void )
{
   for( int ii = 0; ii <= summaryObj.get_last(); ii++ )
      summaryObj.remove_pointer_address( ii );
   regSummary = false;
   return true;
}

//------------------------------------------------------------------------------
EV_RefString DbgSummary::runReport( const char* the_name )
{
   registerDbgSummary();

   if( my_summary.get_last() < 0 ) return "";
   for( int ii = 0; ii <= my_summary.get_last(); ii++ )
   {
      const DbgSummaryData* ptr = my_summary[ii];
      if( ptr && ( strcmp( ptr->command(), the_name ) == 0 ))
         return ptr->Report();
   }
   return "";
}

//------------------------------------------------------------------------------
bool DbgSummary::EnableFeature( ENVDebugOptionData& the_data )
{
   DbgSummaryCallback.SetEnabled();
   return Parse( the_data, OptionExecute );
}

//------------------------------------------------------------------------------
bool DbgSummary::Parse( ENVDebugOptionData&     the_data,
                        ENVDebugOptionParseMode the_mode )
{
   registerDbgSummary();
   const char* argv = the_data.GetArg();
   bool success = true;
   if( argv == NULL ) return success;

   if( my_summary.get_last() < 0 ) return success;

   for( int ii = 0; ii <= my_summary.get_last(); ii++ )
   {
      DbgSummaryData* ptr = my_summary[ii];
      if( ptr && strcmp( ptr->command(), argv ) == 0 )
      {
         the_data.IncArg();
         if( ptr->parsing( the_data, the_mode ))
         {
            if(( the_mode != OptionSyntaxCheck ) && ptr->toDisplay() )
            {
               the_data.AppendReport( ptr->Report() );
               ptr->turnOff();
            }
         }
         else
            success = false;
      }
   }

   return success;
}


//------------------------------------------------------------------------------
int DbgSummary::getMaxOptionName( void )
{
   if( my_summary.get_last() < 0 ) return 0;

   static int maxOptionName = 0;
   if( maxOptionName <= 0 )
      for( int ii = 0; ii <= my_summary.get_last(); ii++ )
      {
         const DbgSummaryData* ptr = my_summary[ii];
         if( ptr )
         {
            int len = strlen( ptr->command() );
            if( len > maxOptionName ) maxOptionName = len + 1;
         }
      }
   return maxOptionName;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
DbgSummaryData::DbgSummaryData( const char* the_command,
                                const char* the_help,
                                bool        the_display )
   : my_display( the_display ),
     my_report()
{
   memset( my_command, 0, sizeof( my_command ));
   memset( my_help, 0, sizeof( my_help ));

   setCommand( the_command );
   setHelp( the_help );
}

//------------------------------------------------------------------------------
DbgSummaryData::DbgSummaryData( const DbgSummaryData& the_data )
   : my_display( the_data.toDisplay() ),
     my_report()
{
   memset( my_command, 0, sizeof( my_command ));
   memset( my_help, 0, sizeof( my_help ));

   setCommand( the_data.command() );
   setHelp( the_data.help() );
}

//------------------------------------------------------------------------------
DbgSummaryData::~DbgSummaryData( void )
{
   my_display = false;
   my_report  = 0;
   memset( my_command, 0, sizeof( my_command ));
   memset( my_help, 0, sizeof( my_help ));
}

//------------------------------------------------------------------------------
EV_RefString DbgSummaryData::Report( void ) const
{
   return( isEnabled()
           ? my_report.summaryReportString() + EOLINE
           : EMPTY );
}

//------------------------------------------------------------------------------
EV_RefString DbgSummaryData::Status( void ) const
{
   return( isEnabled()
           ? command() + SPACE + my_report.printStatus()
           : EMPTY );
}

//------------------------------------------------------------------------------
void DbgSummaryData::setCommand( const char* the_command )
{
   if( the_command )
   {
      strcpy( my_command, the_command );
      if( strlen( the_command ) >= 50 ) my_command[49] = 0;
   }
}

//------------------------------------------------------------------------------
void DbgSummaryData::setHelp( const char* the_help )
{
   if( the_help )
   {
      strcpy( my_help, the_help );
      if( strlen( the_help ) >= 256 ) my_help[255] = 0;
   }
}

//------------------------------------------------------------------------------
bool DbgSummaryData::parsing( ENVDebugOptionData&     the_data,
                              ENVDebugOptionParseMode the_mode )
{
   if( the_mode != OptionSyntaxCheck ) my_report.turn_all( true );
   return my_report.parsing( the_data, the_mode );
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// RETURNS: the report status as a string
EV_RefString ReportStatus::printStatus( void ) const
{
   EV_RefString str;
   unsigned ss = 0x1;
   for( unsigned aa = StatusAllOn; aa; aa >>= 1, ss <<= 1 )
      if( isReportStatusSet( ss ))
      {
         if( !str.isEmpty() ) str += SPACE;
         str += PLUS + nameOfReportStatus( ReportStatusEnum( ss ));
      }
   return str;
} // ReportStatus::printStatus */

//------------------------------------------------------------------------------
// RETURNS: the position of the array where the argument is not part of the
//          report status
// PURPOSE: parsing the array of strings into the report status enumeration
// RECEIVE: the_argc  -- number of argument in the array
//          the_argv  -- the array of argument
//          the_start -- the index in the array where the argument starts
//          the_error -- the string for the error message
bool ReportStatus::parsing( ENVDebugOptionData&     the_data,
                            ENVDebugOptionParseMode the_mode )
{
   bool success = true;
   const char* argv = the_data.GetArg();
   if( argv == NULL ) return true;

   if( strcmp( argv, nameOfReportStatus( ReportStatusEnum( 0 ))) == 0 )
   {
      turn_all();   // Request to turn the summary off
      the_data.IncArg();
      return true;
   }

   // Not ReportStatus options
   if(( argv[0] != '+' ) && ( argv[0] != '-' )) return true;

   while( argv && (( argv[0] == '+' ) || ( argv[0] == '-' )))
   {
      ReportStatus status = valueOfReportStatus( argv + 1 );
      if( status == StatusAllOff )
      {
         the_data.AppendUnknownArgs( argv );
         success = false;
      }
      else if( the_mode != OptionSyntaxCheck )
         switch( argv[0] )
         {
            case '+':
               *this = *this + status;
               break;

            case '-':
               *this = *this - status;
               break;
         }

      argv = the_data.NextArg();
   }

   return success;
}

//------------------------------------------------------------------------------
// RETURNS: the name of the report status
// RECEIVE: the enumeration of the report status
const char* ReportStatus::nameOfReportStatus( ReportStatus::ReportStatusEnum the_enum )
{
   switch( the_enum )
   {
      case NO_REPORT_STATUS:  return "off";
      case PGID_STATUS:       return "pgid";
      case PPID_STATUS:       return "ppid";
      case SHM_USAGE_STATUS:  return "shm_usage";
      case NUM_SYMBOL_STATUS: return "symbol";
      case NUM_EXPR_STATUS:   return "expr";
      case ERROR_NO_STATUS:   return "errno";
   }

   return "";
} // ReportStatus::nameOfReportStatus */

//------------------------------------------------------------------------------
// RETURNS: the full description of the report status
// RECEIVE: the enumeration of the report status
const char* ReportStatus::dscpOfReportStatus( ReportStatus::ReportStatusEnum the_enum )
{
   switch( the_enum )
   {
      case NO_REPORT_STATUS:  return "turn off the report summary";
      case PGID_STATUS:       return "the number of pin group id";
      case PPID_STATUS:       return "the number of pin id";
      case SHM_USAGE_STATUS:  return "the shared memory usage";
      case NUM_SYMBOL_STATUS: return "the number of base symbols";
      case NUM_EXPR_STATUS:   return "the number of expression";
      case ERROR_NO_STATUS:   return "the system error messages";
   }

   return "";
} // ReportStatus::dscpOfReportStatus */

//------------------------------------------------------------------------------
// RETURNS: the report status
// RECEIVE: the string represent the report status
ReportStatus ReportStatus::valueOfReportStatus( const char* the_name )
{
   unsigned ss = 0x1;
   if( the_name && the_name[0] )
      for( unsigned aa = StatusAllOn; aa; aa >>= 1, ss <<= 1 )
      {
         if( strcmp( nameOfReportStatus( ReportStatusEnum( ss )), the_name ) == 0 )
            return ReportStatus( ss );
      }

   static ReportStatus noReportStatus;
   return noReportStatus;
} // ReportStatus::valueOfReportStatus */

//------------------------------------------------------------------------------
EV_RefString ReportStatus::HelpOptions( void )
{
   EV_RefString help( optBeg + nameOfReportStatus( NO_REPORT_STATUS ) + optEnd );
   unsigned ss = 0x1;
   for( unsigned aa = StatusAllOn; aa; aa >>= 1, ss <<= 1 )
      help += ( SPACE + optBeg + MINUS +
                nameOfReportStatus( ReportStatusEnum( ss )) + optEnd );
   return help;
}

//------------------------------------------------------------------------------
EV_RefString ReportStatus::HelpDetails( void )
{
   int max = getMaxOptionName();

   const char* name = nameOfReportStatus( NO_REPORT_STATUS );
   int         len  = strlen( name );
   EV_RefString help( FormatDetailLine( NO_REPORT_STATUS ));

   unsigned ss = 0x1;
   for( unsigned aa = StatusAllOn; aa; aa >>= 1, ss <<= 1 )
      help += FormatDetailLine( ReportStatusEnum( ss ));
   return help;
}

//------------------------------------------------------------------------------
EV_RefString ReportStatus::FormatDetailLine( ReportStatusEnum the_enum )
{
   int         max  = getMaxOptionName();
   const char* name = nameOfReportStatus( the_enum );
   int         len  = strlen( name );
   EV_RefString help( ENVDebugOptionCallback::TabChar +
                      ENVDebugOptionCallback::OptLine +
                      name );
   help.concat( BLANK, max - len );
   return ( help + dscpOfReportStatus( the_enum ));// +
//            ENVDebugOptionCallback::ReqLine );
}

//------------------------------------------------------------------------------
int ReportStatus::getMaxOptionName( void )
{
   static int maxOptionName = 0;
   if( maxOptionName <= 0 )
   {
      unsigned ss = 0x1;
      for( unsigned aa = StatusAllOn; aa; aa >>= 1, ss <<= 1 )
      {
         int len = strlen( nameOfReportStatus( ReportStatusEnum( ss )));
         if( len > maxOptionName ) maxOptionName = len + 1;
      }
   }

   return maxOptionName;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
ostream& operator<<( ostream& os, const ReportStatus& the_status )
{
   char filled = os.fill( '0' );
   os << "0x" << setw( 8 ) << hex << ( unsigned )the_status << dec << " ["
      << the_status.printStatus() << "]";
   os.fill( filled );
   return os;
}

//==============================================================================
