//
// Copyright (C) Trillium A Division of LTX 1998
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: ShmptrNamePool.hxx
// Created: Jan 29, 1998
// Description:  Moved from ShmptrSArray
//


#ifndef SHMPTRNAMEPOOL_HXX
#define SHMPTRNAMEPOOL_HXX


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

#endif





/* ***************************************************************************** */

/* ***************************************************************************** */
/* This class is a compressed name pool. It keeps an array of strings in a contiguous
   memory with an array of indexes that keep the byte offset from the beggining of
   the name pool to the start of the string of that index. This is done to create
   arrays of names that can directly be cached to file and back. */

class ShmptrNamePool {
    public:
	ShmptrNamePool ();
	ShmptrNamePool (const char *name_pool, const int *idx_ary, int ary_size,
			const ev_ShmDebugInfo&);
	void Initialize (const char *name_pool, const int *idx_ary, int ary_size,
			const ev_ShmDebugInfo&);
	~ShmptrNamePool ();

	const char *GetName (int which) const;

	/* will also add name at this position if empty */
	void Rename (int which, const char *name, const ev_ShmDebugInfo&);

	/* returns index into array */
	int AddName (const char *name, const ev_ShmDebugInfo&);

	void DeleteName (int which);

	/* will skootch and insert name */
	int InsertName (int where, const char *name, const ev_ShmDebugInfo&);

	void SqueezeName (int where);			/* will delete name and squeeze index */

	int FindName (const char *name, int instance = 0) const;	/* will return index of nth (instance) match of name */
	int NumNames () const;
	int NumIndexAllocated() const;
	const int *GetIndexArray () const;
	const char *GetNameArray () const;
	int LastByte() const;
  	void EnableCache ();
  	void DisableCache ();

	bool ValidIndex (int which) const;

#if !defined(STAND_ALONE)
	void Zap();					/* delete all names and reclaim shared memory */
#endif // !defined(STAND_ALONE)
    private:
	int NumIx;				/* Number of valid indexes */
	int AllocIx;				/* Number of words allocated in Indexes array */
	int AllocNames;					/* Number of bytes allocated in Names array */
	int NextName;					/* byte offset of next available string */
	shmptr Names;				/* Name pool array of strings (stored in shared memory) */
	shmptr Indexes;				/* Array of indexes into name pool pointing at each string */
        bool cache_enabled;				/* cache enabled flag to turn cache on */
	int * CachedIndexes;				/* cache copy of Index array */
	char * CachedNames;				/* cache copy of Names array */
  
	int *GetIArray () const;
	char *GetNArray () const;
	int AddNameToPool (const char *name, const ev_ShmDebugInfo&);
	void Irealloc (int, const ev_ShmDebugInfo&);
	void Nrealloc (int, const ev_ShmDebugInfo&);
	void Init (const char *name_pool, const int *idx_ary, int ary_size,
		   const ev_ShmDebugInfo&);
};
inline bool ShmptrNamePool::ValidIndex (int which) const	{ return ((which >= 0) && (which < NumIx)); };
inline int ShmptrNamePool:: NumNames () const 			{ return NumIx; };
inline int ShmptrNamePool:: NumIndexAllocated () const 		{ return AllocIx; };
inline int ShmptrNamePool:: LastByte () const 			{ return NextName; };



// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif

