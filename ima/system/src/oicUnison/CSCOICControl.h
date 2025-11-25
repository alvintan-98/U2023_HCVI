#ifndef _CSC_OIC_CONTROL_H_

#include <map>
#include <string>
#if defined(_MSC_VER)
#include <string.h>
#else
#include <strings.h>
#endif
#include <vector>
#include <wx/wx.h>
#include <wx/bmpbuttn.h>
#include <wx/filename.h>
#include <wx/thread.h>
#include "evxa/EVXA.hxx"
#include <sys/types.h>
#include <stdlib.h>

BEGIN_DECLARE_EVENT_TYPES()
DECLARE_LOCAL_EVENT_TYPE(EVT_CONNECT, 1)
DECLARE_LOCAL_EVENT_TYPE(EVT_DISCONNECT, 2)
DECLARE_LOCAL_EVENT_TYPE(EVT_LOADFAILED, 4)
DECLARE_LOCAL_EVENT_TYPE(EVT_RUNFAILED, 5)
DECLARE_LOCAL_EVENT_TYPE(EVT_SYS_ALARM, 6)
DECLARE_LOCAL_EVENT_TYPE(EVT_EQUIP_ALARM, 7)
DECLARE_LOCAL_EVENT_TYPE(EVT_CLEAR_ALARM, 8)
DECLARE_LOCAL_EVENT_TYPE(EVT_ENABLE_NEXT_LOT, 9)
DECLARE_LOCAL_EVENT_TYPE(EVT_LOADEND, 10)
DECLARE_LOCAL_EVENT_TYPE(EVT_CONNECT_FAILED, 11)
DECLARE_LOCAL_EVENT_TYPE(EVT_UNLOADEND, 12)
DECLARE_LOCAL_EVENT_TYPE(EVT_DISCONNECTED, 13)
DECLARE_LOCAL_EVENT_TYPE(EVT_LOADRESIZE, 14)
END_DECLARE_EVENT_TYPES();

namespace CSC {
namespace OIC {

class NewLotDialog;
class YieldAlarmDialog;

class Control : public wxPanel
{
public:
	typedef enum {
		Load,
		LoadAborted,
		LoadFailed,
		NewLot,
		SetRobot,
		LotStart,
		Start,
		Running,
		RunStopped,
		RunFailed,
		Paused,
		NextLot,
		Unloaded,
		EndWafer
	} Action;

	Control(wxWindow *parent, wxWindowID id, const wxPoint& pos =
	  wxDefaultPosition, const wxSize& size = wxDefaultSize,
	  signed int style = wxTAB_TRAVERSAL, const wxString& name = "OICControl");
	virtual ~Control();

	static Control *getInstance() { return m_instance; }

	void setHostName(const std::string& hostName) {
		m_hostName = hostName;
	}
	void setLoadPath(const std::string& path) { m_loadPath = path; }

	wxWindowID getActionId() const {
		return static_cast<wxWindowID>(IdControlAction);
	}

        std::string getLoadFileName() { return std::string(m_loadFileName.GetFullPath().c_str()); }

	void FixtureCalCompleted();
	void RunFixtureCalAfterLoad();
	void DisableBinButtons();

	wxSize getMinSize();

	void setGemControlMode(GemControlMode mode);

	void setAction(Action action);
	void onLoadButton();
	void setLoadStarted();
	void setLoadCompleted();
	void setInitError(const std::string& error) { m_initError = error; }
	void setLoadError(const std::string& error) { m_loadError = error; }
	void setRunError(const std::string& error) { m_runError = error; }
	void setInLot(bool inLot, const std::string& id = "");
	bool getInLot() const { return m_inLot; }
	void setLot();
	bool isPaused() const { return m_paused; }

	void setJobFile(const std::string path) {
		wxFileName fileName(path.c_str());
		m_jobFile = fileName.GetFullName().c_str();
		m_jobPath = fileName.GetFullPath().c_str();
	}
	std::string getJobName() const {
		wxFileName fileName(m_jobFile.c_str());
		return fileName.GetName().c_str();
	}
	std::string getLotId() const { return m_lotId; }

	void setFrameTitle();
	void onEnableNextLot(wxCommandEvent& event);

	bool getNewLotXmlPath(std::string& strPath) const;

	void setButtonState(unsigned int state);
	void enableResetButton(bool enable);

	bool isStopButtonEnabled();
	void enableStopButton(bool enable);

	void enableWaferMapButton(bool enable);

    void UpdateControls(bool bDMD);

private:
	Control(const Control& source);
	Control& operator=(Control& source);
	void UpdateControlsButtons(bool bAdd);

	typedef enum  {
		ButtonConnect,
		ButtonLoad,
		ButtonNewLot,
		ButtonSetRobot,
		ButtonStartLot,
		ButtonStart,
		ButtonPause,
		ButtonResume,
		ButtonEndLot,
		ButtonDatalog,
		ButtonSerialNumber,
		ButtonSummary,
		ButtonYields,
		ButtonHardBins,
		ButtonSoftBins,
		ButtonSetSites,
		ButtonFixtureCal,
		ButtonFocusCal,
		ButtonStop,
		ButtonRts,
		ButtonReset,
		ButtonWaferMap,
		ButtonEndWafer
	} ButtonLabel;

	void setButtonSize();
	wxBitmap getButtonBitmap(ButtonLabel label);
	std::vector<std::string>getStrings(const std::string& label);
	void setActionButton(ButtonLabel label);

