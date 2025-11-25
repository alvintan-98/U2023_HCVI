#include <Xm/Form.h>
#include <Xm/Frame.h>
#include <Xm/Label.h>
#include <Xm/RowColumn.h>
#include <Xm/SeparatoG.h>
#include <Xm/Text.h>
#include <Xm/ToggleB.h>

#include "include/button_box.hxx"
#include "include/tkn.h"
#include "xclasslib/radio_box.hxx"
#include "xclasslib/shell.hxx"

#include <optool.hxx>
#include <program.hxx>
#include <summary.hxx>


typedef enum {
    EvxType,
    CadenceType
} SummaryType;

typedef enum {
    LeftSide,
    RightSide
} RightLeftSide;


static Widget summary_box = NULL;
static Widget evx_page;
static Widget output_button;
static Widget summary_by_site_toggle;
static Widget apply_button    = NULL;
static Widget clear_button;
static Widget clear_lot_form    = NULL;
static Widget clear_sublot_form = NULL;
static Widget output_lot_form   = NULL;
static Widget output_sublot_form = NULL;
static EVXA::LOT_TYPE cadence_lot_type = EVXA::SUBLOT;
static EVXA::REPORT_TYPE cadence_report_type = EVXA::PARTIAL;
static EVXA::LOT_TYPE lot_type = EVXA::LOT;
static EVXA::REPORT_TYPE report_type = EVXA::FINAL;
static boolean summary_by_site = False;
static ButtonBox* b_box_evx = 0;
static RadioBox* r_box1_evx = 0;
static RadioBox* r_box2_evx = 0;
static ButtonBox* b_box_confirmation = 0;

// 116372 fix summay dialog
static EVXA::LOT_TYPE dialog_lot_type = EVXA::LOT;
static EVXA::REPORT_TYPE dialog_report_type = EVXA::FINAL;
static boolean dialog_summary_by_site = False;


// Table of Contents
static void cancel_callback(Widget, XtPointer w, XtPointer);
static void apply_callback(Widget, XtPointer w, XtPointer);
static void clear_callback(Widget, XtPointer);
static void clear_ok_callback(Widget, XtPointer w, XtPointer);
static void dismiss_callback(Widget, XtPointer, XtPointer);
static void lot_type_change_callback(Widget widget, XtPointer,
                        XmToggleButtonCallbackStruct* state);
static void report_type_change_callback(Widget widget, XtPointer,
                        XmToggleButtonCallbackStruct* state);
static void by_site_change_callback(Widget, XtPointer,
                                    XmToggleButtonCallbackStruct* state);			    	    
static void make_evx_page(Widget tab_mgr);
static Widget make_frame(Widget page, RightLeftSide side, const char* label,
                         Widget bottom = NULL);
static Widget make_page(Widget tab_mgr, const char* label);
static void make_summary_box();
static void output_callback(Widget, XtPointer , XtPointer);
static void output_evx();
static void output_evx_callback(Widget, XtPointer w, XtPointer);
static void show_confirmation_box(Widget* form, const char *label, const char *query_string,
                                  XtCallbackProc ok_cb);
static void update_evx_page();
static boolean push_set_summary();

/**
   cancel_callback is used by the summary dialog box to
   close the dialog and revert the settings that (may)
   have changed back to the original value.
   @param w  is the widget that will be unmanaged.
*/
static void cancel_callback(Widget, XtPointer w, XtPointer)
{
    XtUnmanageChild((Widget) w);
}

/**
   apply_callback is used by the summary dialog box to
   take the dialog settings and transfer them to 
   the system settings
*/
static void apply_callback(Widget, XtPointer, XtPointer)
{
	push_set_summary();
}

/**
   clear_callback is used by the summary dialog box to
   specify the clear action.

   @warn uses locally cached lot_type value for decision.
*/
static void clear_callback(Widget, XtPointer)
{
    if (lot_type == EVXA::LOT)
        show_confirmation_box(&clear_lot_form, "Clear Summary",
                              "Clear lot and sublot results?",
                              clear_ok_callback);
    else
        show_confirmation_box(&clear_sublot_form, "Clear Summary",
                              "Clear sublot results?",
                              clear_ok_callback);
}

