//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily - Contractor
// Module: ArrayId.cxx
// Created: Sep 08, 1997
// Description:
//

#include <evc_ArrayId.hxx>
#include <DataArray.hxx>
#include <TestProg.hxx>

//
// Debug information
//
// from shmem:   bits  array_id  <your-bit-value>
// 
//               BIT_O - turn on trace at top of each function
//               BIT_1 - DataArray creation/allocation/deallocation
//               BIT_2 - usage counts
//               BIT_3 - op= and copy ctor
//               BIT_4 - DataArray creation/deletion
//                       different from BIT_1 because only prints when usage cound
//                       goes to 0 and array is actually deleted
//
//
// This code can be used to turn on debug from PHASE_ART regression tests
//
//    statement_id stid = LAST_ID;
//    boolean rtn = match_name_to_statement_id("array_id", &stid);
//    ev_sid_ptr->data[stid].DebugFlags = 0xffff;  // e.g. turns all on
//    ev_sid_ptr->data[stid].DebugFlags = 0x0002;  // e.g. turns on creat/alloc/dealloc

// Replace these with EV_CURTP->ArrayIdAllocations and EV_CURTP->ArrayIdDeallocations
// so that is can be tracked as a total across all processes and referenced from
// the shmem program.
//int TotalIdsAllocated = 0;
//int TotalIdsDeallocated = 0;



////////////////////////////////////////////////////////////////////////////////
//
//            Destructor  and  Constructors
//
////////////////////////////////////////////////////////////////////////////////


// The main constructor and the destructor are inline because they
// are called during evaluation and need to be fast.
ev_ArrayId::ev_ArrayId(const ev_ArrayId &arr) : idNumber (InvalidId())
{
    *this = arr;
}

    
////////////////////////////////////////////////////////////////////////////////
//
//            Private member functions
//
////////////////////////////////////////////////////////////////////////////////
ev_DataArray* ev_ArrayId::MakeData(boolean enableMultiSite)
{
    //TotalIdsAllocated++;
    EV_CURTP->IncrementArrayIdAllocations();
    
    ev_DataArrayList &arr =  EV_CURTP->GetDataArray();
    idNumber = arr.FindEmpty();
    EV_ASSERT0 (idNumber >= 0, "ev_ArrayId cannot allocate array ID!");

    ev_DataArray *data = new(BASE_SHMINFO) ev_DataArray(enableMultiSite);
    EV_ASSERT0(data != NULL, "ev_ArrayId::ev_ArrayId() couldn't allocate ev_DataArray");
    
    data->IncrementUsageCount();
    arr[idNumber] = *data;

    return data;
}


inline ev_DataArray* ev_ArrayId::LookupData()
{
    ev_DataArray *data = NULL;

    if (idNumber >= 0) {
        ev_DataArrayList &arr =  EV_CURTP->GetDataArray();
        data = arr[idNumber].dref();
    }
        
    return data;
}


const ev_DataArray* ev_ArrayId::GetDataArray() const
{
    return ((ev_ArrayId*)this)->LookupData();
}


ev_DataArray* ev_ArrayId::GetDataArray()
{
    return LookupData();
}

int ev_ArrayId::IncrementUsageCount()
{
    int count = -1;
    
    ev_DataArray *data = LookupData();
    if (data) {
        count = data->IncrementUsageCount();
    }
    
    return count;
}


int ev_ArrayId::DecrementUsageCount()
{
    int count = -1;
    
    ev_DataArray *data = LookupData();
    if (data)
        count = data->DecrementUsageCount();
    
    return count;
}




////////////////////////////////////////////////////////////////////////////////
//
//            Public member functions
//
////////////////////////////////////////////////////////////////////////////////
ev_ArrayId& ev_ArrayId::operator=(const ev_ArrayId &arr)
{
    // nothing to do if we are already set to the same number
    if (idNumber == arr.idNumber) {
        return *this;
    }
    
    Deallocate();
    idNumber = arr.idNumber;

    // increment the usage counter
    IncrementUsageCount();

    return *this;
}


void ev_ArrayId::CopyAttrs(const ev_ArrayId &arr)
{
    if (arr.IsValid()) {
        Allocate(arr.MultiSiteEnabled());
        GetDataArray()->CopyAttrs(*arr.GetDataArray());
    }
    else
        // In the case where the input array is not allocated (not valid), we
        // interpret deep copy to mean to deallocate ourself. 
        Deallocate();

}

