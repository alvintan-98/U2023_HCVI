
#include <WFTData.hxx>
#include <alloca.h>

extern int ev_i_am_object_mgr;

//===================================================================================
// EVP_VectorIDArray class
// 
// This class stores a list of vector_ids and the number of times each of those
// vector ids is used. It has operators that allow two lists to be combined by
// adding the contents of the source list to the destination list, or removing
// the contents of the source list from the destination list. This class is
// used by WFTData, for X2 mode patterns.
//===================================================================================

/* ***************************************************************************** */
/* EVP_VectorIDArray class */
/* ***************************************************************************** */

// ------------------------------------------------------------
// ------------------------------------------------------------
EVP_VectorIDArray::
EVP_VectorIDArray (int step, int start)
  : BaseSharedObject (), Ids (BASE_SHARED_SHMINFO, EVP_ID_Invalid, step, start),
    Usage (BASE_SHARED_SHMINFO, 0, step, start)
{
}

// ------------------------------------------------------------
// ------------------------------------------------------------
EVP_VectorIDArray::
EVP_VectorIDArray (const EVP_VectorIDArray &other)
  : BaseSharedObject (), Ids (other.Ids, BASE_SHARED_SHMINFO),
    Usage (other.Usage, BASE_SHARED_SHMINFO)
{
}

// ------------------------------------------------------------
// ------------------------------------------------------------
EVP_VectorIDArray::
~EVP_VectorIDArray ()
{
}

// ------------------------------------------------------------
// Copies the contents of the specified vectorid array to this
// one. (the old contents will be replaced if this object already
// had data in it).
// ------------------------------------------------------------
EVP_VectorIDArray &EVP_VectorIDArray::
operator = (const EVP_VectorIDArray &other)
{
  Ids = other.Ids;
  Usage = other.Usage;
  return *this;
}

// ------------------------------------------------------------
// Merge the contents of this list with the specified list by adding
// the contents of the specified list to this list. If
// both have the same vector id[s], the usage counts will be 
// updated for the matching vector ids.
// ------------------------------------------------------------
EVP_VectorIDArray &EVP_VectorIDArray::
operator += (const EVP_VectorIDArray &other)
{
  int my_size = Ids.LargestDefined () + 1;
  int other_size = other.Ids.LargestDefined () + 1;
  if (my_size > 0) {
    if (other_size > 0) {					/* Need to sort them together */
      int total_size = my_size + other_size;
      int *Merged = (int *) alloca (total_size * sizeof (int));	/* alloca allocates on the Stack, faster routine */
      tr_assert (Merged != NULL);
      int *usages = (int *) alloca (total_size * sizeof (int));	/* alloca allocates on the Stack, faster routine */
      tr_assert (usages != NULL);
      int *my_ids = Ids.GetArray ();
      tr_assert (my_ids != NULL);
      int *other_ids = other.Ids.GetArray ();
      tr_assert (other_ids != NULL);
      int *my_usage = Usage.GetArray ();
      tr_assert (my_usage != NULL);
      int *other_usage = other.Usage.GetArray ();
      tr_assert (other_usage != NULL);
      int out_ii = 0;
      int my_ii = 0;
      int other_ii = 0;
      while ((my_ii < my_size) && (other_ii < other_size)) {
	if (my_ids[my_ii] == other_ids[other_ii]) {
	  usages[out_ii] = my_usage[my_ii] + other_usage[other_ii];
	  Merged[out_ii++] = my_ids[my_ii++];
	  other_ii++;
	}
	else if (my_ids[my_ii] < other_ids[other_ii]) {
	  usages[out_ii] = my_usage[my_ii];
	  Merged[out_ii++] = my_ids[my_ii++];
	}
	else {
	  usages[out_ii] = other_usage[other_ii];
	  Merged[out_ii++] = other_ids[other_ii++];
	}
      }
      if (my_ii < my_size) {			/* I've got some ids left */
	for (; my_ii < my_size; my_ii++) {
	  usages[out_ii] = my_usage[my_ii];
	  Merged[out_ii++] = my_ids[my_ii];
	}
      }
      else if (other_ii < other_size) {		/* other still has some ids */
	for (; other_ii < other_size; other_ii++) {
	  usages[out_ii] = other_usage[other_ii];
	  Merged[out_ii++] = other_ids[other_ii];
	}
      }
      tr_assert (out_ii > 0);
      PreSize (out_ii - 1);
      my_ids = Ids.GetArray ();			/* PreSize could have caused a realloc */
      tr_assert (my_ids != NULL);
      memcpy (my_ids, Merged, out_ii * sizeof (EVP_VectorID));
      my_usage = Usage.GetArray ();		/* PreSize could have caused a realloc */
      tr_assert (my_usage != NULL);
      memcpy (my_usage, usages, out_ii * sizeof (int));
    }
  }
  else if (other_size > 0) {					/* need to copy other ids into myself */
    *this = other;
  }
  return *this;
}

