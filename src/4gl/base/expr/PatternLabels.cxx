//------------------------------------------------------------------------------
// History:
// Date(Most recent top)        Comments
// -----------------------------------------------------------------------------
// 10-09-00  duan Robustness ii: add code to check pointer before using in PatObjName()
// 08/01/03  GLT  Modified to support HFM and FractionalBus labels.

#include <stdio.h>
#include <TIPattern.hxx>


//==========================================================================
// EV_Plid()
//
// This class identifies a particular Pattern Label (EV_PatternLabelData). The
// actual data is accessed via the PatternLabelList member in EV_TestProg. This
// is to support PatternLabel Expressions. 
//==========================================================================


static const char*
PlidStatusDebugPrint(unsigned int status_bits)
{
  char buf[1000];
  sprintf (buf, "%08x [", status_bits);
  
  if (status_bits == EVL_Invalid)
    strcat(buf, " Invalid");
  else
    {
      
      if ((status_bits & EVL_FirstInPattern) == EVL_FirstInPattern)
	strcat(buf, " FirstInPattern");
      if ((status_bits & EVL_LastInPattern) == EVL_LastInPattern)
	strcat(buf, " LastInPattern");
      if ((status_bits & EVL_CyclesValid) == EVL_CyclesValid)
	strcat(buf, " CyclesValid");
      if ((status_bits & EVL_IsDPMLabel) == EVL_IsDPMLabel)
	strcat(buf, " IsDPMLabel");
      if ((status_bits & EVL_IsCPMLabel) == EVL_IsCPMLabel)
	strcat(buf, " IsCPMLabel");
      if ((status_bits & EVL_DataPatternTypeBits) == EVL_DataPatternTypeBits)
	strcat(buf, " DataPatternTypeBits");
      if ((status_bits & EVL_PatternBits) == EVL_PatternBits)
	strcat(buf, " PatternBits");
    }
  
  strcat (buf, " ]");
  return EV_Buffer::Submit (buf);
}

//-------------------------------------------------------------------
// Default constructor, sets this plid equal to the
// NULL_PLID, i.e. each field (even though there only is
// one) should be copied from the NULL_PLID
//-------------------------------------------------------------------
EV_Plid::
EV_Plid()
  : pat_index(NULL_PLID.pat_index)
{
}

//-------------------------------------------------------------------
// Conversion constructor, lets integers be converted to plids
//-------------------------------------------------------------------
EV_Plid::
EV_Plid(int index)
  : pat_index(index)
{
}

//-------------------------------------------------------------------
// Copy constructor
//-------------------------------------------------------------------
EV_Plid::
EV_Plid(const EV_Plid& plid)
  : pat_index(plid.pat_index)
{
}

//-------------------------------------------------------------------
// Destructor,  Null out the current object, i.e. make it invalid
//-------------------------------------------------------------------
EV_Plid::
~EV_Plid()
{
  *this = NULL_PLID;
}


//-------------------------------------------------------------------
// Allocates a new PatternLabelData object, and sets up
// a plid that indexes to it, returning the plid.
//-------------------------------------------------------------------
EV_Plid EV_Plid::
Alloc()
{
  EV_PatternLabelData *ptr = new(BASE_SHMINFO) EV_PatternLabelData ();
  const EV_Plid &result = ptr->PatLabelId ();
  
  return result;
}

//-------------------------------------------------------------------
// Allocates a new PatternLabelData object, and sets up
// a plid that indexes to it, returning the plid.
//-------------------------------------------------------------------
EV_Plid EV_Plid::
Alloc(BaseSymbol* pattern, int labelid)
{
  EV_PatternLabelData *ptr = new(BASE_SHMINFO) EV_PatternLabelData (pattern, labelid);
  const EV_Plid & result = ptr -> PatLabelId ();
  
  return result;
} 

