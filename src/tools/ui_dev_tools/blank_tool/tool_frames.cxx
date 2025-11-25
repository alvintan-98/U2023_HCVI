////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2001 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// Copyright (C) LTX 2001
// Author: Val Greene
// Created: May 4, 2001


#ifndef TOOL_FRAMES_HXX
#include <tool_frames.hxx>
#endif

#define SS_CELLS 27

const char* shStyles_to_name ( shStyles name )
{
  if ( name == SH_STY_PLAIN ) return "SH_STY_PLAIN";
  else if ( name == SH_STY_ROW_HEADING ) return "SH_STY_ROW_HEADING";
  else if ( name == SH_STY_COL_HEADING ) return "SH_STY_COL_HEADING";
  else if ( name == SH_STY_READ_ONLY ) return "SH_STY_READ_ONLY";
  else if ( name == SH_STY_BOLD ) return "SH_STY_BOLD";
  else if ( name == SH_STY_GRAPHIC ) return "SH_STY_GRAPHIC";
  else if ( name == SH_STY_MIXED ) return "SH_STY_MIXED";
  else if ( name == SH_STY_TOGGLE_BUTTON ) return "SH_STY_TOGGLE_BUTTON";
  else return "SH_STY_PLAIN";
}

shStyles name_to_shStyles ( const char *name )
{
  if ( name == NULL ) return SH_STY_PLAIN; 
  else if ( strcmp (name, "SH_STY_PLAIN" ) == 0 ) return SH_STY_PLAIN;
  else if ( strcmp (name, "SH_STY_ROW_HEADING" ) == 0 ) return SH_STY_ROW_HEADING;
  else if ( strcmp (name, "SH_STY_COL_HEADING" ) == 0 ) return SH_STY_COL_HEADING;
  else if ( strcmp (name, "SH_STY_READ_ONLY" ) == 0 ) return SH_STY_READ_ONLY;
  else if ( strcmp (name, "SH_STY_BOLD" ) == 0 ) return  SH_STY_BOLD;
  else if ( strcmp (name, "SH_STY_GRAPHIC" ) == 0 ) return SH_STY_GRAPHIC;
  else if ( strcmp (name, "SH_STY_MIXED" ) == 0 ) return SH_STY_MIXED ;
  else if ( strcmp (name, "SH_STY_TOGGLE_BUTTON" ) == 0 ) return SH_STY_TOGGLE_BUTTON;
  else return SH_STY_PLAIN;
}

const char* shDisplayMode_to_name ( shDisplayMode name )
{
  if ( name == SH_TEXT_MODE ) return "SH_TEXT_MODE";
  if ( name == SH_GRAPHICS_MODE ) return "SH_GRAPHICS_MODE";
  if ( name == SH_MIXED_MODE ) return "SH_MIXED_MODE";
  if ( name == SH_TOGGLE_BUTTON_MODE ) return "SH_TOGGLE_BUTTON_MODE";
  return "SH_TEXT_MODE";
}

shDisplayMode name_to_shDisplayMode ( const char *name )
{
  if ( name == NULL ) return SH_TEXT_MODE;
  else if ( strcmp (name, "SH_TEXT_MODE" ) == 0 ) return SH_TEXT_MODE;
  else if ( strcmp (name, "SH_GRAPHICS_MODE" ) == 0 ) return SH_GRAPHICS_MODE;
  else if ( strcmp (name, "SH_MIXED_MODE" ) == 0 ) return SH_MIXED_MODE;
  else if ( strcmp (name, "SH_TOGGLE_BUTTON_MODE" ) == 0 ) return SH_TOGGLE_BUTTON_MODE;
  else return SH_TEXT_MODE;
}

const char* shAlignType_to_name ( shAlignType name )
{
  if ( name == SH_BOTTOM_ALIGN ) return "SH_BOTTOM_ALIGN";
  else if ( name == SH_TOP_ALIGN ) return "SH_TOP_ALIGN";
  else if ( name == SH_CENTER_ALIGN ) return "SH_CENTER_ALIGN";
  else return "SH_BOTTOM_ALIGN"; 
}