// ------------------------------------------------------------
// Merge the contents of this list with the specfied list by
// the vectorids from this list, that are contained in the
// input list. (usage counts are updated, if usage is 0, the
// vectorid is removed from the list.
// ------------------------------------------------------------
EVP_VectorIDArray &EVP_VectorIDArray::
operator -= (const EVP_VectorIDArray &other)
{
  int NumOther = other.Ids.LargestDefined () + 1;
  if (NumOther > 0) {
    int NumRem = 0;
    EVP_VectorID *Arr = other.GetArray ();
    tr_assert (Arr != NULL);
    int *other_usage = other.Usage.GetArray ();
    tr_assert (other_usage != NULL);
    int *usage = Usage.GetArray ();
    for (int ii = 0; ii < NumOther; ii++) {
      int pos = FindId (Arr[ii]);
      if (pos >= 0) {
	usage[pos] -= other_usage[ii];
	if (usage[pos] <= 0)
	  NumRem++;
      }
    }
    if (NumRem > 0)
      ResolveUsage ();
  }
  return *this;
}

// ------------------------------------------------------------
// Return the vectorid at the specified index.
// ------------------------------------------------------------
EVP_VectorID &EVP_VectorIDArray::
operator[] (int index)
{
  return *((EVP_VectorID *)&Ids[index]);
}

// ------------------------------------------------------------
// Return the vectorid at the specified index.
// ------------------------------------------------------------
const EVP_VectorID &EVP_VectorIDArray::
operator[] (int index) const
{
  return *((const EVP_VectorID *)&Ids[index]);
}

// ------------------------------------------------------------
// Return a pointer to the list of vectorids contained in this
// list (To get the number of vectorids in the list use
// LargestDefined() +1.)
// ------------------------------------------------------------
EVP_VectorID *EVP_VectorIDArray::
GetArray () const
{
  return (EVP_VectorID *)Ids.GetArray ();
}

// ------------------------------------------------------------
// Returns the usage counts for all the vectorids contained in
// the list.
// ------------------------------------------------------------
int *EVP_VectorIDArray::
GetUsage () const
{
  return Usage.GetArray ();
}

// ------------------------------------------------------------
// Clears the contents of the vectorid and usage count arrays
// and sets them to their default values.
// ------------------------------------------------------------
void EVP_VectorIDArray::
Zap ()
{
  Ids.Zap ();
  Usage.Zap ();
}

// ------------------------------------------------------------
// Size the arrays to be big enough for an element at the 
// specified index.
// ------------------------------------------------------------
void EVP_VectorIDArray::
PreSize (int index)
{
  Ids.PreSize (index);
  Usage.PreSize (index);
}

// ------------------------------------------------------------
// Returns the index for the specified vectorid, if it contained
// in the list, if it is not in the list -1 is returned.
// ------------------------------------------------------------
int EVP_VectorIDArray::
FindId (const EVP_VectorID &id) const
{
  int id_match = (int)id;
  if (id_match != EVP_ID_Invalid) {
    int NumIds = Ids.LargestDefined () + 1;
    int *Arr = Ids.GetArray ();
    for (int ii = 0; ii < NumIds; ii++)
      if (Arr[ii] == id_match)
	return ii;
  }
  return -1;
}

