// this file contains enVision-Motif utility functions for object finder.
// started 7-02-03 MEM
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

#include <evm_pattern_finder.hxx>
//
// global variables
//

//
// translation to catch the up/down buttons for the text widget
//
void pat_moveListSelectAC( Widget w, XEvent *ev, String *args, Cardinal *numargs);

static XtActionsRec actions[] =
{
  { (String)"pat_move_list_select", (XtActionProc)pat_moveListSelectAC }
};
const char *pat_picker_translation_table =
    "Ctrl<Key>osfLeft:  pat_move_list_select(left)\n"
    "Ctrl<Key>osfRight: pat_move_list_select(right)\n"
    "<Key>osfUp:        pat_move_list_select(up)\n"
    "<Key>osfDown:      pat_move_list_select(down)\n";

//
// checks that text is our text widget and that the finder has
// been added. If successful, returns the pointer to the finder
// else, returns NULL.
//
static evm_pattern_finder * GetFinderFromText( Widget text )
{
    evm_pattern_finder * finder = NULL;

    Widget form  = NULL;
        
    if ( text ) {      
        form = XtParent( text );
        if ( form && XtIsSubclass(form, xmFormWidgetClass) &&
             strcmp(EV_NS(XtName(form)), "mainLabelForm") == 0 ) {

            Widget dialog = XtParent( form );
            if ( dialog && XtIsSubclass(dialog, xmFormWidgetClass) &&
                 strcmp(EV_NS(XtName(dialog)), "patternFinder") == 0 ) {

                XtVaGetValues( dialog, XmNuserData, &finder, NULL ); 
            }
        }
    }

    return finder;
}

