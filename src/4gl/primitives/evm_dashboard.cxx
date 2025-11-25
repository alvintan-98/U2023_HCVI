// Copyright 2004 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Author:      Val Greene
// Module:      ev_dashboard.cxx
// Created:     5/4/2004
//
// dashboard is what mozilla calls the bottom part of their tool, so 
// if its good enough for them....  
//
// Design Goals 
//
//   Have a consistant mechanism to display non-interactive information,
//   i.e. something that the user can't do anything about, in the tool 
//   instead of vectoring it off to the errorTool. For tool initiated 
//   interactions, use local dialog boxes (errortool-lite). ErrorTool 
//   will still be used for errors that don't originate from tool code.
//
//   This object will replace any message area text widgets in the 
//   main windows of enVision tools. This can not be done with 
//   builderXcessory, since bx has a rather strict and dogmatic view
//   the the main window's status area should ONLY be an XmText or
//   XmTextField. Plus the version of bx we use doesnt support motif
//   2.1 widgets anyway.
//
//   The length of the message history list is programmed through
//   xdefaults, *XmComboBox*XmNvisibleItemCount:8, and this value will
//   be collected and sent to the text queue to initialize it's size.
//
//   At the moment there is a single call to get a const char* 
//   into the evm_dashboard object, SetTextMessage(). Null strings
//   are not accepted. Any string that is accepted, is put in 
//   the string queue.
//
//   It's functional now, but there are issues...
//
//     -I have to unmanage, then remanage the main window to make
//        it visualize the evm_dashboard, is there is a better way?
//
//     -Sometimes the list pops up not under the combobox when the 
//        tools is within the popup's height to the edge of the screen.
//  
//     -I dont know if there is a screen lockup risk if you have
//        the combo list up and you get an event in another tool that
//        takes the widget focus. Or in the same tool that tries to 
//        refill the list.
//
//     -When a long message is sent in, in the list it is truncated 
//        to the size of the list when it pops up.
//
//     -Native combobox behavior is to put the selected list item 
//        back into the text. Would there be a reason to stop this?
//
//   Futures
//     -Add a no-enqueue option to SetTextMessage() ?
//     -Add api calls to write warnings and errors, instead of just messages.
//     -Use the AlertLabel to show if you've had a warning in the last
//        XmNvisibleItemCount messges ( as a '!' ) or and error ( as '*' ).
//     -Save history of messages to a file.
//
///////////////////////////////////////////////////////////////////////////////
// IMPORT -- STANDARD LIBRARIES *********************************************** 
// IMPORT -- LOCAL LIBRARIES **************************************************
 
#ifndef  EVM_DASHBOARD 
#include <evm_dashboard.hxx>
#endif

#include <time.h>
 
#include <string>
#include <fstream>
#include <streambuf>

static const int WatermarkHeight = 90;

// pseudo func to get around combo box limitations 7-22-02 VG 
static void ComboBoxDeleteAllItems( Widget combobox ) 
{
  if ( combobox && XtIsRealized(combobox)  )
    {
      XtVaSetValues(combobox, XmNitems, NULL, XmNitemCount, 0, NULL );
      XmComboBoxUpdate(combobox);
    }
}

/// pseudo func to get around combo box limitations 7-22-02 VG
static void ComboBoxSetString ( Widget combobox, const char *string )
{
  if ( combobox && XtIsRealized(combobox) )
    {
      Widget text = XtNameToWidget(combobox, "Text");
      if ( text )
	{
	  XmTextFieldSetString ( text, (char*)(string ? string : "") );
	}
    }
}

 /*
 * FUNCTION:    str_queue
 * PURPOSE:     Constructor for our queue. Creates an array char * of inputted size.
 *              This array is used to store the input strings.
 */
str_queue::str_queue ( int queueSize )
:   m_StringArray(NULL),  
    m_QueueSize(queueSize),
    m_Current(-1),
    m_Next(-1),
    m_NumUsedStrings(0)
{
    if ( m_QueueSize > 0 ) {
        m_StringArray = new char*[queueSize];
        for (int i = 0; i < queueSize; i++) {
            m_StringArray[i] = NULL;
        }
        m_Current = 0;
        m_Next = 0;
    }
}
/*
 * FUNCTION:    ~str_queue
 * PURPOSE:     Destructor
 */
