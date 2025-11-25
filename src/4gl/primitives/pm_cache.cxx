//
// Copyright (C) LTX 1998
//               ALL RIGHTS RESERVED
//
// Author: Val Greene
// Module: pm_cache.cxx
// Created: Jul 08, 1998
// Description: used as a replacement for EVO_Icons, since OT no longer
//   serves as a shared icon creator, and you can no longer really share
//   icons anymore, since a tool set no longer has to reside on a single
//   xserver. So each tool will allocate its own icons, and remove them
//   when they are done with them. Make sure you call the pm_cache
//   destructor, or you will get an xserver memory leak, which ultimately
//   are fatal.
//
// the sentinal mode ( LTXun02509 ) allows the user to have one
// photo file be used for all named pixmap entries in the pm_cache

#include <pm_cache.hxx>

static char Token[256]; // globals in this file ...
static char *p_pos = NULL;
static signed int *color_lut = NULL;
static int isXPM = FALSE;

// http://www.motifzone.net/tmd/articles/Kurt_Huhner/jun96.html
// http://www.motifzone.net/tmd/articles/Kurt_Huhner/june96_pixmap_func.html
// by Kurt Huhner
// Copyright © 1995-96 Kurt Huhner, All Rights Reserved. Used With Permission.
/*===========================================================================*/
/*==========================    CreateXpmPixmap    ==========================*/
/*===========================================================================*/

Pixmap CreateXpmPixmap(Widget widget, XpmImage *xpm)
{
    Display *display = NULL;
    Window window = 0L;
    Pixmap pixmap = None, shapemask= None, temp= None;

    /************************************************************/
    /*  Get the display and window.                             */
    /************************************************************/
    display = XtDisplay(widget);
    window = XtWindow(widget);
    if ( window == 0 )
      window = DefaultRootWindow(display);


    /**************************************************************/
    /*  Create the pixmap and, if neccessary, make it transparent */
    /**************************************************************/
    XpmCreatePixmapFromXpmImage(display, window, xpm,
              &temp, &shapemask, NULL);
    if (shapemask > 0)
    {
        pixmap = CreateTransparentPixmap(widget, temp,
                        shapemask, xpm->width, xpm->height);
        XFreePixmap(display, temp);
        XFreePixmap(display, shapemask);
    }
    else
        pixmap = temp;

    return pixmap;
}


/*===========================================================================*/
/*======================    CreateTransparentPixmap    ======================*/
/*===========================================================================*/

Pixmap CreateTransparentPixmap(Widget parent, Pixmap pixmap, Pixmap mask,
                               unsigned int width, unsigned int height)
{
    GC gc;
    XGCValues gcvalues;
    Pixmap transpix = None;
    Display *display = NULL;
    Window window = 0L;
    Screen *screen = NULL;
    Pixel background = 0L, foreground = 1L;


    /************************************************************/
    /*  Get the display, window, screen and background and      */
    /*  foreground colors from the parent.                      */
    /************************************************************/
    display = XtDisplay(parent);
    window = XtWindow(parent);
    if ( window == 0 ) window = DefaultRootWindow(display ); // added 3-13-02 VG
    screen = DefaultScreenOfDisplay(display);
    XtVaGetValues(parent, XmNbackground, &background,
                          XmNforeground, &foreground, NULL);


    /************************************************************/
    /*  Allocate the new pixmap.                                */
    /************************************************************/
    transpix = XCreatePixmap(display, window, width, height,
                             DefaultDepthOfScreen(screen));


    /************************************************************/
    /*  Create a GC to fill in the pixmap - no clipping and the */
    /*  foreground color the same as the background color.      */
    /************************************************************/
    gcvalues.background = background;
    gcvalues.foreground = background;
    gcvalues.clip_mask = 0;
    gc = XtAllocateGC(parent, 0, GCBackground | GCForeground | GCClipMask,
                      &gcvalues, 0, 0);
    XFillRectangle(display, transpix, gc, 0, 0, width, height);


    /************************************************************/
    /*  Now set the clipping mask and copy the pixmap into the  */
    /*  new pixmap.                                             */
    /************************************************************/
    XSetClipMask(display, gc, mask);
    XCopyArea(display, pixmap, transpix, gc, 0, 0, width, height, 0, 0);


    /************************************************************/
    /*  Reset the clipmask and free the GC.                     */
    /************************************************************/
    XSetClipMask(display, gc, 0);
    XtReleaseGC(parent, gc);

    return transpix;
}






