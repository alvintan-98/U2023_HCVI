//
// Revision History
// ~~~~~~~~~~~~~~~~
// 98-07-27      val  Created for r10.0_LTXww00937 opad plus
//                       new scroll lock stuff
// 10-4-99 VG  LTXun06930 dataviewer needs to save the text when full
// 02-12-02      phu  Backed out the fix for ltxun16732
// 02-17-12 VG 140635 Customized save trigger point for Linux


#include "opadsl.hxx"
#include <Xm/ToggleB.h>
#include <Xm/ScrollBar.h>
#include <time.h>
#include <sys/time.h>

#define LINE_GUESS 128
#define SIMP_INIT 200000000  // ERT142960

#include <string>
#include <vector>


// 140635 scaling factor for CentOS linux process size
#define LNX_SCALING 0.38 

 OutputPadSL::OutputPadSL (Widget wParent, const char* szNameTemplate)
  : OutputPad ( wParent,  szNameTemplate)
{
	os_text_limit = MAX_BUFFER_SIZE;  
  toggle = NULL;
  file_no = 1;
  assigned_callbacks = False;
  do_save_flag = True;       // should we do save on overflow? 6-21-00 VG  (now unused?)
  do_save_action = True;  // (false) 6-21-00 VG, ERT142960 = true
  text_limit = SIMP_INIT; // use lower initial sizing ERT142960
  int ii;
  for ( ii=0; ii<MAX_PATH_LEN; ii++ )
    save_dir[ii] = '\0'; 
  for ( ii=0; ii<MAX_TBUF_LEN; ii++ )
    m_append_buffer[ii] = '\0'; 
  m_hasCR = -1;
  m_flushHandle = 0;
  sprintf ( save_dir, "/tmp" );
}

OutputPadSL::~OutputPadSL()
{
  // Deref the new widgets.
  toggle = NULL;
}

// for internal opad use, use this method to set scroll_on, instead of 
// accessing it directly. The reason for this is, there will be a 
// notification sent out to a registered toggle widget when the state
// of the variable changes and does some text things too.
void OutputPadSL::setScrollOn ( Boolean value )
{
  XmString str;

  if ( value != scroll_on ) // only allow changes of states 
    {
      scroll_on = value; // make the change
      
      XtVaSetValues( wText, XmNautoShowCursorPosition, scroll_on, NULL);
      // attempt to cut down text widget thrashing, this used to be in 
      // AppendText, turning it off and turning it back on for each text,
      // insertion, causing a noticeable flash.

      if ( toggle != NULL ) 
        { // send notification out to toggle button, maybe
          if(scroll_on)
            {
              str = XmStringCreateLocalized(const_cast<char *>("Hold Screen"));
              XtVaSetValues (toggle, XmNlabelString, str, NULL); 
              XmStringFree(str);
            }
          else 
            {
              str = XmStringCreateLocalized(const_cast<char *>("Resume Scrolling"));
              XtVaSetValues (toggle, XmNlabelString, str, NULL);
              XmStringFree(str);
            }

	  if ( XmToggleButtonGetState ( toggle ) != !scroll_on )
	      XmToggleButtonSetState ( toggle, !scroll_on, False ); 
        }  // the button is reverse logic.
    }
}

// use this method to query opad about the scroll hold 
// status. It is needed by external sources, and should 
// probably be used internally also.
Boolean OutputPadSL::isScrollOn()
{
  return ( scroll_on );
}

// use this method to request that the screen be held
// from an external source. 
void OutputPadSL::scrollHold()
{
  EnableScrollPause(); // attach vsb action callbacks
  setScrollOn( False ); // stop automatic scrolling of text widget.
}

// use this method to declare an external toggle widget to get
// notified when the state of scroll_on changes. This mandates that
// only toggle class widgets consume the state of the scroll hold. 
void OutputPadSL::registerToggle ( Widget togglebutton = NULL )
{
  if ( togglebutton != NULL )
    { // can't be NULL
      if ( XmIsToggleButton( togglebutton ))
        { // has to be a toggle widget of some kind
	  toggle = togglebutton; // assign it
        }
    }
}