void ev_ArrayId::DeepCopy(const ev_ArrayId &arr)
{
    if (arr.IsValid()) {
        Allocate(arr.MultiSiteEnabled());
        GetDataArray()->DeepCopy(*arr.GetDataArray());
    }
    else
        // In the case where the input array is not allocated (not valid), we
        // interpret deep copy to mean to deallocate ourself. 
        Deallocate();
}


boolean ev_ArrayId::ConvertDataInPlace(ArrayValueConversionFn fn)
{
    boolean stat = FALSE;
    
    if (IsValid())
        stat = GetDataArray()->ConvertDataInPlace(fn);

    return stat;
}


ev_ArrayId ev_ArrayId::ConvertData(ArrayValueConversionFn fn) const
{
    ev_ArrayId newId;

    if (IsValid()) {
        newId.Allocate(MultiSiteEnabled());

        if (newId.IsValid()) {
            // Originally, I considered first doing a deep copy of this array
            // followed by a ConvertDataInPlace. Problem with that is that if the
            // original data is IntForFloat, then the deep copy will be too.
            // But the result of the conversion should always be a simple float...
            // Also, after the conversion, the current reference value, min, max,
            // and data offset/lsb don't seem appropriate to me, so I am not copying
            // those from this array to the converted one. I'm not sure about the filter
            // frequency maybe that should be copied???
            newId.SetDataType(GetDataType());
	    newId.SetNumDimensions(GetNumDimensions());
	    for (int i = 0; i < GetNumDimensions(); i++) {
	      newId.SetIndexType(GetIndexType(i), i);
	      newId.SetIndexOffset(GetIndexOffset(i).GetValue(), i);
	      newId.SetIndexStep(GetIndexStep(i).GetValue(), i);
	    }

            if (newId.GetDataArray()->ConvertData(fn, *GetDataArray()) == FALSE)
                newId.Deallocate();
        }
    }

    return newId;
}


boolean ev_ArrayId::operator==(const ev_ArrayId &arr) const
{
    return (boolean)(idNumber == arr.idNumber);
}


int ev_ArrayId::GetNumPoints() const
{   int num = 0;
    if (IsValid())
        num = GetDataArray()->GetNumPoints();

    return num;
}

int ev_ArrayId::GetNumPoints(int dimension) const
{   int num = 0;
    if (IsValid())
        num = GetDataArray()->GetNumPoints(dimension);

    return num;
}

int ev_ArrayId::GetTotalNumPoints() const
{   int num = 0;
    if (IsValid())
        num = GetDataArray()->GetTotalNumPoints();

    return num;
}

int ev_ArrayId::GetNumDimensions() const
{   int num = 0;
    if (IsValid())
        num = GetDataArray()->GetNumDimensions();

    return num;
}

ev_ArrayCoordinate ev_ArrayId::GetMaxCoord() const
{
    if (IsValid())
       return GetDataArray()->GetMaxCoord();

    return ev_ArrayCoordinate();
}

ev_ArrayFloat ev_ArrayId::GetMin(ev_SiteNumber sn) const
{
  return (ev_ArrayFloat)GetMinDouble(sn);
}
ev_ArrayFloat ev_ArrayId::GetMax(ev_SiteNumber sn) const
{
  return (ev_ArrayFloat)GetMaxDouble(sn);
}
double ev_ArrayId::GetMinDouble(ev_SiteNumber sn) const
{
  double val = TR_NO_FLOAT;

  if (IsValid())
    val = GetDataArray()->GetMin(sn);

  return val;
}


double ev_ArrayId::GetMaxDouble(ev_SiteNumber sn) const
{
  double val = TR_NO_FLOAT;

  if (IsValid())
    val = GetDataArray()->GetMax(sn);

  return val;
}


// helper function for ev_ArrayId::GetMinIndexValue and ev_ArrayId::GetMaxIndexValue
namespace
{
    // based on the algorithm from "eli.thegreenplace.net/2015/memory-layout-of-multi-dimensional-arrays/"
    // converts the index of a linear to multi-dimensional
    std::vector<size_t> ConvertIndexToMultiDim(const ev_ArrayId* arr, size_t index)
    {
        // gets the size of each dimension
        int numDim = arr->GetNumDimensions();
        std::vector<size_t> sizeDim;
        for (int d = 0; d < numDim; ++d)
            sizeDim.push_back(arr->GetNumPoints(d));

        // calculates the multiplier for each dimension (used to compute indices)
        std::vector<size_t> multDim(numDim, 1);
        for (int d = 0; d < numDim; ++d)
        {
            for (int m = d + 1; m < numDim; m++)
                multDim[d] *= sizeDim[m];
        }

        // computes indices starting from the first (index 0) while keeping track of
        // how many spaces are left (indexLeft)
        size_t indexLeft = index;
        std::vector<size_t> coords(numDim, 0);
        for (int d = 0; d < numDim && indexLeft > 0; ++d)
        {
            for (int i = 0; i < sizeDim[d]; ++i)
            {
                if (i * multDim[d] <= indexLeft)
                    coords[d] = i;
                else
                    break;
            }
            indexLeft -= coords[d] * multDim[d];
        }
        return coords;
    }
}

