// common motif/X11 utilities.

#ifndef _motif_common_hxx_
#include <motif_common.hxx>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <Xm/Xm.h>
#endif
#ifndef _XmText_h
#include <Xm/Text.h>
#endif
#ifndef _XmSelectionBox_h
#include <Xm/SelectioB.h>
#endif
#ifndef _XmLabel_h
#include <Xm/Label.h>
#endif
#ifndef _XmMessage_h
#include <Xm/MessageB.h>
#endif
#ifndef _XmToggle_h
#include <Xm/ToggleB.h>
#endif
#ifndef _XmRowColumn_h
#include <Xm/RowColumn.h>
#endif
#include <errno.h>

#include <unistd.h>

#include<mutex>

std::mutex DisplayPLock;

// Envif was opening a new DisplayP every time it spawned a tool, but never
// closing the old one.  Eventually (after spawning roughly 50 tools)
// XOpenDisplay() always returned NULL, and tr_error_handler() failed because
// it could no longer open the tr_err_msg.txt file.
// This hopefully takes care of it.  2003-04-22, jhj
int EVM_reopen_display ( const char *display_name )
{
    std::lock_guard<std::mutex> lock(DisplayPLock);
    Display *new_DisplayP = XOpenDisplay (display_name);
    if (new_DisplayP)
    {
        if (DisplayP)
	{
          // 124153 2009-01-14 MEM What a pain!
          // I'm leaving the basic function alone and just removing the
          // problem code from the linux builds. centOS 3.8 didn't care,
          // however centos4 crashes. This is due to the XCloseDisplay
          // now cleaning up internally.

	    XCloseDisplay (DisplayP);
	}

        DisplayP = new_DisplayP;
        WindowID = DefaultRootWindow(DisplayP);
    }

    return (new_DisplayP != NULL);
}

void EVM_configure_scrollbar ( Widget scrollbar, int maximum, int slider_size, int step_size, int page_size  )
{
    Arg args[4];
    if ( slider_size < 1 ) slider_size = 1;
    if ( maximum < 1 ) maximum = 1;
    if ( step_size < 1 ) step_size = 1;
    if ( page_size < 1 ) page_size = 1;  // plug stupid Xt scroll bar warnings, 8-19-94 VG
    if ( slider_size > maximum ) slider_size = maximum;  // added 1-6-92 VG to stop warning message
    XtSetArg ( args[0], XmNmaximum, maximum );
    XtSetArg ( args[1], XmNsliderSize, slider_size );
    XtSetArg ( args[2], XmNincrement,  step_size);
    XtSetArg ( args[3], XmNpageIncrement, page_size );
    XtSetValues ( scrollbar, args, 4);
}

void EVM_position_scrollbar ( Widget scrollbar, int position, int fire_callback )
{
    Arg args[1];
    XtSetArg ( args[0], XmNvalue, position );
    XtSetValues ( scrollbar, args, 1 );
    if ( fire_callback == True )
        XtCallCallbacks ( scrollbar, XmNvalueChangedCallback, NULL );
}
void change_motif_label ( Widget label_widget, const char *string ) // 4-15-93 VG
{                                // will allocate XmString, put it in the label
   if ( label_widget )           // ( or pushbutton, togglebutton ) then cleanup.
   {
      XmString xmstring = XmStringCreateSimple( string ? (char*)string : (char*)"" );
      XtVaSetValues( label_widget, XmNlabelString, xmstring, NULL );
      XmStringFree( xmstring );
   }
}

void set_motif_text ( Widget text_widget, const char* string ) // safe call to replace the contents
{                                                        // of a text widget. 4-15-93 VG
  if ( text_widget )
    if ( string == NULL )
      XmTextReplace( text_widget, (XmTextPosition)0, XmTextGetLastPosition(text_widget), (char*)"" );
    else
      XmTextReplace( text_widget, (XmTextPosition)0, XmTextGetLastPosition(text_widget), (char*)string);
}

void dump_selection_box_items (  Widget selection_box, // selection dialog to process
  unsigned char item1,  // parts of the selection derived dialog box
  unsigned char item2,  // to unmanage, like XmDIALOG_HELP_BUTTON
  unsigned char item3,  // see page 744 in the blue book ( X, volume 6 )
  unsigned char item4 ) // 7-30-93 VG, for use with builderXcessory.
{
   if ( item1 != 0 ) XtUnmanageChild ( XmSelectionBoxGetChild ( selection_box, item1 ));
   if ( item2 != 0 ) XtUnmanageChild ( XmSelectionBoxGetChild ( selection_box, item2 ));
   if ( item3 != 0 ) XtUnmanageChild ( XmSelectionBoxGetChild ( selection_box, item3 ));
   if ( item4 != 0 ) XtUnmanageChild ( XmSelectionBoxGetChild ( selection_box, item4 ));
}