void pm_cache::DebugDump()
{
  fprintf ( stderr, "pm_cache:: DebugDump()\n" );
  fprintf ( stderr, "sentinal_mode = %d, sentinal_index = %d \n",
	    use_sentinal_mode, sentinal_pm_index );
  for (int nn=0; nn<MAX_PIXMAPS; nn++)
    {
      // 32_to_64_porting
      fprintf ( stderr, "%3d  %s = %0*lX %dx%d\n",
		nn,
		pm_names->get_entry(nn)== NULL?"NULL": pm_names->get_entry(nn),
		int(sizeof(Pixmap)<<1), pm[nn],
		pm_width[nn],
		pm_height[nn] );
    }
}

void pm_cache::set_sentinal_mode( int value ) // LTXun02509 flowTool take awhile to come up...
{
  use_sentinal_mode = value;
}

void pm_cache::set_sentinal_index( int value )  // LTXun02509 flowTool take awhile to come up...
{
  sentinal_pm_index = value;
}

int pm_cache::get_sentinal_mode() // LTXun02509 flowTool take awhile to come up...
{
  return (use_sentinal_mode);
}

int pm_cache::get_sentinal_index() // LTXun02509 flowTool take awhile to come up...
{
  return (sentinal_pm_index);
}

int pm_cache::find_empty()
{
  if ( get_sentinal_mode() == False )
    {
      for ( int nn=0; nn<MAX_PIXMAPS; nn++)
	if ( pm[nn] == None ) return nn;
    }
  else // LTXun02509 where gonna do it by name
    {
      char *entryx = NULL;
      for (int mm=0; mm<MAX_PIXMAPS; mm++)
	{
	  entryx = pm_names->get_entry(mm);
	  if ( entryx == NULL ) return mm;
	  if ( entryx[0] = '\n' ) return mm;
	  if ( strlen (entryx) < 1 ) return mm;
	}
    }

  return -1; // bad, bad, bad
}

int pm_cache::find_name( const char *name )
{
  if ( name == NULL ) return -1;
  for (int nn=0; nn<MAX_PIXMAPS; nn++)
    if ( pm_names->get_entry(nn) && name && pm[nn] != None )
      if ( strcmp(pm_names->get_entry(nn), name) == 0 )
	return nn;
  return -1;
}

pm_cache::pm_cache( Window wid, Display *dpy ) :
  pm_names (NULL),
  num_pm (-1),
  seed_wid(wid),
  display(dpy),
  sentinal_pm_index (0),
  use_sentinal_mode(False),  // LTXun02509 flowTool take awhile to come up...
  colors (NULL),   // LTXtr14414 Get ride of the out of color error messages.
  parent_w ( NULL)
{

  for (int nn=0; nn< MAX_PIXMAPS; nn++)
    {
      pm[nn] = None;
      pm_width[nn] = 0;
      pm_height[nn] = 0;
    }

  pm_names = new char_list ( MAX_PIXMAPS, 128 );

  if ( seed_wid == 0 )
    {
      seed_wid = DefaultRootWindow(display);
    }
}

pm_cache::pm_cache( Widget parent ) :
  pm_names (NULL),
  num_pm (-1),
  seed_wid(0),
  display(NULL),
  sentinal_pm_index (0),
  use_sentinal_mode(False),  // LTXun02509 flowTool take awhile to come up...
  colors(NULL),              // LTXtr14414 Get ride of the out of color error messages.
  parent_w(parent)
{
  for (int nn=0; nn< MAX_PIXMAPS; nn++)
    {
      pm[nn] = None;
      pm_width[nn] = 0;
      pm_height[nn] = 0;
    }
  pm_names = new char_list ( MAX_PIXMAPS, 128 );
  display = XtDisplay (parent_w);
  seed_wid = XtWindow (parent_w);
  if ( seed_wid == 0 )
    {
       seed_wid = DefaultRootWindow(display);
    }
}


pm_cache::~pm_cache()
{
  for ( int nn=0; nn<MAX_PIXMAPS; nn++) // zip pixmap list
    {
      if ( pm[nn] != None )
	{
	  XFreePixmap ( display, pm[nn] );
	  pm[nn] = None;
	}
    }
  delete pm_names;
  delete [] colors; // 1-19-99 VG LTXun01284
}


Pixmap pm_cache::get_pm( const char *name )
{
  if ( name == NULL ) return None;

  int which = find_name (name);
  if ( which == -1 ) // not there, create
  {
      which = find_empty();

    if(find_file_type(name) >= 0)
    {
      if(!isXPM)
      {
          load_ph_file ( name, which );
      }
      else
      {
         load_xpm_file ( name, which );
      }
      if ( which > num_pm ) num_pm = which+1;
      return ( get_pm_at( which ) );
    }
   else return None;
  }
  else // just get it.
  {
      return ( get_pm_at( which ));
  }
}

