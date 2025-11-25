//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: Chrptr1dArray.cxx
// Created: Oct 12, 1994
// Description:
//

#include <Chrptr1dArray.hxx>

Chrptr1dArray::
Chrptr1dArray(const Chrptr1dArray& array, const ev_ShmDebugInfo &debugInfo)
			// Copy constructor. Make a copy of each of the strings
			// in 'array'. Note that since this is a deep copy, the
			// consumer of this new object is responsible for
			// freeing the newly created strings.
  : ShmptrArray(debugInfo)
{
    int largest	= array.LargestDefined();
    for (int ii = largest; ii >= 0; ii--)
	(*this)[ii].strcpy((char*)array[ii], debugInfo);
}


ShmStringArray::
ShmStringArray(const ev_ShmDebugInfo &debugInfo, int step_size, int start_size)
    : BaseSharedObject (), Array(debugInfo, step_size, start_size)
{
}

ShmStringArray::
ShmStringArray(const ShmStringArray& other, const ev_ShmDebugInfo &debugInfo)
    : BaseSharedObject (), Array(other.Array, debugInfo)
{
}

ShmStringArray::
~ShmStringArray()
{
    int length = Array.LargestDefined() + 1;
    for (int ii = 0; ii < length; ii++)
	Clear(ii);
}

void ShmStringArray::
Submit(int index, const char* string)
{
    Clear(index);
    Array[index].strcpy(string, Array.GetDebugInfo());
}

void ShmStringArray::
Clear(int index)
{
    if (Array[index].dref() != NULL)
    {
	Array[index].free();

	Array[index].SetNull();
    }
}

const char* ShmStringArray::
Get(int index) const
{
    const char * ret_value = NULL;
    if ((index >= 0) && (index < Array.GetSize ())) {
	ret_value = Array[index].dref();
    }
    return (ret_value);
}

const char *ShmStringArray::
operator[] (int index) const
{
    return (Get(index));
}

int ShmStringArray::
GetSize () const
{
    return (Array.GetSize ());
}

// Move everything from position index one cell to the right
void ShmStringArray::
Skootch(int index)
{
    Array.Skootch(index);
}

// Move everything to the right of cell index one cell to the left squeezing out position index.
void ShmStringArray::
Squeeze(int index)
{
    Clear(index);
    Array.Squeeze(index);
}

// Presize to have atleast index elements
void ShmStringArray::
PreSize(int index)
{
    Array.PreSize(index);
}

// Returns largest index which is used, i.e. which has a 1d array in it
int ShmStringArray::
LargestDefined() const
{
    return (Array.LargestDefined());
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

EV_ShmString2DArray::
EV_ShmString2DArray (const ev_ShmDebugInfo &debugInfo) :
    BaseSharedObject (),
    Simple2DArray (debugInfo)
{
    // Intentionally kept blank
}

EV_ShmString2DArray::
~EV_ShmString2DArray ()
{
    int num_rows = Simple2DArray.LargestDefined () + 1;
    for (int row = 0; row < num_rows; row++) {
	ShmStringArray *saPtr = Simple2DArray[row].dref ();
	if (saPtr != NULL) {
	    delete saPtr;
	    saPtr = NULL;
	    Simple2DArray.Zap (row);
	} // if (saPtr != NULL)
    } // for (int row = 0; ...)
}

void EV_ShmString2DArray::
Submit (int row, int col, const char *string)
{
    if (row >= 0) {
	ShmStringArray &sa = (*this)[row];
	if (col >= 0) {
	    sa.Submit (col, string);
	} // if (col >= 0)
    } // if (row >= 0)
}

void EV_ShmString2DArray::
Clear (int row, int col)
{
    if ((row >= 0) && (row < Simple2DArray.GetSize ())) {
	ShmStringArray *saPtr = Simple2DArray[row].dref ();
	if (saPtr != NULL) {
	    if ((col >= 0) && (col < saPtr -> GetSize ())) {
		saPtr -> Clear (col);
	    } // if ((col >= 0) && ...)
	} // if (saPtr != NULL)
    } // if ((row >= 0) && ...)
}

const char *EV_ShmString2DArray::
Get (int row, int col) const
{
    const char *return_value = NULL;
    if ((row >= 0) && (row < Simple2DArray.GetSize ())) {
	const ShmStringArray *saPtr = Simple2DArray[row].dref ();
	if (saPtr != NULL) {
	    return_value = saPtr -> Get (col);
	} // if (saPtr != NULL)
    } // if ((row >= 0) && ...)
    return (return_value);
}

ShmStringArray &EV_ShmString2DArray::
operator[] (int row)
{
    tr_assert (row >= 0);
    ShmStringArray *saPtr = Simple2DArray[row].dref ();
    if (saPtr == NULL) {
	saPtr = new (Simple2DArray.GetDebugInfo ()) ShmStringArray (Simple2DArray.GetDebugInfo ());
	Simple2DArray[row] = *saPtr;
    } // if (saPtr == NULL)
    return (*saPtr);
}

const ShmStringArray &EV_ShmString2DArray::
operator[] (int row) const
{
    EV_ShmString2DArray *non_const_this = (EV_ShmString2DArray *)this;
    return (non_const_this -> operator[] (row));
}                                                                                                                 

int EV_ShmString2DArray::
GetSize () const
{
    return (Simple2DArray.GetSize ());
}

// Move everything to the right of cell index one cell to the left squeezing out position index.
void EV_ShmString2DArray::
Squeeze(int index)
{
    if ((index >= 0) && (index < Simple2DArray.GetSize ())) {
        ShmStringArray *saPtr = Simple2DArray[index].dref ();
        if (saPtr != NULL) {
            delete saPtr;
            saPtr = NULL;
            Simple2DArray.Zap (index);
        } // if (saPtr != NULL)
        Simple2DArray.Squeeze(index);
    } // if ((index >= 0) && ...)
}

int EV_ShmString2DArray::LargestDefined() const
{
    int size = Simple2DArray.GetSize();
    const auto& array = Simple2DArray.GetArray();
    int number = -1;
    for (int i = 0 ; i < size; ++i)
        if (!array[i].IsNull())
            number = i;
    return number;

    //return Simple2DArray.GetArray()->LargestDefined();
}


// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
