#ifndef __EVE_CALSUPPORT_HXX_
#define __EVE_CALSUPPORT_HXX_

#include <etic/BaseEtic.hxx>
#include <etic/EVe_Utilities.hxx>
#include <Multisite.hxx>
#include <Pgid.hxx>

typedef void (*ev_SearchSetF)(int, int, int);
typedef boolean (*ev_SearchTestF)(int, int);

#define EVe_CS_MAX_BUFF_SIZE	512

#define EVe_BAD_SETUP		0x10000
#define EVe_SEARCH_ABORT	0x20000

enum EVe_CalFunction {
    EVe_CalFPS,
    EVe_CalDrive,
    EVe_CalCompare,
    EVe_CalRTD
};

union EVe_CalComm {
   tr_float_t f;
   int32 i;
   unsigned32 u;
};

class EVe_CalSupport : public EVe_BaseEtic {
    public:
	enum CalStatus {
	    NoErrors,
	    SetupError = 0x1,

	    RetFloat = 0x100,
	    RetInt = 0x200,

	    BreakOn = 0x1000,
	    BreakFail = 0x2000,
	    DoDlog = 0x4000,

	    PerformBreak = 0x10000
	};
	EVe_CalSupport (	const EV_Pgid &pgid,
				EVe_CalFunction cal_function,
				int *results,
				int max_results);
	EVe_CalSupport (	const EV_Pgid &pgid,
				EVe_CalFunction cal_function,
				float *results,
				int max_results);

	virtual void TriggerAfterHook() const;
	int NumFailingPins ();
    
    private:
				/* User container variables */
	EV_Pgid Pgid;
	EVe_CalFunction CFunction;
	float *FResults;
	int *IResults;
	int MaxResults;
	int NumPinsFailed;
				/* Internal variables, don't make these too big! */
	int NumPins;
	CalStatus Stat;
	int ModeReg;
	int PassNum;
	int TPin;
				/* Communication variables */
	volatile int WPtr;
	volatile int RPtr;
	volatile int LastWrite;
	volatile EVe_CalComm Buff[EVe_CS_MAX_BUFF_SIZE];

	ETIC_DECLARATIONS(EVe_CalSupport);

#if defined(TPA)
	void ReadyTest ();
	void SetupFPS ();
	boolean DoFPSCal ();

	boolean ExecPat ();
	int BasicBinary (int Start, int End, int Reso, ev_SearchSetF, ev_SearchTestF);
	int BasicLinear (int Start, int End, int Reso, ev_SearchSetF, ev_SearchTestF);
	void Breakpoint ();
#endif
	void SetStatus (int bits);
};
#endif /* __EVE_CALSUPPORT_HXX_ */
