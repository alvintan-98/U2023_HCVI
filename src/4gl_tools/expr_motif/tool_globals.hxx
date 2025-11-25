

#define MODE_VIEW_GRAPH 0
#define MODE_VIEW_BARS  1
#define MODE_VIEW_SHEET 2
#define MODE_VIEW_UNKNOWN 3

#define Y_DIMENSION 2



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
#include  "fm_tool_help.h"   // Frame Tech. help system
#include <motif_common.hxx>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>
#include <Xm/CascadeBG.h>
#include <Xm/Separator.h>
#include <math.h>
#include <Xm/PanedW.h>
#include <globalWid.hxx>
#include <tool_frames.hxx>
#include <SciPlot.h> // 101268

struct siplot_key
{
  int num;
  double *x_array;
  double *y_array;
  char *name;
}; 

struct siplot_config
{
  const char *color;
  int point_style;
  int pixel;
};


extern Pixmap icon_map;
extern Pixmap ltx_map;
extern const char *program_name;
extern EV_Comm *parent_comm; 
extern Display* DisplayP;
extern Window WindowID;
extern array_frame *text_array;
extern Gcm *gcm;
extern Expr *expr_holder; 
extern int array_view_mode;
extern Widget graph; // 101268 Sciplot integration
extern siplot_key sci_list_ref[256]; // 101268

extern  double xlowlimit; // x axis low value
extern double xhighlimit; // x axis hi value
extern int num_steps;     // how many steps on the x axis
extern double step_value; // value of a step
extern double scroll_to;  // where we are scrolled to 
extern double range_to;   // thumb size, ie how much we can view.
