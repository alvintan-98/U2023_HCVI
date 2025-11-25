/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

#include <string.h>
#include <limits.h>
#include <stdint.h>

class ev_ShmDebugInfo;
typedef int boolean;

#include "VirtPtr.h"
class VInt64Array;
class VInt64_2dArray;
class VIntArray;
class VInt2dArray;

// If you are storing pointers in your VIntArray, use VIntPtrArray. It will
// behave properly for either 32 or 64 bit
#if __x86_64__ // 64-bit
typedef VInt64Array VIntPtrArray;
typedef VInt64_2dArray VIntPtr2dArray;
#else          // 32-bit
typedef VIntArray VIntPtrArray;
typedef VInt2dArray VIntPtr2dArray;
#endif



#include <stdio.h>

class VIntArray 
/*
 *	A shared, resizeable array of integers
 *
 */
{
	private:
		int *Array;	/* the location of the array in memory */
		int Length;	/* the length of the array */
		int StepSize;	/* how large of a step should be taken in resizing the VIntArray */
		int DefaultValue;

		void Resize(int size);	/* resizes the array to be size elements long */
	public:
        typedef int type;
                // the following constructors are used to replace the IntArray object when
                // it is used for the stand alone pattern compiler.
		VIntArray(const ev_ShmDebugInfo&, int default_value = 0, int step_size = 1, int start_size = 0);
		VIntArray(const ev_ShmDebugInfo&, const int *data, int num_elements, int default_value, int step_size);
                VIntArray(const VIntArray&);
#if !defined(TMS)
  VIntArray(const VIntArray&, const ev_ShmDebugInfo& debug_info /* = BASE_SHMINFO */);
#endif
		VIntArray(int default_value = 0, int step_size = 1, int start_size = 0);
		VIntArray(const int *data, int num_elements, int default_value = 0, int step_size = 1);
		~VIntArray();

		int GetDefault()		const	{ return DefaultValue; };
		int &operator[](int i);			/* returns the ith element */
                int &operator[](int i) const; /*Similar to operator[], but is const  */
		int GetData(int i) const;	/* Similar to operator[], but returns by value, and is const (won't resize) */
		int operator==(const VIntArray &) const;	/* Compares data only (not private members such as StepSize). */
		int operator!=(const VIntArray &) const;
		VIntArray& operator=(const VIntArray &);
		int GetSize() const	{ return Length; }
		void Skootch(int i);		/* Move everything from position i on one cell to the right */
		void Squeeze(int i);		/* Move everything to the right of cell i one cell to the left
							squeezing out position i. */
		int FindValue(int value, int which_instance = 1) const;
				/* returns the 'which_instance'th of 'value' in the array */
		int Max(int start, int stop);	/* finds the maximum element between the start, and
											stop positions in the array, inclusively */
		int Min(int start, int stop);	/* finds the minimum element between the start, and
											stop positions in the array, inclusively */
		int StickIt(int value);		/* sticks value somewhere in the list and returns
											the index where it put it */

		int FindEmpty(int start=0);	/* Returns the index of the first empty element at or past start. */
		int LargestDefined() const;	/* returns the highest index whose value is not equal to the default value */
		int *GetArray() const	{ return Array; }

		void Zap(int index)			{ (*this)[index] = DefaultValue; };
		void Zap();				/* sets all data to DefaultValue, does not free memory */
		void PreSize(int index)			{ (void)(*this)[index]; };
                void PreSizeExact (int index);
  
	
                void SetStepSize(int new_step) {StepSize = new_step; } /* change the step size after object creation */

	
};

class VInt64Array 
/*
 *	A shared, resizeable array of integers
 *
 */
{
	private:
		int64_t *Array;	/* the location of the array in memory */
		int Length;	/* the length of the array */
		int StepSize;	/* how large of a step should be taken in resizing the VInt64Array */
		int64_t DefaultValue;

		void Resize(int size);	/* resizes the array to be size elements long */
	public:
        typedef int64_t type;

                // the following constructors are used to replace the IntArray object when
                // it is used for the stand alone pattern compiler.
		VInt64Array(const ev_ShmDebugInfo&, int64_t default_value = 0, int step_size = 1, int start_size = 0);
                VInt64Array(const VInt64Array&);
                VInt64Array(int64_t default_value = 0, int step_size = 1, int start_size = 0);
		VInt64Array(const int64_t *data, int num_elements, int64_t default_value = 0, int step_size = 1);
		~VInt64Array();

		int64_t GetDefault()		const	{ return DefaultValue; };
		int64_t &operator[](int i);			/* returns the ith element */
                int64_t &operator[](int i) const; /*Similar to operator[], but is const  */
                int64_t GetData(int i) const;	/* Similar to operator[], but returns by value, and is const (won't resize) */
		int operator==(const VInt64Array &) const;	/* Compares data only (not private members such as StepSize). */
		int operator!=(const VInt64Array &) const;
		VInt64Array& operator=(const VInt64Array &);
		int GetSize() const	{ return Length; }
		void Skootch(int i);		/* Move everything from position i on one cell to the right */
		void Squeeze(int i);		/* Move everything to the right of cell i one cell to the left
							squeezing out position i. */
		int FindValue(int64_t value, int which_instance = 1) const;
		int FindEmpty(int start=0);	/* Returns the index of the first empty element at or past start. */
		int LargestDefined() const;	/* returns the highest index whose value is not equal to the default value */
		int64_t *GetArray() const	{ return Array; }

		void Zap(int index)			{ (*this)[index] = DefaultValue; };
		void Zap();				/* sets all data to DefaultValue, does not free memory */
		void PreSize(int index)			{ (void)(*this)[index]; };
                void SetStepSize(int new_step) {StepSize = new_step; } /* change the step size after object creation */
};


