#include <stdio.h>
#include "stdlib.h"
#include "malloc.h"
#include "PMM.h"
#include "DdpAssert.h"

PMMEntry * PMM::getFreeEntry ( void )
{
	PMMEntry * pFree;

#if _PMMDumpHeap
	if ( DumpMem == (PMMEntry *) 0 ) 
	{
		if ( (pFree = (PMMEntry *) malloc ( sizeof ( PMMEntry ) ) ) == (PMMEntry *) 0 )
		{
			LastError = PMMERRNoSMem;
			return (PMMEntry *) 0;
		}
	} else {
		pFree = DumpMem;
		DumpMem = pFree->next;
	}
#else
	if ( (pFree = (PMMEntry *) malloc ( sizeof ( PMMEntry ) ) ) == (PMMEntry *) 0 )
	{
		LastError = PMMERRNoSMem;
		return (PMMEntry *) 0;
	}
#endif

	return pFree;
}

void PMM::freeEntry ( PMMEntry * pUsed )
{
	if ( pUsed == (PMMEntry *) 0 )
		return;

#if _PMMDumpHeap
	pUsed->next = DumpMem;
	DumpMem = pUsed;
#else
	free ( pUsed );
#endif
}


unsigned int PMM::Init ( unsigned int Size )
{
	PMMEntry * pFree;

	if ( MemFlag&_PMMReady )
	{
		LastError = PMMERRInited;
		return 0;
	}

	if ( Size > 0 )
	{
		MemSize = Size;
		if ( (pFree = (PMMEntry *) malloc ( sizeof ( PMMEntry ) ) ) == (PMMEntry *) 0 )
		{
			LastError = PMMERRNoSMem;
			return 0;
		}
			
		pFree->start = 0;
		pFree->length = Size;
		pFree->next = (PMMEntry *) 0;
		pFree->used = 0;
		FreeMem = pFree;
		MemFlag |= _PMMReady;
		return Size;
	} else {
		LastError = PMMERRParam;
		return 0;
	}
}


PMM::PMM ( void )
{ 
	FreeMem = UsedMem = DumpMem = (PMMEntry *) 0; 
	AbsWaste = MemSize = RelWaste = 0; 
	MemFlag = 0;
	LastError = PMMERRNoError;
}

PMM::~PMM ( void )
{
	PMMEntry * pFree, * pNext;

	for ( pFree = FreeMem; pFree != (PMMEntry *) 0; pFree = pNext )
	{
		pNext = pFree->next;
		::free ( pFree );
	}

	FreeMem = (PMMEntry *)0;

	for ( pFree = UsedMem; pFree != (PMMEntry *) 0; pFree = pNext )
	{
		pNext = pFree->next;
		::free ( pFree );
	}

	UsedMem = (PMMEntry *)0;

#if _PMMDumpHeap

	for ( pFree = DumpMem; pFree != (PMMEntry *) 0; pFree = pNext )
	{
		pNext = pFree->next;
		::free ( pFree );
	}

	DumpMem = (PMMEntry *)0;

#endif

	MemFlag = 0;
	MemSize = 0;

	return;
}

