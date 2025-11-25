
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
//
// Author:      Mylene Marquez (MEM)
// Module:      ev_statusbar.cxx
// Created:     8 2002, 2002
//
//    This module follows programming conventions which I would prefer were
//    kept intact (at least as long as I am maintaining it).
//
//    1) Variable names
//       * Global variables, including (static) module globals, begin with
//     a capital letter
//   * Member variables begin with m_
//   * Local variables begin with a lowercase letter
//   * Constants are all-caps
//
//    2) Function names
//   * Global functions and public member functions begin with a capital
//     letter
//   * module-local functions and private and protected member functions
//         begin with a lowercase letter
//
//    3) Comments
//       * Normal (//-style) comments apply to contiguous (no empty lines)
//     code or complete code block below them
//   * Floating comments (no-contiguous code) apply generally to more
//     than the first commented code section below them
//   * Extended comments (blank // comment lines before and after) apply
//     to entire routine or line groups until next extended comment
//
// This file contains the code necessary to support envision Status Bar.
// It is separated into 2 pieces: 1) general support code 2) ev_statusbar class 
// code
///////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ***********************************************
// X Includes
 
// IMPORT -- LOCAL LIBRARIES **************************************************

#ifndef  STATUS_BAR
#include <evm_statusbar.hxx>
#endif

// CONSTANT DECLARATION *******************************************************
// Time in milliseconds to recognize as a menu-post click vs. a drag (there
// should be some Xm constant for this, but I can't find it).
const int CLICK_TIME = 300;

// MODULE DATA STRUCTURES DECLARATIONS ****************************************

// GLOBAL DECLARATIONS ********************************************************

Time postTime;

// PROTOTYPES *****************************************************************    

/*************************************************************************************

*************************************************************************************/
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
void evm_statusbar::installPixmap( Widget w, const char* pixStr )
{
    Pixel bg = 0, fg = 0;
    char bm_file[132];
    Arg args[20];
    int ac = 0;
    Pixmap pix;

    if (( pixStr == NULL ) || ( w == NULL )) {
        return;
    }

    char *pixfile = (char *)tr_find_file( getenv( "BITMAP_PATH"), (char *)pixStr ); 
    sprintf( bm_file, "%s", pixfile ? pixfile : pixStr);
    XtVaGetValues ( w, XmNbackground, &bg, XmNforeground, &fg, NULL );
    pix = XmGetPixmap ( XtScreen(w), bm_file, fg, bg );
    
    ac=0;
    XtSetArg(args[ac], XmNlabelType, XmPIXMAP); ac++;
    XtSetArg(args[ac], XmNlabelPixmap, pix); ac++;
    XtSetArg(args[ac], XmNrecomputeSize, True); ac++;
    XtSetValues ( w, args, ac );
}
/*
 * FUNCTION:    shellEH
 * PURPOSE:     Event handler for list shell widget.  Processes button presses
 *              and button releases and generally dictates what happens when 
 *              the user clicks or unclicks while the popup list is displayed.
 */
void evm_statusbar::shellEH(Widget, XtPointer clientData, XEvent *event,
	Boolean*)
{
    // For some unimaginable reason, this event handler gets the event
    // which triggered the popup, even though the shell did not even exist
    // yet when it was generated.  Ignore this initial button down event
    evm_statusbar *bar = (evm_statusbar*)clientData;
    
    // Determine if the event occured inside or outside of the popup
    Window window = event->xbutton.window;
    Boolean inList = window == XtWindowOfObject(bar->m_List);
    
    // If this is a button release, check if either the release is inside the
    // list, or the event time is close enough to the original button press
    // which popped up the menu to be a simple click.  In either of these
    // cases, leave the list posted, otherwise pop it down.
    if (event->type == ButtonRelease) {
    	if ((event->xbutton.time > postTime + CLICK_TIME) && (!inList)) {
    	    bar->killPopDownList();
        }
    	return;
    }

    // Button press.  Pop down if outside of list or scroll bars
    if (!inList )   {
        bar->killPopDownList();
    }
}
/*
 * FUNCTION:    killPopDownList
 * PURPOSE:     Pop down the currently posted list, either accepting or 
 *              rejecting the current list selection.  In either case, clean up
 *              unsightly mess of widgets, grabs, and allocated memory.
 */