str_queue::~str_queue ()
{
    int ii = 0;

    if ( m_StringArray != NULL ) {
        for ( ii = 0; ii < m_QueueSize; ii++ ) {
            if (m_StringArray[ii] != NULL ) {
                delete [] m_StringArray[ii];
            }
        }
        delete [] m_StringArray;
    }
}
/*
 * FUNCTION:    insert
 * PURPOSE:     Inserts a copy of the string into the array at the current
 *              location.
 */
void str_queue::insert( const char *string )
{
    if (( string != NULL ) && ( m_StringArray != NULL )) {
        if ( m_StringArray[m_Next] != NULL ) {
            delete [] m_StringArray[m_Next];
        }
        m_StringArray[m_Next] = new char [strlen(string)+1];
        strcpy(m_StringArray[m_Next], string);
        m_Current = m_Next;
        m_Next++;
        if ( m_Next >= m_QueueSize ) {
            m_Next = 0;
        }
        if ( m_NumUsedStrings < m_QueueSize ) {
            m_NumUsedStrings++;
        }
    }
}
/*
 * FUNCTION:    create_string_table
 * PURPOSE:     Creates a string table from the contents of the char * array.  
 *              The magic happens here. We want to put the circular queue in 
 *              an order that has the oldest string first and the newest string
 *              last. That doesn't happen with a straight copy as the queue is
 *              circular!            
 */
XmStringTable str_queue::create_string_table()
{
  int num = m_Next;
  int i = 0;

  // new motif 2.x acceptable code. 6-21-99 VG
  XmStringTable string_table = NULL;
  
  if (m_NumUsedStrings > 0) {
      string_table = new XmString [m_NumUsedStrings]; // create container
  
      // prime the list so that we start with a non-empty list if possible
      while ((m_StringArray[num] == NULL ) 
             && (i < m_QueueSize)) { 
          num++;
          num = (num >= m_QueueSize) ? 0 : num;
          i++;
      }

      // fill in the list
      for ( i=0; i < m_NumUsedStrings; i++, num++ ) {
    
          num = (num >= m_QueueSize) ? 0 : num;
          string_table[i] = XmStringCreateLtoR ( m_StringArray[num], XmSTRING_DEFAULT_CHARSET );
      }
  }
  return string_table;
}


/*
 * FUNCTION:    installPixmap
 * PURPOSE:     Locates the pixmap from the envision bitmap path and loads it
 *              into the given widget as its pix map.
 */
int evm_dashboard::InstallPixmap( Widget w, const char* pixStr )
{
    Pixel bg = 0, fg = 0;
    char bm_file[132];
    Arg args[20];
    int ac = 0;
    Pixmap pix;

    if (( pixStr == NULL ) || ( w == NULL )) {
        return 0;
    }

    char *pixfile = (char *)tr_find_file( getenv( "BITMAP_PATH"), (char *)pixStr ); 
    sprintf( bm_file, "%s", pixfile ? pixfile : pixStr);
    XtVaGetValues ( w, XmNbackground, &bg, XmNforeground, &fg, NULL );
    pix = XmGetPixmap ( XtScreen(w), bm_file, fg, bg );
    
    if ( pix == None )
        return 0;

    ac=0;
    XtSetArg(args[ac], XmNlabelType, XmPIXMAP); ac++;
    XtSetArg(args[ac], XmNlabelPixmap, pix); ac++;
    XtSetArg(args[ac], XmNrecomputeSize, True); ac++;
    XtSetValues ( w, args, ac );
    return 1;
}

/*
 * FUNCTION: evm_dashboard constructor
 * PURPOSE:  creates the assembly of widgets   
 */ 
