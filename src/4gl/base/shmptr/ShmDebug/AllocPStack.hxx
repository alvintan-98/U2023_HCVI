////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      AllocPStack.hxx
// Created:     Jun 24, 2005
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              06/24/05  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/base/shmptr/ShmDebug/AllocPStack.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(ALLOCPSTACK_HXX)
#define ALLOCPSTACK_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "ShmDebugFeatures.hxx"
#include "DbgManagers.hxx"

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class AllocPStack : public ShmDebugFeature
{
   public:
      virtual ~AllocPStack( void );

      virtual void AfterAllocate( ShmHeader* t_hdr, unsigned32 t_size );
      virtual void BeforeRelease( ShmHeader* t_hdr, bool t_call4Split );

      static const char* CommandName( void );

      static bool MakeFeature( ENVDebugOptionData& t_option );
      static bool EnableFeature( ENVDebugOptionData& t_option );
      static bool Parse( ENVDebugOptionData&     t_option,
                         ENVDebugOptionParseMode t_mode );
      static bool Status( EV_RefString& t_status );

      static bool isAvailable( void ); // Feature has been made
      static bool isEnabled( void );   // Feature has been made and on

      static EV_RefString HelpOptions( void );
      static EV_RefString HelpDescription( void );
      static EV_RefString HelpDetails( void );

      static void setup( bool t_exit, bool t_firstRun );

      bool isOn( void ) const; // Feature has been turn on
      bool isFirstRun( void ) const;
      bool isPathGiven( void ) const;
      bool isKey( int t_index ) const;

      const char* getPathGiven( void ) const;

   protected:
      AllocPStack( void );

      void setEnable( bool t_on );
      void setFirstRun( bool t_on );
      void setPathGiven( const char* t_path );

      void resetAll( void );
      void setKey( int t_index, bool t_on );

      static bool isTraceOn( void );
      static void setTraceOn( void );
      static void setTraceOff( void );
      void setDumpTrace( bool t_on );

   private:
      static bool isOptionName( const char* t_name );

      void initialized( void );
      void createTempFilename( void );
      void dumpStack( ShmHeader* t_hdr,
                      const char t_ext[],
                      bool       t_alloc = false,
                      unsigned32 t_size  = 0 );

      static AllocPStack* m_instance;
      static const char*  commandName;

      static EV_RefString M_ON_STRING;
      static EV_RefString M_OFF_STRING;
      static EV_RefString M_FIRST_RUN;
      static EV_RefString M_SAVE_PATH;

      bool      m_trace;
      EV_String m_path;
};

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************
inline const char* AllocPStack::CommandName( void ) { return commandName; }

//------------------------------------------------------------------------------
inline bool AllocPStack::isOn( void ) const
{
   return DbgManagerData::Instance()->isAllocPStackOn();
}

//------------------------------------------------------------------------------
inline bool AllocPStack::isFirstRun( void ) const
{
   return DbgManagerData::Instance()->isAllocPStackFirstRun();
}

//------------------------------------------------------------------------------
inline bool AllocPStack::isPathGiven( void ) const
{
   return DbgManagerData::Instance()->isAllocPStackPathGiven();
}

//------------------------------------------------------------------------------
inline bool AllocPStack::isKey( int t_index ) const
{
   return DbgManagerData::Instance()->isAllocPStackKeySet( t_index );
}

//------------------------------------------------------------------------------
inline const char* AllocPStack::getPathGiven( void ) const
{
   return DbgManagerData::Instance()->getAllocPStackPath();
}

//------------------------------------------------------------------------------
inline void AllocPStack::setEnable( bool t_on )
{
   if( t_on )
      DbgManagerData::Instance()->setAllocPStackOn();
   else
      DbgManagerData::Instance()->setAllocPStackOff();
}

//------------------------------------------------------------------------------
inline void AllocPStack::setFirstRun( bool t_on )
{
   if( t_on )
      DbgManagerData::Instance()->setAllocPStackFirstRunOn();
   else
      DbgManagerData::Instance()->setAllocPStackFirstRunOff();
}

//------------------------------------------------------------------------------
inline void AllocPStack::setPathGiven( const char* t_path )
{
   DbgManagerData::Instance()->setAllocPStackPath( t_path );
}

//------------------------------------------------------------------------------
inline void AllocPStack::resetAll( void )
{
   DbgManagerData::Instance()->resetAllocPStackAll();
}

//------------------------------------------------------------------------------
inline bool AllocPStack::isTraceOn( void )
{
   return( isEnabled() && m_instance->m_trace );
}

//------------------------------------------------------------------------------
inline void AllocPStack::setTraceOn( void )
{
   if( isEnabled() ) m_instance->setDumpTrace( true );
}

//------------------------------------------------------------------------------
inline void AllocPStack::setTraceOff( void )
{
   if( isEnabled() ) m_instance->setDumpTrace( false );
}

//------------------------------------------------------------------------------
inline void AllocPStack::setDumpTrace( bool t_on )
{
   m_trace = t_on;
}

//==============================================================================
#endif // ALLOCPSTACK_HXX
