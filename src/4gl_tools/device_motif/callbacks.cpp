///////////////////////////////////////////////////////////////////////////////////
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
// Author:      Val Greene (VG)
// Module:      callbacks.cxx
// Created:     5 2, 2002
//
//    This module follows programming conventions which I would prefer were
//    kept intact (at least as long as Mylene maintains it).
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
// Purpose:     This file contains the callback handling code for the Digital
//              Tool.
///////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ***********************************************

// X Includes
#include <Xm/Xm.h>
#include <X11/Intrinsic.h>
#include <X11/cursorfont.h>
#include <Xm/Form.h>
#include <Xm/Text.h>
#include <Xm/List.h>
#include <Xm/MessageB.h>
#include <Xm/RowColumn.h>
#include <Xm/SelectioB.h>
#include <Xm/ToggleB.h>
#include <Xm/PushB.h>
#include <Xm/DragDrop.h>
#include <Xm/AtomMgr.h>
#include <Xm/Scale.h>

// C Includes
#include <strings.h>
#include <stdlib.h>

// Envision Includes
#include <evm_dashboard.hxx>   //86643 the dashboard/status bar assembly
#include <evm_fast_help.hxx>  // 100195 05-20-2005 MEM

#ifdef PURIFY_PURECOV
#include "purecov.h"
#endif /* PURIFY_PURECOV */

// IMPORT -- LOCAL LIBRARIES **************************************************

// Local Tool includes
#ifndef _motif_common_hxx_
#endif

#include <Xm/ScrollBar.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <xclasslib/x_geometry.hxx>
#include "tool_globals.hxx"
#include "tool_frames.hxx"

#include "dt_list.hxx"

#include "stgcore_browser_support/browser_support.h"


// CONSTANT DECLARATION *******************************************************


// MODULE DATA STRUCTURES DECLARATIONS ****************************************


// GLOBAL DECLARATIONS ********************************************************
Display* DisplayP = NULL;
Window   WindowID = 0;
const char *   program_name = "PackageTool"; // for loading defaults
Time     DClickt = 200;

// MODULE DECLARATIONS ********************************************************

// easy convert between our ui type to the envision type
OBJECT_MAP objectMap[] = {
    { ADAPTER_OBJ_TYPE,  EV_LOADBOARD},   // 0
    { PINTYPE_OBJ_TYPE,  EV_PIN_TYPE},    // 1
    { PINGROUP_OBJ_TYPE, EV_PIN_GROUP},    // 2
    { SERMAP_OBJ_TYPE, EV_SERMAP}         // 3
};

const int MAX_UI_TYPES = sizeof(objectMap)/sizeof(OBJECT_MAP);

int validate_interlock = False;

// variables for the status bar
pm_cache *StatusIcons = NULL;               // status bar icons...

// currently set unknown new object string
char *UnknownNewObjectString = NULL;

// Directory dlog -- dynamically generated.
static Widget pathDlg = NULL;
Widget viewWidget = NULL;

// PROTOTYPES *****************************************************************
extern EV_Comm      *ObjMan_Comm;
extern UndoList     SharedUndoList;
extern evm_noname   *ab_holder;
extern SetupsPage   *SetupsFrame;
extern ev_SiteNumber  siteNumber;
extern FlavorFinder *flavorFormDialog;
extern Widget ValueMenu;
extern AdaptersPage *AdaptersFrame;
extern evm_dashboard *idashboard; // 86643
extern SiteSerMapPage *SiteSerMapFrame;
extern RefSerMapPage *RefSerMapFrame;
extern PinSiteSerMapPage *PinSiteSerMapFrame;
extern PinSerMapPage *PinSerMapFrame;
extern SiteUserExprPage *SiteUserExprFrame;
extern PinUserExprPage *PinUserExprFrame;

extern fast_help * fhelp;// 100195 05-20-2005 MEM

// Dialog Callbacks ******************
void getUnknownNewDialog ( Widget box );
void openOkOpenCallback( Widget w, XtPointer client_data, XtPointer call_data);
void getPromptDialog ( Widget box, const char * labelString,
                       const char * textString, int objType);
ev_type UI2EV_map(int ui_type);
void ZoomIn( Widget w, XtPointer client_data, XtPointer call_data);
void ZoomOut( Widget w, XtPointer client_data, XtPointer call_data);
extern void RefreshTool( );
extern void CloseAll() ;
extern Boolean CreateAB (const char *name );
extern Boolean CreatePT (const char *name );
extern Boolean CreatePG (const char *name );
extern Boolean CreateSerMap( const char *name, Loadboard *lb, EV_String &newName );
extern void LoadObject( BaseSymbol *basesymbol_ptr );
extern Boolean SetABContext ( char *name );
extern void UnregisterAll(Boolean bAll);
void dt_cleanup (int sig = 0);
extern void set_watch_cursor( Window, const char * str );
extern void reset_tool_cursor( Window, const char * str );
extern const char* ev_GetLibraryRevision(); // not in any header files 4-23-94 VG
extern SpreadsheetInterface * GetSheetInterface( Widget thisSheet );
extern void UpdateToolbars();
extern void toolbar_callback( Widget widget, XtPointer client_data, XtPointer );
void manage_deletetriggerDialog(); // from deviceTool I
void manage_setuploopDialog();
void manage_deleteadapterboardDialog();
void manage_alignmentgridDialog();
void manage_scaleDialog();
void manage_workspacesizeDialog();
void manage_adapterboardDialog();
void manage_pininfoDialog();
void manage_pingroupsDialog();
void manage_pindisplayDialog();
void manage_pinspreadsheetDialog();
void manage_pintypeeditorDialog();
void manage_findpingroupDialog();
void manage_pinnameWizard();
void manage_ppidWizard();
void New_cb ( Widget, XtPointer client_data, XtPointer call_data);
void enVision_print_utility ( Widget, Window, char* );
void evm_show_xdefault_dialog();
void ChangeSiteID(ev_SiteNumber);
void NoOpCancel_cb( Widget w, XtPointer, XtPointer );
void set_log1_contents(const char *new_item ); // from pin_display.ddh
void set_log2_contents(const char *new_item ); // from pin_display.ddh
void set_log_colors(const char *new_item ); // from pin_display.ddh
void map_u1_contents(); // from pin_display.ddh
void map_u2_contents(); // from pin_display.ddh
void map_u3_contents(); // from pin_display.ddh
void AlertStatus (const char* string ); //86643 5/12/2004 VG
void SetSerDesToggle(bool is_hsio); // Boolean is_hsio, int tmpDebugWhereCalledFrom );  // 126605 aararaty

// void manage_pingroupsDialog()
// {
//   if (! XtIsRealized(pingroupsSelectionBox))
//     {
//       XtUnmanageChild(XmSelectionBoxGetChild(pingroupsSelectionBox, XmDIALOG_SELECTION_LABEL));
//       XtUnmanageChild(XmSelectionBoxGetChild(pingroupsSelectionBox, XmDIALOG_TEXT));
//       XtUnmanageChild(XmSelectionBoxGetChild(pingroupsSelectionBox, XmDIALOG_HELP_BUTTON));
//       XtUnmanageChild(XmSelectionBoxGetChild(pingroupsSelectionBox, XmDIALOG_CANCEL_BUTTON));
//     }
//   XtManageChild(pingroupsSelectionBox);
// }

void manage_sitesrequiredDialog()
{
    TR_DEBUG0( DEVICE_TOOL,BIT_2,0,"devicetool manage_sitesrequiredDialog() ");
    if ( ! XtIsRealized(sitesrequiredSelectionBox) ) {
        //BQ XtUnmanageChild(XmSelectionBoxGetChild(sitesrequiredSelectionBox, XmDIALOG_SELECTION_LABEL));
        XtUnmanageChild(XmSelectionBoxGetChild(sitesrequiredSelectionBox, XmDIALOG_HELP_BUTTON));
    }
    XtManageChild(sitesrequiredSelectionBox);
}


void ok_flavor_item(Widget, FlavorFinder *ff, XtPointer)
{
    SharedMemory::lock shmLock;

    const char *string = ff->GetSelection();

    int row = 0, col = 0;

    if ( !SetupsFrame->EntryCell(row, col) ) {
        //error
        return;
    }
    SetupsFrame->SetCellText( row, col, string );
    SetupsFrame->resync_size();
    SetupsFrame->RedrawAll();
}

void set_the_active_object ( graybox_type gb_objtype, void *obj_pointer, const char *obj_name )
{
    datablob *stao = new datablob ( obj_name, -1, (void*)obj_pointer );
    if ( stao ) {
        current_obj.SetObject ( stao );
        current_obj.SetOType (gb_objtype );
    }
    XmTextFieldSetString ( ActiveObject, (char *)(obj_name ? obj_name : "" ));
    UpdateToolbars();
}

/*
 * FUNCTION:    SetSensitive
 * PURPOSE:     Sets or Clears the XmNsensiitve resource of the provided widget.
 */
void SetSensitive(Widget w, Boolean bSet)
{
    XtVaSetValues ( w, XmNsensitive, bSet, NULL );
}

/*
 * FUNCTION:    SetBackground
 * PURPOSE:     Support function to set the background of the target widget to
 *              the background of the parent widget
 */
void SetBackground(Widget parent, Widget w)
{
    Pixel bg;
    XtVaGetValues ( parent, XmNbackground, &bg, NULL );
    XtVaSetValues ( w, XmNbackground, bg , NULL );
}
/*
 * FUNCTION:    SetToggle
 * PURPOSE:     Sets or Clears the XmNSet resource of the provided widget.
 */
void SetToggle( Widget w, boolean bSet)
{
    XtVaSetValues(w, XmNset, bSet, NULL);
}

/*
 * FUNCTION:    GetToggle
 * PURPOSE:     Gets value of the XmNSet resource of the provided widget.
 */
boolean GetToggle( Widget w)
{
    boolean bSet = FALSE;

    XtVaGetValues(w, XmNset, &bSet, NULL);
    return bSet;
}

/*
 * FUNCTION:    UI2EV_map
 * PURPOSE:     maps the object index number returned from various ui elements into
 *              envision types
 */
ev_type UI2EV_map(int ui_type)
{
    ev_type type = EV_NOTHING;
    if ( (ui_type >= ADAPTER_OBJ_TYPE ) && (ui_type < MAX_UI_TYPES) ) {
        type = objectMap[ui_type].ev_obj_type;
    }
    return type;
}

/*
 * FUNCTION:    SwapEditor
 * PURPOSE:     Change the editor from the current editor to the new
 *              editor.
 *
 *              The contents of the data_capsule is one or more grayboxes that
 *              must first be converted to basesymbols.
 */
void SwapEditor ( spawn_context *data_capsule, bool examineObject )
{
    graybox *wrapper = NULL;
    // graybox *parent_wrapper = NULL;

    SheetEditor * TmpEditor = CurrentEd;

    // save this for later.
    Widget      focus = XmGetFocusWidget (mainWindow);

    if ( data_capsule == NULL ) return;

    if ( CurrentEd ) CurrentEd->SetViewable ( False ); // wack old editor
    /// fprintf(stderr, "SwapEditor type is: %d\n", data_capsule->get_type());

    wrapper = (graybox *)data_capsule->get_basesymbol();
    //  parent_wrapper = (graybox *)data_capsule->get_parensymbol();

    if ( wrapper ) {
        if (wrapper->GetType() == gbt_sermap || wrapper->GetType() == gbt_site_sermap || wrapper->GetType() == gbt_pin_sermap)
        {
            // Set the active object
            // to the current adapterboard if we are at the sumary panel of the serialization map
            if (strcmp(wrapper->get_namm(), "Serialization Map") == 0)
                set_the_active_object(gbt_adapter, wrapper->GetParentPointer(), wrapper->GetParentName());
            else // set it to the selected one
                set_the_active_object(gbt_sermap, wrapper->GetObjectPointer(), wrapper->get_namm());
        }
        switch ( wrapper->GetType() ) {
            case gbt_adapter :
                CurrentEd = (SheetEditor *)AdaptersFrame;
                AdaptersFrame->ExamineObject ( (void*)wrapper );
                break;
            case gbt_pingroup :
                CurrentEd = (SheetEditor *)PingroupsFrame;
                PingroupsFrame->ExamineObject ( NULL );
                break;
            case gbt_pintype :
                CurrentEd = (SheetEditor *)PintypesFrame;
                PintypesFrame->ExamineObject ( NULL );
                break;
            case gbt_calibration :
                CurrentEd = (SheetEditor *)CalibrationsFrame;
                CalibrationsFrame->ExamineObject ( wrapper );
                break;
            case gbt_instanceMap:
                CurrentEd = (SheetEditor *)InstanceMapsFrame;
                InstanceMapsFrame->ExamineObject ( wrapper );
                break;
            case gbt_graphics :
                CurrentEd = (SheetEditor *) GraphicsFrame;
                GraphicsFrame->ExamineObject ( wrapper );
                break;
            case gbt_testprog :
                set_the_active_object ( gbt_none, (void *)NULL, NULL ); // clear active object
                CurrentEd = (SheetEditor *)TocFrame;
                TocFrame->ExamineObject ( wrapper );
                break;
            case gbt_setup :
                CurrentEd = (SheetEditor *) SetupsFrame;
                SetupsFrame->ExamineObject ( wrapper );
                break;
            case gbt_sermap :
                CurrentEd = (SheetEditor *) PinSiteSerMapFrame;
                PinSiteSerMapFrame->ExamineObject ( wrapper );
                RefSerMapFrame->ExamineObject ( wrapper );
                break;
            case gbt_pin_sermap:
                CurrentEd = (SheetEditor *) PinSerMapFrame;
                PinSerMapFrame->ExamineObject ( wrapper );
                PinUserExprFrame->ExamineObject ( wrapper );
                break;
            case gbt_site_sermap:
                if (examineObject) {
                    CurrentEd = (SheetEditor *) SiteSerMapFrame;
                    SiteSerMapFrame->ExamineObject ( wrapper );
                    SiteUserExprFrame->ExamineObject ( wrapper );
                } else {
                    CurrentEd = (SheetEditor *) PinSiteSerMapFrame;
                    PinSiteSerMapFrame->ExamineObject(wrapper);
                }
                break;
            case gbt_hipower_editor :
                CurrentEd = (SheetEditor *) HighPowerEditorFrame;
            //    break;
            default :
                CurrentEd = (SheetEditor *)TocFrame;
                break;
        }
    }
    toolbar_callback( formulaBarButton, (XtPointer) 2, NULL );
    if ( TmpEditor ) {

        // make sure that we finish a pending edit before moving
        // to the next editor or version of the editor.
        if ( TmpEditor->HasSelection() == SH_TEXT_SELECTION ) {
            TmpEditor->CompleteCurrentEntry();
        }

        // this helps prevent the flash
        if ( CurrentEd != TmpEditor ) {
            TmpEditor->SetViewable ( False ); // wack old editor
        }
    }

    CurrentEd->SetViewable ( True ); // show new one

    // set the focus back to the editor if that's where we spawned from
    if ( focus != Explorer->GetWidget() ) {
        XmProcessTraversal( CurrentEd->GetWidget(), XmTRAVERSE_CURRENT);
    }
	delete data_capsule; // since we're no longer using the EditManager
						 // we must delete it now that we're done.
}

/*
 * FUNCTION:    DoubleClickExplorer
 * PURPOSE:     Someone has selected something in the browser. We need to update
 *              the context and then push whatever new editor needs to be pushed
 */
void DoubleClickExplorer ( graybox *selected, graybox *sparen, bool examineObject)
{
    if ( selected == NULL ) return;

    spawn_context *context = new spawn_context; // figure out what to do

    if ( selected ) context->set_basesymbol ( selected );
    if ( sparen ) context->set_parensymbol ( sparen );
    SwapEditor ( context, examineObject );

    //  context->DebugDump();
}

/*
 * FUNCTION:    getTypeLabel
 * PURPOSE:     creates a string suitable for use as a label (includes ':')
 *
 *              caller is responsible for releasing the created string
 */
char * getTypeLabel(ev_type type)
{
    int prefix_len = 0;
    int ii = 0;
    char * str = NULL;
    const char * prefix = NULL;

    prefix = ev_GetTypeStr(type);
    if ( prefix == NULL ) {
        prefix = "Unknown Object Type"; // got to give it something!
    }

    // allocate enough space to hold the prefix and 20 characters
    prefix_len = strlen(prefix)+ 20;
    str = new char[prefix_len];

    if ( str == NULL ) {
        return str; // out of memory?
    }

    sprintf(str, "%s:", prefix);
    return str;
}


void siteChangeCB(Widget parent, XtPointer, XtPointer)
{
    // 81709 04-22-2004 MEM
    ChangeSiteID( (ev_SiteNumber)enVision_get_site(parent) );
}

void viewButton_callback(Widget, XtPointer client, XtPointer call)
{
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client);
    /*SUPPRESS 594*/XmAnyCallbackStruct *acs=(XmAnyCallbackStruct*)call;

    switch ( number ) {
        case 0: /* Site */
            {
                if ( viewWidget == NULL ) // make initial value what's in the test program.
                    siteNumber = (ev_SiteNumber)EV_CURTP->GetDisplayableSite();
                viewWidget = enVision_site_dialog( viewWidget, mainWindow, siteChangeCB, siteNumber);
            }
            break;
        default:
            break;
    }
}


// menubar-options menu callback
void options_menu( Widget w, XtPointer client, XtPointer )
{
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client);

    switch ( number ) {
        case 0: /* xdef*/
            evm_show_xdefault_dialog();
            break;
        case 1: /* Save Geometry */
            printf( "%s\n", save_position(w).c_str() );
            break;
        default:
            break;
    }
}


// ------------------------------- Begin Delete Object  --------------------------------------//
// The following functions support the deletion of an existing object.
// -------------------------------------------------------------------------------------------//

/*
 * FUNCTION:    resetObjectCB
 * PURPOSE:     Performs the actual deletion of selected object in the current panel
 */
void resetObjectCB( Widget, XtPointer, XtPointer )
{
    int tr = 0, tc = 0, fc = 0, fr = 0, ii = 0;
    BaseSymbol *obj = NULL;
    char * name = NULL;
    char * editor = NULL;

    CloseAll(); // unregisters and clears each of the holders

    // detemine what is selected
    if ( !CurrentEd->SelectedCells( fr, fc, tr, tc ) ) {
        CurrentEd->EntryCell( fr, fc );
        tr = fr;
        tc = fc;
    }

    SharedMemory::lock shmLock;
    set_the_active_object( gbt_none, NULL, NULL );

    for ( ii = fr; ii <= tr; ii++ ) {
        name = CurrentEd->FetchCellText( ii, fc, False, False );
        if ( name && *name ) {
            obj = TR_FindSymbol( name );
            if ( obj && obj->GetType() == EV_PIN_GROUP ) {
                EVO_PinGroup *pg = (EVO_PinGroup *)obj;
                EVO_PinGroupExpr  *pg_expr = pg->GetExpr();
                if ( pg_expr ) {
                    pg_expr->Change( "" );
                }
            }
        }
        if ( name ) {
            delete [] name;
            name = NULL;
        }
    }
    CurrentEd->Unselect();
    SharedUndoList.Clear();     // kills undo
    CurrentEd->ExamineObject( NULL );
    CurrentEd->resync_size();
    CurrentEd->RedrawAll();
    if ( CurrentEd != PingroupsFrame ) {
        Explorer->ResyncObject( );
    }
}
/*
 * FUNCTION:    deleteCellRowCB
 * PURPOSE:     Performs the actual deletion of selected row in the current panel
 */
void deleteCellRowCB( Widget, XtPointer, XtPointer )
{
    int tr = 0, tc = 0, fc = 0, fr = 0, ii = 0;

    if ( ( CurrentEd != CalibrationsFrame && CurrentEd != AdaptersFrame )
          || current_obj.GetObject() == NULL ) {
        return;
    }

    // detemine what is selected
    if ( !CurrentEd->SelectedCells( fr, fc, tr, tc ) ) {
        if (!CurrentEd->EntryCell( fr, fc )) {
            UpdateStatus( "Row must be selected." );
            return;
        }
        tr = fr;
        tc = fc;
    }

    SharedMemory::lock shmLock;

    for ( ii = fr; ii <= tr; ii++ ) {
        if ( CurrentEd == CalibrationsFrame )
        {
            // sending the True only prevents the redraw
            // so don't change the indexing.
            CalibrationsFrame->DeleteCalRow( fr, True );
        }
        else if ( CurrentEd == AdaptersFrame )
        {
            // 92690 10-18-2004 MEM
            // Sending True prevents the remap so our
            // indexing remains correct.
            AdaptersFrame->DeletePinRow( ii, True );
        }
    }
    CurrentEd->Unselect();
    SharedUndoList.Clear();     // kills undo

    if ( CurrentEd == AdaptersFrame )
    {
        AdaptersFrame->Remap();
        AdaptersFrame->resync_size();
    }
    CurrentEd->RedrawAll();
    Explorer->ResyncObject();
}

