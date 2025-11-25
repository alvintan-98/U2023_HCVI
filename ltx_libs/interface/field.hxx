/*  Revision History:
 *
 *  97-04-28    shm     Added password member and isPassword() method.
 *  02-Feb-95   alb     added show_default member
 *  05-Oct-94   alb     added set_switch member and set_variable members,
 *                      added defined_variable and getDefinedVariable 
 *  27-Sep-94   alb     sized args array with MAX_I_ARGS rather than magic no.
 *  10-Aug-94   alb     added 2nd parameter to create and changed name
 *  14-Jun-94   alb     Added popup member
 *  04-Jun-05   alb     Added filter_sense member
 *  94-Jun-01   alb     Added filter_string, initFilter, matchFilter
 *  94-may-13   alb     Added padding member, setPad and getPad  inlines
 *	91-Oct-27  judd		Moved 'label_widget' member to FIELD_VALUE from here.
 *	??-???-??  judd		Created.
 */

#ifndef FIELD_HXX
#define FIELD_HXX

#include "entry.hxx" 

class FIELD_VALUE;
class POPUP_FV;

class FIELD : public ENTRY { 
protected:
    BOOL padding;
public:
         FIELD (GROUP_DEFN * owner_group, TEXT * initial_token);
         ~FIELD ();

    const char *class_name() { return "FIELD"; };

    Widget create_entry (Widget parent, Boolean = False);
    void print ();
    void apply_args (TEXT * arguments[], COUNT arg_count);

    FIELD_VALUE *   value;
    BOOL            format_value (TEXT buffer[]); 
    BOOL            set_variable ();

    VOID            setPad (BOOL pad)
        { padding = pad; }
 
    BOOL            getPad()
        { return padding; } 

    BOOL initFilter ();
    BOOL matchFilter (TEXT *string); 
    BOOL checkFilter (Widget firstButton);
    BOOL checkFilter (INT number);
    BOOL isPassword(); 

//private:
    TEXT *          label;
    TEXT *          format;
    TEXT *          function; 
    TEXT *          filter_string; 
    BOOL            filter_sense; 
    BOOL            dir_switch;
    BOOL            set_switch;
    BOOL            show_default;
    BOOL            password;
    TEXT *          args[MAX_I_ARGS]; 
    TEXT *          defined_variable;
    Widget	    parent;
    POPUP_FV      *popup;  

    TEXT *getDefinedVariable()
        { return defined_variable; }
};


#endif /* FIELD_HXX */
