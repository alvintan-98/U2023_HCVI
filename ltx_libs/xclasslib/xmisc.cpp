/*  xmisc.cxx -- Miscelleanous X functions
 *
 *  Revision History:
 *
 *  98-07-22  bobg    Created
 */
                                                              
#include <Xm/Xm.h>


/*-h-  void raise_widget_window(Widget wdgt)
 *
 *     Widget wdgt -- Widget whose window needs raising
 *
 *     Raise widget window and set input focus to window.
 *     If window is iconified, the code below will deiconify it,
 *     raise it and set the input focus to it.
 */

void raise_widget_window(Widget wdgt)
{
    XWindowAttributes attr;
    Display *display = XtDisplay(wdgt);
    Window  win      = XtWindow(wdgt);

    XMapRaised(display, win);

    // Make sure that window is viewable before calling XSetInputFocus().
    // Calling XSetInputFocus() on a recently-iconified window generates
    // the X error "BadMatch".
    XGetWindowAttributes(display, win, &attr);
    if (attr.map_state == IsViewable)
        XSetInputFocus(display, win, RevertToNone, CurrentTime);
}
