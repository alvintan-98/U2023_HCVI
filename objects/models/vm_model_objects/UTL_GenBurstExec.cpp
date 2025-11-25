#include "UTL_GenBurstExec.h"
#include "TIPattern.hxx"
#include "TestProg_Stage3.hxx"
#include "UTLDigitalSupport.h"
#include "PatternGroup.hxx"
#include "BaseObjSupport.h"
#include "UTL_TimingResolver.h"
#include "RunTimeData.hxx"
#include "../../digital/apps/DIGITAL_SUPPORT.h"
#include "UTL_ModelInterface.h"
#include <PWTResolver.h>

using namespace UTL;

// **************************************************************************** 
// 3/18/2013 .MED.
// This was intended to be a virtual memory based run-time object for PatternExec. We ran into issues in the UDIG
// project in that the PatternDebugTool was designed to run out of both the PatternSetupTool and out of utlrt. The
// Pattern portion of the execution is done in the tool where anything that interfaces to the tester is done out
// of utlrt. To fix this at this time would be more time that we can afford in the project. So as a temporary measure
// the GenBurstExec classes were moved from libobjects to EXEC_LIB (for utlrt) and EV_LIB (for PatternDebugTool).
// The idea is that the PHASE_EXEC_LIB side will put the ExecStr into the EVO_PatSetup class (shared memory) and
// UTL_BurstManager::GetActivePatSetup and UTL_PSBurstManager::GetActiveExec in EV_LIB will dynamically rebuild 
// based off the shared memory content (TestProg ActivePatSetup and ActiveBurstExec of the EVO_PatSetup).

#define UTL_INV_MODEL_ID		UTLBaseWrapper::InvalidID

// ***************************************************************************** 

UTL_PSBurstRTV::UTL_PSBurstRTV() : 	Flags(UTL_PB_NO_CHANGE), BurstId(UTL_INV_MODEL_ID), Task(-1),
	IgnoreCount(1, 0), StopCount(1, 0), PatRow(-1), DlogMode(DIGITAL_COLLECT_MODE(-1)), DlogSize(0), ActiveKAP(UTL_INV_MODEL_ID),
	CaptFirstFailCycleValid(false), CaptFirstFailCycle(false), DriverIgnoreCount(1, 0), RefSliceIndex(0), SliceMulti(1, 1.0),
	SliceDomainRatio(1, 1), SliceDataRatio(1, 1), DriverQueuedKAP(UTL_INV_MODEL_ID), QueuedCaptFirstFailCycle(false), BurstActiveSites(), TransactionCount(0)
{
}

UTL_PSBurstRTV::~UTL_PSBurstRTV()
{
}

UTL_PSBurstRTV::UTL_PSBurstRTV(const UTL_PSBurstRTV &ot) : Flags(ot.Flags), BurstId(ot.BurstId), Task(ot.Task),
	IgnoreCount(ot.IgnoreCount), StopCount(ot.StopCount), PatRow(ot.PatRow), DlogMode(ot.DlogMode), DlogSize(ot.DlogSize), ActiveKAP(ot.ActiveKAP),
	CaptFirstFailCycleValid(ot.CaptFirstFailCycleValid), CaptFirstFailCycle(ot.CaptFirstFailCycle), SliceMulti(ot.SliceMulti),
	DriverIgnoreCount(ot.DriverIgnoreCount), DriverQueuedKAP(ot.DriverQueuedKAP), BurstActiveSites(ot.BurstActiveSites), RefSliceIndex(ot.RefSliceIndex),
	SliceDomainRatio(ot.SliceDomainRatio), SliceDataRatio(ot.SliceDataRatio), QueuedCaptFirstFailCycle(ot.QueuedCaptFirstFailCycle)
{
}

UTL_PSBurstRTV &UTL_PSBurstRTV::operator = (const UTL_PSBurstRTV &ot)
{
	Flags = ot.Flags;
	BurstId = ot.BurstId;
	Task = ot.Task;
	SliceMulti = ot.SliceMulti;
	SliceDomainRatio = ot.SliceDomainRatio;
	SliceDataRatio = ot.SliceDataRatio;
	RefSliceIndex = ot.RefSliceIndex;
	IgnoreCount = ot.IgnoreCount;
	DriverIgnoreCount = ot.DriverIgnoreCount;
	StopCount = ot.StopCount;
	PatRow = ot.PatRow;
	DlogMode = ot.DlogMode;
	DlogSize = ot.DlogSize;
	ActiveKAP = ot.ActiveKAP;
	CaptFirstFailCycleValid = ot.CaptFirstFailCycleValid;
	CaptFirstFailCycle = ot.CaptFirstFailCycle;
	DriverQueuedKAP = ot.DriverQueuedKAP;
	QueuedCaptFirstFailCycle = ot.QueuedCaptFirstFailCycle;
        BurstActiveSites = ot.BurstActiveSites;
	return *this;
}

UTL_PB_RTVFlags UTL_PSBurstRTV::GetFlags() const
{
	return Flags;
}

unsigned int UTL_PSBurstRTV::GetBurstId() const
{
	return BurstId;
}

int UTL_PSBurstRTV::GetTask() const
{
	return Task;
}

unsigned int UTL_PSBurstRTV::GetIgnoreCount(int slice_index) const
{
	if ((slice_index >= 0) && (slice_index < IgnoreCount.size()))
		return IgnoreCount[slice_index];
	return 0;
}

unsigned int UTL_PSBurstRTV::GetStopCount(int slice_index) const
{
	if ((slice_index >= 0) && (slice_index < StopCount.size()))
		return StopCount[slice_index];
	return 0;
}

int UTL_PSBurstRTV::GetPatternRow() const
{
	return PatRow;
}

DIGITAL_COLLECT_MODE UTL_PSBurstRTV::GetDlogMode() const
{
	return DlogMode;
}

int UTL_PSBurstRTV::GetDlogCollectionSize() const
{
	return (DlogSize < 1) ? CaptFirstFailCycle ? 1 : 0 : DlogSize;
}

unsigned int UTL_PSBurstRTV::GetKeepAlivePattern() const
{
	return ActiveKAP;
}

int UTL_PSBurstRTV::GetNumSlices() const
{
	return SliceMulti.size();
}

int UTL_PSBurstRTV::GetRefSliceIndex() const
{
	return RefSliceIndex;
}

unsigned int UTL_PSBurstRTV::GetMTDEndCycle(int slice_index, int cycle) const
{
    if ((slice_index >= 0) && (slice_index < SliceDataRatio.size()) && (cycle > 0)) {
        int new_cyc = ((((cycle * SliceDomainRatio[RefSliceIndex]) / SliceDomainRatio[slice_index]) / SliceDataRatio[RefSliceIndex]) * SliceDataRatio[slice_index]) + static_cast<unsigned int>((SliceDataRatio[slice_index] + 0.5) / SliceDataRatio[slice_index]) - 1;
        return new_cyc;
    }
    return cycle;
}

const UTL::Sites &UTL_PSBurstRTV::GetBurstActiveSites() const
{
	return BurstActiveSites;
}

bool UTL_PSBurstRTV::GetCaptFirstFailCycle() const
{
	return CaptFirstFailCycle;
}

int UTL_PSBurstRTV::GetTransactionCount() const
{
	return TransactionCount;
}

void UTL_PSBurstRTV::ConfigureMTD(EVO_PatSetup *setup)
{
        EV_Clocking *clock = (setup != NULL) ? setup -> GetClockingControl() : NULL;
        if (clock != NULL) {
		int nslice = clock -> GetNumSlices();
		IgnoreCount.clear();
		IgnoreCount.resize(nslice, TR_NO_INT);
		DriverIgnoreCount.clear();
		DriverIgnoreCount.resize(nslice, TR_NO_INT);
		StopCount.clear();
		StopCount.resize(nslice, TR_NO_INT);
		SliceMulti.clear();
		SliceDomainRatio.clear();
		SliceDataRatio.clear();
		SliceMulti.resize(nslice, 1.0);
		SliceDomainRatio.resize(nslice, 1.0);
		SliceDataRatio.resize(nslice, 1.0);
		for (int sl = 0; sl < nslice; sl++) {
			SliceMulti[sl] = double(clock -> GetDomainRatio(sl)) / clock -> GetDataRatio(sl);
                        SliceDomainRatio[sl] = clock -> GetDomainRatio(sl);
                        SliceDataRatio[sl] = clock -> GetDataRatio(sl);
                }
		RefSliceIndex = clock -> GetReferenceSliceIndex();
        }
        else {
		IgnoreCount.resize(1);
		IgnoreCount[0] = TR_NO_INT;		// one count out of the middle that is already dead because of the expression processor
		DriverIgnoreCount.resize(1);
		DriverIgnoreCount[0] = TR_NO_INT;	// one count out of the middle that is already dead because of the expression processor
		StopCount.resize(1);
		StopCount[0] = TR_NO_INT;		// one count out of the middle that is already dead because of the expression processor
		SliceMulti.resize(1, 1.0);
		SliceDomainRatio.resize(1, 1.0);
		SliceDataRatio.resize(1, 1.0);
		RefSliceIndex = 0;
        }
}

void UTL_PSBurstRTV::Reset(EVO_PatSetup *setup)
{
        ConfigureMTD(setup);
	Flags = UTL_PB_NO_CHANGE;
	BurstId = UTL_INV_MODEL_ID;
	Task = -1;
	PatRow = -2;
	DlogMode = DIGITAL_COLLECT_MODE(-1);
	DlogSize = -1;
	ActiveKAP = DriverQueuedKAP = TR_NO_INT;
	CaptFirstFailCycle = QueuedCaptFirstFailCycle = false;
	CaptFirstFailCycleValid = false;
	TransactionCount++;
}

inline UTL_PB_RTVFlags utl_SetFlag(UTL_PB_RTVFlags flags, int bits)
{
	return UTL_PB_RTVFlags(flags | bits);
}

inline UTL_PB_RTVFlags utl_ResetFlag(UTL_PB_RTVFlags flags, int bits)
{
	return UTL_PB_RTVFlags(flags & ~bits);
}

inline UTL_PB_RTVFlags utl_UpdateFlags(bool do_set, UTL_PB_RTVFlags flags, int bits)
{
	if (do_set)
		return utl_SetFlag(flags, bits);
	return utl_ResetFlag(flags, bits);
}

		// called by PatternExec Execute before SetExecFields
bool UTL_PSBurstRTV::SetDriverFields(unsigned int burst_id, int task, bool dlog_enable, bool has_scan)
{
	// This assumes no driver IgnoreCount, dlog from datalog system
	Flags = utl_UpdateFlags(BurstId != burst_id, Flags, UTL_PB_BURST_CHANGE);
	BurstId = burst_id;
	Flags = utl_UpdateFlags(Task != task, Flags, UTL_PB_TASK_CHANGE);
	Task = task;
        for (int sl = 0; sl < DriverIgnoreCount.size(); sl++)
	    DriverIgnoreCount[sl] = 0;
	TransactionCount++;		// needs to be before SetDatalogFields for Scan support
	SetDatalogFields(dlog_enable, has_scan);
	// transfer KAP upon this method
	if (DriverQueuedKAP == TR_NO_INT)
		  DriverQueuedKAP = UTL_INV_MODEL_ID;				// Must reset this from condition set by Reset method
	Flags = utl_UpdateFlags(ActiveKAP != DriverQueuedKAP, Flags, UTL_PB_KAP_CHANGE);
	ActiveKAP = DriverQueuedKAP;
	Flags = utl_UpdateFlags(!CaptFirstFailCycleValid || CaptFirstFailCycle != QueuedCaptFirstFailCycle, Flags, UTL_PB_CAPT_FF_CHANGE);
	CaptFirstFailCycle = QueuedCaptFirstFailCycle;
	CaptFirstFailCycleValid = true;
#if !defined(PHASE_EV_LIB)
        BurstActiveSites = ActiveSites;
#endif
	return true;
}

		// called by PatternExec Execute before SetExecFields
bool UTL_PSBurstRTV::SetDriverFields(unsigned int burst_id, int task, bool dlog_enable, bool has_scan, unsigned int ignore_count, DIGITAL_COLLECT_MODE dlog_mode, int size)
{
	Flags = utl_UpdateFlags(BurstId != burst_id, Flags, UTL_PB_BURST_CHANGE);
	BurstId = burst_id;
	Flags = utl_UpdateFlags(Task != task, Flags, UTL_PB_TASK_CHANGE);
	Task = task;
        for (int sl = 0; sl < DriverIgnoreCount.size(); sl++) {
            unsigned int real_ignore = (unsigned int)(((ignore_count * SliceMulti[RefSliceIndex]) / SliceMulti[sl]) + 0.5);
	    DriverIgnoreCount[sl] = real_ignore;
        }
	TransactionCount++;		// needs to be before SetDatalogFields for Scan support
	SetDatalogFields(dlog_enable, has_scan, dlog_mode, size);
	// transfer KAP upon this method
	if (DriverQueuedKAP == TR_NO_INT)
		  DriverQueuedKAP = UTL_INV_MODEL_ID;				// Must reset this from condition set by Reset method
	Flags = utl_UpdateFlags(ActiveKAP != DriverQueuedKAP, Flags, UTL_PB_KAP_CHANGE);
	ActiveKAP = DriverQueuedKAP;

	Flags = utl_UpdateFlags(!CaptFirstFailCycleValid || CaptFirstFailCycle != QueuedCaptFirstFailCycle, Flags, UTL_PB_CAPT_FF_CHANGE);
	CaptFirstFailCycle = QueuedCaptFirstFailCycle;
	CaptFirstFailCycleValid = true;
#if !defined(PHASE_EV_LIB)
        BurstActiveSites = ActiveSites;
#endif
	return true;
}

		// called by PatternExec Execute after SetDriverFields
bool UTL_PSBurstRTV::SetExecFields(unsigned int ignore_count, unsigned int stop_count, int pat_row)
{
	for (int sl = 0; sl < SliceMulti.size(); sl++) {
		// transfer driver based ignore count upon this event. driver ignore count had precedence.
                unsigned int real_ignore = (unsigned int)(((ignore_count * SliceMulti[RefSliceIndex]) / SliceMulti[sl]) + 0.5);
		unsigned int ign_count =  (DriverIgnoreCount[sl] > 0) ? DriverIgnoreCount[sl] : real_ignore;
		Flags = utl_UpdateFlags(IgnoreCount[sl] != ign_count, Flags, UTL_PB_IGNCNT_CHANGE);
		IgnoreCount[sl] =  ign_count;
                unsigned int real_stop = (unsigned int)(((stop_count * SliceMulti[RefSliceIndex]) / SliceMulti[sl]) + 0.5);
		Flags = utl_UpdateFlags(StopCount[sl] != real_stop, Flags, UTL_PB_STPCNT_CHANGE);
		StopCount[sl] = real_stop;
        }
	Flags = utl_UpdateFlags(PatRow != pat_row, Flags, UTL_PB_PATROW_CHANGE);
	PatRow = pat_row;
	return true;
}

void UTL_PSBurstRTV::SetKeepAlivePattern(unsigned int pat_id)
{
	DriverQueuedKAP = pat_id;
}

void UTL_PSBurstRTV::SetCaptFirstFailCycle(bool flag)
{
	QueuedCaptFirstFailCycle = flag;
}

void UTL_PSBurstRTV::SetDatalogFields(bool enable, bool has_scan, DIGITAL_COLLECT_MODE mode, int size)
{
#if !defined(PHASE_EV_LIB)
	// enable overrides all. If enable is true then compare specified mode/size against
	// global datalog settings and pick superset of both.
	if (enable == false) {
		Flags = utl_UpdateFlags(DlogSize != 0, Flags, UTL_PB_DLOG_CHANGE);
		DlogSize =  0;
		return;
	}
	// get global datalog settings
	DatalogFilterS Ena = TestProg.GetDatalogEnable();
	DIGITAL_COLLECT_MODE dlog_mode = (UTLTestProgSupport::GetScanDlogEnable() && has_scan) ? DIGITAL_COLLECT_SCAN : 
		(Ena == DATALOG_FILTER_OFF) ? DIGITAL_COLLECT_PATTERN : 
		(Ena == DATALOG_FILTER_FAIL) ? DIGITAL_COLLECT_PIN_FAILS : 
		DIGITAL_COLLECT_ALL_PINS;
	int dlog_size = (Ena == DATALOG_FILTER_OFF) ? 0 : 
		(dlog_mode == DIGITAL_COLLECT_SCAN) ? (int)TestProg.GetNumberOfScanFails() : 
		(int)TestProg.GetNumberOfFunctionalFails();
	// compare with user info and make decisions
	if (size > 0) {
                if ((mode == DIGITAL_COLLECT_SCAN) && (has_scan == false)) {		// error condition
                    std::string psname("Unknown");
                    std::string bname("Unknown");
                    UTL_PSBurstManager *psman = UTL_BurstManager::instance() -> GetActivePatSetup();
                    if (psman != NULL) {
                        psname = psman -> GetName();
                        UTL_PatternBurstExec *exec = psman -> GetExec(BurstId);
                        if (exec != NULL)
                            bname = exec -> GetExecStr();
                    }
                    char buff[1024];
                    sprintf(buff, "DIGITAL.SetupPattern or DIGITAL.TestPattern for PatternSetup %s, Burst %s with CollectMode specified as DIGITAL_COLLECT_SCAN but burst %s does not contain Scan patterns. This is not supported.", psname.c_str(), bname.c_str(), bname.c_str());
                    UTL_ReportCriticalError(buff);
                }
		if (dlog_size < size)
			dlog_size = size;
		if (dlog_mode < mode)
			dlog_mode = mode;
	}
        if (dlog_mode == DIGITAL_COLLECT_SCAN)
            UTLDigitalScanFailCache::instance() -> Initialize(dlog_size);
	// process result
	Flags = utl_UpdateFlags((DlogSize != dlog_size) || ((dlog_size > 0) && (DlogMode != dlog_mode)), Flags, UTL_PB_DLOG_CHANGE);
	DlogSize =  dlog_size;
	DlogMode = dlog_mode;
                    
#endif
}

void UTL_PSBurstRTV::DumpData(FILE *fp, int indent) const
{
	fprintf(fp, "%sBurst Modifier RTV Cache:\n", BaseSharedObject::Indent(indent));
	fprintf(fp, "%sFlags 0x%04x, BurstId %d, Task %d\n", BaseSharedObject::Indent(indent+1), Flags, BurstId, Task);
	fprintf(fp, "%sStopCount ",  BaseSharedObject::Indent(indent+1));
        int sl;
        for (sl = 0; sl < SliceMulti.size(); sl++)
            fprintf(fp, "%d,", StopCount[sl]);
	fprintf(fp, " IgnoreCount");
        for (sl = 0; sl < SliceMulti.size(); sl++)
            fprintf(fp, "%d,", IgnoreCount[sl]);
	fprintf(fp, " PatternRow %d\n", PatRow);
	fprintf(fp, "%sCaptFirstFailCycle %s\n", BaseSharedObject::Indent(indent+1), CaptFirstFailCycle ? "true" : "false");
#if !defined(PHASE_EV_LIB)
	if (ActiveKAP != UTL_INV_MODEL_ID) {
		UTLPatternSupport pat(ActiveKAP);
		fprintf(fp, "%sKAP %s (%d), DlogMode %d, DlogSize %d\n", BaseSharedObject::Indent(indent+1), (const char *)pat.GetName(), 
				ActiveKAP, DlogMode, DlogSize);
	}
	else
		fprintf(fp, "%sKAP (null), DlogMode %d, DlogSize %d\n", BaseSharedObject::Indent(indent+1), DlogMode, DlogSize);
#endif
}

// ***************************************************************************** 

UTL_GenBurstExec::UTL_GenBurstExec()
{
}

UTL_GenBurstExec::~UTL_GenBurstExec()
{
}


// ***************************************************************************** 

inline EVO_TIPattern *utl_GetTIPat(int patid)
{
	if (patid >= 0)
		return (EVO_TIPattern *)EV_CURTP -> GetTIPattern(patid);
	return NULL;
}

static void utl_StuffPeriods (int domainId, EV_SegmentLookup &LU, EVO_PatSetup &pat_setup)
{
    // Program the periods for all VectorIds
    VIntArray WFTNameIds (BASE_SHMINFO,-1);
    VDoubleArray WFTNameIdPeriods (BASE_SHMINFO,0.0);
    int NumVectorIds = LU.GetNumVectorIds ();
    WFTNameIds.PreSize (NumVectorIds);
    WFTNameIdPeriods.PreSize (NumVectorIds);
    // Collect all the WFTNameIds for whom period needs to be programmed
    int vid_index = 0;
    for (vid_index = 0; vid_index < NumVectorIds; vid_index++) {
        EVP_VectorID vectorid (LU.GetVectorId (vid_index));
        EV_WFTNameId wft_nameid = vectorid.GetWFTNameId ();
        if (wft_nameid.Valid ()) {
            if (wft_nameid.GetCpgid () != pat_setup.GetCpgid ()) {
                const char *wft_nameid_name = wft_nameid.GetName ();
                if (wft_nameid_name != NULL) {
                    EV_WFTNameId patsetup_wft_nameid (wft_nameid_name, pat_setup.GetCpgid ());
                    WFTNameIds[vid_index] = patsetup_wft_nameid.GetNameIdValue ();
                } // if (wft_nameid_name != NULL)
            } // if (wft_nameid.GetCpgid () != pat_setup.GetCpgid ())
            else {
                WFTNameIds[vid_index] = wft_nameid.GetNameIdValue ();
            } // else part of if (wft_nameid.GetCpgid () != pat_setup.GetCpgid ())
        } // if (wft_nameid.Valid ())
    } // for (vid_index = 0; ...)
    // Get the Period values for the WFTNameIds
    pat_setup.GetPeriodsForWFTNameIds (domainId, WFTNameIds, WFTNameIdPeriods);
    // Program the SegmentLookup with period values
    for (vid_index = 0; vid_index < NumVectorIds; vid_index++)
        LU.SetPeriod (vid_index, WFTNameIdPeriods[vid_index]);
}

// ***************************************************************************** 
// UTL_PBExec class
// This class represents the EV_PatternBurst class for the generic BurstExec

struct utl_PBExecRow {
	int UserRow;
	UTL_PB_ROW_STATUS_FLAGS Flags;
	EVO_TIPattern *TIPat;
	unsigned int PatID;
	unsigned int Entry;
	unsigned int Exit;
	unsigned int NCyclesPat;

	utl_PBExecRow(int urow = -1) : UserRow(urow), Flags(UTL_PB_ROW_VIRGIN), TIPat(NULL), PatID(UTL_INV_MODEL_ID), Entry(UTL_INV_MODEL_ID), Exit(UTL_INV_MODEL_ID), NCyclesPat(0)
	{
	}
	utl_PBExecRow &operator = (const utl_PBExecRow &ot)
	{
		Flags = ot.Flags;
		TIPat = ot.TIPat;
		PatID = ot.PatID;
		Entry = ot.Entry;
		Exit = ot.Exit;
		NCyclesPat = ot.NCyclesPat;
		return *this;
	}
};

class UTL_PBExec : public UTL_PatternBurstExec {
	public:
		UTL_PBExec(UTL_PSBurstManager &parent, const char *name, int id);
		~UTL_PBExec();

		unsigned int GetLoader() const;
		int GetNumRows() const;
		unsigned int GetPattern(int row) const;
                unsigned int GetPatternCycles(int row) const;
		UTL_PB_ROW_STATUS_FLAGS GetFlags(int row) const;
		unsigned int GetEntryLabel(int row) const;
		unsigned int GetExitLabel(int row) const;
		int GetReferenceDomainId() const;
		int GetNumPatternRow() const;
		int GetPatternRow() const;
		unsigned int GetIgnoreCount(const UTLDigitalSlice& digSlice) const;
		unsigned int GetStopOnCount(const UTLDigitalSlice& digSlice) const;
		bool GetCaptFirstFailCycle() const;
                bool GetUserInfo(const UTLDigitalSlice& digSlice, unsigned int cycle, unsigned int& Pat, unsigned int& vec, double& time, int& scanBit, int& scanRegister) const;
		bool GetUserInfo(const UTLDigitalSlice& digSlice, const double time, unsigned int& Pat, unsigned int& vec, unsigned int& cycle) const;
		bool GetMTDInfo(const UTLDigitalSlice& digSlice, const std::vector<unsigned int> &cycles, std::vector<UTLCycleInfo> &values) const;
                bool GetScanInfo(const UTLDigitalSlice& digSlice, unsigned int cycle, int& scanBit, int& scanRegister) const;
		UTL_PB_STATUS_FLAGS GetBurstStatus() const;
		bool CheckModifierSetup();
                bool GetSegmentInfo(const UTLDigitalSlice& digSlice, unsigned int cycle, EV_VSegData &Data) const;
                bool GetSegmentInfo(const UTLDigitalSlice& digSlice, EV_Plid lid, EV_VSegData &Data) const;
		bool GetSegmentInfo(const UTLDigitalSlice& digSlice, int64_t refTime, EV_VSegData &Data) const;
		int64 FindStringInField(int domainId, const char *str, ev_FindInField field, int64 reftime, int forward, int case_sensitive) const;
		bool GetSegmentVectorMap(const UTLDigitalSlice& digSlice, int64 start_tic, int64 end_tic, EV_VSegVectorMap &VectorMap) const;
		bool GetSegmentErrorData(const UTLDigitalSlice& digSlice, EV_SegErrorData &ErrData) const;
		int GetSegmentPeriodInfo(const UTLDigitalSlice& digSlice, int64 &MinPer, int64 &MaxPer) const;
                bool ScanFailSimulate(const UTLDigitalSlice &slice, int len, const UTL_ScanFailSortInfo &trans_lu, std::vector<int> &pid_lu, std::vector<int> &vec_lu, std::vector<int> &sreg_lu, std::vector<int> &sbit_lu) const;
                bool SimulateExecution(const UTLDigitalSlice& digSlice, int pat_row, unsigned int &cycles, UTL::Pattern &pat, int &offset) const;
	private:
		EV_PatternBurst *Burst;			// virtual pointer to user model
		bool IsValid;
		std::vector<utl_PBExecRow> RowInfo;
		UTL_PB_STATUS_FLAGS Flags;
		int NumPatRows;
                std::vector<int64> Duration;

