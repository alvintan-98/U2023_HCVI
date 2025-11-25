#include <IdTransit.hxx>
#include <string.h>

#if !defined(STAND_ALONE)

/* ***************************************************************************** */
/* EV_IdTransitArray class */
/* ***************************************************************************** */

extern "C"
{
   static int
   EV_IdCompare(const void *ref, const void *to)
   {
	IdTransitCell *ref_cell = (IdTransitCell*)ref;
	IdTransitCell *to_cell = (IdTransitCell*)to;

	return (ref_cell->to_id - to_cell->to_id);
   }
}

/* ***************************************************************************** */

EV_IdTransitArray::EV_IdTransitArray()
{
}

#define USAGES_REALLOC_STEP 8
int &
EV_IdTransitArray::operator[](int id)
{
	char 		*mem = NULL;
	IdTransitHdr 	*acct = NULL;
	IdTransitCell	*cells = NULL;
	int		 malloc_size = 0;
	int 		 index = 0;

	if ((mem = (char*)dref()) != NULL) {
		acct=(IdTransitHdr*)mem;

	
		cells = (IdTransitCell*)(mem+sizeof(IdTransitHdr)); 
		if ((index = Match(id, cells, acct->used_num)) == -1) {
		    // found check to see if we need to resize
		    if (acct->used_num == acct->alloc_num) {
			int old_alloc_num = acct->alloc_num;
			acct->alloc_num += USAGES_REALLOC_STEP;
			malloc_size = sizeof(IdTransitHdr) + acct->alloc_num * sizeof(IdTransitCell);
			realloc(malloc_size, BASE_SHMINFO);
			
			mem=(char*)dref();
			acct=(IdTransitHdr*)mem;
			cells = (IdTransitCell*)(mem+sizeof(IdTransitHdr)); 
			memset((char*)&cells[old_alloc_num], (char)0x0, USAGES_REALLOC_STEP * sizeof(IdTransitCell));
		    }

		    index = acct->used_num;
		    cells[index].to_id = id;
		    acct->used_num++;
		    if (id < cells[index-1].to_id) {
			Sort(cells, acct->used_num);
			index = Match(id, cells, acct->used_num); 
		    }
		}
	} else {
		malloc_size = sizeof(IdTransitHdr) + USAGES_REALLOC_STEP * sizeof(IdTransitCell);
		malloc(malloc_size, BASE_SHMINFO);

		mem=(char*)dref();
		acct=(IdTransitHdr*)mem;
		acct->alloc_num = USAGES_REALLOC_STEP;
		acct->used_num = 1;
		cells = (IdTransitCell*)(mem+sizeof(IdTransitHdr)); 
		memset((char*)cells, (char)0x0, acct->alloc_num * sizeof(IdTransitCell));
		cells[index].to_id = id;
	}

	return cells[index].usage;
}

/* ***************************************************************************** */
// PreSize the array to the exact number of to ids.
void 
EV_IdTransitArray::PreSizeExact(int index)
{
  char 		*mem = NULL;
  IdTransitHdr 	*acct = NULL;
  IdTransitCell	*cells =NULL;
  int		 malloc_size = 0;

  if ((mem = (char*)dref()) != NULL) 
    {
      // resize an existing array
      acct=(IdTransitHdr*)mem;

      // check to see if the array needs to be resized
      if (index+1 > acct->alloc_num) 
	{
	  int old_alloc_num = acct->alloc_num;
	  acct->alloc_num  = index+1;
	  malloc_size = sizeof(IdTransitHdr) + acct->alloc_num * sizeof(IdTransitCell);
	  realloc(malloc_size, BASE_SHMINFO);
	  
	  mem=(char*)dref();
	  acct=(IdTransitHdr*)mem;
	  cells = (IdTransitCell*)(mem+sizeof(IdTransitHdr)); 
	  memset((char*)&cells[old_alloc_num], (char)0x0, (acct->alloc_num - old_alloc_num)* sizeof(IdTransitCell));
	}
    }
  else
    {
      // create a new array with the specified size
      int size = index +1;
      malloc_size = sizeof(IdTransitHdr) + size * sizeof(IdTransitCell);
      malloc(malloc_size, BASE_SHMINFO);
      
      mem=(char*)dref();
      acct=(IdTransitHdr*)mem;
      acct->alloc_num = size;
      acct->used_num = 0;
      cells = (IdTransitCell*)(mem+sizeof(IdTransitHdr)); 
      memset((char*)cells, (char)0x0, acct->alloc_num * sizeof(IdTransitCell));
    }
}

/* ***************************************************************************** */

