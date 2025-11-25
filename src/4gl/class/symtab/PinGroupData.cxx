
//
//	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.
//
//	History:
//		<Short entry for each revision, initials, date and
//              nature of change>
//	   3/30/93   vas   Added element TPAsForPins to track
//                         TPAs for pin groups
//	   8/6/93    vas   Revised ev_PG_GetTPAs to return
//                         ALL_TPAS for an invalid pgid
//	   3/18/94   vas   Corrected error in ev_PG_GetTPAs
//	   3/28/94   vas   Revised ev_PG_GetTPAs to handle tester
//                         channel parameter
//	   3/31/94   vas   Moved ev_PG_GetTPAs to rtls_support.cxx
//	   4/4/94    vas   Modified AddPin and DelPin for pin
//                         group TPA tracking
//	  10/19/95   vas   Updated AddPin and DelPin for multi-site pin group TPA tracking
//	  11/11/95   vas   Correct error in AddPin and DelPin for multi-site pin group TPA tracking
//	  11/28/95   vas   Deleted code in AddPin and DelPin for multi-site pin group TPA tracking
//	  12/01/95   vas   Restored code in AddPin and DelPin for multi-site pin group TPA tracking
//        10/25/99    JT   Add ev_PG_GetPinFullName(int pgid) to return the pin
//                         name with the .ConnectionName.  Modify the
//                         ev_PG_GetPinName(int pgid) to return the pin name only.
//        10/27/99    JT   Add ev_PG_GetDigitalConnection(int pgid) and
//                         ev_PG_GetDigitalConnectioPgid(int pgid) to return
//                         either the full name or the pgid of the pin that has
//                         only the digital pin connection on the loaded sites.
//      
//

#include <memory.h>
#include <TestProg.hxx>
#include <Device.hxx>

inline void evSetUTLStatus(int pgid, int flags)
{
    if ((pgid >= EV_GROUP_START) && (pgid < EV_GROUP_END)) {
    	int &flag = EV_CURTP -> GetGroupFlags()[pgid - EV_GROUP_START];
	if (flags & EVP_UTL_Allocated) {
	    if ((flag & EVP_UTL_CheckState) == EVP_UTL_CheckState)
	    	flag = ((flag | flags) & EVP_UTL_StateFlags) | EVP_UTL_Allocated | EVP_UTL_Recreated;
	    else if (flag & EVP_UTL_Deallocated)
		flag = ((flag | flags) & EVP_UTL_StateFlags) | EVP_UTL_Allocated;
	    else
		flags |= flags;
	}
	else
	    flag |= flags;
    }
}

EV_PinGroupData::
EV_PinGroupData (int pgid, EVO_PinGroupExpr * expr)
  : BaseSharedObject (),
    PinExpr (),
    Pin (BASE_SHARED_SHMINFO, TR_NULL_PIN, 32, 32),
    BitArray (),
    PGID(pgid),
    SentToHardware(0),
    TransCount (1),
    NumberOfPins(0),
    TPAsForPins((ev_tpa_num)TPA_0),
    TPAsPerSite((int)TPA_0),
    UsageCount(0)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    EV_ASSERT1(pgid >= 0,  "Illegal Pgid: %d, must be >= 0", pgid);

    const int flag = EV_CURTP -> GetGroupFlags()[PGID - EV_GROUP_START];
    int &count = EV_CURTP -> GetGroupTransactionCount()[PGID - EV_GROUP_START];
    if (flag & EVP_UTL_Deallocated == EVP_UTL_Deallocated)
        ++count;

    if (expr != NULL) {
	PinExpr = * expr;
	BitArray.SetFlags (EVP_PG_ExprDef);
    	evSetUTLStatus(PGID, EVP_UTL_Allocated | EVP_UTL_Dirty | EVP_UTL_ExprBased);
    }
    else
    	evSetUTLStatus(PGID, EVP_UTL_Allocated | EVP_UTL_Dirty);

    for (int ii = 0; ii < ev_max_tpa; ii++)
	PinsPerTPA[ii] = 0;
    BitArray.SetFlags (EVP_PG_PinAttrDirty);
}

EV_PinGroupData::
~EV_PinGroupData ()
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    int &count = EV_CURTP -> GetGroupTransactionCount()[PGID - EV_GROUP_START];
    ++count;

    evSetUTLStatus(PGID, EVP_UTL_Deallocated);
}

void EV_PinGroupData::
AddPin (int pin)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    TR_DEBUG3 (DEVICE_SUPPORT, BIT_0, FALSE,
	       "ENTER EV_PInGroupData::AddPin(pin = %d), this = %x,%s",
	       pin, this, to_cmd_line ());

    if (IS_PIN (pin))
    {
	Pin[NumberOfPins] = pin;
	NumberOfPins++;
	BitArray.AddPin (pin);
    	evSetUTLStatus(PGID, EVP_UTL_Dirty);
    }

    if (SentToHardware)
	TransCount++;
    SentToHardware = 0;
    BitArray.SetFlags (EVP_PG_PinAttrDirty);
    TR_DEBUG2 (DEVICE_SUPPORT, BIT_0, FALSE, "EXIT  EV_PinGroupData::AddPin(), this = %x,%s", this, to_cmd_line ());
}

void EV_PinGroupData::
DelPin (int index)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    tr_assert (index >= 0);
    int size = NumOfPins ();
    if (index < size)
    {
	int pin = Pin[index];
	Pin.Squeeze (index);
	NumberOfPins--;
	BitArray.RemovePin (pin);
    	evSetUTLStatus(PGID, EVP_UTL_Dirty);
    }
    
    if (SentToHardware)
	TransCount++;
    SentToHardware = 0;
    BitArray.SetFlags (EVP_PG_PinAttrDirty);
}

int EV_PinGroupData::
GetPin (int index)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    tr_assert (index >= 0);
    return Pin[index];
}

int EV_PinGroupData::
NumOfPins ()
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    return NumberOfPins;
}


void EV_PinGroupData::
Clear ()
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    int size = Pin.GetSize ();
    for (int ii = 0; ii < size; ii++)
	Pin[ii] = TR_NULL_PIN;
    NumberOfPins = 0;
    evSetUTLStatus(PGID, EVP_UTL_Dirty);

    if (SentToHardware)
	TransCount++;
    SentToHardware = 0;
    BitArray.SetFlags (EVP_PG_PinAttrDirty);
    BitArray.Zap ();
}

EVO_PinGroupExpr *EV_PinGroupData::
GetExprPtr ()
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    return  PinExpr.dref ();
}

const EVO_PinGroupExpr *EV_PinGroupData::
GetExprPtr() const
{
			// read only, don't put sem check on this!
    return PinExpr.dref();
}

void EV_PinGroupData::
SetStatus(boolean status) 
{ 
    if ((status == FALSE) && SentToHardware)
	TransCount++;

    // SentToHardware changed to bitwise flag. bit 0 is for legacy mode. 
    // bit 1 - 31 for Infastrusture ID status
    if (status == FALSE) {
	BitArray.SetFlags (EVP_PG_PinAttrDirty);
        SentToHardware = 0;
    }
    else {
        SentToHardware |= 0x00000001;
    }
}
 
