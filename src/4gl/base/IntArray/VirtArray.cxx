#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <cinttypes> //32_to_64_porting
#include <dev/VirtArray.h>
#include <primitives.h>
#include <ShmDebugInfo.hxx>

#if defined (STAND_ALONE)
#include <SAPatCompile/BaseVirtObject.hxx>
const int BaseVirtObject::indent_step = 4;
VirtPtr VPTRNULL;
#endif // #if defined (STAND_ALONE)


inline void intcpy (int *to, const int *from, int num_words) {
    memcpy (to, from, num_words * sizeof (int));
}
inline void int64cpy (int64_t *to, const int64_t *from, int num_words) {
    memcpy (to, from, num_words * sizeof (int64_t));
}

inline void int8cpy (int8 *to, const int8 *from, int num_words) {
    memcpy (to, from, num_words * sizeof (int8));
}
inline void int16cpy (int16 *to, const int16 *from, int num_words) {
    memcpy (to, from, num_words * sizeof (int16));
}
inline void floatcpy (float *to, const float *from, int num_words) {
    memcpy (to, from, num_words * sizeof (float));
}
inline void doublecpy (double *to, const double *from, int num_words) {
    memcpy (to, from, num_words * sizeof (double));
}



VirtChPtr::
VirtChPtr( const char *p, const ev_ShmDebugInfo& db):VirtPtr(NULL)
{
     if (p != NULL) strcpy(p,db);
}


VIntArray::
VIntArray (const ev_ShmDebugInfo&, int default_value, int step_size, int start_size)
{
    tr_assert (start_size >= 0);

    Array = NULL;
    Length = 0;
    DefaultValue = default_value;
    StepSize = step_size;

    Resize (start_size - 1);
}

VIntArray::VIntArray (int default_value, int step_size, int start_size)
{
    tr_assert (start_size >= 0);

    Array = NULL;
    Length = 0;
    DefaultValue = default_value;
    StepSize = step_size;

    Resize (start_size - 1);
}

VIntArray::
VIntArray (const ev_ShmDebugInfo&, const int *new_data, int num_elements, int default_value, int step_size):

Array (NULL),
Length (0),
StepSize (step_size),
DefaultValue (default_value)
{
    tr_assert (num_elements >= 0);
    tr_assert (new_data == NULL ? num_elements == 0 : 1);

    if (num_elements > 0) {
        Resize (num_elements - 1);
        int *data = GetArray ();

        tr_assert (data != NULL);
        intcpy (data, new_data, num_elements);
    }
};

VIntArray::VIntArray (const int *new_data, int num_elements, int default_value, int step_size):
Array (NULL),
Length (0),
StepSize (step_size),
DefaultValue (default_value)
{
    tr_assert (num_elements >= 0);
    tr_assert (new_data == NULL ? num_elements == 0 : 1);

    Resize (num_elements - 1);
    int *data = GetArray ();

    tr_assert (data != NULL);
    intcpy (data, new_data, num_elements);
};

/*-------------------------------------------
	VIntArray(&) [Copy constructor]
  -------------------------------------------*/
VIntArray::
VIntArray (const VIntArray & ia, const ev_ShmDebugInfo&):

Array (NULL),
Length (0),
StepSize (ia.StepSize),
DefaultValue (ia.DefaultValue)
{
    tr_assert (ia.Length >= 0);

    if (ia.Length > 0) {
	Resize (ia.Length - 1);			/* Resize points to last index */
	int *from_data = ia.GetArray ();
	int *to_data = GetArray ();

	tr_assert (from_data != NULL);
	tr_assert (to_data != NULL);
	intcpy (to_data, from_data, Length);
    }
};


/*-------------------------------------------
	VIntArray(&) [Copy constructor]
  -------------------------------------------*/
VIntArray::
VIntArray (const VIntArray & ia):

Array (NULL),
Length (0),
StepSize (ia.StepSize),
DefaultValue (ia.DefaultValue)
{
    tr_assert (ia.Length >= 0);

    if (ia.Length > 0) {
	Resize (ia.Length - 1);			/* Resize points to last index */
	int *from_data = ia.GetArray ();
	int *to_data = GetArray ();

	tr_assert (from_data != NULL);
	tr_assert (to_data != NULL);
	intcpy (to_data, from_data, Length);
    }
};



/*-------------------------------------------
	~VIntArray()
  -------------------------------------------*/
VIntArray::
~VIntArray ()
{
    if (Array != NULL) {
	delete[] Array;
	Array = NULL;
	Length = 0;
    }
}

/*-------------------------------------------
	VIntArray=()
  -------------------------------------------*/
VIntArray& VIntArray::
operator= (const VIntArray& other)
{
    if (this == &other)
	return *this;

    StepSize = other.StepSize;

    tr_assert (other.Length >= 0);

    DefaultValue = other.DefaultValue;
    if (other.Length > 0) {
	Resize (other.Length - 1);                 /* Resize points to last index */
	int *from_data = other.GetArray ();
	int *to_data = GetArray ();

	tr_assert (from_data != NULL);
	tr_assert (to_data != NULL);
	intcpy (to_data, from_data, other.Length);
    }
    // In case current array was already larger than other array,
    // we need to clear the remaining elements by setting DefaultValue
    // in all of them.
    if (Length > other.Length) {
	// Note : Need to initialize individual elements with DefaultValue,
	//        since the DefaultValue is sizeof (int) and not just one byte.
	int *to_data = GetArray ();
	tr_assert (to_data != NULL);
	for (int ii = other.Length; ii < Length; ii++)
	    to_data[ii] = DefaultValue;
    }
    return *this;
}; /* VIntArray=() */


/*-------------------------------------------
	VIntArray==()
  -------------------------------------------*/
int VIntArray::
 operator == (const VIntArray & other) const {
    if (this == &other)
	return 1;
    int my_largest = LargestDefined ();
    int other_largest = other.LargestDefined ();

    if (my_largest != other_largest)
	return 0;
/*    if (my_largest == 0)			HELP Neela!! I don't get it! */
/*	return 1; */
    int *my_data = GetArray ();
    int *other_data = other.GetArray ();

    if (my_data == other_data)	       /* May both be NULL?? */
	return 1;

    if (my_data == NULL)
	return 0;
    if (other_data == NULL)
	return 0;

    return memcmp (my_data, other_data, (my_largest+1) * sizeof (int)) == 0;
};				       /* VIntArray==() */


/*-------------------------------------------
	VIntArray!=()
  -------------------------------------------*/
int VIntArray::
 operator != (const VIntArray & other) const {
    return !operator == (other);
};				       /* operator!= () */

static int ev_GetNextStepSize (int rule, int length)
{
    if (rule > 0) 
	return rule;				/* Mistake that this was called */

    int limit = 1 << (0 - rule);		/* 2 to the nth power for the limit for flat realloc */
    if (limit <= 1)  				/* zero identifies no limit */
	limit = 0x7FFFFFFF;
    int next = length << 1;
    if (next < 1)				/* protection */
	next = (length < 1) ? 1 : length;
    if (next > limit)				/* cap off reallocs at limit */
	next = limit;
    return next;
}

void VIntArray::
Resize (int required_index)
{

    if (required_index >= Length) {
	int step_size = (StepSize > 0) ? StepSize : ev_GetNextStepSize (StepSize, Length);
    	int required_size = (required_index < 0) ? 0 : (((int) (required_index / step_size)) + 1) * step_size;

	if (Length == 0) {
	    if( Array != NULL )
	    	tr_assert (Array == NULL);
	    Array = new int[required_size];
	    tr_assert (Array != NULL);
	}
	else {
	    int *Atemp = new int[required_size];
	    intcpy (Atemp, Array, Length);
	    delete[] Array;
	    Array = Atemp;
	}
	int temp = Length;

	Length = required_size;
	for (int ii = temp; ii < Length; ii++)
	    Array[ii] = DefaultValue;
    }
}

void VIntArray::
PreSizeExact (int required_index) 
{
  int saved_step_size = StepSize;
  // ignore current step size, make sure the array is big enough
  // to hold data in required_index;

  this->StepSize = 1;
  this->Resize (required_index);
  
  // put the step size back so the array resizes using the step
  // size if a resize is required.
  this->StepSize = saved_step_size;
}

int &VIntArray::
 operator[] (int ii) {
    EV_ASSERT1(ii >= 0,"VIntArray[] illegal index %d", ii);
    if (ii >= Length) {
	Resize (ii);
    }
    return (*(Array + ii));
}

int &VIntArray::
operator[] (int ii) const
{
    EV_ASSERT1(ii >= 0,"VIntArray[] illegal index %d", ii);
    if (ii >= Length) {
        VIntArray *nc = (VIntArray *)this;
        nc->Resize (ii);     //Cheating in order to call non_const Resize()
                            //from within a const member function  Neela 8/12/93
    }

    return (*(Array + ii));
}

int VIntArray::
GetData(int index) const
{
    if ( (index < 0) || (index >= Length) )
	return DefaultValue;

    return Array[index];
}


int VIntArray::
FindEmpty(int start)
{
    int max_index = GetSize();
    int *ptr = GetArray();
    for(int index = start; index < max_index; index++) /* find it within the list */
	if (ptr[index] == DefaultValue)
		return index;
    if (start > max_index) max_index = start;		/* want to start at user's slot */
    if ((*this)[max_index] == DefaultValue) {	/* if all full, then expand the list */
	return(max_index);
    }

    EV_ASSERT4(0,"Not allocating DefaultValues: VIntArray::FindEmpty(%d), max_index=%d, Default=%d, Value=%d",
	start, max_index, DefaultValue, GetData(max_index) );
    return -1;
}

void
 VIntArray::
Skootch (int index)
/*
 *      Move everything from position index on one cell to the right
 *      and nullify the entry at position index.
 *
 */
{
    tr_assert (index >= 0);
    int size = GetSize();
    if (index < size) {
        auto *ptr = GetArray();
        if (ptr[size-1] != DefaultValue)
        {    
          Resize(size);
          ptr = GetArray();
        }
        else
          --size;
        std::copy_backward(&ptr[index], &ptr[size], &ptr[size+1]);
        ptr[index] = DefaultValue;
    }
}				       /* Skootch() */

void
 VIntArray::
Squeeze (int index)
/*
 *      Move everything to the right of position index one cell
 *      to the left overwriting position index.
 *
 */
{
    tr_assert (index >= 0);
    int size = GetSize();
    int *ptr = GetArray();

    if (index < size) {
	for (int jj = index; jj < size - 1; jj++)
	    ptr[jj] = ptr[jj + 1];
	ptr[size - 1] = DefaultValue;
    }


}				       /* Squeeze() */

