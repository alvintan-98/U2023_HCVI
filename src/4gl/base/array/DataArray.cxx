/* *****************************************************************************
        DataArray.cxx
        Created by Mark Deome, 10-26-96

        The ev_DataArray class is meant to be a generic data array class used
        for storing large arrays of arbitrary data. The main purpose of this
        class at creation time is to support arrays of data needed for Mixed
        Signal support in enVision.

        History:
        10-26-96 .MED.  Created.

        12/98  D. Snitily   Updated to make arrays known expression types,
                            manage array memory, and add array operations.

        4/98   D. Snitily   Updated to better manager different array data types.
        
        3/04   rrvt         The function parameter stack has been changed to contain a
                            pointer to a token (see token_type.hxx).  All of the functions
                            herein that referenced the param_stack were modified to 
                            accommodate the change and moved to expr/func_array.cxx.

   ***************************************************************************** */
#include "DataArrayIterator.hxx"
#include <TestProg.hxx>
#include <math.h>
#include <stdlib.h>
#include <alloca.h>


/* ***************************************************************************** */
/* ev_DataAttributesArray */
/* ***************************************************************************** */
ev_DataAttributesArray::ev_DataAttributesArray(int step, int start)
  : DataAttrList(BASE_SHMINFO, step, start) 
{ 
}

ev_DataAttributesArray::ev_DataAttributesArray(const ev_DataAttributesArray &other)
  : DataAttrList(BASE_SHMINFO)
{
  *this = other;
}

ev_DataAttributesArray::~ev_DataAttributesArray()
{ 
  int num_data = GetSize();
  for (int ii = 0; ii < num_data; ii++) {
    ev_DataAttributes *attr = DataAttrList::operator[](ii).dref();
    if (attr != NULL) {
      delete attr;
      Zap (ii);
    }
  }
}

ev_DataAttributesArray&
ev_DataAttributesArray::operator=(const ev_DataAttributesArray &other)
{
  int size = other.LargestDefined();
  PreSize(size);
  for (int i = 0; i < size; i++)
    GetAttributes(i) = other.GetAttributes(i);
    
  return *this; 
}


ev_DataAttributes &ev_DataAttributesArray::operator[](int ii)                    
{
  return GetAttributes(ii);
}

const ev_DataAttributes &ev_DataAttributesArray::operator[](int ii) const        
{
  return GetAttributes(ii);
}

ev_DataAttributes &ev_DataAttributesArray::GetAttributes(int ii)                    
{
  PreSize(ii);
  ev_DataAttributesPtr &ptr = DataAttrList::operator[](ii);
  return *ptr.dref();
}


// For use by the next function in case the attribute array has not been sized.
const ev_DataAttributes DefaultAttr;

const ev_DataAttributes &ev_DataAttributesArray::GetAttributes(int ii) const        
{
  const ev_DataAttributesPtr &ptr = DataAttrList::operator[](ii);

  // In this const version we do not presize so this could be null
  if (ptr.dref())
    return *ptr.dref();
  else
    return DefaultAttr;
}

void ev_DataAttributesArray::PreSize(int ii)                          
{
  int myMax = LargestDefined();
  if (ii > myMax) {
        this->DataAttrList::PreSize(ii);
    for (int i = 0; i <= ii; i++) {
      ev_DataAttributesPtr &ptr = this->DataAttrList::operator[](i); 
      if (ptr.dref() == NULL)
	ptr = new(BASE_SHMINFO) ev_DataAttributes;
    }
  }

}

int ev_DataAttributesArray::LargestDefined() const                        
{
  int largest = -1;
  if (GetArray())
    // The ShmptrArray::LargestDefined function does not handle the case where
    // there's no array so don't call it in that case.
    largest = DataAttrList::LargestDefined();
  return largest;
}

/* ***************************************************************************** */
/* ev_DataBlock class */
/* ***************************************************************************** */

ev_DataBlock::ev_DataBlock(int size_in_bytes)
  : Data(), SizeInBytes(size_in_bytes), NumAlloc(0), NumPoints(-1),
    DataAttributes(), MaxAttrCoord()
{
    EV_ASSERT1 (SizeInBytes > 0, "ev_DataBlock::ev_DataBlock (%d) - Byte size < 1",
                size_in_bytes);

    // always make sure we have at least one set of attributes
    DataAttributes.PreSize(0);
}

ev_DataBlock::ev_DataBlock(const ev_DataBlock &other)
  : Data(), NumAlloc(0)
{
    *this = other;
}

ev_DataBlock::~ev_DataBlock()
{
    NumAlloc = 0;
    Data.free();
}

int ev_DataBlock::GetSize() const
{
    return NumAlloc;
}

void ev_DataBlock::ResetByteSize(int new_size)
{
    if (new_size != SizeInBytes  &&  new_size > 0) {
        int oldNumWords = NumAlloc/SizeInBytes;
    	SizeInBytes = new_size;
        if (NumAlloc > 0)
            Realloc(oldNumWords * SizeInBytes);
    }
}

void ev_DataBlock::PreSize(const ev_ArrayCoordinate& maxCoord)
{
    int max_index = maxCoord.GetTotalNumPoints() - 1;

    // PreSize is index based - I don't really like this approach but it was
    // already written like this and is based on the PreSize function that
    // is found in the enVision array classes like IntArray.
    int num_words = max_index + 1;
    if ((num_words * SizeInBytes) >= NumAlloc)
	Realloc(num_words * SizeInBytes);

    if (maxCoord.GetNumDimensions() == 1)
      // there's only 1 dimension, so there's only 1 set of attributes - it's at index 0
      MaxAttrCoord = ev_ArrayCoordinate(0);
    else {
      MaxAttrCoord = maxCoord;
      MaxAttrCoord.SetNumDimensions(maxCoord.GetNumDimensions() - 1);
    }
    
    DataAttributes.PreSize(MaxAttrCoord.GetTotalNumPoints() - 1);
}

ev_ArrayFloat
ev_DataBlock::GetAttribute(GetAttrFn fn, const ev_ArrayCoordinate& coord) const
{
  int index = coord.Flatten(MaxAttrCoord);
  const GetAttrFn const_fn = fn;

  // If we have a 1-d array, then MaxAttrCoord is a 1-d coord with value [0] and
  // if coord has no dimensions (strange but from a generalized perspective,
  // correct for this case), flatten will return -1.  So just add code to
  // handle all of the out of range values.
  if (index < 0  ||  index > DataAttributes.LargestDefined())
    index = 0;
  return (DataAttributes[index].*const_fn)();
}

void ev_DataBlock::SetAttribute(SetAttrFn fn, ev_ArrayFloat val)
{
  int numDefinedAttr = DataAttributes.LargestDefined();
  for (int i = 0; i <= numDefinedAttr; i++)
    (DataAttributes[i].*fn)(val);
}

void ev_DataBlock::SetAttribute(SetAttrFn fn, ev_ArrayFloat val,
				const ev_ArrayCoordinate& coord)
{
  int index = coord.Flatten(MaxAttrCoord);

  // If we have a 1-d array, then MaxAttrCoord is a 1-d coord with value [0] and
  // if coord has no dimensions (strange but from a generalized perspective,
  // correct for this case), flatten will return -1.  So just add code to
  // handle all of the out of range values.
  if (index < 0  ||  index > DataAttributes.LargestDefined())
    return;

  (DataAttributes[index].*fn)(val);
}

double ev_DataBlock::GetMin() const
{
  return DataAttributes[0].GetMin();
}

double ev_DataBlock::GetMin(const ev_ArrayCoordinate& coord) const
{
  int index = coord.Flatten(MaxAttrCoord);
  if (index < 0  ||  index > DataAttributes.LargestDefined())
    index = 0;
  return DataAttributes[index].GetMin();
}

double ev_DataBlock::GetMax() const
{
  return DataAttributes[0].GetMax();
}

double ev_DataBlock::GetMax(const ev_ArrayCoordinate& coord) const
{
  int index = coord.Flatten(MaxAttrCoord);
  if (index < 0  ||  index > DataAttributes.LargestDefined())
    index = 0;
  return DataAttributes[index].GetMax();
}

ev_ArrayFloat ev_DataBlock::GetDataOffset() const
{
  return DataAttributes[0].GetDataOffset();
}

ev_ArrayFloat ev_DataBlock::GetDataOffset(const ev_ArrayCoordinate& coord) const
{
  return GetAttribute(&ev_DataAttributes::GetDataOffset, coord);
}

ev_ArrayFloat ev_DataBlock::GetDataLSB() const
{
  return DataAttributes[0].GetDataLSB();
}

ev_ArrayFloat ev_DataBlock::GetDataLSB(const ev_ArrayCoordinate& coord) const
{
  return GetAttribute(&ev_DataAttributes::GetDataLSB, coord);
}

ev_ArrayFloat ev_DataBlock::GetReferenceValue() const
{
  return DataAttributes[0].GetReferenceValue();
}

ev_ArrayFloat ev_DataBlock::GetReferenceValue(const ev_ArrayCoordinate& coord) const
{
  return GetAttribute(&ev_DataAttributes::GetReferenceValue, coord);
}

void ev_DataBlock::SetMin(double min)
{
  int numDefinedAttr = DataAttributes.LargestDefined();
  for (int i = 0; i <= numDefinedAttr; i++)
    DataAttributes[i].SetMin(min);
}

void ev_DataBlock::SetMax(double max)
{
  int numDefinedAttr = DataAttributes.LargestDefined();
  for (int i = 0; i <= numDefinedAttr; i++)
    DataAttributes[i].SetMax(max);
}

void ev_DataBlock::SetReferenceValue(ev_ArrayFloat val)
{
  SetAttribute(&ev_DataAttributes::SetReferenceValue, val);
}

void ev_DataBlock::SetReferenceValue(ev_ArrayFloat val, const ev_ArrayCoordinate& coord)
{
  SetAttribute(&ev_DataAttributes::SetReferenceValue, val, coord);
}


// NumPoints was added to support BasicVar MLs which can have a different number
// of elements in different sites. The owner of the ArrayId sets/gets this. 
// The DataBlock itself does not use it -- it just requires that is has been
// allocated previously and if it is not large enough for the given number of
// points then SetNumPoints does nothing. 
int ev_DataBlock::GetNumPoints() const
{
  return NumPoints;
}

void ev_DataBlock::SetNumPoints(int num)
{
  if (NumAlloc/SizeInBytes >= num)
    NumPoints = num;
}


void *ev_DataBlock::GetArray()
{
    return Data.dref();
}

const void *ev_DataBlock::GetArray() const
{
    return Data.dref();
}

void *ev_DataBlock::operator[](int index)
{
   PreSize(index);
   return &(((char *)(Data.dref()))[index * SizeInBytes]);
}

const void *ev_DataBlock::operator[](int index) const
{
    return ((ev_DataBlock *) this)->operator[](index);
}

ev_DataBlock &ev_DataBlock::operator=(const ev_DataBlock &other)
{
    SizeInBytes = other.SizeInBytes;
    Realloc(other.GetSize());
    memcpy(GetArray(), other.GetArray(), NumAlloc);

    DataAttributes = other.DataAttributes;
    NumPoints = other.NumPoints;
    
    return *this;
}

void ev_DataBlock::Realloc(int size)
{
    if (size >= NumAlloc) {
        // Make sure that we are allocating a multiple of our SizeInBytes
        // and if not add enough bytes so that we are.
        if ((size % SizeInBytes) != 0)
            NumAlloc = size + (SizeInBytes - (size % SizeInBytes));
        else
            NumAlloc = size;
	Data.realloc(NumAlloc, BASE_SHARED_SHMINFO);
    }
}