// ------------------------------------------------------------
// Dump the conents of the array (used by shmem wfitd)
// ------------------------------------------------------------
void EVP_VectorIDArray::
DebugDump (FILE *fout, int indent) const
{
  int NumVecIds = Ids.LargestDefined () + 1;
  fprintf (fout, "%sNumber VectorID = %d\n", Indent(indent), NumVecIds);
  if (NumVecIds > 0) {
    EVP_VectorIDArray *Ptr = (EVP_VectorIDArray *) this;
    EVP_VectorID *vec_ids = Ptr -> GetArray ();
    int *usages = Ptr -> GetUsage ();
    fprintf (fout, "%s    ", Indent(indent));
    for (int ii = 0; ii < NumVecIds; ii++) {
      fprintf (fout, "%4d(%4d) ", vec_ids[ii].GetIdIndex (), usages[ii]);
      if ((ii & 7) == 7)
	fprintf (fout, "\n%s    ", Indent(indent));
    }
    fprintf (fout, "\n");
  }
}

// ------------------------------------------------------------
// Removes vectorids with 0 usage counts from the array. This
// method is called by operator-= and RemoveId.
// ------------------------------------------------------------
void EVP_VectorIDArray::
ResolveUsage ()
{
  int num_ids = Ids.LargestDefined () + 1;
  int *ids = Ids.GetArray ();
  int *usage = Usage.GetArray ();
  int offset = 0;
  for (int ii = 0; ii < num_ids; ii++) {
    if (usage[ii] > 0) {
      if (offset > 0) {
	ids[ii - offset] = ids[ii];
	usage[ii - offset] = usage[ii];
	ids[ii] = EVP_ID_Invalid;
	usage[ii] = 0;
      }
    }
    else {
      ids[ii] = EVP_ID_Invalid;
      usage[ii] = 0;
      offset++;
    }
  }
}



//===================================================================================
//  EV_WFTData: This class stores the pattern requirements for a wftref. This 
//  information includes a per pin list of the gcells that are used by the
//  pattern (thread, or sequence) that this object represents. It also contains
//  a list of the ancestors and dependents of this wftid, which are used to support
//  incremental changes to the pattern.  This oject is used by the waveform compiler
//  via the wftid list,  to determine which waveform cells need to be assigned timesets.
//  The information in the class can be for a pattern a thread, or the pattern sequence. 
//  There are methods in the class to merge the contents of other wftids. 
//===================================================================================


// ------------------------------------------------------------
// ------------------------------------------------------------
EV_WFTData::
EV_WFTData ():
  BaseSharedObject (), 
  WFTName (), 
  Flags (EVv_GwidDirty), 
  Parent (), 
  MyIndex (EV_NULL_WFTID), 
  Dependants (BASE_SHARED_SHMINFO), 
  Ancestors (BASE_SHARED_SHMINFO), 
  DataRatio (1),
  PatRefReq (),
  VectorIds (2),
  SegmentNumber(0)
{
}


// ------------------------------------------------------------
// ------------------------------------------------------------
EV_WFTData::
EV_WFTData (const char *WFT, 
	    const EV_Cpgid & patid, 
	    BaseStatusObj * parent, 
	    int data_ratio,
	    int share_patrefreq):

  BaseSharedObject (), 
  WFTName (WFT, patid), 
  Flags (EVv_GwidDirty), 
  Parent (parent),
  MyIndex (EV_NULL_WFTID), 
  Dependants (BASE_SHARED_SHMINFO), 
  Ancestors (BASE_SHARED_SHMINFO), 
  DataRatio (data_ratio),
  PatRefReq (),
  VectorIds (2),
  SegmentNumber(0)
{ 
  if (share_patrefreq == FALSE)
    PatRefReq = new(BASE_SHARED_SHMINFO) EVP_PatRefReqTable(data_ratio);
}


// ------------------------------------------------------------
// ------------------------------------------------------------
EV_WFTData::
EV_WFTData (const EV_WFTNameId& nameid, 
	    BaseStatusObj * parent, 
	    int data_ratio,
	    int share_patrefreq):

  BaseSharedObject (), 
  WFTName (nameid), 
  Flags (EVv_GwidDirty), 
  Parent (parent),
  MyIndex (EV_NULL_WFTID), 
  Dependants (BASE_SHARED_SHMINFO), 
  Ancestors (BASE_SHARED_SHMINFO), 
  DataRatio (1),
  PatRefReq (),
  VectorIds (2),
  SegmentNumber(0)

{
  if (share_patrefreq == FALSE)
    PatRefReq = new(BASE_SHARED_SHMINFO) EVP_PatRefReqTable(data_ratio);
}


