/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

	Module: VFlatArray.cxx

	Created: Niraj Rangwala, 09-05-2002

	Purpose: Virtual memory counterpart of FlatArray.

	Example: <show how it is used>

	Performance: <time and / or space measurements>

	Bugs:	<if you know any, describe them here>

	Limitations & Side effects: <cautions to the user>
                This class has a requirement that the default state of the
                class contained within it be all zeros in Data. This makes
                it limited for some usages. If the container classes are
                designed correctly, this class is very advantageous for interface
                with RTTS drivers in the TPA Code.

	Coding and Maintenance Information: <notes to however may maintain this>

	History:
		<Short entry for each revision, initials, date and nature of change>

 ***************************************************************************/

#include <ShmDebugInfo.hxx>
#include <VFlatArray.hxx>

#ifndef PRIMITIVES_H
#include <primitives.h>
#endif

/* ***************************************************************************** */
/* VFlatArray class */
/* ***************************************************************************** */

VFlatArray::
VFlatArray (const ev_ShmDebugInfo&, int class_byte_size, int step, int start) :
    DataWordSize ((class_byte_size + (sizeof (int) - 1)) / sizeof (int)),
#if defined(STAND_ALONE)
    Data (BASE_SHMINFO,0, step * DataWordSize, start * DataWordSize)
#else
    Data (0, step * DataWordSize, start * DataWordSize)
#endif
{
    EV_ASSERT4 (DataWordSize > 0, "Error in VFlatArray::VFlatArray (%d, %d, %d) - class size = %d", class_byte_size, step, start, DataWordSize);
}

VFlatArray::
VFlatArray (int class_byte_size, int step, int start) :
    DataWordSize ((class_byte_size + (sizeof (int) - 1)) / sizeof (int)),
#if defined(STAND_ALONE)
    Data (BASE_SHMINFO,0, step * DataWordSize, start * DataWordSize)
#else
    Data (0, step * DataWordSize, start * DataWordSize)
#endif
{
    EV_ASSERT4 (DataWordSize > 0, "Error in VFlatArray::VFlatArray (%d, %d, %d) - class size = %d", class_byte_size, step, start, DataWordSize);
}


/* ***************************************************************************** */

VFlatArray::
VFlatArray (const VFlatArray & other) :
    DataWordSize (other.DataWordSize),
    Data (other.Data)
{
}

/* ***************************************************************************** */

VFlatArray &VFlatArray::
operator= (const VFlatArray &other)
{
    DataWordSize = other.DataWordSize;
    Data = other.Data;
    return (*this);
}

/* ***************************************************************************** */

VFlatArray::
~VFlatArray ()
{
}

/* ***************************************************************************** */

EVO_NullToken &VFlatArray::
operator[] (int index)
{
    int actual_index = index * DataWordSize;
    return *((EVO_NullToken *) &(Data[actual_index]));
}

/* ***************************************************************************** */
/* ***************************************************************************** */


EVO_NullToken *VFlatArray::
GetArray () const
{ 
    return (EVO_NullToken *) Data.GetArray (); 
}

/* ***************************************************************************** */

int VFlatArray::
GetSize () const
{
    return (Data.GetSize () / DataWordSize);
}

/* ***************************************************************************** */
//VVVV 
void VFlatArray::
Skootch (int index)
{
    if (index >= 0) {
	int max_index = LargestDefined ();
	index = (index <= max_index) ? index : max_index + 1;
	PreSize (max_index + 1);
	int *arr = Data.GetArray ();

	for (int ii = max_index; ii >= index; ii--) {
	    char *pntr = (char *) &(arr[ii * DataWordSize]);
	    memcpy (pntr + (DataWordSize * sizeof (int)), pntr, (DataWordSize * sizeof (int)));
	}
	Zap (index);
    }
}


/* ***************************************************************************** */

int VFlatArray::
LargestDefined () const
{
    int max_index = Data.LargestDefined ();
    if (max_index >= 0)
	return max_index / DataWordSize;
    return -1;
}

/* ***************************************************************************** */

void VFlatArray::
PreSize (int index)
{
    if (index >= 0) {
	Data.PreSize (((index + 1) * DataWordSize) - 1);
    }
}

/* ***************************************************************************** */

void VFlatArray::
Zap (int index)
{
    if ((index >= 0) && (index < GetSize ())) {
	char *pntr = ((char *) Data.GetArray ()) + (index * (DataWordSize * sizeof (int)));
	memset (pntr, 0, (DataWordSize * sizeof (int)));
    }
}

/* ***************************************************************************** */

