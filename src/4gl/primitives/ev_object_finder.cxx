// this file contains enVision-Motif utility functions for object finder.
// started 6-11-03 MEM
//
// REVISION HISTORY
//
// YY-MM-DD  NAME      DESCRIPTION
// --------  --------  -----------
#ifndef _motif_common_hxx_
#include <motif_common.hxx>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <Xm/Xm.h>
#endif

#include <ev_object_finder.hxx>
#include "PrivacyEnum.h"
//
// global variables
//

//
// translation to catch the up/down buttons for the text widget
//
void moveListSelectAC( Widget w, XEvent *ev, String *args, Cardinal *numargs);

static XtActionsRec actions[] =
{
  {(String)"move_list_select", (XtActionProc)moveListSelectAC }
};
const char *picker_translation_table =
    "Ctrl<Key>osfLeft:  move_list_select(left)\n"
    "Ctrl<Key>osfRight: move_list_select(right)\n"
    "<Key>osfUp:        move_list_select(up)\n"
    "<Key>osfDown:      move_list_select(down)\n";

//
// this action call back handles the up/down arrow keys when the text widget
// has the focus. This is necessary to have the text widget mimic the list
// widget in this regard.
//
void moveListSelectAC ( Widget text, XEvent *, String *args, Cardinal *numargs)
{
  if ( *numargs != 1 ) {
      XtWarning( "Incorrect number of parameters to the \"move_list_select\" action" );
      return;
  }

  Widget dialog = XtParent( text );

  // make sure that this event is coming from our dialog text widget.
  if ( dialog && XtIsSubclass(dialog, xmSelectionBoxWidgetClass) ) {
      int position = 0;
      int itemCount = 0;
      int *pos_list = NULL;
      int pos_count = 0;
      XmString *selected = NULL;

      Widget list = XmSelectionBoxGetChild( dialog, XmDIALOG_LIST );
      int offset = 0;
      if ( list && (strcmp(args[0], "up") == 0) ) {
          offset = -1;
      }
      else if ( list && (strcmp(args[0], "down") == 0) ) {
          offset = 1;
      }
      else if ( list && (strcmp(args[0], "left") == 0) ) {
          
          // causes the text to be cleared and all itmes to be deselected
          XmListDeselectAllItems( list );
          XmTextSetString(text, (char *)"");
          return;
      }
      else if ( list && (strcmp(args[0], "right") == 0) ) {
          // causes the text to be filled with the current selection
          offset = 0;
      }
      else {
          // we're missing something so exit
          return;
      }
      // figure out how many there are so we don't go over
      XtVaGetValues( list, XmNitemCount, &itemCount, NULL );//32_to_64 porting

      // ok, try and do the browse....

      // get current position -- only dealing with single selection
      if ( itemCount && XmListGetSelectedPos(list, &pos_list, &pos_count) ) {
          position = pos_list[0];
          XtFree((char*)pos_list);
          pos_list = NULL;
      }
      else {
          offset = 1; // make sure the first one is always selected the first
                      // time.
      }
      // adjust the position by the offset
      position += offset;

      // adjust the position to fit the size of the list contents
      if ( (position > itemCount) || (position < 1) ) {
         return;
      }

      // set the selection -- DON'T Notify or there'll be pain.
      // heck, that's why we're doing this in the first place!
      XmListSelectPos( list, position, False );

      // now, get the selection text and a few other things for setting up
      // the new selection
      int visible = 1,top = 0;
      XtVaGetValues( list, XmNselectedItems, &selected, XmNvisibleItemCount, &visible,
                     XmNtopItemPosition, &top, NULL );//32_to_64 porting

      // if the new position is already showing, then don't do anything.
      // this scrolls the selected item into view
      if ( (position < top) || (position >= top + visible) ) {
          if ( offset > 0)  {
              XmListSetBottomPos( list, position );
          }
          else if ( offset < 0 ) {
              XmListSetPos( list, position );
          }
      }

      // place the selection text into the text widget. Only
      // one goes into the text widget.
      XmTextSetString(text, (char *)"");
      if ( selected && selected[0] ) {
          char * string = NULL;
          
          XmStringGetLtoR( selected[0], XmSTRING_DEFAULT_CHARSET, &string );
          XmTextSetString( text, string );
          XmTextSetInsertionPosition( text, XmStringLength(selected[0]) );
          XtFree( string );
      }
   }
}

