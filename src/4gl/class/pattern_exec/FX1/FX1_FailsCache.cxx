/***************************************************************************
    Copyright (C) LTX-Credence 2009. All rights reserved.

    Module:  FX1_FailsCache.cxx
    Created: Tom Lamson
    Purpose: TPA and TPA_SIM code for register exceptions for:
             LGPTR, BFCNT, FAILSD8, and FCNTLD.

    The FX2 patgen contains a number of problems which affect testers which 
    have FXHS tester pins or tester pins in 32 channel mode. 
    One of these problems  has to do with the fail log mechanism of the 
    tester for evX2 (DVM) pattern execution. 
    The problem is that PatGen does not properly log fails when it is 
    used in Fail only mode for CT3 and CT4 of the B Cycle in DVM mode. 
    This PatGen problem affects the upper two channels of the PatGen 

      channels 0 and 1 work correctly - tester channels 0, 1, 4, 5, 8, 9, 12, 13 
      channels 2 and 3 do not         - tester channels 2, 3, 6, 7, 10, 11, 14, 15

    When a pattern uses evX4, or evX8 mode, all 4 TGs are needed. 

    Because of this problem if fails occur on CT3 or CT4 of the 
    B Cycle on the last two pins of the PatGen, these fails will not be seen.

    To minimize the impact of this problem a new mode is being added to 
    RegCap which will log fails on a vector by vector basis.  
    This mode is called FOM mode. This mode is essentially the same as 
    the MTO capture with the exception that the FOM mode does not 
    require the MEMALG and FLOG to specify which vectors to capture fails on. 
    In FOM mode fails are captured for all vectors. We will however need to 
    use FLOG/MEMALG as a toggle to tell the RegCap to ignore fails, or re-enable fails. 

    If the pattern contains an IFAIL ON micro-instruction we will add the 
    FLOG instruction on that vector to disable fail collection by the RegCap hardware. 

    When the IFAIL off instruction is found we will add the 
    ILPF (memalg) instr, to re-enable fail collection.  

    By default the RegCap will collect fails for all vectors in the pattern. 
    The FLOG/MEMALG opcodes will be written to CTCCON or DPREC memory when 
    the pattern micro-instructions are loaded.

    There will also be an update made to the BIBB which will make the 
    FAFPIN, FAFFLG,and TSFS registers contain the correct data if 
    some new global register/bit is written. 

    Because of this change the only registers which have unresolved problems 
    are BFCNT, FCNTLD, and FAILSD8. 

    Because these registers are used in many places in the drivers 
    we are going to use register exceptions on the broken registers 
    (plus the LGPTR register) to minimize the impact on the rest of the system.

    The approach is to store just the fail counts, failing pins and the 
    lgptr location in the cache. From this we can determine whether the 
    value in the log is valid, and if it is valid read the register from the patgen log, 
    otherwise generate the register contents from the information in the cache. 
    This approach has a relatively small overhead during initialization of the 
    cache, and a small overhead in reading the register data. 

    To support this solution a new object called the ev_FailsCache is created.
    The ev_FailsCache will be used to cache the fail counts, and failing pin data, 
    and the LGPTR location where the fails are contained in the logs. 

    This is the information which is broken and can be corrected by using the RegCap FOM.

    The information in this cache will be filled in by using a combination of the 
    data read from the RegCap FOM data and the patgen log data. The RegCap data 
    will be used to fill in the fails which are missed by the broken registers.
    Once this object has been created the register reads for the broken registers 
    will use this FailsCache to determine the value of the register read operation.

    This cache object will be created and filled in the (first time LGPTR is written 
    to or FAILSD8, or FCNTLD are read) after the pattern burst is setup. 
    (FX1_PatternExec::ExecPrep) From that point on any reads of the broken registers 
    will use this FailsCache to get the contents of the register. 
    The beginning of the test execution will clear the fails data from the cache 
    and the first read of one of the cached registers will update the cache with the new contents.

    This caching mechanism will only be used for HS pins which use HFM modes, 
    all other pins will perform the normal read process. 
    The FailsCache object will be added to tpa context object.

 ***************************************************************************/

#if defined(PHASE_TPA_SIM) || 1

#include <tpa_test_context.h>

// Map Slot number to BoardArray position
static const int HSSlotMap[] = {
    -1, -1, -1, -1,
     0,  1,  2,  3, // Cage 0 slots  4,  5,  6,  7
    -1, -1, -1, -1,
     4,  5,  6,  7, // Cage 1 slots 12, 13, 14, 15,
    -1, -1, -1, -1,
     8,  9, 10, 11, // Cage 2 slots 20, 21, 22, 23
    -1, -1, -1, -1,
    12, 13, 14, 15  // Cage 3 slots 28, 29, 30, 31
};

// RegCap Error Codes
static const unsigned int WRONG_SCA_COUNT  = 1; // Expected 1 to 4 bytes of strobe count data. Found more than 4
static const unsigned int UNEXPECTED_CMD   = 2; // Expected 1 to 4 bytes of strobe count data. Got a CMD byte <cmd_byte> instead
static const unsigned int WRONG_FLD_COUNT  = 3; // Expected FLD count between <MIN_FLD_COUNT> and <MAX_FLD_COUNT>. Got <fld_count>
static const unsigned int WRONG_SCA_VALUE  = 4; // Expected SCA > 0. Got 0.
static const unsigned int UNEXPECTED_MEMALG= 5; // Got unsupported MEMALG command

// Regcap  constants
static const unsigned int sca_shift[] = { 0, 6, 12, 18 };
static const unsigned int sca_mask    =  0x0000003f;
static const unsigned int FLD_OFFSET    = 110;
static const unsigned int MIN_FLD_COUNT = 120;
static const unsigned int MAX_FLD_COUNT = 126;
static const unsigned int MAX_FLD_SIZE  = MAX_FLD_COUNT - FLD_OFFSET;

//--------------------------------------------------------
// Constructor
//--------------------------------------------------------
ev_FailsCache::ev_FailsCache() :
    LastLGPTR(-1),
    MaxFails(0)
{
    TR_DEBUG0 (EV_TEST_4GL_PATTERN, BIT_7, 0, "ev_FailsCache::ev_FailsCache");
    for (int i = 0; i <32; ++i) {
	int index = HSSlotMap[i];
	if (index != -1) {
	    BoardArray[index].SetParent(this);
	    BoardArray[index].SetFirstTesterChannel(i*MIN_PINS_PER_SEGMENT);
	}
    }
}

