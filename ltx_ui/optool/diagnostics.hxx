// diagnostics.hxx
//
// Revision History
//
// 98-06-22   zim   Created (porting tifDiag.hxx from tif to new optool)



#ifndef DIAGNOSTICS_HXX
#define DIAGNOSTICS_HXX

#include <X11/Intrinsic.h>

#include <include/popup.hxx>

//  Defines
#define MAXTM         100
#define MAXCHECKER    500
#define STRING_SIZE   1025

// consts
const int MAX_LEN = 128;
const int NAME_LEN = 256;
const int MAX_CHCKR_PATH = 1024;

typedef enum {
    ProductionPanelMode,
    DiagPanelMode
} PanelMode;

typedef enum {
    DiagRestarting,
    DiagRebooting,
    DiagTesterReady,
    DiagLoadDone,
    DiagLoadFailed,
    DiagUnloadDone,
    DiagUnloadFailed,
    DiagRunDone,
    DiagLoadAborted
} DiagStatus;

extern PanelMode      current_panel_mode;
extern XtWorkProcId   startWorkProc;
extern char           Tester[256];
extern short          head;
extern STS            tif_sts;
extern char           current_panel[256];
extern char           loaded_prog[256];
extern int            load_done;
extern int            load_failed;
extern int            unload_done;
extern int            unload_failed;
extern int            run_done;


//
//       Declarations of global functions.
//
extern void createQueue(Widget parent);
extern void getCheckers();
extern void init_diag_panel();
extern void set_diag_status(DiagStatus status);
extern void show_diag_panel();
extern void do_add();
extern void do_remove();
extern void do_show_hidden_diags();
extern void do_view();
extern void do_select();
extern void do_columns();
extern void do_diag_checker();
extern void do_diag_continue();
extern void do_diag_dlist();
extern void do_diag_dlog();
extern void do_diag_flagged_output();
extern void do_diag_halt();
extern void do_diag_load();
extern void do_diag_output();
extern void do_diag_run_mode();
extern void do_diag_stop();
extern void do_diag_start();
extern void do_diag_fail();
extern void do_diag_summary();
extern void do_diag_unload();
extern void do_cal_interval();
extern void do_quick_chk();
extern void do_add_all_cals_and_checkers();
extern void do_add_all_checkers();
extern void do_add_all_extended_checkers();
extern void do_add_extended_cals_and_checkers();
extern void set_diag_status(char *status);
extern void giveContList(PageManagerWidgetType *pmgr, STS &);
extern void getCheckers();
extern void resetDiagInfo(char *tester, int head);
extern void cleanupDiag();
extern void checkTMs(const char *tester_name);
extern void getDiagLogInfo (const char *tester, int head, STS &sts);
extern void do_list_selections();
extern void do_popup_ts_dialog();
extern int makeSubPanel(char *sub_panel_name, Widget parent);
extern void popup_error_function (char *message, Popup *popup);
extern void show_diag_panel_tester_ready();
extern void set_diag_opvars();
#endif // DIAGNOSTICS_HXX