	void onAction(wxCommandEvent& event);
	void onDatalog(wxCommandEvent& event);
	void onSerialNumber(wxCommandEvent& event);
	void onSummary(wxCommandEvent& event);
	void onYields(wxCommandEvent& event);
	void onHardBins(wxCommandEvent& event);
	void onSoftBins(wxCommandEvent& event);
	void onRTS(wxCommandEvent& event);
	void onSetSites(wxCommandEvent& event);
	void onStop(wxCommandEvent& event);
	void onReset(wxCommandEvent& event);
	void onLoadStartTimer(wxTimerEvent& event);
	void onConnect(wxCommandEvent& event);
	void onDisconnect(wxCommandEvent& event);
	void onDisconnected(wxCommandEvent& event);
	void onLoadFailed(wxCommandEvent& event);
	void onRunFailed(wxCommandEvent& event);
	void onSystemAlarm(wxCommandEvent& event);
	void onEquipmentAlarm(wxCommandEvent& event);
	void onClearAlarm(wxCommandEvent& event);
	void onFixtureCal(wxCommandEvent& event);
	void onFocusCal(wxCommandEvent& event);
	void onLoadComplete(wxCommandEvent& event);
	void onEndOfLoad(wxCommandEvent& event);
	void onResizeLoadVars(wxCommandEvent& event);
	void onEndOfUnload(wxCommandEvent& event);
	void onConnectFailed(wxCommandEvent& event);
	void onWaferMap(wxCommandEvent& event);

	// tasatrya, SPR159442
    bool createWaitForStopNotificationThread();
    static void* WaitForStopNotificationThread(void* ptr);

public:
	void KillWaitForStopNotificationThread();
	bool isManualRobot() const {
		return isManualSingleStepRobot() || isManualContinousRobot();
	}
private:
	bool isManualSingleStepRobot() const {
#if defined(_MSC_VER)
		return ::_stricmp(m_robotType.c_str(), "manual") == 0 ? true : false;
#else
		return ::strcasecmp(m_robotType.c_str(), "manual") == 0 ? true : false;
#endif
	}
	bool isManualContinousRobot() const {
#if defined(_MSC_VER)
		return ::_strnicmp(m_robotType.c_str(), "manual cont", 11) == 0
		  ? true : false;
#else
		return ::strncasecmp(m_robotType.c_str(), "manual cont", 11) == 0
		  ? true : false;
#endif
	}

	void HandleConnectErrorStatus(EVXAStatus status, const std::string& error);
	void LoadAfterUnload();
	void LoadProgram();

	void connectAfterDisconnect();

	static Control *m_instance;
	wxSize m_buttonSize;
	std::map<ButtonLabel,std::string>m_buttonLabels;
	std::map<ButtonLabel,wxBitmap>m_buttonBitmaps;
	wxBoxSizer *m_buttonSizer;
	bool m_bDmdButtonsAdded;
	bool m_bUtlButtonsAdded;
	wxTimer m_loadStartTimer;
	wxBitmapButton *m_actionButton;
	wxBitmapButton *m_datalogButton;
	wxBitmapButton *m_serialNumberButton;
	wxBitmapButton *m_summaryButton;
	wxBitmapButton *m_yieldsButton;
	wxBitmapButton *m_hardBinsButton;
	wxBitmapButton *m_softBinsButton;
	wxBitmapButton *m_setSitesButton;
	wxBitmapButton *m_stopButton;
	wxBitmapButton *m_fixtureCalButton;
	wxBitmapButton *m_focusCalButton;
	wxBitmapButton *m_rtsButton;
	wxBitmapButton *m_resetButton;
	wxBitmapButton *m_waferMapButton;
	ButtonLabel m_actionLabel;
	std::string m_hostName;
	std::string m_loadPath;
	wxFileName m_loadFileName;
	std::string m_jobFile;
	std::string m_jobPath;
	NewLotDialog *m_newLotDialog;
	YieldAlarmDialog *m_yieldAlarmDialog;
	std::string m_robotType;
	bool m_inLot;
	bool m_paused;
	GemControlMode m_GemControlMode;
	Action m_currentAction;
	unsigned int m_buttonState;
	unsigned int m_fixcalbuttonState;
	std::string m_lotId;
	std::string m_initError;
	std::string m_loadError;
	std::string m_runError;
	pid_t m_rts;

	bool m_bLoadStarted;
	TestExecType m_type;
	TestExecType m_newType;
	int m_constButCount;
	bool m_bLoadAfterUnload;
	bool m_bDisconnectAfterUnload;
    bool m_bWaitForStopNotification;
    bool m_bResetButtonEnabled;

	enum {
		IdControl = wxID_HIGHEST + 2000,
		IdControlAction,
		IdControlDatalog,
		IdControlSerialNumber,
		IdControlSummary,
		IdControlYields,
		IdControlHardBins,
		IdControlSoftBins,
		IdControlSetSites,
		IdControlStop,
		IdControlLoadStartTimer,
		IdControlFixtureCal,
		IdControlFocusCal,
		IdControlRts,
		IdControlReset,
		IdControlLoadComplete,
		IdControlWaferMap,
	};

	DECLARE_EVENT_TABLE()
};

} // namespace OIC
} // namespace CSC

#define  _CSC_OIC_CONTROL_H_
#endif //_CSC_OIC_CONTROL_H_
