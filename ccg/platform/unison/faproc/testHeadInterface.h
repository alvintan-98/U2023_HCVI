#ifndef _FAPROC_TEST_HEAD_API_HEADER_INCLUDED_

// Master class, is threaded, CuserApi is exposed to the outside, all others are used to tie together the
// different classes available through EVXA.
// 


class CfaTestHead : 
	public CuserApi,
	public curi::utilities::CThreadCallback,
	public TestheadConnection,
	public ProgramControl,
	public StateNotification,
	public EvxioStreamsClient {
private:
	enum notificationType {
		UNKNOWN=0,
		SIGINTS = 1,
		STATE,
		EVXIO,
		STDIN,
		LAST_NOTIFICATION=STDIN

	} m_notificationType;

	// In faproc, The tester is considered the top level,
	// ie, each test head must be part of a tester, so keep a reference.
	CfaTester& m_theTester;
	TestheadConnection& m_whichHead;
	long m_headID;

    bool m_programLoaded;
    bool m_inReset; 
    bool m_inTest;

	curi::utilities::CThread m_sigIntsNotificationThread;
	curi::utilities::CThread m_stateNotificationThread;
	curi::utilities::CThread m_evxioNotificationThread;

	// If keyboard input is allowed, this should probably be a level higher at tester,
	// I do not believe keyboard input is on a head bases, rather it is on a terminal bases
	// at which point it will be an invoke to faproc, which would be tester specific.
	// Review again later after library logic is in place. Currently not used.
	curi::utilities::CThread m_stdinNotificationThread;

	CfaTestHead();

public:

	CfaTestHead(CfaTester& theTester, TestheadConnection& whichHead, long headID);


	virtual ~CfaTestHead();

	// CuserApi support and overload functions.
	bool load(const std::string& whichProgram, bool wait = true, bool display=true);
	bool getProgramPath(std::string& whichProgram);
	bool getStartTime(std::string& whichProgram);
	bool getDisplay(std::string& display);
	bool getNicLtxHome(std::string& nic);

	CuserApi& getUserApi(void) { return *this; }

	// StateNotification overload functions.
	void dlogChange(const EVX_DLOG_STATE state);
	void expressionChange(const char *expr_obj_name);
	void expressionChange(const char *expr_obj_name, const char *expr_name,
						  const char *expr_value, int site);
//	void objectChange(const XClientMessageEvent xmsg);	
	void programChange(const EVX_PROGRAM_STATE prog_state, const char *text_message); 
	void modVarChange(const int id, char *value);
	void programRunDone(const int array_size, int site[], int serial[], int sw_bin[],
		int hw_bin[], int pass[], unsigned long dsp_status);
	void restartTester(void);
	void evtcDisconnected(void);
	void evtcConnected(void);
	void streamChange(void);	
	void tcBooting(void); 
	void testerReady(void); 
	void gemRunning(void);
	void alarmChange(const EVX_ALARM_STATE alarm_state, const ALARM_TYPE alarm_type,
					 const long time_occurred, const char *description);
	void testerStateChange(const EVX_TESTER_STATE tester_state);
	void waferChange(const EVX_WAFER_STATE wafer_state, const char *wafer_id);
	void lotChange(const EVX_LOT_STATE lot_state, const char *lot_id);

	// EvxioStreamsClient overload functions.
	void EvxioMessage(int responseNeeded, int responseAquired, char *evxio_msg);

	bool startMonitor(bool stateMonitor = true, bool evxioMonitor = false, bool stdinMonitor = false);
	ProgramControl& getProgramControl(void) { return *this; };

    bool startAllowed(void) { return (m_programLoaded && !m_inReset && !m_inTest); }
private:
	bool run(long userID, void *pUserData);
	bool doMonitorStates(void);
	bool doMonitorEvxio(void);
	bool doMonitorStdio(void);
	bool doMonitorSignalInterupts(void);
};

#define _FAPROC_TEST_HEAD_API_HEADER_INCLUDED_
#endif // _FAPROC_TEST_HEAD_API_HEADER_INCLUDED_