shAlignType name_to_shAlignType ( const char *name )
{
  if ( name == NULL ) return SH_BOTTOM_ALIGN;
  else if ( strcmp (name, "SH_BOTTOM_ALIGN" ) == 0 ) return  SH_BOTTOM_ALIGN;
  else if ( strcmp (name, "SH_TOP_ALIGN" ) == 0 ) return SH_TOP_ALIGN;
  else if ( strcmp (name, "SH_CENTER_ALIGN" ) == 0 ) return SH_CENTER_ALIGN;
  else return SH_BOTTOM_ALIGN;
}

const char* shJustifyType_to_name ( shJustifyType name )
{
  if ( name == SH_LEFT_JUSTIFY ) return "SH_LEFT_JUSTIFY";
  else if ( name == SH_RIGHT_JUSTIFY ) return "SH_RIGHT_JUSTIFY";
  else if ( name == SH_CENTER_JUSTIFY ) return "SH_CENTER_JUSTIFY";
  else return "SH_LEFT_JUSTIFY";
}

shJustifyType name_to_shJustifyType ( const char *name )
{
  if ( name == NULL )   return SH_LEFT_JUSTIFY;
  else if ( strcmp (name, "SH_LEFT_JUSTIFY" ) == 0 ) return SH_LEFT_JUSTIFY;
  else if ( strcmp (name, "SH_RIGHT_JUSTIFY" ) == 0 ) return SH_RIGHT_JUSTIFY;
  else if ( strcmp (name, "SH_CENTER_JUSTIFY" ) == 0 ) return SH_CENTER_JUSTIFY;
  else return SH_LEFT_JUSTIFY;
} 

const char* shHeadings_to_name ( shHeadings name )
{
  if ( name == SH_NO_HEADING ) return "SH_NO_HEADING";
  else if ( name == SH_NUMBERED ) return "SH_NUMBERED";
  else if ( name == SH_SMALL_LETTERED ) return "SH_SMALL_LETTERED";
  else if ( name == SH_CAP_LETTERED ) return "SH_CAP_LETTERED";
  else if ( name == SH_HEADING_STRING_LIST ) return "SH_HEADING_STRING_LIST";
  else return "SH_NO_HEADING";
}

shHeadings name_to_shHeadings ( const char *name )
{
  if ( name == NULL ) return SH_NO_HEADING;
  else if ( strcmp (name, "SH_NO_HEADING" ) == 0 ) return SH_NO_HEADING;
  else if ( strcmp (name, "SH_NUMBERED" ) == 0 ) return SH_NUMBERED;
  else if ( strcmp (name, "SH_SMALL_LETTERED" ) == 0 ) return SH_SMALL_LETTERED;
  else if ( strcmp (name, "SH_CAP_LETTERED" ) == 0 ) return SH_CAP_LETTERED;
  else if ( strcmp (name, "SH_HEADING_STRING_LIST" ) == 0 ) return SH_HEADING_STRING_LIST;
  else return SH_NO_HEADING;
}

XFontStruct *name_to_font ( const char *name ) 
{
   return XLoadQueryFont(XtDisplay(mainWindow), name );
}

Pixel name_to_pixel ( const char *name ) 
{
  XColor colorDef, exact;
  XAllocNamedColor( XtDisplay(mainWindow), 
		    DefaultColormapOfScreen(XtScreen(mainWindow)),
		    name,
		    &colorDef, 
		    &exact);
  return colorDef.pixel;
}

const char *pixel_to_name( Pixel name )
{
  XColor color;
  static char str[20];

  color.pixel = name;   
  color.flags = DoRed|DoGreen|DoBlue;
  XQueryColor ( XtDisplay(mainWindow),
		DefaultColormapOfScreen(XtScreen(mainWindow)),
		&color );
  sprintf ( str, "#%04X%04X%04X", color.red, color.green, color.blue );
  return (const char*)str;
}