//
// ManageDialogCenteredOnPointer is used in place of XtManageChild for
// popping up a dialog to enable the dialog to be centered under the
// mouse pointer.  For users with their window managers set to pointer-focus,
// pointer-centered dialogs are almost essential, because without them, they
// can't simply begin typing or activating keyboard shortcuts, without first
// moving the pointer into the dialog.
//
static void ManageDialogCenteredOnPointer( Widget dialogChild )
{
    
    // Temporarily set value of XmNmappedWhenManaged
    // to stop the dialog from popping up right away
    Widget shell = XtParent( dialogChild );
    XtVaSetValues( shell, XmNmappedWhenManaged, False, NULL );//32_to_64 pointer
    
    // Manage the dialog
    XtManageChild( dialogChild );

    // Get the pointer position (x, y)
    Window root, child;
    int x, y, winX, winY;
    unsigned int mask;
    XQueryPointer( XtDisplay(shell), XtWindow(shell), &root, &child,
                   &x, &y, &winX, &winY, &mask );

    // Translate the pointer position (x, y) into a position for the new
    // window that will place the pointer at its center
    unsigned int width, height, borderWidth, depth;
    XGetGeometry( XtDisplay(shell), XtWindow(shell), &root, &winX, &winY,
    	          &width, &height, &borderWidth, &depth );
    width += 2 * borderWidth;
    height += 2 * borderWidth;
    x -= width/2;
    y -= height/2;

    // Ensure that the dialog remains on screen
    int maxX = XtScreen( shell )->width - width;
    int maxY = XtScreen( shell )->height - height;
    if (x < 0) x = 0;
    if (x > maxX) x = maxX;
    if (y < 0) y = 0;
    if (y > maxY) y = maxY;

    // Set desired window position in the DialogShell
    XtVaSetValues( shell, XmNx, x, XmNy, y, NULL );
    
    // Map the widget
    XtMapWidget( shell );
    
    // Restore the value of XmNmappedWhenManaged
    XtVaSetValues( shell, XmNmappedWhenManaged, True, NULL );//32_to_64 porting
}

void ev_object_finder::default_button_cb( Widget, XtPointer client_data, XtPointer )
{
   ev_object_finder * cntxt = (ev_object_finder*)client_data; // our this
   if ( cntxt->m_dialog ) {
        XtUnmanageChild ( cntxt->m_dialog );
   }

   if ( cntxt->m_list ) {
       delete cntxt->m_list;
       cntxt->m_list = NULL;
   }
}

