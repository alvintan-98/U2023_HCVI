/* *****************************************************************************

        Copyright:      (C) Trillium a division of LTX 1992. All rights reserved

        Filename:       EV_WFTid.cxx
        Purpose:
   ***************************************************************************** */

#include <WFTData.hxx>


#include <alloca.h>

/* ***************************************************************************** */
/* Routines used by bsearch and qsort */

int 
EVW_WFTReqSegmentIdCompare (const void *ref, const void *to)
{       
	EV_WFTidReqPtr* refreqptr = (EV_WFTidReqPtr*)ref;
	EV_WFTidReqPtr* toreqptr = (EV_WFTidReqPtr*)to;

	EV_WFTidReq* to_wftidreq = toreqptr->dref();
	EV_WFTidReq* refwftidreq = refreqptr->dref();
	
	if (to_wftidreq== NULL || refwftidreq == NULL)
	  {
	    if (to_wftidreq == NULL && refwftidreq == NULL)
	      return 0;
	    else
	      return 1;
	  }
	

	int ref_id = refwftidreq->GetSegmentId();
	int to_id = to_wftidreq->GetSegmentId();

	return  ref_id - to_id;
}

int 
EVW_WFTReqSegmentIDSearch (const void *ref, const void *to)
{       
	int ref_id = *(int*)ref;

	EV_WFTidReqPtr* toreqptr = (EV_WFTidReqPtr*)to;
	EV_WFTidReq* to_wftidreq = toreqptr->dref();
	
	if (to_wftidreq== NULL)
	      return 1;
	

	int  to_id = to_wftidreq->GetSegmentId();
	return  ref_id - to_id;
}


/* ***************************************************************************** */

EV_WFTData *EV_WFTid::
GetData () const
{
    if (WFT_index != EV_NULL_WFTID) {
	EV_WFTData *data = EV_CURTP -> Stage2() -> GetWFTData (WFT_index);
	if (data != NULL) {
	    return data;
	}
    }
    return NULL;
}

/* ***************************************************************************** */

const char *EV_WFTid::
GetName () const
{
    EV_WFTData *data = GetData ();
    if (data != NULL) {
	return data -> GetName ();
    } else {
	return NULL;
    }
}

/* ***************************************************************************** */

void EV_WFTid::
RemoveDependant (int id)
{
    EV_WFTData *data = GetData ();
    if (data != NULL) {
	data -> RemoveDependant (id);
    }
}

/* ***************************************************************************** */

const EV_WFTNameId &EV_WFTid::
GetWFTNameId () const
{
    EV_WFTData *Data = GetData ();
    if (Data != NULL) {
	return Data -> GetWFTNameId ();
    }
    return EV_NullWFTName;
}


void EV_WFTid::
AddWFTid(const EV_WFTid &other, VInt2dArray &storage)
{
    EV_WFTData *MyData = GetData ();
    EV_WFTData *OtherData = other.GetData ();
    if ((MyData != NULL) && (OtherData != NULL))
	MyData->AddWFTData (*OtherData, storage);
}

void EV_WFTid::
GenWFTid(VInt2dArray &storage)
{
    EV_WFTData *MyData = GetData ();
    if (MyData != NULL)
	MyData -> GenWFTData(storage);
}


/* ***************************************************************************** */

void EV_WFTid::
SetDataRatio (int data_ratio) 
{
    EV_WFTData *data = GetData ();
    if (data != NULL) {
	data -> SetDataRatio (data_ratio);
    }
}

/* ***************************************************************************** */

int EV_WFTid::
GetDataRatio () const
{
    EV_WFTData *data = GetData ();
    if (data != NULL) {
	return data -> GetDataRatio();
    }
    return -1;
}

/* ***************************************************************************** */
void EV_WFTid::
DebugDump (FILE * fout, int indent)
{
    EV_WFTData *data = GetData ();
    if (data != NULL) {
      fprintf (fout, "%sWFTId # %d \n", EV_NS(BaseSharedObject::Indent (indent)), WFT_index);
	data -> DebugDump (fout, indent + 1);
    }
}

/* ***************************************************************************** */
/*  EV_WFTNameId class */
/* ***************************************************************************** */
static const char *EV_WFT_BLANK_NAME = "   ";

EV_WFTNameId::
EV_WFTNameId (const char *name, const EV_Cpgid & cpgid)
{
    if ((name != NULL) && (name[0] == '\0')) {
	name = EV_WFT_BLANK_NAME;
    }
    EV_WFTNameId id = EV_CURTP -> Stage2() -> FindWFTName (name, cpgid);
    if (id.Valid () == FALSE) {
 	EV_WFTName *data = new(BASE_SHMINFO) EV_WFTName (name, cpgid);
	tr_assert (data != NULL);
	id = EV_CURTP -> Stage2() -> AllocateWFTName (*data);
	data -> SetId (id);
    }
    name_index = id.name_index;
}


/* ***************************************************************************** */

const char *EV_WFTNameId::
GetName () const
{
    EV_WFTName *data = GetData ();
    if (data != NULL) 
	return data -> GetName ();
  
return NULL;
}



/* ***************************************************************************** */

const EV_Cpgid EV_WFTNameId::
GetCpgid () const
{
    EV_WFTName *data = GetData ();
    if (data != NULL) {
	return data -> GetPatternId ();
    }

  return EV_Cpgid(0);
}

/* ***************************************************************************** */

EV_WFTName *EV_WFTNameId::
GetData () const
{
  if (Valid ()) {
    return EV_CURTP -> Stage2() -> GetWFTName (name_index&EV_WFTNameId_MASK);
  }
  return NULL;
}

/* ***************************************************************************** */

void EV_WFTNameId::
RemoveAncestors (const EV_WFTid & id)
{
  EV_WFTName *data = GetData ();
  if (data != NULL) {
    data -> RemoveAncestors (id);
    }
}

/* ***************************************************************************** */
void EV_WFTNameId::
DebugDump (FILE * fout, int indent)
{
    EV_WFTName *data = GetData ();
    if (data != NULL) {
	fprintf (fout, "%sWFTNameId # %d", EV_NS(BaseSharedObject::Indent (indent)), name_index);
	data -> DebugDump (fout, indent + 1);
    }
}

