////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1995 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
#define ADDIT_COLS  14
#define ADDIT_ROWS  25
#define GUESSED_MAX 80
#define MAXED_DATA  44


#include <unistd.h>
#ifndef _tool_frames_hxx_
#endif
#include <tool_globals.hxx>
#include "include/motif_common.hxx"
#include <DoubleClick.hxx>
#include <Xm/SelectioB.h>
#include <Xm/CutPaste.h>
#include <sstream>
#include "ToolManager.h"
using namespace LTXC::GUI;

ToolManager::LaunchPoint GetCharToolLaunchPoint()
{
    ToolManager * manager = ToolManager::GetInstance();
    if (!manager)
        throw std::runtime_error("No tool manager");
    
    manager->LoadConfigFiles();
    try
    {
        return manager->GetLaunchPoints("char_tool_launcher").front();
    }
    catch (std::exception &)
    {
    }
    return ToolManager::LaunchPoint("","","","","");
}

ToolManager::LaunchPoint myCharToolLaunchPoint = GetCharToolLaunchPoint();

extern Gcm *gcm;
extern EV_Comm *expr_comm;
extern spec_frame *spec_obj;
void set_watch_cursor();
void autogen_mask(); // when you dont have one and you need one... 5-25-95 VG
void autogen_spec(); // when you dont have one and you need one... 5-25-95 VG
void dump_mask_callback(Widget, XtPointer, XtPointer); 

static char paste_buffer[4096];
static int copy_locale = -1, paste_locale = -1; // LTXtr04832 no category copy anymore.
static Widget cat_finder = NULL, inh_from = NULL;
static Widget name_dialog = NULL;
void UpdateStatus ( const char* string ); //86643 5/12/2004 VG 
void AlertStatus ( const char* string ); //86643 5/12/2004 VG

void inherited_from ( const char *inh_string ) // 6-21-99 VG 
{
  Arg args[12];
  Cardinal argcnt;
  
  if ( inh_from == NULL )
    {
      argcnt = 0;
      //   XtSetArg(args[argcnt], XmNdialogTitle, xmstr[0] ); argcnt++;
      inh_from = XmCreatePromptDialog ( main_window,
					(String)"inhFromBox",
					args,
					argcnt);
      XtUnmanageChild(XmSelectionBoxGetChild( inh_from, XmDIALOG_HELP_BUTTON));
      XtUnmanageChild(XmSelectionBoxGetChild( inh_from, XmDIALOG_CANCEL_BUTTON));
      XtUnmanageChild(XmSelectionBoxGetChild( inh_from, XmDIALOG_SELECTION_LABEL ));
      Widget text = XmSelectionBoxGetChild( inh_from, XmDIALOG_TEXT);
      XmTextSetString ( text, (char *)inh_string );
    }
  else
    {
      Widget text = XmSelectionBoxGetChild( inh_from, XmDIALOG_TEXT);
      XmTextSetString ( text, (char *)inh_string );
    }
  XtManageChild ( inh_from );  // make the selection dialog box show up.
}

void inherit_the_cat(Widget, XtPointer, XtPointer call)
{
  TR_DEBUG0 ( SPEC_TOOL, BIT_22, 0, "found_cat()");
  XmSelectionBoxCallbackStruct *acs = ( XmSelectionBoxCallbackStruct *)call;
  char *string = NULL;
  int row = -1, ui_col = -1;
  
  if ( XmStringGetLtoR ( acs->value, XmSTRING_DEFAULT_CHARSET, &string ) )
    {   // have string
      bgo_frame *selectedBgo = NULL;
      selectedBgo = spec_obj->getSelectedBgo();
      if ( selectedBgo ) // where are we ?
	{
	  SharedMemory::lock shmLock;
	  ui_col = spec_obj->getSelectCol(); // get local column number
	  EVO_Spec *specs = (EVO_Spec*)spec_obj->get_spec_ptr();
	  if (!specs) return; // nothing loaded and we will just crash
          int col =  spec_obj->ui_to_object_col ( ui_col );
	  int cat_num = specs->GetCategoryNumber( col ); // convert to cat number
	  const char *this_cat = specs->GetCategoryName( cat_num ); // convert to str
	  if ( specs->InheritCategory( string, this_cat ) ) // inherit !
	    {
	      spec_obj->update();
	      spec_obj->draw_list();
	    }
	}
      if (string) XtFree ( string );
    }
}

void get_name_string(Widget, XtPointer, XtPointer call)
{
  TR_DEBUG0 ( SPEC_TOOL, BIT_22, 0, "get_name_string()");
  XmSelectionBoxCallbackStruct *acs = ( XmSelectionBoxCallbackStruct *)call;
  char* string_new = NULL;
  int our_row = -1, our_col = -1;

  if ( XmStringGetLtoR ( acs->value, XmSTRING_DEFAULT_CHARSET, &string_new ) )
    {   // have string
      bgo_frame *selectedBgo = NULL;
      selectedBgo = spec_obj->getSelectedBgo();
      if ( selectedBgo ) // somewhere TO paste
	{
	  our_row = spec_obj->getSelectRow();
	  our_col = spec_obj->getSelectCol();
	  spec_obj->set_text( our_row, our_col, string_new ); // tell the datasource
	  spec_obj->sent_to_cmdline ( string_new );
	  spec_obj->update();
	  spec_obj->draw_list();
	}
    }
  if (string_new) XtFree ( string_new );
}

void map_cat(Widget widget, XtPointer, XtPointer )
{
  TR_DEBUG0 ( SPEC_TOOL, BIT_22, 0, "map_cat()");
  int num = 0, cats = 0, got = 0;                
  char_list_xt *Items = NULL; 
  Widget cat_names = XmSelectionBoxGetChild ( widget, XmDIALOG_LIST );
  EVO_Spec *specs = (EVO_Spec*)spec_obj->get_spec_ptr();
  
  if ( specs == NULL )
    {
      XmListDeleteAllItems ( cat_names );
    }
  else
    {      
      SharedMemory::lock shmLock;
      cats = specs->NumberOfCategories(); // num of cats
      XmListDeleteAllItems ( cat_names );
      if ( cats > 0 )
	{
	  Items = new char_list_xt ( num, OBJECT_NAME_LENGTH );
	  for ( num=0; num<cats; num++)
	    {
	      if ( specs->GetCategoryName(num) != NULL )
		{
		  Items->set_entry ( got,  specs->GetCategoryName(num)  );
		  got++;
		}
	    }
	  XmStringTable table = Items->create_string_table();
	  XmListAddItems ( cat_names, table, got, 1 ); 
	  delete Items; // destroy transport data structures
	}
    }
}

void manage_cat_finder() 
{
   TR_DEBUG0 ( SPEC_TOOL, BIT_10, 0, "manage_cat_finder()" );
   if ( cat_finder == NULL ) // create selection box if not initialized, otherwise just show it.
   {
     cat_finder = XmCreateSelectionDialog( main_window, (String)"catFinderBox", NULL, 0 );
       XtAddCallback ( cat_finder, XmNokCallback, (XtCallbackProc)inherit_the_cat, NULL );
       XtAddCallback ( cat_finder, XmNmapCallback, (XtCallbackProc)map_cat, NULL );
       XtUnmanageChild ( XmSelectionBoxGetChild (  cat_finder, XmDIALOG_SELECTION_LABEL ));  
       XtUnmanageChild ( XmSelectionBoxGetChild (  cat_finder, XmDIALOG_TEXT )); 
       XtUnmanageChild ( XmSelectionBoxGetChild (  cat_finder, XmDIALOG_HELP_BUTTON ));
       XtUnmanageChild ( XmSelectionBoxGetChild (  cat_finder, XmDIALOG_APPLY_BUTTON ));
   }
   if ( XtIsManaged (cat_finder) )
     XtCallCallbacks (  cat_finder, XmNmapCallback, NULL );
   else
     XtManageChild (cat_finder );  // make the selection dialog box show up.
}


void copy_min_typ_max ( EVO_Spec *spec, int from_cat, int to_cat ) // LTXtr04832 no category copy anymore.
{
    if ( spec )
    {
        if(from_cat < 0) 
        {
           // Nothing to paste
          AlertStatus( "No category has been copied. Nothing to paste");
          return;
        }

        SharedMemory::lock shmLock;
        int mtm, prm, maxprm, real_from_cat = -1;
        EVO_Parameter *param = NULL;
        Expr *txexpr = NULL, *dxexpr = NULL;
        
        if ( to_cat <= from_cat ) real_from_cat = from_cat + 1;
        else real_from_cat = from_cat; 
        
        TR_DEBUG4( SPEC_TOOL, BIT_16, 0,
                   "copy_min_typ_max( 0x%X, %d, %d ) real from cat = %d",
                   spec, from_cat, to_cat, real_from_cat );
        
        spec->InsertCategory ( to_cat );  // make pasteed category
        
        maxprm = spec->NumberOfParameters(); 
        for ( prm = 0; prm < maxprm; prm ++ ) // do the deed
        {
            param = spec->GetParameter( prm );
            if ( param )
            {
                TR_DEBUG2 ( SPEC_TOOL, BIT_16, 0,
                            "copy_min_typ_max() doing param[%d] %s", prm, param->GetName() );
                for ( mtm=0; mtm<3; mtm++ ) // do min, typ, max, i.e. mtm, not Mary Tyler Moore...
                {
                    txexpr = param->GetExpr( EVO_Spec::GetMinIndex(real_from_cat)+mtm );
                    if ( txexpr != NULL )
                    {
                        dxexpr = param->AllocExpr(EVO_Spec::GetMinIndex(to_cat)+mtm );
                        TR_DEBUG3 ( SPEC_TOOL, BIT_16, 0,
                                    "copy_min_typ_max() send expr[%d] %s to col %d",
                                    EVO_Spec::GetMinIndex(real_from_cat)+mtm,
                                    txexpr->DisplayCell(ev_ShowExpr),
                                    EVO_Spec::GetMinIndex(to_cat)+mtm
                            );
                        dxexpr->Change( txexpr->DisplayCell(ev_ShowExpr) );
                    }
                }
            }
        }
    }
}



////  #####                          ######
//// #     #  #####   ######   ####  #     #   ####    ####
//// #        #    #  #       #    # #     #  #    #  #    #
////  #####   #    #  #####   #      ######   #       #    #
////       #  #####   #       #      #     #  #  ###  #    #
//// #     #  #       #       #    # #     #  #    #  #    #
////  #####   #       ######   ####  ######    ####    ####

void SpecBgo::resetSafe()
{
   identity[BGO_SAFE] = False;       // make bgo undisplayable
   identity[BGO_SELECT_DISABLE] = 0; // not disabled
   identity[BGO_SELECT] = 0;  // unselected
   identity[SPEC_BGO_MODE] = 0;  
   identity[SPEC_BGO_SPECIAL] = 0;  
   identity[SPEC_BGO_TRIANGLE] = 0;  
   identity[SPEC_BGO_MINTYPMAX] = BGO_QUERY; // un"typed"
   setColors ( 4, 0 );
   labelString ( NULL );
}

void SpecBgo::display ( int x_entry, int y_entry )
{
    if ( identity[BGO_SAFE] == False ) return;  // turn off bgo

    Rect[0].x = x_entry;
    Rect[0].y = y_entry;
    Rect[0].width = Cso->sX(identity[BGO_EX]) + 1; 
    Rect[0].height = Cso->sY(identity[BGO_EY]) + 1;         // calculate extents at this scale

    XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(4), 0, 0, Rect, 1, Unsorted ); 

    if ( identity[BGO_SELECT_DISABLE] > 0 )   // Its a read only cell
    {
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(identity[BGO_SELECT_DISABLE] ) );  // ro color
        XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
    }
    else if ( identity[BGO_SELECT] > 0 )   // its a selected cell
    { 
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( GCM_CELL_SELECT ) ); 
        XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
    }
    else if ( identity[BGO_BG] > 0 )   // its a colorized cell
    { 
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_BG] ) ); // mask, etc.
        XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
    }
    else // its a uncolored cell 
        XClearArea ( Gcmo->get_display(), Cso->swid, x_entry, y_entry, Rect[0].width, Rect[0].height, False );

    //if ( identity[BGO_SELECT] > 0 )   // its a selected cell
       XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_FG] ) );  
     //else XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_FG]) );  // normal text color

    Gcmo->change_font_in_gc ( identity[BGO_FONT], 4 );   // change font in GC3
    if ( identity[SPEC_BGO_MINTYPMAX] < BGO_QUERY ) //   double text mode for labels, cat/subcats
    {
        if ( identity[SPEC_BGO_MINTYPMAX] == (int)EVO_Parameter::MINIMUM ) //draw min on bottom
            XDrawString ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(4),  // subcat name
                          x_entry+4, y_entry + Rect[0].height-Gcmo->get_font_descent( identity[BGO_FONT] ) -3 ,
                          "Min", 3 );
        if ( identity[SPEC_BGO_MINTYPMAX] == (int)EVO_Parameter::TYPICAL ) //draw typ on bottom
        {
            XDrawString ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(4),  // subcat name
                          x_entry+4, y_entry + Rect[0].height-Gcmo->get_font_descent( identity[BGO_FONT] ) -3 ,
                          "Typ", 3 );
            XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),   // typ bgo - draw cat name at top. 
                      x_entry + 6, y_entry + 6 + Gcmo->get_font_height( identity[BGO_FONT] ), 
                      buffer, strlen(buffer) );
        }
        if ( identity[SPEC_BGO_MINTYPMAX] == (int)EVO_Parameter::MAXIMUM ) //draw max on bottom
            XDrawString ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(4),  // subcat name
                          x_entry+4, y_entry + Rect[0].height-Gcmo->get_font_descent( identity[BGO_FONT] ) -3 ,
                          "Max", 3 );
    }
    else if ( buffer[0] != '\0' )
    {
        XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
                      x_entry+4, y_entry + Rect[0].height-Gcmo->get_font_descent( identity[BGO_FONT] ) -3 , 
                      buffer, strlen(buffer) ); 
    }
    else if ( BGOName != NULL )
    {
        XDrawString ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(4), // X params
                      x_entry + 6, y_entry + Rect[0].height - 6, 
                      BGOName, strlen(BGOName) );  // text
    }

    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( EXPR_DISP_COLOR) ); //special color
    if ( identity[SPEC_BGO_TRIANGLE] > 0  )  // corner triangle visual indcator...
    {
        XPoint arrow[4];
        arrow[0].x = Rect[0].x+1;   arrow[0].y = Rect[0].y+1; // the point
        arrow[1].x = Rect[0].x+11;  arrow[1].y = Rect[0].y+1;
        arrow[2].x = Rect[0].x+1;   arrow[2].y = Rect[0].y+10;
        arrow[3].x = arrow[0].x;    arrow[3].y = arrow[0].y;
        XFillPolygon ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), (XPoint*)arrow, 3, Convex, CoordModeOrigin ); 
    }

    if ( identity[SPEC_BGO_SPECIAL] > 0 )  // "special_display" from exprTool
    {
        int off = 2;
        XDrawRectangle (Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
                        Rect[0].x + off,  Rect[0].y + off,  Rect[0].width - (3*off), Rect[0].height - (3*off) );
    }

    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( GCM_CELL_BORDER) ); // border color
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
   if ( identity[SPEC_BGO_MINTYPMAX] == MAXED_DATA ||  identity[SPEC_BGO_MINTYPMAX] == (int)EVO_Parameter::MAXIMUM ) // draw double max line 12-3-96 VG
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
                Rect[0].x+Rect[0].width-4, 
                Rect[0].y, 
                Rect[0].x+Rect[0].width-4, 
                Rect[0].y+Rect[0].height-2 );// Right side  
}

