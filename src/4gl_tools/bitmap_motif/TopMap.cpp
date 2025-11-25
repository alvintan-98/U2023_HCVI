//
// Copyright (C) Trillium A Division of LTX 1998
//               ALL RIGHTS RESERVED
//
// Author: Val Greene
// Module: TopMap.cxx
// Created: Aug 31, 1998
// Description:
//
// REVISION HISTORY
//
// YY-MM-DD  NAME      DESCRIPTION
// --------  --------  -----------
// 01-01-23  DJF       LTXun07959: Added DoubleClickAction().
//					
//

#define BLOCKS      32 // 64
#define LOC_BLOCKS  64
#define IO_COLOR    21
#define PHYSICAL_IO  0
#define LOC_OFFSET   7

#include <TopMap.hxx>
#include <DoubleClick.hxx>

Time delta_click = 200;

void drive_display ( ev_BitMapCache *, int ); // in callbacks.cxx 
void locate_to ( int column, int row ); // in callbacks.cxx 

topmap::topmap( Widget widget, Gcm *gcmx )
   : count_cols(BLOCKS), // number of 1:1 cells col
     count_rows(BLOCKS), // number of 1:1 cells row
     icell_width(8), // in pixels
     icell_height(8), // in pixels
     window_pixel_width(500), // in pixels
     window_pixel_height(500), // in pixels
     gfx_row_offset(20),
     gfx_col_offset(100), // identifies where the segment graphics start
     graphics2(NULL),  // "compiled" X data structs to blast out
     text2(NULL), // text for legends
     win(0), // thw window to do it to.
     Gcmo(NULL), // gcm for colors.
     io_number(-1),
     DataSource(NULL),
     active (False),
     ihud (NULL),
     isrt_row (0),
     isrt_col(0),
     num_cells( 0),
     cells(NULL),
     wid (widget),
     density(1),
     addrs(1),
     idrag_row(-1000),
     idrag_col(-1000),
     row_lines(16),
     col_lines(16),
     rectz(NULL),
     num_rectz(0),
     gbmlines(0)
{
  set_display ( XtWindow(widget), gcmx );
  build_cells();
}
 
void topmap::set_gbmline ( int value )
{
  gbmlines = value;
}

int topmap::get_gbmline() 
{
  return gbmlines;
}

void topmap::DebugDump()
{
  fprintf ( stderr, "topmap::DebugDump() this = %p\n", this );
  fprintf ( stderr, "Window size = %dx%d\n",
	    window_pixel_width, window_pixel_height );
  fprintf ( stderr, "Virtual Addresses = count_cols %d, count_rows %d\n", 
	    count_cols, count_rows  );
  fprintf ( stderr, "Block size in pixels = icell_width %d, icell_height %d\n",
	    icell_width, icell_height );
  fprintf ( stderr, "labeling offsets = gfx_row_offset %d, gfx_col_offset %d\n",
	    gfx_row_offset, gfx_col_offset );
  fprintf ( stderr, "lines = row %d, col %d\n",
	    row_lines, col_lines );
}

topmap::~topmap()
{
  if ( rectz ) delete rectz;
  delete [] cells;
  Gcmo = NULL; // gcm for colors.
  if ( graphics2) { delete graphics2; graphics2 = NULL; } // "compiled" X data structs to blast out
  if ( text2 ) { delete text2; text2 = NULL; }
  DataSource = NULL;
}

void topmap::alloc_rects ( int number ) // 2-6-01 VG
{
  if ( rectz ) { delete rectz; rectz = NULL; num_rectz = 0; }
  if ( number > 0 )
    {
      rectz = new rect_sav [number];
      num_rectz = number;
    }
}

void topmap::zap_rects() 
{
  if (  rectz ) { delete rectz; rectz = NULL; }
  num_rectz = 0;
}

void topmap::set_rect ( int number, int vx1, int vy1, int vx2, int vy2 ) 
{
  if ( number>= 0 && number < num_rectz )
    rectz[number].set ( vx1, vy1, vx2, vy2 );
}

void topmap::set_row_lines ( int nlines )
{ 
    row_lines = nlines;
}

void topmap::set_col_lines ( int nlines ) 
{ 
  col_lines = nlines;
}

int topmap::get_row_lines() 
{ 
  return row_lines;
}

int topmap::get_col_lines() 
{ 
  return col_lines;
}

void topmap::set_logical() // 11-21-00 VG
{
  if ( DataSource )
    {
      SharedMemory::lock shmLock;
      DataSource->SetViewMode(EVM_Logical);
    } 
}

void topmap::set_physical()
{
  if ( DataSource )
    {
      SharedMemory::lock shmLock;
      DataSource->SetViewMode(EVM_Physical);
    } 
}

void topmap::setDataSource ( ev_BitMapCache *datasource, int io_selected )
{
  DataSource = datasource;
  if ( io_selected >= 0 ) // leave it alone if we switch to physical...
    io_number = io_selected;
  TR_DEBUG2( AXIS_TOOL, BIT_13, 0, "topmap::setDataSource(%X,%d)", datasource, io_selected );
  if ( ihud )
  {
      ihud->set_cache ( datasource );
      if ( io_number < 0 ) 
      {
          ihud->set_io ( 0, 0 );
          int z = datasource ? datasource->GetZAddr(0) : 0;
          ihud->set_z(z);
      }
      else 
      {
          int converted = datasource ? datasource->GetIo(io_number) : io_number;

          ihud->set_io ( io_number, converted);
          int z = datasource ? datasource->GetZAddr(io_number) : 0;
          ihud->set_z(z);
      }
  }
    
  if ( Gcmo && win > 0 )
    {
      XClearWindow ( Gcmo->get_display(), win );
      Dimension width = 0, height = 0;
      XtVaGetValues ( wid, XmNwidth, &width, XmNheight, &height, NULL );
      change_window_size ( width, height );
      recompute_geometry ();
      render();
    }
} 

void topmap::one_to_one()
{
  TR_DEBUG0( AXIS_TOOL, BIT_13, 0, "topmap::one_to_one()" );
  if (ihud)
    {
      ihud->one_2_one();
      if ( ihud->changed() )
	{
	  render(); 
	  clear_window();//// will this be ugly? it may be unavoidable...
	  draw_list();
	}
    }
}

void topmap::best_fit()
{
  if (ihud)
    {
      TR_DEBUG0( AXIS_TOOL, BIT_13, 0, "topmap::best_fit()" );
      ihud->fits(BLOCKS);
      if ( ihud->changed() )
	{
	  set_istart ( 0, 0 );
	  render(); 
	  clear_window();//// will this be ugly? it may be unavoidable...
	  draw_list();
	}
    }
  else // LTXun16444 xstamp doesnt use ihud, so it keeps the previous zoom value.
    {
        TR_DEBUG0( AXIS_TOOL, BIT_13, 0, "topmap::best_fit() no ihud, et al. " );
    }
}

ev_BitMapCache *topmap::getDataSource ()
{
  return DataSource;
}

int topmap::get_io_number()
{
  return io_number;
}

void topmap::clear_window()
{
  if ( Gcmo && win > 0 )
    XClearWindow (  Gcmo->get_display(), win );
}

