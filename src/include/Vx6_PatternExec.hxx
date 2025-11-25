#ifndef VX6_PATTERNEXEC_HXX
#define VX6_PATTERNEXEC_HXX
/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

        Module: Vx6_PatternExec.hxx

        Created: Ravi Kant 03-01-2004

        Purpose: Class definition for the tester specific pattern execution
                 data structure used on the Vx6 Fusion HF tester.

        Example:

        Performance:

        Bugs:

        Limitations & Side effects:

        Coding and Maintenance Information:

        History:

 ***************************************************************************/
#if !defined(TR_TYPEDEFS)
#endif
#if !defined(TESTER_STRUCT_H)
#include <tester_struct.h>
#endif
#if !defined(PATTERN_LOAD_H)
#include <pattern_load.h>
#endif
#if !defined(RTLS_BIT_CODES_H)
#endif
#if !defined(FAILINFODATABASE_HXX)
#include <FailInfoDatabase.hxx>
#endif
#if !defined (CCTSUPPORT_HXX)
#endif

#if defined(PHASE_EXEC_LIB) || defined(PHASE_EV_LIB) || defined(PHASE_EXEC_TOOLS) || defined(PHASE_EV_TOOLS)

#if !defined(STSUPPORT_HXX)
#endif

#if !defined(PATTERNEXEC_HXX)
#include <PatternExec.hxx>
#endif

struct AGenInstr { //generated instructions used by pattern sim
    char            instr[64];
    EV_PWTBase      *pwt_base;
    int             vec_loc;
    int		    local_offset;
    int32	    pattern_source_select_bit;
};

class EVP_Vx6_Exec_t;
class EVP_AG_load_t;
class MultiSegmentExecObject;

#endif


enum evE_AG_launch_type {
    EVE_NullLaunch	= 0x0,			/* basically a NOP - leave in zero position */

		/* Launch fields */
    EVE_AG_JSR		= 0x1,			/* Launch a CPM thread */
    EVE_AG_JSR_EF	= 0x2,			/* Launch a CPM thread - enable fails */
    EVE_AG_JSR_DF	= 0x3,			/* Launch a CPM thread - disable fails */
    EVE_AG_LDA		= 0x4,			/* Launch a DPM thread */
    EVE_AG_LDA_EF	= 0x5,			/* Launch a DPM thread - enable fails */
    EVE_AG_LDA_DF	= 0x6,			/* Launch a DPM thread - disable fails */
    EVE_AG_RET_JSR	= 0x7,			/* Used to simulate JSR from DPM */
    EVE_AG_LDA_SEAM	= 0x8,			/* Do LDA with SDP active */
    EVe_AG_LDA_EF_SEAM	= 0x9,			/* Do LDA, Enable Fails, SDP active */
    EVe_AG_LDA_DF_SEAM	= 0xA,			/* Do LDA, Disable Fails, SDP active */
    EVe_AG_EF_SEAM	= 0xB,			/* Enable Fails, SDP active */
    EVe_AG_DF_SEAM	= 0xC,			/* Disable Fails, SDP active */
    EVE_AG_JMP_TO_SELF	= 0xD,			/* Do JMP ., SWCDPM, SDP active */
    EVE_LAUNCH_MASK	= 0xF,

		/* Repeat fields */
    EVE_AG_RPT_EF 	= 0x10,			/* Background repeat - Enable Fails */
    EVE_AG_RPT_DF 	= 0x20,			/* Background repeat - Disable Fails */
    EVE_AG_RPT_ED 	= 0x30,			/* Background repeat with Enable fails to Disable Fails transition */
    EVE_AG_RPT_DE 	= 0x40,			/* Background repeat with Disable fails to Enable Fails transition */
    EVE_AG_RPT 		= 0x50,			/* Background repeat, no mode actions */
    EVE_AG_RPT_NA 	= 0x60,			/* Background repeat, no mode actions and no DPM step */
    EVE_AG_REPEAT_MASK	= 0xF0,

