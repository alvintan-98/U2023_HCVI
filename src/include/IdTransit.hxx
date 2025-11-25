#ifndef ID_TRANSIT_HXX
#define ID_TRANSIT_HXX

#if defined(STAND_ALONE)

// The StandAlonePrimitives.hxx file defines classes that are used
// to replace the classes in the else pared of STAND_ALONE if.
// This will  make the object work in virtual memory.
#ifndef STANDALONEPRIMITIVES_HXX
#include <SAPatCompile/StandAlonePrimitives.hxx>
#endif

#else
// The object is to be build for use in shared memory

#include <Shmptr.hxx>

#include <ShmptrArray.hxx>

#endif // defined(STAND_ALONE)




/************************************************************************
	structure to keep track of the size of the shared memory allocated
 ************************************************************************/
struct IdTransitHdr {
	int	alloc_num; //total number of IdTransitCount Cell allocated
	int	used_num;  //total number of IdTransitCount Cell actually in use
};

struct IdTransitCell {
	int	to_id; //to id transition
	int	usage;	//number of such transitions
};

#if !defined(STAND_ALONE)

/************************************************************************
	this class behaves like a shmptr_1d_array using a shmptr,
	the IdTransitHdr structure is inserted as the first field in the
	shared memory to keep track of the need to resize, and the rest
	of the contigious memory are where the data are stored.  as a 
	result, the operator[] always skip over the header information.
 ************************************************************************/
class EV_IdTransitArray : public shmptr {
private:

  // diana, 3/2005, a note about tracking debug info for this array:
  //
  // Ideally this array's constructor would have a ev_ShmDebugInfo argument and a
  // GetDebugInfo function that would be called whenever it reallocates itself.
  // The constructor would store the debug info in the debug info table, and
  // GetDebugInfo would look it up when it was needed. In this way, this array's
  // allocations could be tracked in a general way as for other shmem arrays.
  // But the EV_IdTransitTbl contains an ShmptrArray which is used to hold
  // a list of shmptrs to these EV_IdTransitArray. These EV_IdTransitArray are never
  // new'd or constructed - the shmptr in the ShmptrArray are simply cast to an
  // EV_IdTransitArray. Since the EV_IdTransitTbl is the only user of this class anyway
  // just decided to simply limit the allocation information for this class to itself.
  //

	void Sort(IdTransitCell *cells, int num_cells);
	int Match(int lwid, IdTransitCell *cells, int num_cells);

public:
	EV_IdTransitArray();
	~EV_IdTransitArray() {}

	int GetSize() const;
	void PreSize(int index);
	void PreSizeExact(int index);
	int &operator [](int lwid);
	IdTransitCell *GetArray() const;
	void DebugDump(FILE *fout=stderr, int indent=0) const;
};


inline
void
EV_IdTransitArray::PreSize(int index)
{
	(void)(*this)[index];
}


struct EV_IdTransitTblCacheData {
  EV_IdTransitArray* cached_transit_arrays;
  int                size;
};


class EV_IdTransitTbl : public BaseSharedObject {
public:
	EV_IdTransitTbl(int step=4, int start=4) ; 
	~EV_IdTransitTbl() { RemoveMemory(); }

        int  GetSize();
        void PreSize(int size);
        void PreSizeExact(int size);
        int  LargestDefined();
	void Deallocate();
        void RemoveMemory();
	EV_IdTransitArray *GetIdTransitArrays() const;
	EV_IdTransitArray &operator[](int index);
	void DebugDump(FILE *fout=stderr, int indent=0) const;

        //-------------------------------------------------------------------
        // Enable virtual memory caching of the transit array list. This is
        // only done during pattern compile. This function creates the initial
        // virtual memory cache.
        //-------------------------------------------------------------------
        void EnableCache();

        //-------------------------------------------------------------------
        // Deletes virtual memory cache for the transit array list. This is
        // only done during pattern compile.
        //-------------------------------------------------------------------
        void DisableCache();


private:
  ShmptrArray List;
  EV_IdTransitTblCacheData* CachedData;

  //-------------------------------------------------------------------
  // Updates the cached virtual memory array.
  //-------------------------------------------------------------------
  void UpdateCache();

  //-------------------------------------------------------------------
  // Returns a referenece to the TransitionArray object for the specified
  // id by reading the shared memory List object (Also updates the virtual
  // memory cache if caching is enabled)
  //-------------------------------------------------------------------
  EV_IdTransitArray& GetTransitionArraySM(int id);


};

inline
EV_IdTransitArray &
EV_IdTransitTbl::operator[](int index)
{
    return (CachedData && index < CachedData->size)? CachedData->cached_transit_arrays[index] : GetTransitionArraySM(index); 
}

inline
void EV_IdTransitTbl::PreSize(int size)
{
  List.PreSize(size);
}

inline
void EV_IdTransitTbl::PreSizeExact(int size)
{
  List.PreSizeExact(size);
}


inline
int EV_IdTransitTbl::LargestDefined()
{
  return List.LargestDefined();
}

inline
int EV_IdTransitTbl::GetSize()
{
  return List.GetSize();
}



#else  // stand alone compiler

//=================================================================================
//  SAC_IdTransitTbl - this class is used by the Stand Alone pattern compiler
//  to store cell to cell transisions for the pattern object. This class is
//  used instead of IdTransitTbl because it is faster (but takes more memory which
//  is OK since the Stand Alone compiler runs in virtual memory). It does not
//  Implement all the methods of IdTransitTbl, just the ones needed for pattern
//  compile.
//=================================================================================
class SAC_IdTransitTbl: public VInt2dArray{
public:
  // -------------------------------------------------------------------
  // -------------------------------------------------------------------
  SAC_IdTransitTbl(int step=4, int start=4);

  // -------------------------------------------------------------------
  // -------------------------------------------------------------------
  ~SAC_IdTransitTbl();
  
  // -------------------------------------------------------------------
  // Overload [] operator, so it will create all the to arrays when the
  // from array grows.
  // -------------------------------------------------------------------
  VIntArray& operator[] (int from_index);

  // -------------------------------------------------------------------
  // Increments the usage count for transistion from->to by 1
  // -------------------------------------------------------------------
  void IncrementUsage(int from, int to, int inc);
  
  //-------------------------------------------------------------------	
  // EnableCache is defined to make this class have the same methods
  // as the IdTranistTbl class. It does nothing here because the data
  // is always cached.
  //-------------------------------------------------------------------
  void EnableCache() {}
  
  //-------------------------------------------------------------------
  // DisableCache is defined to make this class have the same methods
  // as the IdTranistTbl class. It does nothing here because the data
  // is always cached.
  //-------------------------------------------------------------------
  void DisableCache() {}
  
  //-------------------------------------------------------------------
  // DisableCache is defined to make this class have the same methods
  // as the IdTranistTbl class. It does nothing here because it is not
  // used for pattern compile.
  //-------------------------------------------------------------------
  void Deallocate() {}

  //-------------------------------------------------------------------
  // DebugDump is defined to make this class have the same methods
  // as the IdTranistTbl class. It does nothing here because it is not
  // used for pattern compile.
  //-------------------------------------------------------------------
  void DebugDump(FILE *, int) const {}
  

private:
  int** Transitions;
  int*  NumToTransitions;
  int   NumFromTransitions;

  //-------------------------------------------------------------------
  // Updates the cached virtual memory array.
  //-------------------------------------------------------------------
  void UpdateCache();
  
  
  
};


#endif // defined(STAND_ALONE)

#endif