evm_dashboard::evm_dashboard ( Widget parent,        // parent widget - main window
			       const char* ltx_pix, bool showWatermark) // name of ltx icon 
{
  Arg args[120];
  Arg args2[120];

  int ac = 0;
  Pixel bg = 0;

  m_floodlimit = 1;             // >1 messages per second is considered flooding.
  m_messagetime = time(NULL);   // for tracking message flooding
  
  if ( parent != NULL ) 
    {       
      int num_msg = 8;
      
      char *xoption = NULL;

      if (xoption = XGetDefault( XtDisplay(parent), "evm_dashboard", "floodLimit"))
	{
	  m_floodlimit = atoi (xoption);
	  if ( m_floodlimit < 0 || m_floodlimit> 20 ) // enforce limits
	    m_floodlimit = 0; 
	}

      XtVaGetValues( parent, XmNtopShadowColor /* XmNbackground*/, &bg, NULL );
      
      m_Container = XtVaCreateManagedWidget( "m_Container",
					     xmFormWidgetClass,
					     parent,
					     XmNscrolledWindowChildType, XmMESSAGE_WINDOW,
					     NULL);
      ac = 0;
      XtSetArg (args2[ac], XmNleftAttachment, XmATTACH_FORM ); ac++; 
      XtSetArg (args2[ac], XmNleftOffset, 4 ); ac++; 
      XtSetArg (args2[ac], XmNrightAttachment, XmATTACH_FORM ); ac++; 
      XtSetArg (args2[ac], XmNrightOffset, 4 ); ac++; 
      XtSetArg (args2[ac], XmNtopAttachment, XmATTACH_FORM ); ac++; 
      XtSetArg (args2[ac], XmNbottomAttachment, XmATTACH_NONE ); ac++; 
      XtSetArg (args2[ac], XmNeditMode, XmMULTI_LINE_EDIT ); ac++;
      XtSetArg (args2[ac], XmNcursorPositionVisible, false); ac++;
      XtSetArg (args2[ac], XmNeditable, false ); ac++; 
      XtSetArg (args2[ac], XmNheight, (showWatermark ? WatermarkHeight : 1) ); ac++; 
      m_Watermark = XmCreateScrolledText(m_Container, (String)"WaterMark", args2, ac);

      ac = 0;
      XtSetArg(args[ac], XmNlabelType, XmSTRING); ac++;
      XtSetArg (args[ac], XmNleftAttachment, XmATTACH_FORM ); ac++; 
      XtSetArg (args[ac], XmNleftOffset, 4 ); ac++; 
      XtSetArg (args[ac], XmNrightAttachment, XmATTACH_NONE ); ac++; 
      XtSetArg (args[ac], XmNtopAttachment, XmATTACH_WIDGET ); ac++; 
      XtSetArg (args[ac], XmNtopWidget, m_Watermark ); ac++; 
      XtSetArg (args[ac], XmNbottomAttachment, XmATTACH_FORM ); ac++; 
      m_LtxLabel = XmCreateLabel(m_Container, (String)"m_LtxLabel", args, ac);
      XtManageChild(m_LtxLabel);
            
      XtSetArg (args[ac], XmNcomboBoxType, XmDROP_DOWN_LIST ); ac++;
      XtSetArg (args[ac], XmNarrowSpacing, 5); ac++;
      XtSetArg (args[ac], XmNitems, NULL ); ac++;
      XtSetArg (args[ac], XmNitemCount, 0 ); ac++; 
      XtSetArg (args[ac], XmNleftAttachment, XmATTACH_WIDGET ); ac++; 
      XtSetArg (args[ac], XmNleftOffset, 8 ); ac++; 
      XtSetArg (args[ac], XmNleftWidget, m_LtxLabel ); ac++; 
      XtSetArg (args[ac], XmNrightAttachment, XmATTACH_FORM ); ac++; 
      XtSetArg (args[ac], XmNtopAttachment, XmATTACH_WIDGET ); ac++; 
      XtSetArg (args[ac], XmNtopWidget, m_Watermark ); ac++; 
      XtSetArg (args[ac], XmNbottomAttachment, XmATTACH_FORM ); ac++; 
      XtSetArg (args[ac], XmNnavigationType, XmEXCLUSIVE_TAB_GROUP ); ac++; 
      XtSetArg (args[ac], XmNmatchBehavior, XmNONE ); ac++; 
      m_Combobox = XmCreateComboBox (m_Container, (String)"m_Combobox", args, ac );
      XtManageChild ( m_Combobox );
      
      Widget text = XtNameToWidget( m_Combobox, "Text");
      if ( text )                    // make the text background be different than an 
        XtVaSetValues ( text, XmNbackground, bg, NULL ); // editable texts background
      
      InstallPixmap( m_LtxLabel, ltx_pix ); /// stuff in the ltx logo
      
      m_Comblist = XtNameToWidget( m_Combobox, "*List"); // get the list part of the combobox
      if (m_Comblist)
	{
          XtVaSetValues ( m_Comblist, XmNbackground, bg, NULL ); // editable texts background
	  XtVaGetValues ( m_Combobox, XmNvisibleItemCount, &num_msg, NULL ); // get num from xdefs
	  m_Queue = new str_queue(num_msg); // and init the queue size
	}
      else
	m_Queue = new str_queue(num_msg); // default init for queue
    }
  else
    {
      fprintf ( stderr, "evm_dashboard error : parent widget is NULL\n" );
    }
}

