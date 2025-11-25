//**************************************************************************
//
//             Copyright (C) LTX Corp. 1998.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: DPRO CPMEXT Pattern routines
//  History:     
//    12/3/98 EvB Created
//
//**************************************************************************

#include "DPROPattern.hxx"
#include "DPROInterrupt.h"

#define DebugReload	0
/**************************** DPM/CPM Pattern Functions **************************/

DPROReload DPROReload::NIL;            //Added for Insure++
void evt_IncrementalReloadUpdate (unsigned long from, unsigned long to);

// ReadCPMData & ReadCPMControl:
//   Basic routines for reading CPM Control and Data

void DumpCPMData(unsigned long addr, int len)
    {
    printf("   ADDR         DATA     CTRL          INST  1     INST  0\n");
    while( len > 0 )
        {
		printf("0x%08X: 0x%08X-0x%08X (RAW: [%08x:%08x])\n", addr, ReadCPMData( addr ),
               ReadCPMControl( addr ), CPMEXT.Read(1, addr), CPMEXT.Read(0, addr) );
		len--;
		addr++;
        }
    }

int
ReadCPMData(unsigned long addr) {
	return CPM_DATA( CPMEXT.Read(1, addr), CPMEXT.Read(0, addr) );
}

ev_DPRO_CPMControl
ReadCPMControl(unsigned long addr) {
	return (ev_DPRO_CPMControl) CPM_CTRL( CPMEXT.Read(1, addr), CPMEXT.Read(0, addr) );
}

// WriteCPM:
//   Routine for writing a single location of CPM memory.
//   (If control or data are -1, they will use the previous data for that part.)

void
WriteCPM(unsigned long addr, ev_DPRO_CPMControl control, int data) {
	// ** Warning: This function assumes a LOT of knowledge about CPM, if anything
	// **   changes it will doubtless need a major rewrite.
	
	// We don't need to write the upper CPM if control is undefined.
	if( control != NoChange ) {
		CPMEXT.Write(0, addr, LO_CPM( control, data ) );
	}

	if( control != NoChange && data != -1 ) {
		// Both are defined, set them
		CPMEXT.Write(1, addr, HI_CPM(control, data) );
	} else if( control == NoChange && data != -1 ) { 
		// Control is undefined and Data isn't... Or the data with the previous control
		CPMEXT.Write(1, addr, HI_CPM( CPM_CTRL( CPMEXT.Read(1, addr), 0 ), data ) );
	} else if( control != NoChange && data == -1 ) {
		// Control is defined and Data isn't... Or the control with the previous data
		CPMEXT.Write(1, addr, HI_CPM( control, CPM_DATA( CPMEXT.Read(1, addr), 0 ) ) );
	}
}

// MergeCPM:
//   Routine for merging a single location of CPM memory.
//   (If control or data are -1, they will use the previous data for that part.)

void
MergeCPM(unsigned long addr, ev_DPRO_CPMControl control, int data)
    {
    //printf("  MergeCPM(%#04x, %#08x, %#08x)\n", addr, (LWORD)control, data);

    // Read the two halves
	unsigned long hi = CPMEXT.Read(1, addr);
	unsigned long lo = CPMEXT.Read(0, addr);

	// Extract the control and data
	int pdata = CPM_DATA(hi, lo);
	int pctrl = CPM_CTRL(hi, lo);

	// Merge if there's a change
	if( control != NoChange ) {
		pctrl |= control;
	}

	// Set the data if we have it
	if( data != NoChange ) {
		pdata = data;
	}

	// Re-write locations
	CPMEXT.Write(0, addr, LO_CPM( pctrl, pdata ) );
	CPMEXT.Write(1, addr, HI_CPM( pctrl, pdata ) );
    }


