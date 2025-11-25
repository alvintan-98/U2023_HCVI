///////////////////////////////////////////////////////////////////////////
// HTMLWidgetStrm (html_widget_strm.hxx)
//
// BASE CLASSES
//    MEM_STRM (mem_strm.hxx)
//
// DESCRIPTION
//			The HTMLWidgetStrm class is a very primitive derivation from the
//		MEM_STRM class; it simply adds a few functions to MEM_STRM. What this
//		allows you to do is to write data to the memory stream using typical
//		stream function calls. It will then allow you to set the HTML widget to
//		the contents of the memory stream buffer.
//			The memory strem buffer must be NULL terminated since Motif requires
//		a C string to setup an HTML widget (although it should require a compound
//		string!).
//
// REVISION HISTORY
// -----------------------------------------------------
// 2001-04-13   bji  Created. 
//

///////////////////////////////////////////////////////////////////////////
// include files 
///////////////////////////////////////////////////////////////////////////

#include <util/ltx_trans_path.h>
#include <X11/Intrinsic.h>
#include "include/ltx_std.hxx"
#include "include/mem_strm.hxx"
#include <classlib/hstring.hxx>

// If overflow, mem_strm will allocate this much more space
#define TWS_MEM_STRM_BUF_SIZE	100240  

///////////////////////////////////////////////////////////////////////////
// HTMLWidgetStrm Class Documentation
///////////////////////////////////////////////////////////////////////////
//
//  The constructor takes in the HTML Widget to work with, typically htmlpad->wHTML (See example below).
//
//    The HTMLPad Class provides the following public functions:
//
//   VOID dataToWidget (VOID);
//    - Calls XmHTMLTextSetString with the html text contents of the buffer. The buffer must be 
//      NULL terminated. <html> wrapper tags are automatically applied around the input text for you.
//
//   VOID HTMLdataToWidget (VOID);
//    - Calls XmHTMLTextSetString with the html text contents of the buffer. The buffer must be NULL 
//      terminated. <html> wrapper tags are not provided. Full "Display ready" html source code must 
//      be included in the text buffer.
//
//   MEM_STRM functions needed:
//   write_data(TEXT* text_to_be_added, int size_of_text);  // Writes the html text to the stream
//   seek(0, SEEK_SET, sts);                                // Rewinds the html text stream to the beginning
//
// Example
//
// #include "include/htmlpad.hxx"
// #include "include/html_widget_strm.hxx"
//
//  main ()
//     {
//       STS sts;
//       TEXT* html_text = "this is html body\n";
//        int length    =  strlen(html_text);
//
//       HTMLpad *htmlpad;                                  // HTML output pad - contains wHTML widget
//       HTMLWidgetStrm *html_text_strm;       // for updating HTML Display
//
//      htmlpad = new HTMLpad (<parent_widget>, "<internal referencing name>");
//      html_text_strm = new HTMLWidgetStrm (htmlpad->wHTML);
//
//      // Put in some strings. This can be called over and over to fill the buffer. Use "\n"'s  for readablity!
//      html_text_stream->write_data(html_text, length);
//
//     // Terminate the stream before sending the data!!!!!!!!!!
//      html_text_stream->write_data ("", 1);
//
//      // Put the stream into the HTML widget.
//      html_text_stream->dataToWidget ();
//
//      // Rewind the text stream to the beginning (a MEM_STRM class function)
//      html_text_strm->seek (0, SEEK_SET, sts);
//
//    }

class HTMLWidgetStrm : public MEM_STRM
{
public:
	
	// Class Functions
	HTMLWidgetStrm (Widget w);
	~HTMLWidgetStrm ();
		/* Construct or destruct a text widget stream. The html widget to use
		   in the stream must be specified with the constructor. */
	
	// Output Functions
	VOID dataToWidget (VOID);
		/* Calls XmHTMLTextSetString with the contents of the buffer. The buffer
		   must be NULL terminated. <html> wrapper tags are provided.*/
        VOID HTMLdataToWidget (VOID);
		/* Calls XmHTMLTextSetString with the contents of the buffer. The buffer
		   must be NULL terminated. <html> wrapper tags are not provided. They
                   must be included. */
						 
private:
	
	Widget	wHTML;
};