void EV_PinGroupData::
SetStatus(boolean status, unsigned int IFID)
{
    if ((status == FALSE) && SentToHardware & IFID)
        TransCount++;

    if (status == FALSE) {
        BitArray.SetFlags (EVP_PG_PinAttrDirty);   
        SentToHardware &= ~IFID;
    }
    else {
        SentToHardware |= IFID;
    }
}

boolean EV_PinGroupData::
GetStatus()
{
  return (SentToHardware & 0x00000001? TRUE:FALSE);
}

boolean EV_PinGroupData::
GetStatus(unsigned int IFID)
{
  return (SentToHardware &IFID ? TRUE: FALSE);
}



/* ***************************************************************************** */
/* ***************************************************************************** */
/* EVP_PinGroupBitArray */
/* ***************************************************************************** */
/* ***************************************************************************** */

EVP_PinGroupBitArray::
EVP_PinGroupBitArray ()
   : Array( BASE_SHMINFO ), Size (0), MaxPin (-1), Flags (EVP_PG_NoFlags)
{
}

/* ***************************************************************************** */

EVP_PinGroupBitArray::
EVP_PinGroupBitArray (const EVP_PinGroupBitArray &other)
   : Array( BASE_SHMINFO), 
     Size (),
    MaxPin (other.MaxPin),
    Flags (other.Flags)
{
   *this = other;
}

/* ***************************************************************************** */

EVP_PinGroupBitArray::
~EVP_PinGroupBitArray ()
{
    if (Size > 0)
    {
       // the array destructor will free it for us now
	Size = 0;
	MaxPin = -1;
    }
}

/* ***************************************************************************** */

EVP_PinGroupBitArray &EVP_PinGroupBitArray::
operator = (const EVP_PinGroupBitArray &other)
{
    Realloc (other.Size);
    if (other.Size > 0)
    {
	const unsigned32 *other_arr = other.GetArray ();
	unsigned32 *arr = GetArray ();
	tr_assert ((other_arr != NULL) && (arr != NULL));
	memcpy ((char *)arr, (char *)other_arr,
		other.Size * sizeof (unsigned32));
    }
    if (Size > other.Size)
    {
	unsigned32 *arr = GetArray ();
	tr_assert (arr != NULL);
	memset ((char *)&arr[other.Size], char (0),
		(Size - other.Size) * sizeof (unsigned32));
    }
    MaxPin = other.MaxPin;
    return *this;
}

/* ***************************************************************************** */

int EVP_PinGroupBitArray::
operator == (const EVP_PinGroupBitArray &other) const
{
    if ((MaxPin != other.MaxPin) || (Size < 1))
    {
	if (Size < 1)
	{
	    EV_WARNING0(0, "No pin exist in pin group");
	}
	return FALSE;
    }
    int NumWords = (MaxPin + EVP_PinBitsPerWord) / EVP_PinBitsPerWord;
    const unsigned32 *other_arr = other.GetArray ();
    const unsigned32 *arr = GetArray ();
    tr_assert ((other_arr != NULL) && (arr != NULL));
    return (memcmp (arr, other_arr, NumWords* sizeof (unsigned32)) == 0);
}

/* ***************************************************************************** */

int EVP_PinGroupBitArray::
operator != (const EVP_PinGroupBitArray &other) const
{
    return !operator == (other);
}

/* ***************************************************************************** */

boolean EVP_PinGroupBitArray::
PinUsed (int pin) const
{
    if ((pin < 0) || (pin > MaxPin))
	return FALSE;
    const unsigned32 *arr = GetArray ();
    if (arr[pin / EVP_PinBitsPerWord] & (1 << (pin % EVP_PinBitsPerWord)))
	return TRUE;
    return FALSE;
}

/* ***************************************************************************** */

void EVP_PinGroupBitArray::
AddPin (int pin)
{
    if (IS_PIN (pin))
    {
    	int WordNum = pin / EVP_PinBitsPerWord;
	Realloc (WordNum + 1);
	unsigned32 *arr = GetArray ();
	arr[WordNum] |= (1 << (pin % EVP_PinBitsPerWord));
	if (pin > MaxPin) MaxPin = pin;
    }
}

/* ***************************************************************************** */

unsigned32 *EVP_PinGroupBitArray::
GetArray ()
{
    return Array.GetArray();
}

/* ***************************************************************************** */

const unsigned32 *EVP_PinGroupBitArray::
GetArray () const
{
   EVP_PinGroupBitArray* nc_this = (EVP_PinGroupBitArray*)this;
    return nc_this->Array.GetArray();
}

/* ***************************************************************************** */

void EVP_PinGroupBitArray::
RemovePin (int pin)
{
    if ((pin <= MaxPin) && IS_PIN (pin))
    {
    	int WordNum = pin / EVP_PinBitsPerWord;
	unsigned32 *arr = GetArray ();
	arr[WordNum] &= ~(1 << (pin % EVP_PinBitsPerWord));
	if (pin == MaxPin) CalcMaxPin ();
    }
}

/* ***************************************************************************** */

void EVP_PinGroupBitArray::
RemoveArray (const EVP_PinGroupBitArray &other)
{
    if ((Size > 0) && (other.Size > 0))
    {
	const unsigned32 *other_arr = other.GetArray ();
	unsigned32 *arr = GetArray ();
	tr_assert ((other_arr != NULL) && (arr != NULL));
	int Smallest = (Size < other.Size) ? Size : other.Size;
	for (int word = 0; word < Smallest; word++)
	    arr[word] &= ~other_arr[word];
	CalcMaxPin ();
    }
}

/* ***************************************************************************** */

void EVP_PinGroupBitArray::
Zap ()
{
    MaxPin = -1;
    if (Size > 0)
    {
    	unsigned32 *arr = GetArray ();
    	tr_assert (arr != NULL);
    	memset ((char *)arr, char (0), Size * sizeof (unsigned32));
    }
}

/* ***************************************************************************** */

void EVP_PinGroupBitArray::
Realloc (int NumWords)
{
    if (NumWords > Size) {
       Array.PreSize( NumWords * sizeof( unsigned32 ));
       Size = NumWords;
    }
}

/* ***************************************************************************** */

void EVP_PinGroupBitArray::
CalcMaxPin ()
{
    MaxPin = -1;
    unsigned32 *arr = GetArray ();
    for (int word = (Size - 1); word >= 0; word--)
    {
	if (arr[word] != 0)
	{
	    for (int bit = (EVP_PinBitsPerWord - 1); bit >= 0; bit--)
	    {
		if (arr[word] & (1 << bit))
		{
		    MaxPin = (word * EVP_PinBitsPerWord) + bit;
		    return;
		}
	    }
	}
    }
}

/* ***************************************************************************** */

int EVP_PinGroupBitArray::
NumBitsSet (unsigned32 input_data)
{
    int num_bits = 0;
    while (input_data != 0) {
	if (input_data & 0x1) {
	    num_bits++;
	}
	input_data >>= 1;	// Shift input data right by 1 bit
    }
    return (num_bits);
}

/* ***************************************************************************** */

