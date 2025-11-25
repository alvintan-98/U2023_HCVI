/* This source file is the Property of LTX Corporation    */
/*    Copyright 1991 LTX Corporation, Westwood, MA        */
/*               All rights reserved                      */

#ifdef CLASS_DOC

NAME  
    HELP_WIDGET	- manages the display of help text within individual windows

SYNOPSIS 

    CTOR  HELP_WIDGET (Widget parent_id, TEXT * dir, TEXT * sfx, 
		       ERRORS & err_ref, XmFontList fnt = NULL);
    VOID  displayFile (TEXT * file_name);
    VOID  displayText (TEXT * help_text);

    ------------------------------------------------------------------------

    HELP_WIDGET * help_widget;

    VOID displayHelpProc (Widget, TEXT *, XtPointer); // pre-casted as XtCallbackProc
    VOID displayWidgetHelp (Widget widget);
    VOID displayContextHelp (Widget top_level);
 
DESCRIPTION
    An instance of the HELP_WIDGET class is used to manage a help system for an
    application.  Help information is normally stored in files.  A help file is displayed
    via the 'displayFile' method.  Help information can also be displayed from a string
    via the 'displayText' method.

    The semantics of a HELP_WIDGET demand that there be only one instance per application.
    For ease of programming, the global pointer 'help_widget' should be set to the one 
    instance you create.  (See examples.)

    The routines 'displayHelpProc', 'displayWidgetHelp', and 'displayContextHelp'
    are C interfaces to be used in conjunction with X code to interface with the
    help manager.  These routines can only be used after 'help_widget' has been set.

METHODS
    CTOR HELP_WIDGET (Widget parent_id, TEXT * dir, TEXT *sfx, 
	              ERRORS & err_ref, XmFontList fnt = NULL);
        Creates a manager widget for displaying help.  The constructor creates no
        visible objects but future calls to the 'display*' methods do.

            parent_id - parent widget for the help windows
            dir       - directory name where standard help files are found
    	    sfx       - suffix found on help files
            err_ref   - application error handler
    	    fnt       - font to use for help text; passing NULL defaults to application font
    
    VOID displayFile (TEXT * file_name);
        Creates and pops up a help window.  The contents of the file denoted by the
        concatenation `dir`/`file_name`.`sfx` will be displayed as the text of
        the help window.  The font used to display the text is `fnt`.

            file_name - name of file used in generating full pathname (should not 
	                include suffix)

    VOID display (TEXT * help_text);
        Creates and pops up a help window.  The string `help_text` will be
        displayed as the text of the help window.  The font used to display the text is `fnt`.

            help_text - string containing the text to be displayed; newlines are allowed

    --------------------------------------------------------------------------------------------

    The remaining definitions are not members but are used in conjunction with a HELP_WIDGET.

    VOID displayHelpProc (Widget, TEXT * helpText, XtPointer); // pre-casted as XtCallbackProc
        When programming a Motif interface, one often wishes to register a callback for 
        XmNhelpCallback.  This routine effectively accepts a TEXT parameter signifying the 
        text to be displayed in a help window managed by a HELP_WIDGET.  In essence, this 
    	routine is simply a front to determine whether to call the 'displayFile' or 
        'displayText' method of 'help_widget'. (See examples.)  

            helpText - text of help information: if first character is '@', then the remaining
                       text is treated as a filename; otherwise, the helpText itself is displayed.
    	    	       See 'displayFile' for a discussion of how the filename is formatted into a 
    	    	       full pathname which is used to identify the real file containing the help 
    	    	       information.
      
    VOID displayWidgetHelp (Widget widget)
        Displays the help information stored "nearest" to the widget 'widget'.  "Nearest" 
        is determined by traversing up from 'widget' through its ancestors looking for the 
        first widget with help callbacks installed.

            widget - the widget whose "nearest" help information is desired

    VOID displayContextHelp (Widget top_level)
        Turns the cursor into a question cursor whereupon the user is expected to select 
        an entity in the user interface by pressing BSelect over some widget.  The "nearest" 
        information for the chosen widget is then displayed.  (See 'displayWidgetHelp' for 
        a discussion of "nearest".)

            top_level - top level shell in which interaction occurs

EXAMPLES

    Widget top_level = XtAppInitialize (...);

    ERRORS errors (...);
    const char *temp = ltx_transform_path("/ltx/help");
    help_widget = new HELP_WIDGET (top_level, temp, "hlp", errors);

    help_widget->displayFile ("led");  // Displays "/ltx/help/led.hlp" in a help window.
    help_widget->displayText ("This is the help text for\nsome widget.");  
                                       // Displays 2-line message in a help window.
    delete [] temp;

    const Widget btn = XmCreatePushButton (...);
    /*  The next callback will cause the help information to appear whenever
     *	the user pushes the Help key when the focus is on the 'btn' widget.
     */
    XtAddCallback (btn, XmNhelpCallback, displayHelpProc, 
                   (XtPointer)"This is the help text for the 'btn' widget.");

    /*  The next line explicitly shows the help information associated with 'btn'.  */
    displayWidgetHelp (btn);

KEY_WORDS
    HELP_WIDGET

REVISION HISTORY
    10/21/91	judd	Added extern to global 'help_widget'.

    	    	        Added support routines 'displayHelpProc', 'displayContextHelp',
    	                and 'displayWidgetHelp'.

                        Deleted 'application_context' parameter.

    09/27/91	judd	Deleted use of "levels": user vs. application vs. LED.
                        Changed former HLP_WINS struct into HELP_WINDOW class and
                        moved it inside of help.cxx file since it is internal
                        to the use of HELP_WIDGET.  Corrected the documentation
                        and added EXAMPLES section.  Changed 'display' method
                        to 'displayFile' and added 'displayText'.

    05/08/91    Ruth    Initial coding

#endif // CLASS_DOC 

#ifndef HELP_HXX
#define HELP_HXX    


#include "include/helpmgr.hxx"

#include <Xm/Xm.h>

extern HelpManager * helpMgr;

class HELP_WIDGET 
    {
    public:
        CTOR HELP_WIDGET (Widget parent_id, TEXT * appName, TEXT * dir)
	{
	helpMgr = new HelpManager (appName, dir, (TEXT *) ".hlp", new HelpWidgetOutput (parent_id));
	};
    };

#endif