xSheet::xSheet() : SpreadsheetInterface(), mosaic ( NULL), max_row(0), max_col(0),
  ichange_font (NULL),
  ichange_background (NULL), 
  ichange_foreground (NULL), 
  ichange_borderMarkColor (NULL),
  ichange_marker1Color (NULL), 
  ichange_marker2Color (NULL),
  ichange_topShadowColor (NULL),
  ichange_bottomShadowColor (NULL)
{

  init_cells ( SS_CELLS, SS_CELLS );
  SetDimensions ( SS_CELLS, SS_CELLS );
  SetColHeading( SH_SMALL_LETTERED );



  SetRowHeading( SH_CAP_LETTERED );
#if ROW_STUFF_CORES
  int nn = 0, rows = SS_CELLS;
  
  char **m_Column_Headings = new char*[rows + 1];
  for(nn = 0; nn < rows; nn++) 
    {
      m_Column_Headings[nn] = SHStrDup("foofoo");
    }
  m_Column_Headings[rows] = NULL; // null terimated array of strings
  
  for(nn = 0; nn < rows+1; nn++) 
    fprintf ( stderr, "%d) %s \n",nn,  m_Column_Headings[nn]? m_Column_Headings[nn]:"NULL" );
  ///// this is broken in the spreadsheet widget
  SetRowHeading(SH_HEADING_STRING_LIST);
  SetRowHeadings((const char **)m_Column_Headings);
  
  delete [] m_Column_Headings;
  m_Column_Headings = NULL;
#endif  
}

xSheet::~xSheet()
{  
  if ( mosaic ) delete mosaic;
  delete ichange_font;  ichange_font = NULL; 
  delete ichange_background;  ichange_background = NULL; 
  delete ichange_foreground ; ichange_foreground  = NULL;
  delete ichange_borderMarkColor;  ichange_borderMarkColor = NULL; 
  delete ichange_marker1Color ; ichange_marker1Color = NULL ;
  delete ichange_marker2Color ;  ichange_marker2Color  = NULL; 
  delete ichange_topShadowColor;  ichange_topShadowColor = NULL; 
  delete ichange_bottomShadowColor;  ichange_bottomShadowColor = NULL; 
}

void xSheet::init_cells ( int row, int col ) 
{
  int irow=0, icol=0;
  
  delete ichange_font;  ichange_font = NULL; 
  delete ichange_background;  ichange_background = NULL; 
  delete ichange_foreground ; ichange_foreground  = NULL;
  delete ichange_borderMarkColor;  ichange_borderMarkColor = NULL; 
  delete ichange_marker1Color ; ichange_marker1Color = NULL ;
  delete ichange_marker2Color ;  ichange_marker2Color  = NULL; 
  delete ichange_topShadowColor;  ichange_topShadowColor = NULL; 
  delete ichange_bottomShadowColor;  ichange_bottomShadowColor = NULL; 
  
  if ( mosaic ) 
    {  
      delete mosaic;
      mosaic = NULL;
    }
  if ( mosaic == NULL )  // no matrix exists, create one
    {
      mosaic = new MosaicAdapter();
    } 

  ichange_font = new char_list (1, 80 );
  ichange_background = new char_list (1, 80 );
  ichange_foreground  = new char_list (1, 80 );
  ichange_borderMarkColor = new char_list (1, 80 );
  ichange_marker1Color = new char_list (1, 80 );
  ichange_marker2Color = new char_list (1, 80 );
  ichange_topShadowColor = new char_list (1, 80 );
  ichange_bottomShadowColor = new char_list (1, 80 );
  
  max_col = col;
  max_row = row;  
}

const char *xSheet::get_cell_string ( int row, int col ) 
{
  if ( row > max_row || col > max_col || row < 0 || col < 0)
    return (NULL);

  CacheCell * cell = mosaic->GetCell(row, col);
  if ( cell ) 
    return cell->FetchCellDisplayStr();
  return NULL;  
}

void xSheet::set_cell_string ( int row, int col, char *string ) 
{
  if ( row > max_row || col > max_col || row < 0 || col < 0 )
    return;
  CacheCell * cell = mosaic->GetCell(row, col);
  if(cell == NULL)
    {
      makeCell(row, col);
      cell = mosaic->GetCell(row,col);
  }

  if(cell)
  {
      cell->StoreCellDisplayStr(string);
      cell->StoreCellCmdStr(string);
  }
}

const SHStyleData *xSheet::get_cell_style ( int row, int col ) 
{
  if ( row > max_row || col > max_col || row < 0 || col < 0 )
    return NULL;

  CacheCell * cell = mosaic->GetCell(row, col);
  if(cell == NULL)
  {
      makeCell(row, col);
      cell = mosaic->GetCell(row,col);
  }
  if(cell)
    return cell->FetchCellStyle();

  return NULL;  
}

Boolean xSheet::StoreCellText(int row, int col, const char *str, Boolean isCellOp, SHUndoEvent*)
{
  set_cell_string ( row, col, (char*)str );
  return True;
}

char *xSheet::FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp)
{
  return SHStrDup( get_cell_string(row, col) );
}