void dump_message_box_items (  Widget message_box, // message dialog to process
  unsigned char item1,  // parts of the message derived dialog box
  unsigned char item2,  // to unmanage, like XmDIALOG_HELP_BUTTON
  unsigned char item3,  // see page 740 in the blue book ( X, volume 6 )
  unsigned char item4 ) // 8-4-93 VG, for use with builderXcessory.
{
   if ( item1 != 0 ) XtUnmanageChild ( XmMessageBoxGetChild ( message_box, item1 ));
   if ( item2 != 0 ) XtUnmanageChild ( XmMessageBoxGetChild ( message_box, item2 ));
   if ( item3 != 0 ) XtUnmanageChild ( XmMessageBoxGetChild ( message_box, item3 ));
   if ( item4 != 0 ) XtUnmanageChild ( XmMessageBoxGetChild ( message_box, item4 ));
}

// This convience function is used to set a toggle in a motif radio box.
// It walks the entire radio box and sets each toggles state, and if you
// want nothing selected, give it a value that will not match a buttons
// index.
void EVM_set_radio ( Widget radiobox, int selected_child )
{
  if ( radiobox )
  {
     Widget *buttons = NULL;   // setup option menu button to correct state
     Widget menu = NULL;
     int nchildren = 0;
     XtVaGetValues ( radiobox, XmNchildren, &buttons, XmNnumChildren, &nchildren, NULL );
     for ( int i=0; i<nchildren; i++ )
     {
      if ( i == selected_child ) XmToggleButtonSetState ( buttons[i], True, False);
         else XmToggleButtonSetState ( buttons[i], False, False);
     }
  }
}

// This convience function is used to get the index of the toggle button
// selected in a motif radio box. -1 is returned when nothing is selected.
int EVM_get_radio ( Widget radiobox )
{
  if ( radiobox )
  {
     Widget *buttons = NULL;   // setup option menu button to correct state
     Widget menu = NULL;
     int nchildren = 0;
     XtVaGetValues ( radiobox, XmNchildren, &buttons, XmNnumChildren, &nchildren, NULL );
     for ( int i=0; i <nchildren; i++ )
     {
        if ( XmToggleButtonGetState ( buttons[i] ) )
           return ( i );
     }
  }
  return ( -1 );
}

// This convience function is used to set entry in a motif option menu button.
// If an invalid entry index is given, the button will ignore you.
void EVM_set_option ( Widget option_menu_button, int option_number ) // 2-8-94 VG, from WFCellEditor
{
  if ( option_menu_button )
  {
      Widget *buttons = NULL;   // setup option menu button to correct state
      Widget menu = NULL;
      int nchildren = 0;
      XtVaGetValues ( option_menu_button, XmNsubMenuId, &menu, NULL );
      if ( menu )
      {
         XtVaGetValues ( menu, XmNchildren, &buttons, XmNnumChildren, &nchildren, NULL );
         if ( option_number >= 0 && option_number < nchildren )
            XtVaSetValues ( option_menu_button, XmNmenuHistory, buttons[option_number], NULL );
     }
  }
}

// This convience function is used to get the index of which entry
// is selected in a motif option menu button. -1 is returned when
// an error of unknown nature occurs.
int EVM_get_option ( Widget option_menu_button ) // 3-3-94 VG
{
   int i = 0, children = 0;
   Widget menu = NULL, *buttons = NULL, historical = NULL;
   if ( option_menu_button )
   {
      XtVaGetValues( option_menu_button, XmNsubMenuId, &menu, XmNmenuHistory, &historical, NULL );
      if ( menu )
      {
         XtVaGetValues ( menu, XmNchildren, &buttons, XmNnumChildren, &children,  NULL );
         for ( i=0; i<children; i++ )
            if ( buttons[i] == historical ) return ( i );
      }
   }
   return ( -1 ); // failed, miserably...
}
/*
 * FUNCTION:    SetBackground
 * PURPOSE:     Support function to set the background of the target widget to
 *              the background of the parent widget
 */
void SetBackground(Widget parent, Widget ww )
{
  Pixel bg = 0;
  if (parent)
    XtVaGetValues ( parent, XmNbackground, &bg, NULL );
  if (ww)
    XtVaSetValues ( ww, XmNbackground, bg, NULL );
}