////  #####  ######  #######  #####          ####### ######     #    #     # #######
//// #     # #     # #       #     #         #       #     #   # #   ##   ## #
//// #       #     # #       #               #       #     #  #   #  # # # # #
////  #####  ######  #####   #               #####   ######  #     # #  #  # #####
////       # #       #       #               #       #   #   ####### #     # #
//// #     # #       #       #     #         #       #    #  #     # #     # #
////  #####  #       #######  #####  ####### #       #     # #     # #     # #######

spec_frame::spec_frame ( Gcm *lgcm, Widget da, Widget vsb, Widget hsb, Widget cmd ) // constructor
   : matrix_frame(),
     col_minus1( 0 ),
     col_minus2( 0 ),
     col_minus3( 0 ),
     col_minus4( 0 ),
     col_minus5( 0 ),
     col_minus6( 0 ),
     ena_minus1( True ),
     ena_minus2( True ),
     ena_minus3( True ),
     ena_minus4( True ),
     ena_minus5( True ),
     ena_minus6( True ),
     local_transaction( 0 ),
     last_display_category( -100 ),
     commandLine( cmd ),
     vScroll( vsb ),
     hScroll( hsb ),
     dArea( da ),
     menu_control( NULL ),
     local_spec( NULL ),  // spec object pointer
     local_mask( NULL ),  // mask object pointer
     local_site( 0 ),
     show_min_cat( True ),
     show_typ_cat( True ),
     show_max_cat( True ),
     map_len( 128 ),
     ui_col_map( NULL )
{
    TR_DEBUG0( SPEC_TOOL,BIT_16,0,"spec_frame::spec_frame()");
    default_height =(int)( lgcm->get_font_height(GCM_FONT_1 ) * 1.9);
    if( user_heights ) delete[] user_heights;
    user_heights = NULL;
    heights_length = 0; 
    default_width = 70;
    if( user_widths ) delete[] user_widths;
    user_widths = NULL;
    widths_length = 0; 
    if ( da )
    {
        Dimension width, height;
        XtVaGetValues ( da, XmNwidth, &width, XmNheight, &height, NULL );
        local_coord = new iCOORD;
        local_coord->swid = XtWindow(da);
        local_coord->setScaling ( 1.0, 1.0 ); // scaling
        local_coord->setLimits ( 0, 0, width*3, height*3 );   
        local_coord->setViewportOrigin ( 0, 0 ); 
        local_coord->setViewportExtents ( width, height );  
    }
    setBgoPointers ( local_coord, lgcm, None );
    setWidth( TOOL_PARAM_COL, 80 );
    setWidth( TOOL_COMMENT_COL, 120);
    setWidth( TOOL_SELECT_COL, 61);
    setWidth( TOOL_MEASURED_COL, 66);
    setWidth( TOOL_MINC_COL, 68);
    setWidth( TOOL_MAXC_COL, 64);
    setHeight( TOOL_HEADER_ROW, 40);
    XtAddCallback ( vsb, XmNvalueChangedCallback, (XtCallbackProc)spec_frame::scroll_vert, (XtPointer)this );
    XtAddCallback ( vsb, XmNdragCallback,         (XtCallbackProc)spec_frame::scroll_vert, (XtPointer)this );
    XtAddCallback ( hsb, XmNvalueChangedCallback, (XtCallbackProc)spec_frame::scroll_horiz,(XtPointer)this );
    XtAddCallback ( hsb, XmNdragCallback,         (XtCallbackProc)spec_frame::scroll_horiz, (XtPointer)this);
    XtAddEventHandler ( da, ButtonPressMask | MotionNotify | Button1MotionMask | Button2MotionMask
                        | Button3MotionMask | ButtonReleaseMask | ExposureMask | StructureNotifyMask
                        | LeaveWindowMask | KeyPressMask | OwnerGrabButtonMask, False,
                        (XtEventHandler)spec_frame::x_events, (XtPointer)this  );


    XtAddCallback ( cmd, XmNactivateCallback, (XtCallbackProc)spec_frame::command_exec, (XtPointer)this  );
    setAppRows( ADDIT_COLS + ADDIT_COLS );
    setLocalRows( ADDIT_COLS + ADDIT_COLS  ); 
    setAppCols( ADDIT_ROWS + ADDIT_ROWS );
    setLocalCols( ADDIT_ROWS + ADDIT_ROWS  );
    setAppSelect( 0, TOOL_PARAM_COL);
    init_menus();
    paste_buffer[0] = '\0'; 
    map_len = 128;
    ui_col_map = new int[map_len];  
    map_object_to_ui (); // builds real coord to ui coord mapping

}
 
spec_frame::~spec_frame() // destructor, clean up everything
{
   TR_DEBUG0( SPEC_TOOL,BIT_16,0,"spec_frame::~spec_frame()");
   if( local_coord ) delete local_coord;
   local_coord = NULL;

   if( menu_control ) delete menu_control;
   menu_control = NULL;

   local_spec = NULL;
   local_mask = NULL;

   commandLine = NULL;
   vScroll = NULL;
   hScroll = NULL;
   dArea = NULL;

   if( ui_col_map ) delete[] ui_col_map;
   ui_col_map=NULL;
}

void spec_frame::setWindowExtents ( int width, int height, int update_on_shrink )
{
   TR_DEBUG2 ( SPEC_TOOL, BIT_17, 0,"spec_frame::setWindowExtents ( %d, %d)", width, height );
   if (  window_width > width || window_height > height )
     if ( update_on_shrink )
     {
        draw_list(); // needed because DrawingAreas dont get expose events on shrink 4-15-93
        TR_DEBUG2 ( SPEC_TOOL, BIT_18, 0, "specTool draw_list()  setwinext in  %s, line: %d",
                           __FILE__, __LINE__ );
     }
   window_width = width;
   window_height = height;
   local_coord->setLimits ( 0, 0, width+200, height+200 );
   local_coord->setViewportExtents ( width, height );
}

void spec_frame::clearWindow()
{
   TR_DEBUG0( SPEC_TOOL,BIT_16,0,"spec_frame::clearWindow()");
   XClearWindow ( XtDisplay(dArea), XtWindow(dArea) );
}

void spec_frame::simpleConnect()
{
    TR_DEBUG0( SPEC_TOOL,BIT_17,0,"spec_frame::simpleConnect()");
    int arow = -1 , acol = -1, count = 0;

    if ( local_spec )
      {
	SharedMemory::lock shmLock;
	last_display_category = local_spec->GetActiveCategory(); // have to do it all! or most ?
      }

    for ( count=0; count<cache_length; count++ )
    {
        if ( bgo_cache[count] != NULL )
            if ( bgo_cache[count]->getSafe() == True )
                condition_bgo ( bgo_cache[count] );  // to setup all these param/spec/mask things! 5-24-95 VG
    }
}

int spec_frame::DragStart ( int xpos, int ypos, int modifier_key )  // user drag and drop 1-6-94 VG
{
   TR_DEBUG0( SPEC_TOOL,BIT_16,0,"spec_frame::DragStart ()");

//    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;

    setDropStatus( False );
    selectedBgo = findBgo ( xpos, ypos );
    if ( selectedBgo ) {
       int row = selectedBgo->getAppRow();
       int col = selectedBgo->getAppCol();
       if ( row >= 0 )
         if ( selectedBgo->qualifyDragSelection( xpos, ypos ) == NO_RESIZE_ZONE ) {
            if ( modifier_key & ControlMask ) {
               local_gcm->change_window_cursor ( local_coord->swid, gcm_copy_cursor ); // 1-6-94 VG
            }
            else {
               local_gcm->change_window_cursor ( local_coord->swid, gcm_move_cursor ); // 1-6-94 VG
            }
            setDragSource ( selectedBgo->getAppRow(), selectedBgo->getAppCol() );  // for drag and drop 1-6-94 VG
            setDropStatus( True );
         }
   }
   return ( getDropStatus() );
}

void spec_frame::DropSiteUpdate ( int xpos, int ypos, int modifier_key ) // user drag and drop 1-6-94 VG
{
   TR_DEBUG0( SPEC_TOOL,BIT_16,0,"spec_frame::DropSiteUpdate ()");
   const char *instr = NULL;
   bgo_frame *selectedBgo = NULL;

   if ( getDropStatus() == True )
   {
      XUndefineCursor( local_gcm->get_display(), local_coord->swid );
      XFlush( local_gcm->get_display() );
      selectedBgo = findBgo ( xpos, ypos );
      if ( selectedBgo )
      {
         int row = selectedBgo->getAppRow();
         int col = selectedBgo->getAppCol();
         int udrag_row = getDragSource(EV_DRAG_ROW);
         int udrag_col = getDragSource(EV_DRAG_COL);
         if ( row == -1 && col < 0 )
         {
            set_motif_text( getCmd(), NULL );
            AlertStatus( "Incorrect destination for drag and drop operation" );
            setDragSource ( -1, -1 );  // for drag and drop 1-6-94 VG
            setDropStatus ( False );
            return;
         }
	 if ( (row == udrag_row) && (col == udrag_col) ) // same place, bonehead.
         {
	    set_motif_text( getCmd(), NULL );
	    setDragSource ( -1, -1 );  // for drag and drop 1-6-94 VG
	    setDropStatus ( False );
            UpdateStatus( "Dropped on self, no action will be taken." );
	    return;
	 }
         if ( modifier_key & ControlMask ) // copy
         { 
             TR_DEBUG4( SPEC_TOOL,BIT_16,0,"spec_frame::DropSiteUpdate Copy from %d,%d to %d,%d", udrag_row,udrag_col,row,col);
             if ( col == TOOL_SELECT_COL )
                 instr  = get_text( udrag_row, udrag_col, (int)ev_ShowValue, get_site_number() );
             else instr = get_text( udrag_row, udrag_col, (int)ev_ShowExpr, get_site_number() );
             if ( instr ) sprintf ( paste_buffer, "%s", EV_NS(instr ));  // copy source into paste buffer
                else paste_buffer[0] = '\0'; 
             set_text ( row, col, paste_buffer, 0, get_site_number() );
             UpdateStatus( "Completed Copy drag and drop operation." );
	 }
	 else // move
         { 
             TR_DEBUG4( SPEC_TOOL,BIT_16,0,"spec_frame::DropSiteUpdate Move from %d,%d to %d,%d ", udrag_row,udrag_col,row,col);
             if ( col == TOOL_SELECT_COL )
                 instr  = get_text( udrag_row, udrag_col, (int)ev_ShowValue, get_site_number() );
             else instr = get_text( udrag_row, udrag_col, (int)ev_ShowExpr, get_site_number() );
             if ( instr ) sprintf ( paste_buffer, "%s", EV_NS(instr ));  // copy source into paste buffer
             else paste_buffer[0] = '\0'; 
             set_text ( row, col, paste_buffer, 0, get_site_number() );
             if ( udrag_col != TOOL_PARAM_COL )
                 set_text ( udrag_row, udrag_col, NULL, 0, get_site_number() ); // clear old, unless its a param.
             UpdateStatus( "Completed Move drag and drop operation." );
	 }
      }
      set_motif_text( getCmd(), NULL );
      setDragSource ( -1, -1 );  // for drag and drop 1-6-94 VG
      setDropStatus ( False );
      update();
      draw_list();
      TR_DEBUG2 ( SPEC_TOOL, BIT_18, 0, "specTool draw_list() dragdrop in  %s, line: %d",
                           __FILE__, __LINE__ );
   }
}

void spec_frame::DragCancel()
{
}

EVO_Spec *spec_frame::get_spec_ptr() { return (local_spec); }  // returns the local spec pointer
EVO_Mask *spec_frame::get_mask_ptr()  { return (local_mask); }  // returns the local mask pointer
evm_multimenu *spec_frame::get_menu()  { return (menu_control); }  // return menu object
TransCounter64 spec_frame::get_trans_count() { return (local_transaction); }  // return last local_transaction

