#ifndef __EVE_PARAMSEARCH_HXX_
#define __EVE_PARAMSEARCH_HXX_

/* 
   Copyright(C) LTX 2004 - ALL RIGHTS RESERVED
 
   Module:       EVe_ParamSearch.hxx
   Created:      March 11, 2004 by Mark Deome

   History:
*/

#include <etic/BaseEtic.hxx>
#include <etic/EVe_Utilities.hxx>
#include <pattern_exec.hxx>

class ev_multi_evc_ArrayId;

#define EVe_PAR_MAX_BUFF_SIZE	512

#define EVe_BAD_SETUP		0x10000
#define EVe_SEARCH_ABORT	0x20000
#define EVe_COUNT_BUFF_SIZE	256

union EVe_ParamComm {
   tr_float_t f;
   int32 i;
   unsigned32 u;
};

struct EVe_ParamCommBlock {
    int WPtr;
    int RPtr;
    EVe_ParamComm Data[EVe_PAR_MAX_BUFF_SIZE];
};

struct evP_TargetCount {
    boolean notrip      : 1;		/* identifies a search no transition found condition for the pin */
    boolean _negate     : 1;		/* identifies a fail to pass search condition */
    boolean done        : 1;		/* identifies the pin has converged */
    boolean lp_valid    : 1;		/* identifies last_pass value has bee recorded */
    unsigned int Count  : 28;		/* target transition count */
};

struct evP_SearchData {
    double start;
    double stop;
    double reso;
    int32 *fail_notrip;
    int32 *tpins;
    int32 npins;
    double *last_pass;
    evP_TargetCount *target;
    unsigned32 *counts;
};

enum ParamSearchAlg {
  Binary,
  Linear,
  BinLin,
  LinLin,
  LinPassToFail,
  LinFailToPass
};

class EVe_ParamSearch : public EVe_BaseEtic {
    public:
	enum ParamSearchType {
	    Setup,
	    Step,
	    Restore,
	    Search
	};
	enum ParamStatus {
	    NoErrors,
	    SetupError = 0x1,

	    SetupNeeded = 0x100,
	    ExecThread = 0x200,
	    ReadyRestore = 0x400,
	    PinSearchVals = 0x800,
	    ExecPattern = 0x1000,

	    PCheckErr = 0x10000,
	    HWIssue = 0x20000,
	    NoTrip = 0x40000
	};
	enum ParamErrorCodes {
	    NoError = 0,
	    BadParam = 1,
	    BadThread = 2,
	    BadPins = 3,
	    ParamCheckError = 4,
	    HardwareFault = 5,
	    NoTransition = 6,
	    InvalidSetup = 7,
	    BadPattern = 8
	};

#if !TPA
	EVe_ParamSearch (ParamSearchType stype);
        //
	//int ExecSetup(EVe_TestPatternsStruct *exec_obj, EVe_MSDIPatternBurstStruct *mexec_obj, const char *param,
	//				const EV_Pgid &pgid, double start, double stop, boolean ready_restore);
	//int ExecStep(EVe_TestPatternsStruct *exec_obj, EVe_MSDIPatternBurstStruct *mexec_obj,
	//				const ev_ArrayId *vals, ev_ArrayId *results);
	//int ExecRestore();
	//int ExecSearch(EVe_TestPatternsStruct *exec_obj, EVe_MSDIPatternBurstStruct *mexec_obj,
	//				const EV_Pgid &pins, BaseSymbol *axis, ParamSearchAlg alg,
	//				ev_multi_float &res, ev_multi_float &res2, ev_ArrayId *pin_results);
#endif /* !TPA */

	virtual void TriggerAfterHook() const;

    private:
	ParamSearchType SType;
	EV_Pgid Pgid;
	const ev_ArrayId *SendArr;
	ev_ArrayId *ReturnArr;
	ev_multi_float LastAllPass;
	ev_multi_float LastPass;
				/* Internal variables, don't make these too big! */
	ParamStatus Stat;
	int32 SetupHandle;
	volatile int NumSetupRecs;
	int32 NumPins;
	double StartValue;
	double StopValue;
	double ResoValue;
	ParamSearchAlg SearchAlg;
	volatile int32 LastWrite;
 	EVe_TestPatternsStruct ExecObj;
//	EVe_MSDIPatternBurstStruct MExecObj;
	ev_PackedSiteInfo Sites;
				/* Communication variables */
	volatile EVe_ParamCommBlock SBuff;		/* for sending setup to TPA */
	volatile EVe_ParamCommBlock Buff;		/* for getting results from TPA */

	ETIC_DECLARATIONS(EVe_ParamSearch);

#if defined(TPA)
	boolean ProcessSetup ();
	void DoSetup ();
	void DoStep ();
	void DoRestore ();
	void DoSearch ();
	boolean DoBSearch (evP_SearchData &SD);
	boolean DoLSearch (evP_SearchData &SD);
	boolean DoBLSearch (evP_SearchData &SD);
	boolean DoLLSearch (evP_SearchData &SD);
	boolean DoPFSearch (evP_SearchData &SD);
	boolean DoFPSearch (evP_SearchData &SD);
#else
	boolean ProcessSetup();
	void DoSetupData();
	void DoStepData();
	void DoSearchData();
#endif
	void SetStatus (int bits);
};

#if TPA