std::pair<std::vector<size_t>, double> ev_ArrayId::GetMinIndexValue(ev_SiteNumber sn) const
{
    if (IsValid())
    {
        std::pair<size_t, double> minIndexValue = GetDataArray()->GetMinIndexValue(sn);
        std::pair<std::vector<size_t>, double> minIndexValueCoords(ConvertIndexToMultiDim(this, std::get<0>(minIndexValue)), std::get<1>(minIndexValue));
        return minIndexValueCoords;
    }

    return std::pair<std::vector<size_t>, double>({}, TR_NO_FLOAT);
}

std::pair<std::vector<size_t>, double> ev_ArrayId::GetMaxIndexValue(ev_SiteNumber sn) const
{
    if (IsValid())
    {
        std::pair<size_t, double> maxIndexValue = GetDataArray()->GetMaxIndexValue(sn);
        std::pair<std::vector<size_t>, double> maxIndexValueCoords(ConvertIndexToMultiDim(this, std::get<0>(maxIndexValue)), std::get<1>(maxIndexValue));
        return maxIndexValueCoords;
    }

    return std::pair<std::vector<size_t>, double>({}, TR_NO_FLOAT);
}

const ExprType& ev_ArrayId::GetDataType() const
{
    if (IsValid())
        return GetDataArray()->GetDataType();
    else
        return ExprType::NIL;
}

const ExprType& ev_ArrayId::GetIndexType() const
{
    if (IsValid())
        return GetDataArray()->GetIndexType();
    else
        return ExprType::NIL;
}

const ExprType& ev_ArrayId::GetIndexType(int dimension) const
{
    if (IsValid())
        return GetDataArray()->GetIndexType(dimension);
    else
        return ExprType::NIL;
}

const ExprValueType& ev_ArrayId::GetIndexStep(int dimension) const
{
    if (IsValid())
        return GetDataArray()->GetIndexStep(dimension);
    else
        return ExprValueType::NIL;
}

const ExprValueType& ev_ArrayId::GetIndexOffset() const
{
    if (IsValid())
        return GetDataArray()->GetIndexOffset();
    else
        return ExprValueType::NIL;
}

const ExprValueType& ev_ArrayId::GetIndexOffset(int dimension) const
{
    if (IsValid())
        return GetDataArray()->GetIndexOffset(dimension);
    else
        return ExprValueType::NIL;
}
ev_ArrayFloat ev_ArrayId::GetReferenceValue(ev_SiteNumber sn) const
{   ev_ArrayFloat val = TR_NO_FLOAT;

    if (IsValid())
        val = GetDataArray()->GetReferenceValue(TR_NO_FLOAT, sn);

    return val;
}

ev_ArrayFloat ev_ArrayId::GetReferenceValue(const ev_ArrayCoordinate &coord,
					    ev_SiteNumber sn) const
{   ev_ArrayFloat val = TR_NO_FLOAT;

    if (IsValid())
        val = GetDataArray()->GetReferenceValue(coord, TR_NO_FLOAT, sn);

    return val;
}
ev_ArrayFloat ev_ArrayId::GetReferenceValue(ev_ArrayFloat defaultRef,
                                            const ev_ArrayCoordinate &coord,
					    ev_SiteNumber sn) const
{   ev_ArrayFloat val = TR_NO_FLOAT;

    if (IsValid())
        val = GetDataArray()->GetReferenceValue(coord, defaultRef, sn);

    return val;
}

boolean ev_ArrayId::SetNumDimensions(int num)
{
    boolean stat = FALSE;
    if (IsValid())
        stat = GetDataArray()->SetNumDimensions(num);

    return stat;
}


boolean ev_ArrayId::SetNumPoints(const ev_ArrayCoordinate& maxCoord)
{
    boolean stat = FALSE;
    if (IsValid())
        stat = GetDataArray()->SetNumPoints(maxCoord);

    return stat;
}


boolean ev_ArrayId::SetNumPoints(int num)
{
    boolean stat = FALSE;
    if (IsValid())
        stat = GetDataArray()->SetNumPoints(num);

    return stat;
}