int EVP_PinGroupBitArray::
GetNumPins () const
{
    int num_pins = 0;
    int num_words = GetSize ();
    const unsigned32 *data = GetArray ();
    for (int ii = 0; ii < num_words; ii++) {
	num_pins += EVP_PinGroupBitArray::NumBitsSet (data[ii]);
    }
    return (num_pins);
}

/* ***************************************************************************** */

EVP_compare_states EVP_PinGroupBitArray::
CompareGroups (const EVP_PinGroupBitArray &Other, int &NumIntersectionPins, int &NumMorePinsInOther, int &NumLessPinsInOther) const
{
    EVP_compare_states status = EVP_NoCompareDone;
    NumIntersectionPins = NumMorePinsInOther = NumLessPinsInOther = 0;
    const unsigned32 *Ref = GetArray ();
    const unsigned32 *Cmp = Other.GetArray ();
    int CompSize = (Other.Size < Size) ? Other.Size : Size;
    if (CompSize < Other.Size) status = EVP_compare_states (status | EVP_CmpHasOthers);
    if (CompSize < Size)       status = EVP_compare_states (status | EVP_RefHasOthers);
    int ii = 0;
    for (ii = 0; ii < CompSize; ii++) {
      	unsigned32 intersect = Ref[ii] & Cmp[ii];
	unsigned32 more_pins_bit_mask = 0, less_pins_bit_mask = 0;
      	if (intersect) {
	    status = EVP_compare_states (status | EVP_RefHasEquals);
	    NumIntersectionPins += EVP_PinGroupBitArray::NumBitsSet (intersect);
	}
      	if (less_pins_bit_mask = (Ref[ii] & ~intersect)) {
	    status = EVP_compare_states (status | EVP_RefHasOthers);
	    NumLessPinsInOther += EVP_PinGroupBitArray::NumBitsSet (less_pins_bit_mask);
	}
      	if (more_pins_bit_mask = (Cmp[ii] & ~intersect)) {
	    status = EVP_compare_states (status | EVP_CmpHasOthers);
	    NumMorePinsInOther += EVP_PinGroupBitArray::NumBitsSet (more_pins_bit_mask);
	}
    }
    if (CompSize < Other.Size) {
	for (ii = CompSize; ii < Other.Size; ii++) {
	    NumMorePinsInOther += EVP_PinGroupBitArray::NumBitsSet (Cmp[ii]);
	}
    }
    if (CompSize < Size) {
	for (ii = CompSize; ii < Size; ii++) {
	    NumLessPinsInOther += EVP_PinGroupBitArray::NumBitsSet (Ref[ii]);
	}
    }
    return status;
}

/* ***************************************************************************** */

void EVP_PinGroupBitArray::
DebugDump (FILE *fout, int indent) const
{
    fprintf (fout, "%sDebugDump of EVP_PinGroupBitArray (this = %p) :\n", EV_NS(ev_Indent (indent)), this);
    fprintf (fout, "%sNumPins = %d, MaxPin = %d, Size = %d, Flags = 0x%02x\n", EV_NS(ev_Indent (indent + 1)), GetNumPins (), MaxPin, Size, Flags);
    fprintf (fout, "%sPins : ", EV_NS(ev_Indent (indent + 1)));
    const unsigned32 *arr = GetArray ();
    for (int word = 0; word < Size; word++) {
	unsigned32 data_word = arr[word];
	int bit_position = 0;
	while (data_word != 0) {
	    if (data_word & 0x1) {
		fprintf (fout, "%d, ", ((word * EVP_PinBitsPerWord) + bit_position));
	    }
	    data_word >>= 1;
	    bit_position++;
	}
    }
    fprintf (fout, "\n");
}

/* ***************************************************************************** */
/* ***************************************************************************** */

EV_PinGroupData *
ev_PG_Get_Group_Data (int pgid)
{
    EV_PinGroupData* rval = NULL; 
    if (IS_PGID(pgid))
    {
	tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);
	
	TR_DEBUG1 (DEVICE_SUPPORT, BIT_0, FALSE,
		   "ENTER ev_PG_Get_Group_Data(pgid = %d)",
		   pgid);
	
	rval = EV_CURTP->GroupList[pgid].dref ();
	
	TR_DEBUG1 (DEVICE_SUPPORT, BIT_0, FALSE,
		   "EXIT ev_PG_Get_Group_Data(), returning %x",
		   rval);
    }
    return rval;
}

const EV_PinGroupData *
ev_PG_Get_Group_Data_Safe (int pgid)
{   
			// this is for read only access, sem not needed
    if (IS_PGID(pgid))
	return EV_CURTP->GroupList[pgid].dref ();
    return NULL;
}

int 
ev_PG_Allocate (const ev_ShmDebugInfo &debugInfo, EVO_PinGroupExpr * expr)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    TR_DEBUG1 (DEVICE_SUPPORT, BIT_0, FALSE,
	       "ENTER ev_PG_Allocate(expr = %x)",
	       expr);
    boolean done = FALSE;

    int where = EV_CURTP->FreeGroup.Pop ();
    if (where == INT_MIN)
	where = (EV_CURTP->GroupList.LargestDefined() + 1) + EV_GROUP_START;

    EV_ASSERT1(IS_PGID (where), "Test program has used up all the allocated pin group "
               "identifiers (maximum available PGIDs is %d). This is usually due to "
               "excessive use of pin group expressions. It is recommended that highly "
               "redundant pin group usage is transferred to a pin group object "
               "(defined in the PackageTool). Program load or execution cannot proceed "
               "until the issue is corrected.\n", EV_GROUP_END - EV_GROUP_START);

    EV_PinGroupData *data = new(debugInfo) EV_PinGroupData (where, expr);
    EV_CURTP->GroupList[where] = *data;

    TR_DEBUG1 (DEVICE_SUPPORT, BIT_0, FALSE,
	       "EXIT  ev_PG_Allocate(): returning %d",
	       where);
    return where;
}

#ifdef PHASE_EXEC_LIB
extern bool ProgramIsUnloading(); // declared in /vobs/src/phase_exec_lib/exec/ghost/Ghost.cpp
#endif

void 
ev_PG_Deallocate (int old_id)
{

    TR_DEBUG1 (DEVICE_SUPPORT, BIT_0, FALSE,
	       "ENTER ev_PG_Deallocate(old_id = %d)",
	       old_id);

    //
    // This gets called from the utl_PINML destructor which can be called at times
    // when we do not have the semaphore, such as program unload or during restart_tester.
    // So, if we don't have the semaphore, just skip the PGID deallocate. This does 
    // raise the possibility that someday there will be a bug where this code will be called
    // when we DO care about deallocating the pgid and an error message would have been
    // nice. Hopefully anyone investigating such a bug will read this comment.
    if (SharedMemory::Locked())
    {
	if (IS_PGID(old_id))
	{
	    TR_DEBUG1 (DEVICE_SUPPORT, BIT_1, FALSE, "deallocating %d", old_id);
	    EV_PinGroupData *data = EV_CURTP->GroupList[old_id].dref ();
	    // Do not destuct Transient Pgids, as they are cached by TestProg
	    if ((data != NULL) && ((data -> GetFlags () & EVP_PG_Transient) == 0))
	    {
		delete data;
		EV_CURTP->GroupList[old_id].SetNull(); 
		EV_CURTP->FreeGroup.Push (old_id);
	    }
	}
    }
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_0, FALSE, "EXIT  ev_PG_Deallocate()");
}