void evm_statusbar::killPopDownList()
{
    if ((m_Shell == NULL) || (m_List == NULL))
	return;
    
    // Pop down the list and remove all the grabs
    XtPopdown(m_Shell);
    XtUngrabPointer(m_Shell, CurrentTime);
    XtUngrabKeyboard(m_List, CurrentTime);
    
    // Destroy all the widgets
    //XtDestroyWidget(m_Shell);
    XtUnrealizeWidget( m_List );
    XtUnrealizeWidget( m_Shell );
}
/*
 * FUNCTION:    PopUpList_cb
 * PURPOSE:     Creates the shell to display the list. Adjusts the size according
 *              to the status text widget.
 */
void evm_statusbar::PopUpList_cb( Widget , XtPointer client_data, XtPointer call_data )
{   
    XmArrowButtonCallbackStruct *arrowStruct = (XmArrowButtonCallbackStruct*)call_data;

    evm_statusbar *bar = (evm_statusbar*)client_data;

    if ((bar != NULL) && (bar->m_Shell != NULL) && (bar->m_List != NULL)) {
        
        XmListDeleteAllItems ( bar->m_List ); 
        XmListAddItems ( bar->m_List, bar->m_Queue->create_string_table(), 
                         bar->m_NumUsedStrings, 0 );  

        // now, select the first item in the list and notify our callback
        XmListSelectPos( bar->m_List, 1, True);

        Display *display = XtDisplay( bar->m_StatusForm );
        int displayWidth = DisplayWidth( display, DefaultScreen(display) );
        int displayHeight = DisplayHeight( display, DefaultScreen(display) );

        Position rootX, rootY;
        XtTranslateCoords(bar->m_StatusForm, 0, 0,  &rootX, &rootY);
        Dimension left = 0, top = 0, right = 0, shellWidth = 0, shellHeight = 0;
        XtVaGetValues( bar->m_StatusText, XmNx, &left, XmNy, &top,
                       XmNwidth, &shellWidth, NULL );

        shellHeight = bar->m_NumUsedStrings * 25;

        // convert status text's geometry to absolute values
        left += rootX;
        right = rootX + shellWidth;
        top += rootY;

        // calculate the shell's geometry given the converted values. The shell
        // is supposed to sit above the status text and be the same width.
        shellWidth = (shellWidth < displayWidth)?shellWidth : displayWidth;
        int shellX =  left;
        if (shellX + shellWidth > displayWidth) shellX = displayWidth - shellWidth;

        int shellY = top - shellHeight;
        if (shellY + shellHeight > displayHeight) {
             if (top - shellHeight >= 0)    {
                 shellY = top - shellHeight;
             }
             else if (top > displayHeight - shellY) {
                 shellY = 0;
                 shellHeight = top;
             } 
             else  {
                 shellHeight = displayHeight - shellY;
             }
        }

        postTime = arrowStruct->event->xbutton.time;

        XtVaSetValues( bar->m_Shell, XmNx, shellX, XmNy, shellY,
                       XmNwidth, shellWidth, XmNheight, shellHeight, 
                       XmNuserData, postTime, NULL);
        XtManageChild( bar->m_Shell );
        XtVaSetValues( bar->m_List, XmNx, shellX, XmNy, shellY,
                       XmNwidth, shellWidth, XmNheight, shellHeight, NULL);
        XtManageChild( bar->m_List );
        XtRealizeWidget( bar->m_List );
        XtRealizeWidget( bar->m_Shell );
        XtPopupSpringLoaded( bar->m_Shell );
        XtGrabPointer( bar->m_Shell, True, ButtonPressMask | ButtonReleaseMask,
                       GrabModeAsync, GrabModeAsync, None, 
                       XmGetMenuCursor( XtDisplay(bar->m_StatusForm )),
                       CurrentTime );
        XtGrabKeyboard( bar->m_Shell, False, GrabModeAsync, GrabModeAsync, 
                        CurrentTime );
    }
}
/*
 * FUNCTION:    setupLTXLogoBitmap
 * PURPOSE:     Draws the LTX logo whereever the m_LtxLabel has been placed.
 *              The foreground and background of the bm is set to whatever
 *              colors are currently in use in the window.
 */
