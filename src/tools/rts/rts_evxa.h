#ifndef RTS_EVXA_H
#define RTS_EVXA_H

#include <evxa/StateNotification.hxx>
#include <wx/wx.h>
#include <vector>

// Forward declarations
class BasicStateNotification;  //forward declaration of class
class BasicEvxioStreamClient;  //forward declaration of class
class TesterObjectsStruct;     //forward declaration of class
class MainFrame;				//forward declaration of class

//---- Tester objects structure ------------------------------
class TesterObjectsStruct
{
private:
	wxString			m_tester_name;
	const MainFrame	   &m_frame;
	void deleteTesterObjects();

public:
	TesterConnection 		*tester;
	TestheadConnection 		*testhead;
	ProgramControl 			*myProgram;
	BasicStateNotification 	*statePtr;
	BasicEvxioStreamClient 	*evxioPtr;
	TesterObjectsStruct(const MainFrame &frame);
	~TesterObjectsStruct();
	int BuildTesterConnections();
	void MainServerLoop();
	int  StartTester();
	int  AddDlogClient (const wxString &dlog_file);
	int  DeleteDlogClient ();
	int  OutputSummary ();
	int  GetProgramReady ();
	void GetActiveSites (std::vector <int> &site_list);
	bool GetProgramLoaded ();
	const char* GetProgramName ();
	int  GetSummaryDone ();
	wxString GetTesterName () const {return m_tester_name;};
	void     SetTesterName (const wxString &setit) {m_tester_name = setit;};
	BasicStateNotification * GetStateNotification() {return statePtr;};
	BasicEvxioStreamClient * GetEvxio() {return evxioPtr;};
};

//---- State Notification Class --------------------------------
class BasicStateNotification : public StateNotification
{
public:
	BasicStateNotification(const TestheadConnection &thc, const MainFrame &frame):StateNotification(thc), m_frame(frame){}
	virtual void programChange 	(const EVX_PROGRAM_STATE state, const char *text_msg);
	virtual void programRunDone	(const int array_size,int site[],int serial[],int swbin[],int hwbin[],int pass[],LWORD dsp_status);
	virtual void restartTester 	(void);
	virtual void testerReady   	(void);
    virtual void evtcDisconnected(void);
	/*
	 * Because of an apparent bug in EVXA(?), these virtual functions must 
	 * be overriden here so that the base class version does not get called.  
	 * 
	 * What seems to be happening:  In the base class version, these functions
	 * "unregister" their Notification, which seems to clog up the 
	 * select/respond loop with a CMD_R_DELETE_STATE_NOTIFICATION.
	 * 
	 * This causes the error (below) to get generated somewhere in
	 * /vobs/ltx_mtp/mtplib/eal_client.cxx
	 * 
	 * Warning: Reply command mismatch due to previous timeout, gobbling data: 
	 * Unexpected reply in IPC_MSG::read_reply. Expected: CMD_R_ENVIF_TEST, 
	 * Actual: CMD_R_DELETE_STATE_NOTIFICATION
	 * 
	 * RM 10/5/2011 
	 */ 
	virtual void streamChange	(void){};	// Notifies of a dlog change (works).  This one *must* be overriden.
	virtual void dlogChange    	(const EVX_DLOG_STATE state){};	// Does not notify when a dlog is added/deleted/enabled
	virtual void lotChange		(const EVX_LOT_STATE, const char *){}; // Override the rest below, just in case
	virtual void tcBooting		(void){};
	virtual void gemRunning		(void){};
	virtual void alarmChange	(const EVX_ALARM_STATE, const ALARM_TYPE, const signed int, const char *){};
	virtual void testerStateChange(const EVX_TESTER_STATE){};
	virtual void waferChange	(const EVX_WAFER_STATE, const char *){};

private:
	const MainFrame	   &m_frame;
};

extern "C" int get_program_ready ();
extern "C" int get_summary_done ();
extern "C" int is_program_loaded ();
extern "C" int tester_add_dlog_client (const char *dlogFile);
extern "C" int tester_delete_dlog_client ();
extern "C" int tester_disable_dlog ();
extern "C" int tester_enable_dlog ();
extern "C" int tester_output_summary ();
extern "C" int tester_get_active_sites ();
extern "C" int start_tester ();

#endif