void
ev_DataBlock::DebugDump(FILE *fp, int indent, const ev_ArrayCoordinate& maxCoord,
			ev_ArrayId::DataType dType) const
{
    fprintf(fp, "%sNumAlloc %d, SizeInBytes %d, NumPoints %d %s\n", 
            Indent (indent), NumAlloc, SizeInBytes, NumPoints, Data.to_cmd_line());

    int length = DataAttributes.GetSize();
    for (ev_ArrayCoordIterator attrIter(MaxAttrCoord);
	 length > 0  ||  !attrIter.Done(); attrIter.Next(), length--) {
      ev_ArrayFloat minVal, maxVal, doffVal, dlsbVal, refVal;
      if (MaxAttrCoord.GetNumDimensions() > 0) {
	minVal = GetMin(attrIter());
	maxVal = GetMax(attrIter());
	doffVal = GetDataOffset(attrIter());
	dlsbVal = GetDataLSB(attrIter());
	refVal = GetReferenceValue(attrIter());
      }
      else {
	// 0 dim attr array (single dimension data array) means there's only
	// one entry in DataAttributes array
	minVal = GetMin();
	maxVal = GetMax();
	doffVal = GetDataOffset();
	dlsbVal = GetDataLSB();
	refVal = GetReferenceValue();
      }
      const char *min = (minVal==TR_NO_FLOAT)?"TR_NO_FLOAT":EV_NS(feng(minVal, 0));
      const char *max = (maxVal==TR_NO_FLOAT)?"TR_NO_FLOAT":EV_NS(feng(maxVal, 0));
      const char *doff = EV_NS(feng(doffVal, 0));
      const char *dlsb = EV_NS(feng(dlsbVal, 0));
      const char *rval = (refVal==TR_NO_FLOAT)?"TR_NO_FLOAT":EV_NS(feng(refVal, 2));
      fprintf(fp, "%s%s%sMin = 0x%X, %s - Max = 0x%X, %s, DataOffset = %s, DataLSB = %s, RefValue = %s\n",
	      EV_NS(Indent(indent)),
	      MaxAttrCoord.GetNumDimensions() > 0 ? attrIter().print() : "",
	      MaxAttrCoord.GetNumDimensions() > 0 ? "[*]: " : "",
	      (int)minVal, min, (int)maxVal, max, doff, dlsb, rval);
    }
    
    int num_words = NumAlloc / SizeInBytes;
    ev_ArrayCoordIterator Iter(maxCoord);

    // Derive size of field for coordinate from strlen of max coord
    // and create format strings to be used below.
    char format1[50];
    char format1a[50];
    char format2[50];
    char format2a[50];
    const char *maxCoordStr = maxCoord.print();

    if (dType == ev_ArrayId::INT_DATA) {
      sprintf(format1, "%s%zd%s", "%", strlen(maxCoordStr) + 5, "s 0x%08X %12d\n");
      sprintf(format1a, "%s%zd%s", "%s%", strlen(maxCoordStr) + 5, "s 0x%08X %12d");
    }
    else if (dType == ev_ArrayId::UNSIGNED_DATA) {
      sprintf(format1, "%s%zd%s", "%", strlen(maxCoordStr) + 5, "s 0x%08X %12u\n");
      sprintf(format1a, "%s%zd%s", "%s%", strlen(maxCoordStr) + 5, "s 0x%08X %12u ");
    }
    else {
      sprintf(format1, "%s%zd%s", "%", strlen(maxCoordStr) + 5, "s 0x%08X %12s\n");
      sprintf(format1a, "%s%zd%s", "%s%", strlen(maxCoordStr) + 5, "s 0x%08X %12s");
    }
    sprintf(format2, "%s%zd%s", "%", strlen(maxCoordStr) + 5, "s %12s\n");
    sprintf(format2a, "%s%zd%s", "%s%", strlen(maxCoordStr) + 5, "s %12s");
    
    for (int ii = 0; ii < num_words  &&  !Iter.Done(); ii++, Iter.Next()) {
        if (SizeInBytes == 4) {			/* int or float */
            int *idata = (int *)Data.dref();
            unsigned *udata = (unsigned *)Data.dref();
            float *fdata = (float *)Data.dref();
            if (ii & 1) {
	      if (dType == ev_ArrayId::INT_DATA)
                fprintf (fp, format1,  Iter().print(), idata[ii], idata[ii]);
              else if (dType == ev_ArrayId::UNSIGNED_DATA)
                fprintf (fp, format1,  Iter().print(), udata[ii], udata[ii]);
	      else
                fprintf (fp, format1,  Iter().print(), idata[ii],
                         EV_NS(feng(fdata[ii], 0)));
	    }
            else {
	      if (dType == ev_ArrayId::INT_DATA)
                fprintf(fp, format1a, EV_NS(Indent(indent + 1)), 
                        Iter().print(), idata[ii], idata[ii]);
              else if (dType == ev_ArrayId::UNSIGNED_DATA)
                fprintf(fp, format1a, EV_NS(Indent(indent + 1)), 
                        Iter().print(), udata[ii], udata[ii]);
	      else
                fprintf(fp, format1a, EV_NS(Indent(indent + 1)), 
                        Iter().print(), idata[ii], EV_NS(feng (fdata[ii], 0)));
	    }
        }
        else if (SizeInBytes == 1) {		/* char or byte */
        }
        else if (SizeInBytes == 2) {		/* Must be short */
        }
        else if (SizeInBytes == 8) {		/* Must be double */
            // If it becomes possible to have 8 byte ints then add an int version
            // like what the 4-byte case has...
            double *ddata = (double *)Data.dref();
            if (ii & 1)
                fprintf (fp, format2,  Iter().print(), EV_NS(feng(ddata[ii], 0)));
            else
                fprintf(fp, format2a, EV_NS(Indent(indent + 1)), 
                        Iter().print(), EV_NS(feng (ddata[ii], 0)));
        }
    }
    fprintf(fp, "\n");
}



/* ***************************************************************************** */
/* ev_DataBlock2dArray class */
/* ***************************************************************************** */


ev_DataBlock2dArray::ev_DataBlock2dArray(int step, int start)
  : ev_DataBlockArray(BASE_SHMINFO, step, start) 
{ 
}

ev_DataBlock2dArray::~ev_DataBlock2dArray()
{ 
    int num_data = LargestDefined() + 1;
    ev_DataBlockPtr *ptrs = GetArray();
    for (int ii = 0; ii < num_data; ii++) {
	ev_DataBlock *block = ptrs[ii].dref();
	if (block != NULL) {
	    delete block;
	    Zap (ii);
	}
    }
}

void ev_DataBlock2dArray::DebugDump(FILE *fp, int indent,
                                    const ev_ArrayCoordinate& maxCoord,
				    ev_ArrayId::DataType dType) const
{
    const ev_DataBlockPtr *array = GetArray();
    for (int i = 0; i < GetSize(); i++) {
        const ev_DataBlock *block = array[i].dref();
        if (block) {
            fprintf(fp,"%sArray For Site Number %d:\n",
                    EV_NS(BaseSharedObject::Indent(indent)), i);
            block->DebugDump(fp, indent, maxCoord, dType);
        }
        else
            fprintf(fp,"%sArray For Site Number %d is NULL.\n",
                    EV_NS(BaseSharedObject::Indent(indent)), i);
            
    }
}


void ev_DataBlock2dArray::ResetByteSize(int new_size)
{
    ev_DataBlockPtr *array = GetArray();
    for (int i = 0; i < GetSize(); i++) {
        ev_DataBlock *block = array[i].dref();
        if (block)
            block->ResetByteSize(new_size);
    }
}



/* ***************************************************************************** */
/* ev_ArrayIndex class */
/* ***************************************************************************** */

// most of this class is inlined in DataArray.hxx

ev_ArrayIndex& ev_ArrayIndex::operator=(const ev_ArrayIndex &other)
{
    NumPoints = other.NumPoints;
    Itype = other.Itype;
    Istep = other.Istep;
    Ioffset = other.Ioffset;

    return *this;
}

boolean ev_ArrayIndex::operator==(const ev_ArrayIndex &other) const
{
    boolean isEqual = FALSE;
    if (NumPoints == other.NumPoints  &&  Itype == other.Itype  &&
        Istep == other.Istep  &&  Ioffset == other.Ioffset)
        isEqual = TRUE;
    return isEqual;
}


boolean ev_ArrayIndex::SizeStepAndOffsetEqual(const ev_ArrayIndex &other) const
{
    boolean isEqual = FALSE;
    if (NumPoints == other.NumPoints  && Istep == other.Istep  &&
        Ioffset == other.Ioffset)
        isEqual = TRUE;
    return isEqual;
}
    

/* ***************************************************************************** */
/* ev_ArrayIndices class */
/* ***************************************************************************** */

ev_ArrayIndices::ev_ArrayIndices() : NumDimensions(1), MaxCoord()
{
    // default dimensions to 1 (we just don't have a size yet)
    MaxCoord.SetNumDimensions(1);

    setupIndexTypeLinks();
}


ev_ArrayIndices::ev_ArrayIndices(int d) : NumDimensions(d), MaxCoord()
{
    setupIndexTypeLinks();

    // this will set all the coordinates to 0, e.g. sizes to 1, and that's not
    // what we want -- so have to iterate and set them to -1.
    MaxCoord.SetNumDimensions(d);
}

ev_ArrayIndices::ev_ArrayIndices(const ev_ArrayIndices &other)
{
    *this = other;
}

ev_ArrayIndices::~ev_ArrayIndices()
{
    // Set each of the ExprType's array_type ptr to NULL so that when
    // they are destructed the ExprType destructor won't try to free the list.
    for (int i = 0; i < ev_ArrayCoordinate::MaxDimension; i++)
        Indices[i].Itype.array_type.SetNull();
}

void ev_ArrayIndices::setupIndexTypeLinks()
{
    // This links each index type in the indices list to the next index type in the
    // list except that it skips over Indices[d-1] where d is the number of
    // dimensions of this Index, i.e. no link from Indices[d-1] to Indices[d].
    // That way if the dimension changes we only have to touch two of the links,
    // the old end and the new end, instead of the entire list.
    // Note that we are a friend of ExprType so that we can assign directly
    // to the array_type member - we can't call the ExprType functions to set the
    // type because they make their own copy of each of the index types and I want
    // to make use the ExprTypes that already exist in the Indices array.
    int i = 0;
    for (i = 1; i < NumDimensions; i++)
        Indices[i-1].Itype.array_type = Indices[i].Itype;
    for (i = NumDimensions + 1; i < ev_ArrayCoordinate::MaxDimension; i++)
        Indices[i-1].Itype.array_type = Indices[i].Itype;
}


ev_ArrayIndices& ev_ArrayIndices::operator=(const ev_ArrayIndices &other)
{
    // Was just assigning NumDimensions, but need to call this function so that the
    // links are set up properly for this number of dimensions.
    SetNumDimensions(other.NumDimensions);
  
    MaxCoord = other.MaxCoord;
    setupIndexTypeLinks();
    for (int i = 0; i < ev_ArrayCoordinate::MaxDimension; i++) {
        // I am not calling the ev_ArrayIndex op= because it will call the ExprType
        // op= to assign Itype and that will free the array_type links
        // which is not what we want. Since we are a friend of ExprType we can
        // call the internal assign function and tell it not to do this.
        Indices[i].Itype.internalAssignOperator(other.GetIndexType(i), FALSE);

        Indices[i].SetNumPoints(other.GetNumPoints(i));
        Indices[i].SetIndexStep(other.GetIndexStep(i).GetValue());
        Indices[i].SetIndexOffset(other.GetIndexOffset(i).GetValue());
    }
    
    return *this;
}

void ev_ArrayIndices::AssignStepsAndOffsets(const ev_ArrayIndices &other)
{
    if (NumDimensions != other.NumDimensions)
        return;

    for (int i = 0; i < NumDimensions; i++) {
        Indices[i].SetIndexStep(other.GetIndexStep(i).GetValue());
        Indices[i].SetIndexOffset(other.GetIndexOffset(i).GetValue());
    }
}

boolean ev_ArrayIndices::operator==(const ev_ArrayIndices &other) const
{
    boolean equal = FALSE;
    if (NumDimensions == other.NumDimensions)
        equal = TRUE;
    
    for (int i = 0; i < NumDimensions  &&  equal; i++)
        equal = (Indices[i] == other.Indices[i]);
        
    return equal;
}

boolean ev_ArrayIndices::SizeStepAndOffsetEqual(const ev_ArrayIndices &other) const
{
    boolean equal = FALSE;
    if (NumDimensions == other.NumDimensions)
        equal = TRUE;
    
    for (int i = 0; i < NumDimensions  &&  equal; i++)
        equal = Indices[i].SizeStepAndOffsetEqual(other.Indices[i]);
        
    return equal;
}

boolean ev_ArrayIndices::IndexTypeIdentical(const ExprType &type, int d) const
{
    if (d < NumDimensions)
        // Note that this will recurse through all the index types from d through
        // the max dimension.
        return Indices[d].IndexTypeIdentical(type);
    else
        return FALSE;
}

boolean ev_ArrayIndices::IndexStepEquals(ev_ArrayFloat val, int d) const
{
    if (d < NumDimensions)
        return Indices[d].IndexStepEquals(val);
    else
        return FALSE;
}

boolean ev_ArrayIndices::IndexOffsetEquals(ev_ArrayFloat val, int d) const
{
    if (d < NumDimensions)
        return Indices[d].IndexOffsetEquals(val);
    else
        return FALSE;
}

int ev_ArrayIndices::GetNumDimensions() const
{
    return NumDimensions;
}

const ev_ArrayCoordinate& ev_ArrayIndices::GetMaxCoord() const
{
    return MaxCoord;
}

const ExprType& ev_ArrayIndices::GetIndexType(int d) const
{
    if (d < NumDimensions)
        return Indices[d].GetIndexType();
    else
        return ExprType::NIL;
}

const ExprValueType& ev_ArrayIndices::GetIndexStep(int d) const
{
    if (d < NumDimensions)
        return Indices[d].GetIndexStep();
    else
        return ExprValueType::NIL;
}

const ExprValueType& ev_ArrayIndices::GetIndexOffset(int d) const
{
    if (d < NumDimensions)
        return Indices[d].GetIndexOffset();
    else
        return ExprValueType::NIL;
}

int ev_ArrayIndices::GetNumPoints(int d) const
{
    if (d < NumDimensions)
        return Indices[d].GetNumPoints();
    else
        return 0;
}

int ev_ArrayIndices::GetTotalNumPoints() const
{
    return MaxCoord.GetTotalNumPoints();
}