void evm_statusbar::setupLTXLogoBitmap() 
{
    installPixmap( m_LtxLabel,  "ltx.bm" ) ;
}
/*
 * FUNCTION:    createContent
 * PURPOSE:     Draws the LTX logo whereever the m_LtxLabel has been placed.
 *              The foreground and background of the bm is set to whatever
 *              colors are currently in use in the window.
 */
void evm_statusbar::createContent()
{
    Arg     args[20];
    int     ac = 0;
    int     ii = 0;
    Pixel   bg = 0;

    if ( m_StatusForm != NULL ) {       

        // reset our status background to be that of the window. That way,
        // it show up as one might expect.
        XtVaGetValues( m_StatusForm, XmNbackground, &bg, NULL );

        XtSetArg(args[ac], XtNoverrideRedirect, True); ac++;
        XtSetArg(args[ac], XtNallowShellResize, True); ac++;
        XtSetArg(args[ac], XtNsaveUnder, True); ac++;
        m_Shell = XtCreatePopupShell( "popupshell", topLevelShellWidgetClass, 
                                      (Widget)m_StatusForm, args, ac);

        XtInsertEventHandler( m_Shell, ButtonPressMask | ButtonReleaseMask, True,
                              shellEH, this, XtListHead);

        const int LIST_MARGIN = 4;
        const int LIST_SHADOWS = 2;
        const int SCROLL_BAR_SHADOWS = 1;

        // Create the list, hardcoding all of the spacing resources so we can
        // (relatively) safely calculate the size given the list contents.  Add
        // all of the sick event handlers to the point where it might have been
        // easier to reimplement the list widget than to make it work here.
        Pixel black = BlackPixelOfScreen(DefaultScreenOfDisplay(XtDisplay(m_StatusForm)));
        Pixel white = WhitePixelOfScreen(DefaultScreenOfDisplay(XtDisplay(m_StatusForm)));
        m_PopupFrame = XtVaCreateManagedWidget("popupFrame", xmFrameWidgetClass,
                                               m_Shell, XmNshadowThickness, 
                                               LIST_SHADOWS, XmNtopShadowColor,
                                               white, XmNbottomShadowColor, black,  
                                               NULL);
        ac = 0;
        XtSetArg(args[ac], XmNvisibleItemCount, 15); ac++;
        XtSetArg(args[ac], XmNlistSizePolicy, XmCONSTANT); ac++;
        XtSetArg(args[ac], XmNautomaticSelection, False); ac++;
        XtSetArg(args[ac], XmNscrollBarDisplayPolicy, XmSTATIC); ac++;
        XtSetArg(args[ac], XmNwidth, 173); ac++;
        XtSetArg(args[ac], XmNheight, 234); ac++;
        m_List = XmCreateList(m_PopupFrame, "m_List", args, ac);
        XtManageChild(m_List);

        ac = 0;
        XtSetArg(args[ac], XmNcursorPositionVisible, False); ac++;
        XtSetArg(args[ac], XmNverifyBell, False); ac++;
        XtSetArg(args[ac], XmNscrollHorizontal, True); ac++;
        XtSetArg(args[ac], XmNtraversalOn, False); ac++;
        XtSetArg(args[ac], XmNbackground, bg); ac++;
        XtSetArg(args[ac], XmNshadowThickness, 0); ac++;
        XtSetArg(args[ac], XmNeditable, False); ac++;
        XtSetArg(args[ac], XmNrecomputeSize, True); ac++;
        XtSetArg(args[ac], XmNx, 44); ac++;
        XtSetArg(args[ac], XmNy, 4); ac++;
        m_StatusText = XmCreateText(m_StatusForm, "m_StatusText", args, ac);
        XtManageChild(m_StatusText);

        ac = 0;
        XtSetArg(args[ac], XmNarrowDirection, XmARROW_UP); ac++;
        XtSetArg(args[ac], XmNshadowThickness, 0); ac++;
        XtSetArg(args[ac], XmNwidth, 15); ac++;
        XtSetArg(args[ac], XmNheight, 15); ac++;
        m_Arrow = XmCreateArrowButtonGadget(m_StatusForm, "m_Arrow", args, ac);
        XtManageChild(m_Arrow);

        XtAddCallback( m_Arrow, XmNactivateCallback, evm_statusbar::PopUpList_cb, 
                       (XtPointer)this);
        
        ac = 0;
        XtSetArg(args[ac], XmNshadowType, XmSHADOW_IN); ac++;
        XtSetArg(args[ac], XmNshadowThickness, 1); ac++;
        XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_ANY); ac++;
        XtSetArg(args[ac], XmNx, 723); ac++;
        XtSetArg(args[ac], XmNy, 4); ac++;
        m_Cubbie = XmCreateForm(m_StatusForm, "m_Cubbie", args, ac);
        XtManageChild(m_Cubbie);

        ac = 0;
        XtSetArg(args[ac], XmNmargin, 5); ac++;
        XtSetArg(args[ac], XmNorientation, XmVERTICAL); ac++;
        XtSetArg(args[ac], XmNresizable, True); ac++;
        XtSetArg(args[ac], XmNx, 713); ac++;
        XtSetArg(args[ac], XmNy, 4); ac++;
        m_Separator2 = XmCreateSeparator(m_StatusForm, "m_Separator2", args, ac);
        XtManageChild(m_Separator2);

        ac = 0;
        XtSetArg(args[ac], XmNmargin, 5); ac++;
        XtSetArg(args[ac], XmNorientation, XmVERTICAL); ac++;
        XtSetArg(args[ac], XmNx, 34); ac++;
        XtSetArg(args[ac], XmNy, 4); ac++;
        m_Separator1 = XmCreateSeparator(m_StatusForm, "m_Separator1", args, ac);
        XtManageChild(m_Separator1);

        ac = 0;
        XtSetArg(args[ac], XmNlabelType, XmSTRING); ac++;
        XtSetArg(args[ac], XmNx, 0); ac++;
        XtSetArg(args[ac], XmNy, 4); ac++;
        m_LtxLabel = XmCreateLabel(m_StatusForm, "m_LtxLabel", args, ac);
        XtManageChild(m_LtxLabel);

        ac = 0;
        XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNleftAttachment, XmATTACH_WIDGET); ac++;
        XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNbottomOffset, 4); ac++;
        XtSetArg(args[ac], XmNleftOffset, 2); ac++;
        XtSetArg(args[ac], XmNrightOffset, 9); ac++;
        XtSetArg(args[ac], XmNleftWidget, m_Separator2); ac++;
        XtSetArg(args[ac], XmNtopOffset, 4); ac++;
        XtSetValues(m_Cubbie, args, ac);

        ac = 0;
        XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNrightAttachment, XmATTACH_NONE); ac++;
        XtSetArg(args[ac], XmNleftAttachment, XmATTACH_WIDGET); ac++;
        XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNbottomOffset, 4); ac++;
        XtSetArg(args[ac], XmNleftOffset, 2); ac++;
        XtSetArg(args[ac], XmNtopOffset, 0); ac++;
        XtSetArg(args[ac], XmNleftWidget, m_Arrow); ac++;
        XtSetValues(m_Separator2, args, ac);

        ac = 0;
        XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNrightAttachment, XmATTACH_NONE); ac++;
        XtSetArg(args[ac], XmNleftAttachment, XmATTACH_WIDGET); ac++;
        XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNbottomOffset, 4); ac++;
        XtSetArg(args[ac], XmNleftOffset, 2); ac++;
        XtSetArg(args[ac], XmNtopOffset, 0); ac++;
        XtSetArg(args[ac], XmNleftWidget, m_StatusText); ac++;
        XtSetValues(m_Arrow, args, ac);
        
        ac = 0;
        XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNtopOffset, 4); ac++;
        XtSetArg(args[ac], XmNbottomOffset, 4); ac++;
        XtSetArg(args[ac], XmNleftOffset, 2); ac++;
        XtSetArg(args[ac], XmNrightOffset, 2); ac++;
        XtSetValues(m_List, args, ac);

        ac = 0;
        XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNleftAttachment, XmATTACH_WIDGET); ac++;
        XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNrightOffset, 375); ac++;
        XtSetArg(args[ac], XmNbottomOffset, 0); ac++;
        XtSetArg(args[ac], XmNleftOffset, 0); ac++;
        XtSetArg(args[ac], XmNtopOffset, 4); ac++;
        XtSetArg(args[ac], XmNleftWidget, m_Separator1); ac++;
        XtSetValues(m_StatusText, args, ac);

        ac = 0;
        XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNrightAttachment, XmATTACH_NONE); ac++;
        XtSetArg(args[ac], XmNleftAttachment, XmATTACH_WIDGET); ac++;
        XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNbottomOffset, 4); ac++;
        XtSetArg(args[ac], XmNleftOffset, 2); ac++;
        XtSetArg(args[ac], XmNrightOffset, 0); ac++;
        XtSetArg(args[ac], XmNtopOffset, 4); ac++;
        XtSetArg(args[ac], XmNleftWidget, m_LtxLabel); ac++;
        XtSetValues(m_Separator1, args, ac);

        ac = 0;
        XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNrightAttachment, XmATTACH_NONE); ac++;
        XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNbottomOffset, 0); ac++;
        XtSetArg(args[ac], XmNleftOffset, 0); ac++;
        XtSetArg(args[ac], XmNtopOffset, 4); ac++;
        XtSetValues(m_LtxLabel, args, ac);

        m_CubbieArray = new Widget[m_CubbieSize];
        
        for (ii = 0; (ii < m_CubbieSize) && (m_CubbieArray != NULL); ii++) {
            m_CubbieArray[ii] = NULL;
        }
        setupLTXLogoBitmap();
    }
    else
    {
       fprintf ( stderr, "evm_statusbar error : home Form widget is NULL\n" );
       fprintf ( stderr, "  No status bar will be created.\n" );
    }
}
/*
 * FUNCTION:    attachLeft
 * PURPOSE:     Attaches the target widget to whatever is on its left. If no
 *              other label widget is to the left, then we attach directly to
 *              the cubbie form
 */