void xSheet::FetchCellStyle(int row, int col, SHStyleData *stylen )
{  
  if ( row > max_row || col > max_col || row < 0 || col < 0 )  // core avoidance
    return;
  if (get_cell_style ( row, col ))
      memcpy(stylen, get_cell_style ( row, col ), sizeof(SHStyleData));
}

void xSheet::DrawCell(int row, int col )
{
//   Widget wid = GetWidget();  
//   Display *display = XtDisplay( wid );
//   Window window = XtWindow(wid);
//   GC gc = GetGC(row, col);  
//   int left, top, right, bottom;
//   GetCellLocation(row, col, left, top, right, bottom);
//   XCopyArea( display, pin_bitmap, window, gc,
// 	     0, 0, 16, 16,
// 	     left,
// 	     top );  // do icon
}


void xSheet::change_font ( int row, int col, char* str ) 
{
  if ( row > max_row || col > max_col || row < 0 || col < 0 )
    return;
  ichange_font->set_entry (row*max_col + col, str );
}

void xSheet::change_background ( int row, int col, char* str ) 
{
  if ( row > max_row || col > max_col || row < 0 || col < 0 )
    return;
  ichange_background->set_entry (row*max_col + col, str );
}

void xSheet::change_foreground ( int row, int col, char* str ) 
{
  if ( row > max_row || col > max_col || row < 0 || col < 0 )
    return;
  ichange_foreground->set_entry (row*max_col + col, str );
}

void xSheet::change_borderMarkColor ( int row, int col, char* str )   
{
  if ( row > max_row || col > max_col || row < 0 || col < 0 )
    return;
  ichange_borderMarkColor->set_entry (row*max_col + col, str );
}

void xSheet::change_marker1Color ( int row, int col, char* str ) 
{
  if ( row > max_row || col > max_col || row < 0 || col < 0 )
    return;
  ichange_marker1Color->set_entry (row*max_col + col, str );
}

void xSheet::change_marker2Color ( int row, int col, char* str )  
{
  if ( row > max_row || col > max_col || row < 0 || col < 0 )
    return;
  ichange_marker2Color->set_entry (row*max_col + col, str );
}

void xSheet::change_topShadowColor ( int row, int col, char* str ) 
{
  if ( row > max_row || col > max_col || row < 0 || col < 0 )
    return;
  ichange_topShadowColor->set_entry (row*max_col + col, str );
}

void xSheet::change_bottomShadowColor ( int row, int col, char* str ) 
{
  if ( row > max_row || col > max_col || row < 0 || col < 0 )
    return ;
  ichange_bottomShadowColor->set_entry (row*max_col + col, str );
}

void xSheet::change_clear ( int row, int col  ) 
{
  if ( row > max_row || col > max_col || row < 0 || col < 0 )
    return;

  mosaic->ZapCell(row, col);

  ichange_font->set_entry (row*max_col + col, NULL );
  ichange_background->set_entry (row*max_col + col, NULL );
  ichange_foreground ->set_entry (row*max_col + col, NULL );
  ichange_borderMarkColor->set_entry (row*max_col + col, NULL );
  ichange_marker1Color->set_entry (row*max_col + col, NULL );
  ichange_marker2Color->set_entry (row*max_col + col, NULL );
  ichange_topShadowColor->set_entry (row*max_col + col, NULL );
  ichange_bottomShadowColor->set_entry (row*max_col + col, NULL );
}

void xSheet::SelectionChange()  // 1-25-02
{

}

void xSheet::read_from_xml ( char *fiename )
{

}



//// XML outputs

void xSheet::save_to_xml ( char* filename )
{
  if ( filename == NULL ) return;
  int row = 0, col = 0;
  const char *str = NULL;
  FILE *fp = fopen ( filename, "w" );
  if ( fp )
    {
      fprintf ( fp, "<spreadsheet>\n" );
      fprintf ( fp, "<sheet>\n" );
      fprintf ( fp, "\t<sheet_rows>%d</sheet_rows>\n", max_row );
      fprintf ( fp, "\t<sheet_cols>%d</sheet_cols>\n", max_col );
      fprintf ( fp, "</sheet>\n" );
      fprintf ( fp, "<cells>\n" );
      for ( row = 0; row < max_row; row ++ ) 
	{
	  for ( col = 0; col < max_col; col++ ) 
	    {

	      if ( str = get_cell_string ( row, col ) )
		{
		  fprintf ( fp, "\t<cell>\n" );
		  fprintf ( fp, "\t  <cell_row>%d</cell_row>\n", row );
		  fprintf ( fp, "\t  <cell_col>%d</cell_col>\n", col );
 		  fprintf ( fp, "\t  <cell_string>%s</cell_string>\n", str );
		  express_style ( fp, get_cell_style ( row, col), row*max_col + col );
		  fprintf ( fp, "\t</cell>\n" );
		}  
	    }
	}
      fprintf ( fp, "</cells>\n" );
      fprintf ( fp, "</spreadsheet>\n" );
      fclose(fp);
    }
}
 
