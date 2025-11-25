////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1993 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// pin finder only display pins from the active adapterboard, 71007 ( LTXun25388 )

#define LARGE_STRING 8192 // LTXun09096
#define NUM_MENUS 1 // LTXun11844
#define MENU_ONE 0 // LTXun11844
#define NUM_PIN_NAME_VARIANTS 3 // 115513 AE 120507

#include <stdlib.h>
#include <sstream>
/*
 * Required Motif Include Files
 */
#include <Xm/Xm.h>
#include <Xm/TextF.h>
#include <Xm/ArrowB.h>
#include <Xm/ScrollBar.h>
#include <Xm/Separator.h>
#include <Xm/CascadeB.h>
#include <Xm/PushB.h>
#include <Xm/Label.h>
#include <Xm/List.h>
#include <Xm/DrawingA.h>
#include <Xm/MainW.h>
#include <Xm/ScrolledW.h>
#include <Xm/Form.h>
#include <Xm/MessageB.h>
#include <Xm/FileSB.h>
#include <Xm/SelectioB.h>
#include <Xm/RowColumn.h>
#include <Xm/DialogS.h>
#include <Xm/MenuShell.h>
#include <Xm/Text.h>
#include "char_pointer.hxx"
#include "ev_motif_common.hxx"
#include "evm_multimenu.hxx" // LTXun11844
#include <Xm/ComboBox.h> // 8-1-03 VG
#ifndef DEVICE_HXX
#include <Device.hxx>
#endif

Widget enVision_pin_finder( Widget, Widget, Expr *, XtCallbackProc );
static Widget evm_create_enVision_pin_finder( Widget );
static void evm_pin_callback1(Widget, XtPointer, XtPointer call);
static void evm_initialize_pin_lists(Expr *);
static void evm_add_pin1(char *);
static void evm_delete_pin1(char *);
static void evm_highlight_pin1(char *, Widget, Boolean);
static void evm_toggle_pin(char *);
static void evm_set_pin_lists(Expr *);
static void evm_rename_list_item(char *);
static void evm_clear_pin_list();
static void evm__selectAll_pin_list();
static void evm_invert_pin_list();
static void evm_cycle_pin_name(char *, const char *); // 115513 AE 12-05-07
static Boolean evm_pin_is_prefixed(const char *); // 115513 AE 12-05-07
static void evm_pin_get_base_name(char *, const char *); // 115513 AE 12-05-07

static Widget find_pingroupSelectionBox1 = NULL;
static Widget pingroupScrolledWindow1 = NULL;
static Widget pingroupList1 = NULL;
static Widget pinsScrolledWindow1 = NULL;
static Widget pinsList1 = NULL;
static Widget find_pingroupDialog = NULL;
static Widget form = NULL;
static Widget pingroupLabel = NULL;
static Widget pinsLabel = NULL;
static Widget ABnameList = NULL; // 8-1-03 VG

static char_pointer *pin_info_ptr = NULL;
evm_multimenu *menu_pins = NULL; // LTXun11844
static Expr *private_ab_pins = NULL; // for changing adapterboards 8-4-03 VG



/// pseudo func to get around combo box limitations 7-22-02 VG
void ComboBoxDeleteAllItems( Widget combobox )
{
  if ( combobox )
    {
      XtVaSetValues( combobox, XmNitems, NULL, XmNitemCount, 0, NULL );
      XmComboBoxUpdate( combobox);
    }
}

/// pseudo func to get around combo box limitations 7-22-02 VG
/// fyi - caller must XmStringFree returned item
XmString ComboBoxGetSelectedItem( Widget combobox )
{
  if ( combobox )
    {
      Widget List = XtNameToWidget(combobox, "*List");
      if ( List )
	{
	  XmString *str_list = NULL;
	  int nsi = 0;
	  XtVaGetValues( List, XmNselectedItems, &str_list, XmNselectedItemCount, &nsi, NULL );
	  if ( nsi > 0 )
	    return XmStringCopy(str_list[0]);
	}
    }
  return NULL;
}

// select a new adapterboard to view pins from
// 8-4-03 VG
void ABnameListSelectionCB(Widget, XtPointer, XtPointer calldata)
{
  XmComboBoxCallbackStruct *acs = (XmComboBoxCallbackStruct *)calldata ;
  char_list_xt *Items = NULL;
  char *abname = NULL;
  int count=0;
  XmString Item = NULL;

  XmListDeleteAllItems ( pinsList1 );

  if ( XmStringGetLtoR ( acs->item_or_text, XmSTRING_DEFAULT_CHARSET, &abname )) // cvt to string
    {
      SharedMemory::lock shmLock;
      Loadboard *my_ab = ( Loadboard *) TR_FindSymbol ( abname, EV_LOADBOARD ); // cvt to enVision
      if ( my_ab ) // unpack adapterboard
	{
	  PackagePin *lp = NULL;
	  int nn=0, npins = my_ab->NumOfPins();
	  Items = new char_list_xt ( 1, 80 ); // create data container
 	  for (nn=0; nn<npins; nn++)
	    {
	      lp = my_ab->GetPin ( nn ); // get the pins
	      if ( lp )
		{
		  if ( lp->GetPinName() ) // add names if any
		    {
		      Items->set_entry ( count, (char*)lp->GetPinName() );
		      count++;
		    }
		}
	    }
	  Items->sort_list();
	  XmListAddItemsUnselected ( pinsList1, Items->create_string_table(), count, 0 ); // 115513 AE 12-07-07

	  delete Items;
	  Items = NULL;
	}
    }

  XmStringFree(Item);
  Item = NULL;
  // reset the expression clock
  if (private_ab_pins)
    evm_set_pin_lists( private_ab_pins );

}

//event handler for list widget's popup menu
void popup_callback (Widget, XtPointer, XEvent *event, Boolean * )
{
  if ( event->type == ButtonPress )
       if ( event->xbutton.button == 3 )
           menu_pins->popup_menu(MENU_ONE, (XButtonPressedEvent *) event);
}