void evm_statusbar::attachLeft( int index )
{
    Arg args[20];
    int ac = 0;
    int ii = 0;

    if (( index < 0 ) || ( index >= m_CubbieSize ) 
        || ( m_CubbieArray == NULL )
        || ( m_CubbieArray[index] == NULL )) {
        return;
    }

    // loop until we find something to our left or we exhausted our serach
    for ( ii = 0; ( ii < m_CubbieSize ) && ( m_CubbieArray[ii] == NULL ); 
          ii++ ) ;
    
    if ( ii >= index ) {
        // no one to our left, so attach to the form
        XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNleftOffset, 3); ac++;
    }
    else {
        // some one is to the left, so attach to the widget
        XtSetArg(args[ac], XmNleftAttachment, XmATTACH_WIDGET); ac++;
        XtSetArg(args[ac], XmNleftOffset, 3); ac++;
        XtSetArg(args[ac], XmNleftWidget, m_CubbieArray[ii]); ac++;
    }
    XtSetValues(m_CubbieArray[index], args, ac);
}
/*
 * FUNCTION:    createLabel
 * PURPOSE:     Construct the status bar using the given form as the container.
 *              All other widgets are created internally to the class
 */
Widget evm_statusbar::createLabel( int labelType, Boolean bSensitive )
{
    Widget w = NULL;
    Arg args[20];
    int ac = 0;

    if ( m_Cubbie != NULL ) {

        ac = 0;
        XtSetArg(args[ac], XmNalignment, XmALIGNMENT_CENTER); ac++;
        XtSetArg(args[ac], XmNmarginBottom, 2); ac++;
        XtSetArg(args[ac], XmNmarginTop, 2); ac++;
        XtSetArg(args[ac], XmNlabelType, labelType); ac++;
        XtSetArg(args[ac], XmNrecomputeSize, True); ac++;
        XtSetArg(args[ac], XmNx, 38); ac++;
        XtSetArg(args[ac], XmNy, 1); ac++;
        XtSetArg(args[ac], XmNsensitive, bSensitive); ac++;
        w = XmCreateLabel( m_Cubbie, "iconLabel", args, ac );
    
        XtManageChild(w);

        ac = 0;
        XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNbottomOffset, 1); ac++;
        XtSetArg(args[ac], XmNtopOffset, 1); ac++;
        XtSetValues(w, args, ac);
    }
    return w;
}
/*
 * FUNCTION: InsertIconLabel   
 * PURPOSE:  Creates a label using the xpm as a pixmap If successful, loads it
 *           into the cubbie, attaches the tooltip, and sets the sensitivity of
 *           the label widget   
 */
