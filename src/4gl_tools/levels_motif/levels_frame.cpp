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

#ifndef _levels_frame_hxx_
#include <levels_frame.hxx>
#include "4gl_tools/levels_motif/xbin.hxx"
#endif
#include <Xm/CutPaste.h>
#include "lt_globals.hxx"//AA.
#include "include/ev_motif_common.hxx"

extern void set_message_text ( Widget, const char* );
extern evm_noname_privacy *object_holder;
extern levels_frame *levels_obj;
void establish_context(const char *);
extern enum ev_ExprDisplayMode ExprMode;// set by callback.cxx
void UpdateStatus ( const char* string );  //86643 5/12/2004 VG
void AlertStatus ( const char* string ); //86643 5/12/2004 VG
extern evm_multimenu *menu_control;//24.10.2011 AA.

levels_col_map::levels_col_map()
{
  object_cols = 0;
  map_cols = 0;
  col_map = NULL;
  col_type = NULL;
  resize_map ( 2000 );
}

levels_col_map::~levels_col_map()
{
  delete [] col_map;
  delete [] col_type;
  object_cols = 0;
  map_cols = 0;
  col_map = NULL;
}

void levels_col_map::set_obj_cols ( int value ) // for autoconfig changes
{
   object_cols = value;
}

int levels_col_map::get_obj_cols()  // for autoconfig changes
{
  return object_cols;
}

int levels_col_map::get_map_used() // how many are used, for SB scaling, etc.
{
  int last = 0;  // find last full col+10 && < map_cols
  for ( int nn = 0; nn < map_cols; nn++)
    {
      if ( col_map[nn] >= 0 ) last = nn;
    }
  return ( last + 10 );
}

void levels_col_map::set_map_entry ( int ui_col, int typec, int value ) // program map
{
  if ( ui_col >= map_cols )
    resize_map ( ui_col + 55 );
  if ( col_map && col_type )
    {
      col_map[ui_col] = value;
      col_type[ui_col] = typec;
    }
}

// 85052 07-19-2005 MEM to map from real_columns to the ui column
int levels_col_map::real_to_ui(  int real_col ) // for general usage
{
   for ( int ui_col = 0; ui_col < map_cols; ui_col++ )
   {
       if (get_map_entry(ui_col) == real_col)
       {
           return ui_col;
       }
   }
   return NO_OBJECT_COL;
}

int levels_col_map::get_map_entry ( int ui_col ) // for general usage
{
  if ( ui_col < map_cols )
    return col_map[ui_col];
  else return NO_OBJECT_COL;
}

int levels_col_map::get_type_entry ( int ui_col ) // for general usage
{
  if ( ui_col < map_cols )
    return col_type[ui_col];
  else return LCOL_EMPTY;
}

void levels_col_map::resize_map ( int num ) // grow when necessary
{
  int *temp_map = NULL;
  int *temp_type = NULL;
  int nu_size = 0;

  temp_map = new int[num]; // make array
  temp_type = new int[num]; // make array
  for ( nu_size = 0; nu_size < num;  nu_size++) // initialize
    {
      temp_map[nu_size] = NO_OBJECT_COL;
      temp_type[nu_size] = LCOL_EMPTY;
    }

  if ( col_map ) // add in old array
    {
      for ( nu_size = 0; nu_size < map_cols;  nu_size++) // copy
	temp_map[nu_size] = col_map[nu_size];

      delete [] col_map;
      col_map = NULL;
    }

  if ( col_type ) // add in old array
    {
      for ( nu_size = 0; nu_size < map_cols;  nu_size++) // copy
	temp_type[nu_size] = col_type[nu_size];

      delete [] col_type;
      col_type = NULL;
    }

  map_cols = num;
  col_map = temp_map; // repointer it
  col_type = temp_type; // repointer it
}

void levels_col_map::zap_map()
{
  set_obj_cols (0);
  if ( col_map && col_type )
    {
      for ( int nu_size = 0; nu_size < map_cols; nu_size++) // initialize
	{
	  col_map[nu_size] = NO_OBJECT_COL;
	  col_type[nu_size] = LCOL_EMPTY;
	}
    }
}

void levels_col_map::DebugDump()
{
  fprintf ( stderr, "levels_col_map::DebugDump()\n" );
  fprintf ( stderr, "obj cols = %d, internal = %d, last = %d\n",
	    object_cols, map_cols, get_map_used() );
  for ( int nn = 0; nn < get_map_used(); nn++ )
    {
      fprintf ( stderr, "map[%3d] = ", nn );
      if ( col_type[nn] == LCOL_TITLE )       fprintf ( stderr, "TITLE" );
      else if ( col_type[nn] == LCOL_DATA )   fprintf ( stderr, "DATA " );
      else if ( col_type[nn] == LCOL_EMPTY )  fprintf ( stderr, "EMPTY" );
      fprintf ( stderr, " col %d\n", col_map[nn] );
    }
  fprintf ( stderr, "\n");
}

void levels_frame::configure_object_matrix ()  // it is suspected the object has changed
{  // re-layout the matrix from the object description
  int nn = 0;
  col_map.zap_map(); // clear things out
  if ( levels_holder )
    {
      SharedMemory::lock shmLock;  // get semaphore
      col_map.set_obj_cols ( levels_holder->GetNumOfColumns() );

      LevelsColumnType buzz = MAX_LEVELS_COL_TYPE;
      int count = 0;
      for ( nn = 0; nn <col_map.get_obj_cols(); nn++ )
       	{

	  if ( levels_holder->GetColumnType(nn) != buzz ) // need a new header
	    {
	      col_map.set_map_entry ( count, LCOL_TITLE, nn );
	      count++;
	      buzz = levels_holder->GetColumnType(nn);
	    }
       	  col_map.set_map_entry ( count, LCOL_DATA, nn ); // add in data
	  count++;
      	}
    }
}