/* ***************************************************************************** */
/* EV_WFTNameIdArray class */
/* ***************************************************************************** */

EV_WFTNameIdArray & EV_WFTNameIdArray::
operator = (EV_WFTNameIdArray & other) 
{
    int counter = LargestDefined ();
    int max = other.LargestDefined ();
    (*this).PreSize (max);
    for (int index = 0; index <= max; index++) {
	(*this)[index] = other[index];
    }
    
    // In case current array was already larger than other array,
    // we need to clear the remaining elements by setting DefaultValue
    // in all of them.
    for (; counter > max; counter--)  {
    	(*this)[counter] = EV_NULL_WFTID;
    }
    return *this;
}

EV_WFTNameIdArray & EV_WFTNameIdArray::
operator = (const EV_WFTNameIdArray & other) 
{
    int counter = LargestDefined ();
    int max = other.LargestDefined ();
    (*this).PreSize (max);
    for (int index = 0; index <= max; index++) {
        (*this)[index] = other[index];
    }
    // In case current array was already larger than other array,
    // we need to clear the remaining elements by setting DefaultValue
    // in all of them.
    for (; counter > max; counter--)  {
    	(*this)[counter] = EV_NULL_WFTID;
    }    
    return *this;
}


/* ***************************************************************************** */

int EV_WFTNameIdArray::
 operator == (EV_WFTNameIdArray & other) 
{
    int count = LargestDefined ();
    if (count != other.LargestDefined ()) {
	return 0;
    }
    for (int index = 0; index <= count; index++) {
	if ((*this)[index] != other[index]) {
	    return 0;
	}
    }
    return 1;
}


/* ***************************************************************************** */
/* EV_WFTName class */
/* ***************************************************************************** */

EV_WFTName:: EV_WFTName (const EV_WFTName & other)
  : BaseSharedObject (),
    WFTName (other.WFTName, BASE_SHARED_SHMINFO),
    cpgid (other.cpgid),
    MyIndex (other.MyIndex),
    Dependants (other.Dependants, BASE_SHARED_SHMINFO),
    DependentPtrs(BASE_SHARED_SHMINFO)
{
}

/* ***************************************************************************** */

EV_WFTName & EV_WFTName::
operator = (const EV_WFTName & other) 
{
    WFTName = other.WFTName;
    cpgid = other.cpgid;
    MyIndex = other.MyIndex;
    Dependants = other.Dependants;
    return *this;
}

/* ***************************************************************************** */

EV_WFTName::
EV_WFTName (const char *name, const EV_Cpgid & patid)
  : Dependants(BASE_SHARED_SHMINFO),
    DependentPtrs(BASE_SHARED_SHMINFO)
{
    WFTName.strcpy (name, BASE_SHARED_SHMINFO);
    cpgid = patid;
}

/* ***************************************************************************** */

EV_WFTName::
~EV_WFTName ()
{
    if (GetName() != NULL) {
        WFTName.free();
    }
}

/* ***************************************************************************** */

const char *EV_WFTName::
GetName ()
{
    return WFTName.dref ();
}

/* ***************************************************************************** */

void EV_WFTName::
SetId (const EV_WFTNameId & id)
{
    MyIndex = id;
}

/* ***************************************************************************** */

int EV_WFTName::
AddDependant (const EV_WFTid & id, BaseStatusObj *obj)
{
    int NumIds = GetNumDependants ();
    EV_WFTid *WFTids = Dependants.GetArray ();
    int ii = 0;
    for (ii = 0; ii < NumIds; ii++) {
	if (id == WFTids[ii]) {
	    return ii;
	}
    }
    ii = Dependants.FindEmpty ();
    Dependants[ii] = id;
    DependentPtrs[ii] = *obj;
    return ii;
}

/* ***************************************************************************** */

int EV_WFTName::
RemoveDependant (const EV_WFTid & id)
{
    int NumIds = GetNumDependants ();
    EV_WFTid *WFTids = Dependants.GetArray ();
    for (int ii = 0; ii < NumIds; ii++) {
	if (id == WFTids[ii]) {
	    Dependants.Squeeze (ii);
	    DependentPtrs.Squeeze (ii);
	    return ii;
	}
    }
    return EV_NULL_WFTID;
}

/* ***************************************************************************** */

void EV_WFTName::
RemoveAncestors (const EV_WFTid & id)
{
    int NumIds = GetNumDependants ();
    EV_WFTid *WFTids = Dependants.GetArray ();
    for (int ii = 0; ii < NumIds; ii++) {
	if (WFTids[ii].Valid ()) {
	    WFTids[ii].RemoveDependant (id);
	}
    }
}

/* ***************************************************************************** */

const EV_WFTid &EV_WFTName::
LookupDependent (const BaseStatusObj &obj, int data_ratio) const
{
    int *list = (int *)DependentPtrs.GetArray ();
    if (list == NULL) {
	return EV_NullWFTid;
    }
    BaseStatusObjPtr match (obj);
    int size = DependentPtrs.LargestDefined() + 1;

    for (int ii = 0; ii < size; ii++) {
	if (list[ii] == *((int *)&match)) {
	    const EV_WFTid &wftid = Dependants[ii];
	    if (wftid.GetDataRatio() == data_ratio) {
		return wftid;
	    }
	}
    }

    return EV_NullWFTid;
}

/* ***************************************************************************** */

void EV_WFTName::
DebugDump (FILE * fout, int indent)const
{
    EV_WFTName * non_const_this = (EV_WFTName*) this;

    if (non_const_this->GetName () != NULL) {
	fprintf (fout, "%s name = %s, cpgid = %d\n", EV_NS(non_const_this->Indent (indent)), EV_NS(non_const_this->GetName()), (int)cpgid);

	EVP_PatternGroup *PG = (EVP_PatternGroup *) cpgid.GetPatternGroup ();
	int NumDeps = non_const_this->GetNumDependants ();
	if (NumDeps > 0) {
	    fprintf (fout, "%sNumber of dependants = %d\n", EV_NS(Indent (indent)), NumDeps);
	    for (int ii = 0; ii < NumDeps; ii++) {
		fprintf (fout, "%sDependant[%2d] = %d\n", EV_NS(Indent (indent + 1)), ii, (int)non_const_this->GetDependant (ii));
	    }
	}
    } else {
	fprintf (fout, "%sInvalid WFT Name cell\n", EV_NS(Indent (indent)));
    }
}

