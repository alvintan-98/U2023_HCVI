////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      ShmValidate.hxx
// Created:     Apr 14, 2005
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              04/14/05  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/base/shmptr/ShmDebug/ShmValidate.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(SHMVALIDATE_HXX)
#define SHMVALIDATE_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <envdebug/ENVDebugOption.hxx>
#include "../ShmSegmentManager.hxx"

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class ShmValidate : public EV_DebugShmemBase
{
   public:
      static ShmValidate* instance( void );
      virtual ~ShmValidate( void ) {}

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
      static int Validate( ENVDebugOptionData* t_option = NULL );

   protected:
      ShmValidate( void );
      int validate( int t_key, ENVDebugOptionData* t_option = NULL );

   private:
      bool isWithinKeys( int t_index ) const
      { return(( 0 <= t_index ) &&
               ( t_index < ShmSegmentData::MAX_NUM_SEGMENTS )); }

      bool ShmVKey( int t_index ) const
      { return( isWithinKeys( t_index ) ? m_shmVkeys[t_index] : false ); }

      void SetShmVKey( int t_index )
      { if( isWithinKeys( t_index )) m_shmVkeys[t_index] = true; }

      void ResetShmVKey( int t_index )
      { if( isWithinKeys( t_index )) m_shmVkeys[t_index] = false; }

      void ResetAllShmVKey( void )
      { memset( m_shmVkeys, 0, sizeof( m_shmVkeys )); }

      static void displayResult( ENVDebugOptionData* t_option,
                                 const EV_RefString& t_segment );

      bool m_shmVkeys[ShmSegmentData::MAX_NUM_SEGMENTS];
      bool m_enable;

      static const char*  m_command;
      static ShmValidate* m_instance;
};

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // SHMVALIDATE_HXX