//
// this action call back handles the up/down arrow keys when the text widget
// has the focus. This is necessary to have the text widget mimic the list
// widget in this regard.
//
void pat_moveListSelectAC ( Widget text, XEvent *, String *args, Cardinal *numargs)
{
    char *current = NULL;
    int position = 0;
    int itemCount = 0;
    int *pos_list = NULL;
    int pos_count = 0;
    int widget_set = PATTERN_SET;
    evm_pattern_finder * finder = NULL;
    Widget list = NULL;
    int offset = 0;

    if ( *numargs != 1 ) {
        XtWarning( "Incorrect number of parameters to the \"pat_move_list_select\" action" );
        return;
    }

    // make sure that this event is coming from our dialog text widget.
    // and get our data pointer to the finder class
    finder = GetFinderFromText( text );

    if ( finder == NULL ) {
        return;
    }

    current = XmTextGetString( text );
    if ( current && current[0] && strchr(current, '.') ) {
        list = finder->GetDialogChild( PP_LIST, LABEL_SET );
        widget_set = LABEL_SET;
    }
    else {
        list = finder->GetDialogChild( PP_LIST, PATTERN_SET );
    }

    if ( list && (strcmp(args[0], "up") == 0) ) {
        offset = -1;

        if ( widget_set == PATTERN_SET ) {
            if ( (current == NULL ) || 
                 (current && !current[0]) ) {

                widget_set = GROUP_SET;
                list = finder->GetDialogChild( PP_LIST, GROUP_SET );
            }
        }
    }
    else if ( list && (strcmp(args[0], "down") == 0) ) {
        offset = 1;

        if ( widget_set == PATTERN_SET ) {
            if ( (current == NULL ) || 
                 (current && !current[0]) ) {

                widget_set = GROUP_SET;
                list = finder->GetDialogChild( PP_LIST, GROUP_SET );
            }
        }
    }
    else if ( list && (strcmp(args[0], "left") == 0) ) {
        PatternWidgetSet *pwee = finder->GetWidgetSet( widget_set );
        char *new_string = NULL;

        // causes the text to be cleared and all itmes to be deselected
        XmListDeselectAllItems( list );
        if ( pwee ) pwee->SelectIt();
        new_string = finder->GetSelectedString();
        if ( new_string ) {
            XmTextSetInsertionPosition( text, strlen(new_string) );
            delete [] new_string;
        }
        if ( current ) XtFree( current );
        return;
    }
    else if ( list && (strcmp(args[0], "right") == 0) ) {
        // causes the text to be filled with the current selection
        offset = 0;

        // if the current selection is pattern and the text matches the
        // current selection, then move to the label list
        if ( widget_set == PATTERN_SET ) {
            char *check = finder->GetSelectedString( PATTERN_SET );
            if ( check && check[0] && strcmp( check, current ) == 0 ) {
                widget_set = LABEL_SET;
                list = finder->GetDialogChild( PP_LIST, LABEL_SET );
            }
            if ( check ) {
                delete [] check;
            }
        }
    }
    else {
        // we're missing something so exit

        if ( current ) XtFree( current );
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

       if ( current ) XtFree( current );
       return;
    }

    // set the selection -- DON'T Notify or there'll be pain.
    // heck, that's why we're doing this in the first place!
    XmListSelectPos( list, position, False );

    // now, get the selection text and a few other things for setting up
    // the new selection
    int visible = 1,top = 0;
    XtVaGetValues( list, XmNvisibleItemCount, &visible,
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
    PatternWidgetSet *pwee = finder->GetWidgetSet( widget_set );
    if ( pwee ) {
        char *group = finder->GetSelectedString( GROUP_SET );
        char *pattern = finder->GetSelectedString( PATTERN_SET );
        char *label = finder->GetSelectedString( LABEL_SET );
        char *new_string = NULL;

        pwee->MapIt( group, pattern, label );
        if ( label ) {
            delete [] label;
        }
        if ( pattern ) {
            delete [] pattern;
        }
        if ( group ) {
            delete [] group;
        }
        new_string = finder->GetSelectedString();
        if ( new_string ) {
            XmTextSetInsertionPosition( text, strlen(new_string) );
            delete [] new_string;
        }
    }

    if ( current ) XtFree( current );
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
    XtVaSetValues( shell, XmNmappedWhenManaged, False, NULL );//32_to_64 porting
    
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

// 
// one of the widget set's list has been selected.
// 
static void set_select_action ( Widget, XtPointer client_data, 
                                XmListCallbackStruct *callback_data )
{
    char *string = NULL;
    PatternWidgetSet * pwee = (PatternWidgetSet*)client_data;

    XmStringGetLtoR( callback_data->item, XmSTRING_DEFAULT_CHARSET, &string );
    TR_DEBUG1(UI_SUPPORT,BIT_27,0,"set_select_action( %s ) ", string );

    if ( pwee != NULL ) {
        pwee->SelectIt( string );
    }
    if ( string ) XtFree ( (char*)string ); 
}

// 
// one of the widget set's list has been selected.
// 
static void set_extendedselect_action ( Widget, XtPointer client_data, 
                                     XmListCallbackStruct *callback_data )
{
    char *string = NULL;
    PatternWidgetSet * pwee = (PatternWidgetSet*)client_data;

    XmStringGetLtoR( callback_data->item, XmSTRING_DEFAULT_CHARSET, &string );
    TR_DEBUG1(UI_SUPPORT,BIT_27,0,"set_extendedselect_action( %s ) ", string );

    if ( pwee != NULL ) {
        pwee->SelectIt( string );
    }
    if ( string ) XtFree ( (char*)string ); 
}

// 
// one of the widget set's filter text field <CR> or apply button has been selected.
// 
static void set_apply_action( Widget FOR_DEBUG( widget ), XtPointer client_data, 
                              XmAnyCallbackStruct * )
{
    TR_DEBUG1(PSEQ_TOOL,BIT_12,0,"set_apply_action( %s )", XtName( widget) );
    PatternWidgetSet * pwee = (PatternWidgetSet*)client_data;

    if ( pwee != NULL ) {

        char * group = NULL;
        char * label = NULL;
        char * pattern = NULL;
        evm_pattern_finder *finder = pwee->GetFinder();
        
        if ( finder ) {
            group   = finder->GetSelectedString( GROUP_SET );
            label   = finder->GetSelectedString( LABEL_SET );
            pattern = finder->GetSelectedString( PATTERN_SET );
        }

        pwee->MapIt( group, pattern, label );

        if ( group ) {
            delete [] group;
            group = NULL;
        }

        if ( label ) {
            delete [] label;
            label = NULL;
        }

        if ( pattern ) {
            delete [] pattern;
            pattern = NULL;
        }
    }
}

void evm_pattern_finder::CloseWindow()
{
    if ( m_dialog ) {
         XtUnmanageChild ( m_dialog );
    }
}

void evm_pattern_finder::default_button_cb( Widget, XtPointer client_data, XtPointer )
{
   evm_pattern_finder * cntxt = (evm_pattern_finder*)client_data; // our this
   if ( cntxt->m_dialog ) {
        XtUnmanageChild ( cntxt->m_dialog );
   }

   if ( cntxt->m_set[GROUP_SET] ) {
       cntxt->m_set[GROUP_SET]->ClearList();
   }
   if ( cntxt->m_set[PATTERN_SET] ) {
       cntxt->m_set[PATTERN_SET]->ClearList();
   }
   if ( cntxt->m_set[LABEL_SET] ) {
       cntxt->m_set[LABEL_SET]->ClearList();
   }
}

void evm_pattern_finder::default_verify_cb( Widget, XtPointer client_data, 
                                            XtPointer call_data )
{
    XmTextVerifyCallbackStruct * tvs = (XmTextVerifyCallbackStruct*)call_data;
    evm_pattern_finder * cntxt = (evm_pattern_finder*)client_data; // our this
    PatternWidgetSet *pset = NULL, *lset = NULL;
    char *dotptr = NULL;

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
      //  if ( !cntxt->IsValid() ) {
      //      return;
      //  }

        // find our child widgets
        Widget text = cntxt->GetDialogChild ( PP_TEXT, 0 );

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
        /*len =*/ XLookupString( (XKeyEvent *)tvs->event, xkey, sizeof(xkey) - 1, 
                             &keysym, NULL );
        if ( keysym == XK_BackSpace) {
            if ( !XmTextGetSelectionPosition( text, &left, &right ))  {
                left = insert-1;
                right = insert;
            }
            if ( left == right ) {
                left -= 1; // make sure we delete the character to the 
                           // left of the insertion
            }
            XmTextSetSelection( cntxt->m_hidden_text, left, right, 
                                tvs->event->xkey.time );
            XmTextRemove( cntxt->m_hidden_text );
        }
        else if (keysym == XK_Delete) {
            if ( !XmTextGetSelectionPosition(text, &left, &right) )  {
                left = insert;
                right = insert+1;
            }
            if ( left == right ) {
                right += 1; // make sure we delete the character to the 
                            // right of the insertion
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

        // get access to the patterwidget sets
        pset = cntxt->GetWidgetSet( PATTERN_SET );
        lset = cntxt->GetWidgetSet( LABEL_SET );

        dotptr = strchr( new_string, '.' );
        if ( dotptr ) {
            *dotptr = '\0';
            dotptr++;
        }

        pset->SelectIt( new_string, True );
        lset->SelectIt( dotptr, True );
        
        if ( new_string ) XtFree( new_string );
        if ( current ) XtFree( current );
    }
}


void evm_pattern_finder::default_value_changed_cb( Widget text, XtPointer client_data, 
                                                 XtPointer call_data )
{
    XmAnyCallbackStruct * acs = (XmAnyCallbackStruct*)call_data;
    evm_pattern_finder * cntxt = (evm_pattern_finder*)client_data; // our this

    // check if we have context, that the reason we're here is because the
    // value has changed, AND that there is an event... if event is null,
    // then we've probably caused this value to change and we should ignore
    // this request.

    XtRemoveAllCallbacks( text, XmNvalueChangedCallback  ); // only available after 
                                                            // a verify callback
    if ( cntxt && acs && acs->reason == XmCR_VALUE_CHANGED && acs->event ) {

        PatternWidgetSet *pset = NULL, *lset = NULL;
        char *current = NULL;
        char *pattern = NULL;
        char *label = NULL;
        char *selected = NULL;
        int selected_length = 0 ;
        int insert = 0;

        // what happens if our list is empty? I guess we don't do anything
        if ( !cntxt->IsValid() ) {
            return;
        }

        // get the current string that is in the text widget as we're going to have
        // to look at the tvs and what's there currently to glue them together
        current = XmTextGetString( text );

        // get up the insertion point
        insert = XmTextGetInsertionPosition( text );

        pattern = cntxt->GetSelectedString( PATTERN_SET );
        label = cntxt->GetSelectedString( LABEL_SET );
      
        if ( pattern && pattern[0]) {

            char * dotptr = strchr( current, '.' );
            selected_length = strlen( pattern );

            if ( label && label[0] ) {
                selected_length += strlen( label ) + 1;
            }
            else if ( dotptr ) {
                selected_length++;
            }
            if ( selected_length ) {

                int right = 0;
                int left = insert;
                char *tmp_current = current;
                char *tmp_selected = selected;

                selected = new char[ selected_length + 1]; // give 1 for the NULL
                if ( label && label[0]) {
                    sprintf( selected, "%s.%s", pattern, label );
                }
                else if ( dotptr ) {
                    sprintf( selected, "%s.", pattern );
                }
                else {
                    sprintf( selected, "%s", pattern );
                }
                XmTextSetString( text, selected );

                tmp_selected = selected;
                while ( *tmp_current && *tmp_selected ) {
                    if ( *tmp_current == *tmp_selected ) {
                        right++;
                        tmp_current++;
                        tmp_selected++;
                    }
                    else {
                        break;
                    }
                }
                if ( right > 0 && right < selected_length ) {
                    left = right;
                    right = selected_length;
                    XmTextSetSelection( text, left, right, 
                                        XtLastTimestampProcessed(XtDisplay(cntxt->m_dialog) ) );
                    XmTextSetInsertionPosition( text, left );
                }
                else XmTextSetInsertionPosition( text, insert );
            }
        }

        if ( selected ) {
            delete [] selected;
        }

        if ( pattern ) {
            delete [] pattern;
        }

        if ( label ) {
            delete [] label;
        }

        if ( current ) XtFree( current );
    }
}

void evm_pattern_finder::default_map_cb( Widget, XtPointer client_data, XtPointer ) 
{
  int num = 0;                 // number of objects found in symbol table
  Widget object_names = None;  // Widget ID in selection box dialog
  evm_pattern_finder * cntxt = (evm_pattern_finder*)client_data; // object passed from 
                                                             // enVision_object_list()
  if ( cntxt == NULL ) return;
  
  // go to the trough 
  PatternWidgetSet * active_set = cntxt->GetWidgetSet( GROUP_SET );
  if ( active_set ) {
      active_set->MapIt();
  }

  // initialize text field widget
  Widget text = cntxt->GetDialogChild( PP_TEXT, 0 ); 
  if ( text ) XmTextSetString( text, (char *)"" );
}

//
// WARNING! CHANGING THE HEIRACHY CAN CAUSE PROBLEMS!! YOU MAY NEED TO UPDATE
// GetFinderFromText ABOVE IN THIS FILE
//
void evm_pattern_finder::create_dialog( Widget parent, XtCallbackProc ok_callback )
{
    Arg         wargs[25];
    Cardinal    ac = 0;
    XmString    tmp0;

    if ( m_dialog == NULL ) {   

        m_parent = parent;

        XtSetArg ( wargs[0], XmNwidth, 501 ); 
        XtSetArg ( wargs[1], XmNheight, 430 ); 
        XtSetArg ( wargs[2], XmNmaxWidth, 1024 ); // 99182 06-29-2005 MEM
        XtSetArg ( wargs[3], XmNtitle, "Label Expression Builder" ); 
        Widget dlog_shell = XtCreatePopupShell( "patternFinderShell", 
                                                xmDialogShellWidgetClass,
                                                parent, wargs, 4 );

        XtSetArg ( wargs[0], XmNresizePolicy, XmRESIZE_GROW ); 
        XtSetArg ( wargs[1], XmNx, 114 ); 
        XtSetArg ( wargs[2], XmNy, 41); 
        XtSetArg ( wargs[3], XmNwidth, 430 ); 
        XtSetArg ( wargs[4], XmNheight, 459 ); 
        XtSetArg ( wargs[5], XmNuserData, this ); 
        m_dialog = XmCreateForm( dlog_shell, (String)"patternFinder", wargs, 6 );
        
        ac = 0;
        XtSetArg ( wargs[ac], XmNx, 0 ); ac++;
        XtSetArg ( wargs[ac], XmNy, 323 ); ac++;
        XtSetArg ( wargs[ac], XmNwidth, 501 ); ac++;
        XtSetArg ( wargs[ac], XmNheight, 28 ); ac++;
        XtSetArg ( wargs[ac], XmNtopAttachment, XmATTACH_NONE ); ac++;
        XtSetArg ( wargs[ac], XmNrightAttachment, XmATTACH_FORM ); ac++;
        XtSetArg ( wargs[ac], XmNleftAttachment, XmATTACH_FORM ); ac++;
        XtSetArg ( wargs[ac], XmNbottomAttachment, XmATTACH_FORM ); ac++;
        XtSetArg ( wargs[ac], XmNbottomOffset, 59 ); ac++;
        XtSetArg ( wargs[ac], XmNleftOffset, 0 ); ac++;
        XtSetArg ( wargs[ac], XmNrightOffset, 0 ); ac++;
        Widget separatorForm = XmCreateSeparator( m_dialog, (String)"separatorForm",
                                           wargs, ac );
        XtManageChild( separatorForm );

        ac = 0;
        XtSetArg ( wargs[ac], XmNresizePolicy, XmRESIZE_GROW );  ac++;
        XtSetArg ( wargs[ac], XmNx, 2 );  ac++;
        XtSetArg ( wargs[ac], XmNy, 0 ); ac++; 
        XtSetArg ( wargs[ac], XmNwidth, 499 ); ac++; 
        XtSetArg ( wargs[ac], XmNheight, 250 ); ac++; 
        XtSetArg ( wargs[ac], XmNtopAttachment, XmATTACH_FORM ); ac++;
        XtSetArg ( wargs[ac], XmNrightAttachment, XmATTACH_FORM ); ac++;
        XtSetArg ( wargs[ac], XmNleftAttachment, XmATTACH_FORM ); ac++;
        XtSetArg ( wargs[ac], XmNbottomAttachment, XmATTACH_WIDGET ); ac++;
        XtSetArg ( wargs[ac], XmNbottomOffset, 0 ); ac++;
        XtSetArg ( wargs[ac], XmNbottomWidget, separatorForm ); ac++;
        XtSetArg ( wargs[ac], XmNleftOffset, 2 ); ac++;
        XtSetArg ( wargs[ac], XmNrightOffset, 0 ); ac++;
        XtSetArg ( wargs[ac], XmNtopOffset, 0 ); ac++;

        Widget main_form = XmCreateForm( m_dialog, (String)"mainLabelForm",  wargs, ac );
        XtManageChild( main_form );
        
        ac = 0;
        XtSetArg ( wargs[ac], XmNdefaultPosition, False);  ac++;
        XtSetArg ( wargs[ac], XmNnoResize, True);   ac++;
        XtSetArg ( wargs[ac], XmNresizePolicy, XmRESIZE_NONE);  ac++;
        XtSetArg ( wargs[ac], XmNresizable, False);   ac++;
        XtSetArg ( wargs[ac], XmNx, 10); ac++; 
        XtSetArg ( wargs[ac], XmNy, 288);  ac++;
        XtSetArg ( wargs[ac], XmNwidth, 481);  ac++;
        XtSetArg ( wargs[ac], XmNheight, 63);  ac++;
        XtSetArg ( wargs[ac], XmNtopAttachment, XmATTACH_NONE); ac++;
        XtSetArg ( wargs[ac], XmNrightAttachment, XmATTACH_POSITION); ac++;
        XtSetArg ( wargs[ac], XmNleftAttachment, XmATTACH_POSITION); ac++;
        XtSetArg ( wargs[ac], XmNbottomAttachment, XmATTACH_POSITION); ac++;
        XtSetArg ( wargs[ac], XmNrightPosition, 98); ac++;
        XtSetArg ( wargs[ac], XmNleftPosition, 2); ac++;
        XtSetArg ( wargs[ac], XmNbottomPosition, 100); ac++;
        XtSetArg ( wargs[ac], XmNrightOffset, 0); ac++;
        XtSetArg ( wargs[ac], XmNtopOffset, 0); ac++;
        Widget buttonForm = XmCreateForm(m_dialog, (String)"buttonForm", wargs, ac);
        XtManageChild(buttonForm);


         ac = 0;
         tmp0 = (XmString) XmStringCreateLtoR((char *)"Cancel", XmSTRING_DEFAULT_CHARSET);
         XtSetArg ( wargs[ac], XmNlabelString, tmp0); if (tmp0) ac++;
         XtSetArg ( wargs[ac], XmNmappedWhenManaged, True); ac++;
         XtSetArg ( wargs[ac], XmNrecomputeSize, True); ac++;
         XtSetArg ( wargs[ac], XmNresizable, False); ac++;
         XtSetArg ( wargs[ac], XmNx, 377); ac++;
         XtSetArg ( wargs[ac], XmNy, 5); ac++;
         XtSetArg ( wargs[ac], XmNwidth, 82); ac++;
         XtSetArg ( wargs[ac], XmNheight, 30); ac++;

         XtSetArg ( wargs[ac], XmNrightAttachment, XmATTACH_POSITION); ac++;
         XtSetArg ( wargs[ac], XmNleftAttachment, XmATTACH_POSITION); ac++;
         XtSetArg ( wargs[ac], XmNrightPosition, 99); ac++;
         XtSetArg ( wargs[ac], XmNleftPosition, 82); ac++;
         XtSetArg ( wargs[ac], XmNrightOffset, 0); ac++;
         XtSetArg ( wargs[ac], XmNtopOffset, 5); ac++;
         m_cancelButton = XmCreatePushButton(buttonForm, (String)"cancelButton",
                                           wargs, ac);

         XtManageChild( m_cancelButton );
         XtAddCallback ( m_cancelButton, XmNactivateCallback, 
                         (XtCallbackProc)default_button_cb, (XtPointer)this );
        
         /*
          * Free any memory allocated for resources.
          */
         XmStringFree((XmString)tmp0);
             
         ac = 0;
             
         tmp0 = (XmString) XmStringCreateLtoR((char *)"Apply", XmSTRING_DEFAULT_CHARSET);
         XtSetArg ( wargs[ac], XmNlabelString, tmp0); if (tmp0) ac++;
         XtSetArg ( wargs[ac], XmNrecomputeSize, False); ac++;
         XtSetArg ( wargs[ac], XmNresizable, False); ac++;
         XtSetArg ( wargs[ac], XmNx, 212); ac++;
         XtSetArg ( wargs[ac], XmNy, 7); ac++;
         XtSetArg ( wargs[ac], XmNwidth, 81); ac++;
         XtSetArg ( wargs[ac], XmNheight, 30); ac++;
         XtSetArg ( wargs[ac], XmNrightAttachment, XmATTACH_POSITION); ac++;
         XtSetArg ( wargs[ac], XmNleftAttachment, XmATTACH_POSITION); ac++;
         XtSetArg ( wargs[ac], XmNrightPosition, 61); ac++;
         XtSetArg ( wargs[ac], XmNleftPosition, 44); ac++;
         XtSetArg ( wargs[ac], XmNrightOffset, 0); ac++;
         XtSetArg ( wargs[ac], XmNtopOffset, 7); ac++;
         m_applyButton = XmCreatePushButton(buttonForm, (String)"applyButton",
                                          wargs, ac);

         XtManageChild(m_applyButton);
         XtAddCallback ( m_applyButton, XmNactivateCallback, 
                         (XtCallbackProc) ok_callback, (XtPointer)this );
        
         /*
          * Free any memory allocated for resources.
          */
         XmStringFree((XmString)tmp0);
             
         ac = 0;
         
         tmp0 = (XmString) XmStringCreateLtoR((char *)"OK", XmSTRING_DEFAULT_CHARSET);
         XtSetArg ( wargs[ac], XmNlabelString, tmp0); if (tmp0) ac++;
         XtSetArg ( wargs[ac], XmNrecomputeSize, False); ac++;
         XtSetArg ( wargs[ac], XmNresizable, False); ac++;
         XtSetArg ( wargs[ac], XmNx, 14); ac++;
         XtSetArg ( wargs[ac], XmNy, 7); ac++;
         XtSetArg ( wargs[ac], XmNwidth, 81); ac++;
         XtSetArg ( wargs[ac], XmNheight, 30); ac++;
         XtSetArg ( wargs[ac], XmNrightAttachment, XmATTACH_POSITION); ac++;
         XtSetArg ( wargs[ac], XmNleftAttachment, XmATTACH_POSITION); ac++;
         XtSetArg ( wargs[ac], XmNrightPosition, 20); ac++;
         XtSetArg ( wargs[ac], XmNleftPosition, 3); ac++;
         XtSetArg ( wargs[ac], XmNrightOffset, 0); ac++;
         XtSetArg ( wargs[ac], XmNtopOffset, 7); ac++;
         m_okButton = XmCreatePushButton( buttonForm, (String)"okButton",
                                          wargs, ac );

         XtManageChild( m_okButton );
         XtAddCallback ( m_okButton, XmNactivateCallback, 
                         (XtCallbackProc)ok_callback, (XtPointer)this );
        
         /*
          * Free any memory allocated for resources.
          */
         XmStringFree((XmString)tmp0);
      
      ac = 0;
      XtSetArg( wargs[ac], XmNcancelButton, m_cancelButton); ac++;
      XtSetArg( wargs[ac], XmNdefaultButton, m_okButton); ac++;
      XtSetValues( m_dialog, wargs, ac);

      XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_FORM );
      XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_FORM );
      XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
      XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_FORM );
      XtSetArg ( wargs[4], XmNbottomOffset, 38); 
      XtSetArg ( wargs[5], XmNresizePolicy, XmRESIZE_ANY);
      Widget selector_form = XtCreateManagedWidget( "selectorForm", xmFormWidgetClass, 
                                                    main_form, wargs, 6 );

      XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_FORM );
      XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_FORM );
      XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_POSITION );
      XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_FORM );
      XtSetArg ( wargs[4], XmNrightPosition,    33 );
      Widget super_form = XtCreateManagedWidget( "superForm", xmFormWidgetClass, 
                                                 selector_form, wargs, 5 );

      m_set[GROUP_SET] = new PatternWidgetSet( super_form, GROUP_SET, this );

      XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_FORM );
      XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_FORM );
      XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_POSITION );
      XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_POSITION );
      XtSetArg ( wargs[4], XmNrightPosition,    66 );
      XtSetArg ( wargs[5], XmNleftPosition,     33 );
      Widget sub_form = XtCreateManagedWidget( "subForm", xmFormWidgetClass, 
                                               selector_form, wargs, 6 );

      m_set[PATTERN_SET] = new PatternWidgetSet( sub_form, PATTERN_SET, this );

      XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_FORM );
      XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_FORM );
      XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
      XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_POSITION );
      XtSetArg ( wargs[4], XmNleftPosition,     66 );
      Widget label_form = XtCreateManagedWidget( "labelForm", xmFormWidgetClass, 
                                                 selector_form, wargs, 5 );
      m_set[LABEL_SET] = new PatternWidgetSet( label_form, LABEL_SET, this );

      tmp0 = (XmString) XmStringCreateLtoR((char *)"Label Expression", 
                                           XmSTRING_DEFAULT_CHARSET);
      XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
      XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_FORM );
      XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_NONE );
      XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_FORM );
      XtSetArg ( wargs[4], XmNtopWidget,        selector_form );
      XtSetArg ( wargs[5], XmNlabelString, tmp0);
      Widget pat_expr_label = XtCreateManagedWidget( "patternExprLabel", 
                                                     xmLabelWidgetClass, 
                                                     main_form, wargs, 6 );

      /*
       * Free any memory allocated for resources.
       */
      XmStringFree((XmString)tmp0);

      XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
      XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_FORM );
      XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
      XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_WIDGET );
      XtSetArg ( wargs[4], XmNtopWidget,        selector_form );
      XtSetArg ( wargs[5], XmNleftWidget,       pat_expr_label );
      XtSetArg ( wargs[6], XmNtopOffset,        4 );
      m_pat_expr_text = XtCreateManagedWidget( "patternExprText", xmTextWidgetClass, 
                                               main_form, wargs,7 );
   }
}
evm_pattern_finder::evm_pattern_finder( Widget parent )
: m_dialog(NULL),
  m_parent(parent),
  m_value_cb(default_value_changed_cb),
  m_allow_labels(True),
  m_label_only_mode(False) // 99182 06-29-2005 MEM
{
    Widget   text = None;

    m_set[0] = NULL;
    m_set[1] = NULL;
    m_set[2] = NULL;

    create_dialog( parent,  default_button_cb);

    XtAppAddActions( XtWidgetToApplicationContext(m_dialog), 
                      actions, XtNumber(actions) );   

    XtAddCallback( m_dialog, XmNmapCallback, 
                       (XtCallbackProc)default_map_cb, (XtPointer)this );

    text = GetDialogChild( PP_TEXT, 0 );
    if ( text ) {
        XtAddCallback( text, XmNmodifyVerifyCallback, 
                       (XtCallbackProc)default_verify_cb, (XtPointer)this );

        XtOverrideTranslations( text, 
                                XtParseTranslationTable(pat_picker_translation_table) ); 
    }

    // setup our hidden text widget for text processing.
    m_hidden_text = XmCreateText( m_dialog, (String)"hidden", NULL, 0 );
}

