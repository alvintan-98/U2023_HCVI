////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Eric von Bayer
// Module:      EV_DebugCounter.cxx
// Created:     Mar 18, 2004
//
// Description: General purpose counters for use in debugging.  They support
//              keeping a running total with a marker to track deltas.  They
//              also keep both global and per process counts that are available
//              even after the process exits.
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              03/18/04  EvB  Initial implementation by bayer
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////

#include <envdebug/EV_DebugCounter.hxx>
#include <EV_String.hxx>
#include <primitives.h>
#include <mtplib/tcid.hxx>

#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define COUNTER_GROUP_ID  -2

/*class EV_DebugCounterCore_SHM;
class EV_DebugCounterSet_SHM;

class EV_DebugCounterCore {
	private:
		static EV_DebugCounterCore_SHM  *Core;
		static EV_DebugCounterSet_SHM   *Set;
	public:
		EV_DebugCounterCore();
		~EV_DebugCounterCore();

		static EV_DebugCounter_SHM *GetDebugCounter( const char *name );
		static EV_DebugCounterStruct *GetGlobalCounterStruct( int id );
		static EV_DebugCounterStruct *GetCounterStruct( int id );
};*/

// Static storage for the EV_DebugCounterCore class
EV_DebugCounterCore_SHM *EV_DebugCounterCore::Core = NULL;
EV_DebugCounterSet_SHM *EV_DebugCounterCore::Set = NULL;

static EV_DebugCounterCore DebugCore;

class EV_DebugCounter_SHM : public EV_DebugShmemBase {
	friend class EV_DebugCounterCore;
	friend class EV_DebugCounter;
	private:
		int                                     id;
		char                                    name[MAX_DEBUG_COUNTER_NAME_LEN];
		EV_DebugShmemPtr<EV_DebugCounter_SHM>   next;
		EV_DebugShmemPtr<EV_DebugCounter_SHM>   sub;

		EV_DebugCounter_SHM();
	public:
		EV_DebugCounter_SHM( const char *name, int id = -1 );
		~EV_DebugCounter_SHM();

		EV_DebugCounterStruct *GetCounterStruct() { return DebugCore.GetCounterStruct(id); }
		EV_DebugCounterStruct *GetGlobalCounterStruct() { return DebugCore.GetGlobalCounterStruct(id); }
};

class EV_DebugCounterSet_SHM : public EV_DebugShmemBase {
	friend class EV_DebugCounterCore;
	private:
		pid_t                                    pid;
		char                                     process_str[MAX_DEBUG_PROCESS_NAME_LEN];
		EV_DebugCounterStruct                    counters[MAX_DEBUG_COUNTERS];
		EV_DebugShmemPtr<EV_DebugCounterSet_SHM> next;
		time_t                                   start;
		time_t                                   stop;

		EV_DebugCounterSet_SHM();
	public:						   
		EV_DebugCounterSet_SHM( const char *name, pid_t pid );
		~EV_DebugCounterSet_SHM();
};

class EV_DebugCounterCore_SHM : public EV_DebugShmemBase {
	friend class EV_DebugCounterCore;
	private:
		volatile int processes;
		volatile int counters;

		EV_DebugShmemPtr<EV_DebugCounter_SHM>    CtrTop;
		EV_DebugShmemPtr<EV_DebugCounterSet_SHM> SetTop;
		EV_DebugShmemPtr<EV_DebugCounterSet_SHM> SetBad;
		EV_DebugShmemPtr<EV_DebugCounterSet_SHM> SetBot;
	public:
		EV_DebugCounterCore_SHM() : processes(0), counters(0) { }
		~EV_DebugCounterCore_SHM() { }
};

// -------------------------------------------------------------------------------

// Find if there's a match.  If it's incomplete, make sure there's a slash delimiter
// return value: 0 = no match, -1 = superset, 1 = match
static int IsMatchOrSuperset( const char *key, const char *in ) {

	// Find the last character we want to test
	register const char *end = key + MAX_DEBUG_COUNTER_NAME_LEN;

	do {
		if( *in == '\0' ) {
			if( *key == '\0' ) return 1;
			if( *key == DEBUG_COUNTER_DELIMITER ) return -1;
			break;
		}
		if( key >= end ) return 1;
	} while( *key++ == *in++ );

	return 0;
}