/*-------------------------------------------
	Class VByteArray
  -------------------------------------------*/

class VByteArray 
/*
 *	A shared, resizeable array of int8_ts
 *
 */
{
	private:
		int8_t *Array;	/* the location of the array in memory */
		int Length;	/* the length of the array */
		int StepSize;	/* how large of a step should be taken in resizing the VByteArray */
		int8_t DefaultValue;

		void Resize(int size);	/* resizes the array to be size elements long */
	public:
        typedef int8_t type;
                // the following constructors are used to replace the ByteArray object when
                // it is used for the stand alone pattern compiler.
		VByteArray(const ev_ShmDebugInfo&, int8_t default_value = 0, int step_size = 1, int start_size = 0);
		VByteArray(int8_t default_value = 0, int step_size = 1, int start_size = 0);
		VByteArray(const VByteArray&);
		~VByteArray();

		int8_t GetDefault()		const	{ return DefaultValue; };
		int8_t &operator[](int i);			/* returns the ith element */
                int8_t &operator[](int i) const; /*Similar to operator[], but is const  */
		int8_t GetData(int i) const;	/* Similar to operator[], but returns by value, and is const (won't resize) */
		int operator==(const VByteArray &) const;	/* Compares data only (not private members such as StepSize). */
		int operator!=(const VByteArray &) const;
		VByteArray& operator=(const VByteArray &);
		int GetSize() const	{ return Length; }
		int LargestDefined() const;	/* returns the highest index whose value is not equal to the default value */
		int8_t *GetArray() const	{ return Array; }

		void Zap(int index)			{ (*this)[index] = DefaultValue; };
		void Zap();				/* sets all data to DefaultValue, does not free memory */
		void PreSize(int index) 		{ (void)(*this)[index]; };

                void SetStepSize(int new_step) {StepSize = new_step; } /* change the step size after object creation */
};


/*-------------------------------------------
	Class VByte2dArray
  -------------------------------------------*/

class VByte2dArray {
    private:
	VIntPtrArray List;
	int8_t def_value;
	int step;
        int bstep;
	int start;
        int bstart;

    public:
        typedef int8_t type;

	VByte2dArray (int8_t default_value = 0, int a_step_size = 1, int a_start_size = 0,
			int b_step_size = 1, int b_start_size = 0);
                // the following constructors are used to replace the Byte2DArray object when
                // it is used for the stand alone pattern compiler.
	VByte2dArray (const ev_ShmDebugInfo&, int8_t default_value = 0, int a_step_size = 1, int a_start_size = 0,
			int b_step_size = 1, int b_start_size = 0);
	VByte2dArray(const VByte2dArray &array, const ev_ShmDebugInfo&);

		
	~VByte2dArray ();		/* The user is responsible for free()ing whatever
					   s/he puts in the array! */

	VByteArray &operator[] (int index);	/* This is the normal way a user uses this class.
					Using this[a][b] acts as a 2d array lookup and returns
					what VByte2dArray::operator[] does. */

	const VByteArray &operator[] (int index) const;	// this is the const version nothing in the class is modified
							// no resize, no pre-allocation.

	int GetSize () const {		/* Returns how long the list is (as presently allocated -
				          may be longer then the highest index used) */
		return List.GetSize();
		    };

	void PreSize(int, int);

	void Squeeze(int);		/* Delete this index, move everything above it down one. */

	void Skootch(int);		/* Move everything above it up one. */

	void Zap();			/* Wipe out all contents and free all memory. */

        void SetStepSize(int new_step) {step = new_step; } /* change the step size after object creation */
        int8_t GetDefault () const { return def_value; }    /* return default_value for the array */

};				       /* Class VByte2dArray */



/*-------------------------------------------
	Class VInt2dArray
  -------------------------------------------*/

class VInt2dArray {
    private:
	VIntPtrArray List;
	int def_value;
	int step;
        int bstep;
	int start;
        int bstart;


