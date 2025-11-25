// busy.cxx -- Provides routines to give applications a working dialog
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//
// Revision History
//
// 96-08-22  jtao  Created
//


#include "include/busy.hxx"

/*-h-   void Busy::BusyStart(char *busy_label, char *stopbutton)
 *
 *      *busy_label   - contents the message that will be displayed in the
 *                      dialog box.
 *      char *stopbutton - The button to stop the running procedure if you click on it.
 *
 *    Calling this function will pop up the dialog.
 */

void Busy::BusyStart(const char *busy_label, const char *stopbutton)
    {
     
    stopped = False;
        
    popup = XtVaCreatePopupShell ("popup",topLevelShellWidgetClass,toplevel,
				  XmNtitle,"Busy Dialog",
				  NULL);
    XtAddCallback(popup, XmNdestroyCallback, & Busy:: b_destroyed, (XtPointer)this);
    
    msg_box = XtVaCreateManagedWidget(
				       "busy_box",
				      xmMessageBoxWidgetClass, popup,
				      XmNdialogType, XmDIALOG_WORKING,
				      XmNokLabelString,
				      XmStringCreateLocalized(const_cast<char*>(stopbutton)),
				      XmNcancelLabelString,
				      XmStringCreateLocalized(const_cast<char*>("Dismiss")),
				      XmNmessageString,
				      XmStringCreateLocalized(const_cast<char*>(busy_label)),
				      NULL);

    XtUnmanageChild(XmMessageBoxGetChild(msg_box, XmDIALOG_HELP_BUTTON));
    XtAddCallback(msg_box, XmNokCallback, & Busy:: st_callback, (XtPointer)this);
    XtAddCallback(msg_box, XmNcancelCallback, & Busy::dis_callback,
		  (XtPointer)this );	
    XtPopup(popup,XtGrabNone);
    WaitUntilViewable(XtParent(msg_box));

    };

/*-h-   Boolean Busy::BusyCanceled()
 *
 *      This function returns True if the user clicks cancel button, which means
 *      user wants to stop the operation in process, False otherwise.
 */

Boolean Busy::BusyCanceled()
    {
    XEvent event;
    Display *dpy = XtDisplay(toplevel);

    /* Make sure all our requests get to the server */
    XFlush(dpy);

    /* Let motif process all pending exposure events for us. */
    XmUpdateDisplay(toplevel);
    
    /* Check for events in the busy box ("Stop"?) */
    while (XCheckMaskEvent(dpy,
			   ButtonPressMask | ButtonReleaseMask | ButtonMotionMask |
			   PointerMotionMask | KeyPressMask | KeyReleaseMask,
			   &event))
	{
	
    /* got an "interesting" event. */
	if (msg_box&&(event.xany.window == XtWindow(msg_box)))
	XtDispatchEvent(&event);        /* it's in our dialog.. */
	}

    return stopped;
    };

/*-h-   void Busy::BusyComplete()
 *
 *      This function pops down dialog when the operation runs to completion.
 */

void Busy::BusyComplete()
    {
    Display *dpy;
    XEvent event;

    if (!msg_box)       
	return;

    stopped = False;
    
    dpy = XtDisplay(msg_box);
    XFlush(dpy);
    while (XCheckMaskEvent(dpy,
			   ButtonPressMask | ButtonReleaseMask | ButtonMotionMask |
			   PointerMotionMask | KeyPressMask,
			   &event)){}
       
    XtPopdown(XtParent(msg_box));
    WaitUntilNotViewable(XtParent(msg_box));
    XtRemoveCallback(XtParent(msg_box),
		     XmNdestroyCallback, & Busy:: b_destroyed, (XtPointer)this);

    XtDestroyWidget(XtParent(msg_box));
    msg_box = 0;
    
    };

/*-h-    void Busy::WaitUntilViewable(Widget w)
 *
 *       w   - This widget must be visible before the function returns.
 *
 *       This function is a superset of XmUpdateDisplay() that ensures that
 *       a window's contents are visible before returning.
 *       This function is intended to be called after Xtpopup(), XtManageChild().
 */       
  
