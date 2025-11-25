//
// Revision History
// ~~~~~~~~~~~~~~~~
// 96-11-23    sgorin  Added print action.
// 96-11-08    sgorin  The text widget resource XmNautoShowCursorPosition must be
//                     True, so that scrolling will occur when the user drags
//                     through the text below the bottom visible line.  So that
//                     no scrolling occurs when text is appended, set the resource
//                     to False, append the text, and set the resource to True.
//                     appendText is no longer inline.
// 96-10-07 tomb   Resolve compilation messages reported by insight of
//                 insure++ 3.0 (SPR 9376).
// 96-08-03 sgorin SPR 9031. Vertical scroll bar callbacks are now added in
//                 EnableScrollPause() and not in the constructor, so that
//                 scroll pause feature is no longer available by default.
//                 Added inline ResumeScrolling(), so applications can override
//                 scroll pause.
//                 Made the following functions inline: ~OutputPad(), clearPad(),
//                 appendText(), appendTextWithNewLine(), isWidgetMember(),
// 96-07-31 sgorin Set XmNautoShowCursorPosition to False, so that
//                 XmTextInsert() won't scroll as it does with some
//                 versions of Motif.
// 96-07-30 sgorin SPR 9094: Handle MapNotify Events in vsb_resize_handler,
//                 so that the text widget will scroll correctly when it is
//                 not resized by the application after it is mapped.
// 96-05-29 sgorin Improve performance of the save function.
// 96-05-24 sgorin SPR 6817, 7570, 7641, 7756, 7837, 7899, 7994, 8306
//                 In vsb_resize_handler() set the text widget's top
//                 character to 0.  Then set it back to where it was.
//                 Now the user should always be able to set the vertical
//                 scroll bar to the bottom.  This bug may be fixed in
//                 Motif 1.2.4.
// 96-05-23 sgorin SPR 7093, 7449, 7257 - Add ability to stop scrolling when
//                the user moves the veritcal slider off the bottom.  Use
//                the scroll bar's TopOrBottom action to scroll only the
//                vertical scroll bar.  No longer moves the horizontal
//                scroll  bar.
// 96-04-25 shm   Added keyPress() and the event handler to catch the copy
//                key pressed on both Sun and Apollo keyboards.
// 96-04-04 inna  SPR 8587 - fixed compiler's warning messages.
// 23-Dec-94 sherryl added sts to ltx_fopen call in save method.
// 28-Oct-94 alb     implemented save methods
// 04-25-94 alski Added the appendFormattedText member.
// 03-10-94 judd  Added 'actionsAdded' and put XtAppAddActions back in.
//                There is a bug in the APOLLO libraries that trashes
//                the actions when they are added.  If we don't add them
//                more than once, things seem to work alright.
// 02-07-94 wendy commented out XtAppAddActions to get around runtime errors
// 02-03-94 alski Moved the static actions record here from the .hxx where it
//                shouldn't be.
// 11-04-93 alski Changed the name of the widget to Text from ScrolledText.
//

#include <stdio.h>
#include <Xm/Xm.h>
#include <Xm/Text.h>
#include <Xm/Separator.h>
#include <Xm/MenuShell.h>
#include <Xm/RowColumn.h>
#include <Xm/ScrolledW.h>
#include <Xm/Label.h>
#include <Xm/PushB.h>


#include <X11/keysym.h>
#if defined(LINUX_TARGET)
#include <X11/ap_keysym.h>
#endif

#include <stdarg.h>

#include "include/opad.hxx"
#include "include/errwout.hxx"
#include "include/xmtext.hxx"
#include "include/ltx_fopen.hxx"

static void keyPress(Widget w, XtPointer, XEvent *event, Boolean *);