/* ***************************************************************************** */
/* EV_WFTidArray class */
/* ***************************************************************************** */
EV_WFTidArray::
EV_WFTidArray (const EV_WFTidArray& other, const ev_ShmDebugInfo &debugInfo) : 
  IntArray(other,debugInfo), 
  DataRatio (other.DataRatio), 
  Dependents(other.Dependents, debugInfo)  
{}

EV_WFTidArray & EV_WFTidArray::
operator = (EV_WFTidArray & other) 
{    
    int max = other.LargestDefined ();
    (*this).PreSize (max);
    for (int index = 0; index <= max; index++) {
	(*this)[index] = other[index];
    }
    
    // In case current array was already larger than other array,
    // we need to clear the remaining elements by setting DefaultValue
    // in all of them.
    for (int counter = LargestDefined (); counter > max; counter--)  {
    	(*this)[counter] = other.GetDefault();
    }
    
    return *this;
}

EV_WFTidArray & EV_WFTidArray::
operator = (const EV_WFTidArray & other) 
{
    int counter = LargestDefined ();
    int max = other.LargestDefined ();
    (*this).PreSize (max);
    for (int index = 0; index <= max; index++) {
        (*this)[index] = other[index];
    }
    
    // In case current array was already larger than other array,
    // we need to clear the remaining elements by setting DefaultValue
    // in all of them.
    for (; counter > max; counter--)  {
    	(*this)[counter] = EV_NULL_WFTID;
    }
    
    return *this;
}

static int evFindWFTid (EV_WFTid *WFTs, int NWFTs, const EV_WFTid &wft)
{
    EV_WFTData *ToData = wft.GetData ();
    if ((ToData != NULL) && (WFTs != NULL)) {
        int ToNameId = (int) ToData -> GetWFTNameId ();
        int to_domain = ToData -> GetSegmentId ();
        int to_data_ratio = ToData -> GetDataRatio();
        for (int ii = 0; ii < NWFTs; ii++) {
            EV_WFTData *MyData = WFTs[ii].GetData ();
            if ((MyData != NULL) && ((int)MyData -> GetWFTNameId() == ToNameId) &&
                (MyData -> GetSegmentId() == to_domain) && (MyData -> GetDataRatio() == to_data_ratio))
                return ii;
        }
    }
    return -1;
}


//---------------------------------------------------------------------------------------
// Adds the contents of the specified WFTid into this wftid by merging the data
// from the PatRefReqTable objects. This merge is done in two steps. The first
// step (this method) reads the gcellids/usages from the source and stores the
// data in the WFTStorage. The second step (GenWFTidArray) adds the data from
// WFTStorage back into the PatRefReqTable for the destination wftids.
//---------------------------------------------------------------------------------------
void EV_WFTidArray::
AddArray (const EV_WFTidArray &other, evWFTStorage &WFTStorage, BaseStatusObj *parent, int parent_data_ratio)
{
    int NumWFTs = other.LargestDefined () + 1;
    EV_WFTid *WFTs = other.GetArray ();
    EV_WFTid *MyWFTs = GetArray ();
    int NumMyWFTs = LargestDefined() + 1;
    for (int ii = 0; ii < NumWFTs; ii++) {
        int index = evFindWFTid (MyWFTs, NumMyWFTs, WFTs[ii]);
	if (index < 0) {
	    index = LargestDefined () + 1;
	    int data_ratio = DataRatio;
	    if (parent_data_ratio == FALSE)
	      // create new wftids with the DataRatio from the other array
	      // This is used for MultiState patterns to make sure the
	      // ConvertToWftids method works correctly.
	      	data_ratio = WFTs[ii].GetDataRatio();
            int domain_id = WFTs[ii].GetData() -> GetSegmentId();
            int slice_id = (domain_id << 16) | data_ratio;
	    EV_WFTid WFTid (WFTs[ii].GetWFTNameId(), parent, slice_id);
            WFTid.SetDataRatio(data_ratio);
            EV_WFTData *wftdata = WFTid.GetData();
            if (wftdata != NULL)
                wftdata -> SetSegmentNumber(domain_id);
	    operator[] (index) = WFTid;
            MyWFTs = GetArray ();
            NumMyWFTs = LargestDefined() + 1;
	}
	VInt2dArray &storage = WFTStorage[index];
	operator[] (index).AddWFTid (WFTs[ii], storage);
    }
}




void EV_WFTidArray::
GenWFTidArray (evWFTStorage &WFTStorage)
{
    int NumWFTs = LargestDefined () + 1;
    EV_WFTid *WFTs = GetArray ();
    for (int ii = 0; ii < NumWFTs; ii++) {
	if (WFTStorage.ValidData (ii))
	    WFTs[ii].GenWFTid (WFTStorage[ii]);
    }
}

/* ***************************************************************************** */

evWFTStorage::
evWFTStorage () : VirtVPtrArray (BASE_SHMINFO,8)
{
}

evWFTStorage::
~evWFTStorage ()
{
    int num = GetSize ();
    VirtPtr *Arr = GetArray ();
    for (int ii = 0; ii < num; ii++) {
	VInt2dArray *storage = (VInt2dArray *)Arr[ii].dref ();
	if (storage != NULL) {
	    delete storage;
	    Arr[ii].Zap ();
	}
    }
}

VInt2dArray &evWFTStorage::
operator[] (int index)
{
    tr_assert (index >= 0);
    VInt2dArray *storage = (VInt2dArray *) VirtVPtrArray::operator[] (index).dref();
    if (storage == NULL) {
	storage = new VInt2dArray (BASE_SHMINFO,0);
	VirtVPtrArray::operator[] (index) = storage;
    }
    return *storage;
}
 
