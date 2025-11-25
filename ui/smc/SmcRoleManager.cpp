//
//  SmcRoleManager.cpp
//

//#if defined(__GNUG__) && !defined(NO_GCC_PRAGMA)
//#pragma implementation ""
//#endif


// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

//#ifdef __BORLANDC__
//#pragma hdrstop
//#endif

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

#include <wx/textfile.h>

#include <unistd.h>
#include "TestProg.hxx"
using namespace UDS;

#include "SmcRoleManager.h"
#include "SmcMainFrame.h"
#include "SmcPreferencesDlg.h"
#include "SmcTesterConfig.h"

#define SET_ROLE_CMD_LINE       1
#define SET_ROLE_OPTIONS_FILE   2
#define SET_ROLE_DEFAULT        3

const char* SmcRoleManager::m_arrRoleNames[SMC_ROLES] = {
	"PmUser",			//PM_USER,            // Preventative Maintenance user 
	"SysUser",          //SYS_USER,           // System Repair user            
	"ExtSysUser",       //EXT_SYS_USER,       // Extended System Repair user   
	"BoardUser",        //BOARD_USER,         // Board Repair user             
	"EngDev",           //ENG_DEV,            // Engineering Developer         
	"UndefinedRole"		//ROLE_UNDEFINED      // Not define role yet           
};
						
const eRoles SmcRoleManager::m_arrRoleMasks[SMC_ROLES]= {
    eRolePMUser,
    eRoleSysUser,
    eRoleExtSysUser,
    eRoleBoardUser,
    eRoleEngDev,
	eRoleUndefined
};

extern const char* GTL_error;