void topmap::bigger()
{
  TR_DEBUG0( AXIS_TOOL, BIT_13, 0, "topmap::bigger()" );
  if ( ihud)
    {
      ihud->zoom_in();
      if ( ihud->changed() )
	{
	  render(); 
	  clear_window();//// will this be ugly? it may be unavoidable...
	  draw_list();
	}
    }
}

void topmap::smaller()
{
  TR_DEBUG0( AXIS_TOOL, BIT_13, 0, "topmap::smaller()" );
  if ( ihud)
    {
      ihud->zoom_out();
      if ( ihud->changed() )
	{
	  render(); 
	  clear_window();//// will this be ugly? it may be unavoidable...
	  draw_list();
	}
    } 
}

topcell *topmap::get_cell ( int num )
{
  if ( cells && num>=0 && num < num_cells )
    return ( &cells[num] );
  return NULL;
}

void topmap::set_num_blocks( int rows, int cols ) 
{
  count_cols = cols; // number of cells across
  count_rows = rows; // number of cells down
  build_cells();
}

void topmap::build_cells()  // create cells cache
{
  if ( cells )
    {
      delete [] cells;
      cells = NULL; 
    }
  num_cells = count_cols*count_rows;
  cells = new topcell[num_cells];
}

void topmap::dirty_cells()  // create cells cache
{
  int cell = 0;  
  if ( cells )
    {
      for ( cell=0; cell< num_cells; cell++)
	cells[cell].dirty (True);
    }
}

int topmap::get_density()
{
  return density; 
}

int topmap::get_addrs()
{
  return addrs; 
}

void topmap::mouse_locale( int xpixel, int ypixel )
{
  static int lasticol = -1, lastirow = -1;
  
  TR_DEBUG3( AXIS_TOOL, BIT_13, 0, "topmap::mouse_locale(%d, %d) io = %d", xpixel, ypixel, io_number );
  lasticol = isrt_col;
  lastirow = isrt_row;

  xpixel -= gfx_col_offset;  // subtract off the labeling offsets
  if ( xpixel < 0) xpixel = -1;
  else xpixel = xpixel/icell_width;
  
  ypixel -= gfx_row_offset;  // subtract off the labeling offsets
  if ( ypixel < 0 ) ypixel = -1;
  else ypixel = ypixel/icell_height;
  
  int nfails = -1;
  int real_x = xpixel* addrs + isrt_col * addrs;
  int real_y = ypixel* addrs + isrt_row * addrs;
  
  if ( DataSource && io_number >= 0 )
    {
      ev_BitMapDataCache *bmdc = NULL;
      if ( DataSource->GetViewMode () ==  EVM_Logical )
          bmdc = DataSource->GetDataCache( io_number );
      else
          bmdc = DataSource->GetDataCache( PHYSICAL_IO ); // there is only 1 phy. locale
      if ( bmdc )
          nfails = bmdc->NumFails( ypixel+isrt_row, xpixel+isrt_col ); // ypixel+isrt_col, xpixel+isrt_row );
    }
  if ( get_hud () )
    {
      get_hud()->set_x( real_x ); 
      get_hud()->set_y( real_y );
      get_hud()->set_fails( nfails );
    //  fprintf(stderr, "topmap::mouse_locale(%d, %d) io_num = %d\n", 
    //          xpixel, ypixel, io_number);

    }

  if ( idrag_row != -1000 || idrag_col != -1000 ) // an ocean, in motion.
    {
      if ( idrag_row > xpixel ) isrt_col++;  
      if ( idrag_row < xpixel ) isrt_col--;  
      if ( idrag_col > ypixel ) isrt_row++;    
      if ( idrag_col < ypixel ) isrt_row--;  
      if ( isrt_row < 0 ) isrt_row = 0;
      if ( isrt_col < 0 ) isrt_col = 0;

      if ( isrt_col != lasticol || lastirow != isrt_row )
	{
	  render();
	  clear_window(); //// will this be ugly? it may be unavoidable...
	  draw_list();
	}
    }  
}

void topmap::mouse_press( int xpixel, int ypixel, int button )
{
  // subtract off the labeling offsets
  TR_DEBUG3( AXIS_TOOL, BIT_13, 0, "topmap::mouse_press(%d,%d,%d)",xpixel, ypixel, button );
  xpixel -= gfx_col_offset;
  if ( xpixel < 0) xpixel = -1;
  else xpixel = xpixel/icell_width;
  
  ypixel -= gfx_row_offset;
  if ( ypixel < 0 ) ypixel = -1;
  else ypixel = ypixel/icell_height;

  if (button == 2 )
    { 
      idrag_row = xpixel; // seed these mothers
      idrag_col = ypixel;
    }
  else
    { 
      idrag_row = -1000; // seed these mothers
      idrag_col = -1000;
    }
}

void topmap::mouse_double( int xpixel, int ypixel, int button )
{
  // subtract off the labeling offsets
  TR_DEBUG4( AXIS_TOOL, BIT_13, 0, "topmap::mouse_double(%d,%d,%d) io = %d",
	     xpixel, ypixel, button, io_number );
  xpixel -= gfx_col_offset;
  if ( xpixel < 0) xpixel = -1;
  else xpixel = xpixel/icell_width;
  
  ypixel -= gfx_row_offset;
  if ( ypixel < 0 ) ypixel = -1;
  else ypixel = ypixel/icell_height;

  if (button == 3 )
    { 
      idrag_row = xpixel; // seed these mothers
      idrag_col = ypixel;
    }
  else
    { 
      idrag_row = -1000; // seed these mothers
      idrag_col = -1000;
    }
  
  //int nfails = -1;
  int real_x = xpixel * addrs + isrt_col * addrs + (addrs/2);
  int real_y = ypixel * addrs + isrt_row * addrs + (addrs/2);
  if ( DataSource && io_number >= 0 )
    {
      ev_BitMapDataCache *bmdc = NULL;
      if ( DataSource->GetViewMode () ==  EVM_Logical )
	bmdc = DataSource->GetDataCache( io_number );
      else
	bmdc = DataSource->GetDataCache( PHYSICAL_IO ); // there is only 1 phy. locale
      if ( bmdc )
	/*nfails =*/ bmdc->NumFails( ypixel+isrt_row, xpixel+isrt_col ); 
    }

  // Now we need to take the relative position, and calculate
  // the origin point so the relative point will be at the same
  // place in the new scale factor.  

  int new_addr = 1; // how big the quanta is going to be
  int new_xx = 0, new_x = 0; 
  int new_yy = 0, new_y = 0; 
  if ( button == 1 ) // do zoom in
    {
      new_addr = addrs / 2; // how small the quanta is going to be zooming in.
      if ( new_addr > 0 )   // it's bad, really bad ...
	{
	  new_y = (((real_y)/new_addr)-ypixel)-1;
	  new_x = (((real_x)/new_addr)-xpixel)-1;
#ifdef DBUGGING_IS_A_SIN
          //                 sb  rel  absv  abssb  origV  origsb
 	  fprintf ( stderr, "\nsb\trel\tabsV\tabssb\torigV\torigsb\n" );
	  fprintf ( stderr, "%d\t", new_addr ); //sb
	  fprintf ( stderr, "%d,%d\t", xpixel, ypixel ); //rel
	  fprintf ( stderr, "%d,%d\t", real_x, real_y ); //absv
	  fprintf ( stderr, "%d,%d\t", real_x/new_addr, real_y/new_addr  ); //abssb
	  fprintf ( stderr, "%d,%d\t", isrt_row,isrt_col  ); //origV ??
	  fprintf ( stderr, "%d,%d\n\n", isrt_row/new_addr, isrt_col/new_addr   ); //origsb
#endif
	  set_istart ( new_y, new_x );  // row, col
	  smaller();
	}
    }
  else if ( button == 3 ) // do zoom out
    {
      new_addr = addrs * 2; // how big the quanta is going to be
      if ( new_addr > 0 ) // better...
	{
	  new_x = real_x / new_addr;  //calc new origin
	  new_y = real_y / new_addr; 
	  new_xx = ypixel * new_addr;
	  new_yy = xpixel * new_addr;
	  set_istart ( new_x-new_xx/new_addr, new_y-new_yy/new_addr ); 
	  bigger();
	}
    }
  else if ( button == 2 ) // go home
    {
      do_scroll( GO_HOME );    
    }
}

