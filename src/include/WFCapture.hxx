#pragma once
/*************************************************************************\
* (c) Copyright 2002-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#ifndef WFDATA_LOG_HXX
#endif

#ifndef EV_DIGITALBASE_HXX
#endif

#ifndef UTL_FUNCTIONCALL_H
#include <UTL_FunctionCall.h>
#endif

#ifndef WFC_TRANSLATE_HXX
#include <WFC_Translate.hxx>
#endif

#include "PatSetup.hxx"
#include <UTL_ModelInterface.h>
#include <set>

/* ***************************************************************************** */
inline bool isSim(){ return(tr_sp -> execute_mode != EVx_USING_HW); };

#define EVw_MAX_STEP_SIZE       100
#define EVw_MAX_RESOLUTION	EVw_RESOLUTION
#define EVw_MAX_SCAN_TIME	(EVw_MAX_TRANSITIONS * EVw_RESOLUTION)  /* 2016 * 4nS = 8.064uS */
extern const char * const EVw_MAX_RESO_STR;
extern double const EVw_MAX_RESO;
#define EVw_DEFAULT_RESO_STR 	"625pS"
#define EVw_DEFAULT_RESO 	625e-12
#define EVw_MIN_RESO_STR	"10pS"
#define EVw_MIN_RESOLUTION	10e-12
#define EVw_DEFAULT_START_STR	"1"
#define EVw_DEFAULT_END_STR	"10"
#define EVw_DEFAULT_LEV_STEP_STR	"21"
#define EVw_DEFAULT_CYCLE_COUNT	10
#define EVw_MAX_OLD_CFS		2

#define EVw_PRESENT_PERIOD	0
#define EVw_NEXT_PERIOD		1

/* ***************************************************************************** */

enum evW_exec_state_t {
  EVW_READY_FOR_CAPTURE,				// on-line and ready
  EVW_BUSY_WITH_CAPTURE,				// busy executing capture
  EVW_LAST_CAPTURE_FAILED,				// error occured last throw
  EVW_FAILING_EXEC					// last call to ev_exec failed
};

enum evW_sort_preferences {
  EVW_FLAT_STREAMS,					/* everything one for one */
  EVW_SIMULATE_ONLY,					/* simulate streams only */
  EVW_CAPTURE_ONLY,					/* capture streams only */
  EVW_SIMULATE_CAPTURE,					/* simulate followed by capture */
  EVW_CAPTURE_SIMULATE,					/* capture followed by simulate */
  EVW_ALL_MERGED,					/* simulate and capture merged */
  EVW_CAPTURE_COMPARE					/* capture and compare merged */
};

/* ***************************************************************************** */

struct EVw_pin_struct_t {
  EV_Pgid pgid;				// pin group id
  EV_Pgid *pins;			// array of pins in group
  int size;				// amount of pin in group
};

enum EVc_CaptureRowFlags {
    EVc_CaptureFlagsVirgin = 0x00000000,
    EVc_GeneratedSSMatePin = 0x00000001
};

class EVw_WFCaptureGlobal;
bool ExpandPinsFor (Expr *ee, EVW_WFDataLog *dl, UTL::PinML& pins);

//
// wrappers for model interface, so I can call them from PHASE_EV_COM
// eventually I would like to move everything to libobjects since it only executes from utlrt,
// but that would require redesigning the WFCapture into a shared memory piece and a runtime
// piece and I'm not ready to do that.
bool WFCPatDebugFails(int pgid_arg, int site, const char *thread, unsigned nfails, UTL_PDFailsStruct &info, unsigned start);
bool WFCGetPinModes(int pgid, int site, UTL_DRV_MODE &drv_mode, UTL_CMP_MODE &cmp_mode, UTL_DIFF_MODE &diff_mode, UTL_MUX_MODE &mux_mode);
bool WFCGetMuxPartnerPins(UTL::PinM pin, UTL::SITE site, std::vector<UTL::PinM>& partnerPinsVector, UTL::PinM& masterPin);
bool WFCCTestIsPinInContext(int pinPgid);
double WFCTicksToTime(int64 val);
int64 WFCTimeToTicks(double val);

class EVw_WFCaptureRow : public BaseSharedObject
{
    private:
	ExprPtr Pins;
	ExprPtr ResponseVOL;
	ExprPtr ResponseVOH;
	ExprPtr ScopeLowLevel;
	ExprPtr ScopeHighLevel;

	EVw_row_data RowData;