void levels_frame::fix_num_cols()
{
  setAppCols( col_map.get_map_used() );
  setLocalCols( col_map.get_map_used() );
  setAppRows( 22 );
  setLocalRows ( 22 );
}

levels_frame::levels_frame ( Gcm *lgcm, Widget da, Widget vsb, Widget hsb, Widget cmd ) // constructor
{
   transaction_count = 0L;
   levels_holder = NULL;
   commandLine = cmd;
   vScroll = vsb;
   hScroll = hsb;
   dArea = da;
   if ( da )
   {
       local_coord = new iCOORD;
       local_coord->swid = XtWindow(da);
       local_coord->setScaling ( 1.0, 1.0 );     // scaling
       local_coord->setLimits ( 0, 0, 1024, 1024 );  // viewport origin
       local_coord->setViewportOrigin ( 0, 0 );  // viewport origin
       local_coord->setViewportExtents ( 1024, 1024 );  // viewport origin
   }
   setBgoPointers ( local_coord, lgcm, None );
   setWidth(-1,4);
   paste_cell_str = NULL;
   paste_col_strs = NULL;
   paste_col_type = MAX_LEVELS_COL_TYPE;
   XtAddCallback ( cmd, XmNactivateCallback, (XtCallbackProc)levels_frame::command_exec, (XtPointer)this);
}

levels_frame::~levels_frame() // destructor, clean up everything
{
  if ( paste_cell_str )
    {
      delete paste_cell_str;
      paste_cell_str = NULL;
    }
  if ( paste_col_strs )
    {
      delete paste_col_strs;
      paste_col_strs = NULL;
    }
  delete local_coord;
  local_coord = NULL;
  clear_out(); // destroy bgos
  delete bgo_cache;
  delete user_widths;
  delete user_heights;
  bgo_cache = NULL;
  user_widths = NULL;
  user_heights = NULL;
  local_coord = NULL;
  local_gcm = NULL;
  local_icon = 0;
  app_rows = 0;
  app_cols = 0;
  cache_length = 0;
  widths_length = 0;
  heights_length = 0;
  selected_row = -1;
  selected_col = -1;
  scroll_row = 0;
  scroll_col = 0;
  commandLine = NULL;
  vScroll = NULL;
  hScroll = NULL;
  dArea = NULL ;
}

void levels_frame::setLevels ( Levels *holder )
{
  TR_DEBUG1 ( UI_SUPPORT, BIT_20, 0,"levels_frame::setLevels ( %x )", holder );
  levels_holder = holder;
}

void levels_frame::update_levels_frame()
{
  configure_object_matrix();
  fix_num_cols();
  update();
  EVM_configure_scrollbar ( horizontalScrollBar, getLocalCols(),
			    getCreatedCols()-2, 1, getCreatedCols()-2 );
  draw_list();
}

Levels *levels_frame::getLevels ()
{
   return ( levels_holder );
}

// 156720 5/12/2015 MEM
// refreshes the alwaysExecTextField with the current value of the AlwaysExecExpression
// it follows the display mode
void levels_frame::updateAlwaysExecExpr()
{
    SharedMemory::lock shmLock;

    if (object_holder && object_holder->get_object())
    {
      Levels *levels = ( Levels* )object_holder->get_object();
      const Expr *expr_ptr = levels->GetAlwaysExecExpr();
      const char *strx = NULL;
      if (expr_ptr)
          strx = expr_ptr->DisplayCell(ExprMode );
      set_message_text(alwaysExecTextField, strx);
    }
}

void levels_frame::setWindowExtents ( int width, int height, int update_on_shrink )
{
   TR_DEBUG2 ( UI_SUPPORT, BIT_20, 0,"levels_frame::setWindowExtents ( %d, %d)", width, height );
   if (  window_width > width || window_height > height )
     if ( update_on_shrink )
       draw_list(); // needed because DrawingAreas dont get expose events on shrink 4-15-93
   window_width = width;
   window_height = height;
   local_coord->setLimits ( 0, 0, width+200, height+200 );
   local_coord->setViewportExtents ( width, height );
}

void levels_frame::simpleConnect()
{
   int arow = -1 , acol = -1, count = 0;
   for ( count=0; count<cache_length; count++ )
    {
      if ( bgo_cache[count] != NULL )
	if ( bgo_cache[count]->getSafe() == True )
	  {
	    arow = bgo_cache[count]->getAppRow();
	    acol = bgo_cache[count]->getAppCol();
        
	    if ( acol < 0 )
	      {
		bgo_cache[count]->setIdentity( BGO_SELECT_DISABLE, GCM_CELL_HEADER );
		bgo_cache[count]->setIdentity( BGO_FG, GCM_CELL_TITLE );
	      }
	    else
	      {
		// SharedMemory::lock shmLock;  // get semaphore
		bgo_cache[count]->setIdentity ( BGO_FG, GCM_CELL_FG );
		bgo_cache[count]->setIdentity ( BGO_19, get_identity_bit(arow, acol) );
		bgo_cache[count]->labelString ( get_levels_string( arow, acol, ExprMode) );
		if ( col_map.get_type_entry(acol) == LCOL_TITLE )
		  {
		    bgo_cache[count]->setIdentity( BGO_SELECT_DISABLE, GCM_CELL_HEADER );
		  }
		// if this is the first cell in the data column, then shade it
		// LTXun24902 01-21-2004 MEM
		else if ( col_map.get_type_entry(acol) == LCOL_DATA && arow < 0 )
		  {
		    bgo_cache[count]->setIdentity ( BGO_20, GCM_CELL_TITLE  );
		  }
	      }
	  }
    }
}

void levels_frame::delete_col ( int ui_col )
{
  SharedMemory::lock shmLock;
  int real_col = col_map.get_map_entry(ui_col);
  if ( real_col < 0 || ui_col < 0 ) return;

  if ( levels_holder )
    levels_holder->DeleteColumn ( real_col );
  configure_object_matrix();
  update();
  fix_num_cols();
}