/* The following class is used to cache the setup and allow it to be accessed
   quickly for re-execution. It represents the timing setups found under the
   parameter in integer form. There is a transform for each pin on how to
   manipulate the data based on base period and value. */

struct ev_PS_PinRec {
    unsigned int Site	: 4;		/* what site is this part of */
    unsigned int Chan   : 14;		/* what digital channel number */
    unsigned int Pin    : 14;		/* what enVision pin number */
};

struct ev_PS_ChanRec {
    boolean Active	: 1;		/* Is this channel active for the search */
    unsigned int Rule   : 3;		/* Which search rule is in effect */
    unsigned int POrder : 14;		/* Pin index into the Activated pin group */
    unsigned int PinRec : 14;		/* lookup back into PinRec array */
};

class ev_ParamSearchData {
    public:
        ev_ParamSearchData (int handle);
        ~ev_ParamSearchData ();

        void CheckBasePer (boolean DoUpdate = TRUE);	/* check to see if BasePeriod has changed */

        int *GetStartCar (int size = -1);
        int *GetStopCar (int size = -1);
	void CompileSearch(double start, double stop);

        void SetPins (int pgid);
	void ActivatePins (int pgid);

        void InitSearch (int pgid, double val);	/* ready search for execution */
	boolean ExecCurrentSetup ();	/* execute setup, run test, and collect fails */

	double *GetCurrentVals ();
	int32 *GetFailCounts ();
	const int32 *GetActivePins(int &num_pins) const;

	double GetHWRes() const;

    ev_PS_PinRec *GetPinRecs () const;
    ev_PS_ChanRec *GetChanRecs () const;

    int GetLargestChan () const;

	void SaveSetup(VIntArray &storage) const;
	void RestoreSetup(const VIntArray &storage) const;

        void CallBack (int reg, int inst, int data);
    private:
        int32 Handle;
        int32 BasePer;                  /* base period at last setting */
        VIntArray StartCar;             /* ev_Car for starting condition */
        VIntArray StopCar;              /* ev_Car for ending condition */
        VIntArray PinRecs;              /* array of pin information to search */
	VIntArray ActivePins;		/* array of pins active for this search */
        int32 NumPinRecs;
        int32 LargestChan;
	int32 NumActivePins;
                        /* First level, info sorted by tester channel */
        VIntArray ChanRecs;		/* Channel specific information */
        VIntArray MaxFailCounts;	/* maximum fail count this search */
        VIntArray FailCounts;           /* fail counts per channel, or pass fail on VX250 & VX500 */
	VDoubleArray Current;		/* current values per channel */

                        /* Second level, info that needs to be updated in tester */
        int NumRecs;
        VIntArray Info;                 /* tester pin and register to update */
        VIntArray Start;                /* register setting for start condition times 16 */
        VIntArray Stop;                 /* register setting for stop condition times 16 */

	double StartRef;		/* reference start value */
	double StopRef;			/* reference stop value */
	double HWReso;			/* resolution of hardware based in ref values */

        int CurrentIndex;
        int PassNum;

        void SetupFrame ();             /* figure out size of register list and allocate all */
        void UpdateStart ();            /* update the starting point */
        void UpdateStop ();             /* update the ending point */

        ev_ParamSearchData ();
        ev_ParamSearchData (const ev_ParamSearchData &);
        ev_ParamSearchData &operator = (const ev_ParamSearchData &);
};

class ev_ParamSearchArray : public VIntArray {
    public:
        ev_ParamSearchArray ();
        ~ev_ParamSearchArray ();

        ev_ParamSearchData &operator[] (int ii);
        ev_ParamSearchData **GetArray () const;

        void Zap ();
    private:
        ev_ParamSearchArray (const ev_ParamSearchArray &);
        ev_ParamSearchArray &operator = (const ev_ParamSearchArray &);
};

#else

int32 param_search_exec_setup(const char *pname, int32 thr_id, const EV_Pgid &pgid,
                                double start, double stop, boolean ready_restore);
int32 param_search_exec_setup(const char *pname, const char* pat_str, const char* pat_label, 
				const EV_Pgid &pgid, double start, double stop, boolean ready_restore);

int32 param_search_exec_step(int32 thr_id, ev_multi_evc_ArrayId &vals, ev_multi_evc_ArrayId &results);
int32 param_search_exec_step(int32 thr_id, ev_ArrayId &vals, ev_ArrayId &results);
int32 param_search_exec_step(const char* pat_str, const char* pat_label, ev_multi_evc_ArrayId &vals, ev_multi_evc_ArrayId &results);
int32 param_search_exec_step(const char* pat_str, const char* pat_label, ev_ArrayId &vals, ev_ArrayId &results);

int32 param_search_restore();

int32 param_search_exec_search(const EV_Pgid &pgid, BaseSymbol *axis, int thr_id, ParamSearchAlg alg,
                                ev_multi_float &all_pass, ev_multi_float &last_pass, 
				ev_multi_evc_ArrayId *pin_results);
int32 param_search_exec_search(const EV_Pgid &pgid, BaseSymbol *axis, const char* pat_str, const char* pat_label, 
				ParamSearchAlg alg, ev_multi_float &all_pass, ev_multi_float &last_pass, 
				ev_multi_evc_ArrayId *pin_results);

#endif /* !TPA */

#endif /* __EVE_PARAMSEARCH_HXX_ */
