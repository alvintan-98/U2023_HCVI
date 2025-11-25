////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 2003 by LTX                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX reserves all rights, title and interest with respect to copying,          //
//  modification or the distribution of such software programs and associated     //
//  documentation. Yes, that means you.                                           //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// pattern debug controller - encapsulates the interactions with the view of the
//  data.
// 5/14/03 VG

#ifndef TOOL_GLOBALS_HXX
#include <tool_globals.hxx>
#include "4gl_tools/pattern_debug_motif/pd_view.hxx"
#endif

#ifndef PD_VIEW_HXX
#endif

void set_watch_cursor(); // in enVisionInit.cxx
void reset_tool_cursor(); // in enVisionInit.cxx
extern Widget UndoButton, RedoButton; // to make undo function locally
extern int_resource *AutoBestSize;  // 121194
extern int_resource *AutoVectorMode;  // 121194


pd_charOp::pd_charOp ( pd_controller* who, 
		       char old_value, 
		       char new_value,
		       int64 t1, int c1, 
		       int s1, int p1,
		       int col ) :
  UndoOperation ( sizeof(pd_charOp), 0, "Edit Alias" ),
  m_controller(who),
  m_alias_old(old_value),
  m_alias_new(new_value),
  m_time_int_ticks(t1),
  m_count(c1),
  m_segment(s1),
  m_pgidnum(p1),
  m_column(col)
{
}

pd_charOp::~pd_charOp()
{
}

undoApplyResult pd_charOp::Apply(UndoList *listx)
{
  if ( m_controller )
    {
//       fprintf ( stderr, "pd_charOp::Apply( %X, `%c`, `%c`, %lld, %d, %d, %d, %d )\n",
//  		m_controller, m_alias_new, m_alias_old,
//   		m_time_int_ticks, m_count, m_segment, m_pgidnum, m_column );    
      
      // set up the opposite function
      listx->AddOp ( new pd_charOp ( m_controller, m_alias_new, m_alias_old,
				     m_time_int_ticks, m_count, m_segment,
				     m_pgidnum, m_column), False );
      
      // update our view of the world
      
      // put the old alias back into the pattern
      if ( m_controller->set_char_raw ( m_segment, (int) m_count, m_pgidnum, m_alias_old ) != 0 )
	{ 
	  
	  return UNDO_ABORT; // failure, dont replace, and clear the undo list too.
	}

      // select the position then do normal seek actions 
      pd_model *pmod = m_controller->get_model();
      if ( pmod)
	{
	  //  bring the undo region on screen if its not? the code below is abusive...

//   	  int xcol = 0, pos = 0, seg = 0;
//   	  if ( pmod->find_pgid_in_col ( m_pgidnum, &xcol, &pos, &seg ) > -1 )
//   	    {
// 	      m_controller->make_pgid_visible_in_setup ( m_pgidnum, pos, seg );
// 	      xselect *epoint = pmod->get_edit_point();  // select the char
// 	      if (epoint) // fetch select thingie
// 		{
// 		  int count = pmod->get_segcount ( 0, seg, m_time_int_ticks );
// 		  epoint->set_fail_ccpp ( xcol, (int) m_count, pos, m_pgidnum, seg );
// 		}
//   	    }


          // start with updating just the afflicted column...	 
	  m_controller->update_view_rcs (m_column, m_column );

	}
      return UNDO_SUCCESS; // it worked.
    }
  return UNDO_ABORT; // failure, dont replace, and clear the undo list too.
}

pd_stringOp::pd_stringOp ( pd_controller* who, const char* old_value, const char* new_value,
			   int e1, int c1, int s1, int c2, EVD_SetupColTypes c3 ) : 
  UndoOperation ( sizeof(pd_stringOp), 0, "Edit Cell" ),
  m_controller(who),
  m_string_old(NULL),
  m_string_new(NULL),
  m_engine(e1),
  m_count(c1),
  m_segment(s1),
  m_column(c2),
  m_type (c3)
{
  if (old_value ) {
    m_string_old = SHStrDup(old_value );
  }
  
  if (new_value ) {
    m_string_new = SHStrDup( new_value );
  }
}

pd_stringOp::~pd_stringOp()
{
  if ( m_string_old ) 
    delete [] m_string_old; 
  if ( m_string_new )  
    delete [] m_string_new;
  m_string_old = NULL;
  m_string_new = NULL; 
}

undoApplyResult pd_stringOp::Apply(UndoList *listx) 
{
  if ( m_controller )
    {      
      // set up the opposite function
      listx->AddOp ( new pd_stringOp ( m_controller, m_string_new, m_string_old,
				       m_engine, m_count, m_segment,
				       m_column, m_type), False );
      
      // put the old string back into the pattern
      if ( m_controller->set_string_raw (m_engine, m_segment, m_count, m_type, m_string_old ) != 0 ) // 89294   
	{ 
	  return UNDO_ABORT; // failure, dont replace, and clear the undo list too.
	}

      // update our view of the world
      m_controller->update_view_rcs (m_column, m_column );
      return UNDO_SUCCESS; // it worked.
    }
  return UNDO_ABORT; // failure, dont replace, and clear the undo list too.
}

pd_eventOp::pd_eventOp ( pd_controller* who, 
		       char old_value, 
		       char new_value,
		       int64 t1, int c1, 
		       int s1, int p1,
		       int col ) :
  UndoOperation ( sizeof(pd_eventOp), 0, "Edit Trigger" ),
  m_controller(who),
  m_alias_old(old_value),
  m_alias_new(new_value),
  m_time_int_ticks(t1),
  m_count(c1),
  m_segment(s1),
  m_trignum(p1),
  m_column(col)
{
}

pd_eventOp::~pd_eventOp()
{
}

undoApplyResult pd_eventOp::Apply(UndoList *listx)
{
  if ( m_controller )
    {
//       fprintf ( stderr, "pd_eventOp::Apply( %X, `%c`, `%c`, %lld, %d, %d, %d, %d )\n",
//  		m_controller, m_alias_new, m_alias_old,
//   		m_time_int_ticks, m_count, m_segment, m_trignum, m_column );    
      
      // set up the opposite function
      listx->AddOp ( new pd_eventOp ( m_controller, m_alias_new, m_alias_old,
				     m_time_int_ticks, m_count, m_segment,
				     m_trignum, m_column), False );
      
      // update our view of the world
      
      // put the old alias back into the pattern
      if ( m_controller->set_event_raw ( m_segment, (int) m_count, m_trignum, m_alias_old ) != 0 )
	{ 
	  
	  return UNDO_ABORT; // failure, dont replace, and clear the undo list too.
	}

      // select the position then do normal seek actions 
      pd_model *pmod = m_controller->get_model();
      if ( pmod)
	{
          // start with updating just the afflicted column...	 
	  m_controller->update_view_rcs ( m_column, m_column );

	}
      return UNDO_SUCCESS; // it worked.
    }
  return UNDO_ABORT; // failure, dont replace, and clear the undo list too.
}


pd_controller::pd_controller() : 

  painer (NULL), 
  model(NULL),
  pdcUndoList(),
  scroll_mode(0),        // 0 == time, 1 = cycle
  scroll_ref_seg(0)     // if scroll by cycle specify segment to use, defaults to seg0
{
  int nn=0;
  for ( nn=0; nn<MAX_SHEET; nn++)
    {
      vcontrols[nn] = NULL;
    }
}

pd_controller::~pd_controller()
{
  int nn=0;
  for ( nn=0; nn<MAX_SHEET; nn++) 
    if (vcontrols [nn]) 
      {
	delete vcontrols[nn];
	vcontrols[nn] = NULL;
      } 
}

void pd_controller::zap_undo_context()
{
  pdcUndoList.Clear();
}

void pd_controller::init_undo ( Widget ubutt, Widget rbutt )
{
  if (ubutt) pdcUndoList.RegisterUndoButton(ubutt);
  if (rbutt) pdcUndoList.RegisterRedoButton(rbutt);
}

void pd_controller::do_undo ( Widget ubutt, Widget rbutt )
{
  pdcUndoList.Undo();
  if (ubutt) XtVaSetValues (ubutt, XmNsensitive, pdcUndoList.UndoDataAvailable(), NULL);
  if (rbutt) XtVaSetValues( rbutt, XmNsensitive, pdcUndoList.RedoDataAvailable(), NULL);
}

void pd_controller::do_redo ( Widget ubutt, Widget rbutt )
{
  pdcUndoList.Redo();
  if (ubutt) XtVaSetValues (ubutt, XmNsensitive, pdcUndoList.UndoDataAvailable(), NULL);
  if (rbutt) XtVaSetValues( rbutt, XmNsensitive, pdcUndoList.RedoDataAvailable(), NULL);
}

void pd_controller::set_model ( pd_model *mod ) 
{
  model = mod;
}

int64 pd_controller::best_time_scale_factor()  // for zoom
{
  int64 gmp = 0, char_height = 15; // make the smallest period time == 15 pixels
  int64 new_value = -1; // 0;
  
  if ( model ) // change 666's to -1, so it wont attempt to fire off the pattern
    {  //  engine without valid data for start/stop/pt times.
      gmp = model->get_min_period_r();//AA.
      if ( gmp == -1 ) 
	new_value = -1; // if we fail
      else if ( gmp == 1229782938247303441LL ) 
	new_value = -1; // if we fail
      else if ( gmp > 0 )
	new_value = gmp / char_height; // smallest period in pattern
      else 
	new_value = -1; // if we fail to calculate a value
      //  change_time_scale_factor (new_value);
    }  
  return new_value;
}

void pd_controller::get_frame_times ( int framenum, int64 *starttime, int64 *stoptime ) 
{
  if ( framenum >= 0 && framenum < MAX_SHEET )
    {
      *starttime = vcontrols[framenum]->get_sst();
      *stoptime = vcontrols[framenum]->get_set();
    }
  else
    {
      *starttime = 0;
      *stoptime = 0;
    }
}

pd_model *pd_controller::get_model() 
{
  return model;
}

EVD_SetupDef *pd_controller::get_us() 
{
  if ( model ) 
    return model->get_user_setup();
  return NULL;
}

EVD_PatDebugDataSet *pd_controller::get_engine(int enginenum )
{
  if ( model ) 
    return model->get_pattern_engine(enginenum);
  return NULL;
}

void pd_controller::set_pane_widget ( Widget pain ) 
{ 
  painer = pain;
}



void pd_controller::load_object ( void * ) 
{
  set_watch_cursor(); // in enVisionInit.cxx

  if ( model ) // go fill up the model from the current  
    {          // PatternDebug and settings in the tool.
      model->pseudo_load(MAX_SHEET); // fire off all the engines.
      update_view_scrollbars(ALL_SHEETS);  // fixes the sb thumb to match user setup
    }

  int64 time_scale_factor = best_time_scale_factor();  // start with the best time scaling

  //  fprintf ( stderr, "pd_controller::load_object() best factor = %lld\n", time_scale_factor  );
  
  zap_undo_context();
  
  if ( time_scale_factor > 0 ) // dont go is weve had a failure to scale...
    {
      int nn = 0;
      int64 str = 0, stp = 0;
      
      for ( nn=0; nn<MAX_SHEET; nn++) //kick up all sheets
	if ( vcontrols[nn] != NULL ) 
	  {
	    vcontrols[nn]->set_pt (time_scale_factor);
	    str = vcontrols[nn]->get_sst();
	    stp = vcontrols[nn]->get_set();
 

	    if ( model )
	      {
		// fprintf ( stderr, "pd_controller::load_object() %d, %lld, %lld, %lld\n",  nn, str, stp, time_scale_factor );
		model->pseudo_execute( nn, str, stp, time_scale_factor );
		// model->DebugDump();
		vcontrols[nn]->get_frame()->load_or_execute();  // tell them
	      }
 	    vcontrols[nn]->get_frame()->update();
	    vcontrols[nn]->get_frame()->draw_list_str( "pdc::object_load" ); 
	  }
    }
  reset_tool_cursor(); // in enVisionInit.cxx
}

void pd_controller::lock_time_view( int nn, int value ) 
{
  pd_view_control *viewx = get_view (nn); 
  if (viewx)
    {
      viewx->set_lock_time ( value );
    }  
}
  
void pd_controller::zoom_view ( int nn, int64 nstart, int64 nstop )
{
  int64 new_value1 = 0, new_value2 = 0;
  int64 old_value1 = 0, old_value2 = 0;

  // fprintf ( stderr, "pd_controller::zoom_view (%d, %lld, %lld )\n", nn, nstart, nstop );

  if ( nstart < nstop )
    {
      new_value1 = nstart;
      new_value2 = nstop;
    }
  else // order small to big.
    {
      new_value2 = nstart;
      new_value1 = nstop;
    }
 
  pd_view_control *viewx = get_view (nn); 
  if (viewx 
      && viewx->get_orientation() != PDORIENT_VECTOR )  // 121194 fixed to best size - no scaling
    {
      set_watch_cursor(); // in enVisionInit.cxx
      
      old_value1 = viewx->get_sst(); // save these in case we fail
      old_value2 = viewx->get_set();
      
      viewx->set_sst(new_value1);
      viewx->set_set(new_value2);
      
      // need to re-compute the tpp to fit in the available space.
      int num_pixels = 0;
      
      if ( viewx->get_orientation() == PDORIENT_PATTERN ) // yo! orientation dependent!
	num_pixels = viewx->get_frame()->getWindowHeight() - viewx->get_frame()->getHeight(-1);
      else if ( viewx->get_orientation() == PDORIENT_VECTOR ) // 121194 
	num_pixels = viewx->get_frame()->getWindowHeight() - viewx->get_frame()->getHeight(-1);
      else if ( viewx->get_orientation() == PDORIENT_CAPTURE )
	num_pixels = viewx->get_frame()->getWindowWidth() - viewx->get_frame()->getWidth(-1);
 
      // need disaster handling
      if ( (new_value2 - new_value1) < num_pixels )
	{
	  viewx->set_sst(old_value1);
	  viewx->set_set(old_value2);
	  XBell( DisplayP, 50); // failed 
	  reset_tool_cursor(); // in enVisionInit.cxx
	  return; // stop processing!!! 
	}

      viewx->set_pt ( (new_value2-new_value1)/num_pixels );  

      if ( model )
	{
	  // send change to model
	  model->pseudo_execute(nn, new_value1, new_value2, viewx->get_pt() );
	  // model->DebugDump();
	  viewx->get_frame()->load_or_execute(); 
	}
      viewx->get_frame()->update();
      viewx->get_frame()->update_scrollbars();
      viewx->get_frame()->draw_list_str( "pdc::change_tsf" ); 

      reset_tool_cursor(); // in enVisionInit.cxx
    }  
}

