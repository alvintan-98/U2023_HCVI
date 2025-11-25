
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include  <signal.h>
#include <X11/Intrinsic.h>
#include <X11/StringDefs.h>
#include <Xm/Protocols.h>
#include <Xm/Xm.h>
#include <Xm/Text.h>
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
#include  "fm_tool_help.h"   // Frame Tech. help system
#include <motif_common.hxx>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>
#include <ev_motif_common.hxx>
#include <evm_menu.hxx>
#include <Xm/CascadeBG.h>
#include <Xm/Separator.h>
#include <obj_frame.hxx>
#include "include/EVO_ExternalRef.hxx"
#include <Xm/PanedW.h>
#include "globalWid.hxx"

#define BGO_UDA 0
#define BGO_LDA 1

extern evm_pulldown *evm_file_menu;  // pulldown menu objects
extern evm_pulldown *evm_edit_menu;
extern evm_pulldown *evm_view_menu;
extern evm_pulldown *evm_help_menu;

extern Widget tool_shell;
extern Widget menu_bar;
extern Widget main_window;
extern Widget work_form;

extern Pixmap icon_map;
extern Pixmap ltx_map;
extern char *program_name;
extern EV_Comm *parent_comm; 
extern Display* DisplayP;
extern Window WindowID;

void create_tool_menubar( Widget parent);
void exit_tool( Widget w, int tool_request );
void make_complex_app( Widget parent );
void client_message_handler( Widget w, XtPointer cl, XEvent *event );

void get_object ();  // used by file-find and more button activations