#include <pwd.h>
#include <string>
#include <vector>
#include <string.h>
#include <sys/utsname.h>

/** 140398 Add support for popping tools on linuxes. This is needed for
    the centos 5.x implementation of focus stealing prevention.
    Now the window managers will intercept XRaiseWindow and XRaiseMapped()
    calls and may decide to NOT raise the windows to the top of the stack,
    and instead flash the icon with in the task bar with the urgency flag.
    As we require this to happen, we will now query the os,kernal,desktop
    and install fsp countermeasures when and where necessary.
    And luckily, gnome and kde implement fsp differenly, and need different
    countermeasures, priceless. VG
**/

//140398 add support for popping tools on linux
int session_k_maj=0, session_k_min=0;  // kernal maj.min.num version
bool session_fsp=false;  // does the session os support focus stealing prevention
bool session_fix_fsp=false; // if a os that does fsp, have we installed countermeasures?
int session_desktop=0;  // what type of user desktop 0=unknown, 1=gnome, 2=kde.

/** query_session_os_kernel_desktop goes out and queries the
    host workstation for linux os, kernel and window manager
    in order to determine if that configuration will use FSP
**/
void query_session_os_kernel_desktop()   // fill the os and kernel versions.
{
  struct utsname name; // get kernal numbers
  uname( &name );  // name.release[] = 2.6.9-67.ELhugemem


  //parse out release numbers...
  int count = 0;
  char* l;
  char *token = strtok_r ( name.release,".-", &l);
  while ( token != NULL ) // tokenize line into an array of strings
    {
      if ( count == 0 ){ session_k_maj = atoi(token); }
      if ( count == 1 ){ session_k_min = atoi(token); }
      count ++;
      token = strtok_r (NULL, ".-", &l );
    }

  // figure out which desktop
  int wuz = -1;
  char line[1024], cmd[1024], got[1024];
  memset(line, 0, sizeof(line));
  memset(cmd, 0, sizeof(cmd));
  memset(got, 0, sizeof(got));

  // find out if we are running the kde window manager...
  wuz = -1;
  memset(line, 0, sizeof(line));
  memset(cmd, 0, sizeof(cmd));
  strcpy( cmd, "dcop \"kwin*\" 2>&1" );  // command to issue, 138212 route stupid error message too, sheesh
  FILE *fp = popen( cmd, "r"); // execute the command, retrieve the results
  if ( fp )
    {
      while ( fgets( line, sizeof(line), fp))
	{
	  strcpy(got, line);
	  memset(line, 0, sizeof(line));
	}
      pclose(fp);
      wuz = 0;
    }

  if ( wuz == 0 ) // we have output, parse it
    {
      // this is the message you get on gnome desktop
      // ERROR: Couldn't attach to DCOP server!
      if ( strncmp( "ERROR", got, 5 ) == 0  ) // check the 1st 5 chars...
	{
	  session_desktop = 1; // we got an error, return
	}
      if ( strncmp  ( "kwin", got, 4 ) == 0 ) // the command returned "kwin"
	{
	  session_desktop = 2;  // the user is running kwin
	}
    }
  else session_desktop = 0;


  // determine if fsp is in effect
    session_fsp = true;

}


