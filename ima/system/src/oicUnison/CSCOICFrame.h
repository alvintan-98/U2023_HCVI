#ifndef _CSC_OIC_FRAME_H_

#include <map>
#include <string>
#include <vector>
#include <wx/wx.h>
#include <wx/notebook.h>
#include <wx/helpbase.h>
#include <wx/html/helpctrl.h>
#include "CSCExtHelpController.h"
#include "include/dev/ToolManager.h"
#include <iostream>

BEGIN_DECLARE_EVENT_TYPES()
DECLARE_LOCAL_EVENT_TYPE(EVT_UNLOAD_END, 1)
END_DECLARE_EVENT_TYPES();

using namespace LTXC::GUI;

namespace CSC {
namespace OIC {

class Control;
class IO;
class ErrorPanel;

enum  {
	id_Datalog_On = 10000,
	id_Datalog_Fails_Only,
	id_Datalog_Off,
	id_Datalog_Setup
};


class Frame : public wxFrame
{
public:

	typedef enum {
		NotConnected,
		Connecting,
		Connected,
		Initializing,
		Loading,
		Loaded,
		LoadAborted,
		LoadFailed,
		Unloading,
		Unloaded,
		NewLot,
		Running,
		RunStopped,
		RunFailed,
		Paused,
		Done,
	} ToolStatus;

	typedef enum {
		On,
		FailsOnly,
		Off,
	} DatalogStatus;

	Frame(wxWindow *parent, wxWindowID id, const wxString& title,
	  const wxPoint& pos = wxDefaultPosition, const wxSize& size =
	  wxDefaultSize, signed int style = wxDEFAULT_FRAME_STYLE,
	  const wxString& name = "OICFrame");
	virtual ~Frame() {
		delete m_oicHelp;
	}

	static Frame *getInstance() { return m_instance; }

	void setTitle(const std::string& titleMessage = "");

	void createStatusGauge();
	void HideStatusGauge();
	void ShowStatusGauge();
	void OnStatusBarSize(wxSizeEvent& event);

	void setToolStatus(ToolStatus status);
	void setDeviceStatus();
	void resetDeviceStatus() {
		GetStatusBar()->SetStatusText("", m_statusDev_GaugeField);
	}
	void setDatalogStatus(DatalogStatus status);
	void enableLoad(bool enable) {
		GetMenuBar()->Enable(IdFrameLoad, enable);
	}

	void enableSetLot(bool enable);
	void enableAbout(bool enable);
	void enableView(bool enable);

	void fatalError(const std::string& error);
	void showError(const std::string& error);

	IO* GetSelTestheadIO();
	IO* GetTestheadIO(int iTh);

	IO* GetIO(unsigned int index){
		if(index < m_io.size())
			return m_io[index];
		return NULL;
		}

	void SelectResultTab();


	void setIODisplaysWidth()const;
	void CreateTabs();
	void SetSavedView();
	void SetDatalogState(bool datalogState);
	void UpdateDatalogState();
	int getDatalogCheckedId(){return m_DatalogChkID;}
	void UpdateMenus(bool bUtl);
	void UpdateNotebookPages(bool bDmd);
	void UpdateStatusBar(bool bUtl);

	void update_progress_bar(const char *format, const char *text);
	void display_tester_message (const char* text);

	void DestroyWindows();
	void DestroyAfterUnload();

	ErrorPanel* GetErrorPanel() const
	{
		return m_errorPanel;
	}
	IO* GetSummaryIo() const
	{
		return m_summaryIo;
	}

	wxNotebook* GetNotebook() const
	{
		return m_notebook;
	}

	size_t GetErrorsPageId() const
	{
		return m_errorsPageId;
	}

private:
	Frame(const Frame& source);
	Frame& operator=(Frame& source);

	void onClose(wxCloseEvent& event);
	void onExit(wxCommandEvent& event);
	void onSize(wxSizeEvent& event);
	void onLoad(wxCommandEvent& event);
	void onClearOutput(wxCommandEvent& event);
	void onUpdateClearOutput(wxUpdateUIEvent& event);
	void onClearAllOutput(wxCommandEvent& event);
	void onView(wxCommandEvent& event);
	void onSetLot(wxCommandEvent& event);
	void onDatalogOn(wxCommandEvent& event);
	void onDatalogFailsOnly(wxCommandEvent& event);
	void onDatalogOff(wxCommandEvent& event);
	void onDatalogSetup(wxCommandEvent& event);
	void onIOStreams(wxCommandEvent& event);
	void onUpdateIOStreams(wxUpdateUIEvent& event);
	void onOperatorVariables(wxCommandEvent& event);
	void onUpdateOperatorVariables(wxUpdateUIEvent& event);
	void onSummary(wxCommandEvent& event);
	void onUpdateSummary(wxUpdateUIEvent& event);
	void onExternalEquipment(wxCommandEvent& event);
	void onUpdateExternalEquipment(wxUpdateUIEvent& event);
	void onOnlineHelp(wxCommandEvent& event);
	void about(wxCommandEvent&);
	void onRelatedDocuments(wxCommandEvent& event);
	void onReleaseNotes(wxCommandEvent& event);
	void onSendUserInput(wxCommandEvent& event);	
	void onUpdateSendUserInput(wxUpdateUIEvent& event);