void ev_object_finder::default_verify_cb( Widget, XtPointer client_data, 
                                          XtPointer call_data )
{
    XmTextVerifyCallbackStruct * tvs = (XmTextVerifyCallbackStruct*)call_data;
    ev_object_finder * cntxt = (ev_object_finder*)client_data; // our this

    // check all the incoming ptrs and make sure we're only doing this in
    // response to a key press (don't do it on other events like expose or map)
    if ( cntxt && tvs && tvs->event && tvs->event->type == KeyPress ) {

        char *new_string = NULL; // this will hold what the string will be
        char *current = NULL;
        XmTextPosition right = 0, left = 0, insert = 0;
        char xkey[21] = "";
        KeySym keysym = XK_VoidSymbol;
        //int len = 0;
        int item = -1;

        // what happens if our list is empty? I guess we don't do anything
        if ( cntxt->m_list == NULL || cntxt->m_list->list_length() == 0 ) {
            return;
        }

        // find our child widgets
        Widget list = cntxt->GetSelectionBoxChild ( XmDIALOG_LIST );
        Widget text = cntxt->GetSelectionBoxChild ( XmDIALOG_TEXT );

        /*
         * Use the XmText widget functions to manipulate the text to what it would
         * be if the change is allowed. We have to do this here because this is 
         * the verify callback, the real text widget hasn't been updated yet.
         */

        // get the current string that is in the text widget as we're going to have
        // to look at the tvs and what's there currently to glue them together
        current = XmTextGetString( text );
        XmTextSetString( cntxt->m_hidden_text, (char *)EV_NS(current) );

        // set up the insertion point to be the same in the hiddent text
        insert = XmTextGetInsertionPosition( text );
        XmTextSetInsertionPosition( cntxt->m_hidden_text, insert );
        
        // if we are applying a backspace, then truncate it now
        /*len =*/ XLookupString( (XKeyEvent *)tvs->event, xkey, sizeof(xkey) - 1, &keysym, NULL );
        if ( keysym == XK_BackSpace) {
            if ( !XmTextGetSelectionPosition( text, &left, &right ))  {
                left = insert-1;
                right = insert;
            }
            if ( left == right ) {
                left -= 1; // make sure we delete the character to the left of the insertion
            }
            XmTextSetSelection( cntxt->m_hidden_text, left, right, 
                                tvs->event->xkey.time );
            XmTextRemove( cntxt->m_hidden_text );
        }
        else if (keysym == XK_Delete) {
            if ( !XmTextGetSelectionPosition(text, &left, &right ))  {
                left = insert;
                right = insert+1;
            }
            if ( left == right ) {
                right += 1; // make sure we delete the character to the right of the insertion
            }
            XmTextSetSelection( cntxt->m_hidden_text, left, right, 
                                tvs->event->xkey.time );
            XmTextRemove( cntxt->m_hidden_text );
        }
        else {
            if (XmTextGetSelectionPosition( text, &left, &right ))  {
                XmTextSetSelection( cntxt->m_hidden_text, left, right, 
                                    tvs->event->xkey.time );
                XmTextRemove( cntxt->m_hidden_text );
            }
            XmTextInsert( cntxt->m_hidden_text, insert, tvs->text->ptr );

            if ( cntxt->m_value_cb ) {
                XtAddCallback( text, XmNvalueChangedCallback, 
                               (XtCallbackProc)cntxt->m_value_cb, 
                               (XtPointer)cntxt );
            }
        }
        
        // now get our resultant string
        new_string = XmTextGetString( cntxt->m_hidden_text );

        // if we have something to look at, then look for it in our list         
        item = cntxt->FindIt( new_string );
        if ( item >=0 ) {

            int visible = 1, top = 0;
            
            item++; // adjust the char_list index to the XmList index

            // select the found item. We don't notify the list b/c that will
            // cause a conflict of who is updating the text widget and when.
            // that's why I put the translation in on the text widget.
            XmListSelectPos( list, item, False );  
                        
            XtVaGetValues( list, XmNvisibleItemCount, &visible,
                           XmNtopItemPosition, &top, NULL );//32_to_64 porting

            // if the new position is already showing, then don't do anything.
            if ( item >= top + visible ) {
                XmListSetBottomPos( list, item );
            }
            else if ( item < top ) {
                XmListSetPos( list, item );
            }
        }
        else {
            // we have nothing in the search string, so don't select anything!
            XmListDeselectAllItems( list );
            XmListSetPos( list, 1 );
        }
        if ( new_string ) XtFree( new_string );
        if ( current ) XtFree( current );
    }
}


static const char* PrivatePrefix = "(P)";
void getNameList(char** names, ev_type type)
{
    std::vector<BaseSymbol*> objs = EV_GetObjectPtrVector(type);
    int idx = 0;
    for (auto obj: objs)
        sprintf(names[idx++], "%s%s", (obj->GetDerivedPrivacy() == stgcore::Privacy::Private ? PrivatePrefix : ""), obj->GetName());
}