// ------------------------------------------------------------
// ------------------------------------------------------------
EV_WFTData::
~EV_WFTData ()
{
    if (WFTName.Valid () && MyIndex.Valid ()) {
	EV_WFTName *name_data = WFTName.GetData ();
	if (name_data != NULL) {
	    name_data -> RemoveDependant (MyIndex);
 	    if (name_data->GetNumDependants() == 0 && (ev_i_am_object_mgr == 0)) {
		EV_CURTP -> Stage2() -> DeallocateWFTName (*name_data);
		delete (name_data);
            }
	}
    }
    EV_CURTP -> Stage2() -> DeallocateWFT (*this);

    PatRefReq->DecObjectUsageCount();
    if (PatRefReq->GetObjectUsageCount() == 0)
      delete PatRefReq.dref();

    PatRefReq.SetNull();
}

// ------------------------------------------------------------
// Returns the name of the WFTRef that this data represents
// ------------------------------------------------------------
const char *EV_WFTData::
GetName () const
{
  if (WFTName.Valid ()) {
    EV_WFTName *name_data = WFTName.GetData ();
    if (name_data != NULL) {
      return name_data -> GetName ();
    }
  }
  return NULL;
}

// ------------------------------------------------------------
// Returns the PatternGroup id, that this data is collected on.
// ------------------------------------------------------------
const EV_Cpgid EV_WFTData::
GetPatternId () const
{
  if (WFTName.Valid ()) {
    EV_WFTName *name_data = WFTName.GetData ();
    if (name_data != NULL) {
      return name_data -> GetPatternId ();
    }
  }
  return EV_Cpgid ();
}

// ------------------------------------------------------------
// Sets the WFTid for this object. This should be a private
// method. It is called by the WFTid object.
// ------------------------------------------------------------
void EV_WFTData::
SetId (const EV_WFTid & id, BaseStatusObj *obj)
{
  MyIndex = id;
  if (WFTName.Valid ()) {
    EV_WFTName *name_data = WFTName.GetData ();
    if (name_data != NULL) {
      name_data -> AddDependant (id, obj);
    }
  }
}


// ------------------------------------------------------------
// Adds the specified cellid with the specified usage count to 
// the PatRefReqTable object on the specified pin.
// ------------------------------------------------------------
void EV_WFTData::
AddCellID (int pin, int cell_id, int usage)
{
  int NumDeps = Dependants.LargestDefined () + 1;     /* Make same action appear on dependants */
  EV_WFTid *deps = Dependants.GetArray ();
  for (int ii = 0; ii < NumDeps; ii++) {
    EV_WFTData *wft_data = deps[ii].GetData ();
    if (wft_data != NULL) 
      {
	EVP_PatRefReqTable& patref_table = wft_data->GetPatRefReqTable();
	// if this wft_data is shared, do not call AddCellID, the cellid
	// will be added by the call to the parent wftdata.
	if (patref_table.GetObjectUsageCount() == 1)
	  wft_data -> AddCellID (pin, cell_id, usage);
	else
	  {
	    // This wft_data has a shared PatRefReqTable, thus it does not
	    // need to be updated by calling AddCellID. But, this wftid and
	    // its dependents need to be marked dirty.
	    wft_data -> MarkDependentsDirty(pin);

	    /* notify the parent (patternlv, thread, or pseq) of a cell id deletion */
	    BaseStatusObj *parent = wft_data->GetParent();
	    if (parent != NULL) {
	      EVO_Status status(EVO_Status::ChangedPwid);
	      //set up data packet
	      EVO_WFTidStatusData status_data;
	      status_data.SetWFTidEvent(EVP_WFTidGwidChanged);
	      parent->SetAncChange(NULL, status, &status_data);
	    }
	  }
      }
  }
  
  int ret = PatRefReq->AddGCellID (pin, cell_id, usage);
  if (ret == -1) {		// New cell being added. Notify the patternlv, thread, pseq chain of a new cell
    // set the dirty flag for this pin
    SetDirtyFlag(pin, TRUE);
    BaseStatusObj *parent = GetParent();
    if (parent != NULL) {
      EVO_Status status(EVO_Status::ChangedPwid);
      //set up data packet
      EVO_WFTidStatusData status_data;
      status_data.SetWFTidEvent (EVP_WFTidGwidChanged);
      parent -> SetAncChange (NULL, status, &status_data);
    }
  }
}

