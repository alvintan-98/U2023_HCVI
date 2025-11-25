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
// 12-8-03 VG

#ifndef TOOL_GLOBALS_HXX
#include <tool_globals.hxx>
#include "4gl_tools/pattern_debug_motif/pd_view.hxx"
#endif

#ifndef PD_VIEW_HXX
#endif

#include <sys/types.h>
#include <time.h>
#include <DoubleClick.hxx>
Time delta_click1 = 200;


#define FILLED_RECTS 1

extern Gcm *gcm;
const char* icolnames ( EVD_SetupColTypes );
void show_activity( int statex );
// 117844 service to provide strings
const char *color_to_dspreg ( int );
int get_contrasting_fg ( int gcm_color_index ); // compute contrasting colors 131029


//   ####     ##    #####    #####  #    #  #####   ######   ####           #####
//  #    #   #  #   #    #     #    #    #  #    #  #       #    #          #    #
//  #       #    #  #    #     #    #    #  #    #  #####   #    #          #####
//  #       ######  #####      #    #    #  #####   #       #    #          #    #
//  #    #  #    #  #          #    #    #  #   #   #       #    #          #    #
//   ####   #    #  #          #     ####   #    #  ######   ####  #######  #####
/// This is used for capture orientation header information


captureo_bgo::captureo_bgo( COORD *system, Gcm *GCm, orientation_frame *framex )
  : bgo_capture ( system, GCm ),
    object_row_index (0),  // back pointer to object
    bgo_text(NULL),        // generic text
    graphics (NULL),      // generic lines, rects
    parent_frame(framex)   // need an IQ path...
{
  setType ( BGO_FRAME_TYPE + 777 );
  setFont ( GCM_FONT_1 );
}

captureo_bgo::~captureo_bgo()
{
  parent_frame = NULL;
  delete graphics;
  delete bgo_text;
  graphics = NULL;
  bgo_text = NULL;
}

void captureo_bgo::display  ( int x_entry, int y_entry )   // display actual object
{
  if ( identity[BGO_SAFE] == False ) return;  // turn off bgo
  Rect[0].x = x_entry;
  Rect[0].y = y_entry;
  Rect[0].width = Cso->sX(identity[BGO_EX]) + 1;
  Rect[0].height = Cso->sY(identity[BGO_EY]) + 1;       // calculate extents at this scale

  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_3), 0, 0, Rect, 1, Unsorted );
  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), 0, 0, Rect, 1, Unsorted );
  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_5), 0, 0, Rect, 1, Unsorted );
  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6), 0, 0, Rect, 1, Unsorted );

  if ( identity[BGO_SELECT_DISABLE] > 0 )
    {
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color(identity[BGO_SELECT_DISABLE]  ) );
      XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4), Rect, 1 );
    }
  else // clear the cell-ish
    {
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color( G_WBG ) );
      XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4), Rect, 1 );
    }

   XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_3), Gcmo->get_color(G_BORDER ) );
   XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_3),
      Rect[0].x, Rect[0].y+Rect[0].height-2, Rect[0].x+Rect[0].width-2, Rect[0].y+Rect[0].height-2 );// bottom side
   XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_3),
      Rect[0].x+Rect[0].width-2, Rect[0].y,   Rect[0].x+Rect[0].width-2, Rect[0].y+Rect[0].height-2 );// Right side

   int num_streams = 0, stream_x = 0, events_x = 0;
   GC *gcv = NULL;
   if ( graphics )
   {
      XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_3), 0, 0, Rect, 1, Unsorted );
      XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), 0, 0, Rect, 1, Unsorted );
      XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6), 0, 0, Rect, 1, Unsorted );
      num_streams = graphics->get_array_length();
//      fprintf ( stderr, "capture_bgo::display() graphics = 0x%X, num_streams %d\n", graphics, num_streams );
      for ( stream_x = 0; stream_x < num_streams; stream_x++ )
      {
         events_x = graphics->n_rects( stream_x );
         if ( events_x > 0  )
         {
            XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color( graphics->n_color( stream_x ) ) );
#ifdef FILLED_RECTS
            XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4),
                              graphics->i_rects( stream_x ), events_x );
#else // do it the DVO way...
            XDrawRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4),
                              graphics->i_rects( stream_x ), events_x );
#endif
         }
      }
      for ( stream_x = 0; stream_x < num_streams; stream_x++ )
      {
         events_x = graphics->n_lines( stream_x );
         if ( events_x > 0  )
         {
            if ( graphics->n_dash ( stream_x ) ) gcv = Gcmo->get_GC(GCM_6);
              else gcv = Gcmo->get_GC(GCM_4);
            XSetForeground ( Gcmo->get_display(), (GC)gcv, Gcmo->get_color( graphics->n_color( stream_x ) ) );
            XDrawSegments ( Gcmo->get_display(), Cso->swid, (GC)gcv,
               graphics->i_lines( stream_x ), events_x );
         }
      }
   }
   if ( bgo_text )
   {
      const char *str = NULL;
      Gcmo->change_font_in_gc ( identity[BGO_FONT], GCM_4 );   // change font in GC3
      num_streams = bgo_text->get_array_length();
      for ( stream_x = 0; stream_x < num_streams; stream_x++ )
      {
         str = bgo_text->get_string( stream_x );
         if ( str )
         {
            XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color( bgo_text->get_color(stream_x) ) );

            // these lines should clip the text in the header of the waveform area 6-9-94 VG
            Rect[0].x =  bgo_text->get_x(stream_x);
            Rect[0].width = bgo_text->get_clip(stream_x)+1;
            /* if ( Rect[0].width < 0 ) Rect[0].width = 1;
            Rect[0].width = 20; */
            XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), 0, 0, Rect, 1, Unsorted );

            XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4),
               bgo_text->get_x(stream_x), bgo_text->get_y(stream_x), str, strlen ( str ) );

            TR_DEBUG5 ( LWF_TOOL, BIT_18, 0, "string %d of %d = %s at %d, %d", stream_x, num_streams, str,
               bgo_text->get_x(stream_x), bgo_text->get_y(stream_x) );
         }
      }
   }
}

void captureo_bgo::resetSafe()
{
   identity[BGO_FG] = 12;
   identity[BGO_BG] = 11;
   identity[BGO_SAFE] = False;       // make bgo undisplayable
   identity[BGO_SELECT_DISABLE] = 0; // not disabled
   identity[BGO_SELECT] = 0;         // unselected
   labelString ( NULL );             // fast dump of string
   if ( bgo_text ) { delete bgo_text; bgo_text = NULL; }
   if ( graphics ) { delete graphics; graphics = NULL; }
   bgo_text = new char_pointer_xyc();
   graphics = new bulk_lines();
}

void captureo_bgo::resetLite()//AA.
{
   //identity[BGO_FG] = 12;
   //identity[BGO_BG] = 11;
   //identity[BGO_SAFE] = False;       // make bgo undisplayable
   //identity[BGO_SELECT_DISABLE] = 0; // not disabled
   //identity[BGO_SELECT] = 0;         // unselected
   //labelString ( NULL );             // fast dump of string
   if ( bgo_text ) { delete bgo_text; bgo_text = NULL; }
   if ( graphics ) { delete graphics; graphics = NULL; }
   bgo_text = new char_pointer_xyc();
   graphics = new bulk_lines();
}


void captureo_bgo::add_text ( const char* text, int abs_x, int abs_y, int abs_color, int clip_duration )
{
   if ( bgo_text )
     bgo_text->insert_string ( -1, text, abs_x+xPos(), abs_y+yPos(), abs_color, clip_duration );
}


void captureo_bgo::add_line ( int color, int dash, int x1, int y1, int x2, int y2 )
{
   if ( graphics )
     graphics->set_line ( color, dash, x1+xPos(), y1+yPos(), x2+xPos(), y2+yPos() );
}

void captureo_bgo::add_frect( int color, int dash, int x1, int y1, int x2, int y2 )
{
   if ( graphics )
     graphics->set_frect ( color, dash, x1+xPos(), y1+yPos(), x2+xPos(), y2+yPos() );
}

orientation_frame *captureo_bgo::get_parent()
{
  return parent_frame;
}

void captureo_bgo::start_selection ( int butx, int buty, int butst )
{
  //cout << "captureo_bgo::start_selection"<<endl;

  char sel_report[2048], colcon [4096];
  sel_report[0] = 0x0;
  int raw_x_pixel = butx - xPos(); // minus start of bgo
  int raw_y_pixel = buty - yPos(); // minus row -1 height
  int raw_state = butst;  // modifier state at click time
  crow_item *crx = NULL;

  capture_frame *ofx = (capture_frame*)get_parent(); // get parent frame to look up stuff
  if (ofx)
    {
      crow_array *icrow = ofx->get_crows(); // get the array
      if ( icrow )
	{
	  crx = get_parent_crow(); // icrow->get_crow( getAppRow() );
	  if ( crx )
	    {
	      pd_model *pmod = ofx->get_model(); // get model for conversion data, select log
	      if ( pmod )
		{
		  xselect *epoint = pmod->get_edit_point();  // get alias editing going
		  if (epoint)
		    {
		      int old_col = epoint->colnumber(); // find out what column were gonna need to redraw...
		      time_farm *tfn = pmod->get_seg_timefarm (ofx->myself(), crx->get_seg() );
		      if (tfn )
			{
			  int iindex = tfn->in_subcell (raw_x_pixel); // convert pixel to time.
			  int count = tfn->get_count (iindex); // convert time to vector number
			  if ( crx->get_colt() == EVD_ShowVector // uneditable columns
			       || crx->get_colt() == EVD_ShowPeriod
			       || crx->get_colt() == EVD_ShowCTime // 89294
			       || crx->get_colt() == EVD_ShowCount
			       || crx->get_colt() == EVD_ShowPatName
			       || crx->get_colt() == EVD_ShowEVOLine )
			    pmod->reset_edit_point(); // just clear it
			  else
			    epoint->do_select ( crx->get_coli(),  // main col number
						crx->get_seg(),   // seg
						crx->get_colt(),  // col type
						count,            // count
						-1,     // position (unused)
						-1,     // stop count (unused)
						-1 );   // stop position (unused)

			  EVD_PatDebugDataSet *eng0 = pmod->get_pattern_engine(ofx->myself());
			  if ( eng0 ) // get an eng, this info is common to all
			    {
			      colcon[0] = '\0';
			      // get the column's string if any, else just say what col it is.
			      sprintf ( colcon, "%s[%s]", EV_NS(icolnames(crx->get_colt())),
					EV_NS(pmod->get_col_string ( ofx->myself(),
								     crx->get_colt(),
								     crx->get_seg(),
								     iindex)));

			      snprintf (sel_report, sizeof(sel_report), "Count[%d] %s%s%s",
				       count,
				       colcon,
				       eng0->GetNumSlice() > 1 ? " Segment " : "",
				       eng0->GetNumSlice() > 1
				       ? (eng0->GetDomainName(crx->get_seg())?eng0->GetDomainName(crx->get_seg() ):"")
				       : "" );
			    }
			  else
			    snprintf (sel_report, sizeof(sel_report), "Count[%d] Column[%s]",
				     count, EV_NS(icolnames(crx->get_colt())));
			}
		      UpdateStatus (sel_report);
		      pd_controller *ctx = ofx->get_controller();
		      if (ctx)
			ctx->update_view_rcs(old_col, crx->get_coli());
		      setSelect(1);   // try to set this BGO to selected
		      show();         // and process the real selected BGO
		    }
		}
	    }
	}
    }
}


 //   ####     ##    #####    #####  #    #  #####   ######    ##            #####
 //  #    #   #  #   #    #     #    #    #  #    #  #        #  #           #    #
 //  #       #    #  #    #     #    #    #  #    #  #####   #    #          #####
 //  #       ######  #####      #    #    #  #####   #       ######          #    #
 //  #    #  #    #  #          #    #    #  #   #   #       #    #          #    #
 //   ####   #    #  #          #     ####   #    #  ######  #    # #######  #####
 /// This is used for capture orientation alias & waveform information

 capturea_bgo::capturea_bgo( COORD *system, Gcm *GCm, orientation_frame *framex )
   : bgo_capture ( system, GCm ),
     object_row_index (0),  // back pointer to object
     bgo_text(NULL),        // generic text
     graphics (NULL),      // generic lines, rects
     parent_frame(framex)   // need an IQ path...
 {
   setType ( BGO_FRAME_TYPE + 778 );
   setFont ( GCM_FONT_1 );
 }

 capturea_bgo::~capturea_bgo()
 {
   parent_frame = NULL;
   delete graphics;
   delete bgo_text;
   graphics= NULL;
   bgo_text= NULL;
 }

 void capturea_bgo::display ( int x_entry, int y_entry )
 {
   if ( identity[BGO_SAFE] == False ) return;  // turn off bgo
   Rect[0].x = x_entry;
   Rect[0].y = y_entry;
   Rect[0].width = Cso->sX(identity[BGO_EX]) + 1;
   Rect[0].height = Cso->sY(identity[BGO_EY]) + 1;       // calculate extents at this scale

   XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_3), 0, 0, Rect, 1, Unsorted );
   XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), 0, 0, Rect, 1, Unsorted );
   XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_5), 0, 0, Rect, 1, Unsorted );
   XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6), 0, 0, Rect, 1, Unsorted );

   if ( identity[BGO_SELECT_DISABLE] > 0 )
     {
       XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color(identity[BGO_SELECT_DISABLE]  ) );
       XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4), Rect, 1 );
     }
   else // clear the cell-ish
     {
       XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color( G_WBG ) );
       XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4), Rect, 1 );
     }

    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_3), Gcmo->get_color(G_BORDER) );
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_3),
       Rect[0].x, Rect[0].y+Rect[0].height-2, Rect[0].x+Rect[0].width-2, Rect[0].y+Rect[0].height-2 );// bottom side
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_3),
       Rect[0].x+Rect[0].width-2, Rect[0].y,   Rect[0].x+Rect[0].width-2, Rect[0].y+Rect[0].height-2 );// Right side

    int num_streams = 0, stream_x = 0, events_x = 0;
    GC *gcv = NULL;
    if ( graphics )
    {
       XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_3), 0, 0, Rect, 1, Unsorted );
       XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), 0, 0, Rect, 1, Unsorted );
       XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6), 0, 0, Rect, 1, Unsorted );
       num_streams = graphics->get_array_length();
 //      fprintf ( stderr, "capture_bgo::display() graphics = 0x%X, num_streams %d\n", graphics, num_streams );
       for ( stream_x = 0; stream_x < num_streams; stream_x++ )
       {
          events_x = graphics->n_rects( stream_x );
          if ( events_x > 0  )
          {
             XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color( graphics->n_color( stream_x ) ) );
 #ifdef FILLED_RECTS
             XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4),
                               graphics->i_rects( stream_x ), events_x );
 #else // do it the DVO way...
             XDrawRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4),
                               graphics->i_rects( stream_x ), events_x );
 #endif
          }
       }
       for ( stream_x = 0; stream_x < num_streams; stream_x++ )
       {
          events_x = graphics->n_lines( stream_x );
          if ( events_x > 0  )
          {
             if ( graphics->n_dash ( stream_x ) ) gcv = Gcmo->get_GC(GCM_6);
               else gcv = Gcmo->get_GC(GCM_4);
             XSetForeground ( Gcmo->get_display(), (GC)gcv, Gcmo->get_color( graphics->n_color( stream_x ) ) );
             XDrawSegments ( Gcmo->get_display(), Cso->swid, (GC)gcv,
                graphics->i_lines( stream_x ), events_x );
          }
       }
    }
    if ( bgo_text )
    {
       const char *str = NULL;
       Gcmo->change_font_in_gc ( identity[BGO_FONT], GCM_4 );   // change font in GC3
       num_streams = bgo_text->get_array_length();
       for ( stream_x = 0; stream_x < num_streams; stream_x++ )
       {
          str = bgo_text->get_string( stream_x );
          if ( str )
          {
             XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color( bgo_text->get_color(stream_x) ) );

             // these lines should clip the text in the header of the waveform area 6-9-94 VG
             Rect[0].x =  bgo_text->get_x(stream_x);
             Rect[0].width = bgo_text->get_clip(stream_x)+1;
             /* if ( Rect[0].width < 0 ) Rect[0].width = 1;
             Rect[0].width = 20; */
             XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), 0, 0, Rect, 1, Unsorted );

             XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4),
                bgo_text->get_x(stream_x), bgo_text->get_y(stream_x), str, strlen ( str ) );

             TR_DEBUG5 ( LWF_TOOL, BIT_18, 0, "string %d of %d = %s at %d, %d", stream_x, num_streams, str,
                bgo_text->get_x(stream_x), bgo_text->get_y(stream_x) );
          }
       }
    }
 }

 void capturea_bgo::resetSafe()
 {
    identity[BGO_FG] = 12;
    identity[BGO_BG] = 11;
    identity[BGO_SAFE] = False;       // make bgo undisplayable
    identity[BGO_SELECT_DISABLE] = 0; // not disabled
    identity[BGO_SELECT] = 0;         // unselected
    labelString ( NULL );             // fast dump of string
    if ( bgo_text ) { delete bgo_text; bgo_text = NULL; }
    if ( graphics ) { delete graphics; graphics = NULL; }
    bgo_text = new char_pointer_xyc();
    graphics = new bulk_lines();
 }


 orientation_frame *capturea_bgo::get_parent()
 {
   return parent_frame;
 }

 void capturea_bgo::start_selection ( int butx, int buty, int butst )
{
  //cout << "capturea_bgo::start_selection"<<endl;

  char sel_report[2048];
  int raw_x_pixel = butx - xPos(); // minus start of bgo
  int raw_y_pixel = buty - yPos(); // minus row -1 height
  int raw_state = butst;  // modifier state at click time
  crow_item *crx = NULL;
  capture_frame *ofx = (capture_frame*)get_parent(); // get parent frame to look up stuff
  if (ofx)
  {
    crow_array *icrow = ofx->get_crows(); // get the array of rows/crows
    if ( icrow )
 	  {
   	  crx = get_parent_crow(); // icrow->get_crow( getAppRow() ); // crow == row
   	  if ( crx )
   	  {
        pd_model *pmod = ofx->get_model(); // get model for conversion data, select log
        if ( pmod )
   		  {
   		    xselect *epoint = pmod->get_edit_point();  // get alias editing going
   		    if (epoint)
   		    {
   		      // find out what column were gonna need to redraw...
   		      int old_col = epoint->colnumber();
   		      time_farm *tfn = pmod->get_seg_timefarm (ofx->myself(), crx->get_seg() );
   		      if (tfn )
   			    {
       			  int iindex = tfn->in_subcell (raw_x_pixel); // convert pixel to time.
       			  int count = tfn->get_count (iindex);  // convert time to vector number
      			  if ( crx->get_colt() == EVD_ShowPins )
    			    {
    			      epoint->set_fail_ccpp ( crx->get_coli(),  // col index
    						      count,            // count
    						      crx->get_ucol(),  // ufpd col
    						      crx->get_pin(0),  // pgid, at least the 1st pin if a bus
    						      crx->get_seg() ); // segment
    			      ///epoint->DebugDump();
        				EVD_PatDebugDataSet *eng0 = pmod->get_pattern_engine(0); // get an eng, this info is common to all
        				if ( eng0 )
    				    {
    				      int bgc = pmod->get_uc_bcolor( 0, crx->get_coli(), iindex, crx->get_ucol() );

      				    sprintf (sel_report, "Count[%d] Pin[%s]%s%s %s",
      					     count, pmod->pinname(crx->get_pin(0)),
      					     eng0->GetNumSlice() > 1 ? " Segment " : "",
      					     eng0->GetNumSlice() > 1
      					     ? (eng0->GetDomainName(crx->get_seg())?eng0->GetDomainName(crx->get_seg()):"")
      					     : "",
      					     color_to_dspreg(bgc) );
    				    }
    				    else
    				      sprintf (sel_report, "Count[%d] Pin[%s]",
    					      count, pmod->pinname(crx->get_pin(0)) );
    				    UpdateStatus( sel_report );
    			    }
    			    else if ( crx->get_colt() == EVD_ShowEvent )
    			    {
    			      epoint->set_fail_event ( crx->get_coli(),  // col index
    						       count,            // count
    						       crx->get_ucol(),  // ufpd col
    						       -1,  // pgid, at least the 1st pin if a bus
    						       crx->get_seg() ); // segment
    			      EVD_PatDebugDataSet *eng0 = pmod->get_pattern_engine(0); // get an eng, this info is common to all
    			      if ( eng0 )
    				    {
    				      sprintf (sel_report, "Count[%d] Trigger[%s] ",
    					      count, pmod->get_triggerref_name(crx->get_ucol() ) );
    				    }
    			      else
    				      sprintf (sel_report, "Count[%d] Trigger[%s]",
    					      count, pmod->get_triggerref_name (crx->get_ucol() ) );
    			      UpdateStatus( sel_report );
    			    }
              else if ( crx->get_colt() == EVD_ShowPinRefs )
    			    {
    			      epoint->set_fail_dsp ( crx->get_coli(),  // col index
    						       count,            // count
    						       crx->get_ucol(),  // ufpd col
    						       -1,  // pgid, at least the 1st pin if a bus
    						       crx->get_seg() ); // segment

                sprintf (sel_report, "Count[%d] PinRef[%s]",
                    count, pmod->get_dspref_name (crx->get_ucol() ) );
                UpdateStatus( sel_report );
    			    }
   			    }
   		      pd_controller *ctx = ofx->get_controller(); // and update all the segframes
     		    if (ctx)
     			    ctx->update_view_rcs(old_col, crx->get_coli());
    		    setSelect(1);   // try to set this BGO to selected
    		    show();         // and process the real selected BGO
   		    }
   		  }
 	    }
 	  }
  }
 }