void spec_frame::init_menus() // initialize the multimenu for the different columns
{
    TR_DEBUG0( SPEC_TOOL,BIT_16,0,"spec_frame::init_menus()");
    menu_control = new evm_multimenu ( dArea, LAST_MENU ); // the big one, 7-17-93 VG
    menu_control->set_info_pointer ( (XtPointer)this );
    menu_control->add_menu( PARAM_MENU, "param", (XtCallbackProc)spec_frame::menu_param );
    //menu_control->add_menu( QUICKSHMOO_MENU, "quickshmoo", (XtCallbackProc)spec_frame::menu_shmoo ); // hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
    menu_control->add_menu( COMMENT_MENU, "comment", (XtCallbackProc)spec_frame::menu_comment );
    menu_control->add_menu( MEASURED_MENU, "measured", (XtCallbackProc)spec_frame::menu_meas );
    menu_control->add_menu( CONSTRAINT_MENU, "constraint", (XtCallbackProc)spec_frame::menu_constraint );
    menu_control->add_menu( CELL_MENU, "cell", (XtCallbackProc)spec_frame::menu_cell );
    menu_control->add_menu( CAT_MENU, "cat", (XtCallbackProc)spec_frame::menu_cat );
    menu_control->add_menu( MEAS_COL_MENU, "meascol", (XtCallbackProc)spec_frame::menu_meas_col );// 70919 09-08-2004 MEM

    menu_control->add_menu_entry( PARAM_MENU, XmTITLE  );
    menu_control->add_menu_entry( PARAM_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PARAM_MENU, XmPUSHBUTTON );  // copy
    menu_control->add_menu_entry( PARAM_MENU, XmPUSHBUTTON );  // paste
    menu_control->add_menu_entry( PARAM_MENU, XmPUSHBUTTON );  // delete
    //menu_control->add_menu_entry( PARAM_MENU, XmPUSHBUTTON );  // clone
    menu_control->add_menu_entry( PARAM_MENU, XmPUSHBUTTON );  // clear mask 
    menu_control->add_menu_entry( PARAM_MENU, XmPUSHBUTTON );  // insert 10-14-95 VG

    /* quick shmoo submenu */
    // hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
    //menu_control->add_menu_entry( PARAM_MENU, XmSEPARATOR );
    //menu_control->add_menu_entry( PARAM_MENU, XmCASCADEBUTTON, False, False, QUICKSHMOO_MENU, 0); // quick shmoo 159993 TM
    //menu_control->add_menu_entry( QUICKSHMOO_MENU, XmPUSHBUTTON ); // X axis
    //menu_control->add_menu_entry( QUICKSHMOO_MENU, XmPUSHBUTTON ); // Y axis
    //menu_control->add_menu_entry( QUICKSHMOO_MENU, XmPUSHBUTTON ); // Z axis

    menu_control->add_menu_entry( COMMENT_MENU, XmTITLE  );
    menu_control->add_menu_entry( COMMENT_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( COMMENT_MENU, XmPUSHBUTTON );  // copy
    menu_control->add_menu_entry( COMMENT_MENU, XmPUSHBUTTON );  // paste
    menu_control->add_menu_entry( COMMENT_MENU, XmPUSHBUTTON );  // delete
    /* quick shmoo submenu */
    // hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
    //menu_control->add_menu_entry( COMMENT_MENU, XmSEPARATOR );
    //menu_control->add_menu_entry( COMMENT_MENU, XmCASCADEBUTTON, False, False, QUICKSHMOO_MENU, 0); // quick shmoo 159993 TM
    
    menu_control->add_menu_entry( MEASURED_MENU, XmTITLE  );
    menu_control->add_menu_entry( MEASURED_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( MEASURED_MENU, XmPUSHBUTTON );  // clear mask 70919 09-8-2004 MEM
    menu_control->add_menu_entry( MEASURED_MENU, XmPUSHBUTTON );  // expr...
    /* quick shmoo submenu */
    // hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
    //menu_control->add_menu_entry( MEASURED_MENU, XmSEPARATOR );
    //menu_control->add_menu_entry( MEASURED_MENU, XmCASCADEBUTTON, False, False, QUICKSHMOO_MENU, 0); // quick shmoo 159993 TM
    
    // 70919 09-8-2004 MEM
    menu_control->add_menu_entry( MEAS_COL_MENU, XmTITLE  );
    menu_control->add_menu_entry( MEAS_COL_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( MEAS_COL_MENU, XmPUSHBUTTON );  // change default mask 
    menu_control->add_menu_entry( MEAS_COL_MENU, XmPUSHBUTTON );  // clear default mask 
    // 70919 09-8-2004 MEM

    menu_control->add_menu_entry( CONSTRAINT_MENU, XmTITLE  );
    menu_control->add_menu_entry( CONSTRAINT_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CONSTRAINT_MENU, XmPUSHBUTTON );  // copy
    menu_control->add_menu_entry( CONSTRAINT_MENU, XmPUSHBUTTON );  // paste
    menu_control->add_menu_entry( CONSTRAINT_MENU, XmPUSHBUTTON );  // delete
    menu_control->add_menu_entry( CONSTRAINT_MENU, XmPUSHBUTTON );  // expr...
    /* quick shmoo submenu */
    // hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
    //menu_control->add_menu_entry( CONSTRAINT_MENU, XmSEPARATOR );
    //menu_control->add_menu_entry( CONSTRAINT_MENU, XmCASCADEBUTTON, False, False, QUICKSHMOO_MENU, 0); // quick shmoo 159993 TM

    menu_control->add_menu_entry( CELL_MENU, XmTITLE  );
    menu_control->add_menu_entry( CELL_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CELL_MENU, XmPUSHBUTTON );  // copy
    menu_control->add_menu_entry( CELL_MENU, XmPUSHBUTTON );  // paste
    menu_control->add_menu_entry( CELL_MENU, XmPUSHBUTTON );  // delete
    menu_control->add_menu_entry( CELL_MENU, XmPUSHBUTTON );  // clear mask
    menu_control->add_menu_entry( CELL_MENU, XmPUSHBUTTON );  // set fixed mask
    menu_control->add_menu_entry( CELL_MENU, XmPUSHBUTTON );  // expr...
    /* quick shmoo submenu */
    // hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
    //menu_control->add_menu_entry( CELL_MENU, XmSEPARATOR );
    //menu_control->add_menu_entry( CELL_MENU, XmCASCADEBUTTON, False, False, QUICKSHMOO_MENU, 0); // quick shmoo 159993 TM

    menu_control->add_menu_entry( CAT_MENU, XmTITLE  );
    menu_control->add_menu_entry( CAT_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CAT_MENU, XmPUSHBUTTON );  // copy cat
    menu_control->add_menu_entry( CAT_MENU, XmPUSHBUTTON );  // paste cat
    menu_control->add_menu_entry( CAT_MENU, XmPUSHBUTTON );  // delete cat
    menu_control->add_menu_entry( CAT_MENU, XmPUSHBUTTON );  // mask column
    menu_control->add_menu_entry( CAT_MENU, XmPUSHBUTTON );  // set active category
    menu_control->add_menu_entry( CAT_MENU, XmPUSHBUTTON );  // insert cat
    menu_control->add_menu_entry( CAT_MENU, XmPUSHBUTTON );  // Change default mask (cat) LTXun03771
    menu_control->add_menu_entry( CAT_MENU, XmPUSHBUTTON );  // Clear default mask (cat) LTXun03771
    menu_control->add_menu_entry( CAT_MENU, XmPUSHBUTTON );  // Inherit the category... LTXun03773   
    menu_control->add_menu_entry( CAT_MENU, XmPUSHBUTTON );  // unInherit category LTXun03773  
    menu_control->add_menu_entry( CAT_MENU, XmPUSHBUTTON );  // Inherited from LTXun03773  
}

int spec_frame::show_column ( int which_column ) // hide or show the comment/select/meas/minc/maxc column
{
    if ( TOOL_COMMENT_COL == which_column )  return ( ena_minus5 );
    if ( TOOL_SELECT_COL == which_column )  return ( ena_minus4 );
    if ( TOOL_MEASURED_COL == which_column )  return ( ena_minus3 );
    if ( TOOL_MINC_COL == which_column )  return ( ena_minus2 );
    if ( TOOL_MAXC_COL == which_column )  return ( ena_minus1 );
    return ( True );
}

void spec_frame::show_column ( int which_column, int state ) // hide or show the comment/select/meas/minc/maxc columns
{
    if ( TOOL_COMMENT_COL == which_column ) ena_minus5 = state;
    if ( TOOL_SELECT_COL == which_column ) ena_minus4 = state;
    if ( TOOL_MEASURED_COL == which_column ) ena_minus3 = state;
    if ( TOOL_MINC_COL == which_column ) ena_minus2 = state;
    if ( TOOL_MAXC_COL == which_column ) ena_minus1 = state;
}

void spec_frame::set_spec_ptr ( EVO_Spec *spec_ptr )  // assign the local spec pointer
{
    TR_DEBUG1( SPEC_TOOL,BIT_17,0,"spec_frame::set_spec_ptr ( 0x%X )", spec_ptr );
    local_spec = spec_ptr;
    setAppSelect( 0, TOOL_PARAM_COL );
    if ( local_spec )
    {
        SharedMemory::lock shmLock;  // get semaphore
        setAppRows( local_spec->NumberOfParameters () + ADDIT_ROWS );
        setLocalRows( local_spec->NumberOfParameters () +  ADDIT_ROWS ); 
        setAppCols( local_spec->NumberOfCategories()*3 +  ADDIT_COLS );
        setLocalCols( local_spec->NumberOfCategories()*3 + ADDIT_COLS );
    }
    else // clear array 
    {
        setAppRows( ADDIT_ROWS + ADDIT_ROWS );
        setLocalRows( ADDIT_ROWS + ADDIT_ROWS ); 
        setAppCols( ADDIT_COLS + ADDIT_COLS );
        setLocalCols( ADDIT_COLS + ADDIT_COLS );
    }
    configure_object_matrix ();
}
void spec_frame::set_mask_ptr ( EVO_Mask *mask_ptr ) // assign the local mask pointer
{
    TR_DEBUG1( SPEC_TOOL,BIT_17,0,"spec_frame::set_mask_ptr ( 0x%X )", mask_ptr );
    local_mask = mask_ptr;
} 

void spec_frame::configure_object_matrix ()  // it is suspected the object has changed, re-layout the matrix
{
    TR_DEBUG0( SPEC_TOOL,BIT_17,0,"spec_frame::configure_object_matrix ()" );
    EVM_configure_scrollbar ( getVsb(),  getLocalRows(),
                              getCreatedRows()-3, // slider size of the scrollbar
                              1,  getCreatedRows()-2 );  // page increment size of scrollbar
    EVM_configure_scrollbar ( getHsb(),  getLocalCols(),
                              getCreatedCols() -3, // slider size of the scrollbar
                              1,  getCreatedCols()-2 );  // page increment size of scrollbar

}

// checks if nameis valid for a new parameter 79030, 10-29-03 VG
int spec_frame:: check_param_name ( const char *param_name )
{
  if ( param_name == NULL || param_name[0] == '\0' || param_name[0] == ' ' )
    {
      AlertStatus ( "Enter a name to create a parameter" );
      return False; // not a good name
    }
  
  int object_exist = False;
  { // check to see if the name is in the symbol table, type doesnt matter
    SharedMemory::lock shmLock;
    if ( TR_FindSymbol ( param_name ) != NULL )
      object_exist = True;
  }
  
  if (object_exist == True ) 
    {
      AlertStatus ( "That name is already in use, select another." );
      return False; // not a good name
    }
  
  return True; // is valid name
}


void spec_frame::set_text ( int row, int ui_col, const char *string, int, int )  // user entered text, or dnd-ed it
{
    int col = ui_to_object_col (ui_col);
    TR_DEBUG4( SPEC_TOOL,BIT_17,0,"spec_frame::set_text (%d, %d, %s) objcol = %d", 
	       row, ui_col, EV_NS(string), col );
     Expr* expr = NULL; 
    EVO_Parameter *parm = NULL;
    if ( local_spec == NULL )
    {
       autogen_spec(); // when you dont have one and you need one... 5-25-95 VG
    }
    if ( row == TOOL_HEADER_ROW ) // titles and cat stuff
    {
        if ( col >= 0 ) // set cat name - how ???
        {
            if ( local_spec && string )
            {
	        SharedMemory::lock shmLock;  // get semaphore
                int cat_num = local_spec->GetCategoryNumber(col);
                if (cat_num >= local_spec->NumberOfCategories())
                {
                    local_spec->InsertCategory(cat_num);
                    setAppCols( local_spec->NumberOfCategories()*3 +  ADDIT_COLS ); // spr.2442,2538, 2-7-96 VG
                    setLocalCols( local_spec->NumberOfCategories()*3 + ADDIT_COLS );
                    configure_object_matrix ();
                }
                local_spec->RenameCategory ( cat_num, string );
            }
        }
    }
    else // param data rows
    {
        if ( col == TOOL_PARAM_COL && row >= 0 )
        {
	    if ( string == NULL || string[0] == '\0' || string[0] == ' ' )
	       return; // dont allow nothing thru.
            SharedMemory::lock shmLock;  // get semaphore

            parm = local_spec->GetParameter( row );
            if ( parm == NULL ) // no param, alloc it
            {
	      if ( check_param_name (string) == True ) // check name syntax 79030
		{
      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
      XFlush(gcm->get_display());            // now flush that message out quickly
      
      parm = local_spec->AllocParameter( row );
      setAppRows( local_spec->NumberOfParameters () + ADDIT_ROWS ); // spr 2442,2538, 2-7-96 VG
      setLocalRows( local_spec->NumberOfParameters () +  ADDIT_ROWS ); 
      parm->Rename ( string ); // rename.
      
      EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                          // Note that we're sort of hacking this but, we want the flow tool
                                          // to reread the subflow when this message is recieved
      XFlush(gcm->get_display());            // now flush that message out quickly

		}
	      configure_object_matrix ();
            }
            if ( parm )
	      {
                if ( string == NULL ) string = "";
                if ( parm->GetName())
		  {
                    if ( strcmp ( parm->GetName(), string ) ) // if they arent the same...
		      {
			if ( check_param_name (string) == True ) // check name syntax 79030
			  parm->Rename ( string ); // rename.
		      }
                }
                else 
		{
		  if ( check_param_name (string) == True ) // check name syntax 79030
		    parm->Rename ( string );
		}
            }
        }
        else if ( col == TOOL_COMMENT_COL ) 
        {
            SharedMemory::lock shmLock;  // get semaphore
            parm = local_spec->GetParameter( row );
            if ( parm == NULL ) // no param, alloc it
            {
	      if ( string == NULL || string[0] == '\0' || string[0] == ' ' )
		return; //if no param, and are not putting data in, ignore it  79030

            EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
            EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
            XFlush(gcm->get_display());            // now flush that message out quickly
            
            parm = local_spec->AllocParameter( row );
            EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
            EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                        // Note that we're sort of hacking this but, we want the flow tool
                        // to reread the subflow when this message is recieved
            XFlush(gcm->get_display());            // now flush that message out quickly

            }
            if ( parm )
            {
                if ( string == NULL ) string = "";
                parm->PutComment ( string );
            }
        }
        else if ( col == TOOL_SELECT_COL ) 
        {
//             parm = local_spec->GetParameter( row );  // we shouldnt ever need to set this...
//             if ( parm == NULL ) // no param, alloc it
//             {
//                 parm = local_spec->AllocParameter( row );
//             }
//             if ( parm )
//             {
//                 expr = parm->GetExpr(EVO_Parameter::SELECTED );
//                 if ( expr == NULL )
//                     expr = parm->AllocExpr(EVO_Parameter::SELECTED );
//                 if ( expr ) expr->Change ( string );        
//             }
        }
        else if ( col == TOOL_MEASURED_COL )
        {
            SharedMemory::lock shmLock;  // get semaphore
            parm = local_spec->GetParameter( row );
            if ( parm == NULL ) // no param, alloc it
            {
	        if ( string == NULL || string[0] == '\0' || string[0] == ' ' )
	  	    return; //if no param, and are not putting data in, ignore it  79030
              EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
              EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
              XFlush(gcm->get_display());            // now flush that message out quickly
              
              parm = local_spec->AllocParameter( row );
              EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
              EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                              // Note that we're sort of hacking this but, we want the flow tool
                                              // to reread the subflow when this message is recieved
              XFlush(gcm->get_display());            // now flush that message out quickly

            }
            if ( parm )
            {
                expr = parm->GetExpr(EVO_Parameter::MEASURED);
                if ( expr == NULL )
                    expr = parm->AllocExpr(EVO_Parameter::MEASURED );
                if ( expr ) expr->Change ( string );        
            }
        }
	/******
	*** D. Snitily, 7/99: Removed the min/max constraint sections and let them fall 
	*** in with general data cells so the ChangeExpr function gets called.
        else if ( col == TOOL_MINC_COL )
        {
            parm = local_spec->GetParameter( row );
            if ( parm == NULL ) // no param, alloc it
            {
                parm = local_spec->AllocParameter( row );
            }
            if ( parm )
            {
                expr = parm->GetExpr( EVO_Parameter::MIN_CONSTRAINT);
                if ( expr == NULL )
                    expr = parm->AllocExpr( EVO_Parameter::MIN_CONSTRAINT);
                if ( expr ) expr->Change ( string );        
            }
        }
        else if ( col == TOOL_MAXC_COL )
        {
            parm = local_spec->GetParameter( row );
            if ( parm == NULL ) // no param, alloc it
            {
                parm = local_spec->AllocParameter( row );
            }
            if ( parm )
            {
                expr = parm->GetExpr( EVO_Parameter::MAX_CONSTRAINT);  
                if ( expr == NULL )
                    expr = parm->AllocExpr(  EVO_Parameter::MAX_CONSTRAINT);
                if ( expr ) expr->Change ( string );        
            }
        }
	*** end section removed
	******/
        else  // general data cells
        {
	    int pIndex = col;
            SharedMemory::lock shmLock;  // get semaphore
	    if ( col == TOOL_MINC_COL)
	      pIndex = EVO_Parameter::MIN_CONSTRAINT;
	    else if ( col == TOOL_MAXC_COL )
	      pIndex = EVO_Parameter::MAX_CONSTRAINT;
	    
	    parm = local_spec->GetParameter( row );
            if ( parm == NULL ) // no param, alloc it
            {
              EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
              EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
              XFlush(gcm->get_display());            // now flush that message out quickly
              
              parm = local_spec->AllocParameter( row );
              EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
              EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                  // Note that we're sort of hacking this but, we want the flow tool
                                                  // to reread the subflow when this message is recieved
              XFlush(gcm->get_display());            // now flush that message out quickly

            }
            if ( parm )
            {
                parm->ChangeExpr( pIndex, string );
            }
        }
    }
}

const char *spec_frame::get_text ( int row, int ui_col, int dmode, int )  // display, command line needs the current text
{
    int col = ui_to_object_col (ui_col);
    TR_DEBUG3( SPEC_TOOL,BIT_17,0,"spec_frame::get_text (%d, %d ) objcol = %d", row, ui_col, col );
    if ( row == TOOL_HEADER_ROW ) // titles and cat stuff
    {
      if ( col == TOOL_PARAM_COL ) return ( (const char*)"Parameter" );
        else if ( col == TOOL_COMMENT_COL ) return ( (const char*)"Comment" );       
        else if ( col == TOOL_SELECT_COL ) return ( (const char*)"Selected Value" );       
        else if ( col == TOOL_MEASURED_COL ) return ( (const char*)"Measured Value" );       
        else if ( col == TOOL_MINC_COL ) return ( (const char*)"Minimum Constraint" );       
        else if ( col == TOOL_MAXC_COL ) return ( (const char*)"Maximum Constraint" );       
        else // its in cat/subcat land
        {
            if ( local_spec )
            {
                SharedMemory::lock shmLock;  // get semaphore
                int cat_num = local_spec->GetCategoryNumber(col);
                return ( local_spec->GetCategoryName ( cat_num ) );
            }
        }
    }
    else // param data rows
    {
        Expr* expr = NULL; 
        EVO_Parameter *param = get_row_param( row );
        if ( param )
        {
            SharedMemory::lock shmLock;  // get semaphore
            if ( col == TOOL_PARAM_COL ) return (param->GetName() );
            else if ( col == TOOL_SELECT_COL )
            {
                expr = param->GetExpr(EVO_Parameter::SELECTED );
                if (expr == NULL)
                    return NULL;
                else
                    return ( expr->DisplayCell( (ev_ExprDisplayMode)ev_ShowValue) );  // always show value ...
            }
            else if ( col == TOOL_MEASURED_COL ) expr = param->GetExpr(EVO_Parameter::MEASURED);  
            else if ( col == TOOL_MINC_COL )
            {
                expr = param->GetExpr( EVO_Parameter::MIN_CONSTRAINT);
            }
            else if ( col == TOOL_MAXC_COL )
            {
                expr = param->GetExpr( EVO_Parameter::MAX_CONSTRAINT);
            }
            else if ( col == TOOL_COMMENT_COL ) 
            {
                return (const char *)param->GetComment(); // 121626 08-25-2008 AE 
            }
            else  // data columns
            {
                expr = param->GetExpr( col );             
            }
            if ( expr )
            {
                 return ( expr->DisplayCell( (ev_ExprDisplayMode)dmode) );
            }
        }
    }
    return ( NULL );
}

void spec_frame::set_cell_mask ( int row, int ui_col, int )  // change the mask somehow
{
    int col = ui_to_object_col ( ui_col );
    TR_DEBUG3( SPEC_TOOL,BIT_17,0,"spec_frame::set_cell_mask (%d, %d ) objcol = %d", row, ui_col, col );
    if ( row == -1 && col >= 0 ) // top
    {
        if ( local_spec )
        {
            SharedMemory::lock shmLock;  // get semaphore
            int cat_num = local_spec->GetCategoryNumber(col);
            local_spec->SetActiveCategory( cat_num );
            update();
            draw_list();
            TR_DEBUG2 ( SPEC_TOOL, BIT_18, 0, "specTool draw_list() setcellmsk top in  %s, line: %d",
                           __FILE__, __LINE__ );
        }
    }
    else if ( col >= 0 ) // set param cats
    {
        if ( local_spec )
        {
            if ( local_mask == NULL ) autogen_mask();  // were gonna need one, people.
            SharedMemory::lock shmLock;  // get semaphore
            EVO_Parameter *param = get_row_param( row );
            if ( param )
            {
                int cat_num = local_spec->GetCategoryNumber(col);
                if ( local_mask )
                {
                     /// local_mask->ChangeMask( param, col ); // makes fixed mask
                    if ( cat_num == local_spec->GetActiveCategory() ) // make a floater...
                    {
                        local_mask->ChangeMask( param, EVO_Parameter::GetSubcategory((EVO_Parameter::ParamExpression)col) ); // makes fixed mask
                        update();
                        draw_list();
                        TR_DEBUG2 ( SPEC_TOOL, BIT_18, 0, "specTool draw_list() setcellmsk pcat in  %s, line: %d",
                           __FILE__, __LINE__ );
                    }
                }
            }
        }
    }
    else if ( col == TOOL_MEASURED_COL ) // spr.2153 10-26-95 VG
    {
        if ( local_spec )
        {
            if ( local_mask == NULL ) autogen_mask();  // were gonna need one, people.
            SharedMemory::lock shmLock;  // get semaphore
            EVO_Parameter *param = get_row_param( row );
            if ( param )
            {
                if ( local_mask )
                {
                    local_mask->ChangeMask( param, EVO_Parameter::MEASURED );
                    update();
                    draw_list();
                    TR_DEBUG2 ( SPEC_TOOL, BIT_18, 0, "specTool draw_list() setcellmsk meas in  %s, line: %d",
                           __FILE__, __LINE__ );
                }
            }
        }
    }
}

Expr *spec_frame::get_cell_expr ( int row, int ui_col )  // returns meat.
{
    int col = ui_to_object_col ( ui_col );
    TR_DEBUG3( SPEC_TOOL,BIT_17,0,"spec_frame::get_cell_expr (%d, %d ) objcol = %d", row, ui_col, col );
    if ( row >TOOL_HEADER_ROW )
    {
        if ( col > TOOL_COMMENT_COL )
        {
            EVO_Parameter *param = get_row_param( row );
            SharedMemory::lock shmLock;  // get semaphore
            if ( param )
            {
                if ( col == TOOL_SELECT_COL ) return ( param->GetExpr( EVO_Parameter::SELECTED ) );
                else if ( col == TOOL_MEASURED_COL ) return ( param->GetExpr( EVO_Parameter::MEASURED) );  
                else if ( col == TOOL_MINC_COL ) return ( param->GetExpr(EVO_Parameter::MIN_CONSTRAINT) );     
                else if ( col == TOOL_MAXC_COL ) return ( param->GetExpr(EVO_Parameter::MAX_CONSTRAINT) );  
                else  // data columns
                {
                    return ( param->GetExpr(col) );             
                }
            }
        }
    }
     return ( NULL );
}

EVO_Parameter *spec_frame::get_row_param( int row ) // more meat.
{
    if ( local_spec && row >= 0 )
    {
        SharedMemory::lock shmLock;  // get semaphore
        return ( local_spec->GetParameter( row ) );
    }   
    return ( NULL );
}

void spec_frame::scroll_horiz ( Widget , XtPointer client, XmScrollBarCallbackStruct *call )
{
    spec_frame *frame = (spec_frame *)client; 
    switch ( call->reason )
    {
      case XmCR_VALUE_CHANGED:
      case XmCR_DRAG:
        frame->setScrollCol( call->value );
        break;
      default :
        break;
    }
    frame->update();
    frame->draw_list();
    TR_DEBUG2 ( SPEC_TOOL, BIT_18, 0, "specTool draw_list() scrollH in  %s, line: %d",
                           __FILE__, __LINE__ );
}

void spec_frame::scroll_vert ( Widget , XtPointer client, XmScrollBarCallbackStruct *call )
{
    spec_frame *frame = (spec_frame *)client; 
    switch ( call->reason )
    {
      case XmCR_VALUE_CHANGED:
      case XmCR_DRAG:
        frame->setScrollRow( call->value );
        break;
      default :
        break;
    }
    frame->update();
    frame->draw_list();
    TR_DEBUG2 ( SPEC_TOOL, BIT_18, 0, "specTool draw_list() scrollV in  %s, line: %d",
                           __FILE__, __LINE__ );
}


void spec_frame::x_events ( Widget widget, XtPointer client, XEvent *event )
{
    static Time oldtime_arg_obj = 0, delta_click = 200;
    static int first_expose = False;
    spec_frame *frame = (spec_frame *)client; 
    bgo_frame *selectedBgo = NULL;
    bgo_frame *lastTh = NULL;
 
    switch ( event->type )
    {
      case Expose :
        if ( first_expose == False )
        {
            Dimension width, height;
            TR_DEBUG2 ( SPEC_TOOL, BIT_12, 0,"spec_frame::x_events(), first_expose == False, fe=%d, serial = 0x%X",
               first_expose, event->xany.serial );
            frame->clearWindow();
            XtVaGetValues ( widget, XmNwidth, &width, XmNheight, &height, NULL ); // LTXtr08034 Only three lines of parameters appear in the
            frame->setWindowExtents ( width, height );                            // Spec Tool 12-3-96 VG
            frame->update();
            EVM_configure_scrollbar ( frame->getVsb(),  frame->getLocalRows(),
                                      frame->getCreatedRows()-3, // slider size of the scrollbar
                                      1,  frame->getCreatedRows()-2 );  // page increment size of scrollbar
            EVM_configure_scrollbar ( frame->getHsb(),  frame->getLocalCols(),
                                      frame->getCreatedCols() -3, // slider size of the scrollbar
                                      1,  frame->getCreatedCols()-2 );  // page increment size of scrollbar
            frame->draw_list();
            TR_DEBUG4 ( SPEC_TOOL, BIT_12, 0, "specTool draw_list() 1st expose in %s, line: %d window = %dx%d pixels",
                           __FILE__, __LINE__ , width, height );
            first_expose = True;
        }
        do  { ; }  // compress multiple exposes
        while ( XCheckWindowEvent( XtDisplay(widget), XtWindow(widget), ExposureMask, event) ); 
        frame->draw_list();
        TR_DEBUG4 ( SPEC_TOOL, BIT_12, 0, "specTool draw_list() expose in  %s, line: %d, fe=%d, serial = 0x%X ",
                           __FILE__, __LINE__ , first_expose, event->xany.serial );
        break;
      case ConfigureNotify :
        TR_DEBUG2( SPEC_TOOL,BIT_12,0,"spec_frame::x_events () ConfigureNotify event, fe=%d, serial = 0x%X",first_expose,  event->xany.serial  );
        frame->clearWindow();
        frame->setWindowExtents ( event->xconfigure.width, event->xconfigure.height );
        frame->update();
        EVM_configure_scrollbar ( frame->getVsb(),  frame->getLocalRows(),
                                  frame->getCreatedRows()-3, // slider size of the scrollbar
                                  1,  frame->getCreatedRows()-2 );  // page increment size of scrollbar
        EVM_configure_scrollbar ( frame->getHsb(),  frame->getLocalCols(),
                                  frame->getCreatedCols()-3, // slider size of the scrollbar
                                  1, frame->getCreatedCols()-2 );  // page increment size of scrollbar
        frame->draw_list();
        break;
      case ButtonPress:
        if ( event->xbutton.button == 1 || event->xbutton.button == 3 )
        {
            selectedBgo = frame->findBgo ( event->xbutton.x, event->xbutton.y );
            if ( selectedBgo )
            {
                lastTh = frame->getSelectedBgo(); // get pointer to last selected BGO
                if ( lastTh )
                {
                    lastTh->setSelect(0);
                    lastTh->show();
                }
                selectedBgo->setSelect(1); // try to set this BGO to selected
                if ( selectedBgo->setSelect(BGO_QUERY) == 1 ) // was able to set it.
                { 
                    selectedBgo->show();  // and process the real selected BGO
                    frame->setAppSelect( selectedBgo->getAppRow(), selectedBgo->getAppCol() );
                    const char *capture_text = NULL;
                    ev_ProcessTraversal( frame->getCmd(), XmTRAVERSE_CURRENT );
                    capture_text = frame->get_text ( selectedBgo->getAppRow(), selectedBgo->getAppCol(),
                                                    (int)ev_ShowExpr, 1 );
                    frame->sent_to_cmdline( capture_text );
                    if ( DoubleClickAction ( event->xbutton.time, oldtime_arg_obj, delta_click ) )
                    {
                       frame->set_cell_mask ( selectedBgo->getAppRow(), selectedBgo->getAppCol(), True );  // change the mask somehow 
                    }
                }
                else frame->sent_to_cmdline( "" );
            }
        }
        if ( event->xbutton.button == 2 )
        {
            int is_wacked = frame->DragStart ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
            if ( is_wacked == False )
                frame->startDragArea( event->xbutton.x, event->xbutton.y, event->xbutton.state );
        }
        if ( event->xbutton.button == 3 )
        {
            TR_DEBUG0( SPEC_TOOL,BIT_12,0,"spec_frame::x_events() ButtonPress 3 event ");
            evm_multimenu *menu = frame->get_menu();
            int column = TOOL_LAST_COL;
            int row = -1;
            if ( !selectedBgo )
                return;
            if ( selectedBgo->setSelect(BGO_QUERY) == 1 ) // was able to set it
            {
                column = selectedBgo->getAppCol();
                row = selectedBgo->getAppRow();
            }
            // 70919 09-08-2004 MEM
            else if (selectedBgo->getAppCol() == TOOL_MEASURED_COL
                     && selectedBgo->getAppRow() == -1) 
            {
                // we're trying to pop-up the Measured Column's pop-up menu.
                // we have to do this because the Measured Column's heading is read-only
                // and non-selectable.
                column = selectedBgo->getAppCol();
                row = selectedBgo->getAppRow();
            }
            bool enableQuick = false;
            // hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
            //menu->disable_menu_entry(PARAM_MENU, QUICKSHMOO_PARAM_ENTRY);
            //menu->disable_menu_entry(COMMENT_MENU, QUICKSHMOO_COMMENT_ENTRY);
            //menu->disable_menu_entry(MEASURED_MENU, QUICKSHMOO_MEASURED_ENTRY);
            //menu->disable_menu_entry(CONSTRAINT_MENU, QUICKSHMOO_CONSTRAINT_ENTRY);
            //menu->disable_menu_entry(CELL_MENU, QUICKSHMOO_CELL_ENTRY);

            std::string specName = frame->get_text( row, TOOL_PARAM_COL, (int)ev_ShowExpr, frame->get_site_number()) ? : "";
            if (!specName.empty())
            {
                enableQuick = true; 
            }
            if ( column == TOOL_PARAM_COL )
            {
                // hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
                //if ( enableQuick ) menu->enable_menu_entry(PARAM_MENU, QUICKSHMOO_PARAM_ENTRY);

                menu->popup_menu ( PARAM_MENU, (XButtonPressedEvent*)event );
            }
            else if ( column == TOOL_COMMENT_COL )
            {
                // hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
                //if ( enableQuick ) menu->enable_menu_entry(COMMENT_MENU, QUICKSHMOO_COMMENT_ENTRY);

                menu->popup_menu ( COMMENT_MENU, (XButtonPressedEvent*)event );
            }
            else if ( row >= 0 && column == TOOL_MEASURED_COL)
            {
                // hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
                //if ( enableQuick ) menu->enable_menu_entry(MEASURED_MENU, QUICKSHMOO_MEASURED_ENTRY);

                menu->popup_menu ( MEASURED_MENU, (XButtonPressedEvent*)event );
            }
            else if ( row == -1 && column == TOOL_MEASURED_COL) 
            {
                // 70919 09-08-2004 MEM
                menu->popup_menu ( MEAS_COL_MENU, (XButtonPressedEvent*)event ); 
            }
            else if ( column == TOOL_MINC_COL )
            {
                // hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
                //if ( enableQuick ) menu->enable_menu_entry(CONSTRAINT_MENU, QUICKSHMOO_CONSTRAINT_ENTRY);

                menu->popup_menu ( CONSTRAINT_MENU, (XButtonPressedEvent*)event );
            }
            else if ( column == TOOL_MAXC_COL )
            {
                // hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
                //if ( enableQuick ) menu->enable_menu_entry(CONSTRAINT_MENU, QUICKSHMOO_CONSTRAINT_ENTRY);

                menu->popup_menu ( CONSTRAINT_MENU, (XButtonPressedEvent*)event );
            }
            else if ( row == -1 && column >= 0 )  menu->popup_menu ( CAT_MENU, (XButtonPressedEvent*)event );
            else if ( row >= 0 && column >= 0 )
            {
                // hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
                //if ( enableQuick ) menu->enable_menu_entry(CELL_MENU, QUICKSHMOO_CELL_ENTRY);

                menu->popup_menu ( CELL_MENU, (XButtonPressedEvent*)event );
            }
            else menu->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
        }
        oldtime_arg_obj =  event->xbutton.time;
        break;
      case LeaveNotify :
      {
          frame->DragCancel();
          frame->stopDragArea( event->xcrossing.x, event->xcrossing.y, event->xcrossing.state );
      }
      break;
      case ButtonRelease:
        if ( event->xbutton.button == 2 )
        { 
            frame->DropSiteUpdate ( event->xbutton.x, event->xbutton.y,event->xbutton.state );
            frame->stopDragArea( event->xbutton.x, event->xbutton.y );
        }
        break;
      case MotionNotify:
        if (  event->xmotion.state & Button2Mask ) 
        {
            frame->motionDragArea( event->xmotion.x, event->xmotion.y );
        }
        break;
      default :
        TR_DEBUG2 ( SPEC_TOOL, BIT_12, 0,
                    "spec_frame::x_events(), not handling event type %d ( 0x%X )", event->type, event->type );
        break;
    }
}

bgo_frame *spec_frame::get_sbgo ( int row, int col )
{
  int count = 0;
  for ( count=0; count<cache_length; count++ )
    {
      if ( bgo_cache[count] != NULL )
	if ( bgo_cache[count]->getSafe() == True )
	  if (  bgo_cache[count]->getAppRow() == row && bgo_cache[count]->getAppCol() == col )
	    return bgo_cache[count];
    }
  return NULL;
}

int spec_frame::col_traverse_check( int wanted_cell ) // check to see if the next traversed cell
{ // is good, otherwise return a better one, in the future the scroll check can be done here too.
  if ( wanted_cell > getLocalCols() ) return TOOL_PARAM_COL; // wrap around to param col.

  //     between            -1       and                   -6      needs special handling for hidden, ro cols
  if ( wanted_cell <= TOOL_MAXC_COL && wanted_cell > TOOL_PARAM_COL )
    {
      if ( move_direction == MOVE_DIR_RIGHT ) // moving right >>>
	{
	  if ( wanted_cell == TOOL_COMMENT_COL && ena_minus5 == False ) wanted_cell++;
	  if ( wanted_cell == TOOL_SELECT_COL ) wanted_cell++; // dont go there...
	  if ( wanted_cell == TOOL_MEASURED_COL && ena_minus3 == False )  wanted_cell++;
	  if ( wanted_cell==TOOL_MINC_COL && ena_minus2 == False ) wanted_cell++;
	  if ( wanted_cell==TOOL_MAXC_COL && ena_minus1 == False ) wanted_cell++;
 	}
      else // moving left <<<
	{
	  if ( wanted_cell==TOOL_MAXC_COL && ena_minus1 == False ) wanted_cell--;
	  if ( wanted_cell==TOOL_MINC_COL && ena_minus2 == False ) wanted_cell--;
	  if ( wanted_cell == TOOL_MEASURED_COL && ena_minus3 == False )  wanted_cell--;
	  if ( wanted_cell == TOOL_SELECT_COL ) wanted_cell--; // dont go there...
	  if ( wanted_cell == TOOL_COMMENT_COL && ena_minus5 == False ) wanted_cell--;
	}
    }

  if ( wanted_cell < TOOL_PARAM_COL ) return getLocalCols(); // wrap around to max col
  
  return wanted_cell;
}

int spec_frame::row_traverse_check( int wanted_cell )
{
  if (wanted_cell> getLocalRows() ) return 0;
  if (wanted_cell < 0 ) return getLocalRows();
  return wanted_cell;
}

int spec_frame::selectNextCell( int do_update )  // performs function to move the selected cell 9-9-93 VG
{
  int move_return = False;
  if ( move_direction != MOVE_DIR_NONE ) // invoke cursor movement if its suppose to be moving
    {
      int new_row = -1;
      int new_col = -1;
      int row = getSelectRow();  // returns select obj row
      int col = getSelectCol();  // returns select obj col
      
      //visually clear old selected cell
      bgo_frame *lastTh = getSelectedBgo(); // get pointer to last selected BGO
      if ( lastTh )
	{
	  lastTh->setSelect(0);
	  lastTh->show();
	}
      
      if ( move_direction == MOVE_DIR_RIGHT ) // move right
        {  
	  new_row = row;
	  new_col = col+1; 
	  new_col = col_traverse_check ( new_col );
        }
      else if ( move_direction == MOVE_DIR_DOWN  ) // move down
	{
	  new_row = row+1;
	  new_row = row_traverse_check ( new_row );
	  new_col = col;
	}
      else if ( move_direction == MOVE_DIR_LEFT  ) // move left
	{
	  new_row = row;
	  new_col = col-1; 
	  new_col = col_traverse_check ( new_col );
	}
      else if ( move_direction == MOVE_DIR_UP ) // move up
	{
	  new_row = row-1;
	  new_row = row_traverse_check ( new_row );
	  new_col = col; 
	}
      setAppSelect( new_row, new_col );
      lastTh = get_sbgo ( new_row, new_col ); // do the select visuals
      if ( lastTh )    // faster than an update, draw_list
	{
	  lastTh->setSelect(1);
	  lastTh->show();
	}
      move_return = True;
    }
  if ( do_update == True )
    {
      update();
      draw_list();
    }
  return ( move_return ); 
}

void spec_frame::command_exec( Widget cmd_text, XtPointer client, XmAnyCallbackStruct *cbs )
{
  spec_frame *frame = (spec_frame*)client;
  int row = frame->getSelectRow();  // returns select obj row
  int col = frame->getSelectCol();  // returns select obj col
  
  EV_Matrix_Action doing = EV_MATRIX_ACTION_EDIT; // EV_MATRIX_ACTION_NONE; - dont do this!
  int wtf = matrix_get_action ( cbs, &doing );
  
  if ( doing == (int)EV_MATRIX_ACTION_APPLY ) // we've hit an accept state
    {                                         // and wtf tells us which dir to traverse to
      char *string = XmTextGetString ( cmd_text );
      frame->set_text ( row, col, string );
      XtFree( string );
      string = NULL;
      frame->setMoveDirection( wtf );
      if ( frame->selectNextCell(False) )
	{
	  row = frame->getSelectRow();  // returns select obj row
	  col = frame->getSelectCol();  // returns select obj col
	  frame->sent_to_cmdline( frame->get_text( row, col,(int)ev_ShowExpr, frame->get_site_number() ) );
	}
       frame->update();
       frame->draw_list();
    }
  else if ( doing == (int)EV_MATRIX_ACTION_NONE )  // IE ctrl-arrowkeys
    {
      frame->setMoveDirection( wtf );
      if ( frame->selectNextCell(False) )
	{
	  row = frame->getSelectRow();  // returns select obj row
	  col = frame->getSelectCol();  // returns select obj col
	  frame->sent_to_cmdline( frame->get_text( row, col,(int)ev_ShowExpr, frame->get_site_number() ) );
 	}
       frame->update();
       frame->draw_list();
    }
}

void spec_frame::menu_param ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
    intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    bgo_frame *selectedBgo = NULL;
    int row, col;
    spec_frame *frame = (spec_frame*)evm_get_info_pointer ( widget );
    char *instr = NULL;

    TR_DEBUG1( SPEC_TOOL,BIT_2,0,"spec_frame::menu_param(%d)", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
    }
    switch ( number )
    {
      case 2 :  frame->do_copy(); break; // copy
      case 3 :  frame->do_paste();  break; // paste
      case 4 :  // delete
      {
	frame->do_copy();
	SharedMemory::lock shmLock;
	EVO_Spec *spec = frame->get_spec_ptr(); // LTXtr04779 cant delete blank row.
	if ( spec )
          {
	    spec->RemoveParameter(row);
	    frame->update();
	    frame->draw_list();
	    TR_DEBUG2 ( SPEC_TOOL, BIT_18, 0, "specTool draw_list() prm mu4 in  %s, line: %d",
			__FILE__, __LINE__ );
          }
        //  EVO_Parameter *param = frame->get_row_param( row ); // more meat.
        //  if ( param ) // LTXtr04779 cant delete blank row.
        //  {
        //      param->Destruct();
        //      param = NULL;
        //  }
      }
      break;
     /* case 5 :  // clone
      {
          SharedMemory::lock shmLock;
          EVO_Parameter *param1 = NULL, *cloner = NULL;
          param1 = frame->get_row_param( row ); // more meat.
          if ( param1 )
          {
             EVO_Spec *spec = frame->get_spec_ptr();
             if ( spec )
             {
                 int target_row = row; // spr2558, change insert functionality 2-7-96 VG
                 if ( target_row < 0 ) target_row = 0;
                 spec->InsertParameter(target_row);
                 frame->setAppRows( spec->NumberOfParameters () + ADDIT_ROWS ); // spr 2442,2538, 2-7-96 VG
                 frame->setLocalRows( spec->NumberOfParameters () +  ADDIT_ROWS ); 
                 frame->configure_object_matrix ();
                 cloner = new(BASE_SHMINFO) EVO_Parameter ( *param1, param1->GetParentSpec() );
                 frame->update();
                 frame->draw_list();
                 TR_DEBUG2 ( SPEC_TOOL, BIT_18, 0, "specTool draw_list() prm mu5 in  %s, line: %d",
                             __FILE__, __LINE__ );
             }
          }
      }
      break;*/
      case 5 :  // clear mask
      {
          SharedMemory::lock shmLock;
          EVO_Mask *lmask = frame->get_mask_ptr();  // returns the local mask pointer
          if ( lmask )
          {
              EVO_Parameter *param = frame->get_row_param( row ); // more meat.
              if ( param )
              {
                  lmask->DeleteMask ( param );
                  frame->update();
                  frame->draw_list();
                  TR_DEBUG2 ( SPEC_TOOL, BIT_18, 0, "specTool draw_list() prm mu6 in  %s, line: %d",
                           __FILE__, __LINE__ );
              }
          }
      }
      break;
      case 6 :  // insert row  10-14-95 VG
      {
          EVO_Spec *spec = frame->get_spec_ptr();
          if ( spec )
          {
              SharedMemory::lock shmLock;
              int target_row = row; // spr2558, change insert functionality 2-7-96 VG
              if ( target_row < 0 ) target_row = 0;
              spec->InsertParameter(target_row);
              frame->setAppRows( spec->NumberOfParameters () + ADDIT_ROWS ); // spr 2442,2538, 2-7-96 VG
              frame->setLocalRows( spec->NumberOfParameters () +  ADDIT_ROWS ); 
              frame->configure_object_matrix ();
              frame->update();
              frame->draw_list();
              TR_DEBUG2 ( SPEC_TOOL, BIT_18, 0, "specTool draw_list() prm mu7 in  %s, line: %d",
                           __FILE__, __LINE__ );
          }
      }
      break;
      default:
        break;
    }
}

// hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
/*void spec_frame::menu_shmoo ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
    SharedMemory::lock shmLock;
    int number = (int) client_data;
    bgo_frame *selectedBgo = NULL;
    int row, col;
    spec_frame *frame = (spec_frame*)evm_get_info_pointer ( widget );

    TR_DEBUG1( SPEC_TOOL,BIT_2,0,"spec_frame::menu_shmoo(%d)", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
    }

    EVO_Parameter * param = frame->get_row_param(row);
    if (!param)
        return;

    std::string specName = param->GetName() ? : "";

    if (specName.empty())
        return;

    Expr * minExpr = param->GetExpr(EVO_Parameter::MINIMUM);
    Expr * maxExpr = param->GetExpr(EVO_Parameter::MAXIMUM);

    std::string minVal = minExpr->DisplayCell(ev_ShowValue);
    std::string maxVal = maxExpr->DisplayCell(ev_ShowValue);

    bool minValid = !minVal.empty() && minVal[0] != '?';
    bool maxValid = !maxVal.empty() && maxVal[0] != '?';

    std::string specMin = minExpr && minValid ? (minExpr->GetName() ? : "") : "";
    std::string specMax = maxExpr && maxValid ? (maxExpr->GetName() ? : "") : "";

    std::stringstream charMessage;
    switch ( number )
    { 
        case 0: charMessage << 'X'; break;
        case 1: charMessage << 'Y'; break;
        case 2: charMessage << 'Z'; break;
    }
    charMessage << "," << specName
                << "," << specMin
                << "," << specMax
                << ",,";
    try
    {
        myCharToolLaunchPoint.LaunchTool();
        myCharToolLaunchPoint.Message(charMessage.str());
    }
    catch (std::exception&)
    {
    }
}*/

void spec_frame::menu_comment ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
    intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    int row, col;
    spec_frame *frame = (spec_frame*)evm_get_info_pointer ( widget );
    char *instr = NULL;

    TR_DEBUG1( SPEC_TOOL,BIT_2,0," spec_frame::menu_comment (%d)", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
    }
    switch ( number )
    {
    case 2 :  frame->do_copy(); break;  // copy
    case 3 :  frame->do_paste(); break; // paste
    case 4 :  
              frame->do_cut(); 
              frame->update();
              frame->draw_list();
              break;   // delete
    default:
      break;
    }
}

// 70919 09-08-2004 MEM
// this function was added to support the setting and clearing of the measured column 
// being the default mask
void spec_frame::menu_meas_col ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
    intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    spec_frame *frame = (spec_frame*)evm_get_info_pointer ( widget );
    TR_DEBUG1( SPEC_TOOL,BIT_2,0,"spec_frame::menu_meas_col (%d)", number );

    switch (number) 
    {
        case 2: // set default to measure column
            {   
                EVO_Spec *lspec = frame->get_spec_ptr();  // returns the local mask pointer
                if ( lspec == NULL ) autogen_spec();
                lspec = frame->get_spec_ptr();  // returns the local mask pointer

                EVO_Mask *lmask = frame->get_mask_ptr();  // returns the local mask pointer
                if ( lmask == NULL ) autogen_mask();  // were gonna need one, people.
                lmask = frame->get_mask_ptr();  // returns the local mask pointer
                if ( lmask && lspec )
                {
                  lmask->SetDefaultMask ( EVO_Parameter::MEASURED, lspec );  
                }
                frame->update();
                frame->draw_list();
            }
          break;
          case 3:
            {
                EVO_Mask *lmask = frame->get_mask_ptr();  // returns the local mask pointer
                if ( lmask == NULL ) autogen_mask();  // were gonna need one, people.
                lmask = frame->get_mask_ptr();  // returns the local mask pointer
                if ( lmask )
                {
                    lmask->ClearDefaultMask();
                }
                frame->update();
                frame->draw_list();
            }
          break;
        default:
            break;
    }

}

