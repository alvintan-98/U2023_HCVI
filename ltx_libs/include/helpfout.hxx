#ifndef _HELPFOUT_HXX_
#define _HELPFOUT_HXX_

#include <stdio.h>

#include "include/helpout.hxx"

/*----------------------------------------------------------------------------
 *
 * NAME
 *    HelpFileOutput (helpfout.hxx)
 *
 * BASE CLASSES
 *    HelpOutput
 *
 * DESCRIPTION
 *			The HelpFileOutput is used by the help manager as a generic output
 *		for displaying help onto a file stream.
 *
 * REVISION HISTORY
 *    02-03-94    judd     Needs DTOR to be virtual.
 *    11-03-93    alski    Added the bTopicIsFileName parameter to the display
 *                         members. Added the file extension to topics.
 *    08-03-93    alski    Changed the return types of display and displayTopics
 *                         to BOOL from VOID.
 *    07-21-93    alski    Big Bang!
 *
 */
class HelpFileOutput : public HelpOutput
{
public:
	
	// Class Functions
	HelpFileOutput (FILE *fMyFile);
		/* Constructs an object using the given file for use outputing help
		text. */
	virtual ~HelpFileOutput ();
		/* Free all storage allocated to the class object. */
	
	// Virtual Display Members
	BOOL displayFile (TEXT *szAppName, TEXT *szHelpFile,
					  BOOL bTopicIsFileName) const;
		/* Output the help contained in the given file onto the file stream.
		The topic is found in the first line of the given file.	The return value
		indicates whether the help was found or not. The output format is:
				<szAppName> Help on <szTopics>:
				<szHelp> */
	BOOL displayText (TEXT *szAppName, TEXT *szTopic, TEXT *szHelpText,
					  BOOL bTopicIsFileName) const;
		/* Output the help contained in the given string onto the file stream.
		The output is identical to that of the file output. The return value
		indicates whether the help was found or not. */
	
	// Member to Change the File
	VOID setFile (FILE *fMyFile);
		/* Changes the file for output to that of the specified file. */
	
private:
	
	// The File
	FILE *f;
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
 *                HelpFileOutput    *out;
 *                HelpManager		*helpMgr;
 *                
 *                out = new HelpFileOutput (stdout);
 *                helpMgr = new HelpManager ("MyApp", "/ltx/help/MyApp", &out);
 *                helpMgr.display ("Help Topic,This is help");
 *            }
 *
 * SEE ALSO
 *        HelpManager (helpmgr.hxx)
 *        
 *    End of Class HelpFileOutput
 *
 *----------------------------------------------------------------------------
 */

#endif // _HELPFOUT_HXX_
