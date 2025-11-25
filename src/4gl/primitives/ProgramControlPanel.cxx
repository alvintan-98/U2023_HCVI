//
// Copyright (C) Trillium A Division of LTX 1998
//               ALL RIGHTS RESERVED
//
// Author: Val Greene
// Module: ProgramControlPanel.cxx
// Created: Nov 13, 1998
// Description:
//    for program control features.
// Please note that when the three letter acromin 'PCP' is used,
// that it refers to the program control panel, not angel dust.
//
#ifdef GOT_HELP
    Applications Notes for Program Control Panel GUI

Meta-States
  There are eight broad states which the PCP can be in.
  There is also a control for engineering, production mode
  access.
  
Meta-Actions
  In response to the 8 states, the programmer can select
  if the buttons remain sensitive during the state.

Application initialization
  The programmer can select which buttons are to be used
  in each implementation of the PCP. The programmer can
  also decide if the user can configure the interface.
 
Application configuration
  

Application callbacks
  Each button will have a callback which must be supplied
  by the application. Care will have to be exercised not
  to do blocking actions in these callbacks or the GUI will
  lock up.

User Configuration
  Any buttons that are ungrayed in the m3 popup can be managed
  by the user. 

#endif



#include <ProgramControlPanel.hxx>
  
entryControl::entryControl() : 
  production_flag(True),   // is this visible in production mode ?
  wanted_flag (False),     // is this needed for the interface ?
  gray_mask(0),            // in what states should the widget be gray ? 
  gray_override(False),    // does the app have special graying requirements ?
  in_panel(NULL),          // pushhbutton or label
  in_menu(NULL)            // toggle widget 
{

}

entryControl::~entryControl()
{
  in_panel = NULL;  // pushhbutton or label
  in_menu = NULL;   // toggle widget 
}

void entryControl::add_panel ( Widget *value )  // insert live widget
{
  in_panel = value; // store live pointer
}

void entryControl::add_menu ( Widget *value ) // insert live widget
{
  in_menu = value;// store live pointer
}

void entryControl::in_production ( int value ) // is this visible in production mode ?
{
  production_flag = value; // is this visible in production mode ?
}

void entryControl::is_wanted ( int value )  // is this needed for the interface ?
{
  wanted_flag = value;
  if ( wanted_flag )  // programmer wants this accessable
    {
      if ( in_menu ) // update popup menu 
	{
	  XmToggleButtonSetState( *in_menu, True, False );
	  XtSetSensitive ( *in_menu, True );
	}
      if ( in_panel ) // update PCP 
	  XtManageChild ( *in_panel );
    }
  else // unwanted by programmer/integrator
    {
      if ( in_menu ) // update popup menu 
	{
	  XmToggleButtonSetState( *in_menu, False, False );
	  XtSetSensitive ( *in_menu, False );
	}
      if ( in_panel )// update PCP 
	{
	  XtVaSetValues( *in_panel, XmNwidth, 1, NULL );
	  XtUnmanageChild ( *in_panel ); 
	}
    }
}

void entryControl::set_gray ( int mask ) // in what states should the widget be gray ?
{
  gray_mask = mask;
}

void entryControl::set_gray_override ( int value ) // in what states should the widget be gray ?
{
  gray_override = value; // assign value
  if ( gray_override )   // emergency! gray it immediately!
    if ( in_panel )      // else let the normal state change behavior do what it will.
      XtSetSensitive ( *in_panel, False );
}

int entryControl::production() { return production_flag; } // returns value of production flag
int entryControl::wanted() { return wanted_flag; }  // returns wanted value
int entryControl::gray() { return gray_mask; } // returns gray mask
Widget* entryControl::panel() { return in_panel; }// returns widget in the main display
Widget* entryControl::menu() { return in_menu; }  // returns widget in config menu
int entryControl::get_gray_override() { return gray_override; } // returns gray override flag - app specific

int entryControl::visible() // value from menu toggle widget
{
  if ( in_menu ) return ( XmToggleButtonGetState(*in_menu) );    
  return ( False );
}

