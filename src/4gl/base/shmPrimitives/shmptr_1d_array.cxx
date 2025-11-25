
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: shmptr_1d_array.cxx

	Created: Don Organ - December 13, 1989

	Purpose: Provide a self-extending array of shmptrs. (Array
		will self-extend at run-time to whatever size is
		referenced.)

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:

 ***************************************************************************/
#include <stdio.h>
#include "shmptr_1d_array.hxx"


/*-------------------------------------------
	Shmptr1dArray() constructor
  -------------------------------------------*/
Shmptr1dArray::Shmptr1dArray (const ev_ShmDebugInfo &debugInfo, int step_size,
			      int start_size)
  : BaseSharedObject()
  {
    EV_ASSERT2 (step_size >= 0, "Shmptr1dArray(%d,%d) constructor. Illegal value for 1st parameter: must be >=0!", 
		step_size, start_size);
    EV_ASSERT2 (start_size >= 0, "Shmptr1dArray(%d,%d) constructor. Illegal value for 2nd parameter: must be >=0!", 
		step_size, start_size);

    ev_ShmDebugInfo::StoreInfo(list_ptr, debugInfo);

    list_ptr.SetNull();
    StepSize = step_size;
    list_length = 0;
    Resize (start_size - 1);	       /* offsetting one for the required index!! */
}

/*-------------------------------------------
        Shmptr1dArray() Copy constructor
  -------------------------------------------*/
Shmptr1dArray::
Shmptr1dArray (const Shmptr1dArray &FromObject, const ev_ShmDebugInfo &debugInfo)
  : BaseSharedObject (),
    StepSize(FromObject.StepSize),
    list_ptr(),
    list_length(FromObject.list_length)
{
    ev_ShmDebugInfo::StoreInfo(list_ptr, debugInfo);

    if (list_length > 0) Allocate (list_length);
    shmptr *ptr = GetArray();
    EV_ASSERT0 ((list_length <= 0) || (ptr != NULL), "Copy constructor of Shmptr1dArray failed !");
    shmptr *from_ptr = FromObject.GetArray();
 
    for(int cnt = 0 ; cnt < list_length; cnt++) {
        ptr[cnt] = from_ptr[cnt];
    }
}


/*-------------------------------------------
	Shmptr1dArray() destructor
  -------------------------------------------*/
Shmptr1dArray::
~Shmptr1dArray ()
{
    ev_ShmDebugInfo::FindInfo(list_ptr, true);
    
    if (!list_ptr.IsNull()) {
	list_ptr.free ();
	list_ptr.SetNull();
    }
    list_length = 0;
};

Shmptr1dArray& Shmptr1dArray::operator=(const Shmptr1dArray& other)
{
  if (this == &other)
    return *this;
  
  StepSize = other.StepSize;
  Resize (other.list_length - 1);

  shmptr *ptr = GetArray();
  shmptr *from_ptr = other.GetArray();
 
  for(int cnt = 0; cnt < other.list_length; cnt++) {
    ptr[cnt] = from_ptr[cnt];
  }
  
  // If current array was already larger than other array,
  // we need to clear the remaining elements.
  if (list_length > other.list_length) {
    for (int ii = other.list_length; ii < list_length; ii++)
      ptr[ii].SetNull();
  }
  return *this;
}


/*-------------------------------------------
	Shmptr1dArray::Resize()
	-------------------------------------------*/
void Shmptr1dArray::
Resize (int required_index)
{
   
   int required_size = (((StepSize > 1) && ( required_index >= 0 ))
			? RequiredSize( required_index )
			: required_index + 1 );

    if (required_size > list_length) {
	if (list_length == 0) {
	    EV_ASSERT2 (list_ptr.IsNull(),
			"Shmptr1dArray::Resize(%d): Corrupted object! (not constructed?) list_length=0, but list_ptr is not SHMNULL (%s)",
			required_index, list_ptr.to_cmd_line ());

	    Allocate( required_size );
	    
	    EV_ASSERT2 (!list_ptr.IsNull(),
			"Shmptr1dArray::Resize(%d): shmptr::malloc(%d) failed!",
			required_index, required_size * sizeof (shmptr));
	}
	else
	    Reallocate(required_size);

	int temp = list_length;

	list_length = required_size;

	/* NULL out newly created elements */
	shmptr *s_ptr = GetArray();

	for (int ii = temp; ii < list_length; ii++)
	    s_ptr[ii].SetNull();
    }
}


/*-------------------------------------------
	Shmptr1dArray::operator[]
  -------------------------------------------*/
