////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1993 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#include <view_frame.hxx>
#include "tool_frames.hxx"
#include "FlowSheet.hxx"
#include "CalibrationSheet.hxx"
#include "SpecSheet.hxx"

static char scell_paste[2048]; // 2-15-95 VG
Widget CalNameSelection = NULL; // 2-15-95 VG
Widget xcal_finder = NULL;
Widget xcat_finder = NULL;

extern Time delta_click;
extern EV_Comm *ide_comm;
extern EV_Comm *bin_comm;
extern void manage_nodecal();
extern CalObjectDlog * calSelectionDialog;
extern MajorIdDlog * majorIdDlog;

extern int_resource *ViewState;

extern EVO_SubFlow *get_selected_subflow();

void spawn_cat_selector ( EVO_Spec *spec ); // LTXtr06543 6-26-96 VG
void spawn_calname_selector(); // 2-16-95 VG
void backup_subflow();  // 2-7-95 VG
void AlertStatus ( char* string ); //86643 5/12/2004 VG
int first_expose = False;


xbin::xbin( COORD *system, Gcm *GCm ) : bgo_frame ( system, GCm  )
{
        setType ( BGO_FRAME_TYPE + 12  );
        setFont ( GCM_FONT_1 );
        identity[ TEXT_COLOR ] =   0;
        identity[ BORDER_COLOR ] = 0;
        identity[ RO_COLOR ] =     1;
        identity[ SELECT_COLOR ] = 1;
        identity[ ERROR_COLOR ] =  1;
}

void xbin::resetSafe()
{
    identity[BGO_SAFE] = False;       // make bgo undisplayable
    identity[BGO_SELECT_DISABLE] = 0; // not disabled
    identity[BGO_SELECT] = 0;         // unselected
    setName(NULL); // LTXun10236 category string field truncated
    identity[BGO_RBFLAG] = 0;  // 2-14-94 VG, happy birthday to me?
}

void xbin::display (int x_entry, int y_entry )    // final displayer in chain
{
    if ( identity[BGO_SAFE] == False ) return;  // turn off bgo

    if( !Cso->swid ) return;   // not yet...

    Rect[0].x = x_entry;
    Rect[0].y = y_entry;
    Rect[0].width = Cso->sX(identity[BGO_EX]) + 1;
    Rect[0].height = Cso->sY(identity[BGO_EY]) + 1;         // calculate extents at this scale

    XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(4), 0, 0, Rect, 1, Unsorted );

    if ( identity[BGO_SELECT_DISABLE] > 0 )
    {
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_SELECT_DISABLE] ) );
        XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[TEXT_COLOR] ) );
    }
    else if ( identity[BGO_SELECT] == 1 )
    {
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( GCM_CELL_SELECT  ) );
        XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[TEXT_COLOR] ) );
    }
    else
    {
        XClearArea ( Gcmo->get_display(), Cso->swid, x_entry, y_entry, Rect[0].width, Rect[0].height, False );
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[TEXT_COLOR] ) );
    }

    if ( getName ())// buffer[0] != '\0' )
    {
        Gcmo->change_font_in_gc ( identity[BGO_FONT], 4 );   // change font in GC3
        XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
                      x_entry+4,  y_entry + Rect[0].height - Gcmo->get_font_descent( identity[BGO_FONT] ) - 3,
	getName(), strlen(getName()) ); //  buffer, strlen(buffer) );
    }

    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BORDER_COLOR] ) ); //  bottom shadow
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
                Rect[0].x,
                Rect[0].y+Rect[0].height-2,
                Rect[0].x+Rect[0].width-2,
                Rect[0].y+Rect[0].height-2 );// bottom side
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
                Rect[0].x+Rect[0].width-2,
                Rect[0].y,
                Rect[0].x+Rect[0].width-2,
                Rect[0].y+Rect[0].height-2 );// Right side
}

//
//    #     #   ###   ####### #     #         ####### ######     #    #     # #######
//    #     #    #    #       #  #  #         #       #     #   # #   ##   ## #
//    #     #    #    #       #  #  #         #       #     #  #   #  # # # # #
//    #     #    #    #####   #  #  #         #####   ######  #     # #  #  # #####
//     #   #     #    #       #  #  #         #       #   #   ####### #     # #
//      # #      #    #       #  #  #         #       #    #  #     # #     # #
//       #      ###   #######  ## ##  ####### #       #     # #     # #     # #######
//
//       #
//      # #    #####   #####
//     #   #   #    #  #    #
//    #     #  #    #  #    #
//    #######  #####   #####
//    #     #  #       #
//    #     #  #       #
//
//

#ifndef _evm_noname_hxx_
#endif
#include <stdlib.h>
#include <string.h>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <Xm/Xm.h>
#include <Xm/PushB.h>
#include <Xm/ToggleB.h>
#include <Xm/CascadeBG.h>
#include <Xm/RowColumn.h>
#include <Xm/Label.h>
#include <Xm/Separator.h>
#include <Xm/CascadeB.h>