int evm_statusbar::insertLabel( int index, int labelType, const char *labelStr, 
                               const char *tooltip, Boolean bSensitive )
{
    Boolean  argok = False;

    if (( index < 0 ) || ( index >= m_CubbieSize ) || ( m_CubbieArray == NULL )) {
        return -1;
    }
    m_CubbieArray[index] = createLabel ( labelType, bSensitive );
    if ( m_CubbieArray[index] == NULL ) {
        return -1;
    }
    m_NumUsedLabels++;

    if (( labelType == XmPIXMAP ) && ( labelStr != NULL )) {

        installPixmap( m_CubbieArray[index],  labelStr ) ;
    }
    else if (( labelType == XmSTRING ) && ( labelStr != NULL )) {

      // attach the label string
      XmString tmp0 = XmStringCreateLtoR( (char *)labelStr, XmSTRING_DEFAULT_CHARSET );
      if ( tmp0  ) {
	XtVaSetValues ( m_CubbieArray[index], XmNlabelString, tmp0, NULL );
	XmStringFree ( (XmString)tmp0 );
      }
    }

    // find the left neighbor so we can attach to it. Otherwise, we'll
    // attatch directly to the form.
    attachLeft( index );

    // attach the tooltip using the user's AddTipFunction 
    if (( tooltip != NULL ) && ( m_AddTipFuncProc != NULL )) {
        m_AddTipFuncProc ( m_CubbieArray[index], (char*)tooltip );
    }
    return index;
}