int VIntArray::
LargestDefined () const
{
    EV_ASSERT0( this != NULL, "VIntArray::LargestDefined(): this is NULL!" );
    int ii = GetSize() - 1;
    int *ptr = GetArray ();
    EV_ASSERT1( (ii==-1) || (ptr != NULL), "VIntArray::LargestDefined(): GetArray return NULL, but GetSize() is %d", ii+1);

    while ((ii >= 0) && (ptr[ii] == DefaultValue))
	ii--;
    return ii;
}


int VIntArray::
FindValue(int value, int which_instance) const
{
	int count = 0;
	int *ptr = GetArray();
	for (int ii = 0; ii < GetSize(); ii++) {
		if ((ptr[ii] == value) && (++count == which_instance))
			return ii;
	}
	return -1;
}

int VIntArray::
Max(int start, int stop)
{
	int max_value = 0x80000000;		/* start off at the smallest value so everything is bigger */
	int max_index = start;
	for (int ii = start; ii <= stop; ii++) {
		if ((*this)[ii] > max_value) {
			max_value = (*this)[ii];
			max_index = ii;
		}
	}
	return max_index;
}

int VIntArray::
Min(int start, int stop)
{
	int min_value = 0x7fffffff;		/* start off at the largest value so everything is smaller */
	int min_index = start;
	for (int ii = start; ii <= stop; ii++) {
		if ((*this)[ii] < min_value) {
			min_value = (*this)[ii];
			min_index = ii;
		}
	}
	return min_index;
}

int VIntArray::
StickIt(int value)
{
	int where = FindEmpty();
	(*this)[where] = value;
	return where;
}


void VIntArray::
Zap()
{
    int *ptr = GetArray ();
    for (int ii = 0; ii < GetSize (); ii++)
	ptr[ii] = GetDefault ();
}

/* ***************************************************************************** */
/* ***************************************************************************** */

VInt64Array::
VInt64Array (const ev_ShmDebugInfo&, int64_t default_value, int step_size, int start_size)
{
    tr_assert (start_size >= 0);

    Array = NULL;
    Length = 0;
    DefaultValue = default_value;
    StepSize = step_size;

    Resize (start_size - 1);
}

VInt64Array::VInt64Array (int64_t default_value, int step_size, int start_size)
{
    tr_assert (start_size >= 0);

    Array = NULL;
    Length = 0;
    DefaultValue = default_value;
    StepSize = step_size;

    Resize (start_size - 1);
}


/*-------------------------------------------
	VInt64Array(&) [Copy constructor]
  -------------------------------------------*/
VInt64Array::
VInt64Array (const VInt64Array & ia):

Array (NULL),
Length (0),
StepSize (ia.StepSize),
DefaultValue (ia.DefaultValue)
{
    tr_assert (ia.Length >= 0);

    if (ia.Length > 0) {
	Resize (ia.Length - 1);			/* Resize points to last index */
	int64_t *from_data = ia.GetArray ();
	int64_t *to_data = GetArray ();

	tr_assert (from_data != NULL);
	tr_assert (to_data != NULL);
	int64cpy (to_data, from_data, Length);
    }
};



/*-------------------------------------------
	~VInt64Array()
  -------------------------------------------*/
VInt64Array::
~VInt64Array ()
{
    if (Array != NULL) {
	delete[] Array;
	Array = NULL;
	Length = 0;
    }
}

/*-------------------------------------------
	VInt64Array=()
  -------------------------------------------*/
VInt64Array& VInt64Array::
operator= (const VInt64Array& other)
{
    if (this == &other)
	return *this;

    StepSize = other.StepSize;

    tr_assert (other.Length >= 0);

    DefaultValue = other.DefaultValue;
    if (other.Length > 0) {
	Resize (other.Length - 1);                 /* Resize points to last index */
	int64_t *from_data = other.GetArray ();
	int64_t *to_data = GetArray ();

	tr_assert (from_data != NULL);
	tr_assert (to_data != NULL);
	int64cpy (to_data, from_data, other.Length);
    }
    // In case current array was already larger than other array,
    // we need to clear the remaining elements by setting DefaultValue
    // in all of them.
    if (Length > other.Length) {
	// Note : Need to initialize individual elements with DefaultValue,
	//        since the DefaultValue is sizeof (int) and not just one byte.
	int64_t *to_data = GetArray ();
	tr_assert (to_data != NULL);
	for (int ii = other.Length; ii < Length; ii++)
	    to_data[ii] = DefaultValue;
    }
    return *this;
}; /* VInt64Array=() */


/*-------------------------------------------
	VInt64Array==()
  -------------------------------------------*/
int VInt64Array::
 operator == (const VInt64Array & other) const {
    if (this == &other)
	return 1;
    int my_largest = LargestDefined ();
    int other_largest = other.LargestDefined ();

    if (my_largest != other_largest)
	return 0;
/*    if (my_largest == 0)			HELP Neela!! I don't get it! */
/*	return 1; */
    int64_t *my_data = GetArray ();
    int64_t *other_data = other.GetArray ();

    if (my_data == other_data)	       /* May both be NULL?? */
	return 1;

    if (my_data == NULL)
	return 0;
    if (other_data == NULL)
	return 0;

    return memcmp (my_data, other_data, (my_largest+1) * sizeof (int64)) == 0;
};				       /* VInt64Array==() */


/*-------------------------------------------
	VInt64Array!=()
  -------------------------------------------*/
int VInt64Array::
 operator != (const VInt64Array & other) const {
    return !operator == (other);
};				       /* operator!= () */


void VInt64Array::
Resize (int required_index)
{

    if (required_index >= Length) {
	int step_size = (StepSize > 0) ? StepSize : ev_GetNextStepSize (StepSize, Length);
    	int required_size = (required_index < 0) ? 0 : (((int) (required_index / step_size)) + 1) * step_size;

	if (Length == 0) {
	    if( Array != NULL )
	    	tr_assert (Array == NULL);
	    Array = new int64[required_size];
	    tr_assert (Array != NULL);
	}
	else {
	    int64 *Atemp = new int64[required_size];
	    int64cpy (Atemp, Array, Length);
	    delete[] Array;
	    Array = Atemp;
	}
	int temp = Length;

	Length = required_size;
	for (int ii = temp; ii < Length; ii++)
	    Array[ii] = DefaultValue;
    }
}
int64_t &VInt64Array::
 operator[] (int ii) {
    EV_ASSERT1(ii >= 0,"VInt64Array[] illegal index %d", ii);
    if (ii >= Length) {
	Resize (ii);
    }
    return (*(Array + ii));
}

int64_t &VInt64Array::
operator[] (int ii) const
{
    EV_ASSERT1(ii >= 0,"VInt64Array[] illegal index %d", ii);
    if (ii >= Length) {
        VInt64Array *nc = (VInt64Array *)this;
        nc->Resize (ii);     //Cheating in order to call non_const Resize()
                            //from within a const member function  Neela 8/12/93
    }

    return (*(Array + ii));
}

int64_t VInt64Array::
GetData(int index) const
{
    if ( (index < 0) || (index >= Length) )
	return DefaultValue;

    return Array[index];
}

int VInt64Array::
FindEmpty(int start)
{
    int max_index = GetSize();
    int64_t *ptr = GetArray();
    for(int index = start; index < max_index; index++) /* find it within the list */
	if (ptr[index] == DefaultValue)
		return index;
    if (start > max_index) max_index = start;		/* want to start at user's slot */
    if ((*this)[max_index] == DefaultValue) {	/* if all full, then expand the list */
	return(max_index);
    }

    EV_ASSERT4(0,"Not allocating DefaultValues: VInt64Array::FindEmpty(%d), max_index=%d, Default=%" __PRI64_PREFIX "d, Value=%" __PRI64_PREFIX "d",
	start, max_index, DefaultValue, GetData(max_index) ); //32_to_64_porting
    return -1;
}

void
 VInt64Array::
Skootch (int index)
/*
 *      Move everything from position index on one cell to the right
 *      and nullify the entry at position index.
 *
 */
{
    tr_assert (index >= 0);
    int size = GetSize();

    if (index < size) {
        auto *ptr = GetArray();
        if (ptr[size-1] != DefaultValue)
        {    
          Resize(size);
          ptr = GetArray();
        }
        else
          --size;
        std::copy_backward(&ptr[index], &ptr[size], &ptr[size+1]);
        ptr[index] = DefaultValue;
    }
}				       /* Skootch() */

void
 VInt64Array::
Squeeze (int index)
/*
 *      Move everything to the right of position index one cell
 *      to the left overwriting position index.
 *
 */
{
    tr_assert (index >= 0);
    int size = GetSize();
    int64_t *ptr = GetArray();

    if (index < size) {
	for (int jj = index; jj < size - 1; jj++)
	    ptr[jj] = ptr[jj + 1];
	ptr[size - 1] = DefaultValue;
    }
}				       /* Squeeze() */

int VInt64Array::
LargestDefined () const
{
    EV_ASSERT0( this != NULL, "VInt64Array::LargestDefined(): this is NULL!" );
    int ii = GetSize() - 1;
    int64_t *ptr = GetArray ();
    EV_ASSERT1( (ii==-1) || (ptr != NULL), "VInt64Array::LargestDefined(): GetArray return NULL, but GetSize() is %d", ii+1);

    while ((ii >= 0) && (ptr[ii] == DefaultValue))
	ii--;
    return ii;
}

int VInt64Array::
FindValue(int64 value, int which_instance) const
{
	int count = 0;
	int64_t *ptr = GetArray();
	for (int ii = 0; ii < GetSize(); ii++) {
		if ((ptr[ii] == value) && (++count == which_instance))
			return ii;
	}
	return -1;
}

void VInt64Array::
Zap()
{
    int64_t *ptr = GetArray ();
    for (int ii = 0; ii < GetSize (); ii++)
	ptr[ii] = GetDefault ();
}

/* ***************************************************************************** */
/* ***************************************************************************** */



/*-------------------------------------------
	VInt2dArray() constructor
  -------------------------------------------*/
VInt2dArray::
VInt2dArray (const ev_ShmDebugInfo& db, int default_value, int a_step, int a_start, int b_step, int b_start) :
	List (db, 0, a_step, a_start),

	def_value (default_value),
	step (a_step),
	start (a_start),
	bstep (b_step),
	bstart(b_start)
{
};

VInt2dArray::VInt2dArray (int default_value, int a_step, int a_start, int b_step, int b_start) :
	List (0, a_step, a_start),
	def_value (default_value),
	step (a_step),
	start (a_start),
	bstep (b_step),
	bstart(b_start)
{
}

/*-------------------------------------------
	VInt2dArray(const VInt2dArray &array)
  -------------------------------------------*/
