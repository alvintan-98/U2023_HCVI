////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      Transfer.cxx
// Created:     Dec 19, 1996
//
// Description: To transfer the region timer array into the waveform datalog.
//
// History:     Date      INIT  Comments
//              --------  ----  _-----------------------------------------------
//              11/14/96   RST  Initial implementation by rajanee
//              02/10/98   RST  LTXtr15172 -- Modify the transfer to show only
//                              the filename not the whole part.  Also add the
//                              ShmPolicy for the AutoProfiler to do the
//                              merging of the free block list.
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <filestuff.h>
#include <WFDataLog.hxx>
#include <TestProg.hxx>
#include <Profiler/Function_Level.hxx>
#include <Profiler/ProfilerSetup.hxx>
#include <GhostExec.hxx>

using namespace std;

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS DECLARATION ***********************************************************
class ProfilerWFDatalog
{
   public:
      ProfilerWFDatalog( const char*           the_name,
                         double                the_period,
                         bool                  the_patch,
                         const Function_Level* the_fl )
         : my_name( the_name ),
           my_period( the_period ),
           my_patch( the_patch ),
           my_fl( the_fl ),
           my_pgids( NULL ),
           my_types( NULL ),
           my_log( NULL ),
           my_level( 0 ),
           my_fl_lvl( 0 ),
           my_stream( 1 ),
           my_transfer( false )
      {
         if( the_fl ) transfer();
      }

      ~ProfilerWFDatalog( void );
      bool successful( void ) const { return my_transfer; }

   private:
      bool transfer( void );
      bool tfrFunction( const Level_Info* the_li );
      int  tfrEvent( const Event_List* the_el );

      bool setup( void );
      bool initDataNLookup( void ); // true if symbol exists
      bool create( void );
      bool resetNupdate( void );

      const char*           my_name;
      double                my_period;
      bool                  my_patch;
      const Function_Level* my_fl;

      EV_Pgid*              my_pgids;
      EVW_WFCStreamType*    my_types;
      EVW_WFDataLog*        my_log;

      int                   my_level;
      int                   my_fl_lvl;
      int                   my_stream;
      bool                  my_transfer;
};

// FUNCTION & PROCEDURE IMPLEMENTATION *****************************************
ProfilerWFDatalog::~ProfilerWFDatalog( void )
{
   if( my_pgids ) delete[] my_pgids;
   if( my_types ) delete[] my_types;

   my_name     = NULL;
   my_period   = -1.0;
   my_patch    = false;
   my_fl       = NULL;
   my_pgids    = NULL;
   my_types    = NULL;
   my_log      = NULL;
   my_level    = 0;
   my_fl_lvl   = 0;
   my_stream   = 0;
   my_transfer = false;
}

//------------------------------------------------------------------------------
bool ProfilerWFDatalog::transfer( void )
{
   if(( my_fl == NULL ) || ( my_fl->cardinality() <= 0 )) return false;
   setup();

   Iterator_Ptr it( my_fl->create_iterator() );
   for( it->beginning(); !it->at_end(); it->forward(), my_stream++ )
   {
      tfrFunction(( const Level_Info* )it->current_item() );
   } // for iterator of function level
   my_transfer = true;
   return my_transfer;
}

//------------------------------------------------------------------------------
bool ProfilerWFDatalog::tfrFunction( const Level_Info* the_li )
{
   unsigned int num_events = the_li->cardinality();

   my_log->ProcessStream( my_stream, num_events );

   Iterator_Ptr it( the_li->get_function()->create_iterator() );
   int events = 0;           // number of ENTRY/EXIT events
   int total  = 0;           // number of events posted in waveform
   for( it->beginning(); !it->at_end(); it->forward() )
   {
      const Function_Info* event = ( const Function_Info* )it->current_item();
      const RT_Timer       time  = event->time();

      if( ProfilerControl::withinTimeFrame( time ))
      {
         const char* file = file_part( event->file() );
         int         line = event->line();

         // getting either the description or the object id and name.
         const EV_RefString& dscp = event->get_info().get_full_dscp();

         // post the ENTRY event
         my_log->PostEvent( time.elapsed_start(),
                            UTL_CP_OPEN_D,
                            dscp,
                            file,
                            line,
                            (( events == 1 ) ? TRUE : FALSE ));
         events++;                        // one more event
         total++;

         // post the EVENT events which is in the list
         if( event->get_events() )
            total = total + tfrEvent( event->get_events() );

         // post the EXIT event
         my_log->PostEvent( ( time.elapsed_stop() >= 0
                              ? time.elapsed_stop()
                              : time.elapsed_start()),
                            UTL_CP_CLOSE_D,
                            dscp,
                            file,
                            line );
         total++;
      } // if within time frame
   } // for function iterator

   if( total != my_log->NumEvents())
      cerr << " Error in posting a function event into the datalog." << endl
           << "   Number of events in the log : " << my_log->NumEvents() << endl
           << "   Number of events in the list: " << events << endl
           << "   Events posted to the log    : " << total << endl;
   return true;
}

