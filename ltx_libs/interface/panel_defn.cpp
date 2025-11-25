//  Revision History:
//
//  96-11-05    shm     Added setMultiPanelParent and provisions to make this
//                      panel as part of a MULTI_PANEL panel, if the user has
//                      requested that. Also added str and related
//                      lines to PANEL_DEFN::instantiate ()
//  96-04-02    inna    SPR-8599: fixed compiler's warning message.
//  09-Aug-94   alb     passed 2nd parameter to create and changed name to
//                      create_entry.  added ... to labels for buttons
//                      which activate menus, dialogs, and popups
//  11-July-94  wendy   Made the textfield for statusArea with no cursor visible
//  06-July-94  alb     use MAX_I_ENTRIES (interface.hxx) rather than magic
//                          number for array size
//  09-Jun-94   alb     Changed 4th param of post to XtPointer
//  94-Apr-13  wendy    Made the textfield for statusArea non-editable
//  94-Mar-15  judd     In 'PANEL_DEFN::size_buttons', short circuit processing
//                         if no buttons.
//  93-Nov-16  judd     Removing calls to XmAddTabGroup (a Motif1.0-ism).
//  93-Oct-05  judd     Adding support for f.action.
//	91-Oct-27  judd		Add names to -h- lines.  Brought resources in from
//				            app-defaults file.
//	91-Aug-05  judd		Fixed source to prevent new compiler warnings.
//	??-???-??  judd		Created.

#include <stdio.h>

#include <Xm/RowColumn.h>
#include <Xm/Form.h>
#include <Xm/Frame.h>
#include <Xm/PushB.h>
#include <Xm/TextF.h>
#include <Xm/Label.h>
#include <Xm/Separator.h>
#include <Xm/DialogS.h>

#include "panel_defn.hxx"
#include "include/debug.hxx"
#include "button.hxx"
#include "panel_area.hxx"
#include "StatusArea.hxx"


//-h-   void signifyPopups (button)
//      BUTTON *button
//
//  Modifies the label of a panel button to signify that activating it creates
//  another display.  (Currently this is done by adding ... to the label)
//

static void signifyPopups (BUTTON *button)
    {
    TEXT *label = button->label;
    TEXT *function = button->function;
    TEXT new_label[SYNTAX_LEN];
    TEXT *p1, *p2;

    if (!label || strlen (label) == 0 || !function || strlen (function) == 0)
        return;

    if (strcmp (function, "f.menu") != 0 &&
        strcmp (function, "f.dialog") != 0 &&
        strcmp (function, "f.popup") != 0)
        return;


    // if 2 or more dots at end of label, don't add more
    // this incorrectly returns on weird cases like xxx..yyy.
    if ((p1 = strchr (label, '.')) != NULL)
        {
        p2 = strrchr (label, '.');
        if (*(p2+1) == '\0' && *(p1+1) == '.')
            return;
        }

    sprintf (new_label, "%s...", label);
    XtFree (button->label);
    button->label = (TEXT *)XtNewString (new_label);
    }

//-h-	PANEL_DEFN::PANEL_DEFN (INTERFACE * parent_interface) :
//          GROUP_DEFN (parent_interface)
//
PANEL_DEFN::PANEL_DEFN (INTERFACE * parent_interface) :
    GROUP_DEFN (parent_interface)
    {
    TRACE trace = "PANEL_DEFN::PANEL_DEFN (INTERFACE * parent_interface) : (parent_interface)";

    panelParent = this->parent_interface->panel_area->wid ();
    //We initialize this to false for now. If the panel was
    //part of multi panel, it'll get set to True later
    multiPanelChild = FALSE;
    this->parse ();
    };


//-h	PANEL_DEFN::PANEL_DEFN (INTERFACE * parent_interface,
//                             TEXT * name, Widget panel) :
//          GROUP_DEFN (parent_interface)
//
PANEL_DEFN::PANEL_DEFN (INTERFACE * parent_interface,
                        TEXT * name,
                        Widget panel) :
    GROUP_DEFN (parent_interface)
    {
    TRACE trace = "PANEL_DEFN::PANEL_DEFN (INTERFACE * parent_interface) : (parent_interface)";

    strcpy (this->name,             name);
    strcpy (this->title,            "<built-in>");
    this->instance_widget = panel;
    };