void spec_frame::menu_meas ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
    intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    spec_frame *frame = (spec_frame*)evm_get_info_pointer ( widget );
    int row, col;

    TR_DEBUG1( SPEC_TOOL,BIT_2,0,"spec_frame::menu_meas (%d)", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
    }
    switch ( number )
    {
      case 2 :  // Clear Mask...
      {
          // 70919 09-08-2004 MEM
          EVO_Parameter *param = frame->get_row_param( row ); // more meat.
          if ( param )
          {
              EVO_Mask *lmask = NULL;

              if ( param->GetExpr(EVO_Parameter::MEASURED) ) {
          
                  lmask = frame->get_mask_ptr();  // returns the local mask pointer
                  if ( lmask == NULL ) autogen_mask();  // were gonna need one, people.
                  lmask = frame->get_mask_ptr();  // returns the local mask pointer
                  if ( lmask )
                  {
                      param = frame->get_row_param( row ); // more meat.
                      if ( param )
                      {
                          lmask->DeleteMask ( param );
                          frame->update();
                          frame->draw_list();
                      }
                  }
              }
          }

      }
      break;
        case 3 :  // expr...
        {
            // 70919 09-08-2004 MEM moved to item 3 to be consistant that the examine be the
            // last item in a section
            SharedMemory::lock shmLock;
            EVO_Parameter *param = frame->get_row_param( row ); // more meat.
            if ( param )
            {
                if ( param->GetExpr(EVO_Parameter::MEASURED) ) 
                    if (  expr_comm->examine_object( param->GetExpr(EVO_Parameter::MEASURED) ) )
                        set_watch_cursor();
            }
        }
        break;
    }
}
void spec_frame::menu_constraint ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
    intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    spec_frame *frame = (spec_frame*)evm_get_info_pointer ( widget );
    int row, col;
    char *instr = NULL;

    TR_DEBUG1( SPEC_TOOL,BIT_2,0,"spec_frame::menu_constraint_ (%d)", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
    }
    switch ( number )
    {
      case 2 :  frame->do_copy(); break; // copy
      case 3 :  frame-> do_paste(); break; // paste
      case 4 :  // delete
      {
	 frame->do_copy();
	SharedMemory::lock shmLock;
	EVO_Parameter *param = frame->get_row_param( row ); // more meat.
	if ( param )
          {
	    if ( col == TOOL_MINC_COL )
              {
		param->DeleteExpr ( EVO_Parameter::MIN_CONSTRAINT );
		param->AllocExpr ( EVO_Parameter::MIN_CONSTRAINT );
              }
	    else if ( col == TOOL_MAXC_COL )
              {
		param->DeleteExpr ( EVO_Parameter::MAX_CONSTRAINT );
		param->AllocExpr ( EVO_Parameter::MAX_CONSTRAINT );
              }
	    frame->update();
	    frame->draw_list();
          }
      }
      break;
    case 5 :  // expr...
      {
          SharedMemory::lock shmLock;
          EVO_Parameter *param = frame->get_row_param( row ); // more meat.
          if ( param )
          {
              Expr *expr = NULL;
              if ( col == TOOL_MINC_COL ) expr = param->GetExpr ( EVO_Parameter::MIN_CONSTRAINT );
              else if ( col == TOOL_MAXC_COL )  expr = param->GetExpr ( EVO_Parameter::MAX_CONSTRAINT );
              if ( expr )
                  if (  expr_comm->examine_object( expr ) )
                      set_watch_cursor();
          }
      }
      break;
    }
}