/*
 * FUNCTION:    deleteUserExpressionRowCB
 * PURPOSE:     Performs the actual deletion of selected row in the current panel
 */
extern int deletedRow;

void deleteUserExpressionRowCB( Widget, XtPointer, XtPointer )
{
    int tr = 0, tc = 0, fc = 0, fr = 0, ii = 0;

    if ( (CurrentEd != SiteUserExprFrame) && (CurrentEd != PinUserExprFrame) )
        return;

    // detemine what is selected
    if ( !CurrentEd->SelectedCells( fr, fc, tr, tc ) ) {
        if (deletedRow != -1) {
            fr = deletedRow;
            tr = fr;
        } else {
            CurrentEd->EntryCell( fr, fc );
            tr = fr;
            tc = fc;
        }
    }

    SharedMemory::lock shmLock;

    for ( ii = fr; ii <= tr; ii++ ) {
        if (CurrentEd == SiteUserExprFrame)
            SiteUserExprFrame->DeleteUserExpr_EntryCell( fr, True );
        else
            PinUserExprFrame->DeleteUserExpr_EntryCell( fr, True );
    }
    CurrentEd->Unselect();
    SharedUndoList.Clear();     // kills undo
    if (CurrentEd == SiteUserExprFrame)
        SiteUserExprFrame->MapObjectToDataSheet();
    else
        PinUserExprFrame->MapObjectToDataSheet();
    CurrentEd->resync_size();
    CurrentEd->RedrawAll();
    deletedRow = -1;
}


/*
 * FUNCTION:    deletePinGroupMapRowCB
 * PURPOSE:     Performs the actual deletion of selected row in the current panel
 */
void deletePinGroupMapRowCB( Widget, XtPointer, XtPointer )
{
    int tr = 0, tc = 0, fc = 0, fr = 0, ii = 0;

    if (CurrentEd != PinSerMapFrame)
        return;
    PinSerMapFrame->DeletePinGroupRows();
}



/*
 * FUNCTION:    deleteSerMapCB
 * PURPOSE:     Performs the actual deletion of selected sermap in the current panel
 */
void deleteSerMapCB( Widget, XtPointer, XtPointer )
{
    int tr = 0, tc = 0, fc = 0, fr = 0, ii = 0;
    char * name = NULL;
    const char * editor = NULL;

    // detemine what is selected
    if ( !CurrentEd->SelectedCells( fr, fc, tr, tc ) ) {
        if (deletedRow != -1) {
            fr = deletedRow;
            tr = fr;
        } else {
            CurrentEd->EntryCell( fr, fc );
            tr = fr;
            tc = fc;
        }
    }

    SharedMemory::lock shmLock;

    EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
    EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
    XFlush(gcm->get_display());            // now flush that message out quickly

    set_the_active_object( gbt_none, NULL, NULL );
    if ( CurrentEd == PinSiteSerMapFrame ) {
        fc = SERMAP_NAME;
    } else if ( CurrentEd == RefSerMapFrame ) {
        fc = REFSERMAP_NAME;
    }

    Loadboard *lb = static_cast<Loadboard *>(EV_CURTP->GetActiveLoadboard());
    int index = -1;
    for ( ii = fr; lb && ii <= tr; ii++ ) {
        name = CurrentEd->FetchCellText( ii, fc, False, False );
        if ( name && *name ) {
            UTL_SerMap *sm = lb->GetSerMapAndId( name, index );
            if ( sm ) {
                lb->DeleteSerMap(index);
                sm = NULL;
            }
        }
        if ( name ) {
            delete [] name;
            name = NULL;
        }
    }

    EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
    EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                       // Note that we're sort of hacking this but, we want the flow tool
                                                       // to reread the subflow when this message is recieved
    XFlush(gcm->get_display());            // now flush that message out quickly

    SharedUndoList.Clear();     // kills undo
    CurrentEd->Unselect();
    CurrentEd->ExamineObject( NULL );
    CurrentEd->resync_size();
    Explorer->ResyncObject();
    deletedRow = -1;
}

/*
 * FUNCTION:    deleteObjectCB
 * PURPOSE:     Performs the actual deletion of selected object in the current panel
 */
void deleteObjectCB( Widget, XtPointer, XtPointer )
{
    TR_DEBUG0 ( DEVICE_TOOL, BIT_19, 0, "deleteObjectCB()" );
    int tr = 0, tc = 0, fc = 0, fr = 0, ii = 0;
    BaseSymbol *obj = NULL;
    char * name = NULL;
    const char * editor = NULL;

    CloseAll(); // unregisters and clears each of the holders

    // detemine what is selected
    if ( !CurrentEd->SelectedCells( fr, fc, tr, tc ) ) {
        CurrentEd->EntryCell( fr, fc );
        tr = fr;
        tc = fc;
    }

    SharedMemory::lock shmLock;
    set_the_active_object( gbt_none, NULL, NULL );
    if ( CurrentEd == TocFrame ) {
        fc = TOC_NAME;
    } else if ( CurrentEd == PingroupsFrame ) {
        fc = PG_NAME;
        editor = "Pin Groups";
    } else if ( CurrentEd == PinSiteSerMapFrame ) {
        fc = SERMAP_NAME;
        editor = "Serialization Map";
    } else if ( CurrentEd == RefSerMapFrame ) {
        fc = REFSERMAP_NAME;
        editor = "Reference Serialization Map";
    }

    for ( ii = fr; ii <= tr; ii++ ) {
        name = CurrentEd->FetchCellText( ii, fc, False, False );
        if (strcmp(name, "ev_hwcs") == 0) {
            AlertStatus ("The PinType ev_hwcs can not be edited. It is the system type hardware contraints PinType." );
        }
        else if ( name && *name ) {
            obj = TR_FindSymbol( name );
            if ( obj ) {
                if ( obj->GetType() == EV_LOADBOARD ) {
                    if ( EV_CURTP->GetActiveLoadboard() == obj )  // dont delete it when its
                        EV_CURTP->UnSetActiveLoadboard ( obj );     //  the active one ?
                }
                else if ( obj->GetType() == EV_PIN_TYPE )
                {
                    if (PintypesFrame)
                        PintypesFrame->ClearSubeditors(); // 130946 packagetool crashes after pintype delete
                } else if (obj->GetType() == EV_SERMAP ) {
                    Loadboard *lb = static_cast<Loadboard *>(EV_CURTP->GetActiveLoadboard());
                    if (lb) {
                        int index;
                        UTL_SerMap *sm = lb->GetSerMapAndId(name, index);
                        if (sm && (sm->GetParent() == lb))
                            lb->DeleteSerMap(index);
                    }
                }
                if ( obj->AmIRegistered() )
                    obj->UnRegister (); // unregister object


                EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
                EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
                XFlush(gcm->get_display());            // now flush that message out quickly

                obj->Destruct();
                obj = NULL;
                EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
                EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                                   // Note that we're sort of hacking this but, we want the flow tool
                                                                   // to reread the subflow when this message is recieved
                XFlush(gcm->get_display());            // now flush that message out quickly

            }
        }
        if ( name ) {
            delete [] name;
            name = NULL;
        }
    }
    SharedUndoList.Clear();     // kills undo

    CurrentEd->Unselect();
    CurrentEd->ExamineObject( NULL );
    CurrentEd->resync_size();
    if ( CurrentEd != PingroupsFrame && CurrentEd != SetupsFrame && CurrentEd != PintypesFrame )
        Explorer->ResyncObject( );
}
/*
 * FUNCTION:    promptOkDeleteCallback
 * PURPOSE:     Performs the actual deletion of the object.
 */
void promptOkDeleteCallback( Widget, XtPointer, XtPointer )
{
    BaseSymbol *obj = NULL;
    char * message = NULL;
    graybox_type gb_type = current_obj.GetType();

    SharedMemory::lock shmLock;

    if ( gb_type != gbt_none ) {

        obj = (BaseSymbol *)current_obj.GetObjectPointer(); // save a pointer to our current object

        if ( obj == NULL ) {
            UpdateStatus( "No object was deleted." );
            return;
        }
        // if obj is anonymous, this is gonna core, mylene -- shouldn't have been
        // called if obj is anonymous-- -- see DeleteObjectDialog
        message = new char[ strlen(obj->GetName()?obj->GetName():"The Object") + 40 ];
        if ( message )
            sprintf( message, "\"%s\" was deleted.",
                     obj->GetName()?obj->GetName():"The Object" );

        CloseAll(); // unregisters and clears each of the holders

        EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
        EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
        XFlush(gcm->get_display());            // now flush that message out quickly

        switch ( gb_type ) {
            //?? case gbt_pin :
            //?? case gbt_loadpin :
            //?? case gbt_bus :
            //?? case gbt_setup :
            case gbt_pingroup :
                {
                    EVO_PinGroup *pgptr = (EVO_PinGroup*) obj;
                    if ( pgptr ) {
                        pgptr->Destruct();
                        pgptr = NULL;
                    }
                    PingroupsFrame->ExamineObject( NULL );
                    PingroupsFrame->RedrawAll();
                }
                break;
            case gbt_pintype :
                {
                    EVO_PinType *ptx = (EVO_PinType *)obj;
                    if ( ptx ) {
                        ptx->Destruct();
                        ptx = NULL;
                    }
                    PintypesFrame->ExamineObject( NULL );
                    PintypesFrame->RedrawAll();
                    HighPowerFrame->RedrawAll();
                    HighPowerEditorFrame->RedrawAll();
                    ParameterFrame->RedrawAll();
                }
                break;
            case gbt_setup:
                {
                    EVO_SetupConnection *setup =(EVO_SetupConnection*)obj;
                    if ( setup ) {
                        setup->Destruct();
                        setup = NULL;
                    }
                    SetupsFrame->ExamineObject( NULL );
                    SetupsFrame->RedrawAll();
                }
                break;
            case gbt_calibration :
            case gbt_instanceMap :
            case gbt_graphics :
            case gbt_adapter :
                {
                    int row = 1, col = 0;
                    Explorer->EntryCell( row, col );


                    // LTXtr13801
                    if ( EV_CURTP->GetActiveLoadboard() == obj )  // dont delete it when its
                        EV_CURTP->UnSetActiveLoadboard ( obj );     //  the active one ?
                    if ( obj->AmIRegistered() )
                        obj->UnRegister (); // unregister object
                    obj->Destruct();
                    obj = NULL;
                    if ( CurrentEd == AdaptersFrame ) {
                        AdaptersFrame->ClearCacheData();
                    }//SPR 99003 set the cached data_source to NULL
                    if ( CurrentEd == TocFrame ) {
                        CurrentEd->Unselect();
                        CurrentEd->ExamineObject(NULL);
                        CurrentEd->resync_size();
                    }
                    else
                        Explorer->ResyncObject( );
                }
                break;
            default:
                break;
        }

        EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
        EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                           // Note that we're sort of hacking this but, we want the flow tool
                                                           // to reread the subflow when this message is recieved
        XFlush(gcm->get_display());            // now flush that message out quickly

        UpdateStatus(message);
        SharedUndoList.Clear();     // kills undo

        delete [] message;
    } else {
        UpdateStatus("No object was deleted.");
    }
    Explorer->RedrawAll();
}

/*
 * FUNCTION:    DeleteObjectDialog
 * PURPOSE:     determines which object is currently selected and displays
 *              the appropriate message regarding deleting.
 */
void DeleteObjectDialog( Widget, XtPointer , XtPointer  )
{
    char *objString = NULL;
    const char * name = NULL;
    ev_type type = EV_NOTHING;
    BaseSymbol * obj = NULL;

    // update the message based upon which object is displayed

    if ( current_obj.GetType() != gbt_none ) {
        SharedMemory::lock shmLock;
        obj = (BaseSymbol *)current_obj.GetObjectPointer(); // save a pointer to our current object
        if ( obj ) {
            type = obj->GetType();
            name = obj->GetName();
            if ( name ) {
               if (strcmp(name, "ev_hwcs") == 0) {
                  AlertStatus("The PinType ev_hwcs can not be edited. It is the system type hardware contraints PinType." );
               }
               else
                objString = new char[strlen(name) + 128];
                if ( objString ) {
                    // build up the message string
                    switch ( type ) {
                        case EV_LOADBOARD:
                        case EV_PIN_TYPE:
                        case EV_PIN_GROUP:
                        case EV_CONNECTION_SETUP:
                        case EV_SERMAP:
                            sprintf(objString,
                                    "This operation cannot be undone. OK to delete\n\"%s\" from memory?",
                                    name);
                            break;
                        default:
                            // show error because this isn't already handled by the ErrorTool
                            sprintf(objString, "Cannot delete \"%s\" from memory.\nUnknown or illegal object type.", name);
                            EV_MessageBox( mainWindow, EV_MB_ERROR, EV_MB_OK_STYLE, "Error",
                                           objString, NULL, NULL);
                            delete []objString;
                            objString = NULL;
                            break;
                    }

                    // we may have had an error above!
                    if ( objString ) {
                        EV_MessageBox( mainWindow, EV_MB_WARNING, EV_MB_OK_CANCEL_STYLE, "Warning",
                                       objString, promptOkDeleteCallback,NULL);
                        delete []objString;
                        objString = NULL;
                    }
                }
            } else {
                // show error because this isn't already handled by the ErrorTool
                EV_MessageBox( mainWindow, EV_MB_ERROR, EV_MB_OK_STYLE, "Error",
                               "There is no object is currently selected to delete.",
                               NULL, NULL);
            }
        }
    }
}

// --------------------- Begin Create/New  Object Type --------------------------------------//
// The following functions support the text entry of a name to create a new object
// ------------------------------------------------------------------------------------------//
/*
 * FUNCTION:    getPromptDialog
 * PURPOSE:     Dynamically configure the Create dialog box based upon the input
 *              object type.
 */
void getPromptDialog ( Widget box, const char * labelString,
                       const char * textString, ev_type ev_objType)
{
    XmString label = NULL;

    // find out what kind of object that they want to create and display
    // the new dialog with appropriate prompts
    XtUnmanageChild(XmSelectionBoxGetChild(box, XmDIALOG_HELP_BUTTON));
    XtUnmanageChild(XmSelectionBoxGetChild(box, XmDIALOG_APPLY_BUTTON));

    label = XmStringCreate((char*)labelString, XmSTRING_DEFAULT_CHARSET);

    // we are showing a different object
    if ( XtIsRealized(box) ) {
        XtUnrealizeWidget(box);
    }
    Widget text = XmSelectionBoxGetChild(box, XmDIALOG_TEXT);
    XtVaSetValues(text, XmNvalue, textString, NULL );
    XmTextSetSelection(text, 0, XmTextGetLastPosition(text), CurrentTime);
    XmTextSetHighlight(text, 0, XmTextGetLastPosition(text),XmHIGHLIGHT_SELECTED);

    XtVaSetValues ( box,
                    XmNselectionLabelString, label,
                    XmNuserData, ev_objType, NULL );

    XtManageChild(box);

    if ( label ) {
        XmStringFree(label);
    }
}

/*
 * FUNCTION:    New_cb
 * PURPOSE:     converts the callback arguments into a call to manage the new
 *              object dialog box
 *
 *              The ui type is passed into the function using the client_data
 *              parameter.
 */
void New_cb ( Widget, XtPointer client_data, XtPointer)
{
    char    *objString = NULL;
    char    *typeString = NULL;
    std::intptr_t   ui_type = reinterpret_cast<std::intptr_t>(client_data);

    // get the real envision type
    // we can only create adapters now in 77807
    ev_type type = UI2EV_map(ui_type);

    switch ( type ) {
        case EV_LOADBOARD:
        case EV_PIN_TYPE:
        case EV_PIN_GROUP:
        case EV_SERMAP:
            objString = getUniqueName(type);
            typeString = getTypeLabel(type);
            break;
        default:
            return;
    }
    // now actually create the dialog
    getPromptDialog(newBox, typeString, objString, type);
    if ( objString ) {
        delete [] objString;
    }
    if ( typeString ) {
        delete [] typeString;
    }
}
/*
 * FUNCTION:    promptOkNewCallback
 * PURPOSE:     User has said that it is ok to create a new object.
 */
void promptOkNewCallback( Widget box, XtPointer, XtPointer call_data)
{
    char * obj_name = NULL;
    XmString text = NULL;
    XmAnyCallbackStruct *acs = (XmAnyCallbackStruct*)call_data;
    int ev_objType =EV_LOADBOARD; // EV_NOTHING;

    // Check that we have a name in the text field.
    // we can only create adapters now in 77807
     XtVaGetValues ( box, XmNtextString, &text, XmNuserData, &ev_objType, NULL );

    if ( text ) {
        if ( !XmStringEmpty( text ) ) {
            XmStringGetLtoR( text, XmSTRING_DEFAULT_CHARSET, &obj_name );
        }
        XmStringFree(text);
        text = NULL;
    }

    // if the text is empty, then report the error and return without
    // closing the dialog.
    if ( obj_name == NULL || *obj_name == '\0' ) {
        // show error because this isn't already handled by the ErrorTool
        EV_MessageBox( mainWindow, EV_MB_ERROR, EV_MB_OK_STYLE, "Error",
                       "Objects of this type must be named.", NULL, NULL);
        if ( obj_name ) {
            XtFree(obj_name);
        }
        return;
    }
    SharedMemory::lock shmLock;
    Loadboard *lb = (Loadboard *)(EV_CURTP->GetActiveLoadboard());
    EV_String newName;
    // verify that the object does not already exist.
    bool objExist = false;
    if (ev_objType == EV_SERMAP)
        objExist = (lb->GetSerMap(obj_name)) ? true : false;
    else
        objExist = TR_SymbolExists ( obj_name );

    if (objExist) {
        // if the object exists, then report the error and return without
        // closing the dialog.
        int obj_name_len = strlen(obj_name)+128;
        char * message = new char[obj_name_len];
        if ( message ) {
            sprintf(message, "The object named \"%s\" already exists.", obj_name);
            // show error because this isn't already handled by the ErrorTool
            EV_MessageBox( mainWindow, EV_MB_ERROR, EV_MB_OK_STYLE, "Error", message,
                           NULL, NULL);
            delete [] message;
        }
        if ( obj_name ) {
            XtFree(obj_name);
        }
        return;
    }

    //  Determine the object type by mapping the client data to the object
    //  and create it being sure to set up the new context
    switch ( ev_objType ) {
        case EV_LOADBOARD:
            if ( CreateAB(obj_name) ) {        // create it
                SharedUndoList.Clear();
            }
            break;
        case EV_PIN_TYPE:
            CreatePT ( obj_name );        // create it
            break;
        case EV_PIN_GROUP:
            CreatePG ( obj_name );        // create it
            break;
        case EV_SERMAP:
            if (CreateSerMap( obj_name, lb, newName)) {
                if (strcmp(obj_name, newName.getString()) != 0)
                {
                    EV_String msg;
                    msg.sprintf("Serialization map %s has been renamed to %s", text, newName.getString());
                    UpdateStatus(msg.getString());
                }
                SharedUndoList.Clear();
            }
            break;
        default:
            // show error because this isn't already handled by the ErrorTool
            EV_MessageBox(box, EV_MB_ERROR, EV_MB_OK_STYLE, "Error",
                          "Illegal object type selection.", NULL, NULL);
            if ( obj_name ) {
                XtFree(obj_name);
            }
            return;
    }

    if ( obj_name ) {
        XtFree(obj_name);
    }
    XtUnmanageChild(box);
}

// -------------------- END Create an Object ----------------------------------------------//


// ----------------------- Begin Open an existing Object  ------------------------------------//
// The following functions support the selection of an object or the text entry of a name to
// open an existing object
// -------------------------------------------------------------------------------------------//
/*
 * FUNCTION:    createObject
 * PURPOSE:     This is a helper function to the OK callback for a Create an
 *              object when using the dialog Open dialog.
 *
 *              This function is also called in response to the toolbar create on open
 */
