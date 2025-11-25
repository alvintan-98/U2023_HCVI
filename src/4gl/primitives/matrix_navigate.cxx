////////////////////////////////////////////////////////////////////////////////
//                                                                            //
//    Confidential and Proprietary.  Copyright (C) 1999 by LTX Corporation    //
//                                                                            //
//         Unpublished -- All Rights Reserved Under Copyright Laws            //
//                        Of The United States.                               //
//                                                                            //
//                            All Rights Reserved.                            //
//                                                                            //
// LTX reserves all rights, title and interest with respect to copying,       //
// modification or the distribution of such software programs and associated  //
// documentation.                                                             //
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
//
// matrix_navigate.cxx
//
// Routines for installing translations and interpreting events on text fields
// associated with spreadsheets.
//
// REVISION HISTORY
//
// YY-MM-DD  NAME      DESCRIPTION
// --------  --------  -----------
// 00-04-06  JHJ       LTXun04604: Created.
//

//
// include files
//
#include <X11/keysym.h>
#include <Xm/Xm.h>
#include "matrix_frame.hxx"
#include "ev_motif_common.hxx"


//
// global variables
//
const char *matrix_translation_table =
    "Any<Key>Tab:          activate()\n"
    "Any<Key>Return:       activate()\n"
    "None<Key>Tab:          activate()\n"
    "None<Key>Return:       activate()\n"
//    "Shift<Key>Tab:         activate()\n"
//    "Shift<Key>Return:      activate()\n"
    "Ctrl<Key>osfUp:        activate()\n"
    "Ctrl<Key>osfDown:      activate()\n"
    "Ctrl<Key>osfLeft:      activate()\n"
    "Ctrl<Key>osfRight:     activate()\n"
    "Ctrl<Key>osfCancel:    activate()\n"
    "None<Key>osfUp:        beginning-of-line()     activate()\n"
    "None<Key>osfDown:      end-of-line()           activate()\n"
    "None<Key>osfLeft:      backward-character()    activate()\n"
    "None<Key>osfRight:     forward-character()     activate()\n"
    "None<Key>osfCancel:    process-cancel()        activate()\n";


//
// matrix_install_translations
//
// w     -- widget in which to install the translations
// table -- translation table to install
//
// Installs the translations into the XmText or XmTextField widget necessary
// to handle spreadsheet navigation based upon key selection.  If no table is
// specified, an apppropriate default, which should work for most applications,
// is used.
//
void
matrix_install_translations (Widget w, const char *table)
{
    XtOverrideTranslations (w, XtParseTranslationTable(table));
}
// end matrix_install_translations
 

//
// matrix_get_action
//
// call    -- Motif callback structure
// act     -- (IN/OUT) value from last call to this routine / new action to take
// RETURNS -- direction to go based upon the event
//
// This routine is used to translate events in the text entry fields of
// spreadsheets into an action (no action, committing the contents of the field
// to the selected cell, or editing the field) and a direction (none, left,
// right, up, and down).
//
int
matrix_get_action (XtPointer call, EV_Matrix_Action* act)
{
    XmAnyCallbackStruct *acs = NULL;           // Motif callback structure
    XKeyEvent *kev =NULL;                     // key event
    EV_Matrix_Action nact;              // action to take
    int dir = 0;                            // direction to go

    acs  = (XmAnyCallbackStruct *)call;
    nact = EV_MATRIX_ACTION_NONE;
    dir  = MOVE_DIR_NONE;

//
//  if the callback was forcibly called by the application (through
//  XtCallCallbacks) commit any changes only if necessary
//
    if ((acs == NULL) || (acs->event == NULL)) {
        if (*act == EV_MATRIX_ACTION_EDIT) nact = EV_MATRIX_ACTION_APPLY;

//
// otherwise, interpret the key event
//
    } else if (acs->event->type == KeyPress) {
        kev = (XKeyEvent *)acs->event;
        switch (XLookupKeysym(kev, ShiftMapIndex)) {

//
//                  tab - right
//          <Shift> tab - left
//          commit any edit in progress
//
            case XK_Tab:
            case XK_KP_Tab:
                if (kev->state & ShiftMask) {
                    dir = MOVE_DIR_LEFT;
                } else {
                    dir = MOVE_DIR_RIGHT;
                } // end if
                if (*act == EV_MATRIX_ACTION_EDIT) nact=EV_MATRIX_ACTION_APPLY;
            break;

//
//                  return,enter - down
//          <Shift> return,enter - up
//          commit any edit in progress
//
            case XK_Return:
            case XK_KP_Enter:
                if (kev->state & ShiftMask) {
                    dir = MOVE_DIR_UP;
                } else {
                    dir = MOVE_DIR_DOWN;
                } // end if
                if (*act == EV_MATRIX_ACTION_EDIT) nact=EV_MATRIX_ACTION_APPLY;
            break;

//
//          left arrows
//          continue any edit in progress
//
            case XK_Left:
                dir = MOVE_DIR_LEFT;
		if (kev->state & ControlMask) nact=EV_MATRIX_ACTION_NONE;
		else
                if (*act == EV_MATRIX_ACTION_EDIT) nact=EV_MATRIX_ACTION_EDIT;
            break;

//
//          right arrows
//          continue any edit in progress
//
            case XK_Right:
                dir = MOVE_DIR_RIGHT;
		if (kev->state & ControlMask) nact=EV_MATRIX_ACTION_NONE;
		else
                if (*act == EV_MATRIX_ACTION_EDIT) nact=EV_MATRIX_ACTION_EDIT;
            break;

//
//          up arrows
//          continue any edit in progress
//
            case XK_Up:
                dir = MOVE_DIR_UP;
		if (kev->state & ControlMask) nact=EV_MATRIX_ACTION_NONE;
		else
                if (*act == EV_MATRIX_ACTION_EDIT) nact=EV_MATRIX_ACTION_EDIT;
            break;

//
//          down arrows
//          continue any edit in progress
//
            case XK_Down:
                dir = MOVE_DIR_DOWN;
		if (kev->state & ControlMask) nact=EV_MATRIX_ACTION_NONE;
		else
                if (*act == EV_MATRIX_ACTION_EDIT) nact=EV_MATRIX_ACTION_EDIT;
            break;

        } // end switch
    } // end if

    *act = nact;
    return dir;
}
// end matrix_get_action
