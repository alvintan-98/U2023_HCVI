////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX CORPORATION 2001
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jonathan H Jones (jhj)
// Module:      ProgramValidate.cxx
// Created:     Dec 20, 2002
//
// Description: Class for the Program Validate dialog, used in multiple tools.
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              12/20/02       Initial implementation by jhj
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <unistd.h>
#include <Xm/Xm.h>
#include <Xm/DialogS.h>
#include <Xm/MessageB.h>
#include <Xm/RowColumn.h>
#include <Xm/PushB.h>
#include <Xm/ToggleB.h>
#include <Xm/Label.h>
#include <Xm/Separator.h>
// IMPORT -- LOCAL LIBRARIES ***************************************************
#ifndef _motif_common_hxx_
#include <motif_common.hxx>
#endif

#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <ProgramValidate.hxx>
#include <TestProg.hxx>

// CONSTANT DECLARATION ********************************************************

// MACRO DECLARATION ***********************************************************

// CLASS IMPLEMENTATION ********************************************************

///////////////////////////////////////////////////////////////////////////////
//
// CONSTRUCTORS
//
///////////////////////////////////////////////////////////////////////////////

ProgramValidate::ProgramValidate (Widget parent)
  : validateObj (NULL),
    transObj (NULL)
{
    Cardinal ac;
    Arg args[10];
    Widget validateColumn, validateSelectColumn, headerRadio, errorRadio/*, tmp*/;
    //Widget separator1, separator2; // 109553 09-19-2006 MEM

    ac = 0;
    XtSetArg (args[ac], XmNautoUnmanage, False); ac++;
    XtSetArg (args[ac], XmNdefaultButtonType, XmDIALOG_CANCEL_BUTTON); ac++;

    // XmCreateTemplateDialog is a convenience creation function that  creates
    // a DialogShell and an unmanaged MessageBox child of the DialogShell. The
    // MessageBox widget?s XmNdialogType resource is set to XmDIALOG_TEMPLATE.
    // By  default,  the  TemplateDialog  widget  contains  only the separator
    // child.
    validateDialog = XmCreateTemplateDialog(parent, (String)"validateDialog", args, ac);

    XtAddCallback (validateDialog, XmNokCallback,
                   (XtCallbackProc)Callback, (XtPointer)this);
    XtAddCallback (validateDialog, XmNcancelCallback,
                   (XtCallbackProc)Callback, (XtPointer)this);

    // validateColumn is the dialog's main child. Usually we use a form, but this was designed with
    // the row column
    validateColumn = XtVaCreateManagedWidget ("validateColumn", xmRowColumnWidgetClass, validateDialog,
                                              XmNspacing, 20,
                                              XmNmarginHeight, 0,
                                              XmNmarginWidth, 0,
                                              NULL);
    // 109553 09-19-2006 MEM
    adapterBoardButton = XtVaCreateManagedWidget ("adapterBoardButton", xmToggleButtonWidgetClass, validateColumn, NULL);
    /*separator1 =*/ XtVaCreateManagedWidget( "separator1", xmSeparatorWidgetClass,validateColumn, XmNheight, 2, NULL);

    validateSelectColumn = XtVaCreateManagedWidget ("validateSelectColumn", xmRowColumnWidgetClass, validateColumn,
                                                    XmNnumColumns, 2,
                                                    XmNpacking, XmPACK_COLUMN,
                                                    XmNspacing, 5,
                                                    XmNmarginHeight, 0,
                                                    XmNmarginWidth, 0,
                                                    NULL);

    timingButton     = XtVaCreateManagedWidget ("timingButton", xmToggleButtonWidgetClass, validateSelectColumn, NULL);
    levelsButton     = XtVaCreateManagedWidget ("levelsButton", xmToggleButtonWidgetClass, validateSelectColumn, NULL);
    expressionButton = XtVaCreateManagedWidget ("expressionButton", xmToggleButtonWidgetClass, validateSelectColumn, NULL);

    // SPR 157699
    //pintypeButton    = XtVaCreateManagedWidget ("pintypeButton", xmToggleButtonWidgetClass, validateSelectColumn, NULL);

    levelsdupButton  = XtVaCreateManagedWidget ("levelsdupButton", xmToggleButtonWidgetClass, validateSelectColumn, NULL);
    wavedupButton    = XtVaCreateManagedWidget ("wavedupButton", xmToggleButtonWidgetClass, validateSelectColumn, NULL);

    // 109553 09-19-2006 MEM
    /*separator2 =*/ XtVaCreateManagedWidget( "separator2", xmSeparatorWidgetClass,validateColumn, XmNheight, 2, NULL);

    headerRadio = XtVaCreateManagedWidget ("headerRadio", xmRowColumnWidgetClass, validateColumn,
                                           XmNradioBehavior, True,
                                           XmNpacking, XmPACK_TIGHT,
                                           XmNspacing, 10,
                                           XmNisHomogeneous, False,
                                           XmNmarginHeight, 0,
                                           XmNmarginWidth, 0,
                                           XmNorientation, XmHORIZONTAL,
                                           XmNadjustMargin, False,
                                           NULL);

    /*tmp =*/ XtVaCreateManagedWidget ("headerLabel", xmLabelWidgetClass, headerRadio, NULL);
    /*tmp =*/ XtVaCreateManagedWidget ("headerOffButton", xmToggleButtonWidgetClass, headerRadio,
                                   XmNset, True, NULL);
    headerOnButton    = XtVaCreateManagedWidget ("headerOnButton", xmToggleButtonWidgetClass, headerRadio, NULL);
    headerErrorButton = XtVaCreateManagedWidget ("headerErrorButton", xmToggleButtonWidgetClass, headerRadio, NULL);

  
    errorRadio = XtVaCreateManagedWidget ("errorRadio", xmRowColumnWidgetClass, validateColumn,
                                          XmNradioBehavior, True,
                                          XmNpacking, XmPACK_TIGHT,
                                          XmNspacing, 10,
                                          XmNisHomogeneous, False,
                                          XmNmarginHeight, 0,
                                          XmNmarginWidth, 0,
                                          XmNorientation, XmHORIZONTAL,
                                          XmNadjustMargin, False,
                                          NULL);

    /*tmp =*/ XtVaCreateManagedWidget ("errorLabel", xmLabelWidgetClass, errorRadio, NULL);
    /*tmp =*/ XtVaCreateManagedWidget ("errorContinueButton", xmToggleButtonWidgetClass, errorRadio,
                                   XmNset, True, NULL);
    errorAbortButton = XtVaCreateManagedWidget ("errorAbortButton", xmToggleButtonWidgetClass, errorRadio, NULL);
    
}