boolean evWFTStorage::
ValidData (int index) const
{
    if ((index >= 0) && (index < GetSize())) 
	return (VirtVPtrArray::operator[] (index).dref() != NULL) ? TRUE : FALSE;
    return FALSE;
}


/* ***************************************************************************** */

void EV_WFTidArray::
SetDataRatio (int data_ratio)
{
    DataRatio = data_ratio;
}

/* ***************************************************************************** */



//--------------------------------------------------------------------
// Adds the specified wftid to the array if it does not already exist.
// If the wftid did not exist the return status will be TRUE (wftid was added)
// otherwise it will be FALSE. If the wftid was added, the dependent
// EV_WFTidReq objects will be updated also.
//--------------------------------------------------------------------
int EV_WFTidArray::
AddWFTid (const EV_WFTid & wftid, int segmentid)
{
  int added_newid = FALSE;
  if (FindValue(wftid) ==  EV_NULL_WFTID)
    {
      added_newid = TRUE;
      // set the segment number for the wftid.
      wftid.GetData()->SetSegmentNumber(segmentid);

      // notify the dependent objects of the change, this will cause the
      // EV_WFTidReqArray to be updated, and marked dirty, and its dependents
      // to be updated.
      int num_dependents = Dependents.LargestDefined() +1;
      EV_WFTidReqArrayPtr* dependents_ptr = Dependents.GetArray();

      for (int index = 0; index < num_dependents; index++)
	{
	  EV_WFTidReqArray* dependent = dependents_ptr[index].dref();
	  if (dependent)
	    dependent->AddWFTid(wftid);
	}

      // add the wftid to the array
      operator[] (LargestDefined()+1) = wftid;
    }

  return added_newid;
}

//--------------------------------------------------------------------
// Remove the specified WFTid from the array. Returns TRUE if the wftid
// was removed from the array, and FALSE if the wftid did not exist in
// the array and thus was not removed. If the wftid was removed, the dependent
// EV_WFTidReq objects will be updated also.
//--------------------------------------------------------------------
int EV_WFTidArray::
RemoveWFTid (const EV_WFTid & wftid)
{
  int wftid_index = FindValue(wftid);
  if (wftid_index == EV_NULL_WFTID) return FALSE;

  // notify the dependent objects of the change, this will cause the
  // EV_WFTidReqArray to be updated, and marked dirty, and its dependents
  // to be updated.
  int num_dependents = Dependents.LargestDefined() +1;
  EV_WFTidReqArrayPtr* dependents = Dependents.GetArray();

  int index = 0;
  for (index = 0; index < num_dependents; index++)
    {
      EV_WFTidReqArray* dependent = dependents[index].dref();
      if (dependent)
	dependent->RemoveWFTid(wftid);
    }
  
  // removed the wftid from the array
  Zap(wftid_index);
  Squeeze(wftid_index);

  return TRUE;
}


//--------------------------------------------------------------------
// This recreates all the wftids that are dependent on the wftids
// in this list. This is used when the usage counts are read into
// the wftid (PatRefReqTable) of the pattern, to propagate these
// usage_counts to the dependents wftid (PatRefReqTables).
//--------------------------------------------------------------------
void EV_WFTidArray::
RecreateDependentWftids()
{
  int num_wfitds = LargestDefined()+1;
  EV_WFTid* wftids = GetArray();
  if (wftids == NULL) return;
  
  for (int index = 0; index < num_wfitds; index++)
    {
      EV_WFTid wftid = wftids[index];
      EV_WFTData* wft_data = wftid.GetData();
      if (wft_data == NULL) continue;

      int num_dependants = wft_data->NumDependants ();
      const EV_WFTid* dependant_wftids = wft_data->GetDependants();

      // for each dependent wftid on this one, recreate its PatRefReqTable
      for (int dindex = 0; dindex < num_dependants; dindex++)
	{
	  EV_WFTData* dependant_wftdata = dependant_wftids[dindex].GetData();
	  if (dependant_wftids == NULL) continue;

	  EVP_PatRefReqTable& dependant_patrefreq = dependant_wftdata->GetPatRefReqTable();

	  // if this wftid is dependant but is shared, is PatRefReqTable does not have
	  // to be updated, the parent already has been.
	  if (dependant_patrefreq.GetObjectUsageCount() > 1) continue;

	  dependant_patrefreq.ClearContents();

	  // add the contents for each of the ancesctors of this dependent_wftid to its
	  // patrefreqtable.
	  int num_ancestors = dependant_wftdata->NumAncestors();
          const EV_WFTid* ancestor_wftids = dependant_wftdata->GetAncestors();

	  VInt2dArray storage;
	  for (int aindex = 0; aindex < num_ancestors; aindex++)
	    {
	      EV_WFTData* anc_wftdata = ancestor_wftids[aindex].GetData();
	      if (anc_wftdata == NULL) continue;

	      // add the contents (PatRefReqTable) of the ancestors into this wftdata
	      dependant_wftdata->AddWFTData(*anc_wftdata, storage);
	    }
	  dependant_wftdata->GenWFTData(storage);
	}
    }
}


//--------------------------------------------------------------------
// Adds the specified EV_WFTidReqArray to the list of dependents for 
// this object. These dependents will be notified whenever a new
// wftid is added, or a wftid is removed from this object.
//--------------------------------------------------------------------
void EV_WFTidArray::
AddDependent(EV_WFTidReqArray* wftreq_array)
{
  int num_dependents = Dependents.LargestDefined() +1;
  EV_WFTidReqArrayPtr dependent_ptr(wftreq_array);
  int index = Dependents.FindPtr(dependent_ptr);
  if (index < 0)
    Dependents[num_dependents] = dependent_ptr;
}


/* ***************************************************************************** */

void EV_WFTidArray::
DebugDump (FILE * fout, int indent)const
{
    EV_WFTidArray * non_const_this = (EV_WFTidArray*) this;

    int NumIds = LargestDefined () + 1;
    fprintf (fout, "%sWFTidArray %s has %d Ids\n", EV_NS(non_const_this->Indent (indent)), EV_NS((*this).to_cmd_line ()), NumIds);
    for (int ii = 0; ii < NumIds; ii++) {
	if (operator[] (ii).Valid ()) {
	    fprintf (fout, "%sIndex %3d = ", EV_NS(non_const_this->Indent (indent)), ii);
	    non_const_this->operator[] (ii).DebugDump (fout, indent + 1);
	}
    }
}