void Busy::WaitUntilViewable(Widget w)
    {
    Widget diashell, topshell;
    Window diawindow, topwindow;
    XtAppContext cxt;
    Display *dpy;
    XWindowAttributes xwa;
    XEvent event;

    for (diashell = w; !XtIsShell(diashell); diashell = XtParent(diashell));
    for (topshell = diashell;
	 !XtIsTopLevelShell(topshell); topshell = XtParent(topshell));
    if (XtIsRealized(diashell) && XtIsRealized(topshell))
	{
	dpy = XtDisplay(topshell);
	diawindow = XtWindow(diashell);
	topwindow = XtWindow(topshell);
	cxt = XtWidgetToApplicationContext(w);
	
	while (XGetWindowAttributes(dpy, diawindow, &xwa) &&
	       xwa.map_state != IsViewable)
	    {
	    if (XGetWindowAttributes(dpy, topwindow, &xwa) &&
		xwa.map_state != IsViewable)
		break;
	    XtAppNextEvent(cxt, &event);
	    XtDispatchEvent(&event);
	    }
	}
    XmUpdateDisplay(toplevel);
    
    };

/*-h-    void Busy::WaitUntilNotViewable(Widget w)
 *
 *       w   - must not be visible after the function returns.
 *
 *       This function is a superset of XmUpdateDisplay() that ensures that
 *       a window's contents are invisible after returning.
 *       This function is intended to be called after Xtpopdown().
 */       
  

void Busy::WaitUntilNotViewable(Widget w)
    {
    Widget diashell, topshell;
    Window diawindow, topwindow;
    XtAppContext cxt;
    Display *dpy;
    XWindowAttributes xwa;
    XEvent event;
    
    for (diashell = w; !XtIsShell(diashell); diashell = XtParent(diashell));
    for (topshell = diashell;
	 !XtIsTopLevelShell(topshell); topshell = XtParent(topshell));
    if (XtIsRealized(diashell) && XtIsRealized(topshell))
	{
	dpy = XtDisplay(topshell);
	diawindow = XtWindow(diashell);
	topwindow = XtWindow(topshell);
	cxt = XtWidgetToApplicationContext(w);
	
	while (XGetWindowAttributes(dpy, diawindow, &xwa) &&
	       xwa.map_state == IsViewable)
	    {
	    if (XGetWindowAttributes(dpy, topwindow, &xwa) &&
		xwa.map_state != IsViewable)
		break;
	    XtAppNextEvent(cxt, &event);
	    XtDispatchEvent(&event);
	    }
        }
    XmUpdateDisplay(toplevel);
    };

/*-h-  void Busy::dis_callback(Widget w, XtPointer, XtPointer)
 *
 *     pops down dialog. 
 */
void Busy::dis_callback(Widget, XtPointer clientdata, XtPointer)
    {
    Busy *obj = (Busy *) clientdata;
    obj->dismisscallback();
    };

/*-h- void Busy::dismisscallback()
 *
 *   This static member function is used for dismissing dialog
 */
void Busy::dismisscallback()
    {
    XtPopdown(XtParent(msg_box));
    WaitUntilNotViewable(XtParent(msg_box));
    };

/*-h-   void Busy::st_callback (Widget, XtPointer clientdata, XtPointer)
 *
 *      This static member function is used for stop dialog callback.
 */

void Busy::st_callback (Widget, XtPointer clientdata, XtPointer)
      {
      Busy *obj = (Busy *) clientdata;
      obj->stop_callback();
      };

/*-h-   void Busy::stop_callback ()
 *
 *      pops down dialog and sets flag "stopped" to True when "Cancel" button
 *      is clicked.
 */

void Busy::stop_callback()
    {
    stopped = True;
    XtPopdown(XtParent(msg_box));
    WaitUntilNotViewable(XtParent(msg_box));
    };

/*-h-   void Busy::b_destroyed(Widget, XtPointer clientdata, XtPointer
 *
 *      This static member function is used for destroy callback.
 */

void Busy::b_destroyed(Widget, XtPointer clientdata, XtPointer)
{
 Busy *obj = (Busy *) clientdata;
 obj->busy_destroyed();
};


/*-h-   void Busy::busy_destroyed()
 *
 *      Sets widget msg_box to 0
 */

void Busy::busy_destroyed()
{
 msg_box = 0;
};