void spec_frame::menu_cell ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
    intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    int row = -1, ui_col = -8;
    spec_frame *frame = (spec_frame*)evm_get_info_pointer ( widget );
    char *instr = NULL;
    EVO_Parameter *param = NULL;
    EVO_Mask *lmask = NULL;
    
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        ui_col = frame->getSelectCol();
    }
    TR_DEBUG5( SPEC_TOOL,BIT_2,0,"spec_frame::menu_cell (%d) paste buffer = %s for %d,%d,%d",
	       number, EV_NS(paste_buffer), row, ui_col, frame->ui_to_object_col ( ui_col ) );
    switch ( number )
      {
      case 2 :   frame->do_copy(); break;  // copy
      case 3 :   frame->do_paste(); break;  // paste
      case 4 :   // delete
      { 
	 frame->do_copy();
	SharedMemory::lock shmLock;
	param = frame->get_row_param( row ); // more meat.
          if ( param )
          {
	      int col = frame->ui_to_object_col ( ui_col );
              param->DeleteExpr ( col );
              frame->update();
              frame->draw_list();
          }
      }
      break;
      case 5 :    // clear mask
      {
          SharedMemory::lock shmLock;
          lmask = frame->get_mask_ptr();  // returns the local mask pointer
          if ( lmask == NULL ) autogen_mask();  // were gonna need one, people.
          lmask = frame->get_mask_ptr();  // returns the local mask pointer
          if ( lmask )
          {
              param = frame->get_row_param( row ); // more meat.
              if ( param )
              {
                  lmask->DeleteMask ( param );
                  frame->update();
                  frame->draw_list();
              }
          }
      }
      break;
      case 6 :   // set fixed mask
      {
          SharedMemory::lock shmLock;
          lmask = frame->get_mask_ptr();  // returns the local mask pointer
          if ( lmask == NULL ) autogen_mask();  // were gonna need one, people.
          lmask = frame->get_mask_ptr();  // returns the local mask pointer
          if ( lmask )
          {
	      int col = frame->ui_to_object_col ( ui_col );
              param = frame->get_row_param( row ); // more meat.
              if ( param )
              {
                  lmask->ChangeMask( param, col ); // makes fixed mask
                  frame->update();
                  frame->draw_list();
              }
          }
      }
      break;
      case 7 :   // expr...
      {
          SharedMemory::lock shmLock;
	  int col = frame->ui_to_object_col ( ui_col );
          EVO_Parameter *param_inner = frame->get_row_param( row ); // more meat.
          if ( param_inner )
          {
              if ( param_inner->GetExpr(col) )
                  if (  expr_comm->examine_object( param_inner->GetExpr(col) ) )
                      set_watch_cursor();
          }
      }
      break;
      default:
        break;
   }
}
void spec_frame::menu_cat ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
    intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    spec_frame *frame = (spec_frame*)evm_get_info_pointer ( widget );
    int row = -1, ui_col = -8;
    char *instr = NULL;

    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        ui_col = frame->getSelectCol();
    }
    TR_DEBUG4( SPEC_TOOL,BIT_2,0,"spec_frame::menu_cat(%d) for %d,%d,%d",
	       number, row, ui_col, frame->ui_to_object_col ( ui_col ) );
    switch ( number )
    {
      case 2 :   // copy cat
      {
          EVO_Spec *lspec = frame->get_spec_ptr(); // LTXtr04832 no category copy anymore.
          if ( lspec )
          {
              SharedMemory::lock shmLock;  // get semaphore
	      int col = frame->ui_to_object_col ( ui_col );
              copy_locale = lspec->GetCategoryNumber(col);
          }
      }
      break;
       case 3 :   // paste
       {
          EVO_Spec *lspec = frame->get_spec_ptr(); // LTXtr04832 no category copy anymore.
          if ( lspec )
          {
              SharedMemory::lock shmLock;  // get semaphore
	      int col = frame->ui_to_object_col ( ui_col );
              paste_locale = lspec->GetCategoryNumber(col);
              copy_min_typ_max ( lspec, copy_locale, paste_locale ); // LTXtr04832 no category copy anymore.
          }
          frame->update();
          frame->draw_list();
       }
        break;
      case 4 :   // delete
      {
          EVO_Spec *lspec = frame->get_spec_ptr();  // returns the local mask pointer
          if ( lspec )
          {
              SharedMemory::lock shmLock;  // get semaphore
	      int col = frame->ui_to_object_col ( ui_col );
              int cat_num = lspec->GetCategoryNumber(col);
              lspec->DeleteCategory( cat_num );
              frame->setAppCols( lspec->NumberOfCategories()*3 +  ADDIT_COLS );// spr.2442,2538, 2-7-96 VG
              frame->setLocalCols( lspec->NumberOfCategories()*3 + ADDIT_COLS );
              frame->configure_object_matrix ();
              frame->update();
              frame->draw_list();
          }
      }
      break;
      case 5 :   // mask column
      {
          EVO_Parameter *param = NULL;
          EVO_Spec *lspec = frame->get_spec_ptr();  // returns the local mask pointer
          EVO_Mask *lmask = frame->get_mask_ptr();  // returns the local mask pointer
          if ( lmask == NULL ) autogen_mask();  // were gonna need one, people.
          lmask = frame->get_mask_ptr();  // returns the local mask pointer
          if ( lmask && lspec )
          {
              SharedMemory::lock shmLock;  // get semaphore
              int ii, pms = lspec->NumberOfParameters();
	      int col = frame->ui_to_object_col ( ui_col );
	      for ( ii= 0; ii< pms; ii++)
              {
                  param = lspec->GetParameter(ii);
                  if ( param )
                      lmask->ChangeMask ( param, param->GetSubcategory(col) );
              }
              frame->update();
              frame->draw_list();
          }
      }
      break;
      case 6 :  // set active category
      {
          EVO_Spec *lspec = frame->get_spec_ptr();  // returns the local mask pointer
          if ( lspec )
          {
              SharedMemory::lock shmLock;  // get semaphore
	      int col = frame->ui_to_object_col ( ui_col );
              int cat_num = lspec->GetCategoryNumber(col);
              lspec->SetActiveCategory( cat_num );
              frame->setAppCols( lspec->NumberOfCategories()*3 +  ADDIT_COLS ); // spr.2442,2538, 2-7-96 VG
              frame->setLocalCols( lspec->NumberOfCategories()*3 + ADDIT_COLS );
              frame->configure_object_matrix ();
              frame->update();
              frame->draw_list();
          }
      }
      break;
      case 7 :  // insert category
      {
          EVO_Spec *lspec = frame->get_spec_ptr();  // returns the local mask pointer
          if ( lspec )
          {
              SharedMemory::lock shmLock;  // get semaphore
	      int col = frame->ui_to_object_col ( ui_col );
              int cat_num = lspec->GetCategoryNumber(col);
              lspec->InsertCategory( cat_num );
              frame->setAppCols( lspec->NumberOfCategories()*3 +  ADDIT_COLS ); // spr.2442,2538, 2-7-96 VG
              frame->setLocalCols( lspec->NumberOfCategories()*3 + ADDIT_COLS );
              frame->configure_object_matrix ();
              frame->update();
              frame->draw_list();
          }
      }
      break;
    case 8 : // change default mask
      { // find out if were in a min,typ or max column...
	EVO_Spec *lspec = frame->get_spec_ptr();  // returns the local mask pointer
	if ( lspec == NULL ) autogen_spec();
	lspec = frame->get_spec_ptr();  // returns the local mask pointer
	
	EVO_Mask *lmask = frame->get_mask_ptr();  // returns the local mask pointer
	if ( lmask == NULL ) autogen_mask();  // were gonna need one, people.
	lmask = frame->get_mask_ptr();  // returns the local mask pointer
	if ( lmask && lspec )
          {
	    SharedMemory::lock shmLock; // get semaphore
	    int col = frame->ui_to_object_col ( ui_col );
	    switch ( col%3 ) // r10.2_LTXun03771
	      {
	      case 0: lmask->SetDefaultMask ( EVO_Parameter::MINIMUM, lspec );  break;
	      case 1: lmask->SetDefaultMask ( EVO_Parameter::TYPICAL, lspec );  break;
	      case 2: lmask->SetDefaultMask ( EVO_Parameter::MAXIMUM, lspec );  break;
	      default: lmask->ClearDefaultMask(); break;
	      }
 	    frame->update();
	    frame->draw_list();
          }
      }
    break;
    case 9 : // clear default mask
      {
	EVO_Spec *lspec = frame->get_spec_ptr();  // returns the local mask pointer
	EVO_Mask *lmask = frame->get_mask_ptr();  // returns the local mask pointer
	if ( lmask == NULL ) autogen_mask();  // were gonna need one, people.
	lmask = frame->get_mask_ptr();  // returns the local mask pointer
	if ( lmask && lspec )
          {
	    SharedMemory::lock shmLock; // get semaphore
	    lmask->ClearDefaultMask();
	    frame->update();
	    frame->draw_list();
          }
      }
      break;
    case 10: // inherit category... dialog LTXun03773
       manage_cat_finder();
      break;
    case 11:  // uninherit category LTXun03773
      {
	SharedMemory::lock shmLock; // get semaphore
	EVO_Spec *lspec = frame->get_spec_ptr();  // returns the local mask pointer
	if (!lspec) break; // no catagories and will crash the spec tool
        int col = frame->ui_to_object_col ( ui_col );
	int cat_num = lspec->GetCategoryNumber(col); // convert to cat number
	int from_num = lspec->GetCategoryInheritanceParent ( cat_num ); // inherited from
	const char *this_cat = lspec->GetCategoryName(cat_num ); // convert to str
	const char *from_cat = lspec->GetCategoryName( from_num ); // convert to str
	if ( lspec->UninheritCategory ( from_cat, this_cat ) ) // uninherit !
	  {
	    frame->update();
	    frame->draw_list();
	  }
      }
    break;
    case 12:  //  inherited from LTXun03773
      {
	SharedMemory::lock shmLock; // get semaphore
	EVO_Spec *lspec = frame->get_spec_ptr();  // returns the local mask pointer
	if ( lspec )
	  {
	    int col = frame->ui_to_object_col ( ui_col );
	    int cat_num = lspec->GetCategoryNumber(col); // convert to cat number
	    int from_num = lspec->GetCategoryInheritanceParent ( cat_num ); // inherited from
	    if ( from_num >= 0 )
	      {
		const char *from_cat = lspec->GetCategoryName( from_num ); // convert to str
		inherited_from ( from_cat );
	      }
	    else inherited_from ( "Not Inherited." );
	  }
	    else inherited_from ( "No Spec." );
      }
    break;
    default:
      break;
   }
}
    
