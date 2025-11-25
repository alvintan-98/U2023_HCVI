#pragma once

/*!
 * Includes
 */

#include <wx/dialog.h>
#include <wx/button.h>
#include <wx/stattext.h>

#define PREF_DLG_TREEBOOK
#include "wx/spinctrl.h"
#ifdef PREF_DLG_TREEBOOK
#include "wx/treebook.h"
#else
#include "wx/notebook.h"
#endif

class wxRadioButton;
class wxCheckBox;
class wxRadioBox;

class Preferences
{
public:
    static void SetExpandCollapsLevel(unsigned int uiExpCol){ m_uiExpandCollapsLevel = uiExpCol; }
    static unsigned int GetExpandCollapsLevel(){ return m_uiExpandCollapsLevel; }
    static void SetMaxLoops(unsigned int uiMaxLoops){ m_uiMaxLoops = uiMaxLoops; }
    static unsigned int GetMaxLoops(){ return m_uiMaxLoops; }
    static void SetExpandAllCB(bool bShow = true){ m_bExpandAllCB = bShow; }
    static bool GetExpandAllCB(){ return m_bExpandAllCB; }
    static void SetExpandAll(bool bExpandAll = true){ m_bExpandAll = bExpandAll; }
    static bool GetExpandAll(){ return m_bExpandAll; }
    static void SetExpColLevelRB(bool bExpCol = true){ m_bExpColLevelRB = bExpCol; }
    static bool GetExpColLevelRB(){ return m_bExpColLevelRB; }
    static void SetShowGroups(bool bShow = true){ m_bShowGroupsOnly = bShow; }
    static bool GetShowGroups(){ return m_bShowGroupsOnly; }
    static bool GetContOnErrorCB(){ return m_bContinueOnErrorCB; }
    static void SetContOnErrorCB(bool bContinue = true){ m_bContinueOnErrorCB = bContinue; }
    static bool GetDisplayAllIfTophatCB(){ return m_bDisplayAllIfTophatCB; }
    static void SetDisplayAllIfTophatCB(bool bDisplayAllIfTopha = true){ m_bDisplayAllIfTophatCB = bDisplayAllIfTopha; }


    static bool GetUseOutlinedChecks(){ return m_cbUseOutlinedChecksCB; }
	static void SetUseOutlinedChecks(bool bOutlinedChecks = true){ m_cbUseOutlinedChecksCB = bOutlinedChecks; }

	static bool GetDLogUseTargetInSim(){ return m_bDLogUseTargetInSim; }
	static void SetDLogUseTargetInSim(bool bDLogUseTargetInSim = true){ m_bDLogUseTargetInSim = bDLogUseTargetInSim; }

    static bool GetDvOutputToFile()   {  return m_bOutputDataviwerLogsToFile;  }
    static void SetDvOutputToFile(bool bSet)   {  m_bOutputDataviwerLogsToFile = bSet;  }
    static bool GetDvAppendToDatalogFile() {  return m_bAppendToDatalogFile; }
    static void SetDvAppendToDatalogFile(bool bSet) {  m_bAppendToDatalogFile = bSet;  }
    static bool GetDvUseStdFileName() {  return m_bUseStdDataviwerLogFileName; }
    static void SetDvUseStdFileName(bool bUseStd) {  m_bUseStdDataviwerLogFileName = bUseStd; }
    static wxString GetDvCustomFileName()  {  return m_strCustomLogFileName;   }
    // SPR 161997
    static bool checkPathPermission(const char* path, int &statError);
    static wxString selectPath();

    static void SetDvCustomFileName(const wxString& strFileName)  {  m_strCustomLogFileName = strFileName;   }

    static void SetDvPathStdFileName(const wxString& strFileName);
    static wxString GetDvPathStdFileName()  {  return m_strPathStdFileName;   }

	static void SetTimedStdfFileName(bool bOn);
	static bool GetTimedStdfFileName();

	static void SetCloseStdfFileOn(int iEvent);
	static void SetCloseStdfFileOn(const char* strEvent);
	static int GetCloseStdfFileOn();

    // Callbacks for saved setup file preferences.
    static void SetLdPrefOption(bool bSet);
    static bool GetLdPrefOption()   {  return m_bLoadSavedSetupFromFile;  }
    static void SetLoadPrefFileName(const wxString& strFileName);
    static wxString GetLoadPrefFileName()  {  return m_strSavedSetupFileName;   }