void ev_object_finder::default_value_changed_cb( Widget text, XtPointer client_data, 
                                                 XtPointer call_data )
{
    XmAnyCallbackStruct * acs = (XmAnyCallbackStruct*)call_data;
    ev_object_finder * cntxt = (ev_object_finder*)client_data; // our this

    // check if we have context, that the reason we're here is because the
    // value has changed, AND that there is an event... if event is null,
    // then we've probably caused this value to change and we should ignore
    // this request.

    XtRemoveAllCallbacks( text, XmNvalueChangedCallback  ); // only available after 
                                                            // a verify callback
    if ( cntxt && acs && acs->reason == XmCR_VALUE_CHANGED && acs->event ) {

        char *current = NULL;
        char *selected = NULL;
        int itemCount = 0 ;
        int *pos_list = NULL;
        int pos_count = 0;
        int position = -1;
        int insert = 0;

        // what happens if our list is empty? I guess we don't do anything
        if ( cntxt->m_list == NULL || cntxt->m_list->list_length() == 0 ) {
            return;
        }
        // find our child widgets
        Widget list = cntxt->GetSelectionBoxChild ( XmDIALOG_LIST );

        // get the current string that is in the text widget as we're going to have
        // to look at the tvs and what's there currently to glue them together
        current = XmTextGetString( text );

        // get up the insertion point
        insert = XmTextGetInsertionPosition( text );

        // figure out how many there are so we don't go over
        XtVaGetValues( list, XmNitemCount, &itemCount, NULL );//32_to_64 porting

        // ok, try and do the browse....

        // get current position -- only dealing with single selection
        if ( itemCount && XmListGetSelectedPos(list, &pos_list, &pos_count) ) {
            position = pos_list[0]-1;
            XtFree((char*)pos_list);
            pos_list = NULL;
        }
        if (position >= 0 && position < cntxt->m_list->list_length()) {
           
            selected = cntxt->m_list->get_entry(position);
            if (selected) {
                int right = 0;
                int left = insert;
                char *tmp = current;
                int len = strlen(selected);
                
                XmTextSetString( text, selected );

                while (*tmp && *selected) {
                    if (*tmp == *selected) {
                        right++;
                        tmp++;
                        selected++;
                    }
                    else {
                        break;
                    }
                }
                if (right > 0 && right < len) {
                    left = right;
                    right = len;
                    XmTextSetSelection( text, left, right, 
                                        XtLastTimestampProcessed(XtDisplay(cntxt->m_dialog)) );
                    XmTextSetInsertionPosition( text, left );
                }
                else XmTextSetInsertionPosition( text, insert );
            }
        }

        if ( current ) XtFree( current );
    }
}

void ev_object_finder::default_map_cb( Widget, XtPointer client_data, XtPointer ) 
{
  int num = 0;                 // number of objects found in symbol table
  Widget object_names = None;  // Widget ID in selection box dialog
  ev_object_finder * cntxt = (ev_object_finder*)client_data; // object passed from 
                                                             // enVision_object_list()
  if ( cntxt == NULL ) return;

  // go to the trough 
  if ( cntxt->m_list == NULL || cntxt->m_list->list_length() == 0 ) {
      
      SharedMemory::lock shmLock;                     // get semaphore
      num = TR_GetNumOfNames ( cntxt->m_evType );    // get number of SM objects
                                                     // get list widget from selection dialog box
      object_names = cntxt->GetSelectionBoxChild ( XmDIALOG_LIST );
      XmListDeleteAllItems ( object_names );         // just clear it out, no items
      if ( num > 0 )                                 // lets fill it up, its got contents
      {
          // create our str container if not already created
         if (cntxt->m_list == NULL) {
             cntxt->m_list = new char_list_xt( num, cntxt->MaxNameLength() );   
         }
         else {
             cntxt->m_list->destroy_string_table(); // second creates core
             cntxt->m_list->clear_list();
         }
         // get names from symbol table
         TR_GetDisplayNameList ( cntxt->m_list->get_list(), num, cntxt->MaxNameLength(), 
                          cntxt->m_evType );
         
         // send it to list widget
         if (cntxt->m_handlePrivacy)
             BuildPrivacyObjectList(object_names, cntxt->m_evType);
         else
             XmListAddItems ( object_names, cntxt->m_list->create_string_table(), num, 0 );  
      }
  } 

  // initialize text field widget
  Widget text = cntxt->GetSelectionBoxChild( XmDIALOG_TEXT ); 
  XmTextSetString( text, (char *)"" );
}

extern void PrivacyListCallback (Widget widget, XtPointer client_data, XmListCallbackStruct *callback);

// Replace the default callbacks for the list widget so that we can remove the privacy icon
// before we return it to the caller.
void ev_object_finder::replaceListCallbacks()
{
    if (!m_dialog)
        return;

    Widget list = GetSelectionBoxChild(XmDIALOG_LIST);
    XtRemoveAllCallbacks(list, XmNbrowseSelectionCallback);
    XtRemoveAllCallbacks(list, XmNdefaultActionCallback);
    XtAddCallback(list, XmNbrowseSelectionCallback, (XtCallbackProc)PrivacyListCallback, (XtPointer)m_dialog);
    XtAddCallback(list, XmNdefaultActionCallback, (XtCallbackProc)PrivacyListCallback, (XtPointer)m_dialog);
}