void levels_frame::copy_col ( int ui_col )
{
  SharedMemory::lock shmLock;
  int real_col = col_map.get_map_entry(ui_col);

  int titleMenu = 0;//titleMenu //AA.
  int pingroupMenu = 1;//pingroupMenu
  int cellMenu = 2;//cellMenu

  if ( real_col < 0 || ui_col < 0 )
  {
    //AA.
    if ( paste_col_strs ) // clean old buffer
      {
	delete paste_col_strs;
	paste_col_strs = NULL;
      }
    paste_col_type = MAX_LEVELS_COL_TYPE;

    menu_control->disable_menu_entry ( cellMenu, 5 ); // paste column
    menu_control->disable_menu_entry ( titleMenu, 5 ); // paste column
    menu_control->disable_menu_entry ( pingroupMenu, 5 ); // paste column
    return;
  }

  if ( levels_holder )
    {
      if ( paste_col_strs ) // dump old buffer
	{
	  delete paste_col_strs;
	  paste_col_strs = NULL;
	}
      paste_col_type = MAX_LEVELS_COL_TYPE;

      LevelsColumn *l5 = levels_holder->GetColumn (real_col);
      if (l5)
	{
	  paste_col_strs = new char_list(1,132); // recreate it

	  paste_col_type = l5->GetColumnType(); // for in-place paste checking
	  int nn = 0, num = l5->NumLabels();
	  const char *strx = NULL;
	  const Expr *expr = NULL;

	  strx = l5->GetTitle();  // copy title
	  if ( strx ) paste_col_strs->set_entry( 0, strx );
	  else paste_col_strs->set_entry( 0, "NULL" );
	  strx = l5->GetPinGroupStr(); // copy pingroup
	  if ( strx ) paste_col_strs->set_entry( 1, strx );
	  else paste_col_strs->set_entry( 1, "NULL" );
	  for ( nn=0; nn<num; nn++) // copy levels info
	    {
	      expr = l5->GetCell(nn);
	      if ( expr )
		{
		  strx = expr->DisplayCell(ev_ShowExpr );
		  if ( strx ) paste_col_strs->set_entry( nn+2, strx );
		  else paste_col_strs->set_entry( nn+2, "NULL" );
		}
	      else paste_col_strs->set_entry( nn+2, "NULL" );
	    }
	}
    }

    if(paste_col_strs == NULL)
      {
        menu_control->disable_menu_entry ( cellMenu, 5 ); // paste column
	menu_control->disable_menu_entry ( titleMenu, 5 ); // paste column
	menu_control->disable_menu_entry ( pingroupMenu, 5 ); // paste column
      }
    else
      {
        menu_control->enable_menu_entry ( cellMenu, 5 ); // paste column
	menu_control->enable_menu_entry ( titleMenu, 5 ); // paste column
	menu_control->enable_menu_entry ( pingroupMenu, 5 ); // paste column
      }
}

void levels_frame::paste_col ( int ui_col )
{
  SharedMemory::lock shmLock;
  int nn = 0, num = 0;
  const char *strx = NULL;
  if ( ui_col < 0 ) return;
  int real_col = col_map.get_map_entry(ui_col);
  if (levels_holder )
    {
      int numc = levels_holder->GetNumOfColumns();
      if ( real_col >= 0 && real_col < numc ) // paste into live column
	{
	  // check if they are compatible
	  LevelsColumn *l5 = levels_holder->GetColumn ( real_col );
	  if ( paste_col_type != l5->GetColumnType() ) // warn & bail
	    {
	      AlertStatus (  "Can not paste column.The target column type is incompatible with paste column type.");
	      return;
	    }
	  // Following code is commented out, since LevelsColumn Title is not to be copied/pasted
	  // This will otherwise would result in error, since there cann't be multiple LevelsColumn
	  // objects with same title. (Note : TitleName is used inside internal enVision expressions)
	  // strx = paste_col_strs->get_entry(0);  // don't do title, genius. Why ask why ?
	  // levels_holder -> ChangeColumn (real_col, strx);

	  num = l5->NumLabels();
	  strx = paste_col_strs->get_entry(1);
	  if ( strcmp ( EV_NS(strx), "NULL" ) != 0 )
	    l5->ChangePinGroup ( strx );
	  else l5->ChangePinGroup ( NULL );

	  for ( nn=0; nn<num; nn++) // copy levels info
	    {
	      strx = paste_col_strs->get_entry(nn+2);
	      if( strcmp( EV_NS( strx ), "NULL" ) != 0 )
		 l5->SetCell( nn, strx );
	      else l5->SetCell( nn, NULL );
	    }
	}
      else // go into "append" mode
	{
	  if ( paste_col_type != MAX_LEVELS_COL_TYPE ) // something valid to paste
	    {
	      levels_holder->InsertColumn ( numc, paste_col_type );
	      LevelsColumn *l5 = levels_holder->GetColumn ( numc );
	      if (l5)
		{
		  num = l5->NumLabels();

		  // Following code is commented out, since LevelsColumn Title is not to be copied/pasted
		  // This will otherwise would result in error, since there cann't be multiple LevelsColumn
		  // objects with same title. (Note : TitleName is used inside internal enVision expressions)
		  // strx = paste_col_strs->get_entry(0);
		  // levels_holder -> ChangeColumn (numc, strx);

		  strx = paste_col_strs->get_entry(1);
		  if ( strcmp ( EV_NS(strx), "NULL" ) != 0 )
		    l5->ChangePinGroup ( strx );

		  for ( nn=0; nn<num; nn++) // copy levels info
		    {
		      strx = paste_col_strs->get_entry(nn+2);
		      if( strcmp( EV_NS( strx ), "NULL" ) != 0 )
			 l5->SetCell( nn, strx );
		      else l5->SetCell( nn, NULL );
		    }
		}
	    }
	}
    }
  configure_object_matrix();
  update();
  fix_num_cols();
}