//==============================================================================================
// EV_WFTidReqArray - replacement for EV_WFTidArray in Threads/PSeq/Segment objects. Contains
// array of EV_WFTidReq objects (small version of wftid).
//==============================================================================================
  

//-------------------------------------------------------------------------
// Destructor, removes the array and the contents of the array
//-------------------------------------------------------------------------
EV_WFTidReqArray::
~EV_WFTidReqArray()
  
{
}
    
    
//-------------------------------------------------------------------------
// Get The EV_WFTidReq for the specified index
//-------------------------------------------------------------------------
EV_WFTidReqPtr& EV_WFTidReqArray::
operator[](int index)
  
{
  return Array[index];
}

//-------------------------------------------------------------------------
// Get The EV_WFTidReq for the specified index (const version)
//-------------------------------------------------------------------------
const EV_WFTidReqPtr& EV_WFTidReqArray::
operator[](int index) const
  
{
  return  Array[index];
}

//-------------------------------------------------------------------------
// Removes all the entrys in the array and clears the dependents list
//-------------------------------------------------------------------------
void  EV_WFTidReqArray::
ClearUsage()
{
  // clear out the EV_WFTidReq objects
  int num_segmentids = Array.LargestDefined() +1;
  EV_WFTidReqPtr* wftreqptrs =  GetArray(); 
  int index = 0;
  for (index = 0; index < num_segmentids; index++)
    {
      EV_WFTidReq* wftreq = wftreqptrs[index].dref();
      delete wftreq;	
      Array.Zap(index);
    }
  
  // clear out the dependents list
  int num_dependents = Dependents.LargestDefined() +1;
  for (index = 0; index < num_dependents; index++)
    Dependents.Zap(index);
  
}

//-------------------------------------------------------------------------
 // Returns the number of WFTids that were found in the conversion of the
 // WFTidReqArray. This routine is used by the PatSetup object to get the
 // WFTids sorted by slice from a WFTidReqArray that was generated by reading
 // the information out of the TIPatterns.
 int EV_WFTidReqArray::
GetWFTidArray(EV_WFTidArray &wftids, int domain_id, int data_ratio, BaseStatusObj *parent) const
{
    wftids.ClearUsage();
    int segment_index = FindSegmentId(domain_id);
    if (segment_index >= 0) {
        EV_WFTidArray merged_wftids(BASE_SHMINFO);
	  // get the wftidreq object for the specified segment
	EV_WFTidReqPtr* wftreqptrs = (EV_WFTidReqPtr*)Array.GetArray();
	EV_WFTidReq* wftreq = wftreqptrs[segment_index].dref();
        if (wftreq != NULL) {
	    wftreq -> GetMergedWftidArray(merged_wftids, data_ratio);
	    evWFTStorage WFTStorage;
	    wftids.AddArray(merged_wftids, WFTStorage, parent, FALSE);
	    wftids.GenWFTidArray(WFTStorage);
        }
    }
    return wftids.LargestDefined() + 1;
}


//-------------------------------------------------------------------------
// Adds/Merges a WFTidArray into this object. (Used by Segment object when
// adding pattern requirements).
//-------------------------------------------------------------------------
void EV_WFTidReqArray::
AddArray (const EV_WFTidArray &wftids)
  
{
  // need to recreate the wftid
  DirtyFlag = TRUE; 

  int needs_sorting = FALSE;
  int num_wftids = wftids.LargestDefined() +1;
  EV_WFTid* wftids_array = wftids.GetArray();

  // for each wftid in the array get the nameid and segmentid
  // The nameid is used to determine which EV_WFTidReq object
  // the wftid will be added to.
  for (int index = 0; index < num_wftids; index++)
    {
      EV_WFTid wftid = wftids_array[index];
      int new_segment = AddWFTid(wftid, FALSE);
      if (new_segment)
	needs_sorting = TRUE;
    }

  // sort the wftreqid object in the order of the EV_WFTNameIds
  if (needs_sorting)
    Sort();

  if (IncrementalMode)
    // Add this array onto the wftid dependents list
    ((EV_WFTidArray&)wftids).AddDependent(this);
}




//-------------------------------------------------------------------------
// Adds/Merges a WFTidReqArray into this object. (Used by Thread/PSeq when
// adding the pattern requirements from the Segments/Threads).
//-------------------------------------------------------------------------
void EV_WFTidReqArray::
AddArray (const EV_WFTidReqArray &other_wftreqs)
  
{
  // need to recreate the wftid
  DirtyFlag = TRUE; 

  int needs_sorting = FALSE;
  int num_other_segments = other_wftreqs.LargestDefined() +1;
  EV_WFTidReqPtr* other_wftreqptrs = ((EV_WFTidReqArray&)other_wftreqs).GetArray();
  EV_WFTidReqPtr* wftrefptrs =  GetArray();

  // for each wftreq in the array get the segmentid and then add
  // all the WFTids for each nameid into this array.
  for (int index = 0; index < num_other_segments; index++)
    {
      EV_WFTidReq *other_wftreq = other_wftreqptrs[index].dref();
      if (other_wftreq != NULL)
	{
	  int num_other_nameids = other_wftreq->GetNumGroupIds();
	  int other_segmentid = other_wftreq->GetSegmentId();
	  
	  // find the EV_WFTidReq object in the array which has the
	  // same SegmentId and add the contents of other_wftreq 
	  // the WFTReqId object.
	  EV_WFTidReq* wftidreq = NULL;
	 int segment_index = FindSegmentId(other_segmentid);
	 if (segment_index < 0)
	   {
	     needs_sorting = TRUE;
	     segment_index = LargestDefined() +1;
	     wftidreq = new(BASE_SHMINFO) EV_WFTidReq(other_segmentid, other_wftreq->GetDataRatio());
	     Array[segment_index] =  *wftidreq;
	     // Recache the wftrefptrs after updating the array	(Needed as it could have been reallocated)
	     wftrefptrs = GetArray();
	   }
	 else
	     wftidreq = wftrefptrs[segment_index].dref();

	  for (int nindex = 0; nindex < num_other_nameids; nindex++)
	    {
	      EV_WFTidArray& other_wftids = other_wftreq->GetWftidList(nindex);
	      int num_wftids = other_wftids.LargestDefined() +1;
	      EV_WFTid* wftids = other_wftids.GetArray();
	      for (int wftid_index = 0; wftid_index < num_wftids; wftid_index++)
		{
		  // add the wftid to this wftreqid
		  wftidreq->AddWFTid(wftids[wftid_index]);
		}
	    }
	}
    }

  // sort the wftreqid object in the order of the EV_WFTNameIds
  if (needs_sorting)
    Sort();

  if (IncrementalMode)
    // Add this array onto the other wftreqid dependents list
    ((EV_WFTidReqArray &)other_wftreqs).AddDependent(this);

}


