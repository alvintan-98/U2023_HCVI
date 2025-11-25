#include <stdlib.h>
#include <alloca.h>
#include <TestProg_Stage3.hxx>
#include <PatSetup.hxx>
#include <tester_struct.h>


#define ALT_MAX_CPM_MEMORY_KEY "EV_LIMIT_CPM_MEMORY_USAGE"
#define FORCE_CPM_PATTERN_OVERLAY "EV_FORCE_CPM_PATTERN_OVERLAY"

EV_TestProg_Stage3::
EV_TestProg_Stage3 () :  CTMUTransactionCount(1), HardwareDecompression(0), PatSetupTimingCachePtr (), 
			 FLMYLookups(BASE_SHMINFO), HsioMemoryManagerPtr ()
{
    EV_CURTP->Stage2()->SetSupportsUserSegments(TRUE); // Vx6 does support multiple segments
    EV_CURTP->Stage2()->SetUserSegmentMode(); // Vx6 will always use segments.
//    PatternManager *pat_mgr = new(BASE_SHARED_SHMINFO) PatternManager ();
//    PatternMgrPtr = *pat_mgr;
    memset (TableCreated, char (0), sizeof (TableCreated));

    for (int ii = 0; ii < EV_MAX_NUM_BASE_PERIODS; ii++) {
   	BasePeriod[ii] = 0.0;
	BaseTick[ii] = 1.0;
	HalfBaseTick[ii] = 0.5;
    } 

    EVP_ExecModeIterator ExecModes;
    while (ExecModes.Next()) {
        EVP_ExecutionMode exec_mode = ExecModes.GetExecMode();
	DriveTablePtr[exec_mode].SetNull();
	CompareTablePtr[exec_mode].SetNull();
	CombinedTablePtr[exec_mode].SetNull();
    }
    RevBCTGen = TRUE;
    TG4Fixed = TRUE;

    // setup a resonable base period vale so TimeToTicks and TicksToTime works.
    SetBasePeriod(1.0e-9,0);

}

EV_TestProg_Stage3::
~EV_TestProg_Stage3 ()
{
    EVP_ExecModeIterator ExecModes;
    while (ExecModes.Next()) {
        EVP_ExecutionMode exec_mode = ExecModes.GetExecMode();
	if (TableCreated[exec_mode]) {
	    if (!DriveTablePtr[exec_mode].IsNull()) {
		delete DriveTablePtr[exec_mode].dref ();
	    }
	    if (!CompareTablePtr[exec_mode].IsNull()) {
		delete CompareTablePtr[exec_mode].dref ();
	    }
	    if (!CombinedTablePtr[exec_mode].IsNull()) {
		delete CombinedTablePtr[exec_mode].dref ();
	    }
	}
    }
}

EV_TestProg_Stage3*
CreateTestProgStage3(const ev_ShmDebugInfo &debugInfo)
{
    return new(debugInfo) EV_TestProg_Stage3;
}

void
EV_TestProg_Stage3::
SetBasePeriod (double base_per, int which)
{
    if ((which >= 0) && (which < EV_MAX_NUM_BASE_PERIODS)) {
   	BasePeriod[which] = base_per;   //Set new base period
				/* The base tick may need to go tester specific
				   in the future. But the present resolution is good
				   for VX250 through VX6. */
   	BaseTick[which] = base_per / (0x1 << 18); // Approx 76.294 fS resolution 
                                                 // with a 20nS base period (50MHz clock)	
   	if (BaseTick[which] == 0.0) BaseTick[which] = 1.0;	/* Just trying to stay robust */
   	HalfBaseTick[which] = BaseTick[which] / 2.0;
   	CTMUTransactionCount++;  //Increment CTMU transaction count
    }
}

int64 EV_TestProg_Stage3::
TimeToTicks (double value, int which)
{
    if ((which < 0) || (which >= EV_MAX_NUM_BASE_PERIODS)) which = 0;
    int64 ret = (int64)((value + HalfBaseTick[which]) / BaseTick[which]);
    return ret;
}

double EV_TestProg_Stage3::
TicksToTime (int64 value, int which)
{
    if ((which < 0) || (which >= EV_MAX_NUM_BASE_PERIODS)) which = 0;
    double ret = value * BaseTick[which];
    return ret;
}

void
EV_TestProg_Stage3::
IncCTMUTransactionCount()
{
   CTMUTransactionCount++;  //Increment CTMU transaction count
}


// ---------------------------------------------------------------------------