void ev_ArrayIndices::SetNumDimensions(int d)
{
    if (d > 0  &&  d <= ev_ArrayCoordinate::MaxDimension  &&  d != NumDimensions) {

        // link old end to the next index in the list
        if (NumDimensions < ev_ArrayCoordinate::MaxDimension)
            Indices[NumDimensions-1].Itype.array_type = Indices[NumDimensions].Itype;

        // set the new end link to null
        Indices[d-1].Itype.array_type.SetNull();
        
        if (d < NumDimensions)
            // Reset everything no longer being used to EXPR_INTEGER with size 0
	    for (int i = d; i < NumDimensions; i++) {
                Indices[i].Itype.internalAssignOperator(ExprType(EXPR_INTEGER), FALSE);
		Indices[i].SetNumPoints(0);
	    }
	
        NumDimensions = d;
        MaxCoord.SetNumDimensions(d);
    }
}

void ev_ArrayIndices::SetNumPoints(int size, int d)
{
    if (d < NumDimensions) {
        Indices[d].SetNumPoints(size);
        MaxCoord.SetCoord(d, size-1);
    }
}

void ev_ArrayIndices::SetNumPoints(const ev_ArrayCoordinate &maxCoord)
{
    SetNumDimensions(maxCoord.GetNumDimensions());
    MaxCoord = maxCoord;
    for (int i = 0; i < NumDimensions; i++)
        Indices[i].SetNumPoints(MaxCoord[i] + 1);
}

void ev_ArrayIndices::SetIndexType(const ExprType &type, int d)
{
    if (d < NumDimensions)
        // Exploit our friendship with ExprType and call its internal assign
        // function so that it will not delete (and recreate) the index links.
        Indices[d].Itype.internalAssignOperator(type, FALSE);
}

void ev_ArrayIndices::SetIndexStep(ev_ArrayFloat val, int d)
{
    if (d < NumDimensions)
        Indices[d].SetIndexStep(val);
}

void ev_ArrayIndices::SetIndexOffset(ev_ArrayFloat val, int d)
{
    if (d < NumDimensions)
        Indices[d].SetIndexOffset(val);
}




/* ***************************************************************************** */
/* ev_DataArray class */
/* ***************************************************************************** */

ev_DataArray::ev_DataArray(boolean enableMultiSite)
  : BaseSharedObject(), Dtype(EXPR_REAL), Indices(),
    SiteData(), StatusFlag(NoStatus), FilterFreq(TR_NO_FLOAT),
    floatArray(), dependentExpressions(BASE_SHARED_SHMINFO), creatingExpression(),
    UsageCount(0)
{
    SetMultiSiteFlag(enableMultiSite);
    AllocateDataBlocks();
}

ev_DataArray::~ev_DataArray()
{
    if (!floatArray.IsNull()) {
        floatArray.free();
        floatArray.SetNull();
    }
}

void ev_DataArray::AllocateDataBlocks()
{
    // Use to only do this in SetNumPoints. But need to have the ev_DataBlocks
    // allocated now that they contain the other site specific info, e.g. I don't
    // want someone to have to SetNumPoints before they can set DataLSB, etc.
    //
    // Set up the site array to be one more than the number of sites so we can
    // index by site number (this could be streamlined to help reduce memory
    // usage if necessary, but this is only one additional integer (pointer)
    // and insignificant compared to the array storage itself).
    //
    int neededSize = 2;  // this is the default size for 1 site
                         // need 2 elements because data is still at index 1
    if (MultiSiteEnabled())
        neededSize = EV_CURTP->GetLoadedSites().GetMaxSite() + 1;

    if (SiteData.GetSize() < neededSize) {
        // Note the argument passed to Presize is the max index we want to access.
        SiteData.PreSize(neededSize - 1);
    
        // diana, spr120834 - This use to be a site loop over loaded sites, and it
        // therefore only allocated the per-site data blocks for the sites actually
        // loaded in the 1 - MaxSite range.  Then if the adapter board is changed,
        // and the new board had less or the same number of sites as the previous
        // one, we think we don't need to allocate any additional site data. But if
        // the new board has a site loaded that the old did not, we won't have site
        // data for it. For now, allocate site data for all the sites from 1 to MaxSite.
        //
        // A more memory efficient solution will be to allocate only for loaded site
        // like it did before, but then to notify the arrays when the adapter board
        // changes so that all of the arrays can allocate data for any new sites.
        // That will be done in Unison because it will be 256 site capable.
        for (int siteIndex = 1; siteIndex < neededSize; siteIndex++) {
            ev_DataBlockPtr &blockPtr = SiteData[siteIndex];
            if (blockPtr.dref() == NULL)
                blockPtr = new(BASE_SHARED_SHMINFO) ev_DataBlock();
        }
    }
}


void ev_DataArray::AllocateData()
{
    // LTXun25954
    // Always reallocate the DataBlocks in case the number of sites has changed
    // This can happen if the user switches adapter boards
    AllocateDataBlocks();
  
    // See comment above in AllocateDataBlocks for 120834
    // Allocate data for all sites in the SiteData array. 
    int siteDataSize = SiteData.GetSize();
    for (int siteIndex = 1; siteIndex < siteDataSize; siteIndex++) {
        ev_DataBlockPtr &blockPtr = SiteData[siteIndex];
        // blockPtr cannot be null -- entries are allocated for the entire array
        blockPtr.dref()->PreSize(GetMaxCoord());
    }
}

void ev_DataArray::CopyAttrs(const ev_DataArray &other) {
    // Tell this function not to notify dependents - I only want one notification
    // and I am just going to assume that it will be needed...
    SetDataType(other.Dtype, FALSE);
    
    Indices = other.Indices;

    StatusFlag = other.StatusFlag;

    AllocateData();
}

void ev_DataArray::DeepCopy(const ev_DataArray &other)
{
    // Non const version so we can make sure the source we're copying from
    // is the right size, we aren't modifying his data, just upsizing if
    // need be.
    ev_DataArray *non_const_other = (ev_DataArray *) &other;
    non_const_other->AllocateData();

    // Be sure we're the proper size as well
    AllocateData();

    // Copy the attributes of the other array into ourself
    CopyAttrs( other );

    // GetSiteList does the right thing depending on whether "this" is 
    // multisite enabled and this will only be multisite if "other" was.
    ev_SiteNumber siteBuffer[2];
    const ev_SiteNumber *siteList = GetSiteList(ev_AllSites, siteBuffer);
    for (int siteIndex = 0; siteList[siteIndex] != ev_NoSite; siteIndex++) {
        ev_DataBlock *myData = GetDataInternal(siteList[siteIndex]);
        ev_DataBlock *otherData = other.GetDataInternal(siteList[siteIndex]);
        
        // if either is null, something is wrong...
        EV_ASSERT0(myData && otherData, "ev_DataArray::DeepCopy has NULL data pointer!!");

        // this will result in copying not only the data but also all of the
        // site specific attributes stored with the ev_DataBlock
        *myData = *otherData;
    }
}

boolean ev_DataArray::ConvertData(ArrayValueConversionFn convFn, const ev_DataArray &arr)
{
    // For now, only allowed to have float data and must be same size.
    if (GetPrimitiveDataType() != ev_ArrayId::FLOAT_DATA || !arr.GetMaxCoord().IsValid())
        return FALSE;

    // if we have the same number of points then just leave our original array
    // structure in place
    int totalPoints = GetTotalNumPoints();
    if (totalPoints != arr.GetTotalNumPoints()) {
      SetNumPoints(arr.GetMaxCoord());
      totalPoints = GetTotalNumPoints();
    }

    ev_SiteNumber siteBuffer[2];
    const ev_SiteNumber *siteList = GetSiteList(ev_AllSites, siteBuffer);
    for (int siteIndex = 0; siteList[siteIndex] != ev_NoSite; siteIndex++) {
        ev_ArrayFloat *farrIn = 
                     ((ev_DataArray*)&arr)->GetFloatArrayInternal(siteList[siteIndex]);
        ev_ArrayFloat *farr = GetFloatArrayInternal(siteList[siteIndex]);
        for (int i = 0; i < totalPoints; i++)
            farr[i] = (*convFn)(farrIn[i]);
    }

    return TRUE;
}


boolean ev_DataArray::ConvertDataInPlace(ArrayValueConversionFn convFn)
{
    // Only allowed to have float data
    if (GetPrimitiveDataType() != ev_ArrayId::FLOAT_DATA)
        return FALSE;
    
    int totalPoints = GetTotalNumPoints();
    
    ev_SiteNumber siteBuffer[2];
    const ev_SiteNumber *siteList = GetSiteList(ev_AllSites, siteBuffer);
    for (int siteIndex = 0; siteList[siteIndex] != ev_NoSite; siteIndex++) {
        ev_ArrayFloat *farr = GetFloatArrayInternal(siteList[siteIndex]);
        for (int i = 0; i < totalPoints; i++)
            farr[i] = (*convFn)(farr[i]);
    }

    return TRUE;
}


const ExprType &ev_DataArray::GetDataType() const
{
    return Dtype;
}

boolean ev_DataArray::SetDataType(const char *str)
{
    return SetDataType(ExprType(str));
}

boolean ev_DataArray::SetDataType(const ExprType& type, boolean notifyDependents)
{
    boolean validType = FALSE;
    
    if (type.HasFloatData() || type.HasIntegerData() || type.GetType() == EXPR_UNSIGNED) {
        validType = TRUE;

        if (!Dtype.Identical(type)) {
            Dtype = type;

            if (type.HasIntegerData() || IsIntForFloat())
                SiteData.ResetByteSize(sizeof(ev_ArrayInt));
            else if (type.HasFloatData())
                SiteData.ResetByteSize(sizeof(ev_ArrayFloat));
            else // is EXPR_UNSIGNED
              SiteData.ResetByteSize(sizeof(ev_ArrayUnsigned));

            if (notifyDependents)
                SetDependentsType();
        }
    }

    return validType;
}

int ev_DataArray::GetNumDimensions() const
{
    return Indices.GetNumDimensions();
}

int ev_DataArray::GetNumPoints() const
{
    // Default this to return the total number of points. That way it will be
    // consistent with returning a pointer to the beginning of the data from the
    // default GetFloatArray and GetIntArray functions.
    return GetTotalNumPoints();
}

int ev_DataArray::GetNumPoints(int dimension) const
{
    return Indices.GetNumPoints(dimension);
}

int ev_DataArray::GetTotalNumPoints() const
{
    return Indices.GetTotalNumPoints();
}

const ev_ArrayCoordinate& ev_DataArray::GetMaxCoord() const
{
    return Indices.GetMaxCoord();
}

boolean ev_DataArray::SetNumDimensions(int dim)
{
  boolean status = TRUE;
  
  if (dim > 0  &&  dim < ev_ArrayCoordinate::MaxDimension)
    Indices.SetNumDimensions(dim);
  else
    status = FALSE;
  
  return status;
}

boolean ev_DataArray::SetNumPoints(int num_points)
{
    if (GetNumDimensions() == 1)
        return SetNumPoints(num_points, 0);
    else
        return FALSE;
}

boolean ev_DataArray::SetNumPoints(int num_points, int dimension)
{
    if (dimension >= GetNumDimensions() || num_points < 0)
        return FALSE;
    
    int oldSize = GetNumPoints(dimension);
    if (num_points != oldSize   &&   IsFixedSize()) {
        EV_WARNING0(FALSE,
                    "SetNumPoints called illegally for array whose size is fixed.");
        return FALSE;
    }

    boolean moreSites = SitesIncreased();
    boolean changed = (oldSize != num_points);
    if (!changed  && !moreSites)
      return TRUE;

    int oldMaxValid = Indices.GetMaxCoord().IsValid();
    if (changed)
      Indices.SetNumPoints(num_points, dimension);
    int newMaxValid = Indices.GetMaxCoord().IsValid();

    // Only reallocate the data if we have a valid set of dimensions and the size
    // increased or if this call is the one that made the dimensions valid.
    // We also need to reallocate the data if the array is multi-site and the number
    // of sites increased.
    if ((newMaxValid  &&  !oldMaxValid)  ||
	(newMaxValid  &&  num_points > oldSize) ||
	(newMaxValid  &&  moreSites))
        AllocateData();

    DependentsNeedEval();
    
    return TRUE;
}

boolean ev_DataArray::SetNumPoints(const ev_ArrayCoordinate &maxCoord)
{
    if (IsFixedSize()) {
        if (Indices.GetMaxCoord() != maxCoord) {
            EV_WARNING0(FALSE,
                        "SetNumPoints called illegally for array whose size is fixed.");
            return FALSE;
        }
        return TRUE;
    }

    if (!maxCoord.IsValid()) {
      EV_WARNING0(FALSE, "SetNumPoints called with invalid coordinate!!");
      return FALSE;
    }
    
    // We will need to reallocate the data if the array is multi-site and the number
    // of sites increased - so initiallizing changed with that flag and check it
    // below when deciding if we need to allocate data.
    boolean moreSites = SitesIncreased();
    boolean changed = moreSites;
    int oldSize = Indices.GetTotalNumPoints();
    if (Indices.GetMaxCoord() != maxCoord) {
        Indices.SetNumPoints(maxCoord);
        changed = TRUE;
    }

    if (changed) {
        int newSize = Indices.GetTotalNumPoints();
        DependentsNeedEval();
        if (newSize > oldSize || moreSites)
            AllocateData();
    }
    
    return TRUE;
}