Boolean createObject( char * string, ev_type which_evtype  )
{
    Boolean    bOpened = FALSE;

    if ( (string != NULL) && (string[0]) ) {

        // create the object
        switch ( which_evtype ) {

            case EV_LOADBOARD: // MSD Set
                CreateAB ( string );
                bOpened = TRUE;
                break;
            default:
                break;
        }
        XtFree(string);
    } else {
        // if the text is empty, then report the error and return without
        // closing the dialog.
        // show error because this isn't already handled by the ErrorTool
        EV_MessageBox( mainWindow, EV_MB_ERROR, EV_MB_OK_STYLE, "Error",
                       "Objects of this type must be named.", NULL, NULL);
    }
    return  bOpened;
}

/*
 * FUNCTION:    openCreateOK
 * PURPOSE:     This is the OK callback for a Create an object when using the dialog
 *              Open dialog.
 *
 *              This function is also responsible for unmanaging the Open dialog if it has been called
 */
void openCreateOK( Widget, XtPointer, XtPointer  )
{
    ev_type         which_evtype    = EV_LOADBOARD; // EV_NOTHING;
    Widget text = XmSelectionBoxGetChild ( openSelectionBox, XmDIALOG_TEXT );
    char * string = XmTextGetString( text );

    // get the object type from the window and determine what type of object we are to open
    // we can only create adapters now in 77807
    //XtVaGetValues(openSelectionBox, XmNuserData, &which_evtype, NULL );

    if ( createObject(string, which_evtype) ) {
        // close the window
        XtUnmanageChild(openSelectionBox);
    }
}

/*
 * FUNCTION:    CreateObjectOK
 * PURPOSE:     This is the OK callback for a Create an object
 */
void CreateObjectOK( Widget, XtPointer, XtPointer  )
{
    ev_type         which_evtype    = EV_LOADBOARD; // EV_NOTHING;
    char * string = XmTextGetString( ActiveObject );

    createObject(string, which_evtype);
}

/*
 * FUNCTION:    OpenObject
 * PURPOSE:     helper function to open an object of this type.
 *
 *              This call is made by the toolbar as well as by the
 *              open dialog and client message
 */
Boolean OpenObject(char * string, ev_type type, XtCallbackProc openCallback)
{
    Boolean bOpened = FALSE;

    if ( (string != NULL) && (string[0]) ) {
        bOpened = TRUE;

        switch ( type ) {

            case EV_LOADBOARD:
                if ( !SetABContext ( string ) ) {
                    const char * adornment = " does not exist. Do you want to create it? ";
                    char * message = new char[ strlen(string) + strlen(adornment) + 128 ];
                    if ( message ) {
                        sprintf( message, "\"%s\"%s", string, adornment );
                    }
                    // it doesn't exist, so ask if the user wants to create it?
                    EV_MessageBox( mainWindow, EV_MB_WARNING,
                                   EV_MB_YES_NO_STYLE, "Warning",
                                   message, openCallback,    // send to the ok and yes buttons
                                   NoOpCancel_cb ); // send to the cancel and yes button

                        delete [] message;
                    bOpened = FALSE;  // we let the message box callbacks unmanage us!
                }
                break;
            default:
                // show error because this isn't already handled by the ErrorTool
                EV_MessageBox( mainWindow, EV_MB_ERROR, EV_MB_OK_STYLE, "Error",
                               "Unrecognized enVision type.", NULL, NULL);
                bOpened = FALSE;// let the user decide how they want to proceed
                break;
        }
    } else {
        // if the text is empty, then report the error and return without
        // closing the dialog.
        // show error because this isn't already handled by the ErrorTool
        EV_MessageBox( mainWindow, EV_MB_ERROR, EV_MB_OK_STYLE, "Error",
                       "Objects of this type must be named.", NULL, NULL);
        // let the user decide how they want to proceed
    }
    return bOpened;
}
/*
 * FUNCTION:    openOkOpenCallback
 * PURPOSE:     Callback for the open object dialog
 *
 *              The ev_type is passed in the dialog's userdata. The selection is passed
 *              in the acs->value
 */
void openOkOpenCallback( Widget , XtPointer , XtPointer )
{
    ev_type     type    = EV_LOADBOARD; //EV_NOTHING;

    Widget text = XmSelectionBoxGetChild ( openSelectionBox, XmDIALOG_TEXT );
    char * string = XmTextGetString( text );

    // we can only create adapters now in 77807
    // XtVaGetValues(openSelectionBox, XmNuserData, &type, NULL );

    if ( OpenObject(string, type, openCreateOK) ) {
        XtUnmanageChild( openSelectionBox );
    }
    if ( string ) {
        XtFree( string );
        string = NULL;
    }

}
/*
 * FUNCTION:    NoOpCancel_cb
 * PURPOSE:     Simple generic cancel call back. All it does is unmanage
 *              the widget
 */
void NoOpCancel_cb( Widget w, XtPointer, XtPointer )
{
    XtUnmanageChild(w);
}

/*
 * FUNCTION:    Open_cb
 * PURPOSE:     Creates the open dialog by customizing the strings to the type
 *              of object to be created.
 */
void Open_cb( Widget, XtPointer, XtPointer)
{
    XmString label  = NULL;
    XmString list   = NULL;

    // determine the envision type to configure the open dialog
    ev_type type = EV_LOADBOARD;

    // create the appropriate string set.
    switch ( type ) {

        case EV_LOADBOARD:
	  label = XmStringCreate((char*)"Adapterboard Selection:", XmSTRING_DEFAULT_CHARSET);
            list = XmStringCreate((char*)"Adapterboards:", XmSTRING_DEFAULT_CHARSET);
            break;
        case EV_PIN_TYPE:
            label = XmStringCreate((char*)"PinType Selection:", XmSTRING_DEFAULT_CHARSET);
            list = XmStringCreate((char*)"Pintypes:", XmSTRING_DEFAULT_CHARSET);
            break;
        case EV_PIN_GROUP:
            label = XmStringCreate((char*)"PinGroup Selection:", XmSTRING_DEFAULT_CHARSET);
            list = XmStringCreate((char*)"PinGroups:", XmSTRING_DEFAULT_CHARSET);
            break;
        default:
            // Well, we don't know what we are, so go to the OpenUnknownObject dialog
            return;
    }

    // unmanage our unwanted buttons and attach our callbacks
    if ( !XtIsRealized(openSelectionBox) ) {
        XtUnmanageChild(XmSelectionBoxGetChild(openSelectionBox, XmDIALOG_HELP_BUTTON));
        XtUnmanageChild(XmSelectionBoxGetChild(openSelectionBox, XmDIALOG_APPLY_BUTTON));
        XtAddCallback(openSelectionBox, XmNokCallback, openOkOpenCallback,
                      (XtPointer)0);
        XtAddCallback(openSelectionBox, XmNcancelCallback, NoOpCancel_cb,
                      (XtPointer)0);
    }

    // Since we dynamically set up the Selection List Name and the Selection Text,
    // we need to set those up based upon the string set we created above.
    Widget selectionLabel = XmSelectionBoxGetChild(openSelectionBox,
                                                   XmDIALOG_SELECTION_LABEL);

    XtVaSetValues(openSelectionBox, XmNlistLabelString, list,
                  XmNuserData, type, NULL );
    XtVaSetValues(selectionLabel, XmNlabelString, label, NULL );

    // since we have our own dialog already defined, all this does is provide the
    // mapping for the selection. Everything else is ignored.
    openSelectionBox =  enVision_object_list ( openSelectionBox, mainWindow, type,
                                               (XtCallbackProc)NULL, "" );

    // just cause the first item to be selected.
    Widget list_widget = XmSelectionBoxGetChild ( openSelectionBox,
                                                  XmDIALOG_LIST );
    XmListSelectPos(list_widget, 1, True);

    if ( label ) {
        XmStringFree(label);
    }
}
// ---------------------------- END Open an existing Object ---------------------------------------//

// --------------------------------------- Begin Rename Object  --------------------------------------//
// The following functions support the renaming of the currently selected active root object.
// ---------------------------------------------------------------------------------------------------//


/*
 * FUNCTION:    RenameOK_cb
 * PURPOSE:     Performs the renaming and reloading of the object
 */
void RenameOK_cb( Widget, XtPointer , XtPointer )
{
    char * newName = NULL;
    char * message = NULL;
    XmString text = NULL;
    datablob *parent_db = NULL;
    graybox *wrapper = NULL;
    Loadboard *lb = NULL;
    graybox_type gbt_type = current_obj.GetType();

    SharedMemory::lock shmLock;

    // we must have a currently active object and it
    // must be selected
    set_watch_cursor (XtWindow ( mainWindow ), "Busy...");
    if ( gbt_type != gbt_none ) {

        // get the string from the dialog box
        BaseSymbol *obj = (BaseSymbol *)current_obj.GetObjectPointer();
        if ( obj == NULL ) {
            UpdateStatus( "No Object to be named." );
            return;
        }

        XtVaGetValues ( renameBox, XmNtextString, &text, NULL );
        if ( (text) && (!XmStringEmpty(text)) ) {
            XmStringGetLtoR( text, XmSTRING_DEFAULT_CHARSET, &newName );

            if ( newName != NULL ) {
                message = new char[strlen( obj->GetName()) + strlen(newName) + 50];
                if ( message ) {
                    sprintf(message, "\"%s\" renamed to \"%s\".", current_obj.get_namm(), newName);
                }
                if (gbt_type >= gbt_sermap && gbt_type <= gbt_pin_sermap) {
                    lb = (Loadboard *)(EV_CURTP->GetActiveLoadboard());
                    if (lb) {
                        UTL_SerMap *sm = lb->GetSerMap(current_obj.get_namm());
                        sm->SetName(newName);
                        parent_db = new datablob( sm->GetName(), EV_SERMAP, sm );
                        wrapper = new graybox( gbt_type, parent_db );
                    } else return;
                } else {
                    obj->Rename( newName );
                    parent_db = new datablob( obj->GetName(), obj->GetType(), obj );
                    wrapper = new graybox( gbt_type, parent_db );
                }
                int resync_explorer = True;

                switch ( gbt_type ) {
                    case gbt_pingroup:
                        PingroupsFrame->ExamineObject( wrapper );
                        PingroupsFrame->RedrawAll();
                        resync_explorer = False;
                        break;
                    case gbt_pintype:
                        PintypesFrame->ExamineObject( wrapper );
                        HighPowerFrame->RedrawAll();
                        HighPowerEditorFrame->RedrawAll();
                        ParameterFrame->RedrawAll();
                        resync_explorer = False;
                        break;
                    case gbt_setup:
                        SetupsFrame->ExamineObject( NULL );
                        SetupsFrame->RedrawAll();
                        resync_explorer = False;
                        break;
                    case gbt_adapter:
                    case gbt_calibration:
                    case gbt_instanceMap:
                    case gbt_testprog:
                        CurrentEd->ExamineObject( wrapper );
                        CurrentEd->RedrawAll();
                        resync_explorer = True;
                        break;
                    case gbt_site_sermap:
                    case gbt_pin_sermap:
                        CurrentEd->ExamineObject( wrapper );
                        resync_explorer = True;
                        break;
                    case gbt_sermap:
                        CurrentEd->ExamineObject( NULL );
                        resync_explorer = True;
                        break;
                   /* case gbt_sermap:
                        CurrentEd->ExamineObject( NULL );
                        resync_explorer = True;
                        break;
                    case gbt_pin_sermap:
                    case gbt_site_sermap:
                        CurrentEd->ExamineObject( wrapper );
                        Explorer->SetBrowserToChild( newName, lb->GetName() );
                        resync_explorer = False;
                        break;
                        */
                }
                delete wrapper;
                if ( resync_explorer ) {
                    Explorer->ResyncObject( newName );
                }
                if ( message ) {
                    UpdateStatus( message );
                    delete [] message;
                }
                SharedUndoList.Clear();
            }
            XmStringFree( text );
            delete newName;
        } else {
            EV_MessageBox( mainWindow, EV_MB_ERROR, EV_MB_OK_STYLE, "Error",
                           "Objects of this type must be named.", NULL, NULL);
            if ( text ) {
                XmStringFree(text);
            }
            return;
        }
    } else {
        EV_MessageBox( mainWindow, EV_MB_ERROR, EV_MB_OK_STYLE, "Error",
                       "No object is currently selected.", NULL, NULL);
        return;
    }
    XtUnmanageChild(renameBox);
    reset_tool_cursor(XtWindow ( mainWindow )," " );
}


/*
 * FUNCTION:    Rename_cb
 * PURPOSE:     manages the renaming of the root object
 */
void Rename_cb(Widget, XtPointer, XtPointer /*call_data*/)
{
    char *  info = NULL;
    XmString objectName = NULL;
    ev_type type = EV_NOTHING;
    const char *name = NULL;

    // this is where we should determine the current object type.
    if ( !XtIsRealized(renameBox) ) {
        XtUnmanageChild(XmSelectionBoxGetChild(renameBox, XmDIALOG_HELP_BUTTON));
        XtUnmanageChild(XmSelectionBoxGetChild(renameBox, XmDIALOG_APPLY_BUTTON));
    }

    // we need to change the name of the object type and we need to change
    // the default string to the object's current name.
    SharedMemory::lock shmLock;

    if ( current_obj.GetType() != gbt_none ) {

        BaseSymbol *obj = (BaseSymbol *)current_obj.GetObjectPointer();
        if ( obj == NULL ) {
            UpdateStatus( "No Object to be named." );
            return;
        }
        if ( current_obj.GetType() >= gbt_sermap && current_obj.GetType() <= gbt_pin_sermap) {
            type = EV_SERMAP;
            name = current_obj.get_namm();
        } else {
            type = obj->GetType();
            name = obj->GetName();
        }
        // determine the type of object and update the text and selection label
        // accordingly
        switch ( type ) {
            case EV_LOADBOARD:
            case EV_PIN_GROUP:
            case EV_PIN_TYPE:
            case EV_CONNECTION_SETUP:
            case EV_SERMAP:
                objectName = XmStringCreate( (char *)name, XmSTRING_DEFAULT_CHARSET);
                info = new char[strlen(name) + 150];
                if ( info ) {
                    sprintf(info, "Renaming \"%s\" cannot be undone.", name);
                    XtVaSetValues(renameBox, XmNtextString, objectName, NULL );
                    XmTextSetString(renameText, info);
                    SetBackground(renameBox, renameText);
                    delete [] info;
                }
                XtManageChild(renameBox);
                XmStringFree(objectName);

                break;
            default:
                EV_MessageBox( mainWindow, EV_MB_ERROR, EV_MB_OK_STYLE, "Error",
                               "Invalid or illegal object type was detected.", NULL, NULL);

                break;
        }
    } else {
        EV_MessageBox( mainWindow, EV_MB_ERROR, EV_MB_OK_STYLE, "Error",
                       "No object is currently selected.", NULL, NULL);
    }
}
// -------------------------------- END Rename active root object ------------------------------------//


/*
 * FUNCTION:    ChangeSerMapTypeOK_cb
 * PURPOSE:     Performs changing serialization map type and reloading of the object
 */
void ChangeSerMapTypeOK_cb( Widget, XtPointer , XtPointer )
{
    datablob *parent_db = NULL;
    graybox *wrapper = NULL;
    Loadboard *lb = NULL;
    graybox_type gbt_type = current_obj.GetType();

    SharedMemory::lock shmLock;

    // we must have a currently active object and it
    // must be selected
    set_watch_cursor (XtWindow ( mainWindow ), "Busy...");
    char message[1024];
    sprintf(message, "Changing serialziation map from \"%s\" to \"%s\".",
            (gbt_type == gbt_pin_sermap) ? "PINS_AND_SITES" : "SITES_ONLY",
            (gbt_type == gbt_pin_sermap) ? "SITES_ONLY" : "PINS_AND_SITES");

    if (gbt_type == gbt_pin_sermap)
        gbt_type = gbt_site_sermap;
    else
        gbt_type = gbt_pin_sermap;
    lb = (Loadboard *)(EV_CURTP->GetActiveLoadboard());
    if (lb) {
        UTL_SerMap *sm = lb->GetSerMap(current_obj.get_namm());
        if (sm) {
            sm->SetType((gbt_type == gbt_site_sermap) ? UTL_SerMap::SITES_ONLY : UTL_SerMap::PINS_AND_SITES);
            parent_db = new datablob( sm->GetName(), EV_SERMAP, sm );
            wrapper = new graybox( gbt_type, parent_db );
            CurrentEd->ExamineObject( NULL );
            Explorer->ResyncObject(current_obj.get_namm());
            UpdateStatus( message );
            SharedUndoList.Clear();
        }
    }
    reset_tool_cursor(XtWindow ( mainWindow )," " );
}


// ---------------------------------------- Begin Clone Object  --------------------------------------//
// The following functions support the cloning of the currently selected active root object.
// ---------------------------------------------------------------------------------------------------//

