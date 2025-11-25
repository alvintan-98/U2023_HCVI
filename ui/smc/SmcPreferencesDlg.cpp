#include "wx/wxprec.h"

//#ifdef __BORLANDC__
//#pragma hdrstop
//#endif

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif



#include <wx/filedlg.h>
#include <wx/filename.h>
#include "SmcPreferencesDlg.h"
#include "SmcPreferencesClient.h"
#include "SmcMainFrame.h"
#include "SmcRoleManager.h"
#include "SmcTaskSequencer.h"
#include <stdexcept>

#include "TestProg.hxx"
//#include <UTL_UDSTaskDescription.h>
//#include "SmcInstSpec.h"
//#include "SmcTesterConfig.h"
//#include "SmcInstSpecClient.h"


int GetSummaryFileExtensionFromName(const wxString& strName);
void EnsureSummaryExtensionSet(wxString& strName, Preferences::EAutoSaveSummaryFormats nDefaultType);

// SPR 161997
// check SMC+ user and file owner are the same person
bool userIsFileOwner(struct stat statBuf)
{
  bool retVal = false;
  uid_t path_UserUid  = statBuf.st_uid;
  uid_t realUserId     = getuid();
  if (realUserId == path_UserUid) // user is an owner of the path
  {
    retVal = true;
  }
  return retVal;
}

// SPR 161997
// check SMC+ user rw permissions
bool haveUserRW(struct stat statBuf)
{
  bool retVal = false;
    if ( (statBuf.st_mode & S_IWUSR) &&
        (statBuf.st_mode & S_IRUSR) ) // check read-write permissions
  {
    retVal = true;
  }
  return retVal;
}

// SPR 161997
// check SMC+ user belongs to a group of a file owner
bool isTheSameGroup(struct stat statBuf)
{
  gid_t path_GroupUid = statBuf.st_gid;
  gid_t realGroupId    = getgid();

  bool retVal = false;
  if (realGroupId == path_GroupUid) // user is in the file owner group
  {
    retVal = true;
  }
  return retVal;
}

// SPR 161997
// check SMC+ user group has rw permisson for a file
bool haveGroupRW(struct stat statBuf)
{
  bool retVal = false;
  if ( (statBuf.st_mode & S_IWGRP) &&
      (statBuf.st_mode & S_IRGRP))  // check read-write permissions
  {
    retVal = true;
  }
  return retVal;
}

// SPR 161997
// check SMC+ user has rw permisson for a file
bool haveOtherRW(struct stat statBuf)
{
  bool retVal = false;
  if ( (statBuf.st_mode & S_IWOTH) &&
      (statBuf.st_mode & S_IROTH)) // anybody can read-write
  {
    retVal = true;
  }
  return retVal;
}


/////////////////////////////////////////////////////////////////
// class Preferences
/////////////////////////////////////////////////////////////////
unsigned int Preferences::m_uiExpandCollapsLevel = 0;
unsigned int Preferences::m_uiMaxLoops = 50;
bool Preferences::m_bExpandAllCB = true;
bool Preferences::m_bExpandAll = true;
bool Preferences::m_bExpColLevelRB = false;
bool Preferences::m_bShowGroupsOnly = false;
bool Preferences::m_bContinueOnErrorCB = true;
bool Preferences::m_bDisplayAllIfTophatCB = false;
bool Preferences::m_bOutputDataviwerLogsToFile = false;
bool Preferences::m_bAppendToDatalogFile = false;
bool Preferences::m_bUseStdDataviwerLogFileName = true;
bool Preferences::m_bDLogUseTargetInSim = false;
bool Preferences::m_cbUseOutlinedChecksCB = true;
wxString Preferences::m_strCustomLogFileName;
wxString Preferences::m_strPathStdFileName;

Preferences::EAutoSaveSummaryModes Preferences::m_AsumOption = Preferences::ASUM_OPT_NOAUTOSAVE;
Preferences::EAutoSaveSummaryFormats Preferences::m_AsumFromat = Preferences::ASUM_FMT_CSV;
bool Preferences::m_bAsumUseStdFileName = true;
wxString Preferences::m_strAsumCustomFileName;
bool Preferences::m_bSummaryToDataviwer = false;
unsigned int Preferences::m_nmbLbdsRequired = 1;
bool Preferences::m_bAutoProceedAfterPrompt = false;
//bool Preferences::m_bRunMandatoryTasksAfterStop = true;

const bool Preferences::m_bVerifyLbPresenceDefault = true;
bool Preferences::m_bVerifyLbPresence = m_bVerifyLbPresenceDefault;

bool Preferences::m_bLoadSavedSetupFromFile = false;
wxString Preferences::m_strSavedSetupFileName;

// Added from Options dialog
bool PreferencesDlg::m_bDefaultFactoryMode = false;
bool PreferencesDlg::m_bDefaultHaltOnFail = false;
bool PreferencesDlg::m_bDefaultCharacterizationMode = false;
bool PreferencesDlg::m_bCharacterizationMode = false;

const char* Preferences::m_strCloseStdfFileOnEvtNames[CSFO_EVENTS]=
{
	"JobUnload",
	"EndLastLoop",
	"EndLastTask"
};

const wxString Preferences::m_strCloseStdfFileOnEvtShow[CSFO_EVENTS]=
{
	"SMC+ exit", 
	"End of last loop",
	"End of last task"
};


const wxString Preferences::m_strAutoSaveSummaryModes[ASUM_OPT_TOTAL]=
{
	"No auto save", 
	"End of loop",
	"End of last loop"
};


const wxString Preferences::m_strAutoSaveSummaryFormats[ASUM_FMT_TOTAL]=
{
	".csv", 
	".xml"
};

void Preferences::SetDvPathStdFileName(const wxString& strFileName)
{
    if (strFileName.IsEmpty())
    {
        char* szPath = getenv("HOME");
        if(szPath)
        {
            m_strPathStdFileName = szPath;
        }
    }
    else
    {
        m_strPathStdFileName = strFileName;
    }
}

void Preferences::SetTimedStdfFileName(bool bOn) 
{  
	SmcTaskSequencer::getInstance().setBoolParam(SmcTaskSequencer::PARAM_TIMED_STDF_FILE_NAME, bOn);
}
bool Preferences::GetTimedStdfFileName() 
{  
	return SmcTaskSequencer::getInstance().getBoolParam(SmcTaskSequencer::PARAM_TIMED_STDF_FILE_NAME); 
}

void Preferences::SetCloseStdfFileOn(int iEvent)  
{  
	smcASSERT(iEvent >=0 && iEvent < CSFO_EVENTS);
	SmcTaskSequencer::getInstance().setStringParam(SmcTaskSequencer::PARAM_CLOSE_STDF_FILES_ON, m_strCloseStdfFileOnEvtNames[iEvent]);
}

void Preferences::SetCloseStdfFileOn(const char* strEvent)  
{  
	SmcTaskSequencer::getInstance().setStringParam(SmcTaskSequencer::PARAM_CLOSE_STDF_FILES_ON, strEvent);
}


int Preferences::GetCloseStdfFileOn()  
{  
	const char* pchCloseStdfFileOn = SmcTaskSequencer::getInstance().getStringParam(SmcTaskSequencer::PARAM_CLOSE_STDF_FILES_ON);
	for(int i=0; i < CSFO_EVENTS; i++) 
		if(!strcmp(pchCloseStdfFileOn, m_strCloseStdfFileOnEvtNames[i]))
			return i;

	smcASSERT(false);
    throw std::runtime_error("smcASSERT");
}


wxString Preferences::GetAutoSummaryFileName(unsigned int optionalLoopNumber /*0*/)
{
    wxString strFileName;

    if(m_AsumOption == ASUM_OPT_NOAUTOSAVE)
    {
        return wxEmptyString;
    }

    if(!(m_bAsumUseStdFileName   ||   m_strAsumCustomFileName.IsEmpty()))
    {
        strFileName = m_strAsumCustomFileName;
    }
    else
    {
    
        // Generate standard name
        char* szPath = getenv("HOME");
        if(szPath)
        {
            strFileName << szPath << '/';
        }
    
        strFileName << "smcSummary_";
    
        wxDateTime tm = wxDateTime::Now();
        strFileName << tm.GetYear() << wxString::Format("%02d%02d%02d%02d%02d", tm.GetMonth() + 1, 
                                                        tm.GetDay(), tm.GetHour(), tm.GetMinute(), 
                                                        tm.GetSecond());
        if(optionalLoopNumber > 0)
        {
            strFileName << wxString::Format("_L%u", optionalLoopNumber);
        }
    }

    EnsureSummaryExtensionSet(strFileName, m_AsumFromat);

    return strFileName;
}