//  #####    ####   #    #  #    #  ######    ##    #####   ######  #####
//  #    #  #    #  #    #  #    #  #        #  #   #    #  #       #    #
//  #    #  #    #  #    #  ######  #####   #    #  #    #  #####   #    #
//  #####   #    #  # ## #  #    #  #       ######  #    #  #       #####
//  #   #   #    #  ##  ##  #    #  #       #    #  #    #  #       #   #
//  #    #   ####   #    #  #    #  ######  #    #  #####   ######  #    # #######
/// This is used for pattern orientation alias collection

rowheader_bgo::rowheader_bgo( COORD *system, Gcm *GCm, orientation_frame *framex )
  : bgo_capture ( system, GCm ),
    object_row_index (-1),  // back pointer to object
    num_pins (-1),      // number of pins/header elements being handled
    row_vsid (-1),      // for coloring per segment
    strings(NULL),      // array of row strings
    string_defs (0),  // what strings to display
    fail_flag(0),     // did any fail ?
    parent_frame(framex)  // need an IQ path...
{
  setType ( BGO_FRAME_TYPE + 780 );
  setFont ( GCM_FONT_1 );
}

rowheader_bgo::~rowheader_bgo()
{
  parent_frame = NULL;
  delete strings;
  strings = NULL;
}

void rowheader_bgo::display ( int x_entry, int y_entry )
{
  //  bgo_frame::display ( x_entry, y_entry );

  if ( identity[BGO_SAFE] == False ) return;  // turn off bgo
  Rect[0].x = x_entry;
  Rect[0].y = y_entry;
  Rect[0].width = Cso->sX(identity[BGO_EX]) + 1;
  Rect[0].height = Cso->sY(identity[BGO_EY]) + 1;       // calculate extents at this scale

  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), 0, 0, Rect, 1, Unsorted );
  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_5), 0, 0, Rect, 1, Unsorted );
  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6), 0, 0, Rect, 1, Unsorted );

  if ( identity[BGO_SELECT_DISABLE] > 0 )
    {
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color( identity[BGO_SELECT_DISABLE]  ) );
      XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4), Rect, 1 );
    }
  else if ( identity[BGO_SELECT] > 0 && fail_flag != 0 )  // failing AND selected
    {
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color( 25 ) );
      XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4), Rect, 1 );
    }
  else if ( fail_flag != 0 )  // just failing
    {
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color( G_FAIL ) );
      XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4), Rect, 1 );
    }
  else if ( identity[BGO_SELECT] > 0 ) // && get_num() == 1 ) //  normal display object if singular
    {
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color(G_CSELECT) );
      XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4), Rect, 1 );
    }
  else // clear the cell-ish
    {
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color( G_SSHEAD  ) );
      XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4), Rect, 1 );
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6),  Gcmo->get_color( G_SSHEAD  ) );
      XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_6), Rect, 1 );
    }

  // draw cell-ish borders
  XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), Gcmo->get_color(G_BORDER) );
  XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4),
              Rect[0].x, Rect[0].y+Rect[0].height-2,
              Rect[0].x+Rect[0].width-2, Rect[0].y+Rect[0].height-2 );// bottom side
  XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(GCM_4),
              Rect[0].x+Rect[0].width-2, Rect[0].y,
              Rect[0].x+Rect[0].width-2, Rect[0].y+Rect[0].height-2 );// Right side

  if (Rect[0].width < 8) return; // too thin, no text. 5-27-03 VG

  if ( BGOName ) // is there anything in its label string ?
  {
    if (fail_flag != 0) // 131029
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( get_contrasting_fg(G_FAIL) ) );
    else if ( identity[BGO_SELECT] > 0 || identity[BGO_SELECT_DISABLE] > 0 )  // is it selected or disabled ?
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_BG] ) );
    else XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_FG]) );
    Gcmo->change_font_in_gc ( identity[BGO_FONT], 4 );   // change font in GC3
    if ( BGOName != NULL )
      XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
		    x_entry+4, y_entry + Rect[0].height - Gcmo->get_font_descent( identity[BGO_FONT] ) - 3,
		    BGOName, strlen(BGOName) );
  }
}

void rowheader_bgo::resetSafe()
{
  delete [] strings;         // dump arrays
  strings = NULL;
  object_row_index = -1;   // back pointer to object
  num_pins = 0;            // number of pins being handled
  string_defs = 0;
  fail_flag = 0;
  identity[BGO_SAFE] = False;       // make bgo undisplayable
  identity[BGO_SELECT_DISABLE] = 0; // not disabled
  identity[BGO_SELECT] = 0;         // unselected
  labelString ( NULL );             // fast dump of string
  identity[BGO_FG] = 12;
  identity[BGO_BG] = 11;
  row_vsid = -1;             // revert to old behavior
}


void rowheader_bgo::set_fail_flag ( int value )
{
  fail_flag = value;
}


orientation_frame *rowheader_bgo::get_parent()
{
  return parent_frame;
}

bool rowheader_bgo::start_selection ( int butx, int buty, int butst )
{
  //cout<<endl<<"rowheader_bgo::start_selection, this="<<this<<endl;

  bool bIsHeaderMustBeChanged = false;

  crow_item *crx = NULL;

  capture_frame *ofx = (capture_frame*)get_parent(); // get parent frame to look up stuff
  if (ofx)
  {
    crow_array *icrow = ofx->get_crows(); // get the array
    if ( icrow )
    {
      crx = get_parent_crow(); // icrow->get_crow( getAppRow() );
      if ( crx )
      {
        pd_model *pmod = ofx->get_model(); // get model for conversion data, select log
        if ( pmod && crx->get_colt() == EVD_ShowPins )
        {
          p_head& ph_s = pmod->get_selected_pin_1();

          int pgid = crx->get_pin();
          int seg = crx->get_seg();

          //cout<<"pgid = "<<pgid<<" seg = "<<seg<<" crx->get_ucol()="<<crx->get_ucol()<<
          //  " cx->get_coli()="<<crx->get_coli()<<endl;

          p_head* ph1 = NULL;
          unfolded_pindef *upx = pmod->get_fpindef ( crx->get_coli() );
          //unfolded_pindef *upx = pmod->get_fpindef ( crx->get_ucol() ); //AA.
          if ( upx )//if ( upx )
          {
            int pnum = upx->get_index_for_pgid ( crx->get_pin() );

            //cout<<"pnum = "<<pnum<<endl;

            ph1 = upx->get_phead( pnum );//ph1 = upx->get_phead( pgid );
            //cout<<"ph1->get_index() = "<<ph1->get_index()<<"ph_s.get_index()="<<ph_s.get_index()<<endl;

            bIsHeaderMustBeChanged = ph_s.get_seg() != seg ||
                                          ((ph_s.get_seg() == seg) &&(ph_s.get_index()!=pgid) );
            if (bIsHeaderMustBeChanged)
            {
              pmod->set_selected_pin( ph1);//AA.
              //cout<<"must be changed, ph1->get_index() = "<<ph1->get_index()<<"this="<<this<<endl;
            }
          }

        }
      }
    }
  }

  setSelect(1);   // try to set this BGO to selected
  show();         // and process the real selected BGO

  return bIsHeaderMustBeChanged;
}

void rowheader_bgo::modify_selection ( int, int, int )
{
}

void rowheader_bgo::end_selection ( int, int, int )
{
}



//   ####   #####    ####   #    #   ####
//  #    #  #    #  #    #  #    #  #
//  #       #    #  #    #  #    #   ####
//  #       #####   #    #  # ## #       #
//  #    #  #   #   #    #  ##  ##  #    #
//   ####   #    #   ####   #    #   ####

 crow_item::crow_item ( const crow_item &other ) :
   colt_origin(other.colt_origin),
   coli_origin(other.coli_origin),
   seg(other.seg),
   pinid(NULL), // cant transfer the pin list with this constructor
   busid (other.busid),
   ufpd_col (other.ufpd_col),
   numpins(0),
   stream_conditions (other.stream_conditions),
   headercell(NULL),
   datacell(NULL),
   needs_sdat(0)
{
  set_num_pins ( other.numpins ); // alloc space
  for ( int nn=0; nn<other.numpins; nn++) // copy pins
    set_pin ( nn, other.pinid[nn] );
}

crow_item &crow_item ::operator = (const crow_item &other )
{
  if (this==&other) return *this;
  colt_origin = other.colt_origin; // type of column from where it originates
  coli_origin = other.coli_origin; // origin column in setup
  ufpd_col = other.ufpd_col;
  seg = other.seg;  // segment number
  stream_conditions = other.stream_conditions; // copy stream merge
  busid = other.busid; // bus identifier
  set_num_pins ( other.numpins ); // alloc space
  for ( int nn=0; nn<other.numpins; nn++) // copy pins
    set_pin ( nn, other.pinid[nn] );
  pinid = new int(*other.pinid); // pin index, if a vector pin/bus
  headercell = NULL;
  datacell = NULL;
  needs_sdat = 0;
  return *this;
}

void crow_item::DebugDump()
{
  fprintf ( stderr, "col num %d, ", coli_origin); // origin column in setup
  fprintf ( stderr, "col type %s, ", icolnames(colt_origin)); // type of column from where it originates
  fprintf ( stderr, "seg %d, ufpd_col = %d, ", seg, ufpd_col);  // segment number
  fprintf ( stderr, "scon %d, needs_sdat %d, ", stream_conditions, needs_sdat);
  if (colt_origin == 5 )
    {
      fprintf ( stderr, "busid %d\n", busid); // bus?
      fprintf ( stderr, "%d pins", numpins );
      for ( int nn=0; nn<numpins; nn++) // show'm
	fprintf ( stderr, "\t\tpin[%d]= %d\n", nn, pinid[nn] );
    }
  else
    {
      fprintf ( stderr, "\n" );
    }
}

crow_item::~crow_item()
{
  headercell = NULL;
  datacell = NULL;
  if ( pinid != NULL )
    {
      delete [] pinid;
      pinid = NULL;
    }
}

void crow_item::set_num_pins ( int value )
{
  if ( pinid != NULL )
    {
      delete [] pinid;
      pinid = NULL;
      numpins = 0;
    }

  if ( value > 0 )
    {
      numpins = value;
      pinid = new int[value];
      for ( int nn=0; nn<value; nn++)
	pinid[nn] = -1;
    }
}

void crow_item::set_bus ( int value )  // bus number
{
  busid = value;
}

void crow_item::set_pin ( int num, int value )
{
  if ( num >= 0 && num < numpins )
    pinid[num] = value;
}

void crow_item::set_mergetype ( EVD_WaveformMergeType value )
{
  mt = value;
}

EVD_WaveformMergeType crow_item::get_merge()
{
  return mt;
}

int crow_item::get_num_pins () { return numpins; }
int crow_item::get_bus () { return busid; }
int crow_item::get_pin ( int num  )
{
  if ( num >= 0 && num < numpins )
    return pinid[num];
  else return -1;
}


crow_item *crow_array::alloc_node ()
{
  crow_item *temp = new crow_item;
  return ( temp );
}

void crow_array::dealloc_node ( int at_index )
{
  if ( get_index ( at_index ) != NULL )
    {
      crow_item *temp = ( crow_item *)get_index ( at_index );
      delete temp;
      temp = NULL;
      clear_index ( at_index );
    }
}

crow_array::crow_array()
  : pointer_base (),
    sticky_index (-1),
    last_add(0),
    //    show_alias(0),
    fetch_streams(False),
    setup_signature(0)
{
}

crow_array::~crow_array()
{
  for ( int i=0; i<void_ptr_length; i++ )
    dealloc_node(i);
}


void crow_array::clear_crow_fetch( int all )  // clears all the row status
{
  int nn = 0;
  crow_item *cx = NULL;

  //  fprintf ( stderr, "crow_array::clear_crow_fetch(%d)\n", all );

  if ( all > 0 )
    {
      for ( nn=0; nn<void_ptr_length; nn++ )
 	{
	  cx = get_crow(nn);
	  if ( cx )
	    cx->reset_needs_sdat();
	}
    }
  fetch_streams = False;
}

void crow_array::set_row_fetch( int rownum )
{
  crow_item *cx = NULL;

  // fprintf ( stderr, "crow_array::set_row_fetch (%d)\n", rownum );

  cx = get_crow(rownum);
  if ( cx )
    {
      cx->set_needs_sdat();
      fetch_streams = True;
    }
}

int crow_array::get_row_fetch( int rownum )
{
  crow_item *cx = NULL;
  cx = get_crow(rownum);
  if ( cx )
    {
//       fprintf ( stderr, "crow_array::get_row_fetch (%d) = %s\n",
// 		rownum, cx->get_needs_sdat()?"True":"False" );

       return cx->get_needs_sdat();
     }
  return 0;
}

int crow_array::is_pin_row( int rownum )
{
  crow_item *cx = NULL;

  cx = get_crow(rownum);
  if ( cx )
    {
      if ( cx->get_pin() == -1 ) return False;
      else return True;
    }
  return False;
}

crow_array::crow_array ( const crow_array &other )
  :  pointer_base (),
     sticky_index (-1),
     last_add(0),
     fetch_streams(0),
     setup_signature(0)
{
  crow_item *xs = NULL;
  for ( int nn=0; nn<other.void_ptr_length; nn++ )
    {
      xs = ( crow_item*) other.get_index ( nn );
      if ( xs )
	{
	  crow_item xsn (*xs);
	  insert_index ( nn, (void*)&xsn);// deep copy
	}
    }
}

crow_array &crow_array::operator = (const crow_array & other )
{
  last_add = 0;
  fetch_streams = other.fetch_streams;
  setup_signature = 0;
  crow_item *xs = NULL;
  for ( int nn=0; nn<other.void_ptr_length; nn++ )
    {
      xs = ( crow_item *) other.get_index ( nn );
      if ( xs )
	{
	  crow_item xsn (*xs);
	  insert_index ( nn, (void*)&xsn);// deep copy
	}
    }
  return *this;
}

void crow_array::Zap()
{
  for ( int i=0; i<void_ptr_length; i++ )
    dealloc_node(i);
  calculate_internals();
  sticky_index = -1;
  last_add = 0;
}

int crow_array::num_crows()
{
  return get_last()+1;
}

void crow_array::imprint_row ( int row, int cons1, int cons2, int cons3 )  // add stream conditions to row
{
  crow_item *crx= get_crow( row );
  if ( crx )
    crx->set_scon(cons1);
  if (cons2 > 0)  // need to clone, and insert row, then set the bits
    {
      crow_item *clone1 = new crow_item(*crx);
      if(clone1)
	{
	  clone1->set_scon(cons2);
	  insert_index ( row, (void*)clone1 ); // should this be row+1??? unless we specify backwards...
	}
    }
  if (cons3 > 0)  // need to clone, and insert row, then set the bits
    {
      crow_item *clone2 = new crow_item(*crx);
      if(clone2)
	{
	  clone2->set_scon(cons3);
	  insert_index ( row, (void*)clone2 );
	}
    }
}

crow_item* crow_array::get_crow( int nn )
{
  if ( nn >= 0 && nn < void_ptr_length )
    {
      return (( crow_item*)void_ptr[nn] );
    }
  return ( ( crow_item*)NULL );
}

int crow_array::add_bus_crow ( int seg, EVD_SetupColTypes colty,
			       int coli, int busnum, int npins, int ufpdc, EVD_WaveformMergeType mtx )
{
  crow_item *sx = alloc_node();
  if ( sx )
    {
      sx->set_colt(colty);
      sx->set_coli (coli);
      sx->set_ucol ( ufpdc );
      sx->set_seg (seg);
      sx->set_num_pins(npins);
      sx->set_bus(busnum );
      sx->set_mergetype(mtx);
    }
  insert_index ( last_add, (void *)sx );
  calculate_internals();
  last_add++;

  return last_add-1; // where it went in
}

// find the bus crow, so new pins can be stuck in.
crow_item* crow_array::get_crow_bus( int col, int busnum )
{
  crow_item *xs = NULL;
  for ( int nn=0; nn< num_crows(); nn++ )
    {
      xs = get_crow ( nn );
      if ( xs )
	{
	  if ( xs->get_coli() == col && xs->get_bus() == busnum )
	    return xs;
 	}
    }
  return NULL;
}


void crow_array::add_crow ( int seg, EVD_SetupColTypes colty, int coli, int xpin, int ufpdc, EVD_WaveformMergeType mtx )
{
  crow_item *sx = alloc_node();
  if ( sx )
    {
      sx->set_colt(colty);
      sx->set_coli (coli);
      sx->set_ucol (ufpdc);
      sx->set_seg (seg);
      sx->set_num_pins( 1);
      sx->set_pin(0, xpin);
      sx->set_mergetype(mtx);
    }
  insert_index ( last_add, (void *)sx );
  calculate_internals();
  last_add++;
}