Pixmap pm_cache::get_pm_at( int number )
{
  if ( number >= 0 && number <= num_pm )
    {
      if ( get_sentinal_mode() == True )
	{
	  return ( pm[get_sentinal_index()] );// LTXun02509
	}
      else
	return ( pm[number] );
    }
  else return None;
}

int pm_cache::get_pm_height( int number )
{
  if ( number >= 0 && number <= num_pm ) return ( pm_height[number] );
  else return -1;
}

int pm_cache::get_pm_width( int number ) // missing!
{
  if ( number >= 0 && number <= num_pm ) return ( pm_width[number] );
  else return -1;
}


int pm_cache::get_num()
{
  return num_pm;
}

void pm_cache::photo_error ( const char *strg, int line_number )
{
#ifndef DO_SAUILIB
    TR_DEBUG2(ICON, BIT_12, 0, "EXIT pm_cache::photo_error(%s, %d)", strg, line_number );
#else
    fprintf ( stderr, "photo_error Warning: %s on line %d\n", strg, line_number ); // SPR 103618
#endif
}

int  pm_cache::is_in ( char target, const char *selection )
{
    while ( *selection )
    {
      if ( target == *selection ) return 1;
      selection++;
    }
    return 0;
}

/* recogonised keywords in a .ph file */
/* if any more keywords are needed they will have to be added here */
int  pm_cache::find_keyword ( char *instr )
{
    if ( ! strcmp ( "data",    instr ) ) return ( 0 ); /* data directive read y_size lines litterally */
    if ( ! strcmp ( "mono",    instr ) ) return ( 1 ); /* mono server data directive                  */
    if ( ! strcmp ( "color",   instr ) ) return ( 2 ); /* build local color lookup table              */
    if ( ! strcmp ( "x_size",  instr ) ) return ( 3 ); /* how many pixels in x direction              */
    if ( ! strcmp ( "y_size",  instr ) ) return ( 4 ); /* how many pixels in y direction              */
    if ( ! strcmp ( "comment", instr ) ) return ( 5 ); /* comment - rest of line is ignored           */
    return ( -1 ); /* failure */
}

void pm_cache::get_token()
{
    char *p = NULL;

    p = Token;
    while ( *p_pos == ' ' || *p_pos == '\t' ) p_pos++; /* skip white space and tab */
    if ( *p_pos == '\0' ||  *p_pos == '\n'  ) /* at end of line */
    {
       *p++ = '\0';
       return;
    }
        if ( is_in(*p_pos,".,;?!") ) /* other terminators */
        {
           *p = *p_pos;
           p++;
           p_pos++;
           *p = '\0';
           return;
        }
    while ( *p_pos != ' ' && *p_pos != '\n' && *p_pos != '\t' && *p_pos != is_in(*p_pos,".,;:?!") && *p_pos )
    {
       *p = ( isupper(*p_pos) ? tolower (*p_pos++) : *p_pos++ );
                /* reads word until termination */
       p++;
    }
    *p='\0';
}