                bool StuffPeriodsForBurst(int domainIdArg = -1) const;
		bool ValidSetup();
		void DumpData(FILE *file, int indent);
		UTL_PBExec();					// disable
		UTL_PBExec(const UTL_PBExec &);			// disable
};

UTL_PBExec::UTL_PBExec(UTL_PSBurstManager &parent, const char *name, int id) : UTL_PatternBurstExec(parent, name, id),
	Burst(NULL), IsValid(false), RowInfo(), Flags(UTL_PB_HAS_RESOLVE_ERROR), NumPatRows(0), Duration()
{
	SetExecType(BurstType);
	ValidSetup();
}

UTL_PBExec::~UTL_PBExec()
{
}

static int utl_GetStartVec(const UTLDigitalSlice &slice, EV_Plid &lid)
{
    lid.SetDomainId(slice.GetDomainId());
    return lid.SrcVector(EVL_UseAsStart);
}

static int utl_GetEndVec(const UTLDigitalSlice &slice, EV_Plid &lid)
{
    lid.SetDomainId(slice.GetDomainId());
    return lid.SrcVector(EVL_UseAsStop);
}

bool UTL_PBExec::StuffPeriodsForBurst(int domainIdArg) const
{
    int rval = true;
    EVP_PatternGroup* pg = PatSetup ? PatSetup->GetCpgid().GetPatternGroup() : NULL;
    if (pg)
    {
        int numDomains = pg->GetNumDomains(); 
	const EV_PatternBurst *SBurst = (Burst -> IsInherited()) ? Burst -> GetAncestorBurst() : Burst;
	int numRows = SBurst -> GetNumRows();
        for (int domainIndex = 0; domainIndex < numDomains; domainIndex++)
        {
            int domainId = pg->GetDomainId(domainIndex);
            // if a domainId argument was passed in, only do that domain
            if (domainIdArg >= 0 && domainId != domainIdArg)
                continue;
            for (int row = 0; row < numRows; row++) 
            {
		const EV_PatternBurstRow *pbrow = SBurst -> GetRow(row);
		if (pbrow != NULL) {
		    EVO_TIPattern *tipat = (EVO_TIPattern *)pbrow -> GetPattern();
		    if (tipat != NULL && tipat->GetType() == EV_TI_PATTERN) {
			PatternLV *patlv = tipat ? tipat->GetGenericPatternLV(domainId) : NULL;
			EV_SegmentLookup *LVSegLookup = patlv ? patlv->GetSegmentLookup() : NULL;
			if (LVSegLookup && PatSetup)
			    utl_StuffPeriods(domainId, *LVSegLookup, *PatSetup);
			else
			    rval = false;
		    }
		}
		else
		    rval = false;
	    }
	}
    }
    else
        rval = false;
    return rval;
}

bool UTL_PBExec::ValidSetup()
{
    if (IsValid && (Burst != NULL) && (Burst -> GetTransactionCount() == TransactionCount))
	return IsValid;
    IsValid = false;
    RowInfo.clear();
    Flags = UTL_PB_HAS_RESOLVE_ERROR;
    NumPatRows = 0;
    RefPatID = -1;
    NCycles = 0;
    EndPattern = NULL;
    EndVec.clear();
    EndCycles.clear();
    Duration.clear();
#if defined(PHASE_EXEC_LIB)
    bool duration_good = true;
#endif
    HasScan = false;
    HasJSRI = false;
    if ((Name.size() > 0) && (Parent != NULL) && (PatSetup != NULL)) {
	Burst = (EV_PatternBurst *)PatSetup -> GetExecObject(ExecID);
	EV_Clocking *clock = PatSetup -> GetClockingControl();
	if ((Burst != NULL) && (clock != NULL)) {
            StuffPeriodsForBurst();
            int nslice = clock -> GetNumSlices();
            int ref_slice_index = clock -> GetReferenceSliceIndex();
            EndVec.resize(nslice, -1);
            EndCycles.resize(nslice, 0);
            Duration.resize(nslice, 0L);
	    UNS_loader_status_t loaderStatus = Burst->GetLoaderStatus();
	    if ((loaderStatus & UNS_LabelRefResolveError) == UNS_LabelRefResolveError) {
		char buff2[4096];
		sprintf(buff2, "PatternSetup %s, PatternBurst %s has label references that are external to the PatternBurst. To execute the PatternBurst, make sure to include in the PatternBurst the patterns where those labels are defined.",
			PatSetup -> GetName(), Name.c_str());
		UTL_ReportWarning(buff2);
	    }
	    else {
		const EV_PatternBurst *SBurst = (Burst -> IsInherited()) ? Burst -> GetAncestorBurst() : Burst;
		Flags = UTL_PB_STATUS_FLAGS(SBurst -> GetStatusFlags());
		if (Flags & UTL_PB_HAS_NO_ERRORS) {
		    int nrows = SBurst -> GetNumRows();
		    const Expr *ee = SBurst -> GetNumberOfRowsExpr();
		    NumPatRows = (ee != NULL) ? ee -> GetIntValue() : 0;
		    bool endedByStop = false;
		    for (int row = 0; row < nrows; row++) {
			const EV_PatternBurstRow *pbrow = SBurst -> GetRow(row);
			if (pbrow != NULL) {
			    utl_PBExecRow row_info(row);
			    row_info.Flags = UTL_PB_ROW_STATUS_FLAGS(pbrow -> GetStatusFlags());
			    // skip the row if pattern is not a reference pattern and the lsat row was ended by the stop instruction.
			    bool skipRow  = (endedByStop && ((row_info.Flags & UTL_PB_ROW_HAS_REF_PATTERN) == 0));
			    if ((row_info.Flags & UTL_PB_ROW_HAS_PATTERN) && ((row_info.Flags & UTL_PB_ROW_HAS_ERROR) == 0) && ((row_info.Flags & UTL_PB_ROW_BYPASSED) == 0)) {

				EVO_TIPattern *tipat = (EVO_TIPattern *)pbrow -> GetPattern();
				row_info.TIPat = tipat;
				row_info.PatID = (tipat != NULL) ? tipat -> GetTIPatternID() : UTL_INV_MODEL_ID;
				if (skipRow == false) {

				    EV_Plid pl_entry(-1);
				    EV_Plid pl_exit(-1);
				    if ((tipat != NULL) && (RefPatID < 0))
					RefPatID = row_info.PatID;
				    if (row_info.Flags & UTL_PB_ROW_HAS_ENTRY_LABEL) {
					ee = pbrow -> GetStartLabelExpr();
					if (ee != NULL) {
					    pl_entry = ee -> GetPlid();
					    if (pl_entry.Valid())
						row_info.Entry = (int)pl_entry;
					}
				    }
				    if (row_info.Flags & UTL_PB_ROW_HAS_EXIT_LABEL) {
					ee = pbrow -> GetEndLabelExpr();
					if (ee != NULL) {
					    pl_exit = ee -> GetPlid();
					    if (pl_exit.Valid())
						row_info.Exit = (int)pl_exit;
					}
				    }
				    if (tipat != NULL) {
					for (int si = 0; si < nslice; si++) {
					    UTLDigitalSlice slice = clock -> GetDigitalSlice(si);
					    int domain_index = clock -> GetDomainIndex(si);
					    PatternLV *src_pat = tipat -> GetGenericPatternLVI(domain_index);
					    int data_ratio = clock -> GetDataRatio(si);
					    if (src_pat != NULL) {
						if (src_pat -> IsScanPattern())
						    HasScan = true;
						if(src_pat -> HasJSRIUsage())
						    HasJSRI = true;
						int ncycles = 0xFFFFFFFF;
						EndPattern = tipat;
						int endvec = (pl_exit.Valid() == true) ? utl_GetEndVec(slice, pl_exit) : src_pat -> NumVectors() - 1;
						int startvec = (pl_entry.Valid()) ? utl_GetStartVec(slice, pl_entry) : 0;
						int64 pattern_duration = 0;
						
						int num_pattern_wft_cycles = src_pat->GetSimuatedPatternCount( startvec, endvec, endedByStop, EndPattern, EndVec[si], pattern_duration);
						ncycles = num_pattern_wft_cycles * data_ratio;
						if (ncycles > 0) {
						    if ((row_info.Flags & UTL_PB_ROW_HAS_REF_PATTERN) == 0) {
							if (si == ref_slice_index)
							    NCycles += ncycles;
							EndCycles[si] += ncycles;
							Duration[si] += pattern_duration;
#if defined(PHASE_EXEC_LIB) 
                                                       if (pattern_duration == 0)
                                                            duration_good = false;
#endif
						    }
						}
						else {
						    // Cannot determine the pattern count, the pattern is not deterministic.
						    if ((si == ref_slice_index) && ((row_info.Flags & UTL_PB_ROW_HAS_REF_PATTERN) == 0))
							NCycles = 0xFFFFFFFF;	// if any patterns are not deterministic the burst is not deterministic
#if defined(PHASE_EXEC_LIB)
						    duration_good = false;						    
#endif
						    EndVec[si] = endvec;
						}
						row_info.NCyclesPat  = ncycles;
					    }
					}
				    }
				    
				}
			    }
			    RowInfo.push_back(row_info);
			}
		    } 
		    if (NCycles < 1)
			NCycles = 0xFFFFFFFF;
		    TransactionCount = Burst -> GetTransactionCount();
		    IsValid = true;
#if defined(PHASE_EXEC_LIB)
                    if (IsValid && (nslice > 1) && duration_good && (EV_CURTP -> GetExtendedValidationMode())) {
                        int64 dur = Duration[0];
                        bool good = true;
                        int zz;
                        for (zz = 1; zz < nslice; zz++)
                            if (Duration[zz] != dur)
                                good = false;
                        if (good == false) {
                            std::string str("MTD Pattern execution ");
                            str += GetExecStr();
                            str += ", Domains / DataRatios do not end at the same time:\n";
                            for (zz = 0; zz < nslice; zz++) {
                                char buff[512];
                                sprintf(buff, "    Domain %10s, DataRatio %d = %fus\n", (const char *)GetDomainName(zz), clock -> GetDataRatio(zz), EV_CURTP -> Stage3() -> TicksToTime(Duration[zz]) * 1e6);
                                str += buff;
                            }
                            UTL_ReportExtValidationWarning(str.c_str());
                        }
                    }
#endif
		}
	    }
	}
    }
    return IsValid;
}

void UTL_PBExec::DumpData(FILE *file, int indent)
{
        ((UTL_PBExec*)this)->ValidSetup();
	FILE *fp = (file != NULL) ? file : stdout;
	const char *name = GetExecStr();
	fprintf(fp, "%sDebugDump for PatternBurstExec %s of PatternSetup %s\n", BaseSharedObject::Indent(indent), (name != NULL) ? name : "Unknown", 
			(PatSetup != NULL) ? PatSetup -> GetName() : "Unknown");
	fprintf(fp, "%sValid = %s, NumRows = %zd, Flags = 0x%08X\n", BaseSharedObject::Indent(indent), (IsValid) ? "true" : "false", RowInfo.size(), Flags);
	for (int ii = 0; ii < RowInfo.size(); ii++) {
		fprintf(fp, "%sUserRow %d, Pat %s (%d), Entry %d, Exit %d, Flags 0x%08X\n", BaseSharedObject::Indent(indent+1), RowInfo[ii].UserRow,
			(RowInfo[ii].TIPat != NULL) ? RowInfo[ii].TIPat -> GetName() : "Unknown", RowInfo[ii].PatID, 
			RowInfo[ii].Entry, RowInfo[ii].Exit, RowInfo[ii].Flags);
	}
}

unsigned int UTL_PBExec::GetLoader() const
{
#if !defined(PHASE_EV_LIB)
	if (IsValid && (Burst != NULL)) {
		UTL_BurstLoader *ldr = Burst -> GetLoader();
		if (ldr != NULL)
			return ldr -> GetLoaderId();
	}
#endif
	return  UTL_INV_MODEL_ID;
}

int UTL_PBExec::GetNumRows() const
{
        ((UTL_PBExec*)this)->ValidSetup();
	if (IsValid)
		return RowInfo.size();
	return 0;
}

unsigned int UTL_PBExec::GetPattern(int row) const
{
        ((UTL_PBExec*)this)->ValidSetup();
	if (IsValid && (row >= 0) && (row < RowInfo.size()))
		return RowInfo[row].PatID;
	return UTL_INV_MODEL_ID;
}

unsigned int UTL_PBExec::GetPatternCycles(int row) const
{
        ((UTL_PBExec*)this)->ValidSetup();
	if (IsValid && (row >= 0) && (row < RowInfo.size()))
	    return RowInfo[row].NCyclesPat;
	return 0xFFFFFFFF;
}


UTL_PB_ROW_STATUS_FLAGS UTL_PBExec::GetFlags(int row) const
{
        ((UTL_PBExec*)this)->ValidSetup();
	if (IsValid && (row >= 0) && (row < RowInfo.size()))
		return RowInfo[row].Flags;
	return UTL_PB_ROW_HAS_ERROR;
}

unsigned int UTL_PBExec::GetEntryLabel(int row) const
{
        ((UTL_PBExec*)this)->ValidSetup();
	if (IsValid && (row >= 0) && (row < RowInfo.size()))
		return RowInfo[row].Entry;
	return UTL_INV_MODEL_ID;
}

unsigned int UTL_PBExec::GetExitLabel(int row) const
{
        ((UTL_PBExec*)this)->ValidSetup();
	if (IsValid && (row >= 0) && (row < RowInfo.size()))
		return RowInfo[row].Exit;
	return UTL_INV_MODEL_ID;
}

int UTL_PBExec::GetReferenceDomainId() const
{
	return 0;
}

int UTL_PBExec::GetNumPatternRow() const
{
        ((UTL_PBExec*)this)->ValidSetup();
	if (IsValid)
		return NumPatRows;
	return 0;
}

bool UTL_PBExec::CheckModifierSetup()
{
	bool status = true;
	// PatternRow can change dynamically when used in a variance
	Expr *ee = Burst -> GetSingleRowExecutionExpr();
	int pat_row = (ee != NULL) ? ee -> GetIntValue() : -1;
	if ((pat_row == TR_NO_INT) || (pat_row < 0))
		pat_row = -1;
	else {
		// Validate pat_row value must be between 0 to (ExecuteRows - 1)
		ee = Burst -> GetNumberOfRowsExpr();
		int num_execute_rows = (ee != NULL) ? ee -> GetIntValue() : 0;
		if (pat_row >= num_execute_rows) {
			status &= false;
			char errorBuffer[4096];
			sprintf(errorBuffer, "PatternSetup %s, PatternBurst %s has invalid \'Single Row Execution\' value of %d. Value for \'Single Row Execution\' must be smaller than \'Executable Rows\' value of %d.",
				((PatSetup != NULL) ? PatSetup -> GetName() : "Unknown"), Burst->GetName(), pat_row, num_execute_rows);
			UTL_ReportCriticalError(errorBuffer);
		}
	}
	// IgnoreCount can change dynamically when used in a variance
	ee = Burst -> GetIgnoreCountExpr();
	int icount = (ee != NULL) ? ee -> GetIntValue() : -1;
	if (icount == TR_NO_INT)
		icount = -1;
	unsigned int ignore_count = ((icount > 0) && (icount != TR_NO_INT)) ? icount : 0;
	// StopCount can change dynamically when used in a variance
	ee = Burst -> GetStopCountExpr();
	int scount = (ee != NULL) ? ee -> GetIntValue() : -1;
	if (scount == TR_NO_INT)
		scount = -1;
	unsigned int stop_count = ((scount > 0) && (scount != TR_NO_INT)) ? scount : 0;
	status &= UTL_BurstManager::instance() -> GetRTVCache().SetExecFields(ignore_count, stop_count, pat_row);
	return (status);
}

int UTL_PBExec::GetPatternRow() const
{
#if defined (PHASE_EV_LIB)
    // PatternRow can change dynamically when used in a variance
    Expr *ee = Burst -> GetSingleRowExecutionExpr();
    int pat_row = (ee != NULL) ? ee -> GetIntValue() : -1;
    if ((pat_row == TR_NO_INT) || (pat_row < 0))
	pat_row = -1;
    return pat_row;
#else
	// was: return UTL_BurstManager::instance() -> GetRTVCache().GetPatternRow();

	// Get the pattern row directly from the PatternBurst expression, not from the RTV cache, because
	// the pattern row is needed by PatternExec::Allocate() before the RTV cache has been updated.
	// The pattern row is also maintained in the RTV cache so that the change flag for pattern row
	// is correctly updated.
	Expr *ee = Burst -> GetSingleRowExecutionExpr();
	int pat_row = (ee != NULL) ? ee -> GetIntValue() : -1;
	if (pat_row == TR_NO_INT)
		pat_row = -1;
	return pat_row;
#endif
}

unsigned int UTL_PBExec::GetIgnoreCount(const UTLDigitalSlice& digSlice) const
{
	UTL_PSBurstRTV &rtv = UTL_BurstManager::instance() -> GetRTVCache();
	if (rtv.GetNumSlices() > 1) {
		EVO_PatSetup *setup = GetPatSetup();
		EV_Clocking *clock = (setup != NULL) ? setup -> GetClockingControl() : NULL;
		if (clock != NULL) {
			int slice_index = clock -> FindSliceIndex(digSlice.GetDomainId(), digSlice.GetDataRatio());
  			if ((slice_index >= 0) && (slice_index < rtv.GetNumSlices()))
				return rtv.GetIgnoreCount(slice_index);
		}
	}
	return rtv.GetIgnoreCount(0);
}

unsigned int UTL_PBExec::GetStopOnCount(const UTLDigitalSlice& digSlice) const
{
	UTL_PSBurstRTV &rtv = UTL_BurstManager::instance() -> GetRTVCache();
	if (rtv.GetNumSlices() > 1) {
		EVO_PatSetup *setup = GetPatSetup();
		EV_Clocking *clock = (setup != NULL) ? setup -> GetClockingControl() : NULL;
		if (clock != NULL) {
			int slice_index = clock -> FindSliceIndex(digSlice.GetDomainId(), digSlice.GetDataRatio());
  			if ((slice_index >= 0) && (slice_index < rtv.GetNumSlices()))
				return rtv.GetStopCount(slice_index);
		}
	}
	return rtv.GetStopCount(0);
}

bool UTL_PBExec::GetCaptFirstFailCycle() const
{
	return UTL_BurstManager::instance() -> GetRTVCache().GetCaptFirstFailCycle();
}

static int utl_GetVector(const UTLDigitalSlice& digSlice, unsigned int lab_id)
{
#if !defined(PHASE_EV_LIB)
	UTLPatLabelSupport lab(lab_id);
	if (lab.Valid())
		return lab.GetStartVector(digSlice);
#else
	EV_Plid lid = lab_id;
	if (lid.Valid())
	    return (lid.SrcVector(EVL_UseAsStart));
#endif
	return 0;
}

bool UTL_PBExec::GetSegmentInfo(const UTLDigitalSlice& digSlice, unsigned int pin_cycle, EV_VSegData& Data) const
{
    ((UTL_PBExec *)this)->ValidSetup();
    bool return_status = false;
    if ((IsValid == true) && (RowInfo.size() > 0) && (PatSetup != NULL))
    {
        StuffPeriodsForBurst(digSlice.GetDomainId());
        int PRowNum = GetPatternRow();
        Data.SetDigitalSlice(digSlice);
        int dataRatio = digSlice.GetDataRatio();
        int wft_cycle = (pin_cycle-1) / dataRatio + 1;  // wft_cycle is the cycle in terms of the overall execution
        int wft_remainder = (pin_cycle-1) % dataRatio;  // fractional cycles in the pin data ratio cycles

        int numRows = RowInfo.size();
        bool stop_found = false;

        int64 pattern_start_time = 0;          // start time of current pattern execution
        int64 cumulative_pattern_duration = 0; // cumulative duration of previous patterns
        int pattern_start_wft_cycles = 0;      // start cycle count of current pattern in wft cycles
        int cumulative_pattern_wft_cycles = 0; // cumulative cycles of previous patterns in wft cycles

        for (int row = 0; (row < numRows) && (stop_found == false); row++)
        {
            if (RowInfo[row].Flags & UTL_PB_ROW_HAS_REF_PATTERN)
                continue;
            EVO_TIPattern *tipat = RowInfo[row].TIPat;
            if ((PRowNum >= 0) && (RowInfo[row].UserRow != PRowNum))
                tipat = NULL;

            PatternLV *patlv = (tipat != NULL) ? tipat->GetGenericPatternLV(digSlice.GetDomainId()) : NULL;
            if (!patlv) continue;

            EV_SegmentLookup *LVSegLookup = patlv->GetSegmentLookup();
            if (LVSegLookup == NULL || LVSegLookup->GetNumVectorIds() == 0)
            {
                Data.SetDataStatus(EVP_MissingLookup);
                return (false);
            }
            //
            // lookup vector count / duration for this pattern execution
            int startvec = (RowInfo[row].Entry != UTL_INV_MODEL_ID) ? utl_GetVector(digSlice, RowInfo[row].Entry) : 0;
            int endvec = (RowInfo[row].Exit != UTL_INV_MODEL_ID) ? utl_GetVector(digSlice, RowInfo[row].Exit) : patlv->NumVectors() - 1;
            int dum1, dum2;
            unsigned32 num_pattern_wft_cycles = 0; // number of cycles (int wft terms)
            int64 pattern_duration = 0;            // duration of pattern execution in ticks
            int stat = LVSegLookup->GetStartStop(startvec, endvec, dum1, dum2, num_pattern_wft_cycles, pattern_duration);
            if ((stat & ~EVP_ErrorMask) == EVP_ErrorBit)
            {
                EV_SegErrorData errData;
                LVSegLookup->GetErrorData (errData);
                Data.AddCount(errData.Offset); // adding offset for the error message
                Data.SetError(patlv->GetPatternLVID(), stat & EVP_ErrorMask);
                return (false);               /* Non deterministic pattern */
            }

            if ((stat & EVP_SegEndedInStop) == EVP_SegEndedInStop)
                stop_found = true;

            pattern_start_time = cumulative_pattern_duration;
            cumulative_pattern_duration += pattern_duration;
            pattern_start_wft_cycles = cumulative_pattern_wft_cycles;
            cumulative_pattern_wft_cycles += num_pattern_wft_cycles;
            //
            // search cycle is in this pattern
            if (wft_cycle <= cumulative_pattern_wft_cycles)
            {
                EV_SegData local_data;
                int local_wft_cycle = wft_cycle - pattern_start_wft_cycles;
                if (LVSegLookup->FindCycle(local_wft_cycle, startvec, endvec, local_data) == 0)
                {
                    Data.Set(local_data);                          // copy seg lookup results and convert to data ratio
                    Data.Pid = patlv -> GetPatternLVID ();         // set local pattern id
                    Data.SetRemainderCycles(wft_remainder);        // add fractional cycles
                    Data.AddStartTic(pattern_start_time); // add elapsed duration from previous patterns
                    Data.AddCount(pattern_start_wft_cycles * dataRatio); // add cycle count from previous patterns
                    return_status = true;
                }
                break;      // out of for loop
            }
        }
        // check if beyond end of data
        if ((cumulative_pattern_wft_cycles < wft_cycle) && ((Data.DataStatus & EVP_SegError) == 0))
        {
            Data.AddStartTic(cumulative_pattern_duration);
            Data.AddCount(cumulative_pattern_wft_cycles * dataRatio);
            Data.SetDataStatus(EVP_BeyondEndOfData | EVP_SegDataValid);
        }
    }
    else 
        Data.SetDataStatus(EVP_MissingSegment);
    return (return_status);
}

