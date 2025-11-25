////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2003 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// Copyright (C) LTX 2003
 

#ifndef PATTERN_FINDER_HXX
#define PATTERN_FINDER_HXX

#include <X11/keysym.h>

#ifndef _XtIntrinsic_h
#include <X11/Intrinsic.h>
#endif
#ifndef _Xm_h
#include <Xm/Xm.h>
#endif
#ifndef _XmDialogShell_h
#include <Xm/DialogS.h>
#endif
#ifndef _XmText_h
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
#include<EVRegExpr.hxx>  // 4-17-93 VG
#endif
#ifndef _ev_motif_common_hxx_
#endif
#ifndef PATTERN_LABELS_HXX
#endif
#ifndef TIPATTERN_HXX
#include <TIPattern.hxx>
#endif
 
#include <PatternGroup.hxx>

#ifndef TR_TYPEDEFS
#endif

#include <spreadsheet.hxx>
#include <char_list_dyn.hxx>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#ifndef SYMTAB_HXX
#endif
 
#define EV_PATTERN_NAME_LENGTH 160

enum {
    GROUP_SET = 0,
    PATTERN_SET,
    LABEL_SET
};
  
enum {
    PP_APPLY_BUTTON,
    PP_CANCEL_BUTTON,
    PP_OK_BUTTON,
    PP_LIST,
    PP_FILTER_TEXT,
    PP_TEXT
};

class evm_pattern_finder;

class PatternWidgetSet 
{
protected:
    int set_index;
    char_list_dyn *m_char_list;
    evm_pattern_finder *m_finder;

    Widget m_text_widget;
    Widget m_list_widget;
    Widget m_pat_type_text;

    EVP_PatternGroup *  getPatternGroup( char *pat_name );
    void                fill_group_list( char *filter, char *group );
    void                fill_pattern_list( char *filter, char *group, char *pattern );
    void                fill_label_list( char *filter, char *pattern, char *label );
    void                pat_type_to_label();
    Boolean             setListItem( char * string );

public:
    PatternWidgetSet( Widget form, int which_set, evm_pattern_finder *finder );
    ~PatternWidgetSet();

    Widget GetWidget( unsigned char which_widget );
    void ClearList();
    Boolean IsValid();
    void MapIt( char *group = NULL, char *pattern = NULL, char *seed = NULL,
                Boolean bSuppressTextUpdate = False );
    int FindIt( const char *search_string );
    char * GetSelectedString();
    evm_pattern_finder *GetFinder() { return m_finder; }
    void SelectIt( char *string = NULL, Boolean bSuppressTextUpdate = False );
    char_list_dyn *GetCharList() { return m_char_list; }
};

class evm_pattern_finder 
{
protected:
   

   PatternWidgetSet *m_set[3]; // array of widget sets representing the 3
                               // sets: Group, Pattern, Label

   Widget m_dialog;         // selectionbox
   Widget m_parent;         // parent to which this selection box belongs
   Widget m_hidden_text;    // does the text preparation for us - never managed
   Widget m_cancelButton;
   Widget m_okButton;
   Widget m_applyButton;
   Widget m_pat_type_text;
   Widget m_pat_expr_text;
   Boolean m_allow_labels;
   Boolean m_label_only_mode; // 99182 06-29-2005 MEM force only the labels in the text.

   XtCallbackProc m_value_cb;  // save because we add/remove after every
                               // verify/value changed pair.
   friend  class PatternWidgetSet;
   // 
   // helper to determine if the widget set Index is valie
   //
   virtual Boolean isValidSetIndex( int which_set ) 
                                { return ((which_set >= GROUP_SET) && (which_set <= LABEL_SET)); }

    //
    // change a callback on the target widget. internally, it removes 
    // previous callbacks
    //
   void setCallback( Widget w, char* which, XtCallbackProc cb );

   // 
   // create the dialog with all of it's widgets
   //
   virtual void create_dialog( Widget parent, XtCallbackProc ok_callback );
   //
   // default button callback. simply releases all memory and unmanages
   // the dialog.
   //
   static void default_button_cb( Widget widget, XtPointer, XtPointer );

   // 
   // default mapping callback. simply fills in the list with the previously
   // set object names
   //
   static void default_map_cb( Widget, XtPointer client_data, XtPointer );

   //
   // default text widget verify callback. checks the user's text input
   // and sets the list accordingly.
   //
   static void default_verify_cb( Widget, XtPointer client_data, XtPointer );

   //
   // default text widget verify callback. checks the user's text input
   // and sets the list accordingly.
   //
   static void default_value_changed_cb( Widget, XtPointer client_data, XtPointer );


   virtual Boolean IsValid( int which_set = -1 );


public:
    //
    // creates the dialog's widgets and sets the default callbacks.
    // call Show to view it
    //
    evm_pattern_finder( Widget parent );
    ~evm_pattern_finder();
  
    // 99182 06-29-2005 MEM
    virtual Boolean IsLabelOnlyMode() {return m_label_only_mode;}
    virtual void SetLabelOnlyMode(Boolean value) {m_label_only_mode = value;}
    
    static char * GetGroup( char *pattern );

    // 
    // returns the internal maximum name length
    //
    static int MaxNameLength() {return EV_PATTERN_NAME_LENGTH;}

    virtual char * GetSelectedString( int widget_set );
    virtual char * GetSelectedString( );
    //
    // release the internal list and clear the XmList contents
    //
    virtual void ClearList();

    PatternWidgetSet *GetWidgetSet( int which_set );
    //
    // Raise the selection dialog if visible
    //
    void RaiseWindow();

    void CloseWindow();

    //
    // Nonblocking display of the selection dialog. This manages the dialog
    // and installs the ok callback.
    // Setup other callbacks prior to this call
    //
    void Show( XtCallbackProc ok_callback = NULL, char *seed = NULL, Boolean bAllowLabels = True );

    virtual int ButtonToReason( Widget button );

    //
    // Return the designated child which_widget
    // 
    // Possible values for which:
    // PP_APPLY_BUTTON
    // PP_CANCEL_BUTTON
    // PP_OK_BUTTON
    // PP_LIST
    // PP_FILTER_TEXT
    // PP_TEXT
    //
    Widget GetDialogChild( unsigned char which_widget, 
                           int which_set );

    //
    // set the appropriate string based upon the target
    //
    // Possible values for which:
    // XmNlistLabelString      -  dialog's list label
    // XmNtitle                -  dialog's title
    // XmNselectionLabelString -  dialog's selection string
    // XmNlabelString          -
    //
//    void SetString( char* which, const char* string );
    
    //
    // change the callback -- only the following callbacks can be changed
    //
    // Possible values:
    // XmNokCallback
    // XmNapplyCallback         (apply button not visible by default)
    // XmNcancelCallback
    // XmNmapCallback
    // XmNmodifyVerifyCallback  (goes to text widget)
    // XmNvalueChangedCallback  (goes to text widget)
    // XmNhelpCallback          (help button not visible by default)
    //
    void SetCallback( char* which, XtCallbackProc cb );
    //
    // default search function. Used to locate the position of a string in the
    // char_list_dyn contents. Note that this is a linear search. If you need
    // better performance, you will need to write your own.
    // Returns -1 if not found or cannot search because of NULL pointers
    //
    virtual int FindIt( const char *search_string, int which_set );
};

#endif
