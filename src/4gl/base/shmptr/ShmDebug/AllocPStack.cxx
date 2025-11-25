////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      AllocPStack.cxx
// Created:     Jun 24, 2005
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              06/24/05  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "AllocPStack.hxx"
#include <StrForFormat.hxx>
#include <TestProg.hxx>
#include <EVO_ExternalRef.hxx>
#include <signal.h>
#include <stdlib.h>

// CONSTANT DECLARATION ********************************************************

AllocPStack* AllocPStack::m_instance  = NULL;
const char*  AllocPStack::commandName = "ShmAllocPStack";

EV_RefString AllocPStack::M_ON_STRING( "on" );
EV_RefString AllocPStack::M_OFF_STRING( "off" );
EV_RefString AllocPStack::M_FIRST_RUN( "-first" );
EV_RefString AllocPStack::M_SAVE_PATH( "-save" );

// GLOBAL VARIABLE DECLARATION *************************************************

ENVDebugOptionCallback AllocPStackCallback( AllocPStack::CommandName(),
                                            AllocPStack::MakeFeature,
                                            AllocPStack::Parse,
                                            AllocPStack::EnableFeature,
                                            AllocPStack::HelpOptions,
                                            AllocPStack::HelpDescription,
                                            AllocPStack::HelpDetails,
                                            AllocPStack::Status,
                                            NULL,
                                            NULL,
                                            true,
                                            false );

// CLASS IMPLEMENTATION ********************************************************
EV_RefString AllocPStack::HelpOptions( void )
{
   EV_RefString str;
   str.sprintf( "[%s|%s [key]] [%s] [%s <path>] -- where key is "
                "between 0 to %d",
                M_ON_STRING.getSafeString(),
                M_OFF_STRING.getSafeString(),
                M_FIRST_RUN.getSafeString(),
                M_SAVE_PATH.getSafeString(),
                ShmSegmentData::MAX_NUM_SEGMENTS - 1 );
   return str;
}

//------------------------------------------------------------------------------
EV_RefString AllocPStack::HelpDescription( void )
{
   return "Turn on the dump of pstack when shared memory allocates.";
}

//------------------------------------------------------------------------------
EV_RefString AllocPStack::HelpDetails( void )
{
   return( "The feature will dump the stack trace when the shared memory is "
           "allocated." +

           ENVDebugOptionCallback::OptLine +
           ENVDebugOptionCallback::TabChar +
           M_ON_STRING + "     turn on the feature." +

           ENVDebugOptionCallback::OptLine +
           ENVDebugOptionCallback::TabChar +
           M_OFF_STRING + "    turn off the feature." +

           ENVDebugOptionCallback::OptLine +
           ENVDebugOptionCallback::TabChar +
           "key    by default, all keys are dumped.  However, a list of keys can "
           "be given in a form of comma (',') separated lists.  A range of keys "
           "can be given by using a dash ('-'). For example, '5,7,10-12' will "
           "dump the allocation of the shared memory with key: 5, 7, 10, 11 and 12." +

           ENVDebugOptionCallback::OptLine +
           ENVDebugOptionCallback::TabChar +
           M_FIRST_RUN + " dump the stack trace during the first run." +

           ENVDebugOptionCallback::OptLine +
           ENVDebugOptionCallback::TabChar +
           M_SAVE_PATH + "  save the stack dump in the path given." );
}

//------------------------------------------------------------------------------
bool AllocPStack::MakeFeature( ENVDebugOptionData& t_option )
{
   if( m_instance == NULL ) m_instance = new AllocPStack;
   return Parse( t_option, OptionStartup );
}

//------------------------------------------------------------------------------
bool AllocPStack::EnableFeature( ENVDebugOptionData& t_option )
{
   return Parse( t_option, OptionExecute );
}