IdTransitCell *
EV_IdTransitArray::GetArray() const
{
	char 	*mem = NULL;

	if ((mem = (char*)dref()) == NULL)
		return NULL;

	return ((IdTransitCell*)(mem+sizeof(IdTransitHdr))); 
}

/* ***************************************************************************** */

int 
EV_IdTransitArray::GetSize() const
{
	IdTransitHdr *acct = NULL;

	if ((acct = (IdTransitHdr*)dref()) == NULL)
		return 0;

	return acct->used_num;
}

/* ***************************************************************************** */

void
EV_IdTransitArray::Sort(IdTransitCell *cells, int num_cells)
{
	qsort((char*)cells, num_cells, sizeof(IdTransitCell), EV_IdCompare);
}

/* ***************************************************************************** */

int
EV_IdTransitArray::Match(int id, IdTransitCell *cells, int num_cells)
{
	int match_id = -1;
	if (num_cells <= 0)
		return match_id;

	IdTransitCell cell;
	cell.to_id = id;
	cell.usage = 0;
	
	if (num_cells > 1)
	  {
	    void *pntr = bsearch((char *)&cell, (char *)cells, num_cells, sizeof(IdTransitCell), EV_IdCompare);
	    if (pntr != NULL)
	      match_id = ((char *)pntr - (char *)cells) / sizeof(IdTransitCell);
	  }
	else
	  if (cells[0].to_id == id)
	    return 0;

	return match_id;
}

/* ***************************************************************************** */

void
EV_IdTransitArray::DebugDump(FILE *fout, int indent) const
{
	int num_cells = GetSize();
	IdTransitCell *cells = GetArray();

	for (int ii = 0; ii < num_cells; ii++) {
		fprintf(fout, "%sto Id %d with %d usages.\n", EV_NS(ev_Indent(indent)), cells[ii].to_id, cells[ii].usage);
	}
}


/* ***************************************************************************** */
/* EV_IdTransitTbl class */
/* ***************************************************************************** */

EV_IdTransitTbl::EV_IdTransitTbl(int step, int start)
   : BaseSharedObject(),
     List(BASE_SHARED_SHMINFO, step, start),
     CachedData(NULL)
{} //EV_IdTransitTbl::EV_IdTransitTbl */


void
EV_IdTransitTbl::Deallocate()
{
	shmptr *ptrs= List.GetArray();
	int size = List.LargestDefined() + 1;

	for (int ii = 0; ii < size; ii++) {
		if (!ptrs[ii].IsNull()) {
			ptrs[ii].free();
			ptrs[ii].Zap();
		}
	}
}

/* ***************************************************************************** */
/* EV_IdTransitTbl class */
/* ***************************************************************************** */
void
EV_IdTransitTbl::RemoveMemory()
{
	Deallocate();
	List.Zap();
        DisableCache();
}

EV_IdTransitArray *
EV_IdTransitTbl::GetIdTransitArrays() const
{
	return (EV_IdTransitArray*)List.GetArray();
}

//-------------------------------------------------------------------
// Updates the contens of the virtual memory cache by reading the
// contents of the shared memory object.
//-------------------------------------------------------------------
void EV_IdTransitTbl::
UpdateCache()
{
  if (CachedData != NULL)
    {
      CachedData->cached_transit_arrays = (EV_IdTransitArray*)List.GetArray();
      CachedData->size = List.GetSize();
    }
}

//-------------------------------------------------------------------
// Enable virtual memory caching of the transit array list. This is
// only done during pattern compile. This function creates the initial
// virtual memory cache.
//-------------------------------------------------------------------
void EV_IdTransitTbl::
EnableCache()
{
   if( CachedData ) delete CachedData;
  CachedData = new EV_IdTransitTblCacheData;
  UpdateCache();
}

//-------------------------------------------------------------------
// Deletes virtual memory cache for the transit array list. This is
// only done during pattern compile.
//-------------------------------------------------------------------
void EV_IdTransitTbl::
DisableCache()
{
  if (CachedData != NULL)
    delete CachedData;
  CachedData = NULL;
}

//-------------------------------------------------------------------
//-------------------------------------------------------------------
EV_IdTransitArray& EV_IdTransitTbl::
GetTransitionArraySM(int id)
{
  EV_IdTransitArray& transit_array = *(EV_IdTransitArray*)& List.operator[](id);
  if (CachedData != NULL)
    UpdateCache();

  return transit_array;
}




/* ***************************************************************************** */

