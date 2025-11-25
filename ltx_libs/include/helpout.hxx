#ifndef _HELPOUT_HXX_
#define _HELPOUT_HXX_

#include "include/ltx_std.hxx"
#include "include/list.hxx"

/*----------------------------------------------------------------------------
 *
 * NAME
 *    HelpOutput (helpout.hxx), HelpOutputList (helpout.hxx)
 *
 * BASE CLASSES
 *    None (HelpOutput), LIST (HelpOutputList)
 *
 * DESCRIPTION
 *			The HelpOutput is base class for methods of outputting help.
 *		Currently, two forms are supported, a file stream and a popup widget
 *		window. It can be adapted for some time in the distant future when
 *		LTX finaly take software seriously and develops a third party help
 *		system. The HelpManager outputs it help to a HelpOutput or a
 *		HelpOutputList. The HelpOutputList is derived from the LIST class.
 *
 * REVISION HISTORY
 *    02-04-94    judd     Added parameterless CTOR to avoid list.hxx problems.
 *                         Seems innocuous.
 *    11-03-93    alski    Added the bTopicIsFileName to the display... members.
 *                         Added extension for file name to topics calls.
 *    08-03-93    alski    Changed the return types to BOOL on display and
 *                         displayTopics.
 *    07-21-93    alski    Big Bang!
 *
 */
class HelpOutput
{
public:
    CTOR HelpOutput () {};
	
	// Member Functions to Display the Help Text
	virtual BOOL displayFile (TEXT * /*szAppName*/,
							  TEXT * /*szHelpFile*/,
							  BOOL   /*bTopicIsFileName*/) const {return (YES);};
	virtual BOOL displayText (TEXT * /*szAppName*/,
							  TEXT * /*szTopic*/,
							  TEXT * /*szHelpText*/,
							  BOOL   /*bTopicIsFileName*/ ) const {return (YES);};
};

DEFINE_LIST (HelpOutput, HelpOutputList, NULL);

/*
 * CALLBACKS
 *        None
 *
 * ACTIONS
 *        None
 *
 * EXAMPLES
 *		Not Applicable
 *
 * SEE ALSO
 *        HelpManager (helpmgr.hxx)
 *        
 *    End of Class HelpOutput
 *
 *----------------------------------------------------------------------------
 */

#endif // _HELPOUT_HXX_
