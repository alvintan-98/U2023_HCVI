#ifndef _HELPMGR_HXX_
#define _HELPMGR_HXX_

#include <X11/Intrinsic.h>

#include "include/helpwout.hxx"
/*----------------------------------------------------------------------------
 *
 * NAME
 *    HelpManager (helpmgr.hxx)
 *
 * BASE CLASSES
 *    None
 *
 * DESCRIPTION
 *			The HelpManager is an object that provides a generic interface to
 *		methods of outputing help. Currently, there are HelpFileOutput and
 *		HelpWidgetOutput which are derived from HelpOutput. HelpOutputs are
 *		used by the help manager to display the help.
 *			The HelpManager also manages context sensitive help for widgets.
 *		It does this through managing an XmNhelpCallback callback function that
 *		uses a special client data to encode the help.
 *			The context of the help strings used in both the context sensitive
 *		widget help and also the display members is as follows: If the first
 *		letter is "@", then the remaining letters are the name of a file that
 *		resides in the directory specified in the constructor. Otherwise, the
 *		help topic is followed by a comma which is followed by the help text.
 *		For example, "@test" would look for the help in a file called "test".
 *		"Test,How to test the testing test of a test" would have a topic called
 *		"Test" and help "How to test the testing test of a test". Hello there!
 * 			The bTopicIsFileName is used to specify whether the outputs should
 *		derive the topic from the filename. The extension (.hlp by default) is
 *		appended to any file name that may be searched for except when passed
 *      an absolute file name. The topics that are available in the specified
 *      help directory must have the matching extension.
 *
 * REVISION HISTORY
 *    11-24-93    alski    Made the bTopicIsFileName member non-static.
 *    11-12-93    alski    Update documentation about being asked to display
 *                         an absolute path name.
 *    11-04-93    alski    Added the mode to say that the file name is the 
 *                         topic. This allows compatability with the existing
 *                         help files. Added the file extension settings.
 *    08-05-93    alski    Made setWidgetHelp and setGlobalWidgetHelpManager
 *                         static members. This allows the help to be set for
 *                         a widget without an explicit HelpManager object.
 *    08-03-93    alski    Changed the return types on display and display
 *                         and displayTopics to a boolean from a void. It now
 *                         indicates whether there was a problem or not
 *                         displaying the text.
 *    07-21-93    alski    Big Bang!
 *
 */
class HelpManager
{
public:
	
	// Class Functions
	HelpManager (const char *szMyAppName, const char *szMyHelpDirectory,
							 const char *szMyExtension = ".hlp",
							 HelpOutput *hoMyDestination = NULL);
		/* Construct a HelpManager object for the specified application. The
		directory specified is where help files for the application are
		located. The extension is used in the formation of all file names.
		If no destination is specified, stdout is used. */
	~HelpManager ();
		/* Free the space allocated for the class. */
	
	// Help Setup Functions
	VOID setOutput (HelpOutput *hoMyDestination);
		/* Set the default HelpOutput to use when displaying help. */
	
	// The Boolean that Indicates Whether the Topic is the File Name
	BOOL bTopicIsFileName;
	
	// Help Display Functions
	BOOL display (const char *szHelp);
		/* Display the specified help on the default HelpOutput. The return
		value indicates success or failure. */
	BOOL display (const HelpOutput &hoAltDestination, const char *szHelp);
		/* Display the help on the specified destination.  The return value
		indicates success or failure.*/
	
	// Help Topics Display Functions
	
	// Function to Support Widget Context Sensitive Help
	STATIC_MEMBER VOID setWidgetHelp (Widget w, TEXT *szHelp = NULL);
		/* Set the help for a specific widget. If the help is not specified, the
		name of the widget is assumed to be the name of a file in the help
		directory that can be displayed. Otherwise, the help can contain either
		a file (@) or a string (topic,help). */
	
private:
	
	// The Application Name and Help Directory
	TEXT *szAppName;
	TEXT *szHelpDirectory;
	TEXT *szExtension;
	
	// Callback for Widget Help
	STATIC_MEMBER VOID helpCallback (Widget w, TEXT *szTopic,
									 XtPointer *cbs);
	
	// Function to Determine If Help is in a File
	STATIC_MEMBER BOOL isHelpFile (const char *szHelp);

	// The Default Output
	HelpOutput *hoDestination;
	
	// The Widget Help Manager Pointer
	STATIC_MEMBER HelpManager *hmWidgetHelpManager;
};
/*
 * CALLBACKS
 *        None
 *
 * ACTIONS
 *        None
 *
 * EXAMPLES
 *        main ()
 *            {
 *					HelpWidgetOutput	*out;
 * 					HelpManager			*helpMgr;
 *					Widget				 wTopLevel;
 *                
 *					wTopLevel = XtAppIntialize (...);
 *					out = new HelpWidgetOutput (wTopLevel);
 *					helpMgr = new HelpManager ("MyApp", "/ltx/help/MyApp",
 *											   &out);
 *					helpMgr.display ("Help Topic,This is help");
 *					helpMgr.display ("@Topic");
 *            }
 *
 * SEE ALSO
 *      	HelpOutput (helpout.hxx), HelpFileOutput (helpfout.hxx), 
 *			HelpWidgetOutput (helpwout.hxx)
 *        
 *    End of Class HelpManager
 *
 *----------------------------------------------------------------------------
 */

#endif // _HELPMGR_HXX_
