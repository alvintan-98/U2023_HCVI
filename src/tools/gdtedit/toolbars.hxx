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
#include <pointer_base.hxx>
#endif
#ifndef _char_list_hxx_
#include <char_list.hxx>
#endif
#ifndef EVM_TOOLBAR_HXX
#include <evm_toolbar.hxx>
#endif
#ifndef EVM_FAST_HELP_HXX
#include <evm_fast_help.hxx> 
#endif
 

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


void tb_load_cb ( Widget, XtPointer, XtPointer);
void tb_name_cb ( Widget, XtPointer, XtPointer);
void tb_save_cb ( Widget, XtPointer, XtPointer);
void tb_saveas_cb ( Widget, XtPointer, XtPointer);
void tb_showgrid_cb ( Widget, XtPointer, XtPointer);
void tb_gridsnap_cb ( Widget, XtPointer, XtPointer);
void tb_gridsize_cb ( Widget, XtPointer, XtPointer);
void tb_snapsize_cb ( Widget, XtPointer, XtPointer);
void tb_color_cb ( Widget, XtPointer, XtPointer);
void tb_linewidth_cb ( Widget, XtPointer, XtPointer);
void tb_linestyle_cb ( Widget, XtPointer, XtPointer);
void tb_fill_cb ( Widget, XtPointer, XtPointer);
void tb_fontfamily_cb ( Widget, XtPointer, XtPointer);
void tb_fontpoints_cb(Widget, XtPointer, XtPointer); 
void tb_editmode_cb(Widget, XtPointer, XtPointer); 
void tb_editobject_cb(Widget, XtPointer, XtPointer); 

void UpdateToolbars();
void SetUpToolbars();
void DestroyToolbars();
void tb_poll_cb ( Widget, XtPointer, XtPointer );

// defines for widget indexes in toolbars
#define FILE_LOAD 0
// separator 1
#define FILE_NAME 2
// separator 3
#define FILE_SAVE 4
// separator 5
#define FILE_SAVEAS 6
//sep 7

 
#define GRID_SHOW 0
//sep 1
#define GRID_SNAP 2
//sep 3
#define GRID_VALUE 4
//sep 5
#define GDID_SNAPV 6
//sep 7

#define LINE_LABEL 0
#define LINE_COLOR 1
//sep 2
#define LINE_WIDTH 3
//sep 4
#define LINE_STYLE 5
#define LINE_FILL 6
//sep 7

#define FONT_LABEL 0
#define FONT_FAMILY 1
//sep 2
#define FONT_POINTS 3
// sep 4

#define EDIT_MODE 0
#define EDIT_OBJECT 1 


// Add tool bar types. 
enum 
{
  TB_FILE = 0,
  TB_GRID,
  TB_LINE,
  TB_FONT,
  TB_EDIT
};

// Local tool bar status .
enum 
{
  TB_STANDARD_SHOW = 0, 
  TB_STANDARD_HIDE
};

// Arbitrarily set the max number of toolbars.
#define MAX_TOOLBARS 7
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

extern ToolBarConfig File_tb_config[];
extern ToolBarConfig Grid_tb_config[];
extern ToolBarConfig Line_tb_config[];
extern ToolBarConfig Font_tb_config[];
extern ToolBarConfig Edit_tb_config[];


//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
// Author: Val  Greene
// Module: evm_tab_manager.hxx
// Created: Apr 24, 2006
// Description:
//    Get rid of the stupid motif tabs! Boi they are annoying.
//    Unbelievably, you cant remove an XmNotebook tab! Creating
//    the tabs has to be done in a specific order, or else bizzare
//    things happen!
//  Make one closer to Win, having these abilities...
//  x-1. Insert tab 
//  x-2. Delete tab
//  x-3. rename tab
//  x-4. move tab (odd selection problems need to be cleared up)
//  x-5. copy tab
//  6. color tab
//  x-7. select tab
//     x- there is always a selected tab
//     - selected tab should always be visible?
//     x- there is a tab selected "callback"
//     x- there is a programmatic tab change method. ( doesnt update visuals )
//  8. integrated tab scroller
//     - scrolls by tab
//  x-9. adjustable slope value for tab sides
//  x-10. top or bottom tabs - no side tabs
//  x-11. embed widgets ( tested for well behaved widgets...)
//  x-12. tab renderer autosizes to text length
//  13. popup menu? needs "tab under mouse" function.
// 14. add tab close service -- still crashes, bad management of selected?
// x-15. add double click in tab(s) callback
// x-16. add per-tab tooltip (needs help with implementation)
// x-17. add ability to set new widget contents at an index, optionally destroying
//    old widget.
// x-18. make tab form names unique. - it dont work that way...
// x-19. add method that returns the currently selected tabs child widget


#ifndef _STDIO_H
#include <stdio.h>
#endif
#ifndef _STDLIB_H
#include <stdlib.h>
#endif
#ifndef _Xm_h
#include <Xm/Xm.h>
#endif
#ifndef _XmForm_h
#include <Xm/Form.h>
#endif
#ifndef _XmDrawingArea_h
#include <Xm/DrawingA.h>
#endif
#ifndef _XmDButton_h
#include <Xm/DrawnB.h>
#endif
#ifndef _POINTER_BASE_
#include <pointer_base.hxx>
#endif

// tab position defines
#define EVM_TAB_BOTTOM 0 
#define EVM_TAB_TOP    1

