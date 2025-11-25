#ifndef _OPAD_HXX_
#define _OPAD_HXX_

#ifdef CLASSDOC

REVISION HISTORY

    98-07-27    val     Make class derivable for new class in dataviewer that
                           talks to the hold screen button&scrollbar.
    96-11-23    sgorin  Add printing.
    96-11-08    sgorin  Move appendText to opad.cxx; it is no longer inline.
    96-08-03   sgorin   SPR 9031 - Add EnableScrollPause() and
                        ResumeScrolling().
                        Made the following functions inline: ~OutputPad(),
                        clearPad(), appendText(), appendTextWithNewLine(),
                        isWidgetMember().
                        clearPad() now calls ResumeScrolling().
    96-05-23   sgorin   SPR 7093, 7449, 7257 - Add ability to stop scrolling
                        when the user moves the veritcal slider off the bottom.
    28-Oct-94   alb     added save methods
    02-03-94    alski   Moved the actions record to the .cxx file where it
                        belongs.
    11-04-93    alski   Changed the widget name from ScrolledText to Text.
    10-06-93    judd    Stripped *WidgetType suffix.
    10-05-93    judd    Converting to use userConfig menus.
    10-01-93    Alski	Added the appendFormattedText method.
    06-29-93	Alski	Added the isWidgetMember function.
    06-23-93	Alski	Made the scrolled text widget that is created for the
			output be created as a multiline text. This allows the
			user to set the number of rows and columns from a
			resource file.
    06-23-93    Alski   Big Bang!

NAME
    OutputPad

BASE CLASSES
    None

SYNOPSIS
    See class definition.

DATA TYPES
    OutputPad

DESCRIPTION
        The output pad is a specialized text widget that will position itself
    to what ever text is appended. The text can not be edited.
	Although the text widget is available, it is recommended that you make
    use of the append member functions since they do more than just append the
    text.

CALLBACKS
    vsb_callback

ACTIONS
    clearPad
    find

EXAMPLES
    main ()
    {
    OutputPad	*opad;

    wTopLevel = XtAppInitialize (...);
    wMainWindow = XtCreateManagedWidget ("main", xmMainWindowWidgetClass,
						      	 wTopLevel, ...);
    opad = new OutputPad (wMainWindow, "Output");
    XtAppMainLoop (...);
    }

SEE ALSO
    XmText
    XmScrolledWindow

KEYWORDS
    OutputPad

#endif /* CLASSDOC */

#include <stdio.h>
#include <Xm/Xm.h>
#include <Xm/Text.h>

#include "include/ltxprint.hxx"
#include "include/printer_chooser.hxx"

// The maximum output buffer size allowed in the appendFormattedText member.
const int OPAD_FORMATTED_OUTPUT_MAX = 4096;

class OutputPad
{
public:

    // Class Functions

    //  The constructor will create the text widget as a child of the
    //  specified parent widget. The name for the text widget is
    //  derived from the name template as follows:
    //  1) <name>Text (XmScrolledWindow + XmText)
    OutputPad (Widget wParent, const char* szNameTemplate);


    virtual ~OutputPad ()
    {
        // Destroy the widgets.
        XtDestroyWidget (wText);
    }

    // Allows the user to stop vertical scrolling by moving the slider
    // off the bottom and to re-enable it by moving the slider to the
    // bottom.  Initially this capability is disabled.
    virtual void EnableScrollPause(void);


	// Allows the application to re-enable scrolling.
    virtual void ResumeScrolling(void)
    {
        scroll_on = True;
    }


    //  Clear out the contents of the text widget.
    virtual void clearPad (void)
    {
         XmTextSetString (wText, const_cast<char *>(""));
         ResumeScrolling();
    }

    //  Find the specified text in a case sensitive/insensitive search,
    //  going forward/backward and select/goto it. This is a simple wrapper
    //  for a generic XmText searching function.
    virtual Boolean find (String pszSearchText, Boolean bCaseSensitive,
                  Boolean bForward, Boolean bSelect);


    // Text Manipulation Functions.
    virtual void appendText (const char *szText);

    //  Append the text and a new line to the end of the contents of the
    //  text widget. The function will scroll to the proper position.
    virtual void appendTextWithNewLine (const char *szText)
    {
        appendText (szText);
        appendText ("\n");
    }

	//  Append the text in a printf style manner. The format string should
    //  conform to the printf format. The output text must not exceed
    //  OPAD_FORMATTED_OUTPUT_MAX.
    virtual void appendFormattedText (const char* szFmt, ...);


    //  Choose a printer and print the output pad
    virtual void print()
    {
    printer_chooser(wText,
                    NULL,
                    "Print Transcript Pad",
                    (PrinterChosenProc) print_tpad,
                    this);
    }


    //  Print the output pad to the specified printer
    virtual void print(char *printer)
    {
    STS sts;
    char tmp[15] = "/tmp/XXXXXX";
    INT itmp = mkstemp(tmp);
    if(itmp == -1)
        {
        fprintf(stderr, "Opad Error: Printing cancelled.  Cannot create a temp file!\n");
        return;
        }

    save(tmp, sts);
    if (sts.ok())
      {
        ltxprint_text(printer, tmp, sts);
      }
    
    close(itmp);

    // We can't unlink the tmp file here because the printing is happening
    // in the background and the link may be removed before the print happens.
    // unlink(tmp);
    }


    // Call the class print method.
    static void print_tpad(void *data, char *printer)
    {
    ((OutputPad *) data)->print(printer);
    }


    //  Saves output pad contents to named file.  Version 1 saves whole pad.
    //  Version 2 saves region of pad.  Version 1 will save only selected text
    //  if selection range exists.  Returns True if selection saved and False
    //  if whole pad saved. Errors returned in sts.
    virtual Boolean save(TEXT *filename, STS &sts);


    virtual void save(TEXT *filename, XmTextPosition start, XmTextPosition end,
              STS &sts);

    // Widget Check
    //  Returns a boolean indicating if the specified widget is one that
    //  was created as part of the class.
    virtual Boolean isWidgetMember (Widget w)
    {
        return (wText == w);
    }

    virtual void enableScrollBack()
    { scroll_back = True; }

    // The Widgets
    Widget wText;

    // Widget Action Callbacks
    static void clearPadAction(Widget w, XtPointer cd,
                                      XmAnyCallbackStruct *cbs);
    static void findAction(Widget w, XtPointer cd,
                                  XmAnyCallbackStruct *cbs);

protected:  // to make it possible to derive this class 

    Widget vsb;        /* Vertical scroll bar widget id. */
    int vsb_height;    /* Height of vertical scroll bar */
    Boolean scroll_on; /* Vertical scrolling enabled flag.  Set to True
                        * initially.  Set to False when the operator moves
                        * the slider off the bottom.  Set to True when
                        * the operator moves the slider to the bottom.
                        */
    Boolean scroll_back;
    virtual void scroll_to_bottom();

private:

    static void vsb_callback(Widget w, OutputPad *cd,
                             XmScrollBarCallbackStruct * cbs);
    static void vsb_resize_handler(Widget, OutputPad *cd, XEvent *ev,
                                   Boolean *);
    static void print_action(Widget w, XEvent *, String *args, Cardinal *);

};

#endif //_OPAD_HXX_
