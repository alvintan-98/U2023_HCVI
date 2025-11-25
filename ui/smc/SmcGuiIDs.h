#pragma once

#include <wx/defs.h>
#include <wx/dynarray.h>

// Make USE_ABORTED_COLUMN 1 to have "Aborted" columns in session tree-list and in loop-results report grid
#define USE_ABORTED_COLUMN 1

namespace SMC
{
    enum teSmcGuiIDs
    {
        ID_SMCP_FRAME         = wxID_HIGHEST,
        ID_EXT_TB_DLOG_FILTER,
        ID_EXT_TB_LOOP_CTRL,
        ID_FRM_VSPLITTER,
        ID_SW_VSPLITTER,
        ID_SW_VSPLITTER2,
        ID_TSW_WND,
        ID_TSW_CFGTREE,
        ID_TSW_LBRDTREE,
        ID_TSW_TASKTREE,
        ID_TSW_HEADER_PANEL,
        ID_TSW_CB_CAL,
        ID_TSW_CB_VRF,
        ID_TSW_CB_CHK,
        ID_TSW_BTN_TOOLS_MODE,
        ID_TSW_BTN_TOPHAT_OVERRIDE,
        ID_TSW_BTN_EXEC,
        ID_TSW_BTN_CLOSE,
        ID_USW_WND,
        ID_USW_TASKTREE,
        ID_USW_BTN_CLOSE,
        ID_FRM_TASKTREE,
        ID_DTLVIEW_CHARPAR,
        ID_DTLVIEW_PROP,
        ID_DTLVIEW_PINS,
		ID_DTLVIEW_PINS_GRID,
        ID_DTLVIEW_LOOPSLOTS,
		ID_DTLVIEW_LOOPSLOTS_GRID,
        ID_CHAR_PARAM_GRID,
        ID_TOP_DLG_PROPERTIES,
        ID_FIND_DLG_EDT_NAME,
        ID_FIND_DLG_BTN_FINDFIRST,
        ID_FIND_DLG_BTN_MAKEBOLD,
        ID_FIND_DLG_BTN_SELECTINTREE,

        ID_TMP_DTLVIEW_DESCRIPTION,
        ID_TMP_DTLVIEW_MULTI,

		ID_LB_CHG_DLG,
		ID_LB_CHG_PROMPT,
		ID_LB_CHG_DONE,
		ID_LB_CHG_CANCEL,

        ID_DUT_PWR_DLG,
  };


    enum teIdMenus
    {
        mnuAction_Start = 1000,
        mnuAction_End   = mnuAction_Start + 1000,

        mnuFile_SelectTasks,
        mnuFile_SelectUtilities,
        mnuFile_LoadSetupList,
        mnuFile_AddSetupList,
        mnuFile_SaveSetupList,
        mnuFile_LoadTaskXML,
        mnuFile_SaveSummary,
        mnuFile_CloseStdfFile,
        mnuFile_ResetAllPins,
        //mnuFile_ChangeRole,
        mnuFile_RestartDiagSession,
        mnuFile_Quit,

        mnuEdit_CharParams,
        mnuEdit_Preferences,
        mnuEdit_RestoreDefaults,

        mnuView_Detailed,
        mnuView_ShowPdbData,
        mnuView_Filter,
        mnuView_Options,
        mnuView_Preferences,
        mnuView_Datalog,
        mnuView_PopupDlgProperties,
        mnuView_Dataviewer,
        mnuView_RFCalfileManager,

        mnuDatalog_All,
        mnuDatalog_FailsOnly,
        mnuDatalog_Off,

        mnuTools_BreakPoint,
        mnuTools_Examinator,
        mnuTools_Gdt,
        mnuTools_Xterm,

        //mnu_Opt_Options,
        //mnu_Opt_Filter,

        mnuRun_Start,
        mnuRun_Stop, 
        mnuRun_Reset,
        mnuRun_Pause,
        mnuRun_Resume,
        mnuRun_SetLoopsOff,
        mnuRun_SetLoopsNmb,
        mnuRun_SetLoopsInf,
        mnuRun_Options,