bool ev_DataArray::SetNumPointsInSite(int num, ev_SiteNumber sn)
{
  bool status = false;

  ev_DataBlock *data = GetDataInternal(sn);
  if (data) {
    // In multi-valued, 1-dimensional arrays only, conceptually allow different sizes
    // across the sites. This was added to support the BasicVar MLs and all I am doing
    // is putting a setter/getter for this value in the DataBlock. I still expect the
    // array to be allocated large enough to hold the max size in all the sites.
    if (GetNumDimensions() ==1 &&  MultiSiteEnabled()) {
      data->SetNumPoints(num);
      status = true;
    }
  }

  return status;
}


int ev_DataArray::GetNumPointsInSite(ev_SiteNumber sn) const
{
  int numPoints = -1;

  ev_DataBlock *data = GetDataInternal(sn);
  if (data)
    numPoints = data->GetNumPoints();

  // if this attribute has not been set by the ArrayId owner, then return the
  // allocated number of points
  if (numPoints == -1)
    numPoints = GetNumPoints();

  return numPoints;
}

ev_ArrayFloat ev_DataArray::GetDataAttribute(GetAttrFn1 fn, ev_SiteNumber sn) const
{
    ev_ArrayFloat val = TR_NO_FLOAT;
    ev_DataBlock *data = GetDataInternal(sn);
    if (data)
        val = (data->*fn)();
    return val;
}

ev_ArrayFloat
ev_DataArray::GetDataAttribute(GetAttrFn2 fn, const ev_ArrayCoordinate &coord,
			       ev_SiteNumber sn) const
{
    ev_ArrayFloat val = TR_NO_FLOAT;
    ev_DataBlock *data = GetDataInternal(sn);
    if (data)
        val = (data->*fn)(coord);
    return val;
}

void ev_DataArray::SetDataAttribute(GetAttrFn1 getfn, SetAttrFn1 setfn,
				    ev_ArrayFloat val, ev_SiteNumber sn)
{
    boolean changed = FALSE;
    
    ev_SiteNumber siteBuffer[2];
    const ev_SiteNumber *siteList = GetSiteList(sn, siteBuffer);
    for (int siteIndex = 0; siteList[siteIndex] != ev_NoSite; siteIndex++) {
        ev_DataBlock *data = GetDataInternal(siteList[siteIndex]);
        if (data  &&  (data->*getfn)() != val) {
            (data->*setfn)(val);
            changed = TRUE;
        }
    }
    
    if (changed == TRUE)
        DependentsNeedEval();
}

void ev_DataArray::SetDataAttribute(GetAttrFn2 getfn, SetAttrFn2 setfn, 
				    ev_ArrayFloat val,
				    const ev_ArrayCoordinate &coord,
				    ev_SiteNumber sn)
{
    boolean changed = FALSE;
    
    ev_SiteNumber siteBuffer[2];
    const ev_SiteNumber *siteList = GetSiteList(sn, siteBuffer);
    for (int siteIndex = 0; siteList[siteIndex] != ev_NoSite; siteIndex++) {
        ev_DataBlock *data = GetDataInternal(siteList[siteIndex]);
        if (data  &&  (data->*getfn)(coord) != val) {
            (data->*setfn)(val, coord);
            changed = TRUE;
        }
    }
    
    if (changed == TRUE)
        DependentsNeedEval();
}


void ev_DataArray::SetMin(double min, ev_SiteNumber sn)
{
    boolean changed = FALSE;
    
    ev_SiteNumber siteBuffer[2];
    const ev_SiteNumber *siteList = GetSiteList(sn, siteBuffer);
    for (int siteIndex = 0; siteList[siteIndex] != ev_NoSite; siteIndex++) {
        ev_DataBlock *data = GetDataInternal(siteList[siteIndex]);
        if (data  &&  data->GetMin() != min) {
            data->SetMin(min);
            changed = TRUE;
        }
    }
    
    if (changed == TRUE)
        DependentsNeedEval();
}

// returns min index and value
std::pair<size_t, double> ev_DataArray::GetMinIndexValue(ev_SiteNumber sn) const
{
    double minVal = TR_NO_FLOAT;
    size_t minIdx = 0;
    size_t curIdx = 0;
    ev_ConstDataArrayIterator iter(*this, sn);

    if (!iter.Done())
    {
        minVal = iter.getCurrentValue();
        // minIdx & curIdx are 0
    }
    while(!iter.Done())
    {
        double val = iter.getCurrentValue();
        ++curIdx;
        if (val < minVal)
        {
            minVal = val;
            minIdx = curIdx;
        }
    }
    return std::pair<size_t, double>(minIdx, minVal);
}

// returns max index and value
std::pair<size_t, double> ev_DataArray::GetMaxIndexValue(ev_SiteNumber sn) const
{
    double maxVal = TR_NO_FLOAT;
    size_t maxIdx = 0;
    size_t curIdx = 0;
    ev_ConstDataArrayIterator iter(*this, sn);

    if (!iter.Done())
    {
        maxVal = iter.getCurrentValue();
        // maxIdx & curIdx are 0
    }
    while(!iter.Done())
    {
        double val = iter.getCurrentValue();
        ++curIdx;
        if (val > maxVal)
        {
            maxVal = val;
            maxIdx = curIdx;
        }
    }
    return std::pair<size_t, double>(maxIdx, maxVal);
}

double ev_DataArray::GetMin(ev_SiteNumber sn) const
{
    double min = TR_NO_FLOAT;

    ev_DataBlock *data = GetDataInternal(sn);
    if (data)
      min = data->GetMin();

    if (min == TR_NO_FLOAT) {
      ev_ConstDataArrayIterator iter(*this, sn);
      if (!iter.Done())
        min = iter.getCurrentValue();
      while(!iter.Done()) {
        double val = iter.getCurrentValue();
        if (val < min)
          min = val;
      }
    }
    else if (IsIntForFloat())
      min = (min * GetDataLSB(sn)) + GetDataOffset(sn);

    return min;
}

double ev_DataArray::GetMin(const ev_ArrayCoordinate &coord,
                            ev_SiteNumber sn) const
{
    double min = TR_NO_FLOAT;

    ev_DataBlock *data = GetDataInternal(sn);
    if (data)
      min = data->GetMin(coord);

    if (min == TR_NO_FLOAT) {
      ev_ConstDataArrayIterator iter(*this, coord, GetNumPoints(GetNumDimensions()-1), sn);
      if (!iter.Done())
        min = iter.getCurrentValue();
      while(!iter.Done()) {
        double val = iter.getCurrentValue();
        if (val < min)
          min = val;
      }
    }
    else if (IsIntForFloat())
      min = (min * GetDataLSB(coord, sn)) + GetDataOffset(coord, sn);

    return min;
}


void ev_DataArray::SetMax(double max, ev_SiteNumber sn)
{
    boolean changed = FALSE;
    
    ev_SiteNumber siteBuffer[2];
    const ev_SiteNumber *siteList = GetSiteList(sn, siteBuffer);
    for (int siteIndex = 0; siteList[siteIndex] != ev_NoSite; siteIndex++) {
        ev_DataBlock *data = GetDataInternal(siteList[siteIndex]);
        if (data  &&  data->GetMax() != max) {
            data->SetMax(max);
            changed = TRUE;
        }
    }
    
    if (changed == TRUE)
        DependentsNeedEval();
}


double ev_DataArray::GetMax(ev_SiteNumber sn) const
{   
    double max = TR_NO_FLOAT;

    ev_DataBlock *data = GetDataInternal(sn);
    if (data)
      max = data->GetMax();

    if (max == TR_NO_FLOAT) {
      ev_ConstDataArrayIterator iter(*this, sn);
      if (!iter.Done())
        max = iter.getCurrentValue();
      while(!iter.Done()) {
        double val = iter.getCurrentValue();
        if (val > max)
          max = val;
      }
    }
    else if (IsIntForFloat())
      max = (max * GetDataLSB(sn)) + GetDataOffset(sn);
    
    return max;
}

double ev_DataArray::GetMax(const ev_ArrayCoordinate &coord,
				   ev_SiteNumber sn) const
{
    double max = TR_NO_FLOAT;

    ev_DataBlock *data = GetDataInternal(sn);
    if (data)
      max = data->GetMax(coord);

    if (max == TR_NO_FLOAT) {
      ev_ConstDataArrayIterator iter(*this, coord, GetNumPoints(GetNumDimensions()-1), sn);
      if (!iter.Done())
        max = iter.getCurrentValue();
      while(!iter.Done()) {
        double val = iter.getCurrentValue();
        if (val > max)
          max = val;
      }
    }
    else if (IsIntForFloat())
      max = (max * GetDataLSB(coord, sn)) + GetDataOffset(coord, sn);
    
    return max;
}

const ExprType &ev_DataArray::GetIndexType() const
{
    return GetIndexType(0);
}

const ExprType &ev_DataArray::GetIndexType(int dimension) const
{
    return Indices.GetIndexType(dimension);
}
boolean ev_DataArray::SetIndexType(const char *str, int dimension)
{
    return SetIndexType(ExprType(str), dimension);
}

boolean ev_DataArray::SetIndexType(const ExprType& type)
{
    if (GetNumDimensions() == 1)
        return SetIndexType(type, 0);
    else
        return FALSE;
}

boolean ev_DataArray::SetIndexType(const ExprType& type, int dimension)
{
    boolean validType = FALSE;

    if (dimension >= GetNumDimensions())
      return FALSE;
    
    // Once we have a way to specify an actual array to represent the
    // index we may be able to broaden this, but for now I think it only
    // makes sense to restrict this to float and int since the index is
    // calculated from its LSB (step) and offset. There are probably even
    // some of the float and int types that don't make sense now either
    // like enum, pins and pat labels but there's no real harm in letting the
    // user do it if he thinks he can make it work.
    if (type.HasFloatData()  ||  type.HasIntegerData()) {
        validType = TRUE;

        if (!Indices.IndexTypeIdentical(type, dimension)) {
            Indices.SetIndexType(type, dimension);
	    SetDependentsType();
        }
    }

    return validType;
}

const ExprValueType &ev_DataArray::GetIndexStep(int dimension) const
{
    return Indices.GetIndexStep(dimension);
}

void ev_DataArray::SetIndexStep(ev_ArrayFloat val)
{
    if (GetNumDimensions() == 1)
        SetIndexStep(val, 0);
}

void ev_DataArray::SetIndexStep(ev_ArrayFloat val, int dimension)
{
    if (dimension < GetNumDimensions() && !Indices.IndexStepEquals(val, dimension)) {
        Indices.SetIndexStep(val, dimension);
        DependentsNeedEval();
    }
}

const ExprValueType &ev_DataArray::GetIndexOffset() const
{
  return GetIndexOffset(0);
}

const ExprValueType &ev_DataArray::GetIndexOffset(int dimension) const
{
    return Indices.GetIndexOffset(dimension);
}

void ev_DataArray::SetIndexOffset(ev_ArrayFloat val)
{
    if (GetNumDimensions() == 1)
        SetIndexOffset(val, 0);
}

void ev_DataArray::SetIndexOffset(ev_ArrayFloat val, int dimension)
{
    if (dimension < GetNumDimensions() && !Indices.IndexOffsetEquals(val, dimension)) {
        Indices.SetIndexOffset(val, dimension);
        DependentsNeedEval();
    }
}


void ev_DataArray::SetReferenceValue(ev_ArrayFloat val, ev_SiteNumber sn)
{
  SetDataAttribute(&ev_DataBlock::GetReferenceValue, &ev_DataBlock::SetReferenceValue,
		   val, sn);
}

void ev_DataArray::SetReferenceValue(ev_ArrayFloat val,
				     const ev_ArrayCoordinate &coord, ev_SiteNumber sn)
{
  SetDataAttribute(&ev_DataBlock::GetReferenceValue, &ev_DataBlock::SetReferenceValue,
		   val, coord, sn);
}


ev_ArrayFloat ev_DataArray::GetDataOffset(ev_SiteNumber sn) const
{
  return GetDataAttribute(&ev_DataBlock::GetDataOffset, sn);
}

ev_ArrayFloat ev_DataArray::GetDataOffset(const ev_ArrayCoordinate &coord,
					  ev_SiteNumber sn) const
{
  return GetDataAttribute(&ev_DataBlock::GetDataOffset, coord, sn);
}

ev_ArrayFloat ev_DataArray::GetDataLSB(ev_SiteNumber sn) const
{
  return GetDataAttribute(&ev_DataBlock::GetDataLSB, sn);
}

ev_ArrayFloat ev_DataArray::GetDataLSB(const ev_ArrayCoordinate &coord,
				       ev_SiteNumber sn) const
{
  return GetDataAttribute(&ev_DataBlock::GetDataLSB, coord, sn);
}

ev_ArrayFloat ev_DataArray::GetReferenceValue(ev_ArrayFloat defaultRef,
                                              ev_SiteNumber sn) const
{
    ev_ArrayFloat ref = GetDataAttribute(&ev_DataBlock::GetReferenceValue, sn);

    // if we don't have a ref value, first see if we were passed a default to use
    if (ref == TR_NO_FLOAT)
        ref = defaultRef;

    // if we still don't have a ref, than calculate it from min/max
    if (ref == TR_NO_FLOAT)
        ref = (GetMax(sn) - GetMin(sn)) / 2.0;
    
    return ref;
}

