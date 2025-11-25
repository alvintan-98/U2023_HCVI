////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Eric von Bayer
// Module:      EV_DebugShmem.cxx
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

#include <envdebug/EV_DebugShmem.hxx>
#include <primitives.h>
#include <mtplib/tcid.hxx>

#include <string.h>

extern int enVisionSessionTCID;

// Core Section list
class EV_DebugShmemCoreSect_SHM : public EV_DebugShmemBase {
	// Only let EV_DebugShmemCore access our variables
	friend class EV_DebugShmemCore;

	private:
		EV_DebugShmemPtr<EV_DebugShmemCoreSect_SHM>    next;
		char                                           name[DEBUG_SHMEM_SECTION_NAME_LEN];
		EV_DebugShmemPtr<char>                         ptr;
	private:
		EV_DebugShmemCoreSect_SHM() { }

	public:
		EV_DebugShmemCoreSect_SHM(const char *name);
		~EV_DebugShmemCoreSect_SHM() { }
};

// Initialize the Top pointer to point to the correct memory block
EV_DebugShmemCore_SHM *EV_DebugShmemCore::Core = NULL;

// This isn't derived from EV_DebugShmemBase because it's constructed on the stack
// and copied to it's proper loacation in shared memory
class EV_DebugShmemCore_SHM {
	// Only let EV_DebugShmemCore access our variables
	friend class EV_DebugShmemCore;

	private:
		int32                                        MemorySize;
		int32                                        AllocatedMem;
		EV_DebugShmemPtr<EV_DebugShmemCoreSect_SHM>  FirstSect;
		int                                          Locked;
	public:
		EV_DebugShmemCore_SHM() : MemorySize(0), AllocatedMem(0), Locked(1) { }
		~EV_DebugShmemCore_SHM() { }
};

EV_DebugShmemCoreSect_SHM::
EV_DebugShmemCoreSect_SHM(const char *in_name) {
    strncpy( name, in_name, DEBUG_SHMEM_SECTION_NAME_LEN-1 );
    name[DEBUG_SHMEM_SECTION_NAME_LEN-1] = '\0';
}

EV_DebugShmemCore_SHM *EV_DebugShmemCore::
SetupCoreAddr(void) {
	
	// Don't do a second lookup/attach
	if( Core != NULL ) return Core;

	// Get the shared memory segment
	boolean CoreIsNew = FALSE;
	Core = (EV_DebugShmemCore_SHM*) tr_get_shmem_ptr( SHMEM_BASE( enVisionSessionTCID ) +
		ENV_DEBUG_KEY_OFFSET, DEBUG_SHMEM_MEMORY_SIZE, &CoreIsNew );
	
	// If it's a new segment, initialize it
	if( CoreIsNew ) {

		// Install a EV_DebugCounterCore_SHM into it
		EV_DebugShmemCore_SHM tmp;
		memcpy( reinterpret_cast<void*>(Core), &tmp, sizeof(EV_DebugShmemCore_SHM) );
	
		// Setup the beginning for all other data
		Core->AllocatedMem = sizeof(EV_DebugShmemCore_SHM); 

		// Initialize the internal state properly
		Core->MemorySize = DEBUG_SHMEM_MEMORY_SIZE;

		// Unlock the core
		Core->Locked = 0;
	}

	// Return the new core pointer
	return Core;
}

void *EV_DebugShmemCore::
FindSection( const char *name ) {

	// Initialize with the top level
	EV_DebugShmemCoreSect_SHM                    *current = GetCoreAddr()->FirstSect;
	/*EV_DebugShmemPtr<EV_DebugShmemCoreSect_SHM>  *parent_ptr =*/ &( GetCoreAddr()->FirstSect );

	// Traverse the linked list searching for the named section
	while( current ) {

		// Search for the name
		if( strcmp( name, current->name ) == 0 ) {
			return current->ptr;
		}

		// Move to the next pointer
		//parent_ptr = &( current->next );
		current = current->next;
	}

	// None found, return a NULL
	return NULL;
}

void *EV_DebugShmemCore::
SetSection( const char *name, void *section_ptr ) {

	// Initialize with the top level
	EV_DebugShmemCoreSect_SHM                    *current = GetCoreAddr()->FirstSect;
	EV_DebugShmemPtr<EV_DebugShmemCoreSect_SHM>  *parent_ptr = &( GetCoreAddr()->FirstSect );

	// Traverse the linked list searching for the named section
	while( current ) {

		// Search for the name
		if( strcmp( name, current->name ) == 0 ) {

			// Set the section pointer
			current->ptr = (char*) section_ptr;

			// Return the pointer
			return section_ptr;
		}

		// Move to the next pointer
		parent_ptr = &current->next;
		current = current->next;
	}

	// Make the new section
	*parent_ptr = new EV_DebugShmemCoreSect_SHM(name);

	// If the new failed, return NULL
	if( parent_ptr->IsNull() )
		return NULL;

	// Add it on the end of the list
	current = *parent_ptr;

	// Set the section pointer
	current->ptr = (char*) section_ptr;
	
	// Return the new pointer
	return section_ptr; 
}

void *EV_DebugShmemCore::
Allocate( size_t in_size ) {

    	// Do this to make sure we can just use the variable from here on out
	SetupCoreAddr();

	// Get the size with proper alignment
	int real_size = in_size & 0x7 ? ( in_size & ~0x7 ) + 8 : in_size;

	// Wait for the lock
	while( Core->Locked ) {
		if( tr_sp && tr_sp->reset_flag ) return NULL;
	}

	// Lock it
	Core->Locked = 1;

	// Make sure we have enough to return
	if( Core->AllocatedMem + real_size > Core->MemorySize ) {
		Core->Locked = 0;
		return NULL;
	}

	// Make a pointer to return
	void *ptr = Core + Core->AllocatedMem;

	// Increment the pointer
	Core->AllocatedMem += real_size;

	// Unlock it
	Core->Locked = 0;

	// Return the memory
	return ptr;
}