void topmap::mouse_release( int xpixel, int ypixel )
{
  // subtract off the labeling offsets
  TR_DEBUG2( AXIS_TOOL, BIT_13, 0, "topmap::mouse_release(%d,%d)", xpixel, ypixel );
  idrag_row = -1000; // seed these mothers
  idrag_col = -1000;
  xpixel -= gfx_col_offset;
  if ( xpixel < 0) xpixel = -1;
  else xpixel = xpixel/icell_width;
  ypixel -= gfx_row_offset;
  if ( ypixel < 0 ) ypixel = -1;
  else ypixel = ypixel/icell_height;
}

// do points intersect with this rect??
// returns True if line is viewable
int topmap::plot_line ( int minr, int minc, int maxr, int maxc, int *lx1, int *ly1, int *lx2, int *ly2 )
{
  int is_good = False;
  int hcheck = True;
  int vcheck = True;
  
  if ( *lx1 < minr && *lx2 < minr ) hcheck = False;
  if ( *lx1 > maxr && *lx2 > maxr ) hcheck = False;
  if ( *ly1 < minc && *ly2 < minc ) vcheck = False;
  if ( *ly1 > maxc && *ly2 > maxc ) vcheck = False;
  
  if ( hcheck && vcheck ) // part of the line is visible, now do clipping
    {
#ifdef DBUGGING_IS_A_SIN
      fprintf ( stderr, "plot_line() rect = %d,%d,%d,%d, line = %d,%d,%d,%d ",
		minr, minc, maxr, maxc, *lx1, *ly1, *lx2, *ly2 );
#endif
      if ( *lx1 < minr ) *lx1 = minr;
      if ( *lx2 > maxr ) *lx2 = maxr;
      if ( *ly1 < minc ) *ly1 = minc;
      if ( *ly2 > maxc ) *ly2 = maxc;
      is_good = True;
#ifdef DBUGGING_IS_A_SIN
      fprintf ( stderr, " fixline = %d,%d,%d,%d \n",
		*lx1, *ly1, *lx2, *ly2 );
#endif
    }
  return ( is_good );
}

////////////         tlc trr blc blr
// GlobalRecord[0] = 32, 48  63, 63 
// GlobalRecord[1] = 32, 16  63, 47 
// GlobalRecord[2] = 32, 0  63, 15 
// GlobalRecord[3] = 0, 0  31, 63 