evm_pattern_finder::~evm_pattern_finder( )
{
    if ( m_dialog ) {
        XtUnmanageChild( m_dialog ); // leave the destory to the parent
    }
    ClearList();
}

void evm_pattern_finder::RaiseWindow()
{
    XWindowAttributes winAttr;
    if (m_dialog) {
        Display *display = XtDisplay(m_dialog);
        Window w = XtWindow(m_dialog);

        XGetWindowAttributes(display, w, &winAttr);
        if (winAttr.map_state == IsViewable)
            XSetInputFocus(display, w, RevertToParent, CurrentTime);	
	UnisonRaiseDialog(display, w); // 140398 XMapRaised replacement
    }
}

int evm_pattern_finder::ButtonToReason( Widget button )
{
    if ( button == m_cancelButton ) {
        return XmCR_CANCEL;
    }
    else if ( button == m_okButton ) {
        return XmCR_OK;
    }
    else if ( button == m_applyButton ) {
        return XmCR_APPLY;
    }
    return XmCR_NONE;
}


void evm_pattern_finder::Show( XtCallbackProc ok_callback, char *seed, Boolean bAllowLabels )
{
    if ( m_dialog == NULL ) {
        return;
    }

    m_allow_labels = bAllowLabels;

    // if we're already visible, then don't change a thing.
    if ( XtIsManaged(m_dialog) ) {
        RaiseWindow();
        return;
    }
    
    if (ok_callback) {
        SetCallback( XmNokCallback, ok_callback );
    }

    ManageDialogCenteredOnPointer( m_dialog );  // make the selection dialog box show up.

    Widget text = GetDialogChild( PP_TEXT, 0 ); 
    if ( text ) {
        XmProcessTraversal( text, XmTRAVERSE_CURRENT );
        // 99182 06-29-2005 MEM
        if (seed == NULL || *seed == '\0')
        {
            XmTextSetString( text,(char *)"");
        }
        else
        {
            XmTextSetString( text, (char *)EV_NS(seed));
            if ( seed ) {
                char patternBuff[ 512 ];
    
                strcpy( patternBuff, seed );
                char * dotptr = strchr(patternBuff, '.');
                if (dotptr != NULL) 
                {
                    *dotptr = '\0';
                    dotptr++;
                }
                    
    
                int length = strlen( seed );
                if (length != 0)  
                {
                    XmTextSetSelection( text, 0, length, 
                                    XtLastTimestampProcessed(XtDisplay(m_dialog)) );
                }

                char *group = GetGroup( patternBuff );
                if ( group == NULL) 
                {
                    // not
                    PatternWidgetSet * active_set = GetWidgetSet( GROUP_SET );
                    if (active_set) 
                    {
                        char_list_dyn * chr_list = active_set->GetCharList();
                        if (chr_list) 
                        {
                            char * tmp = chr_list->get_entry(0);
                            if (tmp) 
                            {
                                group = SHStrDup(tmp);
                                active_set->SelectIt( group );
                            }
                        }
                    }
                }

                // this is not an else if
                if ( group ) {
                    PatternWidgetSet * active_set = GetWidgetSet( GROUP_SET );
                    if ( active_set ) active_set->MapIt( group, patternBuff, dotptr );
                    delete [] group;
                }
            }
        }
    }
}