int pm_cache::load_ph_file ( const char *name, int slot, const char* the_look_into ) // returns 1 on error, 0 on success
{
  int has_loaded = 0, line = 1, token_number = 0, byte_count = 0, kwd = 0, i = 0, j = 0, n = 0;
  char target_char = ' ', builder = ' ', buffer[132];
  FILE *fp = NULL;
  int photo_w=0, photo_h=0, lut_index=0, bitmap_pad = 8;   /// 24 bit work=0, 12-3-97 VG;
  XImage *loader = NULL;    /* new Real image struct from atari_image 10/20/89 VG */
  char *ld = NULL;
  Window window = seed_wid;


  if ( window == 0 )
    {
      photo_error ( "Creation window invalid", -1);
      return ( 1 );
    }

  if ( display == 0 )
    {
      photo_error ( "Creation display invalid", -1);
      return ( 1 );
    }

  if ( slot == -1  )
    {
      slot = find_empty();
      if ( slot == -1 )
	{
	  photo_error ( "photo cache full", -1);
	  return ( 1 );
	}
    }

  if (get_sentinal_mode() == True ) // LTXun02509 4-15-99 VG
    {
      pm_names->set_entry ( slot, name ); // setup name
      pm_width[slot] = pm_width[get_sentinal_index()];
      pm_height[slot] =  pm_height[get_sentinal_index()];
      return 0; // success, kind of...
    }

  int screen = DefaultScreen(display);
  GC gcm = DefaultGC(display, screen);
  Colormap cmap = DefaultColormap( display, screen );
  XColor colorc = { 0, 0, 0, 0, '\0', '\0' };
  int Planes = XDisplayPlanes (display, screen);
  char nonmae[128];

  const char *real_disk_file = find_icon_file(name, the_look_into);

  if ( real_disk_file == NULL )
    {
      sprintf ( nonmae, "%s not found", name == NULL? "NULL" : name );
      photo_error ( nonmae, -1);
      return 1;
    }

  fp = fopen ( real_disk_file, "r");
  if ( fp )
    {
      color_lut = (signed int*)::malloc ( sizeof(signed int) * (LUT_SIZE)); /* create local color lookup table*/
      while ( fgets (buffer, 132, fp ) )
	{
	  p_pos = buffer;
	  token_number = 0;
	  do
	    {
	      get_token();
	      if ( *Token )
		{
		  if ( token_number == 0 )
		    {
		      kwd = find_keyword ( Token );
		      switch ( kwd )
			{
			case 0: /* data ignore rest of line and read the next YSIZE+1 lines litterally */
			  if ( Planes == 1 )  /* skip this sections next photo_height lines too */
			    {
			      char *build_line = (char*)::malloc ( sizeof( char) * ( photo_w + 3  ));
			      if ( build_line )
				{
				  for ( i=0; i<photo_h; i++)
				    {
				      fgets ( build_line, photo_w+2, fp );   /* read and dump lines */
				      line++;
				    }
				  ::free ( build_line );    /* free buffer */
				}
			    }
			  else  /* process color image */
			    {
			      if ( Planes > 16) bitmap_pad = 32;  // 24bit color work
			      else if ( Planes > 8) bitmap_pad = 16;
			      else bitmap_pad = 8;
			      pm[slot]=XCreatePixmap ( display, window, photo_w, photo_h, Planes);
			      loader = XCreateImage( display,
						     DefaultVisual( display, screen ),
						     DefaultDepth( display, screen ),
						     ZPixmap,
						     0,
						     NULL,
						     photo_w,
						     1,  /// do it line by line !!!
						     bitmap_pad,
						     0);

			      ld = new char [loader->bytes_per_line]; // get the image space ...
			      if ( ld )
				{
				  loader->data = ld;
				  if ( photo_w > 0 )
				    {
				      char *build_line = new char [ sizeof( char) * ( photo_w + 3 ) ];
				      for ( i=0; i<photo_h; i++) ////// do scan lines
					{
					  if ( fgets ( build_line, photo_w+2, fp ) )
					    {
					      for ( j=0; j<photo_w; j++)
						{
						  n = build_line[j] - '0';
						  if ( n > EV_ICON_LUT_SIZE || n < 0 ) n = 0;
						  XPutPixel ( loader, j,0, color_lut[n] ); // 12-4-97 VG
						}
					      XPutImage ( display, (Pixmap)pm[slot], gcm, loader,
							  0, 0,
							  0, i,
							  loader->width, 1 );
					      if ( slot > num_pm ) num_pm = slot + 1;
					      pm_names->set_entry ( slot, name ); // setup name
					      pm_width[slot] = photo_w;
					      pm_height[slot] = photo_h;
					    }
					  // else photo_error ( "ERROR READING IMAGE DATA", line );
					  line ++;
					}
				      delete [] build_line;  /* free buffer *///104427 10-18-2005 MEM

					  if ( loader->data )
					    {
					      delete [] loader->data;
					      loader->data = NULL;
					}
					  XDestroyImage( loader );
					  loader = NULL;

				      has_loaded = 1;
				    }
				  // else photo_error ( "DATA ERROR : XSIZE < 1", line );
				}
			      // else photo_error ( "DATA ERROR : couldnt allocate xlate ", line );
			    }
			  break;
			case 1: /* MONO data ignore rest of line and read next YSIZE+1 lines litterally */
			  if ( Planes > 1 )  /* swat lines in color mode ... */
			    {
			      char *build_line = (char*)::malloc ( sizeof( char) * ( photo_w + 3  ));
			      if ( build_line )
				{
				  for ( i=0; i<photo_h; i++)
				    {
				      fgets ( build_line, photo_w+2, fp ); line++;
				    }
				  ::free ( build_line );  /* free buffer */
				}
			    }
			  else
			    {
			      ld = (char *)::malloc ( photo_w * photo_h );
			      if ( ld )
				{
				  if ( photo_w > 0 )
				    {
				      byte_count = 0;
				      char *build_line = (char*)::malloc ( sizeof( char) * ( photo_w + 3  ));
				      for ( i=0; i<photo_h; i++)
					{
					  if ( fgets ( build_line, photo_w+2, fp ) )
					    {
					      for ( j=0; j<photo_w; j+=8)
						{
						  builder = 0x00;
						  if ( build_line[j+0] - '0' == 1 ) builder += 0x01;
						  if ( build_line[j+1] - '0' == 1 ) builder += 0x02;
						  if ( build_line[j+2] - '0' == 1 ) builder += 0x04;
						  if ( build_line[j+3] - '0' == 1 ) builder += 0x08;
						  if ( build_line[j+4] - '0' == 1 ) builder += 0x10;
						  if ( build_line[j+5] - '0' == 1 ) builder += 0x20;
						  if ( build_line[j+6] - '0' == 1 ) builder += 0x40;
						  if ( build_line[j+7] - '0' == 1 ) builder += 0x80;
						  ld [byte_count] = builder; /* fill matrix */
						  byte_count++;
						}
					    }
					  //  else photo_error ( "ERROR READING IMAGE DATA", line );
					  line ++;
					}
				      ::free ( build_line );  /* free buffer */
				      pm[slot] = XCreateBitmapFromData( display, window, ld, photo_w, photo_h );
				      if ( slot > num_pm ) num_pm = slot + 1;
				      pm_names->set_entry ( slot, name ); // setup name
				      pm_width[slot] = photo_w;
				      pm_height[slot] = photo_h;
				      has_loaded = 1;
				      ::free(ld);  /*  deallocate data buffer */
				    }
				  // else photo_error ( "DATA ERROR : XSIZE < 1", line );
				}
			      // else photo_error ( "DATA ERROR : couldnt allocate xlate ", line );
			    }
			  break;
			case 2: /* build color table */
                          get_token();
                          if ( *Token ) /* data area descriptor */
			    { /* valid range = '0'..'Z'  ( 42 descriptors ) */
			      /*   lut_index = toupper (Token[0]) - '0';   build lut index    */
			      target_char = islower( Token[0] ) ? toupper ( Token[0] ) : Token[0];
			      lut_index = target_char - '0';  /* build lut index */
			      //  if ( lut_index < 0 ) photo_error ( "COLOR LUT < 0", line );
			      //  if ( lut_index > EV_ICON_LUT_SIZE ) photo_error ( "COLOR LUT > MAX", line );
			    }
			  //  else photo_error ( "DATA DESCRIPTOR INDEX MISSING", line );
                          get_token();
                          if ( *Token ) /* X color for this index */
			    {   ////////  changed 7/26/90 jrw ///////////
			      if ( Planes > 1 ) /* color mode */
				{
				  if (XParseColor(display, cmap, Token, &colorc ) == 0 )
				    color_lut[lut_index] = get_close_color (display, cmap, colorc );  // LTXtr14414
				  else
				    {
				      if (XAllocColor(display, cmap, &colorc) == 0)
					color_lut[lut_index] = get_close_color ( display, cmap, colorc ); // LTXtr14414
				      else
					color_lut[lut_index] = colorc.pixel;
				    }
				}
			      else  /* MONO mode */
				color_lut[lut_index] = 0;  /* white */
			    }
			  // else  photo_error ( "X COLOR MISSING", line );
                          break;
			case 3: /* x_size  */
                          get_token();
                          if ( *Token ) /* number of X pixels */
			    {
                              photo_w = atoi ( Token ); /* grab number */
			      //  if ( photo_w < 1 ) photo_error ( "XSIZE = 0", line );
			    }
			  //  else photo_error ( "XSIZE MISSING", line );
                          break;
			case 4: /* y_size  */
                          get_token();
                          if ( *Token ) /* number of Y pixels */
			    {
			      photo_h = atoi ( Token ); /* grab number */
			      //    if ( photo_h < 1 )  photo_error ( "YSIZE = 0", line );
			    }
			  //  else photo_error ( "YSIZE MISSING", line );
                          break;
			case 5: /* comment */
                          /* make Token NULL to quit tokenization of the rest of this line  */
                          Token[0] = '\0';
                          break;
			default : /* noise */
                          /* no action or error message. */
                          break;
			}   /* end switch      */
		    }      /* end token 0     */
		}         /* end valid token */
	    } while ( *Token );  /* end do   */
	  line ++;
	}               /* end while lines */
      fclose ( fp );  /* close file */
      color_map_action ( display, cmap, EVOICON_DUMP_CMAP );  // LTXtr14414 free up color cache
      ::free ((char*) color_lut );  /* free color lut */
      if ( has_loaded == 0 )
	{
	  if ( Planes == 1 )
	    photo_error ( "Photo::load() Never loaded mono pixmap when Planes = 1", line );
	  else
	    photo_error ( "Photo::load() Never loaded color pixmap when Planes = 8", line );
	  return (1);
	}
      return (0); // success !
    }                  /* end file */
  else
    {
      photo_error ( "Couldnt open requested photo file", 0 );
      return (1);
    }
}

