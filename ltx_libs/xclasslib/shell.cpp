//------------------------------------------------------------------------------
// History: most recent top
//
// mm-dd-yy  user  comments
// --------  ----  -------------------------------------------------------------
// 11-07-00  ming  LTXun14086: changed to handle height resizing properly.

#include <Xm/DialogS.h>
#include <Xm/Form.h>

#include <shell.hxx>
#include "ltx_callback_template.hxx"

static Widget widget;
static Boolean map_next = False;


/**
 * Private class used in this file only.  Provides a mechanism
 * to 'constrain' the size of a window or dialog.  When the
 * window becomes visible a callback is added to fire a 1 time
 * event 1/4 second after the dialog has become visible.   The
 * delay is to allow the geometry manager to complete all
 * placement and configuration of the child widgets before
 * 'freezing' the size of the window.
 */
class shell_constrainer {
public:
  shell_constrainer(Widget p_w, int p_control_code) ;
  /**
   * Callback invoked when the widget is realized.
   * Sets a timed event to occur 1/4 second after the
   * window is made visible.
   *
   * @param w  widget to attach event to
   */
  void realize_callback(Widget w, XEvent *, Boolean *) ;
  /**
   * Callback to freeze the size of the window according to the
   * control code used.
   */
  static void timed_callback(XtPointer cb_data, XtIntervalId *id) ;
private:
  int control_code ;
  Widget w ;
};

shell_constrainer::shell_constrainer(Widget p_w, int p_control_code)
: w(p_w), control_code(p_control_code)
{

}



void  shell_constrainer::timed_callback(XtPointer cb_data, XtIntervalId *)
{
  shell_constrainer *object = (shell_constrainer *)cb_data ;
  Window win = XtWindow(object->w) ;
  XWindowAttributes attrs ;
  /*
  * extract the current size of the window and
  */

  XGetWindowAttributes(XtDisplay(object->w), win, &attrs) ;

  /*
  * Lock the size down so that it can't be changed by the user
  */

  if( object->control_code & ShellMinWidth ) {
    XtVaSetValues(object->w,
                  XmNminWidth, attrs.width,                    
                  NULL) ;
  }

  if( object->control_code & ShellMinHeight ) {
    XtVaSetValues(object->w,
                  XmNminHeight, attrs.height,                    
                  NULL) ;
  }

  if( object->control_code & ShellMaxHeight ) {
    XtVaSetValues(object->w,
                  XmNminHeight, attrs.height,
                  XmNmaxHeight, attrs.height,
                  NULL) ;

  }

  if( object->control_code & ShellMaxWidth ) {
    XtVaSetValues(object->w,
                  XmNminWidth, attrs.width,
                  XmNmaxWidth, attrs.width,
                  NULL) ;

  }
}


void shell_constrainer::realize_callback(Widget p_widget, XEvent *pe, Boolean *)
{
  if( pe->type != MapNotify  )
    return ;

  XtAppContext context = XtWidgetToApplicationContext(p_widget) ;

  XtAppAddTimeOut(context, 250 /* ms */, timed_callback, this) ;
}


void constrainShellSize(Widget w, int control_code)
{
  // walk up the widget's heirarchy to find the widget
  // that is actually a 'shell' (a window managed by the window manager)
  for (; w && !XtIsShell(w); w = XtParent(w));


  //
  // Add our callback to constrain the widget's size when it is made visible
  // XtRealizeWidget
  // 
  InstallEventHandlerMethod(w, 
                            StructureNotifyMask, 
                            false, 
                            new shell_constrainer(w, control_code), 
                            &shell_constrainer::realize_callback, 
                            true) ;                  
}
static void popup_callback(Widget w, XtPointer closure, XtPointer)
{
    static int times = 0;
    if (times > 0)
        XtRemoveCallback(w, XmNpopupCallback, popup_callback, closure);
    times = 1;
    if ((closure != NULL) &&
        ((((XEvent *)closure)->type == ButtonPress) || (((XEvent *)closure)->type == ButtonRelease))) {
        XButtonEvent *event = (XButtonEvent *) closure;
        Position x, y;
        Dimension width, height;

        /* make sure it fits on screen */
        XtVaGetValues(w, XmNwidth, &width, XmNheight, &height, NULL);
        x = (Position) (event->x_root - width / 2);
        if (x < 0)
            x = 0;
        else if ((int) (x + width + 10) > (int) DisplayWidth(
                   XtDisplay(w), DefaultScreen(XtDisplay(w))))
            x = (Position) (DisplayWidth(XtDisplay(w), DefaultScreen(XtDisplay(w))) -
                width - 10);
        y = (Position) (event->y_root - height / 2);
        if (y < 0)
            y = 0;
        else if ((int) (y + height + 31) > (int) DisplayHeight(
                   XtDisplay(w), DefaultScreen(XtDisplay(w))))
            y = (Position) (DisplayHeight(XtDisplay(w), DefaultScreen(XtDisplay(w))) -
                height - 31);
        XtVaSetValues(w, XmNx, x, XmNy, y, NULL);
    }
}

Widget CreateDialogShell(Widget parent, XEvent * event, const char *shell_title)
{
    char name[1024];
    char* title;

    *name = '\0';
    if (!shell_title)
        title = name;
    else
        title = const_cast<char*>(shell_title);

    if (!*title)
    {
        title = name;
        if (!XmIsMotifWMRunning(parent))
            strcpy(name, " ");
        else
            name[0] = '\0';
    }

    Widget popup = XtVaCreatePopupShell(title,
                                        xmDialogShellWidgetClass, parent,
                                        NULL);

    // Set the minimum width according to the actual title, which may be
    // different than the classname.
    char *t;
    XtVaGetValues(popup, XmNtitle, &t, NULL);
    XtVaSetValues(popup, XmNminWidth, strlen(t)*10, NULL);

    if ((event) &&
        ((event->type == ButtonPress) || (event->type == ButtonRelease)))
        XtAddCallback(popup, XmNpopupCallback,
                      popup_callback, (XtPointer) event);

    strncpy(name, title, 1017);
    name[1017] = '\0';
    char* n = name;
    while (n)
    {
        if ((n = strchr(n, ' ')))
            *n = '_';
    }
    strcat(name, "_form");
    Widget form = XtVaCreateWidget(name,
                                   xmFormWidgetClass, popup,
                                   NULL);
    return form;
}
//
// Local Variables:
// c-file-style: "envision"
// End:
//