/*
 * FUNCTION:    findEmptyCubbieHole
 * PURPOSE:     Looks at all spaces in the cubbie and returns the index number
 *              of the first empty cubbie that it finds. If no empty cubbie
 *              is found, then it returns -1
 */
int evm_statusbar::findEmptyCubbieHole()
{
    int ii = 0;
    for ( ii = 0; ( ii < m_CubbieSize ) &&  ( m_CubbieArray != NULL ); ii++ ) {
        if ( m_CubbieArray[ii] == NULL ) {
            return ii;
        }
    }
    return -1;
}
/*
 * FUNCTION:    evm_statusbar
 * PURPOSE:     Construct the status bar using the given form as the container.
 *              All other widgets are created internally to the class
 */
evm_statusbar::evm_statusbar ( Widget form, int numberOfLabels, 
                             XrtAddToolTipFuncProc addTipFuncProc,
                             int numberOfStrings )
: m_StatusForm( form ),
  m_LtxLabel( NULL ),
  m_StatusText( NULL ),
  m_Cubbie( NULL ),
  m_Separator1( NULL ),
  m_Separator2( NULL ),
  m_CubbieSize(numberOfLabels),
  m_NumUsedLabels(0),
  m_AddTipFuncProc(addTipFuncProc),
  m_Queue(NULL),
  m_List(NULL),
  m_Arrow(NULL),
  m_NumUsedStrings(0)
{
    if ( form != NULL ) {
        createContent();
        m_Queue = new str_queue(numberOfStrings);
    }
}
/*
 * FUNCTION:    ~evm_statusbar
 * PURPOSE:     Deletes/destroys everything except the passed in form.
 */
