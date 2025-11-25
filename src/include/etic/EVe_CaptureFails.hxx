#ifndef __EVE_CAPTUREFAILS_HXX_
#define __EVE_CAPTUREFAILS_HXX_

/* 
   Copyright(C) LTX 2004 - ALL RIGHTS RESERVED
 
   Module:       EVe_CaptureFails.hxx
   Created:      May 3, 2004 by Mark Deome

   History:
*/

#include <etic/BaseEtic.hxx>
#include <etic/EVe_Utilities.hxx>
#include <Multisite.hxx>
#include <Pgid.hxx>
#include <pattern_exec.hxx>

#define EVe_CF_MAX_BUFF_SIZE	1024

#define EVe_BAD_SETUP		0x10000
#define EVe_SEARCH_ABORT	0x20000

struct EVe_CFailsCommBlock {
    int WPtr;
    int RPtr;
    unsigned32 Data[EVe_CF_MAX_BUFF_SIZE];
};

class EVe_CaptureFails : public EVe_BaseEtic {
    public:
	enum CaptureFailType {
	    Cycles,
	    Fails,
	    Selected
	};
	enum CFailStatus {
	    NoErrors,
	    SetupError = 0x1,

	    SetupNeeded = 0x100,
	    ExecThread = 0x200,			// VLSI
	    ExecPattern = 0x400 		// MSDI
	};
	enum CFailPacking {
	    ByPin,
	    ByCycle
	};
	enum CFailErrorCodes {
	    BadPattern = -4,
	    BadParam = -3,
	    BadThread = -2,
	    NoSLogsFound = -1,
	    MissingData = 0
	};

#if !TPA
	EVe_CaptureFails (CaptureFailType ftype);

	//int32 CaptureAllCycles(const EV_Pgid &pgid, EVe_TestPatternsStruct *exec_obj, EVe_MSDIPatternBurstStruct *mexec_obj,
	//			int32 numexecs, CFailPacking pack, int32 startcycle, int32 numcycles,
	//			ev_multi_int32 &nfails, ev_ArrayId *fdata, int *packword = NULL);
	//int32 CaptureFails(const EV_Pgid &pgid, EVe_TestPatternsStruct *exec_obj, EVe_MSDIPatternBurstStruct *mexec_obj,
	//			int32 numexecs, CFailPacking pack, int32 startcycle, int32 numcycles,
	//			ev_multi_int32 &nfails, ev_ArrayId *cycles, ev_ArrayId *fdata, int *packword = NULL);
	//int32 CaptureSelected(const EV_Pgid &pgid, EVe_TestPatternsStruct *exec_obj, EVe_MSDIPatternBurstStruct *mexec_obj,
	//			int32 numexecs, CFailPacking pack, int32 numcycles,
	//			ev_multi_int32 &nfails, ev_ArrayId *fdata, int *packword = NULL);
#endif /* !TPA */

	virtual void TriggerAfterHook() const;

    private:
	CaptureFailType FType;
	EV_Pgid Pgid;
	CFailPacking Pack;
	int32 StartCycle;
	int32 NumCycles;
	int32 NumExecs;
	int32 PackWord;
	ev_ArrayId *CycleData;
	ev_ArrayId *FData;
	ev_multi_int32 NFails;
				/* Internal variables, don't make these too big! */
	CFailStatus Stat;
	int32 NumPins;
	int32 ActExecs;
	volatile int32 LastWrite;
 	EVe_TestPatternsStruct ExecObj;
	ev_PackedSiteInfo Sites;
				/* Communication variables */
	volatile EVe_CFailsCommBlock Buff;		/* for getting results from TPA */

	ETIC_DECLARATIONS(EVe_CaptureFails);
#if defined(TPA)
	int32 ReportData(int site, VIntArray &fails, int nfails);
	int32 FilterData(int site, VIntArray &filter, VIntArray &fails, int nfails);
	int32 GenFilter(VIntArray &fails, int nfails, VIntArray &filter, int32 &offset, int32 total);
	void EntrySetup();
	void ExitSetup();
	boolean CollectFails();
    
#else
	void DoCyclesByPin();
	void DoCyclesByCycle();
	void DoFailsByEither();
	void DoSelectedByPin();
	void DoSelectedByCycle();
#endif
};

#if TPA

#else

int32 capture_all_cycles(const EV_Pgid &pgid, int32 thread, int32 numexecs,
                                EVe_CaptureFails::CFailPacking pack, int32 startcycle, int32 numcycles,
                                ev_multi_int32 &nfails, ev_ArrayId *fdata, int *packword = NULL);
int32 capture_all_cycles(const EV_Pgid &pgid, const char *pat, const char *label, int32 numexecs,
                                EVe_CaptureFails::CFailPacking pack, int32 startcycle, int32 numcycles,
                                ev_multi_int32 &nfails, ev_ArrayId *fdata, int *packword = NULL);
int32 capture_only_fails(const EV_Pgid &pgid, int32 thread, int32 numexecs,
                                EVe_CaptureFails::CFailPacking pack, int32 startcycle, int32 numcycles,
                                ev_multi_int32 &nfails, ev_ArrayId *cycles, ev_ArrayId *fdata, 
				int *packword = NULL);
int32 capture_only_fails(const EV_Pgid &pgid, const char *pat, const char *label, int32 numexecs,
                                EVe_CaptureFails::CFailPacking pack, int32 startcycle, int32 numcycles,
                                ev_multi_int32 &nfails, ev_ArrayId *cycles, ev_ArrayId *fdata, 
				int *packword = NULL);
int32 capture_selected_cycles(const EV_Pgid &pgid, int32 thread, int32 numexecs,
                                EVe_CaptureFails::CFailPacking pack, int32 numcycles,
                                ev_multi_int32 &nfails, ev_ArrayId *fdata,
				int *packword = NULL);
int32 capture_selected_cycles(const EV_Pgid &pgid, const char *pat, const char *label, int32 numexecs,
                                EVe_CaptureFails::CFailPacking pack, int32 numcycles,
                                ev_multi_int32 &nfails, ev_ArrayId *fdata,
				int *packword = NULL);

#endif /* !TPA */

#endif /* __EVE_CAPTUREFAILS_HXX_ */