VInt2dArray::
VInt2dArray(const VInt2dArray &array, const ev_ShmDebugInfo&) :

	List (array.List),
	def_value(array.def_value),
	step(array.step),
	start(array.start),
	bstep (array.bstep),
	bstart(array.bstart)
{
	int size = array.List.GetSize();
	if (size > 0)
	    (void) List[size - 1];
	for (int ii = 0; ii < size; ii++) {
	  // 32_to_64_porting
		if (array.List[ii] != 0)
			List[ii] = reinterpret_cast<intptr_t>(new VIntArray (*((VIntArray *) array.List[ii])));
	}
}

VInt2dArray::
VInt2dArray(const VInt2dArray &array) :

	List (array.List),
	def_value(array.def_value),
	step(array.step),
	start(array.start),
	bstep (array.bstep),
	bstart(array.bstart)
{
	int size = array.List.GetSize();
	if (size > 0)
	    (void) List[size - 1];
	for (int ii = 0; ii < size; ii++) {
	  // 32_to_64_porting
		if (array.List[ii] != 0)
			List[ii] = reinterpret_cast<intptr_t>(new VIntArray (*((VIntArray *) array.List[ii])));
	}
}
 



/*-------------------------------------------
	VInt2dArray() destructor
  -------------------------------------------*/
VInt2dArray::
~VInt2dArray ()
{
    Zap ();    
};


/*-------------------------------------------
	const VInt2dArray::operator[] const
  -------------------------------------------*/
const VIntArray & VInt2dArray::
operator[] (int index) const {
    EV_ASSERT1 (index >= 0, "const VInt2dArray::operator[] const invalid index %d", index);

    VIntArray *ptr = (VIntArray *) (List[index]);
    if (ptr == NULL) {
	ptr = new VIntArray (BASE_SHMINFO, def_value, bstep, bstart);
	// 32_to_64_porting
	((VInt2dArray *) this) -> List[index] = reinterpret_cast<intptr_t>(ptr);
    }
    return *ptr;
};

/*-------------------------------------------
	VInt2dArray::operator[]
  -------------------------------------------*/
VIntArray & VInt2dArray::
operator[] (int index) {
    EV_ASSERT1 (index >= 0, "VInt2dArray::operator[] invalid index %d", index);

    VIntArray *ptr = (VIntArray *) (List[index]);
    if (ptr == NULL) {
	ptr = new VIntArray (BASE_SHMINFO, def_value, bstep, bstart);
	// 32_to_64_porting
	List[index] = reinterpret_cast<intptr_t>(ptr);
    }
    return *ptr;
};

/*-------------------------------------------
	VInt2dArray::LargestDefined()
  -------------------------------------------*/
int VInt2dArray::
LargestDefined () const
{
    return List.LargestDefined ();
}


/*-------------------------------------------
	VInt2dArray::LongestRow()
  -------------------------------------------*/
int VInt2dArray::
LongestRow () const
{

    int max_index = LargestDefined ();
    int longest_row = -1;

    for (int index = 0; index <= max_index; index++) {
	VIntArray *ptr = (VIntArray *) List[index];
	if (ptr != NULL) {
	    int row_size = ptr -> LargestDefined ();
	    if (row_size > longest_row)
	        longest_row = row_size;
	}
    }
    return longest_row;
}

/*-------------------------------------------
	VInt2dArray::PreSize()
  -------------------------------------------*/
void VInt2dArray::
PreSize (int aa, int bb)
{
    for (int ii = aa; ii >= 0; ii--)
	(void) (*this)[ii][bb];
}

/*-------------------------------------------
	VInt2dArray::Skootch()
  -------------------------------------------*/
void VInt2dArray::
Skootch (int index)
{
    int largest_index = List.LargestDefined ();
    if (index <= largest_index) {
    	List.Skootch (index);
	// 32_to_64_porting
	List[index] = reinterpret_cast<intptr_t>(new VIntArray (BASE_SHMINFO, def_value, bstep, bstart));
    }
}

/*-------------------------------------------
	VInt2dArray::Squeeze()
  -------------------------------------------*/
void VInt2dArray::
Squeeze (int index)
{
    int largest_index = List.LargestDefined ();
    if (index <= largest_index) {
	Zap(index);

	for (int jj = index; jj <= largest_index - 1; jj++)
	    List[jj] = List[jj + 1];
	List[largest_index] = 0;
    }				       /* if largest_index */
}				       /* Squeeze() */

/*-------------------------------------------
        VInt2dArray::Zap()
  -------------------------------------------*/
void VInt2dArray::
Zap (int index)
{
    int largest_index = List.LargestDefined ();
    if ((index <= largest_index) && (List[index] != 0)) {
	VIntArray *ptr = (VIntArray *) List[index];
	delete ptr;
	List[index] = 0;
    }			       /* if List */
};

/*-------------------------------------------
        VInt2dArray::Zap()
  -------------------------------------------*/
void VInt2dArray::
Zap ()
{
        int size = List.GetSize();
        for (int ii = size - 1; ii >= 0; ii--) {
     	    VIntArray *ptr = (VIntArray *) List[ii];
	    if (ptr != NULL) {
		delete ptr;
		List[ii] = 0;
	    }
	}
};



/*-------------------------------------------
        Int2dArray::SetBStepSize()
  -------------------------------------------*/
void VInt2dArray::
SetBStepSize (int new_b_step)
{
        bstep = new_b_step;
	int size = GetSize();
	for (int index = 0; index < size; index++)
	  {
	    if (List[index] != 0) 
	      {
		VIntArray *ptr = (VIntArray *) List[index];
		ptr->SetStepSize(new_b_step);
	      }
	  }
}

/*-------------------------------------------
        VInt2dArray::IsNull()
  -------------------------------------------*/
bool VInt2dArray::
IsNull (int index) const
{
    bool is_null = true;
    if ((index >= 0) && (index < List.GetSize ())) {
	is_null = (((VIntArray *)(List[index])) == NULL);
    } // if ((index >= 0) && ...)
    return (is_null);
} // VInt2dArray::IsNull ()


/* ***************************************************************************** */
/* ***************************************************************************** */


/*-------------------------------------------
	VInt64_2dArray() constructor
  -------------------------------------------*/
VInt64_2dArray::
VInt64_2dArray (const ev_ShmDebugInfo& db, int64_t default_value, int a_step, int a_start, int b_step, int b_start) :
	List (db, 0, a_step, a_start),

	def_value (default_value),
	step (a_step),
	start (a_start),
	bstep (b_step),
	bstart(b_start)
{
};

VInt64_2dArray::VInt64_2dArray (int64_t default_value, int a_step, int a_start, int b_step, int b_start) :
	List (0, a_step, a_start),
	def_value (default_value),
	step (a_step),
	start (a_start),
	bstep (b_step),
	bstart(b_start)
{
}

/*-------------------------------------------
	VInt64_2dArray(const VInt64_2dArray &array)
  -------------------------------------------*/
VInt64_2dArray::
VInt64_2dArray(const VInt64_2dArray &array, const ev_ShmDebugInfo&) :

	List (array.List),
	def_value(array.def_value),
	step(array.step),
	start(array.start),
	bstep (array.bstep),
	bstart(array.bstart)
{
	int size = array.List.GetSize();
	if (size > 0)
	    (void) List[size - 1];
	for (int ii = 0; ii < size; ii++) {
	  // 32_to_64_porting
		if (array.List[ii] != 0)
			List[ii] = reinterpret_cast<intptr_t>(new VInt64Array (*((VInt64Array *) array.List[ii])));
	}
}

VInt64_2dArray::
VInt64_2dArray(const VInt64_2dArray &array) :

	List (array.List),
	def_value(array.def_value),
	step(array.step),
	start(array.start),
	bstep (array.bstep),
	bstart(array.bstart)
{
	int size = array.List.GetSize();
	if (size > 0)
	    (void) List[size - 1];
	for (int ii = 0; ii < size; ii++) {
	  // 32_to_64_porting
		if (array.List[ii] != 0)
			List[ii] = reinterpret_cast<intptr_t>(new VInt64Array (*((VInt64Array *) array.List[ii])));
	}
}
 



//-----------------------------------------------------------------------------------
// recreate a 2d array from the flat data created by the GetFlatArrayData method.
//-----------------------------------------------------------------------------------
VInt64_2dArray::
VInt64_2dArray (int* flat_data, int flat_data_size):
  List(0, 1, 0),
  def_value(-1),
  start(0),
  bstep(1),
  bstart(0)

{
  int index = 0;
  def_value = flat_data[index++];
  int num_rows = flat_data[index++];
  if (num_rows > 0)
    (void) List[num_rows-1];
  for (int row = 0; row < num_rows && index < flat_data_size; row++) {
    int num_cols = flat_data[index++];
    if (num_cols  > 0)
      {
	VInt64Array* row_data = new  VInt64Array (BASE_SHMINFO, def_value, 1, num_cols);
	// 32_to_64_porting
	List[row] = reinterpret_cast<intptr_t>(row_data);
	int64_t* row_data_array = row_data->GetArray();
	for (int col = 0; col < num_cols && index < flat_data_size; col++)
	  row_data_array[col] = flat_data[index++];
      }
  }
}

/*-------------------------------------------
	VInt64_2dArray() destructor
  -------------------------------------------*/
VInt64_2dArray::
~VInt64_2dArray ()
{
    Zap ();    
};


/*-------------------------------------------
	const VInt64_2dArray::operator[] const
  -------------------------------------------*/
const VInt64Array & VInt64_2dArray::
operator[] (int index) const {
    EV_ASSERT1 (index >= 0, "const VInt64_2dArray::operator[] const invalid index %d", index);

    VInt64Array *ptr = (VInt64Array *) (List[index]);
    if (ptr == NULL) {
	ptr = new VInt64Array (BASE_SHMINFO, def_value, bstep, bstart);
	// 32_to_64_porting
	((VInt64_2dArray *) this) -> List[index] = reinterpret_cast<intptr_t>(ptr);
    }
    return *ptr;
};

/*-------------------------------------------
	VInt64_2dArray::operator[]
  -------------------------------------------*/
VInt64Array & VInt64_2dArray::
operator[] (int index) {
    EV_ASSERT1 (index >= 0, "VInt64_2dArray::operator[] invalid index %d", index);

    VInt64Array *ptr = (VInt64Array *) (List[index]);
    if (ptr == NULL) {
	ptr = new VInt64Array (BASE_SHMINFO, def_value, bstep, bstart);
	// 32_to_64_porting
	List[index] = reinterpret_cast<intptr_t>(ptr);
    }
    return *ptr;
};

/*-------------------------------------------
	VInt64_2dArray::LargestDefined()
  -------------------------------------------*/
int VInt64_2dArray::
LargestDefined () const
{
    return List.LargestDefined ();
}

/*-------------------------------------------
	VInt64_2dArray::LongestRow()
  -------------------------------------------*/