// ------------------------------------------------------------
// Removes one or more usages of the specified cellid on the
// specified pin. If all the cellids have been removed from that
// pin, removed_patrefid will be TRUE. The return value of the
// method is the remaining usage counts for the specified cellid.
// ------------------------------------------------------------
int EV_WFTData::
RemoveCellID (int pin, int cell_id, int& removed_patrefid, int usage)
{
  int NumDep = Dependants.LargestDefined () + 1;     /* Make same action appear on dependants */
  EV_WFTid *deps = Dependants.GetArray ();
  for (int ii = 0; ii < NumDep; ii++) {
    EV_WFTData *wft_data = deps[ii].GetData ();
    if (wft_data != NULL) 
      {
	EVP_PatRefReqTable& patref_table = wft_data->GetPatRefReqTable();
	// if this wft_data is shared, do not call RemoveCellID, the cellid
	// will be added by the call to the parent wftdata.
	if (patref_table.GetObjectUsageCount() == 1)
	  (void) wft_data -> RemoveCellID (pin, cell_id, removed_patrefid, usage);
	else
	  {
	    // make the dependant and tell its parent about the change
	    wft_data -> SetDirtyFlag(pin, TRUE);
	    /* notify the parent (patternlv, thread, or pseq) of a cell id deletion */
	    BaseStatusObj *parent = wft_data->GetParent();
	    if (parent != NULL) {
	      EVO_Status status(EVO_Status::ChangedPwid);
	      //set up data packet
	      EVO_WFTidStatusData status_data;
	      status_data.SetWFTidEvent(EVP_WFTidGwidChanged);
	      parent->SetAncChange(NULL, status, &status_data);
	    }
	  }
      }
  }
  int remain_usage = PatRefReq->RemoveGCellID (pin, cell_id, removed_patrefid, usage);
  if (remain_usage <= 0) {
    // set the dirty flag for this pin, the last usage of cell_id was removed.
    SetDirtyFlag(pin, TRUE); 
    
    /* notify the parent (patternlv, thread, or pseq) of a cell id deletion */
    BaseStatusObj *parent = GetParent();
    if (parent != NULL) {
      EVO_Status status(EVO_Status::ChangedPwid);
      //set up data packet
      EVO_WFTidStatusData status_data;
      status_data.SetWFTidEvent(EVP_WFTidGwidChanged);
      parent->SetAncChange(NULL, status, &status_data);
    }
    return 0;
  }
  return remain_usage;
}



// ------------------------------------------------------------
// Removes one or more usages of the specified gwid.
// Returns new usage count for the gwid.
// ------------------------------------------------------------
int EV_WFTData::
DecrementGwidUsage(int gwid, int usage)
{
  int NumDep = Dependants.LargestDefined () + 1;     /* Make same action appear on dependants */
  EV_WFTid *deps = Dependants.GetArray ();
  for (int ii = 0; ii < NumDep; ii++) {
    EV_WFTData *wft_data = deps[ii].GetData ();
    if (wft_data != NULL) 
      {
	EVP_PatRefReqTable& patref_table = wft_data->GetPatRefReqTable();
	// if this wft_data is shared, do not call RemoveCellID, the cellid
	// will be added by the call to the parent wftdata.
	if (patref_table.GetObjectUsageCount() == 1) {
	  int pos =  wft_data -> DecrementGwidUsage (gwid, usage);
          tr_assert(pos != -1);
        }
	else
	  {
	    // make the dependant and tell its parent about the change
	    //wft_data -> SetDirtyFlag(pin, TRUE);
	    /* notify the parent (patternlv, thread, or pseq) of a cell id deletion */
	    BaseStatusObj *parent = wft_data->GetParent();
	    if (parent != NULL) {
              // TBD::LRS - add ChangedGwid to include file
	      EVO_Status status(EVO_Status::ChangedPwid);
	      //set up data packet
	      EVO_WFTidStatusData status_data;
	      status_data.SetWFTidEvent(EVP_WFTidGwidChanged);
	      parent->SetAncChange(NULL, status, &status_data);
	    }
	  }
      }
  }
  int pos = PatRefReq->DecrementGwidUsage(gwid, usage);
  tr_assert(pos != -1);
  if (usage <= 0) {
    // set the dirty flag for this pin, the last usage of cell_id was removed.
    //SetDirtyFlag(pin, TRUE); 
    
    /* notify the parent (patternlv, thread, or pseq) of a cell id deletion */
    BaseStatusObj *parent = GetParent();
    if (parent != NULL) {
      EVO_Status status(EVO_Status::ChangedPwid);
      //set up data packet
      EVO_WFTidStatusData status_data;
      status_data.SetWFTidEvent(EVP_WFTidGwidChanged);
      parent->SetAncChange(NULL, status, &status_data);
    }
    return 0;
  }
  return usage;
}