// callback from popup menu object
void pins_popup_callback ( Widget, XtPointer entry_num,  XtPointer )
{
   int entry = reinterpret_cast<intptr_t>(entry_num); // which menu pushbutton was pressed
   switch ( entry )
   {
      case 2:
              evm__selectAll_pin_list();
              break; // select all the pins
      case 3:
              evm_invert_pin_list();
              break;  // Invert the pins.
      case 4:
              evm_clear_pin_list();
              break; // clear the pin list
      default: break;
   }
}
/************************************************************************
 *  function : enVision_pin_finder                                      *
 *  Purpose:   This function brings up a dialog box to allow for pin    *
 *             selection.  A list containing pins and a list containing *
 *             pin groups is displayed.  The user may then select items *
 *             from the list (selecting + and -), thus creating an      *
 *             expression.                                              *
 ************************************************************************/
Widget
enVision_pin_finder( Widget parent, Widget finder_dialog, Expr *pin_expr_ptr, XtCallbackProc usercallback )
{
    TR_DEBUG3 ( UI_SUPPORT, BIT_8, 0, "enVision_pin_finder(0x%X, 0x%X, 0x%X)",
              parent, finder_dialog, pin_expr_ptr );

    if (finder_dialog == NULL)
    {
        finder_dialog = evm_create_enVision_pin_finder( parent );
        XtUnmanageChild(XmSelectionBoxGetChild(finder_dialog, XmDIALOG_HELP_BUTTON));
        XtManageChild(XmSelectionBoxGetChild(finder_dialog, XmDIALOG_APPLY_BUTTON));
        XtAddCallback(finder_dialog, XmNokCallback, usercallback, NULL);
        XtAddCallback(finder_dialog, XmNcancelCallback, usercallback, NULL);
        XtAddCallback(finder_dialog, XmNapplyCallback, usercallback, NULL);

    }
    evm_initialize_pin_lists(pin_expr_ptr);
    XtManageChild(finder_dialog);

    return(finder_dialog);
}

/************************************************************************
 *  function : resize_handler                                           *
 *  Purpose:   This function provides the geometry management for the   *
 *             selection box. It causes the selection box's work area   *
 *             child to get new height value based upon the resize event*
 *  fixed "finder growth" LTXun25416 05-12-03                           *
 ************************************************************************/
static void
resize_handler ( Widget, XtPointer , XEvent *event)
{
    switch( event->type ) {
        case ConfigureNotify :
            {
                Dimension height = 0;
                if (form) {
                    XtVaGetValues(form, XmNheight, &height, NULL);

                    height = ((event->xconfigure.height - 146) > 0)
                                ? event->xconfigure.height - 146
                                : height;
                    XtVaSetValues(form, XmNheight, height, NULL);
                }
            }
            break;
        default:
            break;
    }
}

/************************************************************************
 *  function : evm_create_enVision_pin_finder                           *
 *  Purpose:   This function will create a motif dialog box with the    *
 *             appropriate widgets and callbacks needed to allow for    *
 *             pin and pin group selection.                             *
 ************************************************************************/