int ev_ArrayId::GetNumPointsInSite (ev_SiteNumber sn) const
{
  int numPoints = 0;
  if (IsValid())
    numPoints = GetDataArray()->GetNumPointsInSite(sn);

  return numPoints;
}


bool ev_ArrayId::SetNumPointsInSite (int num, ev_SiteNumber sn)
{
  bool stat = false;
  if (IsValid())
    stat = GetDataArray()->SetNumPointsInSite(num, sn);

  return stat;
}

void ev_ArrayId::SetMin(ev_ArrayFloat min, ev_SiteNumber sn)
{
    if (IsValid())
        GetDataArray()->SetMin(min, sn);
}

void ev_ArrayId::SetMax(ev_ArrayFloat max, ev_SiteNumber sn)
{
    if (IsValid())
        GetDataArray()->SetMax(max, sn);
}
boolean ev_ArrayId::SetDataType(const char *str)
{
    boolean stat = FALSE;
    if (IsValid())
        stat = GetDataArray()->SetDataType(str);

    return stat;
}

boolean ev_ArrayId::SetDataType(const ExprType &type)
{
    boolean stat = FALSE;
    if (IsValid())
        stat = GetDataArray()->SetDataType(type);

    return stat;
}

boolean ev_ArrayId::SetIndexType(const char *str, int dimension)
{
    boolean stat = FALSE;
    if (IsValid())
        stat = GetDataArray()->SetIndexType(str, dimension);

    return stat;
}

boolean ev_ArrayId::SetIndexType(const ExprType &type)
{
    boolean stat = FALSE;
    if (IsValid())
        stat = GetDataArray()->SetIndexType(type);

    return stat;
}

boolean ev_ArrayId::SetIndexType(const ExprType &type, int dimension)
{
    boolean stat = FALSE;
    if (IsValid())
        stat = GetDataArray()->SetIndexType(type, dimension);

    return stat;
}

void ev_ArrayId::SetIndexStep(ev_ArrayFloat val)
{
    if (IsValid())
        GetDataArray()->SetIndexStep(val);
}

void ev_ArrayId::SetIndexStep(ev_ArrayFloat val, int dimension)
{
    if (IsValid())
        GetDataArray()->SetIndexStep(val, dimension);
}

void ev_ArrayId::SetIndexOffset(ev_ArrayFloat val)
{
    if (IsValid())
        GetDataArray()->SetIndexOffset(val);
}

void ev_ArrayId::SetIndexOffset(ev_ArrayFloat val, int dimension)
{
    if (IsValid())
        GetDataArray()->SetIndexOffset(val, dimension);
}
void ev_ArrayId::SetReferenceValue(ev_ArrayFloat val, ev_SiteNumber sn)
{
    if (IsValid())
        GetDataArray()->SetReferenceValue(val, sn);
}

void ev_ArrayId::SetReferenceValue(ev_ArrayFloat val,
				   const ev_ArrayCoordinate &coord, ev_SiteNumber sn)
{
    if (IsValid())
        GetDataArray()->SetReferenceValue(val, coord, sn);
}
void ev_ArrayId::SetMultiSiteFlag(boolean flag)
{
    if (IsValid())
        GetDataArray()->SetMultiSiteFlag(flag);
}

boolean ev_ArrayId::MultiSiteEnabled() const
{
    if (IsValid())
        return GetDataArray()->MultiSiteEnabled();
    else
        return FALSE;
}

void ev_ArrayId::SetLoaded()
{
    if (IsValid())
        GetDataArray()->SetStatus(ev_DataArray::Loaded);
}

void ev_ArrayId::ResetLoaded()
{
    if (IsValid())
        GetDataArray()->ResetStatus(ev_DataArray::Loaded);
}

boolean ev_ArrayId::IsLoaded() const
{   boolean loaded = FALSE;

    if (IsValid()  &&
        GetDataArray()->GetStatus() & ev_DataArray::Loaded)
        loaded = TRUE;

    return loaded;
}

void ev_ArrayId::SetIntForFloat()
{
    if (IsValid())
        GetDataArray()->SetStatus(ev_DataArray::IntForFloat);
}


boolean ev_ArrayId::HasIntegerData() const
{   boolean intData = FALSE;

    if (IsValid()  &&  GetDataArray()->HasIntegerData())
        intData = TRUE;

    return intData;
}

boolean ev_ArrayId::HasAnyIntegerData() const
{   boolean intData = FALSE;

    if (IsValid()  &&  GetDataArray()->HasAnyIntegerData())
        intData = TRUE;

    return intData;
}