void pd_controller::zoom_in_view( int nn )
{
  pd_view_control *viewx = get_view (nn); 
  if (viewx 
      && viewx->get_orientation() != PDORIENT_VECTOR )  // 121194 fixed to best size - no scaling
    {
      set_watch_cursor(); // in enVisionInit.cxx

      int64 str=0, stp=0, pd_tpp = viewx->get_pt(); // get tpp out of the view
      pd_tpp = (int64) (pd_tpp * 0.8);

      if ( pd_tpp < 2 ) // were at the low limit
	{
	  pd_tpp = 2;
	  XBell( DisplayP, 50); 
	}
      
      viewx->set_pt(pd_tpp); // send it back
      str = viewx->get_sst();
      
      int pix_hi = 0; // need to re-compute the stop time also....
      if ( viewx->get_orientation() == PDORIENT_PATTERN ) // yo! orientation dependent!
	pix_hi = viewx->get_frame()->getWindowHeight() - viewx->get_frame()->getHeight(-1);
      else if ( viewx->get_orientation() == PDORIENT_VECTOR ) // 121194 
 	pix_hi = viewx->get_frame()->getWindowHeight() - viewx->get_frame()->getHeight(-1);
      else if ( viewx->get_orientation() == PDORIENT_CAPTURE )
	pix_hi = viewx->get_frame()->getWindowWidth() - viewx->get_frame()->getWidth(-1);
      
      viewx->set_set ( str + ( pix_hi * pd_tpp ) ); // calc new end time
      
      // get back effects
      stp = viewx->get_set();
      if ( model )
	{
	  // send change to model
	  model->pseudo_execute(nn, str, stp, pd_tpp );
	  // model->DebugDump();
	  viewx->get_frame()->load_or_execute(); 
	}
      viewx->get_frame()->update();
      viewx->get_frame()->update_scrollbars();
      viewx->get_frame()->draw_list_str( "pdc::zoom_in_view" ); 

      reset_tool_cursor(); // in enVisionInit.cxx
    }
}

void pd_controller::zoom_out_view( int nn )
{
  pd_view_control *viewx = get_view (nn); 
  if (viewx
      && viewx->get_orientation() != PDORIENT_VECTOR )  // 121194 fixed to best size - no scaling
    {
      set_watch_cursor(); // in enVisionInit.cxx

      int64 str=0, stp=0, pd_tpp = viewx->get_pt(); // get tpp out of the view

      if ( pd_tpp > 7 )  
         pd_tpp = (int64) (pd_tpp * 1.2); 
      else pd_tpp *= 2; // allow small numbers to be zoomed out 6/9/04 VG

      viewx->set_pt(pd_tpp); // send it back

      // get back effects
      str = viewx->get_sst();
      
      int pix_hi = 0; // need to re-compute the stop time also....
      if ( viewx->get_orientation() == PDORIENT_PATTERN ) // yo! orientation dependent!
	pix_hi = viewx->get_frame()->getWindowHeight() - viewx->get_frame()->getHeight(-1);
      else if ( viewx->get_orientation() == PDORIENT_VECTOR ) // 121194 
	pix_hi = viewx->get_frame()->getWindowHeight() - viewx->get_frame()->getHeight(-1);
      else if ( viewx->get_orientation() == PDORIENT_CAPTURE )
	pix_hi = viewx->get_frame()->getWindowWidth() - viewx->get_frame()->getWidth(-1);
      
      viewx->set_set ( str + ( pix_hi * pd_tpp ) ); // calc new end time
      
      stp = viewx->get_set();
      if ( model )
	{
	  // send change to model
	  model->pseudo_execute(nn, str, stp, pd_tpp );
	  // model->DebugDump();
	  viewx->get_frame()->load_or_execute(); 
	}
      viewx->get_frame()->update();
      viewx->get_frame()->update_scrollbars();
      viewx->get_frame()->draw_list_str( "pdc::zoom_in_view" ); 
      
      reset_tool_cursor(); // in enVisionInit.cxx
    }
}

void pd_controller::bestsize_view( int nn )
{
  int64 gmp = 0, char_height = 15; // make the smallest period time == 15 pixels
  int64 new_value = best_time_scale_factor(); 
  int target_counts = 0;

  // need disaster handling
  if ( new_value < 1 )
    {
      XBell( DisplayP, 50); // failed 
      return; // stop processing!!! 
    }
  
  pd_view_control *viewx = get_view (nn); 
  if (viewx)
    {
      set_watch_cursor(); // in enVisionInit.cxx

      int64 str = 0, stp = 0;
      // send change down to frames
      viewx->set_pt( new_value );
      
      // get back effects
      str = viewx->get_sst();
 
      // fprintf ( stderr, "pd_controller::bestsize_view (%d) new_value = %lld  \n", nn, new_value  );
      
      int pix_hi = 0; // need to re-compute the stop time also....
      if ( viewx->get_orientation() == PDORIENT_PATTERN ) // yo! orientation dependent!
	{
	  pix_hi = viewx->get_frame()->getWindowHeight() - viewx->get_frame()->getHeight(-1);
	  viewx->set_set ( str + ( pix_hi * new_value ) ); // calc new end time
	}
      else if ( viewx->get_orientation() == PDORIENT_VECTOR ) // 121194 
	{
	  int64 new_end_time = 0;
	  pix_hi = viewx->get_frame()->getWindowHeight() - viewx->get_frame()->getHeight(-1);
	  target_counts = (pix_hi+VECTOR_PIX_HEIGHT) / VECTOR_PIX_HEIGHT;
	  if ( model )
	    {
	      // need segment number... but this technically doesnt 
	      // do anything in vector mode, so default it. 121194
	      new_end_time = model->pseudo_seek(nn, str, stp, target_counts, FIRST_SEG);
	    }
 	  viewx->set_set ( new_end_time ); //set new end time
	}
      else if ( viewx->get_orientation() == PDORIENT_CAPTURE )
	{
	  pix_hi = viewx->get_frame()->getWindowWidth() - viewx->get_frame()->getWidth(-1);
	  viewx->set_set ( str + ( pix_hi * new_value ) ); // calc new end time
	}
      
      stp = viewx->get_set();
      if ( model )
	{
	  // send change to model
	  // fprintf ( stderr, "pd_controller::bestsize_view (%d) p_e (%lld,%lld,%lld)\n", nn, str, stp, new_value );
	  model->pseudo_execute(nn, str, stp, new_value );
	  // model->DebugDump();
	  viewx->get_frame()->load_or_execute(); 
	}
      viewx->get_frame()->update();
      viewx->get_frame()->update_scrollbars();
      viewx->get_frame()->draw_list_str( "pdc::change_tsf" ); 

      reset_tool_cursor(); // in enVisionInit.cxx
    }  
}

void pd_controller::add_segframe( int in_out )
{
  int nn = 0;
  short curHeight = 0;
  Widget widx = NULL, lastPane = NULL;
  Widget m_appShell = NULL;
  Widget /*loc_cont = NULL,*/ creatw = NULL;
  int def_orientation = PDORIENT_PATTERN;
  Arg al[20];
  int ac = 0;
  pattern_frame *pf1 = NULL;
  capture_frame *cf1 = NULL;

  if ( AutoVectorMode->GetValue() > 0 ) // 121194
    {
      def_orientation = PDORIENT_VECTOR;
    }

  for (nn=0; nn<MAX_SHEET; nn++)
    {
      if ( vcontrols[nn] == NULL ) // create
	{
	  vcontrols[nn] = new pd_view_control; // make the view

	  orientation_frame *sf1 = NULL;
	  if ( sf1 == NULL ) // create the thing from scratch, ala wfdlog
	    {
	      if ( in_out == 1 ) // make a new window for it.
		{
		  ac = 0;
		  XtSetArg(al[ac], XmNdeleteResponse, XmDO_NOTHING); ac++;
		  XtSetArg(al[ac], XmNtitle, "PatternDebug"); ac++;
		  XtSetArg(al[ac], XmNiconName, "PatternDebug"); ac++;
		  m_appShell = XtAppCreateShell("patternDebugTool", "PatternDebugTool",
						applicationShellWidgetClass, DisplayP, al, ac);

                  ac = 0;
                  XtSetArg(al[ac], XmNresizePolicy, XmRESIZE_GROW); ac++;
		  /*loc_cont =*/ vcontrols[nn]->create_framework ( m_appShell );
		}
	      else // make scrolled window in the pane
		{
		  /*loc_cont =*/ vcontrols[nn]->create_framework ( painer );
		}
	      if ( get_engine(nn) == NULL ) // weve got one, no need to create it
		{
		  pd_model *pmod = get_model();
		  if ( pmod )
		    {
		      pmod->create_pattern_engine ( nn );
		      model->pseudo_load( nn );
		    }
		}
 
	      vcontrols[nn]->set_orientation (def_orientation);
	      if ( def_orientation == PDORIENT_PATTERN ) 
		{
		  pf1 = frameFactory( PDFACTORY_PATTERN ); // new pattern_frame();
		  pf1->set_view ( vcontrols[nn] ); 
		  pf1->set_controller ( this );
		  vcontrols[nn]->set_frame( pf1);
		  pf1->set_myself ( nn ); // tag instance number
 		  //pf1->DebugDump();
		}
	      else if ( def_orientation == PDORIENT_VECTOR ) //  121194
		{
		  pf1 = frameFactory( PDFACTORY_VECTOR ); // new pattern_frame();
		  pf1->set_view ( vcontrols[nn] );
		  pf1->set_controller ( this );
		  vcontrols[nn]->set_frame( pf1);
		  pf1->set_myself ( nn ); // tag instance number
 		  //pf1->DebugDump();
		}
	      else if ( def_orientation == PDORIENT_CAPTURE ) 
		{
		  cf1 = new capture_frame();
		  cf1->set_view ( vcontrols[nn] );
		  cf1->set_controller ( this );
		  vcontrols[nn]->set_frame(cf1);
		  cf1->set_myself ( nn ); // tag instance number
 		  //cf1->DebugDump();
		}
	    }
	   
	   if ( in_out == 1 ) 
	     {	
	       // realize all of the widgets in the new window
	       if (m_appShell) 
		 XtRealizeWidget(m_appShell);
	       if (pf1)
		 {
		   pf1->set_pixel_time ( best_time_scale_factor() );
		   pf1->load_or_execute(); 
		   pf1->update();
		   pf1->update_scrollbars();
		 }
	       else if ( cf1)
		 {
		   cf1->set_pixel_time ( best_time_scale_factor() );
		   cf1->load_or_execute(); 
		   cf1->update();
		   cf1->update_scrollbars();
		 }
	       update_view_scrollbars(nn);
	       return;
	     }
	   
	   Widget *children = NULL;  // this section of code changes CREATED sash cursors. It will not
	   int ww = 0, num_children = 0; // get the uncreated ones... maybe have to do something on child manages.
	   XtVaGetValues ( painer, XmNchildren, &children, XmNnumChildren, &num_children, NULL );
	   //	  XtUnmanageChild (painer);
	   for( ww=0; ww<num_children; ww++)
	     {
	       if ( children[ww] )
		 {
		   if ( XmIsSash ( children[ww] ) ) 
		     {
#ifdef HACKHACKHACK
		       if ( XtWindow (children[ww]) )
			 XDefineCursor ( XtDisplay(painer), XtWindow (children[ww]), paneHc );
#endif
		     }
		   if ( XmIsForm(children[ww]) )
		     {
		       XtVaGetValues( children[ww], XmNheight, &curHeight, NULL);
		       // fprintf ( stderr, "time_share_base::app_add_sheet() dp=%X, sw=%X, ht = %d\n",
		       //    XtDisplay(painer), children[ww], curHeight );
		       if ( curHeight == 1 && lastPane ) // resize lastpane AND this pain
			 {
			   XtVaGetValues( lastPane, XmNheight, &curHeight, NULL);
			   curHeight /= 2;
			   XtVaSetValues( lastPane, XmNheight, curHeight, NULL);
			   ((XmPanedWindowConstraintPtr)lastPane->core.constraints)->panedw.dheight = curHeight;
			   XtVaSetValues( children[ww], XmNheight, curHeight, NULL);
			   ((XmPanedWindowConstraintPtr)children[ww]->core.constraints)->panedw.dheight = curHeight;
			 }
		       lastPane = children[ww];
		     }
		 }
	     }
	   
	   XtVaGetValues( painer, XmNwidth, &curHeight, NULL);   // make the f-ing paned window
	   XtUnmanageChild (painer);                             // redo its geometry calcs!
	   XtVaSetValues( painer, XmNwidth, curHeight-1, NULL);  // F!
	   XtManageChild (painer);
	   
	   if (pf1)
	     {
	       pf1->set_pixel_time ( best_time_scale_factor() );
	       pf1->update();
	       pf1->update_scrollbars();
	     }
	   else if ( cf1)
	     {
	       cf1->set_pixel_time ( best_time_scale_factor() );
	       cf1->transform_to_crow(); // make our magic row array ( hack )
	       cf1->update();
	       cf1->update_scrollbars();
	     }
	   update_view_scrollbars(ALL_SHEETS); // should only have to do the tool internal views...
	   return;
	}
    }
}