/**
   clear_ok_callback is used by the clear confirmation
   dialog box when OK is selected.
   @param w  is the widget that will be unmanaged.

   @warn uses locally cached lot_type value for decision.
*/
static void clear_ok_callback(Widget, XtPointer w, XtPointer)
{
//    const char* cmd = NULL;

    XtUnmanageChild((Widget) w);

    program->clearStatus();

    if (lot_type == EVXA::SUBLOT)
    {
//        cmd = "clearPartialSummary()";
        program->clearPartialSummary();
    }
    else
    {
//        cmd = "clearPartialSummary()";
        program->clearPartialSummary();
//        cmd = "clearFinalSummary()";
        program->clearFinalSummary();
    }

    display_program_error_status("getSummary()");
    update_summary_status();
}

/**
   dismiss_callback is used by the summary dialog box to
   close the dialog without taking any action.
*/
static void dismiss_callback(Widget, XtPointer, XtPointer)
{
    XtUnmanageChild(summary_box);

    // when the summary box has is dismissed, the 
    // dialog values will be reset to the cached values 
    
    dialog_summary_by_site = summary_by_site;
    dialog_lot_type = lot_type;
    dialog_report_type = report_type;
}

/**
   Part of the summary dialog box, is called when the
   lot radiobox selection changes.
   @param widget is the focused widget
   @param state  is the callback struct that contains the current set value

   
   sets dialog cached lot_type value.  
*/
static void lot_type_change_callback(Widget widget, XtPointer,
                        XmToggleButtonCallbackStruct* state)
{
    RadioBox* rb = NULL;

    XtVaGetValues(widget, XmNuserData, &rb, NULL);
    Widget lot_toggle = rb->toggle(EVXA::LOT);

    if (state->set)
    {
        if (widget == lot_toggle)
        {
            dialog_lot_type = EVXA::LOT; //116372 lot_type = EVXA::LOT;
        }
        else
        {
	  dialog_lot_type = EVXA::SUBLOT; //116372 lot_type = EVXA::SUBLOT;
        }
    }
   // update_summary_status();
}

/**
   Part of the summary dialog box, is called when the
   report type radiobox selection changes.
   @param widget is the focused widget
   @param state  is the callback struct that contains the current set value

   sets dialog cached report_type value.  
*/
static void report_type_change_callback(Widget widget, XtPointer,
                        XmToggleButtonCallbackStruct* state)
{
    RadioBox* rb = NULL;

    XtVaGetValues(widget, XmNuserData, &rb, NULL);
    Widget final_toggle = rb->toggle(EVXA::FINAL);

    if (state->set)
    {
        if (widget == final_toggle)
        {
        dialog_report_type = EVXA::FINAL; //116372 report_type = EVXA::FINAL;
        }
        else
        {
	  dialog_report_type = EVXA::PARTIAL; //116372 report_type = EVXA::PARTIAL;
        }
    }
   // update_summary_status();
}

/**
   Part of the summary dialog box, is called when the
   by site check button is changed.
   @param state  is the callback struct for the widget that 
   contains the check state information.


   sets dialog cached summary_by_site value.
*/  
static void by_site_change_callback(Widget, XtPointer,
                                    XmToggleButtonCallbackStruct* state)
{
  dialog_summary_by_site = state->set ? True : False;
    //116372   update_summary_status();
}