bgo_frame* spec_frame::userCreateBgo()  
{
    SpecBgo* return_bgo = new SpecBgo ( local_coord, local_gcm );  // default bgo_frame
     // constructor, when a new type bgo_frame is used, put it's constructor here.
    return_bgo->setIdentity ( BGO_SAFE, False);       // make bgo undisplayable
    return_bgo->setIdentity ( BGO_SELECT_DISABLE, 0); // not disabled
    return_bgo->setIdentity ( BGO_SELECT, 0);  // unselected
    return_bgo->setIdentity ( SPEC_BGO_MODE , 0);  
    return_bgo->setIdentity ( SPEC_BGO_SPECIAL,  0);  
    return_bgo->setIdentity ( SPEC_BGO_TRIANGLE, 0);
    return_bgo->setIdentity ( SPEC_BGO_MINTYPMAX, BGO_QUERY); // un"typed"
    return_bgo->setColors ( 4, 0 );
    return ( (bgo_frame *)return_bgo );   // send it back to matrix_frame::getBgo()
}

void spec_frame::update() // 5-4-95 VG
{
   TR_DEBUG0 ( SPEC_TOOL, BIT_16, 0, "ENTER spec_frame::update() " );
   layoutMatrix(); // layout bgos
   simpleConnect();
   TR_DEBUG0 ( SPEC_TOOL, BIT_16, 0, "EXIT spec_frame::update()" );
}