void OutputPad::appendFormattedText (const char* szFmt, ...)
    {
    char szBuffer [4096];
    va_list	ap;

    va_start (ap, szFmt);
    vsprintf (szBuffer, szFmt, ap);
    va_end (ap);

    appendText (szBuffer);
    }

 OutputPad::OutputPad (Widget wParent, const char* szNameTemplate)
    {
    static XtTranslations text_parsed;
    char szName [1024];
    Arg args[2];

    if (!text_parsed)
        {
        XtActionsRec opadActions[] =
        {
            {(char *) "clearPad", (XtActionProc)clearPadAction},
            {(char *) "find",     (XtActionProc)findAction},
            {(char *) "tpad-print", (XtActionProc)print_action},
        };

        static const char translations[] =
            "Ctrl <Key>p: tpad-print()\n\
             ~Ctrl ~Meta Alt <Key>p: tpad-print()";

        XtAppAddActions (XtWidgetToApplicationContext (wParent),
                         opadActions, XtNumber(opadActions));
        text_parsed = XtParseTranslationTable(translations);
        }

    // Create the scrolled text widget.
    XtSetArg (args [0], XmNeditMode, XmMULTI_LINE_EDIT);
    XtSetArg (args [1], XmNeditable, False);
    sprintf (szName, "%sText", szNameTemplate);
    wText = XmCreateScrolledText (wParent, szName, args, XtNumber (args));
    XtOverrideTranslations(wText, text_parsed);
    XtManageChild (wText);

    XtVaSetValues (wText, XmNuserData, (XtPointer)this, NULL);

    XtVaSetValues(XtParent(wText),
                  XmNhighlightThickness, 0,
                  XmNnavigationType, XmNONE,
                  NULL);
    XtVaGetValues(XtParent(wText), XmNverticalScrollBar, &this->vsb, NULL);
    scroll_on = True;
    scroll_back = False;
    vsb_height = 0;
    XtAddEventHandler(vsb, StructureNotifyMask,
                      False,
                      (XtEventHandler) vsb_resize_handler, (XtPointer) this);

    //Adding event handler to catch the copy key press event.
    XtAddEventHandler (wText,KeyPressMask, False, keyPress, NULL);
    }


void OutputPad::EnableScrollPause(void)
    {
    // Add the vertical scroll bar callbacks, so the user can pause
    // scrolling.
	XtAddCallback(vsb, XmNdragCallback,
                  (XtCallbackProc) vsb_callback, (XtPointer) this);
	XtAddCallback(vsb, XmNincrementCallback,
                  (XtCallbackProc) vsb_callback, (XtPointer) this);
	XtAddCallback(vsb, XmNdecrementCallback,
                  (XtCallbackProc) vsb_callback, (XtPointer) this);
	XtAddCallback(vsb, XmNpageIncrementCallback,
                  (XtCallbackProc) vsb_callback, (XtPointer) this);
	XtAddCallback(vsb, XmNpageDecrementCallback,
                  (XtCallbackProc) vsb_callback, (XtPointer) this);
	XtAddCallback(vsb, XmNtoTopCallback,
                  (XtCallbackProc) vsb_callback, (XtPointer) this);
	XtAddCallback(vsb, XmNtoBottomCallback,
                  (XtCallbackProc) vsb_callback, (XtPointer) this);
    }


/*-h- static void keyPress(Widget w, XtPointer, XEvent *event, Boolean *)
 *
 * This processes the key pressed on the text widget. Only copy key is
 * considered here, since this is a non editable text widget.
 */
static void keyPress(Widget w, XtPointer, XEvent *event, Boolean *)
    {
    KeySym  keysym;
    TEXT    buf[16];

    buf[0] = '\0';

    XLookupString(&event->xkey, buf, 16, &keysym, NULL);

    switch (keysym)
        {
        case apXK_Copy:     // Apollo copy key
        case XK_L6:         // Sun copy key
            XmTextCopy(w, event->xkey.time);
            break;
        default:
            break;
        }
    }


void OutputPad::vsb_callback(Widget w, OutputPad *cd,
                             XmScrollBarCallbackStruct * cbs)
    {
	int slider_size, maximum;

    if (cbs->reason == XmCR_TO_BOTTOM)
        cd->scroll_on = True;
    else if (cbs->value &&
             ((cbs->reason == XmCR_DECREMENT) ||
             (cbs->reason == XmCR_PAGE_DECREMENT)))
        cd->scroll_on = False;
    else
        {
    	XtVaGetValues(w,
                      XmNsliderSize, &slider_size,
                      XmNmaximum, &maximum,
                      NULL);
        cd->scroll_on = ((cbs->value + slider_size + 1) >= maximum);
        }
    }


void OutputPad::scroll_to_bottom()
    {
    static XEvent event;

    if (scroll_on && ((event.xkey.window = XtWindow(vsb))))
        {
        if (!event.xkey.display)
            {
            event.xkey.type = KeyPress;
            event.xkey.send_event = False;
            event.xkey.display = XtDisplay(vsb);
            event.xkey.root = DefaultRootWindow(event.xkey.display);
            event.xkey.subwindow = None;
            event.xkey.same_screen = True;
            event.xkey.keycode =
                XKeysymToKeycode(event.xkey.display,
                                 XStringToKeysym("End"));
            }
        event.xkey.serial = NextRequest(event.xkey.display);
        event.xkey.time = CurrentTime;
        XtCallActionProc(vsb, "TopOrBottom", &event, NULL, 0);
#ifdef sun
        if (scroll_back)
            {
            char* p = XmTextGetString(wText);
            XmTextPosition pos = XmTextGetLastPosition(wText);
            if ((pos > 0) && (p[pos-1] == '\n'))
                XmTextScroll(wText, -1);
            XtFree(p);
            }
#endif
        }
    }