void pd_controller::flip_segframe( int enginenum ) 
{
   
  orientation_frame *oframe = vcontrols[enginenum]->get_frame(); // find the segframe
  if ( oframe )
  {
    int avm = AutoVectorMode->GetValue();  // do we want vector (monoheight) mode
    int abs = AutoBestSize->GetValue();  // do we want best size when switching out of cap mode
    int numsegs = 0;
    int64 compatible_tpp = 0;
    int cori = vcontrols[enginenum]->get_orientation(); // find out current orientation
    compatible_tpp = vcontrols[enginenum]->get_pt(); // get the current scaling factor
    vcontrols[enginenum]->set_frame ( NULL ); // blind the view, so the frame can be deleted.
  
    pd_model *pmod = get_model();
    if ( pmod )
  	{
  	  numsegs = pmod->num_segs();
  	}

    if ( cori == PDORIENT_CAPTURE )
    {
   	  capture_frame *d1 = (capture_frame*)oframe; // delete native segframe
  	  delete d1;
  	  d1 = NULL;
  
  	  // if we have multiple segments, we dont do vector mode, even if we have it set
  	  if ( numsegs > 1 )
  	  {
        cori = PDORIENT_PATTERN; // only do pattern view
      }
      else // we can do what we want
      {
        if ( avm == 0 ) // we dont want to see vector mode
          cori = PDORIENT_PATTERN; // change to other O.
        else if ( avm > 0 ) // we dont want to see vector mode
          cori = PDORIENT_VECTOR;
      }
    }  
    else if ( cori == PDORIENT_PATTERN )
	  {
  	  pattern_frame *d2 = (pattern_frame*)oframe;
  	  delete d2;
  	  d2 = NULL;
   	  cori = PDORIENT_CAPTURE; // change to other O.PDORIENT_VECTOR;
	  }
    else if ( cori == PDORIENT_VECTOR) // add vector display 121194  
	  {
  	  pattern_frame *d3 = (pattern_frame*)oframe;  // delete native segframe
  	  delete d3;
  	  d3 = NULL;
  	  cori = PDORIENT_CAPTURE; // change to other O.
	  }  
 
    vcontrols[enginenum]->set_orientation (cori); // tell the view which why it is now.
    
    // make a new segframe, install it, fix up the sbs and stuff
    if ( cori == PDORIENT_CAPTURE )
	  {
  	  capture_frame *cf1 = new capture_frame();
  	  cf1->set_controller ( this );
  	  cf1->set_view ( vcontrols[enginenum] );
  	  vcontrols[enginenum]->set_frame (cf1);
  	  cf1->set_myself ( enginenum ); // tag instance number
  	  XtVaSetValues ( cf1->get_view()->get_widget(VCW_DRAW), XmNbackground, gcm->get_color(G_WBG), NULL );
  	  cf1->post_init(); // did this work? yes had to manually call this.
  	  cf1->set_pixel_time ( compatible_tpp ); // fixes new stop time with same scaling
  	  cf1->load_or_execute(); 
    	cf1->update();
   	  cf1->update_scrollbars();
  	  time_scrolled ( (orientation_frame*)cf1 );
  	  //  cf1->draw_list_str( "pdc::flip_segframe" ); 
  	}
    else if ( cori == PDORIENT_PATTERN)
	  { 
  	  pattern_frame *pf1 = frameFactory( PDFACTORY_PATTERN ); // new pattern_frame();
   	  pf1->set_controller ( this );
  	  pf1->set_view ( vcontrols[enginenum] );
  	  vcontrols[enginenum]->set_frame (pf1);
  	  XtVaSetValues ( pf1->get_view()->get_widget(VCW_DRAW), XmNbackground, gcm->get_color(G_PBG), NULL );
  	  pf1->set_myself ( enginenum ); // tag instance number
  	  pf1->set_pixel_time ( compatible_tpp ); // fixes new stop time with same scaling
  	  pf1->load_or_execute(); 
  	  pf1->update();
  	  pf1->update_scrollbars();
  	  pf1->draw_list_str( "pdc::flip_segframe" ); 
  	  if ( abs > 0 ) // 121194 do auto best size function 
  	  {
  	    bestsize_view( enginenum );   
  	  }
 	  }
    else if ( cori == PDORIENT_VECTOR )
	  { 
  	  pattern_frame *pf1 = frameFactory( PDFACTORY_VECTOR ); // new pattern_frame();
   	  pf1->set_controller ( this );
  	  pf1->set_view ( vcontrols[enginenum] );
  	  vcontrols[enginenum]->set_frame (pf1);
  	  XtVaSetValues ( pf1->get_view()->get_widget(VCW_DRAW), XmNbackground, gcm->get_color(G_PBG), NULL );
  	  pf1->set_myself ( enginenum ); // tag instance number
  	  pf1->set_pixel_time ( compatible_tpp ); // fixes new stop time with same scaling
  	  pf1->load_or_execute(); 
  	  pf1->update();
  	  pf1->update_scrollbars();
  	  pf1->draw_list_str( "pdc::flip_segframe" ); 
 	  }
  }
}

pd_view_control *pd_controller::get_view ( int nn ) 
{
  if ( nn>=0 && nn < MAX_SHEET )
    return vcontrols[nn];  
  return NULL; 
}

orientation_frame *pd_controller::get_segframe ( int nn )
{
  if ( nn>=0 && nn< MAX_SHEET )
    if (vcontrols[nn])
      return vcontrols[nn]->get_frame();
  return NULL; 
}

void pd_controller::remove_segframe ( int nn )
{
  if ( nn >= 0 && nn < MAX_SHEET )
    {
      delete vcontrols[nn];
      vcontrols[nn] = NULL;
      EVD_PatDebugDataSet *engn = get_engine(nn); // weve got one, remove it
      if (engn)
	{
        // removed this delete b/c the remove_pattern_engine does it plus more 117830 2007-12-19 MEM
	 // delete engn;
	 // engn = NULL;
	  pd_model *pmod = get_model();
	  if ( pmod )
	    pmod->remove_pattern_engine ( nn );
	}
    }
  // update_view_scrollbars();
}

void pd_controller::update_view_scrollbars(int which )
{
  if ( which == ALL_SHEETS ) // do all of them
    { 
      int nn = 0;
      for ( nn=0; nn<MAX_SHEET; nn++) // wake up sheets
	if ( vcontrols[nn] != NULL ) 
	  vcontrols[nn]->get_frame()->update_scrollbars();
    }
  else if (which >= 0 && which < MAX_SHEET )
    {
      if ( vcontrols[which] != NULL ) 
	vcontrols[which]->get_frame()->update_scrollbars();
    }
}

void pd_controller::scrollvalue_rc_view ( int requestor, int value )    // set_link_scroll_value ( int )
{
  // scroll_pos = value;
  int nn = 0;
  int lsv = value;

  for ( nn=0; nn<MAX_SHEET; nn++) // wake up sheets
    if ( nn == requestor ) 
      if ( vcontrols[nn] != NULL ) 
	if ( vcontrols[nn]->get_frame() != NULL ) 
	  {
	    if ( vcontrols[nn]->get_frame()->get_scroll_rc() != lsv ) // dont over scroll it 
	      {
		vcontrols[nn]->get_frame()->scroll_rc( lsv );
		vcontrols[nn]->get_frame()->update();
		vcontrols[nn]->get_frame()->draw_list_str( "pdc::scrollvalue_rc_view"); 
	      }
	  }
  
}

// SPR 135236 MEM command a view to scroll a row/col
void pd_controller::scroll_slaves ( int requestor, double value_percent )
{
  int value = 0;
  //int requestor_orientation = -1;
  int nn = 0;

  /*if(requestor >= 0 && requestor < MAX_SHEET &&  vcontrols[requestor])
  {
    requestor_orientation = vcontrols[requestor]->get_orientation();
  }*/
  for( nn=0; nn<MAX_SHEET; nn++) // scroll locked sheets
    if( vcontrols[nn] != NULL )
    {
      if( vcontrols[nn]->get_lock_time() && nn != requestor ) // if locked, duh
      {
        // if we're looking at the pattern and this is NOT the requestor, 
        // then it was the horizontal sub scrollbar and we talk in terms of columns
        if( vcontrols[nn]->get_orientation() == PDORIENT_PATTERN )
        {
          pattern_frame *frame = (pattern_frame*)vcontrols[nn]->get_frame();
          
          pd_model *pmod = frame->get_model();
          patterna_bgo *pab =frame->getAliasBgo();

          if( pmod && pab) // dont over scroll it 
          {
            int max_scrollbar = 0;
            int slider_size = 0;
            Widget scrollbar = pab->get_scrollbar();
            if(scrollbar && XtIsWidget(scrollbar))
            {
              // SPR 135236 MEM - getting a relative scroll value because 
              XtVaGetValues ( scrollbar, XmNmaximum, &max_scrollbar, XmNsliderSize, &slider_size, NULL);
              value = (int)(value_percent * (max_scrollbar - slider_size));

              pmod->shd_scroll ( pab->getAppCol(), value );
              frame->update_rc ( pab->getAppCol() );
           }
          }
        }
        // if we're looking at the vector and this is NOT the requestor, 
        // then it was the horizontal  sub scrollbar scrollbar and we talk in terms of columns
        else if( vcontrols[nn]->get_orientation() == PDORIENT_VECTOR )
        {
          vector_frame *frame = (vector_frame*)vcontrols[nn]->get_frame();

          pd_model *pmod = frame->get_model();
          patterna_bgo *pab =frame->getAliasBgo();

          if( pmod && pab) // dont over scroll it 
          {
            int max_scrollbar = 0;
            int slider_size = 0;
            Widget scrollbar = pab->get_scrollbar();
            if(scrollbar && XtIsWidget(scrollbar))
            {
              // SPR 135236 MEM - getting a relative scroll value because 
              XtVaGetValues ( scrollbar, XmNmaximum, &max_scrollbar, XmNsliderSize, &slider_size, NULL);
              value = (int)(value_percent * (max_scrollbar - slider_size));

              pmod->shd_scroll ( pab->getAppCol(), value );
              frame->update_rc ( pab->getAppCol() );
           }
          }
        }
        else if( vcontrols[nn]->get_orientation() == PDORIENT_CAPTURE )
        {
          int max_scrollbar = 0;
          int slider_size = 0;

          Widget scrollbar = vcontrols[nn]->get_widget(VCW_SB1);

          // SPR 135236 MEM - getting a relative scroll value because 
          XtVaGetValues ( scrollbar, XmNmaximum, &max_scrollbar, XmNsliderSize, &slider_size, NULL);
          value = (int)(value_percent * (max_scrollbar - slider_size));
            
          // if we're looking at the capture and this is NOT the requestor, 
          // then it was the vertical scrollbar VCW_SB1 and we talk in terms of rows
          if( vcontrols[nn]->get_frame()->get_scroll_rc() != value ) // dont over scroll it 
          {
            vcontrols[nn]->get_frame()->scroll_rc( value );
            vcontrols[nn]->get_frame()->update();
            vcontrols[nn]->get_frame()->draw_list_str( "pdc::scrollto_pin_view"); 
            EVM_position_scrollbar ( vcontrols[nn]->get_widget(VCW_SB1), value, False ); 
          }
        }
      }
    }
}

// updates partial row/cols upon command
void pd_controller::update_view_rcs ( int oldvalue, int newvalue )
{
  int nn = 0;
  for ( nn=0; nn<MAX_SHEET; nn++) // wake up sheets
    if ( vcontrols[nn] != NULL ) 
      if ( vcontrols[nn]->get_frame() != NULL ) 
	{
	  if ( oldvalue != newvalue )
	    vcontrols[nn]->get_frame()->update_rc( oldvalue );
	  vcontrols[nn]->get_frame()->update_rc( newvalue );
	}
}



// used to implement the effect of changes
// in the auto-update of a user setup, generally
// only effects capture views... 6-29-04 VG
void pd_controller::update ( int )
{
  capture_frame *cf1 = NULL;
  int nn=0;
  for ( nn=0; nn<MAX_SHEET; nn++) //wake up sheets
    if (vcontrols[nn] != NULL ) 
      {
	if ( vcontrols[nn]->get_orientation() == PDORIENT_CAPTURE )
	  {
	    cf1 = (capture_frame *)vcontrols[nn]->get_frame();
	    if (cf1)
	      {
		///fprintf ( stderr, "pd_controller::update()\n" );
		if ( cf1->transform_to_crow() == 0 ) // make our magic row array ( hack )
		  {
		    cf1->update();
		    cf1->update_scrollbars();
		  }
	      }
	  }
      } 
}