ev_ArrayFloat ev_DataArray::GetReferenceValue(const ev_ArrayCoordinate &coord,
					      ev_ArrayFloat defaultRef,
                                              ev_SiteNumber sn) const
{
    ev_ArrayFloat ref = GetDataAttribute(&ev_DataBlock::GetReferenceValue, coord, sn);

    // if we don't have a ref value, first see if we were passed a default to use
    if (ref == TR_NO_FLOAT)
        ref = defaultRef;

    // if we still don't have a ref, than calculate it from min/max
    if (ref == TR_NO_FLOAT)
        ref = (GetMax(coord, sn) - GetMin(coord, sn)) / 2.0;
    
    return ref;
}



int ev_DataArray::ComputeIndex(const ev_ArrayCoordinate &coord) const
{
  return coord.Flatten(GetMaxCoord());
}

int ev_DataArray::ComputeArrayOffset(const ev_ArrayCoordinate &coord) const
{
    // This coord arg should have one less than num dimensions to access one of
    // the arrays. Make a new coord with 0 for the last dimension and use it
    // to calculate the offset we need.
    int offset = -1;
    int numExpectedDim = coord.GetNumDimensions() + 1;
    if (numExpectedDim == Indices.GetNumDimensions()) {
        ev_ArrayCoordinate myCoord(coord);

        myCoord.SetNumDimensions(numExpectedDim);
	myCoord.SetCoord(numExpectedDim-1, 0);

        offset = ComputeIndex(myCoord);
    }
    return offset;
}


ev_DataBlock *ev_DataArray::GetDataInternal(ev_SiteNumber sn) const
{
    ev_SiteNumber site = sn;
    if (!MultiSiteEnabled())
      site = 1;
    if (site < SiteData.GetSize())
      return (ev_DataBlock *)(SiteData[site].dref());
    else
      return NULL;
}


void *ev_DataArray::GetArrayInternal(ev_SiteNumber sn) const
{
    void *array = NULL;
    ev_DataBlock *dataBlock = GetDataInternal(sn);
    if (dataBlock)
        array = dataBlock->GetArray();

    return array;
}


ev_ArrayFloat *ev_DataArray::GetFloatArrayInternal(ev_SiteNumber sn)
{
    // This version is called by the internal functions that do the array
    // operations to get the entire array. It is also called by the version of
    // GetFloatArray without the coord arg - part of effort to make a multi-dim array
    // accessible in a reasonable default way with the 1d interface.
    ev_ArrayFloat *fArray = NULL;
    void *array = GetArrayInternal(sn);
    if (array != NULL) {
        ev_ArrayId::DataType primDType = GetPrimitiveDataType();
        switch (primDType) {
        case ev_ArrayId::INT_DATA:
        case ev_ArrayId::UNSIGNED_DATA:
        {
            // This function is called in some non-performance critical areas
            // where it deals with all data as a float for simplicity.
            // So I had to update it to deal with the new unsigned type.
            // Only one of these is valid -- get them both here and use appropriate one
            // in code below.
            ev_ArrayInt *IArr = (ev_ArrayInt*)array;
            ev_ArrayUnsigned *UArr = (ev_ArrayUnsigned*)array;

            int NumPoints = GetTotalNumPoints();
            if (floatArray.IsNull()  ||  
                floatArray.get_size() < (sizeof(ev_ArrayFloat) * NumPoints)) {
                if (!floatArray.IsNull())
                    floatArray.free();
                floatArray.malloc(sizeof(ev_ArrayFloat) * NumPoints, BASE_SHARED_SHMINFO);
            }
            fArray = (ev_ArrayFloat*)floatArray.dref();

	    if (GetNumDimensions() > 1) {
	      // setup coordinate to access each data lsb/offset
	      ev_ArrayCoordinate dataAttrCoord(GetMaxCoord());
	      dataAttrCoord.SetNumDimensions(GetNumDimensions() - 1);
	      
	      // the number of points in each data array is the number of points in
	      // the last dimension
	      int numDataPoints = GetNumPoints(GetNumDimensions() - 1);
	    
	      int offset = 0;
	      for (ev_ArrayCoordIterator iter(dataAttrCoord); !iter.Done(); iter.Next())
	      {
		for (int ii = 0; ii < numDataPoints; ii++) {
                  if (primDType == ev_ArrayId::INT_DATA)
                    fArray[ii+offset] = (IArr[ii+offset] * GetDataLSB(iter(),sn)) +
		                                              GetDataOffset(iter(),sn);
                  else // it's UNSIGNED_DATA
                    fArray[ii+offset] = UArr[ii+offset];
                }
		offset += numDataPoints;
	      }
	    }
	    else
	      for (int ii = 0; ii < NumPoints; ii++) {
                if (primDType == ev_ArrayId::INT_DATA)
                  fArray[ii] = (IArr[ii] * GetDataLSB(sn)) + GetDataOffset(sn);
                else // it's UNSIGNED_DATA
                  fArray[ii] = UArr[ii];
              }
            break;
	}
        case ev_ArrayId::FLOAT_DATA:
            fArray = (ev_ArrayFloat*)array;
            break;
        default: break;
        }
    }
    
    return fArray;
}

ev_ArrayFloat *ev_DataArray::GetFloatArrayInternal(const ev_ArrayCoordinate &coord,
                                                   ev_SiteNumber sn)
{
    ev_ArrayFloat *fArray = NULL;

    // This coordinate should have one less dimension than the DataArray.
    int offset = ComputeArrayOffset(coord);
    if (offset < 0)
        return fArray;
    
    void *array = GetArrayInternal(sn);
    if (array != NULL) {
        ev_ArrayId::DataType primDType = GetPrimitiveDataType();
        switch (primDType) {
        case ev_ArrayId::INT_DATA:
        case ev_ArrayId::UNSIGNED_DATA:
        {
            ev_ArrayInt *IArr = ((ev_ArrayInt*)array) + offset;
            ev_ArrayUnsigned *UArr = (ev_ArrayUnsigned*)array;

            // num data points is size of last dimension
            int NumPoints = GetNumPoints(GetNumDimensions() - 1);
            if (floatArray.IsNull()  ||  
                floatArray.get_size() < (sizeof(ev_ArrayFloat) * NumPoints)) {
                if (!floatArray.IsNull())
                    floatArray.free();
                floatArray.malloc(sizeof(ev_ArrayFloat) * NumPoints, BASE_SHARED_SHMINFO);
            }
            fArray = (ev_ArrayFloat*)floatArray.dref();

            for (int ii = 0; ii < NumPoints; ii++) {
              if (primDType == ev_ArrayId::INT_DATA)
                fArray[ii] = (IArr[ii] * GetDataLSB(coord,sn)) + GetDataOffset(coord,sn);
              else // it's UNSIGNED_DATA
                fArray[ii] = UArr[ii];
            }

            break;
        }
        case ev_ArrayId::FLOAT_DATA:
            fArray = ((ev_ArrayFloat*)array) + offset;
            break;
        default: break;
        }
    }
    
    return fArray;
}

ev_ArrayFloat *ev_DataArray::GetFloatArray(ev_SiteNumber sn)
{
    DependentsNeedEval();
    return GetFloatArrayInternal(sn);
}

ev_ArrayFloat *ev_DataArray::GetFloatArray(const ev_ArrayCoordinate &coord,
                                           ev_SiteNumber sn)
{
    DependentsNeedEval();
    return GetFloatArrayInternal(coord, sn);
}

const ev_ArrayFloat *ev_DataArray::GetFloatArray(ev_SiteNumber sn) const
{
    // I don't like "const" functions that really do change their
    // member data - but in this case I consider it acceptable
    // since the member that will potentially be modified (floatArray)
    // is only used for temporary results (convert stored integer values to
    // corresponding floats with data offset and lsb) and everytime it is
    // requested it will be recalculated...
    return ((ev_DataArray*)this)->GetFloatArrayInternal(sn);
}

const ev_ArrayFloat *ev_DataArray::GetFloatArray(const ev_ArrayCoordinate &coord,
                                                 ev_SiteNumber sn) const
{
    return ((ev_DataArray*)this)->GetFloatArrayInternal(coord, sn);
}

ev_ArrayInt *ev_DataArray::GetIntArray(ev_SiteNumber sn)
{
    DependentsNeedEval();
    return (ev_ArrayInt *)GetArrayInternal(sn);
}

ev_ArrayInt *ev_DataArray::GetIntArray(const ev_ArrayCoordinate &coord, ev_SiteNumber sn)
{
    // Call the const version
    DependentsNeedEval();
    return (ev_ArrayInt *)(((const ev_DataArray*)this)->GetIntArray(coord, sn));
}

const ev_ArrayInt *ev_DataArray::GetIntArray(ev_SiteNumber sn) const 
{
    return (const ev_ArrayInt *)GetArrayInternal(sn);
}

const ev_ArrayInt *ev_DataArray::GetIntArray(const ev_ArrayCoordinate &coord,
                                             ev_SiteNumber sn) const 
{
    const ev_ArrayInt *array = NULL;
    
    int offset = ComputeArrayOffset(coord);
    if (offset > -1) {
        array = (const ev_ArrayInt*)GetArrayInternal(sn);
        if (array != NULL)
            array += offset;
    }
    
    return array;
}

ev_ArrayUnsigned* ev_DataArray::GetUnsignedArray(ev_SiteNumber sn)
{
  DependentsNeedEval();
  return (ev_ArrayUnsigned *)GetArrayInternal(sn);
}

ev_ArrayUnsigned* ev_DataArray::GetUnsignedArray(const ev_ArrayCoordinate &coord, 
                                                 ev_SiteNumber sn)
{
  // Call the const version
  DependentsNeedEval();
  return (ev_ArrayUnsigned *)(((const ev_DataArray*)this)->GetUnsignedArray(coord, sn));
}

const ev_ArrayUnsigned* ev_DataArray::GetUnsignedArray(ev_SiteNumber sn) const
{
  return (const ev_ArrayUnsigned *)GetArrayInternal(sn);
}

const ev_ArrayUnsigned* ev_DataArray::GetUnsignedArray(const ev_ArrayCoordinate &coord, 
                                                       ev_SiteNumber sn) const
{
  const ev_ArrayUnsigned *array = NULL;
  
  int offset = ComputeArrayOffset(coord);
  if (offset > -1) {
    array = (const ev_ArrayUnsigned*)GetArrayInternal(sn);
    if (array != NULL)
      array += offset;
  }
  
  return array;
}
 
ev_ArrayFloat ev_DataArray::GetFloatValue(int index, ev_SiteNumber sn) const
{
    return GetFloatValue(ev_ArrayCoordinate(index), sn);
}

ev_ArrayFloat ev_DataArray::GetFloatValue(const ev_ArrayCoordinate &coord,
                                          ev_SiteNumber sn) const
{
    ev_ArrayFloat val = TR_NO_FLOAT;

    int index = ComputeIndex(coord);
    void *array = GetArrayInternal(sn);

    if (array != NULL  &&  index >= 0  &&  index < GetTotalNumPoints()) {
        ev_ArrayId::DataType primDType = GetPrimitiveDataType();
        if (primDType == ev_ArrayId::INT_DATA)
            // this works even if array is not IntForFloat because of the
            // defaults for the data LSB and offset
	    val = ((ev_ArrayInt*)array)[index] * GetDataLSB(coord,sn) + 
	                                                     GetDataOffset(coord,sn);
        else if (primDType == ev_ArrayId::UNSIGNED_DATA)
            val = ((ev_ArrayUnsigned*)array)[index];
        else if (primDType == ev_ArrayId::FLOAT_DATA)
            val = ((ev_ArrayFloat*)array)[index];
    }

    return val;
}


boolean ev_DataArray::SetFloatValue(ev_ArrayFloat val, const ev_ArrayCoordinate &coord,
                                    ev_SiteNumber sn)
{
    boolean status = FALSE;

    int index = ComputeIndex(coord);
    void *array = GetArrayInternal(sn);

    if (array != NULL  &&  index >= 0  &&  index < GetTotalNumPoints()) {
      boolean changed = FALSE;
      status = TRUE;

      ev_ArrayId::DataType primDType = GetPrimitiveDataType();
      if (primDType == ev_ArrayId::INT_DATA) {
        // works even if array is not IntForFloat because of LSB and offset defaults
        ev_ArrayInt newVal =
	         (ev_ArrayInt)((val - GetDataOffset(coord,sn))/GetDataLSB(coord,sn));

        if (((ev_ArrayInt*)array)[index] != newVal) {
          ((ev_ArrayInt*)array)[index] = newVal;
           changed = TRUE;
        }
      }
      else if (primDType == ev_ArrayId::UNSIGNED_DATA) {
        ev_ArrayUnsigned newUVal = (ev_ArrayUnsigned)val;
        if (((ev_ArrayUnsigned*)array)[index] != newUVal) {
          ((ev_ArrayUnsigned*)array)[index] = newUVal;
          changed = TRUE;
        }
      }
      else if (primDType == ev_ArrayId::FLOAT_DATA) {
        if (((ev_ArrayFloat*)array)[index] != val) {
          ((ev_ArrayFloat*)array)[index] = val;
          changed = TRUE; 
        }
      }
      else
        status = FALSE;

      if (changed)
        DependentsNeedEval();
    }

    return status;
}