ev_object_finder::ev_object_finder( Widget parent, bool handlePrivacy )
: m_dialog(NULL),
  m_evType(EV_NOTHING),
  m_parent(parent),
  m_list(NULL),
  m_value_cb(default_value_changed_cb), 
   _application_data(NULL),
  m_handlePrivacy(handlePrivacy)
{
    Cardinal ac = 0;
    Arg      args[25];
    Widget   text = None;
    XmString s1 = NULL;

    // create selection dialog
    ac = 0;
  //  XtSetArg( args[ac], XmNmustMatch, True ); ac++; // mustMatch prevents text entry.
    XtSetArg( args[ac], XmNresizePolicy, XmRESIZE_NONE ); ac++;
    m_dialog = XmCreateSelectionDialog( m_parent, (String) "enVisionObjectFinder", args, ac );

    XtVaSetValues( XtParent(m_dialog), XmNtitle,"Find Object",NULL );
    XtVaSetValues( m_dialog, XmNselectionLabelString,
                   s1= XmStringCreateSimple((char *)"Selection:"),NULL );
    XmStringFree(s1);

    XtAppAddActions( XtWidgetToApplicationContext(m_dialog), 
                      actions, XtNumber(actions) );

    // set up default callbacks.
    XtAddCallback( m_dialog, XmNcancelCallback, 
                   (XtCallbackProc)default_button_cb, (XtPointer)this ); 

    XtAddCallback( m_dialog, XmNokCallback, 
                   (XtCallbackProc)default_button_cb, (XtPointer)this );  

    XtAddCallback( m_dialog, XmNapplyCallback, 
                   (XtCallbackProc)default_button_cb, (XtPointer)this );  

    XtAddCallback( m_dialog, XmNhelpCallback, 
                   (XtCallbackProc)default_button_cb, (XtPointer)this );  

    XtAddCallback( m_dialog, XmNmapCallback, 
                   (XtCallbackProc)default_map_cb, (XtPointer)this );  

    text = GetSelectionBoxChild( XmDIALOG_TEXT);
    XtAddCallback( text, XmNmodifyVerifyCallback, 
                   (XtCallbackProc)default_verify_cb, (XtPointer)this );

    XtOverrideTranslations( text, XtParseTranslationTable(picker_translation_table) ); 

    if (handlePrivacy)
        replaceListCallbacks();

    // setup our hidden text widget for text processing.
    m_hidden_text = XmCreateText( m_dialog, (String)"hidden", NULL, 0 );

    // dump these, we dont want to look at them!
    ViewChild( XmDIALOG_HELP_BUTTON, False );
    ViewChild( XmDIALOG_APPLY_BUTTON, False );
}


ev_object_finder::ev_object_finder( Widget parent, Widget imported_dlog, bool handlePrivacy )
: m_dialog(imported_dlog),
  m_evType(EV_NOTHING),
  m_parent(parent),
  m_list(NULL),
  m_value_cb(default_value_changed_cb),
  _application_data(NULL),
  m_handlePrivacy(handlePrivacy)
{

    XtAppAddActions( XtWidgetToApplicationContext(m_dialog), actions, 
                     XtNumber(actions) );

    Widget text = GetSelectionBoxChild( XmDIALOG_TEXT);
    XtAddCallback( text, XmNmodifyVerifyCallback, 
                   (XtCallbackProc)default_verify_cb, (XtPointer)this );

    XtAddCallback( m_dialog, XmNmapCallback, 
                   (XtCallbackProc)default_map_cb, (XtPointer)this );

    XtOverrideTranslations( text, 
                            XtParseTranslationTable(picker_translation_table) ); 

    if (handlePrivacy)
        replaceListCallbacks();

    // setup our hidden text widget for text processing.
    m_hidden_text = XmCreateText( m_dialog, (String)"hidden", NULL, 0 );
}