void pd_controller::update_response() {

  capture_frame *cf1 = NULL;
  int nn=0;
  for ( nn=0; nn<MAX_SHEET; nn++) //wake up sheets
    if (vcontrols[nn] != NULL ) 
      {
	if ( vcontrols[nn]->get_orientation() == PDORIENT_CAPTURE )
	  {
	    cf1 = (capture_frame *)vcontrols[nn]->get_frame();
	    if (cf1)
	      {
		///fprintf ( stderr, "pd_controller::update()\n" );
		//		if ( cf1->transform_to_crow() == 0 ) // make our magic row array ( hack )
		  {
		    cf1->update_response();
		  }
	      }
	  }
      } 
}

 // command a view to scroll a row/col
void pd_controller::scrollto_rc_view ( int requestor, int value ) //linked_scrollto ( int value ) 
{
  if ( requestor >= 0 && requestor < MAX_SHEET )
    {
      if ( vcontrols[requestor] ) // orientation sensitive
	{
	  if ( vcontrols[requestor]->get_orientation() == PDORIENT_PATTERN ) 
	    {
	      if ( vcontrols[requestor]->get_frame()->getScrollCol() != value ) // dont over scroll it 
		{
		  vcontrols[requestor]->get_frame()->setScrollCol ( value );
		  vcontrols[requestor]->get_frame()->update();
		  vcontrols[requestor]->get_frame()->draw_list_str( "pdc::scrollto_rc_view"); 
		  EVM_position_scrollbar ( vcontrols[requestor]->get_widget(VCW_SB2), value, False ); 
		}
	    }
	  else if ( vcontrols[requestor]->get_orientation() == PDORIENT_VECTOR ) 
	    {
	      if ( vcontrols[requestor]->get_frame()->getScrollCol() != value ) // dont over scroll it 
		{
		  vcontrols[requestor]->get_frame()->setScrollCol ( value );
		  vcontrols[requestor]->get_frame()->update();
		  vcontrols[requestor]->get_frame()->draw_list_str( "pdc::scrollto_rc_view"); 
		  EVM_position_scrollbar ( vcontrols[requestor]->get_widget(VCW_SB2), value, False ); 
		}
	    }
	  else if ( vcontrols[requestor]->get_orientation() == PDORIENT_CAPTURE )
	    {
	      if ( vcontrols[requestor]->get_frame()->getScrollRow() != value ) // dont over scroll it 
		{
		  vcontrols[requestor]->get_frame()->setScrollRow( value );
		  vcontrols[requestor]->get_frame()->update();
		  vcontrols[requestor]->get_frame()->draw_list_str( "pdc::scrollto_rc_view"); 
		  EVM_position_scrollbar ( vcontrols[requestor]->get_widget(VCW_SB1), value, False ); 
		}
	    }
	}
    }
  
  int nn = 0;
  for ( nn=0; nn<MAX_SHEET; nn++) // scroll locked sheets
    if ( vcontrols[nn] != NULL ) 
      {
	if ( vcontrols[nn]->get_lock_time() && nn != requestor ) // if locked, duh
	  {
	    if ( vcontrols[nn]->get_orientation() == PDORIENT_PATTERN ) 
	      {
		if ( vcontrols[nn]->get_frame()->getScrollCol() != value ) // dont over scroll it 
		  {
		    vcontrols[nn]->get_frame()->setScrollCol ( value );
		    vcontrols[nn]->get_frame()->update();
		    vcontrols[nn]->get_frame()->draw_list_str( "pdc::scrollto_rc_view"); 
		    EVM_position_scrollbar ( vcontrols[nn]->get_widget(VCW_SB2), value, False ); 
		  }
	      }
	    else if ( vcontrols[nn]->get_orientation() == PDORIENT_VECTOR ) 
	      {
		if ( vcontrols[nn]->get_frame()->getScrollCol() != value ) // dont over scroll it 
		  {
		    vcontrols[nn]->get_frame()->setScrollCol ( value );
		    vcontrols[nn]->get_frame()->update();
		    vcontrols[nn]->get_frame()->draw_list_str( "pdc::scrollto_rc_view"); 
		    EVM_position_scrollbar ( vcontrols[nn]->get_widget(VCW_SB2), value, False ); 
		  }
	      }
	    else if ( vcontrols[nn]->get_orientation() == PDORIENT_CAPTURE )
	      {
		if ( vcontrols[nn]->get_frame()->getScrollRow() != value ) // dont over scroll it 
		  {
		    vcontrols[nn]->get_frame()->setScrollRow( value );
		    vcontrols[nn]->get_frame()->update();
		    vcontrols[nn]->get_frame()->draw_list_str( "pdc::scrollto_rc_view"); 
		    EVM_position_scrollbar ( vcontrols[nn]->get_widget(VCW_SB1), value, False ); 
		  }
	      }
	  }
      }
  //   if ( scroll_pos != value ) // fix the scrollbar too
  //     {
  //       scroll_pos = value;
  //       if ( hscrollbar )
  // 	EVM_position_scrollbar ( hscrollbar, value, False );
  //       // fprintf ( stderr, "linked_scrollto (%d) sp = %d, sb = %X\n",   
  //       // 	  value, scroll_pos, hscrollbar );
  //     }
}


void pd_controller::time_page( int requestor, int dirt ) // command all segframes to page up/down
{
  int nn = 0;
  int64 srt = 0, stp = 0, tjmax = 0, delta = 0;
  
  for ( nn=0; nn<MAX_SHEET; nn++) // wake up sheets
    if ( vcontrols[nn] != NULL && vcontrols[requestor] != NULL ) 
      {
        if ( nn == requestor // do the requestor at least
	     || ( vcontrols[requestor]->get_lock_time() && vcontrols[nn]->get_lock_time() && nn != requestor )
	     ) // if the requestor is locked and the slave is traversed to.
	  {
	    srt = vcontrols[requestor]->get_sst(); // vcontrols[nn]->get_sst(); 
	    stp = vcontrols[nn]->get_set(); 
	    delta = (int64) ((stp - srt) * 0.92); 

	    pd_model *pmod = get_model(); // wheres the end ??? 
	    if ( pmod )
	      {
		local_view_data *lvd = pmod->get_local_engine( requestor ); // 
		if (lvd)
		  {
		    time_farm *tf = lvd->get_timefarm (0); // segmentnum ???
		    if (tf)
		      tjmax = tf->get_max_time(); 
		  }
	      }

	    if ( dirt == 0 ) //scroll down
	      {
        if ( srt+delta < tjmax+delta ) // dont scroll FOREVER
                time_scrollto (nn, srt+delta );
	      }
	    else if ( dirt == 1 )  //scroll up
	      {
        time_scrollto (nn, srt-delta < 0 ? 0 : srt-delta );
	      }
	    else if ( dirt == 2 )  //home
	      {
		time_scrollto (nn, 0 );
	      }
	    else if ( dirt == 3 )  //end
	      {
		time_scrollto (nn, tjmax - delta );  
	      }
	    return; // only need to do 1 sheet
	  }
      }
}

void pd_controller::time_scrollto (int requestor, int64 value )  // command all segframes to go here...
{
  /// fprintf ( stderr, "pd_controller::time_scrollto (%d, %lld )\n", requestor, value ); 

  int nn = 0;
  for ( nn=0; nn<MAX_SHEET; nn++) // wake up sheets
    {
      if ( vcontrols[nn] ) // if its kickin
	{
	  if ( nn == requestor // do the requestor at least
	       || ( vcontrols[requestor]->get_lock_time()
		    && vcontrols[nn]->get_lock_time()
		    && nn != requestor )
	       ) // if the requestor is locked and the slave is traversed to.
	    {
	      if (vcontrols[nn]->get_frame() ) // fish the frame out
		{
		  vcontrols[nn]->get_frame()->goto_itime ( value ); // and do the deed
		}
	    }
	}
    }
}

// SPR 135236 MEM 01/14/2013 similart to time_scroll_to but on the pin dimension
void pd_controller::pin_scrollto (int requestor, int coln, int pos, int cnt, int seg )  // command all segframes to go here...
{
  /// fprintf ( stderr, "pd_controller::time_scrollto (%d, %lld )\n", requestor, value ); 

  int nn = 0;
  for ( nn=0; nn<MAX_SHEET; nn++) // wake up sheets
    {
      if ( vcontrols[nn] ) // if its kickin
	{
	  if ( nn == requestor // do the requestor at least
	       || ( vcontrols[requestor]->get_lock_time()
		    && vcontrols[nn]->get_lock_time()
		    && nn != requestor )
	       ) // if the requestor is locked and the slave is traversed to.
	    {
	      if (vcontrols[nn]->get_frame() ) // fish the frame out
		{
		  vcontrols[nn]->get_frame()->goto_ipin ( coln, pos, cnt, seg ); // and do the deed
		}
	    }
	}
    }
}




// tells all the sheets that there is a new master horiz position
// it is assumed that the passed sheet holds the new master time.
void pd_controller::time_scrolled ( orientation_frame* sheetpointer )
{                              
  ///fprintf ( stderr, "pd_controller::time_scrolled(0x%X)\n", (int)sheetpointer ); 

  //cout <<"pd_controller::time_scrolled"<<endl;

  int requestor = 0, nn = 0, no_requestor = False;
  int64 str = 0, stp = 0, tpp = 0, pix_hi = 0, hack_stp = 0;
  int target_counts = 0;

  set_watch_cursor(); // in enVisionInit.cxx
  
  if (sheetpointer != NULL) // find requestor
    {
      for ( nn=0; nn<MAX_SHEET; nn++)  
	if (vcontrols[nn] )
	  if (vcontrols[nn]->get_frame() )
	    if ( vcontrols[nn]->get_frame() == sheetpointer ) 
	      requestor = nn;
    }
  else no_requestor = True; //otherwise we'll update everyone
  
  for ( nn=0; nn<MAX_SHEET; nn++) // wake up sheets
    if (vcontrols[nn] )
      if ( nn == requestor // do the requestor at least
	   || ( vcontrols[requestor]->get_lock_time() 
		&& vcontrols[nn]->get_lock_time() 
		&& nn != requestor )
	   || no_requestor == True  // flag to update all segframes individually 89294 7/23/04
	   ) // if the requestor is locked and the slave is traversed to.
	{
	  if ( no_requestor == True )
	    str = vcontrols[nn]->get_sst(); // get the sefframe's start location
	  else 
	    str = vcontrols[requestor]->get_sst(); // get the master start location
  	  
	  if ( vcontrols[nn]->get_sst() != str ) // change what you need to only.
	    vcontrols[nn]->set_sst(str);
	  
	  tpp = vcontrols[nn]->get_pt(); // use the current scaling
	  
	  if ( vcontrols[nn]->get_orientation() == PDORIENT_PATTERN ) // yo! orientation dependent!
	    {
	      vcontrols[nn]->get_frame()->update_scrollbars();
	      pix_hi = vcontrols[nn]->get_frame()->getWindowHeight() 
		- vcontrols[nn]->get_frame()->getHeight(-1);
	      EVM_position_scrollbar ( vcontrols[nn]->get_widget(VCW_SB1),  // fix SB for non-requestors
				       (int)( str / vcontrols[nn]->get_pt()), False ); 
	      vcontrols[nn]->set_set ( str + ( pix_hi * tpp ) ); // calc new end time
	    }
	  else if ( vcontrols[nn]->get_orientation() == PDORIENT_VECTOR )
	    {
	      //   fprintf ( stderr, "pd_controller::time_scrolled(0x%X) in PDORIENT_VECTOR\n", (int)sheetpointer ); 

	      vcontrols[nn]->get_frame()->update_scrollbars();  // fixes both sbs, VCW_SB1 = 1st count in TF

	      pix_hi = vcontrols[nn]->get_frame()->getWindowHeight() 
		- vcontrols[nn]->get_frame()->getHeight(-1);
 	      
	      int start_count = 0; // fix SB for non-requestors
	      int maxseg = 0, segid = FIRST_SEG; // use first seg for (max)cycle information?
	      if (model)
		{
		  EVD_PatDebugDataSet *eng0 = model->get_pattern_engine( vcontrols[nn]->get_frame()->myself());
		  if (eng0)
		    {
		      SharedMemory::lock shmLock; // needed because DVM patterns call GetName, grrrrr
		      maxseg = eng0->GetNumSlice(); // needed for seg loop below
		      EVD_SegInfo *esi = eng0->GetSegInfoPtr(segid);
		      if ( esi )
			{
			  // reverse get the count for this time....  
			  start_count = esi->GetCycleNumber ( str );

			  EVM_position_scrollbar ( vcontrols[nn]->get_widget(VCW_SB1),  
						   start_count, False ); 
			  // fprintf ( stderr, "pd_controller::time_scrolled EVM_position_scrollbar count[%d] time[%lld]\n", start_count, str );
			}
		    }
		}

	      //loop over segments here to get the longest end time
	      int64 stime = 0, new_end_time = 0;
	      target_counts =(int)( (pix_hi+VECTOR_PIX_HEIGHT) / VECTOR_PIX_HEIGHT);
	      if ( model )
		{
		  for ( segid=0; segid<maxseg; segid++ )
		    {
		      stime = model->pseudo_seek( nn, str, stp, target_counts,segid );
		      if (stime > new_end_time)
			new_end_time = stime;
		    }
		}

	      vcontrols[nn]->set_set ( new_end_time ); // calc new end time

	    }
	  else if ( vcontrols[nn]->get_orientation() == PDORIENT_CAPTURE )
	    {
	      pix_hi = vcontrols[nn]->get_frame()->getWindowWidth()
		- vcontrols[nn]->get_frame()->getWidth(-1);
	      EVM_position_scrollbar ( vcontrols[nn]->get_widget(VCW_SB2),  // fix SB for non-requestors
				       (int)( str / vcontrols[nn]->get_pt()), False ); 
	      vcontrols[nn]->set_set ( str + ( pix_hi * tpp ) ); // calc new end time
	    }
 
	  stp = vcontrols[nn]->get_set(); // need to calc new end point
 	  if ( model )
	    {
	      // fprintf ( stderr, "pd_controller::time_scrolled()  p_e (%d, %lld,%lld,%lld)\n", nn, str, stp, tpp );
	      model->pseudo_execute(nn, str, stp, tpp ); // send change to model//AA*4 temp
	      // model->DebugDump();
	      vcontrols[nn]->get_frame()->load_or_execute(); 
	    }
	  vcontrols[nn]->get_frame()->update();
	  vcontrols[nn]->get_frame()->draw_list_str( "pdc::time_scrolled" ); 
	}

  reset_tool_cursor(); // in enVisionInit.cxx
}