int VInt64_2dArray::
LongestRow () const
{

    int max_index = LargestDefined ();
    int longest_row = -1;

    for (int index = 0; index <= max_index; index++) {
	VInt64Array *ptr = (VInt64Array *) List[index];
	if (ptr != NULL) {
	    int row_size = ptr -> LargestDefined ();
	    if (row_size > longest_row)
	        longest_row = row_size;
	}
    }
    return longest_row;
}

/*-------------------------------------------
	VInt64_2dArray::PreSize()
  -------------------------------------------*/
void VInt64_2dArray::
PreSize (int aa, int bb)
{
    for (int ii = aa; ii >= 0; ii--)
	(void) (*this)[ii][bb];
}

/*-------------------------------------------
        VInt64_2dArray::Zap()
  -------------------------------------------*/
void VInt64_2dArray::
Zap ()
{
        int size = List.GetSize();
        for (int ii = size - 1; ii >= 0; ii--) {
     	    VInt64Array *ptr = (VInt64Array *) List[ii];
	    if (ptr != NULL) {
		delete ptr;
		List[ii] = 0;
	    }
	}
};



/* ***************************************************************************** */
/* ***************************************************************************** */

VByteArray::
VByteArray (const ev_ShmDebugInfo&, int8 default_value, int step_size, int start_size)
{
    tr_assert (step_size > 0);
    tr_assert (start_size >= 0);

    Array = NULL;
    Length = 0;
    DefaultValue = default_value;
    StepSize = step_size;

    Resize (start_size - 1);
}

VByteArray::VByteArray (int8 default_value, int step_size, int start_size)
{
    tr_assert (step_size > 0);
    tr_assert (start_size >= 0);

    Array = NULL;
    Length = 0;
    DefaultValue = default_value;
    StepSize = step_size;

    Resize (start_size - 1);
}


/*-------------------------------------------
	VByteArray(&) [Copy constructor]
  -------------------------------------------*/
VByteArray::
VByteArray (const VByteArray & ia):
Array (NULL),
Length (0),
StepSize (ia.StepSize),
DefaultValue (ia.DefaultValue)
{
    tr_assert (StepSize > 0);
    tr_assert (ia.Length >= 0);

    if (ia.Length > 0) {
	Resize (ia.Length - 1);			/* Resize points to last index */
	int8 *from_data = ia.GetArray ();
	int8 *to_data = GetArray ();

	tr_assert (from_data != NULL);
	tr_assert (to_data != NULL);
	int8cpy (to_data, from_data, Length);
    }
};

/*-------------------------------------------
	~VByteArray()
  -------------------------------------------*/
VByteArray::
~VByteArray ()
{
    if (Array != NULL) {
	delete[] Array;
	Array = NULL;
    }
}

/*-------------------------------------------
	VByteArray=()
  -------------------------------------------*/
VByteArray& VByteArray::
operator= (const VByteArray& other)
{
    if (this == &other)
	return *this;

    StepSize = other.StepSize;
    tr_assert (StepSize > 0);

    tr_assert (other.Length >= 0);

    DefaultValue = other.DefaultValue;
    if (other.Length > 0) {
	Resize (other.Length - 1);                 /* Resize points to last index */
	int8 *from_data = other.GetArray ();
	int8 *to_data = GetArray ();

	tr_assert (from_data != NULL);
	tr_assert (to_data != NULL);
	int8cpy (to_data, from_data, Length);
    }
    
   // (Alexk) 09/2003 In case current array was already larger than other array,
   // we need to clear the remaining elements by setting DefaultValue in all of them.
    int8 *to_data = GetArray();
    tr_assert (to_data != NULL);   
    int counter = other.Length;
    for (; counter < Length; counter ++) {
      	to_data[counter] = DefaultValue;    
    }

    return *this;
}; /* VByteArray=() */


/*-------------------------------------------
	VByteArray==()
  -------------------------------------------*/
int VByteArray::
 operator == (const VByteArray & other) const {
    if (this == &other)
	return 1;
    int my_largest = LargestDefined ();
    int other_largest = other.LargestDefined ();

    if (my_largest != other_largest)
	return 0;
/*    if (my_largest == 0)			HELP Neela!! I don't get it! */
/*	return 1; */
    int8 *my_data = GetArray ();
    int8 *other_data = other.GetArray ();

    if (my_data == other_data)	       /* May both be NULL?? */
	return 1;

    if (my_data == NULL)
	return 0;
    if (other_data == NULL)
	return 0;

    return memcmp (my_data, other_data, (my_largest+1) * sizeof (int8)) == 0;
};				       /* VByteArray==() */


/*-------------------------------------------
	VByteArray!=()
  -------------------------------------------*/
int VByteArray::
 operator != (const VByteArray & other) const {
    return !operator == (other);
};				       /* operator!= () */

void VByteArray::
Resize (int required_index)
{
    int required_size = (required_index < 0) ? 0 : (((int) (required_index / StepSize)) + 1) * StepSize;

    if (required_size > Length) {
	if (Length == 0) {
	    tr_assert (Array == NULL);
	    Array = new int8[required_size];
	    tr_assert (Array != NULL);
	}
	else {
	    int8 *Atemp = new int8[required_size];
	    int8cpy (Atemp, Array, Length);
	    delete[] Array;
	    Array = Atemp;
	}
	int temp = Length;

	Length = required_size;
	for (int ii = temp; ii < Length; ii++)
	    Array[ii] = DefaultValue;
    }
}

int8 &VByteArray::
 operator[] (int ii) {
    EV_ASSERT2(ii >= 0,"VByteArray[] illegal index %d, %s", ii, Array);
    if (ii >= Length) {
	EV_ASSERT2 (StepSize > 0, "Illegal index %d, array size fixed at %d.", ii, Length);
	Resize (ii);
    }
    return (*(Array + ii));
}

int8 &VByteArray::
operator[] (int ii) const
{
    EV_ASSERT2(ii >= 0,"VByteArray[] illegal index %d, %s", ii, Array);
    if (ii >= Length) {
        EV_ASSERT2 (StepSize > 0, "Illegal index %d, array size fixed at %d.", ii, Length);
        VByteArray *nc = (VByteArray *)this;
        nc->Resize (ii);     //Cheating in order to call non_const Resize()
                            //from within a const member function  Neela 8/12/93
    }

    return (*(Array + ii));
}


int VByteArray::
LargestDefined () const
{
    EV_ASSERT0( this != NULL, "VByteArray::LargestDefined(): this is NULL!" );
    int ii = GetSize() - 1;
    int8 *ptr = GetArray ();
    EV_ASSERT1( (ii==-1) || (ptr != NULL), "VByteArray::LargestDefined(): GetArray return NULL, but GetSize() is %d", ii+1);

    while ((ii >= 0) && (ptr[ii] == DefaultValue))
	ii--;
    return ii;
}


void VByteArray::
Zap()
{
    int8 *ptr = GetArray ();
    for (int ii = 0; ii < GetSize (); ii++)
	ptr[ii] = GetDefault ();
}

/* ***************************************************************************** */
/* ***************************************************************************** */

/*-------------------------------------------
	VByte2dArray() constructor
  -------------------------------------------*/
VByte2dArray::
VByte2dArray (const ev_ShmDebugInfo& db, int8 default_value, int a_step, int a_start, int b_step, int b_start) :
	List (db, 0, a_step, a_start),
	def_value (default_value),
	step (a_step),
	start (a_start),
	bstep (b_step),
	bstart(b_start)
{
};

VByte2dArray::VByte2dArray (int8 default_value, int a_step, int a_start, int b_step, int b_start) :
	List (0, a_step, a_start),
	def_value (default_value),
	step (a_step),
	start (a_start),
	bstep (b_step),
	bstart(b_start)
{
};

/*-------------------------------------------
	VByte2dArray(const VByte2dArray &array)
  -------------------------------------------*/
VByte2dArray::VByte2dArray(const VByte2dArray &array, const ev_ShmDebugInfo&) :

	List (array.List),
	def_value(array.def_value),
	step(array.step),
	start(array.start),
	bstep (array.bstep),
	bstart(array.bstart)
{
	int size = array.List.GetSize();
	if (size > 0)
	    (void) List[size - 1];
	for (int ii = 0; ii < size; ii++) {
	  // 32_to_64_porting
		if (array.List[ii] != 0)
			List[ii] = reinterpret_cast<intptr_t>(new VByteArray (*((VByteArray *) array.List[ii])));
	}
}



/*-------------------------------------------
	VByte2dArray() destructor
  -------------------------------------------*/
VByte2dArray::
~VByte2dArray ()
{
    Zap ();    
};


/*-------------------------------------------
	const VByte2dArray::operator[] const
  -------------------------------------------*/
const VByteArray & VByte2dArray::
operator[] (int index) const {
    EV_ASSERT1 (index >= 0, "const VByte2dArray::operator[] const invalid index %d", index);

    VByteArray *ptr = (VByteArray *) (List[index]);
    if (ptr == NULL) {
	ptr = new VByteArray (BASE_SHMINFO, def_value, bstep, bstart);
	// 32_to_64_porting
	((VByte2dArray *) this) -> List[index] = reinterpret_cast<intptr_t>(ptr);
    }
    return *ptr;
};

/*-------------------------------------------
	VByte2dArray::operator[]
  -------------------------------------------*/
VByteArray & VByte2dArray::
operator[] (int index) {
    EV_ASSERT1 (index >= 0, "VByte2dArray::operator[] invalid index %d", index);

    VByteArray *ptr = (VByteArray *) (List[index]);
    if (ptr == NULL) {
	ptr = new VByteArray (BASE_SHMINFO, def_value, bstep, bstart);
	// 32_to_64_porting
	List[index] = reinterpret_cast<intptr_t>(ptr);
    }
    return *ptr;
};


/*-------------------------------------------
	VByte2dArray::PreSize()
  -------------------------------------------*/
void VByte2dArray::
PreSize (int aa, int bb)
{
    for (int ii = aa; ii >= 0; ii--)
	(void) (*this)[ii][bb];
}


/*-------------------------------------------
        VByte2dArray::Zap()
  -------------------------------------------*/
void VByte2dArray::
Zap ()
{
        int size = List.GetSize();
        for (int ii = size - 1; ii >= 0; ii--) {
     	    VByteArray *ptr = (VByteArray *) List[ii];
	    if (ptr != NULL) {
		delete ptr;
		List[ii] = 0;
	    }
	}
};


/* ***************************************************************************** */
/* ***************************************************************************** */
/* ***************************************************************************** */
/* ***************************************************************************** */

VInt16Array::
VInt16Array (const ev_ShmDebugInfo&, int16 default_value, int step_size, int start_size)
{
    tr_assert (step_size > 0);
    tr_assert (start_size >= 0);

    Array = NULL;
    Length = 0;
    DefaultValue = default_value;
    StepSize = step_size;

    Resize (start_size - 1);
}