	enum ECloseStdfFileOn
	{
		CSFO_JOBUNLOAD,
		CSFO_ENDLASTLOOP,
		CSFO_ENDLASTTASK,
		CSFO_EVENTS
	};

    enum EAutoSaveSummaryModes
    {
        ASUM_OPT_NOAUTOSAVE,
        ASUM_OPT_END_LOOP,
        ASUM_OPT_END_LAST_LOOP,
        ASUM_OPT_TOTAL
    };

    enum EAutoSaveSummaryFormats
    {
        ASUM_FMT_CSV,
        ASUM_FMT_XML,
        ASUM_FMT_TOTAL
    };

    static void SetAutoSummaryMode(const EAutoSaveSummaryModes opt)  {  m_AsumOption = opt; }
    static EAutoSaveSummaryModes GetAutoSummaryMode() {  return m_AsumOption;  }

    static void SetAutoSummaryFileFormat(const EAutoSaveSummaryFormats fmt)  {  m_AsumFromat = fmt; }
    static EAutoSaveSummaryFormats GetAutoSummaryFileFormat() {  return m_AsumFromat;  }

    static bool GetAutoSummaryUseStdFileName() {  return m_bAsumUseStdFileName; }
    static void SetAutoSummaryUseStdFileName(bool bUseStd) {  m_bAsumUseStdFileName = bUseStd; }

    static void SetAutoSummaryCustomFileName(const wxString& strFileName)  {  m_strAsumCustomFileName = strFileName;   }
    static wxString GetAutoSummaryCustomFileName()  {  return m_strAsumCustomFileName;   }

    static wxString GetAutoSummaryFileName(unsigned int optionalLoopNumber = 0);

    static bool GetSummaryToDataviwer()   {  return m_bSummaryToDataviwer;}
    static void SetSummaryToDataviwer(bool bEnable)   {  m_bSummaryToDataviwer = bEnable;  }

    static unsigned int GetNmbLoadboardsRequired()  {   return m_nmbLbdsRequired;  }
    static void SetNmbLoadboardsRequired(unsigned int nmbLbdsRequired) {  m_nmbLbdsRequired = nmbLbdsRequired; }

    static bool GetLdbAutoProceedAfterPrompt() {  return m_bAutoProceedAfterPrompt; }
    static void SetLdbAutoProceedAfterPrompt(bool bAutoProceed) {  m_bAutoProceedAfterPrompt = bAutoProceed; }

//    static bool GetRunMandatoryTasksAfterStop() {  return m_bRunMandatoryTasksAfterStop; }
//    static void SetRunMandatoryTasksAfterStop(bool bVal) {  m_bRunMandatoryTasksAfterStop = bVal; }


    static bool GetVerifyLbPresence() {  return m_bVerifyLbPresence; }
    static void SetVerifyLbPresence(bool bVerify) {  m_bVerifyLbPresence = bVerify; }

public:
	static const char* m_strCloseStdfFileOnEvtNames[CSFO_EVENTS];
	static const wxString m_strCloseStdfFileOnEvtShow[CSFO_EVENTS];

    static const wxString m_strAutoSaveSummaryModes[ASUM_OPT_TOTAL];
    static const wxString m_strAutoSaveSummaryFormats[ASUM_FMT_TOTAL];

protected:
    static unsigned int m_uiExpandCollapsLevel;
    static unsigned int m_uiMaxLoops;
    static bool m_bExpandAllCB;
    static bool m_bExpandAll;
    static bool m_bExpColLevelRB;
    static bool m_bShowGroupsOnly;
    static bool m_bContinueOnErrorCB;
    static bool m_bDisplayAllIfTophatCB;
    static bool m_cbUseOutlinedChecksCB;

    // Dataviewer logs output to file options
    static bool m_bOutputDataviwerLogsToFile;
    static bool m_bAppendToDatalogFile;
    static bool m_bUseStdDataviwerLogFileName;
    static wxString m_strCustomLogFileName;
    static wxString m_strPathStdFileName;

    static bool m_bDLogUseTargetInSim;

