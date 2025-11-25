////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 2006 by LTX                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#ifndef _TOOLBARS_HXX_
#define  _TOOLBARS_HXX_
#include <stdio.h>
#include <stdlib.h>


#ifndef _XtIntrinsic_h
#include <X11/Intrinsic.h>
#endif
#ifndef _Xm_h
#include <Xm/Xm.h>
#endif
#ifndef _XmText_h
#include <Xm/Text.h>
#endif
#ifndef _XmPButton_h
#include <Xm/PushB.h>
#endif
#ifndef _XmList_h
#include <Xm/List.h>
#endif
#ifndef _XmLabel_h
#include <Xm/Label.h>
#endif
#ifndef _XmToggle_h
#include <Xm/ToggleB.h>
#endif
#ifndef _XmComboBox_h
#include <Xm/ComboBox.h>
#endif
#ifndef _SSpinB_h
#include <Xm/SSpinB.h>
#endif
#ifndef _XmTextF_h
#include <Xm/TextF.h>
#endif
#ifndef _POINTER_BASE_
#endif
#ifndef _char_list_hxx_
#include <string.h>
#endif
#ifndef EVM_TOOLBAR_HXX
#include <evm_toolbar.hxx>
#endif
#ifndef EVM_FAST_HELP_HXX
#include <evm_fast_help.hxx>
#endif
#ifndef SITE_BAR_H
#include <sitebar.h>

#endif


/** gdt help is a derived fast_help class that adds the
    ability to encode a set of entries to prune dynamically,
    since the block diagrams bring in a whole set of tooltips
    when they are loaded, you can end up with a bloated set
    of tooltips. 112722

    I am going to add a value to the "where" field in the
    fast_help_item and hope that it is not used outside of
    the api to implement this feature.
*/
#define GDT_HELP_FLAG 0x100

class gdt_help : public fast_help
{
 public:
  gdt_help(Widget w = NULL, int delay = 500);
  virtual ~gdt_help();
  virtual void add_diagram_help ( Widget widget = NULL, const char *str = NULL,
				  int wh = FH_NONE, int dur = 2000 );
  virtual void clear_diagram_help(); // removes all diagram help entries
  virtual int get_help_where( Widget ); /// need to filter the added flag
  virtual int is_diagram_help ( Widget ); /// is this entry related to a block diagram?
};


extern gdt_help *fhelp;


void AddToolTip ( Widget widget, const char* tip );

//   #####   ####    ####   #       #####     ##    #####
//     #    #    #  #    #  #       #    #   #  #   #    #
//     #    #    #  #    #  #       #####   #    #  #    #
//     #    #    #  #    #  #       #    #  ######  #####
//     #    #    #  #    #  #       #    #  #    #  #   #
//     #     ####    ####   ######  #####   #    #  #    #

// variables for the tool bars
extern Widget ActiveObject;
extern Widget ActiveInstrument;
extern evm_toolbar *Toolbarx; // toolbar object
extern SiteBarMotif * SiteBarx; // sitebar that was created and lives in
extern Widget ApplyButton; // 129380 2010-06-21 MEM

void tb_open_cb ( Widget, XtPointer, XtPointer);
void tb_name_cb ( Widget, XtPointer, XtPointer);
void tb_apply_cb ( Widget, XtPointer, XtPointer);
void tb_imm_cb ( Widget, XtPointer, XtPointer);
void tb_pingroup_cb ( Widget, XtPointer, XtPointer);
void tb_allpinwr_cb ( Widget, XtPointer, XtPointer);
void tb_allsitewr_cb ( Widget, XtPointer, XtPointer);
void tb_refresh_cb ( Widget, XtPointer, XtPointer);
void UpdateToolbars();
void SetUpToolbars();
void DestroyToolbars();

void tb_showinstr( Widget, XtPointer, XtPointer ); // 111559
void tb_nextd_cb( Widget, XtPointer, XtPointer); // 112722 add next,prev toolbar buttons
void tb_prevd_cb( Widget, XtPointer, XtPointer);
void tb_nextb_cb( Widget, XtPointer, XtPointer); //115135
void tb_prevb_cb( Widget, XtPointer, XtPointer);


// defines for widget indexes in toolbars
#define TOOL_GDTPB 0
// separator 1
#define TOOL_GDTTXT 2
// separator 3
#define TOOL_DEBUG 4
// future display combo? yes in 127039
#define TOOL_DISPLAY 4

#define STD_APPLY  0
// separator 1
#define STD_IMM    2
#define STD_APIN   3
#define STD_ASITE  4
// separator
#define STD_STORE  6
// separator
#define STD_RECALL 8
// separator
#define STD_REFSH  10
// separator

#define SETUP_PINPB   0
// separator 1
#define SETUP_PINTXT  2
// separator 3
#define SETUP_GDTPB   4
// separator 4
#define SETUP_GDTTXT 6
// separator 7
#define SETUP_SITEPB   8
// separator 9
#define SETUP_SITECOMBO 10
// separator 11
#define SETUP_PREV  12 // 112722
#define SETUP_NEXT  13 // 112722
#define SETUP_PREVB  14 //115135
#define SETUP_NEXTB  15 //115135


// Add tool bar types.
enum
{
  TB_GDT_TOOL = 0,
  TB_STANDARD,
  TB_SETUP,
  TB_SITEBAR
};

// Local tool bar status .
enum
{
  TB_STANDARD_SHOW = 0,
  TB_STANDARD_HIDE
};

// Arbitrarily set the max number of toolbars.
#define MAX_TOOLBARS 5
#define SEPARATOR_WIDTH 15

// this datastructure provides one stop shopping for the various
// tool bar buttons. There are several pixmaps and tips that we
// we need to track and keep in sync.
struct ToolBarConfig {
  const char * name;                  // the name that will appear
  const char **pixmap_data;   // data for the embedded PIXMAP, for our button when armed
  const char * tip;                   // tip to add to our button
  int          button_type;
  int          id;                    // could be cache id or menu id
  XtCallbackProc activateCallback;    // toolbar item's callback function
};

extern ToolBarConfig Standard_tb_config[];
extern ToolBarConfig Tool_tb_config[];
extern ToolBarConfig Instrument_tb_config[];

// 148063 2014-01-29 MEM GDT's interface into the Site Control.
class GDTSitesDataSource : public SitesDataSource
{
protected:
public:
  // GDTSitesDataSource -
  //
  // maxsites   - to deal with
  // active    - this is the active sites that the tool MIGHT look at
  // viewable  - this is the system's set of viewable sites.

  GDTSitesDataSource(int maxsites, ev_SiteInfo& active, ev_SiteInfo& viewable);
  virtual ~GDTSitesDataSource(){}

  // abstract's function call. Use this to call StartSiteUpdate
  virtual void UpdateForSites();

  // starts the Update Timer
  virtual void StartSiteUpdate();
};

#endif
