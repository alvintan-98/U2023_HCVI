//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Val Greene
// Module: ev_toolbar.hxx
// Created: Feb 14, 2002
// Description: hb2m
//

#ifndef EVM_TOOLBAR_HXX
#define EVM_TOOLBAR_HXX

#define DEF_NUM_TOOLBARS 50
#define WIDGET_FRAME -2
#define WIDGET_THUMB -1

#include <motif_common.hxx>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <Xm/Xm.h>
#include <evm_multimenu.hxx>
#include "include/primitives.h"
#include <char_list_xt.hxx>
#include <xpm.h>
#include <Xm/DialogS.h>
#include <Xm/ScrolledW.h>
#include <Xm/Form.h>
#include <Xm/Frame.h>
#include <Xm/ToggleB.h>
#include <Xm/BulletinB.h>
#include <Xm/TextF.h>
#include <Xm/ComboBox.h>
#include <Xm/SSpinB.h>
#include <Xm/DrawnB.h>

/* XPM */
static const char * thumbv_xpm[] = {
/* width height ncolors cpp [x_hot y_hot] */
"30 10 4 1 0 0",
/* colors */
"       s iconColor2    m white c white",
".      s iconColor1    m black c black",
"X      s iconGray5     m black c #737373737373",
"o      s iconGray2     m white c #bdbdbdbdbdbd",
/* pixels */
"                              ",
"                              ",
"           Xo  Xo  Xo  Xo  Xo ",
" ....      oo  oo  oo  oo  oo ",
" .....                        ",
" .....                        ",
" ....    Xo  Xo  Xo  Xo  Xo   ",
"         oo  oo  oo  oo  oo   ",
"                              ",
"                              "};
/* XPM */
static const char * thumbh_xpm[] = {
/* width height ncolors cpp [x_hot y_hot] */
"8 28 4 1 0 0",
/* colors */
"       s iconColor2    m white c white",
".      s iconColor1    m black c black",
"X      s iconGray5     m black c #737373737373",
"o      s iconGray2     m white c #bdbdbdbdbdbd",
/* pixels */
"        ",
"  ....  ",
"  ....  ",
"  ....  ",
"  ....  ",
"   ..   ",
"        ",
" Xo     ",
" oo     ",
"     Xo ",
"     oo ",
" Xo     ",
" oo     ",
"     Xo ",
"     oo ",
" Xo     ",
" oo     ",
"     Xo ",
"     oo ",
" Xo     ",
" oo     ",
"     Xo ",
"     oo ",
" Xo     ",
" oo     ",
"     Xo ",
"     oo ",
"        "};

// for adding things into the toolbar
#define XmValTEXTFIELD   XmTITLE + 1  // text field
#define XmValCOMBOBOX    XmTITLE + 2  // combo list+entry
#define XmValCOMBOLIST   XmTITLE + 3  // combo list
#define XmValSPINBOX     XmTITLE + 4  // spinner
#define XmValOPTIONMENU  XmTITLE + 5  // option menu 4-5-02
#define XmValDRAWNBUTTON XmTITLE + 6 // drawn button 

/// toolbar visual states
#define EvmTOOLBAR_NA     0   // toolbar undefined or unrealized, not operational
#define EvmTOOLBAR_HIDE   1   // toolbar and restore button are hidden. 
#define EvmTOOLBAR_MIN    2   // toolbar is minimized, only the restore button is shown
#define EvmTOOLBAR_MAX    3   // toolbar is visible

#define EvmANCHORNONE   0  // row column vs form toolbars 12-8-05 VG
#define EvmROWCOLMODE   0  
#define EvmFORMMODE     1  

// this is the class for an individual toolbar row, a collection of
// items with a single callback, and a control to hide.
// 
class evm_toolbar;

class evm_shadow_bar : public evm_shadow_menu  // holds the recipe for a toolbar
{
protected:
  evm_toolbar *parent_object;   // pointer back to the toolbar container object
  Widget parent_widget;         // pointer back to the toolbar container widget
  Widget hider_toggle;          // declare the "thumb" widget that make the toolbar hide
  Widget row_frame;             // to make the shadows..
  int visual_state;             // what it is doing...
  int Anchor[MULTIMENU_ARG_SIZE]; // array of anchors  12-8-05 VG
  int form_variation;            // based on a form widget instead of a rowcolumn
  evm_toolbar *get_parent_object(); // returns toolbar container object
  // internal method that makes the widgets on demand.
  void build_bar_entry ( int entry_number, int wtype, int gray, int set, 
			 evm_shadow_menu *pullright_menu, Pixmap pix, char *oname, int anchor );
public:
  evm_shadow_bar ( char* name, XtCallbackProc callback=NULL, XtPointer info = NULL,
		   evm_toolbar *tb = NULL, int id = -1, int form = EvmROWCOLMODE );  // constructor

  virtual ~evm_shadow_bar();  // destructor

  // programmer access to build toolbar elements
  void bar_entry ( int XmVaType, int is_sensitive = True, int is_set = False, 
		   int pullright_entry = -1, Pixmap label_pixmap = 0,
		   const char *optname = NULL, int anchor = EvmANCHORNONE ); 
  
  Widget get_parent(); // returns this toolbar's containing widget
  void build_container ( Widget parent, Pixmap thumb_pixmap = 0);  // when to convert recipe to widgets
  void toolbar_hide();  // directive to unmanage the toolbar widgets
  void toolbar_min();  // directive to unmanage the toolbar widgets
  void toolbar_max();  // directive to manage the toolbar widgets 
  static void toolbar_changed ( Widget, XtPointer, XtPointer); // callbacks on the in-tb controls
  Widget get_widget ( int entry_number ); // returns the created widgets in the toolbar, -1 = the thumb.
  int get_visual_state(); // returns visual state of this toolbar