int VFlatArray::
GetDataWordSize () const
{
    return DataWordSize;
}

/* ***************************************************************************** */
/* ***************************************************************************** */

// ---------------------------------------------------------------------------
// Class:   VFlat2dArray implementation
// ---------------------------------------------------------------------------

VFlat2dArray::
VFlat2dArray (int class_byte_size, int a_step_size, int a_start_size, int b_step_size, int b_start_size) :
    List (0, a_step_size, a_start_size),
    astep (a_step_size),
    bstep (b_step_size),
    astart (a_start_size),
    bstart (b_start_size),
    DataWordSize (class_byte_size)
{
    // Intentionally kept blank
}

/* ***************************************************************************** */

VFlat2dArray::
VFlat2dArray (const VFlat2dArray &other) :
    List (0, other.astep, other.astart),
    astep (other.astep),
    bstep (other.bstep),
    astart (other.astart),
    bstart (other.bstart),
    DataWordSize (other.DataWordSize)
{
    *this = other;
}

/* ***************************************************************************** */

VFlat2dArray &VFlat2dArray::
operator= (const VFlat2dArray &other)
{
    if (this == &other)
	return *this;

    bstep = other.bstep;
    bstart = other.bstart;

    // Note that I am intentionally not calling Zap in the code below because it calls
    // LargestDefined and makes checks that have effectively already been made here
    // I especially don't want the overhead of LargestDefined.
    int other_size = other.List.GetSize ();
    for (int ii = other_size - 1; ii >= 0; ii--) {
	VFlatArray *OtherVFlatArrayPtr = (VFlatArray *)other.List[ii];
	if (other.List[ii] == 0) {
	    // no entry at this spot in the other list, so delete this one
	    VFlatArray *VFlatArrayPtr = (VFlatArray *)List[ii];
	    if (VFlatArrayPtr != NULL) {
		delete VFlatArrayPtr;
		List[ii] = 0;
	    }
	}
	else {
	    VFlatArray *VFlatArrayPtr = (VFlatArray *)List[ii];
	    if (VFlatArrayPtr == NULL) {
		VFlatArrayPtr = new VFlatArray (*OtherVFlatArrayPtr);
		List[ii] = reinterpret_cast<intptr_t>(VFlatArrayPtr);
	    }
	    else {
		*VFlatArrayPtr = *OtherVFlatArrayPtr;
	    }
	}
    }

    // If current array was already larger than other array,
    // we need to clear the remaining elements by setting them to null.
    int current_size = List.GetSize ();
    if (current_size > other_size) {
	for (int ii = other_size; ii < current_size; ii++) {
	    VFlatArray *VFlatArrayPtr = (VFlatArray *)List[ii];
	    if (VFlatArrayPtr != NULL) {
		delete VFlatArrayPtr;
		List[ii] = 0;
	    }
	}
    }

    return (*this);
}

/* ***************************************************************************** */

VFlat2dArray::
~VFlat2dArray ()
{
    Zap ();
}

/* ***************************************************************************** */

// This is the normal way a user uses this class. Using this[a][b] acts as
// a 2d array lookup and returns what VFlatArray::operator[] does.
VFlatArray &VFlat2dArray::
operator[] (int index)
{
    VFlatArray *VFlatArrayPtr = (VFlatArray *)List[index];
    if (VFlatArrayPtr == NULL) {
	VFlatArrayPtr = new VFlatArray (DataWordSize, bstep, bstart);
	List[index] = reinterpret_cast<intptr_t>(VFlatArrayPtr);
    }
    return (*VFlatArrayPtr);
}

/* ***************************************************************************** */

// This is the const version of subscript [] operator. Nothing in the class
// is modified no resize, no pre-allocation.
const VFlatArray &VFlat2dArray::
operator[] (int index) const
{
    VFlat2dArray *non_const_this = (VFlat2dArray *)this;
    return ((*non_const_this)[index]);
}

/* ***************************************************************************** */

// Returns how long the list is (as presently allocated - may be longer then the highest index used)
int VFlat2dArray::
GetSize () const
{
    return (List.GetSize ());
}

/* ***************************************************************************** */

// Wipe out all contents and free all memory.
void VFlat2dArray::
Zap ()
{
    int size = List.GetSize ();
    for (int ii = size - 1; ii >= 0; ii--) {
	VFlatArray *VFlatArrayPtr = (VFlatArray *)List[ii];
	if (VFlatArrayPtr != NULL) {
	    delete VFlatArrayPtr;
	    List[ii] = 0;
	}
    } 
}

/* ***************************************************************************** */
/* ***************************************************************************** */