char * evm_pattern_finder::GetGroup( char *pattern )
{
    if ( pattern ) {
        SharedMemory::lock shmLock;
        EVO_TIPattern *pat_ptr = ( EVO_TIPattern*)TR_FindSymbol( pattern, 
                                                                 EV_TI_PATTERN );
        if ( pat_ptr ) {
            EV_Cpgid cpgid = pat_ptr->GetCpgid(); // same for all the segments

            EVP_PatternGroup *pg = cpgid.GetPatternGroup();
            if ( pg ) {
                const char *group = pg->GetName();
                return SHStrDup( group );
            }
        }
    }
    return NULL;
}


char * evm_pattern_finder::GetSelectedString( int which_set )
{
    if ( isValidSetIndex(which_set) ){
        return m_set[which_set]->GetSelectedString();
    }
    return NULL;
}

char * evm_pattern_finder::GetSelectedString()
{
    char *new_text = NULL;
    char *pattern = GetSelectedString( PATTERN_SET );
    char *label = GetSelectedString( LABEL_SET );

    if ( pattern && pattern[0]) {
        int length = 0;
        length = strlen( pattern );
        if ( label ) {
            length += strlen( label ) + 4;
        }
        new_text = new char[ length ];
        if ( label && label[0]) {
            sprintf( new_text, "%s.%s", pattern, label );
        }
        else {
            sprintf( new_text, "%s", pattern );
        }
    }
    if ( pattern ) {
        delete [] pattern;
    }
    if ( label ) {
        delete [] label;
    }
    return new_text;
}