    public:
        typedef int type;
	VInt2dArray (int default_value = 0, int a_step_size = 1, int a_start_size = 0,
		     int b_step_size = 1, int b_start_size = 0);
  // the following constructors are used to replace the Int2dArray object when
  // it is used for the stand alone pattern compiler.
	VInt2dArray (const ev_ShmDebugInfo&, int default_value = 0, int a_step_size = 1, int a_start_size = 0,
			int b_step_size = 1, int b_start_size = 0);

        VInt2dArray(const VInt2dArray &array);

#if !defined(TMS)
  VInt2dArray(const VInt2dArray &array, const ev_ShmDebugInfo& the_info /* = BASE_SHMINFO */);
#endif
  
	~VInt2dArray ();		/* The user is responsible for free()ing whatever
					   s/he puts in the array! */

	VIntArray &operator[] (int index);	/* This is the normal way a user uses this class.
					Using this[a][b] acts as a 2d array lookup and returns
					what VIntArray::operator[] does. */

	const VIntArray &operator[] (int index) const;	// this is the const version nothing in the class is modified
							// no resize, no pre-allocation.

	int GetSize () const {		/* Returns how long the list is (as presently allocated -
				          may be longer then the highest index used) */
		return List.GetSize();
		    };

        // ------------------------------------------------------------------------
        // Returns array of pointers to VIntArrays
        // ------------------------------------------------------------------------
        VIntArray** GetArray() const    { return (VIntArray**) List.GetArray(); }

	int LargestDefined() const;	/* Returns the index of the largest non-NULL
					   member of the array */
	int LongestRow() const;		/* Finds the longest row and returns its largest index (which is size -1 ). */
	int FindEmpty(int start = 0) const;	/* Returns the index of the first empty element (NULL VIntArray) at or past start. */

	void PreSize(int, int);

	void Squeeze(int);		/* Delete this index, move everything above it down one. */

	void Skootch(int);		/* Move everything above it up one. */

	void Zap(int index);		/* Wipe out the indicated row - free its memory. */
	void Zap();			/* Wipe out all contents and free all memory. */

        void SetStepSize(int new_step) {step = new_step; } /* change the step size after object creation */
        void SetBStepSize(int new_bstep); /* change the step size for the b array, after object creation */

		/* The following methods are for compatibility with PackInt2dArray */
	int GetSize (int index) const		{ return (*this)[index].GetSize (); }
	int LargestDefined(int index) const	{ return (*this)[index].LargestDefined (); }
	void SetSize (int index, int num)	{ (*this)[index].PreSize (num - 1); }
  
        bool IsNull (int index) const;  /* Returns true, if index'th 1d array element is not allocated (i.e., NULL array) */
};				       /* Class VInt2dArray */


/*-------------------------------------------
	Class VInt64_2dArray
  -------------------------------------------*/
class VInt64_2dArray {
    private:
	VInt64Array List;
	int def_value;
	int step;
        int bstep;
	int start;
        int bstart;


    public:
        typedef int64_t type;
	VInt64_2dArray (int64_t default_value = 0, int a_step_size = 1, int a_start_size = 0,
		     int b_step_size = 1, int b_start_size = 0);
  // the following constructors are used to replace the Int2dArray object when
  // it is used for the stand alone pattern compiler.
	VInt64_2dArray (const ev_ShmDebugInfo&, int64_t default_value = 0, int a_step_size = 1, int a_start_size = 0,
			int b_step_size = 1, int b_start_size = 0);

        VInt64_2dArray(const VInt64_2dArray &array);

#if !defined(TMS)
  VInt64_2dArray(const VInt64_2dArray &array, const ev_ShmDebugInfo& the_info /* = BASE_SHMINFO */);
#endif
         // recreate a 2d array from the flat data created by the GetFlatArrayData method.
         VInt64_2dArray (int* flat_data, int flat_data_len);
  
	~VInt64_2dArray ();		/* The user is responsible for free()ing whatever
					   s/he puts in the array! */

	VInt64Array &operator[] (int index);	/* This is the normal way a user uses this class.
					Using this[a][b] acts as a 2d array lookup and returns
					what VIntArray::operator[] does. */

	const VInt64Array &operator[] (int index) const;	// this is the const version nothing in the class is modified
							// no resize, no pre-allocation.

	int GetSize () const {		/* Returns how long the list is (as presently allocated -
				          may be longer then the highest index used) */
		return List.GetSize();
		    };

        // ------------------------------------------------------------------------
        // Returns array of pointers to VIntArrays
        // ------------------------------------------------------------------------
        VInt64Array** GetArray() const    { return (VInt64Array**) List.GetArray(); }

	int LargestDefined() const;	/* Returns the index of the largest non-NULL
					   member of the array */
	int LongestRow() const;		/* Finds the longest row and returns its largest index (which is size -1 ). */
	int FindEmpty(int start = 0) const;	/* Returns the index of the first empty element (NULL VIntArray) at or past start. */