/**
   make_evx_page is the function that is used to 
   create the summary dialog box.
   @param tab_mgr is the parent widget.
*/
static void make_evx_page(Widget tab_mgr)
{
    evx_page = make_page(tab_mgr, "EVXSummary");
    ButtonBox* b_box = new ButtonBox(evx_page);

    b_box_evx = b_box; // for later release

    output_button = b_box->addButton("Output", NULL,
                     (XtCallbackProc)output_callback, (XtPointer) NULL);
    apply_button = b_box->addButton("Apply", NULL, 
    			(XtCallbackProc)apply_callback, (XtPointer)NULL);
    clear_button = b_box->addButton("Clear", NULL,
                     (XtCallbackProc)clear_callback, (XtPointer) NULL);
    b_box->addButton("Dismiss", NULL,
                     dismiss_callback, (XtPointer) 0);

    Widget sep
        = XtVaCreateManagedWidget("separator",
                                  xmSeparatorGadgetClass, evx_page,
                                  XmNleftAttachment, XmATTACH_FORM,
                                  XmNrightAttachment, XmATTACH_FORM,
                                  XmNbottomAttachment, XmATTACH_WIDGET,
                                  XmNbottomWidget, b_box->wBox,
                                  XmNbottomOffset, 10,
                                  NULL);
				  
				  	  
    summary_by_site_toggle
        = XtVaCreateManagedWidget("SummaryBySite",
                                  xmToggleButtonWidgetClass, evx_page,
                                  XmNnavigationType, XmTAB_GROUP,
                                  XmNleftAttachment, XmATTACH_POSITION,
                                  XmNleftPosition, 50,
                                  XmNleftOffset, 5,
                                  XmNbottomAttachment, XmATTACH_WIDGET,
                                  XmNbottomWidget, sep,
                                  NULL);

    XtAddCallback(summary_by_site_toggle, XmNvalueChangedCallback,
                  (XtCallbackProc) by_site_change_callback,
                  (XtPointer) NULL);

    Widget form = make_frame(evx_page, LeftSide, "LotType",
                             summary_by_site_toggle);
      char* lot_labels[] = {
          const_cast<char*>("Sublot"),
          const_cast<char*>("Lot")
       };

    r_box1_evx =
       new RadioBox(form, XtNumber(lot_labels), lot_labels,
                    (int*)&lot_type, True,
                    (XtCallbackProc) lot_type_change_callback);


    form = make_frame(evx_page, RightSide, "ReportType",
                       summary_by_site_toggle);

    char* report_labels[] = {
        const_cast<char*>("Partial"),
        const_cast<char*>("Final")
    };

    r_box2_evx =
    new RadioBox(form, XtNumber(report_labels), report_labels,
                 (int*)&report_type, True,
                 (XtCallbackProc) report_type_change_callback);
}

/**
   make_frame is a composition function that is used in the 
   summary dialog to create the lot and report type radio
   boxes and decorations. Only called by make_evx_page.
   @param page  parent widget for the assembly
   @param side  used to specify attachment points
   @param label decoration label  
   @param bottom  used to specify attachment points
*/
static Widget make_frame(Widget page, RightLeftSide side, const char* label,
                         Widget bottom)
{
    Widget frame
        = XtVaCreateManagedWidget("summary_frame",
                                  xmFrameWidgetClass, page,
                                  XmNtopAttachment, XmATTACH_FORM,
                                  XmNbottomAttachment,
                                  (bottom) ? XmATTACH_WIDGET : XmATTACH_FORM,
                                  XmNbottomWidget, bottom,
                                  XmNbottomOffset,  10,
                                  NULL);
    if (side == LeftSide)
        XtVaSetValues(frame,
                      XmNleftAttachment, XmATTACH_FORM,
                      XmNleftOffset, 5,
                      XmNrightAttachment, XmATTACH_POSITION,
                      XmNrightPosition, 50,
                      XmNrightOffset, 5,
                      NULL);
    else
        XtVaSetValues(frame,
                      XmNrightAttachment, XmATTACH_FORM,
                      XmNrightOffset, 5,
                      XmNleftAttachment, XmATTACH_POSITION,
                      XmNleftPosition, 50,
                      XmNleftOffset, 5,
                      NULL);

    XtVaCreateManagedWidget(const_cast<char*>(label),
                            xmLabelWidgetClass, frame,
                            XmNchildType, XmFRAME_TITLE_CHILD,
                            NULL);
    Widget form = XtVaCreateManagedWidget("summary_form",
                                          xmFormWidgetClass, frame,
                                          NULL);
    return form;
}

/**
   make_page creates the main form widget for the summary
   dialog, only used in make_evx_page. 
   @param tab_mgr  is the parent widget.
   @param label  the name of the form widget.
*/
static Widget make_page(Widget tab_mgr, const char* label)
{
    Widget page = XtVaCreateManagedWidget(const_cast<char*>(label),
                                          xmFormWidgetClass, tab_mgr,
                                          XmNmarginHeight, 10,
                                          XmNrightAttachment, XmATTACH_FORM,
                                          XmNleftAttachment, XmATTACH_FORM,
                                          XmNtopAttachment, XmATTACH_FORM,
                                          XmNbottomAttachment, XmATTACH_FORM,
                                          NULL);

    return page;
}

/**
   make_summary_box spawns the summary dialog box.
*/
static void make_summary_box()
{
    summary_box = CreateDialogShell(uic_widget, uic_callback_struct->event,
                                    "SetupSummary");
    XtVaSetValues(summary_box,
                  XmNmarginWidth, 3,
                  XmNmarginHeight, 10,
                  NULL);

    make_evx_page(summary_box);
}