void crow_array::backwards_merge( EVD_SetupDef *mysd )
{
  int nn=0;
  crow_item *crx = 0;
  EVD_WaveformMergeType def_mtx = EVD_MergeAll;

  if ( mysd )
    def_mtx = mysd->GetGlobalMerge();

  for( nn= void_ptr_length; nn > 0; nn-- )
    {
      crx = get_crow (nn);
      if ( crx )
	{
	  // if ( crx->get_pin() > -1 ) // its got pins
	    {
	      // post process ? tag/clone rows?
	      //     EVD_MergeDriveCompare,     == DC, R | S
	      //     EVD_MergeDriveResponse,    == DR | DS, C
	      //     EVD_MergeCompareResponse,  == D, CR | CS
	      //     EVD_MergeAll ,              == DCR | DCS
	      //     EVD_MergeNone,             == D, C, R | S
	      switch ( (crx->get_merge() == EVD_MergeDefault) ? def_mtx :  crx->get_merge() )
		{
		case EVD_MergeDriveCompare :
		  imprint_row ( nn, SC_MRES | SC_MSCO, SC_MDRV | SC_MCMP );
		  break;
		case  EVD_MergeDriveResponse :
		  imprint_row ( nn, SC_MCMP , SC_MDRV | SC_MRES | SC_MSCO );
		  break;
		case EVD_MergeCompareResponse :
		  imprint_row ( nn, SC_MCMP | SC_MRES | SC_MSCO, SC_MDRV );
		  break;
 		case EVD_MergeNone :
		  imprint_row ( nn, SC_MRES | SC_MSCO, SC_MCMP, SC_MDRV );
		  break;
		case EVD_MergeAll :
		default :
		  imprint_row ( nn, SC_MRES | SC_MSCO | SC_MCMP | SC_MDRV );
 		  break;
		}
	    }
	}
      calculate_internals();
    }
}

void crow_array::DebugDump() const
{
  int nn=0;
  fprintf ( stderr, "crow_array::DebugDump()\n" );

  for( nn= 0; nn < void_ptr_length; nn++ )
    {
      if (void_ptr[nn] )
	{
	  fprintf ( stderr, "crow[%d] ", nn );
	  (( crow_item*)void_ptr[nn] )->DebugDump();
	}
    }
}

void crow_array::set_ssig(int value)
{
  setup_signature = value;
}

int crow_array::get_ssig()
{
  return setup_signature;
}

//   ####     ##    #####    #####  #    #  #####   ######          ######  #####
//  #    #   #  #   #    #     #    #    #  #    #  #               #       #    #
//  #       #    #  #    #     #    #    #  #    #  #####           #####   #    #
//  #       ######  #####      #    #    #  #####   #               #       #####
//  #    #  #    #  #          #    #    #  #   #   #               #       #   #
//   ####   #    #  #          #     ####   #    #  ###### #######  #       #    #
// capture_frame i.e the horizontal view

capture_frame::capture_frame ()
  : orientation_frame(),
    menu_control (NULL),
    crows (NULL),
    procID(0)
{
  app_rows = 50;   // max rows in app
  app_cols = 1;    // max cols in app
  local_rows = 50;
  local_cols = 1;
  setWidth ( -1, 175 );
  setHeight ( -1, 2 );
  setDefaultHeight ( 21 );
  // update();
  crows = new crow_array();

}

capture_frame::~capture_frame ()
{
  if (procID > 0 )
    {
      XtRemoveWorkProc ( procID ); // remove work proc
      procID = 0;
    }
  if (crows)
    {
      delete crows;
      crows = NULL;
    }
  if (menu_control)
    {
      delete menu_control;
      menu_control = NULL;
    }
  if (local_coord)
    {
      delete local_coord;
      local_coord= NULL;
    }

  //AA.
  deleteDriveEvents();
}

void capture_frame::initDriveEvents()//AA.
{
  if( m_pDrvR.size() != 0 )
    return;

  pd_model *pmod = get_model();
  EVD_PatDebugDataSet *eng0 = pmod->get_pattern_engine(myself());//AA.
  int nseg = pmod->num_segs();
  int num_pins = 0;
  for(int iSeg = 0; iSeg < nseg; ++ iSeg)
  {
    num_pins += eng0->GetNumPins(iSeg);
  }

  m_pDrvR.resize(num_pins, NULL);
  m_Length.resize(num_pins, 0);
  pTmp = NULL;
}

void capture_frame::deleteDriveEvents()//AA.
{
  //cout<<"capture_frame::deleteDriveEvents"<<endl;
  std::vector<EVD_DriveStruct*>::iterator it;
  for(it = m_pDrvR.begin(); it != m_pDrvR.end(); ++it)
  {
    if(*it != NULL)
    {
      delete[] *it;
      *it=NULL;//??
    }
  }

}


int capture_frame::transform_to_crow()
{
  EVD_SetupDef *setupx = NULL;
  unfolded_pindef *ufpdn = NULL;
  int nn = 0, nmax = MAX_FCOL;

  pd_model *pmod = get_model(); // we get if from the model
  if (pmod)
  {
    setupx = pmod->get_user_setup(); // get the user setup object
  }
  else return 1;

  crows->Zap();

  const EVD_SetupColumn_t *cdn = NULL;
  if ( setupx )
  {
    p_head *pinhead = NULL;
    crow_item *busx = NULL;
    const EVD_SetupPinrec_t *pins = NULL;
    int pp = 0, pc = 0, pmax = 0, cc = 0, cnum = setupx->NumColumns(); // seach viewed cols
    cdn = setupx->GetColumns(); // get native cols
    if (cdn)
    {
      for ( cc=0; cc<cnum; cc++) // scan thru the cols in the setup
      {
        if ( cdn[cc].Type == EVD_ShowPins ) // pins/vector info
        {
          ufpdn = pmod->get_fpindef ( cc );  // translate this into rows
          if (ufpdn)
          {
            for (pp=0; pp<ufpdn->get_num(); pp++) // walk down ufpd and create rows in the wake.
            {
              pinhead = ufpdn->get_phead(pp);
              if (pinhead) // got it, now decode-transcode it.
              {
                if ( pinhead->get_type() == 'b' ) // bus
                {
                  crows->add_bus_crow ( cdn[cc].Seg, cdn[cc].Type,
                                        cc, pinhead->get_busid(),
                                        pinhead->get_bus_npins(),
                                        pp, pinhead->get_merge() );

                  busx = crows->get_crow_bus ( cc, pinhead->get_busid() ); // and go fish it out
                  if (busx)
                  {
                    for ( pmax = 0; pmax < pinhead->get_bus_npins(); pmax++ )
                      busx->set_pin (pmax, pinhead->get_bus_pgid(pmax) );
                  }
                  // need to filter out multiple bus cols.
                  pp = pp + (pinhead->get_bus_wide() - 1);

                }
                else if ( pinhead->get_type() == 'p' ) // pin
                {
                  crows->add_crow ( cdn[cc].Seg, cdn[cc].Type, cc, pinhead->get_pgid(), pp, pinhead->get_merge() );
                }
                // else the rest we can ignore
              } // if pinhead
            } // for pins
          } // if ufpd
        } // do a pin col
        else if ( cdn[cc].Type == EVD_ShowEvent ) // MSC
        {
          int tnum = pmod->num_triggerref_names(); // how many rows we need to create
          if ( tnum > 0 )
          {
            for (pp=0; pp<tnum+1; pp++) // walk and create rows
              crows->add_crow ( cdn[cc].Seg,     // int seg
                                cdn[cc].Type,    // EVD_SetupColTypes colty
                                cc,              // int coli
                                -1,              // int xpin
                                pp,              // int ufpdc
                                EVD_MergeLast ); // EVD_WaveformMergeType
          }
        }
        else // its a non-pin col, let it go...
        {
            p_head& phead_1 = pmod->get_selected_pin_1();  // hnalband: SPR154938 - change segments for header rows if necessary
            if (cdn[cc].Type > EVD_NoColumnType && cdn[cc].Type < EVD_ShowLabel && cdn[cc].Seg != phead_1.get_seg())
                crows->add_crow ( phead_1.get_seg(), cdn[cc].Type, cc, -1, -1, EVD_MergeAll );
            else
                crows->add_crow ( cdn[cc].Seg, cdn[cc].Type, cc, -1, -1, EVD_MergeAll );
        }
      }
    }

    crows->backwards_merge( setupx );  // do the per pin merge

    crows->set_ssig( pmod->get_current_pin_signature() );
  }
  else // show NOTHING - the setup is GONE
  {
    crows->set_ssig( 0 ); // and tag it as gone.
  }

  // fix max stats
  setAppRows( crows->num_crows() );
  setLocalRows( crows->num_crows() );
  //   crows->DebugDump();

  return 0;
}

void capture_frame::set_pixel_time ( int64 value )
{
  if (sheet_view)
    {
      sheet_view->set_pt( value ); // get new value
      // calc new start time ?? no its the same
      // calc new stop time

      Dimension width = 0, height = 0;
      XtVaGetValues ( sheet_view->get_widget(VCW_DRAW), XmNheight, &height, XmNwidth, &width, NULL );

      window_width = width;  // fix these values too
      window_height = height;

      int64 pix_hi = 10, newset = 10;
      if ( width - getWidth(-1) > 0 )
	pix_hi = int64( width - getWidth(-1) );

      newset = sheet_view->get_sst() + ( pix_hi * sheet_view->get_pt() );
      sheet_view->set_set( newset );

      // fprintf ( stderr, "capture_frame::set_pixel_time(%lld) srt %lld, stp %lld, pix %lld, scr %d %d, %lld\n",
      // value,
      // sheet_view->get_sst(),
      // sheet_view->get_set(),
      // pix_hi,
      // width,
      // getWidth(-1), newset );
     }
  update_scrollbars(); // fix sb....
}

void capture_frame::post_init()
{
  if (sheet_view)
    {
      if ( local_coord == NULL )
	{
	  local_coord = (iCOORD*) new ( iCOORD ); // make an integer COORD keeper

	  Dimension width = 0, height = 0;
	  XtVaGetValues ( sheet_view->get_widget(VCW_DRAW), XmNheight, &height, XmNwidth, &width, NULL );

	  local_coord->swid = XtWindow( sheet_view->get_widget(VCW_DRAW) );
	  //  fprintf ( stderr, "set_widgets () WID = 0x%X\n", local_coord->swid );
	  local_coord->setLimits ( 0, 0, width, height );
	  local_coord->setScaling ( 1.0, 1.0 );     // scaling
	  local_coord->setViewportOrigin ( 0, 0 );  // viewport origin
	  local_coord->setViewportExtents ( width, height );

	  setBgoPointers ( local_coord, gcm, None );
	  setWindowExtents ( width, height );

	  setHeight ( 0, height - getHeight(-1) ); // tricki

	  int col_zero = getWidth ( -1 );
	  setWidth ( 0, width - col_zero );  // change stop time too, VAL

	  resize_bpixmap ( width, height);
	}
    }
}

Gcm *capture_frame::get_gcm()
{
  return ( local_gcm );
}

evm_multimenu *capture_frame::get_menus()
{
  return menu_control;
}

iCOORD* capture_frame::get_local_coord ()
{
  return local_coord;
}

void capture_frame::DebugDump()
{
   fprintf ( stderr, "matrix_frame::DebugDump() size = %ld bytes, address = 0x%p\n",
	     sizeof (matrix_frame), this );
   fprintf ( stderr, "local_rows = %d, local_cols = %d, app_rows = %d, app_cols = %d\n",
	     local_rows, local_cols, app_rows, app_cols );
   fprintf ( stderr, "selected_row = %d, selected_col = %d, scroll_row = %d, scroll_col = %d\n",
	     selected_row,selected_col,scroll_row, scroll_col);
   fprintf ( stderr, "window_width = %d, window_height = %d, expr_display = %d, move_dir = %d\n",
	     window_width, window_height, expr_display, move_direction );
   fprintf ( stderr, "default_width = %d, default_height = %d, col0_width = %d, row0_height =%d\n",
	     default_width, default_height, col0_width, row0_height);
   fprintf ( stderr, " created_rows = %d, created_cols = %d, drag_mode = %d\n",
	     created_rows, created_cols, drag_mode );
   fprintf ( stderr, "local_gcm = 0x%tX, local_coord = 0x%tX ", (uintptr_t)local_gcm, (uintptr_t)local_coord );//32_to_64 porting
   if ( local_coord ) local_coord->DebugDump();
     else fprintf ( stderr, "\n");
   fprintf ( stderr, "bgo_cache = 0x%tX, bgos = %d \n", (uintptr_t)bgo_cache, cache_length  );//32_to_64 porting
   for ( int i=0; i<cache_length; i++ )
   {
      if ( bgo_cache[i] != NULL )
      {
          fprintf ( stderr, "    BGO %3d = ", i );
          bgo_cache[i]->DebugDump();
      } else
         fprintf ( stderr, "    BGO %3d 0x%tX\n", i, (uintptr_t)bgo_cache[i] );//32_to_64 porting
   }
   fprintf ( stderr, " user_widths =0x%tX, widths_length = %d\n", (uintptr_t)user_widths, widths_length );//32_to_64 porting
   if ( user_widths )
   {
      for ( int uw=0; uw<widths_length; uw++)
      {
         fprintf ( stderr, "%d  ", user_widths[uw]);
         if ( uw % 8 == 0 ) fprintf ( stderr,"\n   " );
       }
       fprintf ( stderr,"\n" );
   }
   fprintf ( stderr, " user_heights = 0x%tX, heights_length = %d\n", (uintptr_t)user_heights, heights_length );//32_to_64 porting
   if ( user_heights )
   {
      for ( int uh=0; uh<heights_length; uh++)
      {
         fprintf ( stderr, "%d  ", user_heights[uh]);
         if ( uh % 8 == 0 ) fprintf ( stderr,"\n   " );
       }
       fprintf ( stderr,"\n" );
   }
}

void capture_frame::clearWindow()
{
  /// HEY - dont do this - use a fillrectangle instead,
  ///       this really screws up the double buffereing...
  if (sheet_view->get_widget(VCW_DRAW))
    XClearWindow ( XtDisplay(sheet_view->get_widget(VCW_DRAW)),
		   XtWindow(sheet_view->get_widget(VCW_DRAW)) );
}

void capture_frame::load_or_execute() // tells the capview that a pseudo_load or pseudo_exec happened
{
  crows->clear_crow_fetch(); // clear the fetched flag & states.
  pd_model *pmod = get_model();
  if (pmod)
  {
    unsigned short v1 = 0, v2 = 0;
    v1 = pmod->get_current_pin_signature();
    v2 = (unsigned short)crows->get_ssig();
    if ( v1 != v2 ) // the setup object has changed, adjust to the new one.
    {
      transform_to_crow();
      initDriveEvents();//AA. temp ?
    }
  }
}

void capture_frame::update()
{
  // fprintf ( stderr, "capture_frame::update()\n" );
  pd_model *pmod = get_model();
  if (pmod)
  {
    unsigned short v1 = 0, v2 = 0;
    v1 = pmod->get_current_pin_signature();
    v2 = (unsigned short)crows->get_ssig();
    if ( v1 != v2 ) // the setup object has changed, adjust to the new one.
	  transform_to_crow();
  }
  layoutMatrix();
  simpleConnect();
}

void capture_frame::simpleConnect()
{
  int count = 0;
  // fprintf ( stderr, "capture_frame::simpleConnect() for %d bgos\n", cache_length );
  fetch_completed();

  for ( count=0; count<cache_length; count++ )
    {
      if ( bgo_cache[count] != NULL )
	if ( bgo_cache[count]->getSafe() == True )
	  {
	    stuff_bgo ( bgo_cache[count] );
	  }
    }

  /*
  EVD_SetupDef *setupdef = get_user_setup();
  if ( setupdef )
    {
      if ( EV_CURTP-> AtBreakPoint() ) // only at a breakpoint - eek
	if ( setupdef->GetGlobalDMode() != EVD_DisplayAlias ) // if we show waves, this should happen
	  // if we have unfetched stream data, fire off the work proc until we have a
	  if ( crows->needs_fetch() && procID == 0 ) // good idea that its collected.
	    {
	      XtAppContext appc = XtWidgetToApplicationContext(sheet_view->get_widget(VCW_DRAW) );
	      procID = XtAppAddWorkProc (appc, capture_frame::cap_work_proc, this ); // 8-3-94 VG
	    }
    }
  */

}