//-------------------------------------------------------------------
// Frees up the PatternLabelData referenced by this plid
// (if it is a valid plid), and then 'Zaps' this plid
// (see below). This operation is safe on invalid plids.
//-------------------------------------------------------------------void EV_Plid::
void EV_Plid::
Dealloc(EV_Plid& plid)
{
  EV_PatternLabelData *ptr = GetPatternLabelData (plid);
  delete ptr;
  plid = NULL_PLID;
} 

//-------------------------------------------------------------------
// Returns the pointer to the actual data that this plid
// represents. 
//-------------------------------------------------------------------
EV_PatternLabelData *EV_Plid::
GetPLData () const
{
  EV_Plid temp = *this;
  return GetPatternLabelData (temp);
}


//-------------------------------------------------------------------
// Shallow copy (i.e. copies only the pat_index, not the
// data it references).
//-------------------------------------------------------------------
EV_Plid &EV_Plid::
operator=(const EV_Plid & from)
{
  pat_index = from.pat_index;
  return *this;
}

//-------------------------------------------------------------------
// Returns TRUE is the specified label is the same as this label (the 
// labels are in the same pattern at the same location and domain).
//-------------------------------------------------------------------
boolean EV_Plid::
operator == (const EV_Plid & other) const
{
  if (pat_index == other.pat_index)
    {
      return TRUE;
    } // end if ... 
  else
    {
      EV_PatternLabelData * my_data	= GetPLData ();
      EV_PatternLabelData *other_data	= other.GetPLData ();
      
      if ((my_data != NULL) && (other_data != NULL))
	return *my_data == *other_data;
      else
	return FALSE;
    } // end if ... else
}

boolean EV_Plid::
operator != (const EV_Plid & other) const
{
  return (operator==(other) ? FALSE : TRUE);
}

//-------------------------------------------------------------------
// Returns TRUE is the location of specified label greater than the 
// location of this label (must be in the same pattern, and domain).
//-------------------------------------------------------------------
boolean EV_Plid::
operator > (const EV_Plid & other) const
{
  if (pat_index == other.pat_index)
    return FALSE;
  else
    {
      EV_PatternLabelData *my_data	= GetPLData ();
      EV_PatternLabelData *other_data	= other.GetPLData ();
      
      if ((my_data != NULL) && (other_data != NULL))
	return *my_data > *other_data;
      else
	return FALSE;
    } // end if ... else
}

//-------------------------------------------------------------------
// Returns TRUE is the location of specified label less than the 
// location of this label (must be in the same pattern, and domain).
//-------------------------------------------------------------------
boolean EV_Plid::
operator < (const EV_Plid & other) const
{
  if (pat_index == other.pat_index)
    return FALSE;
  else
    {
      EV_PatternLabelData *my_data	= GetPLData ();
      EV_PatternLabelData *other_data	= other.GetPLData ();
      
      if ((my_data != NULL) && (other_data != NULL))
	return *my_data < *other_data;
      else
	return FALSE;
    } // end if ... else
}

//-------------------------------------------------------------------
// Returns TRUE is the location of specified label is the same or 
// greater than the location of this label (must be in the same
// pattern, and domain).
//-------------------------------------------------------------------
boolean EV_Plid::
operator >= (const EV_Plid & other) const
{
  return (operator< (other) ? FALSE : TRUE);
}

//-------------------------------------------------------------------
// Returns TRUE is the location of specified label is the same or 
// less than the location of this label (must be in the same
// pattern, and domain).
//-------------------------------------------------------------------
boolean EV_Plid::
operator <= (const EV_Plid & other) const
{
  return (operator> (other) ? FALSE : TRUE);
}

//-------------------------------------------------------------------
// Returns the Name of the  TIPattern object which contains the label data
//-------------------------------------------------------------------
const char *EV_Plid::
PatObjName () const
{
  EV_PatternLabelData *label = GetPLData ();

  const char *name = "";
  if(label != NULL)  // check the pointer before using, robustness ii
    {
      const char *lvname = label -> GetPatternName ();
      name = EV_Buffer::Submit (lvname);
    }
  
  return name;
}


