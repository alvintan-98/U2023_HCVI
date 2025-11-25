
#if !defined(pattern_exec_hxx)
#define pattern_exec_hxx

#define EVe_A_CYCLE 0
#define EVe_B_CYCLE 1
#define EVe_NO_SCAN -1
#define EVe_INVALID_SCAN_BIT  0x40000 /* needs to match define in STDFV4_formatter_classes.cxx */

#include <Vx6_PatternExec.hxx>
#define EVP_ExecType    	EVP_Vx6_Exec_t
#define EVP_X2ExecType		EVP_Vx6_Exec_t

#if !defined(MULTI_INT_HXX)
#endif

#if defined(TPA)
#include <string.h>
#endif

#if !defined(UTL_COMMON_PAT_EXEC_H)
#include <UTL_CommonPatExec.h>
#endif

// struct EVe_TPResultInfo moved to UTL_CommonPatExec.h

// typedef struct MultiSegmentResultRecord moved to UTL_CommonPatExec.h

// hardwareTool needs this to get resutls back to the tool.
enum ev_ExecStatusPolicy {
    ev_SingleSiteUsage,		/* Exec was resolved, single site info */
    ev_MultiSiteUsage,		/* Exec was resolved, multisite info */
    ev_SerializeSites,		/* Unable to resolve due to conflicting site info */
    ev_ErrorCondition		/* Hardware or software error condition */
};

// enum ev_PattSysStatus moved to UTL_CommonPatExec.h

struct ev_ExecInfoData {
    unsigned16 Site;
    unsigned16 ExecMode;
    unsigned32 SeqId;
    unsigned32 VSeg;
    int32 TSFSReg; 		/* global TSFS */
    ev_SiteMaskT SiteFails;	/* global Fail status */

    unsigned int EStatus	: 8;	/* pass / fail status */
    unsigned32 FailWord	: 8;	/* ev_RTLS_func_fail_type enum value */
    signed int Bd	: 16;	/* reference board */
    int32 CpmAddr;		/* CPM address at stop */
    int32 DpmAddr;		/* DPM address at stop */
    unsigned32 Count;		/* Count at stop */

     void Init (EVP_ExecutionMode mode, int site, int vseg, int pseq)	{ ExecMode = mode; Site = site; VSeg = vseg; SeqId = pseq; EStatus = 0; FailWord = 0; Bd = 0; };
};

enum EVp_TrigSource {
    EVp_TrigNotSet,
    EVp_TrigCPM,
    EVp_TrigDPM,
    EVp_TrigInvalid
};

union EVp_VxTrigSetup {
    struct {
	uint32_t        SignBit  :  1;  // leave unset
	EVp_TrigSource  Source   :  2;
	uint32_t        Pid      : 16;
	uint32_t        Offset   : 13;
    } CPM;
    struct {
	uint32_t        Signbit  :  1;  // leave unset
	EVp_TrigSource  Source   :  2;
	uint32_t        Address  : 29;
    } DPM;
    uint32_t Word;
};

#if defined(TPA)
boolean HasECPSHighTemperatureError (ev_multi_int32 &fail_word);
boolean DelayForECPSHighTemperature ();
void ev_ExecutePatterns (unsigned32 pmdg_value, unsigned32 tssof_value, unsigned tssmode_value);
boolean ev_ResolveBusyLoop ();
unsigned32 ev_CollectFails (ev_ExecInfoData &Info, int32 NFails, const VIntArray &Pins,
			VIntArray &Counts, VIntArray &fails, boolean &Done);
// ev_PattSysStatus ev_CheckToStopPattern (bool lCheckHWMSCxt = false) moved to UTL_CommonPatExec.h



#endif		/* #if defined(TPA) */


// struct EVe_TestPatternsResult moved to UTL_CommonPatExec.h

class EVe_TestPatternsStruct {
private:
    EVP_TS_ExecMode		ExecMode;
    int32			SSid;
//    MultiSegmentExecObject	MSExecObj;
    boolean			Results[ev_MaxSite + 1];
    boolean			ForceFail;
    boolean			InX2Mode;
 
public:
    EVe_TestPatternsStruct ();
    ~EVe_TestPatternsStruct () {}
 