ev_ArrayInt ev_DataArray::GetIntValue(int index, ev_SiteNumber sn) const
{
    return GetIntValue(ev_ArrayCoordinate(index), sn);
}

ev_ArrayInt ev_DataArray::GetIntValue(const ev_ArrayCoordinate &coord,
                                      ev_SiteNumber sn) const
{
    ev_ArrayInt val = TR_NO_INT;

    int index = ComputeIndex(coord);
    void *array = GetArrayInternal(sn);

    if (array != NULL  &&  index >= 0  &&  index < GetTotalNumPoints()) {
        ev_ArrayId::DataType primDType = GetPrimitiveDataType();
        if (primDType == ev_ArrayId::INT_DATA)
            val = ((ev_ArrayInt*)array)[index];
        else if (primDType == ev_ArrayId::UNSIGNED_DATA)
            val = ((ev_ArrayUnsigned*)array)[index];
        else if (primDType == ev_ArrayId::FLOAT_DATA)
            val = (ev_ArrayInt)((ev_ArrayFloat*)array)[index];
    }

    return val;
}

boolean ev_DataArray::SetIntValue(ev_ArrayInt val, const ev_ArrayCoordinate &coord,
                                  ev_SiteNumber sn)
{
    boolean status = FALSE;
    
    int index = ComputeIndex(coord);
    void *array = GetArrayInternal(sn);
    
    if (array != NULL  &&  index >= 0  &&  index < GetTotalNumPoints()) {
      boolean changed = FALSE;
      status = TRUE;

      ev_ArrayId::DataType primDType = GetPrimitiveDataType();
      if (primDType == ev_ArrayId::INT_DATA) {
        if (((ev_ArrayInt*)array)[index] != val) {
          ((ev_ArrayInt*)array)[index] = val;
          changed = TRUE;
        }
      }
      else if (primDType == ev_ArrayId::UNSIGNED_DATA) {
        if (((ev_ArrayUnsigned*)array)[index] != (ev_ArrayUnsigned)val) {
          ((ev_ArrayUnsigned*)array)[index] = (ev_ArrayUnsigned)val;
          changed = TRUE;
        }
      }
      else if (primDType == ev_ArrayId::FLOAT_DATA) {
        if (((ev_ArrayFloat*)array)[index] != (ev_ArrayFloat)val) {
          ((ev_ArrayFloat*)array)[index] = (ev_ArrayFloat)val;
          changed = TRUE;
        }
      }
      else
        status = FALSE;

      if (changed)
        DependentsNeedEval();
    }

    return status;
}

bool ev_DataArray::GetUnsignedValue(ev_ArrayUnsigned &val, int index, 
                                    ev_SiteNumber sn) const
{
  return GetUnsignedValue(val, ev_ArrayCoordinate(index), sn);
}

bool ev_DataArray::GetUnsignedValue(ev_ArrayUnsigned &val, 
                                    const ev_ArrayCoordinate &coord,
                                    ev_SiteNumber sn) const
{
  // For now I am not converting the other types to unsigned
  // I only expect to use this for unsigned data
  bool isGood = false;
  if (GetPrimitiveDataType() == ev_ArrayId::UNSIGNED_DATA) {
    int index = ComputeIndex(coord);
    void *array = GetArrayInternal(sn);

    if (array != NULL  &&  index >= 0  &&  index < GetTotalNumPoints()) {
      val = ((ev_ArrayUnsigned*)array)[index];
      isGood = true;
    }
  }
  return isGood;
}


int ev_DataArray::GetIndex(ev_ArrayFloat indexValue, int dimension) const
{
  int val = TR_NO_INT;
  
  // For now just round the result and cast it to an integer.
  // rint converts a double into an integer in double format.
  if (dimension < GetNumDimensions())
    val = (int)rint((indexValue - GetIndexOffset(dimension).GetValue())/GetIndexStep(dimension).GetValue());

  return val;
}


ExprValueType ev_DataArray::GetIndexValue(int index, int dimension) const
{
  if (dimension < GetNumDimensions())
    return  ((index * GetIndexStep(dimension).GetValue()) + GetIndexOffset(dimension).GetValue());
  else
    return ExprValueType::NIL;
}

double ev_DataArray::GetDisplayValue(const ev_ArrayCoordinate &coord,
                                     ev_SiteNumber sn) const
{
    double val = GetFloatValue(coord, sn);
    if (val != TR_NO_FLOAT)
        val = Dtype.ConvertValueToExternal(val);

    return val;
}


double ev_DataArray::GetIndexDisplayValue(int index, int dimension) const
{
    double indexVal =  GetIndexValue(index, dimension).GetValue();
    return GetIndexType(dimension).ConvertValueToExternal(indexVal);
}


void ev_DataArray::SetStatus(evD_StatusFlags bits)
{
    StatusFlag = evD_StatusFlags(StatusFlag | bits);

    if (IsIntForFloat())
        SiteData.ResetByteSize(sizeof(ev_ArrayInt));
}

void ev_DataArray::ResetStatus(evD_StatusFlags bits)
{
    boolean wasIntForFloat = IsIntForFloat();
    
    StatusFlag = evD_StatusFlags(StatusFlag & ~bits);

    if (!wasIntForFloat  &&  IsIntForFloat())
        // we didn't have IntForFloat set and now we do - so reset the byte size
        // for an integer array
        SiteData.ResetByteSize(sizeof(ev_ArrayInt));
    
    else if (wasIntForFloat  &&  !IsIntForFloat() &&
             !Dtype.HasIntegerData())
        // We had IntForFloat set and now we don't. So if the data is not
        // integer data we need to reset the byte size for a float array.
        SiteData.ResetByteSize(sizeof(ev_ArrayFloat));
}

ev_DataArray::evD_StatusFlags ev_DataArray::GetStatus() const
{
    return StatusFlag;
}


boolean ev_DataArray::IsFixedSize() const
{
    if (StatusFlag & ev_DataArray::FixedSize)
        return TRUE;
    else
        return FALSE;
}


boolean ev_DataArray::IsIntForFloat() const
{
    if (StatusFlag & ev_DataArray::IntForFloat)
        return TRUE;
    else
        return FALSE;
}

boolean ev_DataArray::HasIntegerData() const
{
  return GetPrimitiveDataType() == ev_ArrayId::INT_DATA;
}


boolean ev_DataArray::HasAnyIntegerData() const
{
  ev_ArrayId::DataType dataType = GetPrimitiveDataType();
  return (dataType == ev_ArrayId::INT_DATA || dataType == ev_ArrayId::UNSIGNED_DATA);
}


ev_ArrayId::DataType ev_DataArray::GetPrimitiveDataType() const
{
  ev_ArrayId::DataType dataType = ev_ArrayId::NO_DATA_TYPE;

  if (GetDataType().HasIntegerData() || IsIntForFloat())
    dataType = ev_ArrayId::INT_DATA;
  else if (GetDataType().HasFloatData())
    dataType = ev_ArrayId::FLOAT_DATA;
  else if (GetDataType().GetType() == EXPR_UNSIGNED)
    dataType = ev_ArrayId::UNSIGNED_DATA;

  return dataType;
}

void ev_DataArray::SetMultiSiteFlag(boolean enableFlag)
{
    if (MultiSiteEnabled() != enableFlag) {
        if (enableFlag)
            SetStatus(ev_DataArray::MultiSite);
        else
            ResetStatus(ev_DataArray::MultiSite);

	// This will allocate all of the arrays for us as needed.
        AllocateData();
        
        // If we have data allocated already, and we are enabling multi-site
        // then copy the existing data to all the other sites.
        // If we had data and are disabling multi-site, then I am just going
        // to leave the unused data in place since it shouldn't be referenced.
	//
	// diana, LTXun25954, 4/2003: I updated AllocateData so that it always
	// allocates the data blocks (in case the number of sites has changed) and
	// moved the now combined call outside of this if. It occurs to me that there
	// could be a problem with the code below if an array is multi-site, switched
	// to single-site and then switched back to multi-site. There might have
	// already been data in the multi-site entries and the code below will copy
	// site 1 over that. Is that the right thing to do or not? Since I'm not sure
	// I'm leaving it like this.
        if (GetTotalNumPoints() > 0  &&  MultiSiteEnabled()) {

            // Get the data we had to start with
            ev_DataBlock *firstArray = SiteData[1].dref();

            // if this array is null - something is wrong
            EV_ASSERT0(firstArray != NULL, "ev_DataArray::SetMultiSiteFlag has NULL data!");
            
            for (int i = 2; i < SiteData.GetSize(); i++) {
                ev_DataBlock *nextArray = SiteData[i].dref();
                // We only have data in the loaded sites - so check the array ptr first
                if (nextArray)
                    *nextArray = *firstArray;
            }
        }
    }
}

boolean ev_DataArray::MultiSiteEnabled() const
{
    if (StatusFlag & ev_DataArray::MultiSite)
        return TRUE;
    else
        return FALSE;
}

boolean ev_DataArray::SitesIncreased() const
{
  if (MultiSiteEnabled()) {
    int neededSize = EV_CURTP->GetLoadedSites().GetMaxSite() + 1;
    if (SiteData.GetSize() < neededSize)
      return TRUE;
  }
  return FALSE;
}


const ev_SiteNumber *ev_DataArray::GetSiteList (ev_SiteNumber sn,
                                                ev_SiteNumber buffer[2]) const
{
   if (sn == ev_AllSites  &&  MultiSiteEnabled())
      return EV_CURTP->GetLoadedSites().GetSiteList();
   else {
      if (sn == ev_AllSites)
	 sn = 1;
      buffer[0] = sn;
      buffer[1] = ev_NoSite;
      return buffer;
   }
}





int ev_DataArray::GetUsageCount() const
{
    return UsageCount;
}

int ev_DataArray::IncrementUsageCount()
{
    return ++UsageCount;
}

int ev_DataArray::DecrementUsageCount()
{
    return --UsageCount;
}


void ev_DataArray::AddDependentExpression(Expr *e)
{
    //
    // NOTE: The expression that is being added isn't actually the dependent.
    // It is the one whose value is this array. It is only its dependents that
    // that are this arrays dependents. Hence when dependents are notified
    // we tell the expression to notify only its dependents and not itself.
    //
    if (e) {
        // first make sure we don't already have this one - don't want any
        // duplicates in the list...
        for (int i = 0; i < dependentExpressions.GetSize(); i++)
            if (dependentExpressions[i].dref() == e)
                return;
        
        int availSlot = dependentExpressions.FindEmpty();
        dependentExpressions[availSlot] = *e;
    }
}


void ev_DataArray::RemoveDependentExpression(Expr *e)
{
    if (e) {
        int exprIndex = -1;
        for (int i = 0; i < dependentExpressions.GetSize(); i++)
            if (dependentExpressions[i].dref() == e) {
                // we don't own the expr, so we just null out our pointer to it
                dependentExpressions[i].SetNull(); 
                break;
            }
    }
}

void ev_DataArray::DependentsNeedEval()
{
    for (int i = 0; i < dependentExpressions.GetSize(); i++) {
      if (!dependentExpressions[i].IsNull())  {
        Expr *depExpr = dependentExpressions[i].dref();

	// The TRUE tells the expression to set the eval flag only for its
	// dependents and not for itself.
	depExpr->SetNeedsEval(TRUE);

        // diana, SPR141649, 8/21/2012
        // But we do need to bump the transaction counts for each dependent expr for
        // things like loading the parameter cache which triggers off of it.
        // Discovered this hole when I changed how the multi-site transaction counts work
        depExpr->SetTransactionCount(ev_ExprAssignTransactionCount());
      }
    }
}


void ev_DataArray::SetDependentsType()
{
    // We're here because someone changed this array's type. If we have dependent
    // expressions we need to update them. Note that dependent expressions are
    // specifically those expressions whose value is the array id for this
    // data array. There are two general cases for this The most obvious is
    // an expression like "Array(10, 20V)" or "SomeArray1 + SomeArray2". The
    // user should not be changing the data or the type of these resulting arrays.
    // But if they do then setting needs parse will reallocate the array
    // and reset the types.  Now the other case is in the case of jammed values
    // and that is the one this is really written for - in that case we need to
    // keep the array type info in the ExprType of the Expr consistent with
    // the array type we store here. So if the dependent expression has a jammed
    // value (presumably this is an array id), then update its type. We also
    // still need to tell it that it needs to parse - because it is JAMMED it won't
    // actually reparse but it will tell its other dependent expressions to
    // to reparse and that's important so that they see this type update.
    for (int i = 0; i < dependentExpressions.GetSize(); i++)
        if (!dependentExpressions[i].IsNull()) {
            Expr *expr = dependentExpressions[i].dref();
            
            if (expr->IsStatusFlagSet(JAMMED)) {
                expr->GetExprType().SetIndirectType(Dtype);
                expr->GetExprType().SetArrayIndexType(GetIndexType());
            }
                
	    // The TRUE tells the expression to set the parse flag only for its
	    // dependents and not for itself.
            expr->SetNeedsParse(TRUE);
        }
}