// Dpro4 mode uses a data bitmask key to indicate which channels have an end loc.
// We want to merge the data bits rather than overwrite the data, as in the
// regular MergeCPM
void
MergeCPMAndData(unsigned long addr, ev_DPRO_CPMControl control, int data)
    {
    //printf("  MergeCPM(%#04x, %#08x, %#08x)\n", addr, (LWORD)control, data);

    // Read the two halves
	unsigned long hi = CPMEXT.Read(1, addr);
	unsigned long lo = CPMEXT.Read(0, addr);

	// Extract the control and data
	int pdata = CPM_DATA(hi, lo);
	int pctrl = CPM_CTRL(hi, lo);

	// Merge if there's a change
	if( control != NoChange ) {
		pctrl |= control;
	}

	// Merge the data if we have it
	if( data != NoChange ) {
		pdata |= data;
	}

	// Re-write locations
	CPMEXT.Write(0, addr, LO_CPM( pctrl, pdata ) );
	CPMEXT.Write(1, addr, HI_CPM( pctrl, pdata ) );
    }

void
FillPattern(unsigned long start, unsigned long len, ev_DPRO_CPMControl control, int data) {
	long unsigned end = start + len;

	if( end > CPMEXT.MemorySize() ) {
		// Make sure we don't run over our bounds
		len = CPMEXT.MemorySize() - start;
		end = start + len;
	}

	if( control != NoChange && data != -1 ) {
		// Write all the locations (unless we're set to not change anything)
		long unsigned iter;

		for(iter=start; iter < end; iter++) {
			WriteCPM(iter, control, data);
		}
		evt_IncrementalReloadUpdate (start, start + len - 1);
	}
}

void
StuffPattern(unsigned long *locs, unsigned long len, ev_DPRO_CPMControl *control, int *data) {
	int size = CPMEXT.MemorySize();

	// Optimizations are neither worthwhile or possible
	int Max = -1;
	int Min = 100000;
	while( len-- ) {
		if( *locs < size) {
			if (*locs < Min)
				Min = *locs;
			if (*locs > Max)
				Max = *locs;
			WriteCPM( *locs++, *control++, *data++ );
		}
	}
	if (Max >= Min)
		evt_IncrementalReloadUpdate (Min, Max);
}

void
MergePattern(unsigned long *locs, unsigned long len, ev_DPRO_CPMControl *control, int *data)
    {
    //printf("MergePattern called (len = %ld)\n", len);
    int size = CPMEXT.MemorySize();
	unsigned long min = size + 1;
	unsigned long max = 0;

	// Optimizations are neither worthwhile or possible
	while( len-- ) {
		if( *locs < size) {
			if (*locs < min)
				min = *locs;
			if (*locs > max)
				max = *locs;
			MergeCPM( *locs++, *control++, *data++ );
		}
	}
	if (min <= max)
		evt_IncrementalReloadUpdate (min, max);
    }

// Like the regular MergePattern, but calls MergeCPMAndData instead of MergeCPM so
// that the end loc data is merged as well as the control bits
void
MergePatternAndData(unsigned long *locs, unsigned long len, ev_DPRO_CPMControl *control, int *data)
    {
    //printf("MergePatternAndData called (len = %ld)\n", len);
    int size = CPMEXT.MemorySize();
	unsigned long min = size + 1;
	unsigned long max = 0;

	// Optimizations are neither worthwhile or possible
	while( len-- ) {
		if( *locs < size) {
			if (*locs < min)
				min = *locs;
			if (*locs > max)
				max = *locs;
			MergeCPMAndData( *locs++, *control++, *data++ );
		}
	}
	if (min <= max)
		evt_IncrementalReloadUpdate (min, max);
    }

int *
ReadPattern(int *block, unsigned long start, unsigned long len, boolean control) {
	int *ptr = block, *end_ptr = block + len;
	unsigned long addr = start;
	
	// Send back Control or Data based on the flag
	if( control == TRUE ) {
		while( ptr < end_ptr ) {
			*ptr++ = CPM_CTRL( CPMEXT.Read(1, addr), CPMEXT.Read(0, addr) );
			addr++;
		}
	} else {
		while( ptr < end_ptr ) {
			*ptr++ = CPM_DATA( CPMEXT.Read(1, addr), CPMEXT.Read(0, addr) );
			addr++;
		}
	}

	return block;
}

