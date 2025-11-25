/*
 *  Revision History
 *  ~~~~~~~~ ~~~~~~~
 *  12-02-93 alski Added the insertDataIntoWidget (VOID);
 *  10-04-93 alski Big Bang!
 */

#include <stdio.h>
#include <Xm/Text.h>

#include "include/text_widget_strm.hxx"


#define TWS_MEM_STRM_BUF_SIZE	10240


/*-h-   TextWidgetStrm::TextWidgetStrm (Widget w) 
 *
 *  Creates a text widget stream for the specified text widget. It sets the
 *  MEM_STRM buffer size to TWS_MEM_STRM_BUF_SIZE.
 */
 TextWidgetStrm::TextWidgetStrm (Widget w) 
	: MEM_STRM (TWS_MEM_STRM_BUF_SIZE)
{
	wText = w;
}


/*-h-   TextWidgetStrm::~TextWidgetStrm ()
 *
 *  Destroys the stream.
 */
 TextWidgetStrm::~TextWidgetStrm ()
{
}


/*-h-  VOID dataToWidget (VOID)
 *
 *  Write the entire contents of the data buffer to the text widget. The
 *  buffer must be NULL terminated.
 */
VOID TextWidgetStrm::dataToWidget (VOID)
{
	XmTextSetString (wText, (char *) buffer);
}