/** check_kde_fsp_user_setting() like ERT137618, check
    to see if the kde desktop has the rule for Testtool
    to pop to the top of the window stack and if it is
    not setup, do so on the users behalf.
**/
void check_kde_fsp_user_setting()
{
  int nn=0;
  int rule = -1;
  int wuz = -1;
  FILE *fp = NULL;
  std::string output;
  std::vector <std::string> outputs;
  char line[1024], cmd[1024];
  memset(line, 0, sizeof(line));
  memset(cmd, 0, sizeof(cmd));


  // find out if we are running the kde window manager...
  if ( session_desktop != 2 )  // the user is not running kwin
    return;

  //
  // phase 0 test passed to see if we need to bother with kde
  // window rule instrumemtation
  //

  uid_t uid = 0;
  uid = getuid();
    char buf_passw[1024];
    int rc;
    struct passwd password;
    struct passwd *passwd_info = NULL;

    rc = getpwuid_r(uid, &password, buf_passw, 1024, &passwd_info);

    if (passwd_info == NULL)
    {
        if (rc != 0)
            errno = rc;
        return; // this failed, abort operation
    }
  sprintf( cmd, "%s/.kde/share/config/kwinrulesrc", passwd_info->pw_dir?passwd_info->pw_dir:"." );  // file to instrument
  fp = fopen( cmd, "r"); // open the file
  if ( fp )
    {
      while ( fgets( line, sizeof(line), fp)) // read the file
	{
	  output = line;
	  memset(line, 0, sizeof(line));
	  // check for the string "(Unison) Window settings for errortool"
	  if ( output.find ( "(Unison) Window settings for TestTool" ) != std::string::npos )
	    {
	      fclose(fp);  // its already instrumented.
	      return;      // we are done
	    }
	}
      fclose(fp); // close the file
    }
  else  // file not found, nothing to instrument
    {
      return; // abort operation
    }

  //
  // phase 1 is complete, we now know if there is an instrumented
  //  kwinrulesrc in the users account.
  //

  outputs.clear();
  wuz = -1;
  memset(line, 0, sizeof(line));
  memset(cmd, 0, sizeof(cmd));
  strcpy( cmd, "kreadconfig --file kwinrulesrc --group General -key count" );
  fp = popen( cmd, "r"); // issue command to retrieve the number of window rules
  if ( fp )
    {
      while ( fgets( line, sizeof(line), fp))  // collect the resulting output
	{
	  outputs.push_back(line);
	  memset(line, 0, sizeof(line));
	}
      pclose(fp);  // and the command completes.
      wuz = 0;
    }
  // evaluate output contents
  if ( wuz == -1 || outputs.size() == 0 ) // the command didnt execute or there was no output
    {
      return; // abort operation
    }
  else // we have output, parse it
    {
      // convert outputs[0] to integer rule... it could have been an error message...
      if ( outputs.size() > 0 )
	{
	  rule = atoi ( outputs[0].c_str() );
	  // get that number, increment it by 1. we'll append a new rule
	  rule++;
	}
    }
  //
  // phase 2 is complete, weve contacted the KDE config system and found out the number
  // of window exception rules, since we will be creating a new one
  //

  std::vector <std::string> utools; // class names of all the tools
  utools.push_back ("AxisTool");
  utools.push_back ("BinTool");
  utools.push_back ("BitmapTool");
  utools.push_back ("BreakTool");
  utools.push_back ("PackageTool");
  utools.push_back ("ExpressionTool");
  utools.push_back ("FlowTool");
  utools.push_back ("GraphicalDebugTool");
  utools.push_back ("HardwareTool");
  utools.push_back ("TestTool");
  utools.push_back ("LevelsTool");
  utools.push_back ("LogTool");
  utools.push_back ("MarginTool");
  utools.push_back ("MemoryTool");
  utools.push_back ("PatternDebugTool");
  utools.push_back ("PatternTool");
  utools.push_back ("PinStateTool");
  utools.push_back ("PlotDataTool");
  utools.push_back ("PlotViewTool");
  utools.push_back ("PatternSequenceTool");
  utools.push_back ("PatternSetupTool");
  utools.push_back ("Smcplus");
  utools.push_back ("SpecTool");
  utools.push_back ("WafermapTool");
  utools.push_back ("CaptureTool");
  utools.push_back ("WfcellTool");
  utools.push_back ("WaveformTool");

  if ( rule > 0 ) //write the new rule for errortool in the users kwinrulesrc
    {
      int nn = 0;
      for ( nn=0; nn<utools.size(); nn++ )
	{
	  sprintf ( line, "kwriteconfig --file kwinrulesrc --group %d -key description \"(Unison) Window settings for %s\"",
		    rule, utools[nn].c_str() );
	  system (line);
	  sprintf ( line, "kwriteconfig --file kwinrulesrc --group %d -key fsplevel 0", rule );
	  system (line);
	  sprintf ( line, "kwriteconfig --file kwinrulesrc --group %d -key fsplevelrule 2", rule );
	  system (line);
	  sprintf ( line, "kwriteconfig --file kwinrulesrc --group %d -key wmclass %s", rule , utools[nn].c_str() );
	  system (line);
	  sprintf ( line, "kwriteconfig --file kwinrulesrc --group %d -key wmclasscomplete false", rule );
	  system (line);
	  sprintf ( line, "kwriteconfig --file kwinrulesrc --group %d -key wmclassmatch 1", rule );
	  system (line);
	  sprintf ( line, "kwriteconfig --file kwinrulesrc --group General -key count %d", rule );
	  system (line);
	  rule ++;
	}
    }

  //
  // phase 3 is complete, weve inserted a rule for errortool to ensure that it
  // will pop to the top of the window stack, as is our requirement
  //

  outputs.clear();
  wuz = -1;
  memset(line, 0, sizeof(line));
  memset(cmd, 0, sizeof(cmd));
  strcpy( cmd, "dcop \"kwin*\"" );  // command to issue (again)
  fp = popen( cmd, "r");
  if ( fp )
    {
      while ( fgets( line, sizeof(line), fp))
	{
	  outputs.push_back(line);
	  memset(line, 0, sizeof(line));
	}
      pclose(fp);
      wuz = 0;
    }

  // if "dcop "kwin*" does not return "kwin" then abort.
  if ( wuz == -1 || outputs.size() == 0 )  //the command didnt execute or there was no output
    {
      return; // so abort operation
    }
  else // we have output, parse it
    {
      for (nn=0; nn<outputs.size(); nn++ ) // convert all returned kwin window managers ( should only be one... )
	{
	  if ( outputs[nn].find ( "kwin" ) != std::string::npos )
	    {
	      outputs[nn].replace ( outputs[nn].length()-1, 1, "\0" ); // remove newline at end, genius
	      sprintf ( line, "dcop %s KWinInterface reconfigure", outputs[nn].c_str() );
	      system (line);
	    }
	}
    }
  // were done.
}