//-------------------------------------------------------------------
// Returns True if the lable is a GlobalLabel in the sepecified
// DomainGroup
//-------------------------------------------------------------------
bool EV_Plid::
IsGlobalLabel(int domain_group_index)
{
    bool global_label = false;
    EV_PatternLabelData *label = GetPLData ();
    if (label != NULL)
	global_label = label->IsGlobalLabel(domain_group_index);
    return global_label;
}

//-------------------------------------------------------------------
// Returns the LabelName for this plid object
//-------------------------------------------------------------------
const char *EV_Plid::
LabelName () const
{
    const char* name = NULL;
  EV_PatternLabelData *label = GetPLData ();
  if (label != NULL)
      name = label -> GetLabelName ();
  return name;
}

//-------------------------------------------------------------------
// Returns the Number of cycles between start of the pattern this
// label is in, and this label.  
//-------------------------------------------------------------------
int EV_Plid::
Cycles (EVL_PatLabelUsage mode) const
{
    int CycleCount =  -1;    
    EV_PatternLabelData *label = GetPLData ();
    if (label != NULL)
	CycleCount = label -> GetCycles (mode);
  return CycleCount;
}

//-------------------------------------------------------------------
// Returns the number of vectors between start of the pattern this
// label is in, and this label. If src_location is TRUE, the
// returned value will be in terms of the source pattern.
//-------------------------------------------------------------------
int EV_Plid::
Vector (EVL_PatLabelUsage mode) const
{
  EV_PatternLabelData *label = GetPLData ();
  int phase = 0;
  int VectorNum = -1;
  if (label != NULL)
      VectorNum = label -> GetOffset (phase, mode);
  return VectorNum;
}

//-------------------------------------------------------------------
// Returns the number of vectors between start of the pattern this
// label is in, and this label. The number returned is in terms of
// the source pattern.
//-------------------------------------------------------------------
int EV_Plid::
SrcVector (EVL_PatLabelUsage mode) const
{
  EV_PatternLabelData *label = GetPLData ();
  int phase = 0;
  int VectorNum =  -1;
  if (label != NULL)
      VectorNum = label -> GetSrcOffset (mode);
  return VectorNum;
}



//-------------------------------------------------------------------
// Returns the repeat count associated with vector at this labels 
// location (1 if no RPT).
//-------------------------------------------------------------------
int EV_Plid::
RepCount () const
{
  EV_PatternLabelData *my_data    = GetPLData ();
  int rpt = (my_data != NULL) ? my_data -> GetRptCount () : 0;
  return rpt;
}

//-------------------------------------------------------------------
// Returns the PatternId for the pattern which contains this label
//-------------------------------------------------------------------
int EV_Plid::
Pid () const
{
  EV_PatternLabelData *my_data    = GetPLData ();
  int pid = (my_data != NULL) ? my_data -> GetPid () : 0;
  return pid;
}


//-------------------------------------------------------------------
// Returns the TIPatternID for the pattern which contains this label
//-------------------------------------------------------------------
int EV_Plid::
TIPid () const
{
    EV_PatternLabelData *my_data = GetPLData ();
    int tipid = (my_data != NULL) ? my_data -> GetTIPatternID () : 0;
    return tipid;
}

//-------------------------------------------------------------------
// Adds the specified offset to the plid that is specified. This call
// changes the label location of for the specified plid.
//-------------------------------------------------------------------
void EV_Plid::
AddScalar (EV_Plid & label, int offset) const
{
  EV_PatternLabelData *my_data    = GetPLData ();
  EV_PatternLabelData *label_data = label.GetPLData ();
  if (my_data == NULL || label_data == NULL) return;
  
  *my_data = *label_data;

  // Copy the contents of 'label' into the
  // PatternLabelData object referenced by this.
  my_data->AddOffset (offset);
}

