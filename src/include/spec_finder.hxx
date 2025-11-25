// Revision History: (most recent first)
//
//    yyyy-mm-dd  engineer comments
//    2001-02-22  ming     LTXun06485: created.

#ifndef _spec_finder_hxx_
#define _spec_finder_hxx_

#include <stdio.h>
#ifndef __stdlib_h
#include <stdlib.h>
#endif
#ifndef __string_h
#include <string.h>
#endif
#ifndef __signal_h
#include  <signal.h>
#endif
#ifndef _XtIntrinsic_h
#include <X11/Intrinsic.h>
#endif
#ifndef _Xm_h
#include <Xm/Xm.h>
#endif
#ifndef _XmText_H
#include <Xm/Text.h>
#endif
#ifndef _XmForm_h
#include <Xm/Form.h>
#endif
#ifndef _XmPButton_h
#include <Xm/PushB.h>
#endif
#ifndef _XmRowColumn_h
#include <Xm/RowColumn.h>
#endif
#ifndef _XmSelectionBox_h
#include <Xm/SelectioB.h>
#endif
#ifndef _XmLabel_h
#include <Xm/Label.h>
#endif
#ifndef _XmToggle_h
#include <Xm/ToggleB.h>
#endif
#ifndef _XmSeparator_h
#include <Xm/Separator.h>
#endif
#ifndef _XmFSelect_h
#include <Xm/FileSB.h>
#endif
#ifndef _XmList_h
#include <Xm/List.h>
#endif
#ifndef _XmScrolledWindow_h
#include <Xm/ScrolledW.h>
#endif
#ifndef TR_TYPEDEFS
#endif
#ifndef PRIMITIVES_H
#endif
#ifndef PATNAMES_HXX
#endif
#ifndef EV_REGEXPR_HXX
#include<EVRegExpr.hxx>
#endif
#ifndef _ev_motif_common_hxx_
#include <ev_motif_common.hxx>
#endif
#ifndef PATTERN_LABELS_HXX
#endif
#ifndef TIPATTERN_HXX
#include <TIPattern.hxx>
#endif

#ifndef TESTPROG_TRIL_HXX
#endif


class spec_finder
{
    // callbacks
    friend void dump_finder_dialog ( Widget, XtPointer, XtPointer);
    friend void spec_obj_select_action ( Widget , XtPointer, XmListCallbackStruct * );
    friend void spec_par_select_action ( Widget , XtPointer , XmListCallbackStruct * );
    
public :
    spec_finder ();
    virtual ~spec_finder() {}

    virtual void destroy ();
    virtual void manage ( Widget, Expr *, XtCallbackProc );
    virtual char * get_spec_value ();

    enum {
        FINDER_DLOG,
        FINDER_MAIN,
        FINDER_PAR_LIST,     
        FINDER_OBJ_LIST
    };
    Widget GetWidget( int which );
    
protected :
    char local_spec_obj_name[OBJECT_NAME_LENGTH];
    char local_spec_par_name[OBJECT_NAME_LENGTH];
    
    Widget finder_dialog;
    Widget main_form;
    Widget selector_form;
    Widget spec_obj_form;
    Widget spec_obj_title;
    Widget spec_obj_list;
    Widget spec_par_form;
    Widget spec_par_title;
    Widget spec_par_list;
    Widget spec_val_label;
    Widget spec_val_text;
    Widget type_unit_label;
    Widget type_unit_value;
    
    Expr * expression; // expr saved
    boolean first_round; // initialization flag
    int screening_method; // filter
    
    virtual void set_unit_value_name( const char *expr_type_name, const char *our_type );
    virtual void create_dialog( Widget, XtCallbackProc );
    virtual void fill_spec_obj_list ();
    virtual void fill_spec_par_list ( char *spec_obj_name);
    virtual boolean has_value ( char *spec_obj_name); // check for pre-selection

};


#endif










