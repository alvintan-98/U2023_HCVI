//  Revision History:
//
//  99-04-06    jhj     LTXun02613:
//                        Added valueChangedCallback() to handle carriage
//                        returns being pasted into the text widget (this
//                        should cause a command to activate).
//  96-11-07    sgorin  SPR 9501: Moved support for actions to text.cxx.
//                      Call AddTextActions().
//                      Replaced text field widget with text widget.
//  96-10-23    sgorin  Added support for a hook procedure to support tif
//                      upgrade.
//                      Replaced tabs with spaces.
//                      Indented according to the LTX standard.
//  96-10-07    tomb    Resolve compilation messages reported by insight of
//                      insure++ 3.0 (SPR 9376).
//  96-07-10    sgorin  Added support for Again and Del keys per SPR 8886.
//                      Added translations for SUN Copy (L6) and Cut (L10)
//                      keys.  Added translation for Apollo Ins key, so it
//                      no longer inserts garbage.  Added again(), an action
//                      routine that inserts the string saved when the input
//                      pad was last activated into the input pad text field.
//                      keyPress() now only handles the Apollo Copy key and
//                      the Sun Paste key.  activate() now saves the contents
//                      of the input pad for use by the Again feature.  The
//                      contents is not saved when it is "again" (case-
//                      insensitive).  The destructor frees the again string.
//  96-05-31    shm     Added case statement for Del key on APOLLO keyboard.
//  96-04-25    shm     Added keyPress(), setEditable, and the event handler
//                      to make the cut, copy, and paste keys work on both
//                      Sun and Apollo keyboards.
//  13-Sep-95   dano    Added changePixmap method.
//  27-Oct-94   alb     added noclear method, clear_text member
//  93-Aug-24   judd    Changed InputCallbackType to XtCallbackProc
//              and added client_data.
//  93-???-??   alski   Big bang!!!
//
#include <Xm/Xm.h>
#include <Xm/Form.h>
#include <Xm/Text.h>
#include <Xm/Label.h>

#include "include/ipad.hxx"
#include "include/ltx_std.h"
#include "include/text.hxx"
#include "xclasslib/logo_label.hxx"

 InputPad::InputPad (Widget wParent,
                                const char* szNameTemplate,
                                XtCallbackProc icbt,
                                XtPointer client_data,
                                String szLabel,
                                Widget (*hook_proc) (const InputPad *pad,
                                                     const char* class_prefix,
                                                     Boolean *manage_text))
    {
    static XtTranslations text_parsed;

    char szName [1024];
    Boolean manage_text = True;

    // Create the form widget.
    sprintf (szName, "%sForm", szNameTemplate);
    wForm = XtVaCreateManagedWidget (szName,
                                     xmFormWidgetClass, wParent,
                                     NULL);

    if (hook_proc)
        wLabel = (hook_proc) (this, szNameTemplate, &manage_text);
    else
        {
        // Create the label.
        sprintf (szName, "%sLabel", szNameTemplate);
        if (szLabel == NULL)
            {
            // Create the LTX logo label.
            wLabel = logoLabel(wForm);
            XtVaSetValues(wLabel,
                          XmNleftAttachment, XmATTACH_FORM,
                          XmNtopAttachment, XmATTACH_FORM,
                          XmNbottomAttachment, XmATTACH_FORM,
                          NULL);
            }
        else
            {
            XmString    xmsLabel;

            xmsLabel = XmStringCreateSimple (szLabel);
            wLabel =
                XtVaCreateManagedWidget (szName,
                                         xmLabelWidgetClass, wForm,
                                         XmNlabelString, xmsLabel,
                                         XmNleftAttachment, XmATTACH_FORM,
                                         XmNtopAttachment, XmATTACH_FORM,
                                         XmNbottomAttachment, XmATTACH_FORM,
                                         XmNrightAttachment, XmATTACH_NONE,
                                         NULL);
            XmStringFree (xmsLabel);
            }
        }

    // Create the text field.
    sprintf (szName, "%sTextField", szNameTemplate);
    wTextField =
        XtVaCreateWidget (szName,
                          xmTextWidgetClass, wForm,
                          XmNleftAttachment, XmATTACH_WIDGET,
                          XmNleftWidget, wLabel,
                          XmNtopAttachment, XmATTACH_FORM,
                          XmNrightAttachment, XmATTACH_FORM,
                          XmNuserData, this,
                          NULL);
    Dimension logo_height, text_height;
    XtVaGetValues(wLabel, XmNheight, &logo_height, NULL);
    XtVaGetValues(wTextField, XmNheight, &text_height, NULL);
    int offset = (logo_height - text_height) / 2;
    XtVaSetValues(wTextField,
                  XmNtopAttachment, XmATTACH_OPPOSITE_WIDGET,
                  XmNtopWidget, wLabel,
                  XmNtopOffset, offset,
                  NULL);
    if (manage_text)
        XtManageChild(wTextField);

    if (!text_parsed)
        {
        XtActionsRec actions[] =
        {
            {(char *) "ipad-again", (XtActionProc) again},
        };
        int num_actions = sizeof(actions) / sizeof(actions[0]);

        // Redo is the Apollo Again key.  F12 is the Sun Again key.
        static char translations[] =
            "<Key>Redo: ipad-again(redo)\n\
             <Key>F12: ipad-again(F12)";

        XtAppAddActions(XtWidgetToApplicationContext(wParent),
                        actions, num_actions);
        text_parsed = XtParseTranslationTable(translations);
        }

    XtOverrideTranslations(wTextField, text_parsed);
    AddTextActions(wTextField);

    // Set the owners callback.
    icb = icbt;
    clientData = client_data;

    // Setup the default input.
    bAcceptInput = True;

    clear_text = True;
    activate_string = NULL;
    disable_again = False;

    // Add the callback
    XtAddCallback (wTextField, XmNactivateCallback,
                   (XtCallbackProc) activateCallback, (XtPointer) this);
    XtAddCallback (wTextField, XmNvalueChangedCallback,
                   (XtCallbackProc) valueChangedCallback, (XtPointer) this);
    }