int 
ev_PG_Union (int result_id, int first_id, int second_id)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    TR_DEBUG3 (DEVICE_SUPPORT, BIT_0, FALSE,
	       "ENTER ev_PG_Union"
	       "(result_id = %d, first_id = %d, second_id = %d)",
	       result_id, first_id, second_id);

    int rval = TR_NULL_GROUP;
    if (IS_PGID (result_id))
    {
	EV_PinGroupData *result = ev_PG_Get_Group_Data (result_id);
	result->Clear ();
	result->SetStatus (FALSE);

	if (IS_PGID (first_id))
	{
	    TR_DEBUG0 (DEVICE_SUPPORT, BIT_1, FALSE,
		       "Marking first group for union, and adding to result");
	    EV_PinGroupData *first = ev_PG_Get_Group_Data (first_id);
	    int *first_arr = first->GetPinArray ();
	    int size = first->NumOfPins ();
	    result->PreSize (size - 1);

	    for (int ii = 0; ii < size; ii++)
	    {
		if (IS_PIN (first_arr[ii]))
		    result->AddPin (first_arr[ii]);
	    }
	}
	else if (IS_PIN (first_id))
	{
	    TR_DEBUG2 (DEVICE_SUPPORT, BIT_1, FALSE,
		       "first_id %d is a pin, "
		       "so adding directly to result_id %d",
		       first_id, result_id);
	    result->AddPin (first_id);
	}

	ev_PG_Union_Equals (result_id, second_id);
	rval = result_id;
    }
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_0, FALSE, "EXIT ev_PG_Union()");
    return rval;
}

int 
ev_PG_Intersection (int result_id, int first_id, int second_id)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    TR_DEBUG3 (DEVICE_SUPPORT, BIT_0, FALSE,
	       "ENTER ev_PG_Intersection"
	       "(result_id = %d, first_id = %d, second_id = %d)",
	       result_id, first_id, second_id);

    int rval = TR_NULL_GROUP;
    if (IS_PGID (result_id))
    {
	EV_PinGroupData *result = ev_PG_Get_Group_Data (result_id);
	result->Clear ();
	result->SetStatus (FALSE);

	if (IS_PGID (second_id))
	{
	    EV_PinGroupData *second = ev_PG_Get_Group_Data (second_id);

	    if (IS_PGID (first_id))
	    {
	    	EV_PinGroupData *first = ev_PG_Get_Group_Data (first_id);
		int *pins = first->GetPinArray ();
		int num_first = first->NumOfPins ();
		for (int ii = 0; ii < num_first; ii++)
		{
		    if (second->PinUsed (pins[ii]))
			result->AddPin (pins[ii]);
		}
	    }
	    else if (second->PinUsed (first_id))
		result->AddPin (first_id);
	}
	else if (IS_PIN (second_id))
	{
	    if (IS_PGID (first_id))
	    {
		EV_PinGroupData *first = ev_PG_Get_Group_Data (first_id);
		if (first->PinUsed (second_id))
		    result->AddPin (second_id);
	    }
	    else if (second_id == first_id)
		result->AddPin (first_id);
	}

	rval = result_id;
    }
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_0, FALSE, "EXIT  ev_PG_Intersect()");
    return rval;
}

boolean
ev_PG_HasIntersection (int first_id, int second_id)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    TR_DEBUG2 (DEVICE_SUPPORT, BIT_0, FALSE,
	       "ENTER ev_PG_HasIntersection"
	       "(first_id = %d, second_id = %d)",
	       first_id, second_id);

    if (IS_PGID (second_id))
    {
	EV_PinGroupData *second = ev_PG_Get_Group_Data (second_id);

	if (IS_PGID (first_id))
	{
	    EV_PinGroupData *first = ev_PG_Get_Group_Data (first_id);
	    int *pins = first->GetPinArray ();
	    int num_first = first->NumOfPins ();
	    for (int ii = 0; ii < num_first; ii++)
	    {
		if (second->PinUsed (pins[ii]))
		    return TRUE;
	    }
	}
	else if (second->PinUsed (first_id))
	    return TRUE;
    }
    else if (IS_PIN (second_id))
    {
	if (IS_PGID (first_id))
	{
	    EV_PinGroupData *first = ev_PG_Get_Group_Data (first_id);
	    if (first->PinUsed (second_id))
		return TRUE;
	}
	else if (second_id == first_id)
	    return TRUE;
    }

    TR_DEBUG0 (DEVICE_SUPPORT, BIT_0, FALSE, "EXIT  ev_PG_HasIntersection()");
    return FALSE;
}

int 
ev_PG_Difference (int result_id, int first_id, int second_id)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    TR_DEBUG3 (DEVICE_SUPPORT, BIT_0, FALSE,
	       "ENTER ev_PG_Difference"
	       "(result_id = %d, first_id = %d, second_id = %d)",
	       result_id, first_id, second_id);

    int rval = TR_NULL_GROUP;
    if (IS_PGID (result_id))
    {
	EV_PinGroupData *result = ev_PG_Get_Group_Data (result_id);
	result->Clear ();
	result->SetStatus (FALSE);

	if (IS_PGID (first_id))
	{
	    EV_PinGroupData *first = ev_PG_Get_Group_Data (first_id);
	    int *pins = first->GetPinArray ();
	    int num_first = first->NumOfPins ();

	    if (IS_PGID (second_id))
	    {
		EV_PinGroupData *second = ev_PG_Get_Group_Data (second_id);
		for (int ii = 0; ii < num_first; ii++)
		    if (second->PinUsed (pins[ii]) == FALSE)
			result->AddPin (pins[ii]);
	    }
	    else
	    		// if second_id is not valid, result should still have
			// first's pins
	    {
		for (int ii = 0; ii < num_first; ii++)
		{
		    if (IS_PIN (pins[ii]) && (pins[ii] != second_id))
			result->AddPin (pins[ii]);
		}
	    }
	}
	else if (IS_PIN (first_id))
	{
	    if (IS_PGID (second_id))
	    {
		EV_PinGroupData *second = ev_PG_Get_Group_Data (second_id);
		if (second->PinUsed (first_id) == FALSE)
		    result->AddPin (first_id);
	    }
	    else if (first_id != second_id)
		result->AddPin (first_id);
	}

	rval = result_id;
    }
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_0, FALSE, "EXIT  ev_PG_Difference()");
    return rval;
}