    // Auto Summary Save Options
    static EAutoSaveSummaryModes m_AsumOption;
    static EAutoSaveSummaryFormats m_AsumFromat;
    static bool m_bAsumUseStdFileName;
    static wxString m_strAsumCustomFileName;
    static bool m_bSummaryToDataviwer;

    // Loadboard options
    static unsigned int m_nmbLbdsRequired;
    static bool m_bAutoProceedAfterPrompt;
//    static bool m_bRunMandatoryTasksAfterStop;

    static bool m_bVerifyLbPresence;
    
    // Saved setup file Preferences
    static bool m_bLoadSavedSetupFromFile;
    static wxString m_strSavedSetupFileName;


public:
	static const bool m_bVerifyLbPresenceDefault;
};
/*!
 * Forward declarations
 */
#define ID_PREFERENCES 10000
#define SYMBOL_PREFERENCES_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX
#define SYMBOL_PREFERENCES_TITLE _("Preferences")
#define SYMBOL_PREFERENCES_IDNAME ID_PREFERENCES
#define SYMBOL_PREFERENCES_SIZE wxSize(400, 300)
#define SYMBOL_PREFERENCES_POSITION wxDefaultPosition

/*!
 * Control identifiers
 */

/*!
 * Compatibility
 */

#ifndef wxCLOSE_BOX
#define wxCLOSE_BOX 0x1000
#endif

/*!
 * Preferences class declaration
 */

class PreferencesDlg: public wxDialog
{
    DECLARE_DYNAMIC_CLASS( PreferencesDlg )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    PreferencesDlg();
    PreferencesDlg( wxWindow* parent, wxWindowID id = SYMBOL_PREFERENCES_IDNAME, const wxString& caption = SYMBOL_PREFERENCES_TITLE, const wxPoint& pos = SYMBOL_PREFERENCES_POSITION, const wxSize& size = SYMBOL_PREFERENCES_SIZE, signed int style = SYMBOL_PREFERENCES_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_PREFERENCES_IDNAME, const wxString& caption = SYMBOL_PREFERENCES_TITLE, const wxPoint& pos = SYMBOL_PREFERENCES_POSITION, const wxSize& size = SYMBOL_PREFERENCES_SIZE, signed int style = SYMBOL_PREFERENCES_STYLE );

    /// Destructor
    ~PreferencesDlg();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

private:
    void OnClose(wxCloseEvent& event);
    void OnBtnOkClick(wxCommandEvent& event);
//    void OnBtnApplyClick(wxCommandEvent& event);
    void OnBtnCancelClick(wxCommandEvent& event);
    void OnExpColUi(wxUpdateUIEvent& event);
    void OnShowAllRdbxUi(wxUpdateUIEvent& event);

    void OnBtnDvFileBrowse(wxCommandEvent& event);
    void OnBtnDvBrowsePath(wxCommandEvent& event);
    void UI_DvAppendDatalogFile(wxUpdateUIEvent& event);
    void UI_DvCustomFile(wxUpdateUIEvent& event);
    void UI_DvSetCustomFile(wxUpdateUIEvent& event);
    void UI_DvSetPathStdFile(wxUpdateUIEvent& event);

    void UI_StdfFiles(wxUpdateUIEvent& event);
//    void UI_DvLogFiles(wxUpdateUIEvent& event);
//    void UI_LoopsShow(wxUpdateUIEvent& event);
//    void UI_ContOnErr(wxUpdateUIEvent& event);

    void OnBtnAutoSummaryFileBrowse(wxCommandEvent& event);
    void UI_ASumActive(wxUpdateUIEvent& event);
    void UI_ASumCustomFileOn(wxUpdateUIEvent& event);

    void UI_DisableIfTesterBusy(wxUpdateUIEvent& event);

    bool CheckForValidDvFile(const wxString& strFile, wxString& strErr);
    bool CheckForValidDvPath(const wxString& strFile, wxString& strErr);

    // In case of invalid data returns 'ndxPage' and wxWindow* pointer to the control
    // containing that invalid data. strErr contains description message.
    // If all data are ok returns NULL;
    wxWindow* CheckDataVaidity(size_t &ndxPage, wxString& strErr);

    void UI_NmbLoadboardsRequired(wxUpdateUIEvent& event);
    void UI_StdfCloseOn(wxUpdateUIEvent& event);
    
