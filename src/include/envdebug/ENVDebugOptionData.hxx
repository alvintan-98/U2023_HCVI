////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      ENVDebugOptionData.hxx
// Created:     Feb 12, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              02/12/07  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/envdebug/ENVDebugOptionData.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(ENVDEBUGOPTIONDATA_HXX)
#define ENVDEBUGOPTIONDATA_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "stdlib.h"
#include "EV_StrBase.hxx"
#include "string_typedefs.hxx"

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class ENVDebugOptionData
{
   public:
      ENVDebugOptionData();
      ENVDebugOptionData(int argc, const char **argv);

      ~ENVDebugOptionData() { }

      void Reset();
      void Recreate( int argc, const char** argv )
      { Reset(); args = argv; numArgs = argc; nextArg = 0; }

      const char* GetArg() const
      { return ((nextArg >= 0 && nextArg < numArgs) ? args[nextArg] : NULL); }
      void IncArg() { nextArg++; }
      const char* NextArg() { IncArg(); return GetArg(); }
      const char* getNextArg( void ) const
      {
         int index = nextArg + 1;
         return((( 0 <= index ) && ( index < numArgs )) ? args[index] : NULL );
      }
      int NextArgNum() const { return nextArg; }

      bool hasErrorMsg() const { return bool( !errorMsg.isEmpty() ); }
      const EV_RefString GetErrorMsg() const { return errorMsg; }
      void AppendError(const char *err) { errorMsg.concat(err); }
      void AppendError(const EV_RefString err) { errorMsg.concat(err); }

      bool hasReport() const { return bool( !report.isEmpty() ); }
      const EV_RefString GetReport() const { return report; }
      void AppendReport(const char *rep) { report.concat(rep); }
      void AppendReport(const EV_RefString rep) { report.concat(rep); }
      void resetReport() { report.destroy(); }

      bool hasUnknownArgs() const { return bool( !my_unknownArgs.isEmpty() ); }
      const EV_RefString GetUnknownArgs() const { return my_unknownArgs; }

      // Will append args, and if there is one, space will be added in between
      void AppendUnknownArgs( const char* the_args );
      void AppendUnknownArgs( const EV_RefString the_args );

      bool hasHelp() const { return bool( !my_help.isEmpty() ); }
      const EV_RefString GetHelp() const { return my_help; }
      void AppendHelp( const EV_RefString the_help );

   private:
      const char **args;
      int numArgs;
      int nextArg;
      EV_RefString errorMsg; // misc. printout error
      EV_RefString report;   // just report, exclude from help
      EV_RefString my_unknownArgs; // Need for cex syntax check
      EV_RefString my_help; // so I can format the help easily
};

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // ENVDEBUGOPTIONDATA_HXX
