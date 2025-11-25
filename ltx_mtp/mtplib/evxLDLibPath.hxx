////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      evxLDLibPath.hxx
// Created:     Feb 20, 2004
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              02/20/04  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/ltx_mtp/mtplib/evxLDLibPath.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(EVXLDLIBPATH_HXX)
#define EVXLDLIBPATH_HXX

#include <stddef.h>

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************
class EAL_CLIENT;
class envDbgData // for communication between evtc and cex
{
   public:
      envDbgData( const char* the_report      = NULL,
                  const char* the_error       = NULL,
                  const char* the_unknownArgs = NULL,
                  const char* the_help        = NULL );
      ~envDbgData( void );

      void destroy( void );

      bool  hasReport( void ) const { return bool( my_report && my_report[0] ); }
      char* Report( void )                  { return my_report; }
      const char* Report( void ) const      { return my_report; }
      const char* ReportSafeString( void ) const
            { return( my_report ? my_report : "" ); }
      bool setReport( const char* the_str );

      bool  hasErrorMsg( void ) const { return bool( my_error && my_error[0] ); }
      char* ErrorMsg( void )                { return my_error; }
      const char* ErrorMsg( void ) const    { return my_error; }
      const char* ErrorMsgSafeString( void ) const
            { return( my_error ? my_error : "" ); }
      bool setErrorMsg( const char* the_str );

      bool  hasUnknownArgs( void ) const { return bool( my_unknownArgs &&
                                                        my_unknownArgs[0] ); }
      char* UnknownArgs( void )             { return my_unknownArgs; }
      const char* UnknownArgs( void ) const { return my_unknownArgs; }
      const char* UnknownArgsSafeString( void ) const
            { return( my_unknownArgs ? my_unknownArgs : "" ); }
      bool setUnknownArgs( const char* the_str );

      bool  hasHelp( void ) const { return bool( my_help && my_help[0] ); }
      char* Help( void )                    { return my_help; }
      const char* Help( void ) const        { return my_help; }
      const char* HelpSafeString( void ) const
            { return( my_help ? my_help : "" ); }
      bool setHelp( const char* the_str );

   private:
      char* my_report;
      char* my_error;
      char* my_unknownArgs;
      char* my_help;

      friend class EAL_CLIENT; // so can fill the data directly
};
   
//------------------------------------------------------------------------------
// Any error will be returning as an error message in the string (static)
// This will set the LD_LIBRARY_PATH according to this path:
//   1. If debug lib,  customer/lib/debug/<TESTER>, unless ENVDEBUG is a path.
//   2. customer/lib/<TESTER>
//   3. customer/lib
//   4. cadence library
//   5. extra library given -- each individual path, no : (colon) separated.
// I added here so that when setting LD_LIBRARY_PATH, only one common place is
// being modified -- Shirley T.
const char* settingEnVisionLDLibraryPath( const char*  the_ltxhome,
                                          const char*  the_tester,
                                          int          the_num_library = 0,
                                          const char** the_libraries   = NULL,
                                          int          the_error_exit  = 0 );

void updateENVDebugLibrary( int the_reset = 0 );

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // EVXLDLIBPATH_HXX
