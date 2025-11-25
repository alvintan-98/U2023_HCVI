#ifndef _CSC_QAF_FRAME_H_

#include <map>
#include <string>
#include <wx/wx.h>
#include <wx/splitter.h>
#include <wx/grid.h>
#include "CSCQAFSuite.h"
#include "CSCQAFOutputTextCtrl.h"
#include "AsyncProcessManager.h"

class qafFrame : public wxFrame
{
public:

	typedef enum {
		Initialized,
		Ready,
		Running,
		Stopping,
		Stopped,
		Done
	} ToolStatus;

	typedef enum {
	  GRID_TEST_NAME,
	  GRID_TEST_TYPE,
	  GRID_TEST_STATUS,
	  GRID_TEST_RESULT,
	  GRID_TEST_TIME,
	  GRID_TEST_REASON,
	  GRID_LOAD_BOARD
	} GridColHdrs;

	qafFrame(wxWindow *parent, wxWindowID id, const wxString& title,
	  const wxPoint& pos = wxDefaultPosition, const wxSize& size =
	  wxDefaultSize, long style = wxDEFAULT_FRAME_STYLE,
	  const wxString& name = "QAFFrame");

	virtual ~qafFrame() {
		delete m_suite;
		delete m_asyncProcessManager;
		Destroy();
	}

	static qafFrame *getInstance() { return m_instance; }

	qafSuite* getSuite() {return m_suite; }

	void saveResults();
	void setTitle();
	void setStatus(ToolStatus status);
	void resetTestStatus() {
		GetStatusBar()->SetStatusText("", 1);
	}
	bool isOnline() { return m_online; }
	
	int getSplitterScreenPosition() const;
	CSCQAFOutputTextCtrl* getTestText() const { return m_testText; }

	// Asynchronus Command Handling
	cscAsyncProcess* RunAsyncCmd(const wxString& cmd) {
		return m_asyncProcessManager->RunProcess(cmd);
	}
	void KillAllProcesses() { m_asyncProcessManager->KillAllProcesses(); }
	void OnAsyncProcessTerminated(cscAsyncProcess* process) {
		m_asyncProcessManager->RemoveProcess(process);
	}
	
	void SetTesterType (CSCQaCriteriaOptions::QaTesterType& TESTER_TYPE) { m_testerType = TESTER_TYPE; }
	CSCQaCriteriaOptions::QaTesterType GetTesterType () const { return m_testerType;}
	std::string GetRunSimMode() ;  

protected:
	wxTextCtrl*		m_qafBaseTextCtrl;
	wxChoice*		m_swVersionChoiceCtrl;
	wxButton*		m_qafBaseBrowseButton;

	wxCheckBox*		m_typeFuncCB;
	wxCheckBox*		m_typeRegrCB;
	wxCheckBox*		m_typePerfCB;

	wxCheckBox*		m_testerDCB;
	wxCheckBox*		m_testerXCB;
	wxCheckBox*		m_testerPCB;

	wxCheckBox*		m_modeOnlineCB;
	wxCheckBox*		m_modeOfflineCB;

	wxRadioBox*		m_fixtureRadioBox;

	wxCheckBox*		m_progDmdExeCB;
	wxCheckBox*		m_progDscCB;
	wxCheckBox*		m_progApgcCB;
	wxCheckBox*		m_progLinkCB;
	wxCheckBox*		m_progScriptCB;
	wxCheckBox*		m_progHUTCB;
	wxCheckBox*		m_progAUTCB;

	wxButton*		m_filterTests;
	wxButton*		m_runTests;
	wxButton*		m_cleanTests;
	wxButton*		m_stopTests;
	wxButton*		m_dispQac;

	wxCheckBox*		m_filterAddCB;

	wxCheckBox*		m_runDebugCB;
	wxCheckBox*		m_runCleanCB;
	wxCheckBox*		m_runFailOnlyCB;
	wxCheckBox*		m_runPendingOnlyCB;
	wxCheckBox*		m_runQueryLoadboardCB;
	wxCheckBox*     	m_runPUT_CB;
	wxTextCtrl*     	m_runPUT_TextCtrl;    
	wxCheckBox*     	m_runSimMode_CB;
	CSCQaCriteriaOptions::QaTesterType m_testerType;