		/* End fields */
    EVE_AG_LDA_RET	= 0x100,		/* Return from DPM thread */
    EVE_AG_LDA_RET_EF	= 0x200,		/* Return from DPM - enable fails */
    EVE_AG_LDA_RET_DF	= 0x300,		/* Return from DPM - disable fails */
    EVE_AG_CPM_END	= 0x400,		/* End after return from CPM */
    EVE_AG_LDA_RET_END	= 0x500,		/* End after return frm DPM */
    EVE_AG_END_MASK	= 0xF00,

		/* Scan Autogen fields */
    EVE_AG_LC1_DPM        = 0x010000,
    EVE_AG_LC1_CPM        = 0x020000,
    EVE_AG_LC2_DPM        = 0x030000,
    EVE_AG_LC2_CPM        = 0x040000,
    EVE_AG_LC3_DPM        = 0x050000,
    EVE_AG_LC3_CPM        = 0x060000,
    EVE_AG_COND_NZC1      = 0x070000,
    EVE_AG_COND_NZC2      = 0x080000,
    EVE_AG_COND_NZC3      = 0x090000,
    EVE_AG_COND_NZC2_SCAN = 0x0A0000,
    EVE_AG_COND_NZC3_SCAN = 0x0B0000,
    EVE_AG_RPT_SCAN       = 0x0C0000,
    EVE_AG_SWCDPM         = 0x0D0000,
    EVE_AG_SDP_DPM        = 0x0E0000,
    EVE_AG_RET_SCAN       = 0x0F0000,
    EVE_AG_RET_CPM        = 0x100000,
    EVE_AG_CJMP_DC1_CPM   = 0x110000,
    EVE_AG_CJMP_DC1_DPM   = 0x120000,
    EVE_AG_CJMP_DC2_CPM   = 0x130000,
    EVE_AG_CJMP_DC2_DPM   = 0x140000,
    EVE_AG_CJMP_DC3_CPM   = 0x150000,
    EVE_AG_CJMP_DC3_DPM   = 0x160000,
    EVE_AG_JSR_DPM        = 0x170000,

    EVE_AG_SCANJMP_MASK   = 0x100000,
    EVE_AG_SCAN_MASK      = 0x1F0000,

    EVE_AG_MASK         = (EVE_LAUNCH_MASK | EVE_AG_REPEAT_MASK | EVE_AG_END_MASK | EVE_AG_SCAN_MASK),

                /* Sequence Table fields */
    EVE_SQ_CPM          = 0x1000,               /* CPM pattern                            	*/
    EVE_SQ_CPM_END      = 0x2000,               /* CPM pattern, last pattern in execution 	*/
    EVE_SQ_CPMK         = 0x3000,               /* CPM pattern, followed by a KAP pattern 	*/
    EVE_SQ_DPM          = 0x4000,               /* DPM pattern                            	*/
    EVE_SQ_DPM_END      = 0x5000,               /* DPM pattern, last pattern in execution 	*/
    EVE_SQ_KAP          = 0x6000,               /* KAP pattern                            	*/
    EVE_SQ_ILDA         = 0x7000,               /* ILDA pattern flag                      	*/
    EVE_SQ_PKAP		= 0x8000,		/* Protect KAP pattern (No END on next entry)	*/
    EVE_SQ_DPMOS        = 0x9000,               /* DPMOS pattern                            	*/
    EVE_SQ_DPMOS_END    = 0xA000,               /* DPMOS pattern, last pattern in execution 	*/
    EVE_SQ_MASK         = 0xF000,

    EVE_SQ_PATSEL_APG   = 0x000000,
    EVE_SQ_PATSEL_DSP   = 0x400000,
    EVE_SQ_PATSEL_DXS   = 0x800000,
    EVE_SQ_PATSEL_MASK  = 0xC00000
};


#if defined(PHASE_EXEC_LIB) || defined(PHASE_EV_LIB) || defined(PHASE_EXEC_TOOLS) || defined(PHASE_EV_TOOLS)

enum EVP_FailTracking_t {
    EVP_FailsEnabled,
    EVP_FailsDisabled,
    EVP_SetFailEnable,
    EVP_SetFailDisable
};



#endif

#define CURRENT_PID 0xFFFF  // Used to flag Pid for jmp and jsr in autogen patterns within current pattern
                             // Pid is filled in during TPA loading 


/* ***************************************************************************** */