// SPR 161997
// check path permissons for SMC+ user
bool Preferences::checkPathPermission(const char* path, int &statError)
{
  statError = 0;
  struct stat statBuf;
  int stCode = stat(path, &statBuf);
  if (stCode == -1)
  {
    // new file case
    statError = errno;
    return false;
  }

  if (userIsFileOwner(statBuf))
  {
    return haveUserRW(statBuf);
  }

  if (isTheSameGroup(statBuf)) // user is in the file owner group
  {
    return haveGroupRW(statBuf);
  }

  return haveOtherRW(statBuf);
}


// SPR 161997
// select initial path  for SMC+ user
wxString Preferences::selectPath()
{
  int statError = 0;
  wxString selPath = ::wxGetCwd();
  bool cwdPerm = checkPathPermission(selPath.c_str(), statError);
  if (!cwdPerm)
  {
    uid_t realUid   = getuid();
    struct passwd* structPasswd = getpwuid(realUid);
    wxString  selPath = structPasswd->pw_dir;;
  }

  return  selPath;
}

/////////////////////////////////////////////////////////////////
// class PreferencesDlg
/////////////////////////////////////////////////////////////////

/*!
 * Preferences type definition
 */
#define ID_BTN_OK                               10001
#define ID_BTN_CANCEL                           10002
#define ID_CB_LASTSAVEDSESSION                  10003
#define ID_CB_USE_OUTLINE                       10004
#define ID_SPIN_EXP_COL                         10005
#define ID_RBTN_LEVELS                          10006
#define ID_RBTN_ALL                             10007
#define ID_CB_EXPANDALL                         10008
#define ID_RBTN_GROPSONLY                       10009
#define ID_SPIN_LOOPS                           10010
#define ID_CB_CONTONERROR                       10011
#define ID_PN_DV_LOG_FILES                      10012
#define ID_CB_DV_LOGTOFILE                      10013 
#define ID_CB_DV_USESTDFILENAME                 10014 
#define ID_EDT_DV_CUSTOMFILENAME                10015 
#define ID_BTN_DV_FILE_BROWSE                   10016
#define ID_PN_STDF_FILES                        10017 
#define ID_CB_TIMED_STDF_FILE_NAME              10018 
#define ID_RB_CLOSE_STDF_FILE_ON_JOB_UNLOAD     10019 
#define ID_RB_CLOSE_STDF_FILE_ON_END_LAST_LOOP  10020 
#define ID_RB_CLOSE_STDF_FILE_ON_END_LAST_TASK  10021
#define ID_PN_SUMMARY                           10030 
#define ID_RB_SAVE_SUMMARY_MODE                 10031 
#define ID_RB_SAVE_SUMMARY_FORMAT               10032 
#define ID_CB_SAVE_SUMMARY_USESTDFILENAME       10033 
#define ID_TXT_SAVE_SUMMARY_CUSTOMFILENAME      10034
#define ID_EDT_SAVE_SUMMARY_CUSTOMFILENAME      10035
#define ID_BTN_SAVE_SUMMARY_FILE_BROWSE         10036
#define ID_CB_SUMMARY_TO_DATAVIWER              10037
#define ID_PN_LOADBOARDS                        10038
#define ID_SP_LDB_NMB_LOADBOARDS_REQUIRED       10039
#define ID_CB_LDB_AUTO_PROCEED_AFT_PROMPT       10040
#define ID_CB_LDB_VERIFY_PRESENCE               10041
#define ID_CB_DLOG_USE_TARGET_IN_SIM            10042

#define ID_CHECKBOX_HALTONFAIL                  10043
#define ID_CHECKBOX_FACTORYMODE                 10044
#define ID_CHECKBOX_CHRCTRZTNMODE               10045

#define ID_BTN_DV_BROWSE_PATH                   10046
#define ID_EDT_DV_PATH_STDFILENAME               10047

#define ID_CB_APPEND_DATALOGFILE              10048

#define ID_PN_SAVED_SETUP                     10049
#define ID_CB_LD_SAVEDSETUPFROMFILE           10050
#define ID_EDT_SAVEDSETUPFROMFILE             10051
#define ID_BTN_SAVEDSETUP_FILE_BROWSE         10052

//#define ID_BTN_APPLY 10009


IMPLEMENT_DYNAMIC_CLASS( PreferencesDlg, wxDialog )

/*!
 * PreferencesDlg event table definition
 */

BEGIN_EVENT_TABLE( PreferencesDlg, wxDialog )
    EVT_CLOSE(PreferencesDlg::OnClose)
    EVT_BUTTON( ID_BTN_OK, PreferencesDlg::OnBtnOkClick )
//    EVT_BUTTON( ID_BTN_APPLY, PreferencesDlg::OnBtnApplyClick )
    EVT_BUTTON( ID_BTN_CANCEL, PreferencesDlg::OnBtnCancelClick )
    EVT_BUTTON( ID_BTN_DV_FILE_BROWSE, PreferencesDlg::OnBtnDvFileBrowse )
    EVT_BUTTON( ID_BTN_SAVE_SUMMARY_FILE_BROWSE, PreferencesDlg::OnBtnAutoSummaryFileBrowse )

    EVT_UPDATE_UI(ID_BTN_DV_FILE_BROWSE, PreferencesDlg::UI_DvSetCustomFile)
    EVT_UPDATE_UI(ID_EDT_DV_CUSTOMFILENAME, PreferencesDlg::UI_DvSetCustomFile)
    EVT_UPDATE_UI(ID_CB_DV_USESTDFILENAME, PreferencesDlg::UI_DvCustomFile)
    EVT_UPDATE_UI(ID_CB_APPEND_DATALOGFILE, PreferencesDlg::UI_DvAppendDatalogFile)
    
    EVT_BUTTON( ID_BTN_DV_BROWSE_PATH, PreferencesDlg::OnBtnDvBrowsePath )
    EVT_UPDATE_UI(ID_BTN_DV_BROWSE_PATH, PreferencesDlg::UI_DvSetPathStdFile)
    EVT_UPDATE_UI(ID_EDT_DV_PATH_STDFILENAME, PreferencesDlg::UI_DvSetPathStdFile)
    
    EVT_UPDATE_UI(ID_SPIN_EXP_COL, PreferencesDlg::OnExpColUi)
    EVT_UPDATE_UI(ID_CB_EXPANDALL, PreferencesDlg::OnShowAllRdbxUi)
    EVT_UPDATE_UI(ID_PN_DV_LOG_FILES, PreferencesDlg::UI_DisableIfTesterBusy)
    EVT_UPDATE_UI(ID_PN_STDF_FILES, PreferencesDlg::UI_StdfFiles)
    EVT_UPDATE_UI(ID_SPIN_LOOPS, PreferencesDlg::UI_DisableIfTesterBusy)
    EVT_UPDATE_UI(ID_CB_CONTONERROR, PreferencesDlg::UI_DisableIfTesterBusy)
    EVT_UPDATE_UI(ID_CB_TIMED_STDF_FILE_NAME, PreferencesDlg::UI_DisableIfTesterBusy)
    EVT_UPDATE_UI(ID_RB_CLOSE_STDF_FILE_ON_JOB_UNLOAD, PreferencesDlg::UI_StdfCloseOn)

    EVT_UPDATE_UI(ID_PN_SUMMARY, PreferencesDlg::UI_DisableIfTesterBusy)
    EVT_UPDATE_UI(ID_RB_SAVE_SUMMARY_FORMAT, PreferencesDlg::UI_ASumActive)
    EVT_UPDATE_UI(ID_CB_SAVE_SUMMARY_USESTDFILENAME, PreferencesDlg::UI_ASumActive)
    EVT_UPDATE_UI(ID_TXT_SAVE_SUMMARY_CUSTOMFILENAME, PreferencesDlg::UI_ASumCustomFileOn)
    EVT_UPDATE_UI(ID_EDT_SAVE_SUMMARY_CUSTOMFILENAME, PreferencesDlg::UI_ASumCustomFileOn)
    EVT_UPDATE_UI(ID_BTN_SAVE_SUMMARY_FILE_BROWSE,    PreferencesDlg::UI_ASumCustomFileOn)
    EVT_UPDATE_UI(ID_PN_LOADBOARDS, PreferencesDlg::UI_DisableIfTesterBusy)
    EVT_UPDATE_UI(ID_SP_LDB_NMB_LOADBOARDS_REQUIRED, PreferencesDlg::UI_NmbLoadboardsRequired)
    
    EVT_UPDATE_UI(ID_PN_SAVED_SETUP, PreferencesDlg::UI_DisableIfTesterBusy)
    EVT_UPDATE_UI(ID_EDT_SAVEDSETUPFROMFILE, PreferencesDlg::UI_LdPrefSetFileName)
    EVT_BUTTON(ID_BTN_SAVEDSETUP_FILE_BROWSE, PreferencesDlg::OnBtnLdPrefFileBrowse )
    EVT_UPDATE_UI(ID_BTN_SAVEDSETUP_FILE_BROWSE, PreferencesDlg::UI_LdPrefSetFileName)
    
    EVT_CHECKBOX( ID_CHECKBOX_HALTONFAIL, PreferencesDlg::OnHaltOnFail )
    EVT_UPDATE_UI( ID_CHECKBOX_HALTONFAIL, PreferencesDlg::OnHaltOnFailUi )
    EVT_CHECKBOX( ID_CHECKBOX_FACTORYMODE, PreferencesDlg::OnFactoryMode )
    EVT_UPDATE_UI( ID_CHECKBOX_FACTORYMODE, PreferencesDlg::OnFactoryModeUi )
    EVT_CHECKBOX( ID_CHECKBOX_CHRCTRZTNMODE, PreferencesDlg::OnCharacterizationMode )
    EVT_UPDATE_UI( ID_CHECKBOX_CHRCTRZTNMODE, PreferencesDlg::OnCharacterizationModeUi )

    //EVT_BUTTON( ID_OPTDLG_BUTTON_OK, PreferencesDlg::OnButtonOkClicked )
    //EVT_CLOSE(PreferencesDlg::OnClose)

    
    