void capture_frame::layoutMatrix()
{
  int row = 0, column = 0, count = 0;
  int cumm_width = 0;
  int cumm_height = 0;
  bgo_frame *temp = NULL;
  crow_item *crowi = NULL;
  int sticky_fence = 0;  // the 1st rows that dont scroll

  // get user_setup and setup the number of cols and the sizes
  created_rows = 0;  // init these 7-18-93 VG
  created_cols = 0;

  // the crow_item is the storage and lookup into the evd_setup now
  if ( crows )
    for ( row=0; row<crows->num_crows(); row++) // affix heights
      {
	if ( crows->is_pin_row ( row ) )
	  {
	    if ( sticky_fence == 0 ) // only program it once, genius
	      {
		sticky_fence = row;     // make it the previous row,
		if ( sticky_fence < 0 ) //  which will thrash it, if it is the 1st row...
		  sticky_fence = 0;
	      }
// 	    crowi = crows->get_crow (row);
// 	    if (crowi)
// 	      {
// 		if ( crowi->get_scon() & SC_MSCO )
// 		  setHeight(row, 32); // has scope waveform, make it bigger
// 		else
// 		  setHeight(row, 21); // pin/wave row
// 	      }
// 	    else
	    /////// if ( getHeight(row) == 0 ) // set if uninitialized...
	      setHeight(row, 21); // pin/wave row
	  }
	else
	  setHeight(row, 15); // header row
      }

  //   fprintf ( stderr, "capture_frame::layoutMatrix() for %d rows window = %d,%d\n",
  // 	    crows->num_crows(), window_width, window_height );

  int col_zero = getWidth ( -1 );
  setWidth ( 0, window_width - col_zero );  // change stop time too, VAL

  if (bgo_cache)
    for ( count=0; count < cache_length; count++ ) // safe the bgo_cache
      if ( bgo_cache[count] != NULL )
	{
	  bgo_cache[count]->resetSafe();
	  if ( bgo_cache[count]->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 777 )
	    {
	      captureo_bgo *bgox = (captureo_bgo *)bgo_cache[count];
	      delete bgox;
	      bgox = NULL;
	      bgo_cache[count] = NULL;
	    }
 	  else if (bgo_cache[count]->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 778 )
 	    {
 	      capturea_bgo *bgoy = (capturea_bgo *)bgo_cache[count];
 	      delete bgoy;
 	      bgoy = NULL;
	      bgo_cache[count] = NULL;
	    }
	  else if (bgo_cache[count]->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 780 )
	    {
	      rowheader_bgo *bgoa = (rowheader_bgo *)bgo_cache[count];
	      delete bgoa;
	      bgoa = NULL;
	      bgo_cache[count] = NULL;
	    }
	}
  local_bgo_counter = 0; // reset bgo_counter

//   fprintf ( stderr, "capture_frame::layoutMatrix() start local_bgo_counter = %d, %x, %x\n",
// 	    local_bgo_counter, local_coord, local_gcm,);

  // do the -1 row
  row = column = -1;    // just do it (tm)
  cumm_width = cumm_height = 0;
  getBgo(local_bgo_counter);     // this is -1,-1 i.e. top left corner
  bgo_cache[local_bgo_counter] = (bgo_frame*)get_rh_bgo();
  if ( bgo_cache[local_bgo_counter] )
    {
      bgo_cache[local_bgo_counter]->configureBgo ( cumm_width, cumm_height, getWidth(column), getHeight(row) );
      //fprintf ( stderr, "capture_frame::layoutMatrix()a doing %d,%d \n",  row, column );
      bgo_cache[local_bgo_counter]->setAppCoord ( row, column );
      bgo_cache[local_bgo_counter]->setSafe();
      if ( row == selected_row && column == selected_col )
	bgo_cache[local_bgo_counter]->setSelect(1);
      local_bgo_counter++;
    }

  created_rows = 1;  // init these 7-18-93 VG
  created_cols = 1;
  cumm_width += getWidth ( column );
  for ( column = scroll_col; column < local_cols; column++ ) // scan across row -1, column titles
    {    // for here, there may/should only be 1 as -1,0
      getBgo(local_bgo_counter);
      bgo_cache[local_bgo_counter] = (bgo_frame*)get_co_bgo();
      if ( bgo_cache[local_bgo_counter] )
	{
	  bgo_cache[local_bgo_counter]->configureBgo ( cumm_width, cumm_height, getWidth(column), getHeight(row) );
	  //fprintf ( stderr, "capture_frame::layoutMatrix()b doing %d,%d \n",  row, column );
	  bgo_cache[local_bgo_counter]->setAppCoord ( row, column );
	  bgo_cache[local_bgo_counter]->setSafe();
	  if ( row == selected_row && column == selected_col )
	    bgo_cache[local_bgo_counter]->setSelect(1);
	  local_bgo_counter++;
	}
      cumm_width += getWidth ( column );
      created_cols++;  // increment col count
      if ( cumm_width > window_width ) break;  // bail after we reach window edge
    }
  cumm_height += getHeight( -1 );

  // make the 1st N row that are NOT pins be sticky.
  // dew the stickies...

   for ( row = 0; row < sticky_fence; row++ ) // layout & connect up bgos.
    {
      column = -1;    //=== do row headers
      cumm_width = 0;
      crowi = crows->get_crow (row);
      getBgo(local_bgo_counter);
      bgo_cache[local_bgo_counter] = (bgo_frame*)get_rh_bgo(); // row header bgo
      if ( bgo_cache[local_bgo_counter] )
	{
	  bgo_cache[local_bgo_counter]->configureBgo ( cumm_width, cumm_height, getWidth(column), getHeight(row) );
	  //fprintf ( stderr, "capture_frame::layoutMatrix()c doing %d,%d \n",  row, column );
	  bgo_cache[local_bgo_counter]->setAppCoord ( row, column );
	  bgo_cache[local_bgo_counter]->setSafe();
	  ((bgo_capture*) bgo_cache[local_bgo_counter])->set_parent_crow (crowi);
	  if ( row == selected_row && column == selected_col )
	    bgo_cache[local_bgo_counter]->setSelect(1);
	  local_bgo_counter++;
	}
      cumm_width += getWidth ( column );
      for ( column = scroll_col; column < local_cols; column++ ) // scan across columns
	{ // ============================== "should" only be 1 additional column
	  getBgo(local_bgo_counter);
	  if (crowi) // look at crow_item, swap types, header = co, pins = ca...
	    {
	      if (crowi->get_colt() == EVD_ShowPins ) bgo_cache[local_bgo_counter] = (bgo_frame*)get_ca_bgo();
	      else if (crowi->get_colt() == EVD_ShowEvent ) bgo_cache[local_bgo_counter] = (bgo_frame*)get_ca_bgo();
	      else bgo_cache[local_bgo_counter] = (bgo_frame*)get_co_bgo();
	    }
   	  else // wtf, fallback!
   	    bgo_cache[local_bgo_counter] = (bgo_frame*)get_rh_bgo();

	  if ( bgo_cache[local_bgo_counter] )
	    {
	      bgo_cache[local_bgo_counter]->configureBgo ( cumm_width, cumm_height, getWidth(column), getHeight(row) );
	      //fprintf ( stderr, "capture_frame::layoutMatrix()d doing %d,%d \n",  row, column );
	      bgo_cache[local_bgo_counter]->setAppCoord ( row, column );
	      bgo_cache[local_bgo_counter]->setSafe();
	      ((bgo_capture*) bgo_cache[local_bgo_counter])->set_parent_crow (crowi);
	      if ( row == selected_row && column == selected_col )
		bgo_cache[local_bgo_counter]->setSelect(1);
	      local_bgo_counter++;
	    }
	  cumm_width += getWidth ( column );
	  if ( cumm_width > window_width ) break; // bail when whe reach window edge
	}
      cumm_width = 0;
      cumm_height += getHeight( row );
      created_rows++;  // increment row count
      if ( cumm_height > window_height ) return; // bail when whe reach window bottom
    }

  for ( row = scroll_row+sticky_fence; row < local_rows; row++ ) // layout & connect up bgos.
    {
      column = -1;  //============================ do row headers
      cumm_width = 0;
      crowi = crows->get_crow (row);
      getBgo(local_bgo_counter);
      bgo_cache[local_bgo_counter] = (bgo_frame*) get_rh_bgo(); // row header bgo
      if ( bgo_cache[local_bgo_counter] )
	{
	  bgo_cache[local_bgo_counter]->configureBgo ( cumm_width, cumm_height, getWidth(column), getHeight(row) );
	  //fprintf ( stderr, "capture_frame::layoutMatrix()c doing %d,%d \n",  row, column );
	  bgo_cache[local_bgo_counter]->setAppCoord ( row, column );
	  bgo_cache[local_bgo_counter]->setSafe();
	  ((bgo_capture*) bgo_cache[local_bgo_counter])->set_parent_crow (crowi);
	  if ( row == selected_row && column == selected_col )
	    bgo_cache[local_bgo_counter]->setSelect(1);
	  local_bgo_counter++;
	}
      cumm_width += getWidth ( column );
      for ( column = scroll_col; column < local_cols; column++ ) // scan across columns
	{ // ============================== should only be 1 additional column
	  getBgo(local_bgo_counter);
	  crowi = crows->get_crow (row); // look at crow_item, swap types, header = co, pins = ca...
	  if (crowi)
	    {
	      if (crowi->get_colt() == EVD_ShowPins ) bgo_cache[local_bgo_counter] = (bgo_frame*)get_ca_bgo();
	      else if (crowi->get_colt() == EVD_ShowEvent ) bgo_cache[local_bgo_counter] = (bgo_frame*)get_ca_bgo();
	      else bgo_cache[local_bgo_counter] = (bgo_frame*)get_co_bgo();
	    }
 	  else // wtf, fallback!
 	    bgo_cache[local_bgo_counter] = (bgo_frame*)get_rh_bgo();

	  if ( bgo_cache[local_bgo_counter] )
	    {
	      bgo_cache[local_bgo_counter]->configureBgo ( cumm_width, cumm_height, getWidth(column), getHeight(row) );
	      //fprintf ( stderr, "capture_frame::layoutMatrix()d doing %d,%d \n",  row, column );
	      bgo_cache[local_bgo_counter]->setAppCoord ( row, column );
	      bgo_cache[local_bgo_counter]->setSafe();
	      ((bgo_capture*) bgo_cache[local_bgo_counter])->set_parent_crow (crowi);
	      if ( row == selected_row && column == selected_col )
		bgo_cache[local_bgo_counter]->setSelect(1);
	      local_bgo_counter++;
	    }
	  cumm_width += getWidth ( column );
	  if ( cumm_width > window_width ) break; // bail when whe reach window edge
	}
      cumm_width = 0;
      cumm_height += getHeight( row );
      created_rows++;  // increment row count
      if ( cumm_height > window_height ) return; // bail when whe reach window bottom
    }
   TR_DEBUG0 ( LWF_TOOL, BIT_23, 0,"EXIT capture_frame::layoutMatrix()");
   //  fprintf ( stderr, "capture_frame::layoutMatrix() end local_bgo_counter = %d\n", local_bgo_counter );

}

void capture_frame::setWindowExtents ( int width, int height, int update_on_shrink )
{
  //   int col_zero = getWidth ( -1 );
  //   setWidth ( 0, window_width - col_zero );  // change stop time too, VAL

  if ( window_width != width || window_height != height ) // change occured
    {
      resize_bpixmap (width, height );
      if ( update_on_shrink )
	{
	  draw_list_str("cf::setWindowExtents udos"); // DrawingAreas dont get expose on shrink 4-15-93
	}
    }
  if ( local_coord )
    {
      local_coord->setViewportExtents ( width, height );
      local_coord->setLimits ( 0, 0,  width+20, height+20 );// getMaxColPixel(), height+20 );
    }

  window_width = width;
  window_height = height;

  setHeight ( 0, window_height - getHeight(-1) ); // tricki

  update_scrollbars();

  // just redo the whole lot and be done with it...
  pd_controller *pdc = get_controller(); // get pointer to controller
  if (pdc)
    {
      // pdc->link_scrolled ();
      pdc->time_scrollto ( myself(), sheet_view->get_sst() );
    }
}

void capture_frame::draw_list_str ( const char *string )
{
  if ( string )
    {
      string = string;
      // fprintf ( stderr, "cf::draw_list_str(%s)\n", string );
    }
  draw_list();
}

void capture_frame::draw_list()
{
  static int fing_busy = 0;
  Display *dpy = NULL;
  XRectangle clipit[1];

  // fprintf ( stderr, "capture_frame::draw_list() serial %d, blaster = %d\n", draw_serial++, blaster );
  //   fprintf ( stderr, "capture_frame::draw_list() coord = 0x%X, ", get_local_coord() );
  //   fprintf ( stderr, "sv = 0x%X, ",  sheet_view );
  //   fprintf ( stderr, "fb = %d, ",  fing_busy );
  //   fprintf ( stderr, "blp = 0x%X\n", get_bpixmap() );
  //   if ( sheet_view )
  //     sheet_view->DebugDump();

  if ( get_local_coord() == NULL )
    {
      post_init();
    }

  if ( fing_busy > 0 ) return;
  if ( local_coord == NULL ) return;
  if ( sheet_view == NULL ) return;

  fing_busy = 1;

  dpy = XtDisplay( sheet_view->get_widget(VCW_DRAW) );

  if ( dpy == NULL ) return; // this shouldnt happen...

  if ( get_blaster() == False
       || ( get_blaster() == True && get_bpixmap() <  0 ) )
    clearWindow();

  if ( get_blaster() == True && get_bpixmap() > 0 )
    {    // prep the double buffer - clip and clear the the pixmap
      local_coord->swid = get_bpixmap(); // reroute window id
      // fprintf ( stderr, "capture_frame::draw_list()p1, bl = %d local_coord->swid = 0x%X\n",
      // 	    sheet_view->get_blaster(), local_coord->swid );
       clipit[0].x = 0;
      clipit[0].y = 0;
      clipit[0].width = getWindowWidth();
      clipit[0].height = getWindowHeight();
      XSetClipRectangles( dpy, (GC)gcm->get_GC(GCM_3), 0, 0, clipit, 1, Unsorted );
      XSetClipRectangles( XtDisplay(sheet_view->get_widget(VCW_DRAW)),
			  (GC)gcm->get_GC(GCM_4), 0, 0, clipit, 1, Unsorted );
      XSetClipRectangles( XtDisplay(sheet_view->get_widget(VCW_DRAW)),
			  (GC)gcm->get_GC(GCM_5), 0, 0, clipit, 1, Unsorted );
      XSetClipRectangles( XtDisplay(sheet_view->get_widget(VCW_DRAW)),
			  (GC)gcm->get_GC(GCM_6), 0, 0, clipit, 1, Unsorted );
      XSetForeground ( dpy, (GC)gcm->get_GC(GCM_3), gcm->get_color(G_WBG) );
      XFillRectangle( dpy, get_bpixmap(),
		      (GC)gcm->get_GC(GCM_3),
		      0, 0,
		      getWindowWidth(), getWindowHeight() );
    }

  // matrix_frame::draw_list(); // draw into the buffer

  int tempX = 0, largestX = 0;  // code to clear area where nothing is
  int tempY =0, largestY = 0;  // displayed... 8-2-93 VG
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
  // dont need to do this ... the drawing area has been cleared
  //   if ( largestX < getWindowWidth() )
  //     XClearArea ( local_gcm->get_display(), local_coord->getSwid(),
  // 		 largestX+1, 0, 0, 0, False );
  //   if ( largestY < getWindowHeight() )
  //     XClearArea ( local_gcm->get_display(), local_coord->getSwid(),
  // 		 0, largestY+1, 0, 0, False );

  if ( get_blaster() == True && get_bpixmap() > 0 )
    {  // and send the prepared pixmap in.
      clipit[0].x = 0;
      clipit[0].y = 0;
      clipit[0].width = getWindowWidth();
      clipit[0].height = getWindowHeight();
      XSetClipRectangles( dpy, (GC)gcm->get_GC(GCM_3), 0, 0, clipit, 1, Unsorted );
      XCopyArea( dpy, get_bpixmap(),
		 XtWindow(sheet_view->get_widget(VCW_DRAW)),
		 (GC)gcm->get_GC(GCM_3),
		 0, 0,
		 getWindowWidth(), getWindowHeight(),
		 0, 0 );
      local_coord->swid = XtWindow(sheet_view->get_widget(VCW_DRAW) );
//       fprintf ( stderr,
// 		"capture_frame::draw_list() p2, bl = %d local_coord->swid = 0x%X, blaster = 0x%X, dims = %dx%d\n",
// 		get_blaster(), local_coord->swid, get_bpixmap(),
// 		getWindowWidth(), getWindowHeight() );
    }

  fing_busy = 0;

  // DebugDump();
}

void capture_frame::update_rc ( int num )  // for incremental updates
{
  crow_item *cri = NULL;
  int arow = -1, acol = -1, count = 0;
  for ( count=0; count<cache_length; count++ )
    {
      if ( bgo_cache[count] != NULL )
	{
	  if ( bgo_cache[count]->getSafe() == True )
	    {
	      arow = bgo_cache[count]->getAppRow();
	      acol = bgo_cache[count]->getAppCol();
	      // the `num` received is equivelent to the column number in the
	      // setupdef, so if it's a pin column, this could equate to many
	      // rows in capview.
	      cri = crows->get_crow( arow );
	      if ( cri )
		{
		  if ( acol <= 0 && cri->get_coli() == num ) // just do the data col i.e. 0
		    {
		      // double buffer column draws now
		      if ( get_blaster() == True && get_bpixmap() > 0 ) // prep the double buffer
			{
			  local_coord->swid = get_bpixmap(); // reroute window id
			  XRectangle clipit[1];
			  clipit[0].x = bgo_cache[count]->xPos();   // clip area == bgo
			  clipit[0].y = bgo_cache[count]->yPos();
			  clipit[0].width = bgo_cache[count]->xExt();
			  clipit[0].height = bgo_cache[count]->yExt();
			  XSetClipRectangles( XtDisplay(sheet_view->get_widget(VCW_DRAW) ),
					      (GC)gcm->get_GC(GCM_3),
					      0, 0, clipit, 1, Unsorted );
			  XSetForeground ( XtDisplay(sheet_view->get_widget(VCW_DRAW)),
					   (GC)gcm->get_GC(GCM_3), gcm->get_color(G_WBG) );
			  XFillRectangle( XtDisplay(sheet_view->get_widget(VCW_DRAW)), get_bpixmap(),
					  (GC)gcm->get_GC(GCM_3),
					  clipit[0].x,     clipit[0].y,
					  clipit[0].width, clipit[0].height );
			}

		      // do the actual drawing part...
		      bgo_cache[count]->resetSafe();
		      bgo_cache[count]->setSafe();
		      stuff_bgo ( bgo_cache[count] ); // re-get contents
		      bgo_cache[count]->show( 0,0,32000,32000 );  // dedisplay

		      // and send it in.
		      if ( get_blaster() == True && get_bpixmap() > 0 )
			{
			  XRectangle clipit[1];
			  clipit[0].x = bgo_cache[count]->xPos();   // clip area == bgo
			  clipit[0].y = bgo_cache[count]->yPos();
			  clipit[0].width = bgo_cache[count]->xExt();
			  clipit[0].height = bgo_cache[count]->yExt();
			  XSetClipRectangles( XtDisplay(sheet_view->get_widget(VCW_DRAW)),
					      (GC)gcm->get_GC(GCM_3),
					      0, 0, clipit, 1, Unsorted );
			  XCopyArea( XtDisplay(sheet_view->get_widget(VCW_DRAW) ),
				     get_bpixmap(),
				     XtWindow(sheet_view->get_widget(VCW_DRAW)),
				     (GC)gcm->get_GC(GCM_3),
				     clipit[0].x, clipit[0].y,
				     clipit[0].width,clipit[0].height,
				     clipit[0].x, clipit[0].y );
			  local_coord->swid = XtWindow(sheet_view->get_widget(VCW_DRAW) );
			}
		    }
		}
	    }
	}
    }
  update_status_bar_after_rc_change(num); // 119017 05-02-2008 AE

}


int capture_frame::is_rc_visible( int rc_number ) // is the r/c on the screen? 7-7-04 VG
{                                            // in this case, we are asking about rows...
  crow_item* crow = NULL;
  int nmax = 0, nn = 0;
  int real_rownum = -1;
  if ( crows ) // we have data... rc_number is the target "column" from the master cols
    {
      nmax = crows->num_crows();
      for ( nn=0; nn<nmax; nn++ )
	{
	  crow = crows-> get_crow( nn );
	  if (crow)
	    {
	      if ( rc_number == crow->get_coli() ) // find the 1st instance...
		{
		  if ( real_rownum == -1 )
		    real_rownum = nn;
		}
	    }
	}
    }

  if ( real_rownum == -1 ) return 0; // didnt find it.

  // do heights checks to determine if the rows need to be scrolled
  int *cheights = NULL;
  int cnum = getAppRows();

  cheights = new int[cnum]; // make cummulative height array

  for ( nn=0; nn<cnum; nn++) // fill the array
    {
      if ( nn==0 )
	cheights[nn] = getHeight(nn);
      else cheights[nn] = getHeight(nn) + cheights[nn-1];
    }

  // is real_rownum's start pixel on screen ???
  int strt_offset = cheights[getScrollRow()] - getHeight(getScrollRow());
  int end_off = strt_offset + getWindowHeight();
  int target = cheights[real_rownum] - getHeight(real_rownum);

  // calc a row that would put this on the screen. and find out which dir
  // we were going ?

  if ( target >= strt_offset
       && target < end_off
       && target + getHeight(real_rownum) < end_off ) // its on screen
    {
      delete [] cheights;
      return getScrollRow(); // dont need to scroll
    }
  else if ( target > strt_offset ) // its below us
    {
      int wanted_pix = cheights[real_rownum] + getHeight(real_rownum) - getWindowHeight();
      for ( nn=0; nn<cnum; nn++) // fill the array
	{
	  if ( cheights[nn] > wanted_pix ) // scroll to this row...
	    {
	      delete [] cheights;
	      return nn;
	    }
	}
    }
  else  // its above us ?? assume so.
    {
      delete [] cheights;
      return real_rownum;
    }

  delete [] cheights;
  return 0;
}

crow_array *capture_frame::get_crows()
{
  return crows;
}

XtWorkProcId capture_frame::get_wpid()
{
  return procID;
}

void capture_frame::fetch_completed()
{
  if ( procID > 0 )
    XtRemoveWorkProc ( procID ); // remove work proc
  procID = 0;
}