ev_ArrayId::DataType ev_ArrayId::GetPrimitiveDataType() const
{
  DataType dType = NO_DATA_TYPE;

  if (IsValid())
    dType = GetDataArray()->GetPrimitiveDataType();

  return dType;
}

ev_ArrayFloat* ev_ArrayId::GetFloatArray(ev_SiteNumber sn)
{
    if (IsValid())
        return GetDataArray()->GetFloatArray(sn);
    else
        return NULL;
}

ev_ArrayFloat* ev_ArrayId::GetFloatArray(const ev_ArrayCoordinate &coord,
                                         ev_SiteNumber sn)
{
    if (IsValid())
        return GetDataArray()->GetFloatArray(coord, sn);
    else
        return NULL;
}

const ev_ArrayFloat* ev_ArrayId::GetFloatArray(ev_SiteNumber sn) const
{
    if (IsValid())
        return GetDataArray()->GetFloatArray(sn);
    else
        return NULL;
}

const ev_ArrayFloat* ev_ArrayId::GetFloatArray(const ev_ArrayCoordinate &coord,
                                               ev_SiteNumber sn) const
{
    if (IsValid())
        return GetDataArray()->GetFloatArray(coord, sn);
    else
        return NULL;
}

const ev_ArrayFloat* ev_ArrayId::GetConstFloatArray(ev_SiteNumber sn) const
{
    // This version of the function provides an interface for non-const
    // evc_ArrayIds to call when they do not intend to modify the data.
    // i.e. this code:
    //         ev_ArrayId myid;
    //         const float *data = myid.GetFloatArray()
    // will call the non-const version of GetFloatArray. The only way to call the
    // const version is either to cast const-ness into the ev_ArrayId (ugly!)
    // or provide a const version of the function with a different name.
    return GetFloatArray(sn);
}

ev_ArrayInt* ev_ArrayId::GetIntArray(ev_SiteNumber sn)
{
    if (IsValid())
        return GetDataArray()->GetIntArray(sn);
    else
        return NULL;
}

ev_ArrayInt* ev_ArrayId::GetIntArray(const ev_ArrayCoordinate &coord, ev_SiteNumber sn)
{
    if (IsValid())
        return GetDataArray()->GetIntArray(coord, sn);
    else
        return NULL;
}

const ev_ArrayInt* ev_ArrayId::GetIntArray(ev_SiteNumber sn) const
{
    if (IsValid())
        return GetDataArray()->GetIntArray(sn);
    else
        return NULL;
}

const ev_ArrayInt* ev_ArrayId::GetIntArray(const ev_ArrayCoordinate &coord,
                                           ev_SiteNumber sn) const
{
    if (IsValid())
        return GetDataArray()->GetIntArray(coord, sn);
    else
        return NULL;
}

const ev_ArrayInt* ev_ArrayId::GetConstIntArray(ev_SiteNumber sn) const
{
    // see comments in corresponding version of GetConstFloatArray
    return GetIntArray(sn);
}

ev_ArrayUnsigned* ev_ArrayId::GetUnsignedArray(ev_SiteNumber sn)
{
    if (IsValid())
        return GetDataArray()->GetUnsignedArray(sn);
    else
        return NULL;
}

ev_ArrayUnsigned *ev_ArrayId::GetUnsignedArray (const ev_ArrayCoordinate &coord, 
                                                ev_SiteNumber sn)
{
    if (IsValid())
        return GetDataArray()->GetUnsignedArray(coord, sn);
    else
        return NULL;
}

const ev_ArrayUnsigned* ev_ArrayId::GetUnsignedArray(ev_SiteNumber sn) const
{
    if (IsValid())
        return GetDataArray()->GetUnsignedArray(sn);
    else
        return NULL;
}

const ev_ArrayUnsigned *ev_ArrayId::GetUnsignedArray (const ev_ArrayCoordinate &coord, 
                                                      ev_SiteNumber sn) const
{
    if (IsValid())
        return GetDataArray()->GetUnsignedArray(coord, sn);
    else
        return NULL;
}

ev_ArrayFloat ev_ArrayId::GetFloatValue(int index, ev_SiteNumber sn) const
{
  if (IsValid())
    return GetDataArray()->GetFloatValue(index, sn);
  else
    return TR_NO_FLOAT;
}

ev_ArrayFloat ev_ArrayId::GetFloatValue(const ev_ArrayCoordinate &coord,
                                        ev_SiteNumber sn) const
{
  if (IsValid())
    return GetDataArray()->GetFloatValue(coord, sn);
  else
    return TR_NO_FLOAT;
}