//--------------------------------------------------------------------
// Returns the index in the array which contains the WFTReqId object
// for the specified segmentid. If the array does not contain a
// EV_WFTReqId object that corresponds to the segmentid, -1 is returned.
//--------------------------------------------------------------------
int EV_WFTidReqArray::
FindSegmentId (int segmentid) const
{
  EV_WFTidReqArray* thisptr = (EV_WFTidReqArray*) this;
    int ret_value = -1;
    int num_segmentids = LargestDefined () + 1;
    if (num_segmentids > 0) {
	EV_WFTidReqPtr *WFTReqs = thisptr->GetArray ();
	void *pntr = bsearch ((char *) &segmentid, (char *) WFTReqs, num_segmentids, sizeof (EV_WFTidReqPtr), EVW_WFTReqSegmentIDSearch);
	if (pntr != NULL) {
	    ret_value = ((char *) pntr - (char *) WFTReqs) / sizeof (EV_WFTidReqPtr);
	}
    }
    return ret_value;
}



//--------------------------------------------------------------------
// Sorts the Array so it is in the order of the SegmentIds. This is done
// because the FindSegmentId method uses a bsearch to find the segmentid.
//--------------------------------------------------------------------
void EV_WFTidReqArray::
Sort ()
{
  int num_segmentids = LargestDefined () + 1;
  if (num_segmentids > 0) 
    {
      EV_WFTidReqPtr *WFTReqs = GetArray ();
      qsort ((char *) WFTReqs, num_segmentids, sizeof (EV_WFTidReqPtr), EVW_WFTReqSegmentIdCompare);
    }
}



//============================================================================
// The following methods are for incremental updates to the object.
//============================================================================

//--------------------------------------------------------------------
// Adds the specified wftid to the array if it does not already exist.
// If the wftid was added, the dependent EV_WFTidReq objects will be 
// updated also. Returns TRUE if a new EV_WFTidReq was added.
//--------------------------------------------------------------------
int EV_WFTidReqArray::
AddWFTid (const EV_WFTid& wftid, int sort_array)
  
{
  int new_segment = FALSE;
  if (wftid.Valid())
    {
      int segmentid = wftid.GetData()->GetSegmentId();
      //EV_WFTNameId nameid = wftid.GetWFTNameId();

      EV_WFTidReq* wftidreq = NULL;
      int segment_index = FindSegmentId(segmentid);
      if (segment_index < 0)
	{
	  new_segment = TRUE;
	  segment_index = LargestDefined() +1;
	  wftidreq = new(BASE_SHMINFO) EV_WFTidReq(segmentid, wftid.GetDataRatio());
	  EV_WFTidReqPtr wftreqptr(*wftidreq);
	  Array[segment_index] =  wftreqptr;
	}
      else
	{
	  EV_WFTidReqPtr *wftrefptrs = GetArray ();
	  wftidreq = wftrefptrs[segment_index].dref();
	}

      // Add the wftid to the list for this wftreqid
      DirtyFlag = wftidreq->AddWFTid(wftid);
    }

  if (sort_array && new_segment)
    Sort();

  // update the dependents with the change
  if (DirtyFlag)
    {
      int num_dependents = Dependents.LargestDefined() +1;
      EV_WFTidReqArrayPtr* dependents_ptr = Dependents.GetArray();
      for (int index = 0; index < num_dependents; index++)
	{
	  EV_WFTidReqArray* dependent = dependents_ptr[index].dref();
	  dependent->AddWFTid(wftid, sort_array);
	}
    }

  return new_segment;
}



//--------------------------------------------------------------------
// Remove the specified WFTid from the array.  If the wftid was 
// removed, the dependent EV_WFTidReq objects will be updated also.
//--------------------------------------------------------------------
void EV_WFTidReqArray::
RemoveWFTid (const EV_WFTid &wftid)
  
{
  int remove_wftref = FALSE;
  int removed_segment = FALSE;
  int segmentid = wftid.GetData()->GetSegmentId();
  //EV_WFTNameId nameid = wftid.GetWFTNameId();
  
  EV_WFTidReq* wftidreq = NULL;
  int segment_index = FindSegmentId(segmentid);
  int removed_wftid = FALSE;
  if (segment_index >= 0)
    {
      
      EV_WFTidReqPtr *wftrefptrs = GetArray ();
      wftidreq = wftrefptrs[segment_index].dref();
      removed_wftid = wftidreq->RemoveWFTid(wftid, removed_segment);
      
      // get the wftid array for the specified segment, if this is the
      // last wftid in the list, remove this EV_WFTReqId object from
      // the array
      if (removed_segment)
	{
	  delete wftidreq;
	  Array.Zap(segment_index);
	  Array.Squeeze(segment_index);
	}
    }

  // check to see that the wftid was removed for this segment
  if (removed_wftid)
    {
      // mark the object dirty
      DirtyFlag = TRUE;
      
      // update the dependents with the change
      int num_dependents = Dependents.LargestDefined() +1;
      EV_WFTidReqArrayPtr* dependents_ptr = Dependents.GetArray();
      for (int index = 0; index < num_dependents; index++)
	{
	  EV_WFTidReqArray* dependent = dependents_ptr[index].dref();
	  dependent->RemoveWFTid(wftid);
	}
    }
}