static Widget
evm_create_enVision_pin_finder( Widget parent )
{

    private_ab_pins = NULL; // initialize where the programmer cant see it

    int argcnt = 0;
    Arg args[52];
    XmString xmstr[5];


    XtInitializeWidgetClass(xmDialogShellWidgetClass);
    argcnt = 0;
    XtSetArg(args[argcnt], XmNtitle, "Pin Finder"); argcnt++;
    XtSetArg(args[argcnt], XmNwidth, 350); argcnt++;
    XtSetArg(args[argcnt], XmNheight, 356); argcnt++;
    find_pingroupDialog = XtCreatePopupShell("enVisionPinFinder",
		xmDialogShellWidgetClass,
		parent,
		args,
		argcnt);

    XtInitializeWidgetClass(xmSelectionBoxWidgetClass);
    argcnt = 0;
    XtSetArg(args[argcnt], XmNselectionLabelString, (xmstr[0]=XmStringCreateLtoR(
		(char *)"Selected Pin Expression", XmSTRING_DEFAULT_CHARSET))); argcnt++;
    XtSetArg(args[argcnt], XmNcancelLabelString, (xmstr[1]=XmStringCreateLtoR(
		(char *)"Cancel", XmSTRING_DEFAULT_CHARSET))); argcnt++;
    XtSetArg(args[argcnt], XmNhelpLabelString, (xmstr[2]=XmStringCreateLtoR(
		(char *)"Help", XmSTRING_DEFAULT_CHARSET))); argcnt++;
    XtSetArg(args[argcnt], XmNdialogType, XmDIALOG_PROMPT); argcnt++;
    XtSetArg(args[argcnt], XmNwidth, 349 ); argcnt++;
    XtSetArg(args[argcnt], XmNheight, 356); argcnt++;
    XtSetArg(args[argcnt], XmNnoResize, False ); argcnt++; // fixed "finder growth" LTXun25416 05-12-03
    XtSetArg(args[argcnt], XmNresizePolicy, XmRESIZE_NONE ); argcnt++;// fixed "finder growth" LTXun25416 05-12-03
    find_pingroupSelectionBox1 = XtCreateWidget("find_pingroupSelectionBox1",
		xmSelectionBoxWidgetClass,
		find_pingroupDialog,
		args,
		argcnt);
    XmStringFree( xmstr[0] );
    XmStringFree( xmstr[1] );
    XmStringFree( xmstr[2] );


    XtAddEventHandler ( find_pingroupSelectionBox1, StructureNotifyMask, False,
                        (XtEventHandler)resize_handler, (XtPointer)NULL );


    XtInitializeWidgetClass(xmFormWidgetClass);
    argcnt = 0;
    XtSetArg(args[argcnt], XmNheight, 240); argcnt++;
    XtSetArg(args[argcnt], XmNwidth, 340 ); argcnt++;
    XtSetArg(args[argcnt], XmNnoResize, False ); argcnt++; // fixed "finder growth" LTXun25416 05-12-03 MEM
    XtSetArg(args[argcnt], XmNresizePolicy, XmRESIZE_ANY ); argcnt++; // fixed "finder growth" LTXun25416 05-12-03
    form = XtCreateWidget("form",
		xmFormWidgetClass,
		find_pingroupSelectionBox1,
		args,
		argcnt);
    XtManageChild(form);


    // if we need to scope the pins to an adapterboard, this happens
    // technically this should always be the case.

    XtSetArg (args[argcnt], XmNcomboBoxType, XmDROP_DOWN_LIST ); argcnt++;
    XtSetArg (args[argcnt], XmNarrowSpacing, 5);  argcnt++;
    XtSetArg (args[argcnt], XmNitems, NULL ); argcnt++;
    XtSetArg (args[argcnt], XmNitemCount, 0 ); argcnt++;
    XtSetArg (args[argcnt], XmNvisibleItemCount, 10 );  argcnt++;
    XtSetArg (args[argcnt], XmNleftAttachment, XmATTACH_FORM ); argcnt++;
    XtSetArg (args[argcnt], XmNtopAttachment, XmATTACH_FORM ); argcnt++;
    XtSetArg (args[argcnt], XmNrightAttachment, XmATTACH_FORM ); argcnt++;
    XtSetArg (args[argcnt], XmNbottomAttachment, XmATTACH_NONE ); argcnt++;
    XtSetArg (args[argcnt], XmNheight, 33); argcnt++;
    ABnameList = XmCreateComboBox ( form, (String)"abnamelist", args, argcnt );
    XtManageChild ( ABnameList );

    XtAddCallback(ABnameList, XmNselectionCallback,
		(XtCallbackProc) ABnameListSelectionCB, NULL);

    XtInitializeWidgetClass(xmLabelWidgetClass);
    argcnt = 0;
    XtSetArg(args[argcnt], XmNrecomputeSize, False); argcnt++;
    XtSetArg(args[argcnt], XmNleftAttachment, XmATTACH_POSITION); argcnt++;
    XtSetArg(args[argcnt], XmNrightAttachment, XmATTACH_NONE); argcnt++;
    XtSetArg(args[argcnt], XmNleftPosition, 49); argcnt++;
    XtSetArg(args[argcnt], XmNleftOffset, 0); argcnt++;
    XtSetArg(args[argcnt], XmNheight, 23); argcnt++;
    XtSetArg(args[argcnt], XmNtopAttachment, XmATTACH_FORM ); argcnt++;
    XtSetArg(args[argcnt], XmNtopOffset, 36); argcnt++;
    pinsLabel = XtCreateWidget("pinsLabel",
		xmLabelWidgetClass,
		form,
		args,
		argcnt);
    XtManageChild(pinsLabel);

    XtInitializeWidgetClass(xmLabelWidgetClass);
    argcnt = 0;
    XtSetArg(args[argcnt], XmNrecomputeSize, False); argcnt++;
    XtSetArg(args[argcnt], XmNheight, 23); argcnt++;
    XtSetArg(args[argcnt], XmNtopAttachment, XmATTACH_FORM ); argcnt++;
    XtSetArg(args[argcnt], XmNtopOffset, 36); argcnt++;
    pingroupLabel = XtCreateWidget("pingroupLabel",
		xmLabelWidgetClass,
		form,
		args,
		argcnt);
    XtManageChild(pingroupLabel);

    XtInitializeWidgetClass(xmScrolledWindowWidgetClass);
    argcnt = 0;
    XtSetArg(args[argcnt], XmNscrollingPolicy, XmAPPLICATION_DEFINED); argcnt++;
    XtSetArg(args[argcnt], XmNtopAttachment, XmATTACH_FORM); argcnt++;
    XtSetArg(args[argcnt], XmNbottomAttachment, XmATTACH_FORM); argcnt++;
    XtSetArg(args[argcnt], XmNleftAttachment, XmATTACH_POSITION); argcnt++;
    XtSetArg(args[argcnt], XmNrightAttachment, XmATTACH_FORM); argcnt++;
    XtSetArg(args[argcnt], XmNleftPosition, 50); argcnt++;
    XtSetArg(args[argcnt], XmNtopOffset, 33 * 2 ); argcnt++; // move it on over... or up
    XtSetArg(args[argcnt], XmNbottomOffset, 10); argcnt++;
    XtSetArg(args[argcnt], XmNrightOffset, 4); argcnt++;
    //  XtSetArg(args[argcnt], XmNheight, 171); argcnt++;
    pinsScrolledWindow1 = XtCreateWidget("pinsScrolledWindow1",
		xmScrolledWindowWidgetClass,
		form,
		args,
		argcnt);

    XtManageChild(pinsScrolledWindow1);

    XtInitializeWidgetClass(xmScrolledWindowWidgetClass);
    argcnt = 0;
    XtSetArg(args[argcnt], XmNscrollingPolicy, XmAPPLICATION_DEFINED); argcnt++;
    XtSetArg(args[argcnt], XmNtopAttachment, XmATTACH_FORM); argcnt++;
    XtSetArg(args[argcnt], XmNbottomAttachment, XmATTACH_FORM); argcnt++;
    XtSetArg(args[argcnt], XmNleftAttachment, XmATTACH_FORM); argcnt++;
    XtSetArg(args[argcnt], XmNrightAttachment, XmATTACH_POSITION); argcnt++;
    XtSetArg(args[argcnt], XmNrightPosition, 50); argcnt++;
    XtSetArg(args[argcnt], XmNtopOffset, 33 * 2 ); argcnt++; // move it on over... or up
    XtSetArg(args[argcnt], XmNbottomOffset, 10); argcnt++;
    XtSetArg(args[argcnt], XmNleftOffset, 3); argcnt++;
    //   XtSetArg(args[argcnt], XmNheight, 171); argcnt++;
    pingroupScrolledWindow1 = XtCreateWidget("pingroupScrolledWindow1",
		xmScrolledWindowWidgetClass,
		form,
		args,
		argcnt);

    XtManageChild(pingroupScrolledWindow1);

    XtInitializeWidgetClass(xmListWidgetClass);
    argcnt = 0;
    XtSetArg(args[argcnt], XmNselectionPolicy, XmMULTIPLE_SELECT); argcnt++;
    XtSetArg(args[argcnt], XmNlistSizePolicy, XmCONSTANT); argcnt++;
    XtSetArg(args[argcnt], XmNdoubleClickInterval, 0); argcnt++; // 115513 AE 12-07-07
    //  XtSetArg(args[argcnt], XmNscrollBarDisplayPolicy, XmAS_NEEDED); argcnt++;
    //  XtSetArg(args[argcnt], XmNwidth, 197); argcnt++;
    //  XtSetArg(args[argcnt], XmNheight, 171); argcnt++;
    pingroupList1 = XtCreateWidget("pingroupList1",
		xmListWidgetClass,
		pingroupScrolledWindow1,
		args,
		argcnt);

    XtAddCallback(pingroupList1, XmNmultipleSelectionCallback, evm_pin_callback1, (XtPointer)0);
    XtAddCallback(pingroupList1, XmNdefaultActionCallback, evm_pin_callback1, (XtPointer)0);
    XmListSetAddMode (pingroupList1, True); // 115513 AE 12-06-07
    XtManageChild(pingroupList1);

    XtInitializeWidgetClass(xmListWidgetClass);
    argcnt = 0;
    XtSetArg(args[argcnt], XmNselectionPolicy, XmMULTIPLE_SELECT); argcnt++;
    XtSetArg(args[argcnt], XmNlistSizePolicy, XmCONSTANT); argcnt++;
    XtSetArg(args[argcnt], XmNdoubleClickInterval, 0); argcnt++; // 115513 AE 12-07-07
    //   XtSetArg(args[argcnt], XmNwidth, 196); argcnt++;
    //  XtSetArg(args[argcnt], XmNheight, 171); argcnt++;
    pinsList1 = XtCreateWidget("pinsList1",
		xmListWidgetClass,
		pinsScrolledWindow1,
		args,
		argcnt);

    XtAddCallback(pinsList1, XmNmultipleSelectionCallback, evm_pin_callback1, (XtPointer)0);
    XtAddCallback(pinsList1, XmNdefaultActionCallback, evm_pin_callback1, (XtPointer)0);
    XmListSetAddMode (pinsList1, True); // 115513 AE 12-06-07

    XtAddEventHandler ( pinsList1, ButtonPressMask, False,popup_callback,NULL);
    if (menu_pins == NULL)
    {
        menu_pins = new evm_multimenu(pinsList1,NUM_MENUS); // create the popup menu peh 8-19-00
        menu_pins->add_menu(MENU_ONE, "pinsMenu", (XtCallbackProc)pins_popup_callback);
        menu_pins->add_menu_entry(0, XmTITLE);
        menu_pins->add_menu_entry(0, XmSEPARATOR);
        menu_pins->add_menu_entry(0, XmPUSHBUTTON);
        menu_pins->add_menu_entry(0, XmPUSHBUTTON);
        menu_pins->add_menu_entry(0, XmPUSHBUTTON);
    }
    XtManageChild(pinsList1);

    TR_DEBUG2 ( UI_SUPPORT, BIT_8, 0, "evm_create_enVision_pin_finder ( %s ) = 0x%X",
               XtName(parent), find_pingroupSelectionBox1 );

    return( find_pingroupSelectionBox1 );

}

