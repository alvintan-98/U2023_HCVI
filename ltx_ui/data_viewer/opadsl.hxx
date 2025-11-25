#ifndef _OPADSL_HXX_
#define _OPADSL_HXX_

#ifdef CLASSDOC

REVISION HISTORY

    00-02-12    phu   back out changes to ltxun16732
    98-07-27    val   Make new class in dataviewer that talks to the 
                         hold screen button & scrollbar. LTXww00937

NAME
    OutputPadSL

BASE CLASSES
    OutputPad

SYNOPSIS
    See Opad class definition.

DATA TYPES
    OutputPadSL

DESCRIPTION
        This derivation of opad has features to allow an 
    external toggle widget control whether scrolling
    occurs in the text area, in addition to keeping the
    scroll-lock nature of the scrollbar. In addition, some
    optimizations were made to make it operate faster and 
    flash less while text is added.

CALLBACKS

ACTIONS
    clearPad
    find

EXAMPLES
    main ()
    {
    OutputPadSL	*opad = NULL;

    wTopLevel = XtAppInitialize (...);
    wMainWindow = XtCreateManagedWidget ("main", xmMainWindowWidgetClass,
						      	 wTopLevel, ...);
    opad = new OutputPadSL (wMainWindow, "Output");
    XtAppMainLoop (...);
    }

SEE ALSO
    XmText
    XmScrolledWindow

KEYWORDS
    OutputPadSL

#endif /* CLASSDOC */

#include "include/opad.hxx"
#define MAX_PATH_LEN 1024
#define MAX_BUFFER_SIZE 2147483647
#define MAX_TBUF_LEN 1024*16

class OutputPadSL : public OutputPad // opad derived to
{       // add independent scroll lock hence the "SL" suffix
public:
  
  //  The constructor will create the text widget as a child of the
  //  specified parent widget. The name for the text widget is
  //  derived from the name template as follows:
  //  1) <name>Text (XmScrolledWindow + XmText)
   OutputPadSL (Widget wParent, const char* szNameTemplate);
   ~OutputPadSL ();
  
  void setScrollOn ( Boolean value ); // set scroll_on, and behavior.
  Boolean isScrollOn(); // method to return scroll_on
  void scrollHold(); // method that will request no scrolling occur.
  void registerToggle ( Widget togglebutton ); // app toggle access  
  void ResumeScrolling(void);   // override method 
  void EnableScrollPause(void); // override method 
  void appendText (const char *szText ); // override method 
  
  int CheckOverflow( XmTextPosition lastposition, int bytes_added );
  void set_save_flag ( int value );
  void set_save_directory ( char * dir_name );
  char *get_save_directory();
  void set_text_limit ( signed int value );
  signed int get_text_limit();
  void set_save_action ( int value );
  int get_save_action ();


  virtual void clearPad (void); // 119876
  virtual void flushLineBuffer(); // 119876 

protected :
  
  void scroll_to_bottom();  // override method 
  int assigned_callbacks;   // do assign of vsb callbacks once
  
private:
  Widget toggle;  // an external button widget for toggling scroll
  int file_no;    // for overflow file names
  int do_save_flag;    // should we do save on overflow? 6-21-00 VG
  int do_save_action; 
  char save_dir[MAX_PATH_LEN]; // location of saved files 6-21-00 VG
  signed int text_limit;
  static void vsbsl_callback(Widget w,    // replacement function
			     OutputPadSL *cd,
			     XmScrollBarCallbackStruct *cbs);

  char m_append_buffer[MAX_TBUF_LEN]; // 119876 compress append input
  int m_hasCR; //119876 position of carrage return in input string
  static void flush_callback ( XtPointer,XtIntervalId* ); // auto-flush 
  XtIntervalId m_flushHandle; // flush timer handle
  signed int os_text_limit; //140635 take os limitations into account
};


#endif
