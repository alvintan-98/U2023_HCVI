#ifndef _HELPWOUT_HXX_
#define _HELPWOUT_HXX_

#include <Xm/Xm.h>

#include "include/helpout.hxx"

// The Structure Used for the Callbacks
typedef struct tagHelpData
	   {
		   TEXT *szHelpDir;
		   TEXT *szAppName;
		   TEXT *szExtension;
		   BOOL  bTopicIsFileName;
	   } HelpData;

/*----------------------------------------------------------------------------
 *
 * NAME
 *    HelpWidgetOutput (helpwout.hxx)
 *
 * BASE CLASSES
 *    HelpOutput
 *
 * DESCRIPTION
 *			The HelpWidgetOutput is used by the help manager as a generic
 *		output for displaying help onto a widget-based interface.
 *
 * REVISION HISTORY
 *    02-03-94    judd     Needs DTOR to be virtual.
 *    11-24-93    alski    Added the bTopicIsFileName element into the HelpData
 *                         structure so that members wouldn't have to rely on
 *                         the static member in the HelpManager class.
 *    11-03-93    alski    Added the bTopicIsFileName stuff. Added the file name
 *                         extension to topics.
 *    08-03-93    alski    Changed the return types of display and displayTopics
 *                         to BOOL from VOID.
 *    07-21-93    alski    Big Bang!
 *
 */
class HelpWidgetOutput : public HelpOutput
{
public:
	
	// Class Functions
	HelpWidgetOutput (Widget wMyWidget);
		/* Constructs an object with the specified widget. The interface is
		static, thus the first object built will be the true widget parent of
		the interface used to display the help. Thus, each application can
		have only one output window for help. In general, it is best to pass
		the top level shell for the app on the first constructor call. This is
		suitable for almost all applications. */
	virtual ~HelpWidgetOutput ();
		/* Free all of the memory allocated for the class. */
	
	// Virtual Display Members
	BOOL displayFile (TEXT *szAppName, TEXT *szHelpFile,
					  BOOL bTopicIsFileName) const;
		/* Displays the help in the help file in the help output window. If the
		window is popped down, it will be popped up. Choosing close on the WM
		decorations simply unmaps the window, but doesn't destroy it. */
	BOOL displayText (TEXT *szAppName, TEXT *szTopic, TEXT *szHelpText,
					  BOOL bTopicIsFileName) const;
		/* Displays the given help in the output window. If the window is popped
		down, it will be popped up. */
	
	// Member to Change the Widget
	VOID setWidget (Widget wMyWidget);
		/* This functions does more than just set the widget to output for. It
		destroys the existing output window, causing it to be unmapped if it is
		popped up. It then creates the output window with the specified new
		parent. */
	
private:
	
	// The Widget
	Widget w;
	
	// The Holder for the Help Data
	HelpData hData;
	
	// The Constructed Widgets.
	STATIC_MEMBER Widget wShell, wText, wScrolledWindow;
	
	// Function to Create the Help Window Widgets
	VOID createWidgets (VOID) const;
	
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
 *            }
 *
 * SEE ALSO
 *        HelpManager (helpmgr.hxx)
 *        
 *    End of Class HelpWidgetOutput
 *
 *----------------------------------------------------------------------------
 */

#endif // _HELPWOUT_HXX_