void pm_cache::color_map_action ( Display *dpy, Colormap cmap, int state )  // aquire, dump and
{                                                          // maintain cmap color search buffer
  switch (state)
    {
    case EVOICON_GET_CMAP:
      {
	if ( colors == NULL ) // capture the current state of the colormap
	  {
	    int ii=0, ncolors = 255;
	    colors = new XColor[ncolors];                         // make'm
	    for (ii=0; ii<ncolors; ii++) colors[ii].pixel = ii;   // prime'm
	     XQueryColors(dpy, cmap, colors, ncolors );            // get'm
	     for (ii=0; ii<ncolors; ii++) colors[ii].pad = 0;      // condition'm
	  }
      }
    break;
    case EVOICON_DUMP_CMAP:  // remove our cache o colors
      {
	if ( colors )
	  {
	    delete [] colors;
	    colors = NULL;
	  }
      }
    break;
    case EVOICON_CMAP_1:  // undefined actions... for future use.
    case EVOICON_CMAP_2:
    case EVOICON_CMAP_3:
    case EVOICON_CMAP_4:
    default :
       break;
    }
}


int pm_cache::get_close_color ( Display *dpy, Colormap cmap, XColor target ) // returns a close color index in 8 bit servers
{
  signed int pass = 0;
  int ii=0, rx=0, ncolors = 255;
  unsigned short tolerence = (unsigned short)(0xffff * 0.09 );
  XColor tcolor;

  if ( colors == NULL ) color_map_action ( dpy, cmap, EVOICON_GET_CMAP );

  for ( ii=0; ii<128; ii++) // start at beginning AND middle ...
    {
      pass = ii;
      if ( colors[pass].pad == 0 ) // assume these are private color cells, unshareable
      if ( ( colors[pass].red > target.red - tolerence && colors[pass].red < target.red + tolerence )
	   && ( colors[pass].green > target.green - tolerence && colors[pass].green < target.green + tolerence )
	   && ( colors[pass].blue > target.blue - tolerence && colors[pass].blue < target.blue + tolerence ))
	{
	  tcolor.red = colors[pass].red;
	  tcolor.green = colors[pass].green;
	  tcolor.blue = colors[pass].blue;
	  rx = XAllocColor (  dpy, cmap, &tcolor );
	  if ( rx != 0 )
	    {
	      delete [] colors;
	      colors = NULL;
	      //     TR_DEBUG1( ICON, BIT_12, 0, "EVO_Icon::get_close_color () t1>>> got cell %d",  tcolor.pixel );
	      return ( tcolor.pixel );
	    }
	  else colors[pass].pad = 0xff; // tag as unusable
	}
      pass = ii+127;
      if ( colors[pass].pad == 0 ) // assume these are private color cells, unshareable
      if ( ( colors[pass].red > target.red - tolerence && colors[pass].red < target.red + tolerence )
	   && ( colors[pass].green > target.green - tolerence && colors[pass].green < target.green + tolerence )
	   && ( colors[pass].blue > target.blue - tolerence && colors[pass].blue < target.blue + tolerence ))
	{
	  tcolor.red = colors[pass].red;
	  tcolor.green = colors[pass].green;
	  tcolor.blue = colors[pass].blue;
	  rx = XAllocColor ( dpy, cmap, &tcolor );
	  if ( rx != 0 )
	    {
	      delete [] colors;
	      colors = NULL;
	      //  TR_DEBUG1( ICON, BIT_12, 0, "EVO_Icon::get_close_color () t1>>> got cell %d",  tcolor.pixel );
	      return ( tcolor.pixel );
	    }
	  else colors[pass].pad = 0xff; // tag as unusable
	}
    }

  tolerence = (unsigned short)(0xffff * 0.25 ); //loosen tolerences (25%) do it again
  for ( ii=0; ii<128; ii++) // start at beginning and middle ...
    {
      pass = ii;
      if ( colors[pass].pad == 0 ) // assume these are private color cells, unshareable
      if ( ( colors[pass].red > target.red - tolerence && colors[pass].red < target.red + tolerence )
	   && ( colors[pass].green > target.green - tolerence && colors[pass].green < target.green + tolerence )
	   && ( colors[pass].blue > target.blue - tolerence && colors[pass].blue < target.blue + tolerence ))
	{
	  tcolor.red = colors[pass].red;
	  tcolor.green = colors[pass].green;
	  tcolor.blue = colors[pass].blue;
	  rx = XAllocColor (  dpy, cmap, &tcolor );
	  if ( rx != 0 )
	    {
	      delete [] colors;
	      colors = NULL;
	      //   TR_DEBUG1( ICON, BIT_12, 0, "EVO_Icon::get_close_color () t2>>> got cell %d",  tcolor.pixel );
	      return ( tcolor.pixel );
	    }
	}
      pass = ii+127;
      if ( colors[pass].pad == 0 )// assume these are private color cells, unshareable
      if ( ( colors[pass].red > target.red - tolerence && colors[pass].red < target.red + tolerence )
	   && ( colors[pass].green > target.green - tolerence && colors[pass].green < target.green + tolerence )
	   && ( colors[pass].blue > target.blue - tolerence && colors[pass].blue < target.blue + tolerence ))
	{
	  tcolor.red = colors[pass].red;
	  tcolor.green = colors[pass].green;
	  tcolor.blue = colors[pass].blue;
	  rx = XAllocColor (  dpy, cmap, &tcolor );
	  if ( rx != 0 )
	    {
	      delete [] colors;
	      colors = NULL;
	      //   TR_DEBUG1( ICON, BIT_12, 0, "EVO_Icon::get_close_color () t2>>> got cell %d",  tcolor.pixel );
	      return ( tcolor.pixel );
	    }
	}
    }
  return (0);
}