// -------------------------------------------------------------------------------

EV_DebugCounterCore::
EV_DebugCounterCore() {

	// **NOTE**: We need a way to get the command line
	const char *cmd_line = "(not yet set)";

	// Find the shared memory core object
	Core = (EV_DebugCounterCore_SHM *) EV_DebugShmemCore::FindSection( "Counters" );

	// If it's a new segment, initialize it
	if( !Core ) {

		// Make the core counter section if we don't have one
		Core = (EV_DebugCounterCore_SHM *) EV_DebugShmemCore::SetSection( "Counters",
			new EV_DebugCounterCore_SHM() );
	
		// Make a top level "bad" counter (that is the first)
		GetDebugCounter( "**BAD**" );
	}

	// Make a top level global counter set
	if( Core->SetTop.IsNull() ) {
		Core->SetTop = new EV_DebugCounterSet_SHM( "Global", -1 );
		Core->SetBot = Core->SetTop->next;
	}

	// Make a bad set so any failed allocations have somewhere to go
	if( Core->SetBad.IsNull() ) {
		// Setup a bad set for any unallocatable sets
		Core->SetBad = new EV_DebugCounterSet_SHM( "**BAD**", -2 );
	}

	// Make a new counter set
	// **NOTE**: We need to get the process name etc somehow
	Set = new EV_DebugCounterSet_SHM( cmd_line, getpid() );

	// Make sure we really allocated a set
	if( Set == NULL ) {
		EV_WARNING2( 1, "Ran out of memory trying to allocate Debug Counter Set \"%s\" (%d).",
					 cmd_line, MAX_DEBUG_COUNTERS );

		// Use the "bad" set.
		Set = Core->SetBad;

		// Only initialize if it's never been touched
		if( Set->start == 0 )
			Set->start = time(NULL);
	
	} else {

		// Fill in the start time
		Set->start = time(NULL);
	}

	// Tack this counter set onto the end of the list
	Core->SetBot->next = Set;
	Core->SetBot = Set;
}

EV_DebugCounterCore::
~EV_DebugCounterCore() {

	// Set the stop time
	Set->stop = time(NULL);
}

EV_DebugCounter_SHM *EV_DebugCounterCore::
GetDebugCounter( const char *name ) {

	// Don't give back anything for null names
	if( name == NULL ) return NULL;

	// Get the top level counter
	EV_DebugCounter_SHM *cur_ctr = Core->CtrTop;                        // Pointer to the current counter
	EV_DebugShmemPtr<EV_DebugCounter_SHM> *ext_ctr_ptr = &Core->CtrTop; // Pointer to the link followed to get here
	EV_DebugCounter_SHM *parent = NULL;                                 // Pointer to the parent counter

	// Search for a match
	while( cur_ctr ) {
		switch( IsMatchOrSuperset( name, cur_ctr->name ) ) {
			case -1: // Superset match
				parent = cur_ctr;
				ext_ctr_ptr = &cur_ctr->sub;
				cur_ctr = cur_ctr->sub;
				break;
			case 0:	 // No match
				ext_ctr_ptr = &cur_ctr->next;
				cur_ctr = cur_ctr->next;
				break;
			case 1:  // Exact match
				return cur_ctr;
		}
	}

	// Make a string and copy it
	char buf[MAX_DEBUG_COUNTER_NAME_LEN];
	buf[MAX_DEBUG_COUNTER_NAME_LEN-1] = '\0';
	strncpy( buf, name, MAX_DEBUG_COUNTER_NAME_LEN-1 );

	// No match was found, create a new one
	char *ptr = (char*) ( parent ? ( &buf + strlen( parent->name ) + 1 ) : &buf );

	// Variable for tracking if we're the last part of the path
	int last = 0;

	// Add the delimited elements
	while( *ptr != '\0' ) {

		// Search for the delimiter
		while(1) {
			if( *ptr == DEBUG_COUNTER_DELIMITER ) break;
			if( *ptr == '\0' ) {
				last = 1;
				break;
			}
			ptr++;
		}

		// Cache the old value, and put a null here
		char old_chr = *ptr; 
		*ptr = '\0';

		// Make sure we have enough counters first
		if( Core->counters >= MAX_DEBUG_COUNTERS ) {
			EV_WARNING2( 1, "Ran out of Debug Counters trying to allocate \"%s\", "
						 "there can only be %d of them.\n",	name, MAX_DEBUG_COUNTERS );

			return Core->CtrTop;
		} else {

			if( !last ) {
				// Make a new counter group (don't assign a counter to it)
				cur_ctr = new EV_DebugCounter_SHM( buf, COUNTER_GROUP_ID );
			} else {
				// Make a new counter
				cur_ctr = new EV_DebugCounter_SHM( buf, Core->counters++ );
			}

			// Make sure we actually got the memory
			if( cur_ctr == NULL ) {
				EV_WARNING1( 1, "Ran out of memory trying to allocate Debug Counter \"%s\".",
							 name );

				return Core->CtrTop;
			}

			// Add it to the end, and then drop down one level
			*ext_ctr_ptr = cur_ctr;
			ext_ctr_ptr = &cur_ctr->sub;
		}

		// Put the character back
		*ptr = old_chr;
	}

	// Return the pointer
	return cur_ctr;
}

