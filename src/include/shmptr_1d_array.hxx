#ifndef SHMPTR_1D_ARRAY_HXX
#define SHMPTR_1D_ARRAY_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: Shmptr1dArray - class for an array of shmptrs. The
		array resizes as necessary.

	Created: Don Organ - December 13, 1989

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:

 ***************************************************************************/

#include <stdio.h>
#include <Shmptr.hxx>
#include <primitives.h>
#include <shmem_struct.h>
#include <BaseSharedObject.hxx>


/*-------------------------------------------
	Class Shmptr_1D_Array
  -------------------------------------------*/
 /* This class provides a list of shmptrs of arbitrary length. The list
	is expanded as necessary. (This is useful for variable length lists
	that may grow at run-time). When list is extended, new entries
	are initialized to SHMNULL. */

class Shmptr1dArray : public BaseSharedObject {
    private:
	shmptr list_ptr;	/* Pointer to the list - may be SHMNULL if list is empty. */
	int list_length;	/* Number of elements of the list. */
	int StepSize;		/* Size to add on to end of array for a resize operation */

	void Resize(int size);


	int RequiredSize(int asked) const {   // return a size that meets the StepSize Requirement
		return( ((asked / StepSize) + 1) * StepSize );
	}

	int MemorySize( int NumberOfThings) const { // return the number of bytes NumberOfThings would have
		return( (NumberOfThings * (int)sizeof(shmptr)) );//32_to_64_porting
	}

  
	void Allocate(int NumberOfThings) 
        { 
		list_ptr.malloc(MemorySize(NumberOfThings), GetDebugInfo());
	}
	void Reallocate(int NumberOfThings) 
        { 
		list_ptr.realloc(MemorySize(NumberOfThings), GetDebugInfo());
	}

        // this is the copy constructor
        //    Shmptr1dArray(const Shmptr1dArray &, const ev_ShmDebugInfo&)
        // so need to make sure the standard version can't be used.
	Shmptr1dArray (const Shmptr1dArray &);

    public:
	Shmptr1dArray (const ev_ShmDebugInfo&, int step_size = 1, int start_size = 0);	/* default constructor */

	Shmptr1dArray ( const Shmptr1dArray &FromObject, const ev_ShmDebugInfo&);	/* copy constructor */

	~Shmptr1dArray ();		/* The user is responsible for free()ing whatever
					   s/he puts in the array! */
	
	// diana,7/2002 - this class had its copy constructor but no operator=
	// With removal of ShmptrSArray, which had both(and it was being used there),
	// added this to complete API
	Shmptr1dArray& operator=(const Shmptr1dArray &FromObject);

	shmptr *operator[] (int index);	/* This is the normal way a user uses this class. */

	const shmptr *operator[] (int index) const;	/* Same as the above index but things cannot change, or be resized */

	int FindEmpty(int start=0);	/* Returns the index of the first empty element at or past start. */

	int GetSize () const {		/* Returns how long the list is (as presently allocated -
				          may be longer then the highest index used) */
		return list_length;
		    };

	int GetStepSize() const { return StepSize; }
	void SetStepSize(int step) { StepSize = step; }

	void Compress ();	       /* Squeeze out all SHMNULLs (move other shmptrs toward front
				          of list) and recover as much space as possible */

	void Skootch(int i);		/* Move everything from position i
					   on one cell to the right */
	void Skootch(int i, int num);	/* Move everything from position i
					   on "num" cells to the right */
	void Squeeze(int i);		/* Move everything to the right of
					   cell i one cell to the left
					   squeezing out position i.
					   Note: it is the responsibility
					   of the user to delete any memory
					   used in position i. */
	void Squeeze(int i, int num);	/* like Squeeze(int i) but moves num cells */

	int LargestDefined() const;     /* Returns the index of the largest non-SHMNULL
					   member of the array */

        shmptr *GetArray() const { return (shmptr *) list_ptr.dref(); }; /* return the pointer to the list */

	void Test();			/* Used only for regression tests (not for users of this class). */

	void Zap(int index);		/* SHMNULL one element only, resize if needed ! */

	void Zap();			/* SHMNULL all elements and Compress to 0. */
	void Clear();			/* SHMNULL all elements but does not delete
					   array storage - this was added to be a
					   replacement for ShmptrSArray::Zap() */

        const ev_ShmDebugInfo& GetDebugInfo() const;

	void Swap (int index1, int index2);	/* Swap index1 element with index2 element (use for sorting) */

  
        // This API was added to match functionality in ShmptrSArray
	int FindPtr (const shmptr &) const;
	void PreSize(int index) 	 { if(index >= 0) (*this)[index]; }
	void PreSizeExact (int index);

	void DebugDump(FILE *file, int indent ) const;


};				       /* Class Shmptr1dArray */


inline const ev_ShmDebugInfo& Shmptr1dArray::GetDebugInfo() const
{
  return ev_ShmDebugInfo::FindInfo(list_ptr);
}




#endif