void CloneOK_cb( Widget, XtPointer , XtPointer )
{
    char * newName = NULL;
    char * message = NULL;
    XmString text = NULL;
    ev_type type = EV_NOTHING;
    graybox_type gbt_type = current_obj.GetType();

    SharedMemory::lock shmLock;

    // we must have a currently active object and it
    // must be selected
    set_watch_cursor (XtWindow ( mainWindow ), "Busy...");

    if ( gbt_type != gbt_none ) {

        BaseSymbol *obj = (BaseSymbol *)current_obj.GetObjectPointer();
        if ( obj == NULL || obj->GetName() == NULL) { // 87356 05-27-2004 MEM
	  AlertStatus ("No Object to be Cloned.");
	  reset_tool_cursor(XtWindow ( mainWindow ),"" );
	  return;
        }
        // get the string from the dialog box
        XtVaGetValues ( cloneBox, XmNtextString, &text, NULL );
        if ( (text) && (!XmStringEmpty(text)) ) {
            XmStringGetLtoR( text, XmSTRING_DEFAULT_CHARSET, &newName );

            if ( newName != NULL ) {

                // 87356 05-27-2004 MEM
                message = new char[strlen(obj->GetName()) + strlen(newName) + 100];

                // check whether this is an accptable new name. It turns out that
                // there is a bug in Loadboard that will cause data corruption if
                // we destruct a cloned Loadboard that has not been named properly.
                boolean it_exists_already = TR_SymbolExists ( newName );
                if (!EV_CheckNameSyntax( newName) || it_exists_already)
                {
                    // formulate an appropriate status message and pop-up
                    if (it_exists_already) {
                        sprintf(message, "\"%s\" already exists.",  newName);
                    }
                    else {
                        sprintf(message, "Failed to clone \"%s\" as \"%s\".",
                                          obj->GetName(), newName);
                    }
                    // return to a pointer cursor and output the message to
                    // the status text field.
                    reset_tool_cursor(XtWindow ( mainWindow ), message );

                    // pop-up the message if appropriate
                    if (it_exists_already) {
                        // we don't do it for both messages because CheckNameSyntax
                        // throws up the error tool for us.
                        EV_MessageBox( mainWindow, EV_MB_ERROR, EV_MB_OK_STYLE, "Error",
                                       message, NULL, NULL);
                    }

                    // clean up our locally allocated memory
                        delete [] message;
                        message = NULL;
                    XmStringFree(text);
                    XtFree( newName );
                    return; // return to sender.
                }
                else {
                    sprintf(message, "\"%s\" cloned as \"%s\".", obj->GetName(), newName);

                    // figure out what you are making!
                    BaseSymbol * new_obj = NULL;
                    type = obj->GetType();
                    switch ( type ) {
                        case EV_LOADBOARD:
                            {
                                EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
                                EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
                                XFlush(gcm->get_display());            // now flush that message out quickly

                                Loadboard *abx = ( Loadboard*)obj;

                                new_obj = (BaseSymbol *) new(BASE_SHMINFO) Loadboard (*abx);
                                EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
                                EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                                                   // Note that we're sort of hacking this but, we want the flow tool
                                                                                   // to reread the subflow when this message is recieved
                                XFlush(gcm->get_display());            // now flush that message out quickly

                            }
                            break;
                        case EV_PIN_GROUP:
                            {
                              EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
                              EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
                              XFlush(gcm->get_display());            // now flush that message out quickly

                                EVO_PinGroup *pgx = ( EVO_PinGroup *)obj;
                                new_obj = (BaseSymbol *) new(BASE_SHMINFO)EVO_PinGroup (*pgx);
                                EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
                                EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                                                   // Note that we're sort of hacking this but, we want the flow tool
                                                                                   // to reread the subflow when this message is recieved
                                XFlush(gcm->get_display());            // now flush that message out quickly
                            }
                            break;
                        case EV_PIN_TYPE:
                            {
                              EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
                              EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
                              XFlush(gcm->get_display());            // now flush that message out quickly

                                EVO_PinType *ptx = ( EVO_PinType*)obj;
                                new_obj = (BaseSymbol *) new(BASE_SHMINFO) EVO_PinType (*ptx);
                                EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
                                EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                                                   // Note that we're sort of hacking this but, we want the flow tool
                                                                                   // to reread the subflow when this message is recieved
                                XFlush(gcm->get_display());            // now flush that message out quickly
                            }
                            break;
                        case EV_CONNECTION_SETUP:
                            {
                                EVO_SetupConnection *setup = ( EVO_SetupConnection*)obj;
                                new_obj = (BaseSymbol *) new(BASE_SHMINFO) EVO_SetupConnection (*setup);
                            }
                        case EV_SERMAP:
                            {
                                UTL_SerMap *sm = (UTL_SerMap *)obj;
                                //new_obj = (BaseSymbol *) new(BASE_SHMINFO) UTL_SerMap(*obj);
                            }
                        default:
                            break;
                    }
                    if ( new_obj ) {
                      if (new_obj->Rename( newName ))// 86924 05-19-2004 MEM
                        {
                           datablob *parent_db = new datablob( new_obj->GetName(), new_obj->GetType(), new_obj );
                            graybox *wrapper = new graybox( gbt_type, parent_db );
                            int resync_explorer = True;

                            switch ( gbt_type ) {
                                case gbt_pingroup:
                                    PingroupsFrame->ExamineObject( NULL );
                                    PingroupsFrame->RedrawAll();
                                    resync_explorer = False;
                                    break;
                                case gbt_pintype:
                                    PintypesFrame->ExamineObject( NULL );
                                    HighPowerFrame->RedrawAll();
                                    HighPowerEditorFrame->RedrawAll();
                                    ParameterFrame->RedrawAll();
                                    resync_explorer = False;
                                    break;
                                case gbt_setup:
                                    SetupsFrame->ExamineObject( NULL );
                                    SetupsFrame->RedrawAll();
                                    resync_explorer = False;
                                    break;
                                case gbt_adapter:
                                case gbt_calibration:
                                case gbt_instanceMap:
                                case gbt_testprog:
                                    CurrentEd->ExamineObject( wrapper );
                                    CurrentEd->RedrawAll();
                                    resync_explorer = True;
                                    break;
                            }
                            if (wrapper) {
                                delete wrapper;
                            }
                            if ( resync_explorer ) {
                                Explorer->ResyncObject( newName );
                            }
                        }
                        else {
                            // 86924 05-19-2004 MEM
                            // why did we fail? Does this name already exist?
                            if (TR_SymbolExists ( newName ))  {

                                if (message) {
                                    sprintf(message, "Clone operation failed. \"%s\" already exists.",
                                            newName);
                                }
                            }
                            else if (message) {

                                sprintf(message, "Failed to clone \"%s\" as \"%s\".",
                                        obj->GetName(), newName);
                            }
                            // 87356 05-27-2004 MEM Although we will probably no longer get here,
                            // since we check before making the object.
                            if ( new_obj->AmIRegistered() )
                                new_obj->UnRegister (); // unregister object

                            EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
                            EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
                            XFlush(gcm->get_display());            // now flush that message out quickly

                            new_obj->Destruct();
                            new_obj=NULL;

                            EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
                            EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                                               // Note that we're sort of hacking this but, we want the flow tool
                                                                               // to reread the subflow when this message is recieved
                            XFlush(gcm->get_display());            // now flush that message out quickly

                        }
                    }
                }
                if ( message ) {
                    UpdateStatus(message);
                    delete [] message;
                }
            }
            XmStringFree(text);
            XtFree( newName );
            SharedUndoList.Clear();     // kills undo
        } else {
            reset_tool_cursor(XtWindow ( mainWindow )," " );

            EV_MessageBox( mainWindow, EV_MB_ERROR, EV_MB_OK_STYLE, "Error",
                           "Objects of this type must be named.", NULL, NULL);
            if ( text ) {
                XmStringFree(text);
            }
            return;
        }
    } else {
        reset_tool_cursor(XtWindow ( mainWindow )," " );

        EV_MessageBox( mainWindow, EV_MB_ERROR, EV_MB_OK_STYLE, "Error",
                       "No object is currently selected.", NULL, NULL);
        return;
    }
    XtUnmanageChild(cloneBox);
    reset_tool_cursor(XtWindow ( mainWindow )," " );
}
/*
 * FUNCTION:    Clone_cb
 * PURPOSE:     determines which object is currently selected and displays the appropriate
 *              data based up that object type
 */
void Clone_cb( Widget, XtPointer, XtPointer )
{
    char *  info = NULL;
    char *  newName = NULL;
    XmString objectName = NULL;
    ev_type type = EV_NOTHING;

    // this is where we should determine the current object type.
    if ( !XtIsRealized(cloneBox) ) {
        XtUnmanageChild(XmSelectionBoxGetChild(cloneBox, XmDIALOG_HELP_BUTTON));
        XtUnmanageChild(XmSelectionBoxGetChild(cloneBox, XmDIALOG_APPLY_BUTTON));
    }

    // we need to change the name of the object type and we need to change
    // the default string to the object's current name.
    SharedMemory::lock shmLock;

    if ( current_obj.GetType() != gbt_none ) {

        BaseSymbol *obj = (BaseSymbol *)current_obj.GetObjectPointer();
        if ( obj == NULL ) {
            UpdateStatus( "No Object to be Cloned." );
            return;
        }

        type = obj->GetType();

        // determine the type of object and update the text and selection label
        // accordingly
        switch ( type ) {
            case EV_LOADBOARD:
            case EV_PIN_GROUP:
            case EV_PIN_TYPE:
            case EV_CONNECTION_SETUP:
            case EV_SERMAP:
                newName = getUniqueName(type);
                info = new char[strlen(newName) + 150];

                objectName = XmStringCreate(newName, XmSTRING_DEFAULT_CHARSET);
                if ( info ) {
                    sprintf(info, "Cloning \"%s\" cannot be undone.", obj->GetName());
                    XtVaSetValues(cloneBox, XmNtextString, objectName, NULL );
                    XmTextSetString(cloneText, info);
                    SetBackground(cloneBox, cloneText);
                    delete [] info;
                }
                XtManageChild(cloneBox);
                XmStringFree(objectName);
                delete [] newName;
                break;
            default:
                EV_MessageBox( mainWindow, EV_MB_ERROR, EV_MB_OK_STYLE, "Error",
                               "Invalid or illegal object type was detected.", NULL, NULL);

                break;
        }
    } else {
        EV_MessageBox( mainWindow, EV_MB_ERROR, EV_MB_OK_STYLE, "Error",
                       "No object is currently selected.", NULL, NULL);
    }
}
// ------------------------------------ END Clone Active Root Object ------------------------------------//
void
exit_callback( Widget, XtPointer, XtPointer  )
{
    TR_DEBUG0 ( DEVICE_TOOL, BIT_3, 0, "destroy_tool()");
    if ( ab_holder )
      ab_holder->close_tool_request(); // bring up the box for the 1st exit request
    else // something is wrong, just exit
      dt_cleanup();
}


void delete_anon_object() // val_SUSTAINING_79759
{
  TR_DEBUG0 ( DEVICE_TOOL, BIT_3, 0, "delete_anon_object()");
  SharedMemory::lock shmLock;
  BaseSymbol *cur_obj = (BaseSymbol*)ab_holder->get_object();
  if ( cur_obj && cur_obj->GetName() == NULL )
    {
      if ( cur_obj->AmIRegistered() )
          cur_obj->UnRegister (); // unregister object
      ab_holder->clear_object_reference(); // 8-5-94 VG

      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
      XFlush(gcm->get_display());            // now flush that message out quickly

      cur_obj->Destruct();
      cur_obj = NULL;

      EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                         // Note that we're sort of hacking this but, we want the flow tool
                                                         // to reread the subflow when this message is recieved
      XFlush(gcm->get_display());            // now flush that message out quickly

    }
}


/*
 * FUNCTION:    toolbar_callback
 * PURPOSE:     Handles the various menu-to-toolbar communication. It
 *              is especially useful when menus are used to hide or change
 *              the toolbar offerings.
 */
void toolbar_callback( Widget widget, XtPointer client_data, XtPointer )
{
    int set = 0;
    std::intptr_t caller = reinterpret_cast<std::intptr_t>(client_data);

    switch ( caller ) {
        case 0:
            XtVaGetValues ( widget, XmNset, &set, NULL );
            if ( set ) {
                Toolbarx->max_toolbar (TB_STANDARD);
            } else {
                Toolbarx->hide_toolbar (TB_STANDARD);
            }
            break;
        case 1:
            XtVaGetValues ( widget, XmNset, &set, NULL );
            if ( set ) {
                Toolbarx->max_toolbar (TB_PACKAGE_TOOL);
            } else {
                Toolbarx->hide_toolbar (TB_PACKAGE_TOOL);
            }
            break;
        case 2:
            // show or hide the command line
            XtVaGetValues ( formulaBarButton, XmNset, &set, NULL );
            if ( CurrentEd == PintypesFrame ) {
                return; // don't do it! it's not worth the hassel
            }
            if ( set ) {
                CurrentEd->ShowFormulaBar();
            } else {
                CurrentEd->HideFormulaBar();
            }
            break;
        case 3:
            // show or hide the status bar
	  XtVaGetValues ( statusBarButton, XmNset, &set, NULL );
	  if ( set ) {
	    XtManageChild( idashboard->GetWidget(EMV_D_CONTAINER) );
	  } else {
	    XtUnmanageChild( idashboard->GetWidget(EMV_D_CONTAINER) );
	  }
	  break;
        case 4:
            // minimize or maximize the spreadsheet
            XtVaGetValues ( widget, XmNset, &set, NULL );
            if ( set ) {
                ZoomOut(widget, 0, NULL);
            } else {
                ZoomIn(widget, 0, NULL);
            }
            break;
        default:
            break;

    }

}


// ------------------------ Begin File Menu Callback functions ----------------------------------//
// The following functions support the file menu availability
// ----------------------------------------------------------------------------------------------//

/*
 * FUNCTION:    FileMenuSetup
 * PURPOSE:     Dynamically configures the file menu based upon the currently selected object
 */
void FileMenuSetup( Widget , XtPointer , XtPointer )
{
    // It is ok to close or print even if the currently selected object is not
    // the root.

    switch ( current_obj.GetType() ) {
        case gbt_pin :
        case gbt_pingroup :
        case gbt_bus :
        case gbt_pintype :
        case gbt_calibration :
        case gbt_instanceMap :
        case gbt_setup :
        case gbt_graphics :
        case gbt_adapter :
            if ( fileCloseButton ) SetSensitive(fileCloseButton, FALSE);
            if ( filePrintButton ) SetSensitive(filePrintButton, TRUE);
            if ( fileRenameButton ) SetSensitive(fileRenameButton, TRUE);
            if ( fileCloneButton ) SetSensitive(fileCloneButton, TRUE);
            if ( fileDeleteButton ) SetSensitive(fileDeleteButton, TRUE);
            break;
        case gbt_testprog :
        case gbt_graybox :
        case gbt_none :
        case gbt_loadpin :
        case gbt_loadpin_conn :
        default:
            if ( fileCloseButton ) SetSensitive(fileCloseButton, FALSE);
            if ( filePrintButton ) SetSensitive(filePrintButton, FALSE);
            if ( fileRenameButton ) SetSensitive(fileRenameButton, FALSE);
            if ( fileCloneButton ) SetSensitive(fileCloneButton, FALSE);
            if ( fileDeleteButton ) SetSensitive(fileDeleteButton, FALSE);
            break;
    }
}
// ------------------------------------ END File Menu Callback ------------------------------------//

// -------------------------- Begin Edit Menu Callback functions ----------------------------------//
// The following functions support the edit menu availability
// ------------------------------------------------------------------------------------------------//

/*
 * FUNCTION:    EditMenuSetup
 * PURPOSE:     Dynamically configures the edit menu based upon the currently
 *              selected object
 */
void EditMenuSetup( Widget , XtPointer , XtPointer )
{
    switch ( current_obj.GetType() ) {
        case gbt_pin :
        case gbt_pingroup :
        case gbt_bus :
        case gbt_pintype :
        case gbt_setup :
        case gbt_calibration :
        case gbt_instanceMap :
        case gbt_adapter :
            //  if(editUndoButton) SetSensitive(editUndoButton, TRUE);
            //  if(reDoButton) SetSensitive(reDoButton, TRUE);
            {
                Boolean ccp = CurrentEd->CCPOk();
                if ( editCutButton ) SetSensitive( editCutButton, ccp );
                if ( editCopyButton ) SetSensitive( editCopyButton, ccp );
                if ( editPasteButton ) SetSensitive( editPasteButton, ccp );
                if ( editFindButton ) SetSensitive( editFindButton, TRUE );
                if ( editReplaceButton ) SetSensitive( editReplaceButton, FALSE );
                if ( editCommentsButton ) SetSensitive( editCommentsButton, TRUE );
            }
            break;
        case gbt_testprog :
        case gbt_graphics :
        case gbt_graybox :
        case gbt_none :
        case gbt_loadpin :
        case gbt_loadpin_conn :
        default:
            // if(editUndoButton) SetSensitive(editUndoButton, FALSE);
            // if(reDoButton) SetSensitive(reDoButton, FALSE);
            if ( editCutButton ) SetSensitive(editCutButton, FALSE);
            if ( editCopyButton ) SetSensitive(editCopyButton, FALSE);
            if ( editPasteButton ) SetSensitive(editPasteButton, FALSE);
            if ( editFindButton ) SetSensitive(editFindButton, FALSE);
            if ( editReplaceButton ) SetSensitive(editReplaceButton, FALSE);
            if ( editCommentsButton ) SetSensitive(editCommentsButton, FALSE);
            break;
    }
    // always available preferencesButton;
    // always available objectManagerButton;
}

// ------------------------------------ END Edit Menu Callback ------------------------------------//

// -------------------------- Begin View Menu Callback functions ----------------------------------//
// The following functions support the view menu availability
// ------------------------------------------------------------------------------------------------//

/*
 * FUNCTION:    ViewMenuSetup
 * PURPOSE:     Dynamically configures the view menu based upon the currently
 *              selected object
 */
void ViewMenuSetup( Widget , XtPointer , XtPointer )
{
    int value = -1;

    if ( current_obj.GetType() == gbt_none ) {
        if ( formulaBarButton ) SetSensitive(formulaBarButton, False);
        if ( valueButton ) SetSensitive(valueButton, False);
        if ( exprDisplayButton ) SetSensitive(exprDisplayButton, False);
        if ( multiValueButton ) SetSensitive(multiValueButton, False);
        if ( multiRangeButton ) SetSensitive(multiRangeButton, False);
    } else {
        if ( formulaBarButton ) SetSensitive(formulaBarButton, CurrentEd != PintypesFrame);
        if ( valueButton ) SetSensitive(valueButton, True);
        if ( exprDisplayButton ) SetSensitive(exprDisplayButton, True);
        if ( multiValueButton ) SetSensitive(multiValueButton, True);
        if ( multiRangeButton ) SetSensitive(multiRangeButton, True);
    }

    // siteButton always available
    // statusBarButton always available

    if ( ValueMenu == NULL ) {
        return;
    }
    value = EVM_get_option(ValueMenu);
    switch ( value ) {
        case 0:
            if ( valueButton ) SetToggle(valueButton, True);
            if ( exprDisplayButton ) SetToggle(exprDisplayButton, False);
            if ( multiValueButton ) SetToggle(multiValueButton, False);
            if ( multiRangeButton ) SetToggle(multiRangeButton, False);
            break;
        case 1:
            if ( valueButton ) SetToggle(valueButton, False);
            if ( exprDisplayButton ) SetToggle(exprDisplayButton, True);
            if ( multiValueButton ) SetToggle(multiValueButton, False);
            if ( multiRangeButton ) SetToggle(multiRangeButton, False);
            break;
        case 2:
            if ( valueButton ) SetToggle(valueButton, False);
            if ( exprDisplayButton ) SetToggle(exprDisplayButton, False);
            if ( multiValueButton ) SetToggle(multiValueButton, True);
            if ( multiRangeButton ) SetToggle(multiRangeButton, False);
            break;
        case 3:
            if ( valueButton ) SetToggle(valueButton, False);
            if ( exprDisplayButton ) SetToggle(exprDisplayButton, False);
            if ( multiValueButton ) SetToggle(multiValueButton, False);
            if ( multiRangeButton ) SetToggle(multiRangeButton, True);
            break;
    }
}

// ------------------------------------ END View Menu Callback ------------------------------------//



/*
 * FUNCTION:    SetupMenus
 * PURPOSE:     Dynamically configures the menus based upon the current state.
 *              This is necessary to allow/disallow the menu accelerators.
 */
void SetupMenus()
{
    FileMenuSetup(NULL,NULL,NULL);
    EditMenuSetup(NULL,NULL,NULL);
    ViewMenuSetup(NULL,NULL,NULL);
}
/*
 * FUNCTION:    DisplayMode_cb
 * PURPOSE:     This synchrnoizes the toolbar option menu and the
 *              View->Display mode menu. This function is activated when the
 *              Display-> Option menu in the toolbar is changed.
 */
void DisplayMode_cb( Widget w, XtPointer client_data, XtPointer )
{
    std::intptr_t entry_value = reinterpret_cast<std::intptr_t>(client_data);
    int value = 0;

    // if it's not View->Display then it is the tool bar
    if ( !((w == valueButton)
           || (w == exprDisplayButton)
           || (w == multiValueButton)
           || (w == multiRangeButton)) ) {

        entry_value = EVM_get_option( ValueMenu );
    }

    if ( entry_value == 0 ) value = (int) ev_ShowValue; // show value
    else if ( entry_value == 1 ) value = (int) ev_ShowExpr; // show expr
    else if ( entry_value == 2 ) value = (int) ev_ShowMultiValue; // show multivalue
    else if ( entry_value == 3 ) value = (int) ev_ShowMultiRange; // show multirange

    AdaptersFrame->SetExpressionDisplay(value);
    PingroupsFrame->SetExpressionDisplay(value);
    PintypesFrame->SetExpressionDisplay(value);
    HighPowerFrame->SetExpressionDisplay(value);
    HighPowerEditorFrame->SetExpressionDisplay(value);
    ParameterFrame->SetExpressionDisplay(value);
    CalibrationsFrame->SetExpressionDisplay(value);
    GraphicsFrame->SetExpressionDisplay(value);
    TocFrame->SetExpressionDisplay(value);
    SetupsFrame->SetExpressionDisplay(value);
    PinSiteSerMapFrame->SetExpressionDisplay(value);
    RefSerMapFrame->SetExpressionDisplay(value);
    PinSerMapFrame->SetExpressionDisplay(value);
    SiteSerMapFrame->SetExpressionDisplay(value);
    PinUserExprFrame->SetExpressionDisplay(value);
    SiteUserExprFrame->SetExpressionDisplay(value);

    CurrentEd->RedrawAll();

    if ( CurrentEd == PintypesFrame ) {
        HighPowerEditorFrame->RedrawAll();
        HighPowerFrame->RedrawAll();
        ParameterFrame->RedrawAll();
    }
    else if (CurrentEd == PinSiteSerMapFrame)
        RefSerMapFrame->RedrawAll();
    else if (CurrentEd == PinSerMapFrame)
        PinUserExprFrame->RedrawAll();
    else if (CurrentEd == SiteSerMapFrame)
        SiteUserExprFrame->RedrawAll();

    // if it was View->Display then we have to set the tool bar
    if ( (w == valueButton)
         || (w == exprDisplayButton)
         || (w == multiValueButton)
         || (w == multiRangeButton) ) {

        EVM_set_option( ValueMenu, entry_value );
    }
}

/*
 * FUNCTION:    CloseObject_cb
 * PURPOSE:     Close all objects if we have a currently selected object.
 */
void CloseObject_cb( Widget , XtPointer , XtPointer )
{
    // we only look to see if there is a current object. we don't
    // care if the object is selected.
    if ( current_obj.GetType() != gbt_none ) {
        SharedMemory::lock shmLock;
        BaseSymbol *obj = (BaseSymbol *)current_obj.GetObjectPointer();
        if ( obj == NULL ) {
            UpdateStatus( "No Object to Close." );
            return;
        }

        char * message = new char[strlen(obj->GetName()) + 50];
        if ( message ) {
            sprintf(message, "Closed \"%s\".", obj->GetName());
            UpdateStatus(message);
            delete [] message;
        }
        CloseAll();
        LoadObject(NULL);
    }
    Explorer->RedrawAll();
}