// SPR 95700 2/3/2004 MEM 
void ev_object_finder::Hide()
{
    if ( m_dialog && XtIsManaged(m_dialog)) { //145846 2013-03-28 MEM
        XtUnmanageChild( m_dialog ); // leave the destory to the parent
    }

}
ev_object_finder::~ev_object_finder( )
{
    if ( m_dialog && XtIsManaged(m_dialog)) {//145846 2013-03-28 MEM
        XtUnmanageChild( m_dialog ); // leave the destory to the parent
    }
    ClearList();

    if (m_hidden_text) XtDestroyWidget(m_hidden_text);
    m_hidden_text = NULL;
}

void ev_object_finder::ViewChild( unsigned char which, Boolean view )
{
    if ( m_dialog ) {
        Widget w = GetSelectionBoxChild( which );
        if ( w && view ) {
            XtManageChild( w );
        }
        else if ( w && !view ) {
            XtUnmanageChild( w );
        }
    }
}

void ev_object_finder::RaiseWindow()
{
    XWindowAttributes winAttr;
    if (m_dialog) {
        Display *display = XtDisplay(m_dialog);
        Window w = XtWindow(m_dialog);

        XGetWindowAttributes(display, w, &winAttr);
        if (winAttr.map_state == IsViewable)
            XSetInputFocus(display, w, RevertToParent, CurrentTime);	
        UnisonRaiseDialog (display, w); // 140398 XMapRaised replacement
    }
}
void ev_object_finder::SelectInList( const char * seed )
{
    if(seed && m_list)
    {
        // see if we can find the see in the list. If so, then select it.
        Widget list = GetSelectionBoxChild( XmDIALOG_LIST );
        int item = FindIt( seed );
        if ( item >= 0 ) 
        {
            int visible = 1, top = 0;

            item++; // adjust the char_list index to the XmList index

            // select the found item. We don't notify the list b/c that will
            // cause a conflict of who is updating the text widget and when.
            // that's why I put the translation in on the text widget.
            XmListSelectPos( list, item, False );

            XtVaGetValues( list, XmNvisibleItemCount, &visible,
                           XmNtopItemPosition, &top, NULL );//32_to_64 porting

            // if the new position is already showing, then don't do anything.
            if ( item >= top + visible ) {
                XmListSetBottomPos( list, item );
            }
            else if ( item < top ) {
                XmListSetPos( list, item );
            }
        }
        else {
            XmListDeselectAllItems( list );
            XmListSetPos( list, 1 );
        }
    }
}

void ev_object_finder::Show( ev_type type, XtCallbackProc ok_callback,
                             const char *list_name, const char *seed )
{
    if ( m_dialog == NULL ) {
        return;
    }

    // if we're already visible, then don't change a thing.
    if (XtIsManaged(m_dialog)) {
        SetEvType( type );
        RaiseWindow();
        return;
    }

    SetEvType( type, True );

    if( list_name != NULL && strlen(list_name) && list_name[0] )  {
      XmString tmpstr = XmStringCreateSimple( (char*)list_name ); 
        XtVaSetValues( m_dialog,XmNlistLabelString,tmpstr,NULL );
        XmStringFree( tmpstr );
    }
    
    if (ok_callback) {
        SetCallback( XmNokCallback, ok_callback );
    }

    ManageDialogCenteredOnPointer( m_dialog );  // make the selection dialog box show up.

    Widget text = GetSelectionBoxChild( XmDIALOG_TEXT ); 
    XmTextSetString( text, (char*)(seed?seed:"")); // SPR 95700 2/3/2004 MEM
    if ( seed  &&  *seed ) {
        int length = strlen( seed );
        XmTextSetSelection( text, 0, length, 
                            XtLastTimestampProcessed(XtDisplay(m_dialog)) );

        SelectInList( seed );
    }
}

void ev_object_finder::ClearList()
{
    if ( m_list ) {
        delete m_list;
        m_list = NULL;
    }
    if ( m_dialog ) {
        Widget text = GetSelectionBoxChild( XmDIALOG_TEXT ); 
        XmTextSetString( text, (char *)"" );

        Widget list = GetSelectionBoxChild ( XmDIALOG_LIST );
        XmListDeleteAllItems( list );
    }
}

Widget ev_object_finder::GetSelectionBoxChild( unsigned char which )
{
    if ( m_dialog ) {
        return XmSelectionBoxGetChild ( m_dialog, which );
    }
    return None;
}