// 85052 07-19-2005 MEM - added return of what the real column that
// was created. Returns -2 if no columns is inserted
int levels_frame::insert_col ( int ui_col, LevelsColumnType typen )
{
  SharedMemory::lock shmLock;
  if ( ui_col < 0 ) return -2;// 85052 07-19-2005 MEM

  if ( levels_holder == NULL ) // heres the one place to establish a context.
  {
    establish_context ( "" );
  }

  int real_col = col_map.get_map_entry(ui_col);
  if ( levels_holder )
    {
      int numc = levels_holder->GetNumOfColumns();
      if ( real_col < 0 || real_col > numc )
          real_col = numc; // do an insert instead
      levels_holder->InsertColumn ( real_col, typen );
    }
  configure_object_matrix();
  update();
  fix_num_cols();
  return real_col;// 85052 07-19-2005 MEM
}

const char *levels_frame::get_levels_string( int ui_row, int ui_col, enum ev_ExprDisplayMode inmode)
{
  const Expr *expr_ptr = NULL;

  int real_col = col_map.get_map_entry(ui_col);

  if ( real_col < 0 || ui_col < 0 )
  {
      return NULL;
  }

  if (levels_holder != NULL)
    {
      SharedMemory::lock shmLock;  // get semaphore

      { // thanks for forgetting, niraj...
	int max_row = 0;
	LevelsColumn *duh = levels_holder->GetColumn ( real_col );
	if ( duh ) max_row = duh->NumLabels();
	if ( ui_row > max_row || ui_row < -1)
    {
        return NULL; // watch out for Levels Objects trasserts !
      }                                      // yeah, Mike Carney lives.
      }
      switch(ui_row)
	{
	case -1: // Title
	  if ( col_map.get_type_entry(ui_col) == LCOL_TITLE )
	    {
	      LevelsColumnType der = levels_holder->GetColumnType( real_col );
	      if ( der == evDigitalType ) return( "Digital" );
	      else if ( der == evCalibrationType ) return( "Digital Cal" );
	      else if ( der == evSeqPowerType ) return( "Power Sequence" );
	      else if ( der == evDCTestType ) return( "DCTest" );
		  else if ( der == evDCRefType ) return( "VI" );
          else if ( der == evSerDesType ) return( "SerDes" );

              else return NULL;
	    }
	  else if ( col_map.get_type_entry(ui_col) ==  LCOL_DATA )
	    return(levels_holder->GetTitle(real_col));
	  else return NULL;
	case 0:  // PinGroup
	  if ( col_map.get_type_entry(ui_col) == LCOL_TITLE )
	    {
	      LevelsColumnType der1 = levels_holder->GetColumnType( real_col );
	      if ( der1 != MAX_LEVELS_COL_TYPE ) return ( "Pingroup" );
	      else return NULL;
	    }
 	  else if ( col_map.get_type_entry(ui_col) ==  LCOL_DATA )
	    return(levels_holder->GetPinGroupStr(real_col));
	  else return NULL;
	default: // Cells, et al.
	  if ( col_map.get_type_entry(ui_col) == LCOL_TITLE ) // its a title col
      {
        return ( levels_holder->GetLabel ( real_col, ui_row-1 ) );
      }
	  else if ( col_map.get_type_entry(ui_col) == LCOL_DATA ) // its data
	    {
	      expr_ptr = levels_holder->GetCell( real_col, ui_row-1);
	      if (expr_ptr != NULL) return( expr_ptr->DisplayCell(inmode) );
	    }
	  else 
      {
          return ((char *)NULL); // else its empty, duh
      }
	  break;
	}
    }
  return((char *)NULL);
}

// NOTE: if we need to insert a column, the ui_col is adjusted to point to
// that new column.  85052 07-19-2005 MEM
void levels_frame::set_levels_string( int row, int ui_col, const char *str )
{
   if (object_holder->get_object() == NULL) {
     return; // we dont do this anymore....
   }
  if (str != NULL)
      if (strlen(str) == 0) return;
  int real_col = col_map.get_map_entry(ui_col);

  if ( real_col < 0)
  // this the code to insert the column of the same type
  {
     if (!levels_holder || str == NULL || strlen(str) == 0) return;//85959 04-26-2004 MEM
     SharedMemory::lock shmLock;
     int new_col = levels_holder->GetNumOfColumns() -1;
     LevelsColumnType old_type = levels_holder->GetColumnType(new_col);
     // 85052 07-19-2005 MEM - begin
     real_col = levels_obj -> insert_col(ui_col, old_type);
     if (real_col > 0) ui_col = col_map.real_to_ui(real_col);
     //configure_object_matrix();
     //real_col = col_map.get_map_entry(ui_col);
     // 85052 07-19-2005 MEM - end
  }

  if ( col_map.get_type_entry(ui_col) == LCOL_DATA )
    {
      SharedMemory::lock shmLock;

      { // thanks for forgetting, niraj...
	int max_row = 0;
	LevelsColumn *duh = levels_holder->GetColumn ( real_col );
	if ( duh ) max_row = duh->NumLabels();
	if ( row > max_row ) return; // watch out for Levels Objects trasserts !
      }    // yeah, Mike Carney lives.

      switch(row)
	{
	case -1: // Title
	  levels_holder->ChangeColumn(real_col, str);
	  break;
	case 0:  // Pin Group
	  if (str != NULL)  levels_holder->ChangePinGroup(real_col, str);
	  else levels_holder->ChangePinGroup(real_col, "");
	  break;
	default: // Cell
	  Expr::SetDisplayMode( ExprMode );// 11/21/94 mft
	  levels_holder->SetCell(real_col, row-1, str);
	  break;
	}
    }
  update();
  fix_num_cols();
  EVM_configure_scrollbar ( horizontalScrollBar,  this->getLocalCols(),
			    this->getCreatedCols()-2, // slider size of the scrollbar
			    1,  // step size ( arrow clicked size )
			    this->getCreatedCols()-2 );  // page increment size of scrollbar
}