bool UTL_PBExec::GetSegmentInfo(const UTLDigitalSlice& digSlice, EV_Plid lid, EV_VSegData& Data) const
{
    ((UTL_PBExec *)this)->ValidSetup();
    bool return_status = false;
    if ((IsValid == true) && (RowInfo.size() > 0) && (PatSetup != NULL))
    {
        StuffPeriodsForBurst(digSlice.GetDomainId());
        int PRowNum = GetPatternRow();
        Data.SetDigitalSlice(digSlice);
        int dataRatio = digSlice.GetDataRatio();

        int numRows = RowInfo.size();
        bool stop_found = false;

        int64 pattern_start_time = 0;          // start time of current pattern execution
        int64 cumulative_pattern_duration = 0; // cumulative duration of previous patterns
        int pattern_start_wft_cycles = 0;      // start cycle count of current pattern in wft cycles
        int cumulative_pattern_wft_cycles = 0; // cumulative cycles of previous patterns in wft cycles

        for (int row = 0; (row < numRows) && (stop_found == false); row++)
        {
            if (RowInfo[row].Flags & UTL_PB_ROW_HAS_REF_PATTERN)
                continue;
            EVO_TIPattern *tipat = RowInfo[row].TIPat;
            if ((PRowNum >= 0) && (RowInfo[row].UserRow != PRowNum))
                tipat = NULL;

            PatternLV *patlv = (tipat != NULL) ? tipat->GetGenericPatternLV(digSlice.GetDomainId()) : NULL;
            if (!patlv) continue;

            EV_SegmentLookup *LVSegLookup = patlv->GetSegmentLookup();
            if (LVSegLookup == NULL || LVSegLookup->GetNumVectorIds() == 0)
            {
                Data.SetDataStatus(EVP_MissingLookup);
                return (false);
            }
            //
            // lookup vector count / duration for this pattern execution
            int startvec = (RowInfo[row].Entry != UTL_INV_MODEL_ID) ? utl_GetVector(digSlice, RowInfo[row].Entry) : 0;
            int endvec = (RowInfo[row].Exit != UTL_INV_MODEL_ID) ? utl_GetVector(digSlice, RowInfo[row].Exit) : patlv->NumVectors() - 1;
            int dum1, dum2;
            unsigned32 num_pattern_wft_cycles = 0; // number of cycles (int wft terms)
            int64 pattern_duration = 0;            // duration of pattern execution in ticks
            int stat = LVSegLookup->GetStartStop(startvec, endvec, dum1, dum2, num_pattern_wft_cycles, pattern_duration);
            if ((stat & ~EVP_ErrorMask) == EVP_ErrorBit)
            {
                EV_SegErrorData errData;
                LVSegLookup->GetErrorData (errData);
                Data.AddCount(errData.Offset); // adding offset for the error message
                Data.SetError(patlv->GetPatternLVID(), stat & EVP_ErrorMask);
                return (false);               /* Non deterministic pattern */
            }

            if ((stat & EVP_SegEndedInStop) == EVP_SegEndedInStop)
                stop_found = true;

            pattern_start_time = cumulative_pattern_duration;
            cumulative_pattern_duration += pattern_duration;
            pattern_start_wft_cycles = cumulative_pattern_wft_cycles;
            cumulative_pattern_wft_cycles += num_pattern_wft_cycles;
            //
            // search vector is in this pattern
            if (tipat->GetTIPatternID () == lid.TIPid())
            {
                EV_SegData local_data;
                int searchvec = utl_GetVector(digSlice, (int)lid);
                if (LVSegLookup->FindVec(searchvec, startvec, endvec, local_data) == 0)
                {
                    Data.Set(local_data);                          // copy seg lookup results and convert to data ratio
                    Data.Pid = patlv -> GetPatternLVID ();         // set local pattern id
                    Data.AddStartTic(pattern_start_time); // add elapsed duration from previous patterns
                    Data.AddCount(pattern_start_wft_cycles * dataRatio); // add cycle count from previous patterns
                    return_status = true;
                }
                break;      // out of for loop
            }
        }
        // check if beyond end of data
        if ((return_status == false) && ((Data.DataStatus & EVP_SegError) == 0))
        {
            Data.AddStartTic(cumulative_pattern_duration);
            Data.AddCount(cumulative_pattern_wft_cycles * dataRatio);
            Data.SetDataStatus(EVP_BeyondEndOfData | EVP_SegDataValid);
        }
    }
    else 
        Data.SetDataStatus(EVP_MissingSegment);
    return (return_status);
}

bool UTL_PBExec::GetSegmentInfo(const UTLDigitalSlice& digSlice, int64_t refTime, EV_VSegData& Data) const
{
    ((UTL_PBExec *)this)->ValidSetup();
    bool return_status = false;
    if ((IsValid == true) && (RowInfo.size() > 0) && (PatSetup != NULL))
    {
        StuffPeriodsForBurst(digSlice.GetDomainId());
        int PRowNum = GetPatternRow();
        Data.SetDigitalSlice(digSlice);
        int dataRatio = digSlice.GetDataRatio();

        int numRows = RowInfo.size();
        bool stop_found = false;
        int64 pattern_start_time = 0;          // start time of current pattern execution
        int64 cumulative_pattern_duration = 0; // cumulative duration of previous patterns
        int pattern_start_wft_cycles = 0;      // start cycle count of current pattern in wft cycles
        int cumulative_pattern_wft_cycles = 0; // cumulative cycles of previous patterns in wft cycles

        for (int row = 0; (row < numRows) && (stop_found == false); row++)
        {
            if (RowInfo[row].Flags & UTL_PB_ROW_HAS_REF_PATTERN)
                continue;
            EVO_TIPattern *tipat = RowInfo[row].TIPat;
            if ((PRowNum >= 0) && (RowInfo[row].UserRow != PRowNum))
                tipat = NULL;
            PatternLV *patlv = (tipat != NULL) ? tipat->GetGenericPatternLV(digSlice.GetDomainId()) : NULL;
            if (!patlv)
                continue;

            EV_SegmentLookup *LVSegLookup = patlv->GetSegmentLookup();
            if (LVSegLookup == NULL || LVSegLookup->GetNumVectorIds() == 0)
            {
                Data.SetDataStatus(EVP_MissingLookup);
                return (false);
            }
            //
            // lookup vector count / duration for this pattern execution
            int startvec = (RowInfo[row].Entry != UTL_INV_MODEL_ID) ? utl_GetVector(digSlice, RowInfo[row].Entry) : 0;
            int endvec = (RowInfo[row].Exit != UTL_INV_MODEL_ID) ? utl_GetVector(digSlice, RowInfo[row].Exit) : patlv->NumVectors() - 1;
            int dum1, dum2;
            unsigned32 num_pattern_wft_cycles = 0; // number of cycles (int wft terms)
            int64 pattern_duration = 0;            // duration of pattern execution in ticks
            int stat = LVSegLookup->GetStartStop(startvec, endvec, dum1, dum2, num_pattern_wft_cycles, pattern_duration);
            if ((stat & ~EVP_ErrorMask) == EVP_ErrorBit)
            {
                EV_SegErrorData errData;
                LVSegLookup->GetErrorData (errData);
                Data.AddCount(errData.Offset); // adding offset for the error message
                Data.SetError(patlv->GetPatternLVID(), stat & EVP_ErrorMask);
                return (false);               /* Non deterministic pattern */
            }
            if ((stat & EVP_SegEndedInStop) == EVP_SegEndedInStop)
                stop_found = true;

            // Following condition needs to be <=, as for that count we want information (even if that is last count of the current pattern)
            // search cycle past end of pattern
            pattern_start_time = cumulative_pattern_duration;
            cumulative_pattern_duration += pattern_duration;
            pattern_start_wft_cycles = cumulative_pattern_wft_cycles;
            cumulative_pattern_wft_cycles += num_pattern_wft_cycles;
            if (refTime <= cumulative_pattern_duration)
            {
                EV_SegData local_data;
                int64 local_refTime = refTime - pattern_start_time;
                if (LVSegLookup->FindTime(local_refTime, startvec, endvec, local_data) == 0)
                {
                    Data.Set(local_data);                               // copy seg lookup results and convert to data ratio
                    Data.Pid = patlv -> GetPatternLVID ();              // set local pattern id
                    Data.AddStartTic(pattern_start_time);      // add elapsed duration from previous patterns
                    Data.AddCount(pattern_start_wft_cycles * dataRatio);// add cycle count from previous patterns
                    Data.SetRemainderTime(refTime - Data.GetStartTic());  // add fractional time
                    return_status = true;
                }
                break;      // out of for loop
            }
        }
        // check if beyond end of data
        if (refTime == EV_SegmentLookup::END_OF_PATTERN || (cumulative_pattern_duration < refTime) && ((Data.DataStatus & EVP_SegError) == 0))
        {   // record the length of the burst
            Data.AddStartTic(cumulative_pattern_duration);
            Data.AddCount(cumulative_pattern_wft_cycles * dataRatio);
            Data.SetDataStatus(EVP_BeyondEndOfData | EVP_SegDataValid);
        }
    }
    else
        Data.SetDataStatus(EVP_MissingSegment);
    return (return_status);
}

// In support of MTD, we need a fast way to get the cycle start and stop time for a set of cycles. The caller will compare multiple
// Slice setups by time to figure out the order of the cycles (between Slice setups) and to figure out any concurrent cycles. The
// caller provides a set of cycles and the routine will return a set of UTLCycleInfo structs with the requested information. This
// method will return false if the pattern execution is not deterministic.

bool UTL_PBExec::GetMTDInfo(const UTLDigitalSlice& digSlice, const std::vector<unsigned int> &cycles, std::vector<UTLCycleInfo> &values) const
{
        ((UTL_PBExec*)this)->ValidSetup();
	bool return_status = false;
	values.clear();
	if ((IsValid == true) && (RowInfo.size() > 0) && (PatSetup != NULL) && (cycles.size() > 0)) {
		EV_VSegData Data(digSlice);
		int PRowNum = GetPatternRow();
		int domainId = digSlice.GetDomainId();
		int dataRatio = digSlice.GetDataRatio();
		int ncycles = cycles.size();
		values.resize(ncycles);
		std::vector<unsigned int> dr1_cycles(cycles.size());
		std::vector<unsigned int> cycles_rem(cycles.size());
		for (int zz = 0; zz < ncycles; zz++) {			// initialize the results to values indicating no measurement
			values[zz].Cycle = cycles[zz];
			values[zz].Vec = -1;
			values[zz].CycleStart = 0;
			values[zz].CycleEnd = 0;
			dr1_cycles[zz] = ((cycles[zz] - 1) / dataRatio) + 1;
			cycles_rem[zz] = (cycles[zz] - 1) % dataRatio;
		}
                StuffPeriodsForBurst(digSlice.GetDomainId());
		int cyc_index = 0;
	        int numRows = RowInfo.size();
                int64 cumulative_pattern_duration = 0;
                int cumulative_pattern_cycles = 0;
		bool stop_found = false;
		for (int row = 0; (row < numRows) && (stop_found == false); row++) {
                    if (RowInfo[row].Flags & UTL_PB_ROW_HAS_REF_PATTERN)
                        continue;
              		EVO_TIPattern* tipat = RowInfo[row].TIPat;
			if ((PRowNum >= 0) && (RowInfo[row].UserRow != PRowNum))
                		tipat = NULL;
			PatternLV *patlv = (tipat != NULL) ? tipat -> GetGenericPatternLV(domainId) : NULL;
			if ((tipat != NULL) && (patlv != NULL)) {
				EV_SegmentLookup *LVSegLookup = patlv -> GetSegmentLookup();
				if (LVSegLookup == NULL || LVSegLookup->GetNumVectorIds() == 0)		// Pattern error
					return false;
                                //
                                // lookup vector count / duration for this pattern execution
				int startvec = (RowInfo[row].Entry != UTL_INV_MODEL_ID) ? utl_GetVector(digSlice, RowInfo[row].Entry) : 0;
				int endvec = (RowInfo[row].Exit != UTL_INV_MODEL_ID) ? utl_GetVector(digSlice, RowInfo[row].Exit) : patlv -> NumVectors() - 1;
				int dum1, dum2;
				unsigned32 num_pattern_wft_cycles = 0; // number of cycles (int wft terms)
				int64 pattern_duration = 0;           // duration of pattern execution in ticks
				int stat = LVSegLookup -> GetStartStop(startvec, endvec, dum1, dum2, num_pattern_wft_cycles, pattern_duration);
				if ((stat & ~EVP_ErrorMask) == EVP_ErrorBit)
					return false;               /* Non deterministic pattern */
				if ((stat & EVP_SegEndedInStop) == EVP_SegEndedInStop)
					stop_found = true;

				unsigned int pat_end_cycle = Data.GetCount () + num_pattern_wft_cycles;
                // Following condition needs to be <=, as for that count we want information (even if that is last count of the current pattern)
				if (dr1_cycles[cyc_index] <= pat_end_cycle) {
					EV_SegData local_data;
					while(dr1_cycles[cyc_index] <= pat_end_cycle) {
						if (LVSegLookup -> FindCycle ((dr1_cycles[cyc_index] - Data.GetCount ()), startvec, endvec, local_data) == 0) {
                                                        int64_t real_tick = local_data.Period / dataRatio;
							values[cyc_index].Vec = local_data.Offset;
							values[cyc_index].CycleStart = local_data.StartTime + Data.GetStartTic() + (cycles_rem[cyc_index] * real_tick);
							values[cyc_index].CycleEnd = values[cyc_index].CycleStart + real_tick;
						}
						cyc_index++;
						if (cyc_index >= ncycles)
							return true;
					}
				}
                    // Update the record with current pattern information
				Data.AddCount (num_pattern_wft_cycles);
				Data.AddStartTic (pattern_duration);
			}
		}
	}
	return false;
}

struct utl_SegRowInfo {
	int startvec;
	int endvec;
	int startcyc;
	int endcyc;
	int64 starttime;
	int64 duration;
	PatternLV *srcpat;
	EV_SegmentLookup *seglu;
};

int64 UTL_PBExec::FindStringInField(int domainId, const char *str, ev_FindInField field, int64 reftime, int forward, int case_sensitive) const
{
        ((UTL_PBExec*)this)->ValidSetup();
	int64 ret_value = -1;
	int ref_vec = -1;
	int ref_row = -1;
	std::vector<utl_SegRowInfo> SegRI;
	int numRows = RowInfo.size();
	if ((IsValid == true) && (RowInfo.size() > 0) && (PatSetup != NULL)) {
                StuffPeriodsForBurst(domainId);
		EV_VSegData Data(UTLDigitalSlice(domainId, 1));
		int PRowNum = GetPatternRow();
		utl_SegRowInfo RI;
		int64 next_time = 0;
		int next_cyc = 1;

		bool stop_found = false;
		for (int row = 0; (row < numRows) && (stop_found == false); row++) {
                    if (RowInfo[row].Flags & UTL_PB_ROW_HAS_REF_PATTERN)
                        continue;
              		EVO_TIPattern* tipat = RowInfo[row].TIPat;
			if ((PRowNum >= 0) && (RowInfo[row].UserRow != PRowNum))
                		tipat = NULL;
			PatternLV *patlv = (tipat != NULL) ? tipat -> GetGenericPatternLV(domainId) : NULL;
			if ((tipat != NULL) && (patlv != NULL)) {
				RI.srcpat = patlv;
				EV_SegmentLookup *LVSegLookup = patlv -> GetSegmentLookup();
				if (LVSegLookup == NULL || LVSegLookup->GetNumVectorIds() == 0)
					return -1;
				RI.seglu = LVSegLookup;
                                //
                                // lookup vector count / duration for this pattern execution
				UTLDigitalSlice digSlice(domainId, 1);
				RI.startvec = (RowInfo[row].Entry != UTL_INV_MODEL_ID) ? utl_GetVector(digSlice, RowInfo[row].Entry) : 0;
				RI.endvec = (RowInfo[row].Exit != UTL_INV_MODEL_ID) ? utl_GetVector(digSlice, RowInfo[row].Exit) : patlv -> NumVectors() - 1;
				int dum1, dum2;
				unsigned32 num_pattern_wft_cycles = 0; // number of cycles (int wft terms)  
				int64 pattern_duration = 0;           // duration of pattern execution in ticks
				int stat = LVSegLookup -> GetStartStop(RI.startvec, RI.endvec, dum1, dum2, num_pattern_wft_cycles, pattern_duration);
				if ((stat & ~EVP_ErrorMask) == EVP_ErrorBit)
					return -1;               /* Non deterministic pattern */
				if ((stat & EVP_SegEndedInStop) == EVP_SegEndedInStop)
					stop_found = true;
				RI.startcyc = next_cyc;
				RI.endcyc = RI.startcyc + num_pattern_wft_cycles;
				next_cyc += num_pattern_wft_cycles;
				RI.starttime = next_time;
				RI.duration = pattern_duration;
				next_time += pattern_duration;
				SegRI.push_back(RI);				// remember this setup so we can come back to it if needed

                // Following condition needs to be <=, as for that count we want information (even if that is last count of the current pattern)
				if ((ref_row < 0) && (reftime <= (Data.GetStartTic () + pattern_duration))) {
					EV_SegData local_data;
					if (LVSegLookup -> FindTime ((reftime - Data.GetStartTic ()), RI.startvec, RI.endvec, local_data) == 0) {
						ref_row = row;
						ref_vec = local_data.Offset;
						if (forward == false)
						break;				// got enough information, go find the information
					}
                		}
				Data.AddCount(num_pattern_wft_cycles);
				Data.AddStartTic(pattern_duration);
			}
		}
	}

	if ((SegRI.size() > 0) && (ref_row >= 0) && (ref_vec >= 0)) {
		if (forward) {			// search from ref to the end of the burst
			for (int row = ref_row; row < numRows; row++) {
                            if (RowInfo[row].Flags & UTL_PB_ROW_HAS_REF_PATTERN)
                                continue;
				int alt_offset = -1;
				int loc_found = SegRI[row].srcpat -> FindStringInField(str, field, (row == ref_row) ? ref_vec : SegRI[row].startvec, alt_offset, forward, case_sensitive);
				if (loc_found >= 0) {
					EV_SegData local_data;
					if (SegRI[row].seglu -> FindVec(loc_found, SegRI[row].startvec, SegRI[row].endvec, local_data, 0, 1) == 0)
						ret_value = SegRI[row].starttime + local_data.StartTime;
					break;
				}
			}
		}
		else {				// search from ref to beggining of burst
			for (int row = ref_row; row >= 0; row--) {
                            if (RowInfo[row].Flags & UTL_PB_ROW_HAS_REF_PATTERN)
                                continue;
				int alt_offset = -1;
				int loc_found = SegRI[row].srcpat -> FindStringInField(str, field, (row == ref_row) ? ref_vec : SegRI[row].endvec, alt_offset, forward, case_sensitive);
				if (loc_found >= 0) {
					EV_SegData local_data;
					if (SegRI[row].seglu -> FindVec(loc_found, SegRI[row].startvec, SegRI[row].endvec, local_data, 0, 1) == 0)
						ret_value = SegRI[row].starttime + local_data.StartTime;
					break;
				}
			}
		}
	}
	return ret_value;
}