void EV_Plid::
SubtractScalar (EV_Plid & label, int offset) const
{
    AddScalar (label, -offset);
}

//-------------------------------------------------------------------
// Subtracts the specified offset to the plid that is specified. This call
// changes the label location of for the specified plid.
//-------------------------------------------------------------------
int EV_Plid::
SubtractLabel (EV_Plid & label) const
{
    EV_PatternLabelData *mydata	 = GetPLData();
    EV_PatternLabelData *newdata = label.GetPLData();
    if (mydata == NULL || newdata == NULL) return -1;

    int result			 = mydata->SubtractLabel(*newdata);
    return result;
}

//-------------------------------------------------------------------
// set the domainid for local labels (do not use, only used by Label 
// Expr exlookup method);
//-------------------------------------------------------------------
void EV_Plid::
SetDomainId(int segid)
{
    EV_PatternLabelData* data = GetPLData();
    if (data != NULL)
	data->SetDomainId(segid);
}

//-------------------------------------------------------------------
// Dumps the contents of the plid object
//-------------------------------------------------------------------
void EV_Plid::
DebugDump (FILE * fout, int indent) const
{
    fprintf (fout, "DebugDump of EV_Plid=%d\n", pat_index);
    if (Valid ())
    {
	EV_PatternLabelData *data = GetPLData ();
	if (data != NULL)
	    data -> DebugDump (fout, indent + 1);
    }
}





//==========================================================================
// EV_PatternLabelData
//
// Defines information about a particular pattern label. PatternLabel
// expressions yield a index (the Plid) which is an index into
// EV_TestProg::PatternLabelList which is a shmptr to this class. 
//==========================================================================


//-------------------------------------------------------------------
// Constructor, create an empty PatternLabelData object
//-------------------------------------------------------------------
EV_PatternLabelData::
EV_PatternLabelData ()
  : BaseSharedObject (),
    This_Plid(AllocatePatternLabelIndex(*this)),
    TIPatternPtr(),
    LabelId(-1),
    DomainId(-1),
    Offset(0)
{
}

//-------------------------------------------------------------------
// Constructor, create PatternLabelData object
//-------------------------------------------------------------------
EV_PatternLabelData::
EV_PatternLabelData(BaseSymbol* pattern, int labelid)
  : BaseSharedObject(),
    This_Plid(AllocatePatternLabelIndex(*this)),
    TIPatternPtr(pattern),
    LabelId(labelid),
    DomainId(-1),
    Offset(0)
{
}  

//-------------------------------------------------------------------
// Destructor
//-------------------------------------------------------------------
EV_PatternLabelData::
~EV_PatternLabelData ()
{
    TIPatternPtr.SetNull(); 
    DeallocatePatternLabelIndex (This_Plid);
    This_Plid = EV_Plid::NULL_PLID; 
}


//-------------------------------------------------------------------
// Returns a pointer to the PatternLV object that contains this label.
//-------------------------------------------------------------------
PatternLV* EV_PatternLabelData::
GetParentPatternLV() const
{
  EVO_TIPattern *tipat = GetPattern ();
  if (tipat == NULL) return NULL;
  PatternLV* patlv =  NULL;

  int domain_index = tipat->GetDomainIndex(DomainId);
  if (domain_index == -1) 
      domain_index = 0;
  
  // Currently on X Series has MSDI patterns and the pattern ev_plids only contain
  // generic pattern locations. The offsets are in terms of the generic patterns.
  patlv = tipat->GetGenericPatternLVI(domain_index);
  return patlv;
}


//-------------------------------------------------------------------
// Copy contents of other object into this object.
//-------------------------------------------------------------------
EV_PatternLabelData & EV_PatternLabelData::
operator=(const EV_PatternLabelData & other)
{
    LabelId = other.LabelId;
    TIPatternPtr  = other.TIPatternPtr;
    DomainId = other.DomainId;
    Offset = other.Offset;
    return (*this);
}

