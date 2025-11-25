//
// Copyright (C) LTX 1998, ALL RIGHTS RESERVED
//
// Author: Val Greene
// Module: ProgramControlPanel.hxx
// Created: Nov 13, 1998
// Description: Provide a consistant interface
//    for program control features.
// Please note that when the three letter acromin 'PCP' is used,
// that it refers to the program control panel, not angel dust.
// Not that the effects are altogether too similar ;)
//

#ifndef PROGCONTROL_HXX
#define PROGCONTROL_HXX

#include <stdio.h>
#include <stdlib.h>

#include <X11/Intrinsic.h>
#include <X11/Xlib.h>
#include <Xm/Xm.h>
#include <Xm/Form.h>
#include <Xm/PushB.h>
#include <Xm/Label.h>
#include <Xm/RowColumn.h>
#include <Xm/ToggleB.h>

// states masks
#define PCPS_Ready   0x01   // States are mutually exclusive. There are only 8 states
#define PCPS_Running 0x02   // avaliable, more are not (really) required.
#define PCPS_Break   0x04   // In case of non-exclusive states being delivered, the 
#define PCPS_Busy    0x08   // lowest value state will be accepted.
#define PCPS_Reset   0x10
#define PCPS_App1    0x20
#define PCPS_App2    0x40
#define PCPS_App3    0x80

#define PCPS_ALL     0xFF 
#define PCPS_NONE    0

// button masks
#define PCPB_Status1   0x0001
#define PCPB_Status2   0x0002
#define PCPB_Start     0x0004  // there are some standard buttons/label in this object. These
#define PCPB_Restart   0x0008  // masks are for state actions.
#define PCPB_Reset     0x0010
#define PCPB_Resume    0x0020
#define PCPB_Custom1   0x0040
#define PCPB_Custom2   0x0080
#define PCPB_Custom3   0x0100
#define PCPB_Custom4   0x0200
#define PCPB_Custom5   0x0300
#define PCPB_Custom6   0x0800 
#define PCPB_Custom7   0x1000
#define PCPB_Custom8   0x2000
#define PCPB_Custom9   0x4000

#define PCP_Default ( PCPB_Start | PCPB_Reset | PCPB_Restart | PCPB_Status1 )

// button numbers 
#define PCPN_StatusLabel1    0
#define PCPN_StatusLabel2    1
#define PCPN_StartButton     2 
#define PCPN_RestartButton   3
#define PCPN_ResetButton     4
#define PCPN_ResumeButton    5
#define PCPN_Custom1Button   6
#define PCPN_Custom2Button   7
#define PCPN_Custom3Button   8
#define PCPN_Custom4Button   9
#define PCPN_Custom5Button   10
#define PCPN_Custom6Button   11
#define PCPN_Custom7Button   12
#define PCPN_Custom8Button   13
#define PCPN_Custom9Button   14
#define PCPN_MaxButton       15

const int max_pcp_items = PCPN_MaxButton;

class entryControl // this is a class which embodies a "button" in the PCP
{
public:
  entryControl();
  ~entryControl();
  virtual void add_panel ( Widget *value ); // insert live widget in main user interface
  virtual void add_menu ( Widget *value );  // insert live widget in config menu
  virtual void in_production ( int value ); // is this visible in production mode ?
  virtual void is_wanted ( int value ); // is this needed for the interface ?
  virtual void set_gray ( int mask );   // in what states should the widget be gray ?
  virtual int production(); // returns value of production flag
  virtual int wanted();     // returns wanted value
  virtual int gray();       // returns gray mask
  virtual int get_gray_override(); // returns gray override flag - app specific
  virtual int visible();    // value from menu toggle widget
  virtual Widget* panel();  // returns widget in the main display
  virtual Widget* menu();   // returns widget in config menu
  void change_state ( int new_state );  // do intrinsic state behavior
  void change_production ( int value ); // do change to/from production mode
  void set_gray_override ( int value ); // application specific graying action
  
private:
  int production_flag; // is this visible in production mode ?
  int wanted_flag;     // is this needed for the interface ?
  int gray_mask;       // in what states should the widget be gray
  int gray_override;   // does the app have special requirements ?
  Widget *in_panel;    // pushhbutton or label
  Widget *in_menu;     // toggle widget
};

class ProgControlPanel // This is the actual Program Control Panel.
{
public:
  ProgControlPanel( Widget parent, int user_config = True ); // needs app context to collect xdefs ?
  virtual ~ProgControlPanel();

  // button methods
  virtual void select_buttons( int buttons_mask = PCP_Default, int show_mask = 0 ); // which buttons/labels to display
  virtual void set_label ( int button_number, const char *label ); // change displayed string
  virtual void set_color ( int button_number, Pixel new_color ); // change bg color of widget
  virtual void set_gray_mask( int button_number, int mask ); // which states should gray out the widget
  virtual void set_gray_override( int button_number, int value ); //app  should gray out the widget
  virtual int get_gray_override( int button_number  ); // app gray out the widget
  virtual int gray_mask( int button_number );  // return gray mask for widget
  virtual void set_wanted( int button_number, int value ); // programmer accessable widget selection
  virtual int wanted( int button_number );    // return wanted mask for object
  virtual void set_prod( int button_number, int value ); // programmer accessable widget selection
  virtual int prod( int button_number );    // return wanted mask for object
  virtual void change_visible ( int button_number, int toggle_state ); // action from popup menu selection
  virtual void add_callback( int button_number, XtCallbackProc callback, XtPointer value ); // for button actions
  static void change_wanted( Widget, XtPointer, XmToggleButtonCallbackStruct * ); // for config menu
  static void config_post(Widget, XtPointer, XEvent *, Boolean * );

  //behavior actions
  virtual void set_state ( int new_state );   // change the state of the object
  virtual int state();                        // return current state of the object
  virtual void set_config( int value );       // set if user should be able to config the interface ( thru popup menu).
  virtual int config();                       // returns the value for configure flag
  virtual void set_prodeng ( int new_state ); // change production-engineering mode
  virtual int prodeng();                      // return prod/eng flag
  virtual void collect_messages ( int msg1, int msg2, int msg3, int msg4 ); // from target client messages
  
  // widgets
  virtual Widget get_base();          // return the main widget of this object for app specific integration.
  virtual Widget get_rc();            // returns row column where the buttons live
  virtual Widget get_config();        // returns a popup menu 
  virtual Widget get_button ( int button_number );       // returns the buttons, labels aka widgets
  virtual Widget get_menu ( int button_number );         // returns toggles in config menu
  virtual entryControl *get_entry ( int button_number ); // returns entry class element

protected:

  Widget base_widget; 
  Widget rc_widget;
  Widget config_popup; // internal widgets
  int prodeng_state;   // is it in engineering or production mode
  int current_state;   // what the interface is doing right now.
  int allow_config;    // should the user be able to configure the interface
  entryControl *entry[max_pcp_items];  // entry objects - is this enough ?

};


class enVisionPcp : public ProgControlPanel
{
public:
  
  enVisionPcp (Widget parent, int user_config = True );
  ~enVisionPcp();
  
  static void pcp_reset ( Widget widget, XtPointer pcp_ptr, XtPointer );
  static void pcp_test ( Widget widget, XtPointer pcp_ptr, XtPointer );
  static void pcp_retest ( Widget widget, XtPointer pcp_ptr, XtPointer );
  static void pcp_resume ( Widget widget, XtPointer pcp_ptr, XtPointer ); 

protected :
  
};


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif

