#ifndef PMM_H
#define PMM_H
 

#include "DdpDllApi.h"
#include <signal.h>
#include <iostream>

#define PMMASSERT(cond,message) \
	if (!(cond)) { char pmmassertionbuffer[30]; \
		MessageBox ( NULL, CString ( (message) ) + CString ( "\nFile: ") + \
						   CString (__FILE__) + CString ("; Line: ") + CString (itoa(__LINE__,pmmassertionbuffer,10)) + \
						   CString ("\nDate released: ") + CString (__TIMESTAMP__), "PMM Library Exception", MB_OK ); \
		raise (SIGILL); }
#undef PMMASSERT

#define _PMMDumpHeap	1		// (System) If set the unused heap would be freed instead of reused.
#define _PMMReady		0x10	// (System) Set during initializing process
#define _PMMFreeFlex	1		// (System) If set flexible free is used (any pointer inside the area is allowed)

#define PMMERRNoError	1		// No error
#define PMMERRNoSMem	2		// Not enough system memory (FATAL)
#define PMMERRNoFMem	3		// Not enough memory
#define PMMERRParam		4		// Invalid parameter passed.
#define PMMERRNotInit	5		// Memory is not initialized
#define PMMERRInited	6		// Memory already initialized
#define PMMERRFragMem	7		// Memory is too fragmented
#define PMMERRNoBlock	8		// Memory block not found

#define PMMADDRNOTVALID	0xffffffff

typedef struct pmmEntryType PMMEntry;
typedef struct pmmDumpType PMMDump;

struct pmmEntryType {
	unsigned int start;
	unsigned int length;
	unsigned int used;
	PMMEntry	* next;
};

struct pmmDumpType {
	unsigned int start;
	unsigned int length;
	unsigned int used;
};

class DDPDLL_API PMM {
public:
	PMM ( void );													// Constructor;
	~PMM ( void );													// Destructor
	unsigned int Init ( unsigned int Size );						// Specifies memory size
	unsigned int GetSize() {return MemSize;}

	unsigned int alloc ( unsigned int size );						// Allocate area
	unsigned int alloc_at ( unsigned int addr, unsigned int size );	// Allocate area at given address
	unsigned int size ( unsigned int ptr );
	unsigned int modalloc (unsigned int size, unsigned int module); // Allocate area by module
	bool is_mem_free_at(unsigned int addr, unsigned int size); // is area available at this "addr" for this "size"
	unsigned int find_free_mem_at_or_beyound (unsigned int addr, unsigned int size, unsigned int module); // find free area by module
	void free ( unsigned int ptr );								// Free area

	unsigned int GetStartAddress ( unsigned int ptr );			// returns start address for the allocated block,
																	// referenced by pointer inside the block.
																	// returns PMMADDRNOTVALID and LastError set to
																	// PMMERRNoBlock if pointer references unallocated space.
																	// Needs to be compiled with _PMMFreeFlex set to 1
																	// (otherwise you would have to supply start address only,
																	// which makes it fairly useless...

	void dump ( unsigned int start, unsigned int size, PMMDump * dump );

private:
#if _PMMDumpHeap
	PMMEntry * DumpMem;					// Pointer to the first recicled entry
#endif
	PMMEntry * getFreeEntry ( void );	// Returns new entry depending on _PMMDumpHeap
	void freeEntry (PMMEntry * pUsed);	// Frees or recicling an entry depending on _PMMDumpHeap
	PMMEntry * FreeMem;					// Pointer to the first free entry
	PMMEntry * UsedMem;					// Pointer to the first allocated entry
	unsigned int MemFlag;				// Memory settings
	unsigned int AbsWaste;				// Maximum absolute waste
	unsigned char RelWaste;				// Maximum relative waste
	unsigned int MemSize;				// Memory size
	unsigned char LastError;			// Last Error

};

#endif// PMM_H

