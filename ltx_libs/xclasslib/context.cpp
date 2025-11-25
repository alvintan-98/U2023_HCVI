/* context.cxx -- context database
 * 
 *  Copyright 1990-1991, LTX Corporation, Westwood, MA
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 *
 *  96-10-07    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9376).
 *  96-02-07    dano    SPR 7798 - In constructor, set global display and 
 *                      window if they are explicitly passed in.
 *  95-11-13    sherryl SPRs 7785, 7786 - added static global variables to hold
 *                      the display and window and changed the constructor to
 *                      use these if no display or window passed in;  this is to
 *                      fix the problem that file descriptors were being used up
 *                      because they were never freed
 *                      Also, removed DTOR and we'll let the display close when the
 *                      program exits.  This is ok, because we only open one display.
 *                      Callers supplying a display are responsible for closing it.
 *  95 Nov 10   dano    Added DTOR to avoid big memory leak.
 *  94 May 10   alski   Making get_property return NULL when the property
 *                      is non-existent. Returning an empty string is no-good
 *                      for certain applications.
 *  94 May 04   alski   Added some more error detection into the members.
 *  94 May 03   alski   Made the constructor make sure that a display was
 *                      opened.
 *  94 Feb 04   judd    Changed window default from NULL to 0 since window
 *                         is a form of integer, not pointer.
 *  91 Oct 07	judd	Updated to X11R4.
 *  91 Mar 19   judd    Created.
 */

//use standard IO instead of C++ iostream so we don't depend on it
//#include <iostream.h>
#include <X11/Xatom.h>
#include <Xm/Xm.h>
#include "include/context.hxx"
#include "include/debug.hxx"

static Display *global_display = NULL;
static Window   global_window = 0;
static BOOL     display_initialized = NO;
static BOOL     window_initialized = NO;

/*-h-   CTOR CONTEXT::CONTEXT (Display * display = NULL, Window window = 0)
 * 
 *      Display * display   -- the display where the window resides
 *      Window    window    -- the window whose properties contain the "context"
 *      STS      &sts       -- the return status of the constuction. If
 *                             sts.ok() returns false, the object should be
 *                             discarded.
 * 
 *      Creates a context object through which one can access the context
 *      database associated with the particular window on the particular 
 *      display.  If 'display' is NULL, the default display will be accessed.
 *      If 'window' is 0, the root window will be accessed.
 */
 
CTOR CONTEXT::CONTEXT (Display * dsply, Window wdn) :
    display(0),
    window(0)
{
    const TRACE trace = "CTOR CONTEXT::CONTEXT (Display * display)";

  // Rules for setting the display and window members for the class:
  // 1.  If the caller provides it, use it.
  // 2.  If not provided and we haven't previously initialized it, initialize
  //     it now from the defaults.
  // 3.  If not provided, and we have already initialized it for a previous
  //     instantiation of the class, use that.  This prevents file descriptors
  //     from being wasted every time the class is instantiated.

    if (dsply && !display_initialized)
        {
        this->display = global_display = dsply;
        display_initialized = YES;
        }
    else if (!display_initialized)
        {
        this->display = global_display = XOpenDisplay(NULL);
        display_initialized = YES;
        }
    else
        {
        this->display = global_display;
        }

  // If we don't have a display that this point, give up
    if (this->display == NULL)
        {
        fprintf(stderr, "CONTEXT::CONTEXT: can not open display database, try setting the DISPLAY environment variable");
        return;
        }

    if (wdn && !window_initialized)
        {
        this->window = global_window = wdn;
        window_initialized = YES;
        }
    else if (!window_initialized)
        {
        this->window = global_window = DefaultRootWindow (this->display);
        window_initialized = YES;
        }
    else
        {
        this->window = global_window;
        }

};
    
/*-h-   VOID CONTEXT::get_property (TEXT * property_name,
 *                                  TEXT ** property_value);
 *
 *      TEXT *  property_name       -- name of the property to be retrieved
 *      TEXT ** property_value      -- returned value of the retrieved property
 *
 *      Retrieves the value of the property denoted by 'property_name' into
 *      'property_value'.  If the property does not exist, 'property_value'
 *      will reference a null string.  The string returned in 'property_value'
 *      can be freed with XtFree.
 */

VOID CONTEXT::get_property (TEXT * property_name, TEXT ** property_value)
{
    const TRACE trace = "VOID CONTEXT::get_property (TEXT * property_name, TEXT **property_value)";

    // Make sure the database is open.
    if (this->display == NULL)
        {
        fprintf(stderr, "CONTEXT::get_property: database not open");
        return;
        }

    const Atom atom = XInternAtom (display, property_name, False);

    Atom actual_type_return;
    int  actual_format_return;
    unsigned long nitems_return;
    unsigned long bytes_after_return;

    XGetWindowProperty (
        display, window, atom, 0, 1024/32, False, XA_STRING, 
        &actual_type_return, &actual_format_return,
        &nitems_return, &bytes_after_return, (unsigned char **)property_value);

    if (actual_type_return == None)
        {
        if (*property_value)    XFree (*property_value);
        *property_value = NULL;
        }
};

/*-h-   VOID CONTEXT::set_property (TEXT * property_name, TEXT * property_value);
 *
 *      TEXT * property_name       -- name of the property to be set
 *      TEXT * property_value      -- value of the property to be set
 *      STS &sts                   -- the return status
 *
 *      Sets the value of the property denoted by 'property_name' to
 *      'property_value'.  If 'property_name' denotes a new property, the
 *      <property_name/property_value> pair is simply added to the database.
 */
        
VOID CONTEXT::set_property (TEXT * property_name, TEXT *property_value)
{
    TRACE trace = "VOID CONTEXT::set_property (TEXT * property_name, TEXT *property_value)";

    // Make sure the database is open.
    if (this->display == NULL)
        {
        fprintf(stderr, "CONTEXT::set_property: database not open");
        return;
        }

    const Atom atom = XInternAtom (display, property_name, False);

    XChangeProperty (display, window, atom, XA_STRING, 8, 
        PropModeReplace, (unsigned char *)property_value, strlen(property_value));

    /*  ***** W A T C H   O U T *****
     *
     *  Under no circumstances should you delete the next line.  We've been
     *  using the CONTEXT class from within some simple programs.  One such
     *  program simply sets a property on a window and exits.  Unfortunately,
     *  since this program has no X server input requests, the program exits 
     *  before the property change request is flushed.  This next statement 
     *  forces the update to take place.  
     *
     *  It's probably a good idea to force the update to happen immediately
     *  anyway.  We really want the effect to be felt by the outside world,
     *  not the program we're running within.
     */
    XFlush (display);
};

/*-h-   VOID CONTEXT::del_property (TEXT * property_name);
 *
 *      TEXT * property_name       -- name of the property to be set
 *      TEXT * property_value      -- value of the property to be set
 *      STS &sts                   -- the return status
 *
 *      Deletes the property denoted by 'property_name' from the context database.  
 *      Deleting a property that does not exist has no effect.  
 */
        
VOID CONTEXT::del_property (TEXT * property_name)
{
    TRACE trace = "VOID CONTEXT::del_property (TEXT * property_name)";

    // Make sure the database is open.
    if (this->display == NULL)
        {
        fprintf(stderr, "CONTEXT::del_property: database not open");
        return;
        }

    const Atom atom = XInternAtom (display, property_name, False);

    XDeleteProperty (display, window, atom);
    XFlush (display); // See WATCH OUT message in CONTEXT::set_property.
};