void ev_DataArray::SetCreatingExpression (const ExprPtr &e)
{
    creatingExpression = e;
}


const Expr* ev_DataArray::GetCreatingExpression () const
{
    if (!creatingExpression.IsNull())
        return creatingExpression.dref();
    else
        return NULL;
}


boolean ev_DataArray::operate(const ev_DataArray &arr1, const ev_DataArray &arr2,
                              EvArrayIdOperationType op, ev_SiteNumber sn)
{
    boolean status = FALSE;

    // This is only suppose to be called from evaluate, so the site number will
    // never be ev_AllSites. So don't complicate the code by allowing it.
    if (sn < 1  ||  sn > EV_CURTP->GetLoadedSites().GetMaxSite())
      return status;

    // Make sure we have input data and that the two input arrays have the same size
    // and index step and offset.
    if (arr1.GetTotalNumPoints() > 0  &&
        arr1.Indices.SizeStepAndOffsetEqual(arr2.Indices)) {

        // If the input is multisite, then make sure this array is also. But we
        // don't want to disable this multisite just because the input is not.
        if (arr1.MultiSiteEnabled() || arr2.MultiSiteEnabled())
            SetMultiSiteFlag(TRUE);

        // set my size as needed to match the input
        if (!SetNumPoints(arr1.Indices.GetMaxCoord()))
            return FALSE;

        // We are not allowed to produce IntForFloat results at this time
        // so if this status is set, reset it.  If we ever allow this, then
        // the resulting floating point data that is calculated will have
        // to be converted back to its corresponding IntForFloat format.
        if (IsIntForFloat())
            ResetStatus(ev_DataArray::IntForFloat);
        
        ev_ConstDataArrayIterator iter1((ev_DataArray&)arr1, sn);
        ev_ConstDataArrayIterator iter2((ev_DataArray&)arr2, sn);
        ev_DataArrayIterator iterMe(*this, sn);

        while(!iter1.Done()) {
            switch(op) {
              case EV_ARRAY_PLUS:  
                iterMe.setCurrentValue(iter1.getCurrentValue() + iter2.getCurrentValue());
                break;
              case EV_ARRAY_MINUS:  
                iterMe.setCurrentValue(iter1.getCurrentValue() - iter2.getCurrentValue());
                break;
              case EV_ARRAY_MULT: 
                iterMe.setCurrentValue(iter1.getCurrentValue() * iter2.getCurrentValue());
                break;
              case EV_ARRAY_DIV:
                iterMe.setCurrentValue(iter1.getCurrentValue() / iter2.getCurrentValue());
                break;
              default:
                return FALSE;
            }
        }
        
	// Set our index step and offset to correspond to the input.
	Indices.AssignStepsAndOffsets(arr1.Indices);
	
        status = TRUE;
    }

    return status;
}

boolean ev_DataArray::operate(const ev_DataArray &arr1, double val, 
                              EvArrayIdOperationType op, ev_SiteNumber sn)
{
    return operate(arr1, val, op, sn, TRUE);
}

boolean ev_DataArray::operate(double val, const ev_DataArray &arr1, 
                              EvArrayIdOperationType op, ev_SiteNumber sn)
{
    return operate(arr1, val, op, sn, FALSE);
}

boolean ev_DataArray::operate(const ev_DataArray &arr1, double val, 
                              EvArrayIdOperationType op, ev_SiteNumber sn,
                              boolean arrayIsOnTheLeft)
{
    boolean status = FALSE;

    // This is only suppose to be called from evaluate, so the site number will
    // never be ev_AllSites. So don't complicate the code by allowing it.
    if (sn < 1  ||  sn > EV_CURTP->GetLoadedSites().GetMaxSite())
      return status;
    
    // Make sure we have input data.
    if (arr1.GetTotalNumPoints() > 0) {

        // If the input is multisite, then make sure this array is also. But we
        // don't want to disable this multisite just because the input is not.
        if (arr1.MultiSiteEnabled())
            SetMultiSiteFlag(TRUE);

        // set my size as needed to match the input
        if (!SetNumPoints(arr1.Indices.GetMaxCoord()))
            return FALSE;
        
        // We are not allowed to produce IntForFloat results at this time
        // so if this status is set, reset it.  If we ever allow this, then
        // the resulting floating point data that is calculated will have
        // to be converted back to its corresponding IntForFloat format.
        if (IsIntForFloat())
            ResetStatus(ev_DataArray::IntForFloat);
        

        ev_ConstDataArrayIterator iter1((ev_DataArray&)arr1, sn);
        ev_DataArrayIterator iterMe(*this, sn);
        while(!iter1.Done()) {
            double op1 = 0.0, op2 = 0.0;
            if (arrayIsOnTheLeft) {
                op1 = iter1.getCurrentValue();
                op2 = val;
            }
            else {
                op1 = val;
                op2 = iter1.getCurrentValue();
            }
            switch(op) {
              case EV_ARRAY_PLUS:           
                iterMe.setCurrentValue(op1 + op2); break;
              case EV_ARRAY_RATIO_PLUS:     
                iterMe.setCurrentValue(RatioPlus(op1, op2)); break;
              case EV_ARRAY_OCTAVE_PLUS:    
                iterMe.setCurrentValue(OctavePlus(op1, op2)); break;
              case EV_ARRAY_DECADE_PLUS:    
                iterMe.setCurrentValue(DecadePlus(op1, op2)); break;
              case EV_ARRAY_DB_PLUS:        
                iterMe.setCurrentValue(DbPlus(op1, op2)); break;
              case EV_ARRAY_DB_POWER_PLUS:  
                iterMe.setCurrentValue(DbPowerPlus(op1, op2)); break;
              case EV_ARRAY_MINUS:          
                iterMe.setCurrentValue(op1 - op2); break;
              case EV_ARRAY_RATIO_MINUS:    
                iterMe.setCurrentValue(RatioMinus(op1, op2)); break;
              case EV_ARRAY_OCTAVE_MINUS:   
                iterMe.setCurrentValue(OctaveMinus(op1, op2)); break;
              case EV_ARRAY_DECADE_MINUS:   
                iterMe.setCurrentValue(DecadeMinus(op1, op2)); break;
              case EV_ARRAY_DB_MINUS:       
                iterMe.setCurrentValue(DbMinus(op1, op2)); break;
              case EV_ARRAY_DB_POWER_MINUS: 
                iterMe.setCurrentValue(DbPowerMinus(op1, op2));  break;
              case EV_ARRAY_MULT:           
                iterMe.setCurrentValue(op1 * op2); break;
              case EV_ARRAY_DIV:            
                iterMe.setCurrentValue(op1 / op2); break;
              default:
                return FALSE;
            }
        }

	// Set our index step and offset to correspond to the input.
	Indices.AssignStepsAndOffsets(arr1.Indices);
	
        status = TRUE;
    }

    return status;
}

boolean ev_DataArray::logical_operate(const ev_DataArray &arr1, const ev_DataArray &arr2,
                                      EvArrayIdOperationType op, ev_SiteNumber sn)
{
    boolean status = FALSE;

    // This is only suppose to be called from evaluate, or from the array bit
    // functions added for LTXun06728. In either case, the site number will
    // never be ev_AllSites. So don't complicate the code by allowing it.
    if (sn < 1  ||  sn > EV_CURTP->GetLoadedSites().GetMaxSite())
      return status;
    
    // Make sure it is a supported logical operation
    if (op != EV_ARRAY_AND && op != EV_ARRAY_OR && op != EV_ARRAY_XOR)
      return status;

    // Make sure we have input data and that the two input arrays have the same size.
    // At this point we assume that the types are appropriate for logical ops.
    // Note that for LTXun06728, which added array versions of the Bit functions,
    // I loosened the restrictions on the index step and offset, and now just
    // check that size of dimensions are the same. I also loosened the data type
    // restriction to be more consistent with the existing Bit functions, namely that
    // EXPR_REAL is ok as long as it is scalar (has no units). 
    if (arr1.GetTotalNumPoints() > 0  && arr1.GetMaxCoord() == arr2.GetMaxCoord()) {

        // If the input is multisite, then make sure this array is also. But we
        // don't want to disable this multisite just because the input is not.
        if (arr1.MultiSiteEnabled() || arr2.MultiSiteEnabled())
            SetMultiSiteFlag(TRUE);

        // set my size as needed to match the input
        if (!SetNumPoints(arr1.Indices.GetMaxCoord()))
            return FALSE;


	// If this function is being called from the array bit functions, then
	// the resulting array will be integer. So if it is not, then 1) we must
	// be getting called via the logical operators, 2) this array type will
	// be the same as the input arrays, so that means the input arrays have units
	// and 3) since the input arrays must have integer data, that means they must
	// be IntForFloat, so the result should be too.
        //
        // diana, 3/5/2009 -- I DON'T BELIEVE THAT COMMENT -- I don't see any
        // checking in expr_type.cxx that makes sure arrays used in logical
        // operations have integer data... this is the code that was here...
	//   if (!HasIntegerData())
        //      SetStatus(ev_DataArray::IntForFloat);
        // I don't think it actually makes sense to do logical operations on
        // IntForFloat, but I changed this anyway to set this array to IntForFloat if 
        // either input is IntForFloat
        if (arr1.IsIntForFloat()  ||  arr2.IsIntForFloat())
          SetStatus(ev_DataArray::IntForFloat);

        ev_ConstDataArrayIterator iter1((ev_DataArray&)arr1, sn);
        ev_ConstDataArrayIterator iter2((ev_DataArray&)arr2, sn);
        ev_DataArrayIterator iterMe(*this, sn);

        while(!iter1.Done()) {
	  switch (op) {
	    case EV_ARRAY_AND:
              iterMe.setCurrentBits(iter1.getCurrentBits() & iter2.getCurrentBits());
              break;
	    case EV_ARRAY_OR:
              iterMe.setCurrentBits(iter1.getCurrentBits() | iter2.getCurrentBits());
              break;
	    case EV_ARRAY_XOR:
              iterMe.setCurrentBits(iter1.getCurrentBits() ^ iter2.getCurrentBits());
              break;
        default: break;
	  }
        }
	
	// Set our index step and offset to correspond to the input.
	// For LTXun06728, don't do this anymore -- I think it makes more sense
	// for the result of bitwise ops to result in simple integer index types
	// with a 0 offset and step of 1. 
	//Indices.AssignStepsAndOffsets(arr1.Indices);
	
        status = TRUE;
    }

    return status;
}

boolean ev_DataArray::logical_operate(const ev_DataArray &arr1, int ival,
                                      EvArrayIdOperationType op, ev_SiteNumber sn)
{
    boolean status = FALSE;

    // This is only suppose to be called from evaluate, or from the array bit
    // functions added for LTXun06728. In either case, the site number will
    // never be ev_AllSites. So don't complicate the code by allowing it.
    if (sn < 1  ||  sn > EV_CURTP->GetLoadedSites().GetMaxSite())
      return status;

    // Make sure it is a supported logical operation
    if (op != EV_ARRAY_AND  &&  op != EV_ARRAY_OR  && 
        op != EV_ARRAY_XOR  &&  op != EV_ARRAY_NOT)
      return status;

    // See comments in above in the version of logical_operate that takes two
    // arrays regarding changes made to handle both float and int for LTXun06728.
    
    // Make sure we have input data.
    // At this point we assume that the types are appropriate for adding.
    if (arr1.GetTotalNumPoints() > 0) {

        // If the input is multisite, then make sure this array is also. But we
        // don't want to disable this multisite just because the input is not.
        if (arr1.MultiSiteEnabled())
            SetMultiSiteFlag(TRUE);

        // set my size as needed to match the input
        if (!SetNumPoints(arr1.Indices.GetMaxCoord()))
            return FALSE;
        
        // diana, 3/6/09 - I updated this when I updated this code with the new iter
	// See comment in above version of logical_operate that takes two arrays for why
        if (arr1.IsIntForFloat())
          SetStatus(ev_DataArray::IntForFloat);
        
        ev_ConstDataArrayIterator iter1((ev_DataArray&)arr1, sn);
        ev_DataArrayIterator iterMe(*this, sn);

        // Note: Expr::Evaluate is passing in the int by call ExprValueType::GetIntValue
        // and that function is doing the unsigned range checking to determine if the 
        // double in the Expr is really an unsigned, and also taking care of
        // rounding issues. So all we have to do is point at the memory as an
        // unsigned and the bits will be correct for both signed ints and unsigned.
        unsigned32 &uval = *((unsigned32*)(&ival));
        while(!iter1.Done()) {	  
	  switch (op) {
            case EV_ARRAY_AND:
              iterMe.setCurrentBits(iter1.getCurrentBits() & uval);
              break;
            case EV_ARRAY_OR: 
              iterMe.setCurrentBits(iter1.getCurrentBits() | uval);
              break;
            case EV_ARRAY_XOR:
              iterMe.setCurrentBits(iter1.getCurrentBits() ^ uval);
              break;
            case EV_ARRAY_NOT:
              iterMe.setCurrentBits(!iter1.getCurrentBits());
              break;
            default: break;
          }
	}

	// Set our index step and offset to correspond to the input.
	// For LTXun06728, don't do this anymore -- I think it makes more sense
	// for the result of bitwise ops to result in simple integer index types
	// with a 0 offset and step of 1. 
	//Indices.AssignStepsAndOffsets(arr1.Indices);
	
        status = TRUE;
    }

    return status;
}