	void onEndOfUnload(wxCommandEvent& event);

	void on3rdPartyMenu(wxCommandEvent& event);

	CSCExtHelpController *getHelp() const { return m_oicHelp; }

	void onPageChanged(wxNotebookEvent& event);
	void startHelp();

	void CheckMenuItem(DatalogStatus status);

public:
	static const char* s_prj_env;
	static const char* s_PRJ_ENV;

private:
	static Frame *m_instance;

	Control *m_control;
	wxNotebook *m_notebook;
	std::vector<IO*> m_io;
	std::map<ToolStatus,wxString>m_statusMessages;
	std::map<DatalogStatus,wxString> m_datalogStatusMessages;

	std::vector<ToolManager::LaunchPoint> mylaunchpoints;
	std::vector<wxMenuItem*> thirdPartyMenus;

	int m_wdthToolSts;
	int m_wdthDatalogSts;

	CSCExtHelpController *m_oicHelp;
	bool m_bTabsCreated;

	int m_DatalogChkID;
	wxMenu* m_datalogSubMenu;
	wxMenu* m_pToolsMenu;
	wxMenuItem* m_pDmdDatalogMenuItem;

	wxMenuItem* m_pDatalogSeparator;
	wxMenuItem* m_pIOStreamsMenuItem;
	wxMenuItem* m_pOpVarMenuItem;
	wxMenuItem* m_pSummaryMenuItem;
	wxMenuItem* m_pExtEqMenuItem;
	wxMenuItem* m_pSendUserInpMenuItem;
	bool m_bDmdMenusAdded;
	bool m_bUtlMenusAdded;
	bool m_b3rdPartyMenusAdded;
	bool m_bDmdNbPagesAdded;
	bool m_bUtlNbPagesAdded;

	wxGauge* m_pStatusGauge;
	int m_statusDev_GaugeField;
	int m_statusDatalogField;

	enum {
		IdFrame = wxID_HIGHEST + 1000,
		IdFrameLoad,
		IdFrameClearOutput,
		IdFrameClearAllOutput,
		IdFrameViewStatusOnly,
		IdFrameViewYields,
		IdFrameViewBinning,
		IdFrameViewPassFail,
		IdFrameViewHardBinNumbers,
		IdFrameViewSoftBinNumbers,
		IdFrameSetLot,
		IdFrameDatalog,
		IdFrameIOStreams,
		IdFrameOperatorVariables,
		IdFrameSummary,
		IdFrameExtEq,
		IdFrameSendUserInput,
		IdFrameControl,
		IdFrameNotebook,
		IdFrameSiteStatus,
		IdFrameIo,
		IdFrameIoLast = IdFrameIo+16,
		IdFrameIoSummary,
		IdFrameError,
		IdFrameStatusBar,
		IdFrameOnlineHelp,
		IdFrameAbout,
		IdFrameRelatedDocuments,
		IdFrameReleaseNotes,
	    
	    Id3rdPartyMenu,
	    Id3rdPartyMenuLast = Id3rdPartyMenu +20,
	};

	ErrorPanel* m_errorPanel;
	size_t m_errorsPageId;

	IO* m_summaryIo;
	size_t m_summaryPageId;

	DECLARE_EVENT_TABLE()
};

///////////////////////////////////////
//
//

class WXDLLIMPEXP_CORE CSCMenu : public wxMenu
{
public:
	// ctors & dtor
	CSCMenu(const wxString& title, signed int style = 0)
		: wxMenu(title, style) { }

	CSCMenu(signed int style = 0) : wxMenu(style) {}

	virtual ~CSCMenu(){};

protected:
	virtual wxMenuItem* DoAppend(wxMenuItem *item);

	DECLARE_DYNAMIC_CLASS(CSCMenu)
};


} // namespace OIC
} // namespace CSC

#define  _CSC_OIC_FRAME_H_
#endif //_CSC_OIC_FRAME_H_