ev_ArrayInt ev_ArrayId::GetIntValue(int index, ev_SiteNumber sn) const
{
  if (IsValid())
    return GetDataArray()->GetIntValue(index, sn);
  else
    return TR_NO_INT;
}

ev_ArrayInt ev_ArrayId::GetIntValue(const ev_ArrayCoordinate &coord,
				    ev_SiteNumber sn) const
{
  if (IsValid())
    return GetDataArray()->GetIntValue(coord, sn);
  else
    return TR_NO_INT;
}

bool ev_ArrayId::GetUnsignedValue(ev_ArrayUnsigned &val, int index, 
                                  ev_SiteNumber sn) const
{
  bool ok = false;

  if (IsValid())
    ok = GetDataArray()->GetUnsignedValue(val, index, sn);

  return ok;
}

bool ev_ArrayId::GetUnsignedValue(ev_ArrayUnsigned &val, 
                                  const ev_ArrayCoordinate &coord, 
                                  ev_SiteNumber sn) const
{
  bool ok = false;

  if (IsValid())
    ok = GetDataArray()->GetUnsignedValue(val, coord, sn);

  return ok;
}
boolean ev_ArrayId::SetFloatValue(ev_ArrayFloat val, const ev_ArrayCoordinate &coord,
                                  ev_SiteNumber sn)
{
    boolean status = FALSE;
    if (IsValid())
        status = GetDataArray()->SetFloatValue(val, coord, sn);
    return status;
}


boolean ev_ArrayId::SetIntValue(ev_ArrayInt val, const ev_ArrayCoordinate &coord,
                                ev_SiteNumber sn)
{
    boolean status = FALSE;
    if (IsValid())
        status = GetDataArray()->SetIntValue(val, coord, sn);
    return status;
}
int ev_ArrayId::GetIndex(ev_ArrayFloat indexValue, int dimension) const
{
  if (IsValid())
    return GetDataArray()->GetIndex(indexValue, dimension);
  else
    return -1;
}
ExprValueType ev_ArrayId::GetIndexValue(int index, int dimension) const
{
  if (IsValid())
    return GetDataArray()->GetIndexValue(index, dimension);
  else
    return ExprValueType(TR_NO_FLOAT);
}

//Header file ArrayId.hxx get included in TPA. Becuase ExprPtr is not defined
//in TPA so even without calling the function the compile generates a error.
//I wrap "if defined" around the header to solve the problem. 
//This file does not actully gets compile in TPA nor TPA_SIM but just in case
//It ever gets moved. I am adding the "if defined" here as well. AlexK (03/11/04)
#if !( defined(PHASE_TPA_SIM))
void ev_ArrayId::SetCreatingExpression(const ExprPtr &e)
{
  if (IsValid())
    GetDataArray()->SetCreatingExpression(e);
}
#endif //#if !(defined(PHASE_TPA) || defined(PHASE_TPA_SIM))

const Expr* ev_ArrayId::GetCreatingExpression() const
{
  if (IsValid())
    return GetDataArray()->GetCreatingExpression();
  else
    return NULL;
}



void ev_ArrayId::Allocate(boolean enableMultiSite)
{
    if (IsValid())
        Deallocate();

    MakeData(enableMultiSite);
}


void ev_ArrayId::Deallocate(boolean FOR_DEBUG( fromDestructor ) )
{
    // decrement array usage counter and delete the array if it is zero
    int count = DecrementUsageCount();
    if (count == 0) {
        //TotalIdsDeallocated++;
        EV_CURTP->IncrementArrayIdDeallocations();
        
        ev_DataArray *data = LookupData();
        ev_DataArrayList &arr =  EV_CURTP->GetDataArray();
        arr[idNumber].Zap();
        delete data;
    }

    // always reset the id number
    idNumber = InvalidId();
}

    
void ev_ArrayId::AddDependentExpression(Expr *e)
{
    if (IsValid())
        GetDataArray()->AddDependentExpression(e);
}

void ev_ArrayId::RemoveDependentExpression(Expr *e)
{
    if (IsValid())
        GetDataArray()->RemoveDependentExpression(e);
}

ev_ArrayId ev_ArrayId::CopyData(const ev_ArrayId &arr, ev_SiteNumber sn)
{
    
    ev_DataArray *data = GetDataArray();
    const ev_DataArray *dataIn = arr.GetDataArray();
    if (data && dataIn &&  data->copyData(*dataIn, sn))
        return *this;
    else
        return ev_ArrayId(FALSE);  // on error return an invalid array id
}