int spec_frame::getWidth ( int ui_col ) 
{ 
   int col = ui_to_object_col ( ui_col );
   TR_DEBUG2( SPEC_TOOL, BIT_17, 0,
      "ENTER spec_frame::getWidth ( col = %d ) objcol = %d", ui_col, col );
   if ( col < 0 )
   {
       if ( col == -1 ) return (  col_minus1 );
       else if ( col == -2 )  return ( col_minus2 );
       else if ( col == -3 )  return ( col_minus3 );
       else if ( col == -4 )  return ( col_minus4 );
       else if ( col == -5 )  return ( col_minus5 );
       else if ( col == -6 )  return ( col_minus6 ); // 5-4-95 VG
   }
     else if ( col >= widths_length ) return ( default_width ); // 4-20-93 VG
       else return ( user_widths[col] );
  return (0);
}

// sets an entry in the width array, it will expand ( never contracts ) if
// there isnt room for it in the current array.
void spec_frame::setWidth ( int ui_col, int width )
{
   int col = ui_to_object_col ( ui_col );
   TR_DEBUG3( SPEC_TOOL, BIT_17, 0,
      "ENTER spec_frame::setWidth (col = %d, width = %d)  objcol = %d", ui_col, width, col );
   int number, *temp_array = NULL;

   if ( col < 0 ) // the "static" columns
   { 
       if ( col == -1 ) col_minus1 = width;
       else if ( col == -2 ) col_minus2 = width;
       else if ( col == -3 ) col_minus3 = width;
       else if ( col == -4 ) col_minus4 = width;
       else if ( col == -5 ) col_minus5 = width;
       else if ( col == -6 ) col_minus6 = width; // 5-4-95 VG
      return;
   }
   if ( widths_length == 0 )
   {
      user_widths = new int[col+5];  // make new array
      widths_length = col + 5;         // report new length
      for ( number = 0; number < widths_length; number ++ )  // initialize
         user_widths[number] = default_width;
   }
   else if ( col > widths_length )  // need to expand height array
   {
      temp_array = new int[col+5];  // make new array
      for ( number = 0; number < widths_length; number ++ )
        if ( number < widths_length )
            temp_array[number] = user_widths[number];  // copy in old
         else
           temp_array[number] = default_width; // initialize
      delete user_widths;   // dump old array
      user_widths = temp_array;  // assign new array
      widths_length = col + 5; // report new length
   }
   // otherwise its fine
   user_widths[col] = width;  // set value
   TR_DEBUG0 ( SPEC_TOOL, BIT_17, 0,"EXIT  spec_frame::setWidth()");
}

int spec_frame::getPixelAtCol ( int col_index ) // returns origin pixel for col index
{
   TR_DEBUG1 ( SPEC_TOOL, BIT_17, 0,
      "ENTER spec_frame::getPixelAtCol( col_index = %d)", col_index );
   int cumm_width = 0;
   if ( col_index == -1 ) return ( cumm_width );
   cumm_width += col0_width;
   for ( int col = 0; col < col_index; col++ )
     cumm_width += getWidth(col);
   return ( cumm_width );
}

int spec_frame::getMaxColPixel () // returns total height in pixels
{
   TR_DEBUG0 ( SPEC_TOOL, BIT_17, 0,
      "ENTER spec_frame::getMalColPixel ()" );
   int cumm_width = 0;
   for ( int col = TOOL_PARAM_COL; col <widths_length; col++ )
     cumm_width += getWidth(col);
   return ( cumm_width );
}

void spec_frame::layoutMatrix()
{
   TR_DEBUG4 ( SPEC_TOOL, BIT_16, 0,"ENTER spec_frame::layoutMatrix() matrix is %d x %d window is %d,%d",
        local_rows, local_cols, window_width, window_height );
   int row, column, count;
   int cumm_width = 0;
   int cumm_height = 0;
   bgo_frame *temp = NULL;
   int *col_scan = NULL;
   int *row_scan = NULL;  // faster access !! 5-4-95 VG

   col_scan = new int[getLocalCols()+10];
   row_scan = new int[getLocalRows()+10];
   
   for ( count=0; count < getLocalCols()+9; count++ )
       col_scan[count] = TOOL_LAST_COL;
   
   for ( count=0; count < getLocalRows()+9; count++ )
       row_scan[count] = TOOL_LAST_COL;

   created_rows = 0;  // init these 7-18-93 VG
   created_cols = 0;
   cumm_width = cumm_height = 0;
   
   for ( count=0; count < cache_length; count++ )  // safe the bgo_cache
      if ( bgo_cache[count] != NULL ) bgo_cache[count]->resetSafe();
   local_bgo_counter = 0; // reset bgo_counter
   
   TR_DEBUG3 ( SPEC_TOOL, BIT_18, 0,
               "spec_frame::layoutMatrix() cleared cache, length = %d.  Select is at %d,%d",
      cache_length,  selected_row, selected_col );

   for ( count = TOOL_PARAM_COL; count < TOOL_DATA_COL; count++ ) 
   {
       if ( show_column( count ) )
       {
           col_scan[created_cols] = count;
           cumm_width += getWidth ( count );
           created_cols++;
           TR_DEBUG5 ( SPEC_TOOL, BIT_16, 0,
                       "spec_frame::layoutMatrix() count = %d, cummW = %d, w = %d, created = %d, win w = %d",
                       count, cumm_width, getWidth ( count ), created_cols, window_width );
       }
   }
   
   if ( cumm_width < window_width )  // (well always do the 6 static cols) havent reached the window edge yet
   {
       for ( column = scroll_col; column < getLocalCols(); column++ ) // scan across row -1, column titles
       {
           col_scan[created_cols] = column;
           cumm_width += getWidth ( column );
           created_cols++;
           TR_DEBUG5 ( SPEC_TOOL, BIT_16, 0,
                       "spec_frame::layoutMatrix() scrollable col = %d, w = %d, cummW = %d, created = %d, win w = %d",
              column, getWidth ( column ), cumm_width, created_cols, window_width );
           if ( cumm_width > window_width ) break;   //  reached the window edge, bail
       }
   }        ////   -----------------------------------------------------  now we know how many across
   TR_DEBUG2 ( SPEC_TOOL, BIT_16, 0,
               "spec_frame::layoutMatrix() will create %d columns from %d",
               created_cols, scroll_col );
   
   count = 0; 
   cumm_height += getHeight( -1 );
   row_scan[created_rows] = -1;
   created_rows++;
   
   if ( cumm_height < window_height ) //not at window bottom yet...
   {
       for ( row = scroll_row; row < getLocalRows(); row++ ) // layout & connect up bgos.
       {
           row_scan[created_rows] = row; 
           cumm_height += getHeight( row );
           created_rows++;
           if ( cumm_height > window_height ) break;   // bail when whe reach window bottom
       }
   }          ////   -----------------------------------------------------  now we know how many down
   TR_DEBUG2 ( SPEC_TOOL, BIT_16, 0,
               "spec_frame::layoutMatrix() will create %d rows from %d", created_rows, scroll_row );
       
   cumm_width = 0; 
   for ( column = 0; column < created_cols; column++ )  // -----------------------layout the bgos
   {
       cumm_height = 0;
       for ( row = 0; row < created_rows; row++ )
       {
           temp = getBgo( local_bgo_counter );
           if ( temp )
           {
               TR_DEBUG7 ( SPEC_TOOL, BIT_16, 0,
                           "spec_frame::layoutMatrix() setting up bgo 0x%X for %d,%d as %d,%d, %d,%d",
                           temp, row_scan[row], col_scan[column],
                           cumm_width, cumm_height,
                           getWidth( col_scan[column] ), getHeight( row_scan[row] )  );
               temp->configureBgo ( cumm_width, cumm_height, getWidth( col_scan[column] ), getHeight( row_scan[row] ) );
               temp->setAppCoord ( row_scan[row], col_scan[column] );
               temp->setSafe();
               if ( row_scan[row] == selected_row && col_scan[column] == selected_col )
                   temp->setSelect(1);
               local_bgo_counter++;
           }
           cumm_height += getHeight( row_scan[row] );
       }
       cumm_width += getWidth ( col_scan[column] );
   }

   delete []row_scan;
   delete []col_scan;

   TR_DEBUG0 ( SPEC_TOOL, BIT_16, 0,"EXIT spec_frame ::layoutMatrix()");
}

void  spec_frame::draw_list() 
{
   TR_DEBUG0 ( SPEC_TOOL, BIT_16, 0,"ENTER spec_frame::draw_list()");
   int tempX, largestX = 0;  // code to clear area where nothing is
   int tempY, largestY = 0;  // displayed... 8-2-93 VG
//   clearWindow();
   for ( int row=0; row < cache_length; row++ )
   {
      if ( bgo_cache[row] != NULL )
         if (bgo_cache[row]->getSafe() == True ) 
         {
           bgo_cache[row]->show( 0,0,32000,32000 );  
           tempX = bgo_cache[row]->xPos() + bgo_cache[row]->xExt();
           tempY = bgo_cache[row]->yPos() + bgo_cache[row]->yExt();
           if ( tempX > largestX ) largestX = tempX;
           if ( tempY > largestY ) largestY = tempY;
         }
   }
   if ( largestX < getWindowWidth() ) 
       XClearArea ( local_gcm->get_display(), local_coord->getSwid(),
                    largestX+1, 0, 0, 0, False );
   if ( largestY < getWindowHeight() ) 
       XClearArea ( local_gcm->get_display(), local_coord->getSwid(),
                    0, largestY+1, 0, 0, False );
   TR_DEBUG0 ( SPEC_TOOL, BIT_16, 0,"EXIT  spec_frame::draw_list()");
}

void spec_frame::condition_bgo ( bgo_frame *xbgo )  // to setup all these param/spec/mask things! 5-24-95 VG
{
    int arow = xbgo->getAppRow();
    int acol = ui_to_object_col ( xbgo->getAppCol() );
    xbgo->setIdentity(BGO_SELECT_DISABLE, 0); // not disabled
    /////   xbgo->setIdentity(BGO_SELECT, 0);  // unselected
    xbgo->setIdentity(SPEC_BGO_MODE, 0);  
    xbgo->setIdentity(SPEC_BGO_SPECIAL, 0);  
    xbgo->setIdentity(SPEC_BGO_TRIANGLE, 0);  
    xbgo->setIdentity(SPEC_BGO_MINTYPMAX, BGO_QUERY ); // un"typed"
    xbgo->setColors ( 4, 0 );
    xbgo->labelString( NULL );
    if ( arow == TOOL_HEADER_ROW && acol < TOOL_DATA_COL ) 
    {
	xbgo->setIdentity( BGO_FG, GCM_CELL_FG );
        xbgo->setIdentity( BGO_SELECT_DISABLE, GCM_CELL_HEADER );
        if ( acol == TOOL_PARAM_COL ) xbgo ->labelString (  "Parameter" );
        else if ( acol == TOOL_COMMENT_COL ) xbgo ->labelString ( "Comment" );       
        else if ( acol == TOOL_SELECT_COL ) xbgo ->labelString ( "Selected Value" );       
        else if ( acol == TOOL_MEASURED_COL ) 
        {
            xbgo ->labelString ( "Measured Value" ); 

            // 70919 09-07-2004 MEM
            if ( local_mask && EVO_Parameter::MEASURED == local_mask-> GetDefaultMask()) 
            {
                xbgo->setIdentity(SPEC_BGO_TRIANGLE, 1);
            }
        }
        else if ( acol == TOOL_MINC_COL ) xbgo ->labelString ( "Minimum Constraint" );       
        else if ( acol == TOOL_MAXC_COL ) xbgo ->labelString ( "Maximum Constraint" );
        return;
    }
    else xbgo->setIdentity( BGO_FG, GCM_CELL_FG );

    if ( acol == TOOL_SELECT_COL ) xbgo->setIdentity( BGO_SELECT_DISABLE, GCM_CELL_READONLY );
    if ( arow == TOOL_HEADER_ROW ) // titles and cat stuff
    {
        if ( acol >= 0 ) // its in cat/subcat land
    	  {
    	  if ( local_mask )
    	    {
    	      if ( EVO_Parameter::GetSubcategory((EVO_Parameter::ParamExpression)acol) == local_mask-> GetDefaultMask() )
              {
                  xbgo->setIdentity(SPEC_BGO_TRIANGLE, 1); 
              }
    	    }
            xbgo->setIdentity( SPEC_BGO_MINTYPMAX, EVO_Parameter::GetSubcategory((EVO_Parameter::ParamExpression)acol) );
            if ( local_spec )
            {
                SharedMemory::lock shmLock;  // get semaphore
                int cat_num = local_spec->GetCategoryNumber(acol);
                xbgo->labelString ( local_spec->GetCategoryName ( cat_num ) );
                if ( cat_num == local_spec->GetActiveCategory() ) xbgo->setColors( BGO_QUERY, MASK_COLOR ); // active cat mask color
            }
        }
    }
    else // param data rows, columns
    {
        int xcolor = -1; // default color = none 
        Expr* expr = NULL; 
        EVO_Parameter *param = get_row_param( arow );
        if ( param )
        {
            SharedMemory::lock shmLock;  // get semaphore
            if ( acol == TOOL_PARAM_COL ) xbgo->labelString (param->GetName() ); /// do text stuff .............
            else if ( acol == TOOL_COMMENT_COL ) xbgo->labelString( param->GetComment() );       
            else if ( acol == TOOL_MEASURED_COL )
            {
                expr = param->GetExpr( EVO_Parameter::MEASURED );
                if (expr )
                {
                    xbgo->labelString (expr->DisplayCell( (ev_ExprDisplayMode)ev_ShowValue) );  // always show value ...
                    if ( expr->IsAttributeSet() ) xbgo->setIdentity ( SPEC_BGO_SPECIAL, 1);
                }
                expr = param->GetExpr(EVO_Parameter::MASK); // spr.2153 10-26-95 VG 
                if (expr)
                {
                    if ( expr->GetIntValue() == (int)EVO_Parameter::MEASURED )
                        xcolor = SUBCAT_TEXT_COLOR; // maskbyproduct color
                }
                //EVO_Mask *lmask = get_mask_ptr();  // returns the local mask pointer
                if ( local_mask )
                {
 		  int where = local_mask->FindPMaskIndex ( param );  // see if mask directly calls param
  		  if ( where >= 0 ) // -1 if not in mask
   		  {
       		         EVO_ParameterMask *pmm = local_mask->GetParameterMask( where );
       			if ( pmm )  // check in case the rug has been pulled out from under us...
       			{
        		   if ( pmm->GetMask() == (int)EVO_Parameter::MEASURED ) // do we match ?
          			   xcolor = MASK_COLOR; // actual active cat mask color
        		}
    		   }
    		}
                if ( xcolor != -1 ) xbgo->setColors( BGO_QUERY, xcolor ); // active cat mask color
                return;
            }
            else if ( acol == TOOL_MINC_COL )  
            {
                expr = param->GetExpr(EVO_Parameter::MIN_CONSTRAINT );
                if (expr )
                {
                    xbgo->labelString ( expr->DisplayCell( (ev_ExprDisplayMode)getExprDisplay()) );
                    if ( expr->IsAttributeSet() ) xbgo->setIdentity ( SPEC_BGO_SPECIAL, 1);
                }
                else return;
            }
            else if ( acol == TOOL_MAXC_COL )  
            {
                expr = param->GetExpr(EVO_Parameter:: MAX_CONSTRAINT );
                if (expr )
                {
                    xbgo->labelString ( expr->DisplayCell( (ev_ExprDisplayMode)getExprDisplay()) );
                    if ( expr->IsAttributeSet() ) xbgo->setIdentity ( SPEC_BGO_SPECIAL, 1);
                }
                else return;
            }
            else if ( acol == TOOL_SELECT_COL ) 
            {
                expr = param->GetExpr(EVO_Parameter::SELECTED );
                if ( expr )
                {
                    xbgo->labelString (expr->DisplayCell( (ev_ExprDisplayMode)ev_ShowValue) );  // always show value ...
                    if ( expr->IsAttributeSet() ) xbgo->setIdentity ( SPEC_BGO_SPECIAL, 1 );
                }
                else return;
            }
            else // data columns   
            {
                expr = param->GetExpr( acol ); // set the text first       
                if ( expr )
		  {
		    xbgo->labelString ( expr->DisplayCell( (ev_ExprDisplayMode)getExprDisplay()) );
                    if ( expr->IsAttributeSet() ) xbgo->setIdentity ( SPEC_BGO_SPECIAL, 1);
		    if ( param->IsInheritedExpr( acol ) )  //if inherited, change text color
		      xbgo->setIdentity( BGO_FG, INHERIT_TEXT_COLOR );
		  }
		
                int cat_num = local_spec->GetCategoryNumber(acol);  // what category is this cell in
                int acat = local_spec->GetActiveCategory();         // which category is active, if any
                int target_index = (int)EVO_Parameter::NO_PARAM_EXPR;  // target = masked position index
                int subcatx = (int)param->GetSubcategory((EVO_Parameter::ParamExpression)acol); // is cell col min,typ or max ?

                if ( subcatx == (int)EVO_Parameter::MAXIMUM ) // a data area max column
		  xbgo->setIdentity( SPEC_BGO_MINTYPMAX, MAXED_DATA ); // so draw the double right side line
                
                if ( cat_num == acat )  // the cell is within the active category
                   xcolor = CAT_COLOR; // cool look for unmasked cells in active cat.

                expr = param->GetExpr(EVO_Parameter::MASK); // ask the parameter what it THINKS is masked
                if (expr)
		  {  // the target_index value will be either MIN/TYP/MAX or a column number for a fixed mask.
		    target_index = expr->GetIntValue();  // these will be in the maskbyproduct color not amsk color.
		    if ( target_index < 0 ) // its a floater ( i.e. MIN, TYP or MAX )
		      {
			if ( cat_num == acat ) // if we are in the active cat, it may be here
			  if ( (int)param->GetSubcategory((EVO_Parameter::ParamExpression)acol) == target_index ) 
			    xcolor = SUBCAT_TEXT_COLOR; // maskbyproduct color, not MASK_COLOR from LTXsj20780
		      }
		    else // its a fixed mask
		      {
			if ( acol == target_index )
			  xcolor = SUBCAT_TEXT_COLOR; // maskbyproduct color, not MASK_COLOR from LTXsj20780
		      }
		  }
		
                if ( local_mask )
		  {
 		    int where = local_mask->FindPMaskIndex ( param ); // see if mask directly calls param
  		    if ( where >= 0 ) // -1 if not in mask
		      {
       		        EVO_ParameterMask *pmm = local_mask->GetParameterMask( where );
       		        if ( pmm )  // check in case the rug has been pulled out from under us...
			  {
       			    target_index = pmm->GetMask();
                            if ( target_index < 0 ) // its a floater ( i.e. MIN, TYP or MAX )
			      {
                                if ( cat_num == acat ) // if we are in the active cat, it may be here
                                  if ( subcatx == target_index ) 
				    xcolor = MASK_COLOR; // LTXsj20780 actual active cat mask color
			      }
                            else // fixed mask
			      {
                                if ( acol == target_index )
				  xcolor = MASK_COLOR; //LTXsj20780  actual active cat mask color
			      } 
			  }
		      }
		  }
                if ( xcolor != -1 ) xbgo->setColors( BGO_QUERY, xcolor ); // active cat mask color  
            }
        }
    }
}

