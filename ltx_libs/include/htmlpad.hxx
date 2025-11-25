///////////////////////////////////////////////////////////////////////////
//
//  htmlpad.hxx 
//
//  Header file for the HTMLPAD class
//
//  REVISION HISTORY
//  ----------------------------------------------------------
//  2001-04-13    bji     Created.
//
//  The htmlpad class contains an XmHTML widget instance and convenience 
//  functions for saving, printing, clearing, and modifying attributes.. 
// 
//  Note: use the html_widget_stream class to deliver content to this widget.

///////////////////////////////////////////////////////////////////////////
// include files 
///////////////////////////////////////////////////////////////////////////
#include <XmHTML/XmHTML.h>
#include <util/ltx_trans_path.h>
#include <stdio.h>
#include "include/ltx_std.hxx"
#include "include/ltxprint.hxx"
#include "include/printer_chooser.hxx"
#include "include/sts.hxx"
#include "sdlinks.hxx"

///////////////////////////////////////////////////////////////////////////
// HTMLPAD Class Documentation
///////////////////////////////////////////////////////////////////////////

//  HTMLpad (Widget wParent, String szNameTemplate);
// 
//  The constructor the the HTMLPad Class takes in the parent widget and a string 
//  defining the widget instance internally. This string will be prepended to HTMLPad to 
//  reference the widget when there are internal errors in wHTML. For example: if the string 
//  passed in was "myExecutable", all wHTML errors printed to stderr will reference 
//  the name "myExecutableHTMLPad" as the offender. This lets us identify which widget on the 
//  system has the errors for debugging purposes.
//
//   ~HTMLpad ()
//  The class destructor destroys the widget instance.
//
//  The HTMLPad Class provides the following public functions:
//
//  void set_font_size(int size) 
//  - Set the font size of the widget output  0-5
//
//  void clearPad () 
//  - Clear out the contents of the html widget
//
//  void print (char* printer) 
//  - Print to a specified printer (Saves in Postscript to a temp file and calls "/bin/lp -c -d <printer> <temp_file>)"
//
//  void save(TEXT *filename, STS &sts, int format = 0);
//  - Save in various formats to the named file (containing the full UNIX path). 
//  Uses STS for error checks in opening filename.
//
//    Formats available:
//             0 - HTML Source code
//             1 - Postscript
//             2 - HTML Parser Output
//             3 - Plain Text
//
//  Boolean isWidgetMember (Widget w) 
//  - determine if the widget is a member. Returns a boolean indicating if the specified widget 
//  is one that was created as part of the class.
//
//  void reDisplay()
//  - Refreshes the XmHTML widget with the contents of the latest buffer.
//
//  void scrollToLine(int line_number)
//  - will scroll the currently displayed document until the requested line number is located at 
//  the top of the visible area. A value of 0 will scroll to the top of the document, 
//  while any stupendously large value will scroll to the end of the document. 




///////////////////////////////////////////////////////////////////////////
// HTMLPAD Class 
///////////////////////////////////////////////////////////////////////////

class HTMLpad
{
  //////////////////////////////////////
  // Public functions
  //////////////////////////////////////

public:
  
  // Constructor
  HTMLpad (Widget wParent, const char* szNameTemplate);
  
  // Destructor
  virtual ~HTMLpad ()
    {
      XtDestroyWidget (wHTML); // Destroy the widget
    }

  virtual void ReDisplay (void)
    {
      XmHTMLRedisplay (wHTML);
    }

  virtual void scrollToLine (int line_number)
    {
       XmHTMLTextScrollToLine(wHTML, line_number);
    }
  
  virtual void clearPad (void)
    {
      XmHTMLTextSetString (wHTML, NULL);
      // ResumeScrolling();
    }
  
  //  Choose a printer and print the htmlpad
  virtual void print()
    {
      printer_chooser(wHTML,
                      NULL,
                      "Print Transcript Pad",
                      (PrinterChosenProc) print_htmlpad,
                      this,
                      False);
    }
  
  //  Print the htmlpad to the specified printer
  virtual void print(char *printer)
    {
      STS sts;
      char tmp[15] = "/tmp/XXXXXX";
      INT itmp = mkstemp(tmp);
      if(itmp == -1)
          {
          fprintf(stderr, "HTMLPad Error: Printing cancelled.  Cannot create a temp file!\n");
          return;
          }
      
      save(tmp, sts, 1);
      if (sts.ok())
        ltxprint_text(printer, tmp, sts);
      else 
        fprintf(stderr, "HTMLPad Error: Printing cancelled. Save to tmp file failed!\n");

      close(itmp);

    // We can't unlink the tmp file here because the printing is happening
    // in the background and the link may be removed before the print happens.
    // unlink(tmp);
    }
  
  // Call the class print method.
  static void print_htmlpad(void *data, char *printer)
    {
      ((HTMLpad *) data)->print(printer);
    }
  
  //  Saves htmlpad contents to named file. 
  virtual void save(TEXT *filename, STS &sts, int format = 0);
  
  // Widget Check
  //  Returns a boolean indicating if the specified widget is one that
  //  was created as part of the class.
  virtual Boolean isWidgetMember (Widget w)
    {
      return (wHTML == w);
    }
  
  virtual void set_font_size(int size);
  virtual void set_html_errors(int level);
  
  // The Widgets
  Widget wHTML;
  Widget work_window;
  
  // Widget Action Callbacks
  static void clearPadAction(Widget w, XtPointer cd,
                             XmAnyCallbackStruct *cbs);
  static void findAction(Widget w, XtPointer cd,
                         XmAnyCallbackStruct *cbs);

  Widget getWorkWindow(){return(work_window);}
  char* get_anchor(int x, int y);

protected:  // to make it possible to derive this class 
  
  //////////////////////////////////////
  // Private functions
  //////////////////////////////////////
  
private:
  static void print_action(Widget w, XEvent *, String *args, Cardinal *);
  int saved_size;
};