void capture_frame::update_response()
{
  crow_array *icrow = get_crows(); // get the array
  if ( icrow )
    {
      show_activity( True );
      icrow->clear_crow_fetch (0); // clear the flag only, let the pending rows set it again

      int row = 0, strrow=0, stprow = 0, nume = 0;
      bgo_frame* bgox = NULL;
      // see if all the visible rows have > 0 events
      strrow = getScrollRow(); // where we are scrolled to
      stprow = getCreatedRows()+ strrow;  // returns the number of rows on screen
      for ( row = strrow; row < stprow; row++ )
	{
	  if ( icrow->is_pin_row ( row ) ) // only referch pins
	    {
	      if ( icrow->get_row_fetch( row ) > 0  ) // try stuffing again
		{
		  stuff_bgo ( fetchRowBgo ( row ) ); // this will set the flag if events are 0
		}
	    }
	}
       draw_list_str("cf::update_response");
    }
}

void capture_frame::flush_bgo_cache()
{
  if( cache_length > 0 )
    {
      for(int indx=0; indx<cache_length; indx++)
        {
	  bgo_cache[indx] = NULL;  // just unzip it in this class
        }
      cache_length = 0;
      delete bgo_cache;
      bgo_cache = NULL;
    }
}


bgo_frame* capture_frame::userCreateBgo()
{
   return ( NULL );
}

captureo_bgo *capture_frame::get_co_bgo()
{
  if ( local_coord == NULL ) return NULL;
  captureo_bgo *xbgo = new captureo_bgo ( local_coord, local_gcm, (orientation_frame *)this );
  if (xbgo)
    {
      xbgo->setPixmap ( local_icon );
      xbgo->setColors( 2, 11 );
      xbgo->resetSafe();
    }
  return (xbgo);
}

capturea_bgo *capture_frame::get_ca_bgo()
{
  if ( local_coord == NULL ) return NULL;
  capturea_bgo *xbgo = new capturea_bgo ( local_coord, local_gcm, (orientation_frame *)this );
  if (xbgo)
    {
      xbgo->setPixmap ( local_icon );
      xbgo->setColors( 2, 11 );
      xbgo->resetSafe();
    }
  return (xbgo);
}

rowheader_bgo *capture_frame::get_rh_bgo()
{
  if ( local_coord == NULL ) return NULL;
  rowheader_bgo *xbgo = new rowheader_bgo ( local_coord, local_gcm, (orientation_frame *)this );
  if (xbgo)
    {
      xbgo->setPixmap ( local_icon );
      xbgo->setColors( 2, 11 );
      xbgo->resetSafe();
    }
  return (xbgo);
}

bgo_frame* capture_frame::getBgo ( int at_index )
{
  if ( at_index < 0 ) return ( NULL );
  if ( at_index >= cache_length )
      initCache ( at_index + 5 ); // expand array
  return ( bgo_cache[at_index] );
}

bgo_frame* capture_frame::fetchRowBgo ( int at_row )
{
  int nn=0;
  for ( nn=0; nn<cache_length; nn++ )
    {
      if ( bgo_cache[nn] )
	if (bgo_cache[nn]->getAppRow() == at_row && bgo_cache[nn]->getAppCol() == 0 )
	  return ( bgo_cache[nn] );
    }
  return NULL;
}


int capture_frame::DragStart ( int xpos, int ypos, int modifier_key )
{
  setDropStatus( False );
  bgo_frame *selectedBgo = (bgo_frame*)findBgo ( xpos, ypos );
  if ( selectedBgo )
    {
      int row = selectedBgo->getAppRow();
      int col = selectedBgo->getAppCol();
      if ( row == -1 )
	if ( selectedBgo->qualifyDragSelection( xpos, ypos ) == NO_RESIZE_ZONE )
	  {
	    if ( modifier_key & ControlMask )
	      local_gcm->change_window_cursor ( local_coord->swid, gcm_copy_cursor );
	    else local_gcm->change_window_cursor ( local_coord->swid, gcm_move_cursor );
	    setDragSource ( selectedBgo->getAppRow(), selectedBgo->getAppCol() );
	    setDropStatus( True );
	  }
    }
  return ( getDropStatus() );
}

#define SMODE_MOVE 0          // m2 alone
#define SMODE_MOVE_MERGE 1    // Shift+m2
#define SMODE_COPY_MERGE 2    // Ctrl+m2

void capture_frame::DropSiteUpdate ( int xpos, int ypos, int modifier_key  )
{
  bgo_frame *selectedBgo = NULL;
  int mode = SMODE_MOVE; // move
  //   fprintf ( stderr, "capture_frame::DropSiteUpdate ( %d, %d ),
  //         getDropStatus() = %d\n", xpos,  ypos, getDropStatus() );
  if ( getDropStatus() == True )
    {
      XUndefineCursor( local_gcm->get_display(), local_coord->swid );
      XFlush( local_gcm->get_display() );
      selectedBgo = (bgo_frame *)findBgo ( xpos, ypos );
      if ( selectedBgo )
	{
	  SharedMemory::lock shmLock;
	  int row = selectedBgo->getAppRow();
	  int col = selectedBgo->getAppCol();
	  int udrag_row = getDragSource(EV_DRAG_ROW);
	  int udrag_col = getDragSource(EV_DRAG_COL);
	  if ( modifier_key & ControlMask ) mode = SMODE_COPY_MERGE;
	  if ( modifier_key & ShiftMask ) mode = SMODE_MOVE_MERGE;

	  // talk to the user_setup object to make the changes
	    EVD_SetupDef  *us1 = get_user_setup();
	    if ( mode == SMODE_MOVE_MERGE )
	      {
		us1->MoveColumn ( udrag_col, col );
		us1->ProcessFilter(); // make the move visible
		pd_model *pmod = get_model();
		if (pmod)
		  pmod->post_filter(us1);
 	      }
	    else if ( mode == SMODE_COPY_MERGE )
	      {
#ifdef WTF
		  column_def *xcol = us1->get_col (udrag_col );
		  if (xcol)
		    {
		       column_def *ycol = xcol;
		       us1->insert ( col, ycol );
		    }
#endif
	      }

	  // fprintf ( stderr, "drag = %d, %d,  Drop = %d, %d,   mode = %d\n",
	  //   udrag_row, udrag_col, row, col, mode );
	}
      setDragSource ( -1, -1 );  // for drag and drop 1-6-94 VG
      setDropStatus ( False );
      //reload_data_source();  // number of rows may have changed
      update();
      //time_base->horz_scrollbar_to_current_stats();
      draw_list_str("cf::DropSiteUpdate");
    }
}

void capture_frame::startDragArea( int at_x, int at_y, int modifier_key ) // for resizing r/c 6-16-93 VG
{
   drag_mode = NO_RESIZE_ZONE;
   bgo_frame *target = findBgo( at_x, at_y );  // look for the bgo under the cursor
   if ( target )
     {
       if ( modifier_key & ShiftMask )
	 {
	   drag_mode = NO_RESIZE_ZONE;  // reset mode
	   return; // only has operations in other mode.
	 }

       drag_mode = target->reportResizeZone( at_x, at_y );  // find orientation

       if ( drag_mode == RIGHT_RESIZE_ZONE )
	 {
	   local_gcm->change_window_cursor ( local_coord->swid, gcm_hresize_cursor ); // 1-11-94 VG
	   old_drag_value = at_x;
	   drag_origin_pixel = at_x;
	   drag_origin_rc = target->getAppCol();
	   XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
		       at_x, 0, at_x, window_height );  // draw 1st drag line
	 }
       else if ( drag_mode == BOTTOM_RESIZE_ZONE ) // where going up and down...
	 {
	   local_gcm->change_window_cursor ( local_coord->swid, gcm_vresize_cursor );
	   old_drag_value = at_y;
	   drag_origin_pixel = at_y;
	   drag_origin_rc = target->getAppRow();
	   XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
		       0, at_y, window_width, at_y  );  // draw 1st drag line
	 }
     }
}

void capture_frame::mouse_double_click ( int , int )  // 89294
{
  xselect *epoint = NULL;
  pd_model *pmod = get_model();
  if (pmod)
    {
      epoint = pmod->get_edit_point();
      if (epoint)// find out what type column this is from the epoint
	{
	  if ( epoint->selecttype() == SEL_PIN_DATA ) // its pat alias data
	    {
	    }
	  if ( epoint->selecttype() == SEL_EVENT_DATA ) // its triggerref data
	    {
	    }
      if ( epoint->selecttype() == SEL_DSP_REFS_DATA ) // its dsp refs data
          {
          }
      else if ( epoint->selecttype() == SEL_RC_DATA ) // its possibly what we want
	    {
	      spawn_editor ( (EVD_SetupColTypes)epoint->coltype() );
	    }
	}
    }
}


void capture_frame::ox_events ( Widget dav, XtPointer lframe, XEvent *event )
{
  static int first_expose = False;

  capture_frame* frame = ( capture_frame*)lframe;
  bgo_frame *selectedBgo = NULL;
  bgo_frame *lastTh = NULL;
  static Time oldtime; // 11-3-93 VG
  Gcm *igcm = frame->get_gcm();
  // XRectangle Rc[1];
  Dimension width = 0, height = 0;
  static int an_x = 0, an_y = 0, la_x = 0, la_y = 0, dragon = 0; // for drag ops
  captureo_bgo *bgo1 = NULL;
  rowheader_bgo *bgo2 = NULL;
  capturea_bgo *bgo3 = NULL;
  static int64 start_time = 0, stop_time = 0; // for zooming, measuring

  switch ( event->type )
    {
    case Expose :
      if ( first_expose == False )
	{
	  if ( frame->get_local_coord() == NULL  )
	    {
	      frame->post_init();
	      first_expose = True;
	    }
	}

      do { ; } // to compress the expose events in the queue ??
      while ( XCheckWindowEvent( XtDisplay(dav), XtWindow(dav), ExposureMask, event) );
      frame->draw_list_str("cf::expose");

      break;

    case ConfigureNotify :
      {
	int prev_h = frame->getWindowHeight();
	int prev_w = frame->getWindowWidth();
	if ( event->xconfigure.width < prev_w || event->xconfigure.height < prev_h )
	  {
	    frame->clearWindow();
	    frame->setWindowExtents ( event->xconfigure.width, event->xconfigure.height, True );
	    frame->update();
	    frame->draw_list_str("cf::cn");
	  }
	else
	  {
	    frame->setWindowExtents ( event->xconfigure.width, event->xconfigure.height, True );
	    frame->update();
	  }
      }
    break;

    case ButtonPress:
      if ( event->xbutton.button == 1 )
	{     // do the  m1 + Shift | Control operation
	  if ( // event->xbutton.x > frame->getWidth(PIN_COL)  &&
	      ((event->xbutton.state & ShiftMask ) ||( event->xbutton.state & ControlMask ) ) )
	    {
	      lastTh = frame->getSelectedBgo(); // find if a bgo was previously selected.
	      if (lastTh )
		{
		  lastTh->setSelect(0);
		  lastTh->show();
		  frame->setAppSelect( -2,-2);
		}

	      if ( event->xbutton.x > frame->getWidth(PIN_COL) ) // only do this in the waveform area.
		{
		  // start measure or zoom operation
		  // make the y axis take the entire height of the screen....
		  an_x = event->xbutton.x;  // cache anchor point, etc
		  an_y = 0; // event->xbutton.y;
		  la_x = event->xbutton.x;
		  la_y = frame->getWindowHeight(); //   event->xbutton.y;
		  dragon = DRAG_ARMED; // armed for action on drag...
		  pd_view_control *viewx = frame->get_view();
		  if ( viewx )
		    start_time = viewx->get_sst()+((event->xbutton.x-frame->getWidth(PIN_COL)) * viewx->get_pt());
		}
	    }
	  else // normal m1 operations - defer to bgos.
	    {
	      dragon =  DRAG_DISARMED; // disarm drag feature on unmodified M1 click.
	      selectedBgo = (bgo_frame*)frame->findBgo ( event->xbutton.x, event->xbutton.y );
	      if ( selectedBgo )  // see if we have a bgo to select, for a variety of reasons.
		{
		  lastTh = frame->getSelectedBgo(); // find if a bgo was previously selected.
		  if (lastTh )
		    if ( lastTh != selectedBgo ) // if so, unselect it.
		      {
			lastTh->setSelect(0);
			lastTh->show();
		      }
		  if ( selectedBgo->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 777 ) //captureo_bgo
		    {
		      bgo1 = ( captureo_bgo*)selectedBgo;
		      bgo1->start_selection ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
		    }
		  else if ( selectedBgo->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 778 ) //capturea_bgo
		    {
		      bgo3 = (capturea_bgo *)selectedBgo;
		      bgo3->start_selection ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
		    }
 		  else if ( selectedBgo->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 780 ) // rowheader_bgo
 		    {
 		      bgo2 = (rowheader_bgo *)selectedBgo;
 		      bool bNeedUpdate = bgo2->start_selection ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
              if(bNeedUpdate)//AA.
              {
                ChangeHeader();//AA.
              }
 		    }

		  // selectedBgo->setSelect(1);   // try to set this BGO to selected
		  // selectedBgo->show();         // and process the real selected BGO
		  frame->setAppSelect( selectedBgo->getAppRow(), selectedBgo->getAppCol());

		  if ( DoubleClickAction(event->xbutton.time, oldtime, delta_click1) )  // simp edit 89294
                    {
		       frame->mouse_double_click( selectedBgo->getAppRow(), selectedBgo->getAppCol());
		    }
		}
	    }
	  oldtime = event->xbutton.time;  // collect double click info.
	}

      if ( event->xbutton.button == 2 )
	{ // DND support
	  int is_wacked = frame->DragStart ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
	  if ( is_wacked == False ) // else were resizing sumthin.
	    {
	      XRectangle Rbc[1];   // reset clipping rect so you can see the xor-line
	      Rbc[0].x = Rbc[0].y = 0;
	      Rbc[0].width = Rbc[0].height = 32000;
	      XSetClipRectangles( gcm->get_display(), (GC)gcm->get_GC(5), 0, 0, Rbc, 1, Unsorted );
	      frame->startDragArea( event->xbutton.x, event->xbutton.y, event->xbutton.state );
	    }
	}
      break;

    case LeaveNotify :
      {
	frame->DragCancel();
	frame->stopDragArea( event->xcrossing.x, event->xcrossing.y, event->xcrossing.state );
      }
    break;

    case ButtonRelease:
      if (event->xbutton.button == 1 )
	{
	  if ( event->xbutton.x > frame->getWidth(PIN_COL)
	       && ((event->xbutton.state & ShiftMask ) || ( event->xbutton.state & ControlMask ) )
	       )
	    {
	      if ( dragon == DRAG_INPROGRESS ) // a drag operation was in progress, stop it
		{
		  frame->draw_funky_box ( XtWindow(dav), an_x, an_y, la_x, la_y ); // undraw last
		  an_x = 0;
		  an_y= 0;
		  la_x= 0;
		  la_y= 0; // reset all values
		  dragon = DRAG_DISARMED;
		  // save current real time as stop time
		}
	      pd_view_control *viewx = frame->get_view();
	      if ( viewx )
		stop_time = viewx->get_sst()+((event->xbutton.x-frame->getWidth(PIN_COL))* viewx->get_pt());

	      if ( event->xbutton.state & ShiftMask) // retro - measure report
		{
		  static char buff_t[128];
		  pd_model *pmod =frame->get_model();
		  int64 tpp = frame->get_view()->get_pt();
		  if (pmod)
		    {
		      EVO_PatternDebug *pdo = pmod->get_patterndebug();
		      if (pdo)
			{
			  if (start_time < stop_time )
			    sprintf (buff_t, "Start=%sS, Stop=%sS, Delta=%sS, Freq=%sHz",
				     feng ( pdo->TicksToTime ( start_time )),
				     feng ( pdo->TicksToTime ( stop_time )),
				     feng ( pdo->TicksToTime (stop_time - start_time)),
				     feng ( 1.0/fabs(pdo->TicksToTime (stop_time-start_time) )));
			  else
			    sprintf (buff_t, "Start=%sS, Stop=%sS, Delta=%sS, Freq=%sHz",
				     feng ( pdo->TicksToTime ( stop_time )),
				     feng ( pdo->TicksToTime ( start_time )),
				     feng ( pdo->TicksToTime (start_time - stop_time) ),
				     feng ( 1.0/fabs( pdo->TicksToTime (start_time - stop_time) )) );
			  UpdateStatus (buff_t);
			}
		    }
		}
	      else if ( event->xbutton.state & ControlMask ) // retro zoom
		{
		  pd_controller *cx = frame->get_controller(); // get pointer to controller
		  if (cx)
		    cx->zoom_view ( frame->myself(), start_time, stop_time );
		}

	      start_time = 0;
	      stop_time = 0;

	    }
	  else
	    {
	      selectedBgo = frame->getSelectedBgo(); // find if a bgo was previously selected.
	      if (selectedBgo)
		{
 		    if ( selectedBgo->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 780 ) // rowheader_bgo
 		    {
 		      bgo2 = (rowheader_bgo *)selectedBgo;
 		      bgo2->end_selection ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
 		    }
		}
	    }
	}
      if ( event->xbutton.button == 2 )
        {
	  frame->DropSiteUpdate ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
	  frame->stopDragArea( event->xbutton.x, event->xbutton.y, event->xbutton.state );
        }
      break;


    case MotionNotify:
      if ( event->xmotion.state & Button1Mask )  // see if we got the right button
	{
	  if ( event->xbutton.x > frame->getWidth(PIN_COL)
	       && ((event->xbutton.state & ShiftMask ) || ( event->xbutton.state & ControlMask ) ) )
	    {
	      if ( dragon == DRAG_ARMED ) // check to see if we move more than tolerence
		{
		  if ( abs ( an_x - event->xmotion.x ) > DRAG_TOL || abs ( an_y - event->xmotion.y ) > DRAG_TOL )
		    {
		      dragon = DRAG_INPROGRESS; // we triggered it!
		      frame->draw_funky_box ( XtWindow(dav), an_x, an_y, la_x, la_y );
		      frame->draw_funky_box ( XtWindow(dav), an_x, an_y, event->xmotion.x, la_y ); //event->xmotion.y );
		      la_x = event->xmotion.x;
		      // la_y = event->xmotion.y;
		    }
		}
	      else if (dragon == DRAG_INPROGRESS )  // were in a drag situation, update it
		{
		  if ( la_x != event->xmotion.x || la_y != event->xmotion.y ) // do it on deltas.
		    {
		      frame->draw_funky_box ( XtWindow(dav), an_x, an_y, la_x, la_y );
		      frame->draw_funky_box ( XtWindow(dav), an_x, an_y, event->xmotion.x, la_y ); // event->xmotion.y );
		      la_x = event->xmotion.x;
		      //la_y = event->xmotion.y;
		    }
		}
	    }
	  else // normal m1 operations - defer to bgos.
	    {
	      selectedBgo = frame->getSelectedBgo(); // find if a bgo was previously selected.
	      if (selectedBgo)
		{
		  if ( selectedBgo->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 780 ) // rowheader_bgo
 		    {
 		      bgo2 = (rowheader_bgo *)selectedBgo;
 		      bgo2->modify_selection  (event->xmotion.x, event->xmotion.y, event->xbutton.state );
 		    }
		}
	    }
	}
      if ( event->xmotion.state & Button2Mask )
        {
	  frame->motionDragArea( event->xmotion.x, event->xmotion.y );
        }
      break;
    case KeyPress :
      {
	pd_controller *pdc = frame->get_controller(); // get pointer to controller
	if ( pdc )
	  {
	    // Insert key-event characters at the cursor or selection
	    // Complete the current entry and move the entry cell
	    pdc->selfInsertAP( frame, event, NULL, 0 );
	  }
      }
    break;
    }
}