/** check_for_fsp() a quick check to see if we have been
    instrumented (if necessary) for FSP countermeasures.
*/
void check_for_fsp() // quick check of session capabilities.
{
  if ( session_k_maj == 0 ) // check once per session
    query_session_os_kernel_desktop();

  if ( session_fsp ) // we are subject to fsp
    {
      // determine if countermeasures are installed
      if ( !session_fix_fsp ) // if they are not
	fix_user_fps();       // do so.
    }
}


/** fix_user_fps()  fix files in user account to turn off focus
    stealing prevention. For KDE desktops only.
**/
void fix_user_fps() // fix files in user account to turn off focus stealing prevention.
{
  check_kde_fsp_user_setting();
  session_fix_fsp = true;
}



/** UnisonRaiseTool() raise tool instances on programmer demand,
    reguardless if the session supports FSP. 140398
    @param display is the X11 display for the tool
    @param winID is the X Window of the tool to raise.
    @return returns nothing.
**/
void UnisonRaiseTool ( Display *display, Window winID )
{
  if ( display == NULL || winID == 0 ) return; // weve been passed something bad, return

  check_for_fsp();

  XMapWindow(display, winID);
  XMapWindow(display, winID);
  //SPR150874 20.11.2013 LM
  XWindowAttributes winAttr;
  XGetWindowAttributes(display, winID, &winAttr);
  if (winAttr.map_state == IsViewable) {
	  XSetInputFocus(display, winID, RevertToParent, CurrentTime);   //Tool comes to the front LM 27.09.2013
	  XSetInputFocus(display, RootWindow(display, DefaultScreen(display)), RevertToParent, CurrentTime);
  }
  XRaiseWindow(display, winID);

  if ( session_fsp ) // disable Focus Stealing Prevention (for gnome only?)
    {
      Atom net_active_win = XInternAtom( display, "_NET_ACTIVE_WINDOW", False);
      XClientMessageEvent ev;
      ev.type = ClientMessage;
      ev.display = display;
      ev.window = winID;
      ev.message_type = net_active_win;
      ev.format = 32;
      ev.data.l[0] = 1; // 1 if from app, 2 if from pager
      ev.data.l[1] = CurrentTime;  //timestamp MUST be the latest in order for the XRaiseWindow to work.
      ev.data.l[2] = 0; // requestor's currently active window, 0 if none
      XSendEvent(display,
		 RootWindow(display, DefaultScreen(display)), FALSE,
		 SubstructureNotifyMask | SubstructureRedirectMask,
		 (XEvent *)&ev);
    }

  //this following call may be used to allow the X server to process locked up device
  //(e.g. mouse pointer), for example, user opened a menu from optool and then this error
  //comes up, this call will allow it not lock up
  XAllowEvents(display, AsyncBoth, CurrentTime);
}


/** UnisonRaiseDialog() for raising dialog box instances on
    programmer demand, reguardless if the session supports FSP.
    140398
    @param display is the X11 display for the tool
    @param dialog is the X Window of the dialog to raise.
    @return returns nothing.
**/
// for dialog box instances.
void UnisonRaiseDialog ( Display *display, Window dialog )
{
  UnisonRaiseTool (display,dialog );
}