bgo_frame* levels_frame::userCreateBgo()
{
  special_bgo* return_bgo = new special_bgo ( local_coord, local_gcm );  // default bgo_frame
  return_bgo->setFont(GCM_TEXT_FONT);
  return_bgo->setColors( GCM_CELL_FG, GRAPHICS_BG ); // cell FG, BG
  return ( (bgo_frame *)return_bgo );   // send it back to matrix_frame::getBgo()
}

int levels_frame::get_identity_bit(int row, int ui_col)
{
  int real_col = col_map.get_map_entry(ui_col);

  if ( ui_col == -1 || real_col < 0 ) return(0);

  switch(row)
    {
    case -1: return(0);// Title
    case  0: return(0); // Pin Group
    default: // Cell
      if (levels_holder != NULL)
	{
	  SharedMemory::lock shmLock;
	  const Expr *expr_ptr = NULL;
	  expr_ptr = levels_holder->GetCell(real_col, row-1);
	  if (expr_ptr != NULL) return(expr_ptr->IsAttributeSet());
	}
      return(0);
    }

  return(0);
}

Expr *levels_frame::get_levels_expr( int ui_col, int row )
{
  int real_col = col_map.get_map_entry(ui_col);

  if ( real_col < 0 || ui_col < 0 ) return NULL;

  if (levels_holder != NULL)
    {
      SharedMemory::lock shmLock;  // get semaphore

      { // thanks for forgetting, niraj...
	int max_row = 0;
	LevelsColumn *duh = levels_holder->GetColumn ( real_col );
	if ( duh ) max_row = duh->NumLabels();
	if ( row > max_row ) return NULL; // watch out for Levels Objects trasserts !
      }                                      // yeah, Mike Carney lives.
      switch( row)
	{
	case -1: // Title
	  return NULL;
	case 0:  // PinGroup
	  if ( col_map.get_type_entry(ui_col) ==  LCOL_DATA )
	    return(levels_holder->GetColumnExprPtr(real_col));
	  break;
	default: // Cells, et al.
	  if ( col_map.get_type_entry(ui_col) == LCOL_DATA ) // its data
	    return ((Expr *)( levels_holder->GetCell( real_col, row-1) ));
	  break;
	}
    }
  return((Expr *)NULL);
}

int levels_frame::DragStart ( int xpos, int ypos, int modifier_key )  // user drag and drop 1-6-94 VG
{
  bgo_frame *selectedBgo = NULL;

  setDropStatus( False );
  selectedBgo = findBgo ( xpos, ypos );
  if ( selectedBgo )
    {

      int row = selectedBgo->getAppRow();
      int col = selectedBgo->getAppCol();
      if ( row >= -1 && col >= 0 && selectedBgo->getIdentity(BGO_SELECT_DISABLE) == 0 )
	{
	  if ( selectedBgo->qualifyDragSelection( xpos, ypos ) == NO_RESIZE_ZONE )
	    {
	      if ( modifier_key & ControlMask )
		local_gcm->change_window_cursor ( local_coord->swid, gcm_copy_cursor );
	      else local_gcm->change_window_cursor ( local_coord->swid, gcm_move_cursor );
	      setDragSource ( selectedBgo->getAppRow(), selectedBgo->getAppCol() );
	      setDropStatus( True );
	    }
	}
    }
  return ( getDropStatus() );
}

void levels_frame::DropSiteUpdate ( int xpos, int ypos, int modifier_key  ) // user drag and drop 1-6-94 VG
{
  bgo_frame *selectedBgo = NULL;

  if ( getDropStatus() == True )
    {
      XUndefineCursor( local_gcm->get_display(), local_coord->swid );
      XFlush( local_gcm->get_display() );
      selectedBgo = findBgo ( xpos, ypos );
      if ( selectedBgo )
	{
	  if ( selectedBgo->getIdentity(BGO_SELECT_DISABLE) == 0 )
	    {
	      int row = selectedBgo->getAppRow();
	      int col = selectedBgo->getAppCol();
	      int udrag_row = getDragSource(EV_DRAG_ROW);
	      int udrag_col = getDragSource(EV_DRAG_COL);

	      if ( (row == udrag_row) && (col == udrag_col) ) // dropped on self, do nothing
		{
		  set_message_text( commandTextField, NULL );
		  setDragSource ( -1, -1 );
		  setDropStatus ( False );
		  return;
		}
	      if ( modifier_key & ControlMask )  // do copy operation
		{
		  if ( (row == -1) && (udrag_row == -1) )  // Title -- DO THE WHOLE THING !?
		    {
		      dnd_copy_col (udrag_col, col ); // copy column, leave the original there
		    }
		  else // pingroup & Cells
		    {
		      set_levels_string ( row, col, get_levels_string ( udrag_row, udrag_col, ev_ShowExpr ));
		    }
		}
	      else  // move operation
		{
		  if ( (row == -1) && (udrag_row == -1) )  // Title
		    {
		      dnd_move_col (udrag_col, col); // put into paste buffer
		    }
		  else     // PinGroup & cells
		    {
		      set_levels_string ( row, col, get_levels_string ( udrag_row, udrag_col, ev_ShowExpr ));
		      set_levels_string ( udrag_row, udrag_col, NULL );
		    }
		}
	    }
	}
      set_message_text( commandTextField, NULL );
      setDragSource ( -1, -1 );  // for drag and drop 1-6-94 VG
      setDropStatus ( False );
      update();
      draw_list();
    }
}

