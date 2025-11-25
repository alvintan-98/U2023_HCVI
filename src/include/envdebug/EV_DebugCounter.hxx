#ifndef EV_DEBUGCOUNTER_HXX
#define EV_DEBUGCOUNTER_HXX

////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Eric von Bayer
// Module:      EV_DebugCounter.hxx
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
//
// Source: /vobs/src/4gl/envdebug/EV_DebugCounter.cxx
//
////////////////////////////////////////////////////////////////////////////////

#ifndef ENV_DEBUG

// Macros for making or incrementing debug counters
#define DEBUG_COUNTER(VAR,NAME)
#define INC_DEBUG_COUNTER(VAR)

#else /* ifdef ENV_DEBUG */

#include <string_typedefs.hxx>
#include <envdebug/EV_DebugShmem.hxx>

// Macros for making or incrementing debug counters
#define DEBUG_COUNTER(VAR,NAME)     EV_DebugCounter VAR(NAME)
#define INC_DEBUG_COUNTER(VAR)      VAR.Increment()

#define DEBUG_COUNTER_DELIMITER          '>'
#define MAX_DEBUG_COUNTERS               256
#define MAX_DEBUG_COUNTER_NAME_LEN       256
#define MAX_DEBUG_PROCESS_NAME_LEN       512

// Forward reference the classes that we don't want to export
// to the world
class EV_DebugCounter_SHM;
class EV_DebugCounterCore_SHM;
class EV_DebugCounterSet_SHM;

// Basic structure for each counter
struct EV_DebugCounterStruct {
	int64 counter;
	int64 snapshot;
};

// Top level class for debug counters
class EV_DebugCounterCore {
	private:
		static EV_DebugCounterCore_SHM  *Core;
		static EV_DebugCounterSet_SHM   *Set;

	private:
		static void internal_CounterReport( EV_RefString &str,
			EV_DebugCounter_SHM &ptr, const char *indent_str );

	public:
		EV_DebugCounterCore();
		~EV_DebugCounterCore();

		static EV_DebugCounter_SHM *GetDebugCounter( const char *name );
		static EV_DebugCounterStruct *GetGlobalCounterStruct( int id );
		static EV_DebugCounterStruct *GetCounterStruct( int id );

		static EV_RefString CounterReport( const char *name = NULL,
			const char *indent_str = NULL );
};

class EV_DebugCounter {
	private:
		EV_DebugCounter_SHM     *counter_info;
		EV_DebugCounterStruct   *counter;
		EV_DebugCounterStruct   *global_counter;

		EV_DebugCounter();
	public:
		EV_DebugCounter( const char *name );
		~EV_DebugCounter();

		void Increment() {
			counter->counter++;
			global_counter->counter++;
		}

		void Reset() {
			counter->snapshot = counter->counter;
			global_counter->snapshot = global_counter->counter;
		}

		void HardReset() {
			counter->counter = counter->snapshot = 0;
			global_counter->counter = global_counter->snapshot = 0;
		}

		int64 Count() {
			return counter->counter - counter->snapshot;
		}

		int64 GlobalCount() {
			return global_counter->counter - global_counter->snapshot;
		}

		int64 Total() {
			return counter->counter;
		}

		int64 GlobalTotal() {
			return global_counter->counter;
		}
};

#endif /* ifdef/ifndef ENV_DEBUG */

#endif /* EV_DEBUGCOUNTER_HXX */