void evm_pattern_finder::ClearList()
{
    if ( m_set[GROUP_SET] ) {
        m_set[GROUP_SET]->ClearList();
    }
    if ( m_set[PATTERN_SET] ) {
        m_set[PATTERN_SET]->ClearList();
    }
    if ( m_set[LABEL_SET] ) {
        m_set[LABEL_SET]->ClearList();
    }
    if ( m_dialog ) {
        Widget text = GetDialogChild( PP_TEXT, 0 ); 
        if ( text ) XmTextSetString( text, (char *)"" );
    }
}

Widget evm_pattern_finder::GetDialogChild( unsigned char which_widget, 
                                           int which_set )
{
    if ( m_dialog ) {
        switch ( which_widget ) {
            case PP_APPLY_BUTTON:
                return m_applyButton;
            case PP_CANCEL_BUTTON:
                return m_cancelButton;
            case PP_OK_BUTTON:
                return m_okButton;
            case PP_LIST:
            case PP_FILTER_TEXT:
                if ( m_set && isValidSetIndex(which_set)
                     && m_set[ which_set ] ) {
                    return m_set[which_set]->GetWidget( which_widget );
                }
                break;
            case PP_TEXT:
                return m_pat_expr_text;
         }
    }
    return None;
}


void evm_pattern_finder::setCallback( Widget w, char *which, XtCallbackProc cb )
{
    if ( w == NULL ) {
        return;
    }
    XtRemoveAllCallbacks( w, which );
    
    if ( cb ) {
        XtAddCallback( w, which, (XtCallbackProc)cb, (XtPointer)this );
    }
}

void evm_pattern_finder::SetCallback( char *which, XtCallbackProc cb )
{
    if (which == NULL) {
        return;
    }
    if ( strcmp(which, XmNokCallback)== 0 ){
        setCallback( m_okButton, XmNactivateCallback, (XtCallbackProc)cb );
    }
    else if ( strcmp(which, XmNapplyCallback)== 0 ){
        setCallback( m_applyButton, XmNactivateCallback, (XtCallbackProc)cb );
    }
    else if ( strcmp(which, XmNcancelCallback)== 0 ){
        setCallback( m_cancelButton, XmNactivateCallback, (XtCallbackProc)cb );
    }
    else if ( strcmp(which, XmNmodifyVerifyCallback)== 0 ) {
       Widget text = GetDialogChild( PP_TEXT, 0 );
       if ( text ) setCallback( text, which, (XtCallbackProc)cb );
    }
    else if ( strcmp(which, XmNvalueChangedCallback)== 0 ) {
       m_value_cb = cb;
       Widget text = GetDialogChild( PP_TEXT, 0 );
       if ( text ) setCallback( text, which, (XtCallbackProc)cb );
    }
    else if ( strcmp(which, XmNhelpCallback) == 0 ) {
        setCallback( m_dialog, which, (XtCallbackProc)cb );
    }
}

int evm_pattern_finder::FindIt( const char *search_string, int which_set )
{
    int retval = -1;

    if ( search_string && IsValid(which_set) && search_string[0] ) {
        PatternWidgetSet * set = GetWidgetSet( which_set );
        if ( set ) {
            retval = set->FindIt( search_string );
        }
    }
    return retval;
}

PatternWidgetSet *evm_pattern_finder::GetWidgetSet( int which_set )
{
    return m_set[ which_set ];
}

Boolean evm_pattern_finder::IsValid( int which_set )
{
    Boolean rtval = True;

    if ( isValidSetIndex(which_set)  ) {
        if ( which_set >= 0 && m_set[which_set] ) {
            return m_set[ which_set ]->IsValid();
        }
        else rtval = False;
    }
    else {
        for ( int ii = GROUP_SET; ii <= LABEL_SET && rtval; ii++ ) {
            if ( m_set[ ii ] ) {
                rtval = m_set[ ii ]->IsValid();
            }
            else rtval = False;
        }
    }
    return rtval;
}