void InputPad::again(Widget w, XEvent *, String *, Cardinal *)
    {
    InputPad *ip;

    XtVaGetValues(w,
                  XmNuserData, &ip,
                  NULL);
    if (ip->activate_string)
        XmTextInsert(w, XmTextGetInsertionPosition(w), ip->activate_string);
    }


Boolean InputPad::activate (VOID)
    {
    if (bAcceptInput)
        {
        // Send the string to the input handler.
        char *s = XmTextGetString (wTextField);
        icb (wTextField, s, clientData);

        // Clear the input.
        if (clear_text)
            {
            if (activate_string)
                XtFree (activate_string);
            activate_string = s;
            XmTextSetString (wTextField, (char *) "");
            }
        else
            {
            XtFree(s);
            clear_text = True;
            }

        return (True);
        }
    else
        {
        // Ring the bell since we didn't process it.
        XBell (XtDisplay (wForm), 100);

        return (False);
        }
    }

 InputPad::~InputPad ()
    {
    if (activate_string)
        XtFree (activate_string);
    // Destroy the widgets.
    XtDestroyWidget (wForm);
    }


void InputPad::valueChangedCallback (Widget, XtPointer cd, XmAnyCallbackStruct*)
{
    InputPad *cpp_this;                 // pointer to class
    char     *txt;                      // text from text widget
    char     *nl;                       // pointer to newline
    char     *cmd;                      // pointer to command

//
//  get the class and the text
//
    cpp_this = (InputPad *)cd;
    txt = XmTextGetString (cpp_this->wTextField);

//
//  search the text for newlines copied in during a paste operation
//  (the only way newlines are put into an XmText widget
//  in single-line-edit mode)
//
    cmd = txt;
    while ((nl = strchr(cmd, '\n')) != NULL) {

//
//      nul terminate the command, put it in the text widget, and activate
//
        *nl = '\0';
        XmTextSetString (cpp_this->wTextField, cmd);
        cpp_this->activate();

//
//      skip past the newline to the beginning of the next command
//
        cmd = ++nl;

    } // end while

//
//  if any text is remaining, put it back into the text widget
//
    if ((cmd != txt) && (strlen(cmd) > 0)) {
        XmTextSetString (cpp_this->wTextField, cmd);
    } // end if

//
//  free the original text
//
    XtFree (txt);
}


void InputPad::activateCallback (Widget, XtPointer cd, XmAnyCallbackStruct *)
    {
    InputPad    *cpp_this = (InputPad *) cd;

    // Call the activate.
    cpp_this->activate ();
    }
