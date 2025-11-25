////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2004 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// Copyright (C) LTX 2004

#ifndef EVM_DASHBOARD
#define EVM_DASHBOARD

// X Includes

#include <Xm/DialogS.h>
#include <Xm/SelectioB.h>
#include <Xm/List.h>
#include <Xm/Text.h>
#include <Xm/Label.h>
#include <Xm/TextF.h>
#include <Xm/Form.h>
#include <Xm/Separator.h>
#include <Xm/ComboBox.h>
#include <Xm/ArrowBG.h>
#include <Xm/Frame.h>
#include <stdlib.h>         // for getenv
#ifndef DO_SAUILIB
#include <primitives.h>
#else
#endif

class ev_dashboard;

class str_queue {

    int     m_QueueSize;                // Size of the queue
    int     m_NumUsedStrings;           // number of strings used
    char    **m_StringArray;            // pointer to our list of pointers.
    int     m_Current;
    int     m_Next;

private:
public:
    str_queue ( int queueSize );
    ~str_queue ();

    void insert ( const char *string );
    int  get_size () { return m_QueueSize;};
    int  get_nstrs() { return  m_NumUsedStrings; };
 
    XmStringTable create_string_table();
 
    friend class ev_statusbar;
};

#define EMV_D_CONTAINER  0
#define EMV_D_COMBOBOX   1
#define EMV_D_COMBOLIST  2
#define EMV_D_LTXLABEL   3

// the widget collection. Hide the implementation as much
// as possible, since we dont have a lot of experience with
// the Motif combo box, and its production worthyness.

class evm_dashboard 
{
private:

protected :
  str_queue *m_Queue;      // holds the queue of text messages
  Widget     m_Container;   // form
  Widget     m_Watermark;   // Label: legal notice for privacy watermark
  Widget     m_Combobox;    // combo box
  Widget     m_Comblist;    // popup for combobox
  Widget     m_LtxLabel;    // label for LTX bitmap
  time_t     m_messagetime; // for tracking message flooding
  int        m_floodlimit;  // message time to trigger flood response
  
  void FillCombolist();  // move strings from queue to combo list
  int InstallPixmap (Widget w, const char* pixStr ); // to put in our corporate logo

public:
  
  // this object is designed to plug into main window's status area.
  evm_dashboard ( Widget parent,         // parent widget - main window
		  const char* ltx_pix, bool showWatermark = false); // name of ltx icon 
  ~evm_dashboard(); // get rid of m_Queue
  
  void SetWatermarkFile ( const std::string& text );
  void SetWatermarkMessage ( const std::string& text );
  void ShowWatermark();
  void HideWatermark();
  void SetMessage ( const char *text, int enqueue = 1 );  // Add text to the text message display area
  void SetAlertMessage ( const char *text ); // Adds text and rings the xbell (always queued)
  Widget GetWidget ( int number ); // get back Widgets in the object
};

#endif