	void SetResponseVOL (Expr *ee);
	void SetResponseVOH (Expr *ee);
	void SetScopeLowLevel (Expr *ee);
	void SetScopeHighLevel (Expr *ee);

    public:
	EVw_WFCaptureRow ();
	EVw_WFCaptureRow (const EVw_WFCaptureRow &other);
	~EVw_WFCaptureRow ();

	EVw_WFCaptureRow &operator = (const EVw_WFCaptureRow &);

	void SetPins (const char *value);
	Expr *GetPins () const;

	void SetResponseVOL (const char *value);
	Expr *GetResponseVOL () const;

	void SetResponseVOH (const char *value);
	Expr *GetResponseVOH () const;

	void SetScopeLowLevel (const char *value);
	Expr *GetScopeLowLevel () const;

	void SetScopeHighLevel (const char *value);
	Expr *GetScopeHighLevel () const;

	void SetRowEnable (boolean value);
	boolean GetRowEnable () const;

	void SetBusEnable (boolean value);
	boolean GetBusEnable () const;

	void SetDriveEnable (boolean value);
	boolean GetDriveEnable () const;

	void SetResponseEnable (boolean value);
	boolean GetResponseEnable () const;

	void SetScopeEnable (boolean value);
	boolean GetScopeEnable () const;

	void SetDriveRowSize (int value);
	int GetDriveRowSize () const;

	void SetResponseRowSize (int value);
	int GetResponseRowSize () const;

	void SetScopeRowSize (int value);
	int GetScopeRowSize () const;
	void SetMergeRows (evW_Merge_Type value);
	evW_Merge_Type GetMergeRows () const;
	unsigned32 GetRowDataWord () const;

	void DebugDump(FILE *file, int indent) const;
	void DebugDump_dbx() const;
};

class EVw_WFCaptureRowArray : public EVw_WFCaptureRowBaseArray
{
    public:
	EVw_WFCaptureRowArray(const ev_ShmDebugInfo &debugInfo) : EVw_WFCaptureRowBaseArray(debugInfo) {}
	void DebugDump(FILE *file, int indent) const;
	// this is here to resolve compiler hiding warnings
	void DebugDump(FILE *file, int indent, const char* ) const
	{ (*this).DebugDump(file,indent); }
	void DebugDump_dbx() const;
};

struct EVw_pid_struct_t {
    EV_Plid plid;		// pattern label id number
    int count;

    EVw_pid_struct_t ();
    void Reset ();
};

class EVw_WFCaptureGlobalCache : public BaseSharedObject
{
    private:
	EVw_pid_struct_t Start;
	EVw_pid_struct_t Stop;
	double           Resolution;
	int              VoltageSteps;
        int64            m_startTime;       // time offset of capture start, in ticks (from simulation)
        int64            m_stopTime;        // time offset of capture start, in ticks (from simulation)
        int              m_startCycle;      // cycle offset of capture start, for the reference slice
        int              m_stopCycle;       // cycle offset of the capture stop, for the reference slice
        FloatArray       m_sliceMaxPeriod; // max period length per domain

        IntArray   m_sliceHandleLookup;	// Array of SliceIndex indexed by Handle

    public:
	EVw_WFCaptureGlobalCache ();
        ~EVw_WFCaptureGlobalCache ();

        // Indexed by VSegID and stores the Header Stream Handle
        void SetSliceHandle (int index, int value);
        int  GetSliceHandle (int index) const;

        bool CopyParams (const EVw_WFCaptureGlobal& global);

        bool GetStartStopFromReference (const UTLDigitalSlice& slice, int &startCount, double& startTime, int &stopCount, double &refTime) const;
	const EV_Plid &GetStartPlid () const;
	int  GetStartCount (const UTLDigitalSlice& slice) const;
	const EV_Plid &GetStopPlid () const;
	int  GetStopCount (const UTLDigitalSlice& slice) const;

        void SetStartTicks(int64 startTime);
        int64 GetStartTicks() const; // from simulator
        int64 GetStopTicks() const; // from simulator
        double GetStartTime() const; // from simulator
        double GetStopTime() const; // from simulator
        void SetMaxPeriod(const UTLDigitalSlice& slice, double maxPeriod);
        double GetMaxPeriod(const UTLDigitalSlice& slice) const; // from simulator
        int GetStartCycle (const UTLDigitalSlice& slice) const; // from simulator
        int GetStopCycle (const UTLDigitalSlice& slice) const; // from simulator
	double GetResolution () const;
	int  GetVoltageSteps () const;

        double GetDuration() const { return (GetStopTime() - GetStartTime()); } // from simulator