END_EVENT_TABLE()

/*!
 * PreferencesDlg constructors
 */

PreferencesDlg::PreferencesDlg()
{
    Init();
}

PreferencesDlg::PreferencesDlg( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, signed int style )
	: m_spNmbLbdsRequired(NULL)
	, m_cbAutoProceedAfterPrompt(NULL)
	, m_cbVerifyLbPresence(NULL)
{
    Create(parent, id, caption, pos, size, style);
    Init();
}

/*!
 * PreferencesDlg creator
 */

bool PreferencesDlg::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, signed int style )
{
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
    return true;
}

/*!
 * PreferencesDlg destructor
 */

PreferencesDlg::~PreferencesDlg()
{
}

/*!
 * Member initialisation 
 */

void PreferencesDlg::Init()
{
	// Common
	m_spMaxLoops->SetValue(Preferences::GetMaxLoops());
	m_cbUseOutlinedChecks->SetValue(Preferences::GetUseOutlinedChecks());
	m_cbContOnError->SetValue(Preferences::GetContOnErrorCB());
	m_cbDisplayAllIfTophat->SetValue(Preferences::GetDisplayAllIfTophatCB());

	// Task groups
	m_cbExpandAll->SetValue(Preferences::GetExpandAllCB());
	m_rbExpCol->SetValue(Preferences::GetExpColLevelRB());
	m_spExpCol->SetValue(Preferences::GetExpandCollapsLevel());
	m_rbAll->SetValue(Preferences::GetExpandAll());	
	m_rbShowGroup->SetValue(Preferences::GetShowGroups());

	// Dataviewer logs
	m_cbDvOutputToFile->SetValue(Preferences::GetDvOutputToFile());
	m_cbAppendToDatalogFile->SetValue(Preferences::GetDvAppendToDatalogFile());
	m_cbDvPathStdFilename->SetValue(Preferences::GetDvUseStdFileName());
	//	m_cbRunMandatoryTasksAfterStop->SetValue(Preferences::GetRunMandatoryTasksAfterStop());

	// Datalog Preferences
	m_cbDLogUseTargetInSim->SetValue(Preferences::GetDLogUseTargetInSim());
	// Set Preferences in CAP utlrt.DCV.GUIOPTIONS.PREFERENCES.DLogUseTargetInSim
	SmcPreferencesClient::getInstance().SetDLogUseTargetInSim( Preferences::GetDLogUseTargetInSim() ); 
																									  
	SmcMainFrame* pMainFrame = SmcMainFrame::GetInstance();
	smcASSERT(pMainFrame);

	// STDF files
	// SPR 143420 - It is OK to look at the STDF preferences while busy, but you can't change them.
	m_cbTimedStdfFileName->SetValue(Preferences::GetTimedStdfFileName());
	m_rbBxCloseStdfFileOn->SetSelection(Preferences::GetCloseStdfFileOn());	

	// Summary
	m_rbBxAutoSaveSummaryModes->SetSelection(Preferences::GetAutoSummaryMode());
	m_rbBxAutoSaveSummaryFormat->SetSelection(Preferences::GetAutoSummaryFileFormat());
	m_cbAutoSumUseStdFilename->SetValue(Preferences::GetAutoSummaryUseStdFileName()
                                        ||   Preferences::GetAutoSummaryCustomFileName().IsEmpty());
    m_edtAutoSumCustomFilename->SetValue(Preferences::GetAutoSummaryCustomFileName());
	m_cbPrintSumToDataviewer->SetValue(Preferences::GetSummaryToDataviwer());

	// Loadboards    
	if(m_spNmbLbdsRequired)
	{
		m_spNmbLbdsRequired->SetValue(Preferences::GetNmbLoadboardsRequired());
	}
	if(SmcTesterConfig::getInstance().systemConfigurator() != SmcTesterConfig::SC_XSERIES
		|| SmcRoleManager::getInstance().GetDiagRole() == UDS::ENG_DEV)
	{  
		m_cbAutoProceedAfterPrompt->SetValue(Preferences::GetLdbAutoProceedAfterPrompt());
	}
	if(m_cbVerifyLbPresence)
		m_cbVerifyLbPresence->SetValue(Preferences::GetVerifyLbPresence());
	
	m_cbSavedSetup->SetValue(Preferences::GetLdPrefOption());
}

/*!
 * Control creation for PreferencesDlg
 */