	void PreSize(int, int);

	void Squeeze(int);		/* Delete this index, move everything above it down one. */
	void Zap(int index);		/* Wipe out the indicated row - free its memory. */
	void Zap();			/* Wipe out all contents and free all memory. */

        void SetStepSize(int new_step) {step = new_step; } /* change the step size after object creation */
        

		/* The following methods are for compatibility with PackInt2dArray */
	int GetSize (int index) const		{ return (*this)[index].GetSize (); }
	int LargestDefined(int index) const	{ return (*this)[index].LargestDefined (); }
	void SetSize (int index, int num)	{ (*this)[index].PreSize (num - 1); }
};	

/*-------------------------------------------
	Class VInt16Array
  -------------------------------------------*/
class VInt16Array 
/*
 *	A shared, resizeable array of integers
 *
 */
{
	private:
		int16_t *Array;	/* the location of the array in memory */
		int Length;	/* the length of the array */
		int StepSize;	/* how large of a step should be taken in resizing the VInt16Array */
		int16_t DefaultValue;

		void Resize(int size);	/* resizes the array to be size elements long */
	public:
        typedef int16_t type;
                // the following constructors are used to replace the WordArray object when
                // it is used for the stand alone pattern compiler.
		VInt16Array(const ev_ShmDebugInfo&, int16_t default_value = 0, int step_size = 1, int start_size = 0);
		VInt16Array(const ev_ShmDebugInfo&, const int16_t *data, int num_elements, int default_value, int step_size);
                VInt16Array(const VInt16Array&);
		VInt16Array(int16_t default_value = 0, int step_size = 1, int start_size = 0);

		~VInt16Array();

		int16_t GetDefault()		const	{ return DefaultValue; };
		int16_t &operator[](int i);			/* returns the ith element */
                int16_t &operator[](int i) const; /*Similar to operator[], but is const  */
		int16_t GetData(int i) const;	/* Similar to operator[], but returns by value, and is const (won't resize) */
		int operator==(const VInt16Array &) const;	/* Compares data only (not private members such as StepSize). */
		int operator!=(const VInt16Array &) const;
		VInt16Array& operator=(const VInt16Array &);
		int GetSize() const	{ return Length; }
		void Skootch(int i);		/* Move everything from position i on one cell to the right */
		void Squeeze(int i);		/* Move everything to the right of cell i one cell to the left
							squeezing out position i. */

		int FindValue(int value, int which_instance = 1) const;
				/* returns the 'which_instance'th of 'value' in the array */
		int Max(int start, int stop);	/* finds the maximum element between the start, and
											stop positions in the array, inclusively */
		int Min(int start, int stop);	/* finds the minimum element between the start, and
											stop positions in the array, inclusively */
		int StickIt(int value);		/* sticks value somewhere in the list and returns
											the index where it put it */

		int FindEmpty(int start=0);	/* Returns the index of the first empty element at or past start. */
		int LargestDefined() const;	/* returns the highest index whose value is not equal to the default value */
		int16_t *GetArray() const	{ return Array; }

		void Zap(int index)			{ (*this)[index] = DefaultValue; };
		void Zap();				/* sets all data to DefaultValue, does not free memory */
		void PreSize(int index) 		{ (void)(*this)[index]; };
		
                void SetStepSize(int new_step) {StepSize = new_step; } /* change the step size after object creation */
};



/*-------------------------------------------
	Class VInt16_2dArray
  -------------------------------------------*/

class VInt16_2dArray {
    private:
	VIntPtrArray List;
	int16_t def_value;
	int step;
        int bstep;
	int start;
        int bstart;


    public:
        typedef int16_t type;
	VInt16_2dArray (int16_t default_value = 0, int a_step_size = 1, int a_start_size = 0,
		     int b_step_size = 1, int b_start_size = 0);
  // the following constructors are used to replace the Int2dArray object when
  // it is used for the stand alone pattern compiler.
	VInt16_2dArray (const ev_ShmDebugInfo&, int16_t default_value = 0, int a_step_size = 1, int a_start_size = 0,
			int b_step_size = 1, int b_start_size = 0);
        VInt16_2dArray(const VInt16_2dArray &array);
		
	~VInt16_2dArray ();		/* The user is responsible for free()ing whatever
					   s/he puts in the array! */

         VInt16Array &operator[] (int index);	/* This is the normal way a user uses this class.
						   Using this[a][b] acts as a 2d array lookup and returns
						   what VIntArray::operator[] does. */

	const VInt16Array &operator[] (int index) const;	// this is the const version nothing in the class is modified
							// no resize, no pre-allocation.

	int GetSize () const {		/* Returns how long the list is (as presently allocated -
				          may be longer then the highest index used) */
	            return List.GetSize();
		    };


