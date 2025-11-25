//
//	Revision History
//  ~~~~~~~~~~~~~~~~
//  99-06-24    yux     SPR LTXun05052. Ordered the "Cadence Syntax Help" list.
//                      by doing this, the "Debugger Command Help" list is also
//                      ordered. By properly set the dialog title, fix the bug
//                      that "these two help list dialog always have the same title".
//                      Partially beautified the file which was made so ugly by
//                      some of the belowing programmers.
//
//  96-10-07    tomb    Resolve compilation messages reported by insight of
//                      insure++ 3.0 (SPR 9376).
// 96-04-04     inna SPR 8587 - fixed compiler's warning messages.
// 96-30-96     dano SPR 7615. Added wm-close handler for HELPWIDGETOUTPUT__tShell.
// 95-11-02     jfs  Removed unused variables causing warnings for SPR 7726.
// 05-Mar-95    alb  fixed help crash: rewrote displayTopics, buttonCallback,
//                   added window manager close item callback for help window,
//                   made help topics dialog shell and selection box static global
//                   widgets, removed calls to XtDestroyWidget, created all kinds
//                   of widgets only once, in buttonCallback, get HelpWidgetOutput
//                   object pointer through userData rather than client data.
// 23-Feb-95    alb  displayFile: added STS local and passed to ltx_fopen
// 12-Feb-95    alb  PURIFY: buttonCallback -- see comment there.  Also
//                   checked for . and .. when reading help directory, use
//                   ltx_fopen instead of open to read help files, checked
//                   for NULL directory and FILE streams, constructor:
//                   initialize hData members to NULL, setData: allocate
//                   rather than just assign hData members, destructor:
//                   free non-NULL hData members
// 03-Feb-95    alb  Changed displayFile to use text_widget_strm to get 
//                   around HP toolkit bug (5 Mar 95) this didn't fix bug but
//                   left change in anyway.
// 17-Jan-95    alb  Fixed titling in displayText, this crap has obviously
//                   never been tested.
// 23-May-94    alb  fixed gnu warnings in displayFile & displayTopics
// 02-07-94 judd     Added HELPWIDGETOUTPUT__wShell/wText/wScrolledWindow
//                   temporarily to get around g++ problem.
// 11-03-93 alski    Added the bTopicIsFileName stuff.
//  
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/param.h>
#include <sys/types.h>
#include <sys/stat.h>

#include <Xm/Xm.h>
#include <Xm/Label.h>
#include <Xm/LabelG.h>
#include <Xm/TextF.h>
#include <Xm/Text.h>
#include <Xm/List.h>
#include <Xm/MessageB.h>
#include <Xm/ScrolledW.h>
#include <Xm/SelectioB.h>  
#include <X11/Xatom.h>
#include <Xm/AtomMgr.h>
#include <Xm/Protocols.h>


#	include <dirent.h>

#include "include/helpwout.hxx"
#include "include/helpfout.hxx"
#include "include/filename.hxx"
#include "include/text_widget_strm.hxx"
#include "include/ltx_fopen.hxx"

static Widget HELPWIDGETOUTPUT__wShell          = 0;
static Widget HELPWIDGETOUTPUT__wText           = 0;
static Widget HELPWIDGETOUTPUT__wScrolledWindow = 0; 
static Widget HELPWIDGETOUTPUT__tShell          = 0;
static Widget HELPWIDGETOUTPUT__selectionBox = 0;
static Boolean interned = False; 
static Atom HELP_WM_CLOSE_ITEM;

                                  
VOID help_wm_delete_handler (Widget, XtPointer cli_data, XmAnyCallbackStruct *)
    {
    XtPopdown((Widget)cli_data);
    }

 HelpWidgetOutput::HelpWidgetOutput (Widget wMyWidget)
{
	// Set the widget to output on.
	w = wMyWidget;

    hData.szHelpDir = NULL;
    hData.szAppName = NULL;
    hData.szExtension = NULL;

	// If the widgets aren't created, create them.
	if (HELPWIDGETOUTPUT__wShell == NULL && w != NULL)
		{
			createWidgets ();
		}
}

 HelpWidgetOutput::~HelpWidgetOutput ()
{   
    if (hData.szHelpDir)
        XtFree (hData.szHelpDir); 
    if (hData.szAppName)
        XtFree (hData.szAppName);
    if (hData.szExtension)
        XtFree (hData.szExtension);
}