//
// Get the simulated vector execution from seglookup for the burst.
// Complicating factors:
//    The seglookup is simulating whole vector execution, but the returned data is in terms of pin cycles, i.e.
//       dataRatio multiplied vectors.
//    The specified start/end times might be partway into a vector. We need to figure in this offset in "pin cycles"
//    The seglookup counts are all 1-based.
bool UTL_PBExec::GetSegmentVectorMap(const UTLDigitalSlice& digSlice, int64 start_tic, int64 end_tic, EV_VSegVectorMap& VectorMap) const
{
    ((UTL_PBExec *)this)->ValidSetup();
    if (end_tic < start_tic && end_tic != EV_SegmentLookup::END_OF_PATTERN)
    {
        VectorMap.SetDataStatus(EVP_InvalidTimes);
        return (false);
    }
    //
    // Stop on count overrides the end of the pattern.
    unsigned int stopCount = GetStopOnCount(digSlice);
    if (stopCount > 0)
    {
        EV_VSegData stopOnCountCycle;
        if (GetSegmentInfo(digSlice, stopCount, stopOnCountCycle))
        {
            int64 stop_count_time = stopOnCountCycle.GetEndTic();
            if (start_tic > stop_count_time)
            {
                VectorMap.SetDataStatus(EVP_InvalidTimes);
                return (false);
            }
            end_tic = (end_tic == EV_SegmentLookup::END_OF_PATTERN) ? stop_count_time : min(stop_count_time, end_tic);
        }
    }
    int ignore_count = GetIgnoreCount(digSlice);
    if (ignore_count == TR_NO_INT)
        ignore_count = 0;
    int domainId = digSlice.GetDomainId();
    int dataRatio = digSlice.GetDataRatio();
    int sref_row = -1;        // row index of the pattern which contains the start cycle.
    int sref_cyc = -1;        // start cycle relative the pattern row
    int starting_cycle = -1;  // start cycle relative to the start of the burst
    int ending_cycle = -1;    // end cycle relative to the start of the burst
    int64 sref_time = 0;
    int eref_row = -1;        // row  index of the row that contains the end cycle
    int eref_cyc = -1;        // end cycle relative the pattern row
    std::vector<utl_SegRowInfo> SegRI;
    int numRows = RowInfo.size();
    if ((IsValid == true) && (RowInfo.size() > 0) && (PatSetup != NULL))
    {
        StuffPeriodsForBurst(digSlice.GetDomainId());
        int PRowNum = GetPatternRow();
        utl_SegRowInfo RI;
        int64 next_time = 0;
        int next_cyc = 1;

        int64 cumulative_pattern_duration = 0;
        int cumulative_pattern_cycles = 0;
        bool stop_found = false;
        int last_row = -1;
        for (int row = 0; (row < numRows) && (stop_found == false); row++)
        {
            if (RowInfo[row].Flags & UTL_PB_ROW_HAS_REF_PATTERN)
                continue;
            EVO_TIPattern *tipat = RowInfo[row].TIPat;
            if ((PRowNum >= 0) && (RowInfo[row].UserRow != PRowNum))
                tipat = NULL;
            PatternLV *patlv = (tipat != NULL) ? tipat->GetGenericPatternLV(domainId) : NULL;
            if (!patlv)
                continue;

            RI.srcpat = patlv;
            EV_SegmentLookup *LVSegLookup = patlv->GetSegmentLookup();
            if (LVSegLookup == NULL || LVSegLookup->GetNumVectorIds() == 0)
                return (-1);
            RI.seglu = LVSegLookup;
            //
            // lookup vector count / duration for this pattern execution
            RI.startvec = (RowInfo[row].Entry != UTL_INV_MODEL_ID) ? utl_GetVector(digSlice, RowInfo[row].Entry) : 0;
            RI.endvec = (RowInfo[row].Exit != UTL_INV_MODEL_ID) ? utl_GetVector(digSlice, RowInfo[row].Exit) : patlv->NumVectors() - 1;
            int dum1, dum2;
            unsigned32 num_pattern_wft_cycles = 0; // number of cycles (int wft terms)
            int64 pattern_duration = 0;           // duration of pattern execution in ticks
            int stat = LVSegLookup->GetStartStop(RI.startvec, RI.endvec, dum1, dum2, num_pattern_wft_cycles, pattern_duration);
            if (stat < 0)
                return (-1);               /* Non deterministic pattern */
            if ((stat & EVP_SegEndedInStop) == EVP_SegEndedInStop)
                stop_found = true;
            RI.startcyc = 1;                        // want everything local to the row
            RI.endcyc = (RI.startcyc + num_pattern_wft_cycles) - 1;
            next_cyc += num_pattern_wft_cycles;
            RI.starttime = next_time;
            RI.duration = pattern_duration;
            next_time += pattern_duration;

            // Following condition needs to be <=, as for that count we want information (even if that is last count of the current pattern)
            if ((sref_row < 0) && (start_tic <= (cumulative_pattern_duration + pattern_duration)))
            {
                EV_SegData local_data;
                int64 local_time = (start_tic - cumulative_pattern_duration);
                if (LVSegLookup->FindTime(local_time, RI.startvec, RI.endvec, local_data) == 0)
                {
                    EV_VSegData local_data_slice(digSlice, local_data);
                    local_data_slice.SetRemainderTime(local_time - local_data_slice.GetStartTic());
                    sref_cyc = local_data_slice.GetCount();                         // cycle offset into this pattern
                    local_data_slice.AddStartTic(cumulative_pattern_duration);      // add elapsed duration from previous patterns
                    local_data_slice.AddCount(cumulative_pattern_cycles);           // add cycle count from previous patterns
                    sref_row = row;
                    starting_cycle = local_data_slice.GetCount();                   // cycle offset into burst execution
                    sref_time = local_data_slice.GetStartTic();
                }
            }
            if (eref_row < 0)
            {
                EV_SegData local_data;
                int64 local_time = (end_tic == EV_SegmentLookup::END_OF_PATTERN) ? EV_SegmentLookup::END_OF_PATTERN : (end_tic - cumulative_pattern_duration);
                if (LVSegLookup->FindTime(local_time, RI.startvec, RI.endvec, local_data) == 0)
                    eref_row = row;

                EV_VSegData local_data_slice(digSlice, local_data);
                if (local_time != EV_SegmentLookup::END_OF_PATTERN)
                    local_data_slice.SetRemainderTime(local_time - local_data_slice.GetStartTic());
                eref_cyc = local_data_slice.GetCount();                         // cycle offset into this pattern
                local_data_slice.AddStartTic(cumulative_pattern_duration);      // add elapsed duration from previous patterns
                local_data_slice.AddCount(cumulative_pattern_cycles);           // add cycle count from previous patterns
                ending_cycle =  local_data_slice.GetCount();                    // cycle offset into the burst
            }
            if (sref_row >= 0)
                SegRI.push_back(RI);                    // remember this setup so we can come back to it if needed
            if (eref_row >= 0)
                break;

            last_row = row;
            cumulative_pattern_duration += pattern_duration;
            cumulative_pattern_cycles += num_pattern_wft_cycles * dataRatio;
        }
        // if we went beyond the end of the burst, just use the end of the burst
        if (eref_row == -1)
            eref_row = last_row;
    }
    if ((SegRI.size() > 0) && (sref_row >= 0) && (eref_row >= 0))
    {
        int nrows = SegRI.size();
        unsigned int ncycles = ending_cycle - starting_cycle + 1; // number of pin period cycles (multiplied by dataRatio)
        VectorMap.Init(digSlice, ncycles);
        PatternLV **patData = VectorMap.GetPatDataArray();
        int64 *perData = VectorMap.GetPeriodDataArray();
        int64 *cycleTimes = VectorMap.GetCycleTimeArray();
        int *cycleCounts = VectorMap.GetCycleCountArray();
        int *vecOffsets = VectorMap.GetVectorOffsetArray();
        int *rptNums = VectorMap.GetRepeatNumArray();
        int *inhibitedCounts = VectorMap.GetInhibitedCountArray();
        int *dataRatioCounts = VectorMap.GetDataRatioCountArray();
        int64 cyc_time = sref_time;
        unsigned int cyc_count = starting_cycle;
        unsigned int inhibited_count = inhibitedCounts[0];
        int index = 0;
        for (int row = sref_row; row <= eref_row; row++)
        {
            if (RowInfo[row].Flags & UTL_PB_ROW_HAS_REF_PATTERN)
                continue;
            utl_SegRowInfo& RI = SegRI[row - sref_row];

            EV_SegVMap PMap;
            int startvec = RI.startvec;
            int endvec = RI.endvec;
            int startcyc = (row == sref_row) ? sref_cyc : (RI.startcyc * dataRatio) - dataRatio + 1; // start at sref_cyc in the start row, otherwise first vec
            int endcyc = (row == eref_row) ? eref_cyc + 1 : (RI.endcyc * dataRatio); // start at eref_cyc in the last row, otherwise last vec
            int nlocal_cyc = (endcyc - startcyc) + 1;                  // number of pin cycles for this row
            int startWFTRefCycle = (startcyc - 1) / dataRatio + 1;       // cycle counts are 1-based
            int endWFTRefCycle = (endcyc - 1) / dataRatio + 1;
            PMap.Init(endWFTRefCycle - startWFTRefCycle + 1);
            int ret_cnt = RI.seglu->GetFlatVectorData(startvec, endvec, startWFTRefCycle, endWFTRefCycle, PMap, 1);
            //
            // Segment lookup results are in terms of WFTRefCycles (i.e. dataRatio 1 cycles). Convert those results to be
            // in terms of the pin's cycles, which can have dataRatio > 1.
            // This is complicated by the fact that the specified start/end times may not have fallen onto an even WFTRef
            // cycle boundary.
            if (ret_cnt <= (endWFTRefCycle - startWFTRefCycle + 1))
            {
                PatternLV **pmap_patdata = PMap.GetPatDataArray();
                int64 *pmap_period = (int64 *)PMap.PeriodData.GetArray();
                int *pmap_vecoff = PMap.VectorOffset.GetArray();
                int *pmap_rptnum = PMap.RepeatNum.GetArray();
                int *pmap_inhibitedCount = PMap.InhibitedCount.GetArray();
                int *pmap_inhibitOn = PMap.InhibitOn.GetArray();
                int startDataRatioCounts = (row == sref_row) ? ((startcyc - 1) % dataRatio) : 0;   // pin cycle's offset into the wftref cycle
                for (int cyc = 0; cyc < nlocal_cyc; cyc++)
                {
                    int wftRefCycle = (cyc + startDataRatioCounts) / dataRatio;    // index of the wftref cycle
                    int dataRatioCount = (cyc + startDataRatioCounts) % dataRatio; // pin cycle's offset into the wftref cycle
                    if (wftRefCycle >= ret_cnt)
                        break;                             // don't go beyond the returned cycle count

                    int64 pin_period = (pmap_period[wftRefCycle] / dataRatio);
                    patData[index] = pmap_patdata[wftRefCycle];
                    perData[index] = pin_period;
                    vecOffsets[index] = pmap_vecoff[wftRefCycle];
                    rptNums[index] = pmap_rptnum[wftRefCycle];
                    if (cyc_count <= ignore_count || (PMap.m_perCycleFlags[wftRefCycle] & EV_SegVMap::FailsInhibitedCycleFlag))
                        VectorMap.m_perCycleFlags[index] |= EV_VSegVectorMap::FailsInhibitedCycleFlag;
                    cycleTimes[index] = cyc_time;
                    cycleCounts[index] = cyc_count++;
                    if (pmap_inhibitOn[wftRefCycle] == TRUE)
                        inhibited_count++;
                    inhibitedCounts[index] = inhibited_count;
                    dataRatioCounts[index] = dataRatioCount;
                    cyc_time += pin_period; 
                    if (++index >= ncycles)                 // it's possible that stopping condition will cause ret_cnt to be larger than the end_tic time
                        break;
                }
            }
            else
                return (false);                   // non deterministic pattern
        }
        return (true);
    }
    return (false);
}

bool UTL_PBExec::GetSegmentErrorData(const UTLDigitalSlice& digSlice, EV_SegErrorData &ErrData) const
{
	if ((IsValid == true) && (RowInfo.size() > 0) && (PatSetup != NULL)) {
		int numRows = RowInfo.size();
		for (int row = 0; row < numRows; row++) {
                    if (RowInfo[row].Flags & UTL_PB_ROW_HAS_REF_PATTERN)
                        continue;
              		EVO_TIPattern* tipat = RowInfo[row].TIPat;
			PatternLV *patlv = (tipat != NULL) ? tipat -> GetGenericPatternLV(digSlice.GetDomainId()) : NULL;
			EV_SegmentLookup *LVSegLookup = (patlv != NULL) ? patlv -> GetSegmentLookup () : NULL;
			if ((LVSegLookup == NULL) || (LVSegLookup->GetNumVectorIds() == 0)) {
				ErrData.Init();
				ErrData.Pid = patlv -> GetPatternLVID();
				ErrData.DataStatus = (EVP_VSegStatus_t)(EVP_MissingLookup | EVP_ErrorBit);
				return false;
			}
                        else
                        {
                            LVSegLookup->GetErrorData(ErrData);
                            if (ErrData.DataStatus != 0)
                                return false;
                        }
		}
		return true;
	}
	return false;
}

static void utl_GetMinMaxPeriods (const UTLDigitalSlice& digSlice, EV_SegmentLookup &LU, EVO_PatSetup &pat_setup, int64 &MinPer, int64 &MaxPer)
{
    // Program the periods for all VectorIds
    VDoubleArray WFTNameIdPeriods (BASE_SHMINFO,-1.0);
    int NumVectorIds = LU.GetNumVectorIds ();
    int max_periods = 4; // evx8 allows four periods per vectorid
    WFTNameIdPeriods.PreSize (max_periods);

    MinPer = 0xFFFFFFFFFFFFFFULL;
    MaxPer = 0;
    // Retrieve the periods for each WFTNameId in the lookup
    int vid_index = 0;
    for (vid_index = 0; vid_index < NumVectorIds; vid_index++) {
        EVP_VectorID vectorid (LU.GetVectorId (vid_index));
        EV_WFTNameId wftnameid = vectorid.GetWFTNameId ();
        if (wftnameid.Valid ()) {
            // fix wftnameid if we are using a different patsetup
            if (wftnameid.GetCpgid () != pat_setup.GetCpgid ()) {
                const char *wftnameid_name = wftnameid.GetName ();
                if (wftnameid_name != NULL) {
                    EV_WFTNameId patsetup_wftnameid (wftnameid_name, pat_setup.GetCpgid ());
                    if (patsetup_wftnameid.Valid ())
                        wftnameid = patsetup_wftnameid;
                } // if (wftnameid_name != NULL)
            } // if (wftnameid.GetCpgid () != pat_setup.GetCpgid ())
            pat_setup.GetPeriodsForWFTNameId (digSlice.GetDomainId(), wftnameid, WFTNameIdPeriods);
            for (int ii = 0; ii < max_periods; ii++) {
                double per = WFTNameIdPeriods[ii] / digSlice.GetDataRatio(); // convert to pin WFTRef pin period
                if (per < 0) break;
                int64 per_tic = EV_CURTP->Stage3()->TimeToTicks(per);
                MaxPer = max(per_tic, MaxPer);
                MinPer = min(per_tic, MinPer);
            }
            WFTNameIdPeriods.Zap();
        } // if (wftnameid.Valid ())
    }
}

int UTL_PBExec::GetSegmentPeriodInfo(const UTLDigitalSlice& digSlice, int64 &MinPer, int64 &MaxPer) const
{
	int ret_status = 0;
	MinPer = 0xFFFFFFFFFFFFFFULL;
	MaxPer = 0;
	if ((IsValid == true) && (RowInfo.size() > 0) && (PatSetup != NULL)) {
		int numRows = RowInfo.size();
		for (int row = 0; row < numRows; row++) {
                    if (RowInfo[row].Flags & UTL_PB_ROW_HAS_REF_PATTERN)
                        continue;
              		EVO_TIPattern* tipat = RowInfo[row].TIPat;
			PatternLV *patlv = (tipat != NULL) ? tipat -> GetGenericPatternLV(digSlice.GetDomainId()) : NULL;
			EV_SegmentLookup *LVSegLookup = (patlv != NULL) ? patlv -> GetSegmentLookup () : NULL;
			if ((LVSegLookup == NULL) || (LVSegLookup->GetNumVectorIds() == 0))
				ret_status |= EVP_MissingLookup;
			else  {
				int64 loc_min = 0xFFFFFFFFFFFFFFULL, loc_max = 0;
				utl_GetMinMaxPeriods(digSlice, *LVSegLookup, *PatSetup, loc_min, loc_max);
				if (loc_min < MinPer)
					MinPer = loc_min;
				if (loc_max > MaxPer)
					MaxPer = loc_max;
			}
		}
	}
	if (MaxPer < MinPer)
		ret_status |= EVP_NoPeriods;
	return ret_status;
}

class scan_fails_callback_t {
public:
    scan_fails_callback_t(const UTL_ScanFailSortInfo &sort_info, UTL_ScanFailSortInfo::const_iterator &it, int len,
                          std::vector<int> &pid, std::vector<int> &vec, std::vector<int> &sreg, std::vector<int> &sbit);
    ~scan_fails_callback_t();

    bool GetStatus() const { return stat; }
    unsigned32 GetOffset() const { return cycle_offset; }
    void AddOffset(unsigned32 count) { cycle_offset += count; }

    static unsigned32 callback_func(unsigned32 cyc, const EV_SegData &data);
private:
    const UTL_ScanFailSortInfo &info;
    UTL_ScanFailSortInfo::const_iterator &it1;
    int data_len;
    std::vector<int> &pid_lu;
    std::vector<int> &vec_lu;
    std::vector<int> &sreg_lu;
    std::vector<int> &sbit_lu;
    unsigned32 cycle_offset;
    static scan_fails_callback_t *ptr;
    bool stat;

    scan_fails_callback_t(const scan_fails_callback_t &);       // disable
    scan_fails_callback_t &operator = (const scan_fails_callback_t &);  // disable
};

scan_fails_callback_t *scan_fails_callback_t::ptr = NULL;

scan_fails_callback_t::scan_fails_callback_t(const UTL_ScanFailSortInfo &sort_info, UTL_ScanFailSortInfo::const_iterator &it, int len,
                                             std::vector<int> &pid, std::vector<int> &vec, std::vector<int> &sreg, std::vector<int> &sbit) :
                                             info(sort_info), it1(it), pid_lu(pid), data_len(len), vec_lu(vec), sreg_lu(sreg), sbit_lu(sbit), cycle_offset(0), stat(false)
{
    ptr = this;
}

scan_fails_callback_t::~scan_fails_callback_t()
{
    ptr = NULL;
}

unsigned32 scan_fails_callback_t::callback_func(unsigned32 cyc, const EV_SegData &data)
{
    if (ptr != NULL) {
        if (cyc == (ptr -> it1 -> first - ptr -> cycle_offset)) {
            int loc = ptr -> it1 -> second.first;
            if ((loc >= 0) && (loc < ptr -> data_len)) {
                ptr -> pid_lu[loc] = data.Pid;
                ptr -> vec_lu[loc] = data.Offset;
                if (data.Scan) {
                    ptr -> sreg_lu[loc] = data.ScanRegister;
                    ptr -> sbit_lu[loc] = data.RptNum;
                }
                ++(ptr -> it1);
                if (ptr -> it1 == ptr -> info.end()) {
                    ptr -> stat = true;
                    return 0;
                }
            }
            else
                return 0;
        }
        if (data.EndedByStop)
            ptr -> cycle_offset += cyc;
        return ptr -> it1 -> first - ptr -> cycle_offset;
    }
    return 0;
}

/* ***************************************************************************** */

bool UTL_PBExec::ScanFailSimulate(const UTLDigitalSlice& digSlice, int len, const UTL_ScanFailSortInfo &trans_lu, 
                                  std::vector<int> &pid_lu, std::vector<int> &vec_lu, std::vector<int> &sreg_lu, std::vector<int> &sbit_lu) const
{
    bool return_status = false;
    if ((IsValid == true) && (RowInfo.size() > 0) && (PatSetup != NULL)) {
        bool stop_found = false;
        UTL_ScanFailSortInfo::const_iterator it1 = trans_lu.begin();
        scan_fails_callback_t *CB = new scan_fails_callback_t(trans_lu, it1, len, pid_lu, vec_lu, sreg_lu, sbit_lu);
        int PRowNum = GetPatternRow();
        int numRows = RowInfo.size();
        // now loop through all the rows and simulate execution
        for (int row = 0; row < numRows; row++) {
            if (RowInfo[row].Flags & UTL_PB_ROW_HAS_REF_PATTERN)
                continue;
            EVO_TIPattern *tipat = RowInfo[row].TIPat;
            if ((PRowNum >= 0) && (RowInfo[row].UserRow != PRowNum))
                tipat = NULL;
            PatternLV *patlv = (tipat != NULL) ? tipat->GetGenericPatternLV(digSlice.GetDomainId()) : NULL;
            if (patlv == NULL)
                continue;
            EV_SegmentLookup *LVSegLookup = patlv -> GetSegmentLookup();
            if (LVSegLookup == NULL || LVSegLookup -> GetNumVectorIds() == 0)
                return false;
            utl_StuffPeriods(digSlice.GetDomainId(), *LVSegLookup, *PatSetup);

            int startvec = (RowInfo[row].Entry != UTL_INV_MODEL_ID) ? utl_GetVector(digSlice, RowInfo[row].Entry) : 0;
            int endvec = (RowInfo[row].Exit != UTL_INV_MODEL_ID) ? utl_GetVector(digSlice, RowInfo[row].Exit) : patlv->NumVectors() - 1;
            int stat = LVSegLookup -> CycleCallback(it1 -> first - CB -> GetOffset(), startvec, endvec, scan_fails_callback_t::callback_func);
            if ((stat & ~EVP_ErrorMask) == EVP_ErrorBit)
                return false;
            if (row < (numRows - 1)) {
                // For scan pattern, use pattern count as cycle count as it only allows RPT and NOP as micro-instruction and does not support labels for start/stop in middle of scan pattern
                if (patlv -> IsScanPattern()) {
                    CB -> AddOffset(patlv->GetPatternCount());
                }
                else { // For non-scan pattern, simulate to get cycle count
                    int dummy_start_ii;
                    int dummy_end_ii;
                    unsigned32 cycles = 0;
                    int64 dummy_dur;
                    if (LVSegLookup -> GetStartStop (startvec, endvec, dummy_start_ii, dummy_end_ii, cycles, dummy_dur) == 0)
                        CB -> AddOffset(cycles);
                }
            }
        }
        return_status = CB -> GetStatus();
        delete CB;
    }
    return return_status;
}

bool UTL_PBExec::SimulateExecution(const UTLDigitalSlice& digSlice, int pat_row, unsigned int &cycles, UTL::Pattern &pat, int &offset) const
{
#if !defined(PHASE_EV_LIB)
    ((UTL_PBExec*)this)->ValidSetup();
    int numRows = RowInfo.size();
    cycles = 0;
    int pid = -1;
    PatternLV *end_pat = NULL;
    offset = -1;
    if ((IsValid == true) && (RowInfo.size() > 0) && (PatSetup != NULL)) {
        bool stop_found = false;
        int num_sim = 0;
        for (int row = 0; (row < numRows) && (stop_found == false); row++) {
            if (RowInfo[row].Flags & UTL_PB_ROW_HAS_REF_PATTERN)
                continue;
            EVO_TIPattern* tipat = RowInfo[row].TIPat;
            if ((pat_row >= 0) && (RowInfo[row].UserRow != pat_row))
                tipat = NULL;
            PatternLV *patlv = (tipat != NULL) ? tipat -> GetGenericPatternLV(digSlice.GetDomainId()) : NULL;
            if ((tipat != NULL) && (patlv != NULL)) {
                EV_SegmentLookup *LVSegLookup = patlv -> GetSegmentLookup();
                if (LVSegLookup == NULL || LVSegLookup->GetNumVectorIds() == 0)
                    return false;
                utl_StuffPeriods(digSlice.GetDomainId(), *LVSegLookup, *PatSetup);
                int startvec = (RowInfo[row].Entry != UTL_INV_MODEL_ID) ? utl_GetVector(digSlice, RowInfo[row].Entry) : 0;
                int endvec = (RowInfo[row].Exit != UTL_INV_MODEL_ID) ? utl_GetVector(digSlice, RowInfo[row].Exit) : patlv -> NumVectors() - 1;
                unsigned int ncycles, ninhibit;
                int64 duration = 0;
                int status_info = LVSegLookup -> GetLastCountAndOffset(startvec, endvec, ncycles, ninhibit, offset, duration, pid);
                if ((status_info & ~EVP_ErrorMask) == EVP_ErrorBit)
                    return false;                   /* Non deterministic pattern */
                if ((status_info & EVP_SegEndedInStop) == EVP_SegEndedInStop)
                    stop_found = true;
                end_pat = EV_CURTP -> GetPatternLV(pid);
                ncycles -= ninhibit;
                cycles += ncycles;
                num_sim++;
            }
        }
        if (num_sim > 0) {
            pat = (end_pat != NULL) ? UTL::Pattern::Find(end_pat -> GetName()) : UTL::Pattern();
            return true;        
        }
    }
#endif
    return false;
}

bool UTL_PBExec::GetUserInfo(const UTLDigitalSlice& digSlice, unsigned int cycle, unsigned int& Pat, unsigned int& vec, double& time, int& scanBit, int& scanRegister) const
{
	EV_VSegData VSegData;
	scanBit = -1;
	scanRegister = -1;
	bool ret = GetSegmentInfo (digSlice, cycle, VSegData);
	if (ret == true) {
		BaseStatusObj *obj = EV_CURTP -> GetPatternLV((int)VSegData.Pid);
		if ((obj != NULL) && (obj -> GetType() == EV_PATTERN_LV)) {
			EVO_TIPattern *tipat = ((PatternLV *)obj) -> GetParentObj();
			if (tipat != NULL) {
				Pat = tipat -> GetTIPatternID();
				vec = VSegData.Offset;
				time = VSegData.GetStartTime ();
				if ((VSegData.DataStatus & EVP_SegDataScan) == EVP_SegDataScan) {
					if (VSegData.TotalRpt > 1) {  // only report a scan bit for a scan vector
						scanBit = VSegData.RptNum;  // location in scan chain
						scanRegister = VSegData.ScanRegister;  // relative number of the scan chain.
					}
				}
				return true;
			}
		}
	}
	return false;
}

bool UTL_PBExec::GetUserInfo(const UTLDigitalSlice& digSlice, const double time, unsigned int& Pat, unsigned int& vec, unsigned int& cycle) const
{
	EV_VSegData VSegData;
	int64 refTime = EV_CURTP->Stage3()->TimeToTicks(time);
	bool ret = GetSegmentInfo (digSlice, refTime, VSegData);
	if (ret == TRUE) {
		BaseStatusObj *obj = EV_CURTP -> GetPatternLV((int)VSegData.Pid);
		if ((obj != NULL) && (obj -> GetType() == EV_PATTERN_LV)) {
			EVO_TIPattern *tipat = ((PatternLV *)obj) -> GetParentObj();
			if (tipat != NULL) {
				Pat = tipat -> GetTIPatternID();
				vec = VSegData.Offset;
				cycle = (unsigned int)VSegData.GetCount();
				return true;
			}
		}
	}
	return false;
}

bool UTL_PBExec::GetScanInfo(const UTLDigitalSlice& digSlice, unsigned int cycle, int&scanBit, int& scanRegister) const
{
	EV_VSegData VSegData;
	scanBit = -1;
	scanRegister = -1;
	bool status = false;
	bool ret = GetSegmentInfo (digSlice, cycle, VSegData);
	if (ret == true) {
		BaseStatusObj *obj = EV_CURTP -> GetPatternLV((int)VSegData.Pid);
		if ((obj != NULL) && (obj -> GetType() == EV_PATTERN_LV)) {
			EVO_TIPattern *tipat = ((PatternLV *)obj) -> GetParentObj();
			if (tipat != NULL) {
				if ((VSegData.DataStatus & EVP_SegDataScan) == EVP_SegDataScan) {
					if (VSegData.TotalRpt > 1) {  // only report a scan bit for a scan vector
						scanBit = VSegData.RptNum;  // location in scan chain
						scanRegister = VSegData.ScanRegister; // relative number of the scan chain.
						status = true;
					}
				}
			}
		}
	}
	return status;
}

UTL_PB_STATUS_FLAGS UTL_PBExec::GetBurstStatus() const
{
	UTL_PB_STATUS_FLAGS flags(Flags);
	flags = (UTL_PB_STATUS_FLAGS) (flags & ~UTL_PB_HAS_PER_SITE_EXECUTE);
	if (Burst != NULL) {
		const EV_PatternBurst *SBurst = (Burst -> IsInherited()) ? Burst -> GetAncestorBurst() : Burst;
		if (SBurst != NULL & SBurst->GetHardwareMultisiteFlag() == true)
			flags = (UTL_PB_STATUS_FLAGS) (flags | UTL_PB_HAS_PER_SITE_EXECUTE);
	}
	return flags;
}

// ***************************************************************************** 
// UTL_PRExec class
// This class represents the EV_PatternListRow class for the generic BurstExec

class UTL_PRExec : public UTL_PatternBurstExec {
	public:
		UTL_PRExec(UTL_PSBurstManager &parent, const char *name, int id);
		~UTL_PRExec();