void capture_frame::stuff_bgo ( bgo_frame *cellx )
{
  if ( cellx == NULL ) return;

  crow_item *cri = NULL;
  //int num_evs = 0;
  int rot_vsid = 0;
  int arow = cellx->getAppRow(); // lookup cell location
  int acol = cellx->getAppCol();
  const EVD_SetupPinrec_t *xpins = NULL;
  const EVD_SetupPinrec_t *ypins = NULL;

  //cout<<"stuff_bgo ("<<arow<<","<<acol<<")"<<endl;//AA.

  pd_model *pmod = get_model(); // we get if from the model
  if ( arow >= 0 && pmod ) // its a row header
  {
    EVD_SetupDef *us = pmod->get_user_setup(); // get the user setup object
    if ( us )
    {
      const EVD_SetupColumn_t *cdn = us->GetColumns(); // get the column def too
      cri = crows->get_crow( arow );
      if ( cri )
      {
        rot_vsid = cri->get_seg() % 6;
        cellx->setColors( rot_vsid + SEGP0_COLOR,0); // SEGW0_COLOR, 0 );// 131029 use dark theme color
        if ( cri->get_colt() == EVD_ShowPins )
        {
          xpins = cdn[cri->get_coli()].PinDef->GetPins();  // get the pindef pins, w/ errors folded in
          if ( acol == -1 ) // put in the name...
          {
            if (cri->get_bus() > 0 ) // do a bus header
            {
              if ( cdn[cri->get_coli()].Type == EVD_ShowPins )
                cellx->setName( cdn[cri->get_coli()].PinDef->BusName(cri->get_bus()));
              ypins = cdn[cri->get_coli()].PinDef->GetPins(False); // get flat pins
              if (ypins)
              {
                int pn=0, ibus=0, pnmax=0; // check all pins in the bus for fails...
                pnmax = cdn[cri->get_coli()].PinDef->NumPins(False);
                ibus = cri->get_bus(); // get the bus number
                for ( pn=0; pn<pnmax; pn++) // scan pindef for bus pins
                {
                  if ( ypins[pn].BusNum == ibus ) // is it my bus
                    if ( (ypins[pn].Attribute & EVD_AttrHasFail) > 0 ) // is this pin failing
                      ((rowheader_bgo*)(cellx))->set_fail_flag(True); // tag it.
                }
              }              
            }
            else // use simple pin name
            {
              cellx->setName( pmod->pinname ( cri->get_pin() ) );  // unpack_pins
              if ( xpins )
                if ( (xpins[cri->get_ucol()].Attribute & EVD_AttrHasFail) > 0 )
                  ((rowheader_bgo*)(cellx))->set_fail_flag(True);
            }
          }
          else if ( acol == 0 ) // do the stream visualization
          {
            // if ( crows->get_row_fetch(arow) < 1 ) // dont ask if we got the data
            //  {
            //cout << "arow =" <<arow<<endl;
            //if(arow == 11)//|| arow == 12)//|| arow == 13|| arow == 14)//AA.
            /*num_evs =*/ unpack_streams ( arow, (captureo_bgo *)cellx );//AA. why captureO_bgo * ?
            //  crows->set_row_fetch ( arow, num_evs ); // save results
            //  }
          }
        }
        else if ( cri->get_colt() == EVD_ShowEvent ) // MSC
        {
          if ( acol == -1 ) // put in the name...
            cellx->setName( pmod->get_triggerref_name (cri->get_ucol() ));
          else if ( acol == 0 ) // do the stream visualization
            unpack_header ( arow, (captureo_bgo *)cellx );
        }
        else
        {
          if ( acol == -1 ) // put in the name...
            cellx->setName( icolnames (cri->get_colt()) );
          else if ( acol == 0 ) // do the stream visualization
            unpack_header ( arow, (captureo_bgo *)cellx );
        }
      }
    }
  }
}

void capture_frame::goto_itime ( int64 value )
{
  sheet_view->set_sst(value); // convert sb value to start_time
  int pix_hi = getWindowWidth() - getWidth(-1);
  sheet_view->set_set ( sheet_view->get_sst() + ( pix_hi * sheet_view->get_pt()) ); // calc end time

  // fix the sb
  EVM_position_scrollbar ( sheet_view->get_widget(VCW_SB2), (int)( value / sheet_view->get_pt()), False ); // ????

  // tell the controller to fire...
  pd_controller *pdc = get_controller(); // get pointer to controller
  if ( pdc )
    {
      pdc->time_scrolled ( (orientation_frame*)this ); // ask the controller (nicely) to scroll me.
    }
}

// SPR 135236 MEM this function is responsible for adjusting the scrollbar vertically when
// pattern or vector frames scroll and the scrollbars are locked
void capture_frame::goto_ipin ( int coln, int pos, int cnt, int seg  )
{
  pd_controller *ptb = get_controller();

  int urange = crows->num_crows()+2; // how wide is the unfolded setup
  int crange = PCHAR_CAPTURE_HEIGHT; // The character height is a static number
  int curpos = getScrollRow(); // where is it now
  int new_pos = -1;

  if( pos < curpos )
  {
    if( pos < (crange/2) ) // its within (crange/2) of 0, move it to 0
    {
      new_pos = 0;
    }
    else
    { // its not within crange of 0, center it to pos + crange/2
      new_pos = pos - (crange/2);
      if(new_pos < 0 ) new_pos = 0;
    }
  }
  // 135236 2012-11-19 MEM made it >= to account for the difference between indices and counts
  else if( pos >= crange + curpos ) // to the right ??
  {
    if( pos > urange - (crange/2) ) // pos is within (crange/2) of urange, move it to urange-crange
    {
      new_pos = urange - crange;
    }
    else
    { // pos is not close to urange, move it to pos - crange/2
      new_pos = pos - (crange/2);  // 135236 2012-11-19 MEM move to encompass the actual position
      if( new_pos > (urange - crange ))
        new_pos = urange - crange;
    }
  }

  if(new_pos > -1 ) // we need to do something
  {
    ptb->scrollvalue_rc_view( myself(), new_pos );
    update_scrollbars();
  }
}

void capture_frame::scroll_itime ( int value )
{
  sheet_view->set_sst( value * sheet_view->get_pt()); // convert sb value to start_time
  int pix_wid = getWindowWidth() - getWidth(-1);
  sheet_view->set_set ( sheet_view->get_sst() + ( pix_wid * sheet_view->get_pt()) ); // calc end time
  // tell the controller to fire...

  pd_controller *pdc = get_controller(); // get pointer to controller
  if ( pdc )
    {
      pdc->time_scrolled( (orientation_frame*)this ); // ask the controller (nicely) to scroll me.
    }
}

void capture_frame::scroll_rc ( int value ) // scroll the non-time axis
{
  setScrollRow ( value );
}

int capture_frame::get_scroll_rc () // get scroll value for the non-time axis
{
  return getScrollRow();
}

void capture_frame::oscroll_vert(Widget, XtPointer, XmScrollBarCallbackStruct *call )
{
  pd_controller *ptb = get_controller();
  switch ( call->reason )
     {
     case XmCR_VALUE_CHANGED:
       {
       ptb->scrollvalue_rc_view( myself(), call->value );

         // SPR 135236 MEM Now go do whatever is locked to this scrollbar
         Widget scrollbar = sheet_view->get_widget(VCW_SB1);
         if (scrollbar)
         {
           // getting a relative scroll value because
           int max_scrollbar = 0;
           int slider_size = 0;
           XtVaGetValues ( scrollbar, XmNsliderSize, &slider_size, XmNmaximum, &max_scrollbar, NULL);
           double value = (double)call->value / (double)(max_scrollbar - slider_size);

           ptb->scroll_slaves (  myself(), value );
         }
       }

       break;
     default :
       break;
     }
}

void capture_frame::odrag_vert(Widget, XtPointer, XmScrollBarCallbackStruct *call )
{
  pd_controller *ptb = get_controller();
  switch ( call->reason )
     {
     case XmCR_DRAG :
       ptb->scrollvalue_rc_view( myself(), call->value );
       break;
     default :
       break;
     }
}

void capture_frame::oscroll_horz( Widget, XtPointer xptb, XmScrollBarCallbackStruct *call )
{
  capture_frame *sfx = ( capture_frame*)xptb;
  switch ( call->reason )
    {
    case XmCR_VALUE_CHANGED:
      sfx->scroll_itime ( call->value );
      break;
    default :
      break;
    }
}

void capture_frame::odrag_horz( Widget,  XtPointer xptb, XmScrollBarCallbackStruct *call)
{
  capture_frame *sfx = (capture_frame*)xptb;
  switch ( call->reason )
    {
    case XmCR_DRAG :
      {
	char buffx[1024], buffc[66];
	// can we get the context for segments to calc time/counts
	pd_model *pmod = sfx->get_model();
	int64 tpp = sfx->get_view()->get_pt();
	if (pmod)
	  {
	    EVO_PatternDebug *pdo = pmod->get_patterndebug();
	    if (pdo)
	      {
		EVD_PatDebugDataSet *eng0 = pmod->get_pattern_engine(0);
		if ( eng0 )
		  {
		    SharedMemory::lock shmLock; // needed because DVM patterns call GetName
		    int nn = 0, mseg = eng0->GetNumSlice();
		    for ( nn=0; nn<1024; nn++) buffx[nn] = '\0';
		    for ( nn=0; nn<66; nn++)buffc[nn] = '\0';
		    sprintf (buffx, "Time[%sS]", feng ( pdo->TicksToTime ( call->value * tpp )) );
		    EVD_SegInfo *esi = NULL;
		    for ( nn=0; nn<mseg; nn++)
		      {
			esi = eng0->GetSegInfoPtr(nn);
			if ( esi )
			  {
			    if ( eng0->GetNumCycles(nn) > 0 ) // lockup city if you dont check
			      {
				sprintf ( buffc," %s[%d] ",
					  eng0->GetDomainName(nn)?eng0->GetDomainName(nn):"",
					  esi->GetCycleNumber ( call->value * tpp )
					  );
				strcat ( buffx, buffc);
			      }
			  }
		      }
		  }
		else
		  {
		    sprintf (buffx, "time = %sS", feng ( pdo->TicksToTime ( call->value * tpp )) );
		  }
		UpdateStatus (buffx);
	      }
	  }
      }
    break;
    default :
      break;
    }
}

void capture_frame::update_scrollbars()
{
  int64 maxt = 0;

  pd_model *pmod = get_model();
  if ( pmod )
    {
      local_view_data *lvd = pmod->get_local_engine( myself() );   // sheet/engine instance number
      if (lvd)
	{
	  time_farm *tf = lvd->get_timefarm (0); // segmentnum ???
	  if (tf)
	    maxt = tf->get_max_time();
	}
    }

  int pix_hi = getWindowWidth() - getWidth(-1);
  int64 currentMax = maxt/sheet_view->get_pt() + pix_hi;

  int scrollbarMax = currentMax > SCROLL_MAX ? SCROLL_MAX : currentMax; // hnalband: SPR156546 - determine scroll bar maximum value.
  // max_time MUST be converted to pixels
  EVM_configure_scrollbar ( sheet_view->get_widget(VCW_SB2),
			    scrollbarMax, // max
			    pix_hi,    // slider
			    pix_hi/12, // step (arrow)
			    pix_hi  ); // page (trench)

  EVM_position_scrollbar ( sheet_view->get_widget(VCW_SB2), // refix start time
			   (int)(sheet_view->get_sst()/sheet_view->get_pt()), False );

  scroll_max = crows->num_crows()+2;
  scroll_page = 7; // or some other fantasitc formulae
  EVM_configure_scrollbar ( sheet_view->get_widget(VCW_SB1),
			    scroll_max,
			    scroll_page,
			    1,
			    scroll_page-1>0? scroll_page-1:1);

  EVM_position_scrollbar ( sheet_view->get_widget(VCW_SB1), // refix start time
			   (getScrollRow() >0) ? getScrollRow() : 0 , False );         // 7-8-04 VG

}

//to report col size changes to user setup
void capture_frame::stopDragArea( int current_x, int current_y, int )
{
  int target_size = 0, neighbor_size = 0;
  int peter_paul = False;
  pd_model *pmod = NULL;
  EVD_SetupDef *us = NULL;

  if (local_gcm == NULL ) return;
  if ( local_coord == NULL ) return;

  XUndefineCursor( local_gcm->get_display(), local_coord->swid ); // 1-11-94 VG
  XFlush( local_gcm->get_display() );

  if ( drag_mode == RIGHT_RESIZE_ZONE )  // only for changing header column width
    {
      XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
		  old_drag_value, 0, old_drag_value, window_height );  // draw old drag line
      if ( current_x > drag_origin_pixel ) //  shrink origin column, grow left column
	{
	  target_size = getWidth( drag_origin_rc ) + (current_x - drag_origin_pixel);  // get current col size
	  if (target_size + drag_origin_pixel - getWidth( drag_origin_rc) >= getWindowWidth())
	    target_size = getWidth( drag_origin_rc ) + (getWindowWidth() - drag_origin_pixel - 6);  // get current col size
	  else if (current_x >= getWindowWidth())
	    target_size = getWindowWidth() - 6; //don't allow the column to be bigger
	  // than the displayed window
	  if ( target_size < 6 ) target_size = 6;   // do min size check, no max !

	  pmod = get_model(); // update the ONE user_setup
	  if ( pmod )
	    {
	      pmod->change_gwidth (drag_origin_rc, target_size);
	    }
	  setWidth ( drag_origin_rc, target_size );  // change size
	}
      else  //  shrink left column, grow origin column
	{
	  target_size = getWidth( drag_origin_rc ) - (drag_origin_pixel - current_x);  // get current col size
	  if (target_size + drag_origin_pixel - getWidth( drag_origin_rc) >= getWindowWidth())
	    target_size = getWidth( drag_origin_rc ) + (getWindowWidth() - drag_origin_pixel - 6);  // get current col size
	  else if (current_x >= getWindowWidth())
	    target_size = getWindowWidth() - 6; //don't allow the column to be bigger
	  // than the displayed window
	  if ( target_size < 6 ) target_size = 6;   // do min size check, no max !

	  pmod = get_model(); // update the ONE user_setup
	  if ( pmod )
	    {
	      pmod->change_gwidth ( drag_origin_rc, target_size);
	    }
	  setWidth ( drag_origin_rc, target_size );  // change size
	}
      update();
      draw_list_str("cf::stopDragArea");   // change screen
    }
  else if ( drag_mode == BOTTOM_RESIZE_ZONE ) // change row heights....
    {
      XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
		  0, old_drag_value, window_width, old_drag_value );  // draw old drag line

      if ( current_y > drag_origin_pixel ) //  shrink origin column, grow left column
	{
	  target_size = getHeight( drag_origin_rc ) + (current_y - drag_origin_pixel);  // get current col size
	  if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
	  setHeight ( drag_origin_rc, target_size );  // change size
// 	  if ( drag_origin_rc == -1 ) // if its the header ...
// 	    {
// 	      pmod = get_model(); // update the ONE user_setup
// 	      if ( pmod )
// 		  pmod->change_gheight ( target_size );
// 	    }
	  update();
	  setWindowExtents ( getWindowWidth()+1, getWindowHeight() ); // make it fix itself
	}
      else  //  shrink left column, grow origin column
	{
	  target_size = getHeight( drag_origin_rc ) - (drag_origin_pixel - current_y);  // get current col size
	  if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
	  setHeight ( drag_origin_rc, target_size );  // change size
// 	  if ( drag_origin_rc == -1 ) // if its the header ...
// 	    {
// 	      pmod = get_model(); // update the ONE user_setup
// 	      if ( pmod )
// 		  pmod->change_gheight ( target_size );
// 	    }
	  update();
	  setWindowExtents ( getWindowWidth()+1, getWindowHeight() ); // make it fix itself
	}
//       update();
//       draw_list_str("cf::stopDragArea");  // change screen
    }
  else if ( drag_mode == LEFT_RESIZE_ZONE ) // unhandled resize op, just clean up
    {
      XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
		  old_drag_value, 0, old_drag_value, window_height );  // draw old drag line
    }
  else if ( drag_mode == TOP_RESIZE_ZONE ) // unhandled resize op, just clean up
    {
      XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
		  0, old_drag_value, window_width, old_drag_value  );  // draw old drag line
    }

  drag_mode = NO_RESIZE_ZONE;
  old_drag_value = 0;
  drag_origin_pixel = 0;
  drag_origin_rc = 0;
}

int capture_frame::to_pix ( int64 real_time ) // takes into account the start time
{
  // fprintf ( stderr, "to_pix ( %sS )\n", feng ( real_time ) );
  int xtime =(int)( ( real_time - sheet_view->get_sst() ) / sheet_view->get_pt() );
  if(xtime < 0) return -1;
  if(xtime > 10000) return 10000;
  return ( int(xtime) );
}