// an overridden method.
void OutputPadSL::scroll_to_bottom()
{
  static XEvent event;
  
  if ( isScrollOn() && ((event.xkey.window = XtWindow(vsb))))
    {
      if (!event.xkey.display)
	{
	  event.xkey.type = KeyPress;
	  event.xkey.send_event = False;
	  event.xkey.display = XtDisplay(vsb);
	  event.xkey.root = DefaultRootWindow(event.xkey.display);
	  event.xkey.subwindow = None;
	  event.xkey.same_screen = True;
	  event.xkey.keycode =
	    XKeysymToKeycode(event.xkey.display,
			     XStringToKeysym("End"));
	}
      event.xkey.serial = NextRequest(event.xkey.display);
      event.xkey.time = CurrentTime;
      XtCallActionProc(vsb, "TopOrBottom", &event, (String *)NULL, 0);
#ifdef sun
      if (scroll_back) // observation : this value never changes...
	{
	  char* p = XmTextGetString(wText);
	  XmTextPosition pos = XmTextGetLastPosition(wText);
	  if ((pos > 0) && (p[pos-1] == '\n'))
	    XmTextScroll(wText, -1);
	  XtFree(p);
	}
#endif
    }
}

// an overridden method, so it can use setScrollOn instead
// of setting scroll_on directly, which is now an important
// piece of the scroll lock behavior.
void OutputPadSL::ResumeScrolling(void)
{
  setScrollOn ( True );
}

// an overridden method, so it can use setScrollOn instead
// of setting scroll_on directly.
void OutputPadSL::vsbsl_callback(Widget w, 
				 OutputPadSL *cd,
				 XmScrollBarCallbackStruct *cbs)
{
  int slider_size, maximum;

  if (cbs->reason == XmCR_TO_BOTTOM)
    cd->setScrollOn( True );
  else if (cbs->value &&
	   ((cbs->reason == XmCR_DECREMENT) ||
	    (cbs->reason == XmCR_PAGE_DECREMENT)))
    cd->setScrollOn( False );
  else
    {
      XtVaGetValues(w, XmNsliderSize, &slider_size,
		    XmNmaximum, &maximum, NULL);
      cd->setScrollOn ((cbs->value + slider_size + 1) >= maximum);
    }
}

// an overridden method, so we can assign an enhanced static
// scroll callback and add logic to only assign them once.
void OutputPadSL::EnableScrollPause(void)
{
  // Add the vertical scroll bar callbacks, so the user can pause
  // scrolling.
  if ( assigned_callbacks == False )
    {
      XtAddCallback(vsb, XmNdragCallback,
		    (XtCallbackProc) vsbsl_callback, (XtPointer) this);
      XtAddCallback(vsb, XmNincrementCallback,
		    (XtCallbackProc) vsbsl_callback, (XtPointer) this);
      XtAddCallback(vsb, XmNdecrementCallback,
		    (XtCallbackProc) vsbsl_callback, (XtPointer) this);
      XtAddCallback(vsb, XmNpageIncrementCallback,
		    (XtCallbackProc) vsbsl_callback, (XtPointer) this);
      XtAddCallback(vsb, XmNpageDecrementCallback,
		    (XtCallbackProc) vsbsl_callback, (XtPointer) this);
      XtAddCallback(vsb, XmNtoTopCallback,
		    (XtCallbackProc) vsbsl_callback, (XtPointer) this);
      XtAddCallback(vsb, XmNtoBottomCallback,
		    (XtCallbackProc) vsbsl_callback, (XtPointer) this);
      assigned_callbacks = True; // only need to do this once.
    }
}

