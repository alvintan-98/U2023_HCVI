#ifndef _TEXT_WIDGET_STRM_HXX
#define _TEXT_WIDGET_STRM_HXX

#include <X11/Intrinsic.h>

#include "include/mem_strm.hxx"


/*----------------------------------------------------------------------------
 *
 * NAME
 *    TextWidgetStrm (text_widget_strm.hxx)
 *
 * BASE CLASSES
 *    MEM_STRM (mem_strm.hxx)
 *
 * DESCRIPTION
 *			The TextWidgetStrm class is a very primative derivation from the
 *		MEM_STRM class; it simply adds one function to MEM_STRM. What this
 *		allows you to do is to write data to the memory stream using typical
 *		stream function calls. It will then allow you to set the text widget to
 *		the contents of the memory stream buffer.
 *			The memory strem buffer must be NULL terminated since Motif requires
 *		a C string to setup a text widget (although it should require a compound
 *		string!).
 *
 * REVISION HISTORY
 *    12-02-93    alski    Added insertDataIntoWidget().
 *    10-04-93    alski    Big Bang!
 *
 */
class TextWidgetStrm : public MEM_STRM
{
public:
	
	// Class Functions
	TextWidgetStrm (Widget w);
	~TextWidgetStrm ();
		/* Construct or destruct a text widget stream. The text widget to use
		   in the stream must be specified with the constructor. */
	
	// Output Functions
	VOID dataToWidget (VOID);
		/* Calls XmTextSetString with the contents of the buffer. The buffer
		   must be NULL terminated. */
private:
	
	// The Text Widget
	Widget	wText;
};
/*
 * CALLBACKS
 * 		None
 *
 * ACTIONS
 *		None
 *
 * EXAMPLES
 *		main ()
 *		{
 * 			Widget			 wText;
 * 			TextWidgetStrm	*wsText;
 *			...
 *			wText = XtVaCreateManagedWidget (..., xmTextWidgetClass, ...);
 *			wsText = new TextWidgetStrm (wText);
 *			
 *			// Put in some strings.
 *			wsText->write_data ("this is line 1\n");
 *			wsText->write_data ("this is line 2\n");
 *			wsText->write_data ("this is line 3\n");
 *			
 *			// Terminate the stream.
 *			wsText->write_data ("", 1);
 *			
 *			// Put the stream into the text widget.
 *			wsText->dataToWidget ();
 *			...
 *		}
 *
 * SEE ALSO
 *		MEM_STRM (mem_strm.hxx), STRM (strm.hxx)
 *        
 *		End of Class TextWidgetStrm
 *
 *----------------------------------------------------------------------------
 */

#endif // _TEXT_WIDGET_STRM_HXX
