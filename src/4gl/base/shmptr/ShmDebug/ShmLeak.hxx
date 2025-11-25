////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      ShmLeak.hxx
// Created:     Oct 27, 2006
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              10/27/06  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/base/shmptr/ShmDebug/ShmLeak.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(SHMLEAK_HXX)
#define SHMLEAK_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <envdebug/ENVDebugOption.hxx>
#include "../ShmSegmentManager.hxx"

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class ShmLeak : public EV_DebugShmemBase
{
   public:
      static ShmLeak* instance( void );
      virtual ~ShmLeak( void ) {}

      static const char* CommandName() { return m_command; }
      static bool EnableFeature( ENVDebugOptionData& t_option );
      static bool Parse( ENVDebugOptionData&     t_option,
                         ENVDebugOptionParseMode t_mode );

      static EV_RefString HelpOptions( void );
      static EV_RefString HelpDescription( void );
      static EV_RefString HelpDetails( void );

      static bool Status( EV_RefString& t_status );
      static bool Reset( void ) { m_instance = NULL; return true; }

      static bool isEnabled( void );

      static bool setMemoryUsage( const char        the_name[],
                                  EVX_PROFILER_MODE the_mode );
      static EV_RefString displayMemoryLeak( EVX_PROFILER_MODE the_mode );

   protected:
      ShmLeak( void );

      EV_RefString showLeak( EVX_PROFILER_MODE the_mode );

   private:
      bool               m_enable;
      unsigned int      m_memory;
      EVX_PROFILER_MODE  m_mode;
      EV_RefString       m_name;

      static const char* m_command;
      static ShmLeak*    m_instance;
};


// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // SHMLEAK_HXX