void entryControl::change_state ( int new_state )  // do intrinsic state behavior
{
  // match new state to gray mask, do the required action.
  int is_gray = True;
  if ( new_state & gray_mask ) is_gray = False; // lowest priority setting
  if ( gray_override == True ) is_gray = False; // highest priority - ignore state transitions
  if ( in_panel )
    {
      Boolean sens = FALSE;
      XtVaGetValues( *in_panel, XmNsensitive, &sens, NULL);
      if ( ( sens == False && is_gray == True )
	   || ( sens == True && is_gray == False )) // only do this is not the same, it has a visual effect
	XtSetSensitive ( *in_panel, is_gray );
    } 
} 

void entryControl::change_production ( int value )  // do change to/from production mode
{
  if ( value ) // were going into production mode, hide and disable
    {          // depending on internal production flag
      if ( !production() ) // were not suppose to be here in production
	{
	  if ( in_panel ) // remove from PCP
	    if ( XtIsManaged( *in_panel )) XtUnmanageChild(*in_panel); // hide it
	  if ( in_menu ) // unset, and gray in popup menu
	    {
	      XmToggleButtonSetState( *in_menu, False, False ); // unset value in config popup
	      XtSetSensitive ( *in_menu, False ); // disable it in config popup
	    }
	}
    }
  else // were coming out of production
    { // restore eng-only widgets  ( except the unwanted ones )
      if ( wanted() ) // we should possible do this
	if ( !production() ) // were not suppose to be here in production
	  {
	    if ( in_panel )
	      if ( !XtIsManaged( *in_panel ) )
		{
		  XtManageChild(*in_panel);
		  if ( in_menu )
		    {
		      XmToggleButtonSetState( *in_menu, True, False ); // unset value in config popup
		      XtSetSensitive ( *in_menu, True ); // disable it in config popup
		    }
		}
	  }
    }
}