void xSheet::express_style ( FILE *fpx, const SHStyleData *temp_style, int flat_index )
{
  if ( fpx && temp_style )
    {
      char *str = NULL;
      fprintf ( fpx, "\t  <style_base>%s</style_base>\n", 
		shStyles_to_name( (shStyles)temp_style->baseStyle));

      if ( temp_style->fieldChangeFlags > 0 )
	fprintf ( fpx, "\t  <style_modflag>%u</style_modflag>\n", temp_style->fieldChangeFlags );
      
      if ( temp_style->fieldChangeFlags & SH_CHANGE_DISPLAY_MODE )
	{
	  fprintf ( fpx, "\t  <style_displaymode>%s</style_displaymode>\n",
		    shDisplayMode_to_name (temp_style->displayMode ));
	}
      if ( temp_style->fieldChangeFlags & SH_CHANGE_TEXT_JUSTIFY )
	{      
	  fprintf ( fpx, "\t  <style_justify>%s</style_justify>\n",
		    shJustifyType_to_name( temp_style->textJustify  ));
	}
      if ( temp_style->fieldChangeFlags & SH_CHANGE_TEXT_VERT_ALIGN )
	{      
	  fprintf ( fpx, "\t  <style_align>%s</style_align>\n", 
		    shAlignType_to_name ( temp_style->textVertAlign )); 
	}
      if ( temp_style->fieldChangeFlags & SH_CHANGE_FONT)
	{
	  if ( str = ichange_font->get_entry (flat_index) )
	  fprintf ( fpx, "\t  <style_font>%s</style_font>\n", str );
	}
      if ( temp_style->fieldChangeFlags & SH_CHANGE_FOREGROUND )
	{
	  if ( str = ichange_foreground->get_entry (flat_index) )
	    fprintf ( fpx, "\t  <style_fg>%s</style_fg>\n", str );
	}
      if ( temp_style->fieldChangeFlags & SH_CHANGE_BACKGROUND)
	{      
	  if ( str = ichange_background->get_entry (flat_index) )
	    fprintf ( fpx, "\t  <style_bg>%s</style_bg>\n", str );	 
	}
      if ( temp_style->fieldChangeFlags & SH_CHANGE_BORDER_MARK_COLOR )
	{      
	  if ( str = ichange_background->get_entry (flat_index) )
	    fprintf ( fpx, "\t  <style_border>%s</style_border>\n", str );	 
	}
      if ( temp_style->fieldChangeFlags & SH_CHANGE_MARKER_1_COLOR )
	{
	  if ( str = ichange_marker1Color->get_entry (flat_index) )
	    fprintf ( fpx, "\t  <style_mark1>%s</style_mark1>\n", str );	 
	}
      if ( temp_style->fieldChangeFlags & SH_CHANGE_MARKER_2_COLOR )
	{
	  if ( str = ichange_marker2Color->get_entry (flat_index) )
	    fprintf ( fpx, "\t  <style_mark2>%s</style_mark2>\n", str );	 
	}
      if ( temp_style->fieldChangeFlags & SH_CHANGE_TOP_SHADOW_COLOR  )
	{
	  if ( str = ichange_topShadowColor->get_entry (flat_index) )
	    fprintf ( fpx, "\t  <style_ts>%s</style_ts>\n", str );	 
	}
      if ( temp_style->fieldChangeFlags & SH_CHANGE_BOTTOM_SHADOW_COLOR )
	{
	  if ( str = ichange_bottomShadowColor->get_entry (flat_index) )
	    fprintf ( fpx, "\t  <style_bs>%s</style_bs>\n", str );	 
	}
    }
}
  