///////////////////////////////////////////////////////////////////////////////
//
// DESTRUCTOR
//
///////////////////////////////////////////////////////////////////////////////

ProgramValidate::~ProgramValidate()
{
    if (transObj)
    {
        SharedMemory::lock shmLock;
        delete transObj;
        transObj = NULL;
    }
    validateObj = NULL;
    XtDestroyWidget (validateDialog);
}

///////////////////////////////////////////////////////////////////////////////
//
// PUBLIC METHODS
//
///////////////////////////////////////////////////////////////////////////////

void
ProgramValidate::Manage()
{
    SetContext (validateObj);
    XtManageChild (validateDialog);
    UnisonRaiseDialog (XtDisplay(validateDialog), XtWindow(XtParent(validateDialog))); // 140398 XMapRaised replacement
}

void
ProgramValidate::AllowExecute (boolean allow)
{
    if(XtIsRealized(validateDialog))
       XtSetSensitive (XmMessageBoxGetChild(validateDialog, XmDIALOG_OK_BUTTON),
                       allow && (validateObj != NULL));
}

void
ProgramValidate::SetContext (BaseSymbol *validate_obj)
{
    const char *title = "Validate";

    if (validate_obj)
    {
        SharedMemory::lock shmLock;
        ev_type type = validate_obj->GetType();
        switch (type)
        {
          case EV_FLOWNODE : title = "Validate Test";    break;
          case EV_SUBFLOW :  title = "Validate SubFlow"; break;
          case EV_NEW_FLOW : title = "Validate Flow";    break;
          default :
            EV_ASSERT1 (FALSE,
                        "ProgramValidate::SetContext: cannot validate object type '%s'",
                        ev_GetTypeStr(type));
        }
    }
    else if (transObj)
    {
        SharedMemory::lock shmLock;
        delete transObj;
        transObj = NULL;
    }

    XtVaSetValues (XtParent(validateDialog), XmNtitle, title, NULL);

    validateObj = validate_obj;
    AllowExecute();
}

///////////////////////////////////////////////////////////////////////////////
//
// PRIVATE METHODS
//
///////////////////////////////////////////////////////////////////////////////

void
ProgramValidate::Callback (Widget w, ProgramValidate *pv, XmAnyCallbackStruct *acs)
{
    switch (acs->reason)
    {
      case XmCR_OK     : pv->Execute();       break;
      case XmCR_CANCEL : XtUnmanageChild (w); break;
    }
}

void
ProgramValidate::Execute()
{
    if (EV_CURTP->GetState() != EV_TP_READY) return;

    if (transObj) delete transObj;
    transObj = new(BASE_SHMINFO) ProgramValidateTransport(validateObj);

    int validate = EVC_NO_VALIDATION;
    if (XmToggleButtonGetState(timingButton))     validate |= EVC_TIMING_VALIDATE;
    if (XmToggleButtonGetState(levelsButton))     validate |= EVC_LEVELS_VALIDATE;
    if (XmToggleButtonGetState(expressionButton)) validate |= EVC_EXPRESSION_VALIDATE;

    // SPR 157699
    //if (XmToggleButtonGetState(pintypeButton))    validate |= EVC_PINTYPE_VALIDATE;

    if (XmToggleButtonGetState(levelsdupButton))  validate |= EVC_LEVELS_DUPLICATE;
    if (XmToggleButtonGetState(wavedupButton))    validate |= EVC_WAVEFORM_DUPLICATE;
    if (XmToggleButtonGetState(adapterBoardButton)) validate |= EVC_PKG_SAMEPIN_ASSIGN;


    transObj->validate = (EVC_ProgramValidation)validate;

    transObj->header_type = EVC_HEADER_OFF;
    if (XmToggleButtonGetState(headerOnButton))    transObj->header_type = EVC_HEADER_ON;
    if (XmToggleButtonGetState(headerErrorButton)) transObj->header_type = EVC_HEADER_ON_ERROR;

    transObj->abort_mode = EVC_CONTINUE_ON_ERROR;
    if (XmToggleButtonGetState(errorAbortButton)) transObj->abort_mode = EVC_ABORT_ON_ERROR;

    transObj->result = TRUE;
    transObj->abort = FALSE;

    AllowExecute (FALSE);
    XmUpdateDisplay (validateDialog);

    switch (validateObj->GetType())
    {
      case EV_FLOWNODE :
        ((EVO_FlowNode *)validateObj)->ProgramValidate (transObj);
        break;

      case EV_SUBFLOW :
        ((EVO_SubFlow *)validateObj)->ProgramValidate (transObj);
        break;

      case EV_NEW_FLOW :
        ((EVO_Flow *)validateObj)->ProgramValidate (transObj);
        break;
    }
}