	void Reset ();

	void DebugDump(FILE *file, int indent) const;
	void DebugDump_dbx() const;

        int ConvertToSlice (const UTLDigitalSlice& slice, int value, bool advance) const;
};

class EVw_WFCaptureGlobal : public BaseSharedObject
{
    private:
	ExprPtr   Start;
	ExprPtr   Stop;
	ExprPtr   Resolution;
	ExprPtr   VoltageSteps;

        BaseSymbolShmP<UTL_FunctionCall> OnContinuousFunctionCall;
	EVW_WFDataLogPtr   ResultDatalog;

	void SetVoltageSteps(Expr *ee);

    public:
	EVw_WFCaptureGlobal ();
	EVw_WFCaptureGlobal (const EVw_WFCaptureGlobal &other);
	~EVw_WFCaptureGlobal ();

	EVw_WFCaptureGlobal &operator = (const EVw_WFCaptureGlobal &other);

        void SetStart(const char *value);
        Expr *GetStart() const;

        void SetStop(const char *value);
        Expr *GetStop() const;
	
        void SetResolution(const char *value);
        Expr *GetResolution() const;
        
	void SetVoltageSteps(const char *value);
        Expr *GetVoltageSteps() const;

        void SetOnContinuousFunctionCall(UTL_FunctionCall *functionCall);
        UTL_FunctionCall *GetOnContinuousFunctionCall() const;
        void ClearOnContinuousFunctionCall();

        void SetResultDatalog (EVW_WFDataLog *Dlog);
        EVW_WFDataLog *GetResultDatalog () const;
	void DebugDump(FILE *file, int indent) const;
	void DebugDump_dbx() const;
};

/* ***************************************************************************** */

class EVW_WFCapture;

class EVw_WFCProgress {
    private:
	int Total; // total number of executions
	int Temp;  // number of executions completed

	float Percent;     // percent progress per execution
	float PercentTemp; // running total of percent
	float PercentComp; // percent completed which has been displayed by the progress bar

	static const int PercentPerAdvance;

    public:
	EVw_WFCProgress ();

	void Reset ();
	void ResetTmp ();
	boolean Valid ();
        void Calc (int total); // update the total

	void Advance (EVW_WFCapture *wfc); // notify the tool to update
        int GetTotal() { return Total; }
};


/* ***************************************************************************** */

#define EVW_ST_DRIVE    0x1
#define EVW_ST_COMPARE  0x2
#define EVW_ST_RESPONSE 0x4
#define EVW_ST_SCOPE    0x8

class EVw_WFCStreamTrack {
    private:
	VIntArray Pins;
	VIntArray Flags;

    public:
	EVw_WFCStreamTrack ();
	~EVw_WFCStreamTrack ();

	int NumPins () const;

	boolean Check (int pin, int flag);
};

/* ***************************************************************************** */

struct WFC_TransData;
class CapPinModes;


/* ***************************************************************************** */
/* ***************************************************************************** */
//
// This class invokes UTL_PatDebugFails and holds the error data
class UTL_PDFailsStruct;
class CapFailData
{
private:
    std::vector<UTLDigitalSlice> slices;
    std::vector<std::set<unsigned> > failCyclesPerSlice;
    UTL_PDFailsStruct info;
    bool validData;
    int input_pgid;
    EV_Pgid pgid;
    int GetFailIdx (int cycle) const;
    void DebugDump (FILE *file, int indent) const;

public:
    CapFailData(int pgid_arg, int site, const char *thread, unsigned nfails, unsigned start);
    ~CapFailData();
    bool Valid() const { return validData; };
    bool IsFailingCycle (int cycle, int inhibitCount, int pgid_arg = -1) const;
};


//
// this class holds the data for a single edge
class CapEvent
{
public:
    int64 Time;
    UTL_StateType State;
    int32 Cycle;
    int32 InhibitedCount;
    bool Pass;
    CapEvent() : Time(-1), State(UTL_NO_STATE), Cycle(-1), InhibitedCount(-1), Pass(true)    {}
    CapEvent(int64 time, UTL_StateType state, int32 cycle, int32 inhibitedCount, bool pass = true) : Time(time), State(state), Cycle(cycle), InhibitedCount(inhibitedCount), Pass(pass)    {}
    CapEvent(const EVw_TimeStatePair &other) { operator= (other); }
    bool operator== (const CapEvent &other) const
    { 
        return( Time == other.Time && State == other.State && Cycle == other.Cycle && InhibitedCount == other.InhibitedCount && Pass == other.Pass ); 
    }
    bool operator!= (const CapEvent &other) const    { return((operator == (other)) ? false : true); }
    CapEvent &operator= (const EVw_TimeStatePair &other)
    {
        Time = other.Time; 
        State = other.State; 
        return *this;
    }
    bool operator< (const CapEvent &other) const
    {
        if (Time != other.Time) return (Time < other.Time);
        if (Cycle != other.Cycle) return (Cycle < other.Cycle);
        return (State < other.State);
    }    
};

