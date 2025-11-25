/*  Revision History:
 *
 *  99-07-27    yux     Rewrote constructor
 *  96-10-07    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9376).
 *  96-04-04    inna    SPR 8587 - fixed compiler's warning message.
 *  95-04-20    shm     Now we copy app. name, directory and extension into pri- *                      vate members instead of pointing to argument variables.
 *  20-Jan-95   alb     displayText: use FILENAME::is_leaf rather than
 *                      is_absolute_path in an attempt to salvage something
 *                      useful from this crap.
 *  94-Mar-15   judd    2nd parameter to strtok changed to "" from NULL
 *                      for SUN target reasons.
 *  94-Feb-07   judd    Added HELPMANAGER__hmWidgetHelpManager temporarily
 *                      to get around g++ problem.
 *  93-Nov-12   alski   Made display not tack on the default directory when it
 *                      is asked to display an absolute help file.
 *  93-Nov-03   alski   Added the ability to specify that the topic is the file
 *                      name. Added the file name extension stuff.
 *  93-Aug-05   alski   Made setWidgetHelp and setGlobalWidgetHelpManager static.
 *  93-Aug-03   alski   Changed the return types on the display functions to
 *                      BOOL from VOID.
 *  93-Jul-29   judd	Changed XtMalloc to XtNewString which allocates
 *                      the correct number of bytes.
 *                   Factored HelpManager::display routines.
 *  ??-???-??	alski	Big Bang!
 */

#include <stdio.h>
#include <sys/param.h>

#include "include/helpmgr.hxx"
#include "include/helpfout.hxx"
#include "include/filename.hxx"

static HelpManager * HELPMANAGER__hmWidgetHelpManager = NULL;

/*-h-*/
 HelpManager::HelpManager (const char *szMyAppName,
									  const char *szMyHelpDirectory,
									  const char *szMyExtension,
									  HelpOutput *hoMyDestination)
{
	// Set the application name.
//	szAppName = szMyAppName;
	szAppName = (TEXT *) new TEXT[strlen(szMyAppName)+1];
    strcpy(szAppName,szMyAppName);
    
	// Set the help directory.
//	szHelpDirectory = szMyHelpDirectory;
	szHelpDirectory = (TEXT *) new TEXT[strlen(szMyHelpDirectory)+1];
    strcpy(szHelpDirectory,szMyHelpDirectory);
    
	// Set the file extension.
//	szExtension = szMyExtension;
	szExtension = (TEXT *) new TEXT[strlen(szMyExtension)+1];
    strcpy(szExtension,szMyExtension);
    
	// Set up the global widget help manager.
	if (HELPMANAGER__hmWidgetHelpManager == NULL)
		{
		   HELPMANAGER__hmWidgetHelpManager = this;
		}
	
	// Set the destination.
	if (hoMyDestination == NULL)
		{
                        HelpFileOutput hfo (stdout);
			hoDestination = &hfo;
                }
	else
		{
			hoDestination = hoMyDestination;
                }
	
	// Setup the topic mode.
	bTopicIsFileName = NO;
}

/*-i-*/
 HelpManager::~HelpManager ()
{
	// Don't delete the hash table since it is static but do make sure that
	// we didn't delete the widget help manager.
	if (this == HELPMANAGER__hmWidgetHelpManager)
		{
		   HELPMANAGER__hmWidgetHelpManager = NULL;
		}
    if (szAppName) delete [] szAppName;
    if (szHelpDirectory) delete [] szHelpDirectory;
    if (szExtension) delete [] szExtension;
}

/*-i-*/
VOID HelpManager::setOutput (HelpOutput *hoMyDestination)
{
	// Set the destination.
	hoDestination = hoMyDestination;
}

/*-h-*/
BOOL HelpManager::display (const char *szHelp)
{
   return (this->display (*hoDestination, szHelp));
}

/*-i-*/
BOOL HelpManager::display (const HelpOutput &hoAltDestination, const char *szHelp)
{
	if (!szHelp || !*szHelp)
		return NO;

	if (isHelpFile (szHelp))
		{
			if (! *(szHelp + 1))
				return NO;

			TEXT		szPathName [MAXPATHLEN]; 
			FILENAME    fn;
			fn = szHelp + 1;

			// Form the file name. If passed an absolute, leave it alone.
			if (fn.is_leaf())
				{
					sprintf (szPathName, "%s/%s%s", szHelpDirectory,
							 fn.name(), szExtension);
				}
			else
				{
					strcpy (szPathName, fn.name());
				}
			
			// Output the help.
			return (hoAltDestination.displayFile (szAppName, szPathName,
												  bTopicIsFileName));
		}
	else
		{
			BOOL	bRetVal;
			
			// Allocate and copy the help.
			TEXT	*szHelpCopy = (TEXT *)XtNewString(szHelp);
					
			// Get the topic and text.
            char* l;
			TEXT * szTopic = strtok_r (szHelpCopy, ",", &l);
			TEXT * szHelpText = strtok_r (NULL, "", &l);
					
			// Output the help.
			bRetVal = hoDestination->displayText (szAppName, szTopic,
												  szHelpText, bTopicIsFileName);
					
			// Free the copy.
			XtFree (szHelpCopy);
			
			return (bRetVal);
		}
}

/*-h-*/
/* STATIC_MEMBER */ VOID HelpManager::setWidgetHelp (Widget w, TEXT *szHelp)
{
	// Attach the help callback on the widget.
	if (szHelp == NULL)
		{
			// Allocate and form the file name.
			TEXT	*szFile = XtMalloc (strlen (XtName (w)) + 2
										+ (HELPMANAGER__hmWidgetHelpManager == NULL ?
										   0 : strlen (HELPMANAGER__hmWidgetHelpManager->
													   szExtension)));
			sprintf (szFile, "@%s%s", XtName (w), (HELPMANAGER__hmWidgetHelpManager == NULL ?
					 "" : HELPMANAGER__hmWidgetHelpManager->szExtension));
	
			// Add the callback.
			XtAddCallback (w, XmNhelpCallback, (XtCallbackProc) helpCallback,
						   (XtPointer) szFile);
		}
	else
		{
			// Add the callback with the passed parameter.
			XtAddCallback (w, XmNhelpCallback, (XtCallbackProc) helpCallback,
						   (XtPointer) szHelp);
		}
}

/*-h-*/
/* STATIC_MEMBER */ VOID HelpManager::helpCallback (Widget, TEXT *szTopic,	XtPointer *)
{
	// Make sure there is a global error manager set.
	if (HELPMANAGER__hmWidgetHelpManager == NULL)
		{
			return;
		}
	
	// Display the help.
	HELPMANAGER__hmWidgetHelpManager->display (szTopic);
}

/*-h-*/
/* STATIC_MEMBER */ BOOL HelpManager::isHelpFile (const char *szHelp)
{
	return (*szHelp == '@');
}
