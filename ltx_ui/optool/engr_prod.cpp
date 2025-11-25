#include <crypt.h>
#include <unistd.h>

#include "classlib/user_mode.hxx"
#include "xclasslib/textf.hxx"

#include <engr_prod.hxx>
#include <optool.hxx>
#include <testhead.hxx>
#include <program.hxx>

UserMode restricted_user_mode;
UserMode selected_user_mode;

static SimpleInput* password_input;
static evu_UserMode base_mode;

extern Boolean diagnostics_panel; // SPR165818 sbadalya

// Table of Contents
static void engr_mode(Boolean ok);
static void set_production_mode_evh(Widget w, XtPointer cd, XEvent* ev,
                                    Boolean*);

void change_spreadsheets ( int engr_prod );  // in ss_opvars.cxx
void change_performance_box();

int get_engr_mode()
{
    return ( selected_user_mode == ProductionUserMode ? False : True );
}

void base_user_mode()
{
    base_mode = evu_GetUserMode();
    if (base_mode == evu_Operator)
        selected_user_mode = ProductionUserMode;
    else
        selected_user_mode = AnyUserMode;
    restricted_user_mode = selected_user_mode;
}

void set_engr_mode()
{
    engr_mode(False);
}

static void engr_mode(Boolean ok)
{
    if (ok || ((restricted_user_mode == AnyUserMode) &&
        (selected_user_mode != AnyUserMode)))
    {
        selected_user_mode = AnyUserMode;
        uic->manageButtonGroup("engr");
        uic->manageButtonGroup("prod_btn");
        if (diagnostics_panel) // SPR165818 sbadalya
        {
            uic->manageButtonGroup("diag_panel_btn");
        }
        if (restricted_user_mode == AnyUserMode)
            uic->unmanageButtonGroup("engr_engr_btn");
        else
            uic->unmanageButtonGroup("prod_engr_btn");
        set_panel_height();
        testhead_operation_mode();
        change_spreadsheets ( True ); // 10-7-98 VG
        change_performance_box();
    }
}

void set_production_mode()
{
    if (selected_user_mode != ProductionUserMode)
    {
        if (base_mode == evu_Operator) // if base_mode is Operator 
            remove_eng_mode_tools();   // Then eng tools will be closed if any

        selected_user_mode = ProductionUserMode;

        if (program && program->isProgramLoaded())
        {
            program->setBreak (EVX_FilterOff);
            program->setTrace (EVX_FilterOff);
            program->setOverride (EVX_FilterOff); // preserves fast binning setting
        }

        uic->unmanageButtonGroup("engr");
        uic->unmanageButtonGroup("prod_btn");
        if (diagnostics_panel) // SPR165818 sbadalya
        {
            uic->unmanageButtonGroup("diag_panel_btn");
        }
        if (restricted_user_mode == AnyUserMode)
            uic->manageButtonGroup("engr_engr_btn");
        else
            uic->manageButtonGroup("prod_engr_btn");
        set_panel_height();
        testhead_operation_mode();
	change_spreadsheets ( False ); // 10-7-98 VG
    change_performance_box();
    }
}

static void set_production_mode_evh(Widget w, XtPointer cd, XEvent* ev,
                                    Boolean*)
{
	if (ev->type != MapNotify)
		return;
    XtRemoveEventHandler(w, StructureNotifyMask, False,
                         set_production_mode_evh, cd);
    selected_user_mode = AnyUserMode;
    set_production_mode();
}

static void check_password(void*, char* password)
{
    if (password != NULL)
    {
        if (evAccessValidate(password) == 0)
            engr_mode(True);
        else
            errMgr->issue(ERR_ERROR," %s",Passwd_Err_Str);

        // The callback for the input box (from which this routine is called)
        // will destroy the it, so we need to set the pointer to NULL...
        password_input = NULL;
    }
}

void show_engr_mode_box()
{
    // SimpleInput class objects destroy themselves after being dismissed
    // (OUCH!), so we need to create a new one each time we want to show it.
    password_input = new SimpleInput(uic_widget,
                                     "Engineering Mode Password",
                                     "Password:",
                                     check_password,
                                     NULL,
                                     NULL,
                                     NULL,
                                     (uic_callback_struct) ?
                                     uic_callback_struct->event : NULL,
                                     False);
    password_input->hideInput();
    password_input->display();
}

void testhead_operation_mode()
{
    EVXAStatus code;

    if (!testhead)
        return;

    testhead->clearStatus();
    testhead->setOperationMode((selected_user_mode == ProductionUserMode) ?
                               EVX_PRODUCTION_MODE : EVX_ENGINEERING_MODE);
    code = testhead->getStatus();
    if (code != EVXA::OK)
    {
        errMgr->issue(ERR_ERROR,
                      "\"setOperationMode\" returned bad status:\n\n   %s",
                      testhead->getStatusBuffer());
    }
}

//
// Local Variables:
// c-file-style: "envision"
// End:
//