ProgControlPanel::ProgControlPanel ( Widget parent, int user_config ) :
    base_widget(NULL),
    rc_widget (NULL),
    config_popup(NULL),         // internal widgets
    prodeng_state(False),       // is it in engineering or production mode
    current_state(PCPS_NONE),  // what the interface is doing right now.
    allow_config(user_config)   // should the user be able to configure the interface
{
  for ( int ii = 0; ii<max_pcp_items; ii++)  // create entry buttons/label objects
    entry[ii] = new entryControl; 

  base_widget = parent; // the base widget IS the parent widget passed in, which 
  // had better be a form named pcpFrom...

  // create the user configuration popup menu
  config_popup = XmCreatePopupMenu ( base_widget, (String)"pcpPopup", NULL, 0);

  entry[PCPN_StatusLabel1]->add_menu( (Widget*)
   XtVaCreateManagedWidget ( "cStatusLabel1", xmToggleButtonWidgetClass, config_popup, NULL ));
  entry[PCPN_StatusLabel2]->add_menu( (Widget*)
   XtVaCreateManagedWidget ( "cStatusLabel2", xmToggleButtonWidgetClass, config_popup, NULL ));
  entry[PCPN_StartButton]->add_menu( (Widget*)
   XtVaCreateManagedWidget ( "cStart", xmToggleButtonWidgetClass, config_popup, NULL ));
  entry[PCPN_RestartButton]->add_menu( (Widget*)
    XtVaCreateManagedWidget ( "cRestart", xmToggleButtonWidgetClass, config_popup, NULL ));
  entry[PCPN_ResetButton]->add_menu((Widget*)
    XtVaCreateManagedWidget ( "cReset", xmToggleButtonWidgetClass, config_popup, NULL) );
  entry[PCPN_ResumeButton]->add_menu(  (Widget*)
    XtVaCreateManagedWidget ( "cResume", xmToggleButtonWidgetClass, config_popup, NULL ));
  entry[PCPN_Custom1Button]->add_menu( (Widget*) 
    XtVaCreateManagedWidget ( "cCustom1", xmToggleButtonWidgetClass, config_popup, NULL) );
  entry[PCPN_Custom2Button]->add_menu( (Widget*)
    XtVaCreateManagedWidget ( "cCustom2", xmToggleButtonWidgetClass, config_popup, NULL ));
  entry[PCPN_Custom3Button]->add_menu( (Widget*) 
    XtVaCreateManagedWidget ( "cCustom3", xmToggleButtonWidgetClass, config_popup, NULL) );
  entry[PCPN_Custom4Button]->add_menu( (Widget*)
    XtVaCreateManagedWidget ( "cCustom4", xmToggleButtonWidgetClass, config_popup, NULL ));
  entry[PCPN_Custom5Button]->add_menu( (Widget*) 
    XtVaCreateManagedWidget ( "cCustom5", xmToggleButtonWidgetClass, config_popup, NULL) );
  entry[PCPN_Custom6Button]->add_menu( (Widget*)
    XtVaCreateManagedWidget ( "cCustom6", xmToggleButtonWidgetClass, config_popup, NULL ));
  entry[PCPN_Custom7Button]->add_menu( (Widget*) 
    XtVaCreateManagedWidget ( "cCustom7", xmToggleButtonWidgetClass, config_popup, NULL) );
  entry[PCPN_Custom8Button]->add_menu( (Widget*)
    XtVaCreateManagedWidget ( "cCustom8", xmToggleButtonWidgetClass, config_popup, NULL ));
  entry[PCPN_Custom9Button]->add_menu( (Widget*) 
    XtVaCreateManagedWidget ( "cCustom9", xmToggleButtonWidgetClass, config_popup, NULL) );

  // assign callbacks that will affect change in the main interface.
  for ( int nn=0; nn<max_pcp_items; nn++) // add the event handlers
    if ( entry[nn]->menu() )
      XtAddCallback( *entry[nn]->menu(), XmNvalueChangedCallback,
		     (XtCallbackProc)change_wanted, (XtPointer)this );
  
  // do best guess initialization 
  entry[PCPN_StatusLabel1]->in_production( True ); 
  entry[PCPN_StatusLabel2]->in_production( True ); 
  entry[PCPN_StartButton]->in_production( True ); 
  entry[PCPN_RestartButton]->in_production( True ); 
  entry[PCPN_ResetButton]->in_production( True ); 
  entry[PCPN_ResumeButton]->in_production( False ); 
  entry[PCPN_Custom1Button]->in_production( False ); 
  entry[PCPN_Custom2Button]->in_production( False ); 
  entry[PCPN_Custom3Button]->in_production( False ); 
  entry[PCPN_Custom4Button]->in_production( False ); 
  entry[PCPN_Custom5Button]->in_production( False ); 
  entry[PCPN_Custom6Button]->in_production( False ); 
  entry[PCPN_Custom7Button]->in_production( False ); 
  entry[PCPN_Custom8Button]->in_production( False ); 
  entry[PCPN_Custom9Button]->in_production( False ); 
  
  entry[PCPN_StatusLabel1]->set_gray( PCPS_NONE );
  entry[PCPN_StatusLabel2]->set_gray( PCPS_NONE );
  entry[PCPN_StartButton]->set_gray( PCPS_Running | PCPS_Busy | PCPS_Reset );
  entry[PCPN_RestartButton]->set_gray( PCPS_Running | PCPS_Busy | PCPS_Reset );
  entry[PCPN_ResetButton]->set_gray( PCPS_NONE );
  entry[PCPN_ResumeButton]->set_gray( PCPS_Ready | PCPS_Running | PCPS_Busy | PCPS_Reset );
  entry[PCPN_Custom1Button]->set_gray(PCPS_ALL);
  entry[PCPN_Custom2Button]->set_gray(PCPS_ALL);
  entry[PCPN_Custom3Button]->set_gray(PCPS_ALL);
  entry[PCPN_Custom4Button]->set_gray(PCPS_ALL);
  entry[PCPN_Custom5Button]->set_gray(PCPS_ALL);
  entry[PCPN_Custom6Button]->set_gray(PCPS_ALL);
  entry[PCPN_Custom7Button]->set_gray(PCPS_ALL);
  entry[PCPN_Custom8Button]->set_gray(PCPS_ALL);
  entry[PCPN_Custom9Button]->set_gray(PCPS_ALL);
  
  if ( config() ) // if user configurability is to be allowed by the programmer.
    XtAddEventHandler( base_widget, ButtonPressMask, False, config_post, (XtPointer)config_popup );
}