int pm_cache::load_xpm_data ( char **data_string, int slot ) // 3-13-02 VG
{
  int has_loaded = 0, line = 1, token_number = 0, xpm_line = 1;
  int bitmap_pad = 8;   /// 24 bit work, 12-3-97 VG;
  char *ld = NULL;
  Window window = seed_wid;
  char name[40];


  if ( window == 0 )
    {
      photo_error ( "Creation window invalid", -1);
      return ( 1 );
    }

  if ( display == 0 )
    {
      photo_error ( "Creation display invalid", -1);
      return ( 1 );
    }

  if ( slot == -1  )
    {
      slot = find_empty();
      if ( slot == -1 )
	{
	  photo_error ( "photo cache full", -1);
	  return ( 1 );
	}
    }


  sprintf ( name, "icon%d", slot );

  if (get_sentinal_mode() == True ) // LTXun02509 4-15-99 VG
    {
      pm_names->set_entry ( slot, name ); // setup name
      pm_width[slot] = pm_width[get_sentinal_index()];
      pm_height[slot] =  pm_height[get_sentinal_index()];
      return 0; // success, kind of...
    }

  int screen = DefaultScreen(display);
  GC gcm = DefaultGC(display, screen);
  Colormap cmap = DefaultColormap( display, screen );
  XColor colorc = { 0, 0, 0, 0, '\0', '\0' };     //default color is white
  int Planes = XDisplayPlanes (display, screen);

  XpmAttributes xattr;
  XpmImage xxpm;  // make transparent icons
  int status = 0;

  status = XpmCreateXpmImageFromData( data_string, &xxpm, NULL );

  if ( parent_w == NULL )
    {
      XpmCreatePixmapFromXpmImage(display, window, &xxpm, &pm[slot], NULL, &xattr);
      if ( slot > num_pm ) num_pm = slot + 1;
      pm_names->set_entry ( slot, name ); // setup name
      if(status != XpmSuccess)
	{
	  char err_msg[132];
	  sprintf(err_msg, "Xpm related - %s" , XpmGetErrorString(status));
	  photo_error ( err_msg, -1);
	  return 0;
	}
      else
	{
	  pm_width[slot] = xattr.width;
	  pm_height[slot] = xattr.height;
	}
    }
  else
    {
      pm[slot] = CreateXpmPixmap( parent_w, &xxpm);
      if ( pm[slot] != 0 )
	{
	  pm_width[slot] = xxpm.width;
	  pm_height[slot] = xxpm.height;
	}

      if ( slot > num_pm ) num_pm = slot + 1;
      pm_names->set_entry ( slot, name ); // setup name
    }
  XpmFreeXpmImage(&xxpm);

  return (0); // success !
}