evm_statusbar::~evm_statusbar ()
{
    int ii = 0;

    if ( m_CubbieArray != NULL ) {
        for ( ii = 0; ii < m_CubbieSize; ii++ ) {
            RemoveLabel( ii );
        }
        delete m_CubbieArray;
    }
    if ( m_Queue != NULL ) {
        delete m_Queue;
    }
}
/*
 * FUNCTION:    SetTextMessage
 * PURPOSE:     Add text to the text message display area
 */
void evm_statusbar::SetTextMessage(const char *text)
{
    if(( text != NULL ) && ( m_Queue != NULL )) {
        XmTextSetString(m_StatusText, (char*)text);
        m_Queue->insert( text );
        if (m_NumUsedStrings < ListSize()) {
            m_NumUsedStrings++;
        }
    }
}
/*
 * FUNCTION: InsertIconLabel   
 * PURPOSE:  Creates a label using the xpm as a pixmap If successful, loads it
 *           into the cubbie, attaches the tooltip, and sets the sensitivity of
 *           the label widget 
 * RETURNS:  Returns -1 if error  
 */
int evm_statusbar::InsertIconLabel ( const char *xpm_file_name, const char *tooltip, 
                                    Boolean bSensitive )
{
    return insertLabel( findEmptyCubbieHole(), XmPIXMAP, xpm_file_name, tooltip, 
                        bSensitive );
}
/*
 * FUNCTION: InsertTextLabel   
 * PURPOSE:  Creates a label using the text as the labelstring If successful, 
 *           loads it into the cubbie, attaches the tooltip, and sets the 
 *           sensitivity of the label widget   
 */
int evm_statusbar::InsertTextLabel ( const char *text, const char *tooltip, 
                                    Boolean bSensitive )
{
    return insertLabel( findEmptyCubbieHole(), XmSTRING, text, tooltip, bSensitive );
}
/*
 * FUNCTION:  RemoveLabel  
 * PURPOSE:   Unmanages and destroys the label widget. Before returning, the
 *            function reattaches any existing labels to the right of the 
 *            removed label  
 */
void evm_statusbar::RemoveLabel ( int index)
{
    int ii = 0;

    if (( index < 0 ) || ( index >= m_CubbieSize ) 
        || ( m_CubbieArray == NULL ) || ( m_CubbieArray[index] == NULL )) {
        return;
    }
    XtUnmanageChild( m_CubbieArray[index] );
    XtDestroyWidget( m_CubbieArray[index] );
    m_CubbieArray[index] = NULL;
    m_NumUsedLabels--;

    // reattach everyone to our right
    for ( ii = index; ii < m_CubbieSize; ii++ ) {
        attachLeft( ii );
    }
}
/*
 * FUNCTION:  SetIconLabel  
 * PURPOSE:   Without deleting the current label, set the icon. If no label 
 *            exists, then nothing happens.
 */