void EV_TestProg::
ReComputeSystemTestChAttr ()
{
   SystemTestChAttr.Zap ();
   boolean ev_AttrPECFX   = false;
   boolean ev_AttrPECHS   = false;
   boolean ev_AttrPECHV   = false;
   boolean ev_AttrPECHD   = false;
   boolean ev_AttrPECHD32 = false;
   int ii = 0;
   for (int jj = 0; jj < (FX1_MAX_TESTER_PINS/PINS_PER_PE); jj++) {
       ii = jj*PINS_PER_PE;
       if ( (!ev_AttrPECFX) && (ev_ts -> TesterHWConfig.tester_config.FX_BoardChan_Map [ii] == EVb_PECFX) ) {
	   ev_AttrPECFX = true;
	   evTestChAttr AddTestChAttrObj (evAttr_PECFX);
	   AddSystemTestChAttr(AddTestChAttrObj);
       }
       if ( (!ev_AttrPECHS) && (ev_ts -> TesterHWConfig.tester_config.FX_BoardChan_Map [ii] == EVb_PECHS) ) {
           ev_AttrPECHS = true;
	   evTestChAttr AddTestChAttrObj (evAttr_PECHS);
	   AddSystemTestChAttr(AddTestChAttrObj);
       }
       if ( (!ev_AttrPECHV) && (ev_ts -> TesterHWConfig.tester_config.FX_BoardChan_Map [ii] == EVb_PECFXHV) ) {
           ev_AttrPECHV = true;
	   evTestChAttr AddTestChAttrObj (evAttr_PECHV);
	   AddSystemTestChAttr(AddTestChAttrObj);
       }
       if ( ev_ts -> TesterHWConfig.tester_config.FX_BoardChan_Map [ii] == EVb_PECFX2) {
	   if ( ev_ts -> TesterHWConfig.tester_config.FXSlot32ModeChanMap [jj]) {
	       if (!ev_AttrPECHD32) {
		   ev_AttrPECHD32 = true;
		   evTestChAttr AddTestChAttrObj (evAttr_MD32CH);
		   AddSystemTestChAttr(AddTestChAttrObj);
	       }
	   }
	   else {
	       if (!ev_AttrPECHD) {
	           ev_AttrPECHD = true;
		   evTestChAttr AddTestChAttrObj (evAttr_PECHD);
		   AddSystemTestChAttr(AddTestChAttrObj);
	       }
	   }
       }
   }
}


// ---------------------------------------------------------------------------




// Temp. Hack, Niraj : DCV / Calibration group needs to identify what they needs to do
extern int UTL_GetFirstHsioResource ();
#define HSIOTX1P (UTL_GetFirstHsioResource ())

// Returns the integer value of EVp_FLOWNODE_ID.
// Since EVp_FLOWNODE_ID is not accessible in stage 1,
// TestProg() constructor calls the following routine to
// get the integer value.
int GetEVp_FlowNodeID()
{
    return EVp_FLOWNODE_ID;
}

int EV_TestProg_Stage3::
AllocFLMYLookup()
{
    int id = FLMYLookups.FindEmpty();
    evM_LookupDataStorage *ptr = new(BASE_SHMINFO) evM_LookupDataStorage();
    FLMYLookups[id] = *ptr;
    return id;
}

void EV_TestProg_Stage3::
ReleaseFLMYLookup(int id)
{
    if ((id >= 0) && (id < FLMYLookups.GetSize())) {
    	evM_LookupDataStorage *ptr = FLMYLookups[id].dref();
	if (ptr != NULL) {
	    if (ptr -> DecUsage() < 1) {
		delete ptr;
		FLMYLookups[id].SetNull();
	    }
	}
    }
}

int EV_TestProg_Stage3::
CompressFLMYLookup(int id)
{
    int num = FLMYLookups.LargestDefined() + 1;
    if ((id >= 0) && (id < num) ) {
    	evM_LookupDataStorage *ptr = FLMYLookups[id].dref();
	if (ptr != NULL) {
    	    for (int ii = 0; ii < num; ii++) {
		if (ii != id) {
		    evM_LookupDataStorage *ref = FLMYLookups[ii].dref();
		    if ((ref != NULL) && ((*ref) == (*ptr))) {
			ref -> IncUsage();
			ReleaseFLMYLookup(id);
			if (TR_DEBUG(TESTPROG_SUPPORT, BIT_8, 0)) {
			    int num_lu = 0;
			    for (int zz = 0; zz < num; zz++)
				if (FLMYLookups[ii].dref() != NULL)
				    num_lu++;
			}
			return ii;
		    }
		}
	    }
	}
    }
    return id;
}

int EV_TestProg_Stage3::
GetNumFLMYLookups() const
{
    return FLMYLookups.LargestDefined() + 1;
}

const evM_LookupDataStorage *EV_TestProg_Stage3::
GetFLMYLookup(int id) const
{
    if ((id >= 0) && (id < FLMYLookups.GetSize()))
	return FLMYLookups[id].dref();
    return NULL;
}

void EV_TestProg_Stage3::
DebugDump (FILE *fout, int indent, const char *sect) const
{
    const char *section = (sect && strcmp (sect, "all") == 0) ? NULL : sect;
    fprintf (fout, "%sDebugDump of EV_TestProg_Stage3. this=%0*tx\n", EV_NS(Indent (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this);//32_to_64 porting

    if ((section == NULL) || (strcmp (section, "flmy_lookup") == 0)) {
        int num = GetNumFLMYLookups();
        fprintf (fout, "\n%sNumber of X/Y/Z lookups stored = %d\n", EV_NS(Indent (indent + 1)), num);
        for (int ii = 0; ii < num; ii++) {
            const evM_LookupDataStorage *storage = GetFLMYLookup(ii);
            if (storage != NULL)
            {
                fprintf(fout, "%s%2d: %s\n", EV_NS(Indent (indent + 2)), ii, storage -> Id());
                storage->DebugDump(fout, indent +1);
            }
        }
    }
}

void ev_TestProg3DebugDump (FILE *fout, unsigned int indent, const char* section)
{
    EV_CURTP -> Stage3() -> DebugDump(fout, indent, section);
}

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

/* *************************************************************************** */



/* *************************************************************************** */
/* *************************************************************************** */