VInt16Array::VInt16Array (int16 default_value, int step_size, int start_size)
{
    tr_assert (step_size > 0);
    tr_assert (start_size >= 0);

    Array = NULL;
    Length = 0;
    DefaultValue = default_value;
    StepSize = step_size;

    Resize (start_size - 1);
}

VInt16Array::
VInt16Array (const ev_ShmDebugInfo&, const int16 *new_data, int num_elements, int default_value, int step_size):

Array (NULL),
Length (0),
StepSize (step_size),
DefaultValue (default_value)
{
    tr_assert (step_size > 0);
    tr_assert (num_elements >= 0);
    tr_assert (new_data == NULL ? num_elements == 0 : 1);

    Resize (num_elements - 1);
    int16 *data = GetArray ();

    tr_assert (data != NULL);
    int16cpy (data, new_data, num_elements);
};


VInt16Array::
VInt16Array (const VInt16Array & ia):

Array (NULL),
Length (0),
StepSize (ia.StepSize),
DefaultValue (ia.DefaultValue)
{
    tr_assert (StepSize > 0);
    tr_assert (ia.Length >= 0);

    if (ia.Length > 0) {
	Resize (ia.Length - 1);			/* Resize points to last index */
	int16 *from_data = ia.GetArray ();
	int16 *to_data = GetArray ();

	tr_assert (from_data != NULL);
	tr_assert (to_data != NULL);
	int16cpy (to_data, from_data,
		  (( Length >= ia.Length ) ? ia.Length : Length ));
	for( int ii = ia.Length; ii < Length; ii++ )
	   to_data[ii] = DefaultValue;
    }
};

/*-------------------------------------------
	~VInt16Array()
  -------------------------------------------*/
VInt16Array::
~VInt16Array ()
{
    if (Array != NULL) {
	delete[] Array;
	Array = NULL;
    }
}

/*-------------------------------------------
	VInt16Array=()
  -------------------------------------------*/
VInt16Array& VInt16Array::
operator= (const VInt16Array& other)
{
    if (this == &other)
	return *this;

    StepSize = other.StepSize;
    tr_assert (StepSize > 0);

    tr_assert (other.Length >= 0);

    DefaultValue = other.DefaultValue;
    if (other.Length > 0) {
	Resize (other.Length - 1);                 /* Resize points to last index */
	int16 *from_data = other.GetArray ();
	int16 *to_data = GetArray ();

	tr_assert (from_data != NULL);
	tr_assert (to_data != NULL);
 	int16cpy (to_data, from_data,
 		  (( Length >= other.Length ) ? other.Length : Length ));
 	for( int ii = other.Length; ii < Length; ii++ )
 	   to_data[ii] = DefaultValue;
    }
    // In case current array was already larger than other array,
    // we need to clear the remaining elements by setting DefaultValue
    // in all of them.
    if (Length > other.Length) {
	// Note : Need to initialize individual elements with DefaultValue,
	//        since the DefaultValue is sizeof (int) and not just one byte.
	int16 *to_data = GetArray ();
	tr_assert (to_data != NULL);
	for (int ii = other.Length; ii < Length; ii++)
	    to_data[ii] = DefaultValue;
    }
    return *this;
}; /* VInt16Array=() */


/*-------------------------------------------
	VInt16Array==()
  -------------------------------------------*/
int VInt16Array::
 operator == (const VInt16Array & other) const {
    if (this == &other)
	return 1;
    int my_largest = LargestDefined ();
    int other_largest = other.LargestDefined ();

    if (my_largest != other_largest)
	return 0;
/*    if (my_largest == 0)			HELP Neela!! I don't get it! */
/*	return 1; */
    int16 *my_data = GetArray ();
    int16 *other_data = other.GetArray ();

    if (my_data == other_data)	       /* May both be NULL?? */
	return 1;

    if (my_data == NULL)
	return 0;
    if (other_data == NULL)
	return 0;

    return memcmp (my_data, other_data, (my_largest+1) * sizeof (int16)) == 0;
};				       /* VInt16Array==() */


/*-------------------------------------------
	VInt16Array!=()
  -------------------------------------------*/
int VInt16Array::
 operator != (const VInt16Array & other) const {
    return !operator == (other);
};				       /* operator!= () */

void VInt16Array::
Resize (int required_index)
{
    int required_size = (required_index < 0) ? 0 : (((int) (required_index / StepSize)) + 1) * StepSize;

    if (required_size > Length) {
	if (Length == 0) {
	    tr_assert (Array == NULL);
	    Array = new int16[required_size];
	    tr_assert (Array != NULL);
	}
	else {
	    int16 *Atemp = new int16[required_size];
	    int16cpy (Atemp, Array, Length);
	    delete[] Array;
	    Array = Atemp;
	}
	int temp = Length;

	Length = required_size;
	for (int ii = temp; ii < Length; ii++)
	    Array[ii] = DefaultValue;
    }
}

int16 &VInt16Array::
 operator[] (int ii) {
    EV_ASSERT1(ii >= 0,"VInt16Array[] illegal index %d", ii);
    if (ii >= Length) {
	EV_ASSERT2 (StepSize > 0, "Illegal index %d, array size fixed at %d.", ii, Length);
	Resize (ii);
    }
    return (*(Array + ii));
}

int16 &VInt16Array::
operator[] (int ii) const
{
    EV_ASSERT1(ii >= 0,"VInt16Array[] illegal index %d", ii);
    if (ii >= Length) {
        EV_ASSERT2 (StepSize > 0, "Illegal index %d, array size fixed at %d.", ii, Length);
        VInt16Array *nc = (VInt16Array *)this;
        nc->Resize (ii);     //Cheating in order to call non_const Resize()
                            //from within a const member function  Neela 8/12/93
    }

    return (*(Array + ii));
}

int16 VInt16Array::
GetData(int index) const
{
    if ( (index < 0) || (index >= Length) )
	return DefaultValue;

    return Array[index];
}


int VInt16Array::
FindEmpty(int start) 
{
    int max_index = GetSize();
    int16 *ptr = GetArray();
    for(int index = start; index < max_index; index++) /* find it within the list */
	if (ptr[index] == DefaultValue)
		return index;
    if (start > max_index) max_index = start;		/* want to start at user's slot */
    if ((*this)[max_index] == DefaultValue) {	/* if all full, then expand the list */
	return(max_index);
    }

    EV_ASSERT4(0,"Not allocating DefaultValues: VInt16Array::FindEmpty(%d), max_index=%d, Default=%d, Value=%d",
	start, max_index, DefaultValue, GetData(max_index) );
    return -1;
}

void
 VInt16Array::
Skootch (int index)
/*
 *      Move everything from position index on one cell to the right
 *      and nullify the entry at position index.
 *
 */
{
    tr_assert (index >= 0);
    int size = GetSize();

    if (index < size) {
        auto *ptr = GetArray();
        if (ptr[size-1] != DefaultValue)
        {    
          Resize(size);
          ptr = GetArray();
        }
        else
          --size;
        std::copy_backward(&ptr[index], &ptr[size], &ptr[size+1]);
        ptr[index] = DefaultValue;
    }
}				       /* Skootch() */

void
 VInt16Array::
Squeeze (int index)
/*
 *      Move everything to the right of position index one cell
 *      to the left overwriting position index.
 *
 */
{
    tr_assert (index >= 0);
    int size = GetSize();
    int16 *ptr = GetArray();

    if (index < size) {
	for (int jj = index; jj < size - 1; jj++)
	    ptr[jj] = ptr[jj + 1];
	ptr[size - 1] = DefaultValue;
    }


}				       /* Squeeze() */

int VInt16Array::
LargestDefined () const
{
    EV_ASSERT0( this != NULL, "VInt16Array::LargestDefined(): this is NULL!" );
    int ii = GetSize() - 1;
    int16 *ptr = GetArray ();
    EV_ASSERT1( (ii==-1) || (ptr != NULL), "VInt16Array::LargestDefined(): GetArray return NULL, but GetSize() is %d", ii+1);

    while ((ii >= 0) && (ptr[ii] == DefaultValue))
	ii--;
    return ii;
}


int VInt16Array::
FindValue(int value, int which_instance) const
{
	int count = 0;
	tr_assert((value > -0xFFFF) && (value < 0xFFFF));  // catch numbers greater than 16 bits
	int16 *ptr = GetArray();
	for (int ii = 0; ii < GetSize(); ii++) {
		if ((ptr[ii] == value) && (++count == which_instance))
			return ii;
	}
	return -1;
}

int VInt16Array::
Max(int start, int stop)
{
	int16 max_value = 0x8000;		/* start off at the smallest value so everything is bigger */
	int max_index = start;
	for (int ii = start; ii <= stop; ii++) {
		if ((*this)[ii] > max_value) {
			max_value = (*this)[ii];
			max_index = ii;
		}
	}
	return max_index;
}

int VInt16Array::
Min(int start, int stop)
{
	int16 min_value = 0x7fff;		/* start off at the largest value so everything is smaller */
	int min_index = start;
	for (int ii = start; ii <= stop; ii++) {
		if ((*this)[ii] < min_value) {
			min_value = (*this)[ii];
			min_index = ii;
		}
	}
	return min_index;
}

int VInt16Array::
StickIt(int value)
{
	tr_assert((value > -0xFFFF) && (value < 0xFFFF));  // catch numbers greater than 16 bits
	int where = FindEmpty();
	(*this)[where] = value;
	return where;
}


void VInt16Array::
Zap()
{
    int16 *ptr = GetArray ();
    for (int ii = 0; ii < GetSize (); ii++)
	ptr[ii] = GetDefault ();
}







/*-------------------------------------------
	VInt16_2dArray() constructor
  -------------------------------------------*/
VInt16_2dArray::
VInt16_2dArray (const ev_ShmDebugInfo& db, int16 default_value, int a_step, int a_start, int b_step, int b_start) :
	List (db, 0, a_step, a_start),

	def_value (default_value),
	step (a_step),
	start (a_start),
	bstep (b_step),
	bstart(b_start)
{
};

VInt16_2dArray::VInt16_2dArray (int16 default_value, int a_step, int a_start, int b_step, int b_start) :
	List (0, a_step, a_start),
	def_value (default_value),
	step (a_step),
	start (a_start),
	bstep (b_step),
	bstart(b_start)
{
};


VInt16_2dArray::
VInt16_2dArray(const VInt16_2dArray &array) :

	List (array.List),
	def_value(array.def_value),
	step(array.step),
	start(array.start),
	bstep (array.bstep),
	bstart(array.bstart)
{
	int size = array.List.GetSize();
	if (size > 0)
	    (void) List[size - 1];
	for (int ii = 0; ii < size; ii++) {
	  // 32_to_64_porting
		if (array.List[ii] != 0)
			List[ii] = reinterpret_cast<intptr_t>(new VInt16Array (*((VInt16Array *) array.List[ii])));
	}
}
 