unsigned int PMM::alloc ( unsigned int size )
{
	PMMEntry * pFree = (PMMEntry *) 0, * pPrev = (PMMEntry *) 0, * pUsed = (PMMEntry *) 0;
	PMMEntry * pExact = (PMMEntry *) 0, * pWorst = (PMMEntry *) 0, * pNew = (PMMEntry *) 0;
	unsigned int fmem = 0;

	if ( (MemFlag & _PMMReady) == 0 )
	{
		LastError = PMMERRNotInit;
		return PMMADDRNOTVALID;
	}

	if ( FreeMem == (PMMEntry *) 0 )
	{
		LastError = PMMERRNoFMem;
		return PMMADDRNOTVALID;
	}
		
	for ( pFree = FreeMem; pFree != (PMMEntry *) 0; pFree = pFree->next )
	{
		fmem += pFree->length;

		if ( pWorst == (PMMEntry *) 0 )
			pWorst = pFree;
		else if ( pWorst->length < pFree->length )
			pWorst = pFree;

		if ( pFree->length == size ) 
		{
			pExact = pFree;
			break;
		} 

		pPrev = pFree;
	}

	if ( pExact == (PMMEntry *) 0 )	// Worst fit
	{
		if ( pWorst->length < size )
		{
			if ( fmem < size )
			{
				LastError = PMMERRNoFMem;
				return PMMADDRNOTVALID;
			} else {
				LastError = PMMERRFragMem;
				return PMMADDRNOTVALID;
			}
		}

		pNew = getFreeEntry ();

		pNew->start = pWorst->start;
		pNew->length = size;
		pNew->used = size;
		pWorst->length -= size;
		pWorst->start += size;
	}
	else if ( pExact->length == size )
	{
		if ( pPrev == (PMMEntry *) 0 )
		{
			FreeMem = pExact->next;
		}
		else
		{
			pPrev->next = pExact->next;
		}

		pNew = pExact;
		pNew->used = size;
	}

	if ( UsedMem == (PMMEntry *) 0 )
	{
		pNew->next = (PMMEntry *) 0;
		UsedMem = pNew;
	}
	else
	{
		for ( pUsed = UsedMem; pUsed->next != (PMMEntry *) 0 && pUsed->next->start < pNew->start; pUsed = pUsed->next );

		if ( pUsed->next == (PMMEntry *) 0 )
		{
			pUsed->next = pNew;
			pNew->next = (PMMEntry *) 0;
		}
		else
		{
			pNew->next = pUsed->next;
			pUsed->next = pNew;
		}
	}

	return pNew->start;
}

unsigned int PMM::alloc_at ( unsigned int addr, unsigned int size )
{
	PMMEntry * pFree = (PMMEntry *) 0, * pPrev = (PMMEntry *) 0, * pUsed = (PMMEntry *) 0;
	PMMEntry * pExact = (PMMEntry *) 0, * pAccept = (PMMEntry *) 0;
	PMMEntry * pNewAtStart = (PMMEntry *) 0, * pNewAtEnd = (PMMEntry *) 0, * pNew = (PMMEntry *) 0;
	unsigned int fmem = 0;

	if ( (MemFlag & _PMMReady) == 0 )
	{
		LastError = PMMERRNotInit;
		return PMMADDRNOTVALID;
	}

	if ( FreeMem == (PMMEntry *) 0 )
	{
		LastError = PMMERRNoFMem;
		return PMMADDRNOTVALID;
	}
		
	for ( pFree = FreeMem; pFree != (PMMEntry *) 0; pFree = pFree->next )
	{
		fmem += pFree->length;

		if ((pFree->start <= addr) && (pFree->start + pFree->length >= addr + size)) {			
			pAccept = pFree;
			if ( pAccept->length == size && pAccept->start == addr) 
				pExact = pAccept;
			break;
		}

		pPrev = pFree;
	}

	if ( pExact == (PMMEntry *) 0 )	
	{
		if ( pAccept == (PMMEntry *) 0 )
		{
			LastError = PMMERRNoFMem;
			return PMMADDRNOTVALID;
		}

		if ( pAccept->start != addr) {
			pNewAtStart = getFreeEntry ();

			pNewAtStart->start = pAccept->start;
			pNewAtStart->length = addr - pAccept->start;
			pNewAtStart->used = 0;
		}

		if (pAccept->start + pAccept->length != addr + size) {
			pNewAtEnd = getFreeEntry ();

			pNewAtEnd->start = addr + size;
			pNewAtEnd->length = pAccept->start + pAccept->length - addr - size;
			pNewAtEnd->used = 0;
		}

		pNew = pAccept;
		pNew->length = size;
		pNew->start = addr;
		pNew->used = size;

		if ( pNewAtStart != (PMMEntry *) 0 ) {
			if ( pPrev == (PMMEntry *) 0 )
				FreeMem = pNewAtStart;
			else
				pPrev->next = pNewAtStart;
			pPrev = pNewAtStart;
		}

		if ( pNewAtEnd != (PMMEntry *) 0 ) {
			if ( pPrev == (PMMEntry *) 0 )
				FreeMem = pNewAtEnd;
			else
				pPrev->next = pNewAtEnd;
			pPrev = pNewAtEnd;
		}

		// either PNewAtEnd or PNewAtStart is guaranteed to be defined here
        // so pPrev must be defined as well
		pPrev->next = pAccept->next;		
	}
	else if ( pExact->length == size )
	{
		if ( pPrev == (PMMEntry *) 0 )
		{
			FreeMem = pExact->next;
		}
		else
		{
			pPrev->next = pExact->next;
		}

		pNew = pExact;
		pNew->used = size;
	}

	if ( UsedMem == (PMMEntry *) 0 )
	{
		pNew->next = (PMMEntry *) 0;
		UsedMem = pNew;
	}
	else
	{
		for ( pUsed = UsedMem; pUsed->next != (PMMEntry *) 0 && pUsed->next->start < pNew->start; pUsed = pUsed->next );

		if ( pUsed->next == (PMMEntry *) 0 )
		{
			pUsed->next = pNew;
			pNew->next = (PMMEntry *) 0;
		}
		else
		{
			pNew->next = pUsed->next;
			pUsed->next = pNew;
		}
	}

	return pNew->start;
}