shmptr *Shmptr1dArray::
operator[] (int index) 
{

//    EV_ASSERT1 (index >= 0, "Shmptr1dArray::operator[%d]: Illegal parameter (must be >= 0!)", index);
    /* Should we check for a maximum size too? */

    if (index >= list_length) {	       /* List must be extended? */
//	EV_ASSERT1 (StepSize >= 0, "Illegal StepSize for resizing! Must be >= 0. (StepSize=%d)", StepSize);
	if (StepSize == 0)
	    return NULL; /* StepSize of 0 prevents resizing! */
	Resize (index);
    }

    /* The array is now properly sized - just calculate the return value. */
    return &(GetArray()[index]);
};

/*-------------------------------------------
	Shmptr1dArray::operator[] const
  -------------------------------------------*/
const shmptr *Shmptr1dArray:: 
operator[] (int index) const 
{
    if (index >= list_length) {	       /* List must be extended? */
	if (StepSize == 0)
	    return NULL; /* StepSize of 0 prevents resizing! */
	((Shmptr1dArray *) this) -> Resize (index);
    }

    return &(GetArray()[index]);
};


/*-------------------------------------------
	Shmptr1dArray::FindEmpty
  -------------------------------------------*/
int Shmptr1dArray::
FindEmpty (int start)
{

    if (start >= list_length) { /* asking beyond the size of current array */
        Resize(start);  /* resize and return */
        return(start);
    } else {
        shmptr *ptr = GetArray();
 
	int index = 0;
        for (index = start; index < list_length; index++)
            if (ptr[index].IsNull())
                   return index;
        /* The list must be resized, so resize it and return the index */
        Resize(index);
        return(index);
    }

}				       /* FindEmpty() */


/*-------------------------------------------
	Shmptr1dArray::Compress
  -------------------------------------------*/
 /* Squeeze out all SHMNULLs (move other shmptrs toward front of list) and recover as much space as
    possible */
void Shmptr1dArray::
Compress ()
{
    int current_length = list_length;
    shmptr *ptr = GetArray();
    if (!list_ptr.IsNull()) {
	for (int empty = 0; empty < GetSize (); empty++) {	/* Find next empty slot */
	    if (ptr[empty].IsNull()) {	/* found one, now find next non-empty, and move it
						   down. */
		for (int filled = empty + 1; filled < GetSize (); filled++) {
		    if (!ptr[filled].IsNull()) {
			ptr[empty] = ptr[filled];
			ptr[filled].SetNull();
			break;	       /* go back and find next empty */
		    }		       /* if */
		}		       /* for filled */

	    }			       /* if.IsNull() */
	}			       /* for empty */

	list_length = LargestDefined () + 1;	/* NOTE: list_length could easily identify the
						   length of this array as being less then there is
						   room for in the allocated shared memory. This is
						   OK, since realloc understands how much has been
						   previously allocated. */

	if(( current_length != list_length ) && (list_length > 0)) {
	    Reallocate (list_length);
	} else if( list_length <= 0 ) {
	    list_ptr.free ();
	    list_ptr.SetNull();
        }

    }				       /* if list_ptr != SHMNULL */
};


/*-------------------------------------------
	Shmptr1dArray::Skootch()
  -------------------------------------------*/
void Shmptr1dArray::
Skootch (int i)
/*
 *	Move everything from position i on one cell to the right
 *	and nullify the entry at position i.
 *
 */
{
    EV_ASSERT1 (i >= 0, "Shmptr1dArray::Skootch(%d): Illegal parameter, must be >=0!", i);
    int size = list_length;
    shmptr *ptr = GetArray();

    if (i < size) {
        if (ptr[size - 1]. dref () != NULL) {
            Resize(list_length); /* add one more cell after the last valid entry */
	    ptr = GetArray(); /* have to get the pointer again */
            ptr[size] = ptr[size - 1];
        }

	for (int j = size - 1; j > i; j--)
	    ptr[j] = ptr[j - 1];
	ptr[i].SetNull();
    }
}


void Shmptr1dArray::Skootch (int i, int numToSkootch)
/*
 *	Move everything from position i on "numToSkootch" cells to the right
 *	and nullify numToSkootch entries beginning at position i.
 *
 */
{
  if (i < 0  ||  numToSkootch <= 0) return;
  
  int size = list_length;
  shmptr *ptr = GetArray();

  if (i < size) {
    // add numToSkootch cells if not already big enough
    Resize(list_length + numToSkootch - 1);

    // have to get the pointer again in case resize had to make the array bigger
    ptr = GetArray();

    for (int j = list_length - 1; j >= (i + numToSkootch); j--)
      ptr[j] = ptr[j - numToSkootch];

    for (int k = i; k < (i + numToSkootch); k++)
      ptr[k].SetNull();
  }
}

/*-------------------------------------------
	Shmptr1dArray::Squeeze()
  -------------------------------------------*/