// The following enum is used for boolean flags so we can add bits
// instead of ints to the program.
enum EVP_TS_ExecFlags_t {
    EVP_TS_NoAction 		= 0x0,
    EVP_TS_SequenceStartV       = 0x1,
    EVP_TS_SequenceStopV        = 0x2,
    EVP_TS_StopAddrV		= 0x4,
    EVP_TS_IFailAddrV		= 0x8,
    EVP_TS_TriggerAddrV		= 0x10,
    EVP_TS_StopCntV		= 0x20,
    EVP_TS_IFailCntV		= 0x40,
    EVP_TS_TriggerCntV		= 0x200,
    EVP_TS_ControlWordV		= 0x400,
    EVP_TS_MinDpmLaunchHWLimit	= 0x800,
    EVP_TS_MicroInst_LC		= 0x1000,
    EVP_TS_MicroInst_LCR	= 0x2000,
    EVP_TS_VXTriggerAddrV	= 0x4000,
    EVP_TS_VXTriggerCntV	= 0x8000,
    EVP_TS_NeedThreadPid	= 0x10000,
    EVP_TS_NeedRestartPidOffset = 0x20000,

    EVP_TS_HasKeepAlive		= 0x80000,

    EVP_TS_DVMMode		= 0x100000,
    EVP_TS_DVM2Mode		= 0x200000,
    EVP_TS_DVM3Mode		= 0x400000,
    EVP_TS_DVM4Mode		= 0x800000,
    EVP_TS_InAnyHFMMode		= (EVP_TS_DVM2Mode | EVP_TS_DVM3Mode | EVP_TS_DVM4Mode),
    EVP_TS_InAnyDVMMode		= (EVP_TS_DVMMode | EVP_TS_InAnyHFMMode),

    EVP_TS_IgnoreVxTrigger	= 0x1000000,	/* Used by CCTest to identify when default VxTrigger (coincident with end-of-pattern execution) is to be ignored */
    EVP_TS_HardwareMultisite    = 0x2000000	// Used by MSDI PatternBurst to identify HWMS execution
};

/* ***************************************************************************** */

// The following enum is used for boolean flags so we can add bits
// instead of ints to the program.
enum EVP_TS_BooleanBits_t {
    EVP_TS_ClearAll			= 0x0,
    EVP_TS_HasDspSendIncStrobes		= 0x1,	// true if any strobes also do increments in the thread
    EVP_TS_IsRefSegment			= 0x2
};

/* ***************************************************************************** */
/* Pattern execution services */

class EVe_TestPatternsResult;
//class EVe_MSDIPatternBurstStruct;

boolean ev_Vx6_PatExecExecute (	EVP_TS_ExecMode ExecMode, 	
				int DlogCount, 
			       	EVe_TestPatternsResult *, 
				evd_ChangeContext Cxt = EVD_CONTEXT_VLSI,
				unsigned32 IFail = 0, 
				tr_float_t retention = TR_NO_FLOAT, 
				EVe_ExecPhase Phase = EVe_EXEC_ALL_PHASES);
//boolean ev_Vx6_PatExecWait    (	EVP_TS_ExecMode ExecMode,
//				int DlogCount,
//			       	EVe_TestPatternsResult *,
//				EVe_ExecPhase Phase,
//				EVe_MSDIPatternBurstStruct* exec_obj);
void ev_PatExec_Finish ();


/* ***************************************************************************** */


class EVP_Vx6_Exec_t {
    private:
    	ev_pattern_label_t      SequenceStart;
    	ev_pattern_label_t      SequenceStop;
    	ev_pattern_label_t	StopInfo;
    	ev_pattern_label_t	IFailInfo;
    	ev_pattern_label_t	TriggerInfo;
    	ev_pattern_label_t	VXTriggerInfo;

    	int			ControlWord;
    	EVP_TS_ExecFlags_t	ValidFlags;
    	EVP_TS_BooleanBits_t	BooleanBits;
	int32			DSPPins;
	int32			DSPStrobePins;

        int32                   DspSend3GLPins; //note: new 3GL+ dsp send pins

	int			ThreadReloadId;
        int                     ABDiv_Value;

// 	boolean                 InStopOnFailMode;

    public:
    	EVP_Vx6_Exec_t ();
	~EVP_Vx6_Exec_t ();