int pm_cache::load_xpm_file ( const char *name, int slot, const char* the_look_into ) // returns 1 on error, 0 on success
{
  int has_loaded = 0, line = 1, token_number = 0, xpm_line = 1;
  FILE *fp = NULL;
  int bitmap_pad = 8;   /// 24 bit work, 12-3-97 VG;
  char *ld = NULL;
  Window window = seed_wid;

  if ( window == 0 )
    {
      photo_error ( "Creation window invalid", -1);
      return ( 1 );
    }

  if ( display == 0 )
    {
      photo_error ( "Creation display invalid", -1);
      return ( 1 );
    }

  if ( slot == -1  )
    {
      slot = find_empty();
      if ( slot == -1 )
	{
	  photo_error ( "photo cache full", -1);
	  return ( 1 );
	}
    }

  if (get_sentinal_mode() == True ) // LTXun02509 4-15-99 VG
    {
      pm_names->set_entry ( slot, name ); // setup name
      pm_width[slot] = pm_width[get_sentinal_index()];
      pm_height[slot] =  pm_height[get_sentinal_index()];
      return 0; // success, kind of...
    }

  int screen = DefaultScreen(display);
  GC gcm = DefaultGC(display, screen);
  Colormap cmap = DefaultColormap( display, screen );
  XColor colorc = { 0, 0, 0, 0, '\0', '\0' };     //default color is white
  int Planes = XDisplayPlanes (display, screen);
  char nonmae[128];
  XpmAttributes xattr;

  xattr.valuemask = 0; // initialize this, otherwise crash city. 4/11/02 VG

  const char *real_disk_file = find_icon_file(name, the_look_into);

  if ( real_disk_file == NULL )
    {
      sprintf ( nonmae, "%s not found", name == NULL? "NULL" : name );
      photo_error ( nonmae, -1);
      return 1;
    }

  if ( parent_w == NULL )
    {
      int status = XpmReadFileToPixmap(display,
				       window,
				       (char*)real_disk_file, &pm[slot],
				       NULL, &xattr);

      if ( slot > num_pm ) num_pm = slot + 1;
      pm_names->set_entry ( slot, name ); // setup name

      if(status != XpmSuccess)
	{
	  char err_msg[132];
	  sprintf(err_msg, "Xpm related - %s" , XpmGetErrorString(status));
	  photo_error ( err_msg, -1);
	  return 0;
	}
      else
	{
	  pm_width[slot] = xattr.width;
	  pm_height[slot] = xattr.height;
	}
    }
  else
    {
      XpmImage xxpm;  // make transparent icons
      // XpmCreateXpmImageFromData( (char**)real_disk_file, &xxpm, NULL);
      XpmReadFileToXpmImage ( (char*)real_disk_file, &xxpm, NULL);
      pm[slot] = CreateXpmPixmap( parent_w, &xxpm);

      if ( pm[slot] != 0 )
	{
	  pm_width[slot] = xxpm.width;
	  pm_height[slot] = xxpm.height;
	}

      XpmFreeXpmImage(&xxpm);
      if ( slot > num_pm ) num_pm = slot + 1;
      pm_names->set_entry ( slot, name ); // setup name
    }

  return (0); // success !
}



