#include <PackInt2dArray.hxx>
#include <string.h>
#include <primitives.h>

/* ***************************************************************************** */
/* PackInt2dArray */
/* ***************************************************************************** */

PackInt2dArray::
PackInt2dArray (const ev_ShmDebugInfo &, int def_val, int, int a_start, int b_step, int b_start) :
	BaseSharedObject (), Data (), Locs (), DefValue (def_val), StepValue (b_step),
	DataSize (0), LocSize (0)
{
    if (StepValue < 1)
	StepValue = 1;
    if (a_start > 0) {
	int bs = (b_start > 0) ? b_start : StepValue;
	Resize (a_start, bs);
    }
}

PackInt2dArray::
PackInt2dArray(const PackInt2dArray &other, const ev_ShmDebugInfo &) :
	BaseSharedObject (), Data (), Locs (), DefValue (other.DefValue), StepValue (other.StepValue),
	DataSize (other.DataSize), LocSize (other.LocSize)
{
    if (StepValue < 1)
	StepValue = 1;
    if ((other.DataSize > 0) && (other.LocSize > 0)) {
	Data.malloc (other.DataSize * sizeof (int), BASE_SHMINFO);
	Locs.malloc (other.LocSize * sizeof (evp_DataLoc), BASE_SHMINFO);
	int *odata = (int *) other.Data.dref ();
	tr_assert (odata != NULL);
	int *data = (int *) Data.dref ();
	tr_assert (data != NULL);
	memcpy (data, odata, other.DataSize * sizeof (int));
	evp_DataLoc *olocs = (evp_DataLoc *) other.Locs.dref ();
	tr_assert (olocs != NULL);
	evp_DataLoc *locs = (evp_DataLoc *) Locs.dref ();
	tr_assert (locs != NULL);
	memcpy (locs, olocs, other.LocSize * sizeof (evp_DataLoc));
    }
}

PackInt2dArray::
~PackInt2dArray ()
{
    Zap ();
}

int *PackInt2dArray::
operator[] (int index)
{
    if (index >= LocSize)
	SetSize (index + 1, StepValue, FALSE);
    evp_DataLoc *locs = (evp_DataLoc *) Locs.dref ();
    if (locs[index].Valid) {
	int *data = (int *)Data.dref ();
	return &(data[locs[index].Offset]);
    }
    return NULL;
}

const int *PackInt2dArray::
operator[] (int index) const
{
    if ((index >= 0) && (index < LocSize)) {
    	evp_DataLoc *locs = (evp_DataLoc *) Locs.dref ();
    	if (locs[index].Valid) {
	    const int *data = (int *)Data.dref ();
	    if (data != NULL)
	    	return &(data[locs[index].Offset]);
 	}
    }
    return NULL;
}

int PackInt2dArray::
GetSize () const
{ 
    return LocSize; 
}

int PackInt2dArray::
GetSize (int index) const
{
    if ((index >= 0) && (index < LocSize)) {
    	evp_DataLoc *locs = (evp_DataLoc *) Locs.dref ();
    	if (locs[index].Valid) {
	    if (index == (LocSize - 1))
		return DataSize - locs[index].Offset;
	    else
		return locs[index + 1].Offset - locs[index].Offset;
	}
    }
    return 0;
}
  
int PackInt2dArray::
LargestDefined() const
{
    if (LocSize > 0) {
	evp_DataLoc *locs = (evp_DataLoc *) Locs.dref ();
	for (int ii = LocSize - 1; ii >= 0; ii--)
	    if (locs[ii].Valid)
		return ii;
    }
    return -1;
}

int PackInt2dArray::
LargestDefined(int index) const
{
    int size = GetSize (index);
    if (size > 0) {
    	const int *Arr = (*this)[index];
    	if (Arr != NULL) {
	    for (int ii = size - 1; ii >= 0; ii--)
		if (Arr[ii] != DefValue)
		    return ii;
	}
    }
    return -1;
}