PatternWidgetSet::PatternWidgetSet( Widget form, int which, evm_pattern_finder* finder )
:   m_pat_type_text( NULL ),
    m_char_list( NULL ),
    m_finder( finder ) 
{
    Arg         wargs[25];
    XmString    s1 = NULL;

    set_index = which;   // keep track of who we are.

    switch ( which ) {
        case GROUP_SET:
            {
                XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_FORM );
                XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_NONE );
                XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
                XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_FORM );
                XtSetArg ( wargs[4], XmNlabelString, 
                           s1=XmStringCreateSimple((char *)"Pattern Group"));
                Widget super_title = XtCreateManagedWidget( "superTitleLabel", 
                                                            xmLabelWidgetClass, 
                                                            form, wargs, 5 );

                if ( s1 ) {  
                    XmStringFree( s1 );
                    s1 = NULL;
                }

                XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
                XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_NONE );
                XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_NONE );
                XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_FORM );
                XtSetArg ( wargs[4], XmNtopWidget,        super_title );
                XtSetArg ( wargs[5], XmNlabelString, 
                           s1=XmStringCreateSimple((char *)"Filter"));
                Widget super_filter = XtCreateManagedWidget( "filterLabel", 
                                                             xmLabelWidgetClass, 
                                                             form, wargs, 6 );

                if ( s1 ) {  
                    XmStringFree( s1 );
                    s1 = NULL;
                }

                XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
                XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_NONE );
                XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
                XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_WIDGET );
                XtSetArg ( wargs[4], XmNtopWidget,        super_title );
                XtSetArg ( wargs[5], XmNrightOffset,      50 );
                XtSetArg ( wargs[6], XmNleftWidget,       super_filter );
                XtSetArg ( wargs[7], XmNcolumns,          5 );
                m_text_widget = XtCreateManagedWidget( "superFilterText", 
                                                        xmTextWidgetClass, 
                                                        form, wargs, 8 );
                XtAddCallback( m_text_widget, XmNactivateCallback, 
                               (XtCallbackProc)set_apply_action, this );


                XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
                XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_NONE );
                XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
                XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_WIDGET );
                XtSetArg ( wargs[4], XmNtopWidget,        super_title );
                XtSetArg ( wargs[5], XmNleftWidget,       m_text_widget );
                XtSetArg ( wargs[6], XmNlabelString, 
                           s1=XmStringCreateSimple((char *)"Apply"));
                Widget super_apply = XtCreateManagedWidget( "applyButton", 
                                                            xmPushButtonWidgetClass, 
                                                            form, wargs, 7 );
                XtAddCallback( super_apply, XmNactivateCallback, 
                               (XtCallbackProc)set_apply_action, this );

                if ( s1 ) {  
                    XmStringFree( s1 );
                    s1 = NULL;
                }

                
                XtSetArg( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
                XtSetArg( wargs[1], XmNbottomAttachment, XmATTACH_FORM );
                XtSetArg( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
                XtSetArg( wargs[3], XmNleftAttachment,   XmATTACH_FORM );
                XtSetArg( wargs[4], XmNtopWidget,        m_text_widget );
                XtSetArg( wargs[5], XmNselectionPolicy,  XmEXTENDED_SELECT );
                m_list_widget = XmCreateScrolledList( form, (String)"superList", wargs, 6 );
                XtManageChild ( m_list_widget );
                XtAddCallback( m_list_widget, XmNextendedSelectionCallback,
                               (XtCallbackProc)set_extendedselect_action, this);
    
                XmTextSetString( m_text_widget, (char *)".*" );
            }
            break;
        case PATTERN_SET:
            {
                XtSetArg( wargs[0], XmNtopAttachment,    XmATTACH_FORM );
                XtSetArg( wargs[1], XmNbottomAttachment, XmATTACH_NONE );
                XtSetArg( wargs[2], XmNrightAttachment,  XmATTACH_NONE );
                XtSetArg( wargs[3], XmNleftAttachment,   XmATTACH_FORM );
                XtSetArg( wargs[4], XmNlabelString, 
                           s1=XmStringCreateSimple((char *)"Pattern"));
                Widget sub_title = XtCreateManagedWidget( "subTitleLabel", 
                                                          xmLabelWidgetClass, 
                                                          form, wargs, 5 );

                if ( s1 ) {  
                    XmStringFree( s1 );
                    s1 = NULL;
                }

                XtSetArg( wargs[0], XmNtopAttachment,    XmATTACH_FORM );
                XtSetArg( wargs[1], XmNbottomAttachment, XmATTACH_NONE );
                XtSetArg( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
                XtSetArg( wargs[3], XmNleftAttachment,   XmATTACH_WIDGET );
                XtSetArg( wargs[4], XmNleftWidget,       sub_title );
                XtSetArg( wargs[5], XmNwidth, 70 );
                XtSetArg( wargs[6], XmNalignment, XmALIGNMENT_BEGINNING );
                m_pat_type_text = XtCreateManagedWidget( "patternTypeText", 
                                                         xmLabelWidgetClass, 
                                                         form, wargs, 7 );

                if ( s1 ) {  
                    XmStringFree( s1 );
                    s1 = NULL;
                }

                XtSetArg( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
                XtSetArg( wargs[1], XmNbottomAttachment, XmATTACH_NONE );
                XtSetArg( wargs[2], XmNrightAttachment,  XmATTACH_NONE );
                XtSetArg( wargs[3], XmNleftAttachment,   XmATTACH_FORM );
                XtSetArg( wargs[4], XmNtopWidget,        sub_title );
                XtSetArg( wargs[5], XmNlabelString, 
                           s1=XmStringCreateSimple((char *)"Filter"));
                Widget sub_filter = XtCreateManagedWidget( "filterLabel", 
                                                           xmLabelWidgetClass, 
                                                           form, wargs, 6 );

                if ( s1 ) {  
                    XmStringFree( s1 );
                    s1 = NULL;
                }

                XtSetArg( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
                XtSetArg( wargs[1], XmNbottomAttachment, XmATTACH_NONE );
                XtSetArg( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
                XtSetArg( wargs[3], XmNleftAttachment,   XmATTACH_WIDGET );
                XtSetArg( wargs[4], XmNtopWidget,        sub_title );
                XtSetArg( wargs[5], XmNleftWidget,       sub_filter );
                XtSetArg( wargs[6], XmNcolumns,          5 );
                XtSetArg( wargs[7], XmNrightOffset,      50 );
                m_text_widget = XtCreateManagedWidget( "subFilterText", 
                                                       xmTextWidgetClass, 
                                                       form, wargs, 8 );
                XtAddCallback( m_text_widget, XmNactivateCallback, 
                               (XtCallbackProc)set_apply_action, this );

    
                XtSetArg( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
                XtSetArg( wargs[1], XmNbottomAttachment, XmATTACH_NONE );
                XtSetArg( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
                XtSetArg( wargs[3], XmNleftAttachment,   XmATTACH_WIDGET );
                XtSetArg( wargs[4], XmNtopWidget,        sub_title );
                XtSetArg( wargs[5], XmNleftWidget,       m_text_widget );
                XtSetArg( wargs[6], XmNlabelString, 
                           s1=XmStringCreateSimple((char *)"Apply"));
                Widget sub_apply = XtCreateManagedWidget( "applyButton", 
                                                          xmPushButtonWidgetClass, 
                                                          form, wargs, 7 );
    
                XtAddCallback( sub_apply, XmNactivateCallback, 
                               (XtCallbackProc)set_apply_action, this );
                if ( s1 ) {  
                    XmStringFree( s1 );
                    s1 = NULL;
                }

                XtSetArg( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
                XtSetArg( wargs[1], XmNbottomAttachment, XmATTACH_FORM );
                XtSetArg( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
                XtSetArg( wargs[3], XmNleftAttachment,   XmATTACH_FORM );
                XtSetArg( wargs[4], XmNtopWidget,        m_text_widget );
                m_list_widget = XmCreateScrolledList( form, (String)"subList", wargs, 5 );
                XtManageChild ( m_list_widget );
                XtAddCallback( m_list_widget, XmNbrowseSelectionCallback,
                               (XtCallbackProc)set_select_action, this);
                XmTextSetString( m_text_widget, (char *)".*" );
            }
            break;
        case LABEL_SET:
            {
                XtSetArg( wargs[0], XmNtopAttachment,    XmATTACH_FORM );
                XtSetArg( wargs[1], XmNbottomAttachment, XmATTACH_NONE );
                XtSetArg( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
                XtSetArg( wargs[3], XmNleftAttachment,   XmATTACH_FORM );
                XtSetArg( wargs[4], XmNlabelString, 
                           s1=XmStringCreateSimple((char *)"Label"));
                Widget label_title = XtCreateManagedWidget( "labelTitleLabel", 
                                                            xmLabelWidgetClass, 
                                                            form, wargs, 5 );

                if ( s1 ) {  
                    XmStringFree( s1 );
                    s1 = NULL;
                }

                XtSetArg( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
                XtSetArg( wargs[1], XmNbottomAttachment, XmATTACH_NONE );
                XtSetArg( wargs[2], XmNrightAttachment,  XmATTACH_NONE );
                XtSetArg( wargs[3], XmNleftAttachment,   XmATTACH_FORM );
                XtSetArg( wargs[4], XmNtopWidget,        label_title );
                XtSetArg( wargs[5], XmNlabelString, 
                           s1=XmStringCreateSimple((char *)"Filter"));
                Widget label_filter = XtCreateManagedWidget( "filterLabel", 
                                                             xmLabelWidgetClass, 
                                                             form, wargs, 6 );

                if ( s1 ) {  
                    XmStringFree( s1 );
                    s1 = NULL;
                }

                XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
                XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_NONE );
                XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
                XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_WIDGET );
                XtSetArg ( wargs[4], XmNtopWidget,        label_title );
                XtSetArg ( wargs[5], XmNleftWidget,       label_filter );
                XtSetArg ( wargs[6], XmNcolumns,          5 );
                XtSetArg ( wargs[7], XmNrightOffset,      50 );
                m_text_widget = XtCreateManagedWidget( "labelFilterText", 
                                                                   xmTextWidgetClass, 
                                                                   form, wargs,8 );
                XtAddCallback( m_text_widget, XmNactivateCallback, 
                               (XtCallbackProc)set_apply_action, 
                               this );

                XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
                XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_NONE );
                XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
                XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_WIDGET );
                XtSetArg ( wargs[4], XmNtopWidget,        label_title );
                XtSetArg ( wargs[5], XmNleftWidget,       m_text_widget );
                XtSetArg ( wargs[6], XmNlabelString, 
                           s1=XmStringCreateSimple((char *)"Apply"));
                Widget label_apply = XtCreateManagedWidget( "applyButton", 
                                                            xmPushButtonWidgetClass, 
                                                            form, wargs, 7 );
                XtAddCallback( label_apply, XmNactivateCallback, 
                               (XtCallbackProc)set_apply_action, 
                               this );

                if ( s1 ) {  
                    XmStringFree( s1 );
                    s1 = NULL;
                }

                XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
                XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_FORM );
                XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
                XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_FORM );
                XtSetArg ( wargs[4], XmNtopWidget,        m_text_widget );
                m_list_widget = XmCreateScrolledList( form, (String)"labelList", wargs, 5 );
                XtManageChild ( m_list_widget );
                XtAddCallback( m_list_widget, XmNbrowseSelectionCallback,
                               (XtCallbackProc)set_select_action, this);
    
                XmTextSetString( m_text_widget, (char *)".*" );
            }
            break;
    }
}

PatternWidgetSet::~PatternWidgetSet()
{
    if ( m_char_list ) {
        delete m_char_list;
        m_char_list = NULL;
    }
}

Boolean PatternWidgetSet::IsValid()
{
    if ( m_char_list ) {
        if ( m_char_list->list_length() > 0) {
            return True;
        }
    }
    return False;
}
 
void PatternWidgetSet::pat_type_to_label() // 6-9-93 VG
{
   char *pat_label_cache = NULL;
   char *local_pattern_name = GetSelectedString();

   TR_DEBUG1( UI_SUPPORT,BIT_27,0, "pat_type_to_label() m_pattern_name = %s", 
              EV_NS( local_pattern_name ) );

   if ( m_pat_type_text != NULL ) {

       SharedMemory::lock shmLock;  // added 2-8-94 VG
       char string[40];
       XmString xmstring2 = NULL;

       strcpy ( string, "(None)");
       EVO_TIPattern *pat_ptr = (EVO_TIPattern*)TR_FindSymbol( local_pattern_name, 
                                                               EV_TI_PATTERN );
       if ( pat_ptr ) {
          const char *PatTypeName = pat_ptr->GetPatternTypeName(); /* Here's the Cpm, Dpm, etc. thing */
          if ( PatTypeName )
             sprintf( string, "(%s)", PatTypeName );
       }

       XtVaGetValues( m_pat_type_text, XmNlabelString, &xmstring2, NULL );
       if (xmstring2) {
           XmStringGetLtoR(xmstring2, XmSTRING_DEFAULT_CHARSET, &pat_label_cache);
           if ( pat_label_cache && strcmp(pat_label_cache, string) != 0 ) { // string actually changed, change UIF

              strcpy( pat_label_cache, string );
              XmString xmstring = XmStringCreateSimple( pat_label_cache );
              XtVaSetValues( m_pat_type_text, XmNlabelString, xmstring, NULL );
              XmStringFree( xmstring );
           }
           if (pat_label_cache) {
               XtFree(pat_label_cache);
               pat_label_cache = NULL;
           }
           XmStringFree( xmstring2 );
       }
   }
   if ( local_pattern_name ) {
       delete [] local_pattern_name;
       local_pattern_name = NULL;
   }
} 

void PatternWidgetSet::fill_label_list ( char *filter, char *pattern, char *label )
{
   TR_DEBUG1(UI_SUPPORT,BIT_27,0,"ENTER void fill_label_list(%s)", EV_NS(filter) );
   int num = 0, count = 0, entry;
   SharedMemory::lock shmLock;
   EVRegExpr qualify ( ".*" ); // 4-17-93 VG

   if ( filter != NULL ) qualify.Change ( filter );

    EVO_TIPattern *pat_ptr = ( EVO_TIPattern*)TR_FindSymbol ( pattern, 
                                                              EV_TI_PATTERN);
    XmListDeleteAllItems ( m_list_widget );      // just clear it out, no items
    if ( pat_ptr ) {
         num = pat_ptr->GetNumLabels ();
         TR_DEBUG3(UI_SUPPORT,BIT_27,0,"ENTER void fill_list_list(%s) = 0x%X, %d labels", 
                   EV_NS(pattern), pat_ptr, num );
         if ( num > 0 ) { // lets fill it up, its got contents

             if ( m_char_list == NULL) {
                 m_char_list = new char_list_dyn( num, 
                                                 evm_pattern_finder::MaxNameLength() );   
             }
             else {
                 m_char_list->destroy_string_table(); // second creates core
                 m_char_list->clear_list();
             }
             for ( entry = 0; entry<num; entry++ ) {
                const char* label_name = NULL;
                int start_addr, start_count, end_addr, end_count, lstatus;

                pat_ptr->GetLabelInfo(entry,
                                      label_name,
                                      start_addr,
                                      start_count,
                                      end_addr,
                                      end_count,
                                      lstatus);

                if ( qualify.ExactMatch (label_name) 
                     && (lstatus & EVL_GlobalLabel) ) {   // get valid labels based on context
                
                  m_char_list->set_entry ( count, label_name );
                  count++;
                }
            }

            for (entry = count; entry < num; entry++)   
                m_char_list->delete_entry(count);                 // remove excess entries (GLT 9-27-94)

            m_char_list->sort_list();  // 6-9-93 VG
            XmListAddItems ( m_list_widget, m_char_list->create_string_table(), count, 0 );  // send it to list widget
            setListItem( label );
       }
   }
   TR_DEBUG0(UI_SUPPORT,BIT_27,0,"EXIT void fill_label_list()" );
}

EVP_PatternGroup *PatternWidgetSet::getPatternGroup( char *group ) // thanks boys 10-1-93 VG
{
   SharedMemory::lock shmLock;
   TR_DEBUG1( UI_SUPPORT,BIT_27, 0, "getPatternGroup ( %s )", EV_NS(group) );
   return ( NULL );
}

void PatternWidgetSet::fill_pattern_list ( char *filter, char *group, char *pattern )
{
   TR_DEBUG2(UI_SUPPORT,BIT_27,0,"ENTER void fill_pattern_list( %s,%s )", EV_NS(group), 
             EV_NS(filter) );
   SharedMemory::lock shmLock;
   EVRegExpr qualify ( ".*" ); // 4-17-93 VG

   if ( filter != NULL ) qualify.Change( filter );
   XmListDeleteAllItems( m_list_widget );      // just clear it out, no items


   EVP_PatternGroup *pat_group = getPatternGroup( group ); // thanks boys 10-1-93 VG
   if ( pat_group ) {

       PointerKeeper<BaseStatusObj> keeper(PointerKeeper<BaseStatusObj>::NO_DELETE);
       int num_patlv = pat_group->GetNumDependents();
       int pat = 0;
       for ( pat=0; pat<num_patlv; pat++ ) {
	   const PatternLV *pat_lv = pat_group->GetDependent (pat);
	   if (pat_lv != NULL)  {
	       EVO_TIPattern *tipat = ((PatternLV *)pat_lv)->GetParentObj();
	       if ( tipat != NULL ) {
		   keeper.add_pointer_address( tipat );
	       }
	   }
       }

       int num_tipat = keeper.get_last()+1;
       if ( m_char_list == NULL) {
           m_char_list = new char_list_dyn( num_tipat, 
                                           evm_pattern_finder::MaxNameLength() );   
       }
       else {
           m_char_list->destroy_string_table(); // second creates core
           m_char_list->clear_list();
       }
       if ( m_char_list != NULL ) {
	   int count = 0;
	   for ( pat=0; pat<num_tipat; pat++ ) {
	       EVO_TIPattern *tipat = (EVO_TIPattern *)keeper.get_pointer_address( pat );
	       if ( tipat != NULL ) {
		   const char *PatName = tipat->GetName();
		   if ( (PatName != NULL) && (qualify.ExactMatch(PatName)) ) {
		       m_char_list->set_entry( count, (char*)PatName );
                       count++;
		   }
	       }
	   }
	   m_char_list->sort_list();  // 6-9-93 VG
	   XmListAddItems( m_list_widget, m_char_list->create_string_table(), count, 0 );  // send it to list widget
           setListItem( pattern );
       }
   }
   TR_DEBUG1(UI_SUPPORT,BIT_27,0,"EXIT void fill_pattern_list( %s )", EV_NS( group ) );
}

void PatternWidgetSet::fill_group_list( char *filter, char *group )
{
   TR_DEBUG1(UI_SUPPORT,BIT_27,0,"ENTER void fill_group_list(%s)", EV_NS(filter) );
   int num = 0, count = 0;
   SharedMemory::lock shmLock;
   EVRegExpr qualify ( ".*" ); // 4-17-93 VG
   EVP_PatternGroup *PatGroup = NULL;
   const char *PatName = NULL;

   if ( filter != NULL ) qualify.Change ( filter );

   XmListDeleteAllItems( m_list_widget );      // just clear it out, no items

   EV_GenericIDArray &Groups = EV_CURTP->Stage2()->GetPatternGroupList();
   num = Groups.LargestDefined() + 1;

   if ( num > 0 ) { // lets fill it up, its got contents
   
       if ( m_char_list == NULL) {
           m_char_list = new char_list_dyn( num, 
                                           evm_pattern_finder::MaxNameLength() );   
       }
       else {
           m_char_list->destroy_string_table(); // second creates core
           m_char_list->clear_list();
       }

      int group_num = 0;
      for ( group_num = count; group_num < num; group_num++ )   
	  m_char_list->delete_entry( count );                 // remove excess entries (GLT 9-27-94)
	  
      m_char_list->sort_list();  // 6-9-93 VG
      XmListAddItems ( m_list_widget, m_char_list->create_string_table(), count, 0 );  // send it to list widget
      setListItem( group );
   }
   TR_DEBUG1(UI_SUPPORT,BIT_27,0,"EXIT void fill_group_list(%s)", EV_NS(filter) );
}

void PatternWidgetSet::MapIt( char *group, char *pattern, char *label, 
                              Boolean bSuppressTextUpdate )
{   
    char * filter = NULL;

    switch ( set_index ) {
        case GROUP_SET:
            filter = XmTextGetString ( m_text_widget );
            fill_group_list( filter, group );

            // automatically update the others
            if ( m_finder ) {
                PatternWidgetSet * pattern_widget = m_finder->GetWidgetSet( PATTERN_SET );
                if ( pattern_widget ) {
                    // because the target group may not exist, then figure
                    // out what is selected
                    char *tmp_group = GetSelectedString();
                    pattern_widget->MapIt( tmp_group, pattern, label, 
                                           bSuppressTextUpdate );

                    if ( tmp_group ) {
                        delete [] tmp_group;
                    }
                }
            }
            break;

        case PATTERN_SET:
            filter = XmTextGetString ( m_text_widget );
            fill_pattern_list( filter, group, pattern );

            // automatically update the others
            if ( m_finder ) {
                PatternWidgetSet * label_widget = m_finder->GetWidgetSet( LABEL_SET );
                if ( label_widget ) {
                    // because the target pattern may not exist, then figure
                    // out what is selected
                    char *tmp_pattern = GetSelectedString();
                    label_widget->MapIt( group, tmp_pattern, label, bSuppressTextUpdate );
                    if ( tmp_pattern ) {
                        delete [] tmp_pattern;
                    }
                }
            }
            if ( m_pat_type_text ) {
                pat_type_to_label();
            }
            break;

        case LABEL_SET:
            filter = XmTextGetString ( m_text_widget );
            fill_label_list( filter, pattern, label );

            // 99182 06-29-2005 MEM
            Widget text = m_finder->GetDialogChild( PP_TEXT, 0 );
            if ( text ) XmTextSetString( text, (char *)"" );

            if ( m_finder && !bSuppressTextUpdate ) {

                char *new_text = m_finder->GetSelectedString();

                if ( new_text ) {
                    if ( text )  XmTextSetString( text, new_text );
                    delete [] new_text;
                }                    
            }
            break;
    }
    if ( filter ) XtFree ( (char*)filter );

}

void PatternWidgetSet::SelectIt( char *string, Boolean bSuppressTextUpdate )
{   
    switch ( set_index ) {
        case GROUP_SET:
            setListItem( string );
            // automatically update the others
            if ( m_finder ) {
                PatternWidgetSet * pattern_widget = m_finder->GetWidgetSet( PATTERN_SET );
                if ( pattern_widget ) {
                    // because the target group may not exist, then figure
                    // out what is selected
                    char *tmp_group = GetSelectedString(  );
                    pattern_widget->MapIt( tmp_group, NULL, NULL, bSuppressTextUpdate );
                    if ( tmp_group ) {
                        delete [] tmp_group;
                    }
                }
            }
            break;

        case PATTERN_SET:
            setListItem( string );

            // automatically update the others
            if ( m_finder ) {
                PatternWidgetSet * label_widget = m_finder->GetWidgetSet( LABEL_SET );
                if ( label_widget ) {
                    // because the target pattern may not exist, then figure
                    // out what is selected
                    char *tmp_pattern = GetSelectedString();
                    // 99182 06-29-2005 MEM
                    label_widget->MapIt( NULL, tmp_pattern, NULL, 
                                         bSuppressTextUpdate | m_finder->IsLabelOnlyMode());
                    if ( tmp_pattern ) {
                        delete [] tmp_pattern;
                    }
                }
            }
            if ( m_pat_type_text ) {
                pat_type_to_label();
            }
            break;

        case LABEL_SET:
            // find a closely matching string in the label list and select it.
            setListItem( string );

            // if we didn't supress the text widget update, then update it
            // now.
            if ( m_finder && !bSuppressTextUpdate ) {

                char *new_text = m_finder->GetSelectedString();

                // start by clearing it out
                Widget text = m_finder->GetDialogChild( PP_TEXT, 0 );
                if ( text ) XmTextSetString( text, (char *)"" );

                // construct the pattern.label string
                if ( new_text ) {

                    if ( text )  XmTextSetString( text, new_text );
                    delete [] new_text;
                }                    

            }

            break;
    }
}

// use delete [] to delete the created string
char * PatternWidgetSet::GetSelectedString()
{
    char *string = NULL;
    if ( m_list_widget && m_char_list ) {
        char *tmp = NULL;
        XmString *selected = NULL;
        int position = -1;
        XtVaGetValues( m_list_widget, XmNselectedItems, &selected, NULL );
        if ( selected && selected[0] ) {
            XmStringGetLtoR( selected[0], 
                             XmSTRING_DEFAULT_CHARSET, &tmp);
        }

        string = SHStrDup( tmp );    
        if ( tmp ) {
            XtFree( tmp );
        }
    }
    return string ? string : SHStrDup(string); // have to produce something
}

Widget PatternWidgetSet::GetWidget( unsigned char which_widget )
{
    switch ( which_widget ) {
        case PP_LIST:
            return m_list_widget;
        case PP_FILTER_TEXT:
            return m_text_widget;
        default:
            return None;
    }
}


void PatternWidgetSet::ClearList()
{
    if ( m_char_list ) {
        delete m_char_list;
        m_char_list = NULL;
    }

    if ( m_list_widget ) {
        XmListDeselectAllItems( m_list_widget );
    }
}


int PatternWidgetSet::FindIt( const char *search_string )
{
    int retval = -1;
    int length = 0;

    if ( search_string && m_char_list && (length = strlen(search_string)) ) {
        int num = m_char_list->list_length();
        for ( int ii = 0; ii < num; ii++ ) {

            // if the string is similar to one in the list, then mark it found
            if ( strncmp(m_char_list->get_entry(ii), search_string, length) == 0 ) {
                retval = ii;
                break;
            }
        }
    }
    return retval;
}
                    
Boolean PatternWidgetSet::setListItem( char * string )
{
    Boolean bSetIt = False;

    if ( string ) {

        int item = FindIt( string );
        if ( item >= 0 ) {
            Boolean bNotify = False;
            int visible = 1, top = 0;

            item++; // adjust the char_list index to the XmList index

            // select the found item. We don't notify the list b/c that will
            // cause a conflict of who is updating the text widget and when.
            // that's why I put the translation in on the text widget.
            XmListSelectPos( m_list_widget, item, bNotify );

            XtVaGetValues( m_list_widget, XmNvisibleItemCount, &visible,
                           XmNtopItemPosition, &top, NULL );//32_to_64 porting

            // if the new position is already showing, then don't do anything.
            if ( item >= top + visible ) {
                XmListSetBottomPos( m_list_widget, item );
            }
            else if ( item < top ) {
                XmListSetPos( m_list_widget, item );
            }
            bSetIt = True;
        }
    }

    if ( !bSetIt ) {
        XmListDeselectAllItems( m_list_widget );
        XmListSetPos( m_list_widget, 1 );
    }
    return bSetIt;
}