const char* pm_cache::find_icon_file(const char* fname, const char* the_look_into )
{
    const char *real_disk_file = tr_find_file ( getenv ( "BITMAP_PATH" ), fname);
    if(( real_disk_file == NULL ) && the_look_into && the_look_into[0] )
       real_disk_file = tr_find_file( the_look_into, fname );
    return real_disk_file;
}


int pm_cache::find_file_type(const char *name, const char* the_look_into)
{
  FILE *fp = NULL;

  char nonmae[128];
  const char *real_disk_file = find_icon_file(name, the_look_into);
  char buffer[132];
  if ( real_disk_file == NULL )
    {
      sprintf ( nonmae, "%s not found", name == NULL? "NULL" : name );
      photo_error ( nonmae, -1);
      return (-1);
    }

  fp = fopen ( real_disk_file, "r");
  if ( fp )
    {
      while ( fgets (buffer, 132, fp ) )
        {
          p_pos = buffer;
          do
          {
             get_token();
             if ( !strcmp(Token, "XPM") || !strcmp(Token, "xpm"))
             {
                isXPM = TRUE;
                fclose(fp);
                return (0);
             }
             else if( !strcmp(Token, "X_SIZE") || !strcmp(Token, "x_size"))
             {
                isXPM = FALSE;
                fclose(fp);
                return (0);
             }
          } while(*Token);
        }
            photo_error ( "Wrong icon file type. Can not open.", 0 );
            return (-1);
    }
   else
     {
        photo_error ( "Couldnt open requested photo file", 0 );
        return (-1);
     }
}




int pm_cache::load_file ( const char *name, int slot, const char* the_look_into ) // returns 1 on error, 0 on success
{

    if(find_file_type(name, the_look_into) >= 0)
    {
      if(!isXPM)
      {
         return( load_ph_file( name, slot, the_look_into ));
      }
      else
      {
         return( load_xpm_file( name, slot, the_look_into ));
      }
    }
    return (-1);

}