//--------------------------------------------------------
// Destructor
//--------------------------------------------------------
ev_FailsCache::~ev_FailsCache() 
{
    TR_DEBUG0 (EV_TEST_4GL_PATTERN, BIT_7, 0, "ev_FailsCache::~ev_FailsCache");
}

//--------------------------------------------------------
// Set dirty flag for each enabled board
//--------------------------------------------------------
void ev_FailsCache::
SetDirty(bool dirty)
{
    TR_DEBUG1 (EV_TEST_4GL_PATTERN, BIT_7, 0, "ev_FailsCache::SetDirty. dirty = %d", dirty);

    ev_CachedExecSetup &ev_ExecCache = GlobalSectionInfo.GetActiveSectionCachedExecSetup ();
    int num_FailCacheBoardEnabled = ev_ExecCache.GetNumFailCacheBoardEnabled ();
    for (int ii = 0; ii < num_FailCacheBoardEnabled; ii++) {
	int32 board_index = ev_ExecCache.FailCacheBoardEnabled (ii);
	if (ValidBoardIndex(board_index)) {
	    if (BoardArray[board_index].IsEnabled ()) {
		BoardArray[board_index].SetDirty (dirty);
	    } // if (BoardArray[board_index].IsEnabled ())
	} // if (board_index >= 0)
    } // for (int ii = 0; ...)
}

//--------------------------------------------------------
// Convert tester channel number to BoardArray index
//--------------------------------------------------------
int ev_FailsCache::
GetBoardIndexFromTesterChannel(int tch) const
{ 
    int index = -1;
    int slot = tch/MIN_PINS_PER_SEGMENT;
    if ((slot >= 0) && (slot < 32)) {
	index = HSSlotMap[slot]; // HSSlotMap returns -1 if slot is not PECHS
    }
    return index;
}

//--------------------------------------------------------
// Register exception for LGPTR
// This is reached only if lgptr_requested has bit 31 set
//--------------------------------------------------------
void ev_FailsCache::
WriteLGPTR(int tch, int32 lgptr_requested)
{
    TR_DEBUG2 (EV_TEST_4GL_PATTERN, BIT_7, 0, 
	       "ev_FailsCache::WriteLGPTR. tch = %d. lgptr_requested = 0x%08X", 
	       tch, lgptr_requested);

    LastLGPTR = lgptr_requested & 0x7FFFFFFF; // strip bit 31
    int index = GetBoardIndexFromTesterChannel(tch);
    if (ValidBoardIndex(index) && (BoardArray[index].IsEnabled()))
	BoardArray[index].WriteLGPTR(tch, LastLGPTR);
    else
	tr_write(LGPTR, 0, LastLGPTR);
}


//--------------------------------------------------------
//--------------------------------------------------------
void ev_FailsCache::ResetLastLGPTR() 
{ 
  LastLGPTR = -1; 
}


//--------------------------------------------------------
// Register exception for FCNTLD
//--------------------------------------------------------
int32 ev_FailsCache::
ReadFCNTLD(int tch)
{
    int32 fcntld = 0;
    int index = GetBoardIndexFromTesterChannel(tch);
    if (ValidBoardIndex(index) && BoardArray[index].IsEnabled() && LastLGPTR != -1) 
	fcntld = BoardArray[index].ReadFCNTLD(tch, LastLGPTR);
    else 
	fcntld = tr_read(FCNTLD, tch);
    
    TR_DEBUG2 (EV_TEST_4GL_PATTERN, BIT_7, 0, 
	       "ev_FailsCache::ReadFCNTLD. tch = %d. returned %d", tch, fcntld);

    return fcntld;
}

//--------------------------------------------------------
// Register exception for FAILSD8
//--------------------------------------------------------
int32 ev_FailsCache::
ReadFAILSD8(int tch)
{
    int32 failsd8 = 0;
    int index = GetBoardIndexFromTesterChannel(tch);
    if (ValidBoardIndex(index) && BoardArray[index].IsEnabled() && LastLGPTR != -1)
	failsd8 = BoardArray[index].ReadFAILSD8(tch, LastLGPTR);
    else
	failsd8 = tr_read(FAILSD8, tch);

    TR_DEBUG2 (EV_TEST_4GL_PATTERN, BIT_7, 0, 
	       "ev_FailsCache::ReadFAILSD8. tch = %d. returned 0x%08X", tch, failsd8);

    return failsd8;
}

//--------------------------------------------------------
// Register exception for BFCNT
//--------------------------------------------------------
int32 ev_FailsCache::
ReadBFCNT(int tch)
{
    int32 bfcnt = 0;
    int index = GetBoardIndexFromTesterChannel(tch);
    if (ValidBoardIndex(index) && BoardArray[index].IsEnabled())
	bfcnt = BoardArray[index].ReadBFCNT(tch);
    else
	bfcnt = tr_read(BFCNT, tch);

    TR_DEBUG2 (EV_TEST_4GL_PATTERN, BIT_7, 0, 
	       "ev_FailsCache::ReadBFCNT. tch = %d. returned %d", tch, bfcnt);

    return bfcnt;
}


// ***************************************************************************** 
// The following set of function deal with identifying potential phantom fails and
// providing the datalog engine with the mechanism to qualify the phantom fails as
// either a real fail or a fake fail (to be removed). The datalogger will interface
// with the evtc to obtain the address of the fail cycle and pass it back to the TPA
// service of the datalog to read the markers and pass them back into here. The goal
// is to see if the HFM cycle has a care (compare) marker on it or not. If not the
// fail is determined to be a fake fail and removed.
// The only need for this is because HFM mode uses the RegCap FPGA to find failing
// cycles for the channel C and D of each PatGen in HFM mode. There is a bug in PatGen
// which will cause it to not log if a failure is in the 'B' cycle on either the C or
// D channel and no failures in any A or B channel of the board. In evX8 mode this
// factors to the 7th and 8th cycle of eight (modulo) cycles. The RegCap understands
// that one of the two cycles failed creating the phantom condition in that one can
// be a valid fail and the other not.

#include <map>
#include <vector>

struct ev_FailLocStruct {
    int32 FailCount;							// fail cycle this record represents
    int NumPhantomBds;							// number of boards with phantom fail condition on this cycle
    std::vector<ev_BrdFailsCache::ev_FailsCacheData *> Fails; 		// pointers back into the FailsCache data structure
    int32 NonPHFailSites;						// per site flag indicating that there are non phantoms fails per cycle