double
ev_ArrayId::GetDisplayValue(const ev_ArrayCoordinate &coord, ev_SiteNumber sn) const
{
    if (IsValid())
        return GetDataArray()->GetDisplayValue(coord, sn);
    else
        return TR_NO_FLOAT;
}
double ev_ArrayId::GetIndexDisplayValue(int index, int dimension) const
{
    if (IsValid())
        return GetDataArray()->GetIndexDisplayValue(index, dimension);
    else
        return TR_NO_FLOAT;
}
void ev_ArrayId::DebugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%sArray ID:%d\n", EV_NS(BaseSharedObject::Indent(indent)), idNumber);
    if (IsValid())
        GetDataArray()->DebugDump(fp, indent);
    else
        fprintf(fp, "%s...Data is not allocated\n",
                EV_NS(BaseSharedObject::Indent(indent)));
}


ev_ArrayId* ev_ArrayId::Translate(evc_ArrayId &aid)
{
    ev_ArrayId *idPtr = aid.GetArrayId();
    if (idPtr == NULL) {
        // tell the evc_ArrayId to allocate and try again
        aid.Allocate();
        idPtr = aid.GetArrayId();
    }
    return idPtr;
}


void ev_ArrayId::MemoryStats(boolean fullInfo, FILE *fp)
{
    int TotalIdsAllocated = EV_CURTP->GetArrayIdAllocations();
    int TotalIdsDeallocated = EV_CURTP->GetArrayIdDeallocations();
    
    fprintf(fp, "\n\nArray Id Memory Statistics:\n");
    fprintf(fp,
            "Total Allocated = %d, Total Deallocated = %d, Next available id = %d\n\n",
            TotalIdsAllocated, TotalIdsDeallocated,
            EV_CURTP->GetDataArray().FindEmpty());

    if (fullInfo && TotalIdsAllocated > TotalIdsDeallocated) {
        // find the allocated ones and see what their count is
        ev_DataArrayList &arr =  EV_CURTP->GetDataArray();
        for (int i = 0; i < arr.GetSize(); i++)
            if (arr[i].dref() != NULL) {
                fprintf(fp, "Id %d is still allocated, count = %d\n", i,
                        arr[i].dref()->GetUsageCount());
                arr[i].dref()->DebugDump();
            }
    }
}

boolean ev_ArrayId::DebugDumpData(int id, FILE *fp, int indent)
{   boolean status = TRUE;

    ev_DataArrayList &arr =  EV_CURTP->GetDataArray();
    if (id == -1) {
        for (int i = 0; i < arr.GetSize(); i++)
            if (arr[i].dref() != NULL) {
                fprintf(fp, "%sArray ID:%d\n",
                        EV_NS(BaseSharedObject::Indent(indent)), i);
                arr[i].dref()->DebugDump(fp, indent);
            }
    }
    else if (id >= 0  &&  id < arr.GetSize()  &&  arr[id].dref() != NULL) {
        fprintf(fp, "%sArray ID:%d\n", EV_NS(BaseSharedObject::Indent(indent)), id);
        arr[id].dref()->DebugDump(fp, indent);
    }
    else
        status = FALSE;

    
    return status;
}

boolean ev_ArrayId::DebugDumpStats(int id, FILE *fp, int indent)
{   boolean status = TRUE;

    ev_DataArrayList &arr =  EV_CURTP->GetDataArray();
    if (id == -1) {
        for (int i = 0; i < arr.GetSize(); i++)
            if (arr[i].dref() != NULL) {
                fprintf(fp, "%sArray ID:%d\n",
                        EV_NS(BaseSharedObject::Indent(indent)), i);
                arr[i].dref()->DebugDumpStats(fp, indent);
            }
    }
    else if (id >= 0  &&  id < arr.GetSize()  &&  arr[id].dref() != NULL) {
        fprintf(fp, "%sArray ID:%d\n", EV_NS(BaseSharedObject::Indent(indent)), id);
        arr[id].dref()->DebugDumpStats(fp, indent);
    }
    else
        status = FALSE;

    
    return status;
}

///////////////////////////////////////////////////////////////////////////////////
//
//   Private array operations called by Expr::evaluate
//
///////////////////////////////////////////////////////////////////////////////////
ev_ArrayId ev_ArrayId::operate(const ev_ArrayId &arr1, const ev_ArrayId &arr2,
                               EvArrayIdOperationType op, ev_SiteNumber sn)
{
    // if we don't have data maybe we should allocate it??
    ev_DataArray *data = GetDataArray();

    const ev_DataArray *data1 = arr1.GetDataArray();
    const ev_DataArray *data2 = arr2.GetDataArray();
    if (data && data1 && data2 && data->operate(*data1, *data2, op, sn))
        return *this;
    else
        return ev_ArrayId(FALSE);  // on error return an invalid array id
}