//------------------------------------------------------------------------------
bool AllocPStack::Parse( ENVDebugOptionData&     t_option,
                         ENVDebugOptionParseMode t_mode )
{
   const char* argv = t_option.GetArg();

   if( t_mode != OptionSyntaxCheck && m_instance )
   {
      m_instance->setEnable( false );
      m_instance->resetAll();
   }

   if( argv == NULL )
   {
      if( t_mode != OptionSyntaxCheck && m_instance )
      {
         m_instance->setEnable( true );
         m_instance->setKey( 0, true );
      }
      return true;
   }

   bool off     = false;
   bool success = true;
   bool key_set = false;

   while( argv && success )
   {
      if( M_OFF_STRING == argv ) off = true;
      else if( M_ON_STRING == argv ) off = false;
      else if( M_FIRST_RUN == argv ) m_instance->setFirstRun( true );
      else if( M_SAVE_PATH == argv )
      {
         const char* next = t_option.getNextArg();
         t_option.IncArg();
         if( next == NULL || ENVDebugOptionCallback::isCommandName( next ) ||
             isOptionName( next ))
         {
            t_option.AppendError( "missing pathname" );
            success = false;
         }
         else if( m_instance ) m_instance->setPathGiven( next );

      }
      else if((( '0' < argv[0] ) && ( argv[0] <= '9' )) || ( argv[0] == ',' ))
      {
         EV_String cmd( argv );
         int pos = -1;

         do
         {
            int key = atoi( argv + pos + 1 );
            if( t_mode != OptionSyntaxCheck && m_instance )
            {
               m_instance->setKey( key, true );
               key_set = true;
            }

            int prev = pos + 1;
            pos = cmd.locate( ',', prev );
            int dash = cmd.locate( '-', prev );

            // dash is the last item without any more list
            if(( pos < 0 ) && ( dash >= 0 )) pos = cmd.length();

            // a range of keys between comma
            if(( prev < dash ) && ( dash < pos ))
            {
               long int to = strtol( argv + dash + 1, 0, 10 );
               for( long int ii = key + 1; ii <= to; ii++ )
                  if( t_mode != OptionSyntaxCheck && m_instance )
                  {
                     m_instance->setKey( key, true );
                     key_set = true;
                  }
            }
         }
         while( pos >= 0 );
      }
      else success = false;

      if( success ) argv = t_option.NextArg();
   }

   if(( t_mode != OptionSyntaxCheck ) && m_instance )
   {
      // If key is set, and request off -- then reverse each key.  Otherwise do
      // nothing because all keys are set to off already.
      if( off && key_set )
         for( int key = 0; key < ShmSegmentData::MAX_NUM_SEGMENTS; key++ )
            if( m_instance->isKey( key )) m_instance->setKey( key, false );
            else m_instance->setKey( key, true );
      else if( !off && !key_set ) // Request on and no key set
      {
         m_instance->setKey( 0, true );
         key_set = true;
      }

      if( key_set ) m_instance->setEnable( true );
   }

   return success;
}

//------------------------------------------------------------------------------
bool AllocPStack::Status( EV_RefString& t_status )
{
   // No feature enable, so it is empty
   if( !isAvailable() ) return false;
   t_status = NULL;

   if( m_instance->isFirstRun() ) t_status += M_FIRST_RUN;
   if( m_instance->isPathGiven() )
   {
      if( !t_status.isEmpty() ) t_status += SPACE;
      t_status += M_SAVE_PATH + SPACE + m_instance->getPathGiven();
   }

   if( !isEnabled() )
   {
      EV_RefString str = M_OFF_STRING;
      if( !t_status.isEmpty() ) str += SPACE + t_status;
      t_status = str;
      return true;
   }
   
   if( m_instance->isKey( 0 )) return true;

   EV_RefString status;
   int  key     = 1;
   bool comma   = false;
   //bool key_set = false;
   while( key < ShmSegmentData::MAX_NUM_SEGMENTS )
   {
      if( m_instance->isKey( key ))
      {
         //key_set = true;
         if( comma ) status += COMMA;
         status.concatSprintf( " %d", key );
         comma = true;

         if( m_instance->isKey( key+1 ))
         {
            status += SPACE + MINUS;
            for( key++;
                 ( key < ShmSegmentData::MAX_NUM_SEGMENTS ) &&
                    m_instance->isKey( key );
                 key++ )
               ;
            status.concatSprintf( " %d", key - 1 );
         }
      }

      key++;
   }

   if( !t_status.isEmpty() ) status += SPACE + t_status;
   t_status = status;
   return true;
}

//------------------------------------------------------------------------------
bool AllocPStack::isAvailable( void )
{
   return( ShmDebugFeature::IsEnabled( CommandName(), NULL, NULL ) &&
           m_instance );
}

//------------------------------------------------------------------------------
bool AllocPStack::isEnabled( void )
{
   return( isAvailable() && m_instance->isOn() );
}