/**
   output_callback is used by the summay dialog box AND
   the summary popup menu. It updates the system values
   with the dialog box settings and asks for 
   confirmation if FINAL is specified for the report
   type.

   it copies the dialog_XXX values into the locally 
   cached report_type and lot_type values.
*/
static void output_callback(Widget, XtPointer , XtPointer)
{
  // copy the dialog settings at this time. If
  // the dialog is up, the settings may be different
  // than the locally cached values, or if the 
  // summary box has been dismissed, the values
  // will have been reset to the cached values, in
  // which case thses will be assinments of the same
  // values.  
  summary_by_site = dialog_summary_by_site;
  lot_type = dialog_lot_type;
  report_type = dialog_report_type;

    update_summary_status();

    if (report_type == EVXA::PARTIAL)
	output_evx();
    else
    {
	if (lot_type == EVXA::LOT)
	    show_confirmation_box(&output_lot_form, "Output Lot Summary",
				  "This operation will clear lot and sublot results\n and will reset NextSerial to '1'.\n  Continue?",
				  output_evx_callback);
        else
	    show_confirmation_box(&output_sublot_form, "Output Sublot Summary",
				  "This operation will clear sublot results\n and will reset NextSerial to '1'.\n  Continue?",
				  output_evx_callback);
    }
}

/**
   push_set_summary consists of the same stuff that was in output_evx 
   except for actually printing the output. We just want to update 
   the program's summary settings so if the user save the program,
   the settings will be saved also.

   @return returns false if it does not complete all the myriad of
   actions it does, and return true if it completes successfully.

   it copies the dialog_XXX values into the locally cached
   values, then transfers locally cached values into the
   program for summary_by_site, lot_type, report_type.
*/
static boolean push_set_summary()
{
	boolean completed = False;

	// copy the dialog settings at this time. If
	// the dialog is up, the settings may be different
	// than the locally cached values, or if the 
	// summary box has been dismissed, the values
	// will have been reset to the cached values, in
	// which case thses will be assinments of the same
	// values.

	summary_by_site = dialog_summary_by_site;
	lot_type = dialog_lot_type;
	report_type = dialog_report_type;
	
    	program->clearStatus();

    	program->setSummary(EVX_UpdateBreakout,
                        summary_by_site ? EVXA::ON : EVXA::OFF);
    	if (!display_program_error_status("setSummary()")) return completed;

      // Update the lot type information
      program->setLotTypeSummary(( EVX_LOT_TYPE_SUMMARY )lot_type );

     // WATCHOUT for overloading of Partial/Final terms.  In set_summary
     // "final" is used for what we're calling "lot" while "partial" is used for
     // what we're calling "sublot."  Don't confuse this with the partial and
     // final report types.
     if (lot_type == EVXA::LOT)
     {
         if (report_type == EVXA::PARTIAL)
         {
             program->setSummary(EVX_UpdateFinal, EVXA::OFF);
             if (!display_program_error_status("setSummary()")) return completed;
             program->setSummary(EVX_ClearPartial, EVXA::OFF);
             if (!display_program_error_status("setSummary()")) return completed;
             program->setSummary(EVX_ClearFinal, EVXA::OFF);
             if (!display_program_error_status("setSummary()")) return completed;
         }
         else // report_type == FINAL
         {
            program->setSummary(EVX_UpdateFinal, EVXA::ON);
            if (!display_program_error_status("setSummary()")) return completed;
            program->setSummary(EVX_ClearPartial, EVXA::ON);
            if (!display_program_error_status("setSummary()")) return completed;
            program->setSummary(EVX_ClearFinal, EVXA::ON);
            if (!display_program_error_status("setSummary()")) return completed;
        }
//        output_cmd = "outputFinalSummary()";
//        program->outputFinalSummary();
    }
    else // lot_type == SUBLOT
    {
        program->setSummary(EVX_ClearFinal, EVXA::OFF);
        if (!display_program_error_status("setSummary()")) return completed;

        if (report_type == EVXA::PARTIAL)
        {
            program->setSummary(EVX_UpdateFinal, EVXA::OFF);
            if (!display_program_error_status("setSummary()")) return completed;
            program->setSummary(EVX_ClearPartial, EVXA::OFF);
            if (!display_program_error_status("setSummary()")) return completed;
        }
        else // report_type == FINAL
        {
            program->setSummary(EVX_UpdateFinal, EVXA::ON);
            if (!display_program_error_status("setSummary()")) return completed;
            program->setSummary(EVX_ClearPartial, EVXA::ON);
            if (!display_program_error_status("setSummary()")) return completed;
        }
//        output_cmd = "outputPartialSummary()";
 //       program->outputPartialSummary();
    }
    update_summary_status(); // update the front panel
    return True;
}