//-h-   VOID   PANEL_DEFN::setMultiPanelParent(Widget multiParent)
//
// This sets the parent widget of the panel to the paned window that
// the MULTI_PANEL class provides. It also sets the flag to indicate
// that this is not a regular panel but a panel inside the multi panel.
//
VOID  PANEL_DEFN::setMultiPanelParent(Widget multiParent)
    {
    panelParent = multiParent;
    multiPanelChild = TRUE;
    }


//-h	ENTRY * PANEL_DEFN::build_entry (TEXT * token)
//
ENTRY * PANEL_DEFN::build_entry (TEXT * token)
    {
    TRACE trace = "ENTRY * PANEL_DEFN::build_entry (TEXT * token)";

    return new BUTTON (this, /* this->parent_interface, */ token);
    }




//-h-	void PANEL_DEFN::size_buttons (Widget buttons[], int button_count)
//
void PANEL_DEFN::size_buttons (Widget buttons[], int button_count)
    {
    if (button_count == 0) return;

    int statusAreaCount = 0;
    int btn;
    for (btn = 0; btn < button_count; btn++)
        if (XmIsTextField(buttons[btn]))
            statusAreaCount++;

    int positionCount = statusAreaCount + button_count;

    float width = 100.0 / positionCount;
    ltx_debug ("panel", "button width = %f\n", width);
    int leftPosition = 0;
    for (btn = 0; btn < button_count; btn++)
        {
        int rightPosition =
            leftPosition + (XmIsTextField (buttons[btn]) ? 2 : 1);
        XtVaSetValues (buttons[btn],
                       XmNleftAttachment,  XmATTACH_POSITION,
                       XmNrightAttachment, XmATTACH_POSITION,
                       XmNleftPosition,    (int)(leftPosition * width),
                       XmNrightPosition,   (int)(rightPosition * width),
                       NULL);
        leftPosition = rightPosition;
        }
    XtVaSetValues (buttons[btn-1], XmNrightAttachment, XmATTACH_FORM, NULL);
    }