VOID HelpWidgetOutput::createWidgets (VOID) const
{
	Widget	wTopShell = w; 
	
	// Find the top level shell.
	while (!XtIsTopLevelShell (wTopShell))
		{
			wTopShell = XtParent (wTopShell);
		}

	// Create the transient shell.
	HELPWIDGETOUTPUT__wShell = XtVaCreatePopupShell ("helpShell",
			topLevelShellWidgetClass, wTopShell,
			XmNdeleteResponse, XmDO_NOTHING, 
                        XmNmappedWhenManaged, False,
			NULL); 

    if (!interned)
        {
        interned = True;
        HELP_WM_CLOSE_ITEM = XmInternAtom
                (XtDisplay (HELPWIDGETOUTPUT__wShell), (char *) "WM_DELETE_WINDOW", False);
        }
    XmAddWMProtocolCallback(HELPWIDGETOUTPUT__wShell, HELP_WM_CLOSE_ITEM,
                            (XtCallbackProc)help_wm_delete_handler,
                            (XtPointer)HELPWIDGETOUTPUT__wShell);

	// Create the scrolled window.
	HELPWIDGETOUTPUT__wScrolledWindow = XtVaCreateManagedWidget ("helpScrolledWindow",
			xmScrolledWindowWidgetClass, HELPWIDGETOUTPUT__wShell,
			XmNshadowThickness, 0,
			XmNscrollBarDisplayPolicy, XmSTATIC,
			XmNvisualPolicy, XmVARIABLE,
			XmNunitType, XmPIXELS,
			XmNscrollingPolicy, XmAPPLICATION_DEFINED,
			NULL);

	// Create the text widget.
	HELPWIDGETOUTPUT__wText = XtVaCreateManagedWidget ("helpText",
			xmTextWidgetClass, HELPWIDGETOUTPUT__wScrolledWindow,
			XmNeditable, False,
			XmNeditMode, XmMULTI_LINE_EDIT,
			NULL ); 

}

BOOL HelpWidgetOutput::displayFile (TEXT *szAppName, TEXT *szHelpFile,
									BOOL bTopicIsFileName) const
{
	FILE	*fHelpFile;
	TEXT	 szTitle [1024], szTopic [1024], szLine [1024]; 
    TextWidgetStrm tws (HELPWIDGETOUTPUT__wText); 
    STS sts;
	
	// Check the widget.
	if (w == NULL)
		{
			HelpFileOutput	eoHelp (stdout);
			
			// Output the help on stdout.
			return (eoHelp.displayFile (szAppName, szHelpFile,
										bTopicIsFileName));
		}
	
	// Open the file.
	if ((fHelpFile = ltx_fopen (szHelpFile, "r", sts)) != NULL)
		{
			if (bTopicIsFileName)
				{
					FILENAME  fnHelpFile;
					fnHelpFile = szHelpFile;
					TEXT	 *szExt;
					
					fnHelpFile.leaf (szTopic);
					if ((szExt = strrchr (szTopic, '.')) != NULL)
						{ //gnu wants ascii 0, not NULL
							*szExt = '\0';
						}
				}
			else
				{
					// Get the first line in the file - the topic.
					fgets (szTopic, sizeof (szTopic), fHelpFile);
				}
			
			// Set the title.
			snprintf (szTitle, 1024, "%s Help on %s", szAppName, szTopic);
			XtVaSetValues (HELPWIDGETOUTPUT__wShell, XmNtitle, szTitle, NULL);
			
			// Set the text to NULL.
			XmTextSetString (HELPWIDGETOUTPUT__wText, (char *) "");
			
			// Read the file, insert each line into the text widget.
			while (fgets (szLine, sizeof (szLine), fHelpFile))
				{
				//	XmTextInsert (HELPWIDGETOUTPUT__wText, XmTextGetLastPosition (HELPWIDGETOUTPUT__wText), szLine);
                tws.write_data (szLine, strlen ((const char *)szLine), sts);
				}
            tws.write_data ((void*)"", 1, sts);
            tws.dataToWidget ();
			XmTextShowPosition (HELPWIDGETOUTPUT__wText, 0);
			
			// Close the file.
			fclose (fHelpFile);
	
			// Popup the shell.
            XtManageChild (HELPWIDGETOUTPUT__wShell); 
			XtPopup (HELPWIDGETOUTPUT__wShell, XtGrabNone); 
			
			return (True);
		}
	else
		{
			return (False);
		}
}

BOOL HelpWidgetOutput::displayText (TEXT *szAppName, TEXT *szTopic,
									TEXT *szHelpText,
									BOOL bTopicIsFileName) const
{
	TEXT	szTitle [1024];
	
	// Check the widget.
	if (w == NULL)
		{
			HelpFileOutput	eoHelp (stdout);
			
			// Output the help on stdout.
			return (eoHelp.displayText (szAppName, szTopic, szHelpText,
										bTopicIsFileName));
		}

	// Set the title. 

    if (!szHelpText)
        {
        szHelpText = szTopic;
        sprintf (szTitle, "%s Help", szAppName);
        }
    else
	    sprintf (szTitle, "%s Help on %s", szAppName, szTopic);  

    XtVaSetValues (HELPWIDGETOUTPUT__wShell, XmNtitle, szTitle, NULL);

	// Set the text.
    XmTextSetString (HELPWIDGETOUTPUT__wText, szHelpText);

	// Popup the shell. 
    XtManageChild (HELPWIDGETOUTPUT__wShell); 
    XtPopup (HELPWIDGETOUTPUT__wShell, XtGrabNone) ;

	return (True);
}


VOID HelpWidgetOutput::setWidget (Widget wMyWidget)
{
	// Set the widget to output on.
	w = wMyWidget;
	
	// Reinstantiate the interface if there is one.
	if (HELPWIDGETOUTPUT__wShell != NULL)
		{
		
			return;
		}
			
	// In with the new...
	createWidgets ();
}