//----------------------------------------------------------
// Determines whether the pin(s) of the the second pgid
// (which may represent a pin or pingroup) are both in
// compatible order with and are a subset of the pins of the
// first pgid. Returns true when in compatible order or
// false otherwise.
//----------------------------------------------------------
int 
ev_PG_Compatible_Order (int first_id, int second_id)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    TR_DEBUG2 (DEVICE_SUPPORT, BIT_0, FALSE,
	       "ENTER ev_PG_Compatible_Order"
	       "(first_id = %d, second_id = %d)",
	       first_id, second_id);
    boolean rval = TRUE;

    if (IS_PGID (first_id))
    {
        EV_PinGroupData *first = ev_PG_Get_Group_Data (first_id);
        int num_first = first->NumOfPins ();
        int *first_pins = first->GetPinArray ();

        if (IS_PGID (second_id))
        {
            EV_PinGroupData *second = ev_PG_Get_Group_Data (second_id);
            int num_second = second->NumOfPins ();
            int *second_pins = second->GetPinArray ();

            int fii = 0;
            int sii = 0;

            for (; fii < num_first; fii++)
            {
                if (second_pins[sii] == first_pins[fii])
                    break;  // Aligned of potential matching sections of first_pins and second_pins has been achieved
            }

            for (; (fii < num_first) && (sii < num_second); fii++, sii++)
            {
                if (second_pins[sii] != first_pins[fii])
                    break;  // The aligned sections do not match (second pins not in compatible order with first_pins)
            }

            if (sii != num_second)
                rval = FALSE;  // Aligned sections of first_pins and second_pins to not match, or second_pins is not a subset of first_pins
        }
        else if (IS_PIN(second_id))
            rval = first->PinUsed(second_id);
    }
    else if (IS_PIN (first_id) && (second_id != first_id))
        rval = FALSE;

    TR_DEBUG1 (DEVICE_SUPPORT, BIT_0, FALSE,
	       "EXIT  ev_PG_Compatible_Order(): returning %d",
	       rval);
    return rval;
}

int 
ev_PG_Equality (int first_id, int second_id)
{
   // can't do this because when it's a pin group id.  The id may be the same
   // but the pin inside may change.  spr id#73683 04/16/03
    //for fast return
//    if (first_id == second_id)
//        return TRUE;
   if(( first_id == second_id ) && ( IS_PIN( first_id ) || ( first_id == -1 )))
      return TRUE;

    boolean rval = FALSE;
    if (IS_PGID (first_id) && IS_PGID (second_id))
    {
	EV_PinGroupData *first = ev_PG_Get_Group_Data (first_id);
	EV_PinGroupData *second = ev_PG_Get_Group_Data (second_id);
	const EVP_PinGroupBitArray &first_ba = first->GetBitArray ();
	const EVP_PinGroupBitArray &second_ba = second->GetBitArray ();
	rval = boolean (first_ba == second_ba);
    }
    else if (IS_PIN (first_id) && IS_PIN (second_id))
	rval = boolean (first_id == second_id);
    else if ((first_id == -1) && (second_id == -1))
	return TRUE;
    return rval;
}


boolean 
ev_PG_PinGroupsIdentical(int first, int second)
{
  boolean rval = TRUE;
  if (IS_PGID (first) && IS_PGID(second))
    {
      EV_PinGroupData *pgdata1 = ev_PG_Get_Group_Data (first);
      EV_PinGroupData *pgdata2 = ev_PG_Get_Group_Data (second);
      int numpins1 = pgdata1->NumOfPins ();
      int numpins2 = pgdata2->NumOfPins ();
      if (numpins1 == numpins2)
	{
	  int* pins1 = pgdata1->GetPinArray ();
	  int* pins2 = pgdata2->GetPinArray ();
	  int pin_index = 0;
	  for (pin_index = 0; pin_index < numpins1 && pins1[pin_index]==pins2[pin_index]; pin_index++);
	  if (pin_index < numpins1)
	    rval = FALSE;
	}
      else
	rval = FALSE;
    }
  else
    rval = FALSE;
  
  return rval;
}

int 
ev_PG_Subset_Improper (int first_id, int second_id)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    TR_DEBUG2 (DEVICE_SUPPORT, BIT_0, FALSE,
	       "ENTER ev_PG_Subset_Improper(first_id = %d, second_id = %d)",
	       first_id, second_id);

    boolean rval = TRUE;
    if (IS_PGID (first_id))
    {
	EV_PinGroupData *first = ev_PG_Get_Group_Data (first_id);

	if (IS_PGID (second_id))
	{
	    EV_PinGroupData *second = ev_PG_Get_Group_Data (second_id);
	    int size = second->NumOfPins ();
	    int *pins = second->GetPinArray ();
	    for (int ii = 0; ii < size; ii++)
	    {
		if (first->PinUsed (pins[ii]) == FALSE)
		{
		    rval = FALSE;
		    break;
		}
	    }
	}
	else if (IS_PIN (second_id))
	    rval = first->PinUsed (second_id);
    }
    else if (IS_PIN (first_id))
    {
	if (IS_PGID (second_id))
	{
	    EV_PinGroupData *second = ev_PG_Get_Group_Data (second_id);
            // LTXun00788 - added check to make sure group has size == 1
            // e.g. the only way a group can be an improper subset of a pin
            // is if the group consists *ONLY* of that pin, so the pin is in the
            // group and the group has only 1 pin in it
	    rval = (second->PinUsed (first_id) && second->NumOfPins() == 1);
	}
	else if (IS_PIN (second_id))
	    rval = boolean (first_id == second_id);
    }
    else
	rval = FALSE;

    TR_DEBUG1 (DEVICE_SUPPORT, BIT_0, FALSE,
	       "EXIT  ev_PG_Subset_Improper(): returning %d",
	       rval);
    return rval;
}

int 
ev_PG_Subset_Proper (int first_id, int second_id)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    TR_DEBUG2 (DEVICE_SUPPORT, BIT_0, FALSE,
	       "ENTER ev_PG_Subset_Proper(first_id = %d, second_id = %d)",
	       first_id, second_id);

    boolean rval = boolean (ev_PG_Subset_Improper (first_id, second_id) &&
			    (ev_PG_Equality (first_id, second_id) == FALSE));
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_0, FALSE,
	       "EXIT  ev_PG_Subset_Proper(): returning %d",
	       rval);
    return rval;
}

int 
ev_PG_Copy (int from_id, int to_id)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    TR_DEBUG2 (DEVICE_SUPPORT, BIT_0, FALSE,
	       "ENTER ev_PG_Copy(from_id = %d, to_id = %d)",
	       from_id, to_id);

    EV_PinGroupData *to = ev_PG_Get_Group_Data (to_id);
    to->Clear ();
    to->SetStatus (FALSE);

    if (IS_PIN(from_id))
    {
	to->AddPin(from_id);
    }
    else
    {
	EV_PinGroupData *from = ev_PG_Get_Group_Data (from_id);
	int size	      = from->NumOfPins ();
	int *pins	      = from->GetPinArray ();
	if (size > 0)
	    to->PreSize (size - 1);
	for (int ii = 0; ii < size; ii++) 
	    to->AddPin (pins[ii]);
    }
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_0, FALSE, "EXIT  ev_PG_Copy(), returning %d", to_id);
    return to_id;
}

