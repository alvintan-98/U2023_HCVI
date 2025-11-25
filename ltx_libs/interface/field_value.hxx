/*  Revision History:
 *
 *  02-Feb-95   alb     added prototypes for initDefault(), option_default_button
 *                      member to FIELD_VALUE
 *  01-Feb-95   alb     added POPUP_FV::getDefn()
 *  08-Oct-94   alb     changed parameters of initText
 *  14-Jun-94   alb     added POPUP_FV::initText()
 *  08-Jun-94   ALB     added POPUP_FV
 *  29-May-94   alb     added FILELIST_OPTION_FV and DIRECTORY_OPTION_FV , 
 *                      createMenuOption, returnOptionValue prototypes
 *      94-Mar-15  judd         Changed INTEGER_FV and REAL_FV to be unaided.
 *	91-Oct-28  judd		Moved former method 'create' semantics into CTORs.
 *				Added UNAIDED_FV class.
 *	91-Oct-27  judd		Moved 'label_widget' member from FIELD to here.
 *	91-Aug-05  judd		Fixed source to prevent new compiler warnings.
 *	??-???-??  judd		Created.
 */

#ifndef FIELD_VALUE_HXX
#define FIELD_VALUE_HXX

#include <Xm/Xm.h>

#include "interface/indentation.hxx"
#include "popup_defn.hxx"

class FIELD_VALUE : public OBJECT {
public:
//private:
    Widget  value_widget;
    FIELD * owner_field;
    BOOL    error_in_creation;
    Widget  label_widget;
public:
            CTOR  FIELD_VALUE (FIELD * owner_field);
    virtual DTOR ~FIELD_VALUE ();

    virtual const char *class_name() { return "FIELD_VALUE"; };
    
    virtual void apply_args (TEXT * args[], COUNT arg_count) = 0;
    virtual BOOL value (TEXT buffer[]) = 0;
    virtual void initDefault() {}  
    Widget option_default_button;
};

class AIDED_FV : public FIELD_VALUE {
public:
            CTOR  AIDED_FV (FIELD * owner_field);
    virtual DTOR ~AIDED_FV ();

    const char *class_name() { return "AIDED_FV"; };

    virtual void apply_args (TEXT * args[], COUNT arg_count) = 0;
    virtual BOOL value (TEXT buffer[]) = 0;

    friend void okSB (Widget, AIDED_FV * field_value, XmSelectionBoxCallbackStruct * str);
//private:
    Widget  text_widget;  
    virtual void initDefault () { }
};

class UNAIDED_FV : public FIELD_VALUE {
public:
            CTOR  UNAIDED_FV (FIELD * owner_field);
    virtual DTOR ~UNAIDED_FV ();

    const char *class_name() { return "UNAIDED_FV"; };

    virtual void apply_args (TEXT * args[], COUNT arg_count) = 0;
    virtual BOOL value (TEXT buffer[]) = 0; 
    virtual void initDefault() { }
};

class STRING_FV : public UNAIDED_FV {
public:
    CTOR     STRING_FV (FIELD * owner_field);
    DTOR     ~STRING_FV () {};

    const char *class_name() { return "STRING_FV"; };
    
    void apply_args (TEXT * args[], COUNT arg_count);
    BOOL value (TEXT buffer[]); 
    void initDefault ();
};

class LABEL_FV : public UNAIDED_FV {
public:
    CTOR     LABEL_FV (FIELD * owner_field);
    DTOR     ~LABEL_FV () {};

    const char *class_name() { return "LABEL_FV"; };
    
    void apply_args (TEXT * args[], COUNT arg_count);
    BOOL value (TEXT buffer[]);
    void initDefault () { }
};

class OPTION_FV : public UNAIDED_FV {
public:
    CTOR     OPTION_FV (FIELD * owner_field);
    DTOR     ~OPTION_FV () {};

    const char *class_name() { return "OPTION_FV"; };
    
    void apply_args (TEXT * args[], COUNT arg_count);
    BOOL value (TEXT buffer[]); 
    void initDefault ();
};

class FILELIST_OPTION_FV : public UNAIDED_FV {
public:
    CTOR    FILELIST_OPTION_FV (FIELD * owner_field);
    DTOR    ~FILELIST_OPTION_FV () { }

    const char *class_name() { return "FILELIST_OPTION_FV"; }

    void apply_args (TEXT * args[], COUNT arg_count);
    BOOL value (TEXT buffer[]); 
    void initDefault ();
};