//
// track pin modes and modify states based on their low speed attributes
class CapPinModes 
{
private:
    int pgid;
    int site;
    UTL_DRV_MODE drv_mode;
    UTL_CMP_MODE cmp_mode;
    UTL_DIFF_MODE diff_mode;
    UTL_MUX_MODE mux_mode;
    std::vector<UTL_StateType> pinModeMap;
    std::vector<UTL_StateType> invertMap;

public:
    CapPinModes() {};
    CapPinModes (int pgid, int site);   // create class and fetch PinMode settings
    bool modify (CapEvent &event) const;      // modify state type based on pin mode settings
    bool invertState (CapEvent &event) const; // invert high / low states (used for differential mode)
    bool IsDrvDiff() const { return (diff_mode == UTL_DIFF_INPUT || diff_mode == UTL_DIFF_BIDIRECT); };
    bool IsCmpDiff() const { return (diff_mode == UTL_DIFF_OUTPUT || diff_mode == UTL_DIFF_BIDIRECT); };
    bool IsDrvMux() const { return (mux_mode == UTL_MUX_INPUT || mux_mode == UTL_MUX_BIDIRECT); };
    bool IsCmpMux() const { return (mux_mode == UTL_MUX_OUTPUT || mux_mode == UTL_MUX_BIDIRECT); };
    void DebugDump (FILE *file, int indent) const;
    UTL_DRV_MODE GetDriveMode() const { return drv_mode; }
};

//
// Track the pins which are combined together for purposes of mux and differential modes
// Mux pins can be combined in groups of 2 or more. The combined output comes out on one
// pin which is designated the "primary". 
// Differential pins are always combined in pairs. An inverted version of the signal from 
// the primary pin is displayed on the secondary.
class CapPartnerPins
{
public:
    CapPartnerPins();
    CapPartnerPins(int pgid);

    int muxPartnerPgid();               // return the "other" pin from a mux pair. Only valid in configurations
                                        // in which mux pins come in groups of two.
    std::vector<int> muxPartnerPgids(); // return the set of pins grouped together in a mux configuration including 
                                        // the current pin.
    bool isMuxPrimary();                // return True if this pin is the "primary" of the mux grouping
    int diffPartnerPgid();              // return the "other" pin from a differential pair
    bool isDiffPrimary();               // return True if this pin is the "primary" of the differential pair

private:
    int m_pgid;                         // The pgid represented by this instantiation of the class
    std::vector<int> m_muxPartners;     // The set of pins grouped together in a mux configuration including the current pin
    bool m_isMuxPrimary;                // True if this pin is the "primary" of the mux grouping
    int m_diffPartner;                  // The "other" pin from a differential pair
    bool m_isDiffPrimary;               // True if this pin is the "primary" of the differential pair
};

class EVD_VectorData;

//
// This class is used to generate the header and patternlog streams in capture tool.
// This is a base class. Derived versions of this class will be created for various
// configurations.
class PatternSim
{
public:
  PatternSim (const UTLDigitalSlice& digSlice, EV_Pgid seg_pgid, EVO_PatSetup *patsetup_arg);
    ~PatternSim();
    //
    void ReadPinModes();
    bool ReadVectorMap (int64 startTime, int64 stopTime);
    bool GetTimingInfoPerGCell (int pgid, std::set<EVP_GCellID> unique_gcellIds, std::map< EVP_GCellID, EVw_TimesetData > &TimesetDataMap);
    //
    // these functions are generic to PSeq / PatSetup
    bool GetDriveEvents (const std::vector<EVP_GCellID> &VectorData, 
                         const std::map<EVP_GCellID, EVw_TimesetData> &TimesetDataMap, 
                         std::vector<CapEvent> &drive_events);
    bool GetCompareEvents (const std::vector<EVP_GCellID> &VectorData, 
                           const std::map<EVP_GCellID, EVw_TimesetData> &TimesetDataMap, 
                           std::vector<CapEvent> &compare_events);
    bool ProcessDriveEvents (CapPinModes &pinModes, std::vector<CapEvent> &drive_events);
    bool ProcessCompareEvents (CapPinModes &pinModes, std::vector<CapEvent> &compare_events);
    bool ApplyFailData (int pgid, std::vector<CapEvent> &compare_events, CapFailData &fails);
    bool GenerateEventsLists (int pgid, std::vector<CapEvent> &drive_events, std::vector<CapEvent> &compare_events);
    bool ApplyPinModes (int pgid, std::vector<CapEvent> &drive_events, std::vector<CapEvent> &compare_events);
    int GetNumCycles() const; //    { return VectorMap.NumCycles; }
    const char *GetThreadName() const { return threadName.c_str(); }
    const char *GetSequenceName() const { return sequenceName.c_str(); }
    EV_VSegVectorMap &GetVectorMap(); //return PatternDataSim->GetVectorMap(); }
    int8 *GetTotalCycleMap();