/**
   output_evx causes the output of lot and sublot 
   summaries. it also tells gem to do it, if running.

   uses locally cached lot_type and report_type.
*/
static void output_evx()
{
    const char *output_cmd = NULL;

	if (!push_set_summary())
	{
		return;
	}

     if (lot_type == EVXA::LOT)
     {
        output_cmd = "outputFinalSummary()";
        program->outputFinalSummary();
    }
    else // lot_type == SUBLOT
    {
        output_cmd = "outputPartialSummary()";
        program->outputPartialSummary();
    }
    
    // This resets the Lot Serial number to 1 after a final lot/sublot summary.
    // It has been moved to the outputXXXSummary calls in ProgramControl so that
    // it works the same way for all EVXA users...
    //if (report_type == EVXA::FINAL)
    //{
    //    program->clearStatus();
    //    program->setLotInformation(EVX_LotNextSerial, "1");
    //
    //}

    display_program_error_status(output_cmd);

    // If gem is running, we need to call endOfLot() to signify the end of lot event to
    // the tester.  Do this for final lot summary only.
    if ( program->isGemRunning() && lot_type == EVXA::LOT && report_type == EVXA::FINAL )
    {
        program->setEndOfLot();
        output_cmd = "setEndOfLot()";
        display_program_error_status(output_cmd);
    }
}

/**
   output_evx_callback is a callback from the output
   buttons, which causes the output of lot/sublots.
*/
static void output_evx_callback(Widget, XtPointer w, XtPointer)
{
    XtUnmanageChild((Widget) w);
    output_evx();
}

/**
   show_confirmation_box spawns a dialog box to do an action.
   @param form  is the parent widget
   @param label is the window title
   @param query_string is the message for the dialog box
   @param ok_cb is the callback to call if OK is pressed
*/
static void show_confirmation_box(Widget* form, const char *label, const char *query_string,
                                  XtCallbackProc ok_cb)
{
    static Widget query;

    if (!form || !query_string)
        return;

    if (!*form)
    {
        *form = CreateDialogShell(toplevel,
                                  NULL,
                                  label);
        if (b_box_confirmation) delete b_box_confirmation;
        ButtonBox* b_box_confirmation = new ButtonBox(*form);
        b_box_confirmation->addButton("OK", NULL,
                         ok_cb, (XtPointer) *form, true);
        b_box_confirmation->addButton("Cancel", NULL,
                         cancel_callback, (XtPointer) *form);
        XtVaSetValues(*form,
                      XmNdefaultButton, b_box_confirmation->defaultButton,
                      NULL);

        query = XtVaCreateManagedWidget(
            "query_label",
            xmLabelWidgetClass, *form,
            XmNtopAttachment, XmATTACH_FORM,
            XmNtopOffset, 10,
            XmNleftAttachment, XmATTACH_FORM,
            XmNleftOffset, 10,
            XmNrightAttachment, XmATTACH_FORM,
            XmNrightOffset, 10,
            NULL);

        XtVaCreateManagedWidget("separator",
                                xmSeparatorGadgetClass,
                                *form,
                                XmNleftAttachment, XmATTACH_FORM,
                                XmNrightAttachment, XmATTACH_FORM,
                                XmNbottomAttachment, XmATTACH_WIDGET,
                                XmNbottomWidget, b_box_confirmation->wBox,
                                XmNbottomOffset, 10,
                                XmNtopAttachment, XmATTACH_WIDGET,
                                XmNtopWidget, query,
                                XmNtopOffset, 10,
                                NULL);
    }
    else if (raise_if_managed(*form))
        return;

    XmString string = XmStringCreateLocalized(const_cast<char*>(query_string));
    XtVaSetValues(query, XmNlabelString, string, NULL);
    XmStringFree(string);

    XtManageChild(*form);
}

/**
   update_radio_box sets the values of toggle 
   buttons in a radiobox.
   @param rbx  the radiobox to operate on.
   @param which  is the state to set the toggles to.
*/
void update_radio_box(RadioBox *rbx, int which)
{
    if (rbx)
    {
        rbx->resetToggles(which);
    }
}