void pd_controller::make_pgid_visible_in_setup ( int coln, int pos, int seg )
{
  pd_model *pmod = get_model();
  if ( pmod)
    {
      EVD_SetupDef *us1 = pmod->get_user_setup(); // get master setup
      if ( us1 )
	{
	  if(coln < 0) {
        return;
      }
      
	  EVD_SetupColumn_t *cdn = NULL;
	  int cnum = us1->NumColumns(False); // seach all cols
	  cdn = us1->GetColumns(False); // get all cols
	  if (cdn)
	    {
	      if ( (coln < cnum) && (cdn[coln].Type == EVD_ShowPins && cdn[coln].Seg == seg )) // double check ours!
		{
		  unfolded_pindef *upn = pmod->get_fpindef (coln); // get the pin/bus layout
		  if ( upn )
		    {
		      int urange = upn->get_num(); // how wide is the unfolded setup 
		      int crange = cdn[coln].Width; // / PCHAR_WIDTH; //get number of chars wide
		      int curpos = cdn[coln].ScrollPosition; // where it is now
		      int new_pos = -1;
		      // is it not visible to the left ???
                      if ( pos < curpos ) 
			{
			  if ( pos < (crange/2) ) // its within (crange/2) of 0, move it to 0
			    {
			      new_pos = 0;
			    }
			  else // its not within crange of 0, center it to pos + crange/2
			    {
			      new_pos = pos - (crange/2);
			      if (new_pos < 0 ) new_pos = 0;
			    }
			}
          // 135236 2012-11-19 MEM made it >= to account for the difference between indices and counts
		      else if ( pos >= crange + curpos ) // to the right ??
			{
			  if ( pos > urange - (crange/2) ) // pos is within (crange/2) of urange, move it to urange-crange
			    {
			      new_pos = urange - crange;
 			    }
			  else // pos is not close to urange, move it to pos - crange/2
			    {
			      new_pos = pos - (crange/2);  // 135236 2012-11-19 MEM move to encompass the actual position 
			      if ( new_pos > (urange - crange ))
				new_pos = urange - crange;
			    }
			}
		      
		      if (new_pos > -1 ) // we need to do something
			{
			  cdn[coln].ScrollPosition = new_pos;  
			  us1->ProcessFilter(); // make the changes
			  pmod->post_filter(us1); // fix the fast luts 
			}
		    }
		}
	    }
	}
    }
}



// Insert key-event characters at the cursor or selection
// Complete the current entry and move the entry cell
void pd_controller::selfInsertAP( orientation_frame *frame, XEvent *event, const char * , Cardinal   )
{
  //if they arent relevant to the selection, pass them thru
  KeySym keysym;
  int len = 0, ii = 0;
  char xkey[21];
  int from_frame = 0;
  
  if ( frame )
    from_frame = frame->myself(); // get instance number

  len = XLookupString( (XKeyEvent *)event, xkey, sizeof(xkey) - 1, &keysym, NULL );
  if ( len > 0 ) /* process printable chars */
    {
      for (ii = 0; ii < len; ii++) /* process normal ( accii printable ) keys */
	{
	  // if (xkey[ii] == 0x08 || xkey[ii] == 0x7f) /* Look for either backspace or delete and remove region */
	  // else if ( xkey[ii] == 's' ) enter_select_compose();
	  // else if ( xkey[ii] == 'e' ) end_select_compose();
	  // 	  if ( isprint(xkey[ii] )) 
	  // 	    fprintf ( stderr, "You have pressed '%c' 0x%X \n", xkey[ii], xkey[ii] );
	  // 	  else 
	  // 	    fprintf ( stderr, "The genius pressed key 0x%X\n", xkey[ii] );	  
	  // 	  if ((((XKeyEvent *)event)->state & ShiftMask) )
	  // 	    fprintf ( stderr, "The genius held down shift.\n" );
	  
	  if ( xkey[ii] == 0x09 && (((XKeyEvent *)event)->state & ShiftMask) ) 
	    processTabAP(frame, (XEvent *)event, "reverse", 1); //shift-tab character, move epoint to prev editable column
	  else if ( xkey[ii] == 0x09 ) processTabAP(frame, (XEvent *)event, NULL, 0); // tab character, move epoint to next editable column
	  else // let the character thru...
	    if ( isprint(xkey[ii])) // but dont let the pattern system have unprintables...
	      insert_at_cursor ( frame, xkey );
	}
    }
  else /* process raw key codes */
    {
      switch (keysym)
	{
	case XK_Left: processLeftAP(frame, NULL, NULL, 0 );  break;  // cursor control
	case XK_Right:  processRightAP (frame, NULL, NULL, 0 ); break;  // cursor control
	case XK_Up: processUpAP (frame, NULL, NULL, 0 ); break;  // cursor control
	case XK_Down: processDownAP (frame, NULL, NULL, 0 ); break;  // cursor control
	case XK_F29: case XK_Prior:  // is Page Up
	  previousPageAP (frame, NULL, NULL, from_frame );
 	  break;
	case XK_F35: case XK_Next:   // is Page Down  
 	  nextPageAP (frame, NULL, NULL, from_frame);
	  break;
	case XK_F27: case XK_Home: case XK_Begin: 
	  time_page (from_frame, 2);
	  break;
	case XK_F33: case XK_End:  
	  time_page (from_frame, 3);
	  break;
	case XK_Undo: // this is NOT happening....
	  //fprintf (stderr, "Leave the undo key alone.\n" ); 
	  do_undo (UndoButton, RedoButton );
	  break;
	case XK_Redo: 
	  do_redo ( UndoButton, RedoButton );
	  break;
	  //case XK_F11:  fprintf (stderr, "Leave the keyboard alone.\n" ); break;
	  //case XK_Select: fprintf (stderr, "no action for XK_Select\n" ); break;
	  //case XK_Print: fprintf (stderr, "no action for XK_Print\n" ); break;
	  //case XK_Execute: fprintf (stderr, "no action for XK_Execute\n" ); break;
	  //case XK_Insert: fprintf (stderr, "no action for XK_Insert\n" ); break;
 	  //case XK_Menu: fprintf (stderr, "no action for XK_Menu\n" ); break;
	  //case XK_Find: fprintf (stderr, "no action for XK_Find\n" ); break;
	  //case XK_Cancel: fprintf (stderr, "no action for XK_Cancel\n" ); break;
	  //case XK_Help: fprintf (stderr, "no action for XK_Help\n" ); break;
	  //case XK_Break: fprintf (stderr, "no action for XK_Break\n" ); break;
	default :   // fprintf (stderr, "no action for Keysym %s 0x%X\n", 
	            //    XKeysymToString(keysym), keysym );
	break;
	}
    }
  
  // do nothing if we don't have an entry cell
  
  // Insert the character the text, entering text entry mode if necessary.
} 
  

// This depends on what orientation your key focus is in. If you have a split where
// youre looking at both, its gonna get a little weird, because the two views have
// directly opposite coordinate systems, so your input window will act fine, and the
// other window's select point will be bassackwards.
// In patview the X dimension is pin columns, the Y is counts.
// In capview the X dimension is counts, the Y dimension is pin/bus row ... composites.
// the application code doesnt care, it only know X and Y dimensions.
void pd_controller::simp_cursor_control ( orientation_frame *frame, int x_delta, int y_delta )
{                              // move the cursor in a orientation specific way.
  
  int cnt = 0, charnum = 0, num = 0;
  p_head *nextpin = NULL;
  unfolded_pindef *upn = NULL;
  xselect *epoint = NULL;
  int xx_delta = 0, yy_delta = 0, orient = PDORIENT_PATTERN;

  pd_model *pmod = get_model();
  if ( pmod && frame )
    {
      orient = frame->get_view()->get_orientation(); // Are we patview or capview
      epoint = pmod->get_edit_point();  // get the current edit/select position
      if (epoint)
	{
	  if ( epoint->colnumber() > 0 )  // is anything selected ??? maybe
	    {
	      // do we want to make a distinction here between pin and non-pin cols ?

	      // we are assuming that only one dimension at a time will be 
	      // operated on. i.e. the other dimension will always be 0.

	      if ( orient == PDORIENT_PATTERN ) // patview
		{
		  xx_delta = x_delta;
		  yy_delta = y_delta;
		}
	      else if ( orient == PDORIENT_VECTOR  ) // 121194 
		{
		  xx_delta = x_delta;
		  yy_delta = y_delta;
		}
	      else if ( orient == PDORIENT_CAPTURE ) // capview
		{
		  xx_delta = y_delta;
		  yy_delta = x_delta;
		}

	      // here (in at least patview) we should be sensitive to the screen
	      // top and bottm boundries and invoke a scroll response when
	      // encountered. We'll either have to lookup the pre/post cycle 
	      // time to do this properly and do the scroll properly or do the
	      // equiv of an arrow button scroll.
	      if ( yy_delta != 0 ) // were counting
		{
		  cnt = epoint->start_count(); // get current count
		  cnt += yy_delta; // add the direction to it.
		  if ( cnt < 1 ) cnt = 1; // fix at least one limit... we'll need to check the other too
		  epoint->set_start_count( cnt );  // set new count

		  // see if we crossed visible count limit 7-6-04 VG 
		  time_farm* tfx = pmod->get_seg_timefarm ( frame->myself(), epoint->segment() ); 
		  if ( tfx )
		    {
		      EVD_PatDebugDataSet *eng0 = NULL;
		      EVD_SegInfo *esi = NULL;
		      int64 found = -1;
		      if ( cnt < tfx->get_count(0) ) // underflow, get new start count
			{
			  // get raw start time of this count, in this segment...
			  eng0 = pmod->get_pattern_engine( frame->myself() );
			  if ( eng0)
			    {
			      SharedMemory::lock shmLock; // needed because DVM patterns call GetName
			      esi = eng0->GetSegInfoPtr( epoint->segment() );
			      if ( esi )
				{
				  found = esi->GetCycleTime( cnt );
				  if ( found > -1 )
				    time_scrollto ( 0, found );
				}
			    }
			}
		      else if ( cnt >= tfx->get_count(tfx->get_num()-1 )   // 135236 MEM 1/7/2013 can't see the lasw one!
				&& ( orient == PDORIENT_PATTERN || orient == PDORIENT_CAPTURE) )
			{
			  // how to calc showing the last count entirely on 
			  // the bottom of the screen area?

			  // make cnt+1 be the stop time, then use the area
			  // height * scaling factor to synthesize a start time.
			  eng0 = pmod->get_pattern_engine( frame->myself() );
			  if ( eng0)
			    {
			      SharedMemory::lock shmLock; // needed because DVM patterns call GetName
			      esi = eng0->GetSegInfoPtr( epoint->segment() );
			      if ( esi )
				{
				  found = esi->GetCycleTime( cnt+1 ); // get the next cycle to 
				  if ( found > -1 ) // make it the stop time
				    { // back calc the start time, it is orientation specific...
				      
				      int pix_hi = 0; // need to re-compute the stop time also....
				      if (orient == PDORIENT_PATTERN )
					pix_hi = frame->getWindowHeight() - frame->getHeight(-1);
				      if (orient == PDORIENT_VECTOR  )
					pix_hi = frame->getWindowHeight() - frame->getHeight(-1);
				      else if (orient == PDORIENT_CAPTURE)
					pix_hi = frame->getWindowWidth() - frame->getWidth(-1);
				      
				      pd_view_control *vx = frame->get_view();
				      if (vx)
					time_scrollto ( 0, found - (pix_hi * vx->get_pt()) );
				    }
				}
			    }
			}
		      else if ( orient == PDORIENT_VECTOR )
			{ // number of counts on the screen
			  int scr_counts = ((frame->getWindowHeight() - frame->getHeight(-1)) / VECTOR_PIX_HEIGHT) - 1; 
			  if ( cnt > tfx->get_count(0) + scr_counts ) 
			    {
			      eng0 = pmod->get_pattern_engine( frame->myself() );
			      if ( eng0)
				{
				  SharedMemory::lock shmLock; // needed because DVM patterns call GetName
				  esi = eng0->GetSegInfoPtr( epoint->segment() );
				  if ( esi )
				    {
				      // what will be the 1st vector on screen ??
				      found = esi->GetCycleTime( tfx->get_count(0)+1 ); 
				      if ( found > -1 ) 
					{  
					  pd_view_control *vx = frame->get_view();
					  if (vx)
					    time_scrollto ( 0, found );
					}
				    }
				}
			      
			    }
			}
		    }
		}

	      // if were in pat view, we should be able to operate the subscrollbar
	      // positioning, or for capview, scroll the non-time dimension
	      else if ( xx_delta != 0 ) // were charactering
		{
		  nextpin = NULL;
		  charnum = epoint->start_char(); // where we are
		  if ( epoint->coltype() == EVD_ShowPins ) // vector area 
		    {
		      upn = pmod->get_fpindef ( epoint->colnumber() );
		      if ( upn )
			{
			  num = charnum;
			  if ( xx_delta == -1 ) // go left
			    {
			      num--;
			      while ( num >= 0 ) // find next lowest valid place
				{
				  nextpin = upn->get_phead(num);
				  if (nextpin)
				    {
				      if ( nextpin->get_type() == 'p' )   
					
					{ // found a keepr
					  epoint->set_start_char (num);
					  epoint->set_start_pid ( nextpin->get_pgid() );
					  break;
					}
				      else if ( nextpin->get_type() == 'b' )   
					
					{ // found a keepr
					  epoint->set_start_char (num);
					  epoint->set_start_pid ( nextpin->get_bus_pgid(0) ); // probabaly not right 
					  break;
					}
				    }
				  num--;
				}
			    }
			  else if ( xx_delta == 1 ) // go right
			    {
			      num++;
			      while ( num < upn->get_num() ) // find next lowest valid place
				{
				  nextpin = upn->get_phead(num);
				  if (nextpin)
				    {
				      if ( nextpin->get_type() == 'p' )   
					
					{ // found a keepr
					  epoint->set_start_char (num);
					  epoint->set_start_pid ( nextpin->get_pgid() );
					  break;
					}
				      else if ( nextpin->get_type() == 'b' )   
					
					{ // found a keepr
					  epoint->set_start_char (num);
					  epoint->set_start_pid ( nextpin->get_bus_pgid(0) );
					  break;
					}
				    }
				  num++;
				}
			    }
			}
          // SPR 135236 MEM - update the locked scrollbar
            pd_view_control *vx = frame->get_view();
            if(vx && epoint)
            {
              pin_scrollto ( 0, epoint->colnumber(),
                   epoint->start_char(), 
                   epoint->start_count(),
                   epoint->segment());

//              get_segframe(0)->goto_itime ( 0 ); 
            }
		    }
		  else if (epoint->coltype() == EVD_ShowEvent ) // MSC
		    {
		      num = charnum; // simpler scenerio - goes to 0 without gaps
		      if ( xx_delta == -1 ) // go left
			{
			  num--;
			  if ( num < 0 ) num = 0;
			  epoint->set_start_char (num);
			  epoint->set_start_pid (num );
			}
		      else if ( xx_delta == 1 ) // go right to numoftriggers
			{
			  num++;
			  int tnum = pmod->num_triggerref_names ();
			  if ( num >= tnum ) num = tnum;
			  epoint->set_start_char (num);
			  epoint->set_start_pid (num);
			}
		    }
		  else if (epoint->coltype() == EVD_ShowPinRefs )
		  {
	      num = charnum; // simpler scenerio - goes to 0 without gaps
	      if ( xx_delta == -1 ) // go left
			  {
			    num--;
			    if ( num < 0 ) num = 0;
			    epoint->set_start_char (num);
			    epoint->set_start_pid (num );
			  }
		    else if ( xx_delta == 1 ) // go right to numoftriggers
			  {
  			  num++;
  			  int tnum = pmod->num_dspref_names ();
  			  if ( num >= tnum ) num = tnum;
  			  epoint->set_start_char (num);
  			  epoint->set_start_pid (num);
			  }
		  }
		}
	      // update
	     update_view_rcs ( epoint->colnumber(), epoint->colnumber() ); 
       
	    }
	}
    }
}

