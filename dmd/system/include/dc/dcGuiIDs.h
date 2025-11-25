#ifndef __GUI_IDs__H__
#define __GUI_IDs__H__

// IDs of GUI controls
#define ID_LINE                 10001
#define ID_EDT_LOGTXT           10002
#define ID_MF_TREE_COMP         10003
#define ID_MF_TREE_TASK         10004
#define ID_MF_WND_TASKS         10005
#define ID_MF_WND_LOG           10006
#define ID_MF_H_SPLTR           10007
#define ID_MF_V_SPLTR_1         10008
#define ID_MF_V_SPLTR_2         10009
#define ID_MF_WND_HELP          10010
#define ID_CB_MAXFAILCOUNT      10011
#define ID_EDT_MAXFAILCNT       10012
#define ID_CB_LOOP              10013
#define ID_EDT_LOOPCNT          10014
#define ID_CB_REPEAT            10015
#define ID_EDT_REPEATCNT        10016
#define ID_CB_PAUSEON           10017
#define ID_CB_PAUSEON_PASS      10018
#define ID_CB_PAUSEON_FAIL      10019
#define ID_CB_LOOPON            10020
#define ID_CB_LOOPON_PASS       10021
#define ID_CB_LOOPON_FAIL       10022
#define ID_BTN_TASK_RESUME      10023
#define ID_BTN_TASK_REPEAT      10024
#define ID_BTN_TASK_STOP        10025
#define ID_BTN_STOP_CHAIN       10026
#define ID_BTN_APPLY            10027
#define ID_EDT_CHANNELS         10028
#define ID_CB_SLCT_CHANNELS     10029
#define ID_CB_SAVE_SESSION      10030
#define ID_CB_PERSWP_ENABLE     10031
#define ID_EDT_PERSWP_START     10032
#define ID_EDT_PERSWP_END       10033
#define ID_EDT_PERSWP_STEP      10034
#define ID_CB_CALL_HRD_INIT     10035
//#define   


// IDs for the controls and the menu commands
enum teGuiID
{
    // menu items
    mnu_File_Quit = 1,
    mnu_Dynamic_Filter_Start = 2,
    mnu_Dynamic_Filter_End = 300,
    mnu_Filter_Enable_All,
    mnu_File_Open,
    mnu_File_Save,
    mnu_File_SaveAs,
    mnu_Help_About,
    mnu_Help_General,
    mnu_MsgBox,
    mnu_Initialize,
    mnu_tskRunOptions,
    mnu_tskStartTask,
    mnu_tskPauseTask,
    mnu_tskContinue,
    mnu_tskRepeatTask,   // rename to RepeateMsrmnt
    mnu_tskEndTaskAndContinue,
    mnu_tskStartChain,
    mnu_tskStopChain,
    mnu_tskStopLoop,
    mnu_PauseOnFail,
    mnu_PauseOnPass,
    mnu_PauseOnEvery,
    mnu_LoopOnFail,
    mnu_LoopOnPass,
    mnu_LoopOnEvery,
    mnu_ShowComponentTree,
    mnu_ShowTaskTree,
    mnu_ShowTaskWnd,
    mnu_ShowLog,
    mnu_ShowPropertyWnd,
    mnu_ResetLayout,
    mnu_ReloadParameters,
    mnu_SelectChannels,
    mnu_tskTreeSelectAll,
    mnu_tskTreeUnselectAll,
    mnu_tskTreeSelectByTypePup,
    mnu_tskTreeUnselectByTypePup,
    mnu_tskTreeFilter,
    // The following items should be in one group. Do not insert enything
    // ======================
    mnu_tskTreeSelectCals,
    mnu_tskTreeSelectDiags,
    mnu_tskTreeSelectVerif,
    mnu_tskTreeSelectSubAll,
    mnu_tskTreeUnselectCals,
    mnu_tskTreeUnselectDiags,
    mnu_tskTreeUnselectVerif,
    mnu_tskTreeUnselectSubAll,
    // =======================
    pup_RequestTask,
    pup_CallColumnsDlg_CnfT,
    pup_CallColumnsDlg_TskT,
    pup_CallColumnsDlg_TskW,
    pup_RemoveScheduledTask,
    pup_RemoveAllScheduledTasks,
    pup_SaveSession,
    pup_LoadSession,
    mnu_edt_sliderlow,
    mnu_edt_sliderhigh,
    menu_clear,
    menu_copy,
    menu_find,
    menu_find_next,
    menu_select_all,
    menu_save_to_file,
    menu_log,
    menu_trace,
    menu_log_pass,
    menu_log_fail,
    menu_log_all,
    menu_log_none,
    menu_trace_verbose,
    menu_trace_expanded,
    menu_trace_moderate,
    menu_trace_terse,
    menu_trace_all,
    menu_trace_none,
    menu_param_edit,
    mnu_ah
};


#endif    //    __GUI_IDs__H__