	wxGrid*			m_grid;
	CSCQAFOutputTextCtrl*	m_testText;
	long unsigned int       m_lb;

private:
	qafFrame(const qafFrame& source);
	qafFrame& operator=(qafFrame& source);

	void onClose(wxCloseEvent& event);
	void onExit(wxCommandEvent& event);
	void OnOnlineHelp(wxCommandEvent& event);
	void OnVersionHelp(wxCommandEvent& event);
	void OnSaveResults(wxCommandEvent& event);
	void OnSetenvCmd(wxCommandEvent& event);
	void OnQafDirBrowse( wxCommandEvent &event );
	void OnFilterTests( wxCommandEvent &event );
	void OnRunTests( wxCommandEvent &event );
	void OnCleanTests( wxCommandEvent &event );
	void OnStopTests( wxCommandEvent &event );
	void OnDisplayCriteria( wxCommandEvent &event );
	void OnFailOnly( wxCommandEvent &event );
	void OnPendingOnly( wxCommandEvent &event );
	void OnOnline( wxCommandEvent &event );
	void OnOffline( wxCommandEvent &event );
	void OnRunPut( wxCommandEvent &event );
	void OnChangeRunCounte(wxCommandEvent &even);
	void OnRunSimMode( wxCommandEvent &event );
	void RunTests();
    

	static qafFrame *m_instance;
	std::map<ToolStatus,wxString>m_statusMessages;
	qafSuite *m_suite;
	wxSplitterWindow*	m_splitter;
	bool m_online;
	bool m_savedResults;
	wxString m_hostinfo;
	wxString m_release;
	wxString m_view;
	bool m_stopTesting;
	cscAsyncProcessManager* m_asyncProcessManager;
	std::string m_strPut;
	std::string m_strRunCount;
	std::string m_strSimMode;

	enum qaf {
		QAF_FRAME_ID = wxID_HIGHEST + 1000,
		QAF_ONLINE_HELP,
		QAF_VERSION_HELP,
		QAF_SAVE_RESULTS,
		QAF_BASE_DIR_ID,
		QAF_SW_VERSION_ID,
		QAF_DIR_BROWSE_ID,
		QAF_STATUS_BAR_ID,
		QAF_SPLITTER_ID,
		QAF_TESTER_D10,
		QAF_TESTER_X,
		QAF_TESTER_PHOENIX,
		QAF_TYPE_FUNC_ID,
		QAF_TYPE_REGR_ID,
		QAF_TYPE_PERF_ID,
		QAF_MODE_ONLINE_ID,
		QAF_MODE_OFFLINE_ID,
		QAF_FIX_RADIO_ID,
		QAF_PROG_DMD_EXE_ID,
		QAF_PROG_DSC_ID,
		QAF_PROG_APGC_ID,
		QAF_PROG_LINK_ID,
		QAF_PROG_SCRIPT_ID,
		QAF_PROG_HUT_ID,
		QAF_PROG_AUT_ID,
		QAF_FILTER_TESTS_ID,
		QAF_RUN_TESTS_ID,
		QAF_CLEAN_TESTS_ID,
		QAF_STOP_TESTS_ID,
		QAF_DISP_QAC_ID,
		QAF_FILTER_ADD_ID,
		QAF_RUN_CLEAN_ID,
		QAF_RUN_DEBUG_ID,
		QAF_RUN_FAIL_ONLY_ID,
		QAF_RUN_PEND_ONLY_ID,
		QAF_RUN_QUERY_LOADBOARD_ID,
		QAF_SETENV_CMD,
		QAF_RUN_PUT_ID,
		QAF_PUT_RUN_COUNT_ID,
		QAF_RUN_SIM_MODE_ID,
	};

	enum fixtureType
	  {
	    FixtureSingleOddEven=0,
	    FixtureDoubleOddEven,
	    FixtureSingle193,
	    FixtureDual193,
	    FixtureThreeBoard193,
	    FixtureVIS16,
	    FixtureDmsiLoopback,
	    FixtureNone,
	    FixtureAll
	  };

	DECLARE_EVENT_TABLE()
};

#define  _CSC_QAF_FRAME_H_
#endif //_CSC_QAF_FRAME_H_