/****************************************************************************
 *    help_ontool() : this callback will pull up framemaker with the
 *                    ErrorTool help file.
 ***************************************************************************/


void
help_ontool()
{
    stgcore::Browser::OpenHelp("Programming_Tools", "section_PackageTool");
}

/****************************************************************************
 *    help_index() : this callback will pull up framemaker with the
 *                   Index help file.
 ***************************************************************************/

void
help_index()
{
    stgcore::Browser::OpenHelp();
}

void
help_version()
{

    Arg wargs[2];

#ifdef PURIFY_PURECOV
   if ( purecov_is_running() ) {
      purecov_save_data();
      char buf[1024];
      sprintf(buf, "%s/pure/purecov/pcv/%%v.%%p.%%n.pcv", getenv("dt"));
      purecov_set_filename( buf );
   }
#endif /* PURIFY_PURECOV */

    TR_DEBUG0( DEVICE_TOOL,BIT_2,0,"packagetool: Enter help_version()");

    char* szAboutText = GetVersionString(program_name);

    if(szAboutText)
    {
        if ( ! XtIsRealized(versionMessageBox) ) {
            XtUnmanageChild(XmMessageBoxGetChild(versionMessageBox, XmDIALOG_HELP_BUTTON));
            XtUnmanageChild(XmMessageBoxGetChild(versionMessageBox, XmDIALOG_CANCEL_BUTTON));
            XmString mess = XmStringCreateSimple ( szAboutText );
            XtSetArg ( wargs[0], XmNmessageString, mess );
            XtSetValues ( versionMessageBox, wargs, 1 );
            XmStringFree ( mess );
        }
        XtManageChild(versionMessageBox);
	UnisonRaiseDialog (XtDisplay (versionMessageBox), XtWindow (XtParent (versionMessageBox))); //140398 replace XMapRaised

        delete[] szAboutText;
    }

    TR_DEBUG0( DEVICE_TOOL,BIT_2,0,"packagetool: End help_version()");

}

void help_callback(Widget , XtPointer client, XtPointer call)
{
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client);
    /*SUPPRESS 594*/XmAnyCallbackStruct *acs=(XmAnyCallbackStruct*)call;

    TR_DEBUG0( DEVICE_TOOL,BIT_2,0,"packagetool: Enter help_callback()");

    switch ( number ) {
        case 0:  /* on tool */
            help_ontool();
            break;
        case 1:  /* index */
            help_index();
            break;
        case 2:  /* on version */
            help_version();
            break;
        default:
            break;
    }

    TR_DEBUG0( DEVICE_TOOL,BIT_2,0,"packagetool: End help_callback()");
}

void edit_copy( Widget, XtPointer, XtPointer )
{
    SpreadsheetInterface *sheet = NULL;
    int row = 0, col = 0, tr=0, tc=0;

    // first set up the selection area if the focused widget is
    // a spreadsheet. Note that if there is already a selection,
    // we leave it alone.
    Widget focused_w = XmGetFocusWidget ( mainWindow );
    if ( focused_w ) {
        if ( XtIsSubclass( focused_w, spreadsheetWidgetClass ) ) {

            // because some panes contain multiple spreadsheets, the current
            // editor may not be the current spread sheet.
            sheet = GetSheetInterface( focused_w );
            if ( sheet ) {
                if ( !sheet->SelectedCells( row, col, tr, tc ) ) {
                    sheet->EntryCell ( row, col );
                    sheet->SelectCells( row, col, row, col );
                }
            }
        }
    }
    // now do the copy
    evm_copy(mainWindow);
    if ( sheet ) {
        sheet->SelectedCells( row, col, tr, tc );
        Explorer->RedrawAll();
        CurrentEd->RedrawAll();
    }
}

void edit_cut( Widget, XtPointer, XtPointer )
{
    SpreadsheetInterface *sheet = NULL;
    int row = 0, col = 0, tr=0, tc=0;

    // first set up the selection area if the focused widget is
    // a spreadsheet. Note that if there is already a selection,
    // we leave it alone.
    Widget focused_w = XmGetFocusWidget ( mainWindow );
    if ( focused_w ) {
        if ( XtIsSubclass( focused_w, spreadsheetWidgetClass ) ) {

            // because some panes contain multiple spreadsheets, the current
            // editor may not be the current spread sheet.
            sheet = GetSheetInterface( focused_w );
            if ( sheet ) {
                if ( !sheet->SelectedCells( row, col, tr, tc ) ) {
                    sheet->EntryCell ( row, col );
                    sheet->SelectCells( row, col, row, col );
                }
            }
        }
    }
    // now do the cut
    evm_cut(mainWindow);
    if ( sheet != NULL ) {
        Explorer->RedrawAll();
        CurrentEd->RedrawAll();
    }
}

void edit_paste( Widget, XtPointer , XtPointer )
{
    SpreadsheetInterface *sheet = NULL;
    int row = 0, col = 0, tr=0, tc=0;

    // first set up the selection area if the focused widget is
    // a spreadsheet. Note that if there is already a selection,
    // we leave it alone.
    Widget focused_w = XmGetFocusWidget ( mainWindow );
    if ( focused_w ) {
        if ( XtIsSubclass( focused_w, spreadsheetWidgetClass ) ) {

            // because some panes contain multiple spreadsheets, the current
            // editor may not be the current spread sheet.
            sheet = GetSheetInterface( focused_w );
            if ( sheet ) {
                if ( !sheet->SelectedCells( row, col, tr, tc ) ) {
                    sheet->EntryCell ( row, col );
                    sheet->SelectCells( row, col, row, col );
                }
            }
        }
    }
    // now do the paste
    evm_paste(mainWindow);
    if ( sheet ) {
        sheet->SelectedCells( row, col, tr, tc );
        Explorer->RedrawAll();
        CurrentEd->RedrawAll();
    }
}



void edit_deep_cut(Widget , XtPointer , XtPointer )
{
    fprintf(stderr, "DEEPCUT");

    SheetEditor *sheet = NULL;
    int row = 0, col = 0, tr=0, tc=0;

    // first set up the selection area if the focused widget is
    // a spreadsheet. Note that if there is already a selection,
    // we leave it alone.
    Widget focused_w = XmGetFocusWidget ( mainWindow );
    if ( focused_w ) {
        if ( XtIsSubclass( focused_w, spreadsheetWidgetClass ) ) {

            // because some panes contain multiple spreadsheets, the current
            // editor may not be the current spread sheet.
            sheet = (SheetEditor *)GetSheetInterface( focused_w );
            if ( sheet ) {
                if ( !sheet->SelectedCells( row, col, tr, tc ) ) {
                    sheet->EntryCell ( row, col );
                    sheet->SelectCells( row, col, row, col );
                }
            }
        }
    }
    if (sheet == (SheetEditor *)PinSerMapFrame) {
        PinSerMapFrame->DeepCutToClipboard(row, tr);
        PinSerMapFrame->UpdateDisplay();// we may have a new structure
        PinSerMapFrame->FlushContents();// zap the cache and redraw
    }
}

void edit_deep_copy(Widget , XtPointer , XtPointer )
{
    fprintf(stderr, "DEEPCOPY");
    SheetEditor *sheet = NULL;
    int row = 0, col = 0, tr=0, tc=0;

    // first set up the selection area if the focused widget is
    // a spreadsheet. Note that if there is already a selection,
    // we leave it alone.
    Widget focused_w = XmGetFocusWidget ( mainWindow );
    if ( focused_w ) {
        if ( XtIsSubclass( focused_w, spreadsheetWidgetClass ) ) {

            // because some panes contain multiple spreadsheets, the current
            // editor may not be the current spread sheet.
            sheet = (SheetEditor *)GetSheetInterface( focused_w );
            if ( sheet ) {
                if ( !sheet->SelectedCells( row, col, tr, tc ) ) {
                    sheet->EntryCell ( row, col );
                    sheet->SelectCells( row, col, row, col );
                }
            }
        }
    }
    if (sheet == (SheetEditor *)PinSerMapFrame) {
        PinSerMapFrame->DeepCopyToClipboard(row, tr);
    }

}


void edit_deep_paste(Widget , XtPointer , XtPointer )
{
    fprintf(stderr, "DEEPPASTE");
    SheetEditor *sheet = NULL;
    int row = 0, col = 0, tr=0, tc=0;

    // first set up the selection area if the focused widget is
    // a spreadsheet. Note that if there is already a selection,
    // we leave it alone.
    Widget focused_w = XmGetFocusWidget ( mainWindow );
    if ( focused_w ) {
        if ( XtIsSubclass( focused_w, spreadsheetWidgetClass ) ) {

            // because some panes contain multiple spreadsheets, the current
            // editor may not be the current spread sheet.
            sheet = (SheetEditor *)GetSheetInterface( focused_w );
            if ( sheet ) {
                if ( !sheet->SelectedCells( row, col, tr, tc ) ) {
                    sheet->EntryCell ( row, col );
                    sheet->SelectCells( row, col, row, col );
                }
            }
        }
    }
    if (sheet == (SheetEditor *)PinSerMapFrame) {
        PinSerMapFrame->DeepPasteFromClipboard(row, tr);
        PinSerMapFrame->UpdateDisplay();// we may have a new structure
        PinSerMapFrame->FlushContents();// zap the cache and redraw
    }

}

void Print_cb( Widget, XtPointer, XtPointer )
{
    enVision_print_utility(mainWindow, XtWindow(mainWindow), program_name);
}


/*
 * FUNCTION:    ZoomOut
 * PURPOSE:     Brings the current editor's spreadsheet to min.
 */
void ZoomOut( Widget, XtPointer, XtPointer )
{
    CurrentEd->ZoomOut();
}
/*
 * FUNCTION:    ZoomIn
 * PURPOSE:     Brings the current editor's spreadsheet to max.
 */
void ZoomIn( Widget, XtPointer, XtPointer )
{
    CurrentEd->ZoomIn();
}

/*
 * FUNCTION:    Toggle_cb
 * PURPOSE:     Sets the editor's objects
 */

void Toggle_cb( Widget , XtPointer , XtPointer call)
{
  XmToggleButtonCallbackStruct *acs=(XmToggleButtonCallbackStruct*)call;
  if (PintypesFrame)
    PintypesFrame->SetParametersToggle ( acs->set );
}


/*
 * FUNCTION:    Comment_cb
 * PURPOSE:     Displays and manages the standard Comment dialog.
 */
void Comment_cb(Widget , XtPointer , XtPointer )
{
    static Widget comment_dialog = NULL;

    SharedMemory::lock shmLock;
    // get the current active root object
    if ( current_obj.GetType() != gbt_none ) {

        BaseSymbol *obj = (BaseSymbol *)current_obj.GetObjectPointer();
        if ( obj == NULL ) {
            UpdateStatus( "No Object to access." );
            return;
        }

        if ( comment_dialog != NULL ) {
            XtDestroyWidget(comment_dialog);
        }
        char * title = new char[strlen(obj->GetName()) + 50];
        comment_dialog =  enVision_comment_dialog ( mainWindow, NULL, obj );

        if ( title ) {
            sprintf(title, "Comment for \"%s\"", obj->GetName());
            if ( comment_dialog ) {
                XtVaSetValues ( XtParent(comment_dialog), XmNtitle, title, NULL );
            }
            delete [] title;
        }
    }
}



/*
 * FUNCTION:    GlobalPath_cb
 * PURPOSE:     Callback from one of the Path button widgets. One of the buttons
 *              was activated, so we have to call the appropriate common file
 *              dialog.    Source client data is 0 \ Binary client data is 1
 */
void GlobalPath_cb( Widget , XtPointer client_data, XtPointer )
{
    if ( pathDlg != NULL ) {
        XtDestroyWidget(pathDlg);
    }

    pathDlg = enVision_DirSelectionDialog(mainWindow, "DigitalTool");

    if ( pathDlg ) {
        // add the ok call back
        XtAddCallback(pathDlg, XmNokCallback, GlobalPath_cb, client_data);

        // finally manage it
        XtManageChild(pathDlg);
    }
}

/// adapterboard site callbacks

void sitesButton_callback( Widget, XtPointer, XtPointer )
{
    manage_sitesrequiredDialog();
}

void change_number_of_sites( Widget, XtPointer, XtPointer call_data)
{
    XmSelectionBoxCallbackStruct *acs=(XmSelectionBoxCallbackStruct*)call_data;
    char *text = NULL;
    if ( !XmStringGetLtoR ( acs->value, XmSTRING_DEFAULT_CHARSET, &text ) ) {
        // printf("Internal error\n");
    } else {
        if ( *text ) {
            SharedMemory::lock shmLock;     // get semaphore
            int got_sites = 1, wanted_sites = atoi ( text );
            if ( ValidSite(wanted_sites) ) {
                SharedMemory::lock shmLock;
                Loadboard *aboard = current_obj.GetAB(); // SUSTAINING_79671 11-10-03 VG
                if ( aboard ) {
                    aboard->SetMaxSite( wanted_sites );
                    EV_WARNING0 ( 0, "Please fill out pins and save your program now, then, reload it" );
		    UpdateStatus ( "Please fill out pins and save your program now, then, reload it." );

		    if ( CurrentEd == (SheetEditor *)AdaptersFrame ) // 79671 phase 2, fix the sheet.
		      {
			graybox *wrapper = NULL;
			datablob* internal_data =
			  new datablob ( aboard->GetName(),(int)EV_LOADBOARD, (void*)aboard );
			wrapper = new graybox( gbt_adapter, internal_data);
			AdaptersFrame->ExamineObject ( wrapper );
			delete wrapper;
			wrapper = NULL;
		      }
                } else // LTXun04662 packageTool crashes when entering sites. 6-22-99 VG
                    EV_WARNING0 ( 0, "Please create an adapterboard before selecting sites." );
            } else
                EV_WARNING0 ( 0, "Multisite access not enabled at this time." );
        }
        XtFree(text);
    }
}

// pingroup stuff

void deletepingroupMessageBox_callback( Widget, XtPointer, XtPointer call_data)
{
    XmAnyCallbackStruct *acs = (XmAnyCallbackStruct*)call_data;
}


void resetpingroupMessageBox_callback( Widget, XtPointer, XtPointer call_data)
{
    XmAnyCallbackStruct *acs = (XmAnyCallbackStruct*)call_data;
}

void renamepingroupSelectionBox_callback( Widget, XtPointer, XtPointer call_data)
{
    XmAnyCallbackStruct *acs = (XmAnyCallbackStruct*)call_data;
}

// cadence connect callbacks


void high_power_toggle( Widget , XtPointer , XtPointer call_data)
{
    XmToggleButtonCallbackStruct *acs=(XmToggleButtonCallbackStruct*)call_data;
    if ( acs->set )
    {
        XtManageChild (hipForm);
    }
    else
    {
        XtUnmanageChild (hipForm);
    }
}

/*
 * FUNCTION:    SaveGeometry_cb
 * PURPOSE:     Handles the saving of the main window geometry either from the
 *              Edit->Save Geometry button or the Save Geometry tool bar icon
 */
void SaveGeometry_cb( Widget, XtPointer, XtPointer )
{
    save_position( mainWindow );
}


Widget savetext_sb = NULL;

// 86847 5-14-04 MEM Re-wrote this function to have the spreadsheet do the work
// otherwise, we don't have access to the mapped data.

void save_pin_ss_callback( char *pathname )
{
    FILE *fp = NULL;

    // It is possible that the user moved from the adaptersframe page while
    // the fileselector was managed. therefore, we make a check that the current ed
    // is the adaptersframe.... currently, if this is true, then we are looking at
    // the active board.

    if (CurrentEd != AdaptersFrame || AdaptersFrame == NULL) {
        XBell(DisplayP, 0);
        UpdateStatus("No text was saved.");
        EV_MessageBox( mainWindow, EV_MB_ERROR, EV_MB_OK_STYLE, "Error",
                       "The Adapter editor must be selected\nbefore the text can be saved.",
                       NULL, NULL);
        return; // leaves us visible?
    }

    fp = fopen ( pathname, "w" );
    if ( fp ) {
        AdaptersFrame->SaveText(fp);
        UpdateStatus("Pin text was saved.");
        fclose ( fp );
    }
}

void savetextFileSelectionBox_callback(Widget, XtPointer client, XtPointer call)
{
    char *text = NULL;
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client);
    /*SUPPRESS 594*/XmFileSelectionBoxCallbackStruct *acs=(XmFileSelectionBoxCallbackStruct*)call;

    switch ( number ) {
        case 0:  /* OK */
            if ( XmStringGetLtoR ( acs->value, XmSTRING_DEFAULT_CHARSET, &text ) ) {
                SharedMemory::lock shmLock;
                if ( *text ) {
                    if ( evm_need_to_evaluate(text) ) {
                        char *new_filename = evm_evaluate(text);
                        save_pin_ss_callback(new_filename);
                    } else {
                        save_pin_ss_callback(text);
                    }
                    XtFree ( text );
                }
            }
            break;
        default:
            break;
    }
    XtUnmanageChild(savetext_sb);
}

// callback from save text button
void savetext_callback( Widget w, XtPointer , XtPointer )
{
    if ( savetext_sb == NULL ) {
        savetext_sb = enVision_FileSelectionDialog(w, program_name);
        XtAddCallback(savetext_sb, XmNokCallback, savetextFileSelectionBox_callback, (XtPointer)0);
        XtAddCallback(savetext_sb, XmNcancelCallback, savetextFileSelectionBox_callback, (XtPointer)1);
    }
    XtManageChild(savetext_sb);
}



// in graphics panel, allows entry into editting modes
void graphics_edit_changed( Widget , XtPointer , XtPointer call )
{
    /*SUPPRESS 594*/XmToggleButtonCallbackStruct *acs=(XmToggleButtonCallbackStruct*)call;

    if ( acs->set ) { // edit allowed
        XtManageChild ( geditForm );
        SetSensitive ( keepButton, True );
        SetSensitive ( colorOptionMenu, True );
        SetSensitive ( objectOptionMenu, True );
        if ( GraphicsFrame == NULL ) return;
        GraphicsFrame->set_mode (EVDT_INTERFACE_EDIT_AB);
    } else { // no edit
        XtUnmanageChild ( geditForm );
        SetSensitive ( keepButton, False );
        SetSensitive ( colorOptionMenu, False );
        SetSensitive ( objectOptionMenu, False );
        // reset ombs to safe values
        if ( GraphicsFrame == NULL ) return;
        GraphicsFrame->set_mode (EVDT_INTERFACE_VOM);
        node_list *headx = GraphicsFrame->get_head();
        if ( headx == NULL ) return;
        headx->clear_select();
        headx->draw_list ();
    }
}

void
search_val_changed_cb( Widget, XtPointer, XtPointer)
{
    if ( LastSheet ) {
        LastSheet->ResetSeekPosition ();
    }
}
void
do_search_string( Widget, XtPointer, XtPointer)
{
    if ( ! XtIsRealized( findStringBox ) ) {
        XtUnmanageChild(XmSelectionBoxGetChild(findStringBox,XmDIALOG_HELP_BUTTON ));
        Widget textw = XmSelectionBoxGetChild( findStringBox, XmDIALOG_TEXT);
        if ( textw ) {
            XtAddCallback ( textw, XmNvalueChangedCallback, (XtCallbackProc)search_val_changed_cb, NULL );
        }
    }
    if ( LastSheet ) {
        LastSheet->ResetSeekPosition ();
        XtManageChild ( findStringBox  );
	UnisonRaiseDialog (XtDisplay (findStringBox), XtWindow (XtParent (findStringBox)));
    } else {
        EV_MessageBox( mainWindow, EV_MB_WARNING, EV_MB_OK_STYLE, "Warning",
                       "Either the Object Browser or an editor must\nbe selected before a search can be made.",
                       NULL, NULL);
    }
}

void
cancel_find_string( Widget, XtPointer, XtPointer)
{
    if ( LastSheet ) {
        LastSheet->ResetSeekPosition ();
    }
    XtUnmanageChild ( findStringBox );
}