// an overridden method, to try to get rid of the flashing
void OutputPadSL::appendText (const char *szText  )
{
  // Moved to SetScrollOn(), try to minimize flashing
  // Disable scroll while text is added.
  // XtVaSetValues(wText, XmNautoShowCursorPosition, False, NULL);

  // I hope to god that these Motif routines do NOT modify the strings
  // passed to them... why they're not declared 'const'... I don't know.

  if (!szText || strlen(szText) == 0) // if a null or empty string is given
      return;

  // 119876 Printing huge strings into dataviewer is slower at Linux 
  // than Sun Solaris
  // analysis shows that scroll_to_bottom() is called at the end of 
  // every append, and this does technically have to happen unless
  // a newline is present in the append text. Lets do that check and
  // see where we are ... did not speed up the processing perceptably.
  // It needs to do scroll_to_bottom() on a new and the next append
  // after the newline (to scroll to the next line).
  //
  // next, we'll try to compress the appends into bigger blocks 
  // thats a winner. 

  m_hasCR = -1; // init flag
  
  int blen=strlen(m_append_buffer), alen=strlen(szText); // track both sizes 123324
  
  if ( blen > 0 || alen > 0 )  // auto flush if no other input comes in
    {                          // after a predetermined duration.
      if ( m_flushHandle > 0 ) // timer is already started, stop it (reset it)
	{
	  XtRemoveTimeOut(m_flushHandle);
	  m_flushHandle = 0;
	}
      m_flushHandle = XtAppAddTimeOut ( XtWidgetToApplicationContext(wText), 
					600,  // decrease time some 123324
					(XtTimerCallbackProc)OutputPadSL::flush_callback,
					(XtPointer) this);
    } 
  
  int nn=0;
  blen=strlen(m_append_buffer);
  
  XmTextPosition last = XmTextGetLastPosition(wText); // collect new last position
  if ( CheckOverflow( last, blen+alen ) ) // LTXun06930 dataviewer needs to save the text when full
    {                                     // we cleared the text, reget these values
      alen = strlen(szText);
      blen = strlen(m_append_buffer);
      last = XmTextGetLastPosition(wText);
    }
 
  for ( nn=0; nn<alen; nn++) // check to see if 1 or more CRs have come in
    if ( szText[nn] == '\n' ) m_hasCR = nn; // encode the last CR position
   
  if ( alen + blen > MAX_TBUF_LEN-16 ) // doesn't matter if there is a CR, the buffer is full
    {
      XmTextInsert( wText, last, (char *)m_append_buffer ); // send out buffer
      last = XmTextGetLastPosition(wText); // send out appended text
      XmTextInsert(wText, last, (char *)szText ); // then the last incoming text 
      for ( nn=0; nn<MAX_TBUF_LEN; nn++) m_append_buffer[nn]= '\0'; // and clear buffer
    } 
  else if ( m_hasCR > -1 ) // we have 1 or more carrage returns, send to text widget 
    {
      strncat ( m_append_buffer, szText, MAX_TBUF_LEN ); // put it on the pile
      XmTextInsert(wText, last, (char *)m_append_buffer ); // send out buffer
      for ( nn=0; nn<MAX_TBUF_LEN; nn++) m_append_buffer[nn]= '\0'; // clear buffer
    } 
  else // compress text coming in, and dont send
    {  // anything to the time consuming text widget! 
      strncat ( m_append_buffer, szText, MAX_TBUF_LEN);
    }
  
  if ( isScrollOn() && m_hasCR > -1 )  // try to minimize flashing 
    scroll_to_bottom();  // AND text widget time consuming drawing artifacts.
  
  // Moved to SetScrollOn(), try to minimize flashing
  // XtVaSetValues(wText, XmNautoShowCursorPosition, True, NULL);
}