// ------------------------------------------------------------
// Returns the list of cells used by the specified pin, and 
// the number of cells in the list.
// ------------------------------------------------------------
int * EV_WFTData::
GetCellIDList (int pin, int &num_cellids) const
{
  num_cellids = PatRefReq->GetNumGCellIdsUsed(pin);
  return PatRefReq->GetGCellIDList (pin);
}




struct SortCellIds {
    int cellid;
    int usage;
};


void EV_WFTData::
AddWFTData (EV_WFTData &other, VInt2dArray &storage)
{
    EVP_PatRefReqTable& patref_table = GetPatRefReqTable();
    EVP_PatRefReqTable& other_patref_table = other.GetPatRefReqTable();

    EV_WFTid this_id = GetId();
    EV_WFTid other_id = other.GetId();

    other.AddDependant(this_id);
    AddAncWftid(other_id);

    int num_pins = other_patref_table.GetNumPins ();

    // initially, the PatRefReqData will not contain the usage counts, they
    // will only be available if the pattern which contained this PatRefReq
    // was modified.
    int other_usage_counts_available = other_patref_table.CellUsageCountsAvailable();
    int my_usage_count_available = patref_table.CellUsageCountsAvailable();
    if (my_usage_count_available || other_usage_counts_available)
      patref_table.ChangeNumPins(num_pins);
    else
      patref_table.ChangeNumPinsGCellIdList(num_pins, TRUE);

    for (int pin = num_pins - 1; pin >= 0; pin--) {
        // If the pattern that is the parent of this wftid has not been 
        // modified yet, the usage counts and PinDirty array will not be 
        // available for use.
    	if (other_usage_counts_available && other_patref_table.PinDirty (pin))
      	    patref_table.SetPinDirty (pin, TRUE);
    
    	int onum_cells = other_patref_table.GetNumGCellIdsUsed (pin);
    	if (onum_cells > 0) {
	    VIntArray &Arr = storage[pin];
	    int start_size = Arr.GetSize ();
	    int* ousage = NULL;
	    if (other_usage_counts_available)
	      ousage = other_patref_table.GetGCellUsageList(pin);
    	    int *ocellids = other_patref_table.GetGCellIDList(pin);
	    for (int ii = onum_cells - 1; ii >= 0; ii--)
		Arr[(ocellids[ii] & EVP_ID_ValueMask) + 1] += ((other_usage_counts_available) ? ousage[ii] : 1);
	    if (start_size == 0) 		/* first time defined */
	    	Arr[0] = ocellids[0] & ~EVP_ID_ValueMask;
	}
    }
    VectorIds += other.VectorIds;

    // Accumulate GWID Usage information next
    // If the usage list is empty then we just added this element so copy
    // gwid usage counts over.  Otherwise accumulate the gwid usage.
    IntArray *other_gwids = other_patref_table.GetGwidList();
    int *gwids = other_gwids->GetArray();
    int len = other_gwids->LargestDefined()+1; 
    IntArray *other_gwid_usages = other_patref_table.GetGwidListUsages();
    int *gwid_usages = other_gwid_usages->GetArray();
    // 1-to-1 mapping between gwids and usages.  Either find gwid or 
    // add it to the list and return its position.  Don't bump the usage 
    // count when adding it to the list.  Increase usage for same position.
    for (int index = 0; index < len; index++) {
       int pos = -1;
       (void)patref_table.AddGwidToList(gwids[index], pos, -1, false);
       patref_table.MergeGwidIdUsages(pos,gwid_usages[index]);
    }
}