//-------------------------------------------------------------------
// Returns TRUE is the specified label is the same as this label (the 
// labels are in the same pattern at the same location and domain).
//-------------------------------------------------------------------
boolean EV_PatternLabelData::
operator==(const EV_PatternLabelData & other) const
{
  int phase = 0;
  if ((GetOffset (phase, EVL_UseAsStart) == other.GetOffset(phase, EVL_UseAsStart)) &&
      (GetPattern () == other.GetPattern ()) && DomainId == other.DomainId)
    return TRUE;
  else
    return FALSE;
}

//-------------------------------------------------------------------
// Returns TRUE if the labels are not the same (pattern is different,
// or location is differnt, or domain is differnt).
//-------------------------------------------------------------------
boolean EV_PatternLabelData::
operator != (const EV_PatternLabelData & other) const
{
  return (*this == other) ? FALSE : TRUE;
}

//-------------------------------------------------------------------
// Returns TRUE if the labels are not the same (pattern is different,
// or location is differnt, or domain is differnt).
//-------------------------------------------------------------------
boolean EV_PatternLabelData::
operator >= (const EV_PatternLabelData & other) const
{
  int phase = 0;
  if ((GetOffset(phase, EVL_UseAsStart) >= other.GetOffset(phase, EVL_UseAsStart)) &&
      (GetPattern () == other.GetPattern ()) && DomainId == other.DomainId)
    return TRUE;
  else
    return FALSE;
}

//-------------------------------------------------------------------
// Returns TRUE is the location of specified label greater than the 
// location of this label (must be in the same pattern, and domain).
//-------------------------------------------------------------------
boolean EV_PatternLabelData::
operator > (const EV_PatternLabelData & other) const
{
  int phase = 0;
  if ((GetOffset(phase, EVL_UseAsStart) > other.GetOffset(phase, EVL_UseAsStart)) &&
      (GetPattern () == other.GetPattern ()) && DomainId == other.DomainId)
    return TRUE;
  else
    return FALSE;
}

//-------------------------------------------------------------------
// Returns TRUE is the location of specified label is the same or 
// less than the location of this label (must be in the same
// pattern, and domain).
//-------------------------------------------------------------------
boolean EV_PatternLabelData::
operator <= (const EV_PatternLabelData & other) const
{
  int phase = 0;
  if ((GetOffset(phase, EVL_UseAsStart) <= other.GetOffset(phase, EVL_UseAsStart)) &&
      (GetPattern () == other.GetPattern ()) && DomainId == other.DomainId)
    return TRUE;
  else
    return FALSE;
}

//-------------------------------------------------------------------
// Returns TRUE is the location of specified label less than the 
// location of this label (must be in the same pattern, and domain).
//-------------------------------------------------------------------
boolean EV_PatternLabelData::
operator < (const EV_PatternLabelData & other) const
{
  int phase = 0;
  if ((GetOffset(phase, EVL_UseAsStart) < other.GetOffset(phase, EVL_UseAsStart)) &&
	(GetPattern () == other.GetPattern ()) && DomainId == other.DomainId)
    return TRUE;
    else
	return FALSE;
}


//-------------------------------------------------------------------
// subtract label from *this - return number of vectors. Does not
// modify the contents of this label.
//-------------------------------------------------------------------
int EV_PatternLabelData::
SubtractLabel (const EV_PatternLabelData& data) const
{
  int phase = 0;
  int rval =  data.GetOffset(phase, EVL_UseAsStart) - GetOffset(phase, EVL_UseAsStart);
  return rval;
}

//-------------------------------------------------------------------
// Return the name of the TIPattern object that contains this label
//-------------------------------------------------------------------
const char* EV_PatternLabelData::
GetPatternName () const
{
  const char* rval   = NULL; 
  EVO_TIPattern* pattern = GetPattern();
  if (pattern != NULL)
    rval =  pattern->GetName();
  return rval;
}