int capture_frame::unpack_streams ( int crow_row, captureo_bgo *bgo )   // unpack streams
{
  //cout<<"crow_row="<<crow_row<<endl;

  TR_DEBUG2 ( LWF_TOOL, BIT_20, 0,
	      "ENTER capture_frame::unpack_streams ( %d, %X )",
	      crow_row, bgo );

  int processed_events = 0;
  int unknown_events = 0;
  //int processed_streams = 0;
  //int stream_incomplete = 0;

  if ( bgo == NULL ) return processed_events;

  int numev, count = 0, max_strm = 0, strm = 0, xpix = 0/*, epix = 0*/;
  int render_color = 0, state_color=0, srtpix = 0, stppix = 0, clippix = 0, lcolor = 0;
  int top = 0, middle = 0, bottom = 0;
  int lo = bgo->yExt() - 6; // pre-calculate the wave extents
  int tri = bgo->yExt()/2;
  int hi = 4;
  int lo1 = lo - 1; // ric's wave type height differences 8-16-94 VG
  int tri1 = tri -1;
  int hi1 = hi + 1;
  int vsid = 0, mee = 0;
  int64 istart = sheet_view->get_sst(); // viewing window start, stop, cast in stone...
  int64 istop = sheet_view->get_set();
  UTL_StateType this_st, next_st;
  int first_ev = 0, last_ev = 0;
  char synth[2];
  const char *vdn = NULL;
  int chth = local_gcm->get_font_height(GCM_0) - 4;
  time_farm *tfn = NULL;
  local_view_data *ldn = NULL;
  int npin = 0, maxpin = 0;

  double scopehi = -1e-10, scopelo = 1e10, scoperes = 0.0; // 2-17-2000 EH add for analog waveform
  int startY = 0, endY = 0;  // 2-17-2000 EH add for analog waveform
  int last_startY = 0, last_endY = 0;
  int* bakcolors = NULL; // 117844 dsp send colors

  synth[1] = '\0';

  EVD_SetupDef *setupdef = NULL;
  EVD_PinInfo *data_source = NULL;
  EVD_SegInfo *seg_info = NULL;
  xselect *epoint = NULL;
  pd_model *pmod = get_model(); // we get if from the model
  crow_item* cx = crows->get_crow( crow_row );
  if ( cx && pmod ) // are we hooked up?
  {
    SharedMemory::lock shmLock; // our friend, mr. semaphore - is he needed???
    epoint = pmod->get_edit_point();  // get alias editing going
    setupdef = pmod->get_user_setup();
    vsid = cx->get_seg();    // get the virtual segment ?
    mee = bgo->get_parent()->myself(); // get engine instance number
    tfn = pmod->get_seg_timefarm ( mee, cx->get_seg() );
    ldn = pmod->get_local_engine(mee); // needed to get frame time check
    maxpin = cx->get_num_pins();
    //processed_streams = cx->get_scon();
    //      cx->reset_needs_sdat(); // clear its need to refetch data

    int64 gmp = pmod->get_min_period();//AA.

    const EVD_BaseStream *local_stream = NULL;
    const EVD_DriveStruct *drv = NULL;
    const EVD_DriveStruct *drv_r = NULL, *drvTemp = NULL;//AA.
    const EVD_CompareStruct *cmp = NULL;
    const EVD_ResponseStruct  *res = NULL;
    const EVD_ScopeStruct *sco = NULL;
    const EVD_BaseStream **streams = NULL;
    EVD_StreamPtrArray stream_box;

    //cout<<"maxpin="<<maxpin<<endl;
    int64 rlTime;

    for ( npin = 0; npin<maxpin; npin++) // do all the pins in this row
    {
      if ( cx->get_pin(npin) > -1 )
      {
        data_source = pmod->get_pininfo (mee, vsid, cx->get_pin(npin)); // this will fail for buses ?
        seg_info = pmod->get_seginfo (mee, vsid );
        if ( data_source && seg_info && setupdef )   // are we hooked up?
        {
          // SPR 155421
          int iRatio = 1;
          //int iRatio = data_source->GetPinDataRatio(); //AA.
          //iRatio = 2;//temporary
          //const char* pinName = data_source->GetPinName();
          //cout << " pinName: " << pinName <<
          //  " ratio: " << iRatio <<
          //  endl;



          seg_info->GetStreamPtrArray ( cx->get_pin(npin), stream_box );
          streams = stream_box.GetStreamsConst();
          max_strm = stream_box.NumStreams();      // num of streams

          TR_DEBUG4 (LWF_TOOL, BIT_1, 0,  "unpack_streams ( %d, %X ) %d streams for pgid %d",
                     crow_row, bgo, max_strm, cx->get_pin(npin) );

          //cout<<"max_strm="<<max_strm<<endl;

          if (setupdef->GetGlobalDMode() == EVD_DisplayWaveform
              || setupdef->GetGlobalDMode() == EVD_DisplayWaveformAlias ) // draw waves
          {
            for ( strm=0; strm<max_strm; strm++)  // loop thru them
            {
              local_stream = streams[strm]; // get it
              if (local_stream)
                if (   ((cx->get_scon() & SC_MDRV) && (local_stream->GetType()==EVD_DriveStreamType)  )
                       || ((cx->get_scon() & SC_MCMP) && (local_stream->GetType()==EVD_CompareStreamType) )
                       || ((cx->get_scon() & SC_MRES) && (local_stream->GetType()==EVD_ResponseStreamType) )
                       || ((cx->get_scon() & SC_MSCO) && (local_stream->GetType()==EVD_ScopeStreamType) ) )
                {
                  numev = local_stream->GetNumEvents();  // how many we have to consider
                  // processed_events += numev;

                  if (!local_stream->GetDone()) // this row has streams that are incomplete
                  {
                    crows->set_row_fetch(crow_row); // revisit it, until they are there.
                    //stream_incomplete = 1;
                  }

                  if ( numev > 0 ) // && ( tr_sp->hwp_to_hw && local_stream->GetDone()))
                  {
                    switch ( local_stream->GetType() ) /// setup colors to use, cell drawing sizes
                    {
                    case EVD_DriveStreamType :
                      drv = local_stream->GetDriveArray();
                      //cout<<"local_stream->GetDriveArray()="<<drv<<" numev="<<numev<<endl;


                      render_color = G_DRIVE;
                      top = hi;
                      middle = tri;
                      bottom = lo;
                      //fprintf ( stderr, "unpack_streams (%d,%X) Drive ev[%d]", crow_row, bgo, numev );
                      TR_DEBUG3 (LWF_TOOL, BIT_2, 0,  "unpack_streams (%d,%X) Drive ev[%d]",
                                 crow_row, bgo,  numev );

                      break;
                    case EVD_CompareStreamType :
                      cmp = local_stream->GetCompareArray();
                      // local_stream->DebugDump_dbg ();
                      render_color = G_COMPARE;
                      top = hi;
                      middle = tri;
                      bottom = lo;
                      // fprintf ( stderr, "unpack_streams (%d,%X) Compare ev[%d] ", crow_row, bgo, numev );
                      TR_DEBUG3 (LWF_TOOL, BIT_2, 0,  "unpack_streams (%d,%X) Compare ev[%d]",
                                 crow_row, bgo, numev );
                      break;
                    case EVD_ResponseStreamType : // EVW_WFCResponse like drive
                      res = local_stream->GetResponseArray();
                      render_color = G_RESPONSE;
                      middle = tri+1; // middle = tri++; causes "furry" tristare lines in busses.
                      bottom = lo1;
                      top = hi1;
                      // fprintf ( stderr, "unpack_streams(%d,%X) Resp ev[%d]", crow_row, bgo, numev );
                      TR_DEBUG3 (LWF_TOOL, BIT_2, 0,  "unpack_streams (%d,%X) Resp ev[%d]",
                                 crow_row, bgo, numev );
                      break;
                    case EVD_ScopeStreamType : //EVW_WFCAnalogWaveform // new Scope function
                      sco = local_stream->GetScopeArray();
                      render_color = G_SCOPE; // use Expect color now... // GCM_WHITE;
                      // get Level's resolution, Lowest, and Highest
                      scoperes = local_stream->GetStreamResolution ();  // (LevelHi - LevelLo) / (Steps -1)
                      if (scopehi < local_stream->GetStreamHigh () + scoperes/2)
                        scopehi = local_stream->GetStreamHigh () + scoperes/2;
                      if (scopelo > local_stream->GetStreamLow () - scoperes/2)
                        scopelo = local_stream->GetStreamLow () - scoperes/2; // Possible LOWest sample
                      last_startY = 9999;
                      last_endY = -1;
                      //fprintf ( stderr, "unpack_streams(%d,%X) Sco ev[%d]", crow_row, bgo, numev );
                      break;
                    default : // new types like analog waveforms
                      render_color = GCM_WHITE;
                      break;
                    }

                    xpix = to_pix (istart); /// viewing window start, stop, cast in stone...
                    //epix = to_pix (istop);

                    // find whats visible...
                    first_ev = local_stream->FindEvent( istart, EVW_WF_BACKWARD ); // pre 1st event
                    last_ev = local_stream->FindEvent(istop); // post last event
                    //cout<<"first_ev="<<first_ev<<"last_ev="<<last_ev<<endl;;


                    if ( last_ev == numev-1 ) // were past the events
                    {
                      if ( first_ev == -1 ) first_ev = last_ev;
                    }

                    if ( local_stream->GetType() != EVD_CompareStreamType )              // for all the contigious event streams
                    {
                      first_ev --;
                      last_ev++;  // draw more events, because you never know...
                      if ( last_ev > numev ) last_ev = numev;
                    }

                    if ( first_ev < 0 ) first_ev = 0;
                    if ( last_ev < first_ev ) last_ev = first_ev + 1;

                    //fprintf ( stderr, " as %d to %d\n", first_ev, last_ev );
                    TR_DEBUG4 (LWF_TOOL, BIT_3, 0,  "unpack_streams (%d,%X) draw as %d to %d ",
                               crow_row, bgo, first_ev, last_ev );


                      // send out the events.
                      //cout<<"first_ev="<<first_ev<<", last_ev="<<last_ev<<endl;
                      int last_ev_r = last_ev*iRatio;
                      last_ev = last_ev*iRatio;
                      for ( count = first_ev; count < last_ev; count++ )//AA.
                      {
                        int64 start_time = local_stream->GetEventTime(count);
                        int64 stop_time  = local_stream->GetEventTime(count+1);

                        //cout<<"count="<<count<<" start_time="<<start_time<<", stop_time="<<stop_time<<endl;

                        rlTime = start_time / iRatio;
                        srtpix = to_pix (rlTime);
                        rlTime = stop_time / iRatio;
                        stppix = to_pix (rlTime);


                        if ( count+2 < numev ) // text clipping, clips to next event
                        {
                          rlTime = local_stream->GetEventTime(count+2);
                          rlTime = rlTime/iRatio;
                          clippix = to_pix ( rlTime ) - srtpix;
                        }
                        else
                          clippix = stppix;

                        if ( stppix < srtpix )  // (Bob) Huston, we have a problem.  6-9-97 VG                      // this fixed a problem reported by Mark Deome
                        {
                          stppix = srtpix+1;  // LTXtr11550 Last capture event display is incorrect.
                        }

                        switch ( local_stream->GetType() ) /// setup colors to use, cell drawing sizes
                        {
                        case EVD_DriveStreamType :
                          //cout<<"EVD_DriveStreamType"<<endl;
                          render_color = G_DRIVE;
                          this_st = dtowfs ( drv[count] );
                          if ( this_st == UTL_FIRST_STATE /*EVD_D_PERIOD_MARK*/ ) unknown_events++;
                          next_st = dtowfs ( drv[count+1]);
                          processed_events ++;
                          break;
                        case EVD_CompareStreamType :
                          //cout<<"EVD_CompareStreamType"<<endl;
                          render_color = G_COMPARE;
                          this_st = ctowfs ( cmp[count] );
                          if ( this_st == UTL_FIRST_STATE /*EVD_C_PERIOD_MARK*/ ) unknown_events++;
                          next_st = ctowfs ( cmp[count+1] );
                          if ( cmp[count].Failed ) render_color = 6; // failed
                          processed_events ++;
                          break;
                        case EVD_ResponseStreamType :
                          //cout<<"EVD_ResponseStreamType"<<endl;
                          render_color = G_RESPONSE;
                          this_st = rtowfs ( res[count] );
                          if ( this_st == UTL_NO_STATE /*EVD_R_ERROR*/ ) unknown_events++;
                          next_st = rtowfs ( res[count+1]);
                          processed_events ++;
                          break;
                        case EVD_ScopeStreamType :
                          //cout<<"EVD_ScopeStreamType"<<endl;
                          render_color = G_SCOPE;
                          processed_events ++;
                          break;
                        }

                            if ( local_stream->GetType() != EVD_ScopeStreamType ) // do period line coloring, post event translation
                            {
                              if ( this_st == UTL_PERIOD_MARK )
                              {
                                if ( ldn )
                                {
                                  rlTime = local_stream->GetEventTime(count);
                                  rlTime = rlTime/iRatio;
                                  if ( ldn->is_time_a_frame (rlTime) )
                                    render_color = 23; // a frame line
                                  // else if ( tfn->get_flag(ndx) & CF_BIT2 )
                                  //   render_color = 6; // a fail count
                                  else
                                    render_color = 13; // regular line
                                }
                              }

                                draw_state ( bgo, this_st,  // draw the wavegen predefined waveshapes
                                             srtpix, stppix,
                                             top, middle, bottom,
                                             render_color );  //last_cell.IsFail() ? 6 : render_color );


                              draw_transition ( bgo,
                                                this_st,
                                                next_st,
                                                stppix, top, middle, bottom,
                                                render_color, stppix-srtpix );
                            } // if not scope drawing
                            else
                            {
                              // draw a straight line between 2 events based on time and levels
                              boolean drawing = FALSE;
                              startY = (int) (bgo->yExt() - 1 - (bgo->yExt()-2)
                                              *(sco[count].Event-scopelo)/(scopehi-scopelo));
                              endY = (int) (bgo->yExt() - 1 - (bgo->yExt()-2)
                                            *(sco[count+1].Event-scopelo)/(scopehi-scopelo));

                              if (srtpix == stppix)
                              {
                                if (startY < endY)
                                {
                                  if (last_startY > startY)
                                  {
                                    drawing = TRUE;
                                    last_startY = startY;
                                  }
                                  if (last_endY < endY)
                                  {
                                    drawing = TRUE;
                                    last_endY = endY;
                                  }
                                }
                                else
                                {
                                  if (last_startY > endY)
                                  {
                                    drawing = TRUE;
                                    last_startY = endY;
                                  }
                                  if (last_endY < startY)
                                  {
                                    drawing = TRUE;
                                    last_endY = startY;
                                  }
                                }
                              }
                              else
                              {
                                drawing = TRUE;
                                last_startY = 9999;
                                last_endY = -1;
                              }

                              if (drawing && count < numev-1)
                                bgo->add_line(render_color, False, srtpix, startY, stppix, endY);

                            } // if scope drawing


                      } // for events
                      //cout<<"sheet_view->get_sst()="<<sheet_view->get_sst()<<endl;
                  }// if numev
                } // if local stream
            } // for stream
          }// for draw waves


          if ( tfn ) // draw the alias chars... and selection point
          {/**/
            if ( (setupdef->GetGlobalDMode() >= EVD_DisplayAlias)
                 && (cx->get_scon() & SC_MDRV))  // show aliases in drive row
            {
              if ( cx->get_bus() == 0 || ( cx->get_bus() > 0 && npin == 0 ) ) // single pin, or 1st bus pin
              {
                xpix = to_pix (istart); /// viewing window start, stop, cast in stone...
                //epix = to_pix (istop);
                numev = tfn->get_num(); // how many cycles we got
                vdn = data_source->GetPinData(); // this returns RELATIVE indexes!!!
                for ( count = 0; count <= numev; count++ )  // count it up.
                {
                  render_color = SEGW0_COLOR + ( vsid % 6 );  // color per header! weeeee // 7; // 16;
                  srtpix = tfn->get_start_pix(count);
                  stppix = tfn->get_stop_pix(count);
                  clippix = stppix;

                  if ( pmod->get_editable(mee, cx->get_seg(), count) < 2 )
                    render_color = G_RPT; // 89294 7-26-04

                  //determine if its failed here, genius.

                  if ( cx->get_bus() == 0 && vdn )
                  {
                    synth[0] = vdn[count];  // may be multiple chars for a bus.
                    draw_htext ( bgo, (char*)synth,
                                 render_color, chth*1, xpix, srtpix, clippix );
                  }
                  else if ( cx->get_bus() > 0 )
                  {
                    unfolded_pindef *upc = pmod->get_fpindef ( cx->get_coli() );
                    if ( upc )
                    {
                      int pnum = upc->get_index_for_pgid ( cx->get_pin() );
                      char *busya = pmod->get_bus ( mee, cx->get_seg(), count,
                                                    upc->get_bus_pins(pnum),
                                                    upc->get_bus_npins(pnum) );
                      if (busya)
                        draw_htext ( bgo, busya,
                                     render_color, chth*1, xpix, srtpix, clippix );
                    }
                  }
                } // vector count
              } // single pin or 1st pin in bus
            } // show alias char(s)
          /**/} // if timefarm
        } // if datasource ( evd_pininfo)
      } //pgid > -1
    } // if npins

    if ( tfn ) // draw selection point
    {/**/
      numev = tfn->get_num(); // how many cycles we got
      for ( count = 0; count <= numev; count++ )  // count it up.
      {
        lcolor = pmod->get_uc_bcolor( mee, cx->get_coli(), count, cx->get_ucol() );

        if (epoint)                                 //  precidence than fail -or blendm
        {
          if ( epoint->selecttype() == SEL_PIN_DATA          // its pat alias data
               && epoint->colnumber() == cx->get_coli()      // match setupdef col
               && epoint->start_char() == cx->get_ucol() // match ufpd col
               && epoint->start_count() == tfn->get_count(count) // match count
               && epoint->start_pid() == cx->get_pin(0)      // match pid -is this relevant?
               && epoint->segment() == cx->get_seg()         // check segment - is this necessary with the colnum?
             )
          {
            if ( lcolor == G_FAIL ) //failed and selected! this wont happen, its collected below!
            {
              lcolor = G_SELFAIL; // morph into selected fail
            }
            else if ( lcolor == G_DSPSEND ) //117844 watchout for DSPSEND
              lcolor = G_SELDSP;
            else if ( lcolor == G_REGSEND ) //117844 watchout for REGSEND
              lcolor = G_SELREG;
            else
              lcolor = G_CSELECT; // its a regular select

            // fprintf ( stderr, "found cview epoint at %d %d\n", crow_row, tfn->get_count(count) );
            TR_DEBUG4 (LWF_TOOL, BIT_4, 0,  "unpack_streams (%d,%X) found cview epoint at %d %d",
                       crow_row, bgo, crow_row, tfn->get_count(count) );

          }
          else if ( lcolor < G_DSPSEND )
            lcolor = 0;
        }

        if (lcolor > 0) // background rect is required...
        {
          srtpix = tfn->get_start_pix(count);
          stppix = tfn->get_stop_pix(count);
          if ( tfn->get_flag(count) & CF_BIT2 ) // failing count
          {
            if ( lcolor == G_CSELECT ) lcolor = G_SELFAIL; // is selected, merge fail+select
            else lcolor = G_FAIL; // its dead jim.
          }

          bgo->add_frect ( lcolor, // int color,
                           False,  // int dash,
                           srtpix+1,   // int x1,
                           0, // y1,
                           stppix-1,// int x2
                           bgo->yExt()-2 ); // y2
        }
      } // for tf event count
    /**/} // if tf
  } // if cx

  /*
  fprintf(stderr, "Measured %dmS for unpack_streams(%d, 0x%X) for %d/%d events 0x%X si %d\n", ((istopt.time - istartt.time)*1000) + (istopt.millitm - istartt.millitm), crow_row, bgo, processed_events,unknown_events,processed_streams, stream_incomplete );
  */

  return processed_events;
}



EVD_PinInfo* capture_frame::getPinInfo(p_head *ph1 )//AA
{
  EVD_PinInfo* pInfo = NULL;
  pd_model *pmod = get_model();
  if( ph1 != NULL && pmod != NULL)
  {
    int mee = myself(); // get engine instance number
    EVD_PatDebugDataSet *eng0 = pmod->get_pattern_engine(mee);//AA.
    if (eng0 != NULL)
    {
      int SegId = ph1->get_seg();
      EVD_SegInfo *segInfo = eng0->GetSegInfoPtr(SegId);
      if (segInfo != NULL)
      {
        EV_Pgid pgid = ph1->get_pgid();
        EVD_PinInfo* pin_info = segInfo->GetPinInfoPtr(pgid);
        pInfo = pin_info;
      }
    }
  }

  return pInfo;
}

