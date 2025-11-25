//  Revision History:
//
//  96-11-06    shm     Added optionName and tearoff members
//  11-Aug-94   alb     Added prototype for dismissMenu
//  09-Aug-94   alb     Added 2nd parameter to create and changed name
//  05-Jun-94   alb     Added lead_syntax member
//  94-May-13   alb     Added button_group_names
//  91-Sep-18  judd     Added accessPathname member to support -access option.
//  ??-???-??  judd	Created.
//
#ifndef BUTTON_HXX
#define BUTTON_HXX

#include "entry.hxx"

class BUTTON : public ENTRY {
public:
         BUTTON (GROUP_DEFN * owner_group, TEXT * initial_token);
         ~BUTTON ();

    const char *class_name() { return "BUTTON"; };

    Widget create_entry (Widget parent, Boolean  = False);
    void print ();
    void apply_args (TEXT * buffer);


//private:
    TEXT *          label;
    TEXT            mnemonic;
    TEXT *          function;
    TEXT *          args[10];
    TEXT *	    accessPathname;
    const char *accelerator;
    BOOL            tearoff;    //If True, the menu created on this button 
                                //will be a tearoff menu
    TEXT *          optionName; //the argument that should be passed to the
                                //wellknown function provided by the caller (tool) 
    TEXTP_LIST  button_group_names;
    TEXT *      lead_syntax;
    BOOL             noLabelOption;
};

extern "C" void dismissMenu (Widget, XtPointer, XmAnyCallbackStruct *);

#endif /* BUTTON_HXX */