////////////////////////////////////////////////////////////////////////////////////////
//    SmcRoleManager class implementation
////////////////////////////////////////////////////////////////////////////////////////
// 
const int SmcRoleManager::m_arrRolesForFeatures[eEnd] = {
/* eHwConfigModif */                eRoleEngDev | eRoleBoardUser | eRoleExtSysUser | eRoleSysUser | eRolePMUser,
/* eTaskSelectModif */              eRoleEngDev | eRoleBoardUser | eRoleExtSysUser | eRoleSysUser | eRolePMUser,
/* eUtilitySelectModif */           eRoleEngDev | eRoleBoardUser | eRoleExtSysUser | eRoleSysUser | eRolePMUser,
/* eSelectByAttribute */            eRoleEngDev | eRoleBoardUser | eRoleExtSysUser | eRoleSysUser,
/* eEditCharParameters */           eRoleEngDev | eRoleBoardUser | eRoleExtSysUser,
/* eSummaryPanelViewDetailed */     eRoleEngDev | eRoleBoardUser | eRoleExtSysUser | eRoleSysUser | eRolePMUser,
/* eSummaryPanelSelectColumns */    eRoleEngDev | eRoleBoardUser | eRoleExtSysUser,
/* eViewPropertyDlg */              eRoleEngDev | eRoleBoardUser | eRoleExtSysUser | eRoleSysUser | eRolePMUser,
/* eOptionsMain */                  eRoleEngDev | eRoleBoardUser | eRoleExtSysUser | eRoleSysUser | eRolePMUser,
/* eOptionsBreakpoint */            eRoleEngDev | eRoleBoardUser,
/* eOptionsInstrumentSpecific */    eRoleEngDev | eRoleBoardUser | eRoleExtSysUser | eRoleSysUser,
/* eSaveSetup */                    eRoleEngDev | eRoleBoardUser | eRoleExtSysUser | eRoleSysUser | eRolePMUser,
/* eActionsMenu */                  eRoleEngDev | eRoleBoardUser | eRoleExtSysUser,
/* eHaltOnFail */                   eRoleEngDev | eRoleBoardUser | eRoleExtSysUser | eRoleSysUser | eRolePMUser,
/* eFactoryMode */                  eRoleEngDev | eRoleBoardUser,
/* eCharacterizationMode */         eRoleEngDev,
/* eLoadSavedSession */             eRoleEngDev | eRoleBoardUser | eRoleExtSysUser | eRoleSysUser,
/* eAllowMandTasksDirectSelect */   eRoleEngDev,
/* eVerifyLbPresence */             eRoleEngDev | eRoleBoardUser,
/* eAllowFilteringByToolAttr */     eRoleEngDev | eRoleBoardUser | eRoleExtSysUser | eRoleSysUser,
/* eAllowEditPins */                eRoleEngDev | eRoleBoardUser | eRoleExtSysUser | eRoleSysUser,
/* eTophatTasks  */                 eRoleEngDev | eRoleBoardUser | eRoleExtSysUser | eRoleSysUser,
/* eStoreDatalogLevel */            eRoleEngDev | eRoleBoardUser | eRoleExtSysUser | eRoleSysUser,
/* eEngineeringTasks */             eRoleEngDev,
/* eCalibrationTasks */             eRolePMUser,
/* eUpdateTaskPropertyWnd */        eRolePMUser,
/* eGetPinGroupNames */             eRolePMUser,
/* eSelectAllTasks */               eRolePMUser,
/* eSelectAllUtilityTasks */        eRolePMUser,
/* eMenusOnRClick */                eRoleEngDev | eRoleBoardUser | eRoleExtSysUser | eRoleSysUser,
/* eResetRoleDependentData*/        eRoleEngDev | eRoleBoardUser | eRoleExtSysUser | eRoleSysUser



// Leave these values for quarantine for some time
// eOptionsMenu * /                  eRoleEngDev | eRoleBoardUser | eRoleExtSysUser | eRoleSysUser | eRolePMUser,
// eRunMenu * /                      eRoleEngDev | eRoleBoardUser | eRoleExtSysUser | eRoleSysUser | eRolePMUser,
// eDataviewerMenu * /               eRoleEngDev | eRoleBoardUser | eRoleExtSysUser | eRoleSysUser | eRolePMUser,
// eSTDFMenu * /                     eRoleEngDev | eRoleBoardUser | eRoleExtSysUser | eRoleSysUser | eRolePMUser,
// eLoopMenu * /                     eRoleEngDev | eRoleBoardUser | eRoleExtSysUser | eRoleSysUser,
// eBreakOnFail * /                  eRoleEngDev | eRoleBoardUser,
// eBreakEnable* /                   eRoleEngDev | eRoleBoardUser,
// eBreakOnTestID * /                eRoleEngDev | eRoleBoardUser,
// eBreakOnPerCentLimit * /          eRoleEngDev | eRoleBoardUser,
// eBreakOnLoopCount * /             eRoleEngDev | eRoleBoardUser | eRoleExtSysUser | eRoleSysUser | eRolePMUser,
// eDatalogLevel * /                 eRoleEngDev | eRoleBoardUser | eRoleExtSysUser | eRoleSysUser | eRolePMUser,
// eBinaryDatalog * /                eRoleEngDev | eRoleBoardUser | eRoleExtSysUser | eRoleSysUser | eRolePMUser
};

SmcRoleManager::SmcRoleManager() : 
    m_DefaultSmcRole(eRolePMUser),
	m_iDiagRole(UDS::ROLE_UNDEFINED),
	m_eSource(SMC_ROLE_UNDEFINED)
{
    //should be removed after API for getting license will be ready
    m_bInternalTesterLicense = true;
}

SmcRoleManager& SmcRoleManager::getInstance()
{
    static SmcRoleManager roleManager;
    return roleManager;
}

void SmcRoleManager::RoleLicense()
{
	SharedMemory::lock shmLock;
	m_bInternalTesterLicense = EV_CURTP->GetUDSGlobalTaskList()->IsInternalTester();
}

bool SmcRoleManager::IsRoleLicensed(int iRole) {

	return (UDS::DiagRoles)iRole == UDS::ENG_DEV 

			? m_bInternalTesterLicense : true;
}