/************************************************************************
 *  function : evm_pin_callback1                                        *
 *  Purpose:   This function will be called when the user selects a pin *
 *             or pin group from either of the list widgets.            *
 ************************************************************************/

/* ARGSUSED */
static void
evm_pin_callback1(Widget, XtPointer, XtPointer call)
{

   char *choice = NULL;
   /*SUPPRESS 594*/XmListCallbackStruct *acs=(XmListCallbackStruct*)call;

   TR_DEBUG1 ( UI_SUPPORT, BIT_8, 0, "evm_pin_callback1(...):  reason=\"%s\" ",
               (acs->reason == XmCR_EXTENDED_SELECT) ? "XmCR_EXTENDED_SELECT" :
               (acs->reason == XmCR_MULTIPLE_SELECT) ? "XmCR_MULTIPLE_SELECT" :
               (acs->reason == XmCR_BROWSE_SELECT)   ? "XmCR_BROWSE_SELECT" :
               (acs->reason == XmCR_SINGLE_SELECT)   ? "XmCR_SINGLE_SELECT" :
               (acs->reason == XmCR_DEFAULT_ACTION)  ? "XmCR_DEFAULT_ACTION" : "[unknown]" );

   if (acs->reason == XmCR_MULTIPLE_SELECT)
   {
       if ( XmStringGetLtoR(acs->item, XmSTRING_DEFAULT_CHARSET, &choice) )
       {
          if (choice)
          {
             evm_toggle_pin(choice);
             XtFree ( (char*)choice );
          }
          TR_DEBUG3 ( UI_SUPPORT, BIT_8, 0,
                      "evm_pin_callback1(Widget, XtPointer, 0x%08x) [%d items selected]: choice=\"%s\" ",
                      acs, acs->selected_item_count, EV_NS(choice) );

       }
   }

}

/************************************************************************
 *  function : evm_initialize_pin_lists                                 *
 *  Purpose:   This function will initialize each of the list widgets   *
 *             with the appropriate pin or pin group values.            *
 ************************************************************************/

