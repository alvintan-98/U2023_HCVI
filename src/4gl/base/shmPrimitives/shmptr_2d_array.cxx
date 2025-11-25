/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: shmptr_2d_array.cxx

	Created: Don Organ - December 13, 1989

	Purpose: Implement a 2 dimensional, self-extending array of
		shmptrs. This class implements the second dimension,
		ShmptrArray implements the first dimeninsion.

	HELP - This file was created by copying the ShmptrArray class
		making several trivial changes. This creates a maintenance
		problem! What we need is Bjarne Stroustrup's Templates,
		but it will probably be a while until we have a C++
		compiler that has them.

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:

 ***************************************************************************/
#include <stdio.h>
#include "shmptr_2d_array.hxx"


/*-------------------------------------------
	Shmptr2dArray() constructor
  -------------------------------------------*/
Shmptr2dArray::
Shmptr2dArray (const ev_ShmDebugInfo &debugInfo, int a_step, int a_start,
	       int b_step, int b_start)
  : BaseSharedObject(),
    List(debugInfo, a_step, a_start),
    BStepSize(b_step),
    BStartSize(b_start)
{
};

Shmptr2dArray::Shmptr2dArray( const Shmptr2dArray& the_other, const ev_ShmDebugInfo& the_info )
   : List( the_other.List, the_info ),
     BStepSize( the_other.BStepSize ),
     BStartSize( the_other.BStartSize ) {}

/*-------------------------------------------
	Shmptr2dArray() destructor
  -------------------------------------------*/
Shmptr2dArray::
~Shmptr2dArray ()
{
};

/*-------------------------------------------
	Shmptr2dArray::operator[]
  -------------------------------------------*/
ShmptrArray &Shmptr2dArray::
 operator[] (int index) {
    tr_assert (index >= 0);	       /* Should we check for a maximum size too? */

    ShmptrArray *ptr = (ShmptrArray *)(List[index].dref());
	if (ptr == NULL) {
		ptr = new(List.GetDebugInfo()) ShmptrArray(List.GetDebugInfo(),
							     BStepSize, BStartSize);
		List[index] = *ptr;
	}

    return *ptr;
};

const ShmptrArray &Shmptr2dArray::
 operator[] (int index) const {
    tr_assert (index >= 0);	       /* Should we check for a maximum size too? */

    ShmptrArray *ptr = (ShmptrArray *)(List[index].dref());
	if (ptr == NULL) {
		ptr = new(List.GetDebugInfo()) ShmptrArray(List.GetDebugInfo(),
							     BStepSize, BStartSize);
                Shmptr2dArray *nc = (Shmptr2dArray *)this;  //Added for C++3.0 Neela 8/12/93
		(nc->List)[index] = *ptr;
	}

    return *ptr;
};



/*-------------------------------------------
	Shmptr2dArray::LargestDefined()
  -------------------------------------------*/
int Shmptr2dArray::
LargestDefined () const
{
	return List.LargestDefined();
}

/*-------------------------------------------
        Shmptr2dArray::Squeeze
  -------------------------------------------*/
void Shmptr2dArray::
Squeeze (int index)
{
	tr_assert (index >= 0);
	int largest_index = List.LargestDefined();
	if( index <= largest_index )
	{
	ShmptrArray *ptr = (ShmptrArray *)(List[index].dref());
	if (ptr != NULL) {
	    if( ptr -> LargestDefined () >= 0 )
	    {
		// original code did this assert, however the IntS2dArray did not and
		// when porting the S array stuff to these arrays, the assert was getting thrown.
	    	//tr_assert (ptr -> LargestDefined () < 0);
	    	delete ptr;
	    	List[index].SetNull();
	    }
	}
	List.Squeeze (index);
	}
};                                     /* Squeeze() */

/*-------------------------------------------
        Shmptr2dArray::Zap
  -------------------------------------------*/
// diana, 7/2002 - I added this to match the API of ShmptrS2dArray, so I implemented
// it the same way as the underlying IntS2dArray
void Shmptr2dArray::Zap()
{
  int size = List.GetSize();
  for (int ii=size-1; ii>=0; ii--)
    Squeeze(ii);
}

/*-------------------------------------------
 * Shmptr2dArray::DebugDump
 * -------------------------------------------*/

void Shmptr2dArray::DebugDump( FILE *file, int indent ) const
{
	// spin through our array of 1D arrays and call debug dump on each one
	int last = LargestDefined();
	for( int ii = 0; ii <= last; ii++ )
	{
		fprintf(file,"%s(Shmptr2dArray::DebugDump) Column: %d\n",ev_Indent(indent),ii);
		List[ii].DebugDump(file,indent);
	}
}