int 
ev_PG_Union_Equals (int result_id, int union_id)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    TR_DEBUG2 (DEVICE_SUPPORT, BIT_0, FALSE,
	       "ENTER ev_PG_Union_Equals(result_id = %d, union_id = %d)",
	       result_id, union_id);

    int rval = TR_NULL_GROUP;

    if (IS_PGID (result_id))
    {
	EV_PinGroupData *result = ev_PG_Get_Group_Data (result_id);
	tr_assert (result != NULL);

	if (IS_PGID (union_id))
	{
	    TR_DEBUG2 (DEVICE_SUPPORT, BIT_1, FALSE,
		       "adding union_id %d elements to result_id %d",
		       union_id, result_id);
	    EV_PinGroupData *uu = ev_PG_Get_Group_Data (union_id);
	    int *union_arr = uu->GetPinArray ();
	    int size = uu->NumOfPins ();

	    for (int ii = 0; ii < size; ii++)
	    {
		if (IS_PIN (union_arr[ii]) &&
		    (result->PinUsed (union_arr[ii]) == FALSE))
		    result->AddPin (union_arr[ii]);
	    }
	}
	else if (IS_PIN (union_id) && (result->PinUsed (union_id) == FALSE))
	    result->AddPin (union_id);

	rval = result_id;
    }
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_0, FALSE,
	       "EXIT  ev_PG_Union_Equals(), returning %d",
	       result_id);
    return rval;
}


int 
ev_PG_Merge_Pin_List (int result_id, int num_pins, int *pin_list)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    TR_DEBUG3 (DEVICE_SUPPORT, BIT_0, FALSE,
	       "ENTER ev_PG_Merge_Pin_List"
	       "(result_id = %d, num_pins = %d, pin_list=%08x)",
	       result_id, num_pins, pin_list);

    int rval = TR_NULL_GROUP;

    if (IS_PGID (result_id) && (num_pins > 0))
    {
	EV_PinGroupData *result = ev_PG_Get_Group_Data (result_id);
	tr_assert (result != NULL);

	for (int ii = 0; ii < num_pins; ii++)
	{
	    if (IS_PIN (pin_list[ii]) &&
		(result->PinUsed (pin_list[ii]) == FALSE))
		result->AddPin (pin_list[ii]);
	}

	rval = result_id;
    }
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_0, FALSE,
	       "EXIT  ev_PG_Merge_Pin_List(), returning %d",
	       result_id);
    return rval;
}

int 
ev_PG_Intersect_Equals (int result_id, int intersect_id)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    TR_DEBUG2 (DEVICE_SUPPORT, BIT_0, FALSE,
	       "ENTER ev_PG_Intersect_Equals"
	       "(result_id = %d, intersect_id = %d)",
	       result_id, intersect_id);

    int rval = TR_NULL_GROUP;
    if (IS_PGID (result_id))
    {
	EV_PinGroupData *result = ev_PG_Get_Group_Data (result_id);
    	int buff[EV_MAX_POSSIBLE_TESTER_PINS];
	int num_pins = result->NumOfPins ();
	if (num_pins > 0)
	{
	    memcpy ((char *)buff,
		    (char *)result->GetPinArray (),
		    num_pins * sizeof (int));
	}

	result->Clear ();
	result->SetStatus (FALSE);

	if (IS_PGID (intersect_id))
	{
	    EV_PinGroupData *intersect = ev_PG_Get_Group_Data (intersect_id);
	    for (int ii = 0; ii < num_pins; ii++)
	    {
		if (intersect->PinUsed (buff[ii]))
		    result->AddPin (buff[ii]);
	    }
	}
	else if (IS_PIN (intersect_id))
	{
	    for (int ii = 0; ii < num_pins; ii++)
	    {
		if (buff[ii] == intersect_id)
		{
		    result->AddPin (intersect_id);
		    break;
		}
	    }
	}

	rval = result_id;

    }
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_0, FALSE,
	       "EXIT  ev_PG_Intersect_Equals(), returning %d",
	       rval);
    return rval;
}

int 
ev_PG_Difference_Equals (int result_id, int difference_id)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    TR_DEBUG2 (DEVICE_SUPPORT, BIT_0, FALSE,
	       "ENTER ev_PG_Difference_Equals"
	       "(result_id = %d, difference_id = %d)",
	       result_id, difference_id);
    int rval = TR_NULL_GROUP;
    if (IS_PGID (result_id))
    {
	EV_PinGroupData *result = ev_PG_Get_Group_Data (result_id);

	if (IS_PGID (difference_id))
	{
    	    int buff[EV_MAX_POSSIBLE_TESTER_PINS];
	    int num_pins = result->NumOfPins ();
	    if (num_pins > 0)
	    {
	    	memcpy ((char *)buff,
			(char *)result->GetPinArray (),
			num_pins * sizeof (int));
	    }

	    result->Clear ();
	    result->SetStatus (FALSE);

	    EV_PinGroupData *difference = ev_PG_Get_Group_Data (difference_id);
	    for (int ii = 0; ii < num_pins; ii++)
	    {
		if (difference->PinUsed (buff[ii]) == FALSE)
		    result->AddPin (buff[ii]);
	    }
	}
	else if (IS_PIN (difference_id))
	{
	    int num_pins = result->NumOfPins ();
	    int *pins = result->GetPinArray ();
	    for (int ii = 0; ii < num_pins; ii++)
	    {
	    	if (pins[ii] == difference_id)
		{
		    result->DelPin (ii);
		    break;
		}
	    }
	}

	rval = result_id;

    }
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_0, FALSE,
	       "EXIT  ev_PG_Difference_Equals(), returning %d",
	       rval);
    return rval;
}

int 
ev_PG_Element_Of (int group_id, int element)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    TR_DEBUG2 (DEVICE_SUPPORT, BIT_0, FALSE,
	       "ENTER ev_PG_Element_Of(group_id = %d, element = %d)",
	       group_id, element);
    int rval = FALSE;
    if (IS_PIN (element))
    {
	if (IS_PGID (group_id))
	{
	    EV_PinGroupData *group = ev_PG_Get_Group_Data (group_id);
	    rval =  group->PinUsed (element);
	}
	else if ((IS_PIN (group_id)) && (group_id == element))
	    rval = TRUE;
    }
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_0, FALSE,
	       "EXIT  ev_PG_Element_Of(), returning %d",
	       rval);
    return rval;
}


int 
ev_PG_Number_Of_Pins (int pgid)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    TR_DEBUG1 (DEVICE_SUPPORT, BIT_0, FALSE,
	       "ENTER ev_PG_Number_Of_Pins(pgid = %d)",
	       pgid);
    int rval = 0;
    if (IS_PGID (pgid))
    {
	EV_PinGroupData *group = ev_PG_Get_Group_Data (pgid);
        EV_ASSERT0(group != NULL,"Using a NULL pointer"); 
	rval = group->NumOfPins ();
    }
    else if (IS_PIN (pgid))
	rval = 1;

    TR_DEBUG1 (DEVICE_SUPPORT, BIT_0, FALSE,
	       "EXIT  ev_PG_Number_Of_Pins(), returning %d",
	       rval);
    return rval;
}

int 
ev_PG_Number_Of_Groups ()
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    return EV_CURTP->GroupList.LargestDefined () + 1;
}