ProgControlPanel::~ProgControlPanel()
{
  for ( int ii = 0; ii<max_pcp_items; ii++) // zap the entry objects
    if ( entry[ii] )
      {
	delete entry[ii];
	entry[ii] = NULL;
      } 
}

void ProgControlPanel::config_post(Widget, XtPointer menu, XEvent *event, Boolean *)
{ // event handler for mouse button 3, spawn popup menu.
  if ( event->type == ButtonPress ) 
    if ( event->xbutton.button == 3 )
      {
	Widget menu_widget = (Widget)menu;
	XmMenuPosition( menu_widget, ( XButtonPressedEvent *)event);
	XtManageChild( menu_widget );
      }
}

void ProgControlPanel::select_buttons ( int buttons_mask, int show_mask )
{
  // buttons_mask = the buttons that the programmer wants to be usable
  // show_mask = Which of the buttons_mask buttons are initially shown.

  if ( show_mask == 0 ) show_mask = buttons_mask;
  // create rc that hold the buttons, labels
  rc_widget = XtVaCreateWidget("pcpRC", xmRowColumnWidgetClass, // xmFormWidgetClass,
			       base_widget, XmNorientation, XmHORIZONTAL,
			       XmNresizePolicy, XmRESIZE_GROW,
			       XmNtopAttachment, XmATTACH_FORM, 
			       XmNbottomAttachment, XmATTACH_FORM, 
			       XmNleftAttachment, XmATTACH_FORM, 
			       XmNrightAttachment, XmATTACH_POSITION,  // XmATTACH_FORM
			       XmNrightPosition, 66, 
			       NULL);
  XtManageChild (rc_widget);
  Widget rc_widget1 = XtVaCreateWidget("pcp1RC", xmRowColumnWidgetClass, // xmFormWidgetClass,
			       base_widget, XmNorientation, XmHORIZONTAL,
			       XmNresizePolicy, XmRESIZE_GROW,
			       XmNtopAttachment, XmATTACH_FORM, 
			       XmNbottomAttachment, XmATTACH_FORM, 
			       XmNleftAttachment, XmATTACH_POSITION, 
			       XmNrightAttachment, XmATTACH_FORM,
			       XmNleftPosition, 66, 
			       NULL);
  XtManageChild (rc_widget1);
  
  // we'll create all the buttons, and unmanage the unwanted ones.
  if ( buttons_mask & PCPB_Start )
    entry[PCPN_StartButton]->add_panel( (Widget*)
      XtVaCreateWidget("pcStart", xmPushButtonWidgetClass, rc_widget, NULL ));
  if ( buttons_mask & PCPB_Restart )
    entry[PCPN_RestartButton]->add_panel( (Widget*)
      XtVaCreateWidget("pcRestart", xmPushButtonWidgetClass, rc_widget, NULL ));
  if ( buttons_mask & PCPB_Reset )
    entry[PCPN_ResetButton]->add_panel( (Widget*) 
      XtVaCreateWidget("pcReset", xmPushButtonWidgetClass, rc_widget, NULL ));
  if (buttons_mask & PCPB_Resume )
    entry[PCPN_ResumeButton]->add_panel( (Widget*)  
      XtVaCreateWidget("pcResume", xmPushButtonWidgetClass, rc_widget, NULL ));
  if ( buttons_mask & PCPB_Custom1 )
    entry[PCPN_Custom1Button]->add_panel( (Widget*)  
      XtVaCreateWidget("pcCustom1", xmPushButtonWidgetClass, rc_widget, NULL ));
  if (buttons_mask & PCPB_Custom2 )
    entry[PCPN_Custom2Button]->add_panel( (Widget*)   
      XtVaCreateWidget("pcCustom2", xmPushButtonWidgetClass, rc_widget, NULL ));
  if ( buttons_mask & PCPB_Custom3 )
    entry[PCPN_Custom3Button]->add_panel( (Widget*)  
      XtVaCreateWidget("pcCustom3", xmPushButtonWidgetClass, rc_widget, NULL ));
  if (buttons_mask & PCPB_Custom4 )
    entry[PCPN_Custom4Button]->add_panel( (Widget*)   
      XtVaCreateWidget("pcCustom4", xmPushButtonWidgetClass, rc_widget, NULL ));
  if ( buttons_mask & PCPB_Custom5 )
    entry[PCPN_Custom5Button]->add_panel( (Widget*)  
      XtVaCreateWidget("pcCustom5", xmPushButtonWidgetClass, rc_widget, NULL ));
  if (buttons_mask & PCPB_Custom6 )
    entry[PCPN_Custom6Button]->add_panel( (Widget*)   
      XtVaCreateWidget("pcCustom6", xmPushButtonWidgetClass, rc_widget, NULL ));
  if ( buttons_mask & PCPB_Custom7 )
    entry[PCPN_Custom7Button]->add_panel( (Widget*)  
      XtVaCreateWidget("pcCustom7", xmPushButtonWidgetClass, rc_widget, NULL ));
  if (buttons_mask & PCPB_Custom8 )
    entry[PCPN_Custom8Button]->add_panel( (Widget*)   
      XtVaCreateWidget("pcCustom8", xmPushButtonWidgetClass, rc_widget, NULL ));
  if ( buttons_mask & PCPB_Custom9 )
    entry[PCPN_Custom9Button]->add_panel( (Widget*)  
      XtVaCreateWidget("pcCustom9", xmPushButtonWidgetClass, rc_widget, NULL ));

  if ( buttons_mask & PCPB_Status1)       // create the status labels
    {
      entry[PCPN_StatusLabel1]->add_panel( (Widget*)  
         XtCreateWidget("pcStatus1", xmLabelWidgetClass, rc_widget1, NULL, 0 ));
    }
  if ( buttons_mask & PCPB_Status2)
    {
      entry[PCPN_StatusLabel2]->add_panel( (Widget*)  
         XtCreateWidget("pcStatus2", xmLabelWidgetClass, rc_widget1, NULL, 0 ));
    }
  
  if ( config() ) // if user configurability is to be allowed by the programmer.
    {
      for ( int nn=0; nn<max_pcp_items; nn++) // add the event handlers
	if (entry[nn]->panel() )
	  {
	    XtVaSetValues( *entry[nn]->panel(), XmNalignment, XmALIGNMENT_CENTER, NULL );	    
	    XtAddEventHandler( *entry[nn]->panel(), ButtonPressMask, False, 
			       config_post, (XtPointer)config_popup );
	  }
    }
  if ( entry[PCPN_StatusLabel1]->panel() )
    XtVaSetValues( *entry[PCPN_StatusLabel1]->panel(), XmNalignment, XmALIGNMENT_BEGINNING, NULL );	    
  if ( entry[PCPN_StatusLabel2]->panel() )
    XtVaSetValues( *entry[PCPN_StatusLabel2]->panel(), XmNalignment, XmALIGNMENT_BEGINNING, NULL );	    
  
  // manage the desired-wanted buttons
  set_wanted ( PCPN_StatusLabel1,  ( buttons_mask & PCPB_Status1 ) );
  set_wanted ( PCPN_StatusLabel2,  ( buttons_mask & PCPB_Status2 ) );
  set_wanted ( PCPN_StartButton,   ( buttons_mask & PCPB_Start ) );
  set_wanted ( PCPN_RestartButton, ( buttons_mask & PCPB_Restart) );   
  set_wanted ( PCPN_ResetButton,   ( buttons_mask & PCPB_Reset) );  
  set_wanted ( PCPN_ResumeButton,  ( buttons_mask & PCPB_Resume) );   
  set_wanted ( PCPN_Custom1Button, ( buttons_mask & PCPB_Custom1 ));
  set_wanted ( PCPN_Custom2Button, ( buttons_mask & PCPB_Custom2 ));
  set_wanted ( PCPN_Custom3Button, ( buttons_mask & PCPB_Custom3 ));
  set_wanted ( PCPN_Custom4Button, ( buttons_mask & PCPB_Custom4 ));
  set_wanted ( PCPN_Custom5Button, ( buttons_mask & PCPB_Custom5 ));
  set_wanted ( PCPN_Custom6Button, ( buttons_mask & PCPB_Custom6 ));
  set_wanted ( PCPN_Custom7Button, ( buttons_mask & PCPB_Custom7 ));
  set_wanted ( PCPN_Custom8Button, ( buttons_mask & PCPB_Custom8 ));
  set_wanted ( PCPN_Custom9Button, ( buttons_mask & PCPB_Custom9 ));

  change_visible ( PCPN_StatusLabel1,  ( show_mask & PCPB_Status1 ) );
  change_visible ( PCPN_StatusLabel2,  ( show_mask & PCPB_Status2 ) );
  change_visible ( PCPN_StartButton,   ( show_mask & PCPB_Start ) );
  change_visible ( PCPN_RestartButton, ( show_mask & PCPB_Restart) );   
  change_visible ( PCPN_ResetButton,   ( show_mask & PCPB_Reset) );  
  change_visible ( PCPN_ResumeButton,  ( show_mask & PCPB_Resume) );   
  change_visible ( PCPN_Custom1Button, ( show_mask & PCPB_Custom1 ));
  change_visible ( PCPN_Custom2Button, ( show_mask & PCPB_Custom2 ));
  change_visible ( PCPN_Custom3Button, ( show_mask & PCPB_Custom3 ));
  change_visible ( PCPN_Custom4Button, ( show_mask & PCPB_Custom4 ));
  change_visible ( PCPN_Custom5Button, ( show_mask & PCPB_Custom5 ));
  change_visible ( PCPN_Custom6Button, ( show_mask & PCPB_Custom6 ));
  change_visible ( PCPN_Custom7Button, ( show_mask & PCPB_Custom7 ));
  change_visible ( PCPN_Custom8Button, ( show_mask & PCPB_Custom8 ));
  change_visible ( PCPN_Custom9Button, ( show_mask & PCPB_Custom9 ));
}