    void Init(int32 cycle, int nbds) { FailCount = cycle; NumPhantomBds = 0; Fails.resize(nbds, NULL); NonPHFailSites = 0; }
    ev_FailLocStruct() : FailCount(0), NumPhantomBds(0), Fails(), NonPHFailSites(0) { }
    ev_FailLocStruct(const ev_FailLocStruct &ot) : FailCount(ot.FailCount), NumPhantomBds(ot.NumPhantomBds), Fails(ot.Fails), NonPHFailSites(ot.NonPHFailSites) { }
};

struct ev_FailSegStruct {
    int VSeg;								// virtual segment number this record represents
    std::map<int32, ev_FailLocStruct> MFails;				// array of failing cycle records mapped to fail cycle count
    std::vector<int32> FailCounts;					// list of fail cycles in the MFails map
};

static std::map<int, ev_FailSegStruct> ev_SegFails;
static bool ev_PhantomFailsDirty = true;
static std::vector<int> ev_FailingSegments;
static bool ev_CurrentPhantomFails = false;

void ev_FailsCache::
MarkPhantomDirty()
{
    ev_PhantomFailsDirty = true;
}
struct struct_CDStruct {
    unsigned16 Mask;
    int Chan;
} CDStruct[] =  {
    {    0x4, 		2 	},
    {    0x8, 		3 	},
    {    0x40, 		6 	},
    {    0x80, 		7 	},
    {    0x400, 	10 	},
    {    0x800, 	11 	},
    {    0x4000, 	14 	},
    {    0x8000, 	15 	}
};

//--------------------------------------------------------
// Constructor
//--------------------------------------------------------
ev_BrdFailsCache::ev_BrdFailsCache() :
    Parent(NULL),
    Enabled(false),
    Dirty(true),
    FirstTesterChannel(-1),
    FailsCacheSize(0),
    FailsCacheDataArray(sizeof(ev_FailsCacheData))
{
    TR_DEBUG0 (EV_TEST_4GL_PATTERN, BIT_7, 0, "ev_BrdFailsCache::ev_BrdFailsCache");
}

//--------------------------------------------------------
// Destructor
//--------------------------------------------------------
ev_BrdFailsCache::~ev_BrdFailsCache() 
{
    TR_DEBUG0 (EV_TEST_4GL_PATTERN, BIT_7, 0, "ev_BrdFailsCache::~ev_BrdFailsCache");
}

//--------------------------------------------------------
// Set the parent
//--------------------------------------------------------
void ev_BrdFailsCache::
SetParent(ev_FailsCache *parent) 
{ 
    TR_DEBUG0 (EV_TEST_4GL_PATTERN, BIT_7, 0, "ev_BrdFailsCache::SetParent");
    Parent = parent; 
}

//-------------------------------------------------------------------------
// Set the first tester channel
//-------------------------------------------------------------------------
void ev_BrdFailsCache::
SetFirstTesterChannel(int firstTesterChannel) 
{ 
    TR_DEBUG1 (EV_TEST_4GL_PATTERN, BIT_7, 0, 
	       "ev_BrdFailsCache::SetFirstTesterChannel = %d", firstTesterChannel);
    FirstTesterChannel = firstTesterChannel; 
}

//--------------------------------------------------------
// Update the board cache
//--------------------------------------------------------
void ev_BrdFailsCache::
UpdateCache()
{
    TR_DEBUG0 (EV_TEST_4GL_PATTERN, BIT_7, 0, "ev_BrdFailsCache::UpdateCache");

    if (IsDirty() && IsEnabled() && Parent != NULL) {
	SetDirty(false);
	Parent -> MarkPhantomDirty();
	FailsCacheSize = 0;
	FailsCacheDataArray.PreSize(2*GetMaxFails());    

	ReadRegCapData();
	if (TR_DEBUG (EV_TEST_4GL_PATTERN, BIT_7, 0)) {
	    DisplayFailsData();
	}

	ReadPatGenData();
	if (TR_DEBUG (EV_TEST_4GL_PATTERN, BIT_7, 0)) {
	    DisplayFailsData();
	}
    }
}


//--------------------------------------------------------
// Get pointer to fails cache data
//--------------------------------------------------------
ev_BrdFailsCache::ev_FailsCacheData* ev_BrdFailsCache::
GetFailsCacheData(int index)
{
    if ((index < 0) || (index >= FailsCacheSize))
	return NULL;
    return &(ev_FailsCacheData&)(FailsCacheDataArray[index]);
}

//--------------------------------------------------------
//--------------------------------------------------------
// Board Register exception for LGPTR
//--------------------------------------------------------
void ev_BrdFailsCache::
WriteLGPTR(int tch, int32 LastLGPTR)
{
    TR_DEBUG1 (EV_TEST_4GL_PATTERN, BIT_7, 0, 
	       "ev_BrdFailsCache::WriteLGPTR. tch = %d", tch); 

    UpdateCache();

    int32 lgptr_cached = GetLGPTR(LastLGPTR);
    if (lgptr_cached > -1 ) {
	tr_write(LGPTR, 0, lgptr_cached);
	TR_DEBUG1 (EV_TEST_4GL_PATTERN, BIT_7, 0, 
		   "  tr_write(LGPTR, 0, lgptr_cached = %d)", lgptr_cached);
    }
    else {
	tr_write(LGPTR, 0, LastLGPTR);
	TR_DEBUG1 (EV_TEST_4GL_PATTERN, BIT_7, 0, 
		   "  tr_write(LGPTR, 0, LastLGPTR = %d)", LastLGPTR);
    }
}

//--------------------------------------------------------
// Board Register exception for FCNTLD
//--------------------------------------------------------
int32 ev_BrdFailsCache::
ReadFCNTLD(int tch, int LastLGPTR)
{
    UpdateCache();

    int32 fcntld = 0;
    int32 fcntld_cached = GetFailCount(LastLGPTR); 
    if (fcntld_cached != -1)
	fcntld = (fcntld_cached+1) >> 1;
    else
	fcntld = tr_read(FCNTLD, tch);

    TR_DEBUG2 (EV_TEST_4GL_PATTERN, BIT_7, 0, 
	       "ev_BrdFailsCache::ReadFCNTLD. tch = %d. returned %d", tch, fcntld);

    return fcntld;
}