//-------------------------------------------------------------------
// Returns the Name of the Label that this data points to
//-------------------------------------------------------------------
const char* EV_PatternLabelData::
GetLabelName () const
{
  const char* label_name   = NULL;
  PatternLV* patlv = GetParentPatternLV();
  if (patlv != NULL)
    {
      TSLabelData& ts_labels = patlv->GetLabelTable();
      label_name = ts_labels.GetLabelName(LabelId);
    }

  return label_name;
} 

//-------------------------------------------------------------------
// Returns the PatternId for the pattern which contains this label
//-------------------------------------------------------------------
int EV_PatternLabelData::
GetPid () const
{
  int pid = 0;
  return pid;
}



//-------------------------------------------------------------------
// Returns the TIPatternID for the pattern which contains this label
//-------------------------------------------------------------------
int EV_PatternLabelData::
GetTIPatternID () const
{
    int tipid = 0;
    EVO_TIPattern *Pat = GetPattern ();
    if (Pat != NULL) {
	tipid = Pat->GetTIPatternID();
    }
    return tipid;
}

//-------------------------------------------------------------------
// Returns location of the label plus the speicified offset. This does
// not changed the contents of the plid. The location that is returned
// is in terms of the tester location.  If use_to_check_label is TRUE
// the phase of non SVM patterns will be modified to be in terms to 
// the number of user cycles per tester vector (ie., for an evX6 pattern
// the phase will be 0..5, and -1).  If the label is not valid -1 will
// be returned.
//-------------------------------------------------------------------
int EV_PatternLabelData::
AddVectorOffset(int offset, 
		int& phase, 
		EVL_PatLabelUsage mode, 
		int use_to_check_label) const
{
  PatternLV* patlv = GetParentPatternLV();
  if (patlv == NULL) return -1;

  //EV_PatternType pattype = patlv->GetPatternType();
  TSLabelData& ts_labels = patlv->GetLabelTable();
  phase = 0;
  int vector_loc = 0;

  // This pattern is a SVM pattern, the label location will be the location of the
  // label in the source pattern, unless it is a scan pattern. If it is a scan pattern
  // convert the label to be the tester vector location.
  int tester_view = FALSE;
  if (patlv->IsScanPattern())
    tester_view = TRUE;
  
  vector_loc = ts_labels.GetLabelLoc(LabelId, phase, tester_view, mode, use_to_check_label);
  vector_loc += offset;
  return vector_loc;
}

//-------------------------------------------------------------------
// Returns the number of vectors between start of the pattern this
// label is in, and this label.  If use_to_check_label is TRUE
// the phase of non SVM patterns will be modified to be in terms to 
// the number of user cycles per tester vector (ie., for an evX6 pattern
// the phase will be 0..5, and -1).
//-------------------------------------------------------------------
int EV_PatternLabelData::
GetOffset (int& phase, EVL_PatLabelUsage mode, int use_to_check_label) const
{
  return AddVectorOffset(Offset, phase, mode, use_to_check_label);
}


//-------------------------------------------------------------------
// Returns the number of vectors between start of the pattern this
// label is in. The number returned is in terms of the source pattern.
//-------------------------------------------------------------------
int EV_PatternLabelData::
GetSrcOffset (EVL_PatLabelUsage mode)
{
  PatternLV* patlv = GetParentPatternLV();
  if (patlv == NULL) return -1;
  
  TSLabelData& ts_labels = patlv->GetLabelTable();
  int phase = 0;
  int vector_loc = ts_labels.GetLabelLoc(LabelId, phase, FALSE, mode);
  vector_loc += Offset;
  return vector_loc;
}