     void SetRunningOnHW(bool flag) { RunningOnHW = flag; }
     bool GetRunningOnHW() { return RunningOnHW; }

    const std::map<int, CapPinModes> &GetPinModes() const { return pgidToPinModesMap; }
protected:
    EVD_VectorData*   PatternDataSim;
    std::map<int, CapPinModes> pgidToPinModesMap;
    std::map<int, CapPartnerPins> pgidToPartnersMap;
    UTLDigitalSlice m_digSlice;
    bool VectorDataValid;
    VInt2dArray GCellIds;
    std::string threadName;   // thread / dmsd thread name
    std::string sequenceName; // pattern sequence / patternsetup name
    bool   RunningOnHW;
    EVO_PatSetup *patsetup;
    EV_Pgid m_capturePins;
};

//
// This class handles stream generation.
class CaptureStreamEngine
{
private:
    EVW_WFDataLog *LocDL;

public:
    CaptureStreamEngine(EVW_WFDataLog *LocDL_arg) : LocDL(LocDL_arg) {};
    bool SetActiveThreadPSeq (const char *sequenceName, const char *threadName);
    bool GenerateHeaderStream (EVW_WFStreamHdl local_stream, EV_VSegVectorMap &VectorMap, int8 *total_cycle_map, CapFailData &fails);
    bool GenerateDriveStream (EVW_WFStreamHdl driveStream, std::vector<CapEvent> &events);
    bool GenerateCompareStream (EVW_WFStreamHdl compareStream, std::vector<CapEvent> &events);
};

/* ***************************************************************************** */
/* ***************************************************************************** */

class EVW_WFCapture : public BaseSymbol
{
    private:
        int CaptureID;
	EVw_WFCaptureGlobal   Global;
	EVw_WFCaptureGlobalCache   CacheGlobal;

	EVw_WFCaptureRowArray Rows;

        int32 ref_pin;					// used to keep reference pin	
	boolean IsSim;					// local flag to identify simulation

	evW_exec_state_t ExecState;			// present exec state
	EVO_PatSetup  *LocPatSetup;			// Active PatternSetup object.
  	EVW_WFDataLog *LocDL;				/* Cached pointer for internal use */

        double m_duration;

	EVw_WFCProgress Progress;

    static std::map<int, EVW_WFC_Waveform*>& GetWFCHolder();
    static std::map<int, EVW_WFC_Waveform*>& GetAnalogWFCHolder();

        int responseLogPgid;
        int scopePgid;

        // internal routines
        boolean ExpandPins(ev_SiteNumber site);
        boolean SortPins();				// Sort and allocate rows
        boolean ExecGlobalInfo();	// global info
        boolean ExecGlobalInfoForSlice(int sliceIndex); // expect waveform
        void AddRows (int &row_num, boolean &new_row, int pin_index, EV_Pgid &pgid, vector<int> &sliceIndexForRow, boolean drive, boolean response, boolean scope, boolean &added_drive, boolean &added_resp);
#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM
        boolean ExecRLInfo();	    // response log info
        boolean ExecScopeInfo();    // analog waveform info
        virtual boolean Execute__vtl(); // top-level capture execution
#endif
    public:
#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM
        EVw_WFCProgress &GetProgressObj() ;
#endif
        //
        // These APIs are used by waveform capture and pattern debug tool, and some unit tests
        static void ClearResponseWaveforms();
        static void ClearScopeWaveforms();
        static EVW_WFC_Waveform *GetResponseWFByPgid(int pgid);
        static EVW_WFC_Waveform *GetScopeWFByPgid(int pgid);