//-h	void PANEL_DEFN::instantiate ()
//
void PANEL_DEFN::instantiate ()
    {
    Widget panelFrame, panel_rc;

    TRACE trace = "PANEL_DEFN::instantiate ()";

    if (ltx_debug ("panel")) this->print ("Instantiating PANEL_DEFN:\n");

    if (this->instance_widget) return; // if already set, then built-in

    if (!multiPanelChild)
        {
        panelFrame =
            XtVaCreateWidget ("panelFrame",
                              xmFrameWidgetClass, panelParent,
                              XmNleftAttachment, XmATTACH_FORM,
                              XmNrightAttachment, XmATTACH_FORM,
                              XmNtopAttachment, XmATTACH_FORM,
                              XmNbottomAttachment, XmATTACH_FORM,
                              XmNshadowType, XmSHADOW_ETCHED_IN,
                              NULL);
        XtAddCallback (panelFrame, XmNhelpCallback,
                       interfaceHelpCB, (XtPointer)this);
        ltx_debug ("help", "Panel widget %x created with helpCallback set.",
               panelFrame);
        }

    if (!multiPanelChild)
        panel_rc = XtVaCreateManagedWidget ("panel_rc",
                                            xmRowColumnWidgetClass,
                                            panelFrame,
                                            XmNshadowThickness, 2,
                                            NULL);
    else
        panel_rc = XtVaCreateManagedWidget("panel_rc",
                                           xmRowColumnWidgetClass,
                                           panelParent,
                                           XmNleftAttachment,XmATTACH_FORM,
                                           XmNrightAttachment,XmATTACH_FORM,
                                           NULL);
    XtVaSetValues(panel_rc,
                  XmNorientation, XmVERTICAL,
                  XmNentryAlignment, XmALIGNMENT_CENTER,
                  //Leave panel_rc.packing alone.  Not having
                  //PACK_COLUMN makes the label smaller than
                  //the row_columns below it.
                  //XmNpacking, XmPACK_COLUMN,
                  XmNadjustLast, True,
                  NULL);

    if (strcmp (this->title, "") != 0)
        {

        XmString  str =XmStringCreateSimple (this->title);
        XtVaCreateManagedWidget ("panel_name", xmLabelWidgetClass, panel_rc,
                                 XmNlabelString, str, NULL);
        XmStringFree(str);
        }

    Widget panel_inner_rc =
        XtVaCreateWidget ("panel_inner_rc", xmFormWidgetClass, panel_rc, NULL);

    Widget buttons[MAX_I_ENTRIES];
    int btnCount = 0;
    Boolean adjustSize = True; // debug ("sizeButtons");
    FOR_EACH (BUTTON *, button, entries)
        if (btnCount == MAX_I_ENTRIES)
            break;
    if (strcmp (button->function, "f.row") == 0)
        {
        Widget sep = NULL;

        if (adjustSize)
            this->size_buttons (buttons, btnCount);

        adjustSize = strcmp (button->args[1], "")                == 0 ||
            strcmp (button->args[1], "-sizeAdjustible") == 0;

        if (strcmp (button->args[0], "-separator") == 0)
            sep = XtVaCreateManagedWidget("panelSeparator",
                                          xmSeparatorWidgetClass, panel_rc,
                                          NULL);

        if (strcmp (button->label, "") != 0)
            {
            XmString   str = XmStringCreateSimple (button->label);
            XtVaCreateManagedWidget ("panelRowName", xmLabelWidgetClass,
                                     panel_rc,
                                     XmNlabelString, str, NULL);
            XmStringFree(str);
            }

        panel_inner_rc = adjustSize
            ? XtVaCreateWidget ("panel_inner_rc",
                                xmFormWidgetClass, panel_rc,
                                NULL)
            : XtVaCreateWidget ("panel_inner_rc",
                                xmRowColumnWidgetClass, panel_rc,
                                XmNorientation, XmHORIZONTAL,
                                XmNentryAlignment, XmALIGNMENT_CENTER,
                                NULL);
        if (strcmp (button->args[1], "-sizeEqual") == 0)
            XtVaSetValues (panel_inner_rc, XmNpacking, XmPACK_COLUMN, NULL);

        btnCount = 0;

        if (!strcmp(button->args[2], "-group") && *button->args[3])
            {
            parent_interface->addButtonToGroup(button->args[3],
                                               panel_inner_rc);
            if (sep)
                parent_interface->addButtonToGroup(button->args[3], sep);
            }
        }
    else if (ltx_debug ("menuBarInPanel") &&
             (strcmp (button->function, "f.menu") == 0))
        {
        Widget panel_menubar = XmCreateMenuBar(panel_rc, const_cast<char *>("menuBarInPanel"),
                                               NULL, 0);
        XtManageChild (panel_menubar);  // gets mapped only when req'd
        signifyPopups (button);
        button->create_entry (panel_menubar, True);
        }
    else if (strcmp (button->function, "f.status") == 0)
        {
        Widget panelStatusTextField =
            XtVaCreateManagedWidget ("panelStatusTextField",
                                     xmTextFieldWidgetClass, panel_inner_rc,
                                     XmNeditable, False,
                                     XmNcursorPositionVisible, False,
                                     XmNhighlightThickness, 0,
                                     XmNnavigationType, XmNONE,
                                     NULL);

        buttons[btnCount++] = panelStatusTextField;
        if (btnCount == 1)
            XtManageChild (panel_inner_rc);

        StatusArea * newStatusArea = new StatusArea (button->label,
                                                     panelStatusTextField);
        this->parent_interface->statusAreaList->append (newStatusArea);
        }
    else
        {
        signifyPopups (button);
        buttons[btnCount++] = button->create_entry (panel_inner_rc, True);
        XtVaSetValues(buttons[btnCount-1],
                      XmNtraversalOn, True,
                      XmNnavigationType, XmTAB_GROUP,
                      XmNtopAttachment, XmATTACH_FORM,
                      XmNbottomAttachment, XmATTACH_FORM,
                      NULL);

        if (btnCount == 1)
	        XtManageChild (panel_inner_rc);
        }
    END_FOR_EACH

    if (adjustSize)
        this->size_buttons (buttons, btnCount);

    if (!multiPanelChild)
        this->instance_widget = panelFrame;
    else
        this->instance_widget = panel_rc;

    };


//-h- void PANEL_DEFN::post (TEXT * /*args*/[],
//                           COUNT /*arg_count*/,
//                           Widget /* w */,
//                           XtPointer)
//
void PANEL_DEFN::post (TEXT * /*args*/[],
                       COUNT /*arg_count*/,
                       Widget /* w */,
                       XtPointer)
    {
    TRACE trace = "PANEL_DEFN::post (TEXT * args[], COUNT arg_count, XEvent * /*event*/)";

    if (ltx_debug ("panel")) this->print ("Posting PANEL_DEFN:\n");

    this->parent_interface->panel_area->post (this->instance_widget);
    }