void
ok_find_string( Widget, XtPointer, XtPointer)
{
    char *str = NULL;
    static SpreadsheetInterface * search_sheet = NULL;
    const char * sheet_name = NULL;

    if ( LastSheet == NULL ) {
        if ( current_obj.GetType() == gbt_none ) {

            EV_MessageBox( mainWindow, EV_MB_WARNING, EV_MB_OK_STYLE, "Warning",
                           "An active object must be selected\nbefore a search can be made.",
                           NULL, NULL);
        } else {
            EV_MessageBox( mainWindow, EV_MB_WARNING, EV_MB_OK_STYLE, "Warning",
                           "Either the Object Browser or an editor must\nbe selected before a search can be made.",
                           NULL, NULL);
        }
        return;
    }
    int cases = XmToggleButtonGetState( caseButton );
    int dir = XmToggleButtonGetState(directionButton );

    if ( search_sheet != LastSheet ) {
        search_sheet = LastSheet;
        search_sheet->ResetSeekPosition();//dialog was open and ss focus changed.
    } else {
        // THIS CODE PREVENTS MULTIPLE FINDS IN THE SAME CELL!
        if ( search_sheet == Explorer ) {
            Explorer->AdvanceSeekCell(dir);
        } else {
            SheetEditor *tmp = (SheetEditor*)search_sheet;
            tmp->AdvanceSeekCell(dir);
        }
    }
    Widget textw = XmSelectionBoxGetChild( findStringBox, XmDIALOG_TEXT);


    str = XmTextFieldGetString ( textw );

    char msg[512] = "";
    if ( search_sheet == Explorer ) {
        sheet_name = "Object Browser";
    } else {
        SheetEditor *tmp = (SheetEditor*)search_sheet;
        sheet_name = tmp->GetEditorName();
    }

    set_watch_cursor(XtWindow ( mainWindow ),"Busy...");
    sprintf(msg, "Searching %s...", sheet_name);
    set_watch_cursor(XtWindow ( findStringBox ), msg);
    XFlush( DisplayP );

    if ( !LastSheet->FindString ( str, cases, dir, True ) ) {
        XBell(XtDisplay(findStringBox ), 0);
        strcpy(msg, "Done searching.");
    } else {
        // create a message that notifies the user of what editor and
        // where it was found.
        int rr = 0, cc = 0;
        LastSheet->EntryCell(rr, cc);

        if ( search_sheet == Explorer ) {
            sprintf(msg,
                    "String found in Object Browser in row %d.",
                    rr);
        } else {
            sprintf(msg, "String found in %s in row %d column %d.",
                    sheet_name, rr, cc);
        }
    }

    reset_tool_cursor(XtWindow ( findStringBox ), "");
    UpdateStatus (msg);
    reset_tool_cursor(XtWindow ( mainWindow ), "" );
    XFlush( DisplayP );

    if ( str ) XtFree(str);
}


/*
 * FUNCTION:    UpdateUI_cb
 * PURPOSE:     callback that handles the gaining and losing focus for our
 *              browser spreadsheet. This enables us to update the toolbar
 *              icons.
 */
void UpdateUI_cb( Widget , XtPointer , XtPointer clientEvent)
{
    XmAnyCallbackStruct *acs = (XmAnyCallbackStruct *)clientEvent;
    char buff[256] = "";

    if ( acs->reason == FocusIn ) {
        Widget                 focus = XmGetFocusWidget (mainWindow);
        SpreadsheetInterface * sheet = NULL;

        if ( (Explorer) && (Explorer->GetWidget() == focus) ) {
            sheet = Explorer;
            sprintf(buff, "Object Browser is active sheet.");
        } else {
            sheet = (SpreadsheetInterface*)GetSheetInterface(focus);
        }
        if ( sheet != NULL ) {
            LastSheet = sheet;
        }

       // removed obsolete code causing tool to crash SPR 127706 MEM 2010-01-21

    }
    UpdateToolbars();
}


void manage_pindisplayDialog()
{
    if ( ! XtIsRealized(pindisplaySelectionBox) ) {
        XtUnmanageChild(XmSelectionBoxGetChild(pindisplaySelectionBox, XmDIALOG_SELECTION_LABEL));
        XtUnmanageChild(XmSelectionBoxGetChild(pindisplaySelectionBox, XmDIALOG_TEXT));
        XtUnmanageChild(XmSelectionBoxGetChild(pindisplaySelectionBox, XmDIALOG_HELP_BUTTON));
        XtManageChild(XmSelectionBoxGetChild(pindisplaySelectionBox, XmDIALOG_APPLY_BUTTON));
    }
    XtManageChild(pindisplaySelectionBox);
}

void manage_textExtryDialog() // LTXtr10200 Can not edit Adapterboard text.
{
    if ( ! XtIsRealized(textEntryBox) ) {
        XtUnmanageChild(XmSelectionBoxGetChild( textEntryBox, XmDIALOG_HELP_BUTTON));
    }
    if ( XtIsManaged (textEntryBox) )
        XtCallCallbacks ( textEntryBox, XmNmapCallback, NULL );
    XtManageChild(textEntryBox);
}

void manage_colorDialog()
{
    if ( ! XtIsRealized(colorBox) ) {
        XtUnmanageChild(XmSelectionBoxGetChild(colorBox, XmDIALOG_SELECTION_LABEL));
        XtUnmanageChild(XmSelectionBoxGetChild(colorBox, XmDIALOG_TEXT));
        XtUnmanageChild(XmSelectionBoxGetChild(colorBox, XmDIALOG_HELP_BUTTON));
        //       XtManageChild(XmSelectionBoxGetChild(colorBox, XmDIALOG_CANCEL_BUTTON));
    }
    if ( XtIsManaged (colorBox) )
        XtCallCallbacks ( colorBox, XmNmapCallback, NULL );
    XtManageChild(colorBox);
}

void
manage_alignmentgridDialog()
{
    if ( ! XtIsRealized(alignmentgridSelectionBox) ) {
        XtUnmanageChild(XmSelectionBoxGetChild(alignmentgridSelectionBox, XmDIALOG_SELECTION_LABEL));
        XtUnmanageChild(XmSelectionBoxGetChild(alignmentgridSelectionBox, XmDIALOG_TEXT));
        XtUnmanageChild(XmSelectionBoxGetChild(alignmentgridSelectionBox, XmDIALOG_HELP_BUTTON));
	// XtUnmanageChild(XmSelectionBoxGetChild(alignmentgridSelectionBox, XmDIALOG_CANCEL_BUTTON));
    }
    XtManageChild(alignmentgridSelectionBox);
}

void manage_scaleDialog()
{
    if ( ! XtIsRealized(scaleSelectionBox) ) {
        XtUnmanageChild(XmSelectionBoxGetChild(scaleSelectionBox, XmDIALOG_SELECTION_LABEL));
        XtUnmanageChild(XmSelectionBoxGetChild(scaleSelectionBox, XmDIALOG_TEXT));
        XtUnmanageChild(XmSelectionBoxGetChild(scaleSelectionBox, XmDIALOG_HELP_BUTTON));
	// XtUnmanageChild(XmSelectionBoxGetChild(scaleSelectionBox, XmDIALOG_CANCEL_BUTTON));
    }
    XtManageChild(scaleSelectionBox);
}

void manage_workspacesizeDialog()
{
    if ( ! XtIsRealized(workspacesizeSelectionBox) ) {
        XtUnmanageChild(XmSelectionBoxGetChild(workspacesizeSelectionBox, XmDIALOG_SELECTION_LABEL));
        XtUnmanageChild(XmSelectionBoxGetChild(workspacesizeSelectionBox, XmDIALOG_TEXT));
        XtUnmanageChild(XmSelectionBoxGetChild(workspacesizeSelectionBox, XmDIALOG_HELP_BUTTON));
    }
    XtManageChild(workspacesizeSelectionBox);
}


void map_pindisplay(Widget, XtPointer, XtPointer )
{
    if ( GraphicsFrame == NULL ) return;
    node_list *headx = GraphicsFrame->get_head();
    if ( headx == NULL ) return;

    EVM_set_radio( leftTextRadioBox, headx->get_top_view() );
    EVM_set_radio( rightTextRadioBox, headx->get_bot_view() );
    EVM_set_radio( fontPointRadioBox, headx->get_font_view() );
    XmToggleButtonSetState( locktopToggleButton, headx->get_top_lok(), False );
    XmToggleButtonSetState( lockbottomToggleButton, headx->get_bot_lok(), False );
    XmToggleButtonSetState( lockfontToggleButton, headx->get_fnt_lok(), False );

    // find all the info to program the box... Val, yes I mean you...
    // int get_top_view(); == leftTextRadioBox
    // int get_bot_view(); == rightTextRadioBox
    // int get_font_view(); == fontPointRadioBox
    // int get_top_lok(); == locktopToggleButton
    // int get_bot_lok(); == lockbottomToggleButton
    // int get_fnt_lok(); ==  lockfontToggleButton
    // pindisplay_apply()
    // pindisplay_cancel()
    // map_pindisplay()
    // pindisplay_ok()
}

void pindisplaybot_callback(Widget, XtPointer, XtPointer )
{
}

void color_box_ok(Widget, XtPointer, XtPointer call )
{
    char *answer = NULL;
    XmSelectionBoxCallbackStruct *acs=(XmSelectionBoxCallbackStruct*)call;
    if ( !XmStringGetLtoR(acs->value, XmSTRING_DEFAULT_CHARSET, &answer ) ) {
        // printf("Internal error\n");
    } else {
        if ( *answer ) {
            TR_DEBUG1( DEVICE_TOOL,BIT_2,0,"devicetool: color_box_ok() = %s", EV_NS (answer) );
            set_log_colors( answer );
        }
        XtFree(answer );
    }
}

void upper_box_ok(Widget, XtPointer, XtPointer call )
{
    char *answer = NULL;
    XmSelectionBoxCallbackStruct *acs=(XmSelectionBoxCallbackStruct*)call;
    if ( !XmStringGetLtoR(acs->value, XmSTRING_DEFAULT_CHARSET, &answer ) ) {
        // printf("Internal error\n");
    } else {
        if ( *answer ) {
            TR_DEBUG1( DEVICE_TOOL,BIT_2,0,"devicetool:upper_box_ok()  = %s", EV_NS (answer) );
            set_log1_contents( answer );
        }
        XtFree(answer );
    }
}

void pindisplaytop_callback(Widget, XtPointer , XtPointer )
{
}

void colorButton_callback(Widget, XtPointer, XtPointer )
{
    XtManageChild ( pd_color_box );
}

void color_box_map(Widget, XtPointer, XtPointer )
{
    if ( XtIsManaged (XmSelectionBoxGetChild( pd_color_box, XmDIALOG_HELP_BUTTON)) )
        XtUnmanageChild(XmSelectionBoxGetChild( pd_color_box, XmDIALOG_HELP_BUTTON));
    map_u3_contents();
}

void lower_box_map(Widget, XtPointer, XtPointer )
{
    if ( XtIsManaged (XmSelectionBoxGetChild( pd_lower_box, XmDIALOG_HELP_BUTTON)) )
        XtUnmanageChild(XmSelectionBoxGetChild( pd_lower_box, XmDIALOG_HELP_BUTTON));
    map_u2_contents();
}

void user1Button_callback(Widget, XtPointer, XtPointer )
{
    XtManageChild ( pd_upper_box );

}

void user2Button_callback(Widget, XtPointer, XtPointer )
{
    XtManageChild ( pd_lower_box );
}

void upper_box_map(Widget, XtPointer, XtPointer )
{
    if ( XtIsManaged (XmSelectionBoxGetChild( pd_upper_box, XmDIALOG_HELP_BUTTON)) )
        XtUnmanageChild(XmSelectionBoxGetChild( pd_upper_box, XmDIALOG_HELP_BUTTON));
    map_u1_contents();
}

void lower_box_ok(Widget, XtPointer, XtPointer call )
{
    char *answer = NULL;
    XmSelectionBoxCallbackStruct *acs=(XmSelectionBoxCallbackStruct*)call;
    if ( !XmStringGetLtoR(acs->value, XmSTRING_DEFAULT_CHARSET, &answer ) ) {
        // printf("Internal error\n");
    } else {
        if ( *answer ) {
            TR_DEBUG1( DEVICE_TOOL,BIT_2,0,"devicetool: lower_box_ok() = %s", EV_NS (answer) );
            set_log2_contents ( answer );
        }
        XtFree(answer );
    }
}

void pindisplay_apply(Widget, XtPointer, XtPointer )
{
    if ( GraphicsFrame == NULL ) return;
    node_list *headx =  GraphicsFrame->get_head();
    if ( headx == NULL ) return;

    // read the states of the locks 1st...
    headx->set_top_lok( XmToggleButtonGetState(locktopToggleButton) );
    headx->set_bot_lok( XmToggleButtonGetState(lockbottomToggleButton ) );
    headx->set_fnt_lok( XmToggleButtonGetState(lockfontToggleButton ) );

    int old_top = EVM_get_radio( leftTextRadioBox );
    int old_bot = EVM_get_radio( rightTextRadioBox );
    headx->set_text_view ( old_top, old_bot );

    int old_fnt = EVM_get_radio( fontPointRadioBox );
    headx->set_font_view(old_fnt);

    headx->clear_window();
    headx->draw_list();
}

void pindisplay_ok(Widget, XtPointer, XtPointer )
{
    pindisplay_apply ( NULL, NULL, NULL );
}


void ok_color(Widget, XtPointer, XtPointer )
{
    if ( GraphicsFrame == NULL ) return;
    node_list *headx =  GraphicsFrame->get_head();
    if ( headx == NULL ) return;
    int colorx = EVM_get_radio( colorRadioBox );
    Bgo_sm *tmp = (Bgo_sm*)headx->get_selected_object();
    if ( tmp ) {
        tmp->setIdentity(BGO_FG, colorx + PAL_COLOR_1 );
        headx->p0_update_sm (tmp);
        headx->clear_select(); // and unselect all.
        //  clip_active_area();
        sCOORD *xco = headx->get_coord();
        tmp->show( 0, 0, xco->vpW(), xco->vpH() );
    }
}

void testerchannelOK_callback(Widget, XtPointer, XtPointer )
{

}

void pindisplay_cancel(Widget, XtPointer, XtPointer )
{

}

void map_color(Widget, XtPointer, XtPointer )
{
    if ( GraphicsFrame == NULL ) return;
    node_list *headx = GraphicsFrame->get_head();
    if ( headx == NULL ) return;
    Bgo_sm *tmp = (Bgo_sm*)headx->get_selected_object();
    if ( tmp ) {
        int colorx = tmp->getIdentity(BGO_FG) - PAL_COLOR_1;
        if ( colorx < 0 || colorx > 8 )
            colorx = 0;
        EVM_set_radio(colorRadioBox, colorx );
    } else EVM_set_radio( colorRadioBox, 0 );
}

void pinfont_callback(Widget, XtPointer, XtPointer )
{

}

void lock_callback(Widget, XtPointer, XtPointer )
{

}


void keep_selection_changed( Widget , XtPointer, XtPointer call )
{
    /*SUPPRESS 594*/XmToggleButtonCallbackStruct *acs=(XmToggleButtonCallbackStruct*)call;
    if ( GraphicsFrame == NULL ) return;
    GraphicsFrame->set_draw_keep ( acs->set);
}


void draw_object_select(Widget, XtPointer client, XtPointer )
{
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client);
    if ( GraphicsFrame == NULL ) return;
    GraphicsFrame->set_draw_type (number);
}

void draw_color_select(Widget, XtPointer client, XtPointer )
{
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client);
    if ( GraphicsFrame == NULL ) return;
    GraphicsFrame->set_draw_fg (PAL_COLOR_1+number); // 86614 08-17-2004 MEM

    Widget *children = NULL;
    int nn = 0, num = 0;
    XtVaGetValues ( colorOptionMenu, XmNchildren, &children, XmNnumChildren, &num, NULL );
    if ( num <= 0 ) return;
    if ( children == NULL ) return;
    for ( nn=0; nn<num; nn++ )
        if ( children[nn] != NULL )
            XtVaSetValues ( children[nn], XmNbackground, gcm->get_color( PAL_COLOR_1+number ), NULL );
}

void ok_enter_text( Widget, XtPointer, XtPointer call_data)
{
    if ( GraphicsFrame == NULL ) return;
    node_list *headx =  GraphicsFrame->get_head();
    if ( headx == NULL ) return;
    XmSelectionBoxCallbackStruct *acs=(XmSelectionBoxCallbackStruct*)call_data;
    char *text = NULL;
    if ( !XmStringGetLtoR ( acs->value, XmSTRING_DEFAULT_CHARSET, &text ) ) {
        // printf("Internal error\n");
    } else {
        if ( *text ) {
            SharedMemory::lock shmLock;     // get semaphore
            evui_write *wr = ( evui_write* )headx->get_selected_type( BGO_WRITE );  // finds  selected type object in the list
            if ( wr ) {
                wr->setName( text );
                wr->EraseALL();
                wr->calc_extents();
                wr->show( 0, 0, 32000, 32000 );     // the whole window
                headx->p0_update_sm ( wr ); // LTXtr13804, 10-31-97 VG
            }
        }
        XtFree(text);
    }
}

void map_enter_text( Widget w, XtPointer, XtPointer call_data)
{
    XmAnyCallbackStruct *acs=(XmAnyCallbackStruct*)call_data;
    if ( GraphicsFrame == NULL ) return;
    node_list *headx =  GraphicsFrame->get_head();
    if ( headx == NULL ) return;
    Widget txt = XmSelectionBoxGetChild ( w, XmDIALOG_TEXT );
    SharedMemory::lock shmLock;     // get semaphore
    evui_write *wr = ( evui_write* )headx->get_selected_type( BGO_WRITE );  // finds  selected type object in the list
    if ( wr ) {
        if ( wr->setType( BGO_QUERY ) ==  BGO_WRITE ) {
            if ( txt )
                set_motif_text ( txt, wr->getName() );
        }
    }
}

void manage_pinnameWizard()
{
    if ( ! XtIsRealized(pinnameWizardBox) ) {
        XtUnmanageChild(XmSelectionBoxGetChild( pinnameWizardBox, XmDIALOG_SELECTION_LABEL));
        XtUnmanageChild(XmSelectionBoxGetChild( pinnameWizardBox, XmDIALOG_TEXT));
        XtUnmanageChild(XmSelectionBoxGetChild( pinnameWizardBox, XmDIALOG_HELP_BUTTON));
    }
    XtManageChild(pinnameWizardBox );
}

void pinname_wizard_ok( Widget, XtPointer, XtPointer )
{
    // fetch values from internal widgets
    char *base1 = XmTextFieldGetString ( basenameTextField ); // base name basenameTextField
    char *inc1 = XmTextFieldGetString ( incByTextField ); // inc number   incByTextField
    char *srt1 = XmTextFieldGetString ( startNumTextField ); // start number startNumTextField

    int inum = atoi ( inc1 ); // convert to integer
    int snum = atoi ( srt1 );
    // look up selected area

    Boolean selected = False;
    int rr = 0, row = -2, col = -2, tr=0, tc=0;
    selected = AdaptersFrame->SelectedCells( row, col, tr, tc );
    if ( !selected ) {
        selected = AdaptersFrame->EntryCell( row, col );
        tr = row;
        tc = col;
    }

    // build the strings
    char pinnamex [132];
    int numx = snum;
    // feed them back into the sheet
    if ( selected ) {
        for ( rr= row; rr<tr+1; rr++ ) { // go down the column
            sprintf ( pinnamex, "%s%d", base1, numx );
            AdaptersFrame->SetCellText( rr, col, pinnamex );
            numx += inum;
        }
        AdaptersFrame->SelectedCells( row, col, tr, tc );
        AdaptersFrame->RedrawCells( row, col, tr, tc );
    }

    if ( base1 ) XtFree(base1);
    if ( inc1 ) XtFree(inc1);
    if ( srt1 ) XtFree(srt1);
}

void manage_ppidWizard()
{
    if ( ! XtIsRealized(ppidWizardBox) ) {
        XtUnmanageChild(XmSelectionBoxGetChild( ppidWizardBox, XmDIALOG_SELECTION_LABEL));
        XtUnmanageChild(XmSelectionBoxGetChild( ppidWizardBox, XmDIALOG_TEXT));
        XtUnmanageChild(XmSelectionBoxGetChild( ppidWizardBox, XmDIALOG_HELP_BUTTON));
    }
    XtManageChild(ppidWizardBox );
}

