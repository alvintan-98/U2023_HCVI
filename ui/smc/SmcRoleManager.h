#pragma once
//
//  SmcRoleManager.h
//

#include <wx/string.h>

#define ASYNC_SET_ROLE
#define SMC_ROLES 6

enum eRoles
{
    eRoleUndefined      = 0x00000000,
    eRoleEngDev         = 0x00000001,
    eRoleBoardUser      = 0x00000002,
    eRoleExtSysUser     = 0x00000004,
    eRoleSysUser        = 0x00000008,
    eRolePMUser         = 0x00000010
};

enum eFeatureSet
{
    eHwConfigModif,              // allows to change slot selection (by clicking or leading from saved data)
    eTaskSelectModif,            // allows to change task selection (by clicking or leading from saved data)
    eUtilitySelectModif,         // allows to change uyility tasks selection (by clicking or leading from saved data)
    eSelectByAttribute,          // allows to filter tasks by attributes
    eEditCharParameters,         // allows modifying characterisation parameters for tasks
    eSummaryPanelViewDetailed,   // allows to switch to detailed view mode in the main window
    eSummaryPanelSelectColumns,  // <not used>
    eViewPropertyDlg,            // allows to popup task property window (need to check if switching off works properly)
    eOptionsMain,                // allows to modify global options
    eOptionsBreakpoint,          // allows to set 'break on task' feature fromthe tree popup menu
    eOptionsInstrumentSpecific,  // allows to see "instrument specific" tab in the options dialog
    eSaveSetup,                  // allows to save/load task setup list
    eActionsMenu,                // makes available "Custom Action" menu item
    eHaltOnFail,                 // allows to modify "halo on fail" option in the options dialog
    eFactoryMode,                // allows to switch on/off factory mode (to be able to see factory tasks)
    eCharacterizationMode,       // allows to switch on/off characterization mode (to be able to see characterization tasks)
    eLoadSavedSession,           // allows to save/load set of tasks (has bug. Disabled for PM users, but still possible to load from the menu)
    eAllowMandTasksDirectSelect, // allows non-automatic, manual selection of separate mandatory tasks
    eVerifyLbPresence,           // makes available "Verify Loadboard Presence" option in preferences dialog
    eAllowFilteringByToolAttr,   // allow filtering by "TOOL" attribute
    eAllowEditPins,              // allow editing pin list
    eTophatTasks,                // Display all tasks, if Tophat is present
    eStoreDatalogLevel,          // load/save/use/ datalog value only for given user roles
    eEngineeringTasks,           // allows to display Engineering tasks
    eCalibrationTasks,           // allow check/uncheck  all Calibration tasks at the same time
    eUpdateTaskPropertyWnd,      // allow to update property task window
    eGetPinGroupNames,           // allow to get pinGroup names in loading of role dependent configuration
    eSelectAllTasks,             // allow updates task validity and select all tasks
    eSelectAllUtilityTasks,      // allow unselect all tasks and select all utilities
    eMenusOnRClick,              // allow to show "Execute", "Remove", "Last run..." and "Break on task" items
    eResetRoleDependentData,     // allow to reset role dependent data
/*  Leave these values for quarantine for some time

    eOptionsMenu,
    eRunMenu,
    eDataviewerMenu,
    eSTDFMenu,
    eLoopMenu,
    eBreakOnFail,
    eBreakEnable,
    eBreakOnTestID,
    eBreakOnPerCentLimit,
    eBreakOnLoopCount,
    eDatalogLevel,
    eBinaryDatalog,
*/
    eEnd
};

enum ERoleSource
{
    SMC_ROLE_UNDEFINED = -1,
    SMC_ROLE_CMD_LINE,
    SMC_ROLE_OPTIONS_FILE,
    SMC_ROLE_DEFAULT,
    SMC_ROLE_MENU,
};


class SmcRoleManager
{
public:
    static SmcRoleManager& getInstance();
    bool IsFeatureAllowed(eFeatureSet feature){ return (m_arrRolesForFeatures[feature] & m_CurrentSmcRole); }
    void SetDiagRole(int iRole, ERoleSource eSource);
    int GetDiagRole() { return m_iDiagRole;};

    void SetRoleDone(){m_CurrentSmcRole = m_arrRoleMasks[m_iDiagRole];};
    
    bool SetRoleFromOptionsFile(wxString& strRole);
    bool SetRoleFromCmdLine(eRoles role);
    bool GetInternalTesterLicence(){ return m_bInternalTesterLicense; }
    void RoleLicense();
    
    bool IsRoleLicensed(int iRole);
    
    int GetRoleFromOptionsFile();

	bool CheckRoleLicense(); 

public:
    static const char* m_arrRoleNames[SMC_ROLES];
    static const eRoles m_arrRoleMasks[SMC_ROLES];
private:
    SmcRoleManager();
    ~SmcRoleManager(){};

    SmcRoleManager(const SmcRoleManager& source);
    SmcRoleManager& operator=(const SmcRoleManager& source);

protected:
    eRoles m_CurrentSmcRole;
    eRoles m_DefaultSmcRole;
    static const int m_arrRolesForFeatures[eEnd];
    bool m_bInternalTesterLicense;

	ERoleSource m_eSource;
    int m_iDiagRole;
};