        // ------------------------------------------------------------------------
        // Returns array of pointers to VInt16Arrays
        // ------------------------------------------------------------------------
        VInt16Array** GetArray() const    { return (VInt16Array**) List.GetArray(); }

	int LargestDefined() const;		/* Returns the index of the largest non-NULL
					   member of the array */
	int LongestRow() const;		/* Finds the longest row and returns its largest index (which is size -1 ). */

	void PreSize(int);
	void PreSize(int, int);

	void Squeeze(int);		/* Delete this index, move everything above it down one. */

	void Skootch(int);		/* Move everything above it up one. */


	void Zap(int index);		/* Wipe out the indicated row - free its memory. */
	void Zap();			/* Wipe out all contents and free all memory. */

        void SetStepSize(int new_step) {step = new_step; } /* change the step size after object creation */
        void SetBStepSize(int new_bstep); /* change the step size for the b array, after object creation */

		/* The following methods are for compatibility with PackWord2dArray */
	int GetSize (int index) const		{ return (*this)[index].GetSize (); }
	int16_t *GetArray (int index) const	{ return (*this)[index].GetArray (); }
	int LargestDefined(int index) const	{ return (*this)[index].LargestDefined (); }
	void SetSize (int index, int num)	{ (*this)[index].PreSize (num - 1); }

};				       /* Class VInt16_2dArray */






/*-------------------------------------------
	Class VFloatArray
  -------------------------------------------*/

class VFloatArray 
/*
 *	A shared, resizeable array of floats
 *
 */
{
	private:
		float *Array;	/* the location of the array in memory */
		int Length;	/* the length of the array */
		int StepSize;	/* how large of a step should be taken in resizing the VFloatArray */
		float DefaultValue;

		void Resize(int size);	/* resizes the array to be size elements long */
	public:
        typedef float type;
                // the following constructors are used to replace the FloatArray object when
                // it is used for the stand alone pattern compiler.
		VFloatArray(float default_value = 0.0, int step_size = 1, int start_size = 0);
		VFloatArray(const VFloatArray&);
		~VFloatArray();

		float GetDefault()		const	{ return DefaultValue; };
		float &operator[](int i);			/* returns the ith element */
                float &operator[](int i) const; /*Similar to operator[], but is const  */
		float GetData(int i) const;	/* Similar to operator[], but returns by value, and is const (won't resize) */
		int operator==(const VFloatArray &) const;	/* Compares data only (not private members such as StepSize). */
		int operator!=(const VFloatArray &) const;
		VFloatArray& operator=(const VFloatArray &);
		int GetSize() const	{ return Length; }
		int LargestDefined() const;	/* returns the highest index whose value is not equal to the default value */
		float *GetArray() const	{ return Array; }

		void Zap(int index)			{ (*this)[index] = DefaultValue; };
		void PreSize(int index) 		{ (void)(*this)[index]; };
};

/*-------------------------------------------
	Class VDoubleArray
  -------------------------------------------*/

class VDoubleArray 
/*
 *	A shared, resizeable array of doubles
 *
 */
{
	private:
		double *Array;	/* the location of the array in memory */
		int Length;	/* the length of the array */
		int StepSize;	/* how large of a step should be taken in resizing the VDoubleArray */
		double DefaultValue;

		void Resize(int size);	/* resizes the array to be size elements long */
	public:
        typedef double type;
  // the following constructors are used to replace the DoubleArray object when
  // it is used for the stand alone pattern compiler.
		VDoubleArray(const ev_ShmDebugInfo&, double default_value = 0.0, int step_size = 1, int start_size = 0);
		VDoubleArray(double default_value = 0.0, int step_size = 1, int start_size = 0);
		VDoubleArray(const VDoubleArray&);
		~VDoubleArray();

		double GetDefault()		const	{ return DefaultValue; };
		double &operator[](int i);			/* returns the ith element */
                double &operator[](int i) const; /*Similar to operator[], but is const  */
		double GetData(int i) const;	/* Similar to operator[], but returns by value, and is const (won't resize) */
		int operator==(const VDoubleArray &) const;	/* Compares data only (not private members such as StepSize). */
		int operator!=(const VDoubleArray &) const;
		VDoubleArray& operator=(const VDoubleArray &);
		int GetSize() const	{ return Length; }
		int LargestDefined() const;	/* returns the highest index whose value is not equal to the default value */
		double *GetArray() const	{ return Array; }

		void Zap(int index)			{ (*this)[index] = DefaultValue; };
		void Zap();				/* sets all data to DefaultValue, does not free memory */
		void PreSize(int index) 		{ (void)(*this)[index]; };
};


/*-------------------------------------------
	Class VDouble2dArray
  -------------------------------------------*/

class VDouble2dArray {
    private:
	VIntPtrArray List;
	double def_value;
	int step;
	int start;
    public:
        typedef double type;

