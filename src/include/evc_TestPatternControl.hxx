
#ifndef EVC_TESTPATCONTROL_HXX
#define EVC_TESTPATCONTROL_HXX

#include <Pgid.hxx>
#include <RunTimeData.hxx>

class evc_TestPatternControl {
    public:
	evc_TestPatternControl (int thread_index, boolean support_dlog = TRUE);
	evc_TestPatternControl (const evc_TestPatternControl &);
	~evc_TestPatternControl ();

        boolean Valid (EVc_exec_stage exec_stage);
	evc_TestPatternControl &operator = (const evc_TestPatternControl &);

        boolean Execute(EVc_status &evc_status);

    private:
	int ThreadIndex;
	int SiteNo;
	boolean SupportDLog;
	boolean PassFail;
	int LastCount;
	EV_Pgid TestPins;
	boolean PinsChanged;
  	boolean InX2Mode;

	evc_TestPatternControl ();
};


class evc_BoardInfo {
    public:
	evc_BoardInfo (const EV_Pgid &);
	~evc_BoardInfo ();

    private:
	EV_Pgid Pgid;
	int SiteNo;
	int NumBds;
	EV_Pgid Cache;
	int BoardNums[EV_MAX_POSSIBLE_TESTER_PINS];

	evc_BoardInfo ();
	evc_BoardInfo (const evc_BoardInfo &);
	evc_BoardInfo &operator = (const evc_BoardInfo &);
};

#endif	/* #ifndef EVC_TESTPATCONTROL_HXX */