class evm_tab
{
private:
  char *tabString;    // string in the tab
  Widget childWidget; // controlled widget
  int sensitive;      // grey out tabs 7/30/06 VG
  int xpos, width;    // xposition, width = graphical string length + slope + slope
  char *toolTip;      // per tab tooltip 8/9/06
public:
  evm_tab ( const char*, Widget, int );
  virtual ~evm_tab();
  void set_str ( const char* );
  void set_widget (Widget value) { childWidget = value; }
  void set_width (int value ) { width = value; }
  void set_xpos (int value ) { xpos = value; }
  void set_xw (int xx, int wx ) { xpos = xx; width = wx; }
  const char * get_str() { return (const char *)tabString; }
  Widget get_widget()  { return childWidget; }
  int get_width() { return width; } 
  int get_xpos() { return xpos; } 
  void set_sensitive (int value) { sensitive = value; }
  int get_sensitive() { return sensitive; }
  void set_tooltip ( const char* );
  const char* get_tooltip() { return toolTip; }
};

class evm_tab_manager : public pointer_base
{
private :
protected:
  Widget parent_widget; // the parent widget, used in creation
  Widget tabManager; // form widget that holds everything
  Widget leftForm; // for user embedded widgets
  Widget rightForm; // for user embedded widgets
  Widget tabArea; // drawing area containing the tab graphics

  int selected; // selected tab, one must always be selected.
  int edge_slope; // how steep the slope is, on the sides of the tabs
  int tab_orientation; // top or bottom.

  int closer_service; // tab closer control 8-10-06, default = off
  int move_service; // allow user to move tabs interactively, default = off
  int copy_service; // allow user to copy tabs interactively, default = off

  evm_tab *alloc_node (const char *iname, Widget ichild, int iwidth);
  void dealloc_node ( int at_index );
  evm_tab* get_tab(int);

  XtCallbackProc page_notify_callback; // persistant callback 
  XtCallbackProc doubleclick_callback; // persistant callback 
  XtCallbackProc delete_notification_callback; // persistant callback 
  XtCallbackProc tooltip_change_callback; // persistant callback 

public:
  evm_tab_manager ( Widget parent, int orientation=EVM_TAB_BOTTOM, int slope=8 );
  virtual ~evm_tab_manager();
  
  Widget get_manager(); // the widget that contains this assembly, use
                        // this widget to parent user tab children
  Widget get_tabs();  // the drawn button that contains the tabs
  int get_slope();  // returns the slope value for the sides of the tabs
  int get_orientation(); // returns tab orientation should be EVM_TAB_BOTTOM or EVM_TAB_TOP
  void set_slope ( int ); // sets the slope on the sides of the tabs
  void set_orientation ( int ); // sets the tab orientation, should be EVM_TAB_BOTTOM or EVM_TAB_TOP
   
  int num_tabs(); // returns the number of tabs
  const char *get_tab_name ( unsigned ); // returns string in the tab
  void set_tab_name ( unsigned, const char* ); // changes the sting in the tab
  Widget get_tab_widget (unsigned); // returns the controlled widget
  int get_tab_width (unsigned); // returns the pixel width of the tab
  int get_tab_xpos (unsigned); // returns the pixel x position of the tab
  int get_tab_height (); // returns the pixel height of the tab
  void set_tab_width (unsigned, int widx, int xpos = 0 ); // sets the pixel width, xpos of the tab
  void set_tab_sensitive ( unsigned, int ); // sets the tab sensitive state.
  int get_tab_sensitive ( unsigned ); // returns the tab sensitive state.
  const char *get_tab_tooltip ( unsigned ); // returns tooltip for the tab
  void set_tab_tooltip ( unsigned, const char* ); // changes the tooltip for the tab
   
  // selected tab
  int select_tab (int pos, int and_render=True ); // select this tab, optional tab redraw 
  int selected_tab(); // returns the currently selected tab number
  Widget selected_child(); // returns the currently selected tabs child widget
  
  // tab management
  void set_tab_widget ( unsigned, Widget, int ); // sets the child widget, optional clear old
  int insert_tab( int atpos, const char *name, Widget child ); // insert a new tab name, child.
                // The child widget has the (correct) form attachments done automatically.
  int append_tab( const char *name, Widget child ); // append a new tab name, child
  int delete_tab( int atpos ); // delete the tab, destroys the child widget
   
  // drawing
  void render(); // draws the tab assembly
  
  // widget embedding
  Widget get_embed_left(); // if embedding widgets, use this widget as the parent for the left area.
  Widget get_embed_right();// if embedding widgets, use this widget as the parent for the right area.
  void add_form_left ( Widget ); // adds correctly parented widget to the left form area, the 
  // form attachments are done inside this function
  void add_form_right ( Widget );// adds correctly parented widget to the right form area
     
  // tab services
  void set_move_service ( int ); // move service, move tabs with Shift+M1
  int get_move_service ();
  void set_copy_service ( int ); // copy service, copy tabs with Ctrl+M1
  int get_copy_service ();
  void set_close_service(int value); // tab closer service
  int get_close_service();

  // move, copy tabs
  int move_tab( int tab, int topos ); // simple swap
  int copy_tab( int tab, int topos ); // note - does shallow copy for child widget

  // user changed page callback
  void add_page_change ( XtCallbackProc callback ); 
  void add_doubleclick ( XtCallbackProc callback ); 
  void delete_page ( XtCallbackProc callback ); 
  XtCallbackProc get_tooltip_callback(); 
  XtCallbackProc get_doubleclick_callback(); 

  // internal tab callback
  static void evm_tab_manager_events (Widget, XtPointer, XtPointer ); 
};


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:


#endif