/*
 * FUNCTION:    ~evm_dashboard
 * PURPOSE:     Deletes/destroys all allocated memory
 */
evm_dashboard::~evm_dashboard()
{
  if ( m_Queue != NULL )
    {
      delete m_Queue;
      m_Queue = NULL;
    }
}

void evm_dashboard::SetWatermarkFile(const std::string& filename) 
{
    if (!filename.empty())
    {
        std::ifstream t(filename);
        if (t.good())
        {
            std::string str((std::istreambuf_iterator<char>(t)),
                            std::istreambuf_iterator<char>());
            SetWatermarkMessage(str);
            ShowWatermark();
        }
    }
}

void evm_dashboard::SetWatermarkMessage(const std::string& text) 
{
  XmTextSetString(m_Watermark, const_cast<char *>(text.c_str()));
}

void evm_dashboard::ShowWatermark() 
{
  XtVaSetValues(m_Watermark, XmNheight, WatermarkHeight, NULL);
  XtManageChild(m_Watermark);
}

void evm_dashboard::HideWatermark() 
{
  XtVaSetValues(m_Watermark, XmNheight, 1, NULL);
  XtUnmanageChild(m_Watermark);
}

/*
 * FUNCTION:    SetTextMessage
 * PURPOSE:     Add text to the text message display area
 *              enqueue is defaulted to 1, if you do not
 *              want a message put in the list, pass in 0.
 */
void evm_dashboard::SetMessage(const char *text, int enqueue )
{
  if( text && m_Combobox && XtIsRealized(m_Combobox ) ) 
    {
      ComboBoxSetString ( m_Combobox, text);  // put message in the combo text
      if (*text)
      {
        if ( m_Queue != NULL  && enqueue != 0 )  
        {
          m_Queue->insert( text ); // put message in the queue
          if ( XtIsRealized(m_Comblist) && XtIsManaged (m_Comblist) ) // if combo list is avaliable
            FillCombolist(); // refill the list with the queued strings
        }
      }
    }
}

void evm_dashboard::SetAlertMessage ( const char *text ) // Adds text and rings the xbell (always queued)
{
  if (text)
  {
    if ( m_Combobox && XtIsRealized(m_Combobox ) )  // do alert indicator
	{
	  if ( m_floodlimit > 0 ) // flood solution
	  {
	    time_t now = time(NULL); // get current system time
	    if ( now - m_messagetime >= m_floodlimit ) // not flooded
              XBell(XtDisplay(m_Combobox), 0); // ring bell
	    m_messagetime = now;
	  } // just do it
	  else XBell(XtDisplay(m_Combobox), 0); // ring bell
	}
    SetMessage( text ); // and process the text
  }
}


// convience function to get internal widgets
Widget evm_dashboard::GetWidget ( int number )
{
  switch ( number )
    {
    case EMV_D_CONTAINER : return m_Container;
    case EMV_D_COMBOBOX : return m_Combobox;
    case EMV_D_COMBOLIST : return m_Comblist;
    case EMV_D_LTXLABEL : return m_LtxLabel;
    }
  return ( (Widget)NULL );
}  


// clears, then transfers the contents of the queue into the combo
// boxes list widget, giving it the appear as a message history 
void evm_dashboard::FillCombolist()
{
  if ( m_Combobox && XtIsRealized(m_Combobox) && m_Queue )
    {
      ComboBoxDeleteAllItems ( m_Combobox ); // clear it

      // clear this to help with display issues 123169
      XtVaSetValues( m_Combobox, XmNselectedPosition, 0, NULL);  

      int nn = 0, num = 0;
      num = m_Queue->get_nstrs();
      XmStringTable table = m_Queue->create_string_table();
      if (table)
	{
 	  // use combobox API to fill list, instead of xmlist api 123169
	  for (nn = 0; nn<num; nn++) // pack the strings in reverse order 129327
	    XmComboBoxAddItem (m_Combobox, table[num-nn-1], nn+1, false );  
	  
	  for (nn = 0; nn<num; nn++)
	    XmStringFree(table[nn]);  // dealloc the string table

      // create_string_table returns an array of XmStrings... however,
      // it created it using new! so delete instead of free 99182 06-23-2005 MEM
	  //XtFree((char *) table); 
      delete [] table;
	  table = NULL;
	  
	}
    }
}
 