/*-------------------------------------------
	VInt16_2dArray() destructor
  -------------------------------------------*/
VInt16_2dArray::
~VInt16_2dArray ()
{
    Zap ();    
};


/*-------------------------------------------
	const VInt16_2dArray::operator[] const
  -------------------------------------------*/
const VInt16Array & VInt16_2dArray::
operator[] (int index) const {
    EV_ASSERT1 (index >= 0, "const VInt16_2dArray::operator[] const invalid index %d", index);

    VInt16Array *ptr = (VInt16Array *) (List[index]);
    if (ptr == NULL) {
	ptr = new VInt16Array (BASE_SHMINFO, def_value, bstep, bstart);
	// 32_to_64_porting
	((VInt16_2dArray *) this) -> List[index] = reinterpret_cast<intptr_t>(ptr);
    }
    return *ptr;
};

/*-------------------------------------------
	VInt16_2dArray::operator[]
  -------------------------------------------*/
VInt16Array & VInt16_2dArray::
operator[] (int index) {
    EV_ASSERT1 (index >= 0, "VInt16_2dArray::operator[] invalid index %d", index);

    VInt16Array *ptr = (VInt16Array *) (List[index]);
    if (ptr == NULL) {
	ptr = new VInt16Array (BASE_SHMINFO, def_value, bstep, bstart);
	// 32_to_64_porting
	List[index] = reinterpret_cast<intptr_t>(ptr);
    }
    return *ptr;
};

/*-------------------------------------------
	VInt16_2dArray::LargestDefined()
  -------------------------------------------*/
int VInt16_2dArray::
LargestDefined () const
{
    return List.LargestDefined ();
}

/*-------------------------------------------
	VInt16_2dArray::LongestRow()
  -------------------------------------------*/
int VInt16_2dArray::
LongestRow () const
{

    int max_index = LargestDefined ();
    int longest_row = -1;

    for (int index = 0; index <= max_index; index++) {
	VInt16Array *ptr = (VInt16Array *) List[index];
	if (ptr != NULL) {
	    int row_size = ptr -> LargestDefined ();
	    if (row_size > longest_row)
	        longest_row = row_size;
	}
    }
    return longest_row;
}

/*-------------------------------------------
	VInt16_2dArray::PreSize()
  -------------------------------------------*/
void VInt16_2dArray::
PreSize (int aa)
{
    for (int ii = aa; ii >= 0; ii--)
	(void) (*this)[ii];
}

/*-------------------------------------------
	VInt16_2dArray::PreSize()
  -------------------------------------------*/
void VInt16_2dArray::
PreSize (int aa, int bb)
{
    for (int ii = aa; ii >= 0; ii--)
	(void) (*this)[ii][bb];
}



/*-------------------------------------------
	VInt16_2dArray::Skootch()
  -------------------------------------------*/
void VInt16_2dArray::
Skootch (int index)
{
    int largest_index = List.LargestDefined ();
    if (index <= largest_index) {
    	List.Skootch (index);
	// 32_to_64_porting
	List[index] = reinterpret_cast<intptr_t>(new VInt16Array (BASE_SHMINFO, def_value, bstep, bstart));
    }
}

/*-------------------------------------------
	VInt16_2dArray::Squeeze()
  -------------------------------------------*/
void VInt16_2dArray::
Squeeze (int index)
{
    int largest_index = List.LargestDefined ();
    if (index <= largest_index) {
	Zap(index);

	for (int jj = index; jj <= largest_index - 1; jj++)
	    List[jj] = List[jj + 1];
	List[largest_index] = 0;
    }				       /* if largest_index */
}				       /* Squeeze() */

/*-------------------------------------------
        VInt16_2dArray::Zap()
  -------------------------------------------*/
void VInt16_2dArray::
Zap (int index)
{
    int largest_index = List.LargestDefined ();
    if ((index <= largest_index) && (List[index] != 0)) {
	VInt16Array *ptr = (VInt16Array *) List[index];
	delete ptr;
	List[index] = 0;
    }			       /* if List */
};

/*-------------------------------------------
        VInt16_2dArray::Zap()
  -------------------------------------------*/
void VInt16_2dArray::
Zap ()
{
        int size = List.GetSize();
        for (int ii = size - 1; ii >= 0; ii--) {
     	    VInt16Array *ptr = (VInt16Array *) List[ii];
	    if (ptr != NULL) {
		delete ptr;
		List[ii] = 0;
	    }
	}
};


/*-------------------------------------------
        Int2dArray::SetBStepSize()
  -------------------------------------------*/
void VInt16_2dArray::
SetBStepSize (int new_b_step)
{
        bstep = new_b_step;
	int size = GetSize();
	for (int index = 0; index < size; index++)
	  {
	    if (List[index] != 0) 
	      {
		VInt16Array *ptr = (VInt16Array *) List[index];
		ptr->SetStepSize(new_b_step);
	      }
	  }
}


/* ***************************************************************************** */
/* ***************************************************************************** */


VFloatArray::VFloatArray (float default_value, int step_size, int start_size)
{
    tr_assert (step_size > 0);
    tr_assert (start_size >= 0);

    Array = NULL;
    Length = 0;
    DefaultValue = default_value;
    StepSize = step_size;

    Resize (start_size - 1);
}


/*-------------------------------------------
	VFloatArray(&) [Copy constructor]
  -------------------------------------------*/
VFloatArray::
VFloatArray (const VFloatArray & ia):
Array (NULL),
Length (0),
StepSize (ia.StepSize),
DefaultValue (ia.DefaultValue)
{
    tr_assert (StepSize > 0);
    tr_assert (ia.Length >= 0);

    if (ia.Length > 0) {
	Resize (ia.Length - 1);			/* Resize points to last index */
	float *from_data = ia.GetArray ();
	float *to_data = GetArray ();

	tr_assert (from_data != NULL);
	tr_assert (to_data != NULL);
	floatcpy (to_data, from_data, Length);
    }
};

/*-------------------------------------------
	~VFloatArray()
  -------------------------------------------*/
VFloatArray::
~VFloatArray ()
{
    if (Array != NULL) {
	delete[] Array;
	Array = NULL;
    }
}

/*-------------------------------------------
	VFloatArray=()
  -------------------------------------------*/
VFloatArray& VFloatArray::
operator= (const VFloatArray& other)
{
    if (this == &other)
	return *this;

    StepSize = other.StepSize;
    tr_assert (StepSize > 0);

    tr_assert (other.Length >= 0);

    DefaultValue = other.DefaultValue;
    if (other.Length > 0) {
	Resize (other.Length - 1);                 /* Resize points to last index */
	float *from_data = other.GetArray ();
	float *to_data = GetArray ();

	tr_assert (from_data != NULL);
	tr_assert (to_data != NULL);
	floatcpy (to_data, from_data, other.Length);
    }
    // In case current array was already larger than other array,
    // we need to clear the remaining elements by setting DefaultValue
    // in all of them.
    if (Length > other.Length) {
	// Note : Need to initialize individual elements with DefaultValue,
	//        since the DefaultValue is sizeof (float) and not just one byte.
	float *to_data = GetArray ();
	tr_assert (to_data != NULL);
	for (int ii = other.Length; ii < Length; ii++)
	    to_data[ii] = DefaultValue;
    }
    return *this;
}; /* VFloatArray=() */


/*-------------------------------------------
	VFloatArray==()
  -------------------------------------------*/
int VFloatArray::
 operator == (const VFloatArray & other) const {
    if (this == &other)
	return 1;
    int my_largest = LargestDefined ();
    int other_largest = other.LargestDefined ();

    if (my_largest != other_largest)
	return 0;
/*    if (my_largest == 0)			HELP Neela!! I don't get it! */
/*	return 1; */
    float *my_data = GetArray ();
    float *other_data = other.GetArray ();

    if (my_data == other_data)	       /* May both be NULL?? */
	return 1;

    if (my_data == NULL)
	return 0;
    if (other_data == NULL)
	return 0;

    return memcmp (my_data, other_data, (my_largest+1) * sizeof (float)) == 0;
};				       /* VFloatArray==() */


/*-------------------------------------------
	VFloatArray!=()
  -------------------------------------------*/
int VFloatArray::
 operator != (const VFloatArray & other) const {
    return !operator == (other);
};				       /* operator!= () */

void VFloatArray::
Resize (int required_index)
{
    int required_size = (required_index < 0) ? 0 : (((int) (required_index / StepSize)) + 1) * StepSize;

    if (required_size > Length) {
	if (Length == 0) {
	    tr_assert (Array == NULL);
	    Array = new float[required_size];
	    tr_assert (Array != NULL);
	}
	else {
	    float *Atemp = new float[required_size];
	    floatcpy (Atemp, Array, Length);
	    delete[] Array;
	    Array = Atemp;
	}
	int temp = Length;

	Length = required_size;
	for (int ii = temp; ii < Length; ii++)
	    Array[ii] = DefaultValue;
    }
}

float &VFloatArray::
 operator[] (int ii) {
    EV_ASSERT1(ii >= 0,"VFloatArray[] illegal index %d", ii);
    if (ii >= Length) {
	EV_ASSERT2 (StepSize > 0, "Illegal index %d, array size fixed at %d.", ii, Length);
	Resize (ii);
    }
    return (*(Array + ii));
}

float &VFloatArray::
operator[] (int ii) const
{
    EV_ASSERT1(ii >= 0,"VFloatArray[] illegal index %d", ii);
    if (ii >= Length) {
        EV_ASSERT2 (StepSize > 0, "Illegal index %d, array size fixed at %d.", ii, Length);
        VFloatArray *nc = (VFloatArray *)this;
        nc->Resize (ii);     //Cheating in order to call non_const Resize()
                            //from within a const member function  Neela 8/12/93
    }

    return (*(Array + ii));
}

int VFloatArray::
LargestDefined () const
{
    EV_ASSERT0( this != NULL, "VFloatArray::LargestDefined(): this is NULL!" );
    int ii = GetSize() - 1;
    float *ptr = GetArray ();
    EV_ASSERT1( (ii==-1) || (ptr != NULL), "VFloatArray::LargestDefined(): GetArray return NULL, but GetSize() is %d", ii+1);

    while ((ii >= 0) && (ptr[ii] == DefaultValue))
	ii--;
    return ii;
}

/* ***************************************************************************** */
/* ***************************************************************************** */

VDoubleArray::
VDoubleArray (const ev_ShmDebugInfo&, double default_value, int step_size, int start_size)
{
    tr_assert (step_size > 0);
    tr_assert (start_size >= 0);

    Array = NULL;
    Length = 0;
    DefaultValue = default_value;
    StepSize = step_size;

    Resize (start_size - 1);
}

