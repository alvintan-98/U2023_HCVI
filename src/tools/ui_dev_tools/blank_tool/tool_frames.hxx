////////////////////////////////////////////////////////////////////////////////////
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
// Copyright (C) LTX 2001
 

#ifndef TOOL_FRAMES_HXX
#define TOOL_FRAMES_HXX

#include <stdio.h>

#ifndef __stdlib_h
#include <stdlib.h>
#endif

#ifndef __string_h
#include <string.h>
#endif

#ifndef _strings_h
#include <strings.h>
#endif

#ifndef __math_h
#include <math.h>
#endif

#ifndef _Xm_h
#include <Xm/Xm.h>
#endif

#ifndef _XmText_h
#include <Xm/Text.h>
#endif

#include <Xm/CutPaste.h>
#include <SaUi_Utility.hxx>
#include <char_list.hxx>
#include <spreadsheet.hxx>
#include <Xm/DragDrop.h>
#include <Xm/AtomMgr.h>
#include <globalWid.hxx>
#include <CacheTable.hxx>
#include <Editorworks.hxx>
#include <TagAttribute.hxx>

#define NUM_STYLES 50


// conversion functions

shStyles name_to_shStyles ( const char *name );   
shDisplayMode name_to_shDisplayMode ( const char *name );
shAlignType name_to_shAlignType ( const char *name );
shJustifyType name_to_shJustifyType ( const char *name );
shHeadings name_to_shHeadings ( const char *name );
const char* shStyles_to_name ( shStyles name );
const char* shDisplayMode_to_name ( shDisplayMode name );
const char* shAlignType_to_name ( shAlignType name );
const char* shJustifyType_to_name ( shJustifyType name );
const char* shHeadings_to_name ( shHeadings name );
XFontStruct *name_to_font ( const char *name ); // how do we convert XFontStruct to name ?
Pixel name_to_pixel ( const char *name );
const char *pixel_to_name( Pixel name );


class xSheet;


enum cell_elements   // for XML reading and writing
{
  CELL_ROW,            ///  cell elements
  CELL_COL,
  CELL_STRING,
  STYLE_BASE,
  STYLE_MODFLAGS,
  STYLE_DISPLAYMODE,
  STYLE_TEXTJUSTIFY,
  STYLE_TEXTALIGN,
  STYLE_FONT,
  STYLE_FG,
  STYLE_BG,
  STYLE_BORDER,
  STYLE_MARK1,
  STYLE_MARK2,
  STYLE_TSCOLOR,
  STYLE_BSCOLOR,
  
  SHEET_ROWS,           /// sheet elements
  SHEET_COLS,
  SHEET_ROW_HEADING,
  SHEET_COL_HEADING,

  NONE_NONE           /////////////////// nada thing 
}; 

typedef struct shdata  // spreadsheet xml parser struct 
{
  xSheet *sheet_ptr;
  cell_elements read_context; // what are we doing NOW?
  char* style_base;            //   STYLE_BASE
  unsigned int style_modflag;  //   STYLE_MODFLAGS 
  char *style_displaymode;     //   STYLE_DISPLAYMODE
  char *style_justify;         //   STYLE_TEXTJUSTIFY,
  char *style_align;           //   STYLE_TEXTALIGN,
  char *style_font;            //   STYLE_FONT,
  char *style_fg;              //   STYLE_FG,
  char *style_bg;              //   STYLE_BG,
  char *style_border;          //   STYLE_BORDER,
  char *style_mark1;           //   STYLE_MARK1,
  char *style_mark2;           //   STYLE_MARK2,
  char *ts_color;              //   STYLE_TSCOLOR,
  char *bs_color;              //   STYLE_BSCOLOR,
  int cell_row;                //   CELL_ROW, 
  int cell_col;                //   CELL_COL,
  int cell_style;              //   CELL_STYLE,
  char* cell_string;           //   CELL_STRING
} AppCellData;


class cell_cell
{
protected:
  SHStyleData *cell_style;
  char *cell_string;
public:
  cell_cell() : cell_style (NULL), cell_string(NULL)
    {
      cell_style = new SHStyleData;
      cell_style->baseStyle = SH_STY_PLAIN;
      cell_style->fieldChangeFlags = 0;
      cell_style->flagsToSet = 0;
      cell_style->flagsToClear = 0;
      cell_style->flags = 0;
      cell_style->displayMode = SH_TEXT_MODE;
      cell_style->textJustify = SH_LEFT_JUSTIFY;
      cell_style->textVertAlign = SH_BOTTOM_ALIGN;
      cell_style->font = NULL;
      cell_style->background = 0L;
      cell_style->foreground = 0L;
      cell_style->borderMarkColor = 0L;
      cell_style->marker1Color = 0L;
      cell_style->marker2Color = 0L;
      cell_style->topShadowColor = 0L;
      cell_style->bottomShadowColor = 0L;
      cell_style->textLeft = 0;
      cell_style->textTop = 0;
      cell_style->textRight = 0; 
      cell_style->textBottom = 0;
    }
  virtual ~cell_cell()
    {
      if ( cell_string ) delete [] cell_string;
      if ( cell_style ) delete cell_style;
    }
  void set_string ( char *value )
    {
      if ( cell_string ) { delete [] cell_string; cell_string=NULL; }
      if ( value )
	{
	  int len = strlen ( value );
	  cell_string = new char [len+1];
	  strcpy ( cell_string, value );
	}
    }
  SHStyleData *get_style() { return cell_style; }
  char *get_string() { return cell_string; }
};

class MosaicAdapter : public SheetAdapter
{
public:
    MosaicAdapter(){};
    ~MosaicAdapter(){};
};

class xSheet : public SpreadsheetInterface
{
protected:
 // cell_cell **mosaic;     // persistent data storage
    MosaicAdapter * mosaic;

  int max_row, max_col;   // size of data
  char_list *ichange_font;        // for capture stings used to program styles, since
  char_list *ichange_background;  // the conversion back from these types isnt as easy.
  char_list *ichange_foreground;
  char_list *ichange_borderMarkColor;
  char_list *ichange_marker1Color;
  char_list *ichange_marker2Color;
  char_list *ichange_topShadowColor;
  char_list *ichange_bottomShadowColor;
  
public:
  xSheet();
  ~xSheet();

  // sheet i/o
  Boolean StoreCellText(int row, int col, const char *text,Boolean isCellOp=True,SHUndoEvent* shEvent = NULL);
  char *FetchCellText(int row, int col, Boolean useValue=True, Boolean isCellOp=True);
  void FetchCellStyle(int row, int col, SHStyleData *style);
  void DrawCell(int row, int col );
  void SelectionChange(); // 1-25-02

  /// data storage methods
  void init_cells ( int row, int col );
  void makeCell(int ss_row, int ss_col, AppCellData *celldata=NULL);

  const char *get_cell_string ( int row, int col );
  const SHStyleData *get_cell_style ( int row, int col );
  void set_cell_string ( int row, int col, char *string );
    
  // xml file support
  void save_to_xml ( char* filename );
  void read_from_xml ( char *fiename );
  void impress_cell ( AppCellData *);
  void express_style ( FILE *, const SHStyleData *, int );  

  // change database
  void change_font ( int, int, char* );
  void change_background ( int, int, char* );
  void change_foreground ( int, int, char* );
  void change_borderMarkColor ( int, int, char* );
  void change_marker1Color ( int, int, char* );
  void change_marker2Color ( int, int, char* );
  void change_topShadowColor ( int, int, char* );
  void change_bottomShadowColor ( int, int, char* );
  void change_clear ( int row, int col );
  
};



#endif