static void
evm_initialize_pin_lists(Expr *pin_expr_ptr)
{

   int pins = 0, groups = 0;
   char_list_xt *Items = NULL, *Groupz = NULL;
   Widget dialog_text = NULL;
   TR_DEBUG1 ( UI_SUPPORT, BIT_8, 0, "evm_initialize_pin_lists  ( 0x%X )",
                pin_expr_ptr );

   // get the adapterboards too - 8-1-03 VG
   ComboBoxDeleteAllItems(ABnameList);
   SharedMemory::lock shmLock;

   XmString Item = NULL;
   BaseSymbol *obj_list[100];
   int count = 0, ii= 0;
   int objects = 0, num = 0;
   for ( num = 0; num<100; num++ ) obj_list[num] = NULL;
   objects = EV_GetObjectPtrList( obj_list, 100, EV_LOADBOARD, NULL, (boolean)FALSE );

   for ( num = 0; num< objects; num++ )
     {
     	// LIN26 - 119108 GetName has changed to const char *, but XmStringCreate takes char*
	// doesn't modify it.
        Item = XmStringCreate((char *) obj_list[num]->GetName(), XmFONTLIST_DEFAULT_TAG);
       XmComboBoxAddItem(ABnameList, Item, num+1, True);
       XmStringFree(Item);
       Item = NULL;
    }

   // make the active loadboard be the selected one...
   Loadboard *lb = (Loadboard*)EV_CURTP->GetActiveLoadboard();
   if ( lb )
     {
       if ( lb->GetName() )
	 {
	 // LIN26 - 119108 GetName has changed to const char *, but XmStringCreate takes char*
	// doesn't modify it.
      	   Item = XmStringCreate((char *) lb->GetName(), XmFONTLIST_DEFAULT_TAG);
	   XmComboBoxSelectItem(ABnameList, Item);
	   XmStringFree(Item);
	   Item = NULL;
	 }

       XmListDeleteAllItems ( pinsList1 );

       if ( lb ) // unpack adapterboard pins
	 {
	   PackagePin *lp = NULL;
	   int nn=0, npins = lb->NumOfPins();
	   Items = new char_list_xt ( 1, 80 ); // create data container
	   count=0;
	   for (nn=0; nn<npins; nn++)
	     {
	       lp = lb->GetPin ( nn ); // get pin
	       if ( lp )
		 {
		   if ( lp->GetPinName() ) // add name, if any
		     {
		       Items->set_entry ( count, (char*)lp->GetPinName() );
		       count++;
		     }
		 }
	     }
	   Items->sort_list(); // sort, and fill the list, feel the joy.
	   XmListAddItemsUnselected ( pinsList1, Items->create_string_table(), count, 0 ); // 115513 AE 12-07-07

	   delete Items;
	   Items = NULL;
	 }
       XmStringFree(Item);
       Item = NULL;
     }

   XmListDeleteAllItems ( pingroupList1 );
   groups = TR_GetNumOfNames ( EV_PIN_GROUP );
    if ( groups > 0 )
   {
      Groupz = new char_list_xt ( groups, 80 );
      TR_GetNameList ( Groupz->get_list(), groups, 80, EV_PIN_GROUP );
      XmListAddItemsUnselected ( pingroupList1, Groupz->create_string_table(), groups, 0 ); // 115513 AE 12-07-07
      delete Groupz;
   }

   dialog_text = XmSelectionBoxGetChild(find_pingroupSelectionBox1, XmDIALOG_TEXT);
   XmTextSetString(dialog_text, NULL);

   evm_set_pin_lists(pin_expr_ptr);

   private_ab_pins = pin_expr_ptr;  // cache expr pointer if the change adapters
}

/************************************************************************
 *  function : evm_clear_pin_list                                       *
 *  Purpose:   This function will clear the pin lists                   *
 ************************************************************************/

static void evm_clear_pin_list()
{
   int pins = 0;
   char_list_xt *Items = NULL;
   Widget dialog_text = NULL;
   char *abname = NULL;
   int count=0;
   XmString Item = ComboBoxGetSelectedItem( ABnameList );

   XmListDeleteAllItems ( pinsList1 );
   if ( Item )
     {
         if ( XmStringGetLtoR ( Item, XmSTRING_DEFAULT_CHARSET, &abname )) // cvt to string
	 {
	   SharedMemory::lock shmLock;
	   Loadboard *my_ab = ( Loadboard *) TR_FindSymbol ( abname, EV_LOADBOARD ); // cvt to enVision
	   if ( my_ab ) // unpack adapterboard
	     {
	       PackagePin *lp = NULL;
	       int nn=0, npins = my_ab->NumOfPins();
	       Items = new char_list_xt ( 1, 80 ); // create data container
	       for (nn=0; nn<npins; nn++)
		 {
		   lp = my_ab->GetPin ( nn ); // get the pin
		   if ( lp )
		     {
		       if ( lp->GetPinName() ) // add names, if any
			 {
			   Items->set_entry ( count, (char*)lp->GetPinName() );
			   count++;
			 }
		     }
		 }
	       Items->sort_list();
	       XmListAddItemsUnselected ( pinsList1, Items->create_string_table(), count, 0 ); // 115513 AE 12-07-07
	       delete Items;
	       Items = NULL;
	     }
	 }
       XmStringFree(Item);
       Item = NULL;
     }
   dialog_text = XmSelectionBoxGetChild(find_pingroupSelectionBox1, XmDIALOG_TEXT);
   XmTextSetString(dialog_text, NULL);
}

/************************************************************************
 *  function : evm__selectAll_pin_list                                  *
 *  Purpose:   This function will select each of the pins to be added   *
 *             to the pin list.                                         *
 ************************************************************************/