//------------------------------------------------------------------------------
void AllocPStack::setup( bool t_exit, bool t_firstRun )
{
   setTraceOff();
   // Feature is not enable, this is the exit of the execution run, or this is a
   // first run and doesnot request a first run
   if( !isEnabled() || t_exit || ( t_firstRun && !m_instance->isFirstRun() ))
      return;

   setTraceOn();
   m_instance->initialized();
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
AllocPStack::AllocPStack( void )
   : m_trace( false ),
     m_path()
{
  RegisterAfterAllocate(DBG_AA_STRACE);
  RegisterBeforeRelease(DBG_BRL_STRACE);
}

//------------------------------------------------------------------------------
AllocPStack::~AllocPStack( void )
{
   m_trace = false;
   DbgManagerData::Instance()->setAllocPStackOff();
   DbgManagerData::Instance()->resetAllocPStackAll();
}

//------------------------------------------------------------------------------
void AllocPStack::setKey( int t_index, bool t_on )
{
   if( t_on )
      DbgManagerData::Instance()->setAllocPStackKeyOn( t_index );
   else
      DbgManagerData::Instance()->setAllocPStackKeyOff( t_index );
}

//------------------------------------------------------------------------------
void AllocPStack::AfterAllocate( ShmHeader* t_hdr, unsigned32 t_size )
{
   if( !isTraceOn() ) return;
   m_instance->dumpStack( t_hdr, "allocation", true, t_size );
}

//------------------------------------------------------------------------------
void AllocPStack::BeforeRelease( ShmHeader* t_hdr, bool )
{
   if( !isTraceOn() ) return;
   m_instance->dumpStack( t_hdr, "deallocation" );
}

//------------------------------------------------------------------------------
void AllocPStack::initialized( void )
{
   createTempFilename();

   printf( "________________________________________________________________________________\n"
           "\n"
           "Shared Memory Allocation & Deallocation\n"
           "  Path: %s\n"
           "________________________________________________________________________________\n"
           "\n", m_path.getSafeString() );
}

//------------------------------------------------------------------------------
void AllocPStack::createTempFilename( void )
{
   if( !m_path.isEmpty() ) return;

   static EV_String allocTemp;
   if( isPathGiven() ) allocTemp.sprintf( "%s/", getPathGiven() );
   
   if( allocTemp.isEmpty() )
   {
      const char* tester_name = tr_sp ? tr_sp->tester_name : "NoSim";
      allocTemp.sprintf( "/tmp/%s/", tester_name );

      if( EVO_ExternalRef::check_N_make_path( allocTemp ) != EVO_ExternalRef::PERMIT )
         allocTemp = "/tmp/";
   }

   static int index = 0;
   m_path = allocTemp + "ShmemAllocResult";

   time_t     s_time = time( NULL );
   tm t;
   struct tm* a_time = localtime_r( &s_time, &t );
   if( a_time )
      m_path.concatSprintf( ".%04d%02d%02d-%02d%02d%02d",
                            a_time->tm_year + 1900,
                            a_time->tm_mon + 1,
                            a_time->tm_mday,
                            a_time->tm_hour,
                            a_time->tm_min,
                            a_time->tm_sec );
   else
      m_path.concatSprintf( ".%02d", index++ );

   if( EVO_ExternalRef::check_N_make_path( m_path ) != EVO_ExternalRef::PERMIT )
      m_path = "/tmp";
}

//------------------------------------------------------------------------------
void AllocPStack::dumpStack( ShmHeader* t_hdr,   const char t_ext[],
                             bool       t_alloc, unsigned   t_size )
{
   ShmSegmentKey key = t_hdr->GetKey();
   if( !isKey( 0 ) && !isKey( key )) return; // not request the key

   ShmSegmentOffset offset = ShmSegmentManager::Instance()->CalcOffset( key, t_hdr );


   EV_String baseFile( m_path );
   baseFile.concatSprintf( "/shm:%d:%d.%c", key, offset, t_ext[0] );

   EV_String allocFile;
   allocFile.sprintf( "%s.00", baseFile.getSafeString() );
   unsigned index = 1;
   while( access( allocFile, F_OK ) != -1 ) // Found the file
      allocFile.sprintf( "%s.%02d", baseFile.getSafeString(), index++ );

   FILE* file = fopen( allocFile, "w" );
   if( file )
   {
      {
         SharedMemory::lock shmLock;
         fprintf( file, "Program: %s, %s\n", EV_CURTP->GetProgName(),
                  EV_CURTP->GetAioDefaultFullFilename() );
      }

      EV_String rst;
      if( t_alloc ) rst.sprintf( "  Size(%d)", t_size );

      fprintf( file,
               "%s(shm:%d:%d)%s\n"
               "================================================================================\n",
               t_ext,
               key, offset, rst.getSafeString() );

      fclose( file );
      chmod( allocFile, 0777 );
   }

   if( t_alloc )
   {
      int pid = getpid();
      if( pid > -1 )
      {
         static EV_String command;
         command.sprintf( "/usr/proc/bin/pstack %d >> %s", pid, allocFile.getSafeString() );
         system( command );
      }
   }
}

//------------------------------------------------------------------------------
bool AllocPStack::isOptionName( const char* the_name )
{
   if( M_OFF_STRING == the_name ) return true;
   if( M_FIRST_RUN  == the_name ) return true;
   if( M_SAVE_PATH  == the_name ) return true;
   if( the_name &&
       ((( '0' < the_name[0] ) && ( the_name[0] <= '9' )) ||
        ( the_name[0] == ',' )))
      return true;
   return false;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
void EV_SharedMemory::AllocDumpStack( bool t_exit, bool t_firstRun )
{
   AllocPStack::setup( t_exit, t_firstRun );
}

//==============================================================================
