#ifndef SHMPTR_2D_ARRAY_HXX
#define SHMPTR_2D_ARRAY_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: Shmptr2dArray - class to implement a 2 dimensional array
		of shmptrs. This class works along with ShmptrArray.

		A Shmptr2dArray is actually a list of Shmptr1dArrays. The
		list is extended as necessary.

	Created: Don Organ - July 27, 1990

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:

 ***************************************************************************/

#include <stdio.h>

#ifndef SHMPTR_HXX
#include <Shmptr.hxx>
#endif

#ifndef PRIMITIVES_H
#include <primitives.h>
#endif

#ifndef SHMEM_STRUCT_H
#include <shmem_struct.h>
#endif


#include <ShmptrArray.hxx>

#ifndef BSO_HXX
#include <BaseSharedObject.hxx>
#endif


/*-------------------------------------------
	Class Shmptr_2D_Array
  -------------------------------------------*/
 /* This class provides a list of shmptrs of arbitrary length. The list
	is expanded as necessary. (This is useful for variable length lists
	that may grow at run-time). When list is extended, new entries
	are initialized to SHMNULL. */

class Shmptr2dArray : public BaseSharedObject {
    protected:
	ShmptrArray List;
	int BStepSize;
	int BStartSize;
  

    public:
	Shmptr2dArray (const ev_ShmDebugInfo &, int a_step = 1, int a_start = 0, int b_step = 1, int b_start = 0);
        Shmptr2dArray( const Shmptr2dArray& the_other, const ev_ShmDebugInfo& the_info );
	~Shmptr2dArray ();		/* The user is responsible for free()ing whatever
					   s/he puts in the array! */

	ShmptrArray &operator[] (int index);	/* This is the normal way a user uses this class.
					Using this[a][b] acts as a 2d array lookup and returns
					what ShmptrArray::operator[] does. */
	const ShmptrArray &operator[] (int index) const;	/* A constant version of the above function  Neela 8/12/93 */

	int GetSize () {		/* Returns how long the list is (as presently allocated -
				          may be longer then the highest index used) */
		return List.GetSize();
		    };

	int LargestDefined() const;		/* Returns the index of the largest non-SHMNULL
					   member of the array */

	void Squeeze(int i);		/* Move everything to the right of
					   cell i one cell to the left
					   squeezing out position i.
					   Note: This routine will delete the
					   array at position i but will assert
					   if the array contains any valid members. */

	void Zap();
	
	void Test();			/* Used only for regression tests (not for users of this class). */

	void DebugDump( FILE *file, int indent ) const;


private:
  // diana, 7/2002
  // For CoreCleanup, we replaced all ShmptrS2dArrays with this 2D array.
  // ShmptrS2dArray had a copy constructor, Shmptr2dArray did not.
  // So make private copy constructor and op= so we don't get any default ones and to
  // see if anyone really needs it. If not -- don't implement it until there is a need.
  Shmptr2dArray(const Shmptr2dArray&);
  Shmptr2dArray& operator=(const Shmptr2dArray&);
};				       /* Class Shmptr2dArray */

#endif