void ppid_wizard_ok( Widget, XtPointer, XtPointer )
{
    // fetch values from internal widgets
    char *base1 = XmTextFieldGetString ( baseppidTextField );  // base name baseppidTextField
    char *inc1 = XmTextFieldGetString ( incPpidTextField );    // inc number incPpidTextField
    char *srt1 = XmTextFieldGetString ( startppidTextField );  // start number startppidTextField

    int inum = atoi ( inc1 ); // convert to integer
    int snum = atoi ( srt1 );
    // look up selected area

    Boolean selected = False;
    int rr = 0, row = -2, col = -2, tr=0, tc=0;
    selected = AdaptersFrame->SelectedCells( row, col, tr, tc );
    if ( !selected ) {
        selected = AdaptersFrame->EntryCell( row, col );
        tr = row;
        tc = col;
    }

    // build the strings
    char ppidx [132];
    int numx = snum;

    // feed them back into the sheet
    if ( selected ) {
        for ( rr= row; rr<tr+1; rr++ ) { // go down the column
            sprintf ( ppidx, "%s%d", base1, numx );
            AdaptersFrame->SetCellText( rr, col, ppidx );
            numx += inum;
        }
        AdaptersFrame->SelectedCells( row, col, tr, tc );
        AdaptersFrame->RedrawCells( row, col, tr, tc );
    }

    if ( base1 ) XtFree(base1);
    if ( inc1 ) XtFree(inc1);
    if ( srt1 ) XtFree(srt1);

}

/************************************************************************
 *  function : resize_handler                                           *
 *  Purpose:   This function provides the geometry management for the   *
 *             selection box. It causes the selection box's work area   *
 *             child to get new height value based upon the resize event*
 *  fixed "finder growth"                             *
 ************************************************************************/
static void
resize_handler ( Widget, XtPointer , XEvent *event)
{
    if (!event) {
        return;
    }
    switch( event->type ) {
        case ConfigureNotify :
            {
                Dimension height = 0, width = 0;

                Dimension maintain = 40;
                if (resourceForm) {
                    Widget separator = XmSelectionBoxGetChild(resourceSelectionBox, XmDIALOG_SELECTION_LABEL);
                    Widget cancel = XmSelectionBoxGetChild(resourceSelectionBox, XmDIALOG_CANCEL_BUTTON);
                    if (separator && cancel) {
                        Dimension cY = 0, sY = 0;
                        Dimension cHeight = 0;
                        XtVaGetValues(separator, XmNy, &sY,NULL);
                        XtVaGetValues(cancel, XmNy, &cY, XmNheight, &cHeight,NULL);
                         maintain += (cY + cHeight) - sY; // leave enough room for the buttons
                    }

                    int deduct = event->xconfigure.height - maintain;

                    height = (deduct > 0) ? deduct : 1;

                    XtVaSetValues(resourceForm, XmNheight, height, NULL);
                    XtVaGetValues(resourceForm, XmNheight, &height, NULL);
                }
            }
            break;
        default:
            break;
    }
}

void setResourceSelBoxText()
{
	char slotChannel[1024] = "";

    Widget ww = XmSelectionBoxGetChild(resourceSelectionBox, XmDIALOG_TEXT);
    Boolean selected = False;
    int row = -2, col = -2, tr=0, tc=0;
    selected = AdaptersFrame->SelectedCells( row, col, tr, tc );
    if ( !selected ) {
        selected = AdaptersFrame->EntryCell( row, col );
        tr = row;
        tc = col;
    }
    if ( selected ) {
        // FetchCellText allocates memory that we must free! 86849 5-14-04 MEM
        char * adapter = AdaptersFrame->FetchCellText ( row, col, 0, 0 );
        sprintf(slotChannel,"%s", EV_NS( adapter));
        if (adapter) {
            delete [] adapter;
            adapter = NULL;
        }
    }
	if (*slotChannel)
	   set_motif_text( ww, slotChannel );
}

void resource_callback( Widget widget, XtPointer client, XtPointer call )
{
    char *slot_channel = NULL;
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client);
    SharedMemory::lock shmLock;
    /*SUPPRESS 594*/XmSelectionBoxCallbackStruct *acs=(XmSelectionBoxCallbackStruct*)call;

    switch ( number ) {
        case 0:  /* OK */
        case 2:  /* Apply */
            if ( XmStringGetLtoR(acs->value, XmSTRING_DEFAULT_CHARSET, &slot_channel) )
            {
                if ( slot_channel && *slot_channel && AdaptersFrame )
                {
                    Boolean selected = False;
                    int row = -2, col = -2, tr=0, tc=0;
                    selected = AdaptersFrame->SelectedCells( row, col, tr, tc );
                    if ( !selected ) {
                        selected = AdaptersFrame->EntryCell( row, col );
                        tr = row;
                        tc = col;
                    }
                    if ( selected )
					{
						AdaptersFrame->setInstrumentSourceWidget(number==2 ? &widget : &mainWindow);
						AdaptersFrame->SetCellText( row, col, slot_channel );
					}
                }
                XtFree(slot_channel);
            }
            break;
        case 1:  /* Cancel */
            break;
        default:
            break;
    }
}

static void parse_slot_channel(vector< string >& slotNames, vector< string >& channelNames, const char *instrument, const char *slot=NULL)
{
    SharedMemory::lock shmLock;
    ev_TesterResourceType res_type =  evX_ResourceType(instrument);
    vector< string > allResourceNames = evX_AllResourceNames( res_type );

	for (vector<string>::const_iterator it = allResourceNames.begin() ; it != allResourceNames.end(); ++it)
	{
		size_t dotPos = (*it).find('.');
		if (dotPos != string::npos)
		{
			string slotName( (*it).substr(0,dotPos));
			if ( slotNames.empty() || slotNames.back() != slotName)
				slotNames.push_back(slotName);

			if ( slot && *slot ? slotName==slot : slotNames.size()==1 )
                channelNames.push_back((*it).substr(dotPos + 1));
		}
		else
			channelNames.push_back(*it);
	}
}

static void addListItems(Widget& xtList, const vector< string >& names)
{
	int num =  names.size();
	char_list_xt *Items = new char_list_xt(num, 80);
    int i = 0;
	for (vector<string>::const_iterator it = names.begin() ; it != names.end(); ++it, ++i)
		Items->set_entry(i, (*it).c_str());

	XmListAddItems(xtList, Items->create_string_table(), num, 0);
	delete Items;
	Items = NULL;
}

static bool find_instrument_slot_channel(string& instrument, string& slot, string& channel)
{
    if(slot.empty() && channel.empty())
        return false;

    string tmp_slot(slot);
    string tmp_channel(channel);
    slot.clear();
    channel.clear();

    SharedMemory::lock shmLock;
    vector< string > allResourceTypeNames = evX_AllResourceTypeNames ( );
    int num_instruments = allResourceTypeNames.size();

    if ( num_instruments  > 0 )
    {
        for (vector< string >::const_iterator itInstr = allResourceTypeNames.begin(); itInstr != allResourceTypeNames.end(); ++itInstr)
        {
            ev_TesterResourceType res_type =  evX_ResourceType(itInstr->c_str());
            vector< string > allResourceNames = evX_AllResourceNames( res_type );

            for (vector<string>::const_iterator it = allResourceNames.begin() ; it != allResourceNames.end(); ++it)
            {
                string res_slot;
                string res_channel;

                size_t dotPos = (*it).find('.');
                if (dotPos != string::npos)
                {
                    res_slot =  it->substr(0,dotPos);
                    res_channel = it->substr(dotPos + 1);
                }
                else
                    res_channel = *it;

				if (res_slot.empty())
				{
					if (res_channel == tmp_channel )
                    {
                        instrument = *itInstr;
                        channel = res_channel;
                        return true;
                    }
				}
                else
                {
					if (res_slot == tmp_slot )
                    {
                        instrument = *itInstr;
                        slot = res_slot;

                        if (res_channel == tmp_channel )
                        {
                            channel = res_channel;
                            return true;
                        }
                    }
                }
            }
        }
    }
    return !instrument.empty();
}

static void fillSlotChannelLists(const char *instrument, const char *slot=NULL)
{
	if (!instrument || !*instrument)
		return;

    XmListDeleteAllItems(channelList);
    XmListDeleteAllItems(slotList);

	vector< string > slotNames;
	vector< string > channelNames;

	parse_slot_channel(slotNames, channelNames, instrument, slot);

	if (slotNames.empty())
	{
		XmString xmString = XmStringCreateSimple( (char*)"-" );

		slotNames.push_back("-");
		addListItems(slotList, slotNames);
		XmStringFree( xmString );

		XmListSelectPos( slotList, 1, False );
	}
	else
		addListItems(slotList, slotNames);

	addListItems(channelList, channelNames);
}

void MakePosVisible (Widget list_w, int item_no)
{
    int top, visible;

    XtVaGetValues (list_w, XmNtopItemPosition, &top, XmNvisibleItemCount, &visible, NULL);

    if (item_no < top)
        XmListSetPos (list_w, item_no);
    else if (item_no >= top + visible)
        XmListSetBottomPos (list_w, item_no);
}

void MakeItemVisible (Widget list_w, XmString item)
{
    int item_no = XmListItemPos (list_w, item);

    if (item_no > 0)
        MakePosVisible (list_w, item_no);
}

void selectResourceInstrument()
{
    Widget xmText = XmSelectionBoxGetChild(resourceSelectionBox, XmDIALOG_TEXT);
	char *atSlotChannel = XmTextGetString ( xmText );
	char *slot_channel = atSlotChannel && atSlotChannel[0]=='@' ? atSlotChannel+1 : atSlotChannel;

    string slot;
    string channel;

	Widget btOk = XmSelectionBoxGetChild(resourceSelectionBox, XmDIALOG_OK_BUTTON);
	Widget btApply = XmSelectionBoxGetChild(resourceSelectionBox, XmDIALOG_APPLY_BUTTON);

	XtSetSensitive(btOk, False);
	XtSetSensitive(btApply, False);

	char * pch = strchr(slot_channel,'.');
    if (pch)
    {
        slot.append(slot_channel, pch - slot_channel);
        channel = pch+1;
    }
    else
        channel = slot_channel;

	ev_TesterResource resource = evX_GetResource (slot_channel);
    XtFree(atSlotChannel);

    string strInstrument;

    SharedMemory::lock shmLock;
	ev_TesterResourceType resourceType = evX_GetResourceType (resource);
    std::string instrument = evX_ResourceTypeName ( resourceType );

    if (instrument.empty())
    {
        if(find_instrument_slot_channel(strInstrument, slot, channel))
            instrument = strInstrument;
    }

	if (!instrument.empty())
	{
		fillSlotChannelLists(instrument.c_str(), slot.c_str());

		XmString xmInst = XmStringCreateSimple( (char *) instrument.c_str());
		XmListSelectItem( instrumentList, xmInst, False );
		MakeItemVisible(instrumentList, xmInst );
		XmStringFree( xmInst );

		if (slot.empty())
			slot = "-";

		XmString xmSlotString =NULL;
		xmSlotString = XmStringCreateSimple( (char*)slot.c_str() );
		XmListSelectItem(slotList, xmSlotString, False);
		MakeItemVisible(slotList, xmSlotString );
		XmStringFree( xmSlotString );

        if (!channel.empty())
        {
            XmString xmChannelString =NULL;
            xmChannelString = XmStringCreateSimple( (char*)channel.c_str() );
            XmListSelectItem(channelList, xmChannelString, False);
			MakeItemVisible(channelList, xmChannelString );
            XmStringFree( xmChannelString );
			XtSetSensitive(btOk, True);
			XtSetSensitive(btApply, True);
        }
	}
	else
	{
		char *pSlot = NULL;
		XmString *xmSlot;
		int slotCount = 0;
		XtVaGetValues (slotList, XmNselectedItems, &xmSlot, XmNselectedItemCount, &slotCount, NULL);

		if ( slotCount!=1 || !xmSlot || !xmSlot[0] ||
				!XmStringGetLtoR( xmSlot[0], XmSTRING_DEFAULT_CHARSET, &pSlot) ||
				strcmp(pSlot,"-") )
		{
			XmListDeselectAllItems(slotList);
			XmListSetPos (slotList, 1);
		}
		XtFree(pSlot);

		XmListDeselectAllItems(channelList);
		XmListSetPos (channelList, 1);
		XtSetSensitive(btOk, False);
		XtSetSensitive(btApply, False);
	}
}

void resource_map( Widget xmList, XtPointer, XtPointer call )
{
    int itemCount=0;
    XtVaGetValues (instrumentList, XmNitemCount, &itemCount, NULL);

    if ( !itemCount )
    {
        SharedMemory::lock shmLock;
        vector< string > allResourceTypeNames = evX_AllResourceTypeNames ( );
        int num_instruments = allResourceTypeNames.size();

        if ( num_instruments  > 0 )
        {
            char_list_xt *Instruments = new char_list_xt ( num_instruments, 80 );

            int jj=0;
            for (vector< string >::const_iterator itInstr = allResourceTypeNames.begin(); itInstr != allResourceTypeNames.end(); ++itInstr, ++jj)
                Instruments->set_entry( jj, itInstr->c_str() );

            XmListAddItems ( instrumentList, Instruments->create_string_table(),num_instruments, 0 );

            delete Instruments;
        }
    }
    selectResourceInstrument();
}

void dclick_slot_item( Widget, XtPointer, XtPointer call)
{
	int row = -2, col = -2, tr=0, tc=0;
	if (!AdaptersFrame || !AdaptersFrame->SelectedCells( row, col, tr, tc ) && !AdaptersFrame->EntryCell( row, col ))
		return ;

	char *slot = NULL;
	char *channel = NULL;

	XmListCallbackStruct *acs=(XmListCallbackStruct*)call;
	if( XmStringGetLtoR( acs->item, XmSTRING_DEFAULT_CHARSET, &slot ))
	{
		XmString *xmChannel = NULL;
		int channelCount = 0;
		XtVaGetValues (channelList, XmNselectedItems, &xmChannel, XmNselectedItemCount, &channelCount, NULL);

		if ( channelCount==1 && xmChannel && xmChannel[0])
		{
			if ( XmStringGetLtoR( xmChannel[0], XmSTRING_DEFAULT_CHARSET, &channel))
			{
				if ( strcmp(slot,"-") )
				{
					char resource[80]={0};

					sprintf(resource,"%s.%s", slot, channel);
					AdaptersFrame->SetCellText( row, col, resource );
				}
				else
					AdaptersFrame->SetCellText( row, col, channel );

				XtFree(channel);
			}
		}
		XtFree(slot);
	}

	if (slot && channel)
		XtUnmanageChild( resourceSelectionBox );
}

void dclick_channel_item( Widget, XtPointer, XtPointer call)
{
	int row = -2, col = -2, tr=0, tc=0;
	if ( !AdaptersFrame || !AdaptersFrame->SelectedCells( row, col, tr, tc ) && !AdaptersFrame->EntryCell( row, col ))
		return;

	char *slot = NULL;
    char *channel = NULL;

    XmListCallbackStruct *acs=(XmListCallbackStruct*)call;
    if ( XmStringGetLtoR( acs->item, XmSTRING_DEFAULT_CHARSET, &channel ) )
	{
		XmString *xmSlot;
		int slotCount = 0;
		XtVaGetValues (slotList, XmNselectedItems, &xmSlot, XmNselectedItemCount, &slotCount, NULL);

		if ( slotCount==1 && xmSlot && xmSlot[0])
		{
			if ( XmStringGetLtoR( xmSlot[0], XmSTRING_DEFAULT_CHARSET, &slot))
			{
				if ( strcmp(slot,"-") )
				{
					char resource[80]={0};

					sprintf(resource,"%s.%s", slot, channel);
					AdaptersFrame->SetCellText( row, col, resource );
				}
				else
					AdaptersFrame->SetCellText( row, col, channel );

				XtFree(slot);
			}
		}
		XtFree(channel);
	}

	if (slot && channel)
		XtUnmanageChild( resourceSelectionBox );
}

void manage_newpinsDialog()
{
    if ( ! XtIsRealized(newpinsBox) ) {
        XtUnmanageChild(XmSelectionBoxGetChild(newpinsBox, XmDIALOG_HELP_BUTTON));
    }
    XtManageChild(newpinsBox);
}


// 101438 06-23-2005 MEM
Boolean is_number(char * astring)
{
    Boolean is = False;
    if (astring && *astring)
    {
        is = True;
        while (*astring)
        {
            if (!isdigit(*astring))
            {
                is = False;
                break;
            }
            astring++;
        }
    }
    return is;
}

void newpins_ok( Widget, XtPointer, XtPointer call )
{
    char *string = NULL;
    /*SUPPRESS 594*/XmListCallbackStruct *acs=(XmListCallbackStruct*)call;

    if ( XmStringGetLtoR( acs->item, XmSTRING_DEFAULT_CHARSET, &string ) ) {
        if ( string && AdaptersFrame ) {
            // 101438 06-23-2005 MEM - begin
            if (is_number(string))
            {
                AdaptersFrame->add_new_pins ( string?atoi (string):0 );
                SharedUndoList.Clear();     // kills undo
                UpdateStatus("");
                XtUnmanageChild(newpinsBox);
            }
            else if (*string)
            {
                AlertStatus("Expected a number not a name.");
            }
            else
            {
                // empty string same as cancel
                UpdateStatus("Add new pins operation cancelled.");
                XtUnmanageChild(newpinsBox);
            }
            // 101438 06-23-2005 MEM - end
        }
    }
    if ( string ) XtFree (string);
}

void manage_autogenABDialog()
{
    if ( ! XtIsRealized(autogenABBox) ) {
        XtUnmanageChild(XmMessageBoxGetChild(autogenABBox, XmDIALOG_HELP_BUTTON));
    }
    XtManageChild(autogenABBox);
}

void autogen_spawn( Widget, XtPointer, XtPointer )
{
    manage_autogenABDialog();
}

void autogen_ok( Widget, XtPointer, XtPointer )
{
  if ( GraphicsFrame == NULL ) return;
  node_list *headx = GraphicsFrame->get_head();
  if ( headx == NULL ) return;

  // check to see if they already have pin graphics, if so
  // warn them that they will be dumped, maybe later...
  int num_gfx = headx->element_count(); // number of nodes in list

  if ( num_gfx > 0 ) headx->erase_all_pin_graphics(); // remove all, if any there

  Loadboard *abx = GraphicsFrame->getAB();
  if ( abx )
    {
      // get num pins in ab, find the square of them
      int xpins = 0, npins = abx->NumOfPins();
      int square = (int)sqrt ((double)npins );
      if ( square * square < npins ) // watch out for imperfect squares.
	square++;

      int rr =0, rmax = square, cc = 0, cmax = square; // loop it

      for ( rr=0; rr<rmax; rr++)
	{
	  for ( cc=0; cc<cmax; cc++)
	    {
	      if ( xpins < npins ) // dont overflow...
		{
		  // pin factory them out, use existing packagepins.
		  headx->pin_factory( 2 /* BGO_DT_SQUARE */, (cc+1) * 120, (rr+1) * 120, 0, 0, xpins );
		  xpins++;
		}
	    }
	}
    }
  headx->clear_window();        // clears our favorite subwindows
  headx->draw_list();           // draw whole screen
}

int get_grid_size();
void set_grid_size( int );
void set_graphics_scrollbars();

void show_snap_map( Widget, XtPointer, XtPointer )
{
  // figure out if snap is turned on
  // should be 30, 60, 120 or 240 or off

  int what_grid = get_grid_size();
  if ( what_grid == 30 ) EVM_set_radio( snapgridRadioBox, 0 );
  else if ( what_grid == 60 ) EVM_set_radio( snapgridRadioBox, 1 );
  else if ( what_grid == 120 ) EVM_set_radio( snapgridRadioBox, 2 );
  else if ( what_grid == 240 ) EVM_set_radio( snapgridRadioBox, 3 );
  else EVM_set_radio( snapgridRadioBox, 2 );
}

void show_snap_ok( Widget, XtPointer, XtPointer )
{
    int snapx = EVM_get_radio( snapgridRadioBox );

    if ( snapx == 0 ) set_grid_size ( 30 );
    else if ( snapx == 1 ) set_grid_size ( 60 );
    else if ( snapx == 2 ) set_grid_size ( 120 );
    else if ( snapx == 3 ) set_grid_size ( 240 );
    else set_grid_size ( 120 );

    if ( GraphicsFrame == NULL ) return;
    node_list *headx = GraphicsFrame->get_head();
    if ( headx == NULL ) return;
    headx->clear_window();        // clears our favorite subwindows
    headx->draw_list();           // draw whole screen
}

void workspace_map( Widget, XtPointer, XtPointer )
{
  if ( GraphicsFrame == NULL ) return;
  node_list *headx = GraphicsFrame->get_head();
  if ( headx == NULL ) return;

  sCOORD *xco = headx->get_coord();
  if ( xco )
    {
      XmScaleSetValue( workspacesizexScale, xco->vpW() );
      XmScaleSetValue( workspacesizeyScale, xco->vpH() );
    }
}