//--------------------------------------------------------
// Board Register exception for FAILSD8
//--------------------------------------------------------
int32 ev_BrdFailsCache::
ReadFAILSD8(int tch, int LastLGPTR)
{
    UpdateCache();

    int32 failsd8 = 0;
    int32 lgptr_cached = GetLGPTR(LastLGPTR);
    if (lgptr_cached == -1) {
	// If the LGPTR entry is -1, the fail was not logged by the patgen logs. 
	// In this case we need to create fail information for all failing pins in the fail entry 
	// (fail CT3 and CT4 for the failing pins) and return that value.

	unsigned16 failing_pins_shift = (tch & 0x8);

	unsigned16 failing_pins = GetFailingPins(LastLGPTR);
	unsigned16 failing_pins_byte = (failing_pins >> failing_pins_shift) & 0xFF;
	if (failing_pins_byte != 0) {
	    if (failing_pins_byte & 0x4)
		failsd8 |= 0x00000040;
	    if (failing_pins_byte & 0x8)
		failsd8 |= 0x00004000;
	    if (failing_pins_byte & 0x40)
		failsd8 |= 0x00400000;
	    if (failing_pins_byte & 0x80)
		failsd8 |= 0x40000000;
	}

	failing_pins = GetFailingPins2(LastLGPTR);
	failing_pins_byte = (failing_pins >> failing_pins_shift) & 0xFF;
	if (failing_pins_byte != 0) {
	    if (failing_pins_byte & 0x4)
		failsd8 |= 0x00000080;
	    if (failing_pins_byte & 0x8)
		failsd8 |= 0x00008000;
	    if (failing_pins_byte & 0x40)
		failsd8 |= 0x00800000;
	    if (failing_pins_byte & 0x80)
		failsd8 |= 0x80000000;
	}
    }
    else {
      failsd8 = tr_read(FAILSD8, tch);
    }

    TR_DEBUG2 (EV_TEST_4GL_PATTERN, BIT_7, 0, 
	       "ev_BrdFailsCache::ReadFAILSD8. tch = %d. returned 0x%08X", tch, failsd8);

    return failsd8;
}

//--------------------------------------------------------
// Board Register exception for BFCNT
//--------------------------------------------------------
int32 ev_BrdFailsCache::
ReadBFCNT(int tch)
{
    // Use REGCAP CAPMBFC Board fail count instead of 
    // Control PATI BFCNT Board fail count.
    int32 bfcnt = tr_read(CAPMBFC, tch);

    TR_DEBUG2 (EV_TEST_4GL_PATTERN, BIT_7, 0, 
	       "ev_BrdFailsCache::ReadBFCNT. tch = %d. returned %d", tch, bfcnt);

    return bfcnt; 
}

//--------------------------------------------------------
// Get fails cache lgptr
//--------------------------------------------------------
int32 ev_BrdFailsCache::
GetLGPTR(int index)
{
    int32 lgptr = -2; // -2 indicates that fcdptr == NULL
    const ev_FailsCacheData* fcdptr = GetFailsCacheData(index);   
    if (fcdptr != NULL)
	lgptr = fcdptr->lgptr; // returns -1 (PatgenMissed it) OR 0, 1, 2, ... (PatGen got it)

    TR_DEBUG2 (EV_TEST_4GL_PATTERN, BIT_7, 0, 
	       "ev_BrdFailsCache::GetLGPTR. index = %d returned %d", 
	       index, lgptr);

    return lgptr;
}

//--------------------------------------------------------
// Get fails cache fails_count
//--------------------------------------------------------
int32 ev_BrdFailsCache::
GetFailCount(int index)
{
    int32 fail_count = -1; // -1 indicates that fcdptr == NULL
    const ev_FailsCacheData* fcdptr = GetFailsCacheData(index);   
    if (fcdptr != NULL)
	fail_count = fcdptr->fail_count; // returns 1,2,3,...

    TR_DEBUG2 (EV_TEST_4GL_PATTERN, BIT_7, 0, 
	       "ev_BrdFailsCache::GetFailCount. index = %d returned %d", 
	       index, fail_count);

    return fail_count;
}

//--------------------------------------------------------
// Get fails cache failing_pins
//--------------------------------------------------------
unsigned16 ev_BrdFailsCache::
GetFailingPins(int index)
{
    unsigned16 failing_pins = 0; // 0 indicates no failing pins
    const ev_FailsCacheData* fcdptr = GetFailsCacheData(index);   
    if (fcdptr != NULL)
	failing_pins = fcdptr->failing_pins; // returns 0,1,2,...0xFFFF

    TR_DEBUG2 (EV_TEST_4GL_PATTERN, BIT_7, 0, 
	       "ev_BrdFailsCache::GetFailingPins. index = %d returned 0x%04X", 
	       index, failing_pins);

    return failing_pins;
}

unsigned16 ev_BrdFailsCache::
GetFailingPins2(int index)
{
    unsigned16 failing_pins = 0; // 0 indicates no failing pins
    const ev_FailsCacheData* fcdptr = GetFailsCacheData(index);   
    if (fcdptr != NULL)
	failing_pins = fcdptr->failing_pins2; // returns 0,1,2,...0xFFFF

    TR_DEBUG2 (EV_TEST_4GL_PATTERN, BIT_7, 0, 
	       "ev_BrdFailsCache::GetFailingPins2. index = %d returned 0x%04X", 
	       index, failing_pins);

    return failing_pins;
}

//--------------------------------------------------------
// Set this board dirty
//--------------------------------------------------------
void ev_BrdFailsCache::
SetDirty(bool dirty) 
{ 
    TR_DEBUG1 (EV_TEST_4GL_PATTERN, BIT_7, 0, 
	       "ev_BrdFailsCache::SetDirty. dirty = %d", dirty);
    Dirty = dirty;
    if (Dirty == true) {
        // CAPADDR: Capture Memory Address
        // Reset read/write pointers to beginning of memory
        evReg.Write(CAPADDR, FirstTesterChannel, 0);
    } // if (Dirty == true)
}

//--------------------------------------------------------
// Get max fails from parent
//--------------------------------------------------------
int ev_BrdFailsCache::
GetMaxFails() 
{ 
    if (Parent != NULL)
	return Parent->GetMaxFails(); 
    return 0;
}