void topmap::render() // create graphics from cached layout data
{
  char numbuff[80];
  TR_DEBUG1( AXIS_TOOL, BIT_13, 0, "topmap::render() io = %d", io_number);
  int is_pbm = False, fail_display = LEGEND_MODE_PASSFAIL;

  if ( Gcmo == NULL ) return;

  if ( graphics2 )
    {
      delete graphics2;
      graphics2 =NULL;
    }
  if ( text2 )
    {
      delete text2;
      text2 = NULL;
    }

  graphics2 = new bulk_lines;
  text2 = new char_pointer_xyc;

  unsigned int wpw = window_pixel_width - gfx_col_offset;
  unsigned int wph = window_pixel_height - gfx_row_offset;
  
  // we need to ensure that we draw ONLY in multiples of cell/block origin points, 
  // otherwise, it wont work right, and we'll get migrating segments ( again ).
  int irow = 0, icol = 0/*, sr = 1, sc = 1*/;

  //if ( icell_height > 3 ) sr = 2;
  //if ( icell_width > 3 ) sc = 2;
  
  //draw graph demarkation lines
  graphics2->set_line ( 2,  False,  gfx_col_offset-2, gfx_row_offset-2, 
			window_pixel_width-2, gfx_row_offset-2 );  

  graphics2->set_line ( 2,  False,  gfx_col_offset-2, gfx_row_offset-2, 
			gfx_col_offset-2, window_pixel_height -2);

  icol = icell_width * count_cols;
  irow = icell_height * count_rows;
  int num_segments = 0;
  legend_gfx *legd = get_legend();
  if ( DataSource )
    {
      density = DataSource->GetDensity();
      addrs = DataSource->GetAddrPerCell();
      if ( DataSource->GetViewMode() == EVM_Physical ) is_pbm = True;
      if ( legd ) 
	{
	  fail_display = legd->get_mode();
	  if ( fail_display == LEGEND_MODE_FAILVALUE ) // fix histogram
	    {
	      unsigned int maf = DataSource->GetMaxNumFails();
	      int chngd = legd->setup_histogram ( maf );
		TR_DEBUG2( AXIS_TOOL, BIT_19, 0, "topmap::render() LEGEND_MODE_FAILVALUE = %u is %d",
			   maf, chngd );
	      if ( chngd > 0 ) // largest fail of any IO
		{
		  legd->build_histogram ( -1 );
		  legd->clear_window();
		  legd->draw_list();
		}
	    }
	}
    }
  else
    {
      addrs = 1;
      density = 1;
      is_pbm = False;
    }
  
  // draw mid lines
  int count = 0;
  
  for ( count = 2; count<count_rows-2; count++) // 2 to max -2 to keep the text from colliding.
    {
      if ( (isrt_row + count)  % row_lines == 0 )
	{
	  graphics2->set_line ( 0, False, gfx_col_offset-2, gfx_row_offset+(count*icell_height)-1,
				gfx_col_offset+icol, gfx_row_offset+(count*icell_height)-1 );
	  sprintf ( numbuff, "%05d", (isrt_row + count)* addrs ); // middle y
	  text2->set_all ( num_segments, numbuff, gfx_col_offset-4, gfx_row_offset+((count+1)*icell_height)-6, 22 ); 
	  text2->set_align ( num_segments, DRAW_TO_LEFT );
	  num_segments++;
	}
    }
  for ( count = 2; count<count_cols-2; count++)
    {
      if ( (isrt_col + count ) % col_lines == 0 )
	{
  	  graphics2->set_line ( 2, False, gfx_col_offset+(count*icell_width)-1, gfx_row_offset-2,
 			    	gfx_col_offset+(count*icell_width )-1, gfx_row_offset+irow );
	  sprintf ( numbuff, "%05d", (isrt_col + count)* addrs ); // middle x
	  text2->set_all ( num_segments, numbuff, gfx_col_offset+(count*icell_width), gfx_row_offset-4, 2 ); 
	  text2->set_align ( num_segments, DRAW_TO_RIGHT ); // DRAW_TO_CENTER );
	  num_segments++;
	}
    }
  
  // draw end lines
  graphics2->set_line ( 2, True, gfx_col_offset-2, gfx_row_offset+irow,
			gfx_col_offset+icol, gfx_row_offset+irow );
  graphics2->set_line ( 2, True, gfx_col_offset+icol, gfx_row_offset-2,
			gfx_col_offset+icol, gfx_row_offset+irow );  
  
 
  sprintf ( numbuff, "%05d", isrt_col * addrs); // min x
  text2->set_all ( num_segments, numbuff, gfx_col_offset, gfx_row_offset-4, 2 );
  text2->set_align ( num_segments, DRAW_TO_RIGHT );
  num_segments++;

  sprintf ( numbuff, "%05d", (isrt_col + count_cols)* addrs ); // max x
  text2->set_all ( num_segments, numbuff, gfx_col_offset+icol, gfx_row_offset-4, 2 ); 
  text2->set_align ( num_segments, DRAW_TO_LEFT );
  num_segments++;

  sprintf ( numbuff, "%05d", isrt_row* addrs ); // min y
  text2->set_all ( num_segments, numbuff, gfx_col_offset-4, gfx_row_offset+16-6, 22 ); 
  text2->set_align ( num_segments, DRAW_TO_LEFT );
  num_segments++;

  sprintf ( numbuff, "%05d", (isrt_row + count_rows) * addrs); // max y
  text2->set_all ( num_segments, numbuff, gfx_col_offset-4, gfx_row_offset+irow-6, 22 ); 
  text2->set_align ( num_segments, DRAW_TO_LEFT );
  num_segments++;

  if ( is_pbm && ( gbmlines > 0 ) ) // physical bm special processing
    {
      if (  num_rectz > 0 ) // if global bitmap, draw the rects.
	{
	  int nn = 0, x1 = 0, x2 = 0, y1 = 0, y2 = 0, nmax = num_rectz, rcolor = 16;
	  for ( nn=0; nn<nmax; nn++)
	    { 
	      x1 = gfx_col_offset+(((rectz[nn].get_tlc()/addrs)-isrt_col) * icell_width);
	      x2 = gfx_col_offset+(((rectz[nn].get_brc()/addrs)-isrt_col) * icell_width);
	      y1 = gfx_row_offset+(((rectz[nn].get_tlr()/addrs)-isrt_row) * icell_height );
	      y2 = gfx_row_offset+(((rectz[nn].get_tlr()/addrs)-isrt_row) * icell_height);
	      if ( plot_line ( gfx_col_offset, gfx_row_offset,
			       gfx_col_offset+icol, gfx_row_offset+irow, 
			       &x1, &y1, &x2, &y2 ) )   // do cliping  
		graphics2->set_line ( rcolor, False, x1,y1,x2,y2 );
	      
	      x1 = gfx_col_offset+(((rectz[nn].get_tlc()/addrs)-isrt_col) *icell_width );
	      x2 = gfx_col_offset+(((rectz[nn].get_brc()/addrs)-isrt_col) *icell_width );
	      y1 = gfx_row_offset+(((rectz[nn].get_brr()/addrs)-isrt_row) *icell_height );
	      y2 = gfx_row_offset+(((rectz[nn].get_brr()/addrs)-isrt_row) *icell_height );
	      if ( plot_line ( gfx_col_offset, gfx_row_offset,
			       gfx_col_offset+icol, gfx_row_offset+irow, 
			       &x1, &y1, &x2, &y2 ) )   // do cliping  
		graphics2->set_line ( rcolor, False, x1,y1,x2,y2 );
	      
	      x1 = gfx_col_offset+(((rectz[nn].get_tlc()/addrs)-isrt_col) *icell_width );
	      x2 = gfx_col_offset+(((rectz[nn].get_tlc()/addrs)-isrt_col) *icell_width );
	      y1 = gfx_row_offset+(((rectz[nn].get_tlr()/addrs)-isrt_row) *icell_height );
	      y2 = gfx_row_offset+(((rectz[nn].get_brr()/addrs)-isrt_row) *icell_height );
	      if ( plot_line ( gfx_col_offset, gfx_row_offset,
			       gfx_col_offset+icol, gfx_row_offset+irow, 
			       &x1, &y1, &x2, &y2 ) )   // do cliping  
		graphics2->set_line ( rcolor, False, x1,y1,x2,y2 );
	      
	      x1 = gfx_col_offset+(((rectz[nn].get_brc()/addrs)-isrt_col) *icell_width );
	      x2 = gfx_col_offset+(((rectz[nn].get_brc()/addrs)-isrt_col) *icell_width );
	      y1 = gfx_row_offset+(((rectz[nn].get_tlr()/addrs)-isrt_row) *icell_height );
	      y2 = gfx_row_offset+(((rectz[nn].get_brr()/addrs)-isrt_row) *icell_height );
	      if ( plot_line ( gfx_col_offset, gfx_row_offset,
			       gfx_col_offset+icol, gfx_row_offset+irow, 
			       &x1, &y1, &x2, &y2 ) )   // do cliping  
		graphics2->set_line ( rcolor, False, x1,y1,x2,y2 );
	      
	      rcolor ++; if ( rcolor > 20 ) rcolor = 13;
	    }
	}
    }
  
  if ( DataSource && io_number >= 0 )
    {
      ev_BitMapDataCache *bmdc = NULL;
      if ( DataSource->GetViewMode () ==  EVM_Logical )
	bmdc = DataSource->GetDataCache( io_number );
      else
	bmdc = DataSource->GetDataCache( PHYSICAL_IO ); // there is only 1 phy. locale
      if ( bmdc )
	{
	  int got = 0;
	  for ( irow=0; irow<total_rows(); irow++) // draw fail boxes
	    {
	      for ( icol=0; icol<total_cols(); icol++)
		{
		  /// this is where we unpack the object data !!!!!!
		  got = bmdc->NumFails( irow+isrt_row, icol+isrt_col );
		  if ( fail_display == LEGEND_MODE_PASSFAIL ) // pass/fail/na
		    {
		      if ( got > 1 ) got = 1;
		    }
		  else  if ( fail_display == LEGEND_MODE_FAILPERCENT ) // pass/failrange/na
		    {
		      if ( legd )
			got = legd->percent_to_bucket ( got, density );
		      else
			if ( got > 1 ) got = 1; 
		    }
		  else if ( fail_display == LEGEND_MODE_FAILVALUE ) // percent display
		    {
		      if ( legd )
			got = legd->value_to_bucket ( got );
		      else
			if ( got > 0 ) got = 1; 
		    }
		  set_cell( irow, icol, got+FAIL_COLOR_START );  // endy
		}
	    }
	  return;
	}
    }
  
  // fallback to nada....
  for ( irow = 0; irow<total_rows(); irow++) // draw fail boxes
    {
      for ( icol = 0; icol<total_cols(); icol++)
	{
	  set_cell( irow, icol, 10 ); 
	}
    }
}

void topmap::set_istart ( int row, int col )
{
  TR_DEBUG2( AXIS_TOOL, BIT_13, 0, "topmap::set_istart (%d,%d)", row, col );
  isrt_row = row;
  isrt_col= col;
}