static void evm__selectAll_pin_list()
{
   int pins = 0;
   char_list_xt *Items = NULL;
   Widget dialog_text = NULL;
   char *pin_name = NULL;
   char *abname = NULL;
   int count=0;
   XmString Item = ComboBoxGetSelectedItem( ABnameList );

   XmListDeleteAllItems ( pinsList1 );
   if ( XmStringGetLtoR ( Item, XmSTRING_DEFAULT_CHARSET, &abname )) // cvt to string
     {
      SharedMemory::lock shmLock;
      Loadboard *my_ab = ( Loadboard *) TR_FindSymbol ( abname, EV_LOADBOARD ); // cvt to enVision
      if ( my_ab ) // unpack adapterboard
	{
	  PackagePin *lp = NULL;
	  int nn=0, npins = my_ab->NumOfPins();
	  Items = new char_list_xt ( 1, 80 ); // create data container
 	  for (nn=0; nn<npins; nn++)
	    {
	      lp = my_ab->GetPin ( nn ); // get the pins
	      if ( lp )
		{
		  if ( lp->GetPinName() ) // add names if any
		    {
		      Items->set_entry ( count, (char*)lp->GetPinName() );
		      count++;
		    }
		}
	    }
	  Items->sort_list();
	  XmListAddItemsUnselected ( pinsList1, Items->create_string_table(), count, 0 ); // 115513 AE 12-07-07

	  for (nn=0; nn<count; nn++)
	    {
	      pin_name = Items ->get_entry(nn);
	      evm_toggle_pin(pin_name);
	    }

	  delete Items;
	  Items = NULL;
	}
     }
   XmStringFree(Item);
   Item = NULL;
}

/************************************************************************
 *  function : evm_invert_pin_list                                      *
 *  Purpose:   This function will toggle the pin settings of the pin    *
 *             list. + pin -> - pin -> no selected.                     *
 ************************************************************************/

static void evm_invert_pin_list()
{
  int pins = 0;
  char_list_xt *Items = NULL;
  Widget dialog_text = NULL;
  char *pin_name = NULL;
  char *abname = NULL;
  int count=0;
  XmString Item = ComboBoxGetSelectedItem( ABnameList );
  if ( XmStringGetLtoR ( Item, XmSTRING_DEFAULT_CHARSET, &abname )) // cvt to string
    {
      SharedMemory::lock shmLock;
      Loadboard *my_ab = ( Loadboard *) TR_FindSymbol ( abname, EV_LOADBOARD ); // cvt to enVision
      if ( my_ab ) // unpack adapterboard
	{
	  PackagePin *lp = NULL;
	  int nn=0, npins = my_ab->NumOfPins();
	  Items = new char_list_xt ( 1, 80 ); // create data container
 	  for (nn=0; nn<npins; nn++)
	    {
	      lp = my_ab->GetPin ( nn ); // get the pins
	      if ( lp )
		{
		  if ( lp->GetPinName() ) // add names if any
		    {
		      Items->set_entry ( count, (char*)lp->GetPinName() );
		      count++;
		    }
		}
	    }
	  Items->sort_list();

	  // XmListAddItems ( pinsList1, Items->create_string_table(), count, 0 );

	  if ( count > 0 )
	    {
	      char * pin_name_array[EV_MAX_POSSIBLE_PINS];
	      for (int cnt =0; cnt < EV_MAX_POSSIBLE_PINS; cnt++)
		pin_name_array[cnt] = NULL;
	      int i=0;
	      for (i=0; i < count; i++)
		{
		  if (pin_info_ptr->get_string(i) == NULL)
		    break;
		  pin_name_array[i] = new char[strlen(pin_info_ptr->get_string(i))];
		  strcpy( pin_name_array[i], pin_info_ptr->get_string(i));
		}
	      for (i=0; i < count; i++)
		{
		  pin_name = Items ->get_entry(i);
		  evm_toggle_pin(pin_name);
		}
	      i = 0;
	      while (pin_name_array[i] != NULL)
		{
		  evm_toggle_pin(pin_name_array[i]);
		  i = i + 1;
		}
	    }
	  delete Items;
	  Items = NULL;
	}
    }
  XmStringFree(Item);
  Item = NULL;
}
/************************************************************************
 *  function : evm_set_pin_lists                                        *
 *  Purpose:   This function will retrieve the pin terms from the input *
 *             pin expression and select them on the given list widgets *
 *             as long as the expression contains just '+' and '-'.  If *
 *             the expression contains anything other than '+' and '-'  *
 *             then each of the list widgets will be scrollable, but not*
 *             selectable.  The user can only enter the expression on   *
 *             the text field line.                                     *
 ************************************************************************/

