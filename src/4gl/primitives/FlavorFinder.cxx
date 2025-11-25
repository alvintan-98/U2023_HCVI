////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX CORPORATION 2001
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jonathan H Jones (jhj)
// Module:      FlavorFinder.cxx
// Created:     Jan 28, 2002
//
// Description: Class for method Flavor Finder dialog.
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              01/28/03       Initial implementation by jhj
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <unistd.h>
#include <alloca.h>
#include <Xm/MessageB.h>
#include <Xm/Form.h>
#include <Xm/RowColumn.h>
#include <Xm/Label.h>
#include <Xm/ToggleB.h>
#include <Xm/TextF.h>
#include <Xm/ComboBox.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#ifndef _motif_common_hxx_
#include <motif_common.hxx>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <Xm/Xm.h>
#endif

#include <ev_motif_common.hxx>
#include <FlavorFinder.hxx>
#include <mtplib/mtp_client.hxx>
#include <include/ltx_names.h>
 
// CONSTANT DECLARATION ********************************************************

// MACRO DECLARATION ***********************************************************

// CLASS IMPLEMENTATION ********************************************************

static const ev_type Objects[] =
{
    EV_LEVELS,
    EV_MICRO_FLOW,
    EV_ETEST,
    EV_CTEST

};

static const char* ObjectNames[] =
{
    ev_GetTypeStr(Objects[0]),
    ev_GetTypeStr(Objects[1]),
    "Test",
    "C++Test",
    "ConcurrentTest"
};

static const ev_type ObjectMap[] =
{
    EV_MID_TEST_METHOD,
    EV_MID_TEST_METHOD,
    EV_MID_TEST_METHOD,
    EV_MID_TEST_METHOD,
    EV_MID_TEST_METHOD
};

///////////////////////////////////////////////////////////////////////////////
//
// CONSTRUCTORS
//
///////////////////////////////////////////////////////////////////////////////

