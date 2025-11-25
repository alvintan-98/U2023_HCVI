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
 

#ifndef OBJECT_FINDER_HXX
#define OBJECT_FINDER_HXX

#include <X11/keysym.h>

#ifndef _Xm_h
#include <Xm/Xm.h>
#endif

#ifndef _XmText_h
#include <Xm/Text.h>
#endif

#include <Xm/SelectioB.h>

#ifndef _XmList_h
#include <Xm/List.h>
#endif

#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif
#ifndef PRIMITIVES_H
#include <primitives.h>
#endif

#include <char_list_xt.hxx> 

#ifndef SYMTAB_HXX
#include <symtab.hxx>
#endif
 
// diana, 99182 - change to refer to max name length from symtab.hxx
#define EV_OBJECT_NAME_LENGTH EV_SYMBOL_NAME_LEN   // change the maximum length 

class ev_object_finder 
{
protected:
   ev_type m_evType;     // object types to which the dialog list contains
   Widget m_dialog;      // selectionbox
   Widget m_parent;      // parent to which this selection box belongs
   Widget m_hidden_text; // does the text preparation for us - never managed
   char_list_xt *m_list; // list of object names
   XtCallbackProc m_value_cb;  // save because we add/remove after every
                               // verify/value changed pair.
   void * _application_data; //application can store a pointer in this class
   bool m_handlePrivacy; // to add the private privacy tag to the list

    //
    // change a callback on the target widget. internally, it removes 
    // previous callbacks
    //
   void setCallback( Widget w, char* which, XtCallbackProc cb );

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

   void replaceListCallbacks();

public:
    //
    // creates the dialog's widgets and sets the default callbacks.
    // call Show to view it
    //
    ev_object_finder( Widget parent, bool handlePrivacy = false );
    ev_object_finder( Widget parent, Widget imported_dlog, bool handlePrivacy = false );
    virtual ~ev_object_finder();
  
    // 
    // returns the internal maximum name length
    //
    static int MaxNameLength() {return EV_OBJECT_NAME_LENGTH;}

    // 
    // set and get the envision type that the dialog is to hold. SetEvType 
    // also clears the list so that the mapping will re-read the object
    // names
    //
    ev_type GetEvType() {return m_evType;}
    void SetEvType( ev_type type, Boolean suppressRedraw = False );

    //
    // release the internal list and clear the XmList contents
    //
    void ClearList();

    //
    // Raise the selection dialog if visible
    //
    void RaiseWindow();

    //
    // Nonblocking display of the selection dialog. This manages the selection
    // dialog, remaps the dialog to the new evtype and installs the ok callback.
    // Setup other callbacks prior to this call
    //
    void Show( ev_type which_evtype, XtCallbackProc ok_callback = NULL, 
               const char *list_name = NULL, const char *seed = NULL );

    //
    // Return the designated child widget
    // 
    // Possible values for which:
    // XmDIALOG_APPLY_BUTTON
    // XmDIALOG_CANCEL_BUTTON
    // XmDIALOG_DEFAULT_BUTTON
    // XmDIALOG_HELP_BUTTON
    // XmDIALOG_LIST
    // XmDIALOG_LIST_LABEL
    // XmDIALOG_OK_BUTTON
    // XmDIALOG_SELECTION_LABEL
    // XmDIALOG_SEPARATOR
    // XmDIALOG_TEXT
    // XmDIALOG_WORK_AREA
    //
    Widget GetSelectionBoxChild( unsigned char which );

    //
    // set the appropriate string based upon the target
    //
    // Possible values for which:
    // XmNlistLabelString      -  dialog's list label
    // XmNtitle                -  dialog's title
    // XmNselectionLabelString -  dialog's selection string
    // XmNlabelString          -
    //
    void SetString( char* which, const char* string );
    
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
    // set the selection policy. your ok/apply/cancel button callbacks
    // must be able to properly handle the associated selection policy
    //
    // Possible values:
    // XmSINGLE_SELECT            - User can select one item at a time
    // XmMULTIPLE_SELECT          - User can select more than one at a time
    // XmEXTENDED_SELECT          - User can select multiple items at once and 
    //                              drag the cursor to select groups of items
    // SmBROWSE_SELECT  (default) - User can select one item at a time and drag 
    //                              the cursor to change selections
    //
    void SetSelectionPolicy( unsigned char policy );

    //
    // Either show or hide the selected child widget
    // 
    // Possible values for which:
    // XmDIALOG_APPLY_BUTTON
    // XmDIALOG_CANCEL_BUTTON
    // XmDIALOG_DEFAULT_BUTTON
    // XmDIALOG_HELP_BUTTON
    // XmDIALOG_LIST
    // XmDIALOG_LIST_LABEL
    // XmDIALOG_OK_BUTTON
    // XmDIALOG_SELECTION_LABEL
    // XmDIALOG_SEPARATOR
    // XmDIALOG_TEXT
    // XmDIALOG_WORK_AREA
    //
    void ViewChild( unsigned char which, Boolean view );
    
    //
    // default search function. Used to locate the position of a string in the
    // char_list_xt contents. Note that this is a linear search. If you need
    // better performance, you will need to write your own.
    // Returns -1 if not found or cannot search because of NULL pointers
    //
    virtual int FindIt( const char *search_string );

    // 
    // unmanage the dialog, but don't destroy
    // SPR 95700 2/3/2004 MEM
    virtual void Hide(); 

    //
    // returns the cached string array
    // 
    virtual char_list_xt* GetCachedArray() { return m_list;}
    // list now belongs to finder -- don't destroy it
    virtual void SetCachedArray(char_list_xt* new_list, Boolean suppressRedraw = False);

    Widget GetDialog() { return m_dialog;}

    // 
    // finds the string in the cached list 
    // 
    virtual void SelectInList( const char * seed );

    virtual void * GetApplicationData() {return _application_data;}
    virtual void SetApplicationData(void * value) {_application_data = value;}
};

extern void BuildPrivacyObjectList(Widget& object_names, ev_type type, std::vector<BaseSymbol*> *objVec = nullptr);
;
extern std::string GetPrivacyItemName(XmString& item);

#endif