	VDouble2dArray (double default_value = 0.0, int a_step_size = 1, int a_start_size = 0,
			int b_step_size = 0, int b_start_size = 0);
  // the following constructors are used to replace the Double2dArray object when
  // it is used for the stand alone pattern compiler.
	VDouble2dArray (const ev_ShmDebugInfo&, double default_value = 0.0, int a_step_size = 1, int a_start_size = 0,
			int b_step_size = 0, int b_start_size = 0);

	VDouble2dArray(const VDouble2dArray &array);
		
	~VDouble2dArray ();		/* The user is responsible for free()ing whatever
					   s/he puts in the array! */

	VDoubleArray &operator[] (int index);	/* This is the normal way a user uses this class.
					Using this[a][b] acts as a 2d array lookup and returns
					what VDouble2dArray::operator[] does. */

	const VDoubleArray &operator[] (int index) const;	// this is the const version nothing in the class is modified
							// no resize, no pre-allocation.

	int GetSize () const {		/* Returns how long the list is (as presently allocated -
				          may be longer then the highest index used) */
		return List.GetSize();
		    };


	void PreSize(int, int);

	void Zap();			/* Wipe out all contents and free all memory. */

};				       /* Class VDouble2dArray */








/*-------------------------------------------
	Class VirtVPtrArray
  -------------------------------------------*/
class VirtVPtrArray {
    public:
	VirtVPtrArray (int step = 1, int start = 0);
  // the following constructors are used to replace the ShmptrArray object when
  // it is used for the stand alone pattern compiler.
	VirtVPtrArray (const ev_ShmDebugInfo&, int step = 1, int start = 0);
#if !defined(TMS)
  VirtVPtrArray (const VirtVPtrArray &, const ev_ShmDebugInfo& the_info /* = BASE_SHMINFO */);
#endif
	~VirtVPtrArray ();

	VirtVPtrArray &operator = (const VirtVPtrArray &);
	int operator == (const VirtVPtrArray &) const;
	int operator != (const VirtVPtrArray &) const;
	int LargestDefined () const;
	VirtPtr &operator[] (int ii);
	const VirtPtr &operator[] (int ii) const;
	int FindEmpty (int start = 0);
	void Compress ();
	void Squeeze (int index);
	void Skootch (int index);
	void Zap (int index);
	void Zap ();
	void Clear();
	void PreSize (int index);
        void PreSizeExact (int index);

	VirtPtr *GetArray () const;
	int GetSize () const;
 
	int FindPtr (const VirtPtr &) const;
	int Find (const void* ) const;
    private:
	VIntPtrArray List;
};

inline VirtVPtrArray::VirtVPtrArray (const ev_ShmDebugInfo& db, int step, int start)	: List (db, 0, step, start)	{ };
inline VirtVPtrArray::VirtVPtrArray (int step, int start)	: List (0, step, start)	{ };
inline VirtVPtrArray::~VirtVPtrArray ()							{ };
inline VirtVPtrArray &VirtVPtrArray::operator = (const VirtVPtrArray &other)	{ List = other.List; return *this; };
inline int VirtVPtrArray::operator == (const VirtVPtrArray &other) const	{ return List == other.List; };
inline int VirtVPtrArray::operator != (const VirtVPtrArray &other) const	{ return List != other.List; };
inline int VirtVPtrArray::LargestDefined () const			{ return List.LargestDefined (); };
inline VirtPtr &VirtVPtrArray::operator[] (int ii)			{ return *((VirtPtr *)&(List[ii])); };
inline const VirtPtr &VirtVPtrArray::operator[] (int ii) const	{ return *((VirtPtr *)&(((VirtVPtrArray *)this)->List[ii])); };
inline int VirtVPtrArray::FindEmpty (int start)				{ return List.FindEmpty (start); };
inline void VirtVPtrArray::Squeeze (int index)				{ List.Squeeze (index); };
inline void VirtVPtrArray::Skootch (int index)				{ List.Skootch (index); };
inline void VirtVPtrArray::Zap (int index)				{ List.Zap (index); };
inline void VirtVPtrArray::Zap ()					{ List.Zap(); };
inline void VirtVPtrArray::Clear ()					{ Zap(); };
inline void VirtVPtrArray::PreSize (int index)				{ List.PreSize (index); };
inline VirtPtr *VirtVPtrArray::GetArray () const			{ return (VirtPtr *)List.GetArray (); };
inline int VirtVPtrArray::GetSize () const				{ return List.GetSize (); };
inline int VirtVPtrArray::Find (const void* ptr) const		        { return List.FindValue (*((int *)&ptr)); };



/*-------------------------------------------
	Class VirtVPtr2dArray
  -------------------------------------------*/
class VirtVPtr2dArray {
    public:
	VirtVPtr2dArray (int step1 = 1, int start1 = 0, int step2 = 1, int start2 = 0);