ev_ArrayId ev_ArrayId::operate(const ev_ArrayId &arr1, double val,
                               EvArrayIdOperationType op, ev_SiteNumber sn)
{
    // if we don't have data maybe we should allocate it??
    ev_DataArray *data = GetDataArray();

    const ev_DataArray *data1 = arr1.GetDataArray();
    if (data && data1 && data->operate(*data1, val, op, sn))
        return *this;
    else
        return ev_ArrayId(FALSE);  // on error return an invalid array id
}


ev_ArrayId ev_ArrayId::operate(double val, const ev_ArrayId &arr1, 
                               EvArrayIdOperationType op, ev_SiteNumber sn)
{
    // if we don't have data maybe we should allocate it??
    ev_DataArray *data = GetDataArray();

    const ev_DataArray *data1 = arr1.GetDataArray();
    if (data && data1 && data->operate(val, *data1, op, sn))
        return *this;
    else
        return ev_ArrayId(FALSE);  // on error return an invalid array id
}


ev_ArrayId ev_ArrayId::logical_operate(const ev_ArrayId &arr1, const ev_ArrayId &arr2,
                                       EvArrayIdOperationType op, ev_SiteNumber sn)
{
    // if we don't have data maybe we should allocate it??
    ev_DataArray *data = GetDataArray();

    const ev_DataArray *data1 = arr1.GetDataArray();
    const ev_DataArray *data2 = arr2.GetDataArray();
    if (data && data1 && data2 && data->logical_operate(*data1, *data2, op, sn))
        return *this;
    else
        return ev_ArrayId(FALSE);  // on error return an invalid array id
}


ev_ArrayId ev_ArrayId::logical_operate(const ev_ArrayId &arr1, ev_ArrayInt val, 
                                       EvArrayIdOperationType op, ev_SiteNumber sn)
{
    // if we don't have data maybe we should allocate it??
    ev_DataArray *data = GetDataArray();

    const ev_DataArray *data1 = arr1.GetDataArray();
    if (data && data1 && data->logical_operate(*data1, val, op, sn))
        return *this;
    else
        return ev_ArrayId(FALSE);  // on error return an invalid array id
}


ev_ArrayId
ev_ArrayId::subrange(const ev_ArrayId &arr1, const ev_ArrayCoordinate &minIndex,
                     const ev_ArrayCoordinate &maxIndex, ev_SiteNumber sn)
{
    // Difficult to print now in meaningful way...
    //TR_DEBUG3(ARRAY_ID, BIT_0, FALSE, "ev_ArrayId::subrange [%d..%d] of id %d\n",
    //        minIndex, maxIndex, arr1.idNumber);
    
    // if we don't have data maybe we should allocate it??
    ev_DataArray *data = GetDataArray();

    const ev_DataArray *data1 = arr1.GetDataArray();
    if (data && data1 && data->subrange(*data1, minIndex, maxIndex, sn))
        return *this;
    else
        return ev_ArrayId(FALSE);  // on error return an invalid array id
}


ev_ArrayId ev_ArrayId::subarray(const ev_ArrayId &arr1, const ev_ArrayCoordinate &coord,
				ev_SiteNumber sn)
{
    // if we don't have data maybe we should allocate it??
    ev_DataArray *data = GetDataArray();

    const ev_DataArray *data1 = arr1.GetDataArray();
    if (data && data1 && data->subarray(*data1, coord, sn))
        return *this;
    else
        return ev_ArrayId(FALSE);  // on error return an invalid array id
}


ev_ArrayId ev_ArrayId::subarray(const ev_ArrayId &arr1, const ev_ArrayCoordinate &min,
				const ev_ArrayCoordinate &max, ev_SiteNumber sn)
{
    // if we don't have data maybe we should allocate it??
    ev_DataArray *data = GetDataArray();

    const ev_DataArray *data1 = arr1.GetDataArray();
    if (data && data1 && data->subarray(*data1, min, max, sn))
        return *this;
    else
        return ev_ArrayId(FALSE);  // on error return an invalid array id
}


ev_ArrayId ev_ArrayId::indexValues(const ev_ArrayId &arr1, int dimension)
{
    // if we don't have data maybe we should allocate it??
    ev_DataArray *data = GetDataArray();

    const ev_DataArray *data1 = arr1.GetDataArray();
    if (data && data1 && data->indexValues(*data1, dimension))
        return *this;
    else
        return ev_ArrayId(FALSE);  // on error return an invalid array id
}