extern Gcm *gcm;

//Initialize sheets SPR143463 LM 27.08.2013
SpreadSheet * spreadsheet = NULL;
ResultsSheet * resultsheet = NULL;
CalibrationSheet * calsheet = NULL;
SpecSheet * specsheet = NULL;
evm_multimenu *menu_control_sheet;

//Initialize sheets SPR143463 LM 27.08.2013
void initialize_sheet()
{
   //TR_DEBUG1( FLOW_TOOL,BIT_2,0,"initialize_sheet() enter --> window id = 0x%X", XtWindow(sheetDrawingArea) );
   Arg args[256];
   Cardinal ac = 0;

   XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, commandText); ac++;
   spreadsheet = new SpreadSheet(spreadspreadsheet, gcm, args, ac);
   resultsheet = new ResultsSheet(resultsspreadsheet, gcm, args, ac);
   calsheet = new CalibrationSheet(calibrationspreadsheet, gcm, args, ac);
   specsheet = new SpecSheet(specspreadsheet, gcm, args, ac);

   TR_DEBUG0( FLOW_TOOL,BIT_2,0,"initialize_sheet() exit" );
}

//SPR143463 LM 27.08.2013
// if a flow node row is selected, then return True,
// otherwise return False.
Boolean checkCellSelected()
{
  Boolean nodeSelected = False;
  int ss_row = -1, ss_col = -1, tr = -1, tc = -1;

  if (calsheet && ViewState->GetValue() == CALIBRATION_FRAME)
  {
    if ( calsheet->SelectedCells( ss_row, ss_col, tr, tc ) )
    {
       	// no one is selected... try to select the entry cell
       	if ( calsheet->EntryCell ( ss_row, ss_col ) )
	{
       	   if (calsheet->get_subflow_flownode( ss_row - 1))
    	   {
              nodeSelected = True;
    	   }
	}
    }
  }
  return nodeSelected;
}

//SPR143463 LM 27.08.2013
EVO_FlowNode * get_selected_sheet_fn()
{
      SharedMemory::lock shmLock;
      int ss_row = -1, ss_col = -1, tr = -1, tc = -1;

      if (calsheet && ViewState->GetValue() == CALIBRATION_FRAME)
      {
        if ( calsheet->SelectedCells( ss_row, ss_col, tr, tc ) )
        {
            // no one is selected... try to select the entry cell
            if ( calsheet->EntryCell ( ss_row, ss_col ) )
            {
            	EVO_FlowNode * fn = calsheet->get_subflow_flownode ( ss_row - 1);
            	if (fn)
            	{
                   return fn;
            	}
            }
	}
     }
     return NULL;
}

//SPR143463 LM 27.08.2013
const char * get_selected_sheet_cal()
{
      SharedMemory::lock shmLock;
      int ss_row = -1, ss_col = -1, tr = -1, tc = -1;

      if (calsheet && ViewState->GetValue() == CALIBRATION_FRAME)
      {
          if ( calsheet->SelectedCells( ss_row, ss_col, tr, tc ) )
          {
            // no one is selected... try to select the entry cell
            if ( calsheet->EntryCell ( ss_row, ss_col ) )
            {
               EVO_FlowNode * fn = calsheet->get_subflow_flownode ( ss_row - 1 );
               if (fn)
               {
                   EVO_Calibration *calobj = fn->GetCalObj();
                   if (calobj)
				   {
					   calsheet->SetCellText(ss_row, ss_col, calobj->GetDisplayName());
					   return calobj->GetDisplayName();
				   }
               }
            }
	 }
    }
    return NULL;
}

//SPR143463 LM 27.08.2013
void got_command ( const char *string )
{
   int fromRow= 0, fromCol= 0;
   EVO_SubFlow * cur_obj = get_selected_subflow();
   if ( ViewState->GetValue() == PORT_FRAME )  // 4-4-94 VG, happy brithday dad.
   {
      if (spreadsheet->EntryCell(fromRow, fromCol) )
      {
	spreadsheet->set_string(fromRow - 2, fromCol, string); //SPR152035 25.02.2014 Lidia
	set_motif_text ( commandText, spreadsheet->get_string ( fromRow - 1, fromCol, ev_ShowExpr ) );
	move_insert_position( commandText );
	spreadsheet->RefreshAll(cur_obj);
     }
   }
   else if ( ViewState->GetValue() == RESULTS_FRAME )  // 4-4-94 VG, happy brithday dad.
   {
      if (resultsheet->EntryCell(fromRow, fromCol) )
      {
       	resultsheet->set_string(fromRow - 1, fromCol, string);
	set_motif_text ( commandText, resultsheet->get_string ( fromRow - 1, fromCol, ev_ShowExpr ) );
	move_insert_position( commandText );
	resultsheet->RefreshAll(cur_obj);
      }

   }
   else if ( ViewState->GetValue() == CALIBRATION_FRAME )  // 4-4-94 VG, happy brithday dad.
   {
      if (calsheet->EntryCell(fromRow, fromCol) )
      {
	calsheet->set_string(fromRow - 1, fromCol, string);
	set_motif_text ( commandText, calsheet->get_string ( fromRow - 1, fromCol, ev_ShowExpr ) );
	move_insert_position( commandText );
	calsheet->RefreshAll(cur_obj);
      }
   }
   else if ( ViewState->GetValue() == SPEC_FRAME )  // 4-4-94 VG, happy brithday dad.
   {
      if (specsheet->EntryCell(fromRow, fromCol) )
      {
	specsheet->set_string(fromRow - 1, fromCol, string);
	set_motif_text ( commandText, specsheet->get_string ( fromRow - 1, fromCol, ev_ShowExpr ) );
	move_insert_position( commandText );
	specsheet->RefreshAll(cur_obj);
      }
   }
}