unsigned int PMM::modalloc ( unsigned int size, unsigned int module )
{
	PMMEntry * pFree = (PMMEntry *) 0;		// Search pointer for a free block
	PMMEntry * pPrev = (PMMEntry *) 0;		// Search pointer for a previous free block
	PMMEntry * pUsed = (PMMEntry *) 0;		// Search pointer for a previous used block
	PMMEntry * pExact = (PMMEntry *) 0;		// Pointer to the exact fit block
	PMMEntry * pWorst = (PMMEntry *) 0;		// Pointer to the worst fit block
	PMMEntry * pWPrev = (PMMEntry *) 0;		// Pointer to the previous free block
	PMMEntry * pNew = (PMMEntry *) 0;		// Pointer to the new block
	PMMEntry * pWaste = (PMMEntry *)0;

	unsigned int fmem = 0;

	if ( (MemFlag & _PMMReady) == 0 )		// Memory not initialized
	{
		LastError = PMMERRNotInit;
		return PMMADDRNOTVALID;
	}

	if ( FreeMem == (PMMEntry *) 0 )	// No free memory
	{
		LastError = PMMERRNoFMem;
		return PMMADDRNOTVALID;
	}
		
	for ( pFree = FreeMem; pFree != (PMMEntry *) 0; pFree = pFree->next )
	{
		fmem += pFree->length;

		if ( pWorst == (PMMEntry *) 0 )
		{								// Init the worst fit
			pWorst = pFree;
			pWPrev = pPrev;
		}
		else if ( pWorst->length < pFree->length )
		{								// Update the worst fit
			pWorst = pFree;
			pWPrev = pPrev;
		}

		if ( pFree->length == size && pFree->start % module == 0 ) 
		{								// Exact fit!!!
			pExact = pFree;
			break;
		} 

		pPrev = pFree;
	}

	if ( pExact == (PMMEntry *) 0 )		// Worst fit
	{
		if ( pWorst->length < size )	// Too small
		{					
			if ( fmem < size )
			{
				LastError = PMMERRNoFMem;	// Not enough free memory
				return PMMADDRNOTVALID;
			} else {
				LastError = PMMERRFragMem;	// Memory is too fragmented
				return PMMADDRNOTVALID;
			}
		}

		pNew = getFreeEntry ();				// Create a new block

		if ( pWorst->start % module == 0 )	// Perfect start point
		{
			pNew->start = pWorst->start;	// Resize blocks
			pNew->length = size;
			pNew->used = size;
			pWorst->length -= size;
			pWorst->start += size;
		}
		else if ( ( module - pWorst->start % module ) <=				// If the wasted space at the begining less then
			( ( pWorst->start + pWorst->length - size ) % module ) )	// wasted space at the end...
		{

			pNew->start = pWorst->start + module - pWorst->start % module;
			pNew->length = size;
			pNew->used = size;

			pWaste = getFreeEntry ();
			pWaste->start = pNew->start + pNew->length;
			pWaste->length = pWorst->length - (pNew->start - pWorst->start) - pNew->length;
			pWaste->next = pWorst->next;

			if ( !pWPrev )
				FreeMem = pWaste;
			else
				pWPrev->next = pWaste;

			pWorst->length -= (pNew->length + pWaste->length);
			pWorst->next = pWaste;
		}
		else
		{
			pWaste = getFreeEntry ();

			pNew->start = pWorst->start + pWorst->length - size - ( pWorst->start + pWorst->length - size ) % module;
			pNew->used = pNew->length = size;

			pWaste->start = pNew->start + pNew->length;
			pWaste->length = pWorst->start + pWorst->length - pNew->start - pNew->length;
			pWaste->used = 0;

			pWorst->length -= pNew->length + pWaste->length;

			pWaste->next = pWorst->next;
			pWorst->next = pWaste;
		}
	}
	else 
	{
		DDPASSERT ( pExact->length == size, "Math error. Result doesn't match.", PMMLIB )

		if ( !pPrev )
		{
			FreeMem = pExact->next;
		}
		else
		{
			pPrev->next = pExact->next;
		}

		pNew = pExact;
		pNew->used = size;
	}

	if ( UsedMem == (PMMEntry *) 0 )
	{
		pNew->next = (PMMEntry *) 0;
		UsedMem = pNew;
	}
	else
	{
		for ( pUsed = UsedMem; pUsed->next != (PMMEntry *) 0 && pUsed->next->start < pNew->start; pUsed = pUsed->next );

		if ( pUsed->next == (PMMEntry *) 0 )
		{
			pUsed->next = pNew;
			pNew->next = (PMMEntry *) 0;
		}
		else
		{
			pNew->next = pUsed->next;
			pUsed->next = pNew;
		}
	}

	return pNew->start;
}

unsigned int PMM::size ( unsigned int ptr )
{
	PMMEntry * pUsed = (PMMEntry *) 0, * pPrev = (PMMEntry *) 0;
	LastError = PMMERRNoError;
	
	if ( (MemFlag & _PMMReady) == 0 )
	{
		LastError = PMMERRNotInit;
		return 0;
	}

	if ( UsedMem == (PMMEntry *) 0 )
	{
		LastError = PMMERRNoBlock;
		return 0;
	}

	for ( pUsed = UsedMem; pUsed != (PMMEntry *) 0; pUsed = pUsed->next )
	{
#if _PMMFreeFlex		// If flexible free set
		if ( ptr >= pUsed->start && ptr < ( pUsed->start + pUsed->used ) )	// Memory block ends at (pUsed->used-1)
																			// {pUsed->used .. (pUsed->length-1)} is wasted memory.
#else
		if ( ptr == pUsed->start )
#endif
		{
// Here it is...
			return pUsed->used;
		}

		pPrev = pUsed;
	}

	LastError = PMMERRNoBlock;	// Well, no luck.
	return 0;
}

unsigned int PMM::GetStartAddress ( unsigned int ptr )
{
	PMMEntry * pUsed = (PMMEntry *) 0, * pPrev = (PMMEntry *) 0;
	LastError = PMMERRNoError;
	
	if ( (MemFlag&_PMMReady) == 0 )
	{
		LastError = PMMERRNotInit;
		return 0;
	}

	if ( UsedMem == (PMMEntry *) 0 )
	{
		LastError = PMMERRNoBlock;
		return 0;
	}

	for ( pUsed = UsedMem; pUsed != (PMMEntry *) 0; pUsed = pUsed->next )
	{
#if _PMMFreeFlex		// If flexible free set
		if ( ptr >= pUsed->start && ptr < ( pUsed->start + pUsed->used ) )	// Memory block ends at (pUsed->used-1)
																			// {pUsed->used .. (pUsed->length-1)} is wasted memory.
#else
		if ( ptr == pUsed->start )
#endif
		{
// Here it is...
			return pUsed->start;
		}

		pPrev = pUsed;
	}

	LastError = PMMERRNoBlock;	// Well, no luck.
	return 0;
}