int levels_frame::check_paste( int ui_col ) // see if the paste buffer matches target
{
  SharedMemory::lock shmLock;
  int real_col = col_map.get_map_entry(ui_col);
  if ( ui_col < 0 ) return False;
  if ( levels_holder )
    {
      int numc = levels_holder->GetNumOfColumns();
      if ( real_col >= 0 && real_col < numc ) // check live column
	{
	  LevelsColumn *l5 = levels_holder->GetColumn (real_col);
	  if (l5)
	    if ( paste_col_type == l5->GetColumnType() ) // warn & bail
	      return True;
	}
      else return True; // past the end, we'll insert anyway

    }
  return False;
}

void levels_frame::paste_real ( int real_col )
{
  SharedMemory::lock shmLock;
  int nn=0, num = 0;
  const char *strx = NULL;

  if (levels_holder )
    {
      int numc = levels_holder->GetNumOfColumns();
      if ( real_col >= 0 && real_col < numc ) // paste into live column
	{
	  // check if they are compatible
	  LevelsColumn *l5 = levels_holder->GetColumn ( real_col );
	  if ( paste_col_type != l5->GetColumnType() ) // warn & bail
	    {
	      AlertStatus ("Can not paste column. The target column type is incompatible with paste column type.");
	      return;
	    }
	  // Following code is commented out, since LevelsColumn Title is not to be copied/pasted
	  // This will otherwise would result in error, since there cann't be multiple LevelsColumn
	  // objects with same title. (Note : TitleName is used inside internal enVision expressions)
	  // strx = paste_col_strs->get_entry(0);  // don't do title, genius. Why ask why ?
	  // levels_holder -> ChangeColumn (real_col, strx);

	  num = l5->NumLabels();
	  strx = paste_col_strs->get_entry(1);
	  if ( strcmp ( EV_NS(strx), "NULL" ) != 0 )
	    l5->ChangePinGroup ( strx );
	  else l5->ChangePinGroup ( NULL );

	  for ( nn=0; nn<num; nn++) // copy levels info
	    {
	      strx = paste_col_strs->get_entry(nn+2);
	      if( strcmp( EV_NS( strx ), "NULL" ) != 0 )
		 l5->SetCell( nn, strx );
	      else l5->SetCell( nn, NULL );
	    }
	}
    }
}

void levels_frame::dnd_copy_col ( int from_col, int to_col ) // drag and drop copy column
{
  copy_col ( from_col );      // make a copy of the current column "from"
  if ( check_paste( to_col )) // see if we can blend into the target column
    paste_col( to_col );      // if so, do it.
  configure_object_matrix();
  update();
  fix_num_cols();
}

void levels_frame::dnd_move_col ( int from_col, int to_col ) // drag and drop move column
{
  int real_from = col_map.get_map_entry(from_col);
  int real_to = col_map.get_map_entry(to_col);      // get object relative indexes

  if ( real_from < 0 ) return; // unqualified

  copy_col ( from_col ); // make a copy of the current column "from"

  if ( levels_holder )
    {
      SharedMemory::lock shmLock;
      int numc = levels_holder->GetNumOfColumns();
      if ( real_to < 0 ) real_to = numc;
      levels_holder->InsertColumn ( real_to, paste_col_type );
      paste_real ( real_to );
      if ( real_to < real_from )
	real_from++;
      levels_holder->DeleteColumn ( real_from );
    }
  configure_object_matrix();
  update();
  fix_num_cols();
}

void levels_frame::layoutMatrix()
{
   TR_DEBUG2 ( UI_SUPPORT, BIT_20, 0,"ENTER  levels_frame::layoutMatrix() matrix is %d x %d",
        local_rows, local_cols );
   int row = 0, column = 0, count = 0;
   int cumm_width = 0;
   int cumm_height = 0;
   bgo_frame *temp = NULL;

   created_rows = 0;  // init these 7-18-93 VG
   created_cols = 0;
   for ( count=0; count < cache_length; count++ ) // safe the bgo_cache
      if ( bgo_cache[count] != NULL ) bgo_cache[count]->resetSafe();
   local_bgo_counter = 0; // reset bgo_counter
   TR_DEBUG1 ( UI_SUPPORT, BIT_20, 0," levels_frame::layoutMatrix() cleared cache, length = %d",
      cache_length);

   cumm_width = cumm_height = 0;
   row = -1;   // just do it (tm)
   column = 0; //  this has no column -1 anymore, we dont need it
   for ( column = scroll_col; column < local_cols; column++ ) // scan across row -1, column titles
   {
      temp = getBgo( local_bgo_counter ); // just do it (tm)
      if ( temp )
      {
         temp->configureBgo ( cumm_width, cumm_height, getWidth(column), getHeight(row) );
         temp->setAppCoord ( row, column );
         temp->setSafe();
	 if ( row == selected_row && column == selected_col )
	     temp->setSelect(1);
         local_bgo_counter++;
      }
      cumm_width += getWidth ( column );
      created_cols++;  // increment col count
      if ( cumm_width > window_width ) break;  // bail after we reach window edge
   }
   cumm_height += getHeight( row );
   for ( row = scroll_row; row < local_rows; row++ ) // layout & connect up bgos.
   {
      column = 0; //  -1; no col -1 anymore
      cumm_width = 0;
      for ( column = scroll_col; column < local_cols; column++ ) // scan across columns
      {
         temp = getBgo( local_bgo_counter );
         if ( temp )
         {
	   //  	    fprintf ( stderr, "layoutMatrix() doing %d,%d\n", row, column );
            temp->configureBgo ( cumm_width, cumm_height, getWidth(column), getHeight(row) );
            temp->setAppCoord ( row, column );
            temp->setSafe();
            if ( row == selected_row && column == selected_col )
                temp->setSelect(1);
            local_bgo_counter++;
         }
         cumm_width += getWidth ( column );
         if ( cumm_width > window_width ) break; // bail when whe reach window edge
      }
      cumm_width = 0;
      cumm_height += getHeight( row );
      created_rows++;  // increment row count
      if ( cumm_height > window_height ) break; // bail when whe reach window bottom
   }
   TR_DEBUG0 ( UI_SUPPORT, BIT_20, 0,"EXIT matrix_frame ::layoutMatrix()");
}