		unsigned int GetLoader() const;
		int GetNumRows() const;
		unsigned int GetPattern(int row) const;
                unsigned int GetPatternCycles(int row) const;
		UTL_PB_ROW_STATUS_FLAGS GetFlags(int row) const;
		unsigned int GetEntryLabel(int row) const;
		unsigned int GetExitLabel(int row) const;
		int GetReferenceDomainId() const;
		int GetNumPatternRow() const;
		int GetPatternRow() const;
		unsigned int GetIgnoreCount(const UTLDigitalSlice& digSlice) const;
		unsigned int GetStopOnCount(const UTLDigitalSlice& digSlice) const;
		bool GetCaptFirstFailCycle() const;
                bool GetUserInfo(const UTLDigitalSlice& digSlice, unsigned int cycle, unsigned int& Pat, unsigned int& vec, double& time, int& scanBit, int& scanRegister) const;
		bool GetUserInfo(const UTLDigitalSlice& digSlice, const double time, unsigned int& Pat, unsigned int& vec, unsigned int& cycle) const;
		bool GetMTDInfo(const UTLDigitalSlice& digSlice, const std::vector<unsigned int> &cycles, std::vector<UTLCycleInfo> &values) const;
                bool GetScanInfo(const UTLDigitalSlice& digSlice, unsigned int cycle, int& scanBit, int& scanRegister) const;
		UTL_PB_STATUS_FLAGS GetBurstStatus() const;
		bool CheckModifierSetup();
                bool GetSegmentInfo(const UTLDigitalSlice& digSlice, unsigned int cycle, EV_VSegData &Data) const;
                bool GetSegmentInfo(const UTLDigitalSlice& digSlice, EV_Plid lid, EV_VSegData &Data) const;
                bool GetSegmentInfo(const UTLDigitalSlice& digSlice, int64_t refTime, EV_VSegData &Data) const;
		int64 FindStringInField(int domainId, const char *str, ev_FindInField field, int64 reftime, int forward, int case_sensitive) const;
		bool GetSegmentVectorMap(const UTLDigitalSlice& digSlice, int64 start_tic, int64 end_tic, EV_VSegVectorMap &VectorMap) const;
		bool GetSegmentErrorData(const UTLDigitalSlice& digSlice, EV_SegErrorData &ErrData) const;
		int GetSegmentPeriodInfo(const UTLDigitalSlice& digSlice, int64 &MinPer, int64 &MaxPer) const;
                bool ScanFailSimulate(const UTLDigitalSlice &slice, int len, const UTL_ScanFailSortInfo &trans_lu, std::vector<int> &pid_lu, std::vector<int> &vec_lu, std::vector<int> &sreg_lu, std::vector<int> &sbit_lu) const;
                bool SimulateExecution(const UTLDigitalSlice& digSlice, int pat_row, unsigned int &cycles, UTL::Pattern &pat, int &offset) const;
	private:
		EV_PatternListRow *Row;
		EVO_TIPattern *TIPat;
		UTL_PB_ROW_STATUS_FLAGS Flags;
		std::string Label;
		unsigned int LabelID;
		bool IsValid;
                std::vector<int64> Duration;

		bool ValidSetup();
		void DumpData(FILE *file, int indent);
		UTL_PRExec();					// disable
		UTL_PRExec(const UTL_PRExec &);			// disable
};

UTL_PRExec::UTL_PRExec(UTL_PSBurstManager &parent, const char *name, int id) : UTL_PatternBurstExec(parent, name, id),
	Row(NULL), TIPat(NULL), Flags(UTL_PB_ROW_VIRGIN), LabelID(UTL_INV_MODEL_ID), IsValid(false), Label(), Duration()
{
	ValidSetup();
}

UTL_PRExec::~UTL_PRExec()
{
}

bool UTL_PRExec::ValidSetup()
{
    if (IsValid && (TIPat -> GetTransactionCount() == TransactionCount))
	return IsValid;

    Flags = UTL_PB_ROW_HAS_ERROR;
    IsValid = false;
    TIPat = NULL;
    LabelID = UTL_INV_MODEL_ID;
    Label.clear();
    NCycles = 0xFFFFFFFF;
    EndPattern = NULL;
    EndVec.clear();
    EndCycles.clear();
    Duration.clear();
    HasScan = false;
    HasJSRI = false;
#if defined(PHASE_EXEC_LIB)
    bool duration_good = true;
#endif
    EV_Clocking *clock = (PatSetup != NULL) ? PatSetup -> GetClockingControl() : NULL;
    if ((Name.size() > 0) && (Parent != NULL) && (PatSetup != NULL) && (clock != NULL)) {
        int nslice = clock -> GetNumSlices();
        EndVec.resize(nslice, -1);
        EndCycles.resize(nslice, 0);
        Duration.resize(nslice, 0);
	Label.clear();
	char buff[1024];
	strcpy(buff, Name.c_str());
	char *label = strstr(buff, ".");
	if (label != NULL) {
	    *label++ = '\0';
	    Label = label;
	}
	SetExecType((label != NULL) ? LabelType : PatternType);
	Flags = UTL_PB_ROW_HAS_ERROR;
	Row = (EV_PatternListRow *)PatSetup -> GetExecObject(ExecID);
	if (Row != NULL) {
	    TIPat = Row -> GetTIPat();
	    RefPatID = (TIPat != NULL) ? TIPat -> GetTIPatternID() : -1;
            PatternLV *plv = (TIPat != NULL) ? TIPat -> GetGenericPatternLVI(0) : NULL;
	    if ((TIPat != NULL) && (plv != NULL)) {
		UNS_loader_status_t loaderStatus = Row->GetLoaderStatus();
		if ((loaderStatus & UNS_LabelRefResolveError) == UNS_LabelRefResolveError) {
		    char buff2[4096];
		    sprintf(buff2, "PatternSetup %s, Pattern %s has unresolved label references in micro-instructions, this is not supported with pattern row executions. To execute this pattern create a PatternBurst which contains it and references to the patterns which contain the labels.",
			    PatSetup -> GetName(), TIPat->GetName());
		    UTL_ReportWarning(buff2);
		}
		else {
		    EVP_PatternLVStatus PatStatus = plv->GetLoaderStatus();
		    if ((PatStatus & EVP_ContainsExtRefs) == EVP_ContainsExtRefs) {
			char buff2[4096];
			sprintf(buff2, "PatternSetup %s, Pattern %s has references to external labels in micro-instructions, this is not supported with pattern row executions. To execute this pattern create a PatternBurst which contains it and references to the patterns which contain the labels.",
				PatSetup -> GetName(), TIPat->GetName());
			UTL_ReportWarning(buff2);
		    }
		    else {
			Flags = UTL_PB_ROW_STATUS_FLAGS(Flags | UTL_PB_ROW_HAS_PATTERN | UTL_PB_ROW_START_LAUNCH | UTL_PB_ROW_END_LAUNCH);
                        int ref_slice_index = clock -> GetReferenceSliceIndex();


			EV_Plid lid;
			if (label != NULL) {
			    ExprPtr label_ptr = TIPat -> ExprLookup(Name.c_str());
			    Expr *ee = label_ptr.dref();
			    if (ee != NULL) {
				lid = ee -> GetPlid();
			    }
			    if (lid.Valid() == false) {
				char buff2[4096];
				sprintf(buff2, "PatternSetup %s: Invalid Label in string %s passed in to DIGITAL driver for execution.",
					PatSetup -> GetName(), Name.c_str());
				UTL_ReportWarning(buff2);
				return false;
			    }
			}

			Flags = UTL_PB_ROW_STATUS_FLAGS(Flags & ~UTL_PB_ROW_HAS_ERROR);
			if (lid.Valid()) {
			    LabelID = (int)lid;
			    Flags = UTL_PB_ROW_STATUS_FLAGS(Flags | UTL_PB_ROW_HAS_ENTRY_LABEL);
			}
                        
			for (int si = 0; si < nslice; si++) {
			    PatternLV *patlv = TIPat -> GetGenericPatternLVI(clock -> GetDomainIndex(si));
			    if (patlv != NULL) {
				if (patlv -> IsScanPattern())
				    HasScan = true;
				if(patlv -> HasJSRIUsage())
				    HasJSRI = true;

				EV_SegmentLookup *LVSegLookup = patlv->GetSegmentLookup();
				if (LVSegLookup != NULL) {
				    utl_StuffPeriods(clock -> GetDomainId(si), *LVSegLookup, *PatSetup);
				}

				EndPattern = TIPat;
				int startvec = (lid.Valid()) ? utl_GetStartVec(clock -> GetDigitalSlice(si), lid): 0;
				int endvec = patlv->NumVectors() - 1;
				int ncycles = 0;
				int data_ratio = clock -> GetDataRatio(si);
				bool endedByStop = false;
				int64 pattern_duration = 0;
				unsigned32 num_pattern_wft_cycles = patlv->GetSimuatedPatternCount(startvec, endvec, endedByStop, EndPattern, EndVec[si], pattern_duration);
				if (num_pattern_wft_cycles > 0) {
				    if (si == ref_slice_index)
					NCycles = num_pattern_wft_cycles * data_ratio;
				    EndCycles[si] = num_pattern_wft_cycles * data_ratio;
				    Duration[si] = pattern_duration;
#if defined(PHASE_EXEC_LIB)
                                    if (pattern_duration == 0)
                                        duration_good = false;
#endif
				    IsValid = true;
				}
				else {
#if defined(PHASE_EXEC_LIB)
				    duration_good = false;
#endif
				    EndVec[si]= endvec;
										    
				}
			    }
			}
		    }
		}
#if defined(PHASE_EXEC_LIB)
                if (IsValid && (nslice > 1) && duration_good && (EV_CURTP -> GetExtendedValidationMode())) {
                    int64 dur = Duration[0];
                    bool good = true;
                    int zz;
                    for (zz = 1; zz < nslice; zz++)
                        if (Duration[zz] != dur)
                            good = false;
                    if (good == false) {
                        std::string str("MTD Pattern execution ");
                        str += GetExecStr();
                        str += ", Domains / DataRatios do not end at the same time:\n";
                        for (zz = 0; zz < nslice; zz++) {
                            char buff[512];
                            sprintf(buff, "    Domain %10s, DataRatio %d = %fus\n", (const char *)GetDomainName(zz), clock -> GetDataRatio(zz), EV_CURTP -> Stage3() -> TicksToTime(Duration[zz]) * 1e6);
                            str += buff;
                        }
                        UTL_ReportExtValidationWarning(str.c_str());
                    }
                }
#endif
	    }
	}
    }
    if (IsValid && (TIPat != NULL)) {
	TransactionCount = TIPat -> GetTransactionCount();
    }
    return IsValid;
}

void UTL_PRExec::DumpData(FILE *file, int indent)
{
	FILE *fp = (file != NULL) ? file : stdout;
	const char *name = GetExecStr();
	fprintf(fp, "%sDebugDump for Pattern based exec %s of PatternSetup %s\n", BaseSharedObject::Indent(indent), (name != NULL) ? name : "Unknown", 
			(PatSetup != NULL) ? PatSetup -> GetName() : "Unknown");
	fprintf(fp, "%sValid = %s, Flags = 0x%08X\n", BaseSharedObject::Indent(indent), (IsValid) ? "true" : "false", GetBurstStatus());
	fprintf(fp, "%sPat %s, Entry %d, Flags 0x%08X\n", BaseSharedObject::Indent(indent+1), (TIPat != NULL) ? TIPat -> GetName() : "Unknown", LabelID, Flags);
}

unsigned int UTL_PRExec::GetLoader() const
{
#if !defined(PHASE_EV_LIB)
	if (IsValid && (Row != NULL)) {
		UTL_BurstLoader *ldr = Row -> GetLoader();
		if (ldr != NULL)
			return ldr -> GetLoaderId();
	}
#endif
	return  UTL_INV_MODEL_ID;
}

int UTL_PRExec::GetNumRows() const
{
	if (IsValid)
		return 1;
	return 0;
}

unsigned int UTL_PRExec::GetPattern(int row) const
{
	if (IsValid && (TIPat != NULL))
		return TIPat -> GetTIPatternID();
	return UTL_INV_MODEL_ID;
}

unsigned int UTL_PRExec::GetPatternCycles(int row) const
{
	if (IsValid && (TIPat != NULL))
	    return NCycles;
	return 0xFFFFFFFF;
}

UTL_PB_ROW_STATUS_FLAGS UTL_PRExec::GetFlags(int row) const
{
	if (IsValid)
		return Flags;
	return UTL_PB_ROW_HAS_ERROR;
}

unsigned int UTL_PRExec::GetEntryLabel(int row) const
{
	return LabelID;
}

unsigned int UTL_PRExec::GetExitLabel(int row) const
{
	return UTL_INV_MODEL_ID;
}

int UTL_PRExec::GetReferenceDomainId() const
{
	return 0;
}

int UTL_PRExec::GetNumPatternRow() const
{
	return 0;
}

int UTL_PRExec::GetPatternRow() const
{
	return -1;
}

unsigned int UTL_PRExec::GetIgnoreCount(const UTLDigitalSlice& digSlice) const
{
	UTL_PSBurstRTV &rtv = UTL_BurstManager::instance() -> GetRTVCache();
	if (rtv.GetNumSlices() > 1) {
		EVO_PatSetup *setup = GetPatSetup();
		EV_Clocking *clock = (setup != NULL) ? setup -> GetClockingControl() : NULL;
		if (clock != NULL) {
			int slice_index = clock -> FindSliceIndex(digSlice.GetDomainId(), digSlice.GetDataRatio());
  			if ((slice_index >= 0) && (slice_index < rtv.GetNumSlices()))
				return rtv.GetIgnoreCount(slice_index);
		}
	}
	return rtv.GetIgnoreCount(0);
}

unsigned int UTL_PRExec::GetStopOnCount(const UTLDigitalSlice& digSlice) const
{
	return 0;
}

bool UTL_PRExec::GetCaptFirstFailCycle() const
{
	return UTL_BurstManager::instance() -> GetRTVCache().GetCaptFirstFailCycle();
}

bool UTL_PRExec::GetSegmentInfo(const UTLDigitalSlice& digSlice, unsigned int pin_cycle, EV_VSegData& Data) const
{
	bool return_status = false;
    ((UTL_PRExec *)this)->ValidSetup();
    int domainId = digSlice.GetDomainId();
    int dataRatio = digSlice.GetDataRatio();
    if ((IsValid == true) && (PatSetup != NULL))
    {
        Data.SetDigitalSlice(digSlice);

        int dataRatio = digSlice.GetDataRatio();
        int wft_cycle = (pin_cycle-1) / dataRatio + 1; // wft_cycle is the cycle in terms of the overall execution
        int wft_remainder = (pin_cycle-1) % dataRatio;

        bool stop_found = false;

        PatternLV *patlv = (TIPat != NULL) ? TIPat->GetGenericPatternLV(digSlice.GetDomainId()) : NULL;
        EV_SegmentLookup *LVSegLookup = patlv ? patlv->GetSegmentLookup() : NULL;
        if (LVSegLookup == NULL || LVSegLookup->GetNumVectorIds() == 0)
        {
            Data.SetDataStatus(EVP_MissingLookup);
            return false;
        }

        utl_StuffPeriods(domainId, *LVSegLookup, *PatSetup);
        int startvec = (LabelID != UTL_INV_MODEL_ID) ? utl_GetVector(digSlice, LabelID) : 0;
        int endvec = patlv->NumVectors() - 1;
        EV_SegData local_data;

        if (LVSegLookup->FindCycle(wft_cycle, startvec, endvec, local_data) == 0)
            return_status = true;

        if ((local_data.DataStatus & EVP_SegError) == 0)
        {
            Data.Set(local_data);                          // copy seg lookup results and convert to data ratio
            Data.Pid = patlv -> GetPatternLVID ();         // set local pattern id
            if (!(local_data.DataStatus & EVP_BeyondEndOfData))
                Data.SetRemainderCycles(wft_remainder);        // add fractional cycles
        }
        else
        {
            if (!(local_data.DataStatus & EVP_SegFatalError)) // beyond end of data
            {
                Data.AddStartTic(local_data.StartTime);
                Data.AddCount(local_data.Count * dataRatio);
                Data.SetDataStatus(EVP_BeyondEndOfData | EVP_SegDataValid);
            }
            else
            {
                EV_SegErrorData errData;
                LVSegLookup->GetErrorData (errData);
                Data.AddCount(errData.Offset); // adding offset for the error message
                Data.SetError(patlv->GetPatternLVID(), local_data.DataStatus & EVP_ErrorMask); // fatal error
            }
        }
    }
    else
        Data.SetDataStatus(EVP_MissingSegment);
    return (return_status); 
}

bool UTL_PRExec::GetSegmentInfo(const UTLDigitalSlice& digSlice, EV_Plid lid, EV_VSegData& Data) const
{
    bool return_status = false;
    ((UTL_PRExec *)this)->ValidSetup();
    int domainId = digSlice.GetDomainId();
    int dataRatio = digSlice.GetDataRatio();
    if ((IsValid == true) && (PatSetup != NULL))
    {
        Data.SetDigitalSlice(digSlice);

        int dataRatio = digSlice.GetDataRatio();

        bool stop_found = false;

        PatternLV *patlv = (TIPat != NULL) ? TIPat->GetGenericPatternLV(digSlice.GetDomainId()) : NULL;
        EV_SegmentLookup *LVSegLookup = patlv ? patlv->GetSegmentLookup() : NULL;
        if (LVSegLookup == NULL || LVSegLookup->GetNumVectorIds() == 0)
        {
            Data.SetDataStatus(EVP_MissingLookup);
            return false;
        }

        utl_StuffPeriods(domainId, *LVSegLookup, *PatSetup);
        int startvec = (LabelID != UTL_INV_MODEL_ID) ? utl_GetVector(digSlice, LabelID) : 0;
        int endvec = patlv->NumVectors() - 1;
        int searchvec = utl_GetVector(digSlice, (int)lid);
        EV_SegData local_data;
        if (LVSegLookup->FindVec(searchvec, startvec, endvec, local_data) == 0)
            return_status = true;

        if ((local_data.DataStatus & EVP_SegError) == 0)
        {
            Data.Set(local_data);                          // copy seg lookup results and convert to data ratio
            Data.Pid = patlv -> GetPatternLVID ();         // set local pattern id
        }
        else
        {
            if (!(local_data.DataStatus & EVP_SegFatalError)) // beyond end of data
            {
                Data.AddStartTic(local_data.StartTime);
                Data.AddCount(local_data.Count * dataRatio);
                Data.SetDataStatus(EVP_BeyondEndOfData | EVP_SegDataValid);
            }
            else
            {
                EV_SegErrorData errData;
                LVSegLookup->GetErrorData (errData);
                Data.AddCount(errData.Offset); // adding offset for the error message
                Data.SetError(patlv->GetPatternLVID(), local_data.DataStatus & EVP_ErrorMask); // fatal error
            }
        }
    }
    else
        Data.SetDataStatus(EVP_MissingSegment);
    return (return_status); 
}

bool UTL_PRExec::GetSegmentInfo(const UTLDigitalSlice& digSlice, int64_t refTime, EV_VSegData& Data) const
{
    bool return_status = false;
    ((UTL_PRExec *)this)->ValidSetup();
    int domainId = digSlice.GetDomainId();
    int dataRatio = digSlice.GetDataRatio();
    if ((IsValid == true) && (PatSetup != NULL))
    {
        Data.SetDigitalSlice(digSlice);

        bool stop_found = false;

        PatternLV *patlv = (TIPat != NULL) ? TIPat->GetGenericPatternLV(digSlice.GetDomainId()) : NULL;
        EV_SegmentLookup *LVSegLookup = patlv ? patlv->GetSegmentLookup() : NULL;
        if (LVSegLookup == NULL || LVSegLookup->GetNumVectorIds() == 0)
        {
            Data.SetDataStatus(EVP_MissingLookup);
            return false;
        }
        utl_StuffPeriods(domainId, *LVSegLookup, *PatSetup);
        int startvec = (LabelID != UTL_INV_MODEL_ID) ? utl_GetVector(digSlice, LabelID) : 0;
        int endvec = patlv->NumVectors() - 1;
        EV_SegData local_data;
        if (LVSegLookup->FindTime(refTime, startvec, endvec, local_data) == 0)
            return_status = true;
        if ((local_data.DataStatus & EVP_SegError) == 0)
        {
            Data.Set(local_data);                          // copy seg lookup results and convert to data ratio
            Data.Pid = patlv -> GetPatternLVID ();         // set local pattern id
            Data.SetRemainderTime(refTime - Data.GetStartTic());    // add fractional cycles
        }
        else if (!(local_data.DataStatus & EVP_SegFatalError)) // beyond end of data
        {
            Data.AddStartTic(local_data.StartTime);
            Data.AddCount(local_data.Count * dataRatio);
            Data.SetDataStatus(EVP_BeyondEndOfData | EVP_SegDataValid);
        }
        else 
        {
            EV_SegErrorData errData;
            LVSegLookup->GetErrorData (errData);
            Data.AddCount(errData.Offset); // adding offset for the error message
            Data.SetError(patlv->GetPatternLVID(), local_data.DataStatus & EVP_ErrorMask); // fatal error
        }
    }
    else
        Data.SetDataStatus(EVP_MissingSegment);
    return (return_status);
}

// In support of MTD, we need a fast way to get the cycle start and stop time for a set of cycles. The caller will compare multiple
// Slice setups by time to figure out the order of the cycles (between Slice setups) and to figure out any concurrent cycles. The
// caller provides a set of cycles and the routine will return a set of UTLCycleInfo structs with the requested information. This
// method will return false if the pattern execution is not deterministic.

bool UTL_PRExec::GetMTDInfo(const UTLDigitalSlice& digSlice, const std::vector<unsigned int> &cycles, std::vector<UTLCycleInfo> &values) const
{
        ((UTL_PRExec*)this)->ValidSetup();
	values.clear();
	if ((IsValid == true) && (PatSetup != NULL) && (cycles.size() > 0)) {
		bool stop_found = false;
		int domainId = digSlice.GetDomainId();
		int dataRatio = digSlice.GetDataRatio();
                PatternLV *pat = (TIPat != NULL) ? TIPat -> GetGenericPatternLV(domainId) : NULL;
		if ((TIPat != NULL) && (pat != NULL)) {
			EV_SegmentLookup *LVSegLookup = pat -> GetSegmentLookup(true);
			if (LVSegLookup == NULL || LVSegLookup->GetNumVectorIds() == 0) {
				return false;
              		}
			utl_StuffPeriods (domainId, *LVSegLookup, *PatSetup);
			int startvec = (LabelID != UTL_INV_MODEL_ID) ? utl_GetVector(digSlice,LabelID) : 0;
			int endvec = pat -> NumVectors() - 1;
			EV_SegData local_data;
			int ncycles = cycles.size();
			values.resize(ncycles);
			for (int ii = 0; ii < ncycles; ii++) {
				values[ii].Cycle = cycles[ii];
                                unsigned int dr1_cycles = ((cycles[ii] - 1) / dataRatio) + 1;
				if (LVSegLookup -> FindCycle(dr1_cycles, startvec, endvec, local_data) != 0) {
					values[ii].Vec = -1;				// identifies bad lookup
					values[ii].CycleStart = 0;
					values[ii].CycleEnd = 0;
				}
				else {
                                        unsigned int cycle_rem = (cycles[ii] - 1) % dataRatio;
                                        int64_t real_tick = local_data.Period / dataRatio;
					values[ii].Vec = local_data.Offset;
					values[ii].CycleStart = local_data.StartTime + (cycle_rem * real_tick);
					values[ii].CycleEnd = values[ii].CycleStart + real_tick;
				}
			}
			return true;
		}
	}
    	return false;
}

int64 UTL_PRExec::FindStringInField(int domainId, const char *str, ev_FindInField field, int64 reftime, int forward, int case_sensitive) const
{
	int64 ret_value = -1;
	((UTL_PRExec*)this)->ValidSetup();
        PatternLV *pat = (TIPat != NULL) ? TIPat -> GetGenericPatternLV(domainId) : NULL;
	if ((IsValid == true) && (pat != NULL)) {
		EV_VSegData Data;
					// first find the reftime in the Pattern
	        if ((pat != NULL) && GetSegmentInfo(UTLDigitalSlice(domainId, 1), reftime, Data)) {		// reftime must be in Pattern
			int vec = Data.Offset;
			if ((forward) && (Data.StartTic < reftime)) {			// may need to start search on the next vector
				bool next_cycle_valid = GetSegmentInfo(UTLDigitalSlice(domainId, 1), Data.StartTic + Data.PeriodTic, Data);
				if (next_cycle_valid == false)
					return -1;
				vec = Data.Offset;
			}
			int alt_offset = -1;
			int loc_found = pat -> FindStringInField(str, field, vec, alt_offset, forward, case_sensitive);
			if (loc_found >= 0) {
				EV_SegmentLookup *LVSegLookup = pat -> GetSegmentLookup(true);
				if ((LVSegLookup == NULL) || (LVSegLookup->GetNumVectorIds() == 0))
					return -1;
				EV_SegData local_data;
				UTLDigitalSlice digSlice(domainId, 1);
				int startvec = (LabelID != UTL_INV_MODEL_ID) ? utl_GetVector(digSlice, LabelID) : 0;
				int endvec = pat -> NumVectors() - 1;
				if (LVSegLookup -> FindVec(loc_found, startvec, endvec, local_data, 0, 1) == 0)
					ret_value = local_data.StartTime;
			}
		}
	}
	return ret_value;
}