FlavorFinder::FlavorFinder (ev_type parent_obj, Widget parent, XtCallbackProc found_cb)
  : parentType (parent_obj),
    midType (EV_NOTHING), 
    appData(NULL) // encapsulate application data 95700 5-07-2005 MEM
{
    Cardinal ac;
    Arg args[20];

    Widget flavorForm, itemLabel;

    ac = 0;
    XtSetArg (args[ac], XmNdialogStyle, XmDIALOG_FULL_APPLICATION_MODAL); ac++;
    flavorDialog = XmCreateMessageDialog(parent, (String)"flavorDialog", args, ac);
    XtUnmanageChild (XmMessageBoxGetChild(flavorDialog, XmDIALOG_SYMBOL_LABEL));
    XtUnmanageChild (XmMessageBoxGetChild(flavorDialog, XmDIALOG_MESSAGE_LABEL));
    XtUnmanageChild (XmMessageBoxGetChild(flavorDialog, XmDIALOG_HELP_BUTTON));
    if (found_cb) XtAddCallback (flavorDialog, XmNokCallback, found_cb, (XtPointer)this);

    flavorForm = XtVaCreateManagedWidget("flavorForm", xmFormWidgetClass, flavorDialog, NULL);
    Init (flavorForm);
    updateProc = UpdateItems;

    itemText = XtVaCreateManagedWidget ("itemText", xmTextFieldWidgetClass, flavorForm,
                                        XmNbottomAttachment, XmATTACH_FORM,
                                        XmNbottomOffset, 0,
                                        XmNleftAttachment, XmATTACH_FORM,
                                        XmNleftOffset, 0,
                                        XmNrightAttachment, XmATTACH_FORM,
                                        XmNrightOffset, 0,
                                        NULL);
    itemLabel = XtVaCreateManagedWidget ("itemLabel", xmLabelWidgetClass, flavorForm,
                                         XmNbottomAttachment, XmATTACH_WIDGET,
                                         XmNbottomOffset, 0,
                                         XmNbottomWidget, itemText,
                                         XmNleftAttachment, XmATTACH_FORM,
                                         XmNleftOffset, 0,
                                         NULL);
    XtAddCallback (itemText, XmNfocusCallback, (XtCallbackProc)SelectCallback, this);
    XtAddCallback (itemText, XmNlosingFocusCallback, (XtCallbackProc)SelectCallback, this);
    XtAddCallback (itemText, XmNvalueChangedCallback, (XtCallbackProc)SelectCallback, this);

    XtVaSetValues (XtParent(flavorList),
                   XmNbottomAttachment, XmATTACH_WIDGET,
                   XmNbottomOffset, 5,
                   XmNbottomWidget, itemLabel,
                   XmNrightAttachment, XmATTACH_NONE,
                   NULL);

    XtVaCreateManagedWidget ("itemListLabel", xmLabelWidgetClass, flavorForm,
                             XmNleftAttachment, XmATTACH_WIDGET,
                             XmNleftOffset, 5,
                             XmNleftWidget, flavorList,
                             XmNbottomAttachment, XmATTACH_WIDGET,
                             XmNbottomOffset, 0,
                             XmNbottomWidget, flavorList,
                             NULL);
    ac = 0;
    XtSetArg (args[ac], XmNlistSizePolicy, XmRESIZE_IF_POSSIBLE); ac++;
    XtSetArg (args[ac], XmNvisibleItemCount, 15); ac++;
    XtSetArg (args[ac], XmNbottomAttachment, XmATTACH_OPPOSITE_WIDGET); ac++;
    XtSetArg (args[ac], XmNbottomOffset, 0); ac++;
    XtSetArg (args[ac], XmNbottomWidget, flavorList); ac++;
    XtSetArg (args[ac], XmNleftAttachment, XmATTACH_WIDGET); ac++;
    XtSetArg (args[ac], XmNleftOffset, 5); ac++;
    XtSetArg (args[ac], XmNleftWidget, flavorList); ac++;
    XtSetArg (args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg (args[ac], XmNrightOffset, 0); ac++;
    XtSetArg (args[ac], XmNtopAttachment, XmATTACH_OPPOSITE_WIDGET); ac++;
    XtSetArg (args[ac], XmNtopOffset, 0); ac++;
    XtSetArg (args[ac], XmNtopWidget, flavorList); ac++;
    itemList = XmCreateScrolledList (flavorForm, (String)"itemList", args, ac);
    XtAddCallback (itemList, XmNdefaultActionCallback, (XtCallbackProc)SelectCallback, this);
    XtAddCallback (itemList, XmNbrowseSelectionCallback, (XtCallbackProc)SelectCallback, this);
    XtManageChild (itemList);
}

FlavorFinder::FlavorFinder (Widget parent_form, UpdateProc itemsProc)
  : parentType (EV_FLOWNODE),
    midType (EV_MID_TEST_METHOD)
{
    flavorDialog = XtVaCreateWidget ("flavorDialog", xmFormWidgetClass, parent_form,
                                     XmNleftAttachment, XmATTACH_FORM,
                                     XmNleftOffset, 0,
                                     XmNrightAttachment, XmATTACH_FORM,
                                     XmNrightOffset, 0,
                                     XmNtopAttachment, XmATTACH_FORM,
                                     XmNtopOffset, 0,
                                     XmNbottomAttachment, XmATTACH_FORM,
                                     XmNbottomOffset, 0,
                                     NULL);
    Init (flavorDialog);
    updateProc = itemsProc;
    itemText = NULL;
    itemList = NULL;

    Widget *buttons;
    XtVaGetValues (flavorRadio, XmNchildren, &buttons, NULL);
    XtManageChild (buttons[OBJECTS]);
}

void
FlavorFinder::Init (Widget flavorForm)
{
    Cardinal ac;
    Arg args[20];

    Widget flavorListLabel, toggle;

    flavorRadio = XtVaCreateManagedWidget ("flavorRadio", xmRowColumnWidgetClass, flavorForm,
                                           XmNmarginHeight, 0, XmNmarginWidth, 0,
                                           XmNspacing, 5,
                                           XmNorientation, XmHORIZONTAL,
                                           XmNpacking, XmPACK_TIGHT,
                                           XmNradioBehavior, True,
                                           XmNleftAttachment, XmATTACH_FORM,
                                           XmNleftOffset, 0,
                                           XmNrightAttachment, XmATTACH_FORM,
                                           XmNrightOffset, 0,
                                           XmNtopAttachment, XmATTACH_FORM,
                                           XmNtopOffset, 0,
                                           NULL);
    XtAddCallback (flavorRadio, XmNentryCallback, (XtCallbackProc)UpdateCallback, this);

    // the order of the enum determines the order of the buttons
    for (int mt=(int)FIRST_TYPE; mt < (int)LAST_TYPE; mt++)
    {
        switch ((MethodType)mt)
        {

          case CXX_METHOD :
            toggle = XtVaCreateWidget ("flavorCxx", xmToggleButtonWidgetClass, flavorRadio, NULL);
            if (parentType != EV_ETEST || EVO_ETest::AllowCxxMethods()) XtManageChild (toggle);
            break;


          case BUILT_IN :
            toggle = XtVaCreateWidget ("flavorBuiltin", xmToggleButtonWidgetClass, flavorRadio, NULL);
            if (parentType == EV_MICRO_FLOW) XtManageChild (toggle);
            break;

          case OBJECTS :
            toggle = XtVaCreateWidget ("flavorObject", xmToggleButtonWidgetClass, flavorRadio, NULL);
            if (parentType == EV_MICRO_FLOW) XtManageChild (toggle);
            break;
        }
    }

    filter = XtVaCreateManagedWidget ("filter", xmComboBoxWidgetClass, flavorForm,
                                      XmNcomboBoxType, XmDROP_DOWN_COMBO_BOX,
                                      XmNpositionMode, XmONE_BASED,
                                      XmNleftAttachment, XmATTACH_FORM,
                                      XmNleftOffset, 0,
                                      XmNrightAttachment, XmATTACH_FORM,
                                      XmNrightOffset, 0,
                                      XmNtopAttachment, XmATTACH_WIDGET,
                                      XmNtopOffset, 5,
                                      XmNtopWidget, flavorRadio,
                                      NULL);
    XtAddCallback (filter, XmNselectionCallback, (XtCallbackProc)UpdateCallback, this);

    flavorListLabel = XtVaCreateManagedWidget ("flavorListLabel", xmLabelWidgetClass, flavorForm,
                                               XmNleftAttachment, XmATTACH_FORM,
                                               XmNleftOffset, 0,
                                               XmNtopAttachment, XmATTACH_WIDGET,
                                               XmNtopOffset, 5,
                                               XmNtopWidget, filter,
                                               NULL);
    ac = 0;
    XtSetArg (args[ac], XmNvisibleItemCount, 15); ac++;
    XtSetArg (args[ac], XmNlistSizePolicy, XmVARIABLE); ac++;
    XtSetArg (args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    XtSetArg (args[ac], XmNbottomOffset, 0); ac++;
    XtSetArg (args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg (args[ac], XmNleftOffset, 0); ac++;
    XtSetArg (args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg (args[ac], XmNrightOffset, 0); ac++;
    XtSetArg (args[ac], XmNtopAttachment, XmATTACH_WIDGET); ac++;
    XtSetArg (args[ac], XmNtopOffset, 0); ac++;
    XtSetArg (args[ac], XmNtopWidget, flavorListLabel); ac++;
    flavorList = XmCreateScrolledList (flavorForm, (String)"flavorList", args, ac);
    XtAddCallback (flavorList, XmNdefaultActionCallback, (XtCallbackProc)UpdateCallback, this);
    XtManageChild (flavorList);

    const char *ffDirDef = getenv("CTM_PATH_DEFAULT");
    if (ffDirDef == NULL || *ffDirDef == '\0') ffDirDef = FF_DIR_DEFAULT;
    // 102076 08-10-2005 MEM removed b/c it's not used and Purify squawks as coded
    //   const char *myDefaultCtm = ffDirDef;
    
    if (strcmp(ffDirDef, FF_DIR_LOADED) != 0)
    {
        struct stat stat_buf;
        if (stat(ffDirDef, &stat_buf) != 0)
	{
	 if(ffDirDef) delete[] ffDirDef; 
	 ffDirDef = FF_DIR_LOADED;
	}
    }

    // 102076 07-15-2005 MEM
    lastDir = ffDirDef;
    lastDirDef = ffDirDef;
    lastModule = FF_MODULE_DEFAULT;
    lastFlavor = (parentType == EV_CONNECTION_SETUP) ? "" : FF_FLAVOR_DEFAULT;
    lastObject = (midType == EV_MID_TEST_METHOD) ? ObjectNames[2] : ObjectNames[0];
    lastBuiltIn = "Supported";

    // 102076 08-10-2005 MEM removed b/c it's not used and Purify squawks as coded
   //  if(myDefaultCtm)
        // delete myDefaultCtm;
}

///////////////////////////////////////////////////////////////////////////////
//
// DESTRUCTOR
//
///////////////////////////////////////////////////////////////////////////////

FlavorFinder::~FlavorFinder()
{
    XtDestroyWidget (flavorDialog);
}

///////////////////////////////////////////////////////////////////////////////
//
// PUBLIC METHODS
//
///////////////////////////////////////////////////////////////////////////////

void
FlavorFinder::Manage (MethodType mt, Boolean exclusive)
{
    Widget *buttons;
    int num;

    if (!XtIsShell(XtParent(flavorDialog))) return; // not a dialog

    XtVaGetValues (flavorRadio, XmNchildren, &buttons, XmNnumChildren, &num, NULL);
    if (mt == LAST_TYPE) mt = GetType();
    if (mt == LAST_TYPE)
    {
        mt = CXX_METHOD;
    }

    for (int ii=0; ii < num; ii++)
        XtSetSensitive (buttons[ii], (ii == (int)mt) || !exclusive);

    midType = EV_MID_TEST_METHOD;

    XtVaSetValues (flavorDialog, XmNdefaultButtonType, XmDIALOG_NONE, NULL);
    EVM_set_radio (flavorRadio, mt);
    Update();
    UnisonRaiseDialog (XtDisplay(flavorDialog), XtWindow(XtParent(flavorDialog))); // 140398 replace XMapRaised
}

void
FlavorFinder::Update()
{
    XtRealizeWidget (flavorDialog); // hack to work around combo box behavior
    XtCallCallbacks (flavorRadio, XmNentryCallback, NULL);
    XtManageChild (flavorDialog);
}

FlavorFinder::MethodType
FlavorFinder::GetType() const
{
    int result = EVM_get_radio(flavorRadio);
    return (result >= 0) ? (MethodType)result : LAST_TYPE;
}
const char*
FlavorFinder::GetSelection (const char *text) const
{
    // 102076 07-15-2005 MEM
    EV_String buf = "";

    if (text)
    {
        buf = text;
    }
    else if (itemText)
    {
        char *item = XmTextFieldGetString(itemText);
        buf = item;// 102076 08-11-2005 MEM
        XtFree(item);
    }

    return EV_Buffer::Submit(buf.getSafeString());  // don't you dare delete this returned value
}

///////////////////////////////////////////////////////////////////////////////
//
// PRIVATE METHODS
//
///////////////////////////////////////////////////////////////////////////////

void
FlavorFinder::UpdateCallback (Widget w, FlavorFinder *ff, XmAnyCallbackStruct* acs)
{
    XmListCallbackStruct *lcs = (XmListCallbackStruct *)acs;
    XmComboBoxCallbackStruct *cbs = (XmComboBoxCallbackStruct *)acs;

    if (acs)
    {
        if (w == ff->flavorRadio)
        {
            XmRowColumnCallbackStruct *rcs = (XmRowColumnCallbackStruct *)acs;
            XmToggleButtonCallbackStruct *tbs = (XmToggleButtonCallbackStruct *)rcs->callbackstruct;

            if (rcs->widget && !tbs->set) return; // called because a button was unset
        }
        else if (w == ff->filter)
        {
            if (cbs->event == NULL || cbs->event->type == FocusOut) return;
        }
    }

    int num, ii, index;
    char_list_xt *flavors = NULL, *items = NULL;
    FILE *cptr;
    ev_type obj_type;
    XmString xmstr;

    SOCK_IPC *server;

    // 102076 07-15-2005 MEM
    char * flavor_char_ptr = NULL;

    if (w == ff->filter)
        XmStringGetLtoR (cbs->item_or_text, XmFONTLIST_DEFAULT_TAG, &flavor_char_ptr);
    else if (w == ff->flavorList)
        XmStringGetLtoR (lcs->item, XmFONTLIST_DEFAULT_TAG, &flavor_char_ptr);


    // based on the radio button setting, do what's right for the current
    // flavor...
    switch (EVM_get_radio(ff->flavorRadio))
    {
      case CXX_METHOD :
        if (w == ff->filter)
            ff->lastFlavor = flavor_char_ptr;// 102076 07-15-2005 MEM
        else if (w == ff->flavorList)
        {
            // 102076 07-15-2005 MEM - begin
            if (strcmp(EV_NS(flavor_char_ptr), FF_FLAVOR_UP) == 0)
            {
                //ptr = strrchr (ff->lastFlavor.getSafeString(), ':');
                // locate the_chr within the string starting at the_start.  If the_reverse
                // is non-zero, will locate from the back of the string, and the_start is
                // the position counting from the end of string.
                int colon_idx = ff->lastFlavor.locate( ':', 0, 1 );

                if (colon_idx >= 0) ff->lastFlavor.truncate(colon_idx);
                else     ff->lastFlavor = "";
            }
            else
            {
                if (!ff->lastFlavor.isEmpty()) ff->lastFlavor += ":";
                ff->lastFlavor += flavor_char_ptr;
            }
        }

        ff->UpdateFilter (ff->lastFlavor.getSafeString());
        // 102076 07-15-2005 MEM -end
        {
            SharedMemory::lock shmLock;
            flavors = new char_list_xt (0, OBJECT_NAME_LENGTH);
            num = TR_GetNumOfNames (ff->midType, NULL, ff->lastFlavor);
            if (num > 0)
            {
                items = new char_list_xt (0, OBJECT_NAME_LENGTH);
                EVO_BaseMid **mids = (EVO_BaseMid **)alloca(sizeof(EVO_BaseMid *)*num);
                EV_GetObjectPtrList ((BaseSymbol **)mids, num, ff->midType, NULL, FALSE, ff->lastFlavor);
                int flavor_len = ff->lastFlavor.length();
                for (ii=0; ii < num; ii++)
                {
                    EVO_BaseMid *mid = mids[ii];
                    boolean add_mid = FALSE;
                        // we are a C++ method
                        switch (ff->parentType)
                        {
                          case EV_ETEST :
                            add_mid = EVO_ETest::AllowCxxMethods ((EVO_TMMid *)mid); // this upcast is safe
                            break;
                          case EV_CONNECTION_SETUP :
                            add_mid = (mid->GetNumOfArgs() == 1 && 
                                       mid->IsStatusSet(0, EVM_IS_EXPR) &&  // MEM 2009-03-29 123067
                                       mid->GetArgType(0) == EXPR_PIN);     // GetArgType only works w/ expr
                            break;
                          default :
                            // no restrictions otherwise
                            add_mid = TRUE;
                        }
                    if (add_mid)
                    {
                        char *ptr = (char *)mid->GetFlavorFilter();
                        if (ptr && *ptr)
                        {
                            const char *return_ptr = NULL;
                            // 102076 07-15-2005 MEM -begin
                            // allocate a temp buffer for the string match to copy into
                            int dyn_len = strlen(ptr)+1;// add one for the null term
                            char *dyn_buf = new char[dyn_len+10];
                            memset(dyn_buf, 0, dyn_len+10);                                
                            char* l = NULL;
                            do
                            {
                                EV_String buf;

                                // first time through, ev_FlavorStringMatch copies ptr into dyn_buf
                                return_ptr = ev_FlavorStringMatch (ptr, 
                                                                   ff->lastFlavor.getSafeString(), 
                                                                   dyn_buf, dyn_len, l);

                                // copy into the more perm. EV_String buf
                                buf = dyn_buf;
                                if (return_ptr)
                                {
                                    EV_String filter = return_ptr+flavor_len;
                                    if (filter[0] == ':') filter.removeHead(1);

                                    // locate the_chr within the string starting at the_start.  
                                    int colon_idx = filter.locate(':');

                                    if (colon_idx >= 0) filter.truncate(colon_idx);

                                    if (!filter.isEmpty())
                                    {
                                        int count = flavors->list_length();
                                        boolean found = FALSE;
                                        for (index=0; (index < count) && !found; index++)
                                            found = (filter.compare(flavors->get_entry(index)) == 0); // 106312
                                        if (!found) flavors->set_entry (count, (char*)filter.getSafeString());
                                    }
                                }
                            }
                            while (return_ptr);
                            if (dyn_buf) delete [] dyn_buf;
                            dyn_buf = NULL;

                        }
                        items->set_entry (items->list_length(), mid->GetName());
                        // 102076 07-15-2005 MEM -end
                    }
                }
                items->sort_list();
            }
            if (!ff->lastFlavor.isEmpty()) flavors->set_entry (flavors->list_length(), 
                                                               FF_FLAVOR_UP);
            flavors->sort_list();
        }
        break;

      case OBJECTS :
        if (w == ff->filter || w == ff->flavorList)
            ff->lastObject = flavor_char_ptr;
        // 102076 07-15-2005 MEM
        ff->UpdateFilter (ff->lastObject.getSafeString());

        num = sizeof(Objects)/sizeof(Objects[0]);
        flavors = new char_list_xt (0, OBJECT_NAME_LENGTH);
        index = -1;
        for (ii=0; ii < num; ii++)
        {
            if (ObjectMap[ii] == ff->midType)
            {
                char *ptr = (char *)ObjectNames[ii];
                flavors->set_entry(flavors->list_length(), ptr);
                if (ff->lastObject.compare(ptr) == 0) index = ii;
            }
        }
        if (index >= 0)
        {
            SharedMemory::lock shmLock;
            obj_type = Objects[index];
            num = TR_GetNumOfNames (obj_type);
            if (num > 0)
            {
                items = new char_list_xt (num, OBJECT_NAME_LENGTH);
                TR_GetNameList (items->get_list(), num, OBJECT_NAME_LENGTH, obj_type);
            }
        }
        break;

      case BUILT_IN :

	 if( w == ff->filter || w == ff->flavorList )
	    ff->lastBuiltIn = flavor_char_ptr;
	 if( ff->lastBuiltIn.isEmpty() )
	    ff->lastBuiltIn = "Supported";

     // 102076 07-15-2005 MEM
	 ff->UpdateFilter(ff->lastBuiltIn.getSafeString() );

	 flavors = new char_list_xt ( 0, OBJECT_NAME_LENGTH );
	 flavors->set_entry( flavors->list_length(), "Supported" );
	 flavors->set_entry( flavors->list_length(), "Obsolete" );
	 if( ff->lastBuiltIn.compare( "Obsolete") == 0 ) index = 2;
	 else index = 1;

        items = new char_list_xt (0, OBJECT_NAME_LENGTH);
        items->sort_list();
        break;
    }

    xmstr = XmStringCreateLocalized ((char *)" ");

    XmListDeleteAllItems (ff->flavorList);
    XmListAddItem (ff->flavorList, xmstr, 0); // hack to work around XmLists
    XmListDeleteItem (ff->flavorList, xmstr); // not resizing when empty
    if (flavors)
    {
        XmListAddItemsUnselected (ff->flavorList, flavors->create_string_table(), flavors->list_length(), 0);
        delete flavors;
    }
        
    Dimension width;
    XtVaGetValues (ff->flavorList, XmNwidth, &width, NULL);
    if (width < FF_MIN_FLAVOR_WIDTH)
        XtVaSetValues (ff->flavorList, XmNwidth, FF_MIN_FLAVOR_WIDTH, NULL);

    ff->updateProc (ff, items);
    if (items) delete items;

    XmStringFree (xmstr);
    // 102076 07-15-2005 MEM
    if (flavor_char_ptr) XtFree(flavor_char_ptr);
}

void
FlavorFinder::SelectCallback (Widget, FlavorFinder *ff, XmListCallbackStruct* cbs)
{
    char *item;

    switch (cbs->reason)
    {
      case XmCR_BROWSE_SELECT :
        XmStringGetLtoR (cbs->item, XmFONTLIST_DEFAULT_TAG, &item);
        XmTextFieldSetString (ff->itemText, (char *)ff->GetSelection(item));
        XmTextFieldSetInsertionPosition (ff->itemText, XmTextFieldGetLastPosition(ff->itemText));
        XtFree (item);
        break;

      case XmCR_FOCUS :
        item = XmTextFieldGetString (ff->itemText);
        if (item && *item)
            XtVaSetValues (ff->flavorDialog, XmNdefaultButtonType, XmDIALOG_OK_BUTTON, NULL);
        if (item) XtFree(item);
        break;

      case XmCR_LOSING_FOCUS :
        XtVaSetValues (ff->flavorDialog, XmNdefaultButtonType, XmDIALOG_NONE, NULL);
        break;

      case XmCR_VALUE_CHANGED :
        item = XmTextFieldGetString (ff->itemText);
        if (item && *item)
            XtVaSetValues (ff->flavorDialog, XmNdefaultButtonType, XmDIALOG_OK_BUTTON, NULL);
        else
            XtVaSetValues (ff->flavorDialog, XmNdefaultButtonType, XmDIALOG_NONE, NULL);
        if (item) XtFree(item);
        break;

      default :
        XtUnmanageChild (ff->flavorDialog);
        XtCallCallbacks (ff->flavorDialog, XmNokCallback, NULL);
    }
}

void
FlavorFinder::UpdateItems (FlavorFinder *ff, char_list_xt *items)
{
    XmString xmstr = XmStringCreateLocalized ((char *)" ");
    XmListDeleteAllItems (ff->itemList);
    XmListAddItem (ff->itemList, xmstr, 0); // hack to work around XmLists
    XmListDeleteItem (ff->itemList, xmstr); // not resizing when empty
    XmStringFree (xmstr);

    if (items)
        XmListAddItemsUnselected (ff->itemList, items->create_string_table(), items->list_length(), 0);

    XmTextFieldSetString (ff->itemText, (char *)"");
}

void
FlavorFinder::UpdateFilter (const char *filter_text, const char *drop_down_filters)
{
    char_list_xt *filters;
    char *ptr = NULL;
    Boolean sensitive = True;
    Widget list, text;

    filters = new char_list_xt (0, PATH_MAX);
    if (drop_down_filters && *drop_down_filters)
    {
        // 102076 07-15-2005 MEM
        int dyn_len = strlen(drop_down_filters);
        char *dyn_buf = new char[dyn_len+10];
        memset(dyn_buf, 0, dyn_len+10);                                
        strcpy(dyn_buf,drop_down_filters);
        char* l;
        ptr = strtok_r (dyn_buf, ":", &l);
        while (ptr)
        {
            if ((strcmp(ptr, EVX_PATH_TERM) != 0) && (strstr(ptr, "/obsolete") == NULL))
	        filters->set_entry (filters->list_length(), ptr);
            ptr = strtok_r (NULL, ":", &l);
        }
        delete [] dyn_buf;
        dyn_buf = NULL;
    }
    else
    {
        filters->set_entry (filters->list_length(), " "); // hack to work around combo box behavior
        sensitive = False;
    }

    XtUnmanageChild (filter); // hack to work around combo box behavior
    XtVaSetValues (filter,
                   XmNitems, filters->create_string_table(),
                   XmNitemCount, filters->list_length(),
                   XmNvisibleItemCount, filters->list_length(),
                   NULL);
    delete filters;

    XtVaGetValues (filter, XmNlist, &list, XmNtextField, &text, NULL);
    XmTextFieldSetString (text, (char*)filter_text);
    XmTextFieldSetInsertionPosition (text, XmTextFieldGetLastPosition(text));
    XmListDeselectAllItems (list);
    XtSetSensitive (XtParent(list), sensitive);
    XmComboBoxUpdate (filter);
    XtManageChild (filter); // hack to work around combo box behavior
}