int 
ev_PG_Get_Pin (int pgid, int which)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    TR_DEBUG2 (DEVICE_SUPPORT, BIT_0, FALSE,
	       "ENTER ev_PG_Get_Pin(pgid = %d, which = %d)",
	       pgid, which);

    int rval = TR_NULL_PIN;
    if (which >= 0)
    {
	if (IS_PGID (pgid))
	{
	    EV_PinGroupData *group = ev_PG_Get_Group_Data (pgid);
	    rval = group->GetPin (which);
	}
	else if (IS_PIN (pgid) && (which == 0))
	{
	    rval = pgid;
	}
    }
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_0, FALSE,
	       "EXIT  ev_PG_Get_Pin(), returning %d",
	       rval);
    return rval;
}

int 
ev_PG_Clear (int pgid)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    TR_DEBUG1 (DEVICE_SUPPORT, BIT_0, FALSE,
	       "ENTER ev_PG_Clear(pgid = %d)",
	       pgid);

    EV_PinGroupData *group = ev_PG_Get_Group_Data (pgid);

    if(group != NULL ) group->Clear ();
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_0, FALSE,
	       "EXIT  ev_PG_Clear(), returning %d",
	       pgid);
    return pgid;
}


static int evp_single_pin;
			// this is a kludge so that if the pgid passed in is
			// actually a single pin, the address of evp_single_pin
			// is returned, and size is set to 1 

int *
ev_PG_Get_Pin_List (int pgid, int &size)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    int *rval = NULL;
    int ss = 0;
    if (IS_PIN (pgid))
    {
	evp_single_pin = pgid;
	ss = 1;
	rval = &evp_single_pin;
    }
    else if (IS_PGID (pgid))
    {
	EV_PinGroupData *group = ev_PG_Get_Group_Data (pgid);
	tr_assert (group != NULL);
	ss = group->NumOfPins ();
	rval = group->GetPinArray ();
    }
    size = ss;
    return rval;
}

const int *
ev_PG_Get_Pin_List_Safe (int pgid, int &size)
{
    const EV_PinGroupData *pgd = ev_PG_Get_Group_Data_Safe(pgid);
    if (pgd != NULL)
	return pgd -> GetPinArray(size);
    size = 0;
    return NULL;
}

const char *
ev_PG_GetTCStr (int pgid, ev_SiteNumber site)
{
    if (IS_PIN (pgid))
    {
	PackagePin *pp = EV_CURTP -> GetPackagePin (pgid);
	if (pp != NULL)
	    return pp->GetTCStr (site);
    }

    EV_Pgid pin_def(pgid);
    if (pin_def.IsTCh())
    {
	char buf[128];
	sprintf(buf, "%d", pin_def.GetTCNum());
	return EV_Buffer::Submit(buf);
    }
    return NULL;
}

int 
ev_PG_GetTCNum (int pgid, ev_SiteNumber site)
{
    if (IS_PIN (pgid))
    {
	PackagePin *pp = EV_CURTP -> GetPackagePin (pgid);
	if (pp != NULL)
	    return pp -> GetTC (site);
    }
    else {
	EV_Pgid pin_def(pgid);
        if (pin_def.IsTCh())
            return (pin_def.GetTCNum());
    }
    return TR_NULL_PIN;
}

//get pin name of a single pin
const char *
ev_PG_GetPinName (int pgid)
{
   if (IS_PIN (pgid))
    {
        EV_Pgid pin_def(pgid);
        if (pin_def.IsTCh())
            return NULL;	// Disabled the enVision naming of resource based pins
        else // must be a pin identifier
        {
            EVO_Pin* pin = EV_CURTP->GetPin(pgid);
            if (pin)
                return pin->GetName();
        }
    }
    return NULL;
}


//get the name of a pin group, if there's no name, return the expression
//name. May not work as expected.
const char *
ev_PG_GetPinGroupName(int pgid)
    {
    if (IS_PGID(pgid))
        {
        //get the pin group data this pgid represents
        EV_PinGroupData *data = ev_PG_Get_Group_Data(pgid);
        if (data)
            {
            //get it's expression
            EVO_PinGroupExpr *pgExpr = data->GetExprPtr();
            if (pgExpr)
                {
                //get the parent basesymbol(EVO_PinGroup) of this expression
                BaseSymbol *pg = ((const EVO_PinGroupExpr*)pgExpr)->GetBaseSymbol();
                if (pg && (pg->GetType() == EV_PIN_GROUP))
                    {
                    return pg->GetName();
                    }
                else
                    return ((const EVO_PinGroupExpr*)pgExpr)->GetString();
                }
            }
        }
    return NULL;
    }

const Expr *
ev_PG_GetGroupExprSafe(int pgid)
{
    const EV_PinGroupData *pgd = ev_PG_Get_Group_Data_Safe(pgid);
    if (pgd != NULL)
	return pgd->GetExprPtr();
    return NULL;
}

//get the full name of a single pin(include the connection name)
const char *
ev_PG_GetPinFullName (int pgid)
{
    if (IS_PIN (pgid))
    {
        EV_Pgid pin_def(pgid);
        if (pin_def.IsTCh())
            return NULL;	// Disabled the enVision naming of resource based pins
        else // must be a pin identifier
        {
            Loadboard *lb = (Loadboard *) EV_CURTP->GetActiveLoadboard ();
            if (lb != NULL)
            {
                PackagePin *lp = lb->GetPin (pgid, TRUE);
                if (lp != NULL)
                    return lp->GetPinName (pgid);
            }
        }
    }
    return NULL;
}

int 
ev_PG_GetLargestPin (int pgid)
{
    int max_pin = -1;	// any legal pin will be larger than this
    if (IS_PGID (pgid))
    {
	EV_PinGroupData *group = ev_PG_Get_Group_Data (pgid);
	const EVP_PinGroupBitArray &group_bits = group->GetBitArray ();
	max_pin = group_bits.GetMaxPin ();
    }
    else if (IS_PIN (pgid))
	max_pin = pgid;

    return max_pin;
}

int 
ev_PG_PinName_To_Pin (const char *name)
{
    BaseSymbol *bb = TR_FindSymbol (name);
    if (bb != NULL)
    {
	if (bb->GetType () == EV_PIN)
	    return ((EVO_Pin *) bb)->GetPinNumber ();
	else if (bb->GetType () == EV_PIN_GROUP)
	    return ((EVO_PinGroup *) bb)->GetGroupID ();
    }
    return TR_NULL_PIN;
}

#define EVPG_MAX_OBJECT_LIST     1024