  // the following constructors are used to replace the ShmptrS2dArray object when
  // it is used for the stand alone pattern compiler.
	VirtVPtr2dArray (const ev_ShmDebugInfo &, int step1 = 1, int start1 = 0, int step2 = 1, int start2 = 0);
	~VirtVPtr2dArray ();
	VirtVPtrArray &operator[] (int index);
	const VirtVPtrArray &operator[] (int index) const;
	int GetSize () const;
	int LargestDefined () const;
	int LongestRow () const;
	void PreSize (int, int);
	void Squeeze (int index);
	void Skootch (int index);
	void Zap (int index);
	void Zap ();

        void SetStepSize(int new_step); /* change the step size after object creation */
        void SetBStepSize(int new_bstep); /* change the step size for the b array, after object creation */

    protected:
	VIntPtr2dArray List;

    private:
        VirtVPtr2dArray(const VirtVPtr2dArray &);
};

inline VirtVPtr2dArray::VirtVPtr2dArray (const ev_ShmDebugInfo & debugInfo, int s1, int s2, int s3, int s4)  : List (debugInfo, 0, s1, s2, s3, s4)	{ };
inline VirtVPtr2dArray::VirtVPtr2dArray (int s1, int s2, int s3, int s4)  : List (0, s1, s2, s3, s4)	{ };
inline VirtVPtr2dArray::~VirtVPtr2dArray ()							{ };
inline VirtVPtrArray &VirtVPtr2dArray::operator[] (int index)		{ return *((VirtVPtrArray *)&(List[index])); };
inline const VirtVPtrArray &VirtVPtr2dArray::operator[] (int index) const	{ return *((VirtVPtrArray *)&(List[index])); };
inline int VirtVPtr2dArray::GetSize () const 				{ return ((VirtVPtr2dArray *)this)->List.GetSize (); };
inline int VirtVPtr2dArray::LargestDefined () const 			{ return ((VirtVPtr2dArray *)this)->List.LargestDefined (); };
inline int VirtVPtr2dArray::LongestRow () const 				{ return ((VirtVPtr2dArray *)this)->List.LongestRow (); };
inline void VirtVPtr2dArray::PreSize (int p1, int p2)			{ List.PreSize (p1, p2); };
inline void VirtVPtr2dArray::Zap ()					{ List.Zap (); };
inline void VirtVPtr2dArray::SetStepSize(int new_step)                   { List.SetStepSize(new_step); }

/*-------------------------------------------
	Class VIntStack
  -------------------------------------------*/
class VIntStack : public VIntArray
{
private:
  int Top;
public:
  // the following constructors are used to replace the IntArray object when
  // it is used for the stand alone pattern compiler.
  VIntStack( const ev_ShmDebugInfo& debug_info /* = BASE_SHMINFO */, int step_size = 1 ) 
         : VIntArray( debug_info, 0, step_size ), Top( 0 ) {}
      
  VIntStack(const VIntStack &istack) : VIntArray(istack), Top(istack.Top) {}
  void Push(int value) { (*this)[Top++] = value; }
  int Pop() { return (Top == 0 ? INT_MIN : (*this)[--Top]); } 
  int GetTop() const { return Top; } 
  void Reset(int ii) { Zap(ii); }
};


//==========================================================
// This is a resizeable array of char* used by PatCompile
// to store the label names, and include files.
//==========================================================
class CharPtrArray
{
  public:
    CharPtrArray (int step = 8, int start_size = 0);
  // the following constructor is used to replace the IntArray object when used in the
  // Stand Alone pattern compiler.
    CharPtrArray (const ev_ShmDebugInfo&, int step = 8, int start_size = 0);
    ~CharPtrArray ();
    
    char * &operator[] (int index);
    const char * &operator[] (int index) const;
    
    int LargestDefined () const;
    int GetSize () const;
    char **GetArray () const;
    
    // Presize to have atleast index elements
    void PreSize (int index) const;
    void Zap ();
  private:
    char **List;
    int Size;
    int Step;
    
    void Resize (int index) const;
};
inline int CharPtrArray::GetSize () const			{ return Size; };
inline char **CharPtrArray::GetArray () const			{ return List; };
inline void CharPtrArray::PreSize (int index) const		{ Resize (index); };

//------------------------------------------------------------------------------
class ConstCharPtrArray
{
  public:
    ConstCharPtrArray (int step = 8, int start_size = 0);
  // the following constructor is used to replace the IntArray object when used in the
  // Stand Alone pattern compiler.
    ConstCharPtrArray (const ev_ShmDebugInfo&, int step = 8, int start_size = 0);
    ~ConstCharPtrArray ();
    
    const char* &operator[] (int index);
    const char* &operator[] (int index) const;
    
    int LargestDefined () const;
    int GetSize () const;
    const char** GetArray () const;
    
    void PreSize (int index) const;
    void Zap ();
  private:
    const char **List;
    int Size;
    int Step;
    