	boolean Valid ();
	ev_pattern_label_t *GetSequenceStart ();
	ev_pattern_label_t *GetSequenceStop ();
	ev_pattern_label_t *GetStopInfo ();
	ev_pattern_label_t *GetFailInfo ();
	ev_pattern_label_t *GetTriggerInfo ();
	ev_pattern_label_t *GetVXTriggerInfo ();
  	int *GetControlWord ();
	void SetStatus (EVP_TS_ExecFlags_t bits);
	void ResetStatus (EVP_TS_ExecFlags_t bits);
	EVP_TS_ExecFlags_t GetStatus () const;
	void SetExecMode (EVP_ExecutionMode mode);
    	void SetBooleanBits (EVP_TS_BooleanBits_t bits);
    	void ResetBooleanBits (EVP_TS_BooleanBits_t bits);
    	EVP_TS_BooleanBits_t GetBooleanBits () const;

	void SetDSPPins (int pins, int strobe_pins);
	void SetDspSend3GLPins ( int pins );
	int  GetDspSend3GLPins ( void ) const;
	void SetHasDspSendStrIncr ( boolean incr );
	boolean  HasDspSendStrIncr ( void ) const;
    	void SetIsReferenceSegment ( boolean ref );
    	boolean IsReferenceSegment( void ) const;

        void SetABDivValue(int value);
        int GetABDivValue() const;
	void SetThreadReloadId (int threadId);
	int GetThreadReloadId () const;
// 	boolean StopOnFail () const;
// 	void StopOnFail (boolean stoponfail);
        void DebugDump (FILE* file = stdout, int indent = 1);

#if defined(TPA)
	boolean ExecPrep (int32 VSegmentId);
        /* Execute supports pattern execution in "Non Fail Only Mode" i.e. normal pattern logging mode */
	static boolean ExecuteNFOM (EVP_TS_ExecMode ExecMode, ev_RTLS_patt_control DatalogMode, EVe_TestPatternsResult *, unsigned32 IFail = 0, tr_float_t data_retention_time = TR_NO_FLOAT);
        /* ExecuteFOM supports pattern execution in "Fail Only Mode" */
	static boolean ExecuteFOM (EVP_TS_ExecMode ExecMode, EVe_TestPatternsResult *, boolean normal_mode = FALSE, tr_float_t data_retention_time = TR_NO_FLOAT);
	// New Execute method and its support methods
	/* Static data members of the class used by TSExecute */
	static ev_PackedSiteInfo EntryActiveSites;
	static ev_PackedSiteInfo DisabledSites;
	static ev_PackedSiteInfo DatalogSites;
	int32 GetPMDGSetting () const;
private:
	void ExecuteFOM_SDSS ();
#endif
};





/* Number of bytes * 8 bits per byte */
const int32 NumberOfBitsPerUnsigned32 = sizeof (unsigned32) * 8;

class PSeqBoardsPerSiteSegment {
private:
    int32		PSeqId;
    ev_SiteNumber	Site;
    int32		VSegmentId;
    int32		NumBoardsUsed;
    unsigned32		BoardsData[MAX_CPM_BOARDS / NumberOfBitsPerUnsigned32];
    unsigned32		DproBoards[MAX_CPM_BOARDS / NumberOfBitsPerUnsigned32];
    unsigned32		Fails16Mask[MAX_CPM_BOARDS];
    unsigned32		Fails8_00_07Mask[MAX_CPM_BOARDS];
    unsigned32		Fails8_08_15Mask[MAX_CPM_BOARDS];

    // Copy constructor (Not implemented)
    PSeqBoardsPerSiteSegment (const PSeqBoardsPerSiteSegment &other);
public:
    PSeqBoardsPerSiteSegment ();	// Default constructor
    PSeqBoardsPerSiteSegment &operator= (const PSeqBoardsPerSiteSegment & other);	// Assignment operator
    int32 GetPSeqId () const;
    ev_SiteNumber GetSiteNumber () const;
    int32 GetVSegmentId () const;
    boolean IsBoardUsed (int32 board_index) const;
    boolean IsBoardDpro (int32 board_index) const;
    unsigned32 GetFails16Mask (int32 board_index) const;
    unsigned32 GetFails8Mask (int32 board_index, int32 TCh) const;
    int32 NextUsedNonDproBd (int32 start_board_index = -1) const;
    void Init (int32 pseq_id, ev_SiteNumber site, int32 vseg_id);
    boolean SetBoardUsed (int32 board_index, unsigned32 f16_mask, unsigned32 f8_00_07mask, unsigned32 f8_08_15mask);
    boolean SetBoardUsedForTCh (int32 tch_index);
#if defined(TPA)
    void CheckCompletion (int32 pgid);
#endif
    void DebugDump (FILE *fp = stdout, int32 indent = 0) const;
};