//--------------------------------------------------------
// Read reg cap data
//--------------------------------------------------------
void ev_BrdFailsCache::
ReadRegCapData()
{
    TR_DEBUG0 (EV_TEST_4GL_PATTERN, BIT_7, 0, "ev_BrdFailsCache::ReadRegCapData");
    ev_RegCapFailsReader regCapFailsReader;
    regCapFailsReader.ReadData(*this); // ignore return status 
}

//--------------------------------------------------------
// Read pat gen data
//--------------------------------------------------------
void ev_BrdFailsCache::
ReadPatGenData()
{
    TR_DEBUG0 (EV_TEST_4GL_PATTERN, BIT_7, 0, "ev_BrdFailsCache::ReadPatGenData");
    ev_PatGenFailsReader patGenFailsReader;
    patGenFailsReader.ReadData(*this); // ignore return status 
}

//--------------------------------------------------------
// Add a reg cap fail. return true if we reached max fails
//--------------------------------------------------------
bool ev_BrdFailsCache::
AddRegCapFail (int32 fail_count, unsigned16 failing_pins)
{
    TR_DEBUG2 (EV_TEST_4GL_PATTERN, BIT_7, 0, 
	       "ev_BrdFailsCache::AddRegCapFail. fail_count = %08d  failing_pins = 0x%04X", 
	       fail_count, failing_pins);

    int maxCacheSize = 2*GetMaxFails(); // We are storing 2 entries for each regcap failure
    if (FailsCacheSize >= maxCacheSize)
	return true; // we maxed out

    int nextIndex = FailsCacheSize;

    bool thisFailCountIsOdd = (bool)(fail_count & 1); // Need to add odd/even pairs
    if (nextIndex == 0) { 
	// just starting. Create entries 0 and 1
	FailsCacheSize += 2;
	if (thisFailCountIsOdd) {
	    ev_FailsCacheData &fcd0 = (ev_FailsCacheData&)(FailsCacheDataArray[0]); // insert the real odd entry
	    fcd0.fail_count = fail_count;
	    fcd0.failing_pins = failing_pins; // only set failing pins for real failure
	    fcd0.failing_pins2 = failing_pins; // set pins representing T4 as well
	    fcd0.lgptr = -1;

	    ev_FailsCacheData &fcd1 = (ev_FailsCacheData&)(FailsCacheDataArray[1]); // fluff an even entry
	    fcd1.fail_count = fail_count+1;
	    fcd1.failing_pins = 0; // only set failing pins for real failure
	    fcd1.failing_pins2 = 0; // only set failing pins for real failure
	    fcd1.lgptr = -1;
	}
	else { // !thisFailCountIsOdd
	    ev_FailsCacheData &fcd0 = (ev_FailsCacheData&)(FailsCacheDataArray[0]); // fluff an odd entry
	    fcd0.fail_count = fail_count-1;
	    fcd0.failing_pins = 0; // only set failing pins for real failure
	    fcd0.failing_pins2 = 0; // only set failing pins for real failure
	    fcd0.lgptr = -1;

	    ev_FailsCacheData &fcd1 = (ev_FailsCacheData&)(FailsCacheDataArray[1]); // insert the real even entry
	    fcd1.fail_count = fail_count;
	    fcd1.failing_pins = failing_pins; // only set failing pins for real failure
	    fcd1.failing_pins2 = failing_pins; // set pins representing T4 as well
	    fcd1.lgptr = -1;
	}
    }
    else { // nextIndex = 2,4,6...
	if (thisFailCountIsOdd) {
	    FailsCacheSize += 2;
	    ev_FailsCacheData &fcd0 = (ev_FailsCacheData&)(FailsCacheDataArray[nextIndex]); // insert the real odd entry
	    fcd0.fail_count = fail_count;
	    fcd0.failing_pins = failing_pins; // only set failing pins for real failure
	    fcd0.failing_pins2 = failing_pins; // set pins representing T4 as well
	    fcd0.lgptr = -1;

	    ev_FailsCacheData &fcd1 = (ev_FailsCacheData&)(FailsCacheDataArray[nextIndex+1]); // fluff an even entry
	    fcd1.fail_count = fail_count+1;
	    fcd1.failing_pins = 0; // only set failing pins for real failure
	    fcd1.failing_pins2 = 0; // only set failing pins for real failure
	    fcd1.lgptr = -1;
	}
	else { // !thisFailCountIsOdd
	    // Get the previous entry (guaranteed to exist)
	    ev_FailsCacheData &fcdPrev = (ev_FailsCacheData&)(FailsCacheDataArray[nextIndex-1]);
	    if (fcdPrev.fail_count == fail_count) { 
		// the previous entry was fluffed. just over-write the failing pins
		fcdPrev.failing_pins = failing_pins; 
	    }
	    else { // the previous entry was not fluffed
		FailsCacheSize += 2;
		ev_FailsCacheData &fcd0 = (ev_FailsCacheData&)(FailsCacheDataArray[nextIndex]); // fluff an odd entry
		fcd0.fail_count = fail_count-1;
		fcd0.failing_pins = 0; // only set failing pins for real failure
		fcd0.failing_pins2 = 0; // only set failing pins for real failure
		fcd0.lgptr = -1;

		ev_FailsCacheData &fcd1 = (ev_FailsCacheData&)(FailsCacheDataArray[nextIndex+1]); // insert the real even entry
		fcd1.fail_count = fail_count;
		fcd1.failing_pins = failing_pins; // only set failing pins for real failure
	    	fcd1.failing_pins2 = failing_pins; // set pins representing T4 as well
		fcd1.lgptr = -1;
	    }
	}
    }
    if (FailsCacheSize >= maxCacheSize)
	return true; // we maxed out
    else
	return false; // we haven't maxed out
}