static void
evm_set_pin_lists(Expr *expr_ptr)
{

   int buffer[LARGE_STRING][3];
   char error_buf[2000];
   int result=0;
   int index=0;
   char string[LARGE_STRING];
   char tmp[LARGE_STRING];
   Widget dialog_text = NULL;
   String trans = (String)"<Btn1Down>: ListEndSelect()";
   String trans1 = (String)"<Btn1Down>: ListBeginSelect()";

   XtVaSetValues(pinsLabel, XmNsensitive, True, NULL);
   XtVaSetValues(pingroupLabel, XmNsensitive, True, NULL);
   XtOverrideTranslations(pingroupList1, XtParseTranslationTable(trans1));
   XtOverrideTranslations(pinsList1, XtParseTranslationTable(trans1));
   dialog_text = XmSelectionBoxGetChild(find_pingroupSelectionBox1, XmDIALOG_TEXT);
   XmTextSetString(dialog_text, NULL);
   XmTextSetInsertionPosition(dialog_text, XmTextGetLastPosition(dialog_text));

   if ( pin_info_ptr )
       delete pin_info_ptr; // 5-1-96 VG
   pin_info_ptr = new char_pointer();
   SharedMemory::lock shmLock;
   TR_DEBUG2 ( UI_SUPPORT, BIT_8, 0, "evm_set_pin_lists ( 0x%X ) char_pointer = 0x%X",
               expr_ptr, pin_info_ptr );

   if (expr_ptr == (Expr *)NULL) {
      return;
   }
   const char *input_string = expr_ptr->GetString();
   if (input_string == NULL) {
      return;
   }

   TR_DEBUG2 ( UI_SUPPORT, BIT_8, 0, "evm_set_pin_lists ( 0x%X ) input_string = %s",
               expr_ptr, input_string  );

   result = expr_ptr->GetPinTerms(buffer, LARGE_STRING, error_buf, 2000);
   for (index=0; index<result; index++)
   {
      tr_strncpy(string, (char *)(input_string + buffer[index][0]), buffer[index][1] + 1);
      snprintf(tmp, sizeof(tmp), "%c %s", buffer[index][2] == 1 ? '+' : '-', EV_NS(string));
      evm_add_pin1(tmp);
   }
   if ( result == 0 )
   {
      snprintf(tmp, sizeof(tmp), "%s", EV_NS(input_string));
      XtVaSetValues(pinsLabel, XmNsensitive, False, NULL);
      XtVaSetValues(pingroupLabel, XmNsensitive, False, NULL);
      XtOverrideTranslations(pingroupList1, XtParseTranslationTable(trans));
      XtOverrideTranslations(pinsList1, XtParseTranslationTable(trans));
   }
   else
   {
      snprintf(tmp, sizeof(tmp), "%s", EV_NS(pin_info_ptr->print()));
      XtVaSetValues(pinsLabel, XmNsensitive, True, NULL);
      XtVaSetValues(pingroupLabel, XmNsensitive, True, NULL);
      XtOverrideTranslations(pingroupList1, XtParseTranslationTable(trans1));
      XtOverrideTranslations(pinsList1, XtParseTranslationTable(trans1));
   }
   TR_DEBUG2 ( UI_SUPPORT, BIT_8, 0, "evm_set_pin_lists ( 0x%X ) output_string = %s",
               expr_ptr, tmp );

   XmTextSetString(dialog_text, tmp );
   XmTextSetInsertionPosition(dialog_text, XmTextGetLastPosition(dialog_text));

}

/************************************************************************
 *  function : evm_highlight_pin1                                       *
 *  Purpose:   This function will highlight a given pin or pin group    *
 *             name from the appropriate list if it exists in either    *
 *             list.                                                    *
 ************************************************************************/

static void
evm_highlight_pin1(char *name, Widget list, Boolean bHighlight)
{
   XmString item = XmStringCreateLtoR(name, XmSTRING_DEFAULT_CHARSET);

   if (XmListItemExists(list, item)) {
      if (bHighlight) {
         TR_DEBUG6 ( UI_SUPPORT, BIT_8, 0,
                     "evm_highlight_pin1 (\"%s\", 0x%08x, %s): calling XmListSelectItem(0x%08x, \"%s\", %s)",
                     name, list, (bHighlight?"True":"False"),
                     list, name, (true?"False":"True") );
         XmListSelectItem(list, item, False);
      } else {
         TR_DEBUG5 ( UI_SUPPORT, BIT_8, 0,
                     "evm_highlight_pin1 (\"%s\", 0x%08x, %s): calling XmListDeselectItem(0x%08x, \"%s\")",
                     name, list, (bHighlight?"True":"False"),
                     list, name );
         XmListDeselectItem(list, item);
      }
   }
   else {
      TR_DEBUG3 ( UI_SUPPORT, BIT_8, 0,
                  "evm_highlight_pin1 (\"%s\", 0x%08x, %s) - pin not found!",
                  name, list, (bHighlight?"True":"False") );
   }

   XmStringFree( item );
}

/************************************************************************
 *  function : evm_toggle_pin                                           *
 *  Purpose:   This function will toggle a pin from '+' to '-' to delete*
 *             from each of the list widgets.                           *
 ************************************************************************/

void
evm_toggle_pin(char *oldpinname)
{
   char newpinname[1024];
   TR_DEBUG1 ( UI_SUPPORT, BIT_8, 0, "evm_toggle_pin (%s)", EV_NS(oldpinname) );

   evm_cycle_pin_name(newpinname, EV_NS(oldpinname)); // 115513 AE 12-05-07

   if (evm_pin_is_prefixed(newpinname)) {
      evm_add_pin1(newpinname);
   }
   else {
      evm_delete_pin1(newpinname);
   }
}


/************************************************************************
 *  function : evm_add_pin1                                             *
 *  Purpose:   This function will rename a given pin or pin group to the*
 *             selected value in the list widgets and then update the   *
 *             char_pointer list with this new value.  The selected pin *
 *             expression in the char_pointer list will then be         *
 *             displayed in the text field of the dialog box.           *
 ************************************************************************/

static void
evm_add_pin1(char *name)
{
   int i = 0;
   char pinname[1024] = "";
   char pinfromlist[1024] = "";
   std::stringstream tmp;   
   Widget dialog_text = NULL;
   TR_DEBUG2 ( UI_SUPPORT, BIT_8, 0, " evm_add_pin1 (%s) pin_info_ptr = 0x%X ",
                name, pin_info_ptr );

   dialog_text = XmSelectionBoxGetChild(find_pingroupSelectionBox1, XmDIALOG_TEXT);

   evm_rename_list_item(name);
   evm_pin_get_base_name(pinname, name); // 115513 AE 12-06-07

   for (i=0; i<pin_info_ptr->get_non_null(); i++) {
      evm_pin_get_base_name(pinfromlist, pin_info_ptr->get_string(i)); // 115513 AE 12-06-07
      if (strcmp(pinname, pinfromlist) == 0) {
         pin_info_ptr->set_string( i, name );
         tmp << EV_NS(pin_info_ptr->print());
         XmTextSetString(dialog_text, const_cast<char*>(tmp.str().c_str()));
         XmTextSetInsertionPosition(dialog_text, XmTextGetLastPosition(dialog_text));
	 return;
      }
   }
   char *text = new char[strlen(name)+2];
   sprintf(text, EV_NS(name));
   pin_info_ptr->insert_string( pin_info_ptr->get_non_null(), (char*)text);
   pin_info_ptr->compress_pins();
   tmp << EV_NS(pin_info_ptr->print());
   XmTextSetString(dialog_text, const_cast<char*>(tmp.str().c_str()));
   XmTextSetInsertionPosition(dialog_text, XmTextGetLastPosition(dialog_text));
   if( text ) delete[] text;
}