void evm_statusbar::SetIconLabel ( int index, const char *labelStr )
{
    if (( index < 0 ) || ( labelStr == NULL ) || ( index >= m_CubbieSize ) 
        || ( m_CubbieArray == NULL ) || ( m_CubbieArray[index] == NULL )) {
        return;
    }

    // create the pixmap image and then attach it to the label
    installPixmap( m_CubbieArray[index], labelStr);
}
/*
 * FUNCTION:  SetTextLabel  
 * PURPOSE:   Without deleting the current label, set the labelstring. If no  
 *            label exists, then nothing happens.
 */
void evm_statusbar::SetTextLabel ( int index, const char *labelStr )
{
    Boolean  argok = False;

    if (( index < 0 ) || ( labelStr == NULL ) || ( index >= m_CubbieSize ) 
        || ( m_CubbieArray == NULL ) || ( m_CubbieArray[index] == NULL )) {
        return;
    }
    // attach the label string
    XmString tmp0 = XmStringCreateLtoR( (char *)labelStr, XmSTRING_DEFAULT_CHARSET );
    if ( tmp0 ) {
      XtVaSetValues ( m_CubbieArray[index], XmNselectionLabelString, 
		      tmp0, NULL );
      XmStringFree ( (XmString)tmp0 );
    }
}
/*
 * FUNCTION:  SetToolTip  
 * PURPOSE:   set the targetted label to show the passed in tooltip  
 */
void evm_statusbar::SetToolTip ( int index, const char *tooltip )
{
    if (( index < 0 ) || ( index >= m_CubbieSize ) || ( m_CubbieArray == NULL ) 
        || ( m_CubbieArray[index] == NULL )) {
        return;
    }
    // attach the tooltip using the user's AddTipFunction 
    if (( tooltip != NULL ) && ( m_AddTipFuncProc != NULL )) {
        m_AddTipFuncProc ( m_CubbieArray[index], (char*)tooltip );
    }
}
/*
 * FUNCTION:  SetSensitive  
 * PURPOSE:   Set the sensitivity of the targeted label. 
 * NOTE:      Tooltips are not available when the label is insensitive  
 */
void evm_statusbar::SetSensitive ( int index, Boolean bSensitive )
{
    if (( index < 0 ) || ( index >= m_CubbieSize ) 
        || ( m_CubbieArray == NULL ) || ( m_CubbieArray[index] == NULL )) {
        return;
    }
    XtVaSetValues ( m_CubbieArray[index], XmNsensitive, bSensitive, NULL );
}
/*
 * FUNCTION:  NumLabels  
 * PURPOSE:   Returns the number of labels actually in use  
 */
int evm_statusbar::NumLabels ()
{    
    return m_NumUsedLabels; 
}
/*
 * FUNCTION:   ListSize 
 * PURPOSE:    Returns the number of strings that can be held for viewing. 
 *             This is not necessarily the actual number being held.
 *             If error occurs, it returns -1
 */
int evm_statusbar::ListSize ()
{
    if ( m_Queue != NULL ) {
        return m_Queue->get_size();
    }
    return -1;
}
/*
 * FUNCTION: GetSensitive   
 * PURPOSE:  Returns the sensitivity of the targeted label.   
 */
Boolean evm_statusbar::GetSensitive ( int index )
{
    Boolean bSensitive = False;

    if (( index < 0 ) || ( index >= m_CubbieSize ) 
        || ( m_CubbieArray == NULL ) || ( m_CubbieArray[index] == NULL )) {
        return bSensitive;
    }
    XtVaGetValues ( m_CubbieArray[index], XmNsensitive, &bSensitive, NULL );
    return bSensitive;
}
/*
 * FUNCTION:  GetTextMessage  
 * PURPOSE:   Returns the string from the viewable string list where index 
 *            indicate which string to return.
 *
 * NOTE:      The calling function is responsible for disposing of the string
 *            data when it is finished with it.  
 */
char * evm_statusbar::GetTextMessage ( int  )
{
    if ( m_StatusText == NULL ) return NULL;
    return XmTextGetString( m_StatusText );
}
    