void OutputPad::vsb_resize_handler(Widget, OutputPad *cd, XEvent *ev,
                                   Boolean *)
{
    if (ev->type == ConfigureNotify)
    {
    	if (cd->vsb_height != ev->xconfigure.height)
	    {
            XmTextPosition top_pos = XmTextGetTopCharacter(cd->wText);
            XmTextSetTopCharacter(cd->wText, 0);
            XmTextSetTopCharacter(cd->wText, top_pos);
            cd->scroll_to_bottom();
	    }
	    cd->vsb_height = ev->xconfigure.height;
    }
    else if (ev->type == MapNotify) // SPR 9094 - work-around
    {
      	// If the text widget never gets resized, we make sure it scrolls
      	// to the bottom when it is mapped.
      	XmTextSetTopCharacter(cd->wText, 0);
        cd->scroll_to_bottom();
    }
}

void OutputPad::findAction (Widget, XtPointer, XmAnyCallbackStruct *)
    {
    printf ("In OutputPad::findAction (Widget, XtPointer, XmAnyCallbackStruct *)");
    }


void OutputPad::clearPadAction (Widget w, XtPointer, XmAnyCallbackStruct *)
    {
    OutputPad    *cpp_this;

    XtVaGetValues (w, XmNuserData, &cpp_this, NULL);
    cpp_this->clearPad ();
    }


void OutputPad::print_action (Widget w, XEvent *, String *, Cardinal *)
    {
    OutputPad    *cpp_this;

    XtVaGetValues (w, XmNuserData, &cpp_this, NULL);
    cpp_this->print();
    }


Boolean OutputPad::find (String pszSearchText, Boolean bCaseSensitive,
                         Boolean bForward, Boolean bSelect)
    {
    return (xmtextFindText (wText, pszSearchText, bCaseSensitive, bForward,
                            bSelect));
    }


/*-h-   Boolean save (filename, sts)
 *      TEXT *filename        -- file to save to
 *      STS &sts              -- error object
 *
 *  Saves contents of transcript pad to named file.  If there is a selection
 *  range, only this is saved and function returns True.  Otherwise whole pad
 *  is saved and function returns False.
 */

Boolean OutputPad::save (TEXT *filename, STS &sts)
    {
    XmTextPosition start, end;

    if (XmTextGetSelectionPosition (wText, &start, &end) && start != end)
        {
        ErrorWidgetOutput popup(wText);
        const char* save_sel = "Save Selected Text";
        const char* save_all = "Save All Text";

        const char *result = popup.questionError(
            "Saving Text", ERR_INFO,
            "Text is currently selected.\n\n"
            "Do you wish to save the selected text, or save all text?",
            save_sel, save_all, NULL, save_all);

        if (strcmp(result, save_sel) == 0)
            {
            save (filename, start, end, sts);
            return True;
            }
        }

    save (filename, 0, XmTextGetLastPosition (wText), sts);
    return False;
    }


/*-h-   void save (filename, start, end, sts)
 *      TEXT *filename        -- file to save to
 *      XmTextPosition start  -- where to start the save
 *      XmTextPosition end    -- where to end the save
 *
 *  Saves the contents of the pad starting at character 'start' and
 *  ending with character 'end'.  Errors returned in sts.
 */

void OutputPad::save (TEXT *filename, XmTextPosition start,
                      XmTextPosition end, STS &sts)
    {
    if (!filename)
        {
        sts.error (STS_ERROR, "No filename.");
        return;
        }

    XmTextPosition lastpos = XmTextGetLastPosition(wText);
    if ((start >= end) || (start < 0) || (start >= lastpos) ||
        (end > lastpos))
        {
        sts.error (STS_ERROR, "Invalid text positions specified.");
        return;
        }

    FILE *file = ltx_fopen (filename, "w", sts);
    if (!file)
        {
        sts.error (STS_ERROR, "Could not open %s for writing.", filename);
        return;
        }


    String contents = XmTextGetString(wText);

    fwrite (contents+start, (size_t)(end-start), 1, file);
    fclose (file);

    XtFree (contents);

    }


void OutputPad::appendText (const char *szText)
    {
    // Disable scroll while text is added.
    XtVaSetValues(wText, XmNautoShowCursorPosition, False, NULL);

    // I hope to god that these Motif routines do NOT modify the strings
    // passed to them... why they're not declared 'const'... I don't know.
    XmTextInsert(wText, XmTextGetLastPosition(wText), (char *)szText);

    scroll_to_bottom();
    XtVaSetValues(wText, XmNautoShowCursorPosition, True, NULL);
    }
