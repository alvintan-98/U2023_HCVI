/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

	Module: FlatArray.cxx

	Created: Mark Deome, 4-30-93

	Purpose: <a description for someone who doesn't know what
		this module does, or why it was developed>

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

#include <FlatArray.hxx>

/* ***************************************************************************** */
/* FlatArray class */
/* ***************************************************************************** */

FlatArray::
FlatArray (const ev_ShmDebugInfo &debugInfo, int byte_size, int step, int start) : 
	DataWordSize ((byte_size + (sizeof (int) - 1)) / sizeof (int)),
	Data (debugInfo, 0, step * DataWordSize, start * DataWordSize)
{
    EV_ASSERT4 (DataWordSize > 0, "Error in FlatArray::FlatArray (%d, %d, %d) - class size = %d",
			byte_size, step, start, DataWordSize);
}

/* ***************************************************************************** */

FlatArray::
FlatArray (const FlatArray & other, const ev_ShmDebugInfo &debugInfo)
  : DataWordSize (other.DataWordSize), Data (*((IntArray *) & other.Data), debugInfo)
{
}

/* ***************************************************************************** */

FlatArray::
~FlatArray ()
{
}

/* ***************************************************************************** */

FlatArray &FlatArray::
operator= (const FlatArray &other)
{
    Data	 = other.Data;
    DataWordSize = other.DataWordSize;
    return (*this);
}

/* ***************************************************************************** */

EVO_NullToken & FlatArray::
operator[] (int index)
{
    int actual_index = index * DataWordSize;
    return *((EVO_NullToken *) & (Data[actual_index]));
}

/* ***************************************************************************** */

EVO_NullToken *FlatArray::
GetArray () const
{ 
    return (EVO_NullToken *)Data.GetArray (); 
}

/* ***************************************************************************** */

void *FlatArray::
GetArray (int &NumBytes) const
{
    NumBytes = ((Data.LargestDefined () / DataWordSize) + 1) * (DataWordSize * sizeof (int));
    return Data.GetArray ();
}

/* ***************************************************************************** */

int FlatArray::
GetSize () const
{
    return (Data.GetSize () / DataWordSize);
}

/* ***************************************************************************** */

void FlatArray::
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

void FlatArray::
Squeeze (int index)
{
    int max_index = LargestDefined ();
    if ((index >= 0) && (index <= max_index)) {
	int *arr = Data.GetArray ();

	for (int ii = index; ii < max_index; ii++) {
	    char *pntr = (char *) &(arr[ii * DataWordSize]);
	    memcpy (pntr, pntr + (DataWordSize * sizeof (int)), (DataWordSize * sizeof (int)));
	}
	Zap (max_index);
    }
}

/* ***************************************************************************** */

boolean FlatArray::
Valid (int index) const
{
    if ((index >= 0) && (index < GetSize ())) {
    	int *arr = Data.GetArray ();
	int next_index = (index + 1) * DataWordSize;
	int def_value = Data.GetDefault ();
	for (int ii = index * DataWordSize; ii < next_index; ii++)
	    if (arr[ii] != def_value)
		return TRUE;
    }
    return FALSE;
}

/* ***************************************************************************** */

int FlatArray::
FindEmpty (int start)
{
    int max_index = LargestDefined ();
    if (start <= max_index) {
	for (int index = start; index <= max_index; index++)
	    if (Valid (index) == FALSE)
		return index;
    }
    if (start > max_index) max_index = start - 1;		/* want to start at user's slot */
    PreSize (max_index + 1);
    return max_index + 1;
}

/* ***************************************************************************** */

int FlatArray::
LargestDefined () const
{
    int max_index = Data.LargestDefined ();
    if (max_index >= 0)
	return max_index / DataWordSize;
    return -1;
}

/* ***************************************************************************** */

void FlatArray::
PreSize (int index)
{
    if (index >= 0) {
	Data.PreSize (((index + 1) * DataWordSize) - 1);
    }
}

/* ***************************************************************************** */

void FlatArray::
Zap (int index)
{
    if ((index >= 0) && (index < GetSize ())) {
	char *pntr = ((char *) Data.GetArray ()) + (index * (DataWordSize * sizeof (int)));
	memset (pntr, 0, (DataWordSize * sizeof (int)));
    }
}

/* ***************************************************************************** */
