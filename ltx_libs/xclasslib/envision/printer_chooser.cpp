//
// Revision History
// 97-04-24    sgorin  SPR 10289: When there are no printers, printer_chooser()
//                     seeds the text window with the default printer, if any.
//                     It no longer tries to unmanage the list widget, because
//                     motif1.2 does not display it properly.
// 96-11-23    sgorin  Created


#include <Xm/List.h>
#include <Xm/SelectioB.h>
#include <Xm/Protocols.h>
#include <Xm/AtomMgr.h>
#include <Xm/Text.h>
#include <Xm/RowColumn.h>
#include <Xm/Label.h>
#include <Xm/ToggleB.h>


#include "include/hourglass_cursor.hxx"
#include "include/ltxprint.hxx"
#include "include/printer_chooser.hxx"

void dummy_cb(Widget, XtPointer, XtPointer)
{
}

typedef enum
    {
        Chosen,
        Canceled
    } CallbackReason;


static PrinterChosenProc print_rtn;
static void *print_data;
static Widget chooser;
static Widget portrait, landscape;
static char print_opts[1024];
static Widget list;

Boolean destroy_printer_chooser (XtPointer)
{
	XtDestroyWidget(chooser);
	chooser = 0;
	return true;
}


static void printer_chooser_callback(Widget, XtPointer reason, XtPointer cbs)
    {
    intptr_t cbr = reinterpret_cast<intptr_t>(reason);
    switch ((CallbackReason)cbr)
        {
        case Chosen:
            char *printer;
            XmStringGetLtoR(((XmSelectionBoxCallbackStruct *)cbs)->value,
                            XmSTRING_DEFAULT_CHARSET,
                            &printer);

            sprintf (print_opts, "%s=", LTXPRINT_TEXT_ENV);
            if (portrait && XmToggleButtonGetState(portrait))
                strcat (print_opts, LTXPRINT_TEXT_PORT);
            else if (landscape && XmToggleButtonGetState(landscape))
                strcat (print_opts, LTXPRINT_TEXT_LAND);
            putenv (print_opts);

            print_rtn(print_data, printer);
            break;

        case Canceled:
            break;
        }

    XtAppAddWorkProc (XtWidgetToApplicationContext(chooser), destroy_printer_chooser, NULL);    
    }

//extern "C"
//{
static void add_printer(char *printer)
    {
    XmString string = XmStringCreateSimple(printer);
    XmListAddItem(list, string, 0);
    XmStringFree(string);
    }
//} //end extern "C"

void printer_chooser(Widget parent, XEvent *, const char *shell_title,
                     PrinterChosenProc print,
                     void *data, Boolean show_options)
    {
    print_rtn = print;
    print_data = data;
    int default_printer_pos;
    Widget toplevel;

    for (toplevel = parent; 
         !XtIsTopLevelShell(toplevel);
         toplevel = XtParent(toplevel));
    put_hourglass(toplevel);

    if (chooser)
        XtDestroyWidget(chooser);

    chooser = XmCreateSelectionDialog(parent, (char *) "PrinterChooser", 0, 0);
    XmAddWMProtocolCallback(XtParent(chooser),
                            XmInternAtom(XtDisplay(parent),
                                         (char *) "WM_DELETE_WINDOW",
                                         False),
                            printer_chooser_callback,
                            (XtPointer) Canceled);
    list = XmSelectionBoxGetChild(chooser, XmDIALOG_LIST);
    XmString list_string = XmStringCreateSimple((char *) "Printers:");
    XmString select_string = XmStringCreateSimple((char *) "Selected Printer:");
    XtVaSetValues(chooser,
                  XmNlistLabelString, list_string,
                  XmNselectionLabelString, select_string,
                  NULL);
    XmStringFree(list_string);
    XmStringFree(select_string);
    XtUnmanageChild(XmSelectionBoxGetChild(chooser, XmDIALOG_APPLY_BUTTON));
    XtUnmanageChild(XmSelectionBoxGetChild(chooser, XmDIALOG_HELP_BUTTON));

    if (show_options)
        {
        Widget box = XmCreateRadioBox (chooser, (char *) "printOptionsBox", 0, 0);
        XtVaSetValues (box,
                       XmNmarginHeight, 0,
                       XmNmarginWidth, 0,
                       XmNorientation, XmVERTICAL,
                       XmNadjustMargin, False,
                       XmNisHomogeneous, False,
                       XmNspacing, 0,
                       NULL);
        XtManageChild (box);

        XmString toggle_label;

        Widget label = XmCreateLabel (box, (char *) "printOptionsLabel", 0, 0);
        toggle_label = XmStringCreateSimple ((char *) "Orientation:");
        XtVaSetValues (label, XmNlabelString, toggle_label, NULL);
        XmStringFree (toggle_label);
        XtManageChild (label);

        Widget def = XmCreateToggleButton (box, (char *) "printDefaultButton", 0, 0);
        toggle_label = XmStringCreateSimple ((char *) "Printer Default");
        XtVaSetValues (def, XmNlabelString, toggle_label, NULL);
        XmStringFree (toggle_label);
	    XtAddCallback (def, XmNvalueChangedCallback, dummy_cb, NULL);   // for AGUT
        XtManageChild (def);

        portrait = XmCreateToggleButton (box, (char *) "portraitButton", 0, 0);
        toggle_label = XmStringCreateSimple ((char *) "Portrait");
        XtVaSetValues (portrait, XmNlabelString, toggle_label, NULL);
        XmStringFree (toggle_label);
	    XtAddCallback (portrait, XmNvalueChangedCallback, dummy_cb, NULL);   // for AGUT
        XtManageChild (portrait);

        landscape = XmCreateToggleButton (box, (char *) "landscapeButton", 0, 0);
        toggle_label = XmStringCreateSimple ((char *) "Landscape");
        XtVaSetValues (landscape, XmNlabelString, toggle_label, NULL);
        XmStringFree (toggle_label);
	    XtAddCallback (landscape, XmNvalueChangedCallback, dummy_cb, NULL);   // for AGUT
        XtManageChild (landscape);

        char *opts = getenv(LTXPRINT_TEXT_ENV);
        if (opts && (strcmp(opts, LTXPRINT_TEXT_PORT) == 0))
            XmToggleButtonSetState (portrait, True, True);
        else if (opts && (strcmp(opts, LTXPRINT_TEXT_LAND) == 0))
            XmToggleButtonSetState (landscape, True, True);
        else
            XmToggleButtonSetState (def, True, True);
        }
    else
        portrait = landscape = NULL;

    XtAddCallback(chooser, XmNokCallback,
                  printer_chooser_callback, (XtPointer) Chosen);
    XtAddCallback(chooser, XmNcancelCallback,
                  printer_chooser_callback, (XtPointer) Canceled);

    XtVaSetValues(XtParent(chooser), XmNtitle, (char*)shell_title, NULL);
    int count = ltxprint_printer_list(add_printer, &default_printer_pos);
    if (!count)
        {
        char *p = ltxprint_default_printer();
        if (p)
            {
            Widget text = XmSelectionBoxGetChild(chooser, XmDIALOG_TEXT);
            XmTextSetString(text, p);
            XmTextSetInsertionPosition(text, XmTextGetLastPosition(text));
            }
        }
    else
        {
        XmListSelectPos(list, default_printer_pos, True);
        XmListSetPos(list, default_printer_pos);
        }

    XtManageChild(chooser);

    take_hourglass(toplevel);
    }