    // Event handlers for the saved setup file prefs.
    void UI_LdPrefSetFileName(wxUpdateUIEvent& event);
    void OnBtnLdPrefFileBrowse(wxCommandEvent& event);
    bool CheckForValidLdPrefFile(const wxString& strFile, wxString& strErr);

    void SaveChanges();
    // added to handle check boxes from Options dialog
public:
    void SetTestId( wxString strTestId );
    bool AreAvailableInstrSpecOptions();

private:
    void InitHaltOnFail();
    void OnHaltOnFail( wxCommandEvent& event );
    void OnHaltOnFailUi( wxUpdateUIEvent& event );
    void OnFactoryMode( wxCommandEvent& event );
    void InitFactoryMode();
    void OnFactoryModeUi( wxUpdateUIEvent& event );
    void OnCharacterizationMode( wxCommandEvent& event );
    void OnCharacterizationModeUi( wxUpdateUIEvent& event );
//    void OnButtonOkClicked( wxCommandEvent& event );
//    void OnPanelMainUpdateUi( wxUpdateUIEvent& event );
//    void OnClose(wxCloseEvent& event);


protected:
#ifdef PREF_DLG_TREEBOOK
    wxTreebook*     m_pTreebook;
#else
    wxNotebook*     m_pTreebook;
#endif

	// Common
	wxSpinCtrl*     m_spExpCol;
	wxSpinCtrl*     m_spMaxLoops;
	wxCheckBox*     m_cbContOnError;
	wxCheckBox*     m_cbUseOutlinedChecks;

	// Task groups
    wxRadioButton*  m_rbExpCol;
    wxRadioButton*  m_rbAll;
    wxRadioButton*  m_rbShowGroup;
//    wxRadioBox*    m_rbxShowCollaps;
    wxCheckBox*     m_cbExpandAll;
    wxCheckBox*     m_cbDisplayAllIfTophat;

//  added three check boxes from OptionDialog
    wxCheckBox*     m_ChkHaltOnFail;
    wxCheckBox*     m_ChkFactoryMode;
    wxCheckBox*     m_ChkCharacterizationMode;


//    wxCheckBox*     m_cbRunMandatoryTasksAfterStop;

    // Dataviewer Logs
    wxCheckBox*     m_cbDvOutputToFile;
    wxCheckBox*     m_cbAppendToDatalogFile;
    wxCheckBox*     m_cbDvPathStdFilename;
    wxTextCtrl*     m_edtDvCustomFilename;
    wxTextCtrl*     m_edtDvPathStdFilename;
    wxButton*       m_btnDvBrowse;
    wxButton*       m_btnDvBrowsePath;
    wxString        m_strDvCustomFilename;
    wxString        m_strDvPathStdFilename;

	//STDF files
    wxCheckBox*     m_cbTimedStdfFileName;
	wxCheckBox*     m_cbDLogUseTargetInSim;
	wxRadioBox*     m_rbBxCloseStdfFileOn;

    // Auto Summary Save options
	wxRadioBox*     m_rbBxAutoSaveSummaryModes;
	wxRadioBox*     m_rbBxAutoSaveSummaryFormat;
    wxCheckBox*     m_cbAutoSumUseStdFilename;
    wxString        m_strAutoSumCustomFilename;
    wxStaticText*   m_txtCustomFileName;
    wxTextCtrl*     m_edtAutoSumCustomFilename;
    wxButton*       m_btnAutoSumFileBrowse;
    wxCheckBox*     m_cbPrintSumToDataviewer;

    // Loadboard options
    wxSpinCtrl*     m_spNmbLbdsRequired;
    wxCheckBox*     m_cbAutoProceedAfterPrompt;
    wxCheckBox*     m_cbVerifyLbPresence;
    
    // Saved Setup Preferences
    wxCheckBox*     m_cbSavedSetup;
    wxString        m_strSavedSetupFileName;
    wxTextCtrl*     m_edtSavedSetupFilename;
    wxButton*       m_btnSavedSetupBrowse;

public:
    static bool m_bDefaultFactoryMode;
    static bool m_bDefaultHaltOnFail;
    static bool m_bDefaultCharacterizationMode;
    static bool m_bCharacterizationMode;

};