void topmap::set_rowcol ( int row, int col )// to set absolute position
{
  TR_DEBUG2( AXIS_TOOL, BIT_13, 0, "topmap::set_rowcol (%d,%d)", row, col );
  int value = 1;
  if ( DataSource )
    value = DataSource->GetAddrPerCell();
  TR_DEBUG3( AXIS_TOOL, BIT_18, 0, "topmap::set_rowcol(%d, %d) v=%d", row, col,value );
  isrt_row = row / value;
  isrt_col = col / value;

  if ( ihud) // update stats
    {
      ihud->set_x( isrt_col ); 
      ihud->set_y( isrt_row );
    }
}


void topmap::set_cell ( int row, int col, int value ) 
{
  if ( cells == NULL ) build_cells();
  int cell = (row * total_rows()) + col;
  if ( cell >= 0 && cell < num_cells )
    {
      TR_DEBUG4( AXIS_TOOL, BIT_14, 0, "topmap::set_cell( %d,%d ) [%d]%d", row ,col ,cell,value );
      cells[cell].color ( value );
    }
}

void topmap::set_display ( Window value, Gcm *gcm )
{
  TR_DEBUG2( AXIS_TOOL, BIT_13, 0, "topmap::set_display (%X,%X)", value, gcm );
  win = value;
  Gcmo = gcm;
}

void topmap::draw_list()
{
  TR_DEBUG2( AXIS_TOOL, BIT_13, 0, "topmap::draw_list() graphics2 = 0x%X, win = %d", graphics2, win );
  if ( get_active() == False ) return;
  
  int num_streams = 0, stream_x = 0, events_x = 0;
  GC *gcv = NULL;
  XRectangle Rect[1];
  Rect[0].x = 0;
  Rect[0].y = 0;
  Rect[0].width = window_pixel_width;
  Rect[0].height = window_pixel_height;
  if ( win == 0 ) return;

  if ( graphics2 )
    {
      XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_3), 0, 0, Rect, 1, Unsorted ); 
      XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), 0, 0, Rect, 1, Unsorted ); 
      XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6), 0, 0, Rect, 1, Unsorted ); 
      //    XClearWindow ( Gcmo->get_display(), win  );
      XClearArea ( Gcmo->get_display(), win, 0, 0, window_pixel_width, gfx_row_offset, False ); 
      XClearArea ( Gcmo->get_display(), win, 0, 0, gfx_col_offset, window_pixel_height, False );

      int rr = 0, cc = 0, cell = 0;
      int sr = 1, sc = 1;
  
      if ( icell_height > 3 ) sr = 2;
      if ( icell_width > 3 ) sc = 2;

      XRectangle box[1];
      for ( rr=0; rr<total_rows(); rr++)
        for ( cc=0; cc<total_cols(); cc++ )
          {
            cell = rr * total_rows() + cc;
            XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4),
                             Gcmo->get_color( cells[cell].get_color() ) );
            box[0].x = gfx_col_offset + (cc*icell_width);
            box[0].y = gfx_row_offset + (rr*icell_height);
            box[0].width = icell_width - sc;
            box[0].height = icell_height - sr;
            XFillRectangles ( Gcmo->get_display(), win, (GC)Gcmo->get_GC(GCM_4), box, 1 );
          }


      num_streams = graphics2->get_array_length();
//       for ( stream_x = 0; stream_x < num_streams; stream_x++ )
// 	{
// 	  events_x = graphics2->n_rects( stream_x );
// 	  if ( events_x > 0  )
// 	    {
// 	      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4),
// 			       Gcmo->get_color( graphics2->n_color( stream_x ) ) );
// 	      XFillRectangles ( Gcmo->get_display(), win , (GC)Gcmo->get_GC(GCM_4),
// 				graphics2->i_rects( stream_x ), events_x );
// 	    }
// 	}

	for ( stream_x = 0; stream_x < num_streams; stream_x++ )
	{
	  events_x = graphics2->n_lines( stream_x );
	  if ( events_x > 0  )
	    {
	      if ( graphics2->n_dash ( stream_x ) ) gcv = Gcmo->get_GC(GCM_6);
	      else gcv = Gcmo->get_GC(GCM_4);
	      XSetForeground ( Gcmo->get_display(), (GC)gcv,
			       Gcmo->get_color( graphics2->n_color( stream_x ) ) );
	      XDrawSegments ( Gcmo->get_display(), win, (GC)gcv,
			      graphics2->i_lines( stream_x ), events_x );
	    }
	}
    }
  if ( text2 )
    {
      xyc_node *text = NULL;
      int twidth = 0;
      for ( int nn=0; nn<text2->get_array_length(); nn++ )
	{
	  text = (xyc_node*)text2->get_index ( nn );
	  if ( text )
	    {
	      if ( text->get_buffer() )
		{
		  Gcmo->change_font_in_gc ( GCM_FONT_1, GCM_4 );   
		  XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4),
				   Gcmo->get_color( text->get_color() ) );
		  twidth = 0;
		  if ( text->get_align() == DRAW_TO_LEFT ) // do aligment, the easy way.
		    {
		      twidth = XTextWidth ( Gcmo ->get_font(GCM_FONT_1 ),
					    text->get_buffer(), 
					    strlen( text->get_buffer()) );
		    }
		  if ( text->get_align() == DRAW_TO_CENTER  )
		    {
		      twidth = XTextWidth ( Gcmo ->get_font(GCM_FONT_1 ),
					    text->get_buffer(), 
					    strlen( text->get_buffer()) );
		      twidth /= 2;
		    }
		  XDrawString ( Gcmo->get_display(),
				win,
				(GC)Gcmo->get_GC(GCM_4),
				text->get_x()-twidth,
				text->get_y(), 
				text->get_buffer(), 
				strlen( text->get_buffer()) ); 
		}
	    }
	}
    }
}

void topmap::change_window_size ( unsigned int width, unsigned int height )
{
  TR_DEBUG2( AXIS_TOOL, BIT_13, 0, "topmap::change_window_size ( %d, %d )", width, height );
  window_pixel_width = width; // in pixels
  window_pixel_height =  height; // in pixels
}

void topmap::layout() // convert layout to integer tiled map.
{ 
  int count = 0; 
    
  TR_DEBUG2( AXIS_TOOL, BIT_13, 0, "topmap::tile_layout() virtual addrs = %d,%d", count_rows, count_cols );
  char xbuf[20];
  sprintf ( xbuf, "131072" );
  if ( Gcmo )
    gfx_col_offset = XTextWidth ( Gcmo->get_font(GCM_FONT_1), xbuf, strlen(xbuf) ) + 5;
  else  gfx_col_offset = 100;

  if ( ihud == NULL ) // for xstamp
    {
      gfx_col_offset = LOC_OFFSET;
      gfx_row_offset = LOC_OFFSET;
    }

  unsigned int wpw = window_pixel_width - gfx_col_offset;   // screen space avaliable across ( columns )
  unsigned int wph = window_pixel_height - gfx_row_offset;  // and down ( rows )
  TR_DEBUG2( AXIS_TOOL, BIT_9, 0, "topmap::tile_layout() wpw,h = %d,%d", wpw, wph );
  icell_width = wpw / count_cols;  // width of a box in pixels
  icell_height = wph / count_rows;  // height of a box in pixels
  
  TR_DEBUG2( AXIS_TOOL, BIT_9, 0, "topmap::tile_layout() icell_width,height = %d,%d", 
	     icell_width, icell_height );
}