void workspace_ok( Widget, XtPointer, XtPointer )
{
  if ( GraphicsFrame == NULL ) return;
  node_list *headx = GraphicsFrame->get_head();
  if (headx == NULL ) return;

  int width = 0, height = 0;

  XmScaleGetValue( workspacesizexScale, &width );
  XmScaleGetValue( workspacesizeyScale, &height );

  sCOORD *xco = headx->get_coord();
  if ( xco )
    {
      xco->setLimits ( 0, 0, width, height );
    }
  set_graphics_scrollbars();
  headx->clear_window();
  headx->draw_list();
}

void scale_map( Widget, XtPointer, XtPointer )
{
  // setup scale & toggle
  if ( GraphicsFrame == NULL ) return;
  node_list *headx = GraphicsFrame->get_head();
  if (headx == NULL ) return;

  double cur_value = 0.0;
  sCOORD *xco = headx->get_coord();

  cur_value = xco->sfX(); // current scale factor
  XmScaleSetValue( scaleScale, (int)(cur_value * 10.));
}


void scaleButton_callback(Widget, XtPointer client, XtPointer )
{
   std::intptr_t button = reinterpret_cast<std::intptr_t>(client);
   if ( button == 0 ) XmScaleSetValue( scaleScale, 1 ); // min
   if ( button == 1 ) XmScaleSetValue( scaleScale, 5 );  // 50 %
   if ( button == 2 ) XmScaleSetValue( scaleScale, 10 ); // max
}


void scale_ok( Widget, XtPointer, XtPointer )
{
  if ( GraphicsFrame == NULL ) return;
  node_list *headx = GraphicsFrame->get_head();
  if ( headx == NULL ) return;

  int svalue = 0;

  XmScaleGetValue( scaleScale, &svalue );

  float scaler = (float) svalue / (float) 10 ;
  sCOORD *xco = headx->get_coord();
  if ( xco )
    {
      xco->setScaling( scaler, scaler );
    }

  set_graphics_scrollbars();
  headx->clear_window();
  headx->draw_list();
}



void alignmentgridButton_callback(Widget, XtPointer, XtPointer )
{

}


void workspacesizeScale_callback(Widget, XtPointer, XtPointer )
{

}

void alignmentgridsnap_callback(Widget, XtPointer, XtPointer )
{

}

void alignmentgridScale_callback(Widget, XtPointer, XtPointer )
{

}

void check_tc_assignment_callback( Widget, XtPointer, XtPointer )
{
   SharedMemory::lock shmLock;

   Loadboard* lb = (Loadboard*)EV_CURTP->GetActiveLoadboard();
   TR_DEBUG1( DEVICE_TOOL, BIT_11, 0, "devicetool, check_tc_assignment_callback"
	      " = 0x%X ", lb  );
   if (lb)
     {
        UpdateStatus( "Checking for Duplicate or Null Slot Channel Assignment"
			" (Report in Dataviewer) ..." );
       XFlush( gcm ? gcm->get_display() : DisplayP );

       if( lb->ReportDupTCAssignment() == 1 )
	 UpdateStatus( "Done Checking Slot Channel : There are duplicated "
		       "or null assignments.  Shown in DataViewer." );
       else
	 UpdateStatus( "Done Checking Slot Channel : No duplicated "
		       "assignments." );
     }
   else
     UpdateStatus( "No active Adapterboard, can not check assignments." );

}

//===========================================================================
// fast help implementation callbacks
//===========================================================================


XtIntervalId ShowTimerdb = 0;
XtIntervalId HideTimerdb = 0;

/// pseudo func to get around combo box limitations 7-22-02 VG
// Note : the caller must XmStringFree() the returned compound string.
XmString ComboBoxGetItem ( Widget combobox, int entry_number )
{
  if ( combobox )
    {
      Widget List = XtNameToWidget(combobox, "*List");
      if ( List )
	{
	  XmStringTable choices = NULL; // Note : do NOT free. This means you.
	  int num_choices = 0;
	  XtVaGetValues ( List, XmNitems, &choices, XmNitemCount, &num_choices, NULL );
	  if ( entry_number >= 0 && entry_number < num_choices )
	    {
	      return XmStringCopy ( choices[entry_number] );
	    }
	}
    }
  return NULL;
}


void resetDashBoard()
{
    Widget combo = idashboard->GetWidget( EMV_D_COMBOBOX );
    if ( combo )
    {
        char *got = NULL;
        XmString first = ComboBoxGetItem ( combo, 0 );
        if ( first )
        {
            XmStringGetLtoR ( first, XmSTRING_DEFAULT_CHARSET, &got );
            idashboard->SetMessage ( got, 0 ); // redisplay it, dont enqueue it
            XmStringFree (first);
            XtFree ( got );
        }
    }
}

void resetPopup(fast_help * fhobj)
{
    if ( fhobj )
    {
        Widget pu = fhobj->get_popup_shell();
        if ( pu )
        {
            XtPopdown(pu);
            fhobj->set_current_widget(NULL);
        }
    }
}

// get the comboboxes latest "real" value, and restore it
// if evm_fast_help is adopted, this functionality should
// move into the evm_dashboard.
void TimedHideHelp(XtPointer cdata, XtIntervalId *)
{
    fast_help *fhobj = (fast_help *)cdata;
    resetDashBoard();
    resetPopup(fhobj);
    HideTimerdb = 0; // tell the timer were done
}

void TimedShowHelp(XtPointer cdata, XtIntervalId *)
{
    ShowTimerdb = 0; // tell the timer were done
    fast_help *fhobj = (fast_help *)cdata;
    if (fhobj == NULL)
    {
        return;
    }
    Widget widget = fhobj->get_current_widget();
    if (widget == NULL)
    {
        return;
    }
    const char *str = fhobj->get_help_string (widget);
    if (str && *str && widget && XtIsManaged(widget))
    {
        Widget pu = fhobj->get_popup_shell();
	int where = fhobj->get_help_where(widget);
        if ( pu && (where & FH_POPUP))
        {
            fhobj->set_popup(str);
            XtPopup(pu, XtGrabNone);
        }
        if ( idashboard && (where & FH_STATUS))
        {
            idashboard->SetMessage ( str, 0 ); // display it, dont enqueue it
        }
        if ( where && (idashboard || pu ))
        {
            int duration = fhobj->get_help_duration(widget);
            if ( HideTimerdb>0 ) XtRemoveTimeOut(HideTimerdb);
            HideTimerdb = XtAppAddTimeOut( XtWidgetToApplicationContext(mainWindow),
                                           duration,
                                           (XtTimerCallbackProc)TimedHideHelp,
                                           fhobj);
        }
    }
}

// the callback that can display the fast help message
void fast_help_cb ( Widget widget, XtPointer cdata, XtPointer pEvent)
{
    fast_help *fhobj = (fast_help *)cdata;
    XEvent *event = (XEvent *)pEvent;
    if ( fhobj && widget)
    {
        if ( fhobj->get_enabled() && event)
        {
            Widget pu = fhobj->get_popup_shell();

            // entering or leaving, the previous display is history
            if ( HideTimerdb>0 ) XtRemoveTimeOut(HideTimerdb);
            HideTimerdb = 0; // tell the timer were done

            if ( event->type != EnterNotify )
            {
                if ( ShowTimerdb>0 ) XtRemoveTimeOut(ShowTimerdb);
                ShowTimerdb = 0; // tell the timer were done
                resetDashBoard();
                resetPopup(fhobj);
            }
            else if ( event->type == EnterNotify && (idashboard || pu))
            {
		Window focus_return;
		int revert_to_return;
		XGetInputFocus(XtDisplay(mainWindow), &focus_return, &revert_to_return);
		if (focus_return !=  XtWindow(XtParent(mainWindow)))
                {
                    return;
                }
		const char *str = fhobj->get_help_string (widget);
                if ( str && *str)
                {
                    fhobj->set_current_widget(widget);
                    int duration = fhobj->get_popup_delay();
                    ShowTimerdb = XtAppAddTimeOut( XtWidgetToApplicationContext(mainWindow),
                                                   duration,
                                                   (XtTimerCallbackProc)TimedShowHelp,
                                                   fhobj);
                }
            }
        }
    }
}


//===========================================================================
// fast help implementation callbacks
//===========================================================================


// 100195 05-20-2005 MEM
void toggle_tool_tip( Widget , XtPointer , XtPointer )
{
    fhelp->set_enabled(XmToggleButtonGetState(viewMenuEnableToolTips));
}



//===========================================================================
// For editSerMap Name Finder
//===========================================================================
void editSerMapFinderOKCallback(Widget widget, XtPointer, XtPointer call )
{
  XmSelectionBoxCallbackStruct *acs = (XmSelectionBoxCallbackStruct*)call;
  Widget xlist = XmSelectionBoxGetChild ( widget, XmDIALOG_LIST );
  char *bname = NULL;

  switch ( acs->reason )
  {
    case XmCR_OK:
    case XmCR_APPLY:
    {
        // this section of code handles typed in text strings in the selection dialog
        if (XmStringGetLtoR( acs->value, XmSTRING_DEFAULT_CHARSET, &bname ))
        {
            if (RefSerMapFrame && bname && (bname[0] != '\0'))  // if the name has contents, send it upstream
            {
                SharedMemory::lock shmLock;
                int fr = 0, fc = 0, tr = 0, tc = 0;
                if ( !RefSerMapFrame->SelectedCells(fr, fc, tr, tc) )
                {
                    if ( !RefSerMapFrame->EntryCell(fr, fc) )
                    {
                        RefSerMapFrame->SelectRows( fr, fr );
                    }
                }

                char *str = SHStrDup(bname);
                RefSerMapFrame->StoreCellText(fr, 1, str, 0, NULL);
                delete [] str; str = NULL;
                free (bname);
            }
         }
	 }

     case XmCR_CANCEL:
     default:
         break;
   }
}

//===========================================================================
// fill the serialization map dialog box
//===========================================================================
void editSerMapFinderMapCallback(Widget widget, XtPointer data, XtPointer call )
{
  Loadboard *lb = (Loadboard *)(EV_CURTP->GetActiveLoadboard());
  Widget xlist = XmSelectionBoxGetChild ( widget, XmDIALOG_LIST );
  if (xlist && XmIsList(xlist) && lb )
  {
      SharedMemory::lock shmLock;
      XmListDeleteAllItems(xlist); // clear list
      XmString xmstr = NULL;

      int numSerMaps = lb->NumOfSerMaps();
      // do a 2 pass loop of items, 1st pass add names to the list
      for( int ii = 0 ; ii < numSerMaps; ii++ )
	  {
          UTL_SerMap *sm = lb->GetSerMap(ii);
          if (sm->GetType() != UTL_SerMap::REFERENCE)
          {
              xmstr = XmStringCreateSimple( (char *)(sm->GetName()) );
              XmListAddItem (xlist, xmstr, 0 );
              XmStringFree((XmString)xmstr );
          }
      }
  }
}

static Widget editSerMapFinder = NULL;
//===========================================================================
// spawn the cell sermap finder (this will be contains all sermaps in the active adapterboard)
//===========================================================================
void spawnSerMapFinder(Widget widget, XtPointer data, XtPointer call )
{
  if ( editSerMapFinder == NULL && mainWindow )
  {
      editSerMapFinder = XmCreateSelectionDialog( mainWindow, (String)"editSerMapFinder", NULL, 0 );
      XtAddCallback ( editSerMapFinder, XmNokCallback, (XtCallbackProc)editSerMapFinderOKCallback, NULL );
      XtAddCallback ( editSerMapFinder, XmNmapCallback, (XtCallbackProc)editSerMapFinderMapCallback, NULL );
      XtUnmanageChild ( XmSelectionBoxGetChild ( editSerMapFinder, XmDIALOG_HELP_BUTTON ));
      XtUnmanageChild ( XmSelectionBoxGetChild ( editSerMapFinder, XmDIALOG_APPLY_BUTTON ));
      Widget xlist = XmSelectionBoxGetChild (editSerMapFinder, XmDIALOG_LIST );
      XtVaSetValues( xlist, XmNselectionPolicy, XmSINGLE_SELECT, NULL );  // fix0R the list...
      XmString title = XmStringCreateSimple((char*)"Serialization Map Finder");
      XmString message = XmStringCreateSimple((char*)"Selected Serialization Map");
      XtVaSetValues(editSerMapFinder, XmNdialogTitle, title, XmNselectionLabelString, message, NULL );
      XmStringFree(title);
      XmStringFree(message);
  }

  if (editSerMapFinder)
  {
      if (!XtIsManaged(editSerMapFinder)) // if it is not displayed
          XtManageChild(editSerMapFinder); // bring it up
      else
          XtCallCallbacks( editSerMapFinder, XmNmapCallback, NULL ); // else manually call map callback
  }

}
static void resource_selection_changed_cb(Widget, XtPointer, XtPointer)
{
	if (resourceSelectionBox && XtIsManaged(resourceSelectionBox))
		selectResourceInstrument();
}

void ClearResourceSelection()
{
	Widget xmText = XmSelectionBoxGetChild(resourceSelectionBox, XmDIALOG_TEXT);
	XtRemoveCallback ( xmText, XmNvalueChangedCallback, (XtCallbackProc)resource_selection_changed_cb, NULL );
	XmTextSetString( xmText, (char*)"");
	XtAddCallback ( xmText, XmNvalueChangedCallback, (XtCallbackProc)resource_selection_changed_cb, NULL );

	Widget btOk = XmSelectionBoxGetChild(resourceSelectionBox, XmDIALOG_OK_BUTTON);
	Widget btApply = XmSelectionBoxGetChild(resourceSelectionBox, XmDIALOG_APPLY_BUTTON);
	XtSetSensitive(btOk, False);
	XtSetSensitive(btApply, False);
}


void select_instrument(Widget, XtPointer, XtPointer call)
{
	ClearResourceSelection();

	char *instrument = NULL;
    XmListCallbackStruct *acs = (XmListCallbackStruct *)call;

	XmStringGetLtoR(acs->item, XmSTRING_DEFAULT_CHARSET, &instrument);
	fillSlotChannelLists(instrument);
	XtFree(instrument);
}

static void parse_channel(vector< string >& channelNames, const char *instrument, const char *slotName)
{
    SharedMemory::lock shmLock;
    ev_TesterResourceType res_type =  evX_ResourceType(instrument);
    vector< string > allResourceNames = evX_AllResourceNames( res_type );

	for (vector<string>::const_iterator it = allResourceNames.begin() ; it != allResourceNames.end(); ++it)
	{
		size_t dotPos = (*it).find('.');
		if (dotPos != string::npos)
		{
			string slot( (*it).substr(0,dotPos));
			if ( slotName == slot )
                channelNames.push_back((*it).substr(dotPos + 1));
		}
		else
			channelNames.push_back(*it);
	}
}

static void fillChannelLists(const char *instrument, const char * slot)
{
	if (!instrument || !*instrument || !slot || !*slot)
		return;

	vector< string > channelNames;
	parse_channel(channelNames, instrument, slot);

    XmStringTable    items;
    int              nItems;
    XtVaGetValues (channelList, XmNitems, &items, XmNitemCount, &nItems, NULL);

	if (channelNames.size() == nItems)
	{
		char* channel;
		for (--nItems; nItems >= 0; --nItems)
		{
			if ( XmStringGetLtoR( items[nItems], XmSTRING_DEFAULT_CHARSET, &channel))
			{
				if (channelNames[nItems] != channel)
				{
					XtFree(channel);
					break;
				}

				XtFree(channel);
			}
		}
	}

	if(nItems >= 0)
	{
		ClearResourceSelection();
		XmListDeleteAllItems(channelList);
		addListItems(channelList, channelNames);
	}
}

void select_slot_item( Widget, XtPointer, XtPointer call )
{
	Widget xmText = XmSelectionBoxGetChild(resourceSelectionBox, XmDIALOG_TEXT);

	char *slot = NULL;
    XmListCallbackStruct *acs=(XmListCallbackStruct*)call;
	if (XmStringGetLtoR(acs->item, XmSTRING_DEFAULT_CHARSET, &slot))
	{
		XmString *xmInstrument = NULL;
		int instrumentCount = 0;
		XtVaGetValues (instrumentList, XmNselectedItems, &xmInstrument, XmNselectedItemCount, &instrumentCount, NULL);

		if ( instrumentCount==1 && xmInstrument && xmInstrument[0])
		{
			char *instrument = NULL;
			if ( XmStringGetLtoR( xmInstrument[0], XmSTRING_DEFAULT_CHARSET, &instrument) )
			{
				fillChannelLists(instrument, slot);

				XmString *xmChannel = NULL;
				int channelCount = 0;
				XtVaGetValues (channelList, XmNselectedItems, &xmChannel, XmNselectedItemCount, &channelCount, NULL);

				if ( channelCount==1 && xmChannel && xmChannel[0])
				{
					char *channel = NULL;
					if ( XmStringGetLtoR( xmChannel[0], XmSTRING_DEFAULT_CHARSET, &channel) )
					{
						XtRemoveCallback ( xmText, XmNvalueChangedCallback, (XtCallbackProc)resource_selection_changed_cb, NULL );

						if ( strcmp(slot,"-"))
						{
							char resource[80]={0};

							sprintf(resource,"%s.%s", slot, channel);
							set_motif_text( xmText, resource );
						}
						else
							set_motif_text( xmText, channel );

						XtFree(channel);

						Widget btOk = XmSelectionBoxGetChild(resourceSelectionBox, XmDIALOG_OK_BUTTON);
						Widget btApply = XmSelectionBoxGetChild(resourceSelectionBox, XmDIALOG_APPLY_BUTTON);
						XtSetSensitive(btOk, True);
						XtSetSensitive(btApply, True);

						XtAddCallback ( xmText, XmNvalueChangedCallback, (XtCallbackProc)resource_selection_changed_cb, NULL );
					}
				}
				XtFree(instrument);
			}
		}
		XtFree(slot);
	}
}

void select_channel_item( Widget, XtPointer, XtPointer call )
{
	Widget xmText = XmSelectionBoxGetChild(resourceSelectionBox, XmDIALOG_TEXT);
    char *channel = NULL;
    XmListCallbackStruct *acs=(XmListCallbackStruct*)call;

	if ( XmStringGetLtoR(acs->item, XmSTRING_DEFAULT_CHARSET, &channel) )
	{
		XmString *xmSlot;
		int slotCount = 0;
		XtVaGetValues (slotList, XmNselectedItems, &xmSlot, XmNselectedItemCount, &slotCount, NULL);

		if ( slotCount==1 && xmSlot && xmSlot[0])
		{
			char *slot = NULL;
			if (XmStringGetLtoR( xmSlot[0], XmSTRING_DEFAULT_CHARSET, &slot))
			{
                XtRemoveCallback ( xmText, XmNvalueChangedCallback, (XtCallbackProc)resource_selection_changed_cb, NULL );

				if ( strcmp(slot,"-") )
				{
					char resource[80]={0};

					sprintf(resource,"%s.%s", slot, channel);
					set_motif_text( xmText, resource );
				}
				else
					set_motif_text( xmText, channel );

				XtFree(slot);

				Widget btOk = XmSelectionBoxGetChild(resourceSelectionBox, XmDIALOG_OK_BUTTON);
				Widget btApply = XmSelectionBoxGetChild(resourceSelectionBox, XmDIALOG_APPLY_BUTTON);
				XtSetSensitive(btOk, True);
				XtSetSensitive(btApply, True);

                XtAddCallback ( xmText, XmNvalueChangedCallback, (XtCallbackProc)resource_selection_changed_cb, NULL );
			}
		}
		XtFree(channel);
	}
}

void manage_sheettschDialog() // LTXtr12690 in LTXtr12692, 9-16-97 VG
{
    if ( ! XtIsRealized(resourceSelectionBox) ) {
        XtUnmanageChild(XmSelectionBoxGetChild(resourceSelectionBox, XmDIALOG_HELP_BUTTON));
        XtManageChild(XmSelectionBoxGetChild(resourceSelectionBox, XmDIALOG_APPLY_BUTTON));
        XtAddEventHandler ( resourceSelectionBox, StructureNotifyMask, False,
                            (XtEventHandler)resize_handler, (XtPointer)NULL );

        Widget textw = XmSelectionBoxGetChild( resourceSelectionBox, XmDIALOG_TEXT);
        if ( textw )
            XtAddCallback ( textw, XmNvalueChangedCallback, (XtCallbackProc)resource_selection_changed_cb, NULL );
    }

    setResourceSelBoxText();
    XtManageChild(resourceSelectionBox);
}