//--------------------------------------------------------
// Add a pat gen fail. return true if we reached max fails
//--------------------------------------------------------
bool ev_BrdFailsCache::
AddPatGenFail (int32 fail_count, int32 lgptr)
{
    TR_DEBUG2 (EV_TEST_4GL_PATTERN, BIT_7, 0, 
	       "ev_BrdFailsCache::AddPatGenFail. fail_count = %08d  lgptr = %+08d", 
	       fail_count, lgptr);

    // Find the row with this fail_count inserted during AddRegCapFail.
    // Set failing_pins to 0 and overwrite the -1 lgptr with patgen lgptr.
    //
    bool foundFailCount = false;
    for (int i = 0; i < FailsCacheSize; ++i) {
	ev_FailsCacheData &fcd = (ev_FailsCacheData&)(FailsCacheDataArray[i]);
	if (fcd.fail_count == fail_count) {
	    fcd.failing_pins = 0;
	    fcd.lgptr = lgptr;
	    foundFailCount = true;
	    break;
	}
    }

    if (foundFailCount) // If the hw and sw are working correctly we return here
	return false; // we haven't maxed out

    // If the fails is not found in the cache (indicative of h/w error or programming error)
    // insert the fail in the cache at proper location (up to MaxFails).
    //
    int maxCacheSize = 2*GetMaxFails(); // We are storing 2 entries for each regcap failure
    if (FailsCacheSize >= maxCacheSize)
	return true; // we maxed out

    bool thisFailCountIsOdd = (bool)(fail_count & 1); // Need to add odd/even pairs
    for (int i = 0; i < maxCacheSize; ++i) {
	ev_FailsCacheData &fcd = (ev_FailsCacheData&)(FailsCacheDataArray[i]);
	if ((i >= FailsCacheSize) || (fail_count < fcd.fail_count)) { 
	    // we found the place where regcap missed this fail count
	    if ((i < FailsCacheSize) && (fail_count < fcd.fail_count)) {
		// We only need to Skootch in entries i and i+1 if we are inserting
		FailsCacheDataArray.Skootch(i);
		FailsCacheDataArray.Skootch(i+1);
	    }
	    FailsCacheSize += 2;
	    if (thisFailCountIsOdd) {
		ev_FailsCacheData &fcd0 = (ev_FailsCacheData&)(FailsCacheDataArray[i]); // insert the real odd entry
		fcd0.fail_count = fail_count;
		fcd0.failing_pins = 0;
		fcd0.failing_pins2 = 0;
		fcd0.lgptr = lgptr;

		ev_FailsCacheData &fcd1 = (ev_FailsCacheData&)(FailsCacheDataArray[i+1]); // fluff an even entry
		fcd1.fail_count = fail_count+1;
		fcd1.failing_pins = 0;
		fcd1.failing_pins2 = 0;
		fcd1.lgptr = lgptr+1;
	    }
	    else { // !thisFailCountIsOdd
		ev_FailsCacheData &fcd0 = (ev_FailsCacheData&)(FailsCacheDataArray[i]); // fluff an odd entry
		fcd0.fail_count = fail_count-1;
		fcd0.failing_pins = 0;
		fcd0.failing_pins2 = 0;
		fcd0.lgptr = lgptr-1;

		ev_FailsCacheData &fcd1 = (ev_FailsCacheData&)(FailsCacheDataArray[i+1]); // insert the real even entry
		fcd1.fail_count = fail_count;
		fcd1.failing_pins = 0;
		fcd1.failing_pins2 = 0;
		fcd1.lgptr = lgptr;
	    }
	    break; // All done inserting the missed failure!
	}
    }
    if (FailsCacheSize >= maxCacheSize)
	return true; // we maxed out
    else
	return false; // we haven't maxed out
}

//--------------------------------------------------------
// Debug output
//--------------------------------------------------------
void ev_BrdFailsCache::
DisplayFailsData()
{
    if (TR_DEBUG (EV_TEST_4GL_PATTERN, BIT_7, 0)) {
	printf("ev_BrdFailsCache::DisplayFailsData.\n");
	printf("  Enabled = %s. Dirty = %s. SlotNumber = %d. FirstTesterChannel = %d. MaxFails = %d.\n",
	       Enabled ? "true" : "false",
	       Dirty ? "true" : "false",
	       GetSlotNumber(),
	       GetFirstTesterChannel(),
	       GetMaxFails());
	   
	printf("  FailsCacheData\n");

	for (int i=0; i<FailsCacheSize; i++) {
	    ev_FailsCacheData &failsCacheData = (ev_FailsCacheData&)(FailsCacheDataArray[i]);

	    printf("  i = %03d failsCacheData.fail_count = %08d  failsCacheData.failing_pins = 0x%04X  failsCacheData.lgptr = %+08d\n",
		      i,       failsCacheData.fail_count,        failsCacheData.failing_pins,          failsCacheData.lgptr);
	}
    }
}

//--------------------------------------------------------
// Constructor
//--------------------------------------------------------
ev_RegCapFailsReader::ev_RegCapFailsReader() :
    MaxFails(0),
    FirstTesterChannel(-1)
{
    TR_DEBUG0 (EV_TEST_4GL_PATTERN, BIT_7, 0, "ev_RegCapFailsReader::ev_RegCapFailsReader");
}

//--------------------------------------------------------
// Destructor
//--------------------------------------------------------
ev_RegCapFailsReader::~ev_RegCapFailsReader()
{
    TR_DEBUG0 (EV_TEST_4GL_PATTERN, BIT_7, 0, "ev_RegCapFailsReader::~ev_RegCapFailsReader");
}

//--------------------------------------------------------
// Read reg cap data
//--------------------------------------------------------
ev_HardwareFailsStatus ev_RegCapFailsReader::
ReadData(ev_BrdFailsCache &BFCache)
{
    TR_DEBUG0 (EV_TEST_4GL_PATTERN, BIT_7, 0, "ev_RegCapFailsReader::ReadData");
    FirstTesterChannel = BFCache.GetFirstTesterChannel();

    unsigned32 bufSize = GetCapBufNumBytes();
    TR_DEBUG1 (EV_TEST_4GL_PATTERN, BIT_7, 0, "  GetCapBufNumBytes returned %d", bufSize);
    if(bufSize < 1)
	return status_ok;

    bool done_processing = false; // True when the regcap cache has been exhausted or we have read MaxFails
    int32 fail_count = 0; // number of regcap entries in the table
    ev_HardwareFailsStatus status = status_ok;
    EV_DTable dtable[MAX_FLD_SIZE];

    // Call the state machine to set initial values and retrieve the initial RegCap entry
    status = Decompress(dtable, bufSize, fail_count);
    if(status != status_ok) {
        return status;
    }

    // Was the regcap cache empty?
    if(fail_count <= 0) {
        return status_ok;
    }

    while(!done_processing) {
        
        // Did we get a dtable entry?
        if(fail_count > 0) {
            status = ProcessDataTable(dtable, fail_count, BFCache);
            if(status != status_ok) {
                return status;
            }
        }

        // Continue calling the state machine until all regcap entries have been exhausted
        status = Decompress(dtable, 0, fail_count);        
        if(status != status_ok) {
            return status;
        }

        if(fail_count <= 0) {
            // Regcap entries exhausted
            done_processing = true;
        }
    }

    return status_ok;
}