void  spec_frame::update_screen_fast () // LTXtr04333 An expression is jammed when... 7-29-97 VG  
{
  TR_DEBUG0 ( SPEC_TOOL, BIT_16, 0,"ENTER spec_frame::update_screen_fast()");
  // first we check the category, if it has changed, then redo all
  // then check that pesky transaction count abd do something in the cells 
  //     that can be affected by it.
  
  SharedMemory::lock shmLock;
  TransCounter64 temp_count, master_TC, xcount;
  int arow = -1 , acol = -1, count = 0;
  Expr *frumpy = NULL;
  master_TC = temp_count = get_trans_count(); // init the transaction counter values

  if ( local_spec )
    if ( last_display_category != local_spec->GetActiveCategory()  ) // have to do it all! or most ?
      {
	update();
	draw_list();
      }
  // walk thru the bgo cache, decompose it 
  for ( count=0; count<cache_length; count++ )
    {
      if ( bgo_cache[count] != NULL )
	if ( bgo_cache[count]->getSafe() == True )
	  {
	    // where are they located ??
	    arow = bgo_cache[count]->getAppRow();
	    acol = bgo_cache[count]->getAppCol();
	    frumpy = get_cell_expr ( arow, acol );  // returns meat or air.
	    if ( frumpy  ) // have to do more about it. 
	      {    // the "selected" column does not seem to be updating properly - Why ? we'll have to do it manually
		if ( master_TC < ( xcount = frumpy->GetTransactionCount()) /* || acol == TOOL_SELECT_COL */ )
		  {
		    if ( xcount > temp_count ) temp_count = xcount;
		    condition_bgo ( bgo_cache[count] ); 
		    bgo_cache[count]->show( 0,0,32000,32000 );  
		  }
	      }
	  }
      set_trans_count (temp_count);      
    }  
}

void spec_frame::set_visible_min_cat ( int state ) // LTXun03774 
{
  if ( show_min_cat != state )
    {
      show_min_cat = state;
      map_object_to_ui();
    }
}

void spec_frame::set_visible_typ_cat ( int state ) // LTXun03774  
{
  if ( show_typ_cat != state )
    {
      show_typ_cat = state;
      map_object_to_ui();
    }
}

void spec_frame::set_visible_max_cat ( int state ) // LTXun03774  
{
  if ( show_max_cat != state )
    {
      show_max_cat = state;
      map_object_to_ui();
    }
}

void spec_frame::set_visible_mintypmax( int minv, int typv, int maxv ) // LTXun03774  
{
  show_min_cat = minv;
  show_typ_cat = typv;
  show_max_cat = maxv;
  map_object_to_ui();
}

int spec_frame::ui_to_object_col ( int ui_col ) // returns real spec col based on ui coordinate
{ 
  if ( ui_col > -1 && ui_col < map_len )
      return ui_col_map[ui_col];
  return ui_col;  
}

void spec_frame::map_object_to_ui () // builds real coord to ui coord mapping
{
  // determine how many we need now. 
  int nn, cats = 128, new_len = 0;

  EVO_Spec *specs = get_spec_ptr();  // returns the local mask pointer
  if ( specs )
    {
      SharedMemory::lock shmLock;
      cats = specs->NumberOfCategories(); // num of cats++
      new_len = (cats+1) * 4;
      if ( new_len > map_len ) // rebuild if necessary
	{
    if(ui_col_map)
    {
      delete[] ui_col_map;
      ui_col_map = NULL;
      map_len =  new_len;
      ui_col_map = new int[map_len]; 
    }
	}
    }
   
  if ( show_min_cat == False  // must have at least one on...
     && show_typ_cat == False
     && show_max_cat == False )
  {
     AlertStatus( "Must have one of Min/Typ/Max categories enabled, selecting Typ" );
    XFlush( local_gcm->get_display() ); // make sure the message gets out.
    show_typ_cat = True;
    sleep (2);
  }

  // See whats turned off, do the math.
  new_len = 0;
  cats = 0;
  for ( nn=0; nn<map_len; nn++)
    {
      if ( show_min_cat )
	{
	  if ( new_len < map_len )
	    ui_col_map[new_len] = cats;
	  new_len++;
	}
      cats++;
      if ( show_typ_cat ) 
	{
	  if ( new_len < map_len )
	    ui_col_map[new_len] = cats; 
	  new_len++;
	}
      cats++;
      if ( show_max_cat )
	{
	  if ( new_len < map_len )
	    ui_col_map[new_len] = cats; 
	  new_len++;
	}
      cats++;
    }
}

void spec_frame::sent_to_cmdline ( const char *str ) // blow out command line if necessary
{
  Dimension baseheight = 33;  // well, this is a GUESS...
  Dimension height=0, width=0;
  short rows, columns;
  Widget textw = getCmd();

  if ( textw == NULL ) return;

  XtVaGetValues ( textw, XmNheight, &height, XmNwidth, &width,
		  XmNrows, &rows, XmNcolumns, &columns, NULL );
  if ( str )
    {
      int ilen = strlen ( str );
      if ( ilen > columns )
	{
	  int xrows = ( ilen / columns ) + 1; // this calc get worse as the strings get longer
	  XtVaSetValues ( textw,
			  XmNresizeHeight, True,
			  XmNwordWrap, True,
			  NULL );
// 	  XmTextReplace( textw, (XmTextPosition)0, 
// 			 XmTextGetLastPosition(textw), str );
	  XmTextSetString( textw, (char *)str );
	  return;
	}
    }
  
  if ( height > baseheight ) // do nominal size
    XtVaSetValues ( textw, 
		    XmNresizeHeight, True, 
		    XmNrows, 1,
		    XmNwordWrap, True,
		    XmNheight, baseheight,
		    NULL );
  
  //   XmTextReplace( textw, (XmTextPosition)0, 
  // 		 XmTextGetLastPosition(textw), str?str:"" );

  XmTextSetString( textw, (char*) (str?str:"") );
}

void spec_frame::do_cut()
{
  int our_row = -1, our_col = -1;

  bgo_frame *selectedBgo = getSelectedBgo();
  if ( selectedBgo ) // something is there TO cut....
    {
      our_row = getSelectRow();
      our_col = getSelectCol();

      if ( (our_row < 0 && our_col < 0 ) // stupid labels    
	   || our_col == TOOL_SELECT_COL )  // stupid selected column
      {
	XBell( XtDisplay(getDa() ), 50);
	return;
      }
      
      do_copy(); // do a copy by default.
      set_text ( our_row, our_col, "" ); // tell the datasource
      sent_to_cmdline ( "" );
    } 
}

void spec_frame::do_copy()
{
  long xcopy_number = 0;
  XmString xs = NULL;
  char *text = NULL;
  int our_row = -1, our_col = -1;
  
  bgo_frame *selectedBgo = getSelectedBgo();
  if ( selectedBgo ) // something is there TO cut....
    {
      our_row = getSelectRow();
      our_col = getSelectCol();

      if ( (our_row < 0 && our_col < 0 ) // stupid labels    
	   || our_col == TOOL_SELECT_COL )  // stupid selected column
      {
	XBell( XtDisplay(getDa() ), 50);
	return;
      }
  
      text = (char*)get_text( our_row, our_col, (int)ev_ShowExpr, get_site_number() );
  
      if ( text )
	{
	  xs=XmStringCreateSimple((char*)"enVision");
	  int stat = XmClipboardStartCopy( XtDisplay( getDa()), 
					   XtWindow(getDa() ),
					   xs,  
					   XtLastTimestampProcessed(XtDisplay(getDa())), 
					   getDa(), 
					   NULL, 
					   &xcopy_number );
	  XmStringFree(xs); xs = NULL;
	  if (stat != ClipboardSuccess)
	    {
	      XBell( XtDisplay(getDa() ), 50);
	      return;
	    }
	  
	  if ( XmClipboardCopy( XtDisplay( getDa()), 
				XtWindow(getDa()),
				xcopy_number, 
				(char*)"STRING",
				text, 
				strlen(text), 0, NULL) != ClipboardSuccess )
	    {
	      XBell( XtDisplay(getDa() ), 50);
	      return; // we failed, genius
	    }
	  
	  XmClipboardEndCopy(XtDisplay( getDa()), XtWindow( getDa()), xcopy_number );
	} 
    }
}

void spec_frame::do_paste()
{
  int our_row = -1, our_col = -1;
  unsigned long length, retLength;
  long id = 0;
  char *string = NULL;
  bgo_frame *selectedBgo = getSelectedBgo();
  if ( selectedBgo ) // somewhere TO paste
    {
      our_row = getSelectRow();
      our_col = getSelectCol();
      
      if ( our_row < 0 && our_col < 0  // stupid labels    
      || our_col == TOOL_SELECT_COL ) // stupid Selected column
      {
	XBell( XtDisplay(getDa() ), 50);
	return;
      }

      if (XmClipboardInquireLength(XtDisplay(getDa()),
				   XtWindow(getDa()),
				   (char*)"STRING",
				   &length) == ClipboardSuccess && length == 0) return;
      string = new char[length+1];
      if (XmClipboardRetrieve(XtDisplay(getDa()),
			      XtWindow(getDa()),
			      (char*)"STRING", string, length, &retLength, &id ) != ClipboardSuccess ||
	  retLength == 0)
	{
	  delete string;
	  string = NULL;     
	  XBell( XtDisplay(getDa() ), 50);
	  return;
	}
      
      string[retLength] = '\0';
      
      if ((our_col == TOOL_PARAM_COL) && (our_row >= 0)) //To provide dialog for parameter column
	{
	   display_name_dialog (string);
	   delete string;    
	   string = NULL;
	   return;
	}
      
      set_text( our_row, our_col, string ); // tell the datasource
      sent_to_cmdline ( string );
      delete string;
      string = NULL;
      update();
      draw_list();
    }  
}

void spec_frame::display_name_dialog (char *old_string)
{
  Widget child = NULL;
  Widget text  = NULL;
  if ( name_dialog == NULL )
    {
      name_dialog = XmCreatePromptDialog (main_window, (String)"changenameDialog", NULL, 0 );
      child = XmSelectionBoxGetChild (name_dialog, XmDIALOG_HELP_BUTTON);
      XtUnmanageChild (child);
      child = XmSelectionBoxGetChild (name_dialog, XmDIALOG_APPLY_BUTTON);
      XtUnmanageChild (child);
      child = XmSelectionBoxGetChild (name_dialog, XmDIALOG_CANCEL_BUTTON);
      XtUnmanageChild (child);
      XtAddCallback ( name_dialog, XmNokCallback, (XtCallbackProc)get_name_string, (XtPointer)this );
    }
  text = XmSelectionBoxGetChild (name_dialog, XmDIALOG_TEXT);
  XmTextSetString ( text, old_string );
  XtManageChild ( name_dialog );
}