int PackInt2dArray::
LongestRow() const
{
    int longest = 0;
    int longest_row = -1;
    evp_DataLoc *locs = (evp_DataLoc *) Locs.dref ();
    int ref = 0;
    for (int ii = 0; ii < LocSize; ii++) {
	if (locs[ii].Valid) {
	    int num = locs[ii].Offset - ref;
	    if (num > longest) {
		longest = num;
		longest_row = ii;
	    }
	    ref = locs[ii].Offset;
	}
    }
    return longest_row;
}

void PackInt2dArray::
PreSize(int first, int second)
{
    Resize (first + 1, second + 1);
}

void PackInt2dArray::
SetSize(int index, int len, boolean fill_in)
{
    ResizeRow (index, len, fill_in);
}

void PackInt2dArray::
SetSizes (int *sizes, int nrows)
{
    ResizeComplex (sizes, nrows);
}


void PackInt2dArray::
Skootch(int index)
{
    if (index >= 0) {
    	if (index < LocSize) {
	    ResizeRow (LocSize, StepValue);
	    evp_DataLoc *locs = (evp_DataLoc *) Locs.dref ();
	    int *data = (int *) Data.dref ();
	    int to_loc = locs[index].Offset + StepValue;
	    int ii = DataSize - 1; 
	    for ( ii = DataSize - 1; ii >= to_loc; ii--)
		data[ii] = data[ii] - StepValue;
	    for (ii = LocSize - 1; ii > index; ii--) {
		locs[ii].Valid = locs[ii - 1].Valid;
		locs[ii].Offset = locs[ii - 1].Offset + StepValue;
	    }
	    locs[index].Valid = TRUE;
    	}
    	else
	    ResizeRow (index, StepValue, FALSE);
    }
}

void PackInt2dArray::
Zap()
{
    if (Data.dref () != NULL)
	Data.free ();
    if (Locs.dref () != NULL)
	Locs.free ();
    DataSize = LocSize = 0;
}


int *PackInt2dArray::
GetArray (int index) const
{
    if ((index >= 0) && (index < LocSize)) {
    	evp_DataLoc *locs = (evp_DataLoc *) Locs.dref ();
    	if (locs[index].Valid) {
	    int *data = (int *)Data.dref ();
	    if (data != NULL)
	    	return &(data[locs[index].Offset]);
 	}
    }
    return NULL;
}

int *PackInt2dArray::
GetAllData (int &size)
{
    size = DataSize;
    return (int *) Data.dref ();
}

evp_DataLoc *PackInt2dArray::
GetLocs (int &size)
{
    size = LocSize;
    return (evp_DataLoc *) Locs.dref ();
}

#include <alloca.h>

void PackInt2dArray::
Resize (int rows, int cols)
{
    if (LocSize > 0) {			/* got to go look at what they did before us */
	int csize = ((cols + (StepValue - 1)) / StepValue) * StepValue;
	int nrows = (rows > LocSize) ? rows : LocSize;
	int *tsizes = (int *) alloca (nrows * sizeof (int));
	evp_DataLoc *locs = (evp_DataLoc *) Locs.dref ();
	//boolean IsBigger = FALSE;
	boolean AllBigger = TRUE;
	int ref = 0;
	int ii = 0; 
	for ( ii = 0; ii < LocSize; ii++) {
	    int size = locs[ii].Offset - ref;
	    tsizes[ii] = csize;
	    if (size > csize) {
		//IsBigger = TRUE;
		tsizes[ii] = size;
	    }
	    else if (size < csize)
		AllBigger = FALSE;
	    ref = locs[ii].Offset;
	}
	for (ii = LocSize; ii < rows; ii++)
	    tsizes[ii] = csize;
	if (AllBigger == FALSE) 		/* complex rellocation needed */
	    ResizeComplex (tsizes, nrows);
	else if (rows > LocSize)		/* just open up the end of the first axis */
	    ResizeRow (rows - 1, cols);
    }
    else if (rows > 0) {		/* First allocation, no hassles */
	int csize = ((cols + (StepValue - 1)) / StepValue) * StepValue;
	if (csize == 0)
	    csize = StepValue;
	int dsize = rows * csize;
	Locs.malloc (rows * sizeof (evp_DataLoc), BASE_SHMINFO);
	LocSize = rows;
	evp_DataLoc *locs = (evp_DataLoc *) Locs.dref ();
	int ii = 0;
	for ( ii = 0; ii < rows; ii++) {
	    locs[ii].Offset = ii * csize;
	    locs[ii].Valid = TRUE;
	}
	Data.malloc (dsize * sizeof (int), BASE_SHMINFO);
	DataSize = dsize;
	int *data = (int *) Data.dref ();
	for (ii = 0; ii < dsize; ii++)
	    data[ii] = DefValue;
    }
}