/************************************************************************
 *  function : evm_delete_pin1                                          *
 *  Purpose:   This function will rename a given pin or pin group to the*
 *             selected value in the list widgets and unhighlight this  *
 *             value then update the char_pointer list by deleting this *
 *             value.  The selected pin expression in the char_pointer  *
 *             list will then be displayed in the text field of the     *
 *             dialog box.                                              *
 ************************************************************************/

static void
evm_delete_pin1(char *name)
{

   int i = 0;
   char pinfromlist[1024];
   std::stringstream tmp; 
   Widget dialog_text = NULL;
   TR_DEBUG2 ( UI_SUPPORT, BIT_8, 0, "evm_delete_pin1 (%s), pin_info_ptr = 0x%X",
                name, pin_info_ptr );

   dialog_text = XmSelectionBoxGetChild(find_pingroupSelectionBox1, XmDIALOG_TEXT);
   evm_rename_list_item(name);
   for (i=0; i<pin_info_ptr->get_non_null(); i++) {
      evm_pin_get_base_name(pinfromlist, pin_info_ptr->get_string(i)); // 115513 AE 12-06-07
      if (strcmp(pinfromlist, name) == 0) {
         pin_info_ptr->set_string( i, (char*)NULL );
         break;
      }
   }
   pin_info_ptr->compress_pins();
   tmp << EV_NS(pin_info_ptr->print());
   XmTextSetString(dialog_text, const_cast<char*>(tmp.str().c_str()));
   XmTextSetInsertionPosition(dialog_text, XmTextGetLastPosition(dialog_text));

}

/************************************************************************
 *  function : evm_rename_list_item                                     *
 *  Purpose:   This function will rename a given pin or pin group to the*
 *             selected value in the list widgets.                      *
 *                                                                      *
 *  115513 AE 12-05-07   Simplifying this fn helped to solve this SPR.  *
 ************************************************************************/

static void
evm_rename_list_item(char *name)
{

   char tmppinname[1024];
   char nextpinname[1024];
   XmString newitem = NULL;
   XmString items[1];
   int pos = 0;
   Widget wgt[2];

   TR_DEBUG1 ( UI_SUPPORT, BIT_8, 0, "evm_rename_list_item (%s)", name );

   wgt[0] = pinsList1;
   wgt[1] = pingroupList1;

   newitem = XmStringCreateLtoR(name, XmSTRING_DEFAULT_CHARSET);
   items[0] = newitem;

   sprintf(tmppinname, "%s", EV_NS(name));
   for (int variant = 0; variant < NUM_PIN_NAME_VARIANTS; ++variant) {

      XmString item = XmStringCreateLtoR(tmppinname, XmSTRING_DEFAULT_CHARSET);

      for (int ww = 0; ww < 2; ++ww) {
         if ((pos = XmListItemPos(wgt[ww], item)) != 0) {
            XmListReplaceItemsPosUnselected(wgt[ww], items, 1, pos); // 115513 AE 12-07-07
            evm_highlight_pin1(name, wgt[ww], evm_pin_is_prefixed(name));
            XmListSetKbdItemPos(wgt[ww], pos); // 115513 AE 12-07-07
            XmStringFree ( item );
            XmStringFree ( newitem );
            return;
         }
      }

      evm_cycle_pin_name(nextpinname, tmppinname);
      strcpy(tmppinname, nextpinname); // ??? use EV_NS

      XmStringFree( item );
   }
   XmStringFree( newitem );
}

/************************************************************************
 * 115513 AE 120507                                                     *
 *                                                                      *
 * evm_cycle_pin_name                                                 *
 *                                                                      *
 * Get the next name in the pin selection cycle:                        *
 *                                                                      *
 *   current     next                                                   *
 *   =======    =====                                                   *
 *     foo      + foo                                                   *
 *     + foo    - foo                                                   *
 *     - foo    foo                                                     *
 *                                                                      *
 * Note that the caller must supply the buffer for newName,             *
 * which should be at least strlen(oldName)+3 in size.                  *
 ************************************************************************/
static void
evm_cycle_pin_name(char *newName, const char *oldName)
{
   char add_sub[1024];
   char pinName[1024];

   if (!oldName || !newName) {
      return;
   }

   if (sscanf(oldName, "%1023s %1023s", add_sub, pinName) == 2) {
      if (strcmp(add_sub, "+") == 0) {
         snprintf(newName, 1024, "- %s", pinName);
      }
      else {
         snprintf(newName, 1024, "%s", pinName);
      }
   }
   else {
      snprintf(newName, 1024, "+ %s", oldName);
   }
}

/***************************************************************************
 * 115513 AE 120507                                                        *
 *                                                                         *
 * evm_pin_is_prefixed                                                     *
 *                                                                         *
 * This frequently-used test has been factored out from code in this file. *
 ***************************************************************************/
static Boolean
evm_pin_is_prefixed(const char *name)
{
   return name && ((*name == '+') || (*name == '-'));
}

/******************************************************************************
 * 115513 AE 120507                                                           *
 *                                                                            *
 * evm_pin_get_base_name                                                      *
 *                                                                            *
 * This frequently-used snippet has been factored out from code in this file. *
 ******************************************************************************/
static void
evm_pin_get_base_name(char *baseName, const char *name)
{
   char add_sub[1024];

   if (sscanf(name, "%1023s %254s", add_sub, baseName) != 2) {
      sprintf(baseName,"%s", EV_NS(name));
   }
}