VDoubleArray::VDoubleArray (double default_value, int step_size, int start_size)
{
    tr_assert (step_size > 0);
    tr_assert (start_size >= 0);

    Array = NULL;
    Length = 0;
    DefaultValue = default_value;
    StepSize = step_size;

    Resize (start_size - 1);
}



/*-------------------------------------------
	VDoubleArray(&) [Copy constructor]
  -------------------------------------------*/
VDoubleArray::
VDoubleArray (const VDoubleArray & ia):
Array (NULL),
Length (0),
StepSize (ia.StepSize),
DefaultValue (ia.DefaultValue)
{
    tr_assert (StepSize > 0);
    tr_assert (ia.Length >= 0);

    if (ia.Length > 0) {
	Resize (ia.Length - 1);			/* Resize points to last index */
	double *from_data = ia.GetArray ();
	double *to_data = GetArray ();

	tr_assert (from_data != NULL);
	tr_assert (to_data != NULL);
	doublecpy (to_data, from_data, Length);
    }
};

/*-------------------------------------------
	~VDoubleArray()
  -------------------------------------------*/
VDoubleArray::
~VDoubleArray ()
{
    if (Array != NULL) {
	delete[] Array;
	Array = NULL;
    }
}

/*-------------------------------------------
	VDoubleArray=()
  -------------------------------------------*/
VDoubleArray& VDoubleArray::
operator= (const VDoubleArray& other)
{
    if (this == &other)
	return *this;

    StepSize = other.StepSize;
    tr_assert (StepSize > 0);

    tr_assert (other.Length >= 0);

    DefaultValue = other.DefaultValue;
    if (other.Length > 0) {
	Resize (other.Length - 1);                 /* Resize points to last index */
	double *from_data = other.GetArray ();
	double *to_data = GetArray ();

	tr_assert (from_data != NULL);
	tr_assert (to_data != NULL);
	doublecpy (to_data, from_data, other.Length);
    }
    // In case current array was already larger than other array,
    // we need to clear the remaining elements by setting DefaultValue
    // in all of them.
    if (Length > other.Length) {
	// Note : Need to initialize individual elements with DefaultValue,
	//        since the DefaultValue is sizeof (double) and not just one byte.
	double *to_data = GetArray ();
	tr_assert (to_data != NULL);
	for (int ii = other.Length; ii < Length; ii++)
	    to_data[ii] = DefaultValue;
    }
    return *this;
}; /* VDoubleArray=() */


/*-------------------------------------------
	VDoubleArray==()
  -------------------------------------------*/
int VDoubleArray::
 operator == (const VDoubleArray & other) const {
    if (this == &other)
	return 1;
    int my_largest = LargestDefined ();
    int other_largest = other.LargestDefined ();

    if (my_largest != other_largest)
	return 0;
/*    if (my_largest == 0)			HELP Neela!! I don't get it! */
/*	return 1; */
    double *my_data = GetArray ();
    double *other_data = other.GetArray ();

    if (my_data == other_data)	       /* May both be NULL?? */
	return 1;

    if (my_data == NULL)
	return 0;
    if (other_data == NULL)
	return 0;

    return memcmp (my_data, other_data, (my_largest+1) * sizeof (double)) == 0;
};				       /* VDoubleArray==() */


/*-------------------------------------------
	VDoubleArray!=()
  -------------------------------------------*/
int VDoubleArray::
 operator != (const VDoubleArray & other) const {
    return !operator == (other);
};				       /* operator!= () */

void VDoubleArray::
Resize (int required_index)
{
    int required_size = (required_index < 0) ? 0 : (((int) (required_index / StepSize)) + 1) * StepSize;

    if (required_size > Length) {
	if (Length == 0) {
	    tr_assert (Array == NULL);
	    Array = new double[required_size];
	    tr_assert (Array != NULL);
	}
	else {
	    double *Atemp = new double[required_size];
	    doublecpy (Atemp, Array, Length);
	    delete[] Array;
	    Array = Atemp;
	}
	int temp = Length;

	Length = required_size;
	for (int ii = temp; ii < Length; ii++)
	    Array[ii] = DefaultValue;
    }
}

double &VDoubleArray::
 operator[] (int ii) {
    EV_ASSERT1(ii >= 0,"VDoubleArray[] illegal index %d", ii);
    if (ii >= Length) {
	EV_ASSERT2 (StepSize > 0, "Illegal index %d, array size fixed at %d.", ii, Length);
	Resize (ii);
    }
    return (*(Array + ii));
}

double &VDoubleArray::
operator[] (int ii) const
{
    EV_ASSERT1(ii >= 0,"VDoubleArray[] illegal index %d", ii);
    if (ii >= Length) {
        EV_ASSERT2 (StepSize > 0, "Illegal index %d, array size fixed at %d.", ii, Length);
        VDoubleArray *nc = (VDoubleArray *)this;
        nc->Resize (ii);     //Cheating in order to call non_const Resize()
                            //from within a const member function  Neela 8/12/93
    }

    return (*(Array + ii));
}

int VDoubleArray::
LargestDefined () const
{
    EV_ASSERT0( this != NULL, "VDoubleArray::LargestDefined(): this is NULL!" );
    int ii = GetSize() - 1;
    double *ptr = GetArray ();
    EV_ASSERT1( (ii==-1) || (ptr != NULL), "VDoubleArray::LargestDefined(): GetArray return NULL, but GetSize() is %d", ii+1);

    while ((ii >= 0) && (ptr[ii] == DefaultValue))
	ii--;
    return ii;
}


void VDoubleArray::
Zap()
{
    double *ptr = GetArray ();
    for (int ii = 0; ii < GetSize (); ii++)
	ptr[ii] = GetDefault ();
}

/* ***************************************************************************** */
/* ***************************************************************************** */


/*-------------------------------------------
	VDouble2dArray() constructor
  -------------------------------------------*/
VDouble2dArray::
VDouble2dArray (const ev_ShmDebugInfo& db, double default_value, int a_step, int a_start, int b_step, int b_start) :
	List (db, 0, a_step, a_start),
	def_value (default_value)
{
    if (b_step <= 0) {			/* if b_step isn't initialized, use a_step's values */
	step = a_step;
        start = a_start;
    } else {
        step = b_step;
        start = b_start;
    }
};

VDouble2dArray::VDouble2dArray (double default_value, int a_step, int a_start, int b_step, int b_start) :
	List (0, a_step, a_start),
	def_value (default_value)
{
    if (b_step <= 0) {			/* if b_step isn't initialized, use a_step's values */
	step = a_step;
        start = a_start;
    } else {
        step = b_step;
        start = b_start;
    }
};

/*-------------------------------------------
	VDouble2dArray(const VDouble2dArray &array)
  -------------------------------------------*/
VDouble2dArray::VDouble2dArray(const VDouble2dArray &array) :
	List (array.List),
	def_value(array.def_value),
	step(array.step),
	start(array.start)
{
	int size = array.List.GetSize();
	if (size > 0)
	    (void) List[size - 1];
	for (int ii = 0; ii < size; ii++) {
	  // 32_to_64_porting
		if (array.List[ii] != 0)
			List[ii] = reinterpret_cast<intptr_t>(new VDoubleArray (*((VDoubleArray *) array.List[ii])));
	}
}
 



/*-------------------------------------------
	VDouble2dArray() destructor
  -------------------------------------------*/
VDouble2dArray::
~VDouble2dArray ()
{
    Zap ();    
};


/*-------------------------------------------
	const VDouble2dArray::operator[] const
  -------------------------------------------*/
const VDoubleArray & VDouble2dArray::
operator[] (int index) const {
    EV_ASSERT1 (index >= 0, "const VDouble2dArray::operator[] const invalid index %d", index);

    VDoubleArray *ptr = (VDoubleArray *) (List[index]);
    if (ptr == NULL) {
	ptr = new VDoubleArray (BASE_SHMINFO, def_value, step, start);
	// 32_to_64_porting
	((VDouble2dArray *) this) -> List[index] = reinterpret_cast<intptr_t>(ptr);
    }
    return *ptr;
};

/*-------------------------------------------
	VDouble2dArray::operator[]
  -------------------------------------------*/
VDoubleArray & VDouble2dArray::
operator[] (int index) {
    EV_ASSERT1 (index >= 0, "VDouble2dArray::operator[] invalid index %d", index);

    VDoubleArray *ptr = (VDoubleArray *) (List[index]);
    if (ptr == NULL) {
	ptr = new VDoubleArray (BASE_SHMINFO, def_value, step, start);
	// 32_to_64_porting
	List[index] = reinterpret_cast<intptr_t>(ptr);
    }
    return *ptr;
};

/*-------------------------------------------
	VDouble2dArray::PreSize()
  -------------------------------------------*/
void VDouble2dArray::
PreSize (int aa, int bb)
{
    for (int ii = aa; ii >= 0; ii--)
	(void) (*this)[ii][bb];
}


/*-------------------------------------------
        VDouble2dArray::Zap()
  -------------------------------------------*/
void VDouble2dArray::
Zap ()
{
        int size = List.GetSize();
        for (int ii = size - 1; ii >= 0; ii--) {
     	    VDoubleArray *ptr = (VDoubleArray *) List[ii];
	    if (ptr != NULL) {
		delete ptr;
		List[ii] = 0;
	    }
	}
};


/* ***************************************************************************** */
/* ***************************************************************************** */




//===============================================================================
//===============================================================================
// CharPtrArray object (resizeable array of char*)
//===============================================================================
//===============================================================================

//-------------------------------------------------------
// Constructor
//-------------------------------------------------------
CharPtrArray::CharPtrArray (int step, int start_size) : 
  List (NULL), Step (step), Size (0)
{
  if (start_size > 0)
    Resize (start_size);
}

CharPtrArray::

CharPtrArray (const ev_ShmDebugInfo& , int step, int start_size) : 
  List (NULL), Step (step), Size (0)

{
  if (start_size > 0)
    Resize (start_size);
}


//-------------------------------------------------------
// Destructor
//-------------------------------------------------------
CharPtrArray::
~CharPtrArray ()
{
    Zap ();
}


//-------------------------------------------------------
// Returns char* at the specified index. (resizes the list
// if the index does not exist yet).
//-------------------------------------------------------
char * &CharPtrArray::
operator[] (int index)
{
  static char* tmprval = NULL;
  tmprval = NULL;
  if (index >= 0) {
    if (index >= Size) Resize (index);
    return List[index];
  }
  return tmprval;
}


//-------------------------------------------------------
// Returns char* at the specified index. (const)
//-------------------------------------------------------
const char * &CharPtrArray::
operator[] (int index) const
{
  static const char* tmprval = NULL;
  tmprval = NULL;
  if ((index >= 0) && (index < Size))
      //return List[index];
      tmprval = List[index];
  return tmprval;
}