void topmap::recompute_geometry ()
{
  // compute text offsets
  TR_DEBUG0( AXIS_TOOL, BIT_13, 0, "topmap::recompute_geometry ()" );
  gfx_row_offset = 20;
  char xbuf[20];
  sprintf ( xbuf, "%05d", count_rows );
  if ( Gcmo )
    gfx_col_offset = XTextWidth ( Gcmo->get_font(GCM_FONT_1), xbuf, strlen(xbuf) ) + 5;
  else gfx_col_offset=100; 
  if ( ihud == NULL ) // for xstamp
    {
      gfx_col_offset = LOC_OFFSET;
      gfx_row_offset = LOC_OFFSET;
    }
  unsigned int wpw = window_pixel_width - gfx_col_offset;
  unsigned int wph = window_pixel_height - gfx_row_offset;  
  icell_width = wpw / count_cols; // regen vis block size
  icell_height = wph / count_rows; // regen vis block size
}

void topmap::do_scroll ( int directive )
{
  TR_DEBUG1( AXIS_TOOL, BIT_13, 0, "topmap::do_scroll (%d)", directive );
  switch ( directive )
    {
    case GO_NODIR : //break;
    case GO_NORTH  : isrt_row--; break;    
    case GO_NORTHEAST  : isrt_row--; isrt_col++; break;  
    case GO_NORTHWEST  :  isrt_row--; isrt_col--; break;  
    case GO_SOUTH     : isrt_row++; break;    
    case GO_SOUTHEAST : isrt_row++; isrt_col++;  break;   
    case GO_SOUTHWEST : isrt_row++; isrt_col--;  break; 
    case GO_EAST     : isrt_col++;  break;   
    case GO_WEST      : isrt_col--;  break;  
    case GO_HOME       : isrt_col=0; isrt_row=0; break;
    case GO_PAGEUP    :  isrt_row -= total_rows(); break; 
    case GO_PAGEDOWN   :  isrt_row += total_rows(); break;  
    case GO_PAGELEFT   : isrt_col -= total_cols(); break; 
    case GO_PAGERIGHT :  isrt_col += total_cols(); break; 
    case GO_END      : // break;  
    default: 
      break;
    } 
  if ( isrt_row < -16 ) isrt_row = -16;
  if ( isrt_col < -16 ) isrt_col = -16;
  render();
  clear_window();//// will this be ugly? it may be unavoidable...
  draw_list();
}  

void topmap::set_hud ( headsUpDisplay *trackx )
{
   ihud = trackx;
}

headsUpDisplay *topmap::get_hud ()
{
  return ihud;
}

int topmap::what_screen_row( int pixel )
{
  int real_pix = pixel - gfx_row_offset; 
  if ( real_pix < 0 ) real_pix = 0;
  int xx = real_pix/icell_height;
  if ( xx < 0 ) xx = 0;
  xx += isrt_row;
  return ( xx );
}

int topmap::what_screen_col( int pixel )
{
  int real_pix = pixel - gfx_col_offset; 
  if ( real_pix < 0 ) real_pix = 0;
  int yy = real_pix/icell_width;
  if ( yy< 0 ) yy = 0;
  yy += isrt_col;
  return ( yy );
}

void topmap::x_events(Widget dav, XtPointer otpm, XEvent *event)
{
  topmap *tm = (topmap*)otpm;
  static int firstXpose = True;
  static Time oldtime;
  
  if ( tm->get_active() == False ) return;
  
  switch (event->type)
    {
    case Expose:
      if (firstXpose)
        {
	  Dimension width = 0, height = 0;
	  XtVaGetValues ( dav, XmNwidth, &width, XmNheight, &height, NULL );
	  //	  tm->set_display( XtWindow(dav), gcm );
	  tm->change_window_size ( width, height );
	  tm->recompute_geometry();
	  tm->render();
	  tm->draw_list();
	  firstXpose = False;    
        }
      do  // to compress the expose events in the queue
	{
       	  ;
	}
      while (XCheckWindowEvent(XtDisplay(dav),
     			       XtWindow(dav), ExposureMask, event));
      tm->draw_list ();
      break;
    case ConfigureNotify: // happend when the window is resized
      {
	XClearWindow ( XtDisplay(dav), XtWindow(dav) );
	tm->change_window_size (event->xconfigure.width, event->xconfigure.height );
	tm->recompute_geometry();
	tm->render();
	tm->draw_list();
      }
    break;
    case ButtonPress:
      tm->mouse_press( event->xbutton.x, event->xbutton.y, event->xbutton.button );	  
      if ( DoubleClickAction(event->xbutton.time, oldtime, delta_click) ) // double click me
	{
	  tm->mouse_double( event->xbutton.x, event->xbutton.y, event->xbutton.button );	  
	}
      oldtime = event->xbutton.time;
      break;
    case ButtonRelease:
    case LeaveNotify:
      tm->mouse_release( event->xbutton.x, event->xbutton.y );
     break;
    case MotionNotify:  // this is for cell resizing in the matrix
      tm->mouse_locale( event->xmotion.x, event->xmotion.y );
      break;
    case KeyPress:
    {
      char xkey[21];
      XComposeStatus cstatus = XComposeStatus();
      KeySym keysym = KeySym();
      int len = XLookupString( (XKeyEvent *)event, xkey, sizeof(xkey) - 1, &keysym, &cstatus );
      if ( len > 0 ) /* process printable chars */
        {
	  for (int i = 0; i < len; i++) /* process normal ( accii printable ) keys */
            {
	      if ( xkey[i] == 'z' ) tm->bigger();  
	      else if ( xkey[i] == 'x' ) tm->smaller();   
	      else if ( xkey[i] == 'h' ) tm->do_scroll(GO_HOME); 
	      else if ( xkey[i] == 'i' ) tm->do_scroll(GO_PAGEUP);
	      else if ( xkey[i] == 'm' ) tm->do_scroll(GO_PAGEDOWN);
	      else if ( xkey[i] == 'j' ) tm->do_scroll(GO_PAGELEFT);
	      else if ( xkey[i] == 'l' ) tm->do_scroll(GO_PAGERIGHT);
	      else if ( xkey[i] == 'n' )  // next io
		{
		  int nio = tm->get_io_number() + 1;
 		  drive_display ( tm->getDataSource(), nio );
		}
	      else if ( xkey[i] == 'b' || xkey[i] == 'p' ) // prev io
		{
		  int dio = tm->get_io_number() - 1;
		  if ( dio < 0 ) { dio = 0; return; }
 		  drive_display ( tm->getDataSource(), dio );
		} 
            }
        }
      else /* process raw key codes */ 
        {
	  switch (keysym)
            {
	    case XK_Left:  tm->do_scroll( GO_WEST ); break;
	    case XK_Right: tm->do_scroll( GO_EAST ); break;
	    case XK_Up:    tm->do_scroll( GO_NORTH ); break;
	    case XK_Down:  tm->do_scroll( GO_SOUTH ); break;
	    case XK_F29: case XK_Prior: tm->do_scroll( GO_PAGEUP ); break;
	    case XK_F35: case XK_Next:  tm->do_scroll( GO_PAGEDOWN ); break;
	    case XK_F27: case XK_Home:  tm->do_scroll( GO_HOME ); break;
	    case XK_Begin: tm->do_scroll( GO_HOME ); break;
	    case XK_F33: case XK_End:  tm->do_scroll( GO_END ); break;
	    default : break; // fprintf (stderr, "no action for %s 0x%X\n", XKeysymToString(keysym), keysym ); break;
            }
        }
    }
    break;

    default :
      break;
    }
}