void EV_WFTData::
GenWFTData (VInt2dArray &storage)
{
    int maxpin = storage.LargestDefined();
    VIntArray **Arr = storage.GetArray();
    EVP_PatRefReqTable& patref_table = GetPatRefReqTable();

    // initially, the PatRefReqData will not contain the usage counts, they
    // will only be available if the pattern which contained this PatRefReq
    // was modified.
    int usage_counts_available = patref_table.CellUsageCountsAvailable();
    std::vector<int> CellIndexes(65536, -1);

    for (int pin = maxpin; pin >= 0; pin--) {
	if (Arr[pin] != NULL) {
	    int len = Arr[pin] -> LargestDefined () + 1;
	    int *usages = Arr[pin] -> GetArray ();
	    int NCells = 0;
	    int ii = 0;
	    for (ii = 1; ii < len; ii++)
		if (usages[ii] > 0) {
		    if (NCells+1 > CellIndexes.size())
			CellIndexes.resize(NCells+10);

		    CellIndexes[NCells++] = ii; 
		}
	    if (NCells > 0) {
	        if (usage_counts_available)
		  patref_table.ResizeGCellLists(pin, NCells);
		else
		  patref_table.PreSizeGCellIdList(pin, NCells);

    		int *cellids = patref_table.GetGCellIDList(pin);
		int* usage = NULL;
		// check to see if the usage counts have been read in for the parent
		// of this wftid. if not do not read usage counts.
		if (usage_counts_available)
		  usage = patref_table.GetGCellUsageList(pin);

		for (ii = 0; ii < NCells; ii++) {
		    cellids[ii] = (CellIndexes[ii] - 1) | usages[0];	/* EVP_CellId type is in first loc */

		    // check to see if the usage counts have been read in for the parent
		    // of this wftid. if not do not update the usage counts.
		    if (usage_counts_available)
		      usage[ii] = usages[CellIndexes[ii]];
		}	
	    }
	}
    }
}




// ------------------------------------------------------------
// Adds a WFTid to dependents list (this WFTData object is
// dependent on the contents of the specified wftid).
// ------------------------------------------------------------
void EV_WFTData::
AddDependant (const EV_WFTid & id)
{
  tr_assert (id != MyIndex);	       /* don't want recursion */
  
  int NumDeps = Dependants.LargestDefined () + 1;
  EV_WFTid *deps = Dependants.GetArray ();
  for (int ii = 0; ii < NumDeps; ii++) {
    if (deps[ii] == id) {
       return;
    }
  }
  int index = Dependants.FindEmpty ();
  if (index >= 0) {
    Dependants[index] = id;
  }
}

// ------------------------------------------------------------
// Removes the specified WFTid from the dependent list. This
// method only removes the WFTid from the list, it does not
// affect the other data in the WFTData object.
// ------------------------------------------------------------
void EV_WFTData::
RemoveDependant (const EV_WFTid & id)
{
  int MaxDeps = Dependants.LargestDefined ();
  EV_WFTid *deps = Dependants.GetArray ();
  for (int ii = 0; ii <= MaxDeps; ii++) {
    if (deps[ii] == id) {
      Dependants.Squeeze (ii);
      break;
    }
  }
}

// ------------------------------------------------------------
// Removes my WFTid from my ancestors dependent list. my id
// is going away and is no longer dependent on my ancestor (my
// ancestor does not have any need to notify me of a change since
// I have been removed).
// ------------------------------------------------------------
void EV_WFTData::
RemoveAncestors ()
{
  if (WFTName.Valid ()) {
    WFTName.RemoveAncestors (MyIndex);
  }
}



// ------------------------------------------------------------
// Set the DataRatio for this wftdata object.
// ------------------------------------------------------------
void EV_WFTData::
SetDataRatio (int data_ratio)
{
  DataRatio = data_ratio;
}

// ------------------------------------------------------------
// Returns the DataRatio for this WFTData object.
// ------------------------------------------------------------
int  EV_WFTData::
GetDataRatio() const
{
  return DataRatio;
}

// ------------------------------------------------------------
// Removes the PatRefReqTable object, and the cleans the 
// VectorId list.
// ------------------------------------------------------------
void EV_WFTData::
ZapCellIds ()
{
  PatRefReq->ClearContents();
  VectorIds.Zap ();
}

