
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
#include <evm_noname.hxx>
#include "Axis.hxx"
#include "DataHolder.hxx"
#include "Test.hxx"
#include "MasterCellList.hxx"
#include "EVO_Region.hxx"
#include "array_typedefs.hxx"
#include <motif_common.hxx>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>
#include <evm_menu.hxx>
#include <Xm/CascadeBG.h>
#include <Xm/Separator.h>
#include <math.h>
#include <Xm/PanedW.h>
#include "globalWid.hxx"
#include <tool_swto.hxx>

#define BGO_UDA 0
#define BGO_LDA 1

extern SwPinstateObject *swtest;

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
extern const char *program_name;
extern Display* DisplayP;
extern Window WindowID;

void create_tool_menubar( Widget parent);
void exit_tool( Widget w, int tool_request );
void make_complex_app( Widget parent );

void get_object ();  // used by file-find and more button activations
void set_message_text ( Widget w, const char* string );

/* ui defines for colors and fonts  */

#define GCM_COLOR_0 5
#define GCM_COLOR_1 6
#define GCM_COLOR_2 7
#define GCM_COLOR_3 8
#define GCM_COLOR_4 9
#define GCM_COLOR_5 10
#define GCM_COLOR_6 11
#define GCM_COLOR_7 12
#define GCM_COLOR_8 13

#define   NUM_COLOR_XDEFS           9
#define   NUM_FONT_XDEFS            3
#define   NUM_XDEFS                 NUM_COLOR_XDEFS + NUM_FONT_XDEFS
#define   CELL_BORD_COLOR           8                // cell border color
#define   CELL_TEXT_COLOR           7                // cell text color
#define   TITLE_TEXT_COLOR          6                // title text color index
#define   TOGGLE_COLOR              5                // toggle color index
#define   RENDER_COLOR              4                // render color index
#define   SHADOW_TOP                3
#define   SHADOW_BOTTOM             2

#define   EV_OPT_PINSTATE       "-pinstate"
#define   EV_OPT_COMM           "-shmptr"