// raw write for key & undo
int pd_controller::set_char_raw ( int seg, int count, int pgidnum, char alias_ch )
{
  pd_model *pmod = get_model();
  if (pmod)
    {
      EVD_PatDebugDataSet *epdds = pmod->get_pattern_engine(0); // rev it up
      if (epdds)
	{
	  EVD_SegInfo *esin = epdds->GetSegInfoPtr( seg ); // fetch mr. data
	  if (esin)
	    {
	      SharedMemory::lock shmLock;
	      return esin->UpdatePinData ( count, pgidnum, (int)alias_ch );
	    }
	}
    }
  return -1; // failure, general, expected data structures were not valid, and thats bad.
}

// raw write for key & undo
int pd_controller::set_event_raw ( int seg, int count, int trignum, char alias_ch )
{
  pd_model *pmod = get_model();
  if (pmod)
    {
      EVD_PatDebugDataSet *epdds = pmod->get_pattern_engine(0); // rev it up
      if (epdds)
	{
	  EVD_SegInfo *esin = epdds->GetSegInfoPtr( seg ); // fetch mr. data
	  if (esin)
	    {
 	      //int ndx = 0, numt = 0;
	      time_farm *tfn = pmod->get_seg_timefarm (0, seg);
	      //if (tfn) numt = tfn->get_count(0) - 1;
	      //ndx = (count - 1) - numt;

	      SharedMemory::lock shmLock;
	      int8 *trig_data = esin->GetTrigData (trignum); // validate we can write this trig 
	      if (trig_data)                                 // otherwise bounce it... 
		{
		  //  fprintf ( stderr, "set_event_raw(%d,%d,%d(%d),%d) = %d\n", 0, seg, count, ndx, trignum, trig_data[ndx] );
		  //	  if ( trig_data[ndx] > 0 )
		    {
		      if (alias_ch == ' ' ) // set No Trigger 
			return esin->UpdateTrigInstrData (count, trignum, NULL ); // NULL to clear?
		      if (alias_ch == 'T' || alias_ch == 't' ) // set Trigger
			return esin->UpdateTrigInstrData (count, trignum, "TRIG" );  
		      if (alias_ch == 'R' || alias_ch == 'r' ) // set ReSync
			return esin->UpdateTrigInstrData (count, trignum, "RESYNC");
		    }
		}
	    }
	}
    }
  return -1; // failure, general, expected data structures were not valid, and thats bad.
}
// raw write for key & undo
int pd_controller::set_dsp_raw ( int seg, int count, int dspnum, char alias_ch )
{
  pd_model *pmod = get_model();
  if (pmod)
  {
    EVD_PatDebugDataSet *epdds = pmod->get_pattern_engine(0); // rev it up
    if (epdds)
	  {
  	  EVD_SegInfo *esin = epdds->GetSegInfoPtr( seg ); // fetch mr. data
  	  if (esin)
	    {
 	      //int ndx = 0, numt = 0;
	      time_farm *tfn = pmod->get_seg_timefarm (0, seg);
	      //if (tfn) numt = tfn->get_count(0) - 1;
	      //ndx = (count - 1) - numt;

	      SharedMemory::lock shmLock;
	      int8 *dsp_data = esin->GetPinRefInstrData (dspnum); // validate we can write this trig 
	      if (dsp_data)                                 // otherwise bounce it... 
		    {
    		  //  fprintf ( stderr, "set_dsp_raw(%d,%d,%d(%d),%d) = %d\n", 0, seg, count, ndx, dspnum, dsp_data[ndx] );
    		  //	  if ( dsp_data[ndx] > 0 )
		      {
		        if (alias_ch == ' ' ) // set No dsp 
			        return esin->UpdatePinReferenceInstrData (count, dspnum, NULL ); // NULL to clear?
		        if (alias_ch == 'S' || alias_ch == 's' ) // set Trigger
			        return esin->UpdatePinReferenceInstrData (count, dspnum, "START" );  
		        if (alias_ch == 'I' || alias_ch == 'i' ) // set Init
			        return esin->UpdatePinReferenceInstrData (count, dspnum, "INCR");
            if (alias_ch == 'H' || alias_ch == 'h' ) // set Init
              return esin->UpdatePinReferenceInstrData (count, dspnum, "HOLD");
            if (alias_ch == 'N' || alias_ch == 'n' ) // set Init
              return esin->UpdatePinReferenceInstrData (count, dspnum, "NEXT");
		        if (alias_ch == 'B' || alias_ch == 'b' ) // set Init
			        return esin->UpdatePinReferenceInstrData (count, dspnum, (char *)"BEGIN");
		        if (alias_ch == 'E' || alias_ch == 'e' ) // set Init
			        return esin->UpdatePinReferenceInstrData (count, dspnum, (char *)"END");
		      }
		    }
	    }
	  }
  }
  return -1; // failure, general, expected data structures were not valid, and thats bad.
}

int pd_controller::set_string_raw ( int engine, int seg, int count, EVD_SetupColTypes cltype, const char *string ) // 89294   
{
  int results = -1;
  pd_model *pmod = get_model();
  if (pmod)
    {
      EVD_PatDebugDataSet *pdds = pmod->get_pattern_engine(engine ); 
      if ( pdds )
	{
	  SharedMemory::lock shmLock;
	  EVD_SegInfo *segslice = pdds->GetSegInfoPtr(seg );
	  if ( segslice)
	    {
	      // decode col type, and set data
	      switch (cltype)
		{
		case EVD_ShowLabel :
		  results = segslice->UpdateLabelData ( count, string );
		  break;
		case EVD_ShowWFTRef :
		  results = segslice->UpdateWFRefData (count, string);
		  break;
		case EVD_ShowUInst :
		  results = segslice->UpdateMicroInstrData (count, string);
		  break;
		case EVD_ShowEvent :  // it dont work this way anymo
// 		  {
// 		    // decompose input string and send in data
// 		    int ntrig = segslice->GetNumTriggers(); // how many triggers are in the set 
// 		    int len = 0, nn = 0; 
// 		    int *trig_data = NULL;

// 		    if ( string == NULL || strlen(string) == 0 ) // empty - clear all
// 		      {
// 			for ( nn=0; nn<ntrig; nn++)
// 			  {
// 			    results = segslice->UpdateTrigInstrData (count, nn, NULL ); // NULL to clear?
// 			  }			
// 		      }
// 		    else // string has some content, process it
// 		      {
// 			trig_data = new int [ntrig]; // create holder
// 			memset ( trig_data, 0, ntrig ); // clear it
// 			len = strlen ( string );  // how long
// 			if ( len > ntrig ) len = ntrig; // ignore extra stuff
// 			for ( nn=0; nn<len; nn++) // unpack string
// 			  { 
// 			    //  if ( string[nn] == ' ' ) trig_data[nn] = 0; // not-editable 
// 			    if ( string[nn] == ' ' ) trig_data[nn] = 1; // No Trigger
// 			    if ( string[nn] == 'T' ) trig_data[nn] = 2; // Trigger
// 			    if ( string[nn] == 'I' ) trig_data[nn] = 3; // Init
// 			  }
// 			for ( nn=0; nn<ntrig; nn++) // if the data == 0 ignore it?
// 			  {
// 			    if (trig_data[nn] == 1 ) // No Trigger 
// 			      results = segslice->UpdateTrigInstrData (count, nn, NULL ); // NULL to clear?
// 			    if ( trig_data[nn] == 2 ) // Trigger
// 			      results = segslice->UpdateTrigInstrData (count, nn, "TRIG" );  
// 			    if ( trig_data[nn] == 3 ) // Init
// 			      results = segslice->UpdateTrigInstrData (count, nn, "INIT");
// 			  }			
// 			delete [] trig_data;
// 		      }
// 		  }
		  break;
		case EVD_ShowComment :
		  results = segslice->UpdateCommentData (count, string);
		  break;
		default : break; 
		}
	    }
	}
    }
  return results;
}

void pd_controller::string_at_cursor ( orientation_frame *frame, const char *new_string ) // 89294  
{
  pd_model *pmod = get_model();
  if (pmod)
    {
      xselect *epoint = pmod->get_edit_point();  // get the current position
      if (epoint)
	{
	  int relative_count = 0;
	  int result1 = 0;
	  // get segment time_farm to decode screen relative count.
	  time_farm* tfn = pmod->get_seg_timefarm ( frame->myself(), epoint->segment() ); 
	  if (tfn)
	    {
	      relative_count = epoint->start_count() - tfn->get_count(0);
	    }
	  
	  if ( epoint->colnumber() > 0 && epoint->selecttype() == SEL_RC_DATA ) // not vector data
	    {
	      // get the current sting there...
	      const char *oldstr = pmod->get_col_string ( frame->myself(), 
							  (EVD_SetupColTypes)epoint->coltype(), 
							  epoint->segment(),
							  relative_count );
	      
	      result1 = set_string_raw ( frame->myself(), 
					 epoint->segment(), 
					 epoint->start_count(),
					 (EVD_SetupColTypes)epoint->coltype(),
					 new_string );
	      
	      if (result1 == 0 )
		{
		  // capture undo data here 
		  pdcUndoList.AddOp( new pd_stringOp ( this,
						       oldstr, 
						       new_string,
						       frame->myself(), 
						       (int)epoint->start_count(),
						       epoint->segment(), 
						       epoint->colnumber(),
						       (EVD_SetupColTypes)epoint->coltype() ), False );
		  
		  // 		  fprintf ( stderr, "string_at_cursor (%s) col%d, count%d(%d), old str %s\n",
		  // 			    new_string?new_string:"NULL",
		  // 			    epoint->colnumber(),
		  // 			    epoint->start_count(),
		  // 			    relative_count,
		  // 			    oldstr?oldstr:"NULL" );
		  
		  simp_cursor_control (frame, 1, 0 ); // advance to next character going right
		  return; // and get out.	 
		}
	    }
	}
    }
  XBell(DisplayP, 50); // failed, for one of many possible reasons.
}

