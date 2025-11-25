////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      ReportSummary.cxx
// Created:     Feb 26, 2004
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              02/26/04  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <errno.h>
#include <stdio.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <TestProg.hxx>
#include <Device.hxx>

#include "DbgSummary.hxx"

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************

void pgid_print_pin( FILE* the_file = stdout, int the_indent = 0 )
{
   if( EV_CURTP == NULL ) return;

   SharedMemory::lock shmLock;
   Loadboard* lb = ( Loadboard* ) EV_CURTP->GetActiveLoadboard();
   if( lb == NULL ) return;

   for( int cnt = 0; cnt < lb->NumOfPins(); cnt++ )
   {
      EV_Pgid pgid(cnt);
      pgid.DebugDump( the_file, the_indent );
   }
}

//------------------------------------------------------------------------------
void pgid_print_group( FILE* the_file = stdout, int the_indent = 0 )
{
   if( EV_CURTP == NULL ) return;

   SharedMemory::lock shmLock;
   int size = EV_Pgid::NumGroups();
   fprintf( the_file, "Max Pin Group number is %4d:\n", size);

   for( int cnt = INDEX_TO_PGID( 0 ); cnt < INDEX_TO_PGID( size ); cnt++ )
   {
      EV_Pgid pgid( cnt );
      pgid.DebugDump( the_file, the_indent );
   }
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
EV_RefString ReportStatus::summaryReportString( void ) const
{
   static const char* tab   = "   ";
   static const char* empty = "";

   EV_RefString str;

   SharedMemory::lock shmLock;
   Loadboard* lb = ( Loadboard* ) EV_CURTP->GetActiveLoadboard();

   if( isReportStatusSet( PGID_STATUS ) && lb )
      str.concatSprintf( "%sPgidPins(%d)",
		   ( str.isEmpty() ? empty : tab ),
		   lb->NumOfPins() );

   if( isReportStatusSet( PPID_STATUS ))
      str.concatSprintf( "%sPgidGroups(%d)  ",
		   ( str.isEmpty() ? empty : tab ),
		   INDEX_TO_PGID( EV_Pgid::NumGroups() ) - INDEX_TO_PGID( 0 ));

   if( isReportStatusSet( SHM_USAGE_STATUS ))
      str.concatSprintf( "%sShmemUsage(%u)  ",
		   ( str.isEmpty() ? empty : tab ),
		   EV_SharedMemory::AllocatedMemorySize() );

   if( isReportStatusSet( NUM_SYMBOL_STATUS ))
      str.concatSprintf( "%sSymbolNum(%d)  ",
			 ( str.isEmpty() ? empty : tab ),
			 TR_GetNumOfNames( EV_NOTHING, NULL, NULL, TRUE ));

   if( isReportStatusSet( NUM_EXPR_STATUS ))
      str.concatSprintf( "%sExprNum(%d)  ",
			 ( str.isEmpty() ? empty : tab ),
			 EV_CURTP->GetNumberOfExpressions() );

   if( isReportStatusSet( ERROR_NO_STATUS ))
   {
      char szError[1024];
      str.concatSprintf( "%serrno(%d - %s)  ",
			 ( str.isEmpty() ? empty : tab ), errno,
			 ( errno != 0 ? strerror_r(errno, szError, 1024) : "" ));
   }
   return str;
} // ReportStatus::summaryReportString */

//==============================================================================