int levels_frame::getColumn(const char * column_string)
{
   int row = getSelectRow();  // returns select obj row
   for ( int ii=0; ii<=local_cols; ii++)
   {
      const char * temp_pingroup = get_levels_string(row, ii, ev_ShowExpr);
      if (strcmp(EV_NS(temp_pingroup), column_string) == 0)
      {
          return (ii);
      }
   }
   return (-1);
}

void levels_frame::command_exec( Widget cmd_text, XtPointer client, XmAnyCallbackStruct *cbs )
{
  levels_frame *frame = (levels_frame*)client;
  int row = frame->getSelectRow();  // returns select obj row
  int col = frame->getSelectCol();  // returns select obj col

  EV_Matrix_Action doing = EV_MATRIX_ACTION_EDIT; // EV_MATRIX_ACTION_NONE; - dont do this!
  int wtf = matrix_get_action ( cbs, &doing );

  if ( doing == (int)EV_MATRIX_ACTION_APPLY ) // we've hit an accept state
    {                                         // and wtf tells us which dir to traverse to
      char *string = XmTextGetString ( cmd_text );
      if(strlen(string) == 0){
	  XtFree(string); //take care of memory allocation for '\0'--spr 83860
	  string = NULL;
      }

      frame->set_levels_string( row, col, string ); //prevent a zero length string being passed peh
      XtFree( string );
      string = NULL;
      frame->setMoveDirection( wtf );
      if ( frame->selectNextCell(False) )
        {
          row = frame->getSelectRow();  // returns select obj row
          col = frame->getSelectCol();  // returns select obj col
          frame->sent_to_cmdline( frame->get_levels_string( row, col,ev_ShowExpr));
        }
//       frame->update();
//       frame->draw_list();
    }
  else if ( doing == (int)EV_MATRIX_ACTION_NONE )  // IE ctrl-arrowkeys
    {
      frame->setMoveDirection( wtf );
      if ( frame->selectNextCell(False) )
        {
          row = frame->getSelectRow();  // returns select obj row
          col = frame->getSelectCol();  // returns select obj col
          frame->sent_to_cmdline( frame->get_levels_string( row, col,ev_ShowExpr));
        }
//       frame->update();
//       frame->draw_list();
    }
}

int levels_frame::selectNextCell( int do_update )  // performs function to move the selected cell 9-9-93 VG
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
          if ( col_map.get_type_entry(new_col) == LCOL_TITLE ) new_col++;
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
          if ( col_map.get_type_entry(new_col) == LCOL_TITLE ) new_col--;
          new_col = col_traverse_check ( new_col );
        }
      else if ( move_direction == MOVE_DIR_UP ) // move up
        {
          new_row = row-1;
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


int levels_frame::col_traverse_check( int wanted_cell )
{
  if (wanted_cell> getLocalCols() ) return 0;
  if (wanted_cell < 0 ) return getLocalCols();
  return wanted_cell;
}

int levels_frame::row_traverse_check( int wanted_cell )
{
  if (wanted_cell> getLocalRows() ) return 0;
  if (wanted_cell < 0 ) return getLocalRows();
  return wanted_cell;
}

void levels_frame::sent_to_cmdline ( const char *str ) // blow out command line if necessary
{
  Dimension baseheight = 33;  // well, this is a GUESS...
  Dimension height=0, width=0;
  short rows = 0, columns = 0;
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
//        XmTextReplace( textw, (XmTextPosition)0,
//                       XmTextGetLastPosition(textw), str );
          XmTextSetString( textw, (char*)str );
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
  //             XmTextGetLastPosition(textw), str?str:"" );
  XmTextSetString( textw, (char*) (str?str:"") );
}

void levels_frame::do_copy()
{
  long xcopy_number = 0;
  XmString xs = NULL;
  const char *text = NULL;
  int our_row = -1, our_col = -1;

  bgo_frame *selectedBgo = getSelectedBgo();
  if ( selectedBgo ) // something is there TO cut....
    {
      our_row = getSelectRow();
      our_col = getSelectCol();

      if ( (our_row < 0 && our_col < 0 )) // stupid labels
      {
        XBell( XtDisplay(getDa() ), 50);
        return;
      }

      text = get_levels_string( our_row, our_col, ev_ShowExpr);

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
                                (String)"STRING",
                                (XtPointer)text,
                                strlen(text), 0, NULL) != ClipboardSuccess )
            {
              XBell( XtDisplay(getDa() ), 50);
              return; // we failed, genius
            }

          XmClipboardEndCopy(XtDisplay( getDa()), XtWindow( getDa()), xcopy_number );
        }
    }

}

void levels_frame::do_paste()
{
  int our_row = -1, our_col = -1;
  unsigned long length = 0, retLength = 0;
  long id = 0;
  char *string = NULL;
  bgo_frame *selectedBgo = getSelectedBgo();
  if ( selectedBgo ) // somewhere TO paste
    {
      our_row = getSelectRow();
      our_col = getSelectCol();

      if ( our_row < 0 && our_col < 0)  // stupid labels
      {
        XBell( XtDisplay(getDa() ), 50);
        return;
      }

      if (XmClipboardInquireLength(XtDisplay(getDa()),
                                   XtWindow(getDa()),
                                   (String)"STRING",
                                   &length) == ClipboardSuccess && length == 0) return;
      string = new char[length+1];
      if (XmClipboardRetrieve(XtDisplay(getDa()),
                              XtWindow(getDa()),
                              (String)"STRING", string, length, &retLength, &id ) != ClipboardSuccess ||
          retLength == 0)
        {
          delete string;
          string = NULL;
          XBell( XtDisplay(getDa() ), 50);
          return;
        }

      string[retLength] = '\0';
      set_levels_string( our_row, our_col, string ); // tell the datasource
      sent_to_cmdline ( string );
      delete string;
      string = NULL;
    }

}