void ProgControlPanel::change_visible ( int button_number, int toggle_state ) 
{ 
  entryControl *en = get_entry(button_number);
  if (en)
    {
      if ( en->wanted() ) // should we be able to change this ?
	{
	  if ( toggle_state )
	    {
	      if ( en->panel() ) XtManageChild ( *en->panel() ); 
	      if ( en->menu() ) XmToggleButtonSetState( *en->menu(), True, False );
	    }
	  else
	    {
	      if ( en->panel() ) XtUnmanageChild ( *en->panel() ); 
	      if ( en->menu() ) XmToggleButtonSetState( *en->menu(), False, False );
	    }
	}
    }
}

int ProgControlPanel::state() { return current_state; } // return current state of the object
Widget ProgControlPanel::get_base() { return base_widget; }
Widget ProgControlPanel::get_rc() { return rc_widget; }
Widget ProgControlPanel::get_config() { return config_popup; }
Widget ProgControlPanel::get_button ( int button_number ) { return *entry[button_number]->panel(); }
Widget ProgControlPanel::get_menu ( int button_number ) { return *entry[button_number]->menu(); }
int ProgControlPanel::gray_mask(  int button_number ) { return entry[button_number]->gray(); } 
int ProgControlPanel::wanted ( int button_number )  { return entry[button_number]->wanted(); } 
int ProgControlPanel::config(){ return allow_config; }
void ProgControlPanel::set_config( int value ) { allow_config = value; }
int ProgControlPanel::prodeng() { return prodeng_state; }