void PMM::free ( unsigned int ptr )
{
	PMMEntry * pUsed = (PMMEntry *) 0, * pPrev = (PMMEntry *) 0, * pFree = (PMMEntry *) 0;
	LastError = PMMERRNoError;
	
	if ( (MemFlag & _PMMReady) == 0 )
	{
		LastError = PMMERRNotInit;
		return;
	}

	if ( UsedMem == (PMMEntry *) 0 )
	{
		LastError = PMMERRNoBlock;
		return;
	}

	for ( pUsed = UsedMem; pUsed != (PMMEntry *) 0; pUsed = pUsed->next )
	{
#if _PMMFreeFlex		// If flexible free set
		if ( ptr >= pUsed->start && ptr < ( pUsed->start + pUsed->used ) )	// Memory block ends at (pUsed->used-1)
																			// {pUsed->used .. (pUsed->length-1)} is wasted memory.
#else
		if ( ptr == pUsed->start )
#endif
		{
// Here it is...
			if ( pPrev == (PMMEntry *) 0 )
				UsedMem = pUsed->next;
			else
			{
				pPrev->next = pUsed->next;

				if ( pPrev->start + pPrev->length == pUsed->start && pPrev->used < pPrev->length )
				{		// if previous used block have waste and connected to the block is about to be freed, free that block's waste either.
					pUsed->length += pPrev->length - pPrev->used;
					pUsed->start -= pPrev->length - pPrev->used;
					pPrev->length = pPrev->used;
				}
			}
				
			pUsed->used = 0;		// Vital! Set used field to 0 when releazing the block.

			if ( FreeMem == (PMMEntry *) 0 )				// The next several pages question is "where to put this crap?"
			{												// ------------------------------------------------------------
				FreeMem = pUsed;							// While seeking the answer, one should keep in mind, that
				pUsed->next = (PMMEntry *) 0;				// "Block to be freed" should be put at exact address place and merged
			}												// with near by blocks if apropriate.
			else 
			{
				if ( FreeMem->start > pUsed->start ) 
				{
					if ( pUsed->start + pUsed->length == FreeMem->start )
					{
						FreeMem->start = pUsed->start;
						FreeMem->length += pUsed->length;
						freeEntry ( pUsed );
					}
					else
					{
						pUsed->next = FreeMem;
						FreeMem = pUsed;
					}
				}
				else
				{
					for ( pFree = FreeMem; pFree->next != (PMMEntry *) 0 && pFree->next->start < pUsed->start; pFree = pFree->next );

					if ( pFree->next == (PMMEntry *) 0 )
					{
						if ( pFree->start + pFree->length == pUsed->start )
						{
							pFree->length += pUsed->length;
							freeEntry ( pUsed );
						}
						else
						{
							pFree->next = pUsed;
							pUsed->next = (PMMEntry *) 0;
						}
					}
					else
					{
						if ( pFree->start + pFree->length == pUsed->start )
						{
							if ( pUsed->start + pUsed->length == pFree->next->start )
							{
								pFree->length += pUsed->length + pFree->next->length;
								freeEntry ( pUsed );
								pUsed = pFree->next;
								pFree->next = pUsed->next;
								freeEntry ( pUsed );
							}
							else
							{
								pFree->length += pUsed->length;
								freeEntry ( pUsed );
	
							}
						}
						else
						{
							pUsed->next = pFree->next;
							pFree->next = pUsed;
							pFree = pUsed->next;
	
							if ( pUsed->start + pUsed->length == pFree->start )
							{
								pUsed->length += pFree->length;
								pUsed->next = pFree->next;
								freeEntry ( pFree );
							}
						}
					}
				}
			}

			return; // Hallelujah!!!
		}

		pPrev = pUsed;
	}

	LastError = PMMERRNoBlock;	// Well, no luck.
	return;
}