/* ***************************** CPMEXT  Reload ******************************** */

#define EVt_SEGMENT_SIZE	32
#define EVt_SEGMENT_MASK	(EVt_SEGMENT_SIZE - 1)
#define EVt_SEGMENT_SHIFT	5
#define EVt_CPM_SEGMENTS	(EV_MAX_CPM_SIZE / EVt_SEGMENT_SIZE)

DPROReloadArray InternalIds;
boolean InteralMapInited = FALSE;
int32 InternalMap[EVt_CPM_SEGMENTS];

static void CheckInternalInit ()
{
    if (InteralMapInited == FALSE) {
	memset (InternalMap, char (0), sizeof (InternalMap));
	InteralMapInited = TRUE;
    }
}

void evt_IncrementalReloadUpdate (unsigned long from, unsigned long to)
{
    int fblock = from >> EVt_SEGMENT_SHIFT;
    int tblock = to >> EVt_SEGMENT_SHIFT;
    if ((fblock < EVt_CPM_SEGMENTS) && (tblock < EVt_CPM_SEGMENTS)) {
	for (int block = fblock; block <= tblock; block++) {
	    if (InternalMap[block] > 0) {
		DPROReload *Rel = InternalIds.GetReload (InternalMap[block]);
		if (Rel != NULL)
		    Rel -> Update ();
	    }
	}
    }
}

DPROReload::
DPROReload (int reload) : ReloadId (reload), Address (-1), NumVecs (0), RType (InvalidReloadSetup),
			  AllZeros (FALSE), LowerData (NULL), UpperData (NULL)
{
    CheckInternalInit ();
}

DPROReload::
~DPROReload ()
{
    if (RType == InternalSlave) {
	CheckInternalInit ();
	int seg = Address / EVt_SEGMENT_SIZE;
	if ((seg >= 0) && (seg < EVt_CPM_SEGMENTS) && (InternalMap[seg] == ReloadId))
	    InternalMap[seg] = 0;
    }
    ZapInternal ();
    ZapData ();
}

void DPROReload::
ZapData ()
{
    if (LowerData != NULL) {
	delete[] LowerData;
	LowerData = NULL;
    }
    if (UpperData != NULL) {
	delete UpperData;
	UpperData = NULL;
    }
}

void DPROReload::
ZapInternal ()
{
    if ((LowerData != NULL) && (RType == InternalMaster)) {
	int start = Address / EVt_SEGMENT_SIZE;
	int endat = (Address + NumVecs - 1) / EVt_SEGMENT_SIZE;
	for (int ii = start; ii <= endat; ii++) {
	    if (LowerData[ii - start] >= 0)
		InternalIds.Zap (LowerData[ii - start]);
	}
	ZapData ();
    }
}

void DPROReload::
SetInfo (int address, int num_vecs, DPROReloadType rtype)
{
    boolean Changed = ((address != Address) || (num_vecs != NumVecs) || (rtype != RType)) ? TRUE : FALSE;
    if (DebugReload)
	printf ("DPROReload::SetInfo (%d, %d, %d) - Changed = %d\n", address, num_vecs, rtype, Changed);
    if ((rtype == InternalMaster) && Changed) {
	ZapInternal ();
    	Address = address;
   	NumVecs = num_vecs;
    	RType = rtype;
	int start = Address / EVt_SEGMENT_SIZE;
	int endat = (Address + NumVecs - 1) / EVt_SEGMENT_SIZE;
        if ( LowerData != NULL )
	    delete[] LowerData;
	LowerData = new unsigned long[(endat - start) + 4];
	for (int ii = start; ii <= endat; ii++) {
	    int id = InternalIds.FindEmpty (1);
	    DPROReload &Rel = InternalIds.ObtainReload (id);
	    Rel.SetInfo (ii * EVt_SEGMENT_SIZE, EVt_SEGMENT_SIZE, InternalSlave);
	    LowerData[ii - start] = id;
	}
    }
    else if (Changed) {
    	ZapData ();
    	Address = address;
    	NumVecs = num_vecs;
    	RType = rtype;
				/* Arm up the map so this reload data structure can be found */
	int seg = Address / EVt_SEGMENT_SIZE;
	if (seg < EVt_CPM_SEGMENTS)
	    InternalMap[seg] = ReloadId;
    }
}

void DPROReload::
UploadBlock ()
{
    if (NumVecs > 0) {
	AllZeros = TRUE;
	unsigned long LArr[EVt_SEGMENT_SIZE * 4];
	unsigned long HArr[EVt_SEGMENT_SIZE * 4];
	int ii = 0; 
	for ( ii = 0; ii < NumVecs; ii++) {
	    LArr[ii] = CPMEXT.Read (0, Address + ii);
	    HArr[ii] = CPMEXT.Read (1, Address + ii);
	    if ((LArr[ii] != 0) || (HArr[0] != 0))
		AllZeros = FALSE;
	}
	if (AllZeros != TRUE) {
    	    if (LowerData == NULL)
	        LowerData = new unsigned long[NumVecs];
    	    if (UpperData == NULL)
	        UpperData = new unsigned long[NumVecs];
	    for (ii = 0; ii < NumVecs; ii++) {
	    	LowerData[ii] = LArr[ii];
	    	UpperData[ii] = HArr[ii];
	    }
	}
	else {
	    if (LowerData != NULL) {
		delete (LowerData);
		LowerData = NULL;
	    }
	    if (UpperData != NULL) {
		delete (UpperData);
		UpperData = NULL;
	    }
	}
    }
}

void DPROReload::
DownloadBlock ()
{
    if (AllZeros == TRUE) {
	for (int ii = 0; ii < NumVecs; ii++) {
	    CPMEXT.Write (0, Address + ii, 0);
	    CPMEXT.Write (1, Address + ii, 0);
	}
    }
    else {
    	if (LowerData != NULL) {
	    for (int ii = 0; ii < NumVecs; ii++)
	    	CPMEXT.Write (0, Address + ii, LowerData[ii]);
    	}
    	if (UpperData != NULL) {
	    for (int ii = 0; ii < NumVecs; ii++)
	    	CPMEXT.Write (1, Address + ii, UpperData[ii]);
	}
    }
}

boolean DPROReload::
Update ()
{
    if (DebugReload)
	printf ("DPROReload::Update (%d, %d, %d)\n", Address, NumVecs, RType);
    switch (RType) {
        case SlaveToTPA:
	    UploadBlock ();
	    break;
        case InternalMaster: {
		int start = Address / EVt_SEGMENT_SIZE;
		int endat = (Address + NumVecs - 1) / EVt_SEGMENT_SIZE;
		for (int ii = start; ii <= endat; ii++) {
		    int id = LowerData[ii - start];
		    if (id >= 0) {
			DPROReload *Rel = InternalIds.GetReload (id);
			if (Rel != NULL)
			    Rel -> Update ();
		    }
		}
	    }
	    break;
        case InternalSlave:
	    UploadBlock ();
	    break;
	case InvalidReloadSetup:
	default:
	    return FALSE;
    }
    return TRUE;
}

boolean DPROReload::
Load ()
{
    if (DebugReload)
	printf ("DPROReload::Load (%d, %d, %d)\n", Address, NumVecs, RType);
    switch (RType) {
        case SlaveToTPA:
	    DownloadBlock ();
	    break;
        case InternalMaster: {
		int start = Address / EVt_SEGMENT_SIZE;
		int endat = (Address + NumVecs - 1) / EVt_SEGMENT_SIZE;
		for (int ii = start; ii <= endat; ii++) {
		    int id = LowerData[ii - start];
		    if (id >= 0) {
			DPROReload *Rel = InternalIds.GetReload (id);
			if (Rel != NULL)
			    Rel -> Load ();
		    }
		}
	    }
	    break;
        case InternalSlave: {
    	    	CheckInternalInit ();
		int seg = Address / EVt_SEGMENT_SIZE;
	    	if ((seg < EVt_CPM_SEGMENTS) && (InternalMap[seg] != ReloadId)) {
		    if ((AllZeros == TRUE) && (InternalMap[seg] > 0))  {
			DPROReload *Rel = InternalIds.GetReload (InternalMap[seg]);
			if ((Rel == NULL) || (Rel -> IsAllZeros () != TRUE))
			    DownloadBlock ();
		    }
		    else
	    	    	DownloadBlock ();
		    InternalMap[seg] = ReloadId;
		}
	    }
	    break;
	case InvalidReloadSetup:
	default:
	    return FALSE;
    }
    return TRUE;
}