//--------------------------------------------------------------------
// Adds the specified EV_WFTidReqArray to the list of dependents for 
// this object. These dependents will be notified whenever a new
// wftid is added, or a wftid is removed from this object.
//--------------------------------------------------------------------
void EV_WFTidReqArray::
AddDependent(EV_WFTidReqArray* wftreq_array)
{
  int num_dependents = Dependents.LargestDefined() +1;
  EV_WFTidReqArrayPtr dependent_ptr(wftreq_array);
  int index = Dependents.FindPtr(dependent_ptr);
  if (index < 0)
    Dependents[num_dependents] = dependent_ptr;
}

//--------------------------------------------------------------------
// Dump the contents of the WFTReqArray
//--------------------------------------------------------------------
void EV_WFTidReqArray::
DebugDump (FILE * fout, int indent) const
{
    int NumIds = LargestDefined () + 1;
    fprintf (fout, "%sWFTidReqArray contains %d Segments \n", EV_NS(BaseSharedObject::Indent (indent)), NumIds);
    for (int ii = 0; ii < NumIds; ii++) {
      fprintf (fout, "%sIndex %d = \n", EV_NS(BaseSharedObject:: Indent (indent)), ii);
      const EV_WFTidReqPtr& wftreqptr = operator[](ii);
      EV_WFTidReq* wftidrq = wftreqptr.dref();
      if (wftidrq != NULL)
	wftidrq->DebugDump (fout, indent + 1);
    }
}



//==============================================================================================
//	EV_WFTReq2dArray - 2d array of  EV_WFTidReqArray objects.
//==============================================================================================
EV_WFTReq2dArray:: 
EV_WFTReq2dArray (const ev_ShmDebugInfo &debugInfo, int start_size) : 
  BaseSharedObject(),
  Array(debugInfo,1,start_size)
{
}

EV_WFTReq2dArray::
EV_WFTReq2dArray( const EV_WFTReq2dArray& other, const ev_ShmDebugInfo &debugInfo): 
  BaseSharedObject(),
  Array(other.Array, debugInfo) 
{
}

EV_WFTidReqArray& EV_WFTReq2dArray::
operator[](int index)
{
  EV_WFTidReqArray* ptr =   Array[index].dref(); //((EV_WFTidReqArrayPtr*) (&Array[index]))->dref(); 
  if (ptr == NULL)
    {
      ptr = new(Array.GetDebugInfo()) EV_WFTidReqArray(Array.GetDebugInfo());
      EV_WFTidReqArrayPtr array_ptr((const BaseSharedObject&)*ptr);
      Array[index] = array_ptr;
    }

  return *ptr;
}


const EV_WFTidReqArray& EV_WFTReq2dArray::
operator[](int index) const
  
{
  EV_WFTidReqArray* ptr =  Array[index].dref(); //((EV_WFTidReqArrayPtr*) (&Array[index]))->dref(); 
  return *ptr;
}

  

//==============================================================================================
//
// WFTidReq - This object contains a condensed list of the wftid information that is need
//            by the Thread/Segment/PSeq objects. Instead of duplicating the information
//            in each of these objects, and creating new wftifds for Thread/Segment/PSeq
//            this object contains a list of the wftids that are required for each wftnameid
//            This will provide a huge memory savings as well as enbale support
//            for fractional buses (different sets of pins can require different wftids).
//
//==============================================================================================



//-------------------------------------------------------------------------
// Default Constructor
//-------------------------------------------------------------------------
EV_WFTidReq::
EV_WFTidReq(int segmentid, int data_ratio):
  SegmentId(segmentid),
  DataRatio(data_ratio),
  WftidList(BASE_SHMINFO,4),
  UsageCounts(BASE_SHMINFO),
  DirtyFlag(FALSE)
  
{
  
}

//-------------------------------------------------------------------------
// Destructor.
//-------------------------------------------------------------------------
EV_WFTidReq::
~EV_WFTidReq()
  
{
}

//--------------------------------------------------------------------
// Returns index that contains the specified WFTNameId. If the nameid
// is not found in the WFTidList , returns -1.
//--------------------------------------------------------------------
int  EV_WFTidReq::
FindWFTNameId(const EV_WFTNameId& nameid)
{
  int num_nameids = WftidList.LargestDefined() +1;
  int found = FALSE;
  int index = 0;
  for (index = 0; index < num_nameids && found == FALSE; index++)
    {
      if (WftidList[index].LargestDefined() >= 0)
	{
	  if(WftidList[index][0].GetWFTNameId() == nameid)
	    {
	      found = TRUE;
	      break;
	    }
	}
    }

  if (found == FALSE)
    index = -1;
  return index;
}


//-------------------------------------------------------------------------
// Returns a pointer to an array of WFTids created by merging the
// wftids into a list which is the union of all the wftid arrays for
// the specified dataRatio(or all daa_ratio if dataRatio == 0)
// contained in the WFTidReq. 
//-------------------------------------------------------------------------
void EV_WFTidReq::
GetMergedWftidArray(EV_WFTidArray& wftids, int dataRatio) const
{  
  EV_WFTidReq* thisptr = (EV_WFTidReq*)this;
  
  // create the new wftid array
  int num_merged_wftids = 0;
  
  // set the DataRatio for the array
  wftids.SetDataRatio(dataRatio);

  // Get the wftid array which corresponds to each wftnameid and add the array
  // to the new wftid array.
  int num_nameids = WftidList.LargestDefined() + 1;
  for (int index = 0; index < num_nameids; index++)
    {
      EV_WFTidArray& wftreq_wftids_array = thisptr->GetWftidList(index);
      int num_wftids = wftreq_wftids_array.LargestDefined() +1;
      EV_WFTid* wftreq_array = wftreq_wftids_array.GetArray();
      for (int wftid_index = 0; wftid_index < num_wftids; wftid_index++)
	{
	  EV_WFTid wftreq_wftid = wftreq_array[wftid_index];
	  if (wftreq_wftid.GetDataRatio() == dataRatio || dataRatio ==0){
	      if (wftids.FindValue((int)wftreq_wftid) < 0)  {
		  wftids[num_merged_wftids] = wftreq_wftid;
		  num_merged_wftids++;
	      }
	  }
	}
    }
}