void PMM::dump ( unsigned int start, unsigned int size, PMMDump * dump )
{
	unsigned int i = 0;
	PMMEntry * pUsed = UsedMem, * pFree = FreeMem, * pAdd = (PMMEntry *) 0;
	bool isUsed;

	LastError = PMMERRNoError;

	if ( (MemFlag & _PMMReady) == 0 )
	{
		LastError = PMMERRNotInit;
		return;
	}

	do {
		if ( pUsed == (PMMEntry *) 0 )
		{
			pAdd = pFree;
			isUsed = false;
			pFree = pFree->next;
		}
		else if ( pFree == (PMMEntry *) 0 )
		{
			pAdd = pUsed;
			isUsed = true;
			pUsed = pUsed->next;
		}
		else if ( pUsed->start < pFree->start )
		{
			pAdd = pUsed;
			isUsed = true;
			pUsed = pUsed->next;
		}
		else
		{
			pAdd = pFree;
			isUsed = false;
			pFree = pFree->next;
		}

		if ( i >= start )
		{
			dump[i-start].length = pAdd->length;
			dump[i-start].start = pAdd->start;
			dump[i-start].used = (isUsed)?pAdd->used:0;
		}

		i++;

		if ( i >= start + size )
			return;

	} while ( pUsed != (PMMEntry *) 0 || pFree != (PMMEntry *) 0 );

	for ( ; i < start + size; i++ )
	{
		dump[i-start].length = 0;
		dump[i-start].used = 0;
		dump[i-start].start = PMMADDRNOTVALID;
	}

	return;
}


bool PMM::is_mem_free_at(unsigned int addr, unsigned int size) // is area available at this "addr" for this "size"
{
    PMMEntry * pFree = (PMMEntry *) 0;

    if ( (MemFlag & _PMMReady) == 0 )
    {
	LastError = PMMERRNotInit;
	return PMMADDRNOTVALID;
    }

    if ( FreeMem == (PMMEntry *) 0 )
    {
	LastError = PMMERRNoFMem;
	return PMMADDRNOTVALID;
    }
		
    for ( pFree = FreeMem; pFree != (PMMEntry *) 0; pFree = pFree->next )
    {
	if ((pFree->start <= addr) && (pFree->start + pFree->length >= addr + size)) {	
	    return true;		
	}
	else {
	    return false;
	}
    }
    return false;
}

unsigned int PMM::find_free_mem_at_or_beyound (unsigned int addr, unsigned int size, unsigned int module) // find free area by module
{

    PMMEntry * pFree = (PMMEntry *) 0;	

    if ( (MemFlag & _PMMReady) == 0 )		// Memory not initialized
    {
	LastError = PMMERRNotInit;
	return PMMADDRNOTVALID;
    }

    if ( FreeMem == (PMMEntry *) 0 )	// No free memory
    {
	LastError = PMMERRNoFMem;
	return PMMADDRNOTVALID;
    }

    unsigned int mod_addr = addr;
    if(addr % module) {
	addr += (module - (addr % module));
    }
		
    for ( pFree = FreeMem; pFree != (PMMEntry *) 0; pFree = pFree->next )
    {
	if (pFree->start <= mod_addr) {
	    if(pFree->start + pFree->length >= mod_addr + size) {	
		return mod_addr;		
	    }
	}
	else {
	    unsigned int mod_start = pFree->start;
	    if(pFree->start % module) {
		mod_start += (module - (pFree->start % module));
	    }
	    if((pFree->length - (mod_start - pFree->start)) >= size) {
		return mod_start;
	    }
	}
    }
    return PMMADDRNOTVALID;
}