void PackInt2dArray::
ResizeRow (int index, int cols, boolean fill_in)
{
    if (index >= 0) {
	int csize = ((cols + (StepValue - 1)) / StepValue) * StepValue;
	if (csize == 0)
	    csize = StepValue;
	if (index < LocSize) {		/* resize one of the internal rows */
	    int sz = GetSize (index);
	    if (sz < csize) {
	    	evp_DataLoc *locs = (evp_DataLoc *) Locs.dref ();
		int next = locs[index].Offset + sz;
		int bump = csize - sz;
		DataSize += bump;
		Data.realloc (DataSize * sizeof (int), BASE_SHMINFO);
		int *data = (int *) Data.dref ();
		int ii = DataSize - 1;
		for ( ii = DataSize - 1; ii >= next + bump; ii--)
		    data[ii] = data[ii - bump];
		for (ii = 0; ii < bump; ii++)
		    data[next + ii] = DefValue;
		for (ii = index + 1; ii < LocSize; ii++)
		    locs[ii].Offset = locs[ii].Offset + bump;
		locs[index].Valid = TRUE;		/* in case it was not valid before */
	    }
	}
	else {				/* create new rows up to an external row */
	    int added_rows = index - LocSize + 1;
	    if (added_rows > 0) {
		int old_data = DataSize;
		int old_rows = LocSize;
		LocSize = index + 1;
		Locs.realloc (LocSize * sizeof (evp_DataLoc), BASE_SHMINFO);
		evp_DataLoc *locs = (evp_DataLoc *) Locs.dref ();
		if (fill_in) {			/* alloc all new rows with the same size addition */
		    for (int ii = old_rows; ii < LocSize; ii++) {
		      locs[ii].Offset = old_data + ((ii-old_rows) * csize);
		    	locs[ii].Valid = TRUE;
		    }
		    DataSize += (added_rows * csize);
		}
		else {				/* just alloc space for the identified row */
		    for (int ii = old_rows; ii < LocSize; ii++) {
		    	locs[ii].Offset = old_data;
		    	locs[ii].Valid = FALSE;
		    }
		    locs[index].Valid = TRUE;
		    DataSize += csize;
		}
		Data.realloc (DataSize * sizeof (int), BASE_SHMINFO);
		int *data = (int *) Data.dref ();
		for (int ii = old_data; ii < DataSize; ii++)
		    data[ii] = DefValue;
	    }
	}
    }
}

