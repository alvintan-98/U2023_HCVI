#ifdef CLASS_DOC

NAME
    CONTEXT     - maintains "context" database

SYNOPSIS

    CONTEXT (Display * display = NULL, Window window = NULL);
        
    VOID get_property  (TEXT * property_name, TEXT **property_value);
    VOID set_property  (TEXT * property_name, TEXT  *property_value);
    VOID del_property  (TEXT * property_name);
    Display * get_display() const;
    VOID list_properties (STS &sts);

DESCRIPTION

    The class 'CONTEXT' provides access to the a "context" database associated
    with an X window.  Such a context database was initially described in the 
    paper entitled "Remote Command Line".  (See Project Blitz file.)  

    Each context database lives as long as the window with which it is associated.
    Each application must instantiate a CONTEXT in order to gain access to the
    database.

    The context database associated with the root window of a node has a unique
    characteristic: it outlasts any single application.  This implies that a
    root window database can be used to share information among applications.
    An instantiation of CONTEXT with no arguments to the constructor will permit
    access this root window database.
    
    Each context database maintains some simple (string) properties that can
    be used as "hints" to the application tools.  Examples of such properties 
    are the "default working directory", "default tester", "default printer",
    etc.  These values were previously maintained by the LTX Shell.

    The set of properties maintained can be extended at any time by calling
    'set_property' with a new property_name.  The new <name/value> pair is simply 
    added to the database.

METHODS

    CONTEXT::CONTEXT (Display * display = NULL, WINDOW window = NULL);
        Creates a context object through which one can access the context
        database associated with the specified window on a particular node.
        If the display parameter is NULL, the default display is assumed.  If
        the window parameter is NULL, the root window is assumed.

    DTOR CONTEXT::~CONTEXT()

        
    VOID CONTEXT::set_property (TEXT * property_name, TEXT * property_value);
        Sets the value of the property denoted by 'property_name' to
        'property_value'.  If 'property_name' denotes a new property, the
        <property_name/property_value> pair is simply added to the database.
        
    VOID CONTEXT::get_property (TEXT * property_name, TEXT ** property_value);
        Retrieves the value of the property denoted by 'property_name' into
        'property_value'.  If the property does not exist, 'property_value'
        will reference a null string.  The string returned in 'property_value'
        can be freed with XtFree.

    VOID CONTEXT::del_property (TEXT * property_name);
        Deletes the property from the context database.  Deleting a
        property that does not exist has no effect.  

    VOID CONTEXT::list_properties ();
        Lists the properties from the context database onto 'stdout'.

EXAMPLES

    /*  Pick up various values from the root window database. */
        CONTEXT context;
        TEXT * remote, window_prop;
        context.get_property ("Frank's node", &remote):
        context.get_property ("Mail window",  &window_prop);
        
    /*  Use these values to access a remote database. */
        int window = atoi (window_prop);
        CONTEXT mail_context (XOpenDisplay (remote), window);
        mail_context.set_property ("message", "what's happening?");

    /*  Free up the allocated storage. */
        XtFree (remote);
        XtFree (window_prop);

    /*  Delete a property from the root window database and see what's left. */
        context.del_property ("Mail window");
        context.list_properties ();

SEE ALSO
    man XtFree

KEYWORDS
    CONTEXT                     context property

REVISION HISTORY

    95-11-14    sherryl     - Removed DTOR, see comment in context.cxx.
    95 Nov 08   dano        - Added DTOR to fix huge memory leaks.
    94 May 04   alski       - Fixed some bugs and made the class use STS more
                              consistently.
    94 May 03   alski       - Added use of STS objects to detect the lack of
                              an X display.
    94 Feb 04   judd        - Changed window default to 0 from NULL since it
                              is not a pointer.
    91 Apr 29   judd        - Added #include <Xm/Xm.h>.  This was previously
                              required but the error was masked by the fact
                              that the files including this file were including
                              the X11 stuff themselves.
    91 Mar 19   judd        - Created.

#endif /* CLASS_DOC */

/*-p-*/

#ifndef CONTEXT_HXX
#define CONTEXT_HXX

#include <Xm/Xm.h>

#include "include/ltx_std.hxx"
#include "include/ltx_std.h"
    
class CONTEXT {
public:

    CTOR  CONTEXT (Display * display = NULL, Window window = 0);

    VOID get_property (TEXT * property_name, TEXT **property_value);

    VOID set_property (TEXT * property_name, TEXT  *property_value);

    VOID del_property (TEXT * property_name);
    Display * get_display() const { return display; }

private:
    Display * display;
    Window    window;
};

#endif // CONTEXT_HXX