//
// #    #   ####    #####    ##    #    #  #####
//  #  #   #          #     #  #   ##  ##  #    #
//   ##     ####      #    #    #  # ## #  #    #
//   ##         #     #    ######  #    #  #####
//  #  #   #    #     #    #    #  #    #  #
// #    #   ####      #    #    #  #    #  #  This is the locator.
//


xstamp::xstamp( Widget xwidget, Gcm *xgcmx ) : topmap ( xwidget, xgcmx ), zoom_level(-1)
{
   set_num_blocks ( LOC_BLOCKS, LOC_BLOCKS ); // make it 2x the number of cells
}

xstamp::~xstamp()
{
}

void xstamp::set_optimum_size() // best fit w/o the hud pointer
{                               // HEY! this makes it 1:1 not ALL.
  TR_DEBUG0( AXIS_TOOL, BIT_13, 0, "xstamp::set_optimum_size()");

  if (DataSource)
    { 
      ev_BitMapDataCache *bmc = NULL;
      int cell_size = LOC_BLOCKS; // count_cols;
      int is_pbm = False;
      int rsize = 0, csize = 0;
      int zoom = 0;
      int orig_zoom = 0;

      //     if ( DataSource->GetViewMode() == EVM_Physical ) is_pbm = True;
      
      orig_zoom = DataSource->GetZoomLevel(); // get zoom level and restore it at the end! 

      for ( zoom=0; zoom<15; zoom++)
	{
	  DataSource->SetZoomLevel (zoom);
	  bmc = DataSource->GetDataCache(0); // get the 1st databit's cache
	  if ( bmc )
	    {
	      if ( is_pbm ) // work for physical bm!
		{
		  rsize = bmc->GetFullRowSize();
		  csize = bmc->GetFullColSize();
		}
	      else // logical bitmaps
		{
		  rsize = bmc->GetRowSize();
		  csize = bmc->GetColSize();
		}

	      TR_DEBUG4( AXIS_TOOL, BIT_13, 0, "xstamp::set_optimum_size() ispbm = %s, z=%d, rsz=%d, csz=%d",
			 is_pbm?"T":"F", zoom, rsize, csize );
	      
	      if ( (rsize <= cell_size )      
		   && ( csize <= cell_size ))
		{
		  zoom_level = zoom;
		  if ( zoom_level > 0 )
		    density = (int)pow ( (double)zoom_level, 2.0);
		  else density = 1; // to get 1:1 value to send to topview
		  
		  addrs = 1; // doesn NOT talk to the hud to get these values!!!
		  DataSource->SetZoomLevel (orig_zoom); // restore zoom
		  return;
		}
	    }
	}
      DataSource->SetZoomLevel (orig_zoom);
    }
}

void xstamp::DebugDump()
{
  fprintf ( stderr, "xstamp::DebugDump() this = %p\n", this );
  fprintf ( stderr, "Window size = %dx%d\n",
	    window_pixel_width, window_pixel_height );
  fprintf ( stderr, "Virtual Addresses = count_cols %d, count_rows %d\n", 
	    count_cols, count_rows  );
  fprintf ( stderr, "Block size in pixels = icell_width %d, icell_height %d\n",
	    icell_width, icell_height );
  fprintf ( stderr, "labeling offsets = gfx_row_offset %d, gfx_col_offset %d\n",
	    gfx_row_offset, gfx_col_offset );
  fprintf ( stderr, "lines = row %d, col %d\n",
	    row_lines, col_lines );
  fprintf ( stderr, "gcm = %p, window = 0x%lX\n",
	    Gcmo, win );
}

void xstamp::render() // create graphics from cached layout data
{
  TR_DEBUG1( AXIS_TOOL, BIT_13, 0, "xstamp::render() io = %d", io_number);
  int fail_display = LEGEND_MODE_PASSFAIL;

  if ( Gcmo == NULL ) return;

  if ( graphics2 )
    {
      delete graphics2;
      graphics2 =NULL;
    }
  if ( text2 )
    {
      delete text2;
      text2 = NULL;
    }

  graphics2 = new bulk_lines;
  text2 = new char_pointer_xyc;

  unsigned int wpw = window_pixel_width - gfx_col_offset;
  unsigned int wph = window_pixel_height - gfx_row_offset;
  
  // we need to ensure that we draw ONLY in multiples of cell/block origin points, 
  // otherwise, it wont work right, and we'll get migrating segments ( again ).
  int irow = 0, icol = 0/*, sr = 1, sc = 1*/;

  //if ( icell_height > 3 ) sr = 2;
  //if ( icell_width > 3 ) sc = 2;
  
  icol = icell_width * count_cols;
  irow = icell_height * count_rows;
  int num_segments = 0;

//   if ( DataSource )
//     {
//       addrs = DataSource->GetAddrPerCell();
//       density = DataSource->GetDensity();
//     }
//   else
//     {
//       addrs = 1;
//       density = 1;
//     }

  legend_gfx *legd = get_legend();

  if ( DataSource && io_number >= 0 )
    {
      ev_BitMapDataCache *bmdc = NULL;
      if ( DataSource->GetViewMode () ==  EVM_Logical )
	bmdc = DataSource->GetDataCache( zoom_level, io_number );
      else
	bmdc = DataSource->GetDataCache( zoom_level, PHYSICAL_IO ); // there is only 1 phy. locale
      if ( bmdc )
	{
	  if ( legd )
	    fail_display = legd->get_mode();
	  
	  double max_cellfails = (double)DataSource->GetMaxNumFails();
	  int got = 0;
	  for ( irow=0; irow<total_rows(); irow++) // draw fail boxes
	    {
	      for ( icol=0; icol<total_cols(); icol++)
		{
		  /// this is where we unpack the object data !!!!!!
		  got = bmdc->NumFails( irow+isrt_row, icol+isrt_col );
		  if ( fail_display == LEGEND_MODE_PASSFAIL ) // pass/fail/na
		    {
		      if ( got > 1 ) got = 1;
		    }
		  else  if ( fail_display == LEGEND_MODE_FAILPERCENT ) // percent display
		    {
		      if ( legd )
			got = legd->percent_to_bucket ( got, density );
		      else
			if ( got > 1 ) got = 1; 
		    }
		  else if ( fail_display == LEGEND_MODE_FAILVALUE ) //  pass/failrange/na
		    {
		      if ( legd )
			got = legd->value_to_bucket ( got ); // this is gonna be wrong most of the time.
		      else
			if ( got > 0 ) got = 1; 
		    }
		  set_cell( irow, icol, got+FAIL_COLOR_START );  // endy
		}
	    }
	  return;
	}
    }
  
  // fallback to nada....
  for ( irow = 0; irow<total_rows(); irow++) // draw fail boxes
    {
      for ( icol = 0; icol<total_cols(); icol++)
	{
	  set_cell( irow, icol, 10 ); 
	}
    }
}