const char *ev_PG_BuildMatchingGroupName (int pgid)
{
    const char *rval = NULL;
    char Buffer[32 * 1024];
    boolean lFirstPin = TRUE;
    Buffer[0] = '\0';	// Initialize to contain nothing
    if (IS_PGID (pgid))
    {
        BaseSymbol *obj_list[EVPG_MAX_OBJECT_LIST];
        int NumObjects = EV_GetObjectPtrList (obj_list, EVPG_MAX_OBJECT_LIST, EV_PIN_GROUP);

        EV_PinGroupData *group = ev_PG_Get_Group_Data (pgid);
        const EVP_PinGroupBitArray &group_bits = group -> GetBitArray ();
	EVP_PinGroupBitArray local_group_bits (group_bits);	// local copy of pgid BitArray

	boolean done = FALSE;
	while (!done) {
	    int BestGroupIndex = -1, BestGroupNumPinsMatch = -1, BestGroupNumPinsMismatch = INT_MAX, BestGroupNumPinsMore = -1/*, BestGroupNumPinsLess = -1*/;
	    for (int ii = 0; ii < NumObjects; ii++) {
		int other_id = ((EVO_PinGroup *)obj_list[ii]) -> GetGroupID ();
		if (IS_PGID (other_id)) {
		    EV_PinGroupData *other_group = ev_PG_Get_Group_Data (other_id);
		    const EVP_PinGroupBitArray &other_group_bits = other_group -> GetBitArray ();
		    // do the compare between two BitArrays
		    int OtherGroupNumPinsMatch = -1, OtherGroupNumPinsMore = -1, OtherGroupNumPinsLess = -1;
		    EVP_compare_states status = local_group_bits.CompareGroups (other_group_bits, OtherGroupNumPinsMatch, OtherGroupNumPinsMore, OtherGroupNumPinsLess);
		    if (OtherGroupNumPinsMatch > 0) {
			int OtherGroupNumPinsMismatch = OtherGroupNumPinsMore + OtherGroupNumPinsLess;
			if ((OtherGroupNumPinsMismatch < BestGroupNumPinsMismatch) ||
			    ((OtherGroupNumPinsMismatch == BestGroupNumPinsMismatch) && (OtherGroupNumPinsMatch > BestGroupNumPinsMatch))) {
			    BestGroupIndex           = ii;
			    BestGroupNumPinsMatch    = OtherGroupNumPinsMatch;
			    BestGroupNumPinsMismatch = OtherGroupNumPinsMismatch;
			    BestGroupNumPinsMore     = OtherGroupNumPinsMore;
			    //BestGroupNumPinsLess     = OtherGroupNumPinsLess;
			}
		    }
		    if (status == EVP_RefHasEquals) {	// Exact match found
			done = TRUE;
			break;	// out of inner for loop
		    }
		}
	    }	// for (int ii = 0; ...)
	    if (BestGroupIndex != -1) {
		if (BestGroupNumPinsMismatch < local_group_bits.GetNumPins ()) {
		    int other_id = ((EVO_PinGroup *)obj_list[BestGroupIndex]) -> GetGroupID ();
		    if (lFirstPin == FALSE) {
			strcat (Buffer, "+");
		    }
		    lFirstPin = FALSE;
		    strcat (Buffer, ((EVO_PinGroup *)obj_list[BestGroupIndex]) -> GetName ());
		    tr_assert (IS_PGID (other_id));
		    EV_PinGroupData *other_group = ev_PG_Get_Group_Data (other_id);
		    const EVP_PinGroupBitArray &other_group_bits = other_group -> GetBitArray ();
		    if (BestGroupNumPinsMore > 0) {
			// Subtract the More pins
			EVP_PinGroupBitArray local_other_group_bits (other_group_bits);	// local copy of other pgid BitArray
			local_other_group_bits.RemoveArray (local_group_bits);
			int max_pin = -1;
			if ((max_pin = local_other_group_bits.GetMaxPin ()) != -1) {
			    for (int jj = 0; jj <= max_pin; jj++) {
				if (local_other_group_bits.PinUsed (jj)) {
				    // Subtract jj'th pin
				    if (lFirstPin == FALSE) {
					strcat (Buffer, "-");
				    }
				    lFirstPin = FALSE;
				    strcat (Buffer, (EV_Pgid (jj)).GetName ());
				}
			    }
			}
		    }
		    local_group_bits.RemoveArray (other_group_bits);
		    if (local_group_bits.GetMaxPin () == -1) {
			// There are no more pins to resolve
			done = TRUE;
		    }
		}
		else {
		    // Best group is not good enough. Add individual pins
		    done = TRUE;
		}
	    }
	    else {
		done = TRUE;
	    }
	}
	int max_pin = -1;
	if ((max_pin = local_group_bits.GetMaxPin ()) != -1) {
	    for (int ii = 0; ii <= max_pin; ii++) {
		if (local_group_bits.PinUsed (ii)) {
		    // Add ii'th pin
		    if (lFirstPin == FALSE) {
			strcat (Buffer, "+");
		    }
		    lFirstPin = FALSE;
		    strcat (Buffer, (EV_Pgid (ii)).GetName ());
		}
	    }
	}
	rval = EV_Buffer::Submit (Buffer);
    }
    else if (IS_PIN (pgid))
	rval =  ev_PG_GetPinName (pgid);
    return (rval);
}

/* ***************************************************************************** */

                        // marks the flag bits for a specified PGID 
void ev_PG_SetFlag (int pgid, int bits)
{
    if (IS_PGID (pgid)) {
	EV_PinGroupData *group = ev_PG_Get_Group_Data (pgid);
	if (group != NULL)
	    group -> SetFlags (bits);
    }
}
 
                        // un-marks the flag bits for a specified PGID 
void ev_PG_ResetFlag (int pgid, int bits)
{
    if (IS_PGID (pgid)) {
	EV_PinGroupData *group = ev_PG_Get_Group_Data (pgid);
	if (group != NULL)
	    group -> ResetFlags (bits);
    }
}

                        // used for the DUTboard dirty and config dirty systems to find all expressions
                        // that are dependent upon their change and mark them for update.
void ev_PG_MarkAllExpr (int bits,  boolean ParseBit)
{
    EV_PinGroupList *GList = EV_CURTP -> GetGroupList ();
    if (GList != NULL) {
    	int ngroups = GList -> GetSize ();
    	for (int ii = 0; ii < ngroups; ii++) {
	    EV_PinGroupData *group = (*GList)[INDEX_TO_PGID (ii)].dref ();
	    if (group != NULL) {
	    	EVP_PinGroupFlags flags = group -> GetFlags ();
	    	if ((flags & bits) && (flags & EVP_PG_ExprDef)) {
		    Expr *ee = (Expr *) group -> GetExprPtr ();
		    if (ee != NULL) {
		        if (ParseBit)
			    ee -> SetNeedsParse ();
		        else
			    ee -> SetNeedsEval ();
		    }
		}
	    }
	}
    }
}

			// used for checking/updating PinAttr for the PinGroup object
void ev_PG_UpdatePinAttr (int pgid)
{
    if (IS_PGID (pgid)) {
	EV_PinGroupData *group = ev_PG_Get_Group_Data (pgid);
	if (group != NULL) {
	    EVP_PinGroupFlags flags = group -> GetFlags ();
	    if (flags & EVP_PG_PinAttrDirty) {
		// Update the PinAttr for the pgid
		EV_Pgid Pgid (pgid);
		EV_CURTP -> ComputePinAttr (Pgid);
		group -> ResetFlags (EVP_PG_PinAttrDirty);
	    }
	}
    }
}

EV_PinGroupDataPtr &EV_PinGroupList::
operator[](int ii) 
{ 
  EV_ASSERT1(IS_PGID(ii),"%d is not a legal PGID",ii);
  return EV_PinGroupDataArray::operator[](PGID_TO_INDEX(ii));
}
const EV_PinGroupDataPtr &EV_PinGroupList::
operator[](int ii) const
{
  EV_ASSERT1(IS_PGID(ii),"%d is not a legal PGID",ii);
  return EV_PinGroupDataArray::operator[](PGID_TO_INDEX(ii));
}