        mnuHelp_General,
        mnuHelp_About,

        mnupCfg_Inventory,
        mnupCfg_CompactView,
        mnupCfg_EditPins,
        mnupCfg_EditAssociatedHwPins,
        mnupCfg_HierSlotBased,
        mnupCfg_HierInstrBased,
        mnupCfg_Select,
        mnupCfg_Unselect,

        mnupTasks_Expand,
        mnupTasks_ExpandAll,
        mnupTasks_ExpandOneLevel,
        mnupTasks_ExpandToGroups,
        mnupTasks_RunNow,
        mnupTasks_LastRun_RunAgain,
        mnupTasks_LastRun_RestoreSel,
        mnupTasks_Remove,
        mnupTasks_Find_ByName,
        mnupTasks_Find_ByAttr,
        mnupTasks_Find_Next,
        mnupTasks_Find_ClearResults,
        mnupTasks_Breakpoint,
        mnupTasks_BrkptClearAll,
        mnupTasks_BrkptSetAll,
        mnupTasks_SetCurrRunTaskDetailed,
        mnupTasks_Properties,

        mnupTSWtree_Expand,
        mnupTSWtree_ExpandAll,
        mnupTSWtree_ExpandOneLevel,
        mnupTSWtree_ExpandToGroups,
        mnupTSWtree_Check,
        mnupTSWtree_Uncheck,
        mnupTSWtree_Find,
        mnupTSWtree_Find_ByName,
        mnupTSWtree_Find_ByAttr,
        mnupTSWtree_Find_Next,
        mnupTSWtree_Find_ClearResults,
        mnupTSWtree_Properties,

        mnuAttrFilterInsertRow,
        mnuAttrFilterDelRow,

        mnuRolePMUser,
		mnuRoleSysUser,
		mnuRoleExtSysUser,
		mnuRoleBoardUser,
        mnuRoleEngDev,

		IDE_PINFINDER_FIRST,
		  IDE_PINFINDER_SELECT_ALL,
		  IDE_PINFINDER_INVERT, 
		  IDE_PINFINDER_CLEAR,
		IDE_PINFINDER_LAST,

        mnu_Initialize,
        mnu_ReportBadSlotPins,

//        mnu_tmpPopupDlgProp,
//        mnu_tmpPopupDlgCharPars,
//        mnu_tmpPopupDlgPins,
//        mnu_tmpPopupDlgLoopSlots,
        mnu_LAST
    };
}

enum teAttrCommand
{
    keCmd_NONE = -1,
    keCmd_NOT,
    keCmd_AND,
    keCmd_AND_NOT,
    keCmd_OR,
    keCmd_OR_NOT
};


struct SmcAttrName
{
    const char* szName;
    int iAttrNdx;
};


struct SmcAttrFilterRecord
{
    teAttrCommand   cmd;
    int iAttrNdx;
};

enum ESmcGuiCmd
{
	SMC_NC	= -1,
	SMC_STOP_TASK_SEQ,
	SMC_RESET_TASK_SEQ,
	SMC_PAUSE_TASK_SEQ,
	SMC_RESUME_TASK_SEQ,
	SMC_RUN_TASK_SEQ,
	SMC_SET_USER_ROLE,
	SMC_INITIALIZE_EVENT_TASK,
	SMC_INITIALIZE_EXEC_TASK,
	SMC_LAOD_TASK_CHAR_PARAMS,
	SMC_UPDATE_TASK_CHAR_PARAMS,
	SMC_EXECUTE_CUSTOM_ACTION,
	SMC_PRINT_IN_DATAVIEWER,
	SMC_CLOSE_STDF_FILES,
	SMC_PRINT_SUMMARY_IN_DATAVIEWER
};

WX_DEFINE_ARRAY_PTR(SmcAttrFilterRecord*, SmcArrayAttrRecordsPtrs);
WX_DEFINE_ARRAY_PTR(SmcAttrName*, SmcArrayAttrNamePtrs);