void ProgControlPanel::set_gray_mask( int button_number, int mask ) 
{
  entryControl *en = get_entry(button_number);
  if (en)
    en->set_gray( mask );
}

int ProgControlPanel::prod( int button_number ) // return wanted mask for object
{
  entryControl *en = get_entry(button_number);
  if (en)
    return ( en->production() );
  return ( False ); // fallback
}

void ProgControlPanel::change_wanted(Widget widget, XtPointer client, XmToggleButtonCallbackStruct *call )  
{ // the user has changed the PCP thru the popu[ menu, make the change.
  ProgControlPanel *panel = (ProgControlPanel *)client;
  if ( panel )
    {
      entryControl *entry = NULL;
      for ( int ii = 0; ii<max_pcp_items; ii++) // find and program panel
	{
	  entry = panel->get_entry(ii);
	  if ( widget == *entry->menu() ) // found it
	    {
	      if (  entry->panel() )
		if ( call->set ) // make it visible
		  {
		    if ( !XtIsManaged ( *entry->panel() ) )
		      XtManageChild ( *entry->panel() );    // do the deed
		  }
		else // else hide it
		  {
		    if ( XtIsManaged ( *entry->panel() ) )
		      XtUnmanageChild(  *entry->panel() ); 
		  }
	    }
	}
      XtUnmanageChild(panel->get_rc());
      XtManageChild(panel->get_rc());
    }
}