bool UTL_PRExec::GetSegmentVectorMap(const UTLDigitalSlice& digSlice, int64 start_tic, int64 end_tic, EV_VSegVectorMap& VectorMap) const
{
    ((UTL_PRExec *)this)->ValidSetup();
    if (end_tic < start_tic && end_tic != EV_SegmentLookup::END_OF_PATTERN)
    {
        VectorMap.SetDataStatus(EVP_InvalidTimes);
        return (false);
    }
    if ((IsValid == true))
    {
        try
        {
            int ignore_count = GetIgnoreCount(digSlice);
            if (ignore_count == TR_NO_INT)
                ignore_count = 0;

            int dataRatio = digSlice.GetDataRatio();
            int domainId = digSlice.GetDomainId();
            EV_VSegData SData, EData;
            int64 tend = end_tic;
            if (start_tic != end_tic && end_tic != EV_SegmentLookup::END_OF_PATTERN) 
                --tend;
            GetSegmentInfo(digSlice, start_tic, SData);
            GetSegmentInfo(digSlice, tend, EData);
            if ((SData.DataStatus & EVP_SegFatalError) || (EData.DataStatus & EVP_SegFatalError))
                throw EVP_SegFatalError;

            PatternLV *patlv = (TIPat != NULL) ? TIPat->GetGenericPatternLV(domainId) : NULL;
            EV_SegmentLookup *LVSegLookup = patlv ? patlv->GetSegmentLookup() : NULL;
            if (!LVSegLookup || LVSegLookup->GetNumVectorIds() == 0)
                throw EVP_MissingLookup;

            int startvec = (LabelID != UTL_INV_MODEL_ID) ? utl_GetVector(digSlice, LabelID) : 0;
            int endvec = patlv->NumVectors() - 1;
            utl_StuffPeriods(digSlice.GetDomainId(), *LVSegLookup, *PatSetup);
	
            int64 start_time = SData.StartTic;
            unsigned int scount = SData.Count;
            unsigned int ecount = EData.Count;
            unsigned int ncycles = ecount - scount + 1;

            VectorMap.Init(digSlice, ncycles);
            PatternLV **patData = VectorMap.GetPatDataArray();
            int64 *perData = VectorMap.GetPeriodDataArray();
            int64 *cycleTimes = VectorMap.GetCycleTimeArray();
            int *cycleCounts = VectorMap.GetCycleCountArray();
            int *vecOffsets = VectorMap.GetVectorOffsetArray();
            int *rptNums = VectorMap.GetRepeatNumArray();
            int *inhibitedCounts = VectorMap.GetInhibitedCountArray();
            int *dataRatioCounts = VectorMap.GetDataRatioCountArray();
	
            EV_SegVMap PMap;
            unsigned int wftRefScount = ((scount-1) / digSlice.GetDataRatio() + 1);
            unsigned int wftRefEcount = ((ecount-1) / digSlice.GetDataRatio() + 1);
            unsigned int nWftRefCycles = wftRefEcount - wftRefScount + 1;
            PMap.Init(nWftRefCycles);
            int ret_cnt = LVSegLookup->GetFlatVectorData(startvec, endvec, wftRefScount, wftRefEcount, PMap, 1);
            if (ret_cnt != nWftRefCycles)
                throw EVP_BlockSizeMismatch;

            //int64 last_defined_period = 0;
            if (scount > 1)
            {
						// retrieve the last defined period and store it so that patternDebugTool can use the vectorid to generate gcells
							int last_defined_vid;
							int last_defined_cyclecnt;
                /*last_defined_period =*/ LVSegLookup->GetLastDefinedPeriod(wftRefScount, startvec, endvec, last_defined_cyclecnt, last_defined_vid);
                VectorMap.SetLastDefinedData(last_defined_cyclecnt, last_defined_vid);
						}
            //
            // Segment lookup results are in terms of WFTRefCycles (i.e. dataRatio 1 cycles). Convert those results to be
            // in terms of the pin's cycles, which can have dataRatio > 1.
            // This is complicated by the fact that the specified start/end times may not have fallen onto an even WFTRef
            // cycle boundary.
            PatternLV **pmap_patdata = PMap.GetPatDataArray();
            int64 *pmap_period = (int64 *)PMap.PeriodData.GetArray();
            int *pmap_vecoff = PMap.VectorOffset.GetArray();
            int *pmap_rptnum = PMap.RepeatNum.GetArray();
            int *pmap_inhibitedCount = PMap.InhibitedCount.GetArray();
            int *pmap_inhibitOn = PMap.InhibitOn.GetArray();
            int startDataRatioCounts = SData.GetDataRatioIndex();   // pin cycle's offset into the wftref cycle
            int inhibit_count = pmap_inhibitedCount[0];
            int64 cyc_time = SData.GetStartTic();
            for (int cyc = 0; cyc < ncycles; cyc++)
            {
                int wftRefCycle = (cyc + startDataRatioCounts) / dataRatio;    // index of the wftref cycle
                int dataRatioCount = (cyc + startDataRatioCounts) % dataRatio; // pin cycle's offset into the wftref cycle
                if (wftRefCycle >= ret_cnt)
                    break;                             // don't go beyond the returned cycle count

                int64 pin_period = (pmap_period[wftRefCycle] / dataRatio);
                patData[cyc] = pmap_patdata[wftRefCycle];
                perData[cyc] = pin_period;
                vecOffsets[cyc] = pmap_vecoff[wftRefCycle];
                rptNums[cyc] = pmap_rptnum[wftRefCycle];
                cycleTimes[cyc] = cyc_time;
                cycleCounts[cyc] = scount + cyc;
                if ((scount + cyc) <= ignore_count || (PMap.m_perCycleFlags[wftRefCycle] & EV_SegVMap::FailsInhibitedCycleFlag))
                    VectorMap.m_perCycleFlags[cyc] |= EV_VSegVectorMap::FailsInhibitedCycleFlag;

                if (pmap_inhibitOn[wftRefCycle] == TRUE)
                    inhibit_count++;
                inhibitedCounts[cyc] = inhibit_count;

                dataRatioCounts[cyc] = dataRatioCount;
                cyc_time += pin_period;
            }
            return (true);
        }
        catch (EVP_VSegStatus_t status)
        {
            VectorMap.SetDataStatus(status);
        }
    }
    return (false);
}

bool UTL_PRExec::GetSegmentErrorData(const UTLDigitalSlice& digSlice, EV_SegErrorData &ErrData) const
{
        ((UTL_PRExec*)this)->ValidSetup();
        PatternLV *pat = (TIPat != NULL) ? TIPat -> GetGenericPatternLV(digSlice.GetDomainId()) : NULL;
	if ((IsValid == true) && (TIPat != NULL) && (pat != NULL)) {
		EV_SegmentLookup *LVSegLookup = (pat != NULL) ? pat -> GetSegmentLookup (TRUE) : NULL;
		if ((LVSegLookup == NULL) || (LVSegLookup->GetNumVectorIds() == 0)) {
			ErrData.Init();
			ErrData.Pid = pat -> GetPatternLVID();
			ErrData.DataStatus = (EVP_VSegStatus_t)(EVP_MissingLookup | EVP_ErrorBit);
			return false;
		}
                else
                {
                    LVSegLookup->GetErrorData(ErrData);
                    if (ErrData.DataStatus != 0)
                        return false;
                }
      		return true;
	}
	return false;
}

int UTL_PRExec::GetSegmentPeriodInfo(const UTLDigitalSlice& digSlice, int64 &MinPer, int64 &MaxPer) const
{
	int ret_status = 0;
	MinPer = 0xFFFFFFFFFFFFFFULL;
	MaxPer = 0;
	((UTL_PRExec*)this)->ValidSetup();
	if ((IsValid == true) && (PatSetup != NULL) && (TIPat != NULL)) {
                PatternLV *pat = TIPat -> GetGenericPatternLV(digSlice.GetDomainId());
		EV_SegmentLookup *LVSegLookup = (pat != NULL) ? pat -> GetSegmentLookup (TRUE) : NULL;
		if ((LVSegLookup == NULL) || (LVSegLookup->GetNumVectorIds() == 0))
			ret_status |= EVP_MissingLookup;
		else 
			utl_GetMinMaxPeriods(digSlice, *LVSegLookup, *PatSetup, MinPer, MaxPer);
	}
	if (MaxPer < MinPer)
		ret_status |= EVP_NoPeriods;
	return ret_status;
}

bool UTL_PRExec::ScanFailSimulate(const UTLDigitalSlice& digSlice, int len, const UTL_ScanFailSortInfo &trans_lu, 
                                  std::vector<int> &pid_lu, std::vector<int> &vec_lu, std::vector<int> &sreg_lu, std::vector<int> &sbit_lu) const
{
     bool return_status = false;
     if ((IsValid == true) && (PatSetup != NULL)) {
         bool stop_found = false;
         UTL_ScanFailSortInfo::const_iterator it1 = trans_lu.begin();
         scan_fails_callback_t *CB = new scan_fails_callback_t(trans_lu, it1, len, pid_lu, vec_lu, sreg_lu, sbit_lu);
         PatternLV *patlv = (TIPat != NULL) ? TIPat -> GetGenericPatternLV(digSlice.GetDomainId()) : NULL;
        if (patlv != NULL) {
            EV_SegmentLookup *LVSegLookup = patlv -> GetSegmentLookup();
            if (LVSegLookup == NULL || LVSegLookup -> GetNumVectorIds() == 0)
                return false;
            utl_StuffPeriods(digSlice.GetDomainId(), *LVSegLookup, *PatSetup);

            int startvec = (LabelID != UTL_INV_MODEL_ID) ? utl_GetVector(digSlice, LabelID) : 0;
            int endvec = patlv->NumVectors() - 1;
            int stat = LVSegLookup -> CycleCallback(it1 -> first - CB -> GetOffset(), startvec, endvec, scan_fails_callback_t::callback_func);
            if ((stat & ~EVP_ErrorMask) == EVP_ErrorBit)
                return false;
	}
        return_status = CB -> GetStatus();
        delete CB;
    }
    return return_status;
}

bool UTL_PRExec::SimulateExecution(const UTLDigitalSlice& digSlice, int, unsigned int &cycles, UTL::Pattern &pat, int &offset) const
{
    int num_sim = 0;
#if !defined(PHASE_EV_LIB)
    ((UTL_PRExec*)this)->ValidSetup();
    cycles = 0;
    int pid = -1;
    offset = -1;
    if ((IsValid == true) && (PatSetup != NULL)) {
        PatternLV *patlv = (TIPat != NULL) ? TIPat -> GetGenericPatternLV(digSlice.GetDomainId()) : NULL;
        if ((TIPat != NULL) && (patlv != NULL)) {
            EV_SegmentLookup *LVSegLookup = patlv -> GetSegmentLookup();
            if (LVSegLookup == NULL || LVSegLookup->GetNumVectorIds() == 0)
                return false;
            utl_StuffPeriods(digSlice.GetDomainId(), *LVSegLookup, *PatSetup);
            int startvec = (LabelID != UTL_INV_MODEL_ID) ? utl_GetVector(digSlice, LabelID) : 0;
            int endvec = patlv -> NumVectors() - 1;
            unsigned int ncycles, ninhibit;
	    int64 duration = 0;
            int status_info = LVSegLookup -> GetLastCountAndOffset(startvec, endvec, ncycles, ninhibit, offset, duration, pid);
            if ((status_info & ~EVP_ErrorMask) == EVP_ErrorBit)
                return false;               	/* Non deterministic pattern */
            ncycles -= ninhibit;
            cycles = ncycles;
            pat = UTL::Pattern::Find(patlv -> GetName());
            num_sim++;
        }
    }
#endif
    return  (num_sim > 0) ? true : false;
}

bool UTL_PRExec::GetUserInfo(const UTLDigitalSlice& digSlice, unsigned int cycle, unsigned int& Pat, unsigned int& vec, double& time, int& scanBit, int& scanRegister) const
{
	EV_VSegData VSegData;
	scanBit = -1;
	scanRegister = -1;
	bool ret = GetSegmentInfo (digSlice, cycle, VSegData);
	if (ret == true) {
		BaseStatusObj *obj = EV_CURTP -> GetPatternLV((int)VSegData.Pid);
		if ((obj != NULL) && (obj -> GetType() == EV_PATTERN_LV)) {
			EVO_TIPattern *tipat = ((PatternLV *)obj) -> GetParentObj();
			if (tipat != NULL) {
				Pat = tipat -> GetTIPatternID();
				vec = VSegData.Offset;
				time = VSegData.GetStartTime ();
				if ((VSegData.DataStatus & EVP_SegDataScan) == EVP_SegDataScan) {
					if (VSegData.TotalRpt > 1) {  // only report a scan bit for a scan vector
						scanBit = VSegData.RptNum;  // location in scan chain
						scanRegister = VSegData.ScanRegister;  // relative scan chain number
					}
				}
				return true;
			}
		}
	}
	return false;
}

bool UTL_PRExec::GetUserInfo(const UTLDigitalSlice& digSlice, const double time, unsigned int& Pat, unsigned int& vec, unsigned int& cycle) const
{
	EV_VSegData VSegData;
	int64 refTime = EV_CURTP->Stage3()->TimeToTicks(time);
	bool ret = GetSegmentInfo (digSlice, refTime, VSegData);
	if (ret == TRUE) {
		BaseStatusObj *obj = EV_CURTP -> GetPatternLV((int)VSegData.Pid);
		if ((obj != NULL) && (obj -> GetType() == EV_PATTERN_LV)) {
			EVO_TIPattern *tipat = ((PatternLV *)obj) -> GetParentObj();
			if (tipat != NULL) {
				Pat = tipat -> GetTIPatternID();
				vec = VSegData.Offset;
				cycle = (unsigned int)VSegData.GetCount();
				return true;
			}
		}
	}
	return false;
}

bool UTL_PRExec::GetScanInfo(const UTLDigitalSlice& digSlice, unsigned int cycle, int& scanBit, int& scanRegister) const
{
	EV_VSegData VSegData;
	scanBit = -1;
	scanRegister = -1;
	bool status = false;
	bool ret = GetSegmentInfo (digSlice, cycle, VSegData);
	if (ret == true) {
		BaseStatusObj *obj = EV_CURTP -> GetPatternLV((int)VSegData.Pid);
		if ((obj != NULL) && (obj -> GetType() == EV_PATTERN_LV)) {
			EVO_TIPattern *tipat = ((PatternLV *)obj) -> GetParentObj();
			if (tipat != NULL) {
				if ((VSegData.DataStatus & EVP_SegDataScan) == EVP_SegDataScan) {
					if (VSegData.TotalRpt > 1) {  // only report a scan bit for a scan vector
						scanBit = VSegData.RptNum;  // location in scan chain
						scanRegister = VSegData.ScanRegister; // relative scan chain number
						status = true;
					}
				}
			}
		}
	}
	return status;
}

UTL_PB_STATUS_FLAGS UTL_PRExec::GetBurstStatus() const
{
        ((UTL_PRExec*)this)->ValidSetup();
	if (IsValid) {
		UTL_PB_STATUS_FLAGS flags(UTL_PB_HAS_NO_ERRORS);
		if (LabelID != UTL_INV_MODEL_ID)
			flags = (UTL_PB_STATUS_FLAGS) (flags | UTL_PB_HAS_ENTRY_LABEL);
		if (Row != NULL && Row->GetHardwareMultisiteFlag() == true)
			flags = (UTL_PB_STATUS_FLAGS) (flags | UTL_PB_HAS_PER_SITE_EXECUTE);
		return flags;
	}
	return UTL_PB_HAS_RESOLVE_ERROR;
}

bool UTL_PRExec::CheckModifierSetup()
{
	bool status = true;
	status &= UTL_BurstManager::instance() -> GetRTVCache().SetExecFields(0, 0, -1);
	return (status);
}

// ***************************************************************************** 

UTL_PatternBurstExec::UTL_PatternBurstExec(UTL_PSBurstManager &parent, const char *name, int id) : 
	Name(name), Parent(&parent), PatSetup(parent.Parent), ExecID(id), RefPatID(-1), NCycles(0xFFFFFFFF), EndPattern(NULL), EndVec(), EndCycles(),
	Type(InvalidType), TransactionCount(-1), Slice(), LastCycleCount(0), HasScan(false), HasJSRI(false)
{
}

UTL_PatternBurstExec::~UTL_PatternBurstExec()
{
	int size = Slice.size();
	for (int ii = 0; ii < size; ii++)
		if (Slice[ii] != NULL)
			delete Slice[ii];
	Slice.clear();
}

const char *UTL_PatternBurstExec::GetExecStr() const
{
	return Name.c_str();
}

EVO_PatSetup *UTL_PatternBurstExec::GetPatSetup() const
{
        return PatSetup;
}

bool UTL_PatternBurstExec::HasJSRIUsage() const
{
	return HasJSRI;
}

unsigned int UTL_PatternBurstExec::GetGlobalID() const
{
	unsigned int global_id = UTL_INV_MODEL_ID;
	if ((ExecID >= 0) && (PatSetup != NULL))
		global_id = ((ExecID & 0xFFFF) << 16) | (PatSetup -> GetDigitalId() & 0xFFFF);
	return global_id;
}

int UTL_PatternBurstExec::GetTransactionCount() const
{
	return TransactionCount;
}

UTL_PSBurstManager *UTL_PatternBurstExec::GetParent() const
{
	return Parent;
}

void UTL_PatternBurstExec::SetExecType(ExecType type)
{
	Type = type;
}

UTL_PatternBurstExec::ExecType UTL_PatternBurstExec::GetExecType() const
{
	return Type;
}

unsigned int UTL_PatternBurstExec::GetNameSpace() const
{
	EVP_PatternGroup *pg = (PatSetup != NULL) ? (PatSetup -> GetCpgid()).GetPatternGroup() : NULL;
	if (pg != NULL)
		return (unsigned int) int(pg -> GetCpgid());
	return UTL_INV_MODEL_ID;
}

UTLDigitalSliceIter UTL_PatternBurstExec::GetDigitalSliceIter() const
{
#if !defined(PHASE_EV_LIB)
	EVP_PatternGroup *pg = (PatSetup != NULL) ? (PatSetup -> GetCpgid()).GetPatternGroup() : NULL;
	if (pg != NULL)
		return UTLDigitalSliceIter(UTLBurstExecSupport(GetGlobalID()));
#endif
	return UTLDigitalSliceIter();
}

int UTL_PatternBurstExec::GetNumDigitalSlices() const
{
	EVP_PatternGroup *pg = (PatSetup != NULL) ? (PatSetup -> GetCpgid()).GetPatternGroup() : NULL;
	if (pg != NULL)
		return pg -> GetNumDigitalSlices();
	return 0;
}

int UTL_PatternBurstExec::GetNumDomains() const
{
	EVP_PatternGroup *pg = (PatSetup != NULL) ? (PatSetup -> GetCpgid()).GetPatternGroup() : NULL;
	if (pg != NULL)
		return pg -> GetNumDomains();
	return 0;
}

int UTL_PatternBurstExec::GetDomainId(int domainIdx) const
{
	EVP_PatternGroup *pg = (PatSetup != NULL) ? (PatSetup -> GetCpgid()).GetPatternGroup() : NULL;
	if (pg != NULL)
		return pg -> GetDomainId(domainIdx);
	return -1;
}

UTL::StringS UTL_PatternBurstExec::GetDomainName(int domainIdx) const
{
	EVP_PatternGroup *pg = (PatSetup != NULL) ? (PatSetup -> GetCpgid()).GetPatternGroup() : NULL;
	if (pg != NULL) {
                EVP_DomainId domainId(pg -> GetDomainId(domainIdx));
	        return UTL::StringS(domainId.GetDomainName());
        }
	return UTL::StringS();
}

UTL::StringS UTL_PatternBurstExec::GetDomainGroupName(int domainIdx) const
{
	EVP_PatternGroup *pg = (PatSetup != NULL) ? (PatSetup -> GetCpgid()).GetPatternGroup() : NULL;
	if (pg != NULL)
		return UTL::StringS(pg -> GetDomainGroupName(domainIdx));
	return UTL::StringS();
}

int UTL_PatternBurstExec::GetPeriodRatio(int domainIdx) const
{
	EVP_PatternGroup *pg = (PatSetup != NULL) ? (PatSetup -> GetCpgid()).GetPatternGroup() : NULL;
	if (pg != NULL) {
		return pg->GetPeriodRatio(domainIdx);
	}
	return -1;
}

int UTL_PatternBurstExec::GetDomainRatio(int domainIdx) const
{
	EVP_PatternGroup *pg = (PatSetup != NULL) ? (PatSetup -> GetCpgid()).GetPatternGroup() : NULL;
	if (pg != NULL) {
		return pg->GetDomainRatio(domainIdx);
	}
	return -1;
}

int UTL_PatternBurstExec::GetNumDataRatio(int domainIdx) const
{
	EVP_PatternGroup *pg = (PatSetup != NULL) ? (PatSetup -> GetCpgid()).GetPatternGroup() : NULL;
	if (pg != NULL)
		return pg -> GetNumDataRatios(domainIdx);
	return -1;
}

int UTL_PatternBurstExec::GetDataRatio(int domainIdx, int dataRatioIdx) const
{
	EVP_PatternGroup *pg = (PatSetup != NULL) ? (PatSetup -> GetCpgid()).GetPatternGroup() : NULL;
	if (pg != NULL)
		return pg -> GetDataRatio(domainIdx, dataRatioIdx);
	return 1;
}

const UTL::PinML UTL_PatternBurstExec::GetPins() const
{
	EVO_TIPattern *tipat = utl_GetTIPat(RefPatID); 
	if (tipat != NULL) {
		EV_Cpgid cpgid = tipat->GetCpgid();
		if (cpgid.Valid()) {
			EVP_PatternGroup* pg_ptr = cpgid.GetPatternGroup();
			if (pg_ptr != NULL) {
				return (UTL_GetPinMLFromPgid(pg_ptr->GetGroupPins()));
			}
		}
	}
	return UTL::UTL_VOID;
}

const UTL::PinML UTL_PatternBurstExec::GetPins(const UTLDigitalSlice& digSlice) const
{
#if!defined(PHASE_EV_LIB)
	if (PatSetup != NULL) {
		const UTL_TimingResolver *wfcomp = PatSetup -> GetTimingResolver();
		if (wfcomp != NULL) {
			int si = wfcomp -> GetSliceIndex(digSlice.GetDomainId(), digSlice.GetDataRatio());
			if (si >= 0) {
				EV_Pgid pgid = wfcomp -> GetSlicePins(si);
				if (pgid.Valid())
					return UTL_GetPinMLFromPgid((int)pgid);
			}
		}
	}
#endif
	return UTL::UTL_VOID;
}

const UTL::PinML UTL_PatternBurstExec::GetScanPins(const UTLDigitalSlice& digSlice) const
{
	EVO_TIPattern *tipat = utl_GetTIPat(RefPatID); 
	if (tipat != NULL) {
	    PatternLV *patlv = tipat -> GetGenericPatternLV(digSlice.GetDomainId());
		if (patlv != NULL)
			return UTL_GetPinMLFromPgid((int)(patlv -> GetScanPinList()));		// might need to call GetScanPins instead
	}
	return UTL::UTL_VOID;
}

const UTL::PinML UTL_PatternBurstExec::GetDspPins(const UTLDigitalSlice& digSlice, const UTL_DSP_TYPE dsp_type) const
{
	EVO_TIPattern *tipat = utl_GetTIPat(RefPatID); 
	if (tipat != NULL) {
		PatternLV *patlv = tipat -> GetGenericPatternLV(digSlice.GetDomainId());
		if (patlv != NULL) {
			UTL_ReferenceType dtype = UTL_PAT_REF_Invalid;
			switch(dsp_type) {
 				case UTL_PAT_REF_DSPSend:
				        dtype = UTL_PAT_REF_DSPSend;
					break;
 				case UTL_PAT_REF_RegSend:
					dtype = UTL_PAT_REF_RegSend;
					break;
 				case UTL_PAT_REF_Capture:
					dtype = UTL_PAT_REF_Capture;
					break;
				default:
					break;
			}
			if (dtype != UTL_PAT_REF_Invalid)
				return UTL_GetPinMLFromPgid((int)(patlv -> GetPinReferencePins(dtype)));
		}
	}
	return UTL::UTL_VOID;
}

UTLDigitalSlice UTL_PatternBurstExec::GetPinContext(int pin) const
{
	EVP_PatternGroup *pg = (PatSetup != NULL) ? (PatSetup -> GetCpgid()).GetPatternGroup() : NULL;
	if (pg != NULL) {
		int domain_id, data_ratio;
		if (pg -> GetPinContext(pin, domain_id, data_ratio))
			return UTLDigitalSlice(domain_id, data_ratio);
	}
	return UTLDigitalSlice();
}

