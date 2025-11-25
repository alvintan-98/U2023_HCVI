/*
  *  options_defn.cxx
 */


/*  Revision History:
 *
 *  18-Nov-94   shm     Added calls to error_print method of INTERFACE class which
 *                      uses ErrorManager class to show the errors. Removed printf call.
 *  09-Jun-94   alb     Changed 4th param of post to XtPointer
 *  93-Oct-05  judd     Adding support for f.action.
 *	91-Aug-05  judd		Fixed source to prevent new compiler warnings.
 *	??-???-??  judd		Created.
 */

// #include <libc.h>
#include <stdio.h>

#include "options_defn.hxx"
#include "include/debug.hxx"
#include "option.hxx"
    
/*-h-*/
OPTIONS_DEFN::OPTIONS_DEFN (INTERFACE * parent_interface) : GROUP_DEFN (parent_interface) 
{
    TRACE trace = "OPTIONS_DEFN::OPTIONS_DEFN (INTERFACE * parent_interface) : (parent_interface)";
    this->parse ();
};

/*-h-*/
OPTIONS_DEFN::~OPTIONS_DEFN ()
{
    TRACE trace = "OPTIONS_DEFN::~OPTIONS_DEFN ()";

};

/*-h-*/
void OPTIONS_DEFN::post (TEXT * /*args*/[], COUNT /*arg_count*/, Widget, XtPointer)
{
    TRACE trace = "void OPTIONS_DEFN::post (TEXT * args[], COUNT arg_count, XEvent * event)";

    parent_interface->error_print(ERR_WARNING,"OPTIONS_DEFN::post (...) shouldn't be called.\n");
    exit (1);
};

/*-h-*/
ENTRY * OPTIONS_DEFN::build_entry (TEXT * token)
{
    TRACE trace = "ENTRY * OPTIONS_DEFN::build_entry (TEXT * token)";

    return new OPTION (this, /* this->parent_interface, */ token);
}

/*-h-*/
void OPTIONS_DEFN::instantiate ()
{
    TRACE trace = "OPTIONS_DEFN::instantiate ()";
    ltx_debug ("options", "Instantiating options menu '%s'.\n", this->title);
};