// ------------------------------------------------------------
// Sets the PinDirty flag for the PatRefReqTable on the specified
// pin (also sets the status Flag data member). value is the
// state you want to set the flag to. TRUE->pin is dirty, FALSE
// pin is not dirty.
// ------------------------------------------------------------
void EV_WFTData::
SetDirtyFlag (int pin, boolean state)
{
  if (state) 
    {	
      Flags = (EVv_stat_flags) (Flags | EVv_GCellDirty);
      PatRefReq->SetPinDirty(pin, TRUE);
    } 
  else 
    {
      // reset the dirty flag for the specifed pin
      PatRefReq->SetPinDirty(pin, FALSE);
      
      // check all pins to see if any pin remains dirty
      int num_pins = PatRefReq->GetNumPins();
      int dirty_pins = FALSE;
      for (int p = 0; p < num_pins && dirty_pins == FALSE; p++)
	dirty_pins = PatRefReq->PinDirty(p);
      
      // no pins are dirty, reset dirty flag in the wftid.
      if (dirty_pins == FALSE)
	Flags = (EVv_stat_flags) (Flags & ~EVv_GCellDirty);
    }
}


// ------------------------------------------------------------
// Mark the PinDirty flag and the status Flag for the specified
// pin group. This method also sets the flags in any dependents
// of this wftid.
// ------------------------------------------------------------

void EV_WFTData::
MarkDependentsDirty (EV_Pgid pgid)
{
  /* update dependents */
  tr_assert (pgid.Valid());
  int npins = 0;
  int *pinlist = pgid.GetPinList (npins);   		/* List of pins under this pin group */
  for (int ii = 0; ii < npins; ii++) {
    int pin = pinlist[ii];
    PatRefReq->SetPinDirty(pin, TRUE);
  }

  // Set the dirty flag for this wftid
  Flags = (EVv_stat_flags) (Flags | EVv_GCellDirty);
  
  // tell all the Dependents to set their dirty flags
  int MaxDeps = Dependants.LargestDefined ();
  EV_WFTid *ids = Dependants.GetArray ();
  for (int index = 0; index <= MaxDeps; index++) {
    if (ids[index].Valid ()) {
      EV_WFTData *data = ids[index].GetData ();
      if (data != NULL) {
	data -> MarkDependentsDirty (pgid);
      }
    }
  }
}

// ------------------------------------------------------------
// Add an ancestor to this object. (the specified wftid was
// used to create this wftid).
// ------------------------------------------------------------
void EV_WFTData::
AddAncWftid (const EV_WFTid & id)
{
    tr_assert (id != MyIndex);	       /* don't want recursion */

    int NumAncs = Ancestors.LargestDefined () + 1;
    EV_WFTid *ancs = Ancestors.GetArray ();
    for (int ii = 0; ii < NumAncs; ii++) {
	if (ancs[ii] == id) {
	    return;
	}
    }
    int index = Ancestors.FindEmpty ();
    if (index >= 0) {
	Ancestors[index] = id;
    }
}

// ------------------------------------------------------------
// ------------------------------------------------------------
void EV_WFTData::
DebugDump (FILE * fout, int indent) const
{

  fprintf (fout, "%sWFTNameId = %d\n", EV_NS(Indent(indent)), (int)WFTName);
  int num_dependents = Dependants.LargestDefined() +1;
  fprintf(fout, "%sSegmentId = %d\n",  Indent(indent), SegmentNumber);

  fprintf(fout, "%sDataRatio = %d\n",  Indent(indent), DataRatio);

  EV_WFTid* dependents = Dependants.GetArray();
  fprintf (fout, "%sDependents (%d) = ", Indent(indent), num_dependents);
  for(int dep = 0; dep < num_dependents; dep++)
    fprintf (fout, ", %d", (int)dependents[dep]);
  fprintf (fout, "\n");

  int num_ancestors  = Ancestors.LargestDefined() +1;
  EV_WFTid* ancestors = Ancestors.GetArray();
  fprintf (fout, "%sAncestors (%d) = ", Indent(indent), num_ancestors);
  for(int anc = 0; anc < num_ancestors; anc++)
    fprintf (fout, ", %d",(int)ancestors[anc]);
  fprintf (fout, "\n");
  fprintf (fout, "%sFlags: 0x%x\n",  EV_NS(Indent(indent)), Flags);

  PatRefReq->DebugDump (fout, indent);
  VectorIds.DebugDump (fout, indent);

}