void ev_object_finder::SetEvType( ev_type type, Boolean suppressRedraw )
{
    if ( m_list && m_evType != type) {
        delete m_list;
        m_list = NULL;
    }
    m_evType = type;

    if (!suppressRedraw) XtCallCallbacks( m_dialog, XmNmapCallback, this );
}

void ev_object_finder::setCallback( Widget w, char *which, XtCallbackProc cb )
{
    if ( w == NULL ) {
        return;
    }
    XtRemoveAllCallbacks( w, which );
    
    if ( cb ) {
        XtAddCallback( w, which, (XtCallbackProc)cb, (XtPointer)this );
    }
}

void ev_object_finder::SetCallback( char *which, XtCallbackProc cb )
{
    if (which == NULL) {
        return;
    }
    if ( strcmp(which, XmNokCallback)== 0 ){
        setCallback( m_dialog, which, (XtCallbackProc)cb );
    }
    else if ( strcmp(which, XmNapplyCallback)== 0 ){
        setCallback( m_dialog, which, (XtCallbackProc)cb );
    }
    else if ( strcmp(which, XmNcancelCallback)== 0 ){
        setCallback( m_dialog, which, (XtCallbackProc)cb );
    }
    else if ( strcmp(which, XmNmapCallback)== 0 ){
        setCallback( m_dialog, which, (XtCallbackProc)cb );
    }
    else if ( strcmp(which, XmNmodifyVerifyCallback)== 0 ) {
       Widget text = GetSelectionBoxChild( XmDIALOG_TEXT );
       setCallback( text, which, (XtCallbackProc)cb );
    }
    else if ( strcmp(which, XmNvalueChangedCallback)== 0 ) {
       m_value_cb = cb;
       Widget text = GetSelectionBoxChild( XmDIALOG_TEXT );
       setCallback( text, which, (XtCallbackProc)cb );
    }
    else if ( strcmp(which, XmNhelpCallback) == 0 ) {
        setCallback( m_dialog, which, (XtCallbackProc)cb );
    }
}

int ev_object_finder::FindIt(const char *search_string)
{
    int retval = -1;
    int length = 0;

    if ( search_string && m_list && (length = strlen(search_string)) ) {

        int num = m_list->list_length();
        for ( int ii = 0; ii < num; ii++ ) {

            // if the string is similar to one in the list, then mark it found
            if ( strncmp(m_list->get_entry(ii), search_string, length) == 0 ) {
                retval = ii;
                break;
            }
        }
    }
    return retval;
}

void ev_object_finder::SetSelectionPolicy( unsigned char policy )
{
    if ( m_dialog ) {

        Widget list = GetSelectionBoxChild ( XmDIALOG_LIST );
        XtVaSetValues( list, XmNselectionPolicy, policy, NULL );
    }
}

void ev_object_finder::SetCachedArray(char_list_xt* new_list, Boolean suppressRedraw)
{
    ClearList();
    m_list = new_list;
    if (!suppressRedraw) XtCallCallbacks( m_dialog, XmNmapCallback, this );
}

void ev_object_finder::SetString( char* which, const char* string )
{
    if (which == NULL) {
        return;
    }

    if ( strcmp(which, XmNlistLabelString) == 0 ){
        XmString s1 = NULL;
        XtVaSetValues( m_dialog, XmNlistLabelString,
                       s1= XmStringCreateSimple((char*)((string)?string:"")), NULL );
        XmStringFree(s1);    
    }
    else if ( strcmp(which, XmNtitle) == 0 ){
        XtVaSetValues( XtParent(m_dialog), XmNtitle, (string)?string:"", NULL );
    }
    else if ( strcmp(which, XmNselectionLabelString) == 0 ){
        XmString s1 = NULL;
        XtVaSetValues( m_dialog, XmNselectionLabelString,
                       s1= XmStringCreateSimple((char*)((string)?string:"")), NULL );
        XmStringFree(s1);
    }
    else if ( strcmp(which, XmNlabelString) == 0 ) {

        XmString s1 = NULL;
        Widget selectionLabel = GetSelectionBoxChild( XmDIALOG_SELECTION_LABEL );
        XtVaSetValues( selectionLabel, XmNlabelString, 
                       s1= XmStringCreateSimple((char*)((string)?string:"")), NULL );
        XmStringFree(s1);
    }
}