// this method depends on the current search to set the location
// of the from string. It will check this and return 1 if it is
// unable to do this action. Otherwise it will return 0 on success

//// NOTE - You will HAVE to derive this method because there is no
//// generic get/set string method in the base matrix_frame.



/*
 * FUNCTION:    AdvanceSeekCell
 * PURPOSE:     advances the seek position based upon the value of the search
 *              direction. This function interacts with NextSeekPosition to
 *              properly skip multiple finds in a single cell.
 */
void levels_frame::AdvanceSeekCell(int dir)
{
    if (seek_right != INT_MAX) {
        if (!dir) {
            seek_pos = SEARCH_CELL_END;
        }
        else {
            seek_pos = SEARCH_CELL_BEGIN;
        }
    }
}
/*
 * FUNCTION:    ResetSeekPosition
 * PURPOSE:     overrides the spreadsheet interface's ResetSeekPosition so
 *              that the start position is at the entry cell.
 */
void levels_frame::ResetSeekPosition ()
{
  seek_row = getSelectRow();
  seek_col = getSelectCol();
  seek_pos=0;    // seed current locus
  seek_top=-1;     // limit range top
  seek_bottom = INT_MAX; // limit range bottom
  seek_left=0;    // limit range left side
  seek_right= INT_MAX;   // limit range right side
}
// find string - workhorse that makes the magic happen.

//// NOTE - You will HAVE to derive this method because there is no
//// generic get/set string method in the base matrix_frame.

int levels_frame::FindString ( char *search_string, int csen, int dir, Boolean useValue )
{
  //useValue;   // LTXun21745 03-04-03 MEM added useValue to be consistent with
              // the new spreadsheet findstring. the levels_frame already
              // had the ability to follow the value/expression display mode.
  if ( search_string == NULL ) return False;
  int ival = False;
  int row = 0, col = 0, pos = 0, slen = 0, clen = 0;
  int search_result = False;
  const char *cell_string = NULL;
  bgo_frame *lastTh =  NULL;

  seek_top = -1; // set up default seek range to be the entire sheet.
  seek_bottom = getAppRows(); // might need getLocalRows() - sheet specific
  seek_left=0;
  seek_right = getAppCols(); //  might need getLocalCols() - sheet specific

  slen = strlen ( search_string );
  if ( slen == 0 ) return False;

  while ( NextSeekPosition ( &row, &col, &pos, dir ) != 0 )
    {
      //////  ******* Here is the place you need to change the method ******
      cell_string = get_levels_string ( row, col, (ev_ExprDisplayMode)ExprMode );
      // get string - derived class specific, follows current view mode

      if (  col_map.get_type_entry(col) == LCOL_TITLE ) cell_string = NULL; // dont search titles!

      if ( cell_string && (strlen (cell_string) > 0)  ) // has one, continue
	{
	  clen = strlen ( cell_string );
	  if ( !dir ) // go thataway >
	    {
	      if ( clen >= slen && clen > 0 && pos < clen ) // we can compare it
		{
		  if ( !csen ) search_result = strncasecmp(&cell_string[pos], search_string, slen );
		  else search_result = strncmp( &cell_string[pos], search_string, slen ); // 3-21-95 VG
		  if ( search_result == 0 ) // fish on!
		    {
		      // move the entry cell to where the match is
// 		      lastTh = getSelectedBgo(); // get pointer to last selected BGO
// 		      if ( lastTh )
// 			{
// 			  lastTh->setSelect(0);
// 			  lastTh->show();
// 			}
		      setAppSelect( row, col );
		      setScrollCol( col );
		      EVM_position_scrollbar( horizontalScrollBar, col, False );
		      update();
		      draw_list();

// 		      lastTh = get_sbgo ( row,  col ); // do the select visuals
// 		      if ( lastTh )    // faster than an update, draw_list
// 			{
// 			  lastTh->setSelect(1);
// 			  lastTh->show();
// 			}

		      seek_row=row;    // current locus
		      seek_col=col;    // current locus
		      seek_pos=pos;    // current locus

 		      // replace all function can be coded here

		      return True; // we've matched therefor we be.
		    }
		}
	      else seek_pos = SEARCH_CELL_END; // did you signal?
	    }
	  else // rev search, make 7 up yours.
	    {
	      if ( pos == SEARCH_CELL_END )  { pos = clen; seek_pos = clen; }
	      if ( clen >= slen && clen > 0 && pos >= 0 ) // we can compare it
		{
		  if ( !csen ) search_result = strncasecmp(&cell_string[pos], search_string, slen );
		  else search_result = strncmp( &cell_string[pos], search_string, slen ); // 3-21-95 VG
		  if ( search_result == 0 ) // matched
		    {
		      // move the entry cell to where the match is
// 		      lastTh = getSelectedBgo(); // get pointer to last selected BGO
// 		      if ( lastTh )
// 			{
// 			  lastTh->setSelect(0);
// 			  lastTh->show();
// 			}
		      setAppSelect( row, col );
		      setScrollCol( col );
		      EVM_position_scrollbar( horizontalScrollBar, col, False );
		      update();
		      draw_list();
// 		      lastTh = get_sbgo ( row,  col ); // do the select visuals
// 		      if ( lastTh )    // faster than an update, draw_list
// 			{
// 			  lastTh->setSelect(1);
// 			  lastTh->show();
// 			}

		      seek_row=row;    // current locus
		      seek_col=col;    // current locus
		      seek_pos=pos;    // current locus

 		      // replace all function can be coded here

 		      return True;
		    }
		}
	      else seek_pos = 0; // did you signal?
	    }
	}
      else // null or empty string, tag it and keep lookin
	{
	  if (!dir) seek_pos = SEARCH_CELL_END;
	  else seek_pos = 0; // did you signal?
	}
    }
  return False; // it doesnt exist
}