//------------------------------------------------------------------------------
int ProfilerWFDatalog::tfrEvent( const Event_List* the_el )
{
   Iterator_Ptr it( the_el->create_iterator() );
   int log_events = my_log->NumEvents();  // number of events that have been posted
   int events = 0;

   for( it->beginning(); !it->at_end(); it->forward() )
   {
      const Region_Info* event = ( const Region_Info* )it->current_item();
      const RT_Timer     time  = event->time();

      if( ProfilerControl::withinTimeFrame( time ))
      {
         events++;

         const char* filename = file_part( event->file() );
         my_log->PostEvent( time.elapsed_start(),
                            UTL_CP_D,
                            event->dscp(),
                            filename,
                            event->line(),
                            FALSE );
      } // if within time frame
   } // for event iterator

   if( events != ( my_log->NumEvents() - log_events ))
      cerr << " Error in posting an event event into the datalog" << endl
           << "   Number of events in the log : " << my_log->NumEvents() << endl
           << "   Number of events in the list: " << events << endl;
   return events;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
bool ProfilerWFDatalog::setup( void )
{
   if( !initDataNLookup() ) // no wfdatalog found, but data has been created
      create();
   else
      resetNupdate();

   EVW_WFStreamHdl header_handle = my_log->GetStream( 0, EVW_WFCHeader );
   my_log->SetHeaderHandle( header_handle, header_handle );
   for( int ii = 0; ii < my_fl_lvl; ii++)
   {
      EVW_WFStreamHdl handle = my_log->GetStream( ii, EVW_WFCProfiler );
      my_log->SetHeaderHandle( handle, header_handle );
   }

   my_log->ProcessStream( header_handle, 1 );
   my_log->PostEvent( 0.0, ( float )my_period, 0, TRUE, FALSE );  // create and initialize the one and only header cycle
   my_log->SetHeaderCyclePeriod( 0, my_period );
   return true;
}

//------------------------------------------------------------------------------
bool ProfilerWFDatalog::initDataNLookup( void )
{
   my_level  = my_fl->cardinality();     // get number of level
   my_fl_lvl = my_level;

   bool symbol_exists = bool( TR_SymbolExists( my_name ));
   if( !( symbol_exists && my_patch )) my_level++; // no symbol or no patch

   // creating pgid required in the EVW_WFDataLog constructor.
   my_pgids = new EV_Pgid[ my_level ];

   // creating stream type required in the EVW_WFDataLog constructor.
   my_types = new EVW_WFCStreamType[ my_level ];

   // initialize both the pgid and stream type.
   int stream_offset = 0;
   if( !( symbol_exists && my_patch ))
   {
      my_pgids[0] = 0;
      my_types[0] = EVW_WFCHeader;
      stream_offset = 1;
   }

   for( int stream = 0; stream < my_fl_lvl; stream++ )
   {
      my_pgids[ stream + stream_offset ] = stream;
      my_types[ stream + stream_offset ] = EVW_WFCProfiler;
   } // for each stream

   return symbol_exists;
}

//------------------------------------------------------------------------------
bool ProfilerWFDatalog::create( void )
{
   SharedMemory::lock shmLock;                 // for shmem memory
   my_log = new( BASE_SHMINFO ) EVW_WFDataLog(( char* )my_name,
                                              my_level,
                                              my_pgids,
                                              my_types );
   my_log->PreSetNumOfCycles( 1 );
   return true;
}

//------------------------------------------------------------------------------
bool ProfilerWFDatalog::resetNupdate( void )
{
   my_log = ( EVW_WFDataLog* )TR_FindSymbol( my_name, EV_WFC_TABLE );

   if( !my_patch )
      my_log->Reset();
   else
   {
      my_stream = my_log->NumRows();
      double cycle = my_log->GetHeaderCyclePeriod( 0 );
      if( cycle > my_period ) my_period = cycle;
   }

   my_log->AddStreams( my_level, my_pgids, my_types );     // add streams
   return true;
}

//------------------------------------------------------------------------------
bool ProfilerControl::toPresentInWFCBinary( void )
{
   SharedMemory::lock shmLock;
   EV_RefString name( "DefaultAutoProfiler" );
   if( my_wfName.hasString() ) name = my_wfName;

   EV_CURTP->set_profiler_status(( int )PROFILER_TRANSFER );
   EV_CURTP->EVXStateNotification( EVX_PROGRAM_TRANSFER_PROFILE, "Profiler Transfer" ); 

   bool patch   = false;
   bool success = true;
   for( int ii = 0; ii <= my_show.get_last(); ii++ )
      if( my_show[ii] )
      {
         if( !my_show[ii]->showWFCBinary( name, patch )) success = false;
         patch = true;
      }

   EVW_WFDataLog* sym = ( EVW_WFDataLog* )TR_FindSymbol( name );
   if( success && sym && my_filename.hasString() )
   {
      EV_RefString file( my_filename + ProfilerHow::extension( ProfilerHow::DO_WFC ));
      sym->SaveToCache( file_part( file.getSafeString() ),
                        dir_part( file.getSafeString() ));
   }

   EV_CURTP->set_profiler_status (( int )PROFILER_IDLE  );
   return success;
}

//------------------------------------------------------------------------------
bool ProfilerPresent::showWFCBinary( const EV_RefString& the_name,
                                     bool                the_patch ) const
{
   if( my_fl == NULL ) return false;
   double time = 0;
   if( my_rt ) time = my_rt->last().time().elapsed_start();
   if( my_ri ) time = ( *my_ri )[my_ri->get_last()]->time().elapsed_start();
   ProfilerWFDatalog wfd( the_name, time, the_patch, my_fl );
   return wfd.successful();
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
bool ProfilerSetup::setupControl( void )
{
   if( my_whereGiven )
      EV_CURTP->set_profiler_tctpa( my_where );
   else
      my_where = EV_CURTP->get_profiler_tctpa();

   if( my_howGiven )
      EV_CURTP->set_profiler_presentation( my_how );
   else
      my_how = EV_CURTP->get_profiler_presentation();

   if( my_pathGiven )
      EV_CURTP->set_profiler_path( my_path );
   else
      my_path = EV_CURTP->get_profiler_path();

   if( my_fileGiven )
      EV_CURTP->set_profiler_file( my_file );
   else
      my_file = EV_CURTP->get_profiler_file();

   if( my_nameGiven )
      EV_CURTP->set_profiler_name( my_name );

   if( my_modeGiven )
      EV_CURTP->set_profiler_mode( my_mode );
   else
      my_mode = EV_CURTP->get_profiler_mode();

   if( my_precisionGiven && my_precision )
      EV_CURTP->set_profiler_precision( my_precision );
   else
      my_precision = EV_CURTP->get_profiler_precision();

   if( my_unitGiven )
      EV_CURTP->set_profiler_unit( my_unit );
   else
      my_unit = EV_CURTP->get_profiler_unit();

   updateReport();

   if(( my_mode == EVX_PROFILER_AUTOMATIC ) || my_start )
   {
      if( EV_CURTP->get_profiler_mode() == EVX_PROFILER_OFF )
         EV_CURTP->set_profiler_mode( EVX_PROFILER_MANUAL );
      toEnable( my_where );
   }

   if( my_stop ) toDisable();
   if( my_show ) toPresent( *this );
   if(( my_mode == EVX_PROFILER_AUTOMATIC ) || my_reset ) toReset();
   return true;
}

//------------------------------------------------------------------------------
bool ProfilerSetup::toEnable( const ProfilerWhere& the_where )
{
   EV_CURTP->set_profiler_tctpa( the_where );

   EVX_PROFILER_MODE mode = EV_CURTP->get_profiler_mode();
   if(( mode == EVX_PROFILER_AUTOMATIC ) || ( mode == EVX_PROFILER_MANUAL ))
      EV_Command( EXEC_AUTOPROFILER,
                  BaseSharedObjectPtr::SHMNULL(),
                  the_where,
                  0, 0, 0 );

   return true;
}

//------------------------------------------------------------------------------
bool ProfilerSetup::toDisable( void )
{
   EV_Command( EXEC_AUTOPROFILER,
               BaseSharedObjectPtr::SHMNULL(),
               0,
               1,
               0,
               0 );
   return true;
}

//------------------------------------------------------------------------------
bool ProfilerSetup::toPresent( const ProfilerWhere& the_where,
                               const ProfilerHow&   the_how )
{
   ProfilerSetup ps;
   ps.my_where = the_where;
   ps.my_how   = the_how;
   return toPresent( ps );
}

//------------------------------------------------------------------------------
bool ProfilerSetup::toPresent( const ProfilerSetup& the_ps )
{
   ProfilerWhere where( EV_CURTP->get_profiler_tctpa() );

   EV_String str;
   str.sprintf( "%0.8f %0.8f", the_ps.my_time.get_start(), the_ps.my_time.get_stop() );

   if( the_ps.my_reverse ) str += ProfilerControl::ReverseString;

   BaseSharedString* tmp = NULL;
   if( !the_ps.my_where.isNone() ) tmp = new( BASE_SHMINFO )BaseSharedString( str );

   EV_Command( EXEC_AUTOPROFILER,
               tmp,
               0,
               0,
               0,
               the_ps.my_how );

   return true;
}

//------------------------------------------------------------------------------
bool ProfilerSetup::toReset( void )
{
   EV_Command( EXEC_AUTOPROFILER,
               BaseSharedObjectPtr::SHMNULL(),
               0,
               0,
               1,
               0 );

   return true;
}

//==============================================================================