void xstamp::x_events(Widget dav, XtPointer otpm, XEvent *event)
{
  xstamp *tm = (xstamp*)otpm;
  static int firstXpose = True;
  // static Time oldtime;
  
  if ( tm->get_active() == False ) return;
  
  switch (event->type)
    {
    case Expose:
      if (firstXpose)
        {
	  Dimension width = 0, height = 0;
	  XtVaGetValues ( dav, XmNwidth, &width, XmNheight, &height, NULL );
	  tm->set_display( XtWindow(dav), tm->get_gcm() );
	  tm->change_window_size ( width, height );
	  tm->recompute_geometry();
	  tm->render();
	  tm->draw_list();
	  if ( XtWindow(dav) > 0 ) firstXpose = False;    
        }

      do  // to compress the expose events in the queue
	{
       	  ;
	}
      while (XCheckWindowEvent(XtDisplay(dav),
     			       XtWindow(dav), ExposureMask, event));
      tm->draw_list ();
      break;
    case ConfigureNotify: // happend when the window is resized
      {
	XClearWindow ( XtDisplay(dav), XtWindow(dav) );
	tm->change_window_size (event->xconfigure.width, event->xconfigure.height );
	tm->recompute_geometry();
	tm->render();
	tm->draw_list();
      }
    break;
    case ButtonPress:
      tm->mouse_press( event->xbutton.x, event->xbutton.y, event->xbutton.button );	  
      break;
    case ButtonRelease:
      tm->mouse_release( event->xbutton.x, event->xbutton.y );
      break;
    case LeaveNotify:
      break;
    case MotionNotify: 
      // tm->mouse_press( event->xmotion.x, event->xmotion.y, event->xbutton.button );
      break;
    default :
      break;
    }
}

void xstamp::draw_list()
{
  TR_DEBUG2( AXIS_TOOL, BIT_13, 0, "xstamp::draw_list() graphics2 = 0x%X, win = %d", graphics2, win );
  if ( get_active() == False ) return;
  
  int num_streams = 0, stream_x = 0, events_x = 0;
  GC *gcv = NULL;
  XRectangle Rect[1];
  Rect[0].x = 0;
  Rect[0].y = 0;
  Rect[0].width = window_pixel_width;
  Rect[0].height = window_pixel_height;
  if ( win == 0 ) return;

  if ( graphics2 )
    {
      XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_3), 0, 0, Rect, 1, Unsorted ); 
      XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4), 0, 0, Rect, 1, Unsorted ); 
      XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_6), 0, 0, Rect, 1, Unsorted ); 
      //    XClearWindow ( Gcmo->get_display(), win  );
      XClearArea ( Gcmo->get_display(), win, 0, 0, window_pixel_width, gfx_row_offset, False ); 
      XClearArea ( Gcmo->get_display(), win, 0, 0, gfx_col_offset, window_pixel_height, False );

      int rr = 0, cc = 0, cell = 0;
      //int sr = 1, sc = 1;
  
      //if ( icell_height > 3 ) sr = 2;
      //if ( icell_width > 3 ) sc = 2;

      XRectangle box[1];
      for ( rr=0; rr<total_rows(); rr++)
        for ( cc=0; cc<total_cols(); cc++ )
          {
            cell = rr * total_rows() + cc;
            XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4),
                             Gcmo->get_color( cells[cell].get_color() ) );
            box[0].x = gfx_col_offset + (cc*icell_width);
            box[0].y = gfx_row_offset + (rr*icell_height);
            box[0].width = icell_width; // - sc;
            box[0].height = icell_height; // - sr;
            XFillRectangles ( Gcmo->get_display(), win, (GC)Gcmo->get_GC(GCM_4), box, 1 );
          }


      num_streams = graphics2->get_array_length();

	for ( stream_x = 0; stream_x < num_streams; stream_x++ )
	{
	  events_x = graphics2->n_lines( stream_x );
	  if ( events_x > 0  )
	    {
	      if ( graphics2->n_dash ( stream_x ) ) gcv = Gcmo->get_GC(GCM_6);
	      else gcv = Gcmo->get_GC(GCM_4);
	      XSetForeground ( Gcmo->get_display(), (GC)gcv,
			       Gcmo->get_color( graphics2->n_color( stream_x ) ) );
	      XDrawSegments ( Gcmo->get_display(), win, (GC)gcv,
			      graphics2->i_lines( stream_x ), events_x );
	    }
	}
    }
  if ( text2 )
    {
      xyc_node *text = NULL;
      int twidth = 0;
      for ( int nn=0; nn<text2->get_array_length(); nn++ )
	{
	  text = (xyc_node*)text2->get_index ( nn );
	  if ( text )
	    {
	      if ( text->get_buffer() )
		{
		  Gcmo->change_font_in_gc ( GCM_FONT_1, GCM_4 );   
		  XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(GCM_4),
				   Gcmo->get_color( text->get_color() ) );
		  twidth = 0;
		  if ( text->get_align() == DRAW_TO_LEFT ) // do aligment, the easy way.
		    {
		      twidth = XTextWidth ( Gcmo ->get_font(GCM_FONT_1 ),
					    text->get_buffer(), 
					    strlen( text->get_buffer()) );
		    }
		  if ( text->get_align() == DRAW_TO_CENTER  )
		    {
		      twidth = XTextWidth ( Gcmo ->get_font(GCM_FONT_1 ),
					    text->get_buffer(), 
					    strlen( text->get_buffer()) );
		      twidth /= 2;
		    }
		  XDrawString ( Gcmo->get_display(),
				win,
				(GC)Gcmo->get_GC(GCM_4),
				text->get_x()-twidth,
				text->get_y(), 
				text->get_buffer(), 
				strlen( text->get_buffer()) ); 
		}
	    }
	}
    }
}

void xstamp::mouse_locale( int FOR_DEBUG( xpixel ), int FOR_DEBUG( ypixel ) )
{

  TR_DEBUG3( AXIS_TOOL, BIT_13, 0, "mouse_locale::mouse_locale(%d, %d) io = %d", xpixel, ypixel, io_number );
}

void xstamp::mouse_press( int xpixel , int ypixel, int button )
{
  // subtract off the labeling offsets
  TR_DEBUG3( AXIS_TOOL, BIT_13, 0, "xstamp::mouse_press(%d,%d,%d)", xpixel, ypixel, button );

  xpixel -= gfx_col_offset;
  if ( xpixel < 0) xpixel = -1;
  else xpixel = xpixel/icell_width;
  
  ypixel -= gfx_row_offset;
  if ( ypixel < 0 ) ypixel = -1;
  else ypixel = ypixel/icell_height;

  if ( button == 1 )
    { 
      TR_DEBUG3( AXIS_TOOL, BIT_18, 0, "xstamp::mouse_press() Clicked at %d, %d, zd = %d",
		 xpixel*density, ypixel*density, density );
      locate_to ( xpixel*density , ypixel*density  );
    }
  else if ( button == 2 ) // same as big window, m2 zeros
    {
      locate_to ( 0,0 );
    }
}

void xstamp::mouse_release( int FOR_DEBUG( xpixel ), int FOR_DEBUG( ypixel ) )
{
  // subtract off the labeling offsets
  TR_DEBUG2( AXIS_TOOL, BIT_13, 0, "xstamp::mouse_release(%d,%d)", xpixel, ypixel );
}

void xstamp::mouse_double( int FOR_DEBUG( xpixel ), int FOR_DEBUG( ypixel ), int FOR_DEBUG( button ) )
{
  // subtract off the labeling offsets
  TR_DEBUG4( AXIS_TOOL, BIT_13, 0, "xstamp::mouse_double(%d,%d,%d) io = %d",
	     xpixel, ypixel, button, io_number );
}


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