//-------------------------------------------------------------------
// Returns the Number of cycles between start of the pattern this
// label is in, and this label.  
//-------------------------------------------------------------------
int EV_PatternLabelData::
GetCycles (EVL_PatLabelUsage mode) const
{
  PatternLV* patlv = GetParentPatternLV();
  if (patlv == NULL) return 0;

  TSLabelData& ts_labels = patlv->GetLabelTable();
  int cycles = ts_labels.GetLabelCount(LabelId, mode);

  return cycles;
}

//-------------------------------------------------------------------
// Returns the repeat count associated with vector at this labels 
// location (1 if no RPT).
//-------------------------------------------------------------------
int EV_PatternLabelData::
GetRptCount () const
{
    return GetCycles(EVL_UseAsStop) - GetCycles(EVL_UseAsStart);
} // end GetRptCount ...




//-------------------------------------------------------------------
// Returns the status flags for this label
//-------------------------------------------------------------------
EVL_PatternLabelStatus EV_PatternLabelData::
GetStatus () const
{
  EVO_TIPattern *tipat = GetPattern ();
  PatternLV* patlv = GetParentPatternLV();
  if (patlv == NULL) return EVL_Invalid;

  TSLabelData& ts_labels = patlv->GetLabelTable();
  int lstats = ts_labels.GetLabelStatus(LabelId);
  if (lstats != EVL_Invalid)
    {

      // Check to see if the label location moved from the begining or end of a tester
      // vector.
      int phase = 0;
      int start_label_loc = GetOffset(phase, EVL_UseAsStart, TRUE);
      if (phase != 0)
	lstats |= EVL_StartAddrChange;
      
      int end_label_loc = GetOffset(phase, EVL_UseAsStop, TRUE);
      if (phase != -1)
	lstats |= EVL_EndAddrChange;


      // check to see if this is the last label in the pattern
      PatternLV *SourceLV = patlv;
	  
      int src_vec_num = SourceLV -> NumVectors () - 1;
      if (end_label_loc == src_vec_num) 
	lstats |= EVL_LastInPattern;
      
    
    }

  return (EVL_PatternLabelStatus)lstats;
}


//-------------------------------------------------------------------
// Returns True if the lable is a GlobalLabel in the sepecified
// DomainGroup
//-------------------------------------------------------------------
bool EV_PatternLabelData::
IsGlobalLabel(int domain_group_index)
{
  EVO_TIPattern *tipat = GetPattern ();
  if (tipat == NULL) return false;
  GenericLabelData* labelData = tipat->GetLabelTable();
  if (labelData == NULL) return false;


  return labelData->IsGlobalLabel(LabelId, domain_group_index);
}


//-------------------------------------------------------------------
// Dumps the contents of this object.
//-------------------------------------------------------------------
void EV_PatternLabelData::
DebugDump (FILE * fout, int indent) const
{
  EVO_TIPattern *tipat = GetPattern ();
    EV_PatternLabelData* NonConst_This = (EV_PatternLabelData *)this;
    fprintf (fout,
	     "%sDebugDump of EV_PatternLabelData: %s\n",
	     EV_NS(Indent (indent)), Id());
    fprintf (fout,
	     "%sThis_Plid = %d, LabelId = %d\n",
	     EV_NS(Indent(indent+1)), (int)This_Plid, LabelId);
    fprintf (fout,
             "%sTIPattern = %s\n",
             EV_NS(Indent(indent+1)),
             EV_NS(tipat->GetName()));

    int lstats = GetStatus();
    fprintf (fout,
	     "%sStatus = %s\n",
	     EV_NS(Indent(indent+1)),
	     EV_NS(PlidStatusDebugPrint(lstats)));
}
/***************************************************************************************************/

EV_PlidArray::EV_PlidArray(const ev_ShmDebugInfo &debugInfo, int step_size , int start_size )
      : IntArray(debugInfo, -1,step_size,start_size)
    {
        EV_ASSERT0(sizeof(EV_Plid) == sizeof(int),
                   "Can't use IntArray for EV_Plid, they have different sizes");
    }

/***************************************************************************************************/
