//--------------------------------------------------------
// Get the number of reg cap bytes
//--------------------------------------------------------
unsigned32 ev_RegCapFailsReader::
GetCapBufNumBytes()
{
   return evReg.Read(CAPMWBC, FirstTesterChannel);
}

//-------------------------------------------------------------------------
// Read regcap byte and increment byte counter
//-------------------------------------------------------------------------
unsigned char ev_RegCapFailsReader::
GetByte(unsigned32 &bcount)
{
    TR_DEBUG1 (EV_TEST_4GL_PATTERN, BIT_7, 0, 
	       "ev_RegCapFailsReader::GetByte. bcount = %d", bcount);

    static unsigned32 capdata = 0; // only bits 15..0 are used
    unsigned char rbyte = 0;
    if (bcount % 2) {
	rbyte = static_cast<unsigned char>(0xFF & ((capdata & 0x0000FF00) >> 8));
    }
    else {
	capdata = evReg.Read(CAPDATA, FirstTesterChannel);
	TR_DEBUG2 (EV_TEST_4GL_PATTERN, BIT_7, 0, 
		   "  evReg.Read(CAPDATA, %d) = 0x%08X", FirstTesterChannel, capdata);
	rbyte = static_cast<unsigned char>(0xFF & (capdata & 0x000000FF));
    }
    TR_DEBUG1 (EV_TEST_4GL_PATTERN, BIT_7, 0, "  rbyte = 0x%02X", rbyte);
    bcount++;
    return rbyte;
}

//------------------------------------------------------------------
// Decompress
//
// Args:
//    EV_DTable * dtable - a returned data table consisting of index/data pairs.
//                         fail_count gives the size of the table.
//                         Only valid if fail_count > 0
//    unsigned32 rcMemSz - regcap memory size.
//                         only used on first call
//    int & fail_count   - if 0 then done. if > 0 then setting dtable
// 
// Ret:
//    status_ok          - all is well
//    status_mem_corrupt - regcap memory is corrupt
//
//------------------------------------------------------------------
ev_HardwareFailsStatus ev_RegCapFailsReader::
Decompress(EV_DTable *dtable, unsigned32 rcMemSz, int32 &fail_count)
{
    TR_DEBUG0 (EV_TEST_4GL_PATTERN, BIT_7, 0, "ev_RegCapFailsReader::Decompress");

    // The static variables are initialized only when we start a new RegCapMem table
    static unsigned32   sca;
    static unsigned32   bcount;    // Even/odd byte counter
    static unsigned32   memsz;

    // A non-zero regcap size means we are just starting and need to initialize everything
    if(rcMemSz) {
        sca    = 0;
        bcount = 0;
        memsz = rcMemSz;
	evReg.Write(CAPADDR, FirstTesterChannel, 0); // Reset read/write pointers to beginning of memory
    }

    unsigned short fail_data;
    fail_count = 0;

    // We always start with fail_data, get the low byte first, and then the high byte
    fail_data  = GetByte(bcount);
    fail_data |= GetByte(bcount) << 8;

    // Check to see if RegCap memory has been exhausted
    if(bcount >= memsz) {
        fail_count = 0;
        return status_ok;
    }

    // If fail_data == 0 then we are either reading pad bytes or
    // processing an unsupported MemAlg
    if(fail_data == 0) {
	if((memsz - bcount) < 8) {
	    fail_count = 0;
	    return status_ok;
	}

	// Error messages are not allowed in tpa
	TR_DEBUG3 (EV_TEST_4GL_PATTERN, BIT_7, 0, 
		   "Unable to complete the Regcap FOM operation. "
		   "The data obtained from the hardware is invalid. "
		   "Internal error code %02d %s at line %d", 
		   UNEXPECTED_MEMALG, __FILE__, __LINE__);

	return status_mem_corrupt;
    }

    // Get SCA. SCA change data can be from 1 to 4 bytes
    // plus an optional command byte for FLD.
    // Note: RPT is not supported in 16 pin mode.
    unsigned int   sca_bytes = 0;
    unsigned short sca_bits;
    bool           sca_continue;
    bool           sca_cmd;
    
    do {
        sca_bits = GetByte(bcount);
        sca_cmd = (0x80 & sca_bits) != 0;

        if((sca_bytes == 0) && (sca_cmd)) {

	    // Error messages are not allowed in tpa
	    TR_DEBUG4 (EV_TEST_4GL_PATTERN, BIT_7, 0, 
		       "Unable to complete the Regcap FOM operation. "
		       "The data obtained from the hardware is invalid. "
		       "Internal error code %02d-0x%02X %s at line %d", 
		       UNEXPECTED_CMD, sca_bits, __FILE__, __LINE__);

            return status_mem_corrupt;
        }

        // If sca_cmd == true then sca_bits contains a command rather than further SCA data.
        // In this case we want to break out of the loop to prevent the command from being
        // interpreted as SCA.
        if(sca_cmd) break;

        if((sca_bytes > 3)) {

	    // Error messages are not allowed in tpa
	    TR_DEBUG3 (EV_TEST_4GL_PATTERN, BIT_7, 0, 
		       "Unable to complete the Regcap FOM operation. "
		       "The data obtained from the hardware is invalid. "
		       "Internal error code %02d %s at line %d", 
		       WRONG_SCA_COUNT, __FILE__, __LINE__);

            return status_mem_corrupt;
        }

        // Replace existing bits with those just read
        sca &= ~(sca_mask << sca_shift[sca_bytes]);
        sca |= (sca_bits & sca_mask) << sca_shift[sca_bytes];
        sca_continue = (0x40 & sca_bits) != 0;
        sca_bytes++;
    } while(sca_continue);

    // If sca_cmd is true then we can expect an FLD command,
    // but if not set then fail_data can be added to the table alone.
    if(!sca_cmd) {
        // The table will contain 1 fail
        fail_count = 1;

        dtable[0].sca_num = sca;
        dtable[0].fail_data = fail_data;

        // Make sure it is valid sca number
        if((dtable[0].sca_num == 0)) {

	    // Error messages are not allowed in tpa
	    TR_DEBUG3 (EV_TEST_4GL_PATTERN, BIT_7, 0, 
		       "Unable to complete the Regcap FOM operation. "
		       "The data obtained from the hardware is invalid. "
		       "Internal error code %02d %s at line %d", 
		       WRONG_SCA_VALUE, __FILE__, __LINE__);

            return status_mem_corrupt;
        }
        
        return status_ok;
    }

    // If we got here then we are processing an FLD command.
    // An FLD N command means that this cycle and the following N-1 cycles (2*N-2bytes) 
    // contain only fail_data with the SCA incremented by 1 for each one for 16 pin mode. 
    // No SCA or CMD bytes follow the fail_data. 
    // Valid values of N = 10 .. 16 (CMD[6:0] = 120 .. 126).
    
    unsigned int cmd_count = sca_bits & 0x7f;

    // Verify that the command count is valid for 16 pin mode
    if(((cmd_count < MIN_FLD_COUNT) || (cmd_count > MAX_FLD_COUNT))) {

	// Error messages are not allowed in tpa
	TR_DEBUG6 (EV_TEST_4GL_PATTERN, BIT_7, 0, 
		   "Unable to complete the Regcap FOM operation. "
		   "The data obtained from the hardware is invalid. "
		   "Internal error code %02d-%d-%d-%d %s at line %d",
		   WRONG_FLD_COUNT, MIN_FLD_COUNT, MAX_FLD_COUNT, cmd_count, __FILE__, __LINE__);

        return status_mem_corrupt;
    }

    // Extract the number of fld cycles
    unsigned int num_fld_cycles = cmd_count - FLD_OFFSET;

    dtable[0].sca_num = sca++;
    dtable[0].fail_data = fail_data;

    // Make sure it is valid sca number
    if((dtable[0].sca_num == 0)) {

	// Error messages are not allowed in tpa
	TR_DEBUG3 (EV_TEST_4GL_PATTERN, BIT_7, 0, 
		   "Unable to complete the Regcap FOM operation. "
		   "The data obtained from the hardware is invalid. "
		   "Internal error code %02d %s at line %d", 
		   WRONG_SCA_VALUE, __FILE__, __LINE__);

        return status_mem_corrupt;
    }
        
    fail_count++;

    for(unsigned int fidx = 1; fidx < num_fld_cycles; fidx++) {
        if (fidx >= MAX_FLD_SIZE) {

	    // Error messages are not allowed in tpa
	    TR_DEBUG3 (EV_TEST_4GL_PATTERN, BIT_7, 0, 
		       "Unable to complete the Regcap FOM operation. "
		       "The data obtained from the hardware is invalid. "
		       "Internal error code %02d %s at line %d", 
		       WRONG_FLD_COUNT, __FILE__, __LINE__);

	    return status_mem_corrupt;
	}
        fail_data  = GetByte(bcount);
        fail_data |= GetByte(bcount) << 8;

        dtable[fidx].sca_num = sca++;
        dtable[fidx].fail_data = fail_data;
        fail_count++; 
    }

    return status_ok;
}