    void SetExecMode (EVP_TS_ExecMode exec_mode) 
	{ 
		ExecMode = exec_mode; 
	}
//     void SetExecObj (const EVP_ExecType &exec_obj) 
// 	{ 
// 		(void) memcpy (u.TpaPatExecObj, 
// 			(char*) &exec_obj, sizeof (EVP_ExecType)); 
// 	}
    void SetSSid (int32 ssid) 
	{ 
		SSid = ssid; 
	}
    void ForcePatternFail() 
	{ 
		ForceFail = TRUE; 
	}
    void X2Mode (boolean x2mode) 
	{ 
		InX2Mode = x2mode; 
	}

    boolean *GetResults() 
	{ 
		return Results; 
	}
    const boolean *GetResults() const
	{
	 	return Results;
	}
    void ResetResults(const ev_PackedSiteInfo&, int &num_active_sites);
    
    EVP_TS_ExecMode GetExecMode () const 
	{ 	
		return ExecMode; 
	} 
    //MultiSegmentExecObject &GetMSExecObj ()
    //    {
    //    	return MSExecObj;
    //    }
    EVP_TS_ExecFlags_t GetExecStatus () const
        {
//	        return MSExecObj.GetStatus ();
                return EVP_TS_ExecFlags_t(0);
	}   
    int32 GetSSid () const 
	{ 
		return SSid; 
	}
    boolean ForcedFail() 
	{ 
		return ForceFail; 
	}
    boolean X2Mode () const 
	{ 
		return InX2Mode; 
	}

    boolean Valid ()
	{
//		return GetMSExecObj ().Valid ();
            return FALSE;
	}


 

#if defined(TPA)
    boolean TSPatternExecExecute (EVP_TS_ExecMode PatExecMode, int DLogCount, EVe_TestPatternsResult *Result, unsigned32 IFail = 0, tr_float_t data_retention_time = TR_NO_FLOAT, EVe_ExecPhase Phase = EVe_EXEC_ALL_PHASES) const
    {
        return FALSE;
        //	return ev_Vx6_PatExecExecute (PatExecMode, DLogCount, Result, EVD_CONTEXT_VLSI, IFail, data_retention_time, Phase);
    }
    static void FinishTSExecute ()	{ ev_PatExec_Finish (); };   
    boolean ExecPrep ()
	{
//		return GetMSExecObj ().ExecPrep ();
            return FALSE;
	}
    boolean ExecuteNFOM (EVP_TS_ExecMode PatExecMode, ev_RTLS_patt_control DatalogMode, EVe_TestPatternsResult *Result, unsigned32 IFail = 0, tr_float_t data_retention_time = TR_NO_FLOAT, EVe_ExecPhase phase = EVe_EXEC_ALL_PHASES)
	{
		MultiSegmentExecObject::ExecuteNFOM (PatExecMode, DatalogMode, Result, IFail, data_retention_time);
		return InX2Mode ?
		    EVP_X2ExecType::ExecuteNFOM (PatExecMode, DatalogMode, Result, IFail, data_retention_time) : 
		    EVP_ExecType::ExecuteNFOM (PatExecMode, DatalogMode, Result, IFail, data_retention_time);
	}
    boolean ExecuteFOM (EVP_TS_ExecMode PatExecMode, EVe_TestPatternsResult *Result, boolean normal_mode = FALSE, tr_float_t data_retention_time = TR_NO_FLOAT, EVe_ExecPhase phase = EVe_EXEC_ALL_PHASES)
	{
		MultiSegmentExecObject::ExecuteFOM (PatExecMode, Result, normal_mode, data_retention_time);
		// For VX4, use normal_mode to tell ExecuteFOM () whether its SVM or DVM
		// as EVP_X2ExecType and EVP_ExecType are same
		normal_mode = InX2Mode ? FALSE : TRUE;
		return InX2Mode ?
		    EVP_X2ExecType::ExecuteFOM (PatExecMode, Result, normal_mode, data_retention_time) : 
		    EVP_ExecType::ExecuteFOM (PatExecMode, Result, normal_mode, data_retention_time);
	}
#endif
};

#if defined(PHASE_EXEC_LIB) || defined(PHASE_EV_LIB) || defined(PHASE_EXEC_TOOLS) || defined(PHASE_EV_TOOLS)
inline void ev_FuncDatalogService (int mode, int trigflag, int pat_mode, int num_fails, const EVe_TestPatternsResult &res, const
char *LogMsg)
{
    Vx6_pat_exec_comm_struct::GetComm().ClientLoop (mode, trigflag, pat_mode, num_fails, res, LogMsg);
}

inline void ev_ResetDatalogTransaction ()
{
    Vx6_pat_exec_comm_struct::GetComm().ResetDLTransaction();
}

#endif

#endif