bool UTL_PatternBurstExec::
ProcessScanFails(const UTLDigitalScanFailCache &fails, UTL::DigitalScanInfoStruct &rec) const
{
#if !defined(PHASE_EV_LIB)
    int nrows = GetNumRows();
    if ((nrows > 0) && (PatSetup != NULL)) {
        int site, ii;
        EV_Clocking *clock = PatSetup -> GetClockingControl();
        int ref_slice_index = clock -> GetReferenceSliceIndex();
        UTLDigitalSlice ref_slice = clock -> GetDigitalSlice(ref_slice_index);
		// Object references
        rec.BurstName = Name.c_str();
        std::string bname;
        if (Type == BurstType) {
            bname = PatSetup -> GetName();
            bname += ".";
            bname += Name.c_str();
        }
        rec.Burst = (bname.size() > 0) ? UTL::PatternBurst::Find(bname.c_str()) : UTL::PatternBurst(UTL_VOID);
        rec.Setup = PatSetup -> GetName();
        rec.TestName = ev_RunTime.GetTestName();
		// Burst content
        std::vector<PatternLV *> pats;				// includes just reference domain_id
        std::set<PatternLV *> allpats;				// includes all domains
        std::map<int, PatternLV *> pat_lu;			// indexed by PatternLVID, contains pointer to pattern
        std::map<int, int> pat_index_lu;			// indexed by PatternLVID, contains index into pats
        unsigned int ncycles = 0;
        for (ii = 0; ii < nrows; ii++) {
            EVO_TIPattern *tipat = utl_GetTIPat(GetPattern(ii));
            if (tipat != NULL) {
                PatternLV *src_pat = tipat -> GetGenericPatternLVI(ref_slice.GetDomainId());
                if (src_pat != NULL) {
                    pats.push_back(src_pat);
                    ncycles += src_pat -> NumCycles() * ref_slice.GetDataRatio();
                }
                int ndomains = tipat -> GetNumDomains();
                for (int di = 0; di < ndomains; di++) {
                    src_pat = tipat -> GetGenericPatternLVI(tipat -> GetDomainId(di));
                    if (src_pat != NULL) {
                        allpats.insert(src_pat);
                        int patlvid =  src_pat -> GetPatternLVID();
                        pat_lu[patlvid] = src_pat;
                        pat_index_lu[patlvid] = ii;
                    }
                }
            }
        }
        rec.BurstCount = ncycles;
        ev_SiteInfo &active_sites = EV_CURTP -> GetActiveSites();
        int nsites = EV_CURTP -> GetLoadedSites().GetMaxSite() + 1;
        std::vector<bool> valid_sites(nsites, false);
        for (site = 1; site < nsites; site++)
            if (active_sites.IsSiteSet(ev_SiteNumber(site)))
                valid_sites[site] = true;
        rec.Patterns.Resize(pats.size(), UTL::SV_CONTENT_LOSE);
        rec.PatternCounts.Resize(pats.size(), 0, UTL::SV_CONTENT_LOSE);
        for (ii = 0; ii < pats.size(); ii++) {
            rec.Patterns[ii] = pats[ii] -> GetName();
            rec.PatternCounts[ii]= pats[ii] -> NumCycles();
        }
		// Active pins
        UTLWFCompilerSupport WFC(rec.Setup.GetIdentifier());
        rec.Pins = WFC.GetCachedTestPins();
		// Specified total failures
        rec.TotalFails = 0;
        for (site = 1; site < fails.TotalFails.size(); site++)
            if (valid_sites[site])
                rec.TotalFails[UTL::SITE(site)] = fails.TotalFails[site];
		// Specified logged failures
        rec.NumRecords = 0;
        unsigned int maxnfails = 0;				// M1D variables are a box, need the largest failing site for resize of data 
        for (site = 1; site < fails.TotalFails.size(); site++) {
            if (valid_sites[site]) {
                rec.NumRecords[UTL::SITE(site)] = fails.GetNumFails(UTL::SITE(site));
                if (rec.NumRecords[UTL::SITE(site)] > maxnfails)
                    maxnfails = rec.NumRecords[UTL::SITE(site)];
            }
        }
        if (maxnfails == 0) {
            rec.FailCount = UnsignedM1D(0, 0);
            rec.FailPin = UnsignedM1D(0, 0);
            rec.ExpectAlias = "";
            rec.PatternIndex = IntM1D(0, -1);
            rec.PatternVec = IntM1D(0, -1);
            rec.ScanRegister = IntM1D(0, -1);
            rec.ScanBit = IntM1D(0, -1);
            return true;	// no reason to continue
        }
		// Generate pin lookup - input data is by pgid, DigitalScanInfoStruct needs index into Pins variable
        std::set<int>::const_iterator itp;
        std::map<int, int> pgid_to_pinindex;
        for (itp = fails.AllFailPgids.begin(); itp != fails.AllFailPgids.end(); ++itp) {
            int loc = rec.Pins.Find(UTL_GetPinMFromPgid(*itp));
            if (loc < 0) {
                rec.Pins += UTL_GetPinMFromPgid(*itp);
                loc = rec.Pins.Find(UTL_GetPinMFromPgid(*itp));
            }
            pgid_to_pinindex[*itp] = loc;
        }
		// Sort fails from all slices together so to sort ascending cycle counts and pin indexes
		// Indexed by site, then slice_id, then cycle, then pin index. Contains sort order.
        std::vector<std::map<int, std::map<unsigned int, std::map<int, int> > > > sort(nsites);
        std::set<UTLDigitalSlice> failing_slice;
        for (site = 1; site < nsites; site++) {
            if (valid_sites[site])  {
                for (auto it10 = fails.SliceCache.begin(); it10 != fails.SliceCache.end(); ++it10) {
                    int slice_id = (int)it10 -> first;
                    for (auto it11 = it10 -> second.begin(); it11 != it10 -> second.end(); ++it11) {
                        for (auto it1 = it11 -> second -> Fails[site].begin(); it1 != it11 -> second -> Fails[site].end(); ++it1) {
                            failing_slice.insert(it10 -> first);		// Used below to filter out simulation for any passing (all sites) slice
                            for (itp = it1 -> second.begin(); itp != it1 -> second.end(); ++itp)
                                sort[site][slice_id][it1 -> first][*itp] = 0;
                        }
                    }
                }
            }
        }
		// Go back and assign sort numbers
        for (site = 1; site < nsites; site++) {
            if (valid_sites[site])  {
                int cnt = 0;
                for (auto it1 = sort[site].begin(); it1 != sort[site].end(); ++it1)
                    for (auto it2 = it1 -> second.begin(); it2 != it1 -> second.end(); ++it2)
                       for (auto it3 = it2 -> second.begin(); it3 != it2 -> second.end(); ++it3)
                           it3 -> second = cnt++;
            }
        }

		// Build lookup of data for all sites. We need cycles with a set of pin/site. This provides all the information for all sites so a single
		// pass can be made through the simulation (SegmentInfo) to collect the Pattern, Pattern Vector, Scan Register, and Scan Bit Cell based off
		// the cycle number. Another pass will use Pattern and Pattern Vector to read the expect Alias out of the Pattern Work Space. After all the
		// data is collected it will be distributed into the output DigitalScanInfoStruct.
		// UTL_ScanFailSortInfo = std::map<unsigned int, std::pair<int, std::map<short, std::pair<int, std::set<std::pair<short, int> > > > > >
		//                                     |                    |              |               |                        |     |
		//                                     |                    |              |               |                        |     -- location in output array
		//                                     |                    |              |               |                        -- site number
		//                                     |                    |              |               -- slice_id
		//                                     |                    |              -- pgid number
		//                                     |                    -- index into cycle based storage
		//                                     -- cycle
        std::map<int, UTL_ScanFailSortInfo> trans_lu;
        int gindex = 0, pindex = 0;
        for (site = 1; site < nsites; site++) {
            if (valid_sites[site] == false) 
                continue;
            for (auto itx1 = fails.SliceCache.begin(); itx1 != fails.SliceCache.end(); ++itx1) {
                int slice_id = (int) itx1 -> first;		// slice identifier
                for (auto ity1 = itx1 -> second.begin(); ity1 != itx1 -> second.end(); ++ity1) {
                    for (auto it1 = ity1 -> second -> Fails[site].begin(); it1 != ity1 -> second -> Fails[site].end(); ++it1) {
                        UTL_ScanFailSortInfo::iterator it2 = trans_lu[slice_id].find(it1 -> first);
                        if (it2 == trans_lu[slice_id].end()) {
                            trans_lu[slice_id][it1 -> first].first = gindex++;
                            it2 = trans_lu[slice_id].find(it1 -> first);
                        }
                        for (itp = it1 -> second.begin(); itp != it1 -> second.end(); ++itp) {
                            int sort_index = sort[site][slice_id][it1 -> first][*itp];	// get my sort value;
                            if (sort_index < rec.NumRecords[SITE(site)]) {		// make sure there are no extra fails reported
                                std::map<short, std::pair<int, std::set<std::pair<short, int> > > >::iterator it3 = it2 -> second.second.find(*itp);
                                if (it3 == it2 -> second.second.end()) {
                                    it2 -> second.second[*itp].first = slice_id;
                                    it3 = it2 -> second.second.find(*itp);
                                }
                                it3 -> second.second.insert(std::pair<short, int>(site, sort_index));
                            }
                        }
                    }
                }
            }
        }
        std::map<unsigned int, std::pair<int, std::map<short, std::pair<int, std::set<std::pair<short, int> > > > > >::iterator it9;
		// Translation of data We need vector, scan_register, and scan_bit for each cycle 
        std::vector<int> pid_lu(gindex);
        std::vector<int> vec_lu(gindex);
        std::vector<int> sreg_lu(gindex);
        std::vector<int> sbit_lu(gindex);
        std::vector<std::vector<char> > expect_alias(nsites);
        for (site = 1; site < nsites; site++) {
            if (valid_sites[site] && (rec.NumRecords[UTL::SITE(site)] > 0)) {
                expect_alias[site].resize(maxnfails + 1, '.');
                expect_alias[site][maxnfails] = '\0';
            }
        }
        bool sim_data_good = true;
        for (auto itx2 = fails.SliceCache.begin(); itx2 != fails.SliceCache.end(); ++itx2) {
            int slice_id = (int)itx2 -> first;
            if (failing_slice.find(slice_id) != failing_slice.end())
                if (ScanFailSimulate(itx2 -> first, gindex, trans_lu[slice_id], pid_lu, vec_lu, sreg_lu, sbit_lu) == false)
                    sim_data_good = false;
        }
        if (sim_data_good) {
            std::map<int, std::pair<PatternLV *, std::set<int> > > patinfo;		// indexed by pid, contains Work Space pointer and local to global cell lookup
		// Collect the expect data based off the sim data
            for (auto itz = trans_lu.begin(); itz != trans_lu.end(); ++itz) {
                for (it9 = itz -> second.begin(); it9 != itz -> second.end(); ++it9) {
                    int loc = it9 -> second.first;
                    if ((loc >= 0) && (loc < pid_lu.size())) {
                        int pid = pid_lu[loc];
                        if (pid >= 0) {
                            if (patinfo[pid].first == NULL) {			// need to open up the Pattern Work Space
                                PatternLV *patlv = pat_lu[pid];
                                if (patlv == NULL) {
                                    sim_data_good = false;
                                    break;
                                }
                                patinfo[pid].first = patlv;
                                EV_Pgid pgid = patlv -> GetScanPinList();
                                int npins = 0;
                                int *pins = pgid.GetPinList(npins);
                                for (ii = 0; ii < npins; ii++)
                                    patinfo[pid].second.insert(pins[ii]);
                            }
                            int vec = vec_lu[loc];
                            if ((vec >= 0) && (vec < pat_lu[pid] -> GetPatternSize())) {
                                for (auto it8 = it9 -> second.second.begin(); it8 != it9 -> second.second.end(); ++it8) {
                                    int pgid = it8 -> first;
                                    char alias = patinfo[pid].first -> GetPinAlias(vec, pgid, (sbit_lu[loc] > 0) ? (patinfo[pid].second.find(pgid) != patinfo[pid].second.end()) ? sbit_lu[loc] - 1 : -1 : -1);
                                    for (auto it7 = it8 -> second.second.begin(); it7 != it8 -> second.second.end(); ++it7) {
                                        int site = it7 -> first;
                                        int index = it7 -> second;
                                        if ((index >= 0) && (index < expect_alias[site].size()))
                                            expect_alias[site][index] = alias;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
		// program user struct by sorting through the collected data
        rec.FailCount.Resize(maxnfails, 0, UTL::SV_CONTENT_LOSE);
        rec.FailPin.Resize(maxnfails, 0, UTL::SV_CONTENT_LOSE);
        rec.PatternIndex.Resize(maxnfails, -1, UTL::SV_CONTENT_LOSE);
        rec.PatternVec.Resize(maxnfails, -1, UTL::SV_CONTENT_LOSE);
        rec.ScanRegister.Resize(maxnfails, -1, UTL::SV_CONTENT_LOSE);
        rec.ScanBit.Resize(maxnfails, -1, UTL::SV_CONTENT_LOSE);
        struct rcache_struct {
            unsigned int *FailCount[MAX_SUPPORTED_SITES];
            unsigned int *FailPin[MAX_SUPPORTED_SITES];
            int *PatternIndex[MAX_SUPPORTED_SITES];
            int *PatternVec[MAX_SUPPORTED_SITES];
            int *ScanRegister[MAX_SUPPORTED_SITES];
            int *ScanBit[MAX_SUPPORTED_SITES];
        };
        struct rcache_struct rcache;
        int *iend;
        unsigned int *uend;
        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            rec.FailCount[*s1].GetPointers(rcache.FailCount[*s1], uend);
            rec.FailPin[*s1].GetPointers(rcache.FailPin[*s1], uend);
            rec.PatternIndex[*s1].GetPointers(rcache.PatternIndex[*s1], iend);
            rec.PatternVec[*s1].GetPointers(rcache.PatternVec[*s1], iend);
            rec.ScanRegister[*s1].GetPointers(rcache.ScanRegister[*s1], iend);
            rec.ScanBit[*s1].GetPointers(rcache.ScanBit[*s1], iend);
        }
        for (auto itz = trans_lu.begin(); itz != trans_lu.end(); ++itz) {
            for (it9 = itz -> second.begin(); it9 != itz -> second.end(); ++it9) {
               int gloc = it9 -> second.first;
               for (std::map<short, std::pair<int, std::set<std::pair<short, int> > > >::iterator it8 = it9 -> second.second.begin(); it8 != it9 -> second.second.end(); ++it8) {
                   int pindex = pgid_to_pinindex[it8 -> first];
                   int ploc = it8 -> second.first;
                   for (std::set<std::pair<short, int> >::iterator it7 = it8 -> second.second.begin(); it7 != it8 -> second.second.end(); ++it7) {
                       UTL::SITE usite(UTL::SITE(it7 -> first));
                       int index = it7 -> second;
                       rcache.FailCount[usite][index] = it9 -> first;
                       rcache.FailPin[usite][index] = pindex;
                       if (sim_data_good) {
                           rcache.PatternIndex[usite][index] = pat_index_lu[pid_lu[gloc]];
                           rcache.PatternVec[usite][index] = vec_lu[gloc];
                           if (sreg_lu[gloc] > 0) {
                               rcache.ScanRegister[usite][index] = sreg_lu[gloc];
                               rcache.ScanBit[usite][index] = sbit_lu[gloc];
                           }
                        }
                    }
                }
            }
        } 
		// transfer expect alias
        for (site = 1; site < nsites; site++)
            if (valid_sites[site] && (rec.NumRecords[UTL::SITE(site)] > 0))
                rec.ExpectAlias[UTL::SITE(site)] = (const char *)(&expect_alias[site].at(0));
        return true;
    }
#endif
    return false;
}

bool UTL_PatternBurstExec::HasKeepAliveReference() const
{
	return (UTL_BurstManager::instance() -> GetRTVCache().GetKeepAlivePattern() == UTL_INV_MODEL_ID) ? false : true;
}

unsigned int UTL_PatternBurstExec::GetKeepAlivePattern() const
{
	return UTL_BurstManager::instance() -> GetRTVCache().GetKeepAlivePattern();
}

bool UTL_PatternBurstExec::GetFullExecutionInfo(unsigned int& numCycles, UTL::Pattern& pat, unsigned int& vec) const
{
#if !defined(PHASE_EV_LIB)
    UTL_PSBurstRTV &rtv = UTL_BurstManager::instance() -> GetRTVCache();
    int ref_slice_index = rtv.GetRefSliceIndex();
    EVO_PatSetup *setup = GetPatSetup();
    EV_Clocking *clock = (setup != NULL) ? setup -> GetClockingControl() : NULL;
    if (clock != NULL)
        return GetFullExecutionInfo(clock -> GetDigitalSlice(ref_slice_index), numCycles, pat, vec);
#endif
    return false;
}

bool UTL_PatternBurstExec::GetFullExecutionInfo(const UTLDigitalSlice &slice, unsigned int& numCycles, UTL::Pattern& pat, unsigned int& vec) const
{
#if !defined(PHASE_EV_LIB)
    EVO_PatSetup *setup = GetPatSetup();
    EV_Clocking *clock = (setup != NULL) ? setup -> GetClockingControl() : NULL;
    int slice_index = (clock != NULL) ? clock -> FindSliceIndex(slice.GetDomainId(), slice.GetDataRatio()) : -1;
    if (slice_index >= 0) {
        UTL_PSBurstRTV &rtv = UTL_BurstManager::instance() -> GetRTVCache();

        bool single_row = false;
        int pat_row = GetPatternRow();
        if ((pat_row == TR_NO_INT) || (pat_row < 0)) {
            // full burst execution
            if (EndPattern == NULL) return false;
            pat = UTL::Pattern::Find(EndPattern -> GetName());
            vec =  (slice_index < EndVec.size()) ? EndVec[slice_index] : 0;
        }
        else {
            // Single row execution
            UTLPatternSupport patSupport = GetPattern(pat_row);
            pat = UTL::Pattern::Find(patSupport.GetName());
            EVO_TIPattern *TIPat = EV_CURTP -> GetTIPattern(pat.GetIdentifier());
            PatternLV *plv = (TIPat != NULL) ? TIPat -> GetGenericPatternLVI(clock -> GetDomainIndex(slice_index)) : NULL;
            vec = (plv != NULL) ? plv -> GetPatternSize() - 1 : 0;
    	    single_row = true;
        }
    
        if (NCycles == 0xFFFFFFFF) {
            // We have non-deterministic pattern/burst (with match loop or loop cpu)
            // Read back from hardware cache. If in simulator should readback -1
            // which will be displayed as unknown in data log output
            numCycles = rtv.GetMTDEndCycle(slice_index, LastCycleCount[ActiveSites.Begin().GetValue()]);
        }
        else {
            numCycles = LastCycleCount[ActiveSites.Begin().GetValue()];
            if ((numCycles == 0) || (numCycles == 0xFFFFFFFF)) {
                // Assume that we are running with simulator
                // return the calculated counts for pattern or burst
                if (single_row)
                    numCycles = rtv.GetMTDEndCycle(slice_index, GetPatternCycles(pat_row));
                else
                    numCycles = (slice_index < EndCycles.size()) ? EndCycles[slice_index] : rtv.GetMTDEndCycle(slice_index, NCycles);
            }
        }
    
        return true;
     }
#endif
    return false;
}


void UTL_PatternBurstExec::SetLastBurstCycleCount(UTL::SITE site, unsigned int count)
{
	LastCycleCount[site] = count;
#if !defined(PHASE_EV_LIB)
        ev_RunTime.SetLastBurstCycleCount((ev_SiteNumber)site, count);
#endif
}

unsigned int UTL_PatternBurstExec::GetLastBurstCycleCount(UTL::SITE site) const
{
	return LastCycleCount[site];
}

void UTL_PatternBurstExec::SetErrorStatus(UTL_PB_EventType event)
{
}

bool UTL_PatternBurstExec::Evaluate()
{
#if !defined(PHASE_EV_LIB)
	if (ValidSetup())
		return UTL_PatternBurstEvent(UTL_PAT_BURST_EVALUATE, GetGlobalID());
#endif
	return false;
}

bool UTL_PatternBurstExec::Allocate()
{
#if !defined(PHASE_EV_LIB)
	if (ValidSetup())
		return UTL_PatternBurstEvent(UTL_PAT_BURST_ALLOCATE, GetGlobalID());
#endif
	return false;
}

bool UTL_PatternBurstExec::ExecPrep()
{
#if !defined(PHASE_EV_LIB)
	if (ValidSetup())
		return UTL_PatternBurstEvent(UTL_PAT_BURST_EXECPREP, GetGlobalID());
#endif
	return false;
}

bool UTL_PatternBurstExec::Execute(int task, bool dlog_enable)
{
#if !defined(PHASE_EV_LIB)
	if (ValidSetup()) {
		unsigned int burst_id = GetGlobalID();
		UTL_BurstManager *burstManager(UTL_BurstManager::instance());
		burstManager -> GetRTVCache().SetDriverFields(burst_id, task, dlog_enable, HasScan);
		if(HasJSRI) {
			UTL_PSBurstManager *psman = burstManager -> GetActivePatSetup();
			if (psman != NULL) psman->UpdateJSRISingleValue();
		}
		if (CheckModifierSetup() == false) return false;		// will process the Exec fields to RTVCache
		return UTL_PatternBurstEvent(UTL_PAT_BURST_EXECUTE, burst_id);
	}
#endif
	return false;
}

bool UTL_PatternBurstExec::Execute(int task, bool dlog_enable, unsigned int ignore_count, DIGITAL_COLLECT_MODE dlog_mode, int size)
{
#if !defined(PHASE_EV_LIB)
	if (ValidSetup()) {
		unsigned int burst_id = GetGlobalID();
		UTL_BurstManager *burstManager(UTL_BurstManager::instance());
		burstManager -> GetRTVCache().SetDriverFields(burst_id, task, dlog_enable, HasScan, ignore_count, dlog_mode, size);
		if(HasJSRI) {
			UTL_PSBurstManager *psman = burstManager -> GetActivePatSetup();
			if (psman != NULL) psman->UpdateJSRISingleValue();
		}
		if (CheckModifierSetup() == false) return false;		// will process the Exec fields to RTVCache
		return UTL_PatternBurstEvent(UTL_PAT_BURST_EXECUTE, burst_id);
	}
#endif
	return false;
}

void UTL_PatternBurstExec::DebugDump(FILE *file, int indent)
{
	// Local DebugDump
	DumpData(file, indent);
	fprintf(file, "%sTransactionCount %d\n", BaseSharedObject::Indent(indent), TransactionCount);
	fprintf(file, "%sHasJSRI %d\n", BaseSharedObject::Indent(indent), HasJSRI);
	UTL_BurstManager::instance() -> GetRTVCache().DumpData(file, indent);
	// Driver DebugDump
#if !defined(PHASE_EV_LIB)
	UTL_PatternBurstEvent(UTL_PAT_BURST_DEBUG, GetGlobalID(), file, indent);
#endif
}

bool UTL_PatternBurstExec::ExecValid() const
{
#if defined(PHASE_EV_LIB)
	return (PatSetup != NULL) ? true : false;
#else
	return (PatSetup != NULL) ? PatSetup -> ExecIDValid(ExecID) : false;
#endif
}


static std::vector<UTL_PSBurstManager *> &PatSetups()
{
    static std::vector<UTL_PSBurstManager *> *_PS = new vector<UTL_PSBurstManager *>;
    return *_PS;
}

// ---------------------------------------------------------------------------
// Class for managing the SetJSRIAddress information
// ---------------------------------------------------------------------------
class UTL_JSRIManager {
 public:
    UTL_JSRIManager();
    ~UTL_JSRIManager();

    void         Init();
    void         SetJSRIAddressAndLabelId(const UTL::StringM &jsriAddress, const UTL::IntM &jsriLabelIdM);
    UTL::StringM GetJSRIAddress() const;
    void         UpdateSingleValue();
    bool         IsSingleValue() const;

    UTL::StringS GetJSRILabel() const;                 // Called when to get non per-site JSRI label    (used when IsSingleValue() == true)
    UTL::IntS    GetJSRILabelId() const;               // Called when to get non per-site JSRI label id (used when IsSingleValue() == true)
    UTL::StringS GetJSRILabel(UTL::SITE site) const;   // Called when to get per-site JSRI label        (used when IsSingleValue() == false)
    UTL::IntS    GetJSRILabelId(UTL::SITE site) const; // Called when to get per-site JSRI label id     (used when IsSingleValue() == false)

 private:

    // Disable copies and assignments
    UTL_JSRIManager(const UTL_JSRIManager &);
    UTL_JSRIManager &operator= (const UTL_JSRIManager &);

    bool m_isSingleValue;
    UTL::StringM m_jsriAddressM; // pattern label in the format <pattern name>.<label>
    UTL::IntM    m_jsriLabelIdM;

    friend std::ostream &operator<<(std::ostream&, const UTL_JSRIManager&);
};

// ---------------------------------------------------------------------------
// Constructor
// ---------------------------------------------------------------------------
UTL_JSRIManager::
UTL_JSRIManager() : m_isSingleValue(true), m_jsriAddressM(""), m_jsriLabelIdM(-1)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------
// Destructor
// ---------------------------------------------------------------------------
UTL_JSRIManager::
~UTL_JSRIManager()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------
// Initialization
// ---------------------------------------------------------------------------
void UTL_JSRIManager::
Init()
{
    m_isSingleValue = true;
    m_jsriAddressM = "";
    m_jsriLabelIdM = -1;
}

// ---------------------------------------------------------------------------
// Set JSRI address and pattern label Id
// Compute what IsSingleValue() returns.
// ---------------------------------------------------------------------------
void UTL_JSRIManager::
SetJSRIAddressAndLabelId(const UTL::StringM &jsriAddressM, const UTL::IntM &jsriLabelIdM)
{
    m_isSingleValue = (jsriLabelIdM.GetDataConfig() == SV_SCALAR_S);
    m_jsriAddressM = jsriAddressM;
    m_jsriLabelIdM = jsriLabelIdM;
}

// ---------------------------------------------------------------------------
// Get multisite JSRI address
// ---------------------------------------------------------------------------
UTL::StringM UTL_JSRIManager::
GetJSRIAddress() const
{
    return m_jsriAddressM;
}

// ---------------------------------------------------------------------------
// Compute what IsSingleValue() returns.
// ---------------------------------------------------------------------------
void UTL_JSRIManager::
UpdateSingleValue()
{
    if (m_jsriLabelIdM.GetDataConfig() == SV_SCALAR_S) {
        m_isSingleValue = true;
    }
    else {
        m_isSingleValue = (m_jsriLabelIdM == m_jsriLabelIdM[*(ActiveSites.Begin())]);
    }
}

// ---------------------------------------------------------------------------
// Return true if label ID is a single value for active sites
// ---------------------------------------------------------------------------
bool UTL_JSRIManager::
IsSingleValue() const
{
    return m_isSingleValue;
}

// ---------------------------------------------------------------------------
// Called when to get non per-site JSRI label (used when IsSingleValue() == true)
// ---------------------------------------------------------------------------
UTL::StringS UTL_JSRIManager::
GetJSRILabel() const
{
    return m_jsriAddressM[*(ActiveSites.Begin())];
}

// ---------------------------------------------------------------------------
// Called when to get non per-site JSRI label id (used when IsSingleValue() == true)
// ---------------------------------------------------------------------------
UTL::IntS UTL_JSRIManager::
GetJSRILabelId() const
{
    if (m_jsriLabelIdM.GetDataConfig() == SV_SCALAR_S)
        return m_jsriLabelIdM.GetScalarValue();
    return m_jsriLabelIdM[*(ActiveSites.Begin())];
}

// ---------------------------------------------------------------------------
// Called when to get per-site JSRI label (used when IsSingleValue() == false)
// ---------------------------------------------------------------------------
UTL::StringS UTL_JSRIManager::
GetJSRILabel(SITE site) const
{
    return m_jsriAddressM[site];
}

// ---------------------------------------------------------------------------
// Called when to get per-site JSRI label id (used when IsSingleValue() == false)
// ---------------------------------------------------------------------------
UTL::IntS UTL_JSRIManager::
GetJSRILabelId(SITE site) const
{
    if (m_jsriLabelIdM.GetDataConfig() == SV_SCALAR_S)
        return m_jsriLabelIdM.GetScalarValue();
    return m_jsriLabelIdM[site];
}

// ---------------------------------------------------------------------------
// Helper for debug
// ---------------------------------------------------------------------------
std::ostream &operator<<(std::ostream& ostr, const UTL_JSRIManager& man)
{
    ostr << "UTL_JSRIManager (this=" << &man << ")"
         << ", m_isSingleValue: " << man.m_isSingleValue
         << ", m_jsriAddressM: " << man.m_jsriAddressM 
         << ", m_jsriLabelIdM: " << man.m_jsriLabelIdM
         << std::endl;
    return ostr;
}

UTL_PSBurstManager::UTL_PSBurstManager(const char *setup_name) : Parent(NULL), ParentName(), Execs(), ExecLU(), ActiveBurst(NULL), 
			TransactionCount(-1), JSRIManager(new UTL_JSRIManager)
{
	SetPS(setup_name);
}

UTL_PSBurstManager::~UTL_PSBurstManager()
{
	Zap();
	// Remove itself from UTL_PSBurstManager::PatSetups
	int num_psbm = PatSetups().size();
	for (int ii = 0; ii < num_psbm; ++ii) {
            if (PatSetups()[ii] == this) {
                PatSetups()[ii] = NULL;
		}
	}
	delete JSRIManager;
}

void UTL_PSBurstManager::Zap()
{
	int num_burst = Execs.size();
	for (int ii = 0; ii < num_burst; ii++)
		if (Execs[ii] != NULL) 
			delete Execs[ii];
	Execs.clear();
	ExecLU.clear();
	if(JSRIManager != NULL)
		JSRIManager->Init();
	ActiveBurst = NULL;
#if !defined(PHASE_EV_LIB)
	if (Parent != NULL)
		Parent -> SetActiveBurstExec("");
#endif
}

void UTL_PSBurstManager::SetPS(const char *name)
{
	if (name != NULL) {
		EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(name, EV_PAT_SETUP);
		if ((setup != NULL) && (setup != Parent)) {
			Zap();
			Parent = setup;
			ParentName = setup -> GetName();
			return;
		}
	}
	Parent = NULL;
	Zap();
}

const char *UTL_PSBurstManager::GetName() const
{
	return ParentName.c_str();
}

UTL_PatternBurstExec *UTL_PSBurstManager::GetExec(int ExecID) const
{
	if ((ExecID >= 0) && (ExecID < Execs.size()))
		return Execs[ExecID];
	return NULL;
}

UTL_PatternBurstExec *UTL_PSBurstManager::GetExec(const char *ExecStr) const
{
	if (ExecStr != NULL) {
		std::map<std::string, int>::const_iterator it1 = ExecLU.find(ExecStr);
		if (it1 != ExecLU.end())
			return Execs[it1 -> second];
	}
	return NULL;
}

UTL_PatternBurstExec *UTL_PSBurstManager::GetActiveExec() const
{
#if defined(PHASE_EV_LIB)
	if (Parent != NULL) {
		UTL_PSBurstManager *ptr = (UTL_PSBurstManager *)this;
		const char *str = Parent -> GetActiveBurstExec();
		if ((ActiveBurst != NULL) && (str != NULL)) {
			const char *exec_str = ActiveBurst -> GetExecStr();
			if ((exec_str != NULL) && (strcmp(exec_str, str) != 0)) {
				ptr -> ActiveBurst = NULL;
				UTL_PatternBurstExec *exec = ptr -> ResolveBurst(str, "");
				if (exec != NULL)
					ptr -> ActiveBurst = exec;
			}
		}
		else {
			ptr -> ActiveBurst = NULL;
			UTL_PatternBurstExec *exec = ptr -> ResolveBurst(str, "");
			if (exec != NULL)
				ptr -> ActiveBurst = exec;
		}
	}
#endif
	return ActiveBurst;
}

UTL_PatternBurstExec *UTL_PSBurstManager::ResolveBurst(const char *ExecStr, const char *MethodName)
{
	UTL_PatternBurstExec *exec = NULL;
	if ((ExecStr != NULL) && (Parent != NULL) && (TR_FindSymbol(ParentName.c_str(), EV_PAT_SETUP) != NULL)) {
		int exec_id = -1;
		bool ev_lib = false;
#if defined(PHASE_EV_LIB)
		// always try the create the exec for ev_lib, need to have the ExecStr used to set the LabelId 
		// every time. If we just use the one we found, the LabelID will be the last exec that used a
		// label, which may be different than the requested exec.
		ev_lib = true;   
#endif
		
		std::map<std::string, int>::iterator it1 = ExecLU.find(ExecStr);
		if (it1 == ExecLU.end() || ev_lib) {			// It is a new exec, go find it
			char buff[1024];
			strcpy(buff, ExecStr);
			char *label = strstr(buff, ".");
			if (label != NULL)
				*label = '\0';
			exec_id = Execs.size();
#if defined(PHASE_EV_LIB)
			exec_id = -1;			// tells ReportExecID to find the ID instead of record it
#endif
			bool is_burst = false;
			if (Parent -> ReportExecID(exec_id, buff, is_burst)) {
				if (is_burst)
					exec = new UTL_PBExec(*this, ExecStr, exec_id);
				else
					exec = new UTL_PRExec(*this, ExecStr, exec_id);
#if defined(PHASE_EV_LIB)
				if (exec_id >= Execs.size())
					Execs.resize(exec_id + 1);
				else {
				    UTL_PatternBurstExec* old_exec = Execs[exec_id];
				    delete old_exec;
				}
				Execs[exec_id] = exec;
#else
				Execs.push_back(exec);
#endif
				ExecLU[ExecStr] = exec_id;
			}
			else {
#if !defined(PHASE_EV_LIB)
				char buff2[4096];
				sprintf(buff2, "PatternSetup \"%s\" Invalid execution string \"%s\" passed in to %s for execution.", 
					Parent -> GetName(), ExecStr, (MethodName != NULL) ? MethodName : "DIGITAL driver");
				UTL_ReportCriticalError(buff2);
#endif
				return NULL;
			}
		}
		else {
			exec_id = it1 -> second;
			if (TransactionCount != Parent -> GetTransactionCount()) {
				int num_execs = Execs.size();
				for (int ii = 0; ii < num_execs; ii++) {
					if ((Execs[ii] != NULL) && (Parent -> ExecIDValid(ii) == false)) {
                                                std::string execStr = Execs[ii]->GetExecStr();
						ExecLU.erase(execStr);
						delete Execs[ii];
						Execs[ii] = NULL;
						if (ii == exec_id)
							exec_id = -1;		// deleted out from under us
					}
				}
				TransactionCount = Parent -> GetTransactionCount();
			}
			if (Parent -> ExecIDValid(exec_id)) {
				exec = Execs[exec_id];

			}
			else {
#if !defined(PHASE_EV_LIB)
				char buff2[4096];
				sprintf(buff2, "PatternSetup \"%s\" Invalid execution string \"%s\" passed in to %s for execution. Executive was deleted.", 
					Parent -> GetName(), ExecStr, (MethodName != NULL) ? MethodName : "DIGITAL driver");
				UTL_ReportCriticalError(buff2);
#endif
				return NULL;
			}
		}
	}
	return exec;
}

unsigned int UTL_PSBurstManager::Activate(const char *ExecStr, const char *MethodName, int task, bool dlog_enable)
{
#if defined(PHASE_EXEC_LIB)
    EVO_Flow::UpdatePWT(false, true); // Bring the PWT system up to date
    extern bool LtxUnitTestProgram;
    if (LtxUnitTestProgram && PWTResolver::GetVecLicenseError() == true)
	return UTL_INV_MODEL_ID;

#endif
	UTL_PatternBurstExec *exec = ResolveBurst(ExecStr, MethodName);
	if (exec != NULL) {
		ActiveBurst = exec;
		Parent -> SetActiveBurstExec(ExecStr);
		return (ActiveBurst -> Execute(task, dlog_enable) == true) ? exec -> GetGlobalID() : UTL_INV_MODEL_ID;
	}
	ActiveBurst = NULL;
#if !defined(PHASE_EV_LIB)
	if (Parent != NULL)
		Parent -> SetActiveBurstExec("");
#endif
	return UTL_INV_MODEL_ID;
}

unsigned int UTL_PSBurstManager::Activate(const char *ExecStr, const char *MethodName, int task, bool dlog_enable, 
						unsigned int ignore_count, DIGITAL_COLLECT_MODE dlog_mode, int size)
{
#if defined(PHASE_EXEC_LIB)
    EVO_Flow::UpdatePWT(false, true); // Bring the PWT system up to date
#endif
	UTL_PatternBurstExec *exec = ResolveBurst(ExecStr, MethodName);
	if (exec != NULL) {
		ActiveBurst = exec;
		Parent -> SetActiveBurstExec(ExecStr);
		return (ActiveBurst -> Execute(task, dlog_enable, ignore_count, dlog_mode, size) == true) ? exec -> GetGlobalID() : UTL_INV_MODEL_ID;
	}
	ActiveBurst = NULL;
#if !defined(PHASE_EV_LIB)
	if (Parent != NULL)
		Parent -> SetActiveBurstExec("");
#endif
	return UTL_INV_MODEL_ID;
}

const EVO_PatSetup *UTL_PSBurstManager::GetPatSetup() const
{
	return Parent;
}



unsigned int UTL_PSBurstManager::Validate(const char *ExecStr, const char *MethodName)
{
	UTL_PatternBurstExec *exec = ResolveBurst(ExecStr, MethodName);
	if (exec != NULL)
		return exec -> GetGlobalID();
	return UTL_INV_MODEL_ID;
}

unsigned int UTL_PSBurstManager::SetKeepAlivePat(const UTL::Pattern &pattern)
{
	EVO_TIPattern *KAPat = NULL;
	if ((Parent != NULL) && pattern.Valid())  {
   	        int domain_index = 0;
		EVO_TIPattern *tipat = (EVO_TIPattern *) utl_ObjectBackDoor::GetBaseSymbol(pattern);
		PatternLV *src_pat = (tipat != NULL) ? tipat -> GetGenericPatternLVI(domain_index) : NULL;
		if ((tipat != NULL) && (src_pat != NULL)) {
			int pos = Parent -> FindPatternListRowObject(tipat);
			if (pos >= 0) {
				if (src_pat -> GetPatternType().GetPatternContent() == UTL_KAP_PAT)
					KAPat = tipat;
				else {
					char buff2[4096];
					sprintf(buff2, "Pattern %s submitted by DIGITAL.SetKeepAlivePattern to PatternSetup %s: Not a Keep Alive Pattern.", 
						(const char *)pattern.GetName(), Parent -> GetName());
					UTL_ReportCriticalError(buff2);
				}
			}
			else {				// process error
				char buff2[4096];
				sprintf(buff2, "Pattern %s submitted by DIGITAL.SetKeepAlivePattern to PatternSetup %s: Pattern not part of PatternSetup.", 
					(const char *)pattern.GetName(), Parent -> GetName());
				UTL_ReportCriticalError(buff2);
			}
		}
 	}
	unsigned int pat_id = (KAPat != NULL) ? KAPat -> GetTIPatternID() : UTL_INV_MODEL_ID;
	UTL_BurstManager::instance() -> GetRTVCache().SetKeepAlivePattern(pat_id);
	return pat_id;
}

#if !defined(PHASE_EV_LIB)
UTL::Pattern UTL_PSBurstManager::GetKeepAlivePat() const
{
	unsigned int kap_pat = UTL_BurstManager::instance() -> GetRTVCache().GetKeepAlivePattern();
	if (kap_pat != UTL_INV_MODEL_ID) {
		UTLPatternSupport patsup(kap_pat);
		UTL::StringS pat_name = patsup.GetName();
		if (pat_name.Length() > 0)
			return UTL::Pattern::Find(pat_name);
	}
	return UTL::Pattern();
}
#endif

void UTL_PSBurstManager::SetCaptFirstFailCycle(bool flag)
{
	UTL_BurstManager::instance() -> GetRTVCache().SetCaptFirstFailCycle(flag);
}

void UTL_PSBurstManager::SetActive()
{
	UTL_BurstManager::instance() -> GetRTVCache().Reset(Parent);
	ActiveBurst = NULL;
	if(JSRIManager != NULL)
		JSRIManager->Init();
#if !defined(PHASE_EV_LIB)
	if (Parent != NULL)
		Parent -> SetActiveBurstExec("");
#endif
}

void UTL_PSBurstManager::UpdateJSRISingleValue()
{
    if (JSRIManager != NULL) {
        JSRIManager->UpdateSingleValue();
        // cout << "UTL_PSBurstManager::UpdateJSRISingleValue: " << *JSRIManager << std::endl;
    }
}

void UTL_PSBurstManager::SetJSRIAddressAndLabelId(const UTL::StringM& labelM, const UTL::IntM &labelIdM)
{
    if (JSRIManager != NULL) {
        JSRIManager->SetJSRIAddressAndLabelId(labelM, labelIdM);
        // cout << "UTL_PSBurstManager::SetJSRIAddressAndLabelId: " << *JSRIManager << std::endl;
    }
}

UTL::StringM UTL_PSBurstManager::GetJSRIAddress() const
{
    if (JSRIManager != NULL)
        return JSRIManager->GetJSRIAddress();
    return StringM();
}

bool UTL_PSBurstManager::IsSingleValueJSRI() const
{
    if (JSRIManager != NULL)
        return JSRIManager->IsSingleValue();
    return true;
}

UTL::StringS UTL_PSBurstManager::GetJSRILabel() const
{
    if (JSRIManager != NULL)
        return JSRIManager->GetJSRILabel();
    return StringS();
}

UTL::IntS UTL_PSBurstManager::GetJSRILabelId() const
{
    if (JSRIManager != NULL)
        return JSRIManager->GetJSRILabelId();
    return IntS();
}

UTL::StringS UTL_PSBurstManager::GetJSRILabel(UTL::SITE site) const
{
    if (JSRIManager != NULL)
        return JSRIManager->GetJSRILabel(site);
    return StringS();
}

UTL::IntS UTL_PSBurstManager::GetJSRILabelId(UTL::SITE site) const
{
    if (JSRIManager != NULL)
        return JSRIManager->GetJSRILabelId(site);
    return IntS();
}

// ***************************************************************************** 
static vector<UTL_BurstManager *> &BM()
{
    static vector<UTL_BurstManager *> *_BM = new vector<UTL_BurstManager *>;
    return *_BM;
}


UTL_BurstManager::UTL_BurstManager(int index) : ActivePatSetup(NULL), BMIndex(index)
{
}

UTL_BurstManager::~UTL_BurstManager()
{
	ActivePatSetup = NULL;	
	BM()[BMIndex] = NULL;
}

UTL_BurstManager *UTL_BurstManager::instance()
{

    int sectionNum = EV_CURTP -> GetActiveSection();
    if (sectionNum < 0)
        sectionNum = 0;
    if (sectionNum >= BM().size())
        BM().resize(sectionNum + 1, NULL);
    if (BM()[sectionNum] == NULL)
        BM()[sectionNum] = new UTL_BurstManager(sectionNum);
    return BM()[sectionNum];
}

void UTL_BurstManager::ResetOnProgramStart()
{
    int numBM = BM().size();
    for (int bmIndex = 0; bmIndex < numBM; ++bmIndex) {
        UTL_BurstManager* bmPtr = BM()[bmIndex];
        if (bmPtr != NULL) {
            bmPtr->Reset();
        }
    }
}

void UTL_BurstManager::Reset()
{
	if (ActivePatSetup != NULL) {
		ActivePatSetup->SetActive();
		ActivePatSetup = NULL;
	}
	RTVs.Reset();
}

UTL_PSBurstManager *UTL_BurstManager::AllocatePatSetup(unsigned int setup_id)
{
    if (setup_id >= PatSetups().size()) 
        PatSetups().resize(setup_id + 1);
    if (PatSetups()[setup_id] == NULL) {
		const EVO_PatSetup *Setup = EV_CURTP -> GetPatSetup((int)setup_id);
		if (Setup != NULL)
                    PatSetups()[setup_id] = new UTL_PSBurstManager(Setup -> GetFullName());
		// Since this is atomic, while we are here check to see if a Setup got deleted out from under us
		int num_setups = PatSetups().size();
		for (int ii = 0; ii < num_setups; ii++) {
                    if (PatSetups()[ii] != NULL) {
				const EVO_PatSetup *Setup = EV_CURTP -> GetPatSetup(ii);
				if (Setup == NULL) {
                                    delete PatSetups()[ii];
                                    PatSetups()[ii] = NULL;
				}
			}
		}
	}
    if (setup_id < PatSetups().size())
        return PatSetups()[setup_id];
	return NULL;
}

void UTL_BurstManager::SetActive(unsigned int setup_id)
{
    if ((AllocatePatSetup(setup_id) != NULL) && (ActivePatSetup != PatSetups()[setup_id])) {
        ActivePatSetup = PatSetups()[setup_id];
		if (ActivePatSetup != NULL)
			ActivePatSetup -> SetActive();
	}
}

UTL_PSBurstManager *UTL_BurstManager::GetPatSetup(unsigned int exec_id) const
{
	int sid = exec_id & 0xFFFF;
	if ((sid > 0) && (sid < PatSetups().size()))
            return PatSetups()[sid];
	return NULL;
}

UTL_PSBurstManager *UTL_BurstManager::GetActivePatSetup() const
{
#if defined(PHASE_EV_LIB)
	UTL_BurstManager *ptr = (UTL_BurstManager *)this;
	EVO_PatSetup *setup = EV_CURTP -> GetActivePatSetup();
	if (setup != NULL) {
	    if (ActivePatSetup != NULL) {
		if (ActivePatSetup -> GetPatSetup() != setup) {		// changed since the last time
		    int id = setup -> GetDigitalId();
		    ptr -> AllocatePatSetup(id);
		    ptr -> SetActive(id);
		}
	    }
	    else {
		int id = setup -> GetDigitalId();
		ptr -> AllocatePatSetup(id);
		ptr -> SetActive(id);
	    }
	}
#endif
	return ActivePatSetup;
}

UTL_PatternBurstExec *UTL_BurstManager::GetBurstExec(unsigned int exec_id) const
{
	int sid = exec_id & 0xFFFF;
	if ((sid > 0) && (sid < PatSetups().size())) {
            UTL_PSBurstManager *bman = PatSetups()[sid];
		if (bman != NULL)
			return bman -> GetExec((exec_id >> 16) & 0xFFFF);
	}
	return NULL;
}

bool UTL_BurstManager::EvaluateBurst(const EVO_PatSetup &setup, const char *burst_name)
{
	if (burst_name != NULL) {
		int setup_id = setup.GetDigitalId();
		if (setup_id >= 0) {
			UTL_PSBurstManager *setup_mgr = AllocatePatSetup(setup_id);
			if ((setup_mgr != NULL) && (burst_name != NULL)) {
				if (UTL_INV_MODEL_ID != setup_mgr -> Validate(burst_name, "UTL_BurstManager::EvaluateBurst()")) {
					UTL_PatternBurstExec *exec = setup_mgr -> GetExec(burst_name);
					if (exec != NULL)
						return exec -> Evaluate();
				}
			}
		}
	}
	return false;
}

bool UTL_BurstManager::AllocateBurst(const EVO_PatSetup &setup, const char *burst_name)
{
	if (burst_name != NULL) {
		int setup_id = setup.GetDigitalId();
		if (setup_id >= 0) {
			UTL_PSBurstManager *setup_mgr = AllocatePatSetup(setup_id);
			if ((setup_mgr != NULL) && (burst_name != NULL)) {
				if (UTL_INV_MODEL_ID != setup_mgr -> Validate(burst_name, "UTL_BurstManager::EvaluateBurst()")) {
					UTL_PatternBurstExec *exec = setup_mgr -> GetExec(burst_name);
					if (exec != NULL)
						return exec -> Allocate();
				}
			}
		}
	}
	return false;
}

bool UTL_BurstManager::PrepareBurst(const EVO_PatSetup &setup, const char *burst_name)
{
	if (burst_name != NULL) {
		int setup_id = setup.GetDigitalId();
		if (setup_id >= 0) {
			UTL_PSBurstManager *setup_mgr = AllocatePatSetup(setup_id);
			if ((setup_mgr != NULL) && (burst_name != NULL)) {
				if (UTL_INV_MODEL_ID != setup_mgr -> Validate(burst_name, "UTL_BurstManager::EvaluateBurst()")) {
					UTL_PatternBurstExec *exec = setup_mgr -> GetExec(burst_name);
					if (exec != NULL)
						return exec -> ExecPrep();
				}
			}
		}
	}
	return false;
}

void UTL_BurstManager::DumpBurst(const EVO_PatSetup &setup, const char *burst_name, FILE *file, int indent)
{
	if (burst_name != NULL) {
		int setup_id = setup.GetDigitalId();
		if (setup_id >= 0) {
			UTL_PSBurstManager *setup_mgr = GetPatSetup(setup_id);
			if ((setup_mgr != NULL) && (burst_name != NULL)) {
				UTL_PatternBurstExec *exec = setup_mgr -> GetExec(burst_name);
				if (exec != NULL)
					exec -> DebugDump(file, indent);				
			}
		}
	}
}

void UTL_BurstManager::DumpActiveBurst(FILE *file, int indent)
{
	if (ActivePatSetup != NULL) {
		UTL_PatternBurstExec *exec = ActivePatSetup -> GetActiveExec();
		if (exec != NULL)
			exec -> DebugDump(file, indent);
	}
}

UTL_PSBurstRTV &UTL_BurstManager::GetRTVCache()
{
	return RTVs;
}