    private:
	virtual void DebugDump__vtl(FILE *file = stderr, unsigned int indent = 0, const char* selector = NULL) const;

    public:
        EVW_WFCapture();
        EVW_WFCapture(const char *name);
        EVW_WFCapture(const EVW_WFCapture &);
        ~EVW_WFCapture();

	EVW_WFCapture &operator = (const EVW_WFCapture &);

        int GetID() const { return CaptureID; }
	void    InsertRow (int row);
	boolean DeleteRow (int row);
	int     NumRows () const;

	const EVw_WFCaptureRow *GetRow (int row) const;

	// Global GUI Interface
        void SetReferenceSegment(const char *value);
        const char *GetReferenceDomainName() const;
        int GetReferenceDataRatio() const;

        void SetReferenceSliceIndex(int sliceIndex);
        int GetReferenceSliceIndex() const;

        void SetStart(const char *value);
        Expr *GetStart() const;

        void SetStop(const char *value);
        Expr *GetStop() const;
	
        void SetResolution(const char *value);
        Expr *GetResolution() const;
        
	void SetVoltageSteps(const char *value);
        Expr *GetVoltageSteps() const;

        void SetOnContinuousFunctionCall(UTL_FunctionCall *functionCall);
        UTL_FunctionCall *GetOnContinuousFunctionCall() const;
        void ClearOnContinuousFunctionCall();
    
        void SetResultDatalog (EVW_WFDataLog *Dlog);
        EVW_WFDataLog *GetResultDatalog () const;

	// Row GUI Interface
	void SetPins (int row, const char *value);
	Expr *GetPins (int row) const;

	void SetResponseVOL (int row, const char *value);
	Expr *GetResponseVOL (int row) const;

	void SetResponseVOH (int row, const char *value);
	Expr *GetResponseVOH (int row) const;

	void SetScopeLowLevel (int row, const char *value);
	Expr *GetScopeLowLevel (int row) const;

	void SetScopeHighLevel (int row, const char *value);
	Expr *GetScopeHighLevel (int row) const;

	void SetRowEnable (int row, boolean value);
	boolean GetRowEnable (int row) const;

	void SetBusEnable (int row, boolean value);
	boolean GetBusEnable (int row) const;

	void SetDriveEnable (int row, boolean value);
	boolean GetDriveEnable (int row) const;

	void SetResponseEnable (int row, boolean value);
	boolean GetResponseEnable (int row) const;

	void SetScopeEnable (int row, boolean value);
	boolean GetScopeEnable (int row) const;

	void SetDriveRowSize (int row, int value);
	int GetDriveRowSize (int row) const;

	void SetResponseRowSize (int row, int value);
	int GetResponseRowSize (int row) const;

	void SetScopeRowSize (int row, int value);
	int GetScopeRowSize (int row) const;

	void SetMergeRows (int row, evW_Merge_Type value);
	evW_Merge_Type GetMergeRows (int row) const;

	unsigned32 GetRowDataWord (int row) const;

	boolean SaveResults(const char *file_name, const char *path = NULL);

			// support routines
        boolean IssueCapture();
	evW_exec_state_t GetCaptureState()	{ return ExecState; }

	void Advance (); // Advance the progress meter bar

        static void Halt(bool halt = true) { EV_CURTP->SetCaptureHalt (halt); }
        static bool HaltFlag() { return (EV_CURTP->GetCaptureHalt() || tr_sp->reset_flag != EVs_RUN_MODE); }
        void ResetCaptureState() { ExecState = EVW_READY_FOR_CAPTURE; } /* LTXtr06715, 5-9-97 VG */

        boolean AddPin (EV_Pgid new_pin, EV_Pgid ref_pin);

        EV_Pgid GetWFCapturePins(int slice = -1);
        EV_Pgid AddPartnerPins(EV_Pgid pgid);
        const vector<int> &GetRowPins(int row_index) const;
        int GetRowIndexForPin(int pinPgid);
        static int GetPartnerPgid (int pgid, bool &isPrimary);
        static int GetMuxPartnerPgid (int pgid, bool &isPrimary);
        static int GetDiffPartnerPgid (int pgid, bool &isPrimary);

        bool CheckRowParams (); // error checking on row parameters

        EVw_WFCaptureGlobalCache &GetCacheGlobal() { return CacheGlobal; }
        const EVw_WFCaptureGlobalCache &GetCacheGlobal() const { return CacheGlobal; }
        EVW_WFDataLog *GetLocDL() { return LocDL; }
};