void ProgControlPanel::add_callback ( int button_number, XtCallbackProc callback, XtPointer value )
{
  entryControl *en = get_entry(button_number); // adds callbacks to created buttons
  if (en)
    {
      if ( en->panel() )
	if ( XmIsPushButton( *en->panel() ) )
	  XtAddCallback ( *en->panel(), XmNactivateCallback, callback, value );
    }
}

void ProgControlPanel::set_label ( int button_number, const char *label )// on button or label
{ 
  XmString xmstr[1];
  if ( label == NULL ) label = "";
  xmstr[0] = XmStringCreateLtoR( (char*)label, XmSTRING_DEFAULT_CHARSET );
  entryControl *en = get_entry(button_number);
  if (en)
    if (en->panel())
      XtVaSetValues( *en->panel(), XmNlabelString, xmstr[0],NULL);
  XmStringFree( xmstr[0] );
}

void ProgControlPanel::set_state ( int new_state ) // internal state of the PCP
{ 
  entryControl *en = NULL;
  if ( current_state != new_state )
    {
      current_state = new_state;
      for ( int ii = 0; ii<max_pcp_items; ii++)
	{
	  en = get_entry(ii);
	  if ( en )
	    en->change_state ( current_state);
	}
    }
}

void ProgControlPanel::set_prodeng ( int new_state )
{ // make changes into, out of production mode.
  entryControl *en = NULL;
  if ( prodeng_state != new_state )
    {
      prodeng_state = new_state;
      for ( int ii = 0; ii<max_pcp_items; ii++)
	{
	  en = get_entry(ii);
	  if ( en ) en->change_production (prodeng_state);
	} 
      XtUnmanageChild(get_rc());
      XtManageChild(get_rc());
    }
}

void ProgControlPanel::set_color ( int button_number, Pixel new_color )
{ // changes background color of pushbutton or label in PCP
  entryControl *en = get_entry( button_number );
  if (en)
    if (en->panel())
      XtVaSetValues( *en->panel(), 
		     XmNbackground, new_color, NULL );
}

entryControl *ProgControlPanel::get_entry ( int button_number )
{ // returns entry object
  if ( button_number >= PCPN_StatusLabel1 && button_number < max_pcp_items )
    return entry[button_number];
  else return NULL;
}