    void Resize (int index) const;
};
inline int ConstCharPtrArray::GetSize () const			      { return Size; };
inline const char** ConstCharPtrArray::GetArray () const		{ return List; };
inline void ConstCharPtrArray::PreSize (int index) const		{ Resize (index); };


//==========================================================
// Resizable array of Bits. (All Bits unset by default)
//==========================================================
class VBitArray :public VIntArray {

 public:
  VBitArray(int step_size = 32, int start_size = 0):
    VIntArray(0, (step_size - 1)/32 +1, (start_size == 0) ? 0 : (start_size-1)/32 +1) {}
  
  VBitArray(const ev_ShmDebugInfo& di, int step_size = 32, int start_size = 0):
    VIntArray(di, 0, (step_size - 1)/32 +1, (start_size == 0) ? 0 : (start_size-1)/32 +1) {}
  
  // constructor to create a VBitArray from an array of 32 bits words. step size
  // is in terms of num words.
  VBitArray(const int* data, int num_words, int step_size = 1):
    VIntArray(data, num_words, 0, step_size) {}

  VBitArray(const VBitArray& other):
    VIntArray(other) {}

#if !defined(TMS)
  VBitArray(const VBitArray& other, const ev_ShmDebugInfo& debug_info /* = BASE_SHMINFO */):
    VIntArray(other, debug_info) {}
#endif
  ~VBitArray() {}

  // sets the bit at the specified index.
  void SetBit (int index, boolean value);
  
  // returns the value the bit at the specified index.
  boolean GetBit (int index) const;

  // reset all bits to initial default values (0).
  void ClearBits() { VIntArray::Zap(); }

  /* Compares data only (not private members such as StepSize). */
  int operator==(const VBitArray & other) const { return VIntArray::operator==(other); }
  int operator!=(const VBitArray & other) const { return VIntArray::operator!= (other); }
  boolean operator<=(const VIntArray& other) const;
  bool operator<(const VIntArray& other) const;
  
  VBitArray& operator=(const VBitArray &other)  { return (VBitArray&) VIntArray::operator=(other); }
  int GetSize() const	{ return VIntArray::GetSize()*32; }
  
  // returns the highest index whose value is not equal to 0
  int LargestDefined() const;	
  
  void PreSize(int index)			{ (void)(*this)[index/32]; };
  
 private:
   
};


//==========================================================
// Iterator to iterate through the bits that are a set in a
// VBitArray. The bits are returned from the largest defined
// down to bit 0.
//==========================================================
class VBitIterator {
 public:
  VBitIterator (VBitArray& bit_array): bitarray(bit_array) { empty = (bitarray.LargestDefined() == -1); bitnum = bitarray.LargestDefined(); }
  ~VBitIterator() { }

  //-------------------------------------------------------------------
  // Finds the next bit that is set in the BitArray.
  // Returns TRUE if it found a bit set, and FALSE if there are no
  // more bits set.
  //-------------------------------------------------------------------
  int Next();

  //-------------------------------------------------------------------
  // Returns the Bit Number found by the previous call to Next();
  //-------------------------------------------------------------------
  int GetBitNumber() { return bitnum+1; }

  //-------------------------------------------------------------------
  // Resets the iterator to start searching for the first bit that is
  // set.
  //-------------------------------------------------------------------
  void Reset() {bitnum = bitarray.LargestDefined(); }

 private:
  VBitArray& bitarray;
  int bitnum;
  boolean empty;
};

// ---------------------------------------------------------------------------

// This class is similar to the CharPtrArray above, but the consumer of the
// class is *not* responsible for freeing up strings that are submitted.
class VirtStringArray
{
public:
    VirtStringArray(const ev_ShmDebugInfo&,int step_size = 1, int start_size = 0);
    ~VirtStringArray();
    
    void Submit(int index, const char* string);
    void Clear(int index);
    const char* Get(int index) const;
    const char* operator[](int index) const;
    // returns the highest index whose value is not equal to 0
    int LargestDefined() const;
    // Presize to have atleast index elements
    void PreSize (int index);

private:
    CharPtrArray Array;

    VirtStringArray(const VirtStringArray&); // Copy costructor (not implemented)
    VirtStringArray& operator=(const VirtStringArray&); // Assignment operator (not implemented)
}; // class VirtStringArray

// ---------------------------------------------------------------------------

class VirtString2DArray
{
public:
    VirtString2DArray(const ev_ShmDebugInfo& debugInfo);
    ~VirtString2DArray();

    VirtStringArray& operator[](int row);
    const VirtStringArray& operator[](int row) const;
    int GetSize() const;

private:
    VIntPtrArray List;

    VirtString2DArray (const VirtString2DArray &other); // Copy constructor (Not implemented)
    VirtString2DArray &operator= (const VirtString2DArray &other); // Assignement operator (Not implemented)
};

// ---------------------------------------------------------------------------