EV_DebugCounterStruct *EV_DebugCounterCore::
GetCounterStruct( int id ) {

	// Protection
	if( id < 0 || id >= Core->counters )
		return &( Set->counters[0] );

	// Retuyrn the counter struct's pointer
	return &( Set->counters[id] );
}

EV_DebugCounterStruct *EV_DebugCounterCore::
GetGlobalCounterStruct( int id ) {

	// Protection
	if( id < 0 || id >= Core->counters )
		return &( Core->SetTop->counters[0] );

	// Retuyrn the counter struct's pointer
	return &( Core->SetTop->counters[id] );
}

#if 0
void EV_DebugCounterCore::
internal_CounterReport( EV_RefString &str, EV_DebugCounter_SHM &ptr, const char *indent_str ) {


}

EV_RefString EV_DebugCounterCore::
CounterReport( const char *name, const char *indent_str ) {
    EV_RefString str;



    return str;
}
#endif

EV_DebugCounter::
EV_DebugCounter( const char *name ) {

	// Get the shared memory counter (this may create it)
	counter_info = DebugCore.GetDebugCounter( name );
	
	// Cache the counter address for speed
	counter = counter_info->GetCounterStruct();

	// Cache the counter address for speed
	global_counter = counter_info->GetGlobalCounterStruct();
}

EV_DebugCounter::
~EV_DebugCounter() {
	// Nothing to do
}

EV_DebugCounter_SHM::
EV_DebugCounter_SHM( const char *in_name, int in_id ) : id(in_id) {

	// Copy the name to the internal buffer (be safe about it)
	name[MAX_DEBUG_COUNTER_NAME_LEN-1] = '\0';
	strncpy( name, in_name, MAX_DEBUG_COUNTER_NAME_LEN-1 );
}

EV_DebugCounter_SHM::
~EV_DebugCounter_SHM() {

	// Nothing to do
}

EV_DebugCounterSet_SHM::
EV_DebugCounterSet_SHM( const char *name, pid_t in_pid ) : pid(in_pid), start(0), stop(0) {

	// Copy the process name/args
	process_str[MAX_DEBUG_PROCESS_NAME_LEN-1] = '\0';
	strncpy( process_str, name, MAX_DEBUG_PROCESS_NAME_LEN-1 );

	// Reset all the counters
	memset( counters, 0, sizeof(counters) );
}

EV_DebugCounterSet_SHM::
~EV_DebugCounterSet_SHM() {

}

