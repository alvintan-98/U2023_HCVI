////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      DbgFilename.hxx
// Created:     May 17, 2005
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              05/17/05  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/envdebug/DebugOptions/DbgFilename.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(DBGFILENAME_HXX)
#define DBGFILENAME_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <envdebug/ENVDebugOption.hxx>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class DbgFilename : public EV_DebugShmemBase
{
   public:
      static DbgFilename* instance( void );
      virtual ~DbgFilename( void ) {}

      static const char* CommandName( void ) { return my_command; }

      static bool EnableFeature( ENVDebugOptionData& the_option );
      static bool Parse( ENVDebugOptionData&     the_option,
                         ENVDebugOptionParseMode the_mode );

      static EV_RefString HelpOptions( void );
      static EV_RefString HelpDescription( void );
      static EV_RefString HelpDetails( void );

      static bool Status( EV_RefString& the_status );
      static bool Reset( void ) { my_instance = NULL; return true; }
      static bool isEnabled( void );

      const char* filename( void ) { return my_filename; }

   protected:
      DbgFilename( void ) { reset(); }

   private:
      void reset( void );
      void set( const char* the_file );
      bool enabled( void ) { return bool( my_filename && my_filename[0] ); }

      static const char*  my_command;
      static DbgFilename* my_instance;

      char my_filename[PATH_MAX]; // when empty, feature is disabled
};


// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // DBGFILENAME_HXX