//-------------------------------------------------------
// Returns largest index which contains a valid entry
//-------------------------------------------------------
int CharPtrArray::
LargestDefined () const
{
  for (int ii = (Size - 1); ii >= 0; ii--)
    if (List[ii] != NULL)
      return ii;
  return -1;
}


//-------------------------------------------------------
// Change the size fo the array to accomidate the specified
// index.
//-------------------------------------------------------
void CharPtrArray::
Resize (int index) const
{
  if (index >= Size) {
    int new_size = ((index + Step) / Step) * Step;
    
    char **temp = new char *[new_size];
    if (List)
    {
        memcpy (temp, List, Size * sizeof (char *));
        delete[] List;
    }
    memset (&temp[Size], char (NULL), (new_size - Size) * sizeof (char *));
    ((CharPtrArray *) this) -> Size = new_size;
    ((CharPtrArray *) this) -> List = temp;
  }
}



//-------------------------------------------------------
// Zap 
//-------------------------------------------------------
void CharPtrArray::
Zap ()
{
  if (List != NULL) {
    delete[] List;
    List = NULL;
  }
  Size = 0;
}

//===============================================================================
//===============================================================================
// ConstCharPtrArray object (resizeable array of const char*)
//===============================================================================
//===============================================================================

//-------------------------------------------------------
// Constructor
//-------------------------------------------------------
ConstCharPtrArray::ConstCharPtrArray (int step, int start_size) : 
  List (NULL), Step (step), Size (0)
{
  if (start_size > 0)
    Resize (start_size);
}

ConstCharPtrArray::ConstCharPtrArray (const ev_ShmDebugInfo& , int step, int start_size) : 
  List (NULL), Step (step), Size (0)

{
  if (start_size > 0)
    Resize (start_size);
}


//-------------------------------------------------------
// Destructor
//-------------------------------------------------------
ConstCharPtrArray::~ConstCharPtrArray ()
{
    Zap ();
}


//-------------------------------------------------------
// Returns char* at the specified index. (resizes the list
// if the index does not exist yet).
//-------------------------------------------------------
const char * &ConstCharPtrArray::
operator[] (int index)
{
  static const char* tmprval = NULL;
  tmprval = NULL;
  if (index >= 0) {
    if (index >= Size) Resize (index);
    return List[index];
  }
  return tmprval;
}


//-------------------------------------------------------
// Returns char* at the specified index. (const)
//-------------------------------------------------------
const char * &ConstCharPtrArray::
operator[] (int index) const
{
  static const char* tmprval = NULL;
  tmprval = NULL;
  if ((index >= 0) && (index < Size))
      //return List[index];
      tmprval = List[index];
  return tmprval;
}


//-------------------------------------------------------
// Returns largest index which contains a valid entry
//-------------------------------------------------------
int ConstCharPtrArray::
LargestDefined () const
{
  for (int ii = (Size - 1); ii >= 0; ii--)
    if (List[ii] != NULL)
      return ii;
  return -1;
}


//-------------------------------------------------------
// Change the size fo the array to accomidate the specified
// index.
//-------------------------------------------------------
void ConstCharPtrArray::
Resize (int index) const
{
  if (index >= Size) {
    int new_size = ((index + Step) / Step) * Step;
    
    const char **temp = new const char *[new_size];
    if (List)
    {
        memcpy (temp, List, Size * sizeof (const char *));
        delete[] List;
    }
    memset (&temp[Size], char (NULL), (new_size - Size) * sizeof (const char *));
    ((ConstCharPtrArray *) this) -> Size = new_size;
    ((ConstCharPtrArray *) this) -> List = temp;
  }
}



//-------------------------------------------------------
// Zap 
//-------------------------------------------------------
void ConstCharPtrArray::
Zap ()
{
  if (List != NULL) {
    delete[] List;
    List = NULL;
  }
  Size = 0;
}



//===============================================================================
//===============================================================================
// VBitArray - resizable virtual memory array of bits.
//===============================================================================
//===============================================================================

//-------------------------------------------------------
// sets the bit at the specified index.
//-------------------------------------------------------
void VBitArray::
SetBit (int index, boolean value)
{
  int word_index = index / 32;
  int bit_index= index % 32;
  unsigned32 bit_mask = 0;

  if (value)
    {
      bit_mask = 0x1 << bit_index;
      operator[](word_index) |= bit_mask;
    }
  else
    {
      bit_mask = ~(0x1 << bit_index);
      (operator[](word_index) &= bit_mask);
    }
}
  
//-------------------------------------------------------
// returns the value the bit at the specified index.
//-------------------------------------------------------
boolean VBitArray::
GetBit (int index) const
{
  int word_index = index / 32;
  int bit_index= index % 32;
  unsigned32 bit_mask = 0x1 << bit_index;
  return ((operator[](word_index) & bit_mask) != 0);
}

//-------------------------------------------------------
// returns the highest index whose value is not equal to 0
//-------------------------------------------------------
int VBitArray::
LargestDefined() const
{
  int largest_index = -1;
  int largest_word = VIntArray::LargestDefined();
  if (largest_word >= 0)
    {
      int bit_number = 31;
      unsigned32 bit_mask = 0x80000000;
      while ((operator[](largest_word) & bit_mask) == 0 && bit_number >= 0)
	{
	  bit_mask = bit_mask >>1;
	  bit_number--;
	}

      if (bit_number >= 0)
	largest_index =  largest_word*32 + bit_number;
    }

  return largest_index;
}	


//-------------------------------------------------------
//-------------------------------------------------------
boolean VBitArray::
operator<=(const VIntArray& other) const
{
  boolean is_subset = TRUE;
  int num_words_other = other.LargestDefined()+1;
  int num_words = VIntArray::LargestDefined()+1;
  if (num_words > num_words_other) return FALSE;

  for (int word_index = 0; word_index < num_words && is_subset == TRUE; word_index++)
    {
      if ((operator[](word_index) & other[word_index]) != operator[](word_index))
	is_subset = FALSE;
    }
  
  return is_subset;
}

//-------------------------------------------------------
// less than operator used for comparrisons of two VBitArrays.
//-------------------------------------------------------
bool VBitArray::
operator<(const VIntArray& other) const
{
  boolean is_subset = TRUE;
  int num_words_other = other.LargestDefined()+1;
  int num_words = VIntArray::LargestDefined()+1;
  if (num_words < num_words_other) return true;
  if (num_words == num_words_other) {
      int* words = VIntArray::GetArray();
      int* other_words = other.GetArray();
      int compValue = memcmp(words, other_words, num_words*sizeof(int));
      if (compValue < 0) 
	  return true;
      else
	  return false;
  }

  return false;
}


//-------------------------------------------------------------------
// Finds the next bit that is set in the BitArray.
// Returns TRUE if it found a bit set, and FALSE if there are no
// more bits set.
//-------------------------------------------------------------------
int VBitIterator::Next()
{
  boolean more_bits = TRUE;
  if (empty) return FALSE;

  for (; bitnum >= 0 && bitarray.GetBit(bitnum) == 0; bitnum--);
  if (bitnum == -1) 
    more_bits = FALSE;
  else
    // prepare to look for the next set bit.
    bitnum --;  

  return more_bits;
}

//===============================================================================
//===============================================================================
// VirtStringArray object (resizeable array of string (char *))
//
// Note: This class is similar to the CharPtrArray above, but the consumer of the
//       class is *not* responsible for freeing up strings that are submitted.
//===============================================================================
//===============================================================================

// ---------------------------------------------------------------------------

VirtStringArray::
VirtStringArray(const ev_ShmDebugInfo &debugInfo, int step_size, int start_size) :
    Array(debugInfo, step_size, start_size)
{
    // Intentionally left blank
}


// ---------------------------------------------------------------------------

VirtStringArray::
~VirtStringArray()
{
    int length = Array.LargestDefined() + 1;
    for (int ii = 0; ii < length; ii++) {
        Clear(ii);
    }
}

// ---------------------------------------------------------------------------

void VirtStringArray::
Submit(int index, const char* string)
{
    Clear(index);
    if (string != NULL) {
        int string_length = strlen(string);
        char *new_string = new char [string_length + 1];
        strcpy (new_string, string);
        Array[index] = new_string;
    }
}

// ---------------------------------------------------------------------------

void VirtStringArray::
Clear(int index)
{
    if (Array[index] != NULL) {
        delete[] Array[index];
        Array[index] = NULL;
    }
}

// ---------------------------------------------------------------------------

const char* VirtStringArray::
Get(int index) const
{
    const char* ret_value = NULL;
    if ((index >= 0) && (index < Array.GetSize())) {
        ret_value = Array[index];
    }
    return (ret_value);
}

// ---------------------------------------------------------------------------

const char* VirtStringArray::
operator[](int index) const
{
    return (Get(index));
}


// ---------------------------------------------------------------------------

// Presize to have atleast index elements
void VirtStringArray::
PreSize(int index)
{
    Array.PreSize(index);
}

// ---------------------------------------------------------------------------

int VirtStringArray::
LargestDefined() const
{
    return (Array.LargestDefined());
}

// ---------------------------------------------------------------------------

//===============================================================================
//===============================================================================
// VirtString2DArray object (resizeable 2D array of string (char *))
//
// Note: This class is array of VirtStringArray above, where the consumer of the
//       class is *not* responsible for freeing up strings that are submitted.
//===============================================================================
//===============================================================================

VirtString2DArray::
VirtString2DArray(const ev_ShmDebugInfo& debugInfo) :
    List(debugInfo, 0, 1, 0)
{
    // Intentionally left blank
}

VirtString2DArray::
~VirtString2DArray()
{
    int num_rows = List.LargestDefined() + 1;
    for (int row = 0; row < num_rows; ++row) {
        VirtStringArray* vsaPtr = (VirtStringArray*)(List[row]);
        if (vsaPtr != NULL) {
            delete vsaPtr;
            List.Zap(row);
        }
    }
}

VirtStringArray& VirtString2DArray::
operator[](int row)
{
    tr_assert (row >= 0);
    VirtStringArray* vsaPtr = (VirtStringArray*)(List[row]);
    if (vsaPtr == NULL) {
        vsaPtr = new VirtStringArray(BASE_SHMINFO);
	// 32_to_64_porting
        List[row] = reinterpret_cast<intptr_t>(vsaPtr);
    } // if (vsaPtr == NULL)
    return (*vsaPtr);
}

const VirtStringArray& VirtString2DArray::
operator[](int row) const
{
    VirtString2DArray *non_const_this = (VirtString2DArray *)this;
    return (non_const_this->operator[](row));
}

int VirtString2DArray::
GetSize() const
{
    return (List.GetSize ());
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