#define EV_MAX_VSEGMENTS_PER_THREAD ev_MaxSegment

#if defined(TPA)

#ifndef VFLATARRAY_HXX
#endif

class ExecSetupPerSegments {
private:
    int32 NumVSegments;
    EVP_ExecutionMode ExecMode;
    int32 VSegmentIds[EV_MAX_VSEGMENTS_PER_THREAD];
    VFlatArray *ExecSetups[EV_MAX_VSEGMENTS_PER_THREAD];

    int32 FindIndexForVSegment (int32 vsegment) const;
    int32 AddVSegmentId (int32 vsegment);
public:
    ExecSetupPerSegments (EVP_ExecutionMode exec_mode);
    ~ExecSetupPerSegments ();
    VFlatArray *GetExecSetupForVSegment (int32 vsegment, boolean lCreateIfNotAvailable = FALSE) const;
    void Zap ();
    void ZapIndex (int32 index);
    void DebugDump (FILE *fp = stdout, int32 indent = 1) const;
};

#endif

class MultiSegmentExecObject {
private:
    int32		ThreadReloadId;
    int32		ExecRowNr;
    int32		DSPPins[EV_MAX_VSEGMENTS_PER_THREAD];
    int32		DSPStrobePins[EV_MAX_VSEGMENTS_PER_THREAD];
    
    int32		DspSend3GLPins[EV_MAX_VSEGMENTS_PER_THREAD];	//note: new 3GL+ dsp send pins
    
    int32		ABDiv_Value;
    EVP_TS_ExecFlags_t	ValidFlags;
    EVP_TS_BooleanBits_t BooleanBits[EV_MAX_VSEGMENTS_PER_THREAD];
    int32		SOC[EV_MAX_VSEGMENTS_PER_THREAD];
    int32		IFC[EV_MAX_VSEGMENTS_PER_THREAD];
    int32		VXTOC[EV_MAX_VSEGMENTS_PER_THREAD];
    int32               ScanLoadId;
    int                 MaxFails;

public:
    MultiSegmentExecObject ();
    ~MultiSegmentExecObject ();
    boolean Valid () const;
    void SetStatus (EVP_TS_ExecFlags_t bits);
    void ResetStatus (EVP_TS_ExecFlags_t bits);
    EVP_TS_ExecFlags_t GetStatus () const;
    void SetBooleanBits (int32 index, EVP_TS_BooleanBits_t bits);
    void ResetBooleanBits (int32 index, EVP_TS_BooleanBits_t bits);
    EVP_TS_BooleanBits_t GetBooleanBits (int32 index) const;

    void SetDSPPins (int32 index, int32 pins, int32 strobe_pins);
    void SetDspSend3GLPins (int32 index, int32 pins);
    int  GetDspSend3GLPins (int32 index) const;
    void SetHasDspSendStrIncr (int32 index, boolean incr);
    boolean  HasDspSendStrIncr (int32 index) const;
    void SetIsReferenceSegment (int32 index, boolean ref);
    boolean IsReferenceSegment (int32 index) const;

    void SetABDivValue (int32 value);
    int32 GetABDivValue () const;
    void SetThreadReloadId (int32 threadId);
    int32 GetThreadReloadId () const;
    void SetExecRowNr (int32 exec_row);
    int32 GetExecRowNr () const;
    void SetSOC (int32 index, int32 value);
    void SetIFC (int32 index, int32 value);
    void SetVXTOC (int32 index, int32 value);
    int32 GetSOC (int32 index) const;
    int32 GetIFC (int32 index) const;
    int32 GetVXTOC (int32 index) const;
    void DebugDump (FILE* file = stdout, int indent = 1) const;