void PackInt2dArray::
ResizeComplex (int *sizes, int nrows)
{
    if ((nrows > 0) && (sizes != NULL)) {
			/* Create the new shared memory */
	shmptr tLocs;
	tLocs.malloc (nrows * sizeof (evp_DataLoc), BASE_SHMINFO);
	evp_DataLoc *tlocs = (evp_DataLoc *) tLocs.dref ();
	int ref = 0;
	int ii = 0;
	for ( ii = 0; ii < nrows; ii++) {
	    tlocs[ii].Offset = ref;
	    tlocs[ii].Valid = (sizes[ii] > 0) ? TRUE : FALSE;
	    ref += sizes[ii];
	}
	int total = 0;
	for (ii = 0; ii < nrows; ii++)
	    total += sizes[ii];
	if (total < 1)
	    total = StepValue;
	shmptr tData;
	tData.malloc (total * sizeof (int), BASE_SHMINFO);
	int *tdata = (int *) tData.dref ();
			/* Transfer the old shared memory over */
	evp_DataLoc *locs = (evp_DataLoc *) Locs.dref ();
	int *data = (int *) Data.dref ();
	ref = 0;
	int to_move = (LocSize < nrows) ? LocSize : nrows;	/* It's possible the previous was bigger */
	for (ii = 0; ii < to_move; ii++) {
	    int size = (ii == (LocSize - 1)) ? DataSize - locs[ii].Offset : locs[ii + 1].Offset - locs[ii].Offset;
	    int tr_size = (size < sizes[ii]) ? size : sizes[ii];
	    int tstart = tlocs[ii].Offset;
	    int start = locs[ii].Offset;
	    int zz = 0;
	    for ( zz = 0; zz < tr_size; zz++)
		tdata[tstart + zz] = data[start + zz];
	    for (; zz < sizes[ii]; zz++)
		tdata[tstart + zz] = DefValue;
	}
 	for (; ii < nrows; ii++) {
	    int tstart = tlocs[ii].Offset;
	    for (int zz = 0; zz < sizes[ii]; zz++)
		tdata[tstart+zz] = DefValue;
	}
			/* Delete the old shared memory */
	Locs.free ();
	Data.free ();
			/* Update the class variables */
	Locs = tLocs;
	Data = tData;
	LocSize = nrows;
	DataSize = total;
    }
}

/* ***************************************************************************** */
/* PackWord2dArray */
/* ***************************************************************************** */

PackWord2dArray::
PackWord2dArray (const ev_ShmDebugInfo &, int16 def, int astep, int astart, int bstep, int bstart) :
	BaseSharedObject (), Arr (BASE_SHMINFO, def | (def << 16), (astep + 1) >> 1, (astart + 1) >> 1, (bstep + 1) >> 1, (bstart + 1) >> 1)
{
}

PackWord2dArray::
PackWord2dArray(const PackWord2dArray &other, const ev_ShmDebugInfo &) :
	BaseSharedObject (), Arr (other.Arr, BASE_SHMINFO)
{
}

PackWord2dArray::
~PackWord2dArray ()                     
{ 
    Arr.Zap (); 
}

int PackWord2dArray::
LargestDefined(int index) const
{
    int size = Arr.GetSize (index) << 1;
    if (size > 0) {
    	const int16 *arr = (*this)[index];
    	if (arr != NULL) {
	    int16 def = Arr.GetDefault () & 0xFFFF;
	    for (int ii = size - 1; ii >= 0; ii--)
		if (arr[ii] != def)
		    return ii;
	}
    }
    return -1;
}

void PackWord2dArray::
SetSizes(int *sizes, int nrows)
{
    if (nrows > 0) {
    	int *sz2 = (int *) alloca (nrows * sizeof (int));
	for (int ii = 0; ii < nrows; ii++)
	    sz2[ii] = (sizes[ii] + 1) >> 1;
	Arr.SetSizes (sz2, nrows);
    }
}


void PackWord2dArray::
Skootch(int index, int pos)
{
    int size = GetSize (index);
    SetSize (index, size + 1);
    int16 *data = (*this)[index];
    for (int ii = size; ii > pos; ii--)
        data[ii] = data[ii - 1];
    data[pos] = (Arr.GetDefault () & 0xFFFF);
}

int16 *PackWord2dArray::
GetAllData (int &size)           
{ 
    int xsize = 0;
    int *arr = Arr.GetAllData (xsize);
    size = xsize << 1;
    return (int16 *) arr;
}