  /// overrides to insulate the embedded toggle widget...
  void enable_entry ( int entry_number );    // enable an entry in the menu.
  void disable_entry ( int entry_number );   // disable an entry in the menu.
  void show_entry ( int entry_number );      // show a hidden entry in toolbar
  void hide_entry ( int entry_number );      // hide entry in toolbar
  void set_toggle ( int entry_number, int set_state=True );
  void DebugDump(); // report of contents to stderr.

  // 100136 05-16-2005 MEM 
  // this allows the toolbar to attach the window enter/leave event handler
  Widget get_undocker() {return hider_toggle;}

  // access to internal toolbar components
  void set_text_callback ( int entry_number, XtCallbackProc callback );  
  void set_spinbox_callback ( int entry_number, XtCallbackProc callback );  
  void set_combobox_callback ( int entry_number, XtCallbackProc callback ); 
  void set_label ( int entry_number, char *value ); 
  void set_text_value ( int entry_number, const char *value ); 
  void set_spinbox_list ( int entry_number, char_list_xt *contents, int init_value=0, int do_sort=0 ); 
  void set_combobox_list ( int entry_number, char_list_xt *contents, int init_value=0, int do_sort=0 ); 
  void set_optionmenu_popup ( int entry_number, Widget menu ); // eek
  int type_entry( int entry_number );    // what type of thing is it
  void insert_pixmap ( int entry_number, char* resource, Pixmap pix ); 
};


// this class is the container for multiple toolbars ( i.e. a row == toolbar )
class evm_toolbar : public evm_multimenu
{
protected :
  Widget dock_widget;     // external widget in the tool that contains the toolbars
  Widget config_box;      // autogen-ed config dialog box.
  Widget control_widget;  // the row column that the proxy toggles live in 
  Widget *toolbar_proxy;  // the toolbar proxy toggle widgets
  evm_shadow_bar **bars;   // array of shadow toolbars
  int num_bars;            // how many
  Pixmap thumb1, thumb2;   // thumb pixmaps
  XtCallbackProc enter_notify_callback; // persistant callback SPR 95700 2/18/2005 MEM

public :  
  evm_toolbar ( Widget parent_widget, int number_of_toolbars = DEF_NUM_TOOLBARS );
  virtual ~evm_toolbar ();

  void create_toolbar ( int menu_number, const char* name, XtCallbackProc callback, int form=EvmROWCOLMODE ); // form 12-8-05 VG 
  void create_toolbar_entry ( int tb_number,
			      int XmVaType,   // type of widget  see p770, bluebook,
			      int is_sensitive = True, // is widget initialized sensitive 
			      int is_set = False, // is widget initialized set ( for toggle buttons )
			      int pullright_menu = -1, // for cascade buttons 9-12-93 VG
			      Pixmap label_pix = 0,
			      const char *optname = NULL,
			      int anchor = EvmANCHORNONE ); // for a form derived toolbar 12-8-05 VG

  evm_shadow_bar *get_toolbar ( int tb_number ); // gets the toolbar recipe 
  Widget get_toolbar_proxy( int which ); // returns the "thumb" widgets which represent closed toolbars
  Widget get_toolbar_widget( int which, int entry ); // widgets in toolbars 4-8-02 VG
  void max_toolbar ( int tb_number ); // makes the toolbar visible
  void min_toolbar ( int tb_number ); // minimizes the toolbar to a button.
  void hide_toolbar ( int tb_number ); // removes toolbar from view.
  int state_toolbar ( int tb_number ); // what is the toolbar doing now
  void finalize(); // at the end of setup...

  void config_toolbar ( Widget dialog_parent ); // creates & manages an autogen toolbar config dialog box

  static void toggle_changed ( Widget, XtPointer, XtPointer); // for internal use, callbacks on the proxies
  void DebugDump();  // report of contents to stderr.

  virtual void set_bar_callback ( int bar_number, XtCallbackProc callback );
  virtual void enable_bar_entry ( int bar_number, int entry_number );  
  virtual void disable_bar_entry ( int bar_number, int entry_number ); 
  virtual void show_bar_entry ( int bar_number, int entry_number );
  virtual void hide_bar_entry ( int bar_number, int entry_number );
  virtual void set_bar_toggle (  int bar_number, int entry_number, int set_state=True );
  virtual void set_bar_optionmenu ( int bar_number, int entry_number, int set_state );
  virtual int bar_entry_sensitive ( int bar_number, int entry_number ); 
  virtual int bar_toggle_set ( int bar_number, int entry_number ); 
  virtual void bar_insert_pixmap ( int bar_number, int entry_number, char *resource, Pixmap pix ); 

  virtual void set_bar_text_callback ( int bar_number, int entry_number, XtCallbackProc callback );  
  virtual void set_bar_spinbox_callback ( int bar_number, int entry_number, XtCallbackProc callback );  
  virtual void set_bar_combobox_callback ( int bar_number, int entry_number, XtCallbackProc callback ); 
  virtual void set_bar_optionmenu_callback ( int bar_number, int entry_number, XtCallbackProc callback ); 
  virtual void set_bar_label ( int bar_number, int entry_number, char *value ); 
  virtual void set_bar_text_value ( int bar_number, int entry_number, char *value ); 
  virtual void set_bar_spinbox_list ( int bar_number, int entry_number,  char_list_xt *contents, int init_value=0, int do_sort=0 ); 
  virtual void set_bar_combobox_list ( int bar_number, int entry_number, char_list_xt *contents, int init_value=0, int do_sort=0 ); 
  // for thumb entry reporting to status bar. 12-06-04 VG (HB Amanda)
  virtual void set_thumb_entry_callback(XtCallbackProc callback);
};



#endif