    int32 GetScanLoadId() const;
    void  SetScanLoadId(int scanloadid);
    boolean ScanLoadIdValid() const;

    int  GetMaxFails() const;
    void SetMaxFails(int maxFails);

    // New Execute method and its support methods
#if defined(TPA)
    boolean ExecPrep () const;
    void StuffAdjustedExec (int vseg_id, int index, EVP_Vx6_Exec_t &) const;
    /* Execute supports pattern execution in "Non Fail Only Mode" i.e. normal pattern logging mode */
    static boolean ExecuteNFOM (EVP_TS_ExecMode ExecMode, ev_RTLS_patt_control DatalogMode, EVe_TestPatternsResult *, unsigned32 IFail = 0, tr_float_t data_retention_time = TR_NO_FLOAT);
    /* ExecuteFOM supports pattern execution in "Fail Only Mode" */
    static boolean ExecuteFOM (EVP_TS_ExecMode ExecMode, EVe_TestPatternsResult *, boolean normal_mode = FALSE, tr_float_t data_retention_time = TR_NO_FLOAT);
#endif
};

/* Do not add any local members to this class. It is a tester
specific version of the ev_pattern_exec_comm_struct class just
to contain the methods. There is an assert in GetComm () that
will fire if the size of Vx6_pat_exec_comm_struct is different
than the size of ev_pattern_exec_comm_struct. */

struct Vx6_pat_exec_comm_struct : ev_pattern_exec_comm_struct {


    #if defined(TPA)
    void SetFacbResetTime (double early_reset_time);

#else
    void ClientLoop (int mode, int trigflag, int pat_mode, int num_fails, const EVe_TestPatternsResult &res, const char *LogMsg);
#if defined(PHASE_EXEC_LIB)
    int ComputeLogs (int NSegs, int DatalogCount, boolean FailOnly, VIntArray &SegList, VIntArray &NumFails, 
			VInt2dArray &FailCounts, VInt2dArray &FailC, VInt2dArray& Addrs, int site);
    boolean DoDataLog (VIntArray &DLCounts, VirtVPtr2dArray &DLogs, const EVe_TestPatternsResult &res, const char *LogMsg);
    EV_PatsDlog *GenHeader (int site, VIntArray &segs, VIntArray &counts, VIntArray& Addrs, int num, const char *LogMsg); 


    boolean AddFails (EV_PatsDlog *dlog, int site, VIntArray &segs, VIntArray &counts, int nsegs, 
		      const EVe_TestPatternsResult *res, VIntArray &cache, VIntArray& Addrs);

    boolean AddPasses (EV_PatsDlog *dlog, int site, VIntArray &segs, VIntArray &counts, VIntArray &fails,
					int nsegs, const EVe_TestPatternsResult *res);



    boolean Finish (boolean DoReset = FALSE);
    void SetFacbResetTime (double early_reset_time);
#endif			/* #if defined(PHASE_EXEC_LIB) */
#endif			/* #else .. #if defined(TPA) */
    static Vx6_pat_exec_comm_struct &GetComm ();
};

inline void EVP_Vx6_Exec_t::
SetDSPPins (int pins, int strobes)
{ 
    DSPPins = pins; 
    DSPStrobePins = strobes; 
}

inline void EVP_Vx6_Exec_t::
SetDspSend3GLPins ( int pins )
{ 
    DspSend3GLPins = pins; 
}

inline int EVP_Vx6_Exec_t::
GetDspSend3GLPins( void ) const
{
    return DspSend3GLPins;
}

#if defined(TPA)
void EVP_RestoreCPMVector ();
void EVP_BackupCPMVector (int addr);
int EVP_GetBackupVector ();

#elif defined(PHASE_EXEC_LIB) || defined(PHASE_EV_LIB) || defined(PHASE_EXEC_TOOLS) || defined(PHASE_EV_TOOLS)

int EVP_LocateAGen(int loc, EVP_AG_load_t *aGen_array, int NumAGSetups);

#endif

#define EVP_EDSB		(sizeof (EVP_Vx6_Exec_t))
#define EVP_EDSW		(sizeof (EVP_Vx6_Exec_t) / sizeof (int))
#endif /* if !defined(VX6_PATTERNEXEC_HXX) */