void pd_controller::insert_at_cursor ( orientation_frame *frame, const char *alias_str )  // tell it to the pattern system
{
  pd_model *pmod = get_model();
  if (pmod)
    {
      xselect *epoint = pmod->get_edit_point();  // get the current position
      if (epoint)
	{
	  int relative_count = 0;
	  // get segment time_farm to decode screen relative count.
	  time_farm* tfn = pmod->get_seg_timefarm ( frame->myself(), epoint->segment() ); 
	  if (tfn)
	    {
	      relative_count = epoint->start_count() - tfn->get_count(0);
	    }
	  
	  if ( epoint->colnumber() > 0 && epoint->selecttype() == SEL_PIN_DATA )  // is anything selected ??? maybe
	    {
	      char pchar = ' '; // find the character that is where we are typing...
	      const char *vectemp = pmod->get_uc_vector ( frame->myself(),        // mee, 
							    epoint->colnumber(),    // acol,
							    relative_count,// epoint->start_count(), // ll,
							    epoint->start_char());  // cwhere
	      if (vectemp)
		pchar = vectemp[0]; // alias we will be replacing, store in undo record.
	      
	      // note: there is a different API for buses...

	      if ( set_char_raw ( epoint->segment(),    // attempt to send alias back to the workspace.
				  epoint->start_count(), 
				  epoint->start_pid(), 
				  (int)alias_str[0] ) == 0 ) // see if the character is allowed here
		{
		  // capture undo data here 
		  pdcUndoList.AddOp( new pd_charOp ( this,
						     pchar,
						     alias_str[0],
						     pmod->get_segtime(0, epoint->segment(), epoint->start_count() ), 
						     epoint->start_count(),
						     epoint->segment(),
						     epoint->start_pid(),
						     epoint->colnumber() ), False);
//   		  fprintf ( stderr, "AddOp( %X, `%c`, `%c`, %lld, %d, %d, %d, %d )\n",
//   			    this, pchar, alias_str[0],
//   			    pmod->get_segtime(0, epoint->segment(),epoint->start_count() ), 
//   			    epoint->start_count(), epoint->segment(), epoint->start_pid(),
// 			    epoint->colnumber() );

		  simp_cursor_control (frame, 1, 0 ); // advance to next character going right
 		  return; // and get out.
		}
	    }
	  else if ( epoint->colnumber() > 0 && epoint->selecttype() == SEL_EVENT_DATA ) // MSC
	    {
	      char echar = ' '; // find the character that is where we are typing...
	      const char *etemp = pmod->get_uc_event ( frame->myself(),         // mee, 
							    epoint->colnumber(),    // acol,
							    relative_count,         // epoint->start_count(), // ll,
							    epoint->start_char());  // cwhere
	      if (etemp)
		echar = etemp[0]; // alias we will be replacing, store in undo record.
	      
	      // attempt to send trig 'alias' back to the workspace.
	      // see if the character is allowed here
	      if ( set_event_raw ( epoint->segment(),    //seg     
				   epoint->start_count(), // vectornum
				   epoint->start_char(),   // trignum
				  (int)alias_str[0] ) == 0 ) //char    
		{
		  // capture undo data here 
		  pdcUndoList.AddOp( new pd_eventOp ( this,
						     echar,
						     alias_str[0],
						     pmod->get_segtime(0, epoint->segment(), epoint->start_count() ), 
						     epoint->start_count(),
						     epoint->segment(),
						     epoint->start_pid(),
						     epoint->colnumber() ), False);
		  //   		  fprintf ( stderr, "AddOp( %X, `%c`, `%c`, %lld, %d, %d, %d, %d )\n",
		  //   			    this, pchar, alias_str[0],
		  //   			    pmod->get_segtime(0, epoint->segment(),epoint->start_count() ), 
		  //   			    epoint->start_count(), epoint->segment(), epoint->start_pid(),
		  // 			    epoint->colnumber() );
		  
		  simp_cursor_control (frame, 1, 0 ); // advance to next character going right
 		  return; // and get out.
		}
	    }
	  else if ( epoint->colnumber() > 0 && epoint->selecttype() == SEL_DSP_REFS_DATA ) // MSDI
	    {
	      char echar = ' '; // find the character that is where we are typing...
	      const char *etemp = pmod->get_uc_dsp ( frame->myself(),         // mee, 
							    epoint->colnumber(),    // acol,
							    relative_count,         // epoint->start_count(), // ll,
							    epoint->start_char());  // cwhere
	      if (etemp)
		echar = etemp[0]; // alias we will be replacing, store in undo record.
	      
	      // attempt to send trig 'alias' back to the workspace.
	      // see if the character is allowed here
	      if ( set_dsp_raw ( epoint->segment(),    //seg     
				   epoint->start_count(), // vectornum
				   epoint->start_char(),   // trignum
				  (int)alias_str[0] ) == 0 ) //char    
		{
		  // capture undo data here 
		  pdcUndoList.AddOp( new pd_eventOp ( this,
						     echar,
						     alias_str[0],
						     pmod->get_segtime(0, epoint->segment(), epoint->start_count() ), 
						     epoint->start_count(),
						     epoint->segment(),
						     epoint->start_pid(),
						     epoint->colnumber() ), False);
		  //   		  fprintf ( stderr, "AddOp( %X, `%c`, `%c`, %lld, %d, %d, %d, %d )\n",
		  //   			    this, pchar, alias_str[0],
		  //   			    pmod->get_segtime(0, epoint->segment(),epoint->start_count() ), 
		  //   			    epoint->start_count(), epoint->segment(), epoint->start_pid(),
		  // 			    epoint->colnumber() );
		  
		  simp_cursor_control (frame, 1, 0 ); // advance to next character going right
 		  return; // and get out.
		}
	    }
	}
    }
  XBell(DisplayP, 50); // failed, for one of many possible reasons.
}


// Complete the current entry and move the entry cell right one cell, regardless
// of mode.  Accepts "reverse" keyword for binding to shift+tab, which moves the
// entry cell left rather than right. (for patview) In capview, it moves down
// rows, or up rows with "reverse" keyword.
void pd_controller::processTabAP( orientation_frame *ofr, XEvent *, const char *, Cardinal num )
{
  // Move the entry cell right (or left in the "reverse" case)
  // if (hasKey("reverse", args, nArgs)) sw->moveEntryCellLeft();
  //   else sw->moveEntryCellRight();
  xselect *epoint = NULL;
  EVD_SetupDef *usn = NULL;
  const EVD_SetupColumn_t *rd_cols = NULL;
  pd_model *pmod = get_model();
  if (pmod)
    {
      epoint = pmod->get_edit_point();
      usn = pmod->get_user_setup(); // get the user setup object
      if ( usn)
	rd_cols = usn->GetColumns();
    }
  
  if ( ofr )
    {
      pd_view_control *vcx = ofr->get_view(); // get view control
      if (vcx)
	{
	  int orient = vcx->get_orientation (); // get known orientation 
	  if (orient == PDORIENT_PATTERN ) // patview - do the column thing
	    {
	      if ( epoint && rd_cols ) // find out which col epoint is in, and increment it.
		{
		  int orig_col = epoint->colnumber();
		  int coln = epoint->colnumber();
		  int count = epoint->start_count(); 
		  if ( num == 0 ) // increment col
		    {
		      coln++; 
		      while ( (rd_cols[coln].Type == EVD_ShowVector // uneditable columns
			       || rd_cols[coln].Type == EVD_ShowPeriod // incr past them
			       || rd_cols[coln].Type == EVD_ShowCTime // 89294 
			       || rd_cols[coln].Type == EVD_ShowCount 
			       || rd_cols[coln].Type == EVD_ShowPatName
			       || rd_cols[coln].Type == EVD_ShowEVOLine )
			      && coln < ofr->getAppCols() ) // until we reach the end
			{ 
			  coln++; 
			}
		      
		      if (coln >= ofr->getAppCols() ) // > num cols, wrap it.
			{
			  coln = 0;
			  while ( (rd_cols[coln].Type == EVD_ShowVector // uneditable columns
				   || rd_cols[coln].Type == EVD_ShowPeriod // incr past them
				   || rd_cols[coln].Type == EVD_ShowCTime // 89294 
				   || rd_cols[coln].Type == EVD_ShowCount 
				   || rd_cols[coln].Type == EVD_ShowPatName
				   || rd_cols[coln].Type == EVD_ShowEVOLine )
				  && coln < ofr->getAppCols() ) // until we reach the end
			    { 
			      coln++; 
			    }
			  count++; // were open ended here.... that could be considered a bug.
			}
		    }
		  else if (num == 1 ) // decrement col number
		    {
		      coln--;
		      while ( (rd_cols[coln].Type == EVD_ShowVector // uneditable columns
			       || rd_cols[coln].Type == EVD_ShowPeriod // incr past them
			       || rd_cols[coln].Type == EVD_ShowCTime // 89294 
			       || rd_cols[coln].Type == EVD_ShowCount 
			       || rd_cols[coln].Type == EVD_ShowPatName
			       || rd_cols[coln].Type == EVD_ShowEVOLine )
			      && coln > -1 ) // until we reach the end
			{
			  coln--;
			}
		      
		      if ( coln < 0 ) // if < 0, go up 1 row, last col.
			{
			  coln = ofr->getAppCols()-1;
			  while ( (rd_cols[coln].Type == EVD_ShowVector // uneditable columns
				   || rd_cols[coln].Type == EVD_ShowPeriod // incr past them
				   || rd_cols[coln].Type == EVD_ShowCTime // 89294 
				   || rd_cols[coln].Type == EVD_ShowCount 
				   || rd_cols[coln].Type == EVD_ShowPatName
				   || rd_cols[coln].Type == EVD_ShowEVOLine )
				  && coln > -1 ) // until we reach the end
			    {
			      coln--;
			    }

			  if( count == 0 && coln < 0 ) //were at the end
			    {
			      XBell(DisplayP, 50);  
			      return;
			    }
			  
			  if ( coln < 0 )
			    coln = 0;
			  count--;
			  if ( count < 0 ) count = 0;
			}
		    }
		  if ( rd_cols[coln].Type == EVD_ShowPins )
		    epoint->set_fail_ccpp ( coln, count, // count
					    0,0,         // ufpd position, pid ????
					    rd_cols[coln].Seg ); // seg
		  else if ( rd_cols[coln].Type == EVD_ShowEvent )
		    epoint->set_fail_event ( coln, count, // count
					    0,0,         // ufpd position, pid ????
					    rd_cols[coln].Seg ); // seg
      else if ( rd_cols[coln].Type == EVD_ShowPinRefs )
              epoint->set_fail_dsp ( coln, count, // count
                         0,0,         // ufpd position, pid ????
                         rd_cols[coln].Seg ); // seg
		  else
		    epoint->do_select ( coln, rd_cols[coln].Seg, rd_cols[coln].Type, count, 0,0,0 );
		  // scroll if not visible-ish, it can still be wrong on the other dimension...
		  int calcscroll = ofr->is_rc_visible(coln);
		  if ( calcscroll != ofr->getScrollCol() )
		    {
		      vcx->get_frame()->setScrollCol( calcscroll );
		      vcx->get_frame()->update();
		      vcx->get_frame()->update_scrollbars();
		      vcx->get_frame()->draw_list_str( "pdc::ptab" ); 
		    }
		  update_view_rcs ( orig_col, epoint->colnumber() ); //vis splits
		  // and make sure its visible in the focused frame
		}
	    }
	  if (orient == PDORIENT_VECTOR ) // 121194 patview - do the column thing
	    {
	      if ( epoint && rd_cols ) // find out which col epoint is in, and increment it.
		{
		  int orig_col = epoint->colnumber();
		  int coln = epoint->colnumber();
		  int count = epoint->start_count(); 
		  if ( num == 0 ) // increment col
		    {
		      coln++; 
		      while ( (rd_cols[coln].Type == EVD_ShowVector // uneditable columns
			       || rd_cols[coln].Type == EVD_ShowPeriod // incr past them
			       || rd_cols[coln].Type == EVD_ShowCTime // 89294 
			       || rd_cols[coln].Type == EVD_ShowCount 
			       || rd_cols[coln].Type == EVD_ShowPatName
			       || rd_cols[coln].Type == EVD_ShowEVOLine )
			      && coln < ofr->getAppCols() ) // until we reach the end
			{ 
			  coln++; 
			}
		      
		      if (coln >= ofr->getAppCols() ) // > num cols, wrap it.
			{
			  coln = 0;
			  while ( (rd_cols[coln].Type == EVD_ShowVector // uneditable columns
				   || rd_cols[coln].Type == EVD_ShowPeriod // incr past them
				   || rd_cols[coln].Type == EVD_ShowCTime // 89294 
				   || rd_cols[coln].Type == EVD_ShowCount 
				   || rd_cols[coln].Type == EVD_ShowPatName
				   || rd_cols[coln].Type == EVD_ShowEVOLine )
				  && coln < ofr->getAppCols() ) // until we reach the end
			    { 
			      coln++; 
			    }
			  count++; // were open ended here.... that could be considered a bug.
			}
		    }
		  else if (num == 1 ) // decrement col number
		    {
		      coln--;
		      while ( (rd_cols[coln].Type == EVD_ShowVector // uneditable columns
			       || rd_cols[coln].Type == EVD_ShowPeriod // incr past them
			       || rd_cols[coln].Type == EVD_ShowCTime // 89294 
			       || rd_cols[coln].Type == EVD_ShowCount 
			       || rd_cols[coln].Type == EVD_ShowPatName
			       || rd_cols[coln].Type == EVD_ShowEVOLine )
			      && coln > -1 ) // until we reach the end
			{
			  coln--;
			}
		      
		      if ( coln < 0 ) // if < 0, go up 1 row, last col.
			{
			  coln = ofr->getAppCols()-1;
			  while ( (rd_cols[coln].Type == EVD_ShowVector // uneditable columns
				   || rd_cols[coln].Type == EVD_ShowPeriod // incr past them
				   || rd_cols[coln].Type == EVD_ShowCTime // 89294 
				   || rd_cols[coln].Type == EVD_ShowCount 
				   || rd_cols[coln].Type == EVD_ShowPatName
				   || rd_cols[coln].Type == EVD_ShowEVOLine )
				  && coln > -1 ) // until we reach the end
			    {
			      coln--;
			    }

			  if( count == 0 && coln < 0 ) //were at the end
			    {
			      XBell(DisplayP, 50);  
			      return;
			    }
			  
			  if ( coln < 0 )
			    coln = 0;
			  count--;
			  if ( count < 0 ) count = 0;
			}
		    }
		  if ( rd_cols[coln].Type == EVD_ShowPins )
		    epoint->set_fail_ccpp ( coln, count, // count
					    0,0,         // ufpd position, pid ????
					    rd_cols[coln].Seg ); // seg
		  else if ( rd_cols[coln].Type == EVD_ShowEvent )
		    epoint->set_fail_event ( coln, count, // count
					    0,0,         // ufpd position, pid ????
					    rd_cols[coln].Seg ); // seg
      else if ( rd_cols[coln].Type == EVD_ShowPinRefs )
             epoint->set_fail_dsp ( coln, count, // count
                         0,0,         // ufpd position, pid ????
                         rd_cols[coln].Seg ); // seg
		  else
		    epoint->do_select ( coln, rd_cols[coln].Seg, rd_cols[coln].Type, count, 0,0,0 );
		  // scroll if not visible-ish, it can still be wrong on the other dimension...
		  int calcscroll = ofr->is_rc_visible(coln);
		  if ( calcscroll != ofr->getScrollCol() )
		    {
		      vcx->get_frame()->setScrollCol( calcscroll );
		      vcx->get_frame()->update();
		      vcx->get_frame()->update_scrollbars();
		      vcx->get_frame()->draw_list_str( "pdc::ptab" ); 
		    }
		  update_view_rcs ( orig_col, epoint->colnumber() ); //vis splits
		  // and make sure its visible in the focused frame
		}
	    }
	  else if ( orient == PDORIENT_CAPTURE ) // cap view do the row thing?
	    {  
	      if ( epoint && rd_cols )  
		{
		  int orig_col = epoint->colnumber();
		  int coln = epoint->colnumber();
		  int count = epoint->start_count(); 
		  int max_cols = usn->NumColumns(False);
		  if ( num == 0 ) // increment column
		    {
		      coln++; // base incr
		      while ( (rd_cols[coln].Type == EVD_ShowVector // uneditable columns
			       || rd_cols[coln].Type == EVD_ShowPeriod // incr past them
			       || rd_cols[coln].Type == EVD_ShowCTime // 89294
			       || rd_cols[coln].Type == EVD_ShowCount 
			       || rd_cols[coln].Type == EVD_ShowPatName
			       || rd_cols[coln].Type == EVD_ShowEVOLine )
			      && coln < max_cols ) // until we reach the end
			{ 
			  coln++; // move past uneditable rows
			}
		      
		      if (coln >= max_cols ) // > num rows, wrap it.
			{
			  coln = 0;
			  while ( (rd_cols[coln].Type == EVD_ShowVector // uneditable columns
				   || rd_cols[coln].Type == EVD_ShowPeriod // incr past them
				   || rd_cols[coln].Type == EVD_ShowCTime // 89294
				   || rd_cols[coln].Type == EVD_ShowCount 
				   || rd_cols[coln].Type == EVD_ShowPatName
				   || rd_cols[coln].Type == EVD_ShowEVOLine )
				  && coln < max_cols ) // until we reach the end
			    { 
			      coln++; // and make it to a usable row
			    }
			  count++; // were open ended here.... that could be considered a bug.
			}
		    }
		  else //decrement column
		    {
		      coln--; 
		      while ( (rd_cols[coln].Type == EVD_ShowVector // uneditable columns
			       || rd_cols[coln].Type == EVD_ShowPeriod // incr past them
			       || rd_cols[coln].Type == EVD_ShowCTime // 89294
			       || rd_cols[coln].Type == EVD_ShowCount 
			       || rd_cols[coln].Type == EVD_ShowPatName
			       || rd_cols[coln].Type == EVD_ShowEVOLine )
			      && coln > -1 ) // until we reach the end
			{
			  coln--; // move past undeitable rows
			}
		      
		      if ( coln < 0 ) // if < 0, go up 1 row, last col.
			{
			  coln = max_cols-1;
			  while ( (rd_cols[coln].Type == EVD_ShowVector // uneditable columns
				   || rd_cols[coln].Type == EVD_ShowPeriod // incr past them
				   || rd_cols[coln].Type == EVD_ShowCTime // 89294
				   || rd_cols[coln].Type == EVD_ShowCount 
				   || rd_cols[coln].Type == EVD_ShowPatName
				   || rd_cols[coln].Type == EVD_ShowEVOLine )
				  && coln > -1 ) // until we reach the end
			    {
			      coln--;
			    }

			  if( count < 0 && coln < 0 ) //were at the end
			    {
			      XBell(DisplayP, 50);  
			      return;
			    }
			  
			  if ( coln < 0 )
			    coln = 0;
			  count--;
			}
		    }

		  if ( rd_cols[coln].Type == EVD_ShowPins )
		    epoint->set_fail_ccpp ( coln, count, // count
					    0,0,         // ufpd position, pid ????
					    rd_cols[coln].Seg ); // seg
		  else if ( rd_cols[coln].Type == EVD_ShowEvent )
		    epoint->set_fail_event ( coln, count, // count
					     0,0,         // ufpd position, pid ????
					     rd_cols[coln].Seg ); // seg
      else if ( rd_cols[coln].Type == EVD_ShowPinRefs )
              epoint->set_fail_dsp ( coln, count, // count
                           0,0,         // ufpd position, pid ????
                           rd_cols[coln].Seg ); // seg
       else
		    epoint->do_select ( coln, rd_cols[coln].Seg, rd_cols[coln].Type, count, 0,0,0 );
		  // scroll if not visible-ish, it can still be wrong on the other dimension...
		  int calcscroll = ofr->is_rc_visible(coln);
		  if ( calcscroll != ofr->getScrollRow() )
		    {
		      //fprintf ( stderr, "tab orig row %d, isnt visible, scroll for %d\n", orig_col, coln );
		      vcx->get_frame()->setScrollRow(calcscroll);
		      vcx->get_frame()->update();
		      vcx->get_frame()->update_scrollbars();
		      vcx->get_frame()->draw_list_str( "pdc::ctab" ); 
		    }
		  update_view_rcs ( orig_col, epoint->colnumber() ); //vis splits
		}	      
	    }
	}
    } 
}

