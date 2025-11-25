#ifndef CHRPTR_1D_ARRAY_HXX
#define CHRPTR_1D_ARRAY_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1991. All rights reserved.

	Module: Chrptr1dArray - class for an array of sm_chrptrs. The
		array resizes as necessary.

	Created: Don Organ - February 1, 1991

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:

 ***************************************************************************/

#include <stdio.h>
#include <sm_chrptr.hxx>
#include <ShmptrArray.hxx>
#include <array_typedefs.hxx>
#include <BaseSharedObject.hxx>

/*-------------------------------------------
	Class Chrptr_1D_Array
  -------------------------------------------*/
class Chrptr1dArray	// An array of sm_chrptrs. The user is responsible for
			// freeing the strings pointed to in this class.
  : public ShmptrArray
{
  private:
    Chrptr1dArray(const Chrptr1dArray&);
  
  public:
    Chrptr1dArray (const ev_ShmDebugInfo &debugInfo, int step_size = 1, int start_size = 0)
      : ShmptrArray(debugInfo, step_size, start_size)
    {
    }
    
    Chrptr1dArray(const Chrptr1dArray& array, const ev_ShmDebugInfo &debugInfo);
			// Copy constructor. Make a copy of each of the strings
			// in 'array'. Note that since this is a deep copy, the
			// consumer of this new object is responsible for
			// freeing the newly created strings.
    sm_chrptr &operator[] (int index)
			// This is the normal way a user uses this class. 
    {
	return (sm_chrptr&)ShmptrArray::operator[](index);
    }
    sm_chrptr &operator[] (int index) const
			// The const version was added for C++3.0 compatibility
			// Neela 10/11/93 
    {
	return (sm_chrptr&)ShmptrArray::operator[](index);
    }
};				       /* Class Chrptr1dArray */



class ShmStringArray	// This class is similar to the one above, but the
			// consumer of the class is *not* responsible for
			// freeing up strings that are submitted
    : public BaseSharedObject
{
  public:
    ShmStringArray(const ev_ShmDebugInfo&,int step_size = 1, int start_size = 0);
    ShmStringArray(const ShmStringArray&, const ev_ShmDebugInfo&);
    ~ShmStringArray();
    
    void Submit(int index, const char* string);
    void Clear(int index);
    const char* Get(int index) const;
    const char *operator[] (int index) const;
    int GetSize () const;
    // Move everything from position index one cell to the right
    void Skootch(int index);
    // Move everything to the right of cell index one cell to the left squeezing out position index.
    void Squeeze(int index);
    // Presize to have atleast index elements
    void PreSize(int index);
    // Returns largest index which is used, i.e. which has a 1d array in it
    int LargestDefined() const;

  private:
    Chrptr1dArray Array;

    ShmStringArray(const ShmStringArray&);
};

class EV_ShmString2DArray : public BaseSharedObject
{
public:
    EV_ShmString2DArray (const ev_ShmDebugInfo &debugInfo);
    ~EV_ShmString2DArray ();
    
    void Submit (int row, int col, const char *string);
    void Clear (int row, int col);  // delete a cell identified by [row][col]
    const char *Get (int row, int col) const;
    ShmStringArray &operator[] (int row);
    const ShmStringArray &operator[] (int row) const;
    int GetSize () const;
    // Move everything to the right of cell index one cell to the left squeezing out position index.
    void Squeeze(int index);

    // Returns largest index which is used, i.e. which has a 2d array in it
    int LargestDefined() const;

private:
    EV_ShmStringSimple2DArray Simple2DArray;

    EV_ShmString2DArray (const EV_ShmString2DArray &other); // Copy constructor (Not implemented)
    EV_ShmString2DArray &operator= (const EV_ShmString2DArray &other); // Assignement operator (Not implemented)
};

#endif