/**
   update fetches new locally cached values and
   copies them into the dialog_XXX values, then sets 
   the widgets in the summary dialog box to match
   those values.
*/
void update()
{
      if (envision_program)
      {
	update_evx_page();  // get fresh cached values from program

	dialog_summary_by_site = summary_by_site; // copy to dialog values
	dialog_lot_type = lot_type;
	dialog_report_type = report_type;

	XtSetSensitive(summary_by_site_toggle, True);
	XtSetSensitive(clear_button, True);

	XmToggleButtonSetState(summary_by_site_toggle, dialog_summary_by_site, False);					     
	update_radio_box(r_box1_evx, dialog_lot_type); // lot or sublot
	update_radio_box(r_box2_evx, dialog_report_type); // partial or final
      }
      else  if (cadence_program && !envision_program)
      {
         XtSetSensitive(summary_by_site_toggle, False);
         XtSetSensitive(clear_button, False);
      }
}

/**
   spawns or updates the summary dialog box

   uic can call this function.
*/
void show_summary_box()
{
    if (!summary_box)
        make_summary_box();
    else if (raise_if_managed(summary_box))
    {
        update();
        return;
    }

    XtManageChild(summary_box);
    update();
}

/**
   release_memory_for_summary_box deletes allocated
   parts of the summary dialog box.
 
*/
void release_memory_for_summary_box()
{
    if (b_box_evx) delete b_box_evx;
    if (r_box1_evx) delete r_box1_evx;
    if (r_box2_evx) delete r_box2_evx;
    if (b_box_confirmation) delete b_box_confirmation;
}

/**
   update_evx_page gets the values from the 
   system and transfers them to locally cached
   variables.  

   transfers summary_by_site, lot_type, report_type.
*/
static void update_evx_page()
{

  if (!display_program_error_status("getSummary()"))
    return;
  
  EVXA::ON_OFF_TYPE state = program->getSummary(EVX_UpdateBreakout);
  
  summary_by_site = (state == EVXA::OFF) ? False : True;

//116372     XmToggleButtonSetState(summary_by_site_toggle,
// 			   summary_by_site,
// 			   False);					     
//   XtSetSensitive(summary_by_site_toggle, True);
  
  lot_type = ( EVXA::LOT_TYPE )program->getLotTypeSummary();
  report_type = ( program->getSummary( EVX_UpdateFinal )
		  ? EVXA::FINAL
		  : EVXA::PARTIAL );
}

/**
   update_evx_page gets the values from the 
   system and transfers them to locally cached
   variables. 
   
   only called in update_program_data() program.cxx

   transfers summary_by_site, lot_type, report_type.
*/
void read_summary_status()
{
    if (!program->isProgramLoaded())
        return;

    EVXA::ON_OFF_TYPE state = program->getSummary(EVX_UpdateBreakout);

    if (!display_program_error_status("getSummary()"))
        return;

    summary_by_site = (state == EVXA::OFF) ? False : True;
    
    lot_type = ( EVXA::LOT_TYPE )program->getLotTypeSummary();
    report_type = ( program->getSummary( EVX_UpdateFinal )
                    ? EVXA::FINAL
                    : EVXA::PARTIAL );
}

/**
   update_summary_status is used to update the
   optool front panel using locally cached 
   variables.
   
   uses locally cached report_type, lot_type, summary_by_site
*/
void update_summary_status()
{
  char buffer[MAX_LINE_SIZE];
  buffer[0] = '\0';

  if (!program->isProgramLoaded())
  {
     uic->setStatusArea("Summary_Status", buffer);
     return;
  }

  if (report_type == EVXA::PARTIAL)
     strcpy(buffer,"Partial");
  else
     strcpy(buffer,"Final");

  if (lot_type == EVXA::SUBLOT)
     strcat(buffer,"/Sublot");
  else
     strcat(buffer,"/Lot");

  if (summary_by_site)
      strcat(buffer, "/By Site");

  uic->setStatusArea("Summary_Status", buffer);
}

/**
   clear_summary is a function that clears the 
   summary results.

   uic can call this function.
*/
void clear_summary()
{
  clear_callback(clear_button,(XtPointer) NULL);
}


/**
   output_summary is a function that outputs the
   selected summary results.

   uic can call this function.
*/
void output_summary()
{
  output_callback((Widget)NULL,(XtPointer) NULL,(XtPointer)NULL);
}

void output_eol()  //122347 
{
  if (program)
    program->setEndOfLot(TRUE);
}

void output_eow() //122347 
{
  if (program)
    program->setEndOfWafer();
}

// end of file
