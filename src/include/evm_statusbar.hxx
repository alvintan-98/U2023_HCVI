////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2002 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// Copyright (C) LTX 2002

#ifndef  STATUS_BAR
#define STATUS_BAR

#include <stdio.h>
#include <stdlib.h>
#ifndef _XtIntrinsic_h
#include <X11/Intrinsic.h>
#endif
#ifndef _Xm_h
#include <Xm/Xm.h>
#endif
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
 
// IMPORT -- LOCAL LIBRARIES **************************************************

#ifndef PRIMITIVES_H  // for EV_ASSERTn
#include <primitives.h>
#endif


typedef void (*XrtAddToolTipFuncProc) ( Widget widget, char* tip );

class ev_statusbar;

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

    XmStringTable create_string_table();
    friend  class ev_statusbar;
};

class evm_statusbar {
   str_queue    *m_Queue;          // holds the queue of text messages

   Widget       m_Shell;         // popup list shell
   Widget       m_PopupFrame;    // popup list frame
   Widget       m_StatusForm;    // pointer to the passed in form widget
   Widget       m_List;          // our pop-up list
   Widget       m_Arrow;         // our arrow button
   Widget       m_LtxLabel;      // label for LTX bitmap
   Widget       m_StatusText;    // place to store the text
   Widget       m_Cubbie;        // place to hold the status labels
   Widget       m_Separator1;    // verticle separator
   Widget       m_Separator2;    // and another verticle separator
   Widget       *m_CubbieArray;  // allows quick access to our managed labels

   int          m_CubbieSize;     // size of the Cubbie Array
   int          m_NumUsedLabels;  // number of non-empty cubbie holes
   int          m_NumUsedStrings; // number of message strings currently held

   XrtAddToolTipFuncProc m_AddTipFuncProc; // pointer to xrt tooltip func

private:

    void    attachLeft ( int index );
    Widget  createLabel ( int labelType, Boolean bSensitive );
    void    createContent ();
    int     findEmptyCubbieHole ();
    int     insertLabel ( int index, int labelType, const char *labelStr, 
                          const char *tooltip, Boolean bSensitive );
    void    setupLTXLogoBitmap ();
    void    installPixmap ( Widget w, const char* pixStr );
    void    killPopDownList();

    static void shellEH(Widget, XtPointer clientData, XEvent *event, Boolean*);
    static void PopUpList_cb( Widget w, XtPointer, XtPointer call_data );

public:

    // provide a defined form widget in which to install the status bar elements.
    evm_statusbar ( Widget form, int numberOfLabels, 
                   XrtAddToolTipFuncProc addTipFuncProc, 
                   int numberOfStrings = 5 );
    ~evm_statusbar ();

    // Add text to the text message display area
    void SetTextMessage ( const char *text );

    // Create status icons or text
    int InsertIconLabel ( const char *xpm_file_name, const char *tooltip, 
                          Boolean bSensitive ); 
    int InsertTextLabel ( const char *text, const char *tooltip, 
                          Boolean bSensitive );

    // Remove status icons or text
    void RemoveLabel ( int index );

    // Modify status icons or text
    void SetIconLabel ( int index, const char *xpm_file_name );
    void SetTextLabel ( int index, const char *text );

    // Modify decoration
    void SetToolTip ( int index, const char *tooltip );
    void SetSensitive ( int index, Boolean bSensitive );

    // Query status
    int NumLabels ();
    int NumStrings () {return m_NumUsedStrings;};
    int ListSize ();
    Boolean GetSensitive ( int index );
    char *GetTextMessage ( int index );
};

#endif
