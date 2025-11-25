// Revision History
//
// 96-11-06    sgorin  Created
//



#include <Xm/Xm.h>
#include <Xm/TextF.h>
#include <Xm/Text.h>

#include <X11/keysym.h>
#if defined(LINUX_TARGET)
#include <X11/ap_keysym.h>
#endif




//-h- static Boolean enable_edit(XtPointer w) 
// 
//       w - Widget ID
//  Work proc to set the text widget editable after the copy.

static Boolean enable_edit(XtPointer w)
    {
    XtVaSetValues((Widget) w,
                  XmNeditable, True,
                  NULL);
    return True;
    }



//-h- static void disable_edit(Widget w, XEvent *, String *, Cardinal *) 
// 
//       w - Widget ID
//  Action routine disables editing and adds a work proc to enable it
//  after the copy

static void disable_edit(Widget w, XEvent *, String *, Cardinal *)
    {
    XtVaSetValues(w,
                  XmNeditable, False,
                  NULL);
    XtAppAddWorkProc(XtWidgetToApplicationContext(w), enable_edit, 0);
    }


//-h- static void key_press_handler(Widget w, XtPointer, XEvent *event) 
// 
//       w      - Widget ID
//       *event - KeyPress event
//  KeyPress event handler

static void key_press_handler(Widget w, XtPointer, XEvent *event, Boolean *)
    {
    KeySym keysym;
    char buf[16];
    
    buf[0] = '\0';
    XLookupString(&event->xkey, buf, 16, &keysym, NULL);

    if (keysym == apXK_Copy)
        {
        // On the Apollo Copy does a cut.  The work-around is to set the
        // text widget non editable before doing the copy.
        // The editable resource is set back to True from a workproc.
        XtVaSetValues(w,
                      XmNeditable, False,
                      NULL);
        XmTextCopy(w, event->xkey.time);
        XtAppAddWorkProc(XtWidgetToApplicationContext(w), enable_edit, 0);
        }
    //SPR 11953 - paste key double trouble
//     else if (keysym == XK_L8)
//         {
//         // Setting a translation for the Sun Paste key doesn't work,
//         // so do the paste here.
//         XmTextPaste(w);
//         }
    }

//-h- void AddTextActions(Widget w) 
// 
//       w - specifies the to get the actions
// Sets standard text/textfield actions for both sun and apollo keyboards.
// Adds a keypress event handler that handles the sun copy key and deals with
// abberations of the apollo copy key.
void AddTextActions(Widget w)
    {
    static XtTranslations text_parsed;

    if (!text_parsed)
        {
        XtActionsRec actions[] =
        {
            {(char *) "ltx-disable-edit", (XtActionProc) disable_edit},
        };
        int num_actions = sizeof(actions) / sizeof(actions[0]);

        // L6 is the Sun Copy key.
        // L10 is the Sun Cut key.  apCut is the Apollo cut key.
        // Shift Insert is the Apollo Ins key.
        static char translations[] =
            "<Key>L6: copy-clipboard()\n\
             <Key>L10: cut-clipboard()\n\
             <Key>apCut: cut-clipboard()\n\
             Shift ~Meta ~Alt <Key>Insert: ltx-disable-edit()\n\
             Ctrl ~Shift ~Meta ~Alt <Key>u: delete-to-start-of-line()\n\
             <Key>apLineDel: delete-to-start-of-line() delete-to-end-of-line()\n\
             ~Ctrl Shift ~Meta ~Alt <Key>Delete: delete-to-start-of-line() delete-to-end-of-line()\n\
             ~Ctrl Shift ~Meta ~Alt <Key>Delete: delete-next-character()";

        XtAppAddActions(XtWidgetToApplicationContext(w), actions, num_actions);
        text_parsed = XtParseTranslationTable(translations);
        }

    XtOverrideTranslations(w, text_parsed);

    XtAddEventHandler (w, KeyPressMask, False, key_press_handler, 0);

    }

