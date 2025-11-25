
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
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>
#include <Xm/CascadeBG.h>
#include <Xm/Separator.h>
#include <math.h>
#include <Xm/PanedW.h>
#include "globalWid.hxx"
#include <tool_swto.hxx>

#define BGO_UDA 0
#define BGO_LDA 1

extern SwSpecObject *swtest;

extern Pixmap icon_map;
extern Pixmap ltx_map;
extern char *program_name; 
extern EV_Comm *parent_comm; 
extern Display* DisplayP;
extern Window WindowID;
#define BACKGROUND_COLOR   01  
#define PARM_TEXT_COLOR    15
#define CAT_COLOR          16
#define CAT_TEXT_COLOR     17
#define MASK_COLOR         18
#define EXPR_DISP_COLOR    19
#define DRAG_COLOR         20
#define SUBCAT_TEXT_COLOR  21
#define INHERIT_TEXT_COLOR 22