int SmcRoleManager::GetRoleFromOptionsFile()
{
    const char* szOptionsFile = "/opt/ltx/site/options.cfg";
    if (access(szOptionsFile, F_OK) != 0)
        return UDS::ROLE_UNDEFINED;

    wxTextFile file;
    if (!file.Open(wxString(szOptionsFile)))
        return UDS::ROLE_UNDEFINED;

	UDS::DiagRoles diagrole = UDS::ROLE_UNDEFINED;
    bool bSmcSectionStarts = false;
    wxString strLine;
    for (strLine = file.GetFirstLine(); !file.Eof(); strLine = file.GetNextLine())
    {
        strLine = strLine.Trim(false);
        strLine = strLine.Trim();
        if (!bSmcSectionStarts)
        {
            if (strLine[0] == '[' && strLine[strLine.Len() - 1] == ']')
            {
                strLine = strLine.Mid(1, strLine.Len() - 2);
                strLine = strLine.Trim(false);
                strLine = strLine.Trim();
                if (strLine.Cmp("smc") == 0)
                    bSmcSectionStarts = true;
            }
        }
        else
        {
            if (strLine.Find("user_role") == 0)
            {
                int iResult = strLine.Find("=");
                wxString strRole = strLine.Mid(iResult + 1);
                strRole = strRole.Trim(false);
                strRole = strRole.Trim();
				int i;
				for(i=0; i < SMC_ROLES && strRole.CmpNoCase(m_arrRoleNames[i])!=0; i++);
				if(i==SMC_ROLES)
				{
					SmcMainFrame *wndFrame = (SmcMainFrame *)wxWindow::FindWindowById(SMCP_FRAME);
					smcASSERT(wndFrame);
					wxString err = wxString::Format("Invalid role defined in %s:\n\n\"%s\"\n\n", szOptionsFile, strRole.c_str());
					err += "Role accepts only 'EngDev', 'BoardUser', 'ExtSysUser', 'SysUser', 'PmUser' values.";
					::wxMessageBox(err, "Set User Role error:", wxICON_ERROR, wndFrame);
					// std::cout << "Set User Role error: " << std::endl;
					// std::cout << str << std::endl;
					return -1;
				}
				return (UDS::DiagRoles)i;
            }
        }
    }
    return UDS::ROLE_UNDEFINED;
}

void SmcRoleManager::SetDiagRole(int iRole, ERoleSource eSource) 
{ 
	assert(iRole>=UDS::PM_USER && iRole<=UDS::ENG_DEV);

	m_iDiagRole = iRole;
	m_eSource = eSource;

	if(SmcTesterConfig::getInstance().systemConfigurator() == SmcTesterConfig::SC_XSERIES
		&& SmcRoleManager::getInstance().GetDiagRole() != UDS::ENG_DEV)
	{
		Preferences::SetLdbAutoProceedAfterPrompt(false);
	}
}

bool SmcRoleManager::CheckRoleLicense() 
{
	assert(m_eSource!=SMC_ROLE_UNDEFINED);

	RoleLicense();

	bool bLicensed=IsRoleLicensed(m_iDiagRole); 

	if (!bLicensed) {
		static const char* arrSource[]={
			"command line",
			"'/opt/ltx/site/options.cfg' file",
			"SMC+ default user role",
			"SMC+ menu"
		};
		SmcMainFrame *wndFrame = (SmcMainFrame *)wxWindow::FindWindowById(SMCP_FRAME);
		smcASSERT(wndFrame);
		wxString err = wxString::Format("The role %s specified in %s has no license.\n", 
								SmcRoleManager::getInstance().m_arrRoleNames[m_iDiagRole], 
								arrSource[m_eSource]);
		wxMessageBox(err, _T("Set User Role error:"),wxOK | wxICON_ERROR, wndFrame);
		// std::cout << "Set User Role error:"<< std::endl;
		// std::cout << err << std::endl;
		return false;
	}
	return bLicensed;
}