/// makeCell is a little different here b/c of the way the data is pushed in.
/// here we pass in the celldata b/c otherwise, I won't have a data source.
/// in a normal envision ss, we'll already have a data source lying around
void xSheet::makeCell(int ss_row, int ss_col, AppCellData *celldata)
{
    SHStyleData temp_style;
    int cache_col = mosaic->SSColToCache(ss_col);
    int cache_row = mosaic->SSRowToCache(ss_row);

    CacheCellBuilder builder;

    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));  

    builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(celldata?celldata->cell_string:NULL)));
    builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(celldata?celldata->cell_string:NULL)));

    builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(celldata?name_to_shStyles(celldata->style_base):SH_STY_PLAIN)); 

    if(celldata)
    {
  if ( celldata->style_modflag & SH_CHANGE_DISPLAY_MODE )
    {
        fprintf( stderr, "xSheet::makeCell can't do the SH_CHANGE_DISPLAY_MODE thing no Tag defined\n");
        //        temp_style->changeDisplayMode( name_to_shDisplayMode (celldata->style_displaymode));
    }
  if ( celldata->style_modflag & SH_CHANGE_TEXT_JUSTIFY )
    {      
        builder.SetAttribute(ATTR_JUSTIFYCATION,new IntAData(name_to_shJustifyType(celldata->style_justify)));                              
    }
  if ( celldata->style_modflag & SH_CHANGE_TEXT_VERT_ALIGN )
    {      
        builder.SetAttribute(ATTR_ALIGNMENT,new IntAData(name_to_shAlignType(celldata->style_align)));                              
    }
  if ( celldata->style_modflag & SH_CHANGE_FONT)
    {
        fprintf( stderr, "xSheet::makeCell can't do the change_font thing no Tag defined\n");
        //change_font ( celldata->cell_row, celldata->cell_col, celldata->style_font ); 
        //temp_style->changeFont ( name_to_font (celldata->style_font));
    }
  if ( celldata->style_modflag & SH_CHANGE_FOREGROUND )
    {
        builder.SetAttribute(ATTR_FG_COLOR,new PixelAData(name_to_pixel (celldata->style_fg)));                              
    }
  if ( celldata->style_modflag & SH_CHANGE_BACKGROUND)
    {      
        builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(name_to_pixel (celldata->style_bg)));                              
    }
  if ( celldata->style_modflag & SH_CHANGE_BORDER_MARK_COLOR )
    {      
        builder.SetAttribute(ATTR_BORDER_MARK_COLOR,new PixelAData(name_to_pixel (celldata->style_border)));                              
    }
  if ( celldata->style_modflag & SH_CHANGE_MARKER_1_COLOR )
    {
        builder.SetAttribute(ATTR_MARKER_1_COLOR,new PixelAData(name_to_pixel (celldata->style_mark1)));                              
    }
  if ( celldata->style_modflag & SH_CHANGE_MARKER_2_COLOR )
    {
        builder.SetAttribute(ATTR_MARKER_2_COLOR,new PixelAData(name_to_pixel (celldata->style_mark2)));                              
    }
  if ( celldata->style_modflag & SH_CHANGE_TOP_SHADOW_COLOR  )
    {
        builder.SetAttribute(ATTR_TOP_SHADOW_COLOR,new PixelAData(name_to_pixel (celldata->ts_color)));                              
    }
  if ( celldata->style_modflag & SH_CHANGE_BOTTOM_SHADOW_COLOR )
    {
        builder.SetAttribute(ATTR_BOTTOM_SHADOW_COLOR,new PixelAData(name_to_pixel (celldata->bs_color)));                              
      }    
    }

    CacheCell * cell = builder.MakeCacheCell();
    mosaic->SetCell(cell, cache_row, cache_col);

}
void xSheet::impress_cell ( AppCellData *celldata ) // takes xml recorded data and impresses it into a cell
{
  makeCell(celldata->cell_row, celldata->cell_col, celldata);

  if ( celldata->style_modflag & SH_CHANGE_FONT)
    {
      // cheating like crazy, b/c I don't know how much font support I need in this.
      CacheCell * cell = mosaic->GetCell(celldata->cell_row, celldata->cell_col);
      if(cell)
      {
          SHStyleData * style = (SHStyleData * )cell->FetchCellStyle();
          style->changeFont ( name_to_font (celldata->style_font));
      }
    }
}

