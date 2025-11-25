#ifndef PACK_INT_2D_ARRAY_HXX
#define PACK_INT_2D_ARRAY_HXX


// This use to be in Int2dArray which has been replaced by PrimitiveArrays.hxx
// So put this in its own file -- diana

#include <BaseSharedObject.hxx>
#include <Shmptr.hxx>

/*-------------------------------------------
	Class PackInt2dArray
  -------------------------------------------*/

/* The PackInt2dArray class is used for data structures that tend to be long on the first axis
and short on the second axis. Because of the nature of our shared memory implementation, the
normal Int2dArray carries a significant overhead just to deal with the pointers. At the time
of this comment, the shmptr is 12 bytes, the IntArray (first axis) is 24 bytes, and the shared
memory info at the head of each allocated shared memory space is 16 bytes. This means that
each index of the first axis is adding 40 bytes of overhead. For some of the PWT data structures,
that is more than double the space that we are attempting to store on the second axis. So the
PackInt2dArray does the same functions with a touch over four bytes of overhead per index on the
first axis. But the reallocation of one of the axis' on this class is much slower than the 
normal Int2dArray or Int2dArray, so only use this when memory usage is your dominate issue. 
Also, this class does not automatically allocate the second axis as does the Int2dArray. You
will need to use the SetSize (int, int) and GetSize (int) methods to protect yourself. */

struct evp_DataLoc {
    unsigned int Valid  : 1;
    unsigned32 Offset   : 31;
};

class PackInt2dArray : public BaseSharedObject {
    private:
	shmptr Data;
	shmptr Locs;
	int DefValue;
	int StepValue;
	int DataSize;
	int LocSize;

	PackInt2dArray(const PackInt2dArray &);

	void Resize (int, int);
	void ResizeRow (int, int, boolean fill_in = TRUE);
	void ResizeComplex (int *, int);
    public:
	PackInt2dArray (const ev_ShmDebugInfo &, int default_value = 0, int a_step_size = 1,
		    int a_start_size = 0, int b_step_size = 1, int b_start_size = 0);
	PackInt2dArray(const PackInt2dArray &array, const ev_ShmDebugInfo &);
		
	~PackInt2dArray ();		/* The user is responsible for free()ing whatever
					   s/he puts in the array! */

	int *operator[] (int index);	/* This is the normal way a user uses this class.
					Using this[a][b] acts as a 2d array lookup and returns
					what IntArray::operator[] does. */

	const int *operator[] (int index) const;	// this is the const version nothing in the class is modified
							// no resize, no pre-allocation.

	int GetSize () const;
	int GetSize (int index) const;

	int LargestDefined() const;	/* Returns the index of the largest used member of the array */
	int LargestDefined(int) const;	/* Returns the index of the largest used member on second axis */
	int LongestRow() const;		/* Finds the longest row and returns its largest index (which is size -1 ). */

	void PreSize(int, int);		/* allocate space on both axis' */
	void SetSize(int, int, boolean fill_in = TRUE);	/* allocate space on second axis of identfied row */
	void SetSizes(int *, int);	/* allocates according to an array of sizes passed in. */

	void Skootch(int);		/* Move everything above it up one. */
	void Zap();	 /* Wipe out all contents and free all memory. */
	int *GetArray (int) const;	/* Get the array at the second axis */

	int *GetAllData (int &size);		/* Get a pointer to the raw data */
	evp_DataLoc *GetLocs (int &size);	/* Get a pointer to the raw indexing */

	int GetDefault () const		{ return DefValue; }
};				       /* Class PackInt2dArray */

class PackWord2dArray : public BaseSharedObject {
    private:
	PackInt2dArray Arr;

	PackWord2dArray(const PackInt2dArray &);
    public:
	PackWord2dArray (const ev_ShmDebugInfo &, int16 default_value = 0, int a_step_size = 1,
		    int a_start_size = 0, int b_step_size = 1, int b_start_size = 0);
	PackWord2dArray(const PackWord2dArray &array, const ev_ShmDebugInfo &);
	~PackWord2dArray ();

	int16 *operator[] (int index) 		{ return (int16 *) Arr[index]; }
	const int16 *operator[] (int index) const
						{ return (const int16 *) Arr[index]; }

	int GetSize () const			{ return Arr.GetSize (); }
	int GetSize (int index) const		{ return Arr.GetSize (index) << 1; }

	int LargestDefined() const		{ return Arr.LargestDefined (); }
	int LargestDefined(int) const;
	int LongestRow() const			{ return Arr.LongestRow () << 1; }

	void PreSize(int nrows, int ncols)	{ Arr.PreSize (nrows, (ncols + 1) >> 1); }
	void SetSize(int nrows, int ncols, boolean fill_in = TRUE)
						{ Arr.SetSize (nrows, (ncols + 1) >> 1, fill_in); }
	void SetSizes(int *, int);
	void Squeeze(int, int);
	void Skootch(int index)			{ Arr.Skootch (index); }
	void Skootch(int, int);
	void Zap()				{ Arr.Zap (); }
	int16 *GetArray (int index) const	{ return (int16 *) Arr.GetArray (index); }

	int16 *GetAllData (int &size);
	evp_DataLoc *GetLocs (int &size)	{ return Arr.GetLocs (size); }
};				       /* Class PackInt2dArray */

#endif