//------------------------------------------------------------------
// Process a data table fail entry
//------------------------------------------------------------------
ev_HardwareFailsStatus ev_RegCapFailsReader::
ProcessDataTable(EV_DTable *dtable, unsigned32 fail_count, ev_BrdFailsCache &BFCache)
{
    ev_HardwareFailsStatus status = status_ok;
    bool done = false;
    for( unsigned32 tidx = 0; tidx < fail_count; ++tidx) {
        if (tidx >= MAX_FLD_SIZE) {
	    // Error messages are not allowed in tpa
	    TR_DEBUG3 (EV_TEST_4GL_PATTERN, BIT_7, 0, 
		       "Unable to complete the Regcap FOM operation. "
		       "The data obtained from the hardware is invalid. "
		       "Internal error code %02d %s at line %d", 
		       WRONG_FLD_COUNT, __FILE__, __LINE__);

	    status = status_mem_corrupt;
	    break;
	}
        if (dtable[tidx].fail_data == 0) 
	    continue;
       
	done = BFCache.AddRegCapFail(dtable[tidx].sca_num, dtable[tidx].fail_data);
	if (done) {
	    status = status_done;
	    break;
	}
    }
    return status;
}

//--------------------------------------------------------
// Constructor
//--------------------------------------------------------
ev_PatGenFailsReader::ev_PatGenFailsReader()
{
    TR_DEBUG0 (EV_TEST_4GL_PATTERN, BIT_7, 0, "ev_PatGenFailsReader::ev_PatGenFailsReader");
}

//--------------------------------------------------------
// Destructor
//--------------------------------------------------------
ev_PatGenFailsReader::~ev_PatGenFailsReader()
{
    TR_DEBUG0 (EV_TEST_4GL_PATTERN, BIT_7, 0, "ev_PatGenFailsReader::~ev_PatGenFailsReader");
}

//--------------------------------------------------------
// Read PatGen data
//--------------------------------------------------------
ev_HardwareFailsStatus ev_PatGenFailsReader::
ReadData(ev_BrdFailsCache &BFCache)
{
    TR_DEBUG0 (EV_TEST_4GL_PATTERN, BIT_7, 0, "ev_PatGenFailsReader::ReadData");

    // Use tr_write to write LGPTR directly to bypass the register exception.
    // Use tr_read to read BFCNT, FCNTLD and FAILSD8 directly to bypass the register exceptions.

    int32 tch = BFCache.GetFirstTesterChannel();
    
    int32 bfcnt = tr_read(BFCNT, tch);
    TR_DEBUG1 (EV_TEST_4GL_PATTERN, BIT_7, 0, "  tr_read(BFCNT, tch) returned %d", bfcnt);

    if (bfcnt < 1)
	return status_done;

    int32 lgptr = 0;
    bool done = false;
    for (int ii = 0; ii < bfcnt; ii++) {
	for (int LogPair = 0; LogPair < 2; LogPair++) {
	    tr_write (LGPTR, tch, lgptr);
	    int32 fcntld = tr_read (FCNTLD, tch);
	    int32 RegCapCount = 2*fcntld;
	    if ((lgptr & 1) == 0)
		RegCapCount -= 1;
	    done = BFCache.AddPatGenFail (RegCapCount, lgptr);
	    if (done)
		return status_done;
	    lgptr++;
	}
    }
    return status_ok; 
}

#endif	// #if defined(PHASE_TPA_SIM) || defined(PHASE_TPA)X

/* ***************************************************************************** */