// In cell selection mode, move the entry cell left one 
// cell. In text mode, move the text cursor left one character.  
void pd_controller::processLeftAP(orientation_frame *ofr, XEvent *, const char *, Cardinal )
{
   simp_cursor_control ( ofr, -1, 0 );
}

// In cell selection mode, move the entry cell right one
// cell. In text mode, move the text cursor right one character.
void pd_controller::processRightAP(orientation_frame *ofr, XEvent *, const char *, Cardinal ) 
{
   simp_cursor_control ( ofr, 1, 0 );
}  

// Move the entry cell up one cell
void pd_controller::processUpAP(orientation_frame *ofr, XEvent *, const char *, Cardinal )
{
   simp_cursor_control ( ofr, 0, -1 );
}

// Move the entry cell down one cell
void pd_controller::processDownAP(orientation_frame *ofr, XEvent *, const char *, Cardinal  )
{
  simp_cursor_control ( ofr, 0, 1 );
}

// Scroll down until bottom display line becomes top
void pd_controller::nextPageAP(orientation_frame *, XEvent *, const char *, Cardinal num )
{
   time_page ( num, 0);
}

// Scroll up until top display line becomes bottom line
void pd_controller::previousPageAP(orientation_frame *, XEvent *, const char *, Cardinal num )  
{
  time_page ( num, 1 );
}  


// fail traversal, returns cumulative fails for all views. 89294 7-21-04 VG
int pd_controller::seek_view_fails ( int next_prev, int pgid_cycle )
{
  int local_results = 0, all_results = -2;
  int nn = 0;
  int dim1 = 0, dim2 = 0, seg = 0;
  int64 t1 = 0, t2 = 0, tn = 0;
  xselect *epoint = NULL;
  pd_model *pmod = get_model();
  if ( pmod)
    {
      EVO_PatternDebug *pdo = pmod->get_patterndebug();
      if ( pdo )
	{
	  EVD_FailData *fd1 = pdo->GetFailData();  // should be const, mark screwed up...
	  if ( fd1 )
	    {
	      if ( next_prev == 0 && pgid_cycle == 0 ) // next pin
		if ( !fd1->NextFailPin() )
		  {
		    all_results = -1; // end of list
		    return all_results;
 		  }
	      if ( next_prev == 1 && pgid_cycle == 0 ) // prev pin
		if ( !fd1->PreviousFailPin() )
		  {
		    all_results = -1; // beginning of list
		    return all_results;
		  }
	      
	      if ( next_prev == 0 && pgid_cycle == 1 ) // next cycle
		if ( !fd1->NextFailCount() )
		  {
		    all_results = -1; // end of cycles
		    return all_results;
		  }
	      if ( next_prev == 1 && pgid_cycle == 1 ) // prev cycle
		if ( !fd1->PreviousFailCount() )
		  {
		    all_results = -1; // beginning of cycles
		    return all_results;
		  }

 //fprintf ( stderr,"seek_view_fails() pgid %d, cycle %lld\n", fd1->GetPin(), fd1->GetCycle() ); 
	      
	      local_results = pmod->select_pgid ( fd1->GetPin(), fd1->GetCycle() ); // first select the fail
	      if ( local_results != -1 )
		return local_results; // couldnt find pgid to select - dont continue

	      for ( nn=0; nn<MAX_SHEET; nn++) // then tell ALL the splits to go there
		if ( vcontrols[nn] != NULL ) 
		  if ( vcontrols[nn]->get_frame() != NULL ) 
		    {
		      local_results = vcontrols[nn]->
			get_frame()->find_pgid ( fd1->GetPin(), &dim1, &dim2, &seg, True, fd1->GetCycle() );
		      if ( local_results == -1 ) // its ok to proceed
			{			  
			  if ( vcontrols[nn]->get_frame()->get_view()->get_orientation() == PDORIENT_PATTERN )
			    { // subscroll vector area
			       make_pgid_visible_in_setup ( dim1, dim2, seg );
			       if ( seg == 0 )
				 dim1 = vcontrols[nn]->get_frame()->get_scroll_rc();  // smart? for now well
			       else // do something only kind of bright...
				 dim1 = (dim1 - 1) < 0 ? 0 : (dim1 - 1);
			       if (vcontrols[nn]->get_frame()->get_scroll_rc() != dim1 ) // dont over scroll it 
				 vcontrols[nn]->get_frame()->scroll_rc ( dim1 );
			    }
			  else if ( vcontrols[nn]->get_frame()->get_view()->get_orientation() == PDORIENT_VECTOR )
			    { // subscroll vector area
			       make_pgid_visible_in_setup ( dim1, dim2, seg );
			       if ( seg == 0 )
				 dim1 = vcontrols[nn]->get_frame()->get_scroll_rc();  // smart? for now well
			       else // do something only kind of bright...
				 dim1 = (dim1 - 1) < 0 ? 0 : (dim1 - 1);
			       if (vcontrols[nn]->get_frame()->get_scroll_rc() != dim1 ) // dont over scroll it 
				 vcontrols[nn]->get_frame()->scroll_rc ( dim1 );
			    }

			  ///@BUG does this not have handling for PDORIENT_CAPTURE ???

			  else if (vcontrols[nn]->get_frame()->get_scroll_rc() != dim1 ) // dont over scroll it 
			    vcontrols[nn]->get_frame()->scroll_rc ( dim1 );

			  // install kinder, gentler time scroll here...
			  // if the target time is already on the screen,
			  // suspend the scrolling, works for now...
			  get_frame_times (nn, &t1, &t2 );
			  tn = t1;
			  if ( fd1->GetCycle() < t1 ) // not visible up 
			    {
			      tn = fd1->GetCycle() - (t2-t1)/3; 
			      if ( tn < 0 ) tn = 0;
			    } 
			  else if ( fd1->GetCycle() > t2 )  // not visible down
			    {
			      tn = fd1->GetCycle() - (t2-t1)/3;
			      // other limit - do we care?
			    }

			  vcontrols[nn]->get_frame()->goto_itime ( tn ); // fd1->GetCycle() );
			  vcontrols[nn]->get_frame()->update_scrollbars(); // fix the sbs too
			}
		      else all_results = local_results; // report back failure to find pgid
		    }
	      
	    }
	}
    }
  return all_results;
}
