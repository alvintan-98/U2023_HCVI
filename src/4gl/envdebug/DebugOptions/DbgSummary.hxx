////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      DbgSummary.hxx
// Created:     May 05, 2005
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              05/05/05  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/envdebug/DbgSummary.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(DBGSUMMARY_HXX)
#define DBGSUMMARY_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <envdebug/ENVDebugOption.hxx>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class ReportStatus
{
   public:
      static ReportStatus StatusAllOn;
      static ReportStatus StatusAllOff;

      enum ReportStatusEnum
      {
         NO_REPORT_STATUS  = 0x000,
         PGID_STATUS       = 0x001,
         PPID_STATUS       = 0x002,
         SHM_USAGE_STATUS  = 0x004,
         ERROR_NO_STATUS   = 0x008,
         NUM_SYMBOL_STATUS = 0x010,
         NUM_EXPR_STATUS   = 0x020,

         // If adding any enumeration here,
         //   1. update the string name in nameOfReportStatus().
         //   2. update the full name in dscpOfReportStatus().
         //   3. update how the report will look like in summaryReportString().
         //         The file is ReportSummary.cxx
         //   4. update parsing() if a special case is required.
         //   5. update ALL_REPORT_STATUS below

         ALL_REPORT_STATUS = ( PGID_STATUS |
                               PPID_STATUS |
                               SHM_USAGE_STATUS |
                               NUM_SYMBOL_STATUS |
                               NUM_EXPR_STATUS |
                               ERROR_NO_STATUS
            )
      };

      ReportStatus( void )  : my_status( 0x0 ) {}

      ReportStatus( const ReportStatus& the_status )
         : my_status( the_status.my_status ) {}

      ReportStatus( unsigned the_status )
         : my_status( the_status ) {}

      ~ReportStatus( void ) { my_status = 0x0; }

      const ReportStatus& operator=( const ReportStatus& the_status )
      {
         my_status = the_status.my_status;
         return ( *this );
      }

      ReportStatus operator+( const ReportStatus& the_status ) const
      {
         return( ReportStatus( my_status | the_status.my_status ));
      }

      ReportStatus operator-( const ReportStatus& the_status ) const
      {
         return( ReportStatus( my_status & ( ~the_status.my_status )));
      }

      const ReportStatus& operator+=( const ReportStatus& the_status )
      {
         my_status |= the_status.my_status;
         return ( *this );
      }

      const ReportStatus& operator-=( const ReportStatus& the_status )
      {
         my_status &= ( ~the_status.my_status );
         return ( *this );
      }

      bool isReportStatusSet( const ReportStatus& the_status ) const
      {
         return bool(( my_status & the_status.my_status ) == the_status.my_status );
      }

      bool isReportStatusSet( ReportStatusEnum the_status ) const
      {
         return bool(( my_status & the_status ) == the_status );
      }

      void turn_all( bool the_on = false )
      {
         my_status = the_on ? ALL_REPORT_STATUS : NO_REPORT_STATUS;
      }

      bool turn_on( void ) const { return bool( my_status ); }
      operator const unsigned( void ) const { return my_status; }
      EV_RefString printStatus( void ) const;


      EV_RefString summaryReportString( void ) const;

      bool parsing( ENVDebugOptionData&     the_data,
                    ENVDebugOptionParseMode the_mode );

      static const char*  nameOfReportStatus( ReportStatusEnum the_enum );
      static const char*  dscpOfReportStatus( ReportStatusEnum the_enum );
      static ReportStatus valueOfReportStatus( const char* the_name );
      static EV_RefString HelpOptions( void );
      static EV_RefString HelpDetails( void );

   private:
      unsigned my_status;

      static int getMaxOptionName( void );
      static EV_RefString FormatDetailLine( ReportStatusEnum the_enum );
};

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
class DbgSummaryData : public EV_DebugShmemBase
{
   public:
      DbgSummaryData( const char* the_command = NULL,
                      const char* the_help    = NULL,
                      bool        the_display = false );
      DbgSummaryData( const DbgSummaryData& the_data );
      virtual ~DbgSummaryData( void );

      const char*  command( void ) const   { return my_command; }
      const char*  help( void ) const      { return my_help; }
      bool         toDisplay( void ) const { return my_display; }
      bool         isEnabled( void ) const
      { return bool( my_command && my_command[0] && my_report.turn_on() ); }

      bool hasCommand( void ) const { return bool( my_command && my_command[0] ); }

      EV_RefString Report( void ) const;
      EV_RefString Status( void ) const;

      void setCommand( const char* the_command );
      void setHelp( const char* the_help );
      void setDisplay( bool the_display ) { my_display = the_display; }
      bool parsing( ENVDebugOptionData&     the_data,
                    ENVDebugOptionParseMode the_mode );
      void turnOff( void ) { my_report.turn_all(); }

   private:
      char           my_command[50];
      char           my_help[256];
      bool           my_display; // to display when doing a callback
      ReportStatus   my_report;
};

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
class DbgSummary
{
   public:
      DbgSummary( const DbgSummaryData& the_data );
      ~DbgSummary( void );

      static const char* CommandName() { return my_command; }
      static bool        EnableFeature( ENVDebugOptionData& the_data );
      static bool        Parse( ENVDebugOptionData&     the_data,
                                ENVDebugOptionParseMode the_mode );

      static EV_RefString HelpOptions( void );
      static EV_RefString HelpDescription( void );
      static EV_RefString HelpDetails( void );

      static bool Status( EV_RefString& the_str );
      static bool Reset( void );

      static EV_RefString runReport( const char* the_name );

      bool isEnabled( void ) const { return( my_data && my_data->isEnabled()); }

   private:
      static const char*                   my_command;
      static PointerKeeper<DbgSummaryData> my_summary;

      DbgSummaryData* my_data;

      static int getMaxOptionName( void );
};

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

std::ostream& operator<<( std::ostream& os, const ReportStatus& the_status );

//------------------------------------------------------------------------------

#endif // DBGSUMMARY_HXX