void
EV_IdTransitTbl::DebugDump(FILE *fout, int indent) const
{
	int num_arys = List.LargestDefined() + 1;
	EV_IdTransitArray *arys = GetIdTransitArrays();
	int num_elements=0;
	int ii = 0;
	for (ii = 0; ii < num_arys; ii++) {
		if (!arys[ii].IsNull()) {
			num_elements++;
		}
	}
	fprintf(fout, "%sIdTransitTbl has %d elements\n", EV_NS(ev_Indent(indent)), num_elements);

	for (ii = 0; ii < num_arys; ii++) {
		if (!arys[ii].IsNull()) {
			fprintf(fout, "%sTransition from Id %d\n", EV_NS(ev_Indent(indent+1)), ii);
			arys[ii].DebugDump(fout, indent+1);
		}
	}
}

#else
//=================================================================================
//  SAC_IdTransitTbl - this class is used by the Stand Alone pattern compiler
//  to store cell to cell transisions for the pattern object. This class is
//  used instead of IdTransitTbl because it is faster (but takes more memory which
//  is OK since the Stand Alone compiler runs in virtual memory). It does not
//  Implement all the methods of IdTransitTbl, just the ones needed for pattern
//  compile.
//=================================================================================
// -------------------------------------------------------------------
// -------------------------------------------------------------------
SAC_IdTransitTbl::
SAC_IdTransitTbl(int stepsize, int startsize):
  VInt2dArray(BASE_SHMINFO, 0, stepsize, startsize, stepsize, startsize),
  Transitions(NULL), 
  NumToTransitions(NULL), 
  NumFromTransitions(0)
  
{

  // cache all the transition arrays in virtual memory pointers to speed up
  // the adding or removing of a transition.
  NumFromTransitions = GetSize();
  Transitions = new int*[NumFromTransitions];
  memset (Transitions, 0, NumFromTransitions*sizeof(int*));
  NumToTransitions = new int[NumFromTransitions];
  memset (NumToTransitions, 0, NumFromTransitions*sizeof(int));
  for (int from_index = 0; from_index < NumFromTransitions; from_index++)
    {
      VIntArray& to_array = VInt2dArray::operator[](from_index);
      int numto = to_array.GetSize();
      Transitions[from_index] = to_array.GetArray();
      NumToTransitions[from_index] = numto;
    }
}

// -------------------------------------------------------------------
// -------------------------------------------------------------------
SAC_IdTransitTbl::
~SAC_IdTransitTbl()
{
  if (Transitions != NULL)
    {
      delete[] Transitions;
      delete[] NumToTransitions;
    }
  Transitions = NULL;
  NumToTransitions = NULL;
}
  
// -------------------------------------------------------------------
// Operator[]
// -------------------------------------------------------------------
VIntArray & SAC_IdTransitTbl::
operator[] (int from_index) 
{
  int old_size = GetSize();
  VIntArray& new_array = VInt2dArray::operator[](from_index);
  int new_size = GetSize();

  // make sure all the new locations have arrays created for them.
  for (int index = old_size; index < new_size; index++)
    VIntArray& temp =  VInt2dArray::operator[](index);

  return new_array;
}

  
// -------------------------------------------------------------------
// Increments the usage count for transistion from->to by 1
// -------------------------------------------------------------------
void SAC_IdTransitTbl::
IncrementUsage(int from_index, int to_index, int inc)
  
{
  if (from_index < NumFromTransitions && to_index < NumToTransitions[from_index])
    Transitions[from_index][to_index] += inc;
  else
    {
      // expand the array and update the cache data
      VIntArray& to_array = operator[](from_index);
      to_array[to_index] += inc;
      if (GetSize() > NumFromTransitions)
	// the from dimension has grown
	UpdateCache();
      else
	{
	  // update cace, only the to dimension has grown
	  Transitions[from_index] = to_array.GetArray();
	  NumToTransitions[from_index] = to_array.GetSize();
	}
    }
}

  
  
  
//-------------------------------------------------------------------
// Updates the cached virtual memory array.
//-------------------------------------------------------------------
void SAC_IdTransitTbl::
UpdateCache()
  
{
  int new_NumFromTransitions = GetSize();
  int** new_trans = new int*[new_NumFromTransitions];
  int* new_NumToTransitions = new int[new_NumFromTransitions];
  memcpy(new_trans, Transitions, NumFromTransitions*sizeof(int*));
  memcpy(new_NumToTransitions, NumToTransitions, NumFromTransitions*sizeof(int));
  
  for (int from_index = NumFromTransitions; from_index < new_NumFromTransitions; from_index++)
    {
      VIntArray& to_array = VInt2dArray::operator[](from_index);
      int numto = to_array.GetSize();
      new_trans[from_index] = to_array.GetArray();
      new_NumToTransitions[from_index] = numto;
    }
  
  delete[] Transitions;
  delete[] NumToTransitions;

  Transitions = new_trans;
  NumToTransitions = new_NumToTransitions;
  NumFromTransitions = new_NumFromTransitions;
}
  
  



#endif //  defined(STAND_ALONE)