DPROReloadArray::
DPROReloadArray () : Arr (NULL), Length (0)
{
}

DPROReloadArray::
~DPROReloadArray ()
{
    for (int ii = 0; ii < Length; ii++)
	Zap (ii);
    if (Arr != NULL) {
	delete[] Arr;
	Arr = NULL;
	Length = 0;
    }
}

#define DP_RELOAD_RESIZE	32

DPROReload &DPROReloadArray::
ObtainReload (int reload_id)
{
    if (reload_id >= 0) {
	if (reload_id >= Length) {
	    int new_len = ((reload_id / DP_RELOAD_RESIZE) + 1) * DP_RELOAD_RESIZE;
	    DPROReload **NewArr = new DPROReload *[new_len];
	    memset (&NewArr[Length], char (0), (new_len - Length) * sizeof (DPROReload *));
	    if (Arr != NULL) {
		memcpy (NewArr, Arr, Length * sizeof (DPROReload *));
		delete Arr;
	    }
	    Arr = NewArr;
	    Length = new_len;
	}
	if (Arr[reload_id] == NULL) {
	    Arr[reload_id] = new DPROReload (reload_id);
	}
	return *Arr[reload_id];
    }
   return DPROReload::NIL;
}

DPROReload *DPROReloadArray::
GetReload (int reload_id)
{
    if ((reload_id >= 0) && (reload_id < Length))
	return Arr[reload_id];
    return NULL;
}

void DPROReloadArray::
Zap (int reload_id)
{
    if ((reload_id >= 0) && (reload_id < Length)) {
	if (Arr[reload_id] != NULL) {
	    delete Arr[reload_id];
	    Arr[reload_id] = NULL;
	}
    }
}

int DPROReloadArray::
FindEmpty (int start_at) const
{
    for (int ii = start_at; ii < Length; ii++) {
	if (Arr[ii] == NULL)
	    return ii;
    }
    return (start_at > Length) ? start_at : Length;
}

DPROReloadArray DPRO_ReloadInfo;

void evt_CreatePatternReload (int reload_id, int start_loc, int num_vecs, boolean internal_logic)
{
    if (reload_id >= 0) {
	DPROReload &Rel = DPRO_ReloadInfo.ObtainReload (reload_id);
	Rel.SetInfo (start_loc, num_vecs, (internal_logic ? InternalMaster : SlaveToTPA));
    }
}

void evt_DeletePatternReload(int reload_id)
{
    if (reload_id >= 0)
	DPRO_ReloadInfo.Zap (reload_id);
}

void evt_UpdatePatternReload(int reload_id)
{
    if (reload_id >= 0) {
	DPROReload &Rel = DPRO_ReloadInfo.ObtainReload (reload_id);
	Rel.Update ();
    }
}

void evt_ActivatePatternReload(int reload_id)
{
    if (reload_id >= 0) {
	DPROReload &Rel = DPRO_ReloadInfo.ObtainReload (reload_id);
	Rel.Load ();
    }
}

/*********************************** DPROCPMTable ********************************/

DPROCPMTable::
DPROCPMTable() {

}

DPROCPMTable::
~DPROCPMTable() {

}

/*********************************** DPRODownload ********************************/

DPRODownload::
DPRODownload() {

}

DPRODownload::
~DPRODownload() {

}

/*********************************** DPROVariable ********************************/

DPROVariable::
DPROVariable() : cpmexd_value(0), write_tcount(0), read_tcount(0), read_size(0),
		data_ptr(NULL) {

}

DPROVariable::
~DPROVariable() {

}