//-------------------------------------------------------------------------
// Adds the specified WFTid to the list. The return value is a flag which 
// states whether or not the wftid was added to the wftid array. If the 
// wftid already existed, FALSE will be return, if the wftid was not in 
// the list before, TRUE will be returned.
//-------------------------------------------------------------------------
int EV_WFTidReq::
AddWFTid (const EV_WFTid& wftid)
  
{
  int wftid_added = FALSE;
   EV_WFTNameId target_nameid = wftid.GetWFTNameId();
  int nameid_index = FindWFTNameId(target_nameid);
  if (nameid_index == -1)
    nameid_index = WftidList.LargestDefined()+1;

  EV_WFTidArray& wftids = GetWftidList(nameid_index);
  IntArray& usages = GetWftidUsage(nameid_index);
  int index = wftids.FindValue((int)wftid);
  if (index < 0)
    {
      // new wftid add the new id to the list
      wftid_added = TRUE;
      index = wftids.LargestDefined() +1;
      wftids[index] = wftid;
      usages[index]++;
    }
  return wftid_added;
}


//-------------------------------------------------------------------------
// Removes the specified WFTid from the list of wftids. The last_wftid
// parameter will be set to TRUE if the wftid was remove and it was the
// last wftid in this object. The return value will be TRUE if the wftid 
// was removed from the list.
//-------------------------------------------------------------------------
int EV_WFTidReq::
RemoveWFTid(const EV_WFTid& wftid, int& last_wftid)
{
  last_wftid = FALSE;
  int wftid_removed = FALSE;
  EV_WFTNameId target_nameid = wftid.GetWFTNameId();
  int nameid_index = FindWFTNameId(target_nameid);
  if (nameid_index >= 0)
    {
      EV_WFTidArray& wftids = GetWftidList(nameid_index);
      int index = wftids.FindValue((int)wftid);
      if (index >= 0)
	{
	  IntArray& usages = GetWftidUsage(nameid_index);
	  if (usages[index] == 1)
	    {
	      wftid_removed = TRUE;
	      // remove the wftid from the list
	      wftids.Zap(index);
	      wftids.Squeeze(index);
	      usages.Zap(index);
	      usages.Squeeze(index);
	      
	      // check to see if this was the last wftid in the list
	      int num_wftids = wftids.LargestDefined() +1;
	      if (num_wftids == 0)
		{
		  // this is the last wftid for this wftnameid, check all wftnameids to 
		  // make sure there are no wftids in any of them. If this
		  // is the case (the segment is not used), and the entry in the
		  // EV_WFTidReqArray, and this object can be deleted.
		  int num_nameids =  GetNumGroupIds();
		  last_wftid = TRUE;
		  for (int nindex = 0; nindex < num_nameids && last_wftid == TRUE; nindex++)
		    {
		      if (GetNumWFtids(nindex) > 0)
			last_wftid = FALSE;
		    }

		  if (last_wftid == FALSE)
		    {
		      delete &wftids;

		      // last entry for this wftnameid, squeeze the array
		      WftidList.Zap(nameid_index);
		      WftidList.Squeeze(nameid_index);
		      
		      UsageCounts.Zap(nameid_index);
		      UsageCounts.Squeeze(nameid_index);
		      
		    }
		}
	    }
	  else
	    // decrement the usage count by 1
	    usages[index]--;
	  
	}
    }
  return wftid_removed;
}


//-------------------------------------------------------------------------
// Returns the WFTidArray for the sepcified index
//-------------------------------------------------------------------------
IntArray& EV_WFTidReq::
GetWftidUsage (int index)
  
{
  EV_WFTidReq* ptr = (EV_WFTidReq*)this;
  return ptr->UsageCounts.operator[](index);
}

//--------------------------------------------------------------------
// Dump the contents of the EV_WFTidReq
//--------------------------------------------------------------------
void EV_WFTidReq::
DebugDump (FILE * fout, int indent) const
{
    fprintf (fout, "%sDump of WFTidReq \n", EV_NS(BaseSharedObject::Indent (indent)));
    int num_nameids =  GetNumGroupIds();
    for (int nindex= 0; nindex < num_nameids; nindex++)
      {
	int num_wftids = GetNumWFtids(nindex);
	if (num_wftids > 0)
	  {
	    fprintf (fout, "%swftname index %d, Num wftids = %d \n",  EV_NS(BaseSharedObject::Indent (indent+1)),
		     nindex, num_wftids);
	    for (int index = 0; index < num_wftids; index++)
	      {
		EV_WFTidReq *nc_this = (EV_WFTidReq *)this;
		EV_WFTidArray& wftids = nc_this->GetWftidList(nindex);
		IntArray& usages = nc_this->GetWftidUsage(nindex);
		fprintf(fout, "%swftid[%d] = %d, usage = %d \n",  EV_NS(BaseSharedObject::Indent (indent+2)), 
			index, (int)wftids[index], usages[index]);
	      }
	  }
      }
    fprintf (fout, "\n");
}

/* ***************************************************************************** */

EV_WFTidArray& EV_WFTid2dArray::operator[](int index)
{
  tr_assert (index >= 0);
  EV_WFTidArray *ptr = EV_WFTidSimple2dArray::operator[](index).dref();
  if (ptr == NULL) {
    ptr = new(GetDebugInfo()) EV_WFTidArray(GetDebugInfo());
    EV_WFTidSimple2dArray::operator[](index) = ptr;
  }
  return *ptr;
}


EV_WFTidArray& EV_WFTid2dArray::operator[](int index) const
{
  tr_assert (index >= 0);
  EV_WFTidArray *ptr = EV_WFTidSimple2dArray::operator[](index).dref();
  return *ptr;
}

/* ***************************************************************************** */