void Shmptr1dArray::
Squeeze (int i)
/*
 *	Move everything to the right of position i one cell
 *	to the left overwriting position i.
 *	Note:
 *		IT IS THE RESPONSIBILITY OF THE USER TO DELETE ANY MEMORY
 *		POINTED TO BY THE SHMPTR AT POSITION i.
 *
 */
{
    EV_ASSERT1 (i >= 0, "Shmptr1dArray::Squeeze(%d): Illegal parameter, must be >=0!", i);
    int size = list_length;
    shmptr *ptr = GetArray();
    if (i < size) {
      // 5/16/2002, diana - I am commenting out this assert to bring the behavior of
      // this version os squeeze inline with IntArray - I assume the assert was here
      // to help developers avoid introducing memory leaks. But the assert only
      // forces callers to null out the element before doing the squeeze. It doesn't
      // address whether or not the caller actually deleted the element nor should it
      //	EV_ASSERT3 (ptr[i].dref () == NULL, "Shmptr1dArray::Squeeze(%d): Element[%d] is not SHMNULL! (%s)", i, i, ptr[i].to_cmd_line ());
	for (int j = i; j < size - 1; j++)
	    ptr[j] = ptr[j + 1];
	ptr[size - 1].SetNull();
    }
}

void Shmptr1dArray::Squeeze (int i, int numToSqueeze)
{
  if (i < 0  ||  numToSqueeze <= 0) return;

  int size = list_length;
  if ((i + numToSqueeze)  >  size) return;
  
  shmptr *ptr = GetArray();
  
  if (i + numToSqueeze <= size) {
    for(int j = i; j < size - numToSqueeze; j++)
      ptr[j] = ptr[j + numToSqueeze];

    for(int j = size - numToSqueeze; j < size; j++)
      ptr[j].SetNull();
  }
}


/*-------------------------------------------
	Shmptr1dArray::LargestDefined()
  -------------------------------------------*/
int Shmptr1dArray::
LargestDefined () const
{

    int ii = GetSize () - 1;
    shmptr *ptr = GetArray();
    if (ptr == NULL) return -1;

    while ((ii >= 0) && (ptr[ii].IsNull()))
	ii--;
    return ii;

}


/*-------------------------------------------
	Shmptr1dArray::Zap()
  -------------------------------------------*/
void Shmptr1dArray::
Zap(int index)
{
    EV_ASSERT1( index >= 0,"Shmptr1dArray:Zap(%d) Illegal index!", index);
    (*(*this)[index]).SetNull();
}


/*-------------------------------------------
	Shmptr1dArray::Zap()
  -------------------------------------------*/
void Shmptr1dArray::
Zap ()
{
    if (!list_ptr.IsNull()) {
	list_ptr.free ();
	list_ptr.SetNull();
    }
    list_length = 0;
};				       /* Zap() */


void Shmptr1dArray::Clear()
{
  shmptr *ptr = GetArray();
  for (int ii = 0; ii < GetSize(); ii++)
    ptr[ii].SetNull();
}


/*-------------------------------------------
	Shmptr1dArray::Swap (int, int)
  -------------------------------------------*/
void Shmptr1dArray::
Swap (int index1, int index2)
{
    Resize (index1 > index2 ? index1 : index2);
    shmptr *ptr = GetArray();
    if (!list_ptr.IsNull()) {
	shmptr temp = ptr[index1];
	ptr[index1] = ptr[index2];
	ptr[index2] = temp;
    }
}

int Shmptr1dArray::FindPtr (const shmptr &value) const
{
  shmptr *ptr = GetArray();
  if (ptr != NULL) 
    for (int ii = 0; ii < GetSize(); ii++) {
      if (ptr[ii] == value)
	return ii;
    }
  
  return -1;
}

// Add this API so it matches the API of ShmptrSArray for ShmptrReplacement
void Shmptr1dArray::
PreSizeExact (int required_index)
{
  int saved_step_size = StepSize;
  // ignore current step size, make sure the array is big enough
  // to hold data in required_index;

  StepSize = 1;
  Resize (required_index);
  
  // put the step size back so the array resizes using the step
  // size if a resize is required.
  StepSize = saved_step_size;
}

/*-------------------------------------------------------------
	Shmptr1dArray::DebugDump (FILE *file, int indent)
  --------------------------------------------------------------*/
void Shmptr1dArray::
DebugDump(FILE *file, int indent) const
{
	// spin through our array and call each elements debug dump.
	int last = LargestDefined();
	shmptr *ptr = GetArray();
	for( int ii = 0; ii <= last; ii++ )
	{
		fprintf(file,"%s(Shmptr1dArray::DebugDump) Row: %d\n",ev_Indent(indent),ii);
		ptr[ii].DebugDump(file,indent);
			
	}
}