// LTXun06930 dataviewer needs to save the text when full
int OutputPadSL::CheckOverflow( XmTextPosition lastposition, int bytes_added ) 
{
  // Be careful, we cannot use the following check:
  //     lastposition + size_added >= XmTextGetMaxLength(wTest)
  // because lastposition + size_added might be overflown.
  // int bytes_left = (int) (XmTextGetMaxLength(wText) - lastposition); 
  int bytes_left = get_text_limit() - (int) (lastposition); 
  char message[MAX_PATH_LEN+256], filename[MAX_PATH_LEN]; // 142960 leave trail of saving

  if ( bytes_left < bytes_added )
    { // we've reached the limit of the text widget, do something about it
      if ( do_save_action == True )
	{
	  memset( message, 0, sizeof(message) );
	  memset( filename, 0, sizeof(filename)  );

	  TEXT leafname[MAX_PATH_LEN];
	  // TEXT savefile[MAX_PATH_LEN];
	  // TEXT *retval = NULL;
	  time_t clock;
	  
	  time (&clock);
	  
	  // default name is <cwd>/output_pad.dd-Mmm-yyyy.hh:mm:ss,
	  // if can't get time just <cwd>/output_pad
          tm t;
          if (!strftime(leafname, sizeof(leafname), ".%d-%b-%Y.%X", localtime_r(&clock, &t)))
	    sprintf  (leafname, ".%04d", file_no++); // fallback 
	  
	  STS sts;

	  sprintf (filename, "%s/dataviewer%s", save_dir, leafname);
	  save (filename, sts);
	  if ( !sts.ok() )
	    {
	      sprintf ( message,"Error: could not save datatviewer output : %s\n", sts.msg()); 
	      fprintf(stderr, "\nDataviewer Error: could not save transcript pad: %s\n", sts.msg());
	      sts.clear ();
	    }
	  else
	    {
              sprintf(message, "Automatically saved datatviewer output to %s\n", filename);
              fprintf(stderr, "\nDataviewer Warning: dataviewer text buffer is full. Saved to file %s\n", filename);
	    }
	}
      else // dump it 
        {
          fprintf(stderr, "\nDataviewer Warning: dataviewer text buffer is full. Clearing text buffer.\n"
                  "Note: You can set the action for buffer overflow from 'Limit Text ...' option in Dataviewer.\n");
	}
      
      clearPad (); // 119876, XmTextSetString( wText, (char *)"" );

      if (do_save_action == True)  
	{
	  appendText(message); // 142960 report results back to the transcript pad
	}

      return true;
    }
  return false;
}

void OutputPadSL::set_save_flag ( int value )
{
  do_save_flag = value;
}

void OutputPadSL::set_save_action ( int value )
{
  do_save_action = value;
}

void OutputPadSL::set_save_directory ( char *dir_name )
{
  if ( dir_name )
    {
      strncpy ( save_dir, dir_name, MAX_PATH_LEN );
    }
  else sprintf ( save_dir, "/tmp" );
}



int OutputPadSL::get_save_action ()
{
  return do_save_action;
}

char *OutputPadSL::get_save_directory()
{
  return ( (char*)save_dir  );
}

void OutputPadSL::set_text_limit ( signed int value )
{
  if ( value < 1 )
      {
      fprintf(stderr, "Dataviewer Error: Cannot set text buffer limit because new value is too small: %ld\n", value);
      return;
      }
  else if ( value > os_text_limit ) // its too big!!!
      {
      fprintf(stderr, "Dataviewer Warning: the new text buffer limit (= %ld) exceeds the maximum value (=%ld)\n"
              "Will set the buffer limit to the maximum value.\n", value, (signed int)os_text_limit );
      text_limit = os_text_limit;
      }
  else
      text_limit = value; // its just right
  
  XmTextSetMaxLength (wText, text_limit);
}

signed int OutputPadSL::get_text_limit()
{
  return text_limit;
}

// Clear out the contents of the text widget. And fix up the 
// contents cache and has CR flag.
void OutputPadSL::clearPad (void)
{
  m_hasCR = -1; // fix flag
  int nn=0;
  for ( nn=0; nn<MAX_TBUF_LEN; nn++) m_append_buffer[nn]= '\0'; // clear buffer
  XmTextSetString (wText, const_cast<char *>(""));
  ResumeScrolling();
}

// to handle the situation were data has come in and
// does not contain a CR. If there has been no other
// data come in for a time limit, the buffer is sent 
// to the text widget anyway
void OutputPadSL::flushLineBuffer()  
{
  int blen = strlen(m_append_buffer);
  if ( blen  > 0 )
    {
      int nn=0;
      XmTextPosition last = XmTextGetLastPosition(wText); // send out buffer
      XmTextInsert(wText, last, (char *)m_append_buffer ); // send out buffer
      for ( nn=0; nn<MAX_TBUF_LEN; nn++) m_append_buffer[nn]= '\0'; // clear buffer
      m_flushHandle = 0; // clear expired handle, just in case. VG
    }
}

// static callback to initiate flush on timer expiration
void OutputPadSL::flush_callback ( XtPointer client, XtIntervalId * ) 
{
  OutputPadSL *objptr = (OutputPadSL *)client;
  if (objptr)
    {
      objptr->flushLineBuffer(); 
    }
}
