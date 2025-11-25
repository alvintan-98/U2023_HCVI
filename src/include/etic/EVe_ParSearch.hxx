#ifndef __EVE_PARSEARCH_HXX_
#define __EVE_PARSEARCH_HXX_

#include <etic/BaseEtic.hxx>
#include <etic/EVe_Utilities.hxx>
#include <Multisite.hxx>
#include <Pgid.hxx>

typedef void (*ev_SearchSetF)(int, int, int);
typedef boolean (*ev_SearchTestF)(int, int);

#define EVe_PAR_MAX_BUFF_SIZE	512

#define EVe_BAD_SETUP		0x10000
#define EVe_SEARCH_ABORT	0x20000

union EVe_PARComm {
   tr_float_t f;
   int32 i;
   unsigned32 u;
};

struct EVe_CommBlock {
    int WPtr;
    int RPtr;
    EVe_PARComm Data[EVe_PAR_MAX_BUFF_SIZE];
};

class EVe_ParSearch : public EVe_BaseEtic {
    public:
	enum PARStatus {
	    NoErrors,
	    SetupError = 0x1,

	    SetupNeeded = 0x100,
	    ParSearch = 0x200
	};

#if !TPA
	EVe_ParSearch (	const EV_Pgid &pgid,
				BaseSymbol *axis,
				tr_float_t *results,
				int max_results,
				double ref_time,
				int modulo,
				int &test_num);
#endif /* !TPA */

	virtual void TriggerAfterHook() const;

	int GetStatus () const;

    private:
				/* User container variables */
	EV_Pgid Pgid;
	tr_float_t *FResults;
	int MaxResults;
	int *TestNumber;
	int Modulo;
				/* Internal variables, don't make these too big! */
	PARStatus Stat;
	int SetupHandle;
	volatile int NumSetupRecs;
	int NumPins;
	int NumPoints;
	int ModeReg;
	int TPin;
	volatile int LastWrite;
				/* Communication variables */
	volatile EVe_CommBlock SBuff;		/* for sending setup to TPA */
	volatile EVe_CommBlock Buff;		/* for getting results from TPA */

	ETIC_DECLARATIONS(EVe_ParSearch);

#if defined(TPA)
	boolean ProcessSetup ();
	boolean ReadyTest ();
	void DoSearch ();

	boolean ExecPat ();   
#endif
	void SetStatus (int bits);
};

#if !TPA


#endif /* !TPA */

#endif /* __EVE_PARSEARCH_HXX_ */