void ProgControlPanel::set_gray_override( int button_number, int value ) //app  should gray out the widget
{ // set/unset app controlled graying of PC buttons or labels.
  entryControl *en = get_entry( button_number );
  if (en)
    en->set_gray_override( value );
}

int ProgControlPanel::get_gray_override( int button_number ) // app gray out the widget
{
  entryControl *en = get_entry( button_number );
  if (en)
    return ( en->get_gray_override() );
  return ( False ); // fallback
}

void ProgControlPanel::set_prod( int button_number, int value ) // programmer accessable widget selection
{
  entryControl *en = get_entry(button_number );
  if ( en)
    en->in_production( value );
}

void ProgControlPanel::set_wanted ( int button_number, int value ) // is the thing displayed ?
{
  entryControl *en = get_entry( button_number );
  if ( en )
    en->is_wanted ( value );
}

void ProgControlPanel::collect_messages ( int msg1, int msg2, int msg3, int  ) // from target client messages
{
  //fprintf ( stderr, "%s:%d message 0x%04X 0x%04X 0x%04X 0x%04X = %d %d %d %d\n", 
  //__FILE__, __LINE__, msg1, msg2, msg3, msg4, msg1, msg2, msg3, msg4 );

  if ( msg1 == 23 && msg2 == 102 && msg3 ==  0 ) // start of test
    {
      set_state ( PCPS_Running );
      set_label( PCPN_StatusLabel1, "Running" );
    }
  if ( msg1 == 23 && msg2 == 16 && msg3 == 3 ) // is running
    {
      set_state ( PCPS_Running );
      set_label( PCPN_StatusLabel1, "Running" );
    }
  if ( msg1 == 23 && msg2 == 16 && msg3 == 2 ) // is ready
    {
      set_state ( PCPS_Ready );
      set_label( PCPN_StatusLabel1, "Ready" );
    }
  if ( msg1 == 23 && msg2 == 16 && msg3 == 5 ) // is resetting
    {
      set_state ( PCPS_Reset );
      set_label( PCPN_StatusLabel1,  "Resetting" );
    }
  if ( msg1 == 23 && msg2 == 103 && msg3 == 0 ) // end of test
    {
      set_state ( PCPS_Ready );
      set_label( PCPN_StatusLabel1, "Ready" );
    }
}


#include <TestProg.hxx>
#include <GhostExec.hxx>

// constructor for enVision program control panel
enVisionPcp::enVisionPcp ( Widget parent, int user_config ) : ProgControlPanel ( parent, user_config )
{
}

enVisionPcp::~enVisionPcp ()
{
}

//  predefined retest method
void enVisionPcp::pcp_retest ( Widget, XtPointer, XtPointer )
{
  //   ProgramControl *pco = EV_CURTP->GetProgramControlPtr();
  //   if ( pco )
  //     {
  //       pco->restart(EVXA::NO_WAIT);
  //     }
  (void)EV_CURTP->restart_program();
}

// predefined test method
void enVisionPcp::pcp_test ( Widget, XtPointer, XtPointer )
{
  //   ProgramControl *pco = EV_CURTP->GetProgramControlPtr();
  //   if ( pco )
  //     {
  //       pco->start(EVXA::NO_WAIT);
  //     }
  (void)EV_CURTP->start_program();
}

// predefined reset method
void enVisionPcp::pcp_reset ( Widget, XtPointer, XtPointer )
{
  //   ProgramControl *pco = EV_CURTP->GetProgramControlPtr();
  //   if ( pco )
  //     {
  //       pco->reset();
  //     }
  (void)EV_CURTP->reset_program();
}

// predefined resume ( breakpoint) method
void enVisionPcp::pcp_resume ( Widget, XtPointer, XtPointer )
{
  //from breakTool ... 2-3-00 VG
  if ( EV_CURTP->GetState() == EV_TP_BREAK )
    { // LTXsj22539 breakpoint integration 8-18-98 VG
      EV_Command(EXEC_CONTINUE);	
    }
} 


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