boolean ev_DataArray::subrange(const ev_DataArray &arr1,
                               const ev_ArrayCoordinate &minIndex,
                               const ev_ArrayCoordinate &maxIndex, ev_SiteNumber sn)
{
    boolean status = FALSE;

    // This is only suppose to be called from evaluate, so the site number will
    // never be ev_AllSites. So don't complicate the code by allowing it.
    if (sn < 1  ||  sn > EV_CURTP->GetLoadedSites().GetMaxSite())
      return status;

    // make sure min/max indices are within range of arr1 indices
    int minMaxGood = TRUE;
    int numMinDimensions = minIndex.GetNumDimensions();
    if (numMinDimensions == maxIndex.GetNumDimensions()  &&
	numMinDimensions == arr1.GetNumDimensions())
        for (int coordIndex = 0; coordIndex < numMinDimensions; coordIndex++) {
            if (minIndex[coordIndex] < 0  ||
                maxIndex[coordIndex] > arr1.Indices.GetMaxCoord()[coordIndex]  ||
                minIndex[coordIndex] > maxIndex[coordIndex])
                minMaxGood = FALSE;
        }
    else
        minMaxGood = FALSE;
                
    if (arr1.GetArrayInternal(sn) != NULL  &&  minMaxGood) {
      
      // If the input is multisite, then make sure this array is also. But we
      // don't want to disable this multisite just because the input is not.
      if (arr1.MultiSiteEnabled())
	SetMultiSiteFlag(TRUE);

      // Set up resulting array size coordinate. Note that the ranges where
      // the min==max results in elimination of that dimension
      ev_ArrayCoordinate newMaxCoord;
      newMaxCoord.SetNumDimensions(numMinDimensions);
      int newDimNum = 0;
      for (int coordIndex = 0; coordIndex < numMinDimensions; coordIndex++)
	if (minIndex[coordIndex] != maxIndex[coordIndex])
          newMaxCoord.SetCoord(newDimNum++, maxIndex[coordIndex] - minIndex[coordIndex]);
      newMaxCoord.SetNumDimensions(newDimNum);
      
      // set my size as needed to match the range
      if (!SetNumPoints(newMaxCoord))
          return FALSE;

      ev_ConstDataArrayIterator iter1((ev_DataArray&)arr1, sn);
      ev_DataArrayIterator iterMe(*this, sn);
      for (ev_ArrayCoordIterator cIter(minIndex, maxIndex); 
           !cIter.Done()  && !iterMe.Done(); cIter.Next())
      {
        iterMe.setCurrentValue(iter1.getValue(arr1.ComputeIndex(cIter())));
      }

      // Our index steps correspond to the input and the index offsets are
      // based on the min index at each dimension that we retained.
      newDimNum = 0;
      for (int dim = 0; dim < numMinDimensions; dim++) {
	if (minIndex[dim] != maxIndex[dim]) {
	  Indices.SetIndexStep(arr1.GetIndexStep(dim).GetValue(), newDimNum);
	  Indices.SetIndexOffset(arr1.GetIndexValue(minIndex[dim], dim).GetValue(), newDimNum++);
	}
      }
      
      status = TRUE;
    }

    return status;
}


boolean ev_DataArray::subarray(const ev_DataArray &arr1,
			       const ev_ArrayCoordinate &coord, ev_SiteNumber sn)
{
    boolean status = FALSE;

    // coord must have less dimensions than the input array otherwise it is not
    // specifying a subarray 
    int coordGood = TRUE;
    int numCoordDim = coord.GetNumDimensions();
    int arr1Dim = arr1.GetNumDimensions();
    ev_ArrayCoordinate arr1MaxCoord(arr1.Indices.GetMaxCoord());
    if (numCoordDim < arr1Dim) {
      // make sure coord is within range of arr1 indices
      for (int c = 0; c < numCoordDim; c++)
	if (coord[c]  < 0 || coord[c] > arr1MaxCoord[c])
	  coordGood = FALSE;
    }
    else
      coordGood = FALSE;

    if (coordGood) {
      
      // setup min/max index and call the subrange function
      ev_ArrayCoordinate minIndex;
      minIndex.SetNumDimensions(arr1Dim);
      minIndex.Reset();      // this sets all the indices to 0
      ev_ArrayCoordinate maxIndex(arr1MaxCoord);
      for (int c = 0; c < numCoordDim; c++) {
	// The input coord specifies the fixed part of the array dimensions.
	// We only iterate over the remaining indices of the input array.
	minIndex.SetCoord(c, coord[c]);
	maxIndex.SetCoord(c, coord[c]);
      }
     
      status = subrange(arr1, minIndex, maxIndex, sn);
    }
    return status;
}


boolean ev_DataArray::subarray(const ev_DataArray &arr1,
			       const ev_ArrayCoordinate &minCoord,
			       const ev_ArrayCoordinate &maxCoord,
			       ev_SiteNumber sn)
{
    boolean status = FALSE;

    // coord must have less dimensions than the input array otherwise it is not
    // specifying a subarray 
    int coordsGood = TRUE;
    int numMinDim = minCoord.GetNumDimensions();
    int arr1Dim = arr1.GetNumDimensions();
    ev_ArrayCoordinate arr1MaxCoord(arr1.Indices.GetMaxCoord());
    if (numMinDim < arr1Dim  &&  numMinDim == maxCoord.GetNumDimensions()) {
      // make sure coords are within range of arr1 indices
      for (int c = 0; c < numMinDim; c++)
	if (minCoord[c] < 0  ||  maxCoord[c] > arr1MaxCoord[c]  ||
	    minCoord[c] >  maxCoord[c])
	  coordsGood = FALSE;
    }
    else
      coordsGood = FALSE;

    if (coordsGood) {
      
      // setup min/max index and call the subrange function
      ev_ArrayCoordinate minIndex;
      minIndex.SetNumDimensions(arr1Dim);
      minIndex.Reset();      // this sets all the indices to 0
      ev_ArrayCoordinate maxIndex(arr1MaxCoord);
      for (int c = 0; c < numMinDim; c++) {
	// We initialized the min/max to 0 and max of the input array.
	// Reset the parts specified by the input coords.
	minIndex.SetCoord(c, minCoord[c]);
	maxIndex.SetCoord(c, maxCoord[c]);
      }
     
      status = subrange(arr1, minIndex, maxIndex, sn);
    }
    
    return status;
}


boolean ev_DataArray::indexValues(const ev_DataArray &arr1, int dimension)
{
    // Index values are site independent so this should not be a multisite array.
    // Reset it if it is.
    SetMultiSiteFlag(FALSE);
      
    // IndexValues is by definition a one-dimensional array, so set up our size
    // as a one dimensional array with size of the specified dimension of the input.
    int dimSize = arr1.GetNumPoints(dimension);
    ev_ArrayCoordinate newSize(dimSize - 1);
    if (!SetNumPoints(newSize))
        return FALSE;
        
    ev_ArrayInt *iarr = NULL;
    ev_ArrayFloat *farr = NULL;
    if (HasIntegerData()) {
        iarr = GetIntArray();
        EV_ASSERT0(iarr != NULL, "ev_DataArray::indexValues data is NULL!!");
    }
    else {
        farr = GetFloatArray();
        EV_ASSERT0(farr != NULL, "ev_DataArray::indexValues data is NULL!!");
    }
        
    for (int i = 0; i < dimSize; i++)
        if (iarr)
            iarr[i] = (int)arr1.GetIndexValue(i, dimension).GetValue();
        else
            farr[i] = arr1.GetIndexValue(i, dimension).GetValue();

    // Set our index step and offset for a scalar index, i.e. step = 1, offset = 0
    SetIndexStep(1, 0);
    SetIndexOffset(0, 0);
	
    return TRUE;
}


//
// What I think copyData should do:
//
//   "this"           input: arr          sn             action
// ------------------------------------------------------------------------------
//  1.  is multisite    is multisite       n              this[n] = arr[n]
//  2.  is multisite    is multisite       ev_AllSites    for (i = loaded-site)
//                                                           this[i] = arr[i]
//
//  3.  is multisite    not multisite       n              this[n] = arr[1]
//  4.  is multisite    not multisite       ev_AllSites    this[all] = arr[1]
//
//  5.  not multisite   is multisite       n              this[1] = arr[n]
//  6.  not multisite   is multisite       ev_AllSites    make this multisite - do (2)
//
//  7.  not multisite   not multisite       n              this[1] = arr[1]
//  8.  not multisite   not multisite       ev_AllSites    this[1] = arr[1]
//
boolean ev_DataArray::copyData(const ev_DataArray &arr, ev_SiteNumber sn)
{
    boolean status = FALSE;

    // If the site number is all sites and the input is multisite, then set myself
    // to multi site.
    if (sn == ev_AllSites  &&  arr.MultiSiteEnabled())
        SetMultiSiteFlag(TRUE);
        
    // Always set my index attributes, i.e. dimensions, sizes and types,
    // to match the input.
    Indices = arr.Indices;
    AllocateData();

    // The array iterator was written is to try and handle all the data types and to
    // facilitate that, the getter returns the data in a double and the setter takes
    // a double. Then internaly it knows the type and does the appropriate cast.
    // Unfortunately this does not result in the desired behavior if this array holds
    // integer data, and the array we are copying holds unsigned data, because at the 
    // point in time where the setter casts the value to an integer, all it has is
    // the double it was passed. It does not know that an unsigned value was put into 
    // the double, and if it is to big to fit in a signed int, the value you get is
    // max negative int, when what I want is the negative number that the unsigned
    // corresponds to.  So I have to special case that.
    bool haveUintIntoInt = false;
    if (GetDataType().GetType() == EXPR_INTEGER  &&
        arr.GetDataType().GetType() == EXPR_UNSIGNED) {
      haveUintIntoInt = true;
    }

    ev_SiteNumber siteBuffer[2];
    const ev_SiteNumber *siteList = GetSiteList(sn, siteBuffer);
    for (int siteIndex = 0; siteList[siteIndex] != ev_NoSite; siteIndex++) {
      ev_ConstDataArrayIterator iter((ev_DataArray&)arr, siteList[siteIndex]);
      ev_DataArrayIterator iterMe(*this, siteList[siteIndex]);
      while(!iter.Done()) {
        if (haveUintIntoInt) {
          double arrVal = iter.getCurrentValue();
          unsigned uval = (unsigned)arrVal;
          iterMe.setCurrentValue(*(int*)&uval);
        }
        else
          iterMe.setCurrentValue(iter.getCurrentValue());
      }
      status = TRUE;
    }

    if (status)
        DependentsNeedEval();
    
    return status;
}


void ev_DataArray::DebugDump(FILE *fp, int indent) const
{
    DebugDumpStats(fp, indent);
    SiteData.DebugDump(fp, indent, Indices.GetMaxCoord(), GetPrimitiveDataType());
}


void ev_DataArray::DebugDumpStats(FILE *fp, int indent) const
{
    const char *ident = EV_NS(Indent(indent));
    const char *dtype = EV_NS(Dtype.PrintType());
    const char *ffreq = (FilterFreq==TR_NO_FLOAT)?"TR_NO_FLOAT":EV_NS(feng(FilterFreq, 2));
    fprintf(fp, "%sev_DataArray %s, StatusFlag 0x%X, UsageCount %d, TotalNumPoints %d\n",
            ident, EV_NS(to_cmd_line()), StatusFlag, UsageCount, GetTotalNumPoints());
    fprintf(fp, "%sFilter Freq = %s, MultiSite %s\n", ident,
            ffreq, MultiSiteEnabled()?"is enabled":"is not enabled");
    fprintf(fp, "%sDataType %s, Number of Dimensions %d\n", ident, dtype,
            GetNumDimensions());

    int i = 0;
    for (i = 0; i < GetNumDimensions(); i++) {
        const char *itype = EV_NS(GetIndexType(i).PrintType());
        const char *istep = EV_NS(feng(GetIndexStep(i).GetValue(), 0));
        const char *ioff = EV_NS(feng(GetIndexOffset(i).GetValue(), 0));
        fprintf(fp, "%sDimension %d: IndexType %s, IndexStep %s, IndexOffset %s, Size %d\n",
                ident, i, itype, istep, ioff, GetNumPoints(i));
    }

    int depCount = 0;
    for (i = 0; i < dependentExpressions.GetSize(); i++)
        if (!dependentExpressions[i].IsNull())
            depCount++;
    fprintf(fp, "%s%d dependent expressions:\n", ident, depCount);
    for (i = 0; i < dependentExpressions.GetSize(); i++)
        if (!dependentExpressions[i].IsNull())
            fprintf(fp, "  %s", EV_NS(dependentExpressions[i].dref()->to_cmd_line()));
    fprintf(fp, "\n");
}


ev_DataAttributes::ev_DataAttributes() 
                  : Min(TR_NO_FLOAT), 
                    Max(TR_NO_FLOAT), 
                    DataOffset(0.0),
                    DataLSB(1.0), 
                    RefValue(TR_NO_FLOAT)  
{};