void capture_frame::unpack_header ( int crow_row, captureo_bgo *bgo )
{
  TR_DEBUG2 ( LWF_TOOL, BIT_20, 0,"ENTER capture_frame::unpack_dlog_row ( %d, %X )",
              crow_row, bgo );

  //cout <<"unpack_header: crow_row ="<<crow_row<<"captureo_bgo="<<bgo<<endl;

  if ( bgo == NULL ) return;
  float this_time = 0.0, last_time = 0.0;
  int numev = 0, count = 0, max_strm = 0, strm = 0, xpix = 0/*, epix = 0*/;
  int any_visuals = False, profiler_flag = False;
  int waiting = False, wtime = 0, whandle = 0, wclip = 0; // for the profiler delayed window algorithm 3-31-97 VG
  int render_color = 0, state_color=0, srtpix = 0, stppix = 0, clippix = 0;
  int top = 0, middle = 0, bottom = 0;
  int lo = bgo->yExt() - 6; // pre-calculate the wave extents
  int tri = bgo->yExt()/2;
  int hi = 4;
  int lo1 = lo - 1; // ric's wave type height differences 8-16-94 VG
  int tri1 = tri -1;
  int hi1 = hi + 1;
  int startY = 0, endY = 0;     // 2-17-2000 EH add for analog waveform
  int last_startY = 0, last_endY = 0;
  int hrender_width = 0, /*tghtw = 0,*/ header_pseudo_start = 0; // for uncluttering header display.
  int vsid = 0;
  int64 istart = sheet_view->get_sst(); // viewing window start, stop, cast in stone...
  int64 istop = sheet_view->get_set(); // time_base->app_stop_time();
  int num_strs = 0, chth = local_gcm->get_font_height( GCM_0 ) - 4;
  int mee = 0; // which frame instance are we (and subsequently, our engine index)
  int show_only_1_pat = 0, bg_color= 0;
  int is_thinned = 0, thin[5]; // for dynamic label thinning
  int draw_full = 0;
  const char *cycletext = NULL;
  EVO_PatternDebug *pdo = NULL;
  const EVD_FailData *fd1 = NULL;

  // header extraction
  pd_model *pmod = get_model(); // we get if from the model
  time_farm *tfn = NULL;

  if ( pmod )
  {
    pdo = pmod->get_patterndebug();
    if ( pdo )
      fd1 = pdo->GetFailData(); // we need the fail object to color failed cycles
  }

  crow_item* cx = crows->get_crow( crow_row );
  if ( cx ) // are we hooked up?
  {
    mee = bgo->get_parent()->myself(); // get engine instance number
    tfn = pmod->get_seg_timefarm (mee, cx->get_seg() ); // get the times of the visible cycles?
    if ( tfn ) // do we have a packed time farm?
    {
/**/ //AA.
      p_head& phead_1 = pmod->get_selected_pin_1();
      EVD_PinInfo* pin_info = NULL;
      {
        SharedMemory::lock shmLock;
        pin_info = getPinInfo(&phead_1);//AA.
        if(pin_info == NULL)
        {
          return;
        }
      }
      // SPR 155421
      //int iRatio = pin_info->GetPinDataRatio();
      int iRatio = 1;
/**/
      ///  tfn->DebugDump();
      numev = tfn->get_num(); // how many we have to consider
/**/
      int pin_num_cycles = numev * iRatio;//AA.
      int pI = phead_1.get_index();//AA.//get_pgid()?
/**/
      vsid = cx->get_seg();
      if ( vsid > -1 ) /// setup colors to use
        render_color = get_contrasting_fg(bg_color) + (vsid % 6);  // color the header text
      else render_color = 7;
      top = 0;
      middle = tri;
      bottom = bgo->yExt();

      // if we are displaying a lot of cycles, say > 10, then start thinning header strings
      // take and add the width of the 1st and last strings (if the exist), /2 and
      //  /window width to see how many would fit. it should fall into a 3/2/1 label
      // frequency ( in addition to the 1st and last labels ) and turn off the label
      // clipping too
      if ( numev > 15 )
      {
        int half = numev / 2;
        thin[0] = 0;  // if the cycle starts before the start time, label cycle 1 instead
        if ((tfn->get_stop_pix(0) - tfn->get_start_pix(0)) < (tfn->get_stop_pix(1) - tfn->get_start_pix(1)))
          thin[0] = 1;
        thin[1] = half/2;                     // do we have that info???
        thin[2] = half;
        thin[3] = half + (half/2);
        thin[4] = (int) (numev - (numev * 0.045)); // if this will be mostly off screen, move to numev-2.
        is_thinned = 1;
      }

      //  SharedMemory::lock shmLock; // our friend, mr. semaphore - is he needed???

      xpix = to_pix (istart);  /// viewing window start, stop, cast in stone...
      //epix = to_pix (istop);

      //// hrender_width = 0; // reset per header stream, for uncluttering header display.

      for ( count=0; count < pin_num_cycles; count++)//AA.
      //for ( count = 0; count <= numev; count++ )  // count it up. //commented by //AA.
      {
        int count_1 = count/iRatio;//AA.

        bg_color = 0;
        srtpix = tfn->get_start_pix(count_1);
        stppix = tfn->get_stop_pix(count_1);

        int spix = tfn->get_start_pin_pix(pI, count, iRatio);//AA.
        int epix = tfn->get_stop_pin_pix (pI, count, iRatio);//AA.
        int tpix = tfn->get_text_pin_pix (pI, count, iRatio);//AA.
                                                             //

        srtpix = spix;
        stppix = epix;

        // collect_max_time (last_cell.GetTime() ) ; // build up max_time on the fly
// 	      if ( count+2 < numev ) // text clipping, clips to next event
// 		{
// 		  clip_cell = data_source->GetEvent(count+2);
// 		  clippix = to_pix ( clip_cell.GetTime() ) - srtpix ;
// 		}
        // else

        if ( is_thinned == 1 )  // for thinned labels we don't clip as much
          clippix = getWidth(0) / 6; //5;
        else
          clippix = stppix - 1;

        if ( stppix < srtpix )  // (Bob) Huston, we have a problem.  6-9-97 VG                      // this fixed a problem reported by Mark Deome
        {
          stppix = srtpix+1;  // LTXtr11550 Last capture event display is incorrect.
        }

        if ( chth < (CHTH/2) )
          chth = CHTH /2;
        // here's a question - do we fish the info out of the event
        // or go thus the wfdatalog api using the event number as the
        // ccyle_idx ??? lets try the wfdlg api 1st....

        // were going to deviate from the norm here, because the header streams act a little
        // different than everything else in relation to the state time. As a size/cost
        // saving of the events, the header states encode the period values in the state
        // time, where normally the absolute time would be, we now generate these values
        // when I first see the header stream, and we can use these values now.

        // header_pseudo_start = 0; // for uncluttering header display.
        //    clippix = 100000; // stppix-srtpix;
        // clippix = seg_cycle_clip  (vsid, count, get_time_per_pixel() ); // cycle clip range

        // check to see if the selection point is here...
        xselect *epoint = pmod->get_edit_point();
        if (epoint)  // select ALL similar col types, if not EVD_ShowEvent
        {
          if ( epoint->selecttype() == SEL_RC_DATA
               && epoint->segment() == cx->get_seg()
               && epoint->colnumber() == cx->get_coli()
               && epoint->start_count() == tfn->get_pin_count(pI, count) //tfn->get_count(count) //AA.
             )
          {
            bg_color = G_CSELECT; // its selected
          }
          else // for EVD_ShowEvent, only select trig rows, but if multiples, select them
            if ( epoint->selecttype() == SEL_EVENT_DATA
                 && epoint->segment() == cx->get_seg()
                 && epoint->colnumber() == cx->get_coli()
                 && epoint->start_char() == cx->get_ucol ()
                 && epoint->start_count() == tfn->get_pin_count(pI, count) //tfn->get_count(count) //AA.
               )
          {
            bg_color = G_CSELECT; // its selected
          }
          else if (epoint->selecttype() == SEL_DSP_REFS_DATA
                   && epoint->segment() == cx->get_seg()
                   && epoint->colnumber() == cx->get_coli()
                   && epoint->start_char() == cx->get_ucol ()
                   && epoint->start_count() == tfn->get_pin_count(pI, count) //tfn->get_count(count) //AA.
                   )
          {
            bg_color = G_CSELECT; // its selected
          }
        }

        if ( cx->get_colt() == EVD_ShowVector // uneditable columns
             || cx->get_colt() == EVD_ShowPeriod
             || cx->get_colt() == EVD_ShowCTime // 89294
             || cx->get_colt() == EVD_ShowCount
             || cx->get_colt() == EVD_ShowPatName
             || cx->get_colt() == EVD_ShowEVOLine )
        {
          bg_color = G_COLRO; // ro-col color
        }

        // check for errors here, override ro color if necessary, and merge color if selected
        if ( fd1 )
        {
          // lookup in timefarm if this is a failing count
          if ( tfn->get_pin_flag(pI, count, iRatio) & CF_BIT2 ) // failing count
          {
            if ( bg_color == G_CSELECT ) // if were at the select point
              bg_color = G_SELFAIL;  // show merged color
            else  bg_color = G_FAIL;
          }
        }

        if ( bg_color > 0 )
        {
          bgo->add_frect ( bg_color,  // int color,
                           False,     // int dash,
                           srtpix,    // int x1,
                           0,         // y1,
                           stppix,    // int x2
                           bgo->yExt()-2 ); // y2

          //cout<<"capture_frame::unpack_header:bgo->add_frect("<<srtpix<<","<<0<<","<<stppix<<","<<bgo->yExt()-2<<")" <<endl;
        }

        state_color = 7;

        // check to see if this text will be clipped ... upon
        //// if ( srtpix >= xpix + header_pseudo_start )
        {
          //// header_pseudo_start = srtpix;

          if ( vsid > -1 )
            render_color = get_contrasting_fg(bg_color) + (vsid % 6);  // color the header text
          else render_color = 7;

          if ( is_thinned == 0     /// labels are not thinned
               || cx->get_colt() == EVD_ShowPatName // pat name does its own thing
               || (is_thinned == 1              // labels are to be thinned
                   && ( count == thin[0]        // 1st viewable
                        || count == thin[1]     // 1/4th label
                        || count == thin[2]     // 1/2 label
                        || count == thin[3]     // 3/4ths label
                        || count == thin[4]))   // last viewable label
             )
            draw_full = 2; // draw the full text for this cycle
          else
            draw_full = 1; // if there is something there, only draw a marker

          if ( stppix - srtpix < 8  && draw_full == 1) draw_full = 0; // just stop drawing

          switch ( cx->get_colt() ) // and fill the stream...
          {
          case EVD_NoColumnType : break;
          case EVD_ShowPins  : break;
          case EVD_ShowVector :
            if ( draw_full == 2 )
              /*tghtw =*/ draw_htext ( bgo, pmod->get_tindex (mee, cx->get_seg(), count_1),
                                   render_color, chth*1, xpix, srtpix, clippix );
            break;
          case EVD_ShowPeriod :
            if ( draw_full == 2 )
              /*tghtw =*/ draw_htext ( bgo, pmod->get_tperiod (mee, cx->get_seg(), count_1),
                                   render_color, chth*1, xpix, srtpix, clippix );
            break;
          case EVD_ShowCTime : // 89294
            if ( draw_full == 2 )
              /*tghtw =*/ draw_htext ( bgo, pmod->get_ctime(mee, cx->get_seg(), count_1),
                                   render_color, chth*1, xpix, srtpix, clippix );
            break;
          case EVD_ShowLabel :
            {
              if ( pmod->get_editable(mee, cx->get_seg(), count_1) < 2 )
                render_color = G_RPT; // 89294

              if ( draw_full == 2 )
                /*tghtw =*/ draw_htext ( bgo, pmod->get_label(mee, cx->get_seg(), count_1),
                                     render_color, chth*1, xpix, srtpix, clippix );
              else if ( draw_full == 1 ) // indicate we have data at this cycle (maybe)                        // but only show a inoffensive marker.
              {
                if ( cycletext = pmod->get_label(mee, cx->get_seg(), count_1) ) // anyone there?
                  if ( strlen(cycletext) > 0 ) // is it real?
                    /*tghtw =*/ draw_htext ( bgo, "~", G_BORDER, chth*1, xpix, srtpix, clippix );
              }
            }
            break;
          case EVD_ShowWFTRef :
            {
              if ( pmod->get_editable(mee, cx->get_seg(), count_1) < 2 )
                render_color = G_RPT; // 89294

              if ( draw_full == 2 )
                /*tghtw =*/ draw_htext ( bgo, pmod->get_wft (mee, cx->get_seg(), count_1),
                                     render_color, chth*1, xpix, srtpix, clippix );
              else if ( draw_full == 1 ) // indicate we have data at this cycle (maybe)
              {
                if ( cycletext = pmod->get_wft (mee, cx->get_seg(), count_1) ) // anyone there?
                  if ( strlen(cycletext) > 0 ) // is it real?
                    /*tghtw =*/ draw_htext ( bgo, "~", G_BORDER, chth*1, xpix, srtpix, clippix );
              }
            }
            break;
          case EVD_ShowUInst :
            {
              if ( pmod->get_editable(mee, cx->get_seg(), count_1) < 2 )
                render_color = G_RPT; // 89294

              if ( draw_full == 2 )
                /*tghtw =*/ draw_htext ( bgo, pmod->get_ucode (mee, cx->get_seg(), count_1),
                                     render_color, chth*1, xpix, srtpix, clippix );
              else if ( draw_full == 1 ) // indicate we have data at this cycle (maybe)
              {
                if ( cycletext = pmod->get_ucode (mee, cx->get_seg(), count_1) ) // anyone there?
                  if ( strlen(cycletext) > 0 ) // is it real?
                    /*tghtw =*/ draw_htext ( bgo, "~", G_BORDER, chth*1, xpix, srtpix, clippix );
              }
            }
            break;
          case EVD_ShowEvent :
            {
              if ( pmod->get_editable(mee, cx->get_seg(), count_1) < 2 )
                render_color = G_RPT; // 89294
// the call pmod->get_uc_event () seems to be REALLY slow 6/8/06 VG
              /*tghtw =*/ draw_htext ( bgo,  pmod->get_uc_event (mee, cx->get_seg(), count_1, cx->get_ucol() ),
                                   render_color, chth*1, xpix, srtpix, clippix );
            }
            break;
          case EVD_ShowCount :
            if ( draw_full == 2 )
              /*tghtw =*/ draw_htext ( bgo, pmod->get_tcount(mee, cx->get_seg(), count_1),
                                   render_color, chth*1, xpix, srtpix, clippix );
            break;
          case EVD_ShowComment :
            {
              if ( pmod->get_editable(mee, cx->get_seg(), count_1) < 2 )
                render_color = G_RPT; // 89294

              if ( draw_full == 3 )
                /*tghtw =*/ draw_htext ( bgo, pmod->get_comment (mee, cx->get_seg(), count_1),
                                     render_color, chth*1, xpix, srtpix, clippix );
            }
            break;
          case EVD_ShowEVOLine :
            if ( draw_full == 2 )
              /*tghtw =*/ draw_htext ( bgo, pmod-> get_evonum (mee, cx->get_seg(), count_1),
                                   render_color, chth*1, xpix, srtpix, clippix );
            break;
          case EVD_ShowPatName :
            if ( show_only_1_pat == 0) /// this is done much differently...
            {
              /*tghtw =*/ draw_htext ( bgo, pmod->get_patname (mee, cx->get_seg(), count_1),
                                   render_color, chth*1, xpix, srtpix, getWidth(0) ); //clippix );
              show_only_1_pat++; // show only 1 pattern name and dont clip it much.
            }
            break;
            //  default: pob->add_text ( " ", 4, tpix, G_BORDER, bgo->xExt()-10 );  break;
          }
          ////  if ( tghtw > hrender_width ) hrender_width = tghtw; // collect longest string pixel width

          ////  header_pseudo_start += hrender_width;
          state_color = render_color;

          // is it a frame??
          if ( tfn->get_pin_flag(pI, count, iRatio) & CF_BIT0 ) state_color = 23; // a frame line
          else if ( tfn->get_pin_flag(pI, count, iRatio) & CF_BIT2 ) state_color = 6; // a fail count
          else state_color = 13; // regular line

          draw_hperiod ( bgo, srtpix, stppix, top, middle, bottom,
                         state_color ); // data_source->IsHeaderCycleFail(count)? 4 : 13 );
        } // if text not clipped
      } // count'm up (cycles)
    } // if timefarm
  } // if cx
}

int capture_frame::find_pgid ( int pgid_num, int *dim1, int *dim2, int *seg, int  , int64   ) // 89294
{
  // look it up in the crow rows. dim 1 == row, dim2 = unused.
  int nn = 0, nmax = 0, pp = 0;
  int fenced = 0, fence_num = 0;
  crow_item *cri = NULL;
  xselect *epoint = NULL;
  pd_model *pmod = get_model();
  if (crows && pmod )
  {
    nmax = crows->num_crows();
    for ( nn=0; nn< nmax; nn++ )
    {
      cri = crows->get_crow( nn );
      if ( cri )
      {
        // find how many row the "fence" is to subtract it from
        // where we find the pgid, to make it show up in the first
        // scrollable row.
        if ( fenced == 0 )
        {
          if ( cri->get_pin() == -1 ) // not a pin row, count it up.
            fence_num ++;
          else fenced = 1; // we found the 1st pin row.
        }

        if ( cri->get_colt() == EVD_ShowPins ) // yes it should be a pin or bus
        {
          if (cri->get_bus() > 0 ) // do a bus header
          {
            for ( pp=0; pp<cri->get_num_pins (); pp++)
              if ( cri->get_pin(pp) == pgid_num )
              {
                *seg = cri->get_seg();
                *dim1 = nn - fence_num; // the row were at...
                *dim2 = -1;
                return -1; // = success, if bad, passes back the pgid it cant find
              }
          }
          else //   simple pin name
          {
            if ( cri->get_pin() == pgid_num )
            {
              *seg = cri->get_seg();
              *dim1 = nn - fence_num; // the row were at...
              *dim2 = -1;
              return -1; // = success, if bad, passes back the pgid it cant find
            }
          }
        }
      }
    }
  }

  *dim1 = -1;
  *dim2 = -1;
  *seg = -1;
  return pgid_num; // -1 = success, if bad, passes back the pgid it cant find
}

void capture_frame::ChangeHeader() //AA. // hnalband: SPR154938 - have changed function so it correctly update header when pin row is selected.
{
  //refresh_view(0); // hnalband: SPR154938
    pd_model *pmod = get_model();
    if (pmod)
    {
        p_head& ph1 = pmod->get_selected_pin_1();
        for ( int row = 0; row < crows->num_crows(); ++row)
        {
            if(crows->get_crow(row)->get_colt() > EVD_NoColumnType &&
               crows->get_crow(row)->get_colt() < EVD_ShowLabel &&
               crows->get_crow(row)->get_seg() != ph1.get_seg())
            {
                crows->get_crow(row)->set_seg(ph1.get_seg());
            }
        }
    }

    refresh_view(0);

    /*
  //update status
  pd_model *pmod = get_model();
  if (pmod)
  {
    p_head& ph1 = pmod->get_selected_pin_1();
    char sel_report[2048];
    sprintf (sel_report, "Count[0] Pin[%s]",  pmod->pinname(ph1.get_pgid()) );
    UpdateStatus(sel_report);
  }
*/
}

void capture_frame::refresh_view( int nn )
{

  //simpleConnect();
  int count = 0;
  // fprintf ( stderr, "capture_frame::simpleConnect() for %d bgos\n", cache_length );
  fetch_completed();

  for ( count=0; count<cache_length; count++ )
  {
    if ( bgo_cache[count] != NULL ){
        if ( bgo_cache[count]->getSafe() == True &&
             bgo_cache[count]->getIdentity(BGO_TYPE) == BGO_FRAME_TYPE + 777 )
        {
          //bgo_cache[count]->resetSafe();
          ((bgo_capture*)bgo_cache[count])->resetLite();
          stuff_bgo ( bgo_cache[count] );
        }
    }
  }


    update_scrollbars();
    draw_list_str( "" );
 // }

}