void PreferencesDlg::CreateControls()
{    
    PreferencesDlg* itemDialog1 = this;

    wxBoxSizer* mainVertSizer = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(mainVertSizer);

    wxPanel* pDecorativePanel = new wxPanel(itemDialog1, wxID_ANY, wxDefaultPosition, wxDefaultSize, 
                                            wxBORDER_SIMPLE);
    mainVertSizer->Add(pDecorativePanel, 0, +wxEXPAND|wxALL, 0);

    wxBoxSizer* treebookVertSizer = new wxBoxSizer(wxVERTICAL);
    pDecorativePanel->SetSizer(treebookVertSizer);

#ifdef PREF_DLG_TREEBOOK
    m_pTreebook = new wxTreebook(pDecorativePanel, wxID_ANY);
#else
    m_pTreebook = new wxNotebook(pDecorativePanel, wxID_ANY);
#endif

    treebookVertSizer->Add(m_pTreebook, 0, +wxEXPAND|wxALL, 0);

    //  "Common" treebook page
    wxPanel* commonPage = new wxPanel(m_pTreebook);
    wxBoxSizer* itemBoxSizerCommon = new wxBoxSizer(wxVERTICAL);
    commonPage->SetSizer(itemBoxSizerCommon);

	// Spinbox: Max displayed loops
    wxBoxSizer* itemBoxSizer115 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizerCommon->Add(itemBoxSizer115, 0, +wxGROW|wxLEFT|wxTOP|wxBOTTOM, 5);

    wxBoxSizer* itemBoxSizer13 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizerCommon->Add(itemBoxSizer13, 0, +wxGROW|wxLEFT|wxTOP|wxBOTTOM, 5);

    wxStaticText* itemStaticText14 = new wxStaticText( commonPage, wxID_STATIC, _("Max displayed loops"), wxDefaultPosition, wxDefaultSize, wxALIGN_LEFT );
    itemBoxSizer13->Add(itemStaticText14, 0, +wxALIGN_CENTER_VERTICAL|wxALL|wxADJUST_MINSIZE, 5);

    itemBoxSizer13->Add(18, 5, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_spMaxLoops = new wxSpinCtrl( commonPage, ID_SPIN_LOOPS, _T("1"), wxDefaultPosition, wxDefaultSize, wxSP_ARROW_KEYS, 1, 100, 0 );
    itemBoxSizer13->Add(m_spMaxLoops, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5);

    // Checkbox: Use outlined check boxes in trees
    wxBoxSizer* sizerOutlineCheck = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizerCommon->Add(sizerOutlineCheck, 0, +wxGROW|wxLEFT|wxTOP|wxBOTTOM, 5);

    m_cbUseOutlinedChecks = new wxCheckBox( commonPage, ID_CB_USE_OUTLINE, _T("Use outlined check boxes in trees"), wxDefaultPosition, wxDefaultSize, 0 );
    sizerOutlineCheck->Add(m_cbUseOutlinedChecks, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5);

    // Checkbox: Continue on error
    wxBoxSizer* itemBoxSizer113 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizerCommon->Add(itemBoxSizer113, 0, +wxGROW|wxLEFT|wxTOP|wxBOTTOM, 5);

    m_cbContOnError = new wxCheckBox( commonPage, ID_CB_CONTONERROR, _T("Continue on error"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer113->Add(m_cbContOnError, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5);

    // Checkbox: if Tophat presents, Display All Tasks 
    wxBoxSizer* itemBoxSizer114 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizerCommon->Add(itemBoxSizer114, 0, +wxGROW|wxLEFT|wxTOP|wxBOTTOM, 5);

    m_cbDisplayAllIfTophat = new wxCheckBox( commonPage, ID_CB_CONTONERROR, _T("Display tasks when Tophat is installed"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer114->Add(m_cbDisplayAllIfTophat, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5);

    // Added three check boxes from Options dialog
    wxBoxSizer* itemBoxSizer116 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizerCommon->Add(itemBoxSizer116, 0, +wxGROW|wxLEFT|wxTOP|wxBOTTOM, 5);
    m_ChkHaltOnFail = new wxCheckBox( commonPage, ID_CHECKBOX_HALTONFAIL, _("Halt on Fail"), wxDefaultPosition, wxDefaultSize, 0 );
    InitHaltOnFail();
    itemBoxSizer116->Add(m_ChkHaltOnFail, 0, +wxALIGN_LEFT|wxALL, 5);

    if(SmcRoleManager::getInstance().IsFeatureAllowed(eFactoryMode))
    {
        wxBoxSizer* itemBoxSizer = new wxBoxSizer(wxHORIZONTAL);
        itemBoxSizerCommon->Add(itemBoxSizer, 0, +wxGROW|wxLEFT|wxTOP|wxBOTTOM, 5);
        m_ChkFactoryMode = new wxCheckBox( commonPage, ID_CHECKBOX_FACTORYMODE, _("Factory Mode"), wxDefaultPosition, wxDefaultSize, 0 );
        InitFactoryMode();
        itemBoxSizer->Add(m_ChkFactoryMode, 0, +wxALIGN_LEFT|wxALL, 5);
    }

    if(SmcRoleManager::getInstance().IsFeatureAllowed(eCharacterizationMode))
    {
        wxBoxSizer* itemBoxSizer = new wxBoxSizer(wxHORIZONTAL);
        itemBoxSizerCommon->Add(itemBoxSizer, 0, +wxGROW|wxLEFT|wxTOP|wxBOTTOM, 5);
        m_ChkCharacterizationMode = new wxCheckBox( commonPage, ID_CHECKBOX_CHRCTRZTNMODE, _("Characterization Mode"), wxDefaultPosition, wxDefaultSize, 0 );
        m_ChkCharacterizationMode->SetValue(m_bCharacterizationMode);
        itemBoxSizer->Add(m_ChkCharacterizationMode, 0, +wxALIGN_LEFT|wxALL, 5);
    }

    wxBoxSizer* itemBoxSizer119 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizerCommon->Add(itemBoxSizer119, 0, +wxGROW|wxLEFT|wxTOP|wxBOTTOM, 5);

//    m_cbRunMandatoryTasksAfterStop = new wxCheckBox( commonPage, ID_CB_CONTONERROR, _T("Run mandatory tasks after Stop"), wxDefaultPosition, wxDefaultSize, 0 );
//    itemBoxSizer114->Add(m_cbRunMandatoryTasksAfterStop, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_pTreebook->AddPage(commonPage, _("Common"));

    if(SmcRoleManager::getInstance().IsFeatureAllowed(eTophatTasks))
       m_cbDisplayAllIfTophat->Show();
    else
       m_cbDisplayAllIfTophat->Hide();


    //  "Initial display of task groups" treebook page
    wxPanel* initDspPage = new wxPanel(m_pTreebook);
    wxBoxSizer* sizerInitDsp = new wxBoxSizer(wxVERTICAL);
    initDspPage->SetSizer(sizerInitDsp);

    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxHORIZONTAL);
    sizerInitDsp->Add(itemBoxSizer7, 0, +wxGROW|wxALL, 5);

    m_rbAll = new wxRadioButton( initDspPage, ID_RBTN_ALL, _("All"), wxDefaultPosition, wxDefaultSize, 0 );
    m_rbAll->SetValue(true);
    itemBoxSizer7->Add(m_rbAll, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_cbExpandAll = new wxCheckBox( initDspPage, ID_CB_EXPANDALL, _T("Expand/Collapse"), wxDefaultPosition, wxDefaultSize, 0 );
    m_cbExpandAll->SetValue(true);
    itemBoxSizer7->Add(m_cbExpandAll, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer4 = new wxBoxSizer(wxHORIZONTAL);
    sizerInitDsp->Add(itemBoxSizer4, 0, +wxGROW|wxALL, 5);

    m_rbExpCol = new wxRadioButton( initDspPage, ID_RBTN_LEVELS, _("Expand/Collapse level"), wxDefaultPosition, wxDefaultSize, 0 );
    m_rbExpCol->SetValue(false);
    itemBoxSizer4->Add(m_rbExpCol, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_spExpCol = new wxSpinCtrl( initDspPage, ID_SPIN_EXP_COL, _T("0"), wxDefaultPosition, wxDefaultSize, wxSP_ARROW_KEYS, 0, 10000000, 0 );
    itemBoxSizer4->Add(m_spExpCol, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer10 = new wxBoxSizer(wxHORIZONTAL);
    sizerInitDsp->Add(itemBoxSizer10, 0, +wxGROW|wxALL, 5);

    m_rbShowGroup = new wxRadioButton( initDspPage, ID_RBTN_GROPSONLY, _("Show groups only"), wxDefaultPosition, wxDefaultSize, 0 );
    m_rbShowGroup->SetValue(false);
    itemBoxSizer10->Add(m_rbShowGroup, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_pTreebook->AddPage(initDspPage, _("Task groups"));


    // "Dataviewer logs" treebook page
    // Dataviewer log output to file
    wxPanel* dataviewerPage = new wxPanel(m_pTreebook,ID_PN_DV_LOG_FILES);
    wxBoxSizer* szrDvOut = new wxBoxSizer(wxVERTICAL);
    dataviewerPage->SetSizer(szrDvOut);

    // Output to file
    m_cbDvOutputToFile = new wxCheckBox(dataviewerPage, ID_CB_DV_LOGTOFILE, "Output to file:", wxDefaultPosition, wxDefaultSize, 0 );
    szrDvOut->Add(m_cbDvOutputToFile, 0, +wxEXPAND|wxALL, 5);

    // Testbox and Browsebutton: Use standard file naming ($HOME/smc[date][time]) 
    wxBoxSizer* szrFileName = new wxBoxSizer(wxHORIZONTAL);
    szrDvOut->Add(szrFileName, 0, wxEXPAND, 0);

    m_strDvCustomFilename = Preferences::GetDvCustomFileName();
    m_edtDvCustomFilename = new wxTextCtrl(dataviewerPage, ID_EDT_DV_CUSTOMFILENAME, m_strDvCustomFilename, wxDefaultPosition, wxDefaultSize, 0 );
    szrFileName->Add(m_edtDvCustomFilename, 1, +wxEXPAND|wxALL, 5);

    m_btnDvBrowse = new wxButton(dataviewerPage, ID_BTN_DV_FILE_BROWSE, "...", wxDefaultPosition, wxSize(25, -1), 0 );
    szrFileName->Add(m_btnDvBrowse, 0, +wxEXPAND|wxALL, 5);

    m_cbAppendToDatalogFile = new wxCheckBox(dataviewerPage, ID_CB_APPEND_DATALOGFILE, "Append to log file, do not create backup files", wxDefaultPosition, wxDefaultSize, 0 );
    szrDvOut->Add(m_cbAppendToDatalogFile, 0, +wxEXPAND|wxALL, 5);

    m_cbDvPathStdFilename = new wxCheckBox(dataviewerPage, ID_CB_DV_USESTDFILENAME, "Use standard file naming (PATH/smc[date][time].txt)", wxDefaultPosition, wxDefaultSize, 0 );
    szrDvOut->Add(m_cbDvPathStdFilename, 0, +wxEXPAND|wxALL, 5);

    wxBoxSizer* szrPathStdFile = new wxBoxSizer(wxHORIZONTAL);
    szrDvOut->Add(szrPathStdFile, 0, wxEXPAND, 0);
    
    wxStaticText* pText = new wxStaticText(dataviewerPage, wxID_STATIC, "  PATH", wxDefaultPosition, wxDefaultSize, wxALIGN_LEFT );
    szrPathStdFile->Add(pText, 0, +wxALIGN_CENTER_VERTICAL|wxALL|wxADJUST_MINSIZE, 5);
    m_strDvPathStdFilename = Preferences::GetDvPathStdFileName();
    m_edtDvPathStdFilename = new wxTextCtrl(dataviewerPage, ID_EDT_DV_PATH_STDFILENAME, m_strDvPathStdFilename, wxDefaultPosition, wxDefaultSize, 0 );
    szrPathStdFile->Add(m_edtDvPathStdFilename, 1, +wxEXPAND|wxALL, 5);

    m_btnDvBrowsePath = new wxButton(dataviewerPage, ID_BTN_DV_BROWSE_PATH, "...", wxDefaultPosition, wxSize(25, -1), 0 );
    szrPathStdFile->Add(m_btnDvBrowsePath, 0, +wxEXPAND|wxALL, 5);
    
    // Checkbox: Datalog target value when simulating
    m_cbDLogUseTargetInSim = new wxCheckBox( dataviewerPage, ID_CB_DLOG_USE_TARGET_IN_SIM, _T("Datalog target value when simulating"), wxDefaultPosition, wxDefaultSize, 0 );
    szrDvOut->Add(m_cbDLogUseTargetInSim, 0, +wxEXPAND|wxALL, 5);

    m_pTreebook->AddPage(dataviewerPage, _("Dataviewer logs"));




    //  "STDF files" treebook page
    wxPanel* stdfFilesPage = new wxPanel(m_pTreebook,ID_PN_STDF_FILES);
    wxBoxSizer* szrStdfFiles = new wxBoxSizer(wxVERTICAL);
    stdfFilesPage->SetSizer(szrStdfFiles);

    m_cbTimedStdfFileName = new wxCheckBox( stdfFilesPage, ID_CB_TIMED_STDF_FILE_NAME, _T("Timed Stdf File Name"), wxDefaultPosition, wxDefaultSize, 0 );
    szrStdfFiles->Add(m_cbTimedStdfFileName, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5);
//
    m_rbBxCloseStdfFileOn = new wxRadioBox( stdfFilesPage, ID_RB_CLOSE_STDF_FILE_ON_JOB_UNLOAD, wxT("Close Timed Stdf Files On"), wxDefaultPosition, wxDefaultSize, 3, Preferences::m_strCloseStdfFileOnEvtShow, 3, wxRA_SPECIFY_ROWS );
    szrStdfFiles->Add( m_rbBxCloseStdfFileOn, 0, +wxGROW|wxLEFT|wxTOP|wxBOTTOM, 5 );

    m_pTreebook->AddPage(stdfFilesPage, _("STDF files"));


    //  "Auto Summary" treebook page
    wxPanel* summaryPage = new wxPanel(m_pTreebook, ID_PN_SUMMARY);
    wxBoxSizer* szrBoxSizerSummary = new wxBoxSizer(wxVERTICAL);
    summaryPage->SetSizer(szrBoxSizerSummary);

    m_rbBxAutoSaveSummaryModes = new wxRadioBox(summaryPage, ID_RB_SAVE_SUMMARY_MODE, 
                                               wxT("Save summary file on:"), 
                                               wxDefaultPosition, wxDefaultSize, 
                                               Preferences::ASUM_OPT_TOTAL, 
                                               Preferences::m_strAutoSaveSummaryModes, 
                                               Preferences::ASUM_OPT_TOTAL, wxRA_SPECIFY_ROWS);
    szrBoxSizerSummary->Add( m_rbBxAutoSaveSummaryModes, 0, +wxGROW|wxALL, 5 );

    m_rbBxAutoSaveSummaryFormat = new wxRadioBox(summaryPage, ID_RB_SAVE_SUMMARY_FORMAT, 
                                                 wxT("MS Excell file format:"), 
                                                 wxDefaultPosition, wxDefaultSize, 
                                                 Preferences::ASUM_FMT_TOTAL, 
                                                 Preferences::m_strAutoSaveSummaryFormats, 
                                                 Preferences::ASUM_FMT_TOTAL,
                                                 wxRA_SPECIFY_COLS);
    szrBoxSizerSummary->Add( m_rbBxAutoSaveSummaryFormat, 0, +wxGROW|wxALL, 5 );

    m_cbAutoSumUseStdFilename = new wxCheckBox(summaryPage, ID_CB_SAVE_SUMMARY_USESTDFILENAME, 
                                               "Use standard file naming ($HOME/smcSummary[date][time])", 
                                               wxDefaultPosition, wxDefaultSize, 0 );
    szrBoxSizerSummary->Add(m_cbAutoSumUseStdFilename, 0, +wxEXPAND|wxALL, 5);

    m_txtCustomFileName = new wxStaticText(summaryPage, ID_TXT_SAVE_SUMMARY_CUSTOMFILENAME,
                                           "User defined summary file:", 
                                           wxDefaultPosition, wxDefaultSize, wxALIGN_LEFT );
    szrBoxSizerSummary->Add(m_txtCustomFileName, 0, +wxEXPAND|wxALL, 5);

    wxBoxSizer* szrSumFileName = new wxBoxSizer(wxHORIZONTAL);
    szrBoxSizerSummary->Add(szrSumFileName, 0, wxEXPAND, 0);

    m_strAutoSumCustomFilename = Preferences::GetAutoSummaryCustomFileName();
    m_edtAutoSumCustomFilename = new wxTextCtrl(summaryPage, ID_EDT_SAVE_SUMMARY_CUSTOMFILENAME, 
                                                m_strAutoSumCustomFilename, 
                                                wxDefaultPosition, wxDefaultSize, 0 );
    szrSumFileName->Add(m_edtAutoSumCustomFilename, 1, +wxEXPAND|wxALL, 5);

    m_btnAutoSumFileBrowse = new wxButton(summaryPage, ID_BTN_SAVE_SUMMARY_FILE_BROWSE, 
                                          "...", wxDefaultPosition, wxSize(25, -1), 0 );
    szrSumFileName->Add(m_btnAutoSumFileBrowse, 0, +wxEXPAND|wxALL, 5);


    wxBoxSizer* szrSumToDV = new wxBoxSizer(wxHORIZONTAL);
    szrBoxSizerSummary->Add(szrSumToDV, 0, wxEXPAND, 0);

    m_cbPrintSumToDataviewer = new wxCheckBox(summaryPage, ID_CB_SUMMARY_TO_DATAVIWER, 
                                              "Enable summary output to Dataviewer", 
                                              wxDefaultPosition, wxDefaultSize, 0 );
    szrSumToDV->Add(m_cbPrintSumToDataviewer, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_pTreebook->AddPage(summaryPage, _("Summary"));
    
    int nmbCages = SmcTesterConfig::getInstance().bucketLbNumber();

    if(nmbCages > 0) {
        // Add "Loadboards" page to the treebook
        wxPanel* loadboardsPage = new wxPanel(m_pTreebook,ID_PN_LOADBOARDS);
        wxBoxSizer* szrLoadboards = new wxBoxSizer(wxVERTICAL);
        loadboardsPage->SetSizer(szrLoadboards);
    
        if (strcmp(SmcTesterConfig::getInstance().systemTypeName(), "VTAP") != 0)   //SPR162192 Remove the option of "Number of simultaneous loadboards required" from the loadBoard preferences if VTAP system is detected
        { 
            wxBoxSizer* szrNmbLdbs = new wxBoxSizer(wxHORIZONTAL);
    
            wxStaticText* pText = new wxStaticText( loadboardsPage, wxID_STATIC, "Number of simultaneous loadboards required:", wxDefaultPosition, wxDefaultSize, wxALIGN_LEFT );
            szrNmbLdbs->Add(pText, 0, +wxALIGN_CENTER_VERTICAL|wxALL|wxADJUST_MINSIZE, 5);
    
            int max = nmbCages; 
            int min = max==1 ? 0:1;
            int initial = min;
            m_spNmbLbdsRequired = new wxSpinCtrl( loadboardsPage, ID_SP_LDB_NMB_LOADBOARDS_REQUIRED, _T("1"), wxDefaultPosition, wxDefaultSize, wxSP_ARROW_KEYS, min, max, initial );
            szrNmbLdbs->Add(m_spNmbLbdsRequired, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5);
    
            szrLoadboards->Add(szrNmbLdbs, 0, wxEXPAND, 5);
        }
     
        if(SmcTesterConfig::getInstance().systemConfigurator() != SmcTesterConfig::SC_XSERIES
            || SmcRoleManager::getInstance().GetDiagRole() == UDS::ENG_DEV)
        {
            m_cbAutoProceedAfterPrompt = new wxCheckBox(loadboardsPage, ID_CB_LDB_AUTO_PROCEED_AFT_PROMPT, "Proceed automatically after prompt", wxDefaultPosition, wxDefaultSize, 0 );
            szrLoadboards->Add(m_cbAutoProceedAfterPrompt, 0, +wxEXPAND|wxALL, 5);
        }
        else
        {
            Preferences::SetLdbAutoProceedAfterPrompt(false);
        }
		

        if(SmcRoleManager::getInstance().IsFeatureAllowed(eVerifyLbPresence))
        {
            m_cbVerifyLbPresence = new wxCheckBox(loadboardsPage, ID_CB_LDB_VERIFY_PRESENCE, "Verify Loadboard Presence", wxDefaultPosition, wxDefaultSize, 0 );
            szrLoadboards->Add(m_cbVerifyLbPresence, 0, +wxEXPAND|wxALL, 5);
        }
    
        m_pTreebook->AddPage(loadboardsPage, "Loadboards");
    }
    
    // "Load Saved Setup" treebook page
    wxPanel* loadSavedSetupPage = new wxPanel(m_pTreebook,ID_PN_SAVED_SETUP);
    wxBoxSizer* szrLoadPref = new wxBoxSizer(wxVERTICAL);
    loadSavedSetupPage->SetSizer(szrLoadPref);

    // Load Saved Setup from file
    m_cbSavedSetup = new wxCheckBox(loadSavedSetupPage, ID_CB_LD_SAVEDSETUPFROMFILE, "Load from file:", wxDefaultPosition, wxDefaultSize, 0 );
    szrLoadPref->Add(m_cbSavedSetup, 0, +wxEXPAND|wxALL, 5);

    // Textbox and browse button
    wxBoxSizer* szrLoadPrefFileName = new wxBoxSizer(wxHORIZONTAL);
    szrLoadPref->Add(szrLoadPrefFileName, 0, wxEXPAND, 0);

    m_strSavedSetupFileName = Preferences::GetLoadPrefFileName();
    m_edtSavedSetupFilename = new wxTextCtrl(loadSavedSetupPage, ID_EDT_SAVEDSETUPFROMFILE,
        m_strSavedSetupFileName, wxDefaultPosition, wxDefaultSize, 0 );
    szrLoadPrefFileName->Add(m_edtSavedSetupFilename, 1, +wxEXPAND|wxALL, 5);

    m_btnSavedSetupBrowse = new wxButton(loadSavedSetupPage, ID_BTN_SAVEDSETUP_FILE_BROWSE, "...", wxDefaultPosition, wxSize(25, -1), 0 );
    szrLoadPrefFileName->Add(m_btnSavedSetupBrowse, 0, +wxEXPAND|wxALL, 5);
    
    m_pTreebook->AddPage(loadSavedSetupPage, _("Load Saved Setup"));

//  Buttons located out of treebook pages area 
    wxBoxSizer* sizerButtons = new wxBoxSizer(wxHORIZONTAL);
    mainVertSizer->Add(sizerButtons, 0, +wxALIGN_CENTER_HORIZONTAL|wxTOP|wxBOTTOM, 5);

    wxButton* itemButton19 = new wxButton( itemDialog1, ID_BTN_OK, _("Ok"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton19->SetDefault();
    sizerButtons->Add(itemButton19, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton21 = new wxButton( itemDialog1, ID_BTN_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    sizerButtons->Add(itemButton21, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5);

}


void PreferencesDlg::OnClose(wxCloseEvent& event)
{
    Destroy();
}

void PreferencesDlg::OnBtnOkClick(wxCommandEvent& event)
{
    wxString strError;
    size_t ndxPage;
    wxWindow* pFailedDataCtrl = CheckDataVaidity(ndxPage, strError);
    if(pFailedDataCtrl)
    {
        m_pTreebook->ChangeSelection(ndxPage);

        ::wxMessageBox(strError);
        pFailedDataCtrl->SetFocus();

        return;
    }

    // All data are ok.

    SaveChanges();

    SetReturnCode(wxID_OK);
    Close();
}
/*
void PreferencesDlg::OnBtnApplyClick(wxCommandEvent& event)
{
    SaveChanges();
}
*/
void PreferencesDlg::OnBtnCancelClick(wxCommandEvent& event)
{
    SetReturnCode(wxID_CANCEL);
    Close();
}

void PreferencesDlg::OnExpColUi(wxUpdateUIEvent& event)
{
    event.Enable(m_rbExpCol->GetValue());
}

void PreferencesDlg::OnShowAllRdbxUi(wxUpdateUIEvent& event)
{
    event.Enable(m_rbAll->GetValue());
}

void PreferencesDlg::OnBtnDvFileBrowse(wxCommandEvent& event)
{
    wxString strErr;
    wxString strPath, strName = m_strDvCustomFilename;
    do
    {
        if(!strErr.IsEmpty())
        {
            ::wxMessageBox(strErr, "Error choosing log file");
        }

        if(!strName.IsEmpty())
        {
            strPath = ::wxPathOnly(strName);
            strName = strName.Mid(strPath.Length() + 1);
        }
        wxGenericFileDialog dfile(this, "Set log file...", strPath, strName, 
                                  "All files (*.*)|*.*", wxFD_OPEN, wxDefaultPosition);

        if(dfile.ShowModal() == wxID_OK)
        {
            strName = dfile.GetPath();
        }
        else
        {
            strName.Empty();
        }

    } while(!(strName.IsEmpty()  ||  CheckForValidDvFile(strName, strErr))); 

    if(!strName.IsEmpty())
    {
        m_strDvCustomFilename = strName;
        m_edtDvCustomFilename->SetValue(m_strDvCustomFilename);
    }
}

bool PreferencesDlg::CheckForValidDvFile(const wxString& strFile, wxString& strErr)
{

    // sources of this function are changed according SPR 161997 request
    if(::wxDirExists(strFile))
    {
      strErr = strFile + ": is a directory\n Should be a plain file";
      return false;
    }

    struct stat st;
    bool isOk = true;
    int statError;
    if(::wxFileExists(strFile))
    {
      isOk = Preferences::checkPathPermission(strFile.c_str(), statError);
        if( statError != 0)
        {
          strErr = "Cannot open file for writing.";
          return false;
        }
        if (!isOk)
        {
            strErr = strFile + ": Permission denied\n"
              "Datalog file must have r+w permission for user";
            return false;
        }
    }
    else  // new file
    {
      // full path is checked
        wxString strPath = ::wxPathOnly(strFile);
      if(!::wxDirExists(strPath))
        {
        strErr = strPath + "\nPath does not exist";
        return false;
        }
    
      isOk =  Preferences::checkPathPermission(strPath.c_str(), statError);
      if (!isOk)
      {
        strErr = strPath + ": Permission denied\n"
          "Directory must have r+w permission for user";
        return false;
      }
    }

    Preferences::SetDvCustomFileName(strFile);
    strErr.Empty();
    return true;
}


void PreferencesDlg::OnBtnDvBrowsePath(wxCommandEvent& event)
{
    wxString strErr;
    wxString strPath = m_strDvPathStdFilename;

    do
    {
        if(!strErr.IsEmpty())
        {
            ::wxMessageBox(strErr, "Error choosing log file");
        }

        wxGenericDirDialog dDir(this, "Set log path...", strPath,  
                                   wxDD_DEFAULT_STYLE);

        if(dDir.ShowModal() == wxID_OK)
        {
            strPath = dDir.GetPath();
        }
        else
        {
            strPath.Empty();
        }

    } while(!(strPath.IsEmpty()  ||  CheckForValidDvPath(strPath, strErr))); 

    if(!strPath.IsEmpty())
    {
        m_strDvPathStdFilename = strPath;
        m_edtDvPathStdFilename->SetValue(m_strDvPathStdFilename);
    }
}

bool PreferencesDlg::CheckForValidDvPath(const wxString& strPath, wxString& strErr)
{
  // sources of this function are changed according SPR 161997 request
    if(::wxDirExists(strPath))
    {
      int statError;
      bool isOk = Preferences::checkPathPermission(strPath.c_str(), statError);
      if (statError != 0 )
      {
        strErr = "Cannot open file for writing";
        return false;
      }
      if (!isOk)
      {
        strErr = strPath + ": Permission denied\nDatalog path must have rwx permission for SMC+ user";
        return false;
      }
    }
    else
    {
      if(::wxFileExists(strPath))
      {
        strErr = strPath + "\nOnly directory path should be set";
        return false;
      }
      else
      {
        strErr = strPath + "\nPath does not exist";
        return false;
      }
    }

    Preferences::SetDvPathStdFileName(strPath);
    
    strErr.Empty();
    return true;
}

void PreferencesDlg::UI_DvCustomFile(wxUpdateUIEvent& event)
{
    event.Enable(m_cbDvOutputToFile->IsChecked());
}

void PreferencesDlg::UI_DvAppendDatalogFile(wxUpdateUIEvent& event)
{
    event.Enable(m_cbDvOutputToFile->IsChecked() && !m_cbDvPathStdFilename->IsChecked());
}


void PreferencesDlg::UI_DvSetCustomFile(wxUpdateUIEvent& event)
{
    event.Enable(m_cbDvOutputToFile->IsChecked()   
                 &&  !m_cbDvPathStdFilename->IsChecked());
}

void PreferencesDlg::UI_DvSetPathStdFile(wxUpdateUIEvent& event)
{
    event.Enable(m_cbDvOutputToFile->IsChecked()   
                 &&  m_cbDvPathStdFilename->IsChecked());
}

void PreferencesDlg::UI_StdfFiles(wxUpdateUIEvent& event)
{
	SmcMainFrame* pMainFrame = SmcMainFrame::GetInstance();
		smcASSERT(pMainFrame);

    event.Enable(!pMainFrame->IsTesterBusy());
}

/*
void PreferencesDlg::UI_DvLogFiles(wxUpdateUIEvent& event)
{
	SmcMainFrame* pMainFrame = SmcMainFrame::GetInstance();
		smcASSERT(pMainFrame);

    event.Enable(!pMainFrame->IsTesterBusy());
}

void PreferencesDlg::UI_LoopsShow(wxUpdateUIEvent& event)
{
	SmcMainFrame* pMainFrame = SmcMainFrame::GetInstance();
		smcASSERT(pMainFrame);

    event.Enable(!pMainFrame->IsTesterBusy());
}

void PreferencesDlg::UI_ContOnErr(wxUpdateUIEvent& event)
{
	SmcMainFrame* pMainFrame = SmcMainFrame::GetInstance();
		smcASSERT(pMainFrame);

    event.Enable(!pMainFrame->IsTesterBusy());
}
*/


void PreferencesDlg::OnBtnAutoSummaryFileBrowse(wxCommandEvent& event)
{
//    wxString strErr;
    wxString strPath, strName = m_strAutoSumCustomFilename;

//    do
//    {
//        if(!strErr.IsEmpty())
//        {
//            ::wxMessageBox(strErr, "Error choosing summary file");
//        }

        if(!strName.IsEmpty())
        {
            strPath = ::wxPathOnly(strName);
            strName = strName.Mid(strPath.Length() + 1);
        }
        wxGenericFileDialog dfile(this, "Set auto summary file...", strPath, strName, 
                                  "CSV files (*.csv)|*.csv|XML files (*.xml)|*.xml", 
                                  wxFD_OPEN, wxDefaultPosition);

        int nType = m_rbBxAutoSaveSummaryFormat->GetSelection();
        dfile.SetFilterIndex(nType);

        if(dfile.ShowModal() == wxID_OK)
        {
            strName = dfile.GetPath();
        }
        else
        {
            strName.Empty();
        }

//    } while(!strName.IsEmpty());


    if(!strName.IsEmpty())
    {
        nType = GetSummaryFileExtensionFromName(strName);
        if(nType < 0)
        {
            nType = dfile.GetFilterIndex();

                smcASSERT(0 <= nType   &&   nType < Preferences::ASUM_FMT_TOTAL);

            EnsureSummaryExtensionSet(strName, (Preferences::EAutoSaveSummaryFormats)nType);
        }

        m_rbBxAutoSaveSummaryFormat->SetSelection(nType);

        m_strAutoSumCustomFilename = strName;
        m_edtAutoSumCustomFilename->SetValue(m_strAutoSumCustomFilename);
    }
}


void PreferencesDlg::UI_DisableIfTesterBusy(wxUpdateUIEvent& event)
{
    SmcMainFrame* pMainFrame = SmcMainFrame::GetInstance();
        smcASSERT(pMainFrame);

    event.Enable(!pMainFrame->IsTesterBusy());
}


void PreferencesDlg::UI_StdfCloseOn(wxUpdateUIEvent& event)
{
    SmcMainFrame* pMainFrame = SmcMainFrame::GetInstance();
        smcASSERT(pMainFrame);

    event.Enable(!pMainFrame->IsTesterBusy()  &&  m_cbTimedStdfFileName->IsChecked());
}


void PreferencesDlg::UI_ASumActive(wxUpdateUIEvent& event)
{
    SmcMainFrame* pMainFrame = SmcMainFrame::GetInstance();
        smcASSERT(pMainFrame);

    event.Enable(!pMainFrame->IsTesterBusy()
                 &&   Preferences::ASUM_OPT_NOAUTOSAVE != m_rbBxAutoSaveSummaryModes->GetSelection());
}


void PreferencesDlg::UI_ASumCustomFileOn(wxUpdateUIEvent& event)
{
    UI_ASumActive(event);

    if(event.GetEnabled())
    {
        event.Enable(!m_cbAutoSumUseStdFilename->IsChecked());
    }
}


wxWindow* PreferencesDlg::CheckDataVaidity(size_t &ndxPage, wxString& strErr)
{
    wxString str;

    // Check custom dataviewer log file
    str = m_edtDvCustomFilename->GetValue();
    // SPR 161997
    char realPath[PATH_MAX];
    if (!str.IsEmpty())
    {
      realpath(str.c_str(), realPath);
      str = realPath;
    }
    m_strDvCustomFilename = str;
    m_edtDvCustomFilename->SetValue(str);

    if(!str.IsEmpty()   &&   !CheckForValidDvFile(str, strErr))
    {
        if(!(m_cbDvOutputToFile->IsChecked()   &&   !m_cbDvPathStdFilename->IsChecked()))
        {
            // Just clear invalid file name if it is inactive
            m_edtDvCustomFilename->Clear();
            m_strDvCustomFilename.Empty();
        }
        else
        {
            // Return error state only if custom dataviewer log file feature is active
            strErr = "Invalid custom dataviewer log file set:\n\n"+ strErr;
            ndxPage = 2;  // Dataviewer page
            return m_edtDvCustomFilename;
        }
    }

    // Check custom dataviewer log path for standard file name
    str = m_edtDvPathStdFilename->GetValue();
    if (!str.IsEmpty())
    {
      realpath(str.c_str(), realPath);
      str = realPath;
    }
    m_strDvPathStdFilename = str;

    if(!str.IsEmpty()   &&   !CheckForValidDvPath(str, strErr))
    {
        if(!(m_cbDvOutputToFile->IsChecked()   &&   m_cbDvPathStdFilename->IsChecked()))
        {
            // Just clear invalid file name if it is inactive
            m_edtDvPathStdFilename->Clear();
            m_strDvPathStdFilename.Empty();
        }
        else
        {
            // Return error state only if custom dataviewer log path is active
            strErr = "Invalid dataviewer log path set:\n\n"+ strErr;
            ndxPage = 2;  // Dataviewer page
            return m_edtDvPathStdFilename;
        }
    }
    m_edtDvPathStdFilename->SetValue(str);
    
    
    // Adjust Auto Summary output file name if needed
    str = m_edtAutoSumCustomFilename->GetValue();
    if(!str.IsEmpty())
    {
        int nType = GetSummaryFileExtensionFromName(str);
        if(nType < 0)
        {
            nType = m_rbBxAutoSaveSummaryFormat->GetSelection();

                smcASSERT(0 <= nType   &&   nType < Preferences::ASUM_FMT_TOTAL);

            EnsureSummaryExtensionSet(str, (Preferences::EAutoSaveSummaryFormats)nType);
        }
    }


    return NULL;
}


void PreferencesDlg::SaveChanges()
{
    // Common
    Preferences::SetExpandCollapsLevel(m_spExpCol->GetValue());
    Preferences::SetMaxLoops(m_spMaxLoops->GetValue());
    Preferences::SetExpandAllCB(m_cbExpandAll->GetValue());
    Preferences::SetExpandAll(m_rbAll->GetValue());
    Preferences::SetExpColLevelRB(m_rbExpCol->GetValue());
    Preferences::SetShowGroups(m_rbShowGroup->GetValue());
    Preferences::SetContOnErrorCB(m_cbContOnError->GetValue());
    Preferences::SetDisplayAllIfTophatCB(m_cbDisplayAllIfTophat->GetValue());
    Preferences::SetUseOutlinedChecks(m_cbUseOutlinedChecks->GetValue());
//  Preferences::SetRunMandatoryTasksAfterStop(m_cbRunMandatoryTasksAfterStop->GetValue());

    // Preference, SetDLogUseTargetInSim
    Preferences::SetDLogUseTargetInSim(m_cbDLogUseTargetInSim->GetValue());

    // Save Preferences to CAP utlrt.DCV.GUIOPTIONS.PREFERENCES.DLogUseTargetInSim
    SmcPreferencesClient::getInstance().SetDLogUseTargetInSim( m_cbDLogUseTargetInSim->GetValue() ); 

    // dataviewer logs
    m_strDvCustomFilename = m_edtDvCustomFilename->GetValue();
    m_strDvCustomFilename.Trim(true);
    m_strDvCustomFilename.Trim(false);
    Preferences::SetDvOutputToFile(m_cbDvOutputToFile->IsChecked());
    Preferences::SetDvAppendToDatalogFile(m_cbAppendToDatalogFile->IsChecked());
    Preferences::SetDvUseStdFileName(m_cbDvPathStdFilename->IsChecked()   ||   m_strDvCustomFilename.IsEmpty());
    Preferences::SetDvCustomFileName(m_strDvCustomFilename);

    m_strDvPathStdFilename = m_edtDvPathStdFilename->GetValue();
    m_strDvPathStdFilename.Trim(true);
    m_strDvPathStdFilename.Trim(false);
    Preferences::SetDvPathStdFileName(m_strDvPathStdFilename);

    // STDF files
    if(m_cbTimedStdfFileName->GetValue() != Preferences::GetTimedStdfFileName())
        Preferences::SetTimedStdfFileName(m_cbTimedStdfFileName->GetValue());
    
    if(m_rbBxCloseStdfFileOn->GetSelection() != Preferences::GetCloseStdfFileOn())
        Preferences::SetCloseStdfFileOn(m_rbBxCloseStdfFileOn->GetSelection());

    // Summary
    Preferences::SetAutoSummaryMode((Preferences::EAutoSaveSummaryModes)m_rbBxAutoSaveSummaryModes->GetSelection());
    Preferences::SetAutoSummaryUseStdFileName(m_cbAutoSumUseStdFilename->IsChecked());
    Preferences::SetAutoSummaryCustomFileName(m_edtAutoSumCustomFilename->GetValue());

    // format...
    int nFormatType = -1;
    // First try to get from the user-defined filename
    if(!m_edtAutoSumCustomFilename->IsEmpty())
    {
        nFormatType = GetSummaryFileExtensionFromName(m_edtAutoSumCustomFilename->GetValue());
    }
    if(nFormatType < 0)
    {
        // If not specified, then look at options set
        nFormatType = m_rbBxAutoSaveSummaryFormat->GetSelection();
    }
        smcASSERT(0 <= nFormatType   &&   nFormatType < Preferences::ASUM_FMT_TOTAL);
    Preferences::SetAutoSummaryFileFormat((Preferences::EAutoSaveSummaryFormats)nFormatType);

    if(m_cbPrintSumToDataviewer->GetValue() != Preferences::GetSummaryToDataviwer())
    {
        Preferences::SetSummaryToDataviwer(m_cbPrintSumToDataviewer->GetValue());
    }

    // Loadbords
    if(m_spNmbLbdsRequired)
    {
        Preferences::SetNmbLoadboardsRequired(m_spNmbLbdsRequired->GetValue());
    }
    if(SmcTesterConfig::getInstance().systemConfigurator() != SmcTesterConfig::SC_XSERIES
        || SmcRoleManager::getInstance().GetDiagRole() == UDS::ENG_DEV)
    {
        smcASSERT(m_cbAutoProceedAfterPrompt);
        Preferences::SetLdbAutoProceedAfterPrompt(m_cbAutoProceedAfterPrompt->IsChecked());
    }
    else
    {
        Preferences::SetLdbAutoProceedAfterPrompt(false);
    }
    if(m_cbVerifyLbPresence)
		Preferences::SetVerifyLbPresence(m_cbVerifyLbPresence->IsChecked());

	// Load Preferences
	Preferences::SetLdPrefOption(m_cbSavedSetup->IsChecked());
    m_strSavedSetupFileName = m_edtSavedSetupFilename->GetValue();
    m_strSavedSetupFileName.Trim(true);
    m_strSavedSetupFileName.Trim(false);
    Preferences::SetLoadPrefFileName(m_strSavedSetupFileName);

}

void Preferences::SetLdPrefOption(bool bSet)
{
    m_bLoadSavedSetupFromFile = bSet;

    SharedMemory::lock shmLock;
    UDS::UTL_UDSGlobalOptions *globalOptions = EV_CURTP->GetUDSGlobalOptions();
    if (globalOptions)
    {
        globalOptions->EnableSavedSetup(bSet);
    }
}

void Preferences::SetLoadPrefFileName(const wxString& strFileName)
{
    m_strSavedSetupFileName = strFileName;

    SharedMemory::lock shmLock;
    UDS::UTL_UDSGlobalOptions *globalOptions = EV_CURTP->GetUDSGlobalOptions();
    if (globalOptions)
    {
        globalOptions->SetSavedSetupFile(strFileName);
    }
}

void PreferencesDlg::InitHaltOnFail()
{
    bool bValue = false;
    SharedMemory::lock shmLock;
    UDS::UTL_UDSGlobalOptions *globalOptions = EV_CURTP->GetUDSGlobalOptions();
    if (globalOptions)
    {
        bValue = globalOptions->GetHaltOnFail();
    }
    m_ChkHaltOnFail->SetValue(bValue);
}

void PreferencesDlg::OnHaltOnFail( wxCommandEvent& event )
{
    SharedMemory::lock shmLock;
    UDS::UTL_UDSGlobalOptions *globalOptions = EV_CURTP->GetUDSGlobalOptions();
    if (globalOptions)
    {
        globalOptions->SetHaltOnFail(m_ChkHaltOnFail->IsChecked());
    }
}

void PreferencesDlg::OnHaltOnFailUi( wxUpdateUIEvent& event )
{
    m_ChkHaltOnFail->Enable(SmcRoleManager::getInstance().IsFeatureAllowed(eHaltOnFail));
}

bool GetFactoryMode()
{
    if(SmcRoleManager::getInstance().IsFeatureAllowed(eFactoryMode))
    {
        SharedMemory::lock shmLock;
        UDS::UTL_UDSGlobalOptions *globalOptions = EV_CURTP->GetUDSGlobalOptions();
        if (globalOptions)
        {
            return globalOptions->GetFactoryMode();
        }
    }
    return false;
}


void PreferencesDlg::InitFactoryMode()
{
    m_ChkFactoryMode->SetValue(GetFactoryMode());
}


void PreferencesDlg::OnFactoryMode( wxCommandEvent& event )
{
        assert(SmcRoleManager::getInstance().IsFeatureAllowed(eFactoryMode));
    SharedMemory::lock shmLock;
    UDS::UTL_UDSGlobalOptions *globalOptions = EV_CURTP->GetUDSGlobalOptions();
    if (globalOptions)
    {
        globalOptions->SetFactoryMode(m_ChkFactoryMode->IsChecked());
    }
}

void PreferencesDlg::OnFactoryModeUi( wxUpdateUIEvent& event )
{
    m_ChkFactoryMode->Enable(SmcRoleManager::getInstance().IsFeatureAllowed(eFactoryMode));
}


void PreferencesDlg::OnCharacterizationMode( wxCommandEvent& event )
{
        assert(SmcRoleManager::getInstance().IsFeatureAllowed(eCharacterizationMode));

    m_bCharacterizationMode = m_ChkCharacterizationMode->IsChecked();
}

void PreferencesDlg::OnCharacterizationModeUi( wxUpdateUIEvent& event )
{
    m_ChkCharacterizationMode->Enable(SmcRoleManager::getInstance().IsFeatureAllowed(eCharacterizationMode));
}


int GetSummaryFileExtensionFromName(const wxString& strName)
{
    wxString strExt;
    bool bHasExt = false;

    wxFileName::SplitPath(strName, NULL, NULL, NULL, &strExt, &bHasExt);
    if(bHasExt)
    {
        for(int i = 0;   i < Preferences::ASUM_FMT_TOTAL;   ++i)
        {
            if(0 == strExt.CmpNoCase(Preferences::m_strAutoSaveSummaryFormats[i].Mid(1)))
            {
                return i;
            }
        }
    }

    return -1;
}


void EnsureSummaryExtensionSet(wxString& strName, Preferences::EAutoSaveSummaryFormats nDefaultType)
{
        smcASSERT(nDefaultType != Preferences::ASUM_FMT_TOTAL);

    if(0 > GetSummaryFileExtensionFromName(strName))
    {
        if('.' != strName.Last())
        {
            strName << '.';
        }

        strName << Preferences::m_strAutoSaveSummaryFormats[nDefaultType].Mid(1);
    }
}

void PreferencesDlg::UI_NmbLoadboardsRequired(wxUpdateUIEvent& event)
{
    event.Enable(SmcTesterConfig::getInstance().bucketLbNumber()>1);
}


void PreferencesDlg::UI_LdPrefSetFileName(wxUpdateUIEvent& event)
{
    event.Enable(m_cbSavedSetup->IsChecked());
}

void PreferencesDlg::OnBtnLdPrefFileBrowse(wxCommandEvent& event)
{
    wxString strErr;
    wxString strPath, strName = m_strSavedSetupFileName;
    do
    {
        if(!strErr.IsEmpty())
        {
            ::wxMessageBox(strErr, "Error choosing saved setup file");
        }

        if(!strName.IsEmpty())
        {
            strPath = ::wxPathOnly(strName);
            strName = strName.Mid(strPath.Length() + 1);
        }
        wxGenericFileDialog dfile(this, "Choose Saved Setup File...", strPath, strName, 
                                  "All XML files (*.xml)|*.xml", wxFD_OPEN, wxDefaultPosition);

        if(dfile.ShowModal() == wxID_OK)
        {
            strName = dfile.GetPath();
        }
        else
        {
            strName.Empty();
        }

    } while(!(strName.IsEmpty()  ||  CheckForValidLdPrefFile(strName, strErr))); 

    if(!strName.IsEmpty())
    {
        m_strSavedSetupFileName = strName;
        m_edtSavedSetupFilename->SetValue(m_strSavedSetupFileName);
    }
}

bool PreferencesDlg::CheckForValidLdPrefFile(const wxString& strFile, wxString& strErr)
{
    if(::wxDirExists(strFile))
    {
      strErr = strFile + ": is a directory\n Should be a plain file";
      return false;
    }

    struct stat st;
    bool isOk = true;
    int statError;
    if(::wxFileExists(strFile))
    {
        isOk = Preferences::checkPathPermission(strFile.c_str(), statError);
        if (!isOk)
        {
            strErr = strFile + ": Permission denied\n"
              "Saved Setup file must have read permission for user";
            return false;
        }
    }
    else  // file doesn't exist
    {
        strErr = strFile + ": can not be found.";
        return false;
    }

    Preferences::SetLoadPrefFileName(strFile);
    strErr.Empty();
    return true;
}