void ok_sscalfile_callback ( Widget, XtPointer, XtPointer call )
{
   char *string = NULL;
   XmSelectionBoxCallbackStruct *calldata = ( XmSelectionBoxCallbackStruct *)call;
   if ( XmStringGetLtoR ( calldata->value, XmSTRING_DEFAULT_CHARSET, &string ) )
   {
       TR_DEBUG1 ( FLOW_TOOL, BIT_26, 0, "ok_sscalfile_callback (%s)", string );
       got_command ( string );
       XtFree ( (char*)string );
   }
}

void spawn_cat_selector ( EVO_Spec *spec )
{
    SharedMemory::lock shmLock;
    char_list_xt *Items = NULL;
    int cats, num = 1, count = 0;
    char buffer[512];

    if ( xcat_finder == NULL )
    {
        xcat_finder = XmCreateSelectionDialog( main_window, (String)"categorySelection", NULL, 0 );
        XtAddCallback ( xcat_finder, XmNokCallback, (XtCallbackProc)ok_sscalfile_callback, NULL );
        XtUnmanageChild ( XmSelectionBoxGetChild ( xcat_finder, XmDIALOG_HELP_BUTTON ));
        XtUnmanageChild ( XmSelectionBoxGetChild ( xcat_finder, XmDIALOG_APPLY_BUTTON ));
    }
    Widget xlist = XmSelectionBoxGetChild ( xcat_finder, XmDIALOG_LIST );
    XmListDeleteAllItems ( xlist );
    Widget xtext = XmSelectionBoxGetChild ( xcat_finder, XmDIALOG_TEXT );
    XmTextSetString ( xtext,(char *) "" );
    if ( spec )
    {
        num = spec->NumberOfCategories();
        Items = new char_list_xt ( num, 512 );
        for ( cats=0; cats<num; cats++ )
        {
            if ( spec->GetCategoryName(cats) && spec->GetDisplayName() ) // anonymous cats in LS245 !!! 10-19-93 VG
            {                                             // the "new" way, 3-17-94 VG
                sprintf ( buffer, "%s.%s", EV_NS( spec->GetDisplayName()), EV_NS(spec->GetCategoryName(cats) ));
                Items->set_entry(count++, buffer );
            }
        }
        Items->sort_list();
        XmListAddItems ( xlist, Items->create_string_table(), count, 0 );
        delete Items;
        Items = NULL;
    }
    XtManageChild ( xcat_finder );
}

void spawn_calname_selector() // 2-16-95 VG
{
    manage_nodecal();
     //xcal_finder = enVision_object_list ( xcal_finder, main_window, EV_CALIBRATION,
      //    (XtCallbackProc)ok_sscalfile_callback, NULL, "xCal_enVisionObjectDialog" ); //88916

//      if ( CalNameSelection == NULL )
//      {
//         CalNameSelection  = XmCreateSelectionDialog( main_window, "calNameSelection", NULL, 0 );
//         XtAddCallback ( CalNameSelection, XmNokCallback, (XtCallbackProc)ok_sscalfile_callback, NULL );
//         XtAddCallback ( CalNameSelection, XmNmapCallback, (XtCallbackProc)caltable_map_callback, (XtPointer)NULL );
//         XtUnmanageChild ( XmSelectionBoxGetChild ( CalNameSelection, XmDIALOG_HELP_BUTTON ));
//         XtUnmanageChild ( XmSelectionBoxGetChild ( CalNameSelection, XmDIALOG_APPLY_BUTTON ));
//         XtManageChild ( CalNameSelection );  // make the selection dialog box show up.
//      }
//      else
//      if ( XtIsManaged (CalNameSelection) )
//          XtCallCallbacks ( CalNameSelection, XmNmapCallback, NULL );  // call map callback
//       else XtManageChild (CalNameSelection);
}

