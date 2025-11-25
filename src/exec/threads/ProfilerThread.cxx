////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      ProfilerThread.cxx
// Created:     Feb 01, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              02/01/07  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Profiler/Region_Info.hxx>
#include <thread_common.hxx>
#include "mtplib/mtp_client.hxx"

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************


//------------------------------------------------------------------------------
unsigned int ProfilerControl::updateInstanceNumber( void )
{
   int tid = thread_index( pthread_self() );
   unsigned int idx = 0;

   if( my_info[tid] && my_info[tid]->my_list )
   {
      my_info[tid]->my_instanceNum++;
      idx = my_info[tid]->my_instanceNum;
   }

   return idx;
}

//------------------------------------------------------------------------------
RT_List* ProfilerControl::RTList( void )
{
   int tid = thread_index( pthread_self() );
   if( !my_where.isSet( tid )) return NULL;

   if( my_info[tid] == NULL )
      my_info.insert_pointer_address( tid, new PCtrlHelper( tid ), true );

   return my_info[tid]->my_list;
}


//------------------------------------------------------------------------------
void ProfilerControl::getRegionInfo( ProfilerControl& the_pc )
{
}

//------------------------------------------------------------------------------
void ProfilerControl::profilerPresent( ProfilerControl& the_pc )
{
   EVX_SESSION_TYPE evSessionType = MTP_Client::GetSessionType();
   int tid = (int)EXEC_TINDEX;
   if( my_where.isSet( tid ) && my_info[tid] )
       updateProfilerPresent( my_info[tid]->my_list, ThreadShortName( tid, evSessionType ));

   getRegionInfo( the_pc );

   for( tid = 0; tid < NUM_TINDEXS; tid++ )
      if(  ( tid != EXEC_TINDEX ) && ( tid != TPA_TINDEX ) &&
           my_where.isSet( tid ) && my_info[tid] )
         updateProfilerPresent( my_info[tid]->my_list, ThreadShortName( tid, evSessionType ));
}

//==============================================================================
