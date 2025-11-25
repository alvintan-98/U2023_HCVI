
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include  <signal.h>

#include <X11/Intrinsic.h>
#include <X11/StringDefs.h>
#include <Xm/Protocols.h>

#include <Xm/Xm.h>
#include <Xm/Text.h>
#include <Xm/TextF.h>
#include <Xm/Form.h>
#include <Xm/BulletinB.h>
#include <Xm/PushB.h>
#include <Xm/List.h>
#include <Xm/MessageB.h>
#include <Xm/RowColumn.h>
#include <Xm/MainW.h>
#include <Xm/CascadeB.h>
#include <Xm/SelectioB.h>
#include <Xm/ScrolledW.h>
#include <Xm/DrawingA.h>
#include <Xm/PushBG.h>
#include <Xm/Label.h>
#include <Xm/ToggleB.h>
#include <Xm/ToggleBG.h>
#include <Xm/Scale.h>
#include <Xm/Frame.h>
#include <Xm/DrawnB.h>

#ifndef TR_TYPEDEFS
#endif

#ifndef PRIMITIVES_H
#endif

#ifndef SYMTAB_HXX
#endif

#ifndef _coord_hxx_
#endif

#ifndef _gcm_enh_hxx_
#endif

#ifndef EV_COMM_HXX
#endif

#ifndef _evm_noname_hxx_
#include <evm_noname.hxx>
#endif

#ifndef GHOST_EXEC_HXX
#include <GhostExec.hxx>
#endif

#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>
#include <ev_motif_common.hxx>
#include <Xm/CascadeBG.h>
#include <Xm/Separator.h>
#include <EVO_Icon.hxx>
#include <math.h>
#include <Xm/PanedW.h>
#include <globalWid.hxx>
#include <tool_swto.hxx>


char *get_breapoint_stats();  // 2-23-93 VG in ClientMessage.cxx
void break_continue_cb_r();
void breakpointprintSelectionBox_callback(Widget, XtPointer, XtPointer);
void client_message_handler( Widget, XtPointer, XEvent *event );
void create_children(Window);
void deiconify_tool();
void do_bitmaps();
void do_the_reset();
void establish_TestTool_context();
void exit_tool( Widget w, int tool_request );
void iconify_tool();
void manage_breakpointDialog();
void nextButton_pressed();
void ot_clean_up(int sig,int code=0,sigcontext *scp=0,char *addr=0);
void output_message ( const char *file, int line, const char *message_string ); //5-30-97 VG
void reparent_evo_icons();
void set_pixmap_button( Widget, const char *, const char * );
void set_watch_cursor();
void tool_cleanup();
void update_options(); // in ClientMessage.cxx

extern SwBreakObject * swtest; // 104427 10-26-2005 MEM 
extern EV_Comm *st_comm;       // SPECTOOL
extern EV_Comm *lt_comm;       // LEVELSTOOL
extern EV_Comm *dt_comm;       // DEVICETOOL
extern EV_Comm *ft_comm;       // FLOWTOOL
extern EV_Comm *tt_comm;       // TESTTOOL
extern EV_Comm *ttd_comm;       // TESTTOOL in breakpoint dialog 10-29-92 VG
extern EV_Comm *ett_comm;      // ETESTTOOL
extern EV_Comm *ettd_comm;     // ETESTTOOL
extern EV_Comm *lw_comm;        // LOGICWAVEFORMTOOL
extern EV_Comm *pt_comm;       // PATTERNTOOL
extern EV_Comm *hd_comm;       // HARDWARETOOL
extern EV_Comm *et_comm;       // ERRORTOOL
extern EV_Comm *tm_comm;        // TMTOOL
extern EV_Comm *tg_comm;       // TRIGGERTOOL
extern EV_Comm *pst_comm;      // PATTERNSEQUENCETOOL
extern EV_Comm *pv_comm;    // PLOTVIEWTOOL
extern EV_Comm *pd_comm;    // PLOTDATATOOL
extern EV_Comm *photot_comm;   // XPMTOOL
extern EV_Comm *axis_comm;   // AXISTOOL
extern EV_Comm *wfc_comm;   // WAVEFORMCAPTURE 2-5-92 VG
extern EV_Comm *expr_comm;     // EXPRESSIONTOOL
extern EV_Comm *method_comm;   // METHODTOOL
extern EV_Comm *wcap_comm;   // WAVEFORMCAPTURE 3-9-93 VG
extern EV_Comm *logt_comm;   // logtool 3-9-93 VG
extern EV_Comm *gdt_comm;    // GraphicalDebugTool -- 117836 01-14-2008 AE 
extern EV_Comm *objman_comm;   // objmantool palette 9-29-93 VG
extern EV_Comm *bin_comm;      // bintool palette 9-29-93 VG
extern EV_Comm *main_bin_comm;  // operatortool bintool 9-29-93 VG
extern EV_Comm *config_motif_comm;
extern EV_Comm *dataViewer_comm;  // dataViewer process
extern EV_Comm *wct_comm;       // wfcellTool 5-14-94 VG
extern EV_Comm *wmt_comm;       // wafermapTool 5-14-94 VG
extern EV_Comm *margin_comm;    // palette addidtion 9-15-95 VG
extern EV_Comm *margind_comm;  // debug dialog addition 9-15-95 VG
extern EV_Comm *pinstate_comm;  // palette addidtion 9-15-95 VG
extern EV_Comm *econtext_comm;  // 9-27-95 VG
extern EV_Comm *parent_comm; 

extern char *program_name;
extern Display* DisplayP;
extern Window WindowID;
extern int verbose_mode;
extern char *program_name;
extern char *tr_program_name;


// 105757 MEM 01/22/2006    
// DiagLoopSheet is derived from SpreadSheetInterface and
// implements the spreadsheet containing the list of diag
// loops available in the current breakpoint.

class DiagLoopSheet;
extern DiagLoopSheet * diagLoopSheet;

class EditorSheet;
extern EditorSheet *brkptEditorSheet;

class ViewSheet;
extern ViewSheet *brkptViewSheet;
 
extern Widget ActiveObject;

// defines for the AdjustColumns.
#define ON_OFF_WIDTH  45
#define SCROLL_WIDTH  19

// event handler for the structure notify. This keeps the
// spreadsheet at the same size as the spreadsheet widget
extern void structure_handler ( Widget, XtPointer data, XEvent *event);