class DIRECTORY_OPTION_FV : public UNAIDED_FV {
public:
    CTOR    DIRECTORY_OPTION_FV (FIELD * owner_field);
    DTOR    ~DIRECTORY_OPTION_FV () { }

    const char *class_name() { return "DIRECTORY_OPTION_FV"; }

    void apply_args (TEXT * args[], COUNT arg_count);
    BOOL value (TEXT buffer[]);  
    void initDefault ();
};

class PRINTER_LIST_FV : public UNAIDED_FV {
public:
    CTOR    PRINTER_LIST_FV (FIELD * owner_field);
    DTOR    ~PRINTER_LIST_FV () { }

    const char *class_name() { return "PRINTER_LIST_FV"; }

    void apply_args (TEXT * args[], COUNT arg_count);
    BOOL value (TEXT buffer[]);  
    void initDefault ();
};

class PATHNAME_FV : public AIDED_FV {
public:
    CTOR     PATHNAME_FV (FIELD * owner_field);
    DTOR     ~PATHNAME_FV () {};

    const char *class_name() { return "PATHNAME_FV"; };
    
    void apply_args (TEXT * args[], COUNT arg_count);
    BOOL value (TEXT buffer[]);
    void initDefault ();

    friend void ok_aid_pathname_CB (Widget dialog, XtPointer, XmFileSelectionBoxCallbackStruct *str);
};

class DIRECTORY_FV : public AIDED_FV {
public:
    CTOR     DIRECTORY_FV (FIELD * owner_field);
    DTOR     ~DIRECTORY_FV () {};

    const char *class_name() { return "DIRECTORY_FV"; };
    
    void apply_args (TEXT * args[], COUNT arg_count);
    BOOL value (TEXT buffer[]); 
    void initDefault ();
};

class SELECTION_FV : public AIDED_FV {
public:
    CTOR     SELECTION_FV (FIELD * owner_field);
    DTOR     ~SELECTION_FV () {};

    const char *class_name() { return "SELECTION_FV"; };
    
    void apply_args (TEXT * args[], COUNT arg_count);
    BOOL value (TEXT buffer[]); 
    void initDefault ();
};  

class POPUP_FV : public AIDED_FV
    {
    public:
    CTOR    POPUP_FV (FIELD * owner_field);
    DTOR    ~POPUP_FV () {}

    const char *class_name() { return "POPUP_FV"; }

    void apply_args (TEXT * args[], COUNT arg_count);
    BOOL value (TEXT buffer[]); 
    VOID initText (POPUP_DEFN *pdefn = NULL);
    POPUP_DEFN *getDefn ();  
    void initDefault();
    BOOL posted;
    };

class FILELIST_FV : public AIDED_FV {
public:
    CTOR     FILELIST_FV (FIELD * owner_field);
    DTOR     ~FILELIST_FV () {};

    const char *class_name() { return "FILELIST_FV"; };
    
    void apply_args (TEXT * args[], COUNT arg_count);
    BOOL value (TEXT buffer[]);
    void initDefault();
};

class INTEGER_FV : public UNAIDED_FV {
public:
    CTOR     INTEGER_FV (FIELD * owner_field);
    DTOR     ~INTEGER_FV () {};

    const char *class_name() { return "INTEGER_FV"; };
    
    void apply_args (TEXT * args[], COUNT arg_count);
    BOOL value (TEXT buffer[]); 
    void initDefault ();
};

class REAL_FV : public UNAIDED_FV {
public:
    CTOR     REAL_FV (FIELD * owner_field);
    DTOR     ~REAL_FV () {};

    const char *class_name() { return "REAL_FV"; };
    
    void apply_args (TEXT * args[], COUNT arg_count);
    BOOL value (TEXT buffer[]); 
    void initDefault ();
};

class ERROR_FV : public UNAIDED_FV {
public:
    CTOR     ERROR_FV (FIELD * owner_field);
    DTOR     ~ERROR_FV () {};

    const char *class_name() { return "ERROR_FV"; };
    
    void apply_args (TEXT * args[], COUNT arg_count);
    BOOL value (TEXT buffer[]); 
    void initDefault() { }
};  

extern "C" Widget createOptionMenu (XtPointer, Widget, Widget, Widget, FIELD *, BOOL); 
extern "C" BOOL returnOptionValue (Widget, TEXT [], BOOL);

#endif // FIELD_VALUE_HXX    
