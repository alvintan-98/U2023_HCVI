#ifndef EV_DEBUG_SHMEM
#define EV_DEBUG_SHMEM

////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Eric von Bayer
// Module:      EV_DebugShmem.hxx
// Created:     Mar 18, 2004
//
// Description: Simplistic form of shared memory for debugging purposes.  It
//              exists outside of the normal system, and only allows allocating.
//              No freeing can be done.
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
// Source: /vobs/src/4gl/envdebug/EV_DebugShmem.cxx
//
////////////////////////////////////////////////////////////////////////////////

#include <stdlib.h>
#include <cstddef>

// The length of the longest name for a section
#define DEBUG_SHMEM_SECTION_NAME_LEN     128
#define DEBUG_SHMEM_MEMORY_SIZE       131072

// Forward reference for the part of the shared memory core that
// resides in shared memory itself
class EV_DebugShmemCore_SHM;

// Main entry point API
struct EV_DebugShmemCore {
	private:
		// Shared memory storage of internals
		static EV_DebugShmemCore_SHM *Core;

	private:
		// This is to make initialization possible, setup the shared memory.
		static EV_DebugShmemCore_SHM *SetupCoreAddr();
		static EV_DebugShmemCore_SHM *GetCoreAddr() {
			return (Core != NULL) ? Core : SetupCoreAddr();
		}

	public:
      // Need this because of evtc doing unload
      static void Reset( void ) { Core = NULL; }

		// Get a named section from debug shared memory
		static void *FindSection( const char *name ); 
		static void *SetSection( const char *name, void *section_address );

		// Get the base address of debug shared memory
		static const void *BaseAddress(void) { return (void*) Core; }

		// Allocate a block of debug shared memory
		static void *Allocate( size_t );
};

// Base class for everything in debug shared memory, it merely defines
// a memory allocator call.
struct EV_DebugShmemBase {
	public:
		void *operator new(size_t size) { return EV_DebugShmemCore::Allocate(size); }
		void operator delete(void*, size_t) {}
};

// Template for debug shared memory pointers
template<class T> class EV_DebugShmemPtr {
	private:
		std::ptrdiff_t offset;
	public:
		EV_DebugShmemPtr() : offset(0) { }
		EV_DebugShmemPtr( T *ptr ) : offset( ptr - EV_DebugShmemCore::BaseAddress() ) { }
		EV_DebugShmemPtr( T &obj ) : offset( &obj - EV_DebugShmemCore::BaseAddress() ) { }
		EV_DebugShmemPtr( EV_DebugShmemPtr<T> &ptr ) : offset( ptr.offset ) { }
		~EV_DebugShmemPtr() { }

		EV_DebugShmemPtr<T>& operator=( T *ptr ) {
			offset = ptr - reinterpret_cast<const T*>(EV_DebugShmemCore::BaseAddress());
			return *this;
		}

		EV_DebugShmemPtr<T>& operator=( T &obj ) {
			offset = &obj - reinterpret_cast<const T*>(EV_DebugShmemCore::BaseAddress());
			return *this;
		}

		EV_DebugShmemPtr<T>& operator=( EV_DebugShmemPtr<T> &ptr ) {
			offset = ptr.offset;
			return *this;
		}

		bool IsNull() {
			return offset == 0;
		}

		T* dref() {
			return (T*) ( offset ? (reinterpret_cast<const T*>(EV_DebugShmemCore::BaseAddress()) + offset) : 0 );
		}

		T* operator->() {
			return dref();
		}

		operator T*() {
			return dref();
		}
};

#endif /* EV_DEBUG_SHMEM */
