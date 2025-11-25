////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#ifndef SHEET_WORKS_HXX
	#include <Sheetworks.h>
#endif

#ifndef _WX_GDICMNH__
	#include <wx/gdicmn.h>
#endif

#ifndef _GRIDCELLCHOICERENDERER_H_INCLUDED_
	#include "GridCellChoiceRenderer.h"
#endif

#ifndef _GRIDCELLICONRENDERER_H_INCLUDED_
#endif
#ifndef UNISON_FRAMEWORK_H
  #include <UnisonFramework.h>
#endif
#include <wx/combo.h>

using namespace std;

extern int evm_is_spec_param( const char *param_name );	// defined in ev_motif_common.cxx but function doesn't contain motif.

#include <wx/arrimpl.cpp> // this is a magic incantation which must be done!
WX_DEFINE_OBJARRAY(CacheDisplayGroupArray);
WX_DEFINE_OBJARRAY(CacheRowArray);

// 130330 02-16-2011 MEM one list for the toggle BitMaps rather than one for each instance
// of the 
wxImageList g_toggles;

static const wxString comboz[] =
{
	_T("combo1"),
	_T("combo2"),
	_T("combo3")
};

const char *checked[]={
"16 16 9 1",
"c c #4464ac",
"# c #5c5c5c",
"d c #a4b3d6",
"f c #a9b8d9",
"g c #b2bfdc",
"a c #dddddd",
"e c #dee4f0",
". c #e6e6e6",
"b c #ffffff",
"................",
"................",
"..#############.",
"..#aaaaaaaaaaa#.",
"..#abbbbbbbbbb#.",
"..#abbbbbbbcdb#.",
"..#abbbbbbcceb#.",
"..#abbbbbcccbb#.",
"..#abffbgccbbb#.",
"..#afccfccbbbb#.",
"..#abcccccbbbb#.",
"..#abbfccbbbbb#.",
"..#abbbbcbbbbb#.",
"..#abbbbbbbbbb#.",
"..#############.",
"................"};

const char *unchecked[]={
"16 16 3 1",
". c None",
"# c #5c5c5c",
"a c #dddddd",
"................",
"................",
"..#############.",
"..#aaaaaaaaaaa#.",
"..#a..........#.",
"..#a..........#.",
"..#a..........#.",
"..#a..........#.",
"..#a..........#.",
"..#a..........#.",
"..#a..........#.",
"..#a..........#.",
"..#a..........#.",
"..#a..........#.",
"..#############.",
"................"};

/// helper function to calculate the appropreiate cell width (in pixels) for the given cell
int CalculateCellWidth(CacheCellWx * cell, wxClientDC *dc,int min_column_width, int max_column_width, int current_col_width)
{
  int CELL_MARGIN = 3, BORDER_WIDTH = 2;
  if(cell == NULL || dc == NULL)
  {
    return -1;
  }

  // for this case, I'm only doing the display. When I do the
  // rebuild of the wrapper, I'll have to do it based upon display mode
  wxSize displayExt(min_column_width, 25);
  if(cell && cell->FetchCellDisplayStr())
  {
    displayExt = dc->GetTextExtent(cell->FetchCellDisplayStr());
  }

  // TODO: adjust for icon size if necessary
  int column_width = displayExt.GetWidth() + 2 * CELL_MARGIN + BORDER_WIDTH;
  column_width = min(max_column_width, column_width);
  column_width = max(min_column_width, column_width);

  // column_width is a legal width now
  current_col_width = max(column_width,current_col_width);
  return current_col_width;
}

//
// In practice all C++ implementations use malloc for memory allocation
// and don't do any additional processing on their allocated memory, but
// theoretically, mixing malloc and delete is not allowed.  This is just
// a C++ safe version of strdup.
//
// char *SHStrDup(const char *string)
// {
//   if (string == NULL)
//     string = "";
//   char *newStr = new char[strlen(string) + 1];
//   strcpy(newStr, string);
//   return newStr;
// }

// utility function, this will get defines 
// for the numbers at a later date. 11-22-06 VG
wxColour LTXConfigAccess::get_named_color ( int number )
{
	wxColourDatabase mycolors;
	switch( number )
	{
		case 0: return(mycolors.Find ("WHITE" ));
		case 1: return(mycolors.Find ("BLACK" ));
		case 2: return(mycolors.Find ("AQUAMARINE" ));
		case 3: return(mycolors.Find ("BLUE" ));
		case 4: return(mycolors.Find ("BLUE VIOLET" ));
		case 5: return(mycolors.Find ("BROWN" ));
		case 6: return(mycolors.Find ("CADET BLUE" ));
		case 7: return(mycolors.Find ("CORAL" ));
		case 8: return(mycolors.Find ("CORNFLOWER BLUE" ));
		case 9: return(mycolors.Find ("CYAN" ));
		case 10: return(mycolors.Find ("DARK GREY" ));
		case 11: return(mycolors.Find ("DARK GREEN" ));
		case 12: return(mycolors.Find ("DARK OLIVE GREEN" ));
		case 13: return(mycolors.Find ("DARK ORCHID" ));
		case 14: return(mycolors.Find ("DARK SLATE BLUE" ));
		case 15: return(mycolors.Find ("DARK SLATE GREY" ));
		case 16: return(mycolors.Find ("DARK TURQUOISE" ));
		case 17: return(mycolors.Find ("DIM GREY" ));
		case 18: return(mycolors.Find ("FIREBRICK" ));
		case 19: return(mycolors.Find ("FOREST GREEN" ));
		case 20: return(mycolors.Find ("GOLD" ));
		case 21: return(mycolors.Find ("GOLDENROD" ));
		case 22: return(mycolors.Find ("GREY" ));
		case 23: return(mycolors.Find ("GREEN" ));
		case 24: return(mycolors.Find ("GREEN YELLOW" ));
		case 25: return(mycolors.Find ("INDIAN RED" ));
		case 26: return(mycolors.Find ("KHAKI" ));
		case 27: return(mycolors.Find ("LIGHT BLUE" ));
		case 28: return(mycolors.Find ("LIGHT GREY" ));
		case 29: return(mycolors.Find ("LIGHT STEEL BLUE" ));
		case 30: return(mycolors.Find ("LIME GREEN" ));
		case 31: return(mycolors.Find ("MAGENTA" ));
		case 32: return(mycolors.Find ("MAROON" ));
		case 33: return(mycolors.Find ("MEDIUM AQUAMARINE" ));
		case 34: return(mycolors.Find ("MEDIUM BLUE" ));
		case 35: return(mycolors.Find ("MEDIUM FOREST GREEN" ));
		case 36: return(mycolors.Find ("MEDIUM GOLDENROD" ));
		case 37: return(mycolors.Find ("MEDIUM ORCHID" ));
		case 38: return(mycolors.Find ("MEDIUM SEA GREEN" ));
		case 39: return(mycolors.Find ("MEDIUM SLATE BLUE" ));
		case 40: return(mycolors.Find ("MEDIUM SPRING GREEN" ));
		case 41: return(mycolors.Find ("MEDIUM TURQUOISE" ));
		case 42: return(mycolors.Find ("MEDIUM VIOLET RED" ));
		case 43: return(mycolors.Find ("MIDNIGHT BLUE" ));
		case 44: return(mycolors.Find ("NAVY" ));
		case 45: return(mycolors.Find ("ORANGE" ));
		case 46: return(mycolors.Find ("ORANGE RED" ));
		case 47: return(mycolors.Find ("ORCHID" ));
		case 48: return(mycolors.Find ("PALE GREEN" ));
		case 49: return(mycolors.Find ("PINK" ));
		case 50: return(mycolors.Find ("PLUM" ));
		case 51: return(mycolors.Find ("PURPLE" ));
		case 52: return(mycolors.Find ("RED" ));
		case 53: return(mycolors.Find ("SALMON" ));
		case 54: return(mycolors.Find ("SEA GREEN" ));
		case 55: return(mycolors.Find ("SIENNA" ));
		case 56: return(mycolors.Find ("SKY BLUE" ));
		case 57: return(mycolors.Find ("SLATE BLUE" ));
		case 58: return(mycolors.Find ("SPRING GREEN" ));
		case 59: return(mycolors.Find ("STEEL BLUE" ));
		case 60: return(mycolors.Find ("TAN" ));
		case 61: return(mycolors.Find ("THISTLE" ));
		case 62: return(mycolors.Find ("TURQUOISE" ));
		case 63: return(mycolors.Find ("VIOLET" ));
		case 64: return(mycolors.Find ("VIOLET RED" ));
		case 65: return(mycolors.Find ("WHEAT" ));
		case 66: return(mycolors.Find ("YELLOW" ));
		case 67: return(mycolors.Find ("YELLOW GREEN" ));
		default : return(mycolors.Find ("BLACK" )); 
	}
}


/** 
*   CacheCellWx's are built by the application and placed into
*   the CacheTableWx. When the cell's data is needed, the
*   CacheCellWx is retrieved from the CacheTableWx and the
*   CacheCellWx's sets and gets are used. By convention, the
*   CacheCellWx's sets and gets are StoreCellXXX and
*   FetchCellXXX respectively.
		
		b/c this doubles as the default CacheCellWx constructor, make sure you initialize everything
		first using the init function
*/
CacheCellWx::CacheCellWx(BaseTechCell * techHandler,  LTXConfigAccess * configAccess, int cell_type)
: m_techHandler(techHandler), _configAccess(configAccess),
m_cell_type(cell_type),
m_style(WX_STY_PLAIN),
m_display_string(NULL),
m_cmd_string(NULL),
m_style_flags(0),
m_bg_color(-1), 
m_fg_color(-1), 
m_fg_font(-1), 
m_alignment(-1), 
m_justification(-1),
m_marker_corner(-1),
m_marker2_draw(-1),
m_marker3_draw(-1),
m_marker1_color(-1),
m_marker2_color(-1),
m_marker3_color(-1),
m_control_color(-1),
m_border_mark_color(-1),
m_top_shadow_color(-1),
m_bottom_shadow_color(-1), 
m_spare_1(0), m_spare_2(0), 
m_spare_3(0), m_spare_4(0),
m_spare_str1(NULL),
m_spare_str2(NULL),
m_is_complete(false), 
m_display_mode(WX_TEXT_MODE)
{ 
	memset(m_text_location, 0, sizeof(m_text_location));
}

bool CacheCellWx::IsTechnology(int tech) 
{ 
  return m_techHandler?m_techHandler->IsTechnology(tech):false;
}
SheetTechCell * CacheCellWx::GetSheetTechHandler() 
{
  return IsTechnology(WX_SHEET)?(SheetTechCell*)m_techHandler:NULL;
}
GridTechCell * CacheCellWx::GetGridTechHandler()
{
  return IsTechnology(WX_GRID)?(GridTechCell*)m_techHandler:NULL;
}


/// there are 3 phases of building a cell. 1. create a technology handler (passed in by the builder).
/// 2. parse the attributes and 3. apply the attributes to the technology handlre
void CacheCellWx::Create(AttributeArray *attrArray)
{
	parseAttributes(attrArray);	// 2. parse the common attributes
	applyAttributes();	// 3.apply the settings to the technology handler.

	m_is_complete = true;
}

void CacheCellWx::parseAttributes(AttributeArray *attrArray)
{
	int base_style = (int)WX_STY_PLAIN;
	if(attrArray)
	{
		const char * str_attr = NULL;
		if(attrArray->GetStringAttribute(ATTR_CMD_STRING, &str_attr))
		{
			m_cmd_string = SHStrDup(str_attr);
			str_attr = NULL;
		}
		if(attrArray->GetStringAttribute(ATTR_DISPLAY_STRING, &str_attr))
		{
			m_display_string = SHStrDup(str_attr);
			str_attr = NULL;
		}
		if(attrArray->GetIntAttribute(ATTR_BASE_STYLE, &base_style))
		{
			m_style = ( wxshStyles) base_style;
		}
		if(attrArray->GetIntAttribute(ATTR_STYLE_FLAGS, &m_style_flags))
		{
		}
		if(attrArray->GetColorAttribute(ATTR_BG_COLOR, &m_bg_color))
		{
		}
		if(attrArray->GetColorAttribute(ATTR_FG_COLOR, &m_fg_color))
		{
		}
		if(attrArray->GetIntAttribute(ATTR_DISPLAY_MODE, &m_display_mode))
		{
		}
		int * rect = NULL;
		if(attrArray->GetRectAttribute(ATTR_TEXT_LOCATION, &rect))
		{
			if(rect)
			{
				m_text_location[0] = rect[0];
				m_text_location[1] = rect[1];
				m_text_location[2] = rect[2];
				m_text_location[3] = rect[3];
			}
		}
		if(attrArray->GetIntAttribute(ATTR_ALIGNMENT, &m_alignment))
		{
		}
		if(attrArray->GetIntAttribute(ATTR_JUSTIFYCATION, &m_justification))
		{
		}
		if(attrArray->GetIntAttribute(ATTR_MARKER_CORNER, &m_marker_corner))
		{
		}
		if(attrArray->GetColorAttribute(ATTR_MARKER_1_COLOR, &m_marker1_color))
		{
		}
		if(attrArray->GetColorAttribute(ATTR_MARKER_2_COLOR, &m_marker2_color))
		{
		}
		if(attrArray->GetColorAttribute(ATTR_MARKER_3_COLOR, &m_marker3_color))
		{
		}
		if(attrArray->GetIntAttribute(ATTR_MARKER2_DRAW, &m_marker2_draw))
		{
		}
		if(attrArray->GetIntAttribute(ATTR_MARKER3_DRAW, &m_marker3_draw))
		{
		}
		if(attrArray->GetColorAttribute(ATTR_CONTROL_COLOR, &m_control_color))
		{
		}
		if(attrArray->GetColorAttribute(ATTR_BORDER_MARK_COLOR, &m_border_mark_color))
		{
		}
		if(attrArray->GetColorAttribute(ATTR_TOP_SHADOW_COLOR, &m_top_shadow_color))
		{
		}
		if(attrArray->GetColorAttribute(ATTR_BOTTOM_SHADOW_COLOR, &m_bottom_shadow_color))
		{
		}
		if(attrArray->GetIntAttribute(ATTR_SPARE_1, &m_spare_1))
		{
		}
		if(attrArray->GetIntAttribute(ATTR_SPARE_2, &m_spare_2))
		{   
		}
		if(attrArray->GetIntAttribute(ATTR_SPARE_3, &m_spare_3))
    {
    }
    if(attrArray->GetIntAttribute(ATTR_SPARE_4, &m_spare_4))
    {   
    }
   if(attrArray->GetStringAttribute(ATTR_SPARE_STRING_1, &str_attr))
   {
     m_spare_str1 = SHStrDup(str_attr);
     str_attr = NULL;
   }
   if(attrArray->GetStringAttribute(ATTR_SPARE_STRING_2, &str_attr))
   {
     m_spare_str2 = SHStrDup(str_attr);
     str_attr = NULL;
   }

	}
}

void CacheCellWx::applyAttributes()
{
	if(IsTechnology(WX_GRID))
	{
		applyToGridTech();
	}
	if(IsTechnology(WX_SHEET))
	{
		applyToSheetTech();
	}
}

LtxSheetRendererRefData * CacheCellWx::SheetRendererFactory()
{
  LtxSheetRendererRefData *renderer = NULL;

  // if the cell uses markers, we have to use a cell renderer to do this
  if( m_marker_corner!=-1 || m_marker1_color!=-1 || m_marker2_color!=-1
	  || m_marker3_color!=-1 || m_marker2_draw!=-1 || m_marker3_draw!=-1
	  || m_style_flags != -1 || m_display_mode != WX_TEXT_MODE)
  {
	  if (renderer == NULL){renderer = new LtxSheetRendererRefData(GetConfigAccess());}

	  if(m_marker1_color!=-1)	renderer->set_color (0,m_marker1_color);
	  if(m_marker2_color!=-1)	renderer->set_color (1,m_marker2_color);
	  if(m_marker3_color!=-1)	renderer->set_color (2,m_marker3_color);
	  if(m_border_mark_color!=-1)	renderer->set_color (3,m_border_mark_color);
	  if(m_style_flags)	renderer->set_draw (0, m_style_flags);
	  if(m_marker_corner!=-1)	renderer->set_draw(1, m_marker_corner);
	  if(m_marker2_draw!=-1) renderer->set_draw(2,m_marker2_draw);
	  if(m_marker3_draw!=-1) renderer->set_draw(3,m_marker3_draw);

	  renderer->set_draw(4,m_style);
  }
  return renderer;
}
LtxSheetBoolRendererRefData * CacheCellWx::SheetBoolRendererFactory()
{
  LtxSheetBoolRendererRefData *renderer = NULL;

  // if the cell uses markers, we have to use a cell renderer to do this
  if( m_marker_corner!=-1 || m_marker2_draw!=-1 || m_style_flags != -1)
  {
	  if (renderer == NULL){renderer = new LtxSheetBoolRendererRefData(GetConfigAccess());}

	  if(m_style_flags)	renderer->set_draw (0, m_style_flags);
	  if(m_marker_corner!=-1)	renderer->set_draw(1, m_marker_corner);
	  if(m_marker2_draw!=-1) renderer->set_draw(2,m_marker2_draw);
  }
  return renderer;
}
wxColour CacheCellWx::GetColor(int number)
{
  LTXConfigAccess * access = GetConfigAccess();
  if(access)
  {
    return access->GetColor(number);
  }
  return LTXConfigAccess::get_named_color(number);
}


void CacheCellWx::applyToSheetTech()
{
	SheetTechCell * sheetHandler = GetSheetTechHandler();
	if(sheetHandler)
	{
		wxSheetCellAttr * attr = sheetHandler->FetchCellAttrPointer();

		int va = wxSHEET_AttrAlignCenterVert, ha = wxSHEET_AttrAlignLeft;	//defaults
		if( m_justification != -1 || m_alignment != -1 ) // text stuff 
		{
			// ltx spreadsheet Text justification and alignment settings
			// enum shAlignType {WX_BOTTOM_ALIGN, WX_TOP_ALIGN, WX_CENTER_ALIGN};
			// enum shJustifyType {WX_LEFT_JUSTIFY, WX_RIGHT_JUSTIFY, WX_CENTER_JUSTIFY};
			// wxWidgets SetAlignment(int hAlign, int vAlign)
			// * hAlign should be: wxALIGN_LEFT, wxALIGN_CENTRE or wxALIGN_RIGHT
			// * vAlign should be: wxALIGN_TOP, wxALIGN_CENTRE or wxALIGN_BOTTOM 
			//
			// wxsheet void SetAlignment(int horzAlign, int vertAlign);

			//int va = wxSHEET_AttrAlignBottom, ha= wxSHEET_AttrAlignLeft;
			if( m_alignment == 0 ) va = wxSHEET_AttrAlignBottom;	//updown = bottom (not very text friendly)
			if( m_alignment == 1 ) va = wxSHEET_AttrAlignTop;	 //updown = top
			if( m_alignment == 2 ) va = wxSHEET_AttrAlignCenterVert;	//updown = center
			if( m_justification == 0 ) ha = wxSHEET_AttrAlignLeft; //across= left
			if( m_justification == 1 ) ha = wxSHEET_AttrAlignRight;	//across= right
			if( m_justification == 2 ) ha = wxSHEET_AttrAlignCenterHoriz;	//across= center
		}
		attr->SetAlignment ( ha, va );  

		//fprintf ( stderr,"wxSheetCell m_bg_color=%d\n", m_bg_color );
		if( m_bg_color != -1)
		{
			wxColour bg = GetColor(m_bg_color);
			if(bg.Ok())
			{
				attr->SetBackgroundColour (bg);
			}
		}

		//   fprintf ( stderr,"wxSheetCell m_fg_color=%d\n", m_fg_color );
		if( m_fg_color != -1)
		{
			wxColour fg = GetColor(m_fg_color);
			if( fg.Ok())
			{
				attr->SetForegroundColour (fg);
			}
		}

		// define our renderers and editors
		switch( m_style )	// shStyles, in wxland are associated with cell editors 
		{
			case WX_STY_SPIN_BOX : // spin box used the plain style renderer....??
			case WX_STY_PLAIN:
				{					  
				  // the plain style uses the default 
				  LtxSheetRendererRefData * renderer = SheetRendererFactory();
				  if (m_style_flags & WX_HAS_HYPERLINK)
				  {
					   attr->SetForegroundColour(GetColor (3)); //blue
					   //underline
                        wxFont fnt = attr->GetFont();
						fnt.SetUnderlined(true);
						attr->SetFont(fnt);

				  }
				  if(renderer) // install renderer if we had the need to create one
				  {
					  attr->SetRenderer( renderer );
				  }

				  if (m_style_flags & WX_READ_ONLY) 
				  {
					attr->SetReadOnly(true);
					// if the user hasn't already set the background color, then set it here
					if(m_bg_color == -1) attr->SetBackgroundColour (*wxLIGHT_GREY);
				  }
				 
				}
				break;
      case WX_STY_TOGGLE_BUTTON:
        attr->SetAlignment(wxALIGN_CENTRE_HORIZONTAL);
				attr->SetRenderer(new LtxSheetBoolRendererRefData());
				attr->SetEditor(new LtxSheetCellBoolEditorRefData());
				break;
			case WX_STY_COMBO_BOX:
        /// @todo need a renderer to draw the drop down
				/// Service for filling in the choice list is in UnisonSheet::OnEditorCreated
#if 0
        attr->SetRenderer(new LtxSheetChoiceRendererRefData());
				attr->SetEditor(new LtxSheetCellChoiceEditorRefData ());
#endif
				break;

			default :
				break;
		}  
	} 
}


void CacheCellWx::applyToGridTech()
{
	GridTechCell * gridHandler = GetGridTechHandler();
	if(gridHandler)
	{
		// create it and fill it in
		LtxGridRenderer *cellgraphics = NULL;
		wxGridCellAttr * gridattr = gridHandler->FetchCellAttrPointer();

		if( m_justification != -1 || m_alignment != -1 ) // text stuff 
		{
			// ltx spreadsheet Text justification and alignment settings
			// enum shAlignType {WX_BOTTOM_ALIGN, WX_TOP_ALIGN, WX_CENTER_ALIGN};
			// enum shJustifyType {WX_LEFT_JUSTIFY, WX_RIGHT_JUSTIFY, WX_CENTER_JUSTIFY};
			// wxWidgets SetAlignment(int hAlign, int vAlign)
			//  * hAlign should be: wxALIGN_LEFT, wxALIGN_CENTRE or wxALIGN_RIGHT
			//  * vAlign should be: wxALIGN_TOP, wxALIGN_CENTRE or wxALIGN_BOTTOM 

			int va = 1, ha= 0;
			if( m_alignment == 0 ) va = 0;
			if( m_alignment == 1 ) va = 2;
			if( m_alignment == 2 ) va = 1;
			if( m_justification == 0 ) ha = 0;
			if( m_justification == 1 ) ha = 2;
			if( m_justification == 2 ) ha = 1;

			gridattr->SetAlignment ( ha, va );
		}

		if(m_bg_color != -1)
		{
			wxColour bg = GetColor(m_bg_color);
			if(bg.Ok() )
			{
				gridattr->SetBackgroundColour (bg);
			}
		}

		if(m_fg_color != -1)
		{
			wxColour fg = GetColor(m_fg_color);
			if( fg.Ok() )
			{
				gridattr->SetTextColour (fg);
			}
		}


		// define our renderers and editors
		switch( m_style )	// shStyles, in wxland are associated with cell editors 
		{
		  case WX_STY_SPIN_BOX :
		  case WX_STY_PLAIN:
			  {
				// if the cell uses markers, we have to use a cell renderer to do this
				if( m_marker_corner!=-1 || m_marker1_color!=-1 || m_marker2_color!=-1
						|| m_marker3_color!=-1 || m_marker2_draw!=-1 || m_marker3_draw!=-1
						|| m_style_flags != -1 ) // pass along the shstyle 
				{
					cellgraphics = new LtxGridRenderer(GetConfigAccess());
  
					if(m_marker1_color!=-1)	cellgraphics->set_color (0,m_marker1_color);
					if(m_marker2_color!=-1)	cellgraphics->set_color (1,m_marker2_color);
					if(m_marker3_color!=-1)	cellgraphics->set_color (2,m_marker3_color);
					if(m_border_mark_color!=-1)	cellgraphics->set_color (3,m_border_mark_color);
					if(m_style_flags)	cellgraphics->set_draw (0, m_style_flags);
					if(m_marker_corner!=-1)	cellgraphics->set_draw(1, m_marker_corner);
					if(m_marker2_draw!=-1) cellgraphics->set_draw(2,m_marker2_draw);
					if(m_marker3_draw!=-1) cellgraphics->set_draw(3,m_marker3_draw);
  
					cellgraphics->set_draw(4,m_style);    
				}
  
				if(m_style_flags & WX_READ_ONLY)
				{
				  gridattr->SetReadOnly();
				  // if the user hasn't already set the background color, then set it here
				  if(m_bg_color == -1){gridattr->SetBackgroundColour (*wxLIGHT_GREY);}
				}
  
				if(cellgraphics) // install renderer if we had the need to create one
				{
					gridattr->SetRenderer( cellgraphics );
				}
  
			  }
				break;
			case WX_STY_TOGGLE_BUTTON:
				gridattr->SetRenderer( new wxGridCellBoolRenderer);
				gridattr->SetEditor(new wxGridCellBoolEditor);
				break;
			case WX_STY_COMBO_BOX:
				/// @bug there needs to be a service that provides the combobox list of data
				gridattr->SetEditor(new wxGridCellChoiceEditor(WXSIZEOF(comboz), comboz));
				gridattr->SetRenderer( new wxGridCellChoiceRenderer ); // from nomadsync
				break;

		}  
	}
}

void BaseTechCell::DebugDump()
{
	fprintf ( stderr, "BaseTechCell 0x%tX m_technology=%d \n", (uintptr_t)this, m_technology );
}


void GridTechCell::DebugDump()
{
	BaseTechCell::DebugDump();
	fprintf ( stderr, "GridTechCell %p m_gridattr=0x%tX \n", this, (uintptr_t)m_gridattr );
	if(m_gridattr)
	{
		fprintf ( stderr, "\tHasTextColour() = %s\n", m_gridattr->HasTextColour()?"Yes":"No");
		fprintf ( stderr, "\tHasBackgroundColour() = %s\n", m_gridattr->HasBackgroundColour()?"Yes":"No");
		fprintf ( stderr, "\tHasFont() = %s\n", m_gridattr->HasFont()?"Yes":"No");
		fprintf ( stderr, "\tHasAlignment() = %s\n", m_gridattr->HasAlignment()?"Yes":"No");
		fprintf ( stderr, "\tHasRenderer() = %s\n", m_gridattr->HasRenderer()?"Yes":"No");
		fprintf ( stderr, "\tHasEditor() = %s\n", m_gridattr->HasEditor()?"Yes":"No");
		fprintf ( stderr, "\tHasReadWriteMode() = %s\n", m_gridattr->HasReadWriteMode()?"Yes":"No");
		fprintf ( stderr, "\tHasOverflowMode()  = %s\n", m_gridattr->HasOverflowMode()?"Yes":"No");
		fprintf ( stderr, "\tHasSize() = %s\n", m_gridattr->HasSize()?"Yes":"No");
	}
}

void  GridTechCell::Zap()
{
	if(m_gridattr)
	{
		m_gridattr->DecRef();	// if ref count == 0, then it is deleted, but there is no way to ask.
		m_gridattr = NULL;
	}
}

wxGridCellAttr *GridTechCell::FetchCellAttr()
{
	if( m_gridattr)							 // **** WARNING *****
		return(m_gridattr->Clone()); // return a clone because the internals that
	return(NULL);									 // use this do a decrement of the ref count???
}																// and then its core time.



LtxGridRenderer::LtxGridRenderer(LTXConfigAccess * configAccess)
: wxGridCellStringRenderer(), _configAccess(configAccess),
color1(), 
color2(), 
color3(), 
bordercolor(),
styleflags(0),
draw1(-1), 
draw2(-1),
draw3(-1),
shstyle(WX_STY_PLAIN)
{
}

/// convert indexes into wxColours
void LtxGridRenderer::set_color ( int num, int colorn )
{
	switch(num)
	{
		case 0: color1 = _configAccess?_configAccess->GetColor(colorn):LTXConfigAccess::get_named_color(colorn); // marker1
		case 1: color2 = _configAccess?_configAccess->GetColor(colorn):LTXConfigAccess::get_named_color(colorn); // marker2
		case 2: color3 = _configAccess?_configAccess->GetColor(colorn):LTXConfigAccess::get_named_color(colorn); // marker3
		case 3: bordercolor = _configAccess?_configAccess->GetColor(colorn):LTXConfigAccess::get_named_color(colorn);	// border
	}
}

void LtxGridRenderer::set_draw ( int num, int drawn )
{
	switch(num)
	{
		case 0: styleflags = drawn;	// style flags simulator
		case 1: draw1 = drawn; // marker1
		case 2: draw2 = drawn; // marker2
		case 3: draw3 = drawn; // marker3
		case 4: shstyle = drawn; // shstyle 
	}
}

#define TRIANGLE_SIZE 7
// do something that the default renderer doesn't here just to show that it is
// possible to alter the appearance of the cell beyond what the attributes
// allow
void LtxGridRenderer::Draw( wxGrid& grid,
							wxGridCellAttr& attr,
							wxDC& dc,
							const wxRect& rect,
							int row,
							int col,
							bool isSelected)
{
	///@bug this doesnt appear to be responding to attr justification or alignment :(
	wxRect m_rect = rect;
#if 0
	if( shstyle == WX_CUSTOM_PLUS 
			|| shstyle == WX_CUSTOM_MINUS
			|| shstyle == WX_CUSTOM_BRKOFF
			|| shstyle == WX_CUSTOM_BRKON
			|| shstyle == WX_CUSTOM_BRKNONE
		)
	{
		// change the text rectangle to shrink and move it over 20 pixels
		// to make room for teh bitmaps for these custom sheet styles
		// this should really be handled by the text ofsset fields...
		int xpos = m_rect.GetX();
		int xwid = m_rect.GetWidth();
		m_rect.SetX ( xpos+20 );
		m_rect.SetWidth ( xwid-20 );
	}
#endif
	wxGridCellStringRenderer::Draw( grid, attr, dc, m_rect, row, col, isSelected);

	/** @bug there is something VERY WRONG with the styleflags too, it should not
			be initialized to -1 since it is a bitfield, and that turns on most bits */
	if( styleflags & WX_BORDER_MARK )
	{
		if(bordercolor.Ok())	// check if its ok, otherwise gtk barks at you!
		{
			dc.SetPen(bordercolor);
			dc.SetBrush(*wxTRANSPARENT_BRUSH);
			dc.DrawRectangle( rect.x+1, rect.y+1, rect.width-2, rect.height-2);
		}
	}

	if( styleflags & WX_MARKER_1 )
	{
		if(color1.Ok())
		{
			wxPoint tri_me[3];
			dc.SetBrush(color1);
			if( draw1 & WX_MK1_TOPLEFT )	// draw1 == style.marker1_corners
			{
				tri_me[0].x = 0;
				tri_me[0].y = 0;
				tri_me[1].x = TRIANGLE_SIZE;
				tri_me[1].y = 0;
				tri_me[2].x = 0;
				tri_me[2].y = TRIANGLE_SIZE;
				dc.DrawPolygon(3, tri_me, rect.x, rect.y);
			}
			if( draw1 & WX_MK1_TOPRIGHT )
			{
				tri_me[0].x = -TRIANGLE_SIZE;
				tri_me[0].y = 0;
				tri_me[1].x = 0;
				tri_me[1].y = 0;
				tri_me[2].x = 0;
				tri_me[2].y = TRIANGLE_SIZE;
				dc.DrawPolygon(3, tri_me, rect.x+rect.width, rect.y );
			}
			if( draw1 & WX_MK1_BOTRIGHT )
			{
				tri_me[0].x = 0;
				tri_me[0].y = -TRIANGLE_SIZE;
				tri_me[1].x = 0;
				tri_me[1].y = 0;
				tri_me[2].x = -TRIANGLE_SIZE;
				tri_me[2].y = 0;
				dc.DrawPolygon(3, tri_me, rect.x+rect.width, rect.y+rect.height);
			}
			if( draw1 & WX_MK1_BOTLEFT )
			{
				tri_me[0].x = 0;
				tri_me[0].y = -TRIANGLE_SIZE;
				tri_me[1].x = TRIANGLE_SIZE;
				tri_me[1].y = 0;
				tri_me[2].x = 0;
				tri_me[2].y = 0;
				dc.DrawPolygon(3, tri_me, rect.x, rect.y+rect.height );
			}
		}
	}
	if( styleflags & WX_MARKER_2 )
	{
		if(color2.Ok())
		{
			dc.SetPen(color2);
			dc.SetBrush(*wxTRANSPARENT_BRUSH);
			//switch( draw2 )	// draw2 = style.marker2_display
			//{	//rect.x+1, rect.y+1, rect.width-2, rect.height-2
      // 
      // this has been changed to listen to the bit or'ing
			if(draw2 & WX_MK2_UNDERLINE)
			{
        	dc.DrawLine( rect.x+2, rect.y+rect.height-3, rect.x+rect.width-3, rect.y+rect.height-3);
      }

      /// wx_mk2_box is the bit or of the 
			if(draw2 & WX_MK2_BOX)
      {
					dc.DrawRectangle( rect.x+2, rect.y+2, rect.width-3, rect.height-3);
			}
      else 
      {
        if(draw2 & WX_MK2_LCHBAR)
        {
          dc.DrawLine( rect.x+2, rect.y+2, rect.x+2, rect.y+rect.height-3);
        }
        if(draw2 & WX_MK2_RCHBAR)
        {
            dc.DrawLine( rect.x+rect.width-3, rect.y+2, rect.x+rect.width-3, rect.y+rect.height-3);
        }
        if(draw2 & WX_MK2_HBRACE)
        {
          dc.DrawLine( rect.x+2, rect.y+2, rect.x+2, rect.y+rect.height-3);
          dc.DrawLine( rect.x+rect.width-3, rect.y+2, rect.x+rect.width-3, rect.y+rect.height-3);
          dc.DrawLine( rect.x+2, rect.y+2, rect.x+9, rect.y+2);
          dc.DrawLine( rect.x+2, rect.y+rect.height-3, rect.x+9, rect.y+rect.height-3);
          dc.DrawLine( rect.x+rect.width-3, rect.y+2, rect.x+rect.width-12, rect.y+2);
          dc.DrawLine( rect.x+rect.width-3, rect.y+rect.height-3, rect.x+rect.width-12, rect.y+rect.height-3);
        }
        if(draw2 & WX_MK2_VBRACE)
        {
          dc.DrawLine( rect.x+2, rect.y+2, rect.x+2, rect.y+7);
          dc.DrawLine( rect.x+2, rect.y+2, rect.x+rect.width-3, rect.y+2);
          dc.DrawLine( rect.x+rect.width-3, rect.y+2, rect.x+rect.width-3, rect.y+7);
          dc.DrawLine( rect.x+2, rect.y+rect.height-3, rect.x+2, rect.y+rect.height-10);
          dc.DrawLine( rect.x+2, rect.y+rect.height-3, rect.x+rect.width-3, rect.y+rect.height-3);
          dc.DrawLine( rect.x+rect.width-3, rect.y+rect.height-3, rect.x+rect.width-3, rect.y+rect.height-10);
        }
      }
		}
	}
#if 0
	if( shstyle == WX_CUSTOM_PLUS 
			|| shstyle == WX_CUSTOM_MINUS
			|| shstyle == WX_CUSTOM_BRKOFF
			|| shstyle == WX_CUSTOM_BRKON
			|| shstyle == WX_CUSTOM_BRKNONE
		)
	{
		// draw the static bitmaps...
		wxBitmap m_bitmap = wxNullBitmap;
		switch( shstyle )
		{
			case WX_CUSTOM_PLUS : m_bitmap = wxBitmap( sheet_tree_close ); break;
			case WX_CUSTOM_MINUS : m_bitmap = wxBitmap( sheet_tree_open ); break;
			case WX_CUSTOM_BRKOFF : m_bitmap = wxBitmap( sheet_brk_unset ); break;
			case WX_CUSTOM_BRKON : m_bitmap = wxBitmap( sheet_brk_set ); break;
			case WX_CUSTOM_BRKNONE : m_bitmap = wxBitmap( sheet_brk_pend ); break;
		//	case WX_CUSTOM_EXPR : m_bitmap = wxBitmap( sheet_expr ); break;
		//	case WX_CUSTOM_OBJECT : m_bitmap = wxBitmap( sheet_object ); break;
			default : break;
		}
		dc.DrawBitmap ( m_bitmap, rect.x+2, rect.y+4, true );
	}
#endif
}

SheetTechCell::SheetTechCell() : BaseTechCell(WX_SHEET), m_sheetattr(true)
{
	m_sheetattr.Create();
	m_sheetattr.SetKind(wxSHEET_AttrDefault);
}


SheetTechCell::~SheetTechCell()
{
	Zap();
}

wxSheetCellAttr SheetTechCell::FetchCellAttr() 
{ 
	return(m_sheetattr);
}

void SheetTechCell::Zap()
{
	if(m_sheetattr.Ok())
	{
    // due to the way that SetRenderer works, we end up with 2 reference counts. The Renderer ref data won't be
    // destroyed until ALL references are deleted. So, I get the renderer and unref it if it is 2. 
    wxSheetCellRenderer ren = m_sheetattr.GetRenderer(NULL, wxSheetCoords(-1, -1));
    wxObjectRefData* refdata = ren.GetRefData();
    if(refdata)
    {
      if(refdata->GetRefCount()== 2)
      {
       ren.UnRef();
      }
    }
    // SetRenderer will finish off the unref'ing process and the Renderer will then be deleted 
    m_sheetattr.SetRenderer(NULL);
		m_sheetattr.Destroy();
	}
}

void SheetTechCell::DebugDump()
{
	BaseTechCell::DebugDump();

	fprintf ( stderr, "attr=%p\n", &m_sheetattr );
	fprintf ( stderr, " Ok() = %d\n", m_sheetattr.Ok() );
	fprintf ( stderr, " HasForegroundColour() = %d,", m_sheetattr.HasForegroundColour() );
	fprintf ( stderr, " HasBackgroundColour() = %d,", m_sheetattr.HasBackgroundColour() );
	fprintf ( stderr, " HasFont() = %d,", m_sheetattr.HasFont()  );
	fprintf ( stderr, " HasAlignment() = %d\n", m_sheetattr.HasAlignment()  );
	fprintf ( stderr, " HasOrientation() = %d,", m_sheetattr.HasOrientation()  );
	fprintf ( stderr, " HasLevel() = %d,", m_sheetattr.HasLevel()  );
	fprintf ( stderr, " HasOverflowMode() = %d,", m_sheetattr.HasOverflowMode()  );
	fprintf ( stderr, " HasOverflowMarkerMode() = %d\n", m_sheetattr.HasOverflowMarkerMode()  );
	fprintf ( stderr, " HasShowEditorMode() = %d,", m_sheetattr.HasShowEditorMode()  );
	fprintf ( stderr, " HasReadWriteMode() = %d,", m_sheetattr.HasReadWriteMode()  );
	fprintf ( stderr, " HasRenderer() = %d,", m_sheetattr.HasRenderer()  );
	fprintf ( stderr, " HasEditor() = %d,", m_sheetattr. HasEditor()  );
	fprintf ( stderr, " HasDefaultAttr() = %d,", m_sheetattr.HasDefaultAttr()  );
	fprintf ( stderr, " IsComplete() = %d\n", m_sheetattr.IsComplete()  );

	fprintf ( stderr, " GetAlignment() = %d,", m_sheetattr. GetAlignment()  );
	fprintf ( stderr, " GetOrientation()= %d,", (int)m_sheetattr.GetOrientation() );
	fprintf ( stderr, " GetLevel() = %d,",(int) m_sheetattr.GetLevel() );
	fprintf ( stderr, " GetOverflow()= %d\n", m_sheetattr.GetOverflow() );
	fprintf ( stderr, " GetOverflowMarker() = %d,", m_sheetattr.GetOverflowMarker() );
	fprintf ( stderr, " GetShowEditor()= %d,", m_sheetattr.GetShowEditor() );
	fprintf ( stderr, " GetReadOnly()= %d,", m_sheetattr.GetReadOnly() );
	fprintf ( stderr, " GetKind() = %d\n\n", (int)m_sheetattr.GetKind() );
}

#if 0

IMPLEMENT_DYNAMIC_CLASS( LtxSheetChoiceRendererRefData, LtxSheetRendererRefData )

LtxSheetChoiceRendererRefData::LtxSheetChoiceRendererRefData(LTXConfigAccess * configAccess)
: LtxSheetRendererRefData(configAccess),CHOICE_BUTTON_WIDTH(23)
{
  
}


wxSize LtxSheetChoiceRendererRefData::GetBestSize(wxSheet& sheet,
                                                     const wxSheetCellAttr& attr,
                                                     wxDC& dc,
                                                     const wxSheetCoords& coords)
{
    return (attr.GetOrientation() == wxHORIZONTAL) ? 
      DoGetBestSize(sheet, attr, dc, GetString(sheet, coords)) + wxSize(CHOICE_BUTTON_WIDTH,0)
      : DoGetBestSize(sheet, attr, dc, GetString(sheet, coords));
}

// do something that the default renderer doesn't here just to show that it is
// possible to alter the appearance of the cell beyond what the attributes
// allow
void LtxSheetChoiceRendererRefData::Draw(wxSheet& sheet, 
							const wxSheetCellAttr& attr,
							wxDC& dc, 
							const wxRect& rectCell, 
							const wxSheetCoords& coords, 
							bool isSelected)
{
  // first calculate button size
	// don't draw outside the cell
	if (rectCell.height < 2) return;	
	wxRect rectButton;
	rectButton.x = rectCell.x + rectCell.width - CHOICE_BUTTON_WIDTH;
	rectButton.y = rectCell.y + 1;
  
	rectButton.width = CHOICE_BUTTON_WIDTH;
	rectButton.height = rectCell.height-2;

//	int hAlign, vAlign;
//	attr.GetAlignment(&hAlign, &vAlign);
	// leave room for button
	wxRect rect = rectCell;
	rect.SetWidth(rectCell.GetWidth() - rectButton.GetWidth()-2);
	rect.Inflate(-1);

	///@bug this doesnt appear to be responding to attr justification or alignment :(
	/// and in the wxSheet there appears to be an offset from the editor :((
	wxSheetCellStringRendererRefData::Draw(sheet, attr, dc, rect, coords, isSelected);


	// don't bother drawing if the cell is too small
	if (rectButton.height < 4 || rectButton.width < 4) return;
	// draw 3-d button

  // draws the main square
	wxColour colourBackGround = wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE);
	dc.SetBrush(wxBrush(colourBackGround, wxSOLID));
	dc.SetPen(wxPen(colourBackGround, 1, wxSOLID));
	dc.DrawRectangle(rectButton);


  // draws the dark outter rectangle -- was wxSYS_COLOUR_BTNTEXT
  dc.SetPen(wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNSHADOW), 1, wxSOLID));
	dc.DrawLine(rectButton.GetLeft(), rectButton.GetBottom()+1, 
		rectButton.GetRight(), rectButton.GetBottom()+1);
	dc.DrawLine(rectButton.GetRight(), rectButton.GetBottom()+1, 
		rectButton.GetRight(), rectButton.GetTop()-1);
  dc.DrawLine(rectButton.GetLeft(), rectButton.GetBottom()+1, 
     rectButton.GetLeft(), rectButton.GetTop()-1);
  dc.DrawLine(rectButton.GetLeft(), rectButton.GetTop()-1, 
      rectButton.GetRight()+1, rectButton.GetTop()-1);

  // draws the middle gray bottom/right wxSYS_COLOUR_BTNSHADOW
	dc.SetPen(wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_GRADIENTINACTIVECAPTION), 
		1, wxSOLID));
	dc.DrawLine(rectButton.GetLeft()+2, rectButton.GetBottom(), 
		rectButton.GetRight()-1, rectButton.GetBottom());
	dc.DrawLine(rectButton.GetRight()-1, rectButton.GetBottom(), 
		rectButton.GetRight()-1, rectButton.GetTop()-1);


  // draws the whitish top/left
	dc.SetPen(wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNHIGHLIGHT), 
		1, wxSOLID));
	dc.DrawLine(rectButton.GetRight()-1, rectButton.GetTop(), 
		rectButton.GetLeft()+1, rectButton.GetTop());
	dc.DrawLine(rectButton.GetLeft()+1, rectButton.GetTop(), 
		rectButton.GetLeft()+1, rectButton.GetBottom()+1);


	// Draw little triangle
	int nTriWidth = 7;
	int nTriHeight = 4;
	wxPoint point[3];
	point[0] = wxPoint(rectButton.GetLeft() + (rectButton.GetWidth()-nTriWidth)/2, 
		rectButton.GetTop()+(rectButton.GetHeight()-nTriHeight)/2);
	point[1] = wxPoint(point[0].x+nTriWidth-1, point[0].y);
	point[2] = wxPoint(point[0].x+3, point[0].y+nTriHeight-1);
	dc.SetBrush(wxBrush(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNTEXT), wxSOLID));
	dc.SetPen(wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNTEXT), 1, wxSOLID));
	dc.DrawPolygon(3, point);

  dc.DrawLine(point[1].x, point[1].y, point[1].x, point[1].y-3);
  dc.DrawLine(point[1].x-1, point[1].y-1, point[1].x+2, point[1].y-1);

  dc.DrawLine(point[0].x, point[1].y, point[0].x, point[0].y-3);
   dc.DrawLine(point[0].x-1, point[1].y-1, point[0].x+2, point[0].y-1);
}

void LtxSheetCellChoiceEditorRefData::StartingClick(wxMouseEvent& event)
{
  wxWindow* editor = GetControl();
  if(editor && editor->IsKindOf(CLASSINFO(LTXCellComboControl)))
  {
    LTXCellComboControl * cbox = (LTXCellComboControl*)editor;
    cbox->ShowPopup();

    event.Skip();
  }
}


BEGIN_EVENT_TABLE(LTXSheetComboCtrl, wxListView)
  EVT_MOTION(LTXSheetComboCtrl::OnMouseMove)
  EVT_LEFT_UP(LTXSheetComboCtrl::OnMouseClick)
END_EVENT_TABLE()

IMPLEMENT_DYNAMIC_CLASS(LTXCellComboControl, wxGenericComboCtrl)

BEGIN_EVENT_TABLE(LTXCellComboControl, wxGenericComboCtrl)
   // EVT_MOUSE_EVENTS(LTXCellComboControl::OnMouseClick)
END_EVENT_TABLE()

LTXCellComboControl::LTXCellComboControl(wxWindow *parent, wxWindowID id,
                       const wxString& value,const wxPoint& pos,
                       const wxSize& size,const wxArrayString& choices,
                       long style, const wxValidator& validator,const wxString& name)
: wxGenericComboCtrl(parent, id, value, pos, wxDefaultSize, style)
{
  // Make sure we use popup that allows focusing the listview.
  UseAltPopupWindow(false);

  SetPopupMinWidth(size.GetWidth());

  LTXSheetComboCtrl * comboPopup = new LTXSheetComboCtrl();
  SetPopupControl(comboPopup);

  comboPopup->InsertColumn ( 0, "Popup List" );
  comboPopup->SetColumnWidth(0, size.GetWidth());

}

void LTXCellComboControl::SetChoices(const wxArrayString& choices)
{
  LTXSheetComboCtrl * comboPopup = (LTXSheetComboCtrl*)GetPopupControl();
  const size_t num_choices = choices.GetCount();
  for ( size_t n = 0; n < num_choices; n++ )
  {
    if (!choices[n].IsEmpty()) 
    {
      comboPopup->AddSelection(choices[n]);
    }
  }
}


void LTXCellComboControl::OnMouseClick(wxMouseEvent& event)
{
  wxPoint mousePos = event.GetPosition();
  wxPoint pos = GetPosition();


  wxRect rect = GetRect();
  fprintf(stderr, "LTXCellComboControl::OnMouseClick mousePos( %d, %d) vs controlPos (%d, %d) rect(%d, %d, w=%d, h=%d)\n",
          mousePos.x, mousePos.y, pos.x, pos.y, rect.x, rect.y, rect.GetWidth(), rect.GetHeight());

  if(event.LeftDown() && mousePos.x >= rect.x + rect.width - 16)
  {

    PerformAction(wxACTION_COMBOBOX_POPUP,0, wxString(""));
#if 0
    Move(pos.x, pos.y, wxSIZE_FORCE);

    wxSizeEvent ignoreEvent;
    OnSize((wxSizeEvent&)ignoreEvent);
    Refresh();
    Update();

    GtkComboBox* combobox = GTK_COMBO_BOX( m_widget );
    gtk_combo_box_set_active (combobox,0);
    gtk_combo_box_popup(combobox);

#endif

    event.Skip();
  }
}

void LtxSheetCellChoiceEditorRefData::CreateEditor(wxWindow* parent, wxWindowID id,
                              wxEvtHandler* evtHandler, wxSheet* sheet)
{

#if wxCHECK_VERSION(2,5,0)

    wxWindow *win = sheet->GetWindowForCoords(sheet->GetEditControlCoords());

    wxSheetCellAttr attr(sheet->GetAttr(sheet->GetEditControlCoords()));

    // the rectangle bounding the cell
    wxRect rect( sheet->CellToRect(sheet->GetEditControlCoords(), true) );
    wxSize bestSize = sheet->GetEditControl().GetBestSize(*sheet, attr, sheet->GetEditControlCoords());

    // resize editor to overflow into righthand cells if wider than cell
    int clientWidth = win->GetClientSize().GetWidth();
    if (attr.GetOverflow() && (sheet->GetEditControlCoords().m_col < sheet->GetNumberCols()))
    {
        if (bestSize.x > rect.width)
        {
            wxSheetCoords cellSize(sheet->GetCellSpan(sheet->GetEditControlCoords()));
            wxSheetCoords c(sheet->GetEditControlCoords());
            wxSheetCoords oneCell(1,1);
            const int numCols = sheet->GetNumberCols();
            for (c.m_col = c.m_col + cellSize.m_col; c.m_col < numCols; c.m_col++)
            {
                cellSize = sheet->GetCellSpan(c);
               // looks weird going over a spanned cell
                if ((rect.width < bestSize.x) && (rect.GetRight() < clientWidth) && (cellSize == oneCell))
                    rect.width += sheet->GetColWidth(c.m_col);
                else
                    break;
            }
        }
    }

    // clip width to window size
    rect.width = wxMin(rect.width, clientWidth - rect.x);
//    rect.y -= 13;

    LTXCellComboControl * ltxcombo =  new LTXCellComboControl(parent, id, wxEmptyString,
                                       wxPoint(rect.x, rect.y), wxSize(rect.width, -1),
                                       m_choices,
                                      0/* m_allowOthers ? 0 : wxCB_READONLY*/);
    SetControl( ltxcombo );

    wxString startingValue = sheet->GetCellValue(sheet->GetEditControlCoords());
    ltxcombo->SetValue(startingValue);

    rect = GetControl()->GetRect();
    wxPoint pos = GetControl()->GetPosition();

    fprintf(stderr, "2 LtxSheetCellChoiceEditorRefData::CreatEditor rect(%d, %d, w=%d, h=%d)\n",
             rect.x, rect.y, rect.GetWidth(), rect.GetHeight());

    sheet->GetSheetRefData()->m_cellEditor.SetSize( rect, attr );
    rect = GetControl()->GetRect();
     fprintf(stderr, "3 LtxSheetCellChoiceEditorRefData::CreatEditor rect(%d, %d, w=%d, h=%d)\n",
              rect.x, rect.y, rect.GetWidth(), rect.GetHeight());

    GetControl()->Refresh();
    GetControl()->Update();
    rect = GetControl()->GetRect();
      fprintf(stderr, "4 LtxSheetCellChoiceEditorRefData::CreatEditor rect(%d, %d, w=%d, h=%d)\n",
               rect.x, rect.y, rect.GetWidth(), rect.GetHeight());

#else
    const size_t count = m_choices.GetCount();
    wxString *choices = new wxString[count];
    for ( size_t n = 0; n < count; n++ )
        choices[n] = m_choices[n];

    SetControl( new LTXCellComboControl(parent, id, wxEmptyString,
                               wxDefaultPosition, wxDefaultSize,
                               count, choices,
                               m_allowOthers ? 0 : wxCB_READONLY) );

    delete []choices;
#endif // wxCHECK_VERSION(2,5,0)
    wxSheetCellEditorRefData::CreateEditor(parent, id, evtHandler, sheet);


}

void LtxSheetCellChoiceEditorRefData::BeginEdit(const wxSheetCoords& coords, wxSheet* sheet)
{
  wxCHECK_RET(GetControl(), wxT("The wxSheetCellEditor must be Created first!"));

  wxString m_startValue = sheet->GetCellValue(coords);

  LTXSheetComboCtrl * popupCtrl = (LTXSheetComboCtrl*)GetComboControl()->GetPopupControl();

  if (m_allowOthers)
    popupCtrl->SetItemText(popupCtrl->GetItemCount(), m_startValue);
  else
  {
      // find the right position, or default to the first if not found
      int pos = popupCtrl->FindString(m_startValue);
      
      if (pos == wxNOT_FOUND)
          pos = 0;
      if ((int)popupCtrl->GetItemCount() > pos)
          popupCtrl->Select(pos);
  }
  popupCtrl->SetFocus();
}
bool LtxSheetCellChoiceEditorRefData::EndEdit(const wxSheetCoords& coords, wxSheet* sheet)
{
  wxCHECK_MSG(GetControl(), false, wxT("The wxSheetCellEditor must be Created first!"));
  LTXSheetComboCtrl * popupCtrl = (LTXSheetComboCtrl*)GetComboControl()->GetPopupControl();
  wxString value = popupCtrl->GetStringValue();
  if (value == m_startValue)
      return false;

  if (sheet->SendEvent(wxEVT_SHEET_CELL_VALUE_CHANGING, coords, NULL, value) == wxSheet::EVT_VETOED)
      return false;

  sheet->GetTable()->SetValue(coords, value);
  return true;
}

void LtxSheetCellChoiceEditorRefData::SetSize(const wxRect& r, const wxSheetCellAttr &attr)
{
    wxCHECK_RET(GetControl(), wxT("The wxSheetCellEditor must be Created first!"));
    bool resize = false;
    wxSize size = GetControl()->GetSize();
    wxCoord minSize = wxMin(r.width, r.height);

  //  fprintf(stderr, "LtxSheetCellChoiceEditorRefData::SetSize(%d, %d) \n", r.width, r.height);
    wxSheetCellEditorRefData::SetSize(r, attr);
  //  fprintf(stderr, "LtxSheetCellChoiceEditorRefData::SetSize moving to(%d, %d) \n", r.x, r.y);
    GetControl()->Move(r.x, r.y);
}
#endif 


////////////////////////////////////////////////////////////////////////////////////
// 
//        L T X  S H E E T   B O O L   R E N D E R E R   R E F  D A T A
// 
// 
// 130330 02-16-2011 MEM
////////////////////////////////////////////////////////////////////////////////////
IMPLEMENT_DYNAMIC_CLASS( LtxSheetBoolRendererRefData, wxSheetCellBoolRendererRefData )

LtxSheetBoolRendererRefData::LtxSheetBoolRendererRefData(LTXConfigAccess *configAccess )
: wxSheetCellBoolRendererRefData(),_configAccess(configAccess), styleflags(0), draw1(-1), 
draw2(-1)
{
  // make sure the global toggles are initialized
  if(g_toggles.GetImageCount() == 0)
  {
    g_toggles.Add(wxBitmap(checked));
    g_toggles.Add(wxBitmap(unchecked));
  }
}

void LtxSheetBoolRendererRefData::set_draw ( int num, int drawn )
{
	switch(num)
	{
		case 0: styleflags = drawn;	// style flags simulator
		case 1: draw1 = drawn; // marker1
		case 2: draw2 = drawn; // marker2
	}
}

int LtxSheetBoolRendererRefData::get_draw ( int num )
{
	switch(num)
	{
		case 0: return(styleflags);	// style flags simulator
		case 1: return(draw1); // marker1
		case 2: return(draw2); // marker2
                default: return(styleflags);	// style flags simulator
	}
  return styleflags;
}
wxSize LtxSheetBoolRendererRefData::GetBestSize(wxSheet& sheet,const wxSheetCellAttr& attr,
                                                wxDC& dc,const wxSheetCoords& coords)
{
  return(GetBestSize());
}

bool LtxSheetBoolRendererRefData::Copy(const LtxSheetBoolRendererRefData& other)
{  
  styleflags = other.styleflags;
  draw1 = other.draw1 ;
  draw2 = other.draw2;
  return(wxSheetCellBoolRendererRefData::Copy(other)); 
}

bool LtxSheetBoolRendererRefData::HitTest(const wxSheetCellAttr& attr, wxRect& cellRect, int x, int y)
{
  wxSize rendereerSpace = GetBestSize();
  wxRect adjustedRect = GetAdjustedRect(attr, cellRect, rendereerSpace);
  return(adjustedRect.Contains(x, y));
}

wxRect LtxSheetBoolRendererRefData::GetAdjustedRect(const wxSheetCellAttr& attr, 
                                                    const wxRect& rect, wxSize& size)
{
  int align = attr.Ok() ? attr.GetAlignment() : wxALIGN_CENTRE;

  int x = 0, y = 0;
  if((align & wxALIGN_RIGHT) != 0)
  {
    x = rect.x + rect.width - size.x - 2;
    y = rect.y + rect.height/2 - size.y/2;
  }
  else if((align & wxALIGN_CENTRE_HORIZONTAL) != 0)
  {
    x = rect.x + rect.width/2 - size.x/2;
    y = rect.y + rect.height/2 - size.y/2;

  }
  else
  { // wxALIGN_LEFT
    x = rect.x + 2;
#ifdef __WXMSW__
    x += 2;
#endif //__WXMSW__
    y = rect.y + rect.height/2 - size.y/2;
  }

  wxRect returnRect(x,y, size.GetWidth(), size.GetHeight());
  return(returnRect);
}

void  LtxSheetBoolRendererRefData::Draw(wxSheet& sheet, const wxSheetCellAttr& attr,
                                        wxDC& dc, const wxRect& rect,const wxSheetCoords& coords, 
                                        bool isSelected)
{
  // draw the background
  wxSheetCellRendererRefData::Draw(sheet, attr, dc, rect, coords, isSelected);

  wxSize toggleSize( GetBestSize());
  wxRect rectBorder = GetAdjustedRect(attr, rect, toggleSize);

  wxString cellval( sheet.GetCellValue(coords) );
  bool useChecked = ((cellval == wxT("1") || cellval == wxT("on")) );

  dc.DrawBitmap ( g_toggles.GetBitmap(useChecked?0:1), rectBorder.x, 
                  rectBorder.y+LTXC_TOGGLE_VERTICAL_OFFSET, true );

	if (styleflags & WX_GRID_LINES)
	{
		dc.SetPen(*wxLIGHT_GREY_PEN); // using normal grid-line color
		dc.SetBrush(*wxTRANSPARENT_BRUSH);
		// have to overlap in x direction or you miss a pixel if drawing a box
		if (draw2 & WX_GRID_TOP)
			dc.DrawLine(rect.x-1, rect.y, rect.x+rect.width, rect.y);
		// bottom gets cut off on last row unless you move up a pixel to allow for line width
		if (draw2 & WX_GRID_BOTTOM)
			dc.DrawLine(rect.x-1, rect.y+rect.height-1, rect.x+rect.width, rect.y+rect.height-1);
		// right is cut off on last col if not fudged over
		if (draw2 & WX_GRID_RIGHT)
			dc.DrawLine(rect.x+rect.width-1, rect.y-1, rect.x+rect.width-1, rect.y+rect.height);
		if (draw2 & WX_GRID_LEFT)
			dc.DrawLine(rect.x, rect.y-1, rect.x, rect.y+rect.height);
	}
}

////////////////////////////////////////////////////////////////////////////////////
// 
//        L T X  S H E E T  C E L L  B O O L E D I T O R   R E F  D A T A
// 
// 
// 130330 02-16-2011 MEM
////////////////////////////////////////////////////////////////////////////////////
IMPLEMENT_DYNAMIC_CLASS( LtxSheetCellBoolEditorRefData, wxSheetCellBoolEditorRefData )

void LtxSheetCellBoolEditorRefData::BeginEdit(const wxSheetCoords& coords, wxSheet* sheet)
{
  wxCHECK_RET(sheet && GetControl(), wxT("The wxSheetCellEditor must be Created first!"));

  wxSheetTable *table = sheet->GetTable();
  if(table && table->CanGetValueAs(coords, wxSHEET_VALUE_BOOL))
    m_startValue = table->GetValueAsBool(coords);
  else
  {
    wxString cellval( sheet->GetCellValue(coords) );
    m_startValue = !( cellval.IsEmpty() || (cellval == wxT("0") || cellval == wxT("off")) );
  }
  GetCheckBox()->SetValue(m_startValue);
  GetCheckBox()->SetFocus();
}

// we need this so we don't have the empty label area included
extern "C" {
  extern void    gtk_widget_hide      (GtkWidget         *widget);
}
// 130330 02-16-2011 MEM - create our cell boolean editor 
void LtxSheetCellBoolEditorRefData::CreateEditor(wxWindow* parent,wxWindowID id,
                                                 wxEvtHandler* evtHandler,wxSheet* sheet)
{
  _sheet = sheet; // save this for the StartingClick and StartingKey
  wxSheetCellAttr attr(sheet->GetAttr(sheet->GetEditControlCoords()));
  wxRect r( sheet->CellToRect(sheet->GetEditControlCoords(), true) );

  wxSize toggleSize( LtxSheetBoolRendererRefData::GetBestSize());
  wxRect adjustedRect = LtxSheetBoolRendererRefData::GetAdjustedRect(attr, r, toggleSize);

  SetControl( new wxCheckBox(parent, id, wxEmptyString, 
                             wxPoint(adjustedRect.x + LTXC_TOGGLE_HORIZONTAL_OFFSET, adjustedRect.y), 
                             toggleSize, wxNO_BORDER | wxWANTS_CHARS ));

  //this fixes the funky box to the right
  wxCheckBox * ckbox = (wxCheckBox*)GetControl();
  gtk_widget_hide(ckbox->m_widgetLabel);

  // do the normal cell ref data event handler hookup
  wxSheetCellEditorRefData::CreateEditor(parent, id, evtHandler, sheet);
}

// 130330 02-16-2011 MEM - in this case, our toggle doesn't change size, 
// but the containing rectangle may have. This implementation doesn't have
// the ability to be resized.
void LtxSheetCellBoolEditorRefData::SetSize(const wxRect& rect, const wxSheetCellAttr &attr)
{
  wxSize toggleSize( LtxSheetBoolRendererRefData::GetBestSize());
  wxRect adjustedRect = LtxSheetBoolRendererRefData::GetAdjustedRect(attr, rect, toggleSize);

  GetControl()->Move(adjustedRect.x+LTXC_TOGGLE_HORIZONTAL_OFFSET, adjustedRect.y);
}

// 130330 02-16-2011 MEM - The user has hit a key. If it has changed our value, then
// send it to the sheet.
void LtxSheetCellBoolEditorRefData::StartingKey(wxKeyEvent& event)
{
  wxSheetCellBoolEditorRefData::StartingKey(event);

  bool value = GetCheckBox()->GetValue();
  wxString strValue = value ? wxT("on") : wxT("off");
  bool changed = ( value != m_startValue );

  if(_sheet && changed)
  {
    // let the sheet do the saving so that everything is updated appropriately.
    _sheet->SaveEditControlValue();
  }
}

// 130330 02-16-2011 MEM - The user has hit a key. If it has changed our value, then
// send it to the sheet.
bool LtxSheetCellBoolEditorRefData::EndEdit(const wxSheetCoords& coords, wxSheet* sheet)
{
  wxCHECK_MSG(GetControl(), false, wxT("The wxSheetCellEditor must be Created first!"));

  bool value = GetCheckBox()->GetValue();
  wxString strValue = value ? wxT("on") : wxT("off");

  // 140868 if this editor is not shown, then get the current value
  // from the sheet, the checkbox value will not be correct, and  
  // screw up undo.
  bool mycurrentvalue = false;
  wxSheetTable *mytable = sheet->GetTable();
  if(mytable && mytable->CanGetValueAs(coords, wxSHEET_VALUE_BOOL))
    mycurrentvalue = mytable->GetValueAsBool(coords);
  else
    {
      wxString cellval( sheet->GetCellValue(coords) );
      mycurrentvalue = !( cellval.IsEmpty() || (cellval == wxT("0") || cellval == wxT("off")) );
    }
  
  bool changed = false; 
  if (IsShown() == true )  
    changed = ( value != m_startValue );
  else                     
    changed = ( mycurrentvalue != m_startValue );  
  
  if( changed )
  {
    if(sheet->SendEvent(wxEVT_SHEET_CELL_VALUE_CHANGING, coords, NULL, strValue, value ? 1 : 0) 
       == wxSheet::EVT_VETOED)
    {
      return(false);
    }

    wxSheetTable *table = sheet->GetTable();
    if(table && table->CanSetValueAs(coords, wxSHEET_VALUE_BOOL))
      table->SetValueAsBool(coords, value);
    else
      sheet->SetCellValue(coords, strValue);
  }
  return(changed);
}

// 130330 02-16-2011 MEM - simulate user clicking on the toggle. 
// We do some of this to get around wx's short circuit of GTK's message
void LtxSheetCellBoolEditorRefData::StartingClick(wxMouseEvent& event)
{
  wxCHECK_RET(GetControl(), wxT("The wxSheetCellEditor must be Created first!"));    
  GetCheckBox()->SetValue(!GetCheckBox()->GetValue());

  if(_sheet)
  {
    _sheet->SaveEditControlValue();
  }
}

////////////////////////////////////////////////////////////////////////////////////
// 
//                     L T X  S H E E T  R E N D E R E R  R E F  D A T A
// 
////////////////////////////////////////////////////////////////////////////////////
IMPLEMENT_DYNAMIC_CLASS( LtxSheetRendererRefData, wxSheetCellStringRendererRefData )

LtxSheetRendererRefData::LtxSheetRendererRefData(LTXConfigAccess * configAccess)
: wxSheetCellStringRendererRefData(), _configAccess(configAccess),
color1(), 
color2(), 
color3(), 
bordercolor(),
styleflags(0),
draw1(-1), 
draw2(-1),
draw3(-1),
shstyle(WX_STY_PLAIN),
_bitmapData(NULL),
text_offset(-1),
bitmap_offset(0)
{
}

bool LtxSheetRendererRefData::Copy(const LtxSheetRendererRefData& other)
{ 
  color1 = other.color1;
  color2 = other.color2;
  color3 = other.color3;
  bordercolor = other.bordercolor;
  styleflags = other.styleflags;
  draw1 = other.draw1 ;
  draw2 = other.draw2;
  draw3 = other.draw3 ;
  shstyle = other.shstyle;
  _bitmapData = other._bitmapData;
  text_offset = other.text_offset;
  _configAccess = other._configAccess;

  return wxSheetCellStringRendererRefData::Copy(other); 
}

void LtxSheetRendererRefData::set_bitmap(const char ** bitm)
{
  _bitmapData = bitm;
}
const char ** LtxSheetRendererRefData::get_bitmap()
{
  return _bitmapData;
}

// convert indexes into wxColours
void LtxSheetRendererRefData::set_color ( int num, int colorn )
{
	switch(num)
	{
      case 0: color1 = _configAccess?_configAccess->GetColor ( colorn ): LTXConfigAccess::get_named_color( colorn ); // marker1
      case 1: color2 =  _configAccess?_configAccess->GetColor ( colorn ): LTXConfigAccess::get_named_color( colorn ); // marker2
      case 2: color3 =  _configAccess?_configAccess->GetColor ( colorn ): LTXConfigAccess::get_named_color( colorn ); // marker3
      case 3: bordercolor = _configAccess?_configAccess->GetColor ( colorn ): LTXConfigAccess::get_named_color( colorn );	// border
	}
}

void LtxSheetRendererRefData::set_draw ( int num, int drawn )
{
	switch(num)
	{
		case 0: styleflags = drawn;	// style flags simulator
		case 1: draw1 = drawn; // marker1
		case 2: draw2 = drawn; // marker2
		case 3: draw3 = drawn; // marker3
		case 4: shstyle = drawn; // sheet style
	}
}

int LtxSheetRendererRefData::get_draw ( int num )
{
	switch(num)
	{
		case 0: return(styleflags);	// style flags simulator
		case 1: return(draw1); // marker1
		case 2: return(draw2); // marker2
		case 3: return(draw3); // marker3
		case 4: return(shstyle); // sheet style
                default: return(styleflags);	// style flags simulator
	}
  return styleflags;
}


// do something that the default renderer doesn't here just to show that it is
// possible to alter the appearance of the cell beyond what the attributes
// allow
void LtxSheetRendererRefData::Draw(wxSheet& sheet, 
							const wxSheetCellAttr& attr,
							wxDC& dc, 
							const wxRect& rect, 
							const wxSheetCoords& coords, 
							bool isSelected)
{
	wxRect m_rect = rect;

	if( get_offset() > -1 )
	{
		// change the text rectangle to shrink and move it over
		int xpos = m_rect.GetX();
		int xwid = m_rect.GetWidth();
		m_rect.SetX ( xpos+get_offset()+get_bitmap_offset() );
		m_rect.SetWidth ( xwid-get_offset()-get_bitmap_offset() );
	}
//	wxLogMessage(wxT("LtxSheetRendererRefData(%d,%d) = 0x%0X"), coords.GetRow(), coords.GetCol(), styleflags );

	///@bug this doesnt appear to be responding to attr justification or alignment :(
	/// and in the wxSheet there appears to be an offset from the editor :((

		

	wxSheetCellStringRendererRefData::Draw(sheet, attr, dc, m_rect, coords, isSelected);

	/** @bug there is something VERY WRONG with the styleflags too, it should not
			be initialized to -1 since it is a bitfield, and that turns on most bits */
	if( styleflags & WX_BORDER_MARK )
	{
		if(bordercolor.Ok())	// check if its ok, otherwise gtk barks at you!
		{
			dc.SetPen(bordercolor);
			dc.SetBrush(*wxTRANSPARENT_BRUSH);
			dc.DrawRectangle( rect.x+1, rect.y+1, rect.width-2, rect.height-2);
		}
	}

	if( styleflags & WX_MARKER_1 )
	{
		if(color1.Ok())
		{
			wxPoint tri_me[3];
			dc.SetBrush(color1);
			if( draw1 & WX_MK1_TOPLEFT )	// draw1 == style.marker1_corners
			{
				tri_me[0].x = 0;
				tri_me[0].y = 0;
				tri_me[1].x = TRIANGLE_SIZE;
				tri_me[1].y = 0;
				tri_me[2].x = 0;
				tri_me[2].y = TRIANGLE_SIZE;
				dc.DrawPolygon(3, tri_me, rect.x, rect.y);
			}
			if( draw1 & WX_MK1_TOPRIGHT )
			{
				tri_me[0].x = -TRIANGLE_SIZE;
				tri_me[0].y = 0;
				tri_me[1].x = 0;
				tri_me[1].y = 0;
				tri_me[2].x = 0;
				tri_me[2].y = TRIANGLE_SIZE;
				dc.DrawPolygon(3, tri_me, rect.x+rect.width, rect.y );
			}
			if( draw1 & WX_MK1_BOTRIGHT )
			{
				tri_me[0].x = 0;
				tri_me[0].y = -TRIANGLE_SIZE;
				tri_me[1].x = 0;
				tri_me[1].y = 0;
				tri_me[2].x = -TRIANGLE_SIZE;
				tri_me[2].y = 0;
				dc.DrawPolygon(3, tri_me, rect.x+rect.width, rect.y+rect.height);
			}
			if( draw1 & WX_MK1_BOTLEFT )
			{
				tri_me[0].x = 0;
				tri_me[0].y = -TRIANGLE_SIZE;
				tri_me[1].x = TRIANGLE_SIZE;
				tri_me[1].y = 0;
				tri_me[2].x = 0;
				tri_me[2].y = 0;
				dc.DrawPolygon(3, tri_me, rect.x, rect.y+rect.height );
			}
		}
	}
	if( styleflags & WX_MARKER_2 )
	{
		if(color2.Ok())
		{
			dc.SetPen(color2);
			dc.SetBrush(*wxTRANSPARENT_BRUSH);
			//switch( draw2 )	// draw2 = style.marker2_display
			//{	//rect.x+1, rect.y+1, rect.width-2, rect.height-2
      if ((draw2 & WX_MK2_UNDERLINE) == WX_MK2_UNDERLINE)
      {
        dc.DrawLine( rect.x+2, rect.y+rect.height-3, rect.x+rect.width-3, rect.y+rect.height-3);
      }
      if (draw2 &  WX_MK2_HBRACE)
      {
        dc.DrawLine( rect.x+2, rect.y+2, rect.x+2, rect.y+rect.height-3);
        dc.DrawLine( rect.x+rect.width-3, rect.y+2, rect.x+rect.width-3, rect.y+rect.height-3);
        dc.DrawLine( rect.x+2, rect.y+2, rect.x+9, rect.y+2);
        dc.DrawLine( rect.x+2, rect.y+rect.height-3, rect.x+9, rect.y+rect.height-3);
        dc.DrawLine( rect.x+rect.width-3, rect.y+2, rect.x+rect.width-12, rect.y+2);
        dc.DrawLine( rect.x+rect.width-3, rect.y+rect.height-3, rect.x+rect.width-12, rect.y+rect.height-3);
      }
      if (draw2 & WX_MK2_VBRACE)
      {
        dc.DrawLine( rect.x+2, rect.y+2, rect.x+2, rect.y+7);
        dc.DrawLine( rect.x+2, rect.y+2, rect.x+rect.width-3, rect.y+2);
        dc.DrawLine( rect.x+rect.width-3, rect.y+2, rect.x+rect.width-3, rect.y+7);
        dc.DrawLine( rect.x+2, rect.y+rect.height-3, rect.x+2, rect.y+rect.height-10);
        dc.DrawLine( rect.x+2, rect.y+rect.height-3, rect.x+rect.width-3, rect.y+rect.height-3);
        dc.DrawLine( rect.x+rect.width-3, rect.y+rect.height-3, rect.x+rect.width-3, rect.y+rect.height-10);
      }

      // check if we're supposed to draw the borders here.
      if((draw2 & WX_MK2_BOX) == WX_MK2_BOX)
      {
				dc.DrawRectangle( rect.x+2, rect.y+2, rect.width-3, rect.height-3);
      }
      else 
      {
        if ( draw2 & WX_MK2_TOPBAR)
        {
          dc.DrawLine( rect.x, rect.y, rect.x+rect.width, rect.y);
          dc.DrawLine( rect.x, rect.y+1, rect.x+rect.width, rect.y+1);
        }
        if (draw2 & WX_MK2_BOTBAR)
        {
          dc.DrawLine( rect.x, rect.y+rect.height-1, rect.x+rect.width, rect.y+rect.height-1);
          dc.DrawLine( rect.x, rect.y+rect.height-2, rect.x+rect.width, rect.y+rect.height-2);
        }
        if (draw2 & WX_MK2_LCHBAR)
        {
          dc.DrawLine( rect.x, rect.y, rect.x, rect.y+rect.height-2);
          dc.DrawLine( rect.x+1, rect.y, rect.x+1, rect.y+rect.height-2);
        }
        if (draw2 & WX_MK2_RCHBAR)
        {
          dc.DrawLine( rect.x+rect.width-1, rect.y, rect.x+rect.width-1, rect.y+rect.height-2);
          dc.DrawLine( rect.x+rect.width-2, rect.y, rect.x+rect.width-2, rect.y+rect.height-2);
        }
			}
		}
	}
	if (styleflags & WX_GRID_LINES)
	{
		dc.SetPen(*wxLIGHT_GREY_PEN); // using normal grid-line color
		dc.SetBrush(*wxTRANSPARENT_BRUSH);
		// have to overlap in x direction or you miss a pixel if drawing a box
		if (draw2 & WX_GRID_TOP)
			dc.DrawLine(rect.x-1, rect.y, rect.x+rect.width, rect.y);
		// bottom gets cut off on last row unless you move up a pixel to allow for line width
		if (draw2 & WX_GRID_BOTTOM)
			dc.DrawLine(rect.x-1, rect.y+rect.height-1, rect.x+rect.width, rect.y+rect.height-1);
		// right is cut off on last col if not fudged over
		if (draw2 & WX_GRID_RIGHT)
			dc.DrawLine(rect.x+rect.width-1, rect.y-1, rect.x+rect.width-1, rect.y+rect.height);
		if (draw2 & WX_GRID_LEFT)
			dc.DrawLine(rect.x, rect.y-1, rect.x, rect.y+rect.height);
	}
	
	// draw the static bitmaps...
	wxBitmap m_bitmap = wxNullBitmap;

	if( get_bitmap() != NULL)
	{
		m_bitmap = wxBitmap( get_bitmap() ); 
		int wxalign = attr.GetAlignment();
		int y;
		if (wxalign & wxSHEET_AttrAlignCenterVert)
			y = rect.y + rect.height/2 - m_bitmap.GetHeight()/2;
		else 
			y = rect.y + 4;
		dc.DrawBitmap ( m_bitmap, rect.x+2+get_bitmap_offset(), y, true );
	}
}


// 11-11-05 VG
// =========================================================
// this is a renderer, that, depending on the string that
// is entered in the cell will attempt to visualise a waveform
// based on the characters in the cell. Characters with
// meaning are :
//   h = hi level
//   l = Low level
//   x = Tristate
//   v = valid levels ( hi and low )
//   All other chars are ignored.
// =========================================================
void WaveformCellRenderer::Draw(wxGrid&       grid,
																wxGridCellAttr& attr,
																wxDC&           dc,
																const wxRect&   rect,
																int             row,
																int             col,
																bool            isSelected)
{   
	//  get the string for the cell
	wxString wavechars = GetString(grid, row, col);

	//get num of chars
	int nn=0, len = wavechars.Length();
	int width = rect.GetWidth();
	int height = rect.GetHeight();
	int startx = 0, endx = 0;	 // wave segment location
	int was = T_N; // for drawing completion/transition from previous levels

	if( isSelected ) // do selected coloring
		dc.SetBrush( wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT) );
	else
	{	// fill in background  
		if( attr.HasBackgroundColour() )	// use attr setting
			dc.SetBrush(attr.GetBackgroundColour() );
		else // fix it anyway for a default situation
			dc.SetBrush( *wxWHITE_BRUSH );
	}
	// clear the background, doing just the passed rect doesnt clear the 
	// entire cell, grrrr, we'll go 1 pixel bigger on all sides.
	dc.DrawRectangle(rect.GetX()-1, rect.GetY()-1, rect.GetWidth()+2, rect.GetHeight()+2);

	if( attr.HasTextColour() ) // use attr setting
		dc.SetPen(attr.GetTextColour() );
	else // default setting
		dc.SetPen(*wxBLACK_PEN);
	dc.SetBrush(*wxTRANSPARENT_BRUSH );

	//walk chars, draw wave segments, feel the joy.
	for(nn=0; nn<len; nn++)
	{
		startx = (width/len) * nn;
		endx = (width/len) * (nn+1);
		if( nn==len-1) endx = width; // stupid algorithm...
		switch( wavechars.GetChar(nn) )
		{
			case 'H':	// hi level
			case 'h':
				if( was == T_V || was == T_L ) // draw end of previous level(s)
					dc.DrawLine ( startx + rect.GetX(), (height-WOFF) + rect.GetY(),
												startx + rect.GetX(), WOFF + rect.GetY() );
				if( was == T_X ) // draw end of previous level(s)
					dc.DrawLine ( startx + rect.GetX(), (height/2) + rect.GetY(),
												startx + rect.GetX(), WOFF + rect.GetY() );

				dc.DrawLine ( startx + rect.GetX(),	 // and draw this state
											WOFF + rect.GetY(),
											endx + rect.GetX(), WOFF + rect.GetY() );
				was = T_H; // report drawn level for next levels drawing
				break;
			case 'L':	// low level
			case 'l':
				if( was == T_V || was == T_H )
					dc.DrawLine ( startx + rect.GetX(), (height-WOFF) + rect.GetY(),
												startx + rect.GetX(), WOFF + rect.GetY() );
				if( was == T_X )
					dc.DrawLine ( startx + rect.GetX(), (height/2) + rect.GetY(),
												startx + rect.GetX(), (height-WOFF) + rect.GetY() );

				dc.DrawLine ( startx + rect.GetX(),(height -WOFF) + rect.GetY(),
											endx + rect.GetX(), (height -WOFF) + rect.GetY() );
				was = T_L;
				break;
			case 'V':	// valid level
			case 'v':
				dc.DrawLine ( startx + rect.GetX(), (height-WOFF) + rect.GetY(),
											startx + rect.GetX(), WOFF + rect.GetY() );

				dc.DrawLine ( startx + rect.GetX(), (height -WOFF) + rect.GetY(),
											endx + rect.GetX(), (height -WOFF) + rect.GetY() );
				dc.DrawLine ( startx + rect.GetX(), WOFF + rect.GetY(),
											endx + rect.GetX(), WOFF + rect.GetY() );
				was = T_V;
				break;
			case 'X':	 // tristate level
			case 'x':
				if( was == T_V )
					dc.DrawLine ( startx + rect.GetX(), (height-WOFF) + rect.GetY(),
												startx + rect.GetX(), WOFF + rect.GetY() );
				if( was == T_H )
					dc.DrawLine ( startx + rect.GetX(), (height/2) + rect.GetY(),
												startx + rect.GetX(), WOFF + rect.GetY() );
				if( was == T_L )
					dc.DrawLine ( startx + rect.GetX(), (height/2) + rect.GetY(),
												startx + rect.GetX(), (height-WOFF) + rect.GetY() );

				dc.DrawLine ( startx + rect.GetX(), (height/2) + rect.GetY(),
											endx + rect.GetX(), (height/2) + rect.GetY() );
				was = T_X;
				break;
			default: // ignore all the other chars
				was = T_N; //tag as no level
				break;
		}
	}
}

// simp call to get the text in the cell, in hindsight, could have been
// inline in the code...
wxString WaveformCellRenderer::GetString(wxGrid& grid, int row, int col)
{
	wxGridTableBase *table = grid.GetTable();
	if(table)
		return(table->GetValue(row, col));
	return(wxEmptyString);
}




CacheCellWx::~CacheCellWx()
{
  BaseTechCell * techCell = GetTechHandler();
  if(techCell)
  {
    delete techCell;
    m_techHandler = NULL;
  }
	zap();
}

void CacheCellWx::DebugDump()
{
	fprintf ( stderr, "\nCacheCellWx %p tech= %p\n", this, m_techHandler );
	m_techHandler->DebugDump();

	fprintf ( stderr, "\tcmd=%s,disp=%s\n", m_cmd_string?m_cmd_string:"NULL", 
						m_display_string?m_display_string:"NULL" );
}

void CacheCellWx::zap()
{
	this->zap_cache_cell();
}

void  CacheCellWx::zap_cache_cell()
{
	if(m_cmd_string) {
		delete [] m_cmd_string;  m_cmd_string = NULL;
	}
	if(m_display_string)  {
		delete [] m_display_string; m_display_string = NULL;
	}
  if(m_spare_str1)
  {
    delete [] m_spare_str1; m_spare_str1 = NULL;
  }
  if(m_spare_str2)
  {
    delete [] m_spare_str2; m_spare_str2 = NULL;
  }

}

const wxshStyles CacheCellWx::FetchCellStyle()
{
	return(m_style);    
}

const char *CacheCellWx::FetchCellString(ev_ExprDisplayMode mode)
{
	if(mode == ev_ShowExpr)
	{
		return(FetchCellCmdStr());
	}
	return(FetchCellDisplayStr());
}

void CacheCellWx::StoreCellCmdStr(const  char * str)
{
	if(m_cmd_string) {
		delete [] m_cmd_string; m_cmd_string = NULL;
	}
	m_cmd_string = SHStrDup(str);
}

void CacheCellWx::StoreCellDisplayStr( const char * str)
{
	if(m_display_string) {
		delete [] m_display_string; m_display_string = NULL;
	}
	m_display_string = SHStrDup(str);
}


ObjectCacheCellWx::ObjectCacheCellWx(BaseTechCell * techHandler, LTXConfigAccess * configAccess)
: CacheCellWx(techHandler, configAccess, WX_OBJECT_CELL),m_obj_type(-1), m_obj_exists(0) 
{
}

void ObjectCacheCellWx::Create(AttributeArray *attrArray)
{
	parseAttributes(attrArray);
	parseObjAttributes(attrArray);

	applyAttributes();// apply the base class attributes
	m_is_complete = true;

	SheetTechCell * sheetHandler = GetSheetTechHandler();

	// guarantee we've got a renderer for the expression
	if(sheetHandler)
	{
	  wxSheetCellAttr * attr = sheetHandler->FetchCellAttrPointer();
	  if(attr == NULL || !attr->HasRenderer()){return; /*we're done here*/}
  
	  LtxSheetRendererRefData * renderer = SheetRendererFactory();
	  attr->SetRenderer(renderer);
	  renderer->set_offset(20);
	}
}

void ObjectCacheCellWx::parseObjAttributes(AttributeArray *attrArray)
{
	if(attrArray)
	{
		if(attrArray->GetIntAttribute(ATTR_EV_OBJ_TYPE, (int*)&m_obj_type))
		{
		}
		if(attrArray->GetBoolAttribute(ATTR_OBJ_EXISTS, (Boolean*)&m_obj_exists))
		{
		}
	}
}

ObjectCacheCellWx::~ObjectCacheCellWx()
{
	zap();
}   

#ifndef DO_SAUILIB
ExprCacheCellWx::ExprCacheCellWx(BaseTechCell * techHandler, LTXConfigAccess * configAccess)
: CacheCellWx(techHandler, configAccess, WX_EXPR_CELL)
{ 
	m_val_string = NULL; 
	m_fundemental = (ExprFundementalType)0;
	m_tc.Reset();
	m_expr_exists = False;
	m_attr_set = False; 
	m_is_param = False;

  // -1 means it has no index... it's not an enum
  m_enum_index = -1; 

    // EXPR_OBJECT_REF will need a bit of object info.
    m_obj_type = EV_NOTHING;
}

void ExprCacheCellWx::Create(AttributeArray *attrArray)
{
	parseAttributes(attrArray);
	parseExprAttributes(attrArray);

	applyAttributes();// apply the base class attributes
	applyExprAttributes();

	m_is_complete = true;
}

void ExprCacheCellWx::parseExprAttributes(AttributeArray *attrArray)
{
	int64 tmp_tc =0;
	if(attrArray)
	{
		const char * str_attr = NULL;
		if(attrArray->GetStringAttribute(ATTR_VALUE_STRING, &str_attr))
		{
			m_val_string = SHStrDup(str_attr);
			str_attr = NULL;
		}
		if(attrArray->GetBoolAttribute(ATTR_EXPR_EXISTS, (Boolean*)&m_expr_exists))
		{
		}
		if(attrArray->GetIntAttribute(ATTR_EXPR_FUND, (int*)&m_fundemental))
		{
		}
		if(attrArray->GetInt64Attribute(ATTR_EXPR_TC, &tmp_tc))
		{
			// set the stored int64 into our TransCounter64
			TransCounter64 tmpTrans64(tmp_tc);
			m_tc = tmpTrans64;
		}
		if(attrArray->GetBoolAttribute(ATTR_EXPR_ATT_SET, (Boolean*)&m_attr_set))
		{
		}
		if(attrArray->GetBoolAttribute(ATTR_IS_PARAM, (Boolean*)&m_is_param))
		{
		}
		if(attrArray->GetIntAttribute(ATTR_EV_OBJ_TYPE, (int*)&m_obj_type))
		{
		}
    if(attrArray->GetIntAttribute(ATTR_ENUM_INDEX, (int*)&m_enum_index))
    {
    }
    // 147308 so expression's are associated with matrix attributes
    if(attrArray->GetIntAttribute(ATTR_EXPR_ATTR, (int*)&m_expr_attr))
    {
    }
	}
}

LtxSheetRendererRefData * ExprCacheCellWx::SheetRendererFactory()
{
	LtxSheetRendererRefData * renderer = CacheCellWx::SheetRendererFactory();
	if (renderer)
	{
	  renderer->set_offset(20);

	  if(m_attr_set)
	  {
		int style_flags = renderer->get_draw(0);
		renderer->set_draw (0, style_flags | WX_BORDER_MARK);
	  }
	}
	return renderer;
}


void ExprCacheCellWx::applyExprAttributes()
{
	if(IsTechnology(WX_GRID))
	{
		applyExprToGridTech();
	}
	if(IsTechnology(WX_SHEET))
	{
		applyExprToSheetTech();
	}
}


void ExprCacheCellWx::applyExprToGridTech()
{
}
void ExprCacheCellWx::applyExprToSheetTech()
{
	SheetTechCell * sheetHandler = GetSheetTechHandler();

	// guarantee we've got a renderer for the expression
	if(sheetHandler)
	{
		wxSheetCellAttr * attr = sheetHandler->FetchCellAttrPointer();
		if(attr == NULL){return; /*we're done here*/}

		LtxSheetRendererRefData * renderer = SheetRendererFactory();
		attr->SetRenderer(renderer);

		renderer->set_offset(20);

		if(m_attr_set)
		{
		  int style_flags = renderer->get_draw(0);
		  renderer->set_draw (0, style_flags | WX_BORDER_MARK);
		}
	}
}


ExprCacheCellWx::~ExprCacheCellWx()
{
	zap();
}   

void  ExprCacheCellWx::zap()
{
	zap_cache_cell();
}

void  ExprCacheCellWx::zap_cache_cell()
{
	CacheCellWx::zap_cache_cell();
	if(m_val_string)
	{
		delete [] m_val_string;  m_val_string = NULL;
	}
}

void ExprCacheCellWx::StoreCellValueString(const char * string)	// makes copy of string
{
	if(m_val_string)
	{
		delete [] m_val_string; m_val_string = NULL;
	}
	m_val_string = SHStrDup(string);
}

#endif // DO_SAUILIB

// CacheItem represents either a row or a column of cells
// depending upon the CacheTable's orientation.
wxCacheItem::wxCacheItem()
{
	init();
	// since we won't be growing this very wide, then keep the
	// increment small... see if this works ok
	set_grow_size(PTR_BASE_GROW);
}
void wxCacheItem::init()
{
	m_item_style = WX_STY_PLAIN;
	m_item_style_index = -1;
}

wxCacheItem::~wxCacheItem()
{
	ZapItem();
}

void wxCacheItem::SetItemStyle(const wxshStyles style)
{
	m_item_style = style;
}

// wrapper for the pointer_base get_index for maintainability
CacheCellWx * wxCacheItem::GetCell(int element)
{
	return(CacheCellWx*)get_index(element);
}

void wxCacheItem::SetCell(CacheCellWx * cell, int element)
{
	dealloc_cell(element);
	if(cell)
	{
		set_index( element, (void*)cell );
	}
}

void wxCacheItem::ZapItem()
{
	int last = get_array_length();
	for( int ii = 0; ii < last; ii++ )
	{
		dealloc_cell(ii);
	}
}
void wxCacheItem::dealloc_cell ( int element )
{
	CacheCellWx * cell = GetCell(element);
	if( cell )
	{
		delete cell;
		clear_index(element);
	}
}

CacheTableWx::CacheTableWx(WX_CACHE_ORIENTATION orientation)
: m_orientation(orientation)
{
	// since we won't be growing this very wide, then keep the
	// increment small... see if this works ok
	set_grow_size(PTR_BASE_GROW);
}

CacheTableWx::~CacheTableWx()
{
	Zap();
}

// get the CacheCellWx from the address
CacheCellWx * CacheTableWx::GetCell(int ss_row, int ss_col)
{
	CacheCellWx * cell = NULL;
	int item = SSToItem(ss_row, ss_col);
	int element = SSToElement(ss_row, ss_col);

	wxCacheItem * it = (wxCacheItem*)get_item(item);
	if(it)
	{
		cell = it->GetCell(element);
	}
	return(cell);
}

// If cell is real, then create the CacheItem if it doesn't already
// exist. If CacheItem exists, then set the cell into it. Note that
// if the CacheItem exists and cell == NULL, this is the same as 
// deleting the cell.
void CacheTableWx::SetCell(CacheCellWx * cell, int ss_row, int ss_col)
{
	int item = SSToItem(ss_row, ss_col);
	int element = SSToElement(ss_row, ss_col);

	wxCacheItem * it = get_item(item);
	if(it == NULL && cell)
	{
		// create the new row/column here
		set_index( item, (void*)new wxCacheItem() );
		it = get_item(item);
	}
	// now set the cell into the item
	if(it)
	{
		it->SetCell(cell, element);
	}
}

// wrapper for the pointer_base get_index for maintainability
wxCacheItem * CacheTableWx::get_item(int item)
{
	return(wxCacheItem*)get_index(item);
}

void CacheTableWx::dealloc_item( int item )
{
	wxCacheItem * it = get_item(item);
	if( it )
	{
		delete it;
		clear_index(item);
	}
}

void CacheTableWx::Zap()
{
	int last = get_array_length();
	for( int ii = 0; ii < last; ii++ )
	{
		dealloc_item(ii);
	}
}

void CacheTableWx::ZapRows(int from_row, int to_row)
{
	int last = get_array_length();
	for( int ii = from_row; ii < to_row && ii < last; ii++ )
	{
		dealloc_item(ii);
	}
}


void CacheTableWx::SetItemStyle(wxshStyles style, int item)
{
	wxCacheItem * it = get_item(item);
	if( it == NULL )
	{
		// create the new row/column here
		set_index( item, (void*)new wxCacheItem() );
		it = get_item(item);
	}
	if( it )
	{
		it->SetItemStyle(style);
	}
}

void CacheTableWx::SetItemStyleIndex(int style_index, int item)
{
	wxCacheItem * it = get_item(item);
	if( it == NULL )
	{
		// create the new row/column here
		set_index( item, (void*)new wxCacheItem() );
		it = get_item(item);
	}
	if( it )
	{
		it->SetItemStyleIndex(style_index);
	}
}

const wxshStyles CacheTableWx::GetItemStyle( int item )
{
	wxCacheItem * it = get_item(item);
	if( it )
	{
		return(it->GetItemStyle());
	}
	return(WX_STY_PLAIN);
}

int CacheTableWx::GetItemStyleIndex( int item )
{
	wxCacheItem * it = get_item(item);
	if( it )
	{
		return(it->GetItemStyleIndex());
	}
	return(-1);
}

// if this is row oriented, then the ss_row designates the CacheItem
// and ss_col designates the element in the CacheItem. Otherwise, it
// is the reverse.
int CacheTableWx::SSToItem(int ss_row, int ss_col)
{
	if(m_orientation == WX_ROW_ORIENTATION)	return(ss_row);
	return(ss_col);
}

// if this is row oriented, then the ss_row designates the CacheItem
// and ss_col designates the element in the CacheItem. Otherwise, it
// is the reverse.
int CacheTableWx::SSToElement(int ss_row, int ss_col)
{
	if(m_orientation == WX_ROW_ORIENTATION)	return(ss_col);
	return(ss_row);
}



/**     C A C H E B U I L D E R - builds the CacheCellWx based upon the attributes
 */

wxCacheCellWorker::wxCacheCellWorker(WX_CACHE_BUILDER_FUNC funcptr)
: m_build_function(funcptr)
{
}

CacheCellWx * wxCacheCellWorker::run(AttributeArray * attributeArray, LTXConfigAccess * access)
{
	if(m_build_function && attributeArray)
	{
		CacheCellWx* cell = (*m_build_function)(attributeArray, access);

		return(cell);
	}
	return(NULL);
} 


#ifdef UNUSED_IDE_LIB_CODE
CacheCellWx * wxGridCellBuilder::metaBuilder(AttributeArray * attrArray, LTXConfigAccess * configAccess)
{
	CacheCellWx * cell = NULL;
	int builder_id = -1;
	int cell_id = -1;
	if(attrArray && attrArray->GetIntAttribute(ATTR_BUILDER_ID, &builder_id)
		 && attrArray->GetIntAttribute(ATTR_CACHE_CELL, &cell_id))
	{        
		if(builder_id == WX_META_BUILDER && cell_id == WX_META_CELL)
		{
			GridTechCell * techHandler = new GridTechCell();
			cell = new CacheCellWx(techHandler, configAccess);
			cell->Create(attrArray);            
		}
	}
	return(cell);
}
CacheCellWx * wxGridCellBuilder::objectBuilder(AttributeArray * attrArray, LTXConfigAccess * configAccess)
{
	CacheCellWx * cell = NULL;
	int builder_id = -1;
	int cell_id = -1;
	if(attrArray && attrArray->GetIntAttribute(ATTR_BUILDER_ID, &builder_id)
		 && attrArray->GetIntAttribute(ATTR_CACHE_CELL, &cell_id))
	{        
		if(builder_id == WX_OBJECT_BUILDER && cell_id == WX_OBJECT_CELL)
		{
			GridTechCell * techHandler = new GridTechCell();
			cell = new ObjectCacheCellWx( techHandler, configAccess);
			cell->Create(attrArray);            
		}
	}
	return(cell);
}

CacheCellWx * wxGridCellBuilder::exprBuilder(AttributeArray * attrArray, LTXConfigAccess * configAccess)
{
	CacheCellWx * cell = NULL;
	int builder_id = -1;
	int cell_id = -1;
	if(attrArray && attrArray->GetIntAttribute(ATTR_BUILDER_ID, &builder_id)
		 && attrArray->GetIntAttribute(ATTR_CACHE_CELL, &cell_id))
	{        
		if(builder_id == WX_EXPR_BUILDER && cell_id == WX_EXPR_CELL)
		{
#ifndef DO_SAUILIB
			GridTechCell * techHandler = new GridTechCell();
			cell = new ExprCacheCellWx( techHandler, configAccess);
			cell->Create(attrArray);            
#endif
		}
	}
	return(cell);
}

wxGridCellBuilder::wxGridCellBuilder(LTXConfigAccess * access)
: wxBuilder(access), m_builder_array(NULL)
{
	m_attributes = new AttributeArray();

	m_num_builders = 3;	// arrr... hard code me!
	if(m_num_builders)
	{
		m_builder_array = new wxCacheCellWorker*[m_num_builders];
		memset(m_builder_array, 0, sizeof(wxCacheCellWorker*) * m_num_builders);

		m_builder_array[WX_META_BUILDER] = new wxCacheCellWorker(&metaBuilder);
		m_builder_array[WX_OBJECT_BUILDER] = new wxCacheCellWorker(&objectBuilder);
		m_builder_array[WX_EXPR_BUILDER] = new wxCacheCellWorker(&exprBuilder);
	}
}

wxGridCellBuilder::wxGridCellBuilder(int num_builders, WX_CACHE_BUILDER_FUNC* func_array,LTXConfigAccess * access)
: wxBuilder(access), m_builder_array(NULL)

{
	m_attributes = new AttributeArray();

	m_num_builders = num_builders;
	if(m_num_builders && func_array)
	{
		m_builder_array = new wxCacheCellWorker*[m_num_builders];
		memset(m_builder_array, 0, sizeof(wxCacheCellWorker*) * m_num_builders);

		for(int ii = 0; ii < m_num_builders; ii++)
		{
			m_builder_array[ii] = new wxCacheCellWorker(func_array[ii]);
		}
	}
}

wxGridCellBuilder::~wxGridCellBuilder()
{
	if(m_attributes)
	{
		delete m_attributes;	// TaggedAttrs are deleted but the data * are not
		m_attributes = NULL;
	}
	if(m_num_builders && m_builder_array)
	{
		for(int ii = 0; ii < m_num_builders; ii++)
		{
			if(m_builder_array[ii] != NULL)	delete m_builder_array[ii];
		}
		delete [] m_builder_array;
	}
}   

void wxGridCellBuilder::DebugDump()
{
	fprintf( stderr, "wxGridCellBuilder::DebugDump - \n");
	fprintf( stderr, "\tNumAttributes = %d\n", m_attributes?m_attributes->NumAttributes():0);
}

CacheCellWx *wxGridCellBuilder::MakeCacheCell()
{
	// iterate through the builders. First one to return a cache cell wins
	if(m_attributes && m_builder_array)
	{
		for(int ii = 0; ii < m_num_builders; ii++)
		{
			if(m_builder_array[ii])
			{
				CacheCellWx * cell = m_builder_array[ii]->run(m_attributes, GetConfigAccess());
				if(cell)
				{
					m_attributes->Zap();
					return(cell);
				}
			}
		}
	}
	return(NULL);
}   
#endif // UNUSED_IDE_LIB_CODE

//
//
//  wxSheet cell builder
//
//
CacheCellWx * wxSheetCellBuilder::metaBuilder(AttributeArray * attrArray, LTXConfigAccess * configAccess)
{
	CacheCellWx * cell = NULL;
	int builder_id = -1;
	int cell_id = -1;
	if(attrArray && attrArray->GetIntAttribute(ATTR_BUILDER_ID, &builder_id)
		 && attrArray->GetIntAttribute(ATTR_CACHE_CELL, &cell_id))
	{        
		if(builder_id == WX_META_BUILDER && cell_id == WX_META_CELL)
		{
			SheetTechCell * techHandler = new SheetTechCell();
			cell = new CacheCellWx(techHandler, configAccess);		//cell = new ObjectCacheCell(attrArray);
			cell->Create(attrArray);            
		}
	}
	return(cell);
}

CacheCellWx *wxSheetCellBuilder::objectBuilder(AttributeArray * attrArray, LTXConfigAccess * configAccess)
{
	CacheCellWx * cell = NULL;
	int builder_id = -1;
	int cell_id = -1;
	if(attrArray && attrArray->GetIntAttribute(ATTR_BUILDER_ID, &builder_id)
		 && attrArray->GetIntAttribute(ATTR_CACHE_CELL, &cell_id))
	{        
		if(builder_id == WX_OBJECT_BUILDER && cell_id == WX_OBJECT_CELL)
		{
			SheetTechCell * techHandler = new SheetTechCell();
			cell = new ObjectCacheCellWx(techHandler, configAccess);		//cell = new ObjectCacheCell(attrArray);
			cell->Create(attrArray);            
		}
	}
	return(cell);
}

CacheCellWx * wxSheetCellBuilder::exprBuilder(AttributeArray * attrArray, LTXConfigAccess * configAccess)
{
	CacheCellWx * cell = NULL;
	int builder_id = -1;
	int cell_id = -1;
	if(attrArray && attrArray->GetIntAttribute(ATTR_BUILDER_ID, &builder_id)
		 && attrArray->GetIntAttribute(ATTR_CACHE_CELL, &cell_id))
	{        
		if(builder_id == WX_EXPR_BUILDER && cell_id == WX_EXPR_CELL)
		{
#ifndef DO_SAUILIB
			SheetTechCell * techHandler = new SheetTechCell();
			cell = new ExprCacheCellWx( techHandler, configAccess );
			cell->Create(attrArray);            
#endif
		}
	}
	return(cell);
}

#ifndef DO_SAUILIB

// convenience function which is encouraged. 
void wxSheetCellBuilder::FishExpr(Expr * ee, const ExprType &etype, ev_ExprDisplayMode mode, ev_SiteNumber siteNumber)
{
	if(m_attributes )
	{
		SetAttribute(ATTR_EXPR_EXISTS, new BoolAData((ee) ? True : False));

		// reduce the number of times we touch the expression as much as possible 
		// incase there is an error in the parsing of the expression. By doing
		// it this way, we reduce to 2 or 3 calls to the DisplayCell
		const char * display_string = (ee) ? ee->DisplayCell(mode) : "";
		const char * cmd_string = display_string;
		const char * val_string = display_string;

		if(ee && mode != ev_ShowExpr)
		{ 
			cmd_string = ee->DisplayCell(ev_ShowExpr);
		}
		if(ee && mode != ev_ShowValue)
		{ 
			val_string = ee->DisplayCell(ev_ShowValue);
		}
		SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(cmd_string)));
		SetAttribute(ATTR_DISPLAY_STRING, new StringAData( SHStrDup(display_string)));
		SetAttribute(ATTR_VALUE_STRING, new StringAData(SHStrDup(val_string)));

		// Get the int64 version of the transaction count to pass to the
		// cache. The cache will then know to translate it into it's own
		// TransCounter64. Don't hate me. I'm trying not to have to have 
		// an AData type for each enVision type. Rather, just primitives.
                if (ee)
                {
                  TransCounter64 tc = ee->GetTransactionCount();
                  SetAttribute(ATTR_EXPR_TC, new Int64AData(tc.GetInt64()));  
                  SetAttribute(ATTR_EXPR_ATT_SET, new BoolAData(ee->IsAttributeSet()));
                }
		SetAttribute(ATTR_EXPR_FUND, new IntAData(etype.GetType()));

                if (etype.GetType() == EXPR_ENUM)
                {
                        int enum_index = etype.GetEnumIndex();
                        SetAttribute(ATTR_ENUM_INDEX, new IntAData(enum_index));
                }

		if( cmd_string != NULL && evm_is_spec_param(cmd_string) )
		{
			SetAttribute(ATTR_IS_PARAM, new BoolAData(True));
		}
	}
}
#endif  // DO_SAUILIB

wxSheetCellBuilder::wxSheetCellBuilder(LTXConfigAccess * access)
:wxBuilder(access)
{
	m_attributes = new AttributeArray();

	m_num_builders = 3;	// arrr... hard code me!
	if(m_num_builders)
	{
		m_builder_array = new wxCacheCellWorker*[m_num_builders];
		memset(m_builder_array, 0, sizeof(wxCacheCellWorker*) * m_num_builders);

		m_builder_array[WX_META_BUILDER] = new wxCacheCellWorker(&metaBuilder);
		m_builder_array[WX_OBJECT_BUILDER] = new wxCacheCellWorker(&objectBuilder);
		m_builder_array[WX_EXPR_BUILDER] = new wxCacheCellWorker(&exprBuilder);
	}
}

#ifdef UNUSED_IDE_LIB_CODE
wxSheetCellBuilder::wxSheetCellBuilder(int num_builders, WX_CACHE_BUILDER_FUNC* func_array, LTXConfigAccess * access)
: wxBuilder(access), m_builder_array(NULL)
{
	m_attributes = new AttributeArray();

	m_num_builders = num_builders;
	if(m_num_builders && func_array)
	{
		m_builder_array = new wxCacheCellWorker*[m_num_builders];
		memset(m_builder_array, 0, sizeof(wxCacheCellWorker*) * m_num_builders);

		for(int ii = 0; ii < m_num_builders; ii++)
		{
			m_builder_array[ii] = new wxCacheCellWorker(func_array[ii]);
		}
	}
}
#endif // UNUSED_IDE_LIB_CODE

wxSheetCellBuilder::~wxSheetCellBuilder()
{
	if(m_attributes)
	{
		delete m_attributes;	// TaggedAttrs are deleted but the data * are not
		m_attributes = NULL;
	}
	if(m_num_builders && m_builder_array)
	{
		for(int ii = 0; ii < m_num_builders; ii++)
		{
			if(m_builder_array[ii] != NULL)	delete m_builder_array[ii];
		}
		delete [] m_builder_array;
	}
}   

void wxSheetCellBuilder::DebugDump()
{
	fprintf( stderr, "wxSheetCellBuilder::DebugDump - \n");
	fprintf( stderr, "\tNumAttributes = %d\n", m_attributes?m_attributes->NumAttributes():0);
}

CacheCellWx *wxSheetCellBuilder::MakeCacheCell()
{
	// iterate through the builders. First one to return a cache cell wins
	if(m_attributes && m_builder_array)
	{
		for(int ii = 0; ii < m_num_builders; ii++)
		{
			if(m_builder_array[ii])
			{
				CacheCellWx *cell = m_builder_array[ii]->run(m_attributes, GetConfigAccess());
				if(cell)
				{
					m_attributes->Zap();
					return(cell);
				}
			}
		}
	}
	return(NULL);
}   





SheetAdapterWx::SheetAdapterWx()
{
}

SheetAdapterWx::~SheetAdapterWx()
{
}

// converts both the spreadsheet row and column to the appropriate cache row and column
// return true if both cache_row and cache_col are NOT -1. Returns false otherwise.
// derived function will do something more fancy
bool SheetAdapterWx::SSCoordsToCacheCoords(int ss_row, int ss_col, int& cache_row, int& cache_col)
{
  cache_row = SSRowToCache(ss_row);
  cache_col = SSColToCache(ss_col);
  return (cache_row != -1  && cache_col != -1); 
}
IMPLEMENT_ABSTRACT_CLASS( LTXSheetCacheTable, wxSheetTable )

/// base class for a sheet table that supports a cache table too.
LTXSheetCacheTable::LTXSheetCacheTable() : wxSheetTable(), _cacheTable(NULL), _sheetAdapter(NULL),
 m_edit_coords(wxSheetCoords(-1,-1)), _configAccess(NULL), m_in_copy_mode(false)
{
  _UserWidths.Empty();
}

LTXSheetCacheTable::~LTXSheetCacheTable()
{
} 

void LTXSheetCacheTable::ResizeUserColumnWidths(int new_size)
{
    if(_UserWidths.IsEmpty() || _UserWidths.GetCount() < new_size+1)
    {
        _UserWidths.SetCount(new_size+1, -1);
    }
    // TODO: RemoveAt if new_size < old_size
}


void LTXSheetCacheTable::SetUserColumnWidth(int col, int width)
{
  //144572 MEM 2012-09-21 make sure to protect against 
  if(col >= 0)
  {
    if(_UserWidths.IsEmpty() || _UserWidths.GetCount() < col+1)
    {
    _UserWidths.SetCount(col+1, -1);
    }
    _UserWidths[col] = width;

    UserChangedColumnWidth();
  }
}

/// Set the stored buffer string
void LTXSheetCacheTable::SetString(const wxSheetCoords& coords, const wxString& str)
{
  SetValue(coords, str);
}

int LTXSheetCacheTable::GetNumberRows() 
{
	return(0);
}

int LTXSheetCacheTable::GetNumberCols() 
{
	return(0);
}

void LTXSheetCacheTable::SetValue( const wxSheetCoords&, const wxString& ) 
{
}

//
// Set value for a block of cells, takes an array of strings
void LTXSheetCacheTable::SetValue( const wxSheetBlock& block, const wxArrayString &mystr )
{ 
  if ( !UnisonCanAccessSharedMemory() )
  {
    UnisonSetStatusText(wxT("Cannot access object while system is busy."));
    wxLogMessage(wxT("Cannot access object while system is busy."));   
    return;
  }
  if ( block.GetWidth() * block.GetHeight() != mystr.GetCount() )
  {
    UnisonSetStatusText(wxT("Selection does not match clipboard data."));
    wxLogMessage(wxT("Selection does not match clipboard data."));   
    return;
  }

  for ( int row = block.GetTop(); row <= block.GetBottom(); row++ )
  {
    for ( int col = block.GetLeft(); col <= block.GetRight(); col++ )
    {
      int idx = (row - block.GetTop()) * block.GetWidth() + (col - block.GetLeft()); // index into value arrays
      if (idx >= 0 && idx < mystr.GetCount())
      {
        SetValue(wxSheetCoords(row, col), mystr[idx].c_str() );
      }
    } // for (int col ...
  } // for (int row ...
}

wxString LTXSheetCacheTable::GetString( const wxSheetCoords& coords )
{
	return(wxEmptyString);
}

wxString LTXSheetCacheTable::GetValue( const wxSheetCoords& ) 
{
	return(wxEmptyString);
}

bool LTXSheetCacheTable::IsEmptyCell( const wxSheetCoords& ) 
{
	return(false);
}

void LTXSheetCacheTable::SetCacheTablePtr ( CacheTableWx *tbl ) 
{
	_cacheTable = tbl; 
}  

wxSheetCellAttr LTXSheetCacheTable::GetAttr( const wxSheetCoords& coords, wxSheetAttr_Type type ) 
{
	wxSheetCellAttrProvider* attrProvider = GetAttrProvider();
	if(attrProvider)
	{
		return(attrProvider->GetAttr(coords, type));
	}
	return(wxNullSheetCellAttr);
}


LTXSheetAttrProvider::LTXSheetAttrProvider() 
: wxSheetCellAttrProvider(),
_gridtable(NULL)
{
} 

LTXSheetAttrProvider::~LTXSheetAttrProvider() 
{
	_gridtable = NULL;
}


CacheTableWx * LTXSheetAttrProvider::GetCacheTablePtr()	// reaches into _gridtable to get the cachetable
{
	LTXSheetCacheTable* sheetTable = GetGridTablePtr ( );
	if(sheetTable)
	{
		return(sheetTable->GetCacheTablePtr());
	}
	return(NULL);
}


SheetAdapterWx * LTXSheetAttrProvider::GetSheetAdapter()
{
	LTXSheetCacheTable* sheetTable = GetGridTablePtr ( );
	if(sheetTable)
	{
		return(sheetTable->GetSheetAdapter());
	}
	return(NULL);
}

wxSheetCellAttr LTXSheetAttrProvider::GetAttr( const wxSheetCoords& coords, wxSheetAttr_Type kind)
{ 
	SheetAdapterWx * adapter = GetSheetAdapter();
	CacheTableWx * cacheTable = GetCacheTablePtr();

	if(cacheTable && _gridtable && wxSheet::IsGridCell(coords) )
	{
		int cache_row = coords.GetRow();
		int cache_col = coords.GetCol();

		if(adapter)
		{
			cache_row = adapter->SSRowToCache(coords.GetRow());
			cache_col = adapter->SSColToCache(coords.GetCol());
		}

		CacheCellWx * cell = cacheTable->GetCell( cache_row, cache_col );
		if(cell == NULL)
		{
			// make cell is expected to work with the adapter, so send in the unconverted coordinates.
			_gridtable->makeCell(coords.GetRow(), coords.GetCol() );

			cell = cacheTable->GetCell(cache_row, cache_col);
		}


		if( cell && cell->GetSheetTechHandler())  // dont mix wxGrid and wxSheet stuff
		{
			SheetTechCell * techHandler = cell->GetSheetTechHandler();
      wxSheetCellAttr attr = techHandler->FetchCellAttr();

			// you need this to fill in the missing attrs, unless attr gets more initialized.
			attr.SetDefaultAttr( _gridtable->GetView()->GetDefaultAttr(wxSheetCoords(0,0)) );

			// if the style type is a combobox, add in the string set here
			if(cell->FetchCellStyle() == WX_STY_COMBO_BOX )
			{
				// do nothing ...
				wxSheetCellEditor choiceed = attr.GetEditor(_gridtable->GetView(), coords);
				if(choiceed.Ok())	choiceed.SetParameters ( "" );
			}
			return(attr);
		}
	}

	return(wxNullSheetCellAttr);
}

wxBuilder::wxBuilder(LTXConfigAccess * configAccess) : m_attributes(NULL), _configAccess(configAccess)
{
}

wxBuilder::~wxBuilder()
{
	if(m_attributes)
	{
		delete m_attributes;
		m_attributes = NULL;
	}

    // do not do anything with the library... to save space, it doesn't belong to us
}

void wxBuilder::DebugDump()
{
	fprintf( stderr, "wxBuilder::DebugDump - \n");
	fprintf( stderr, "\tNumAttributes = %d\n", m_attributes?m_attributes->NumAttributes():0);
}

TaggedAttr* wxBuilder::GetAttribute( int id )	// get the attribute matching the given id
{
	if(m_attributes)
	{
		return(m_attributes->GetAttribute(id));
	}
	return(NULL);
}

TaggedAttr* wxBuilder::GetAttributeAt( int at )	// get the attribute at the given index
{
	if(m_attributes && at > -1)
	{
		return(m_attributes->GetAttributeAt(at));
	}
	return(NULL);
}

int wxBuilder::MatchAttribute( int id )						 // get the index of the attribute that 
{																													// matches the given id returns -1 if !found
	if(m_attributes && id > -1)
	{
		return(m_attributes->MatchAttribute(id));
	}
	return(-1);  
}

int wxBuilder::GetBoolAttribute(int id, int *b_attr)
{                 
	if( m_attributes && id > -1)
	{
		return(m_attributes->GetBoolAttribute(id, (Boolean *)b_attr));
	}
	return(0);
}

int wxBuilder::GetStringAttribute(int id, const char ** str_attr)
{
	if( m_attributes && id > -1)
	{
		return(m_attributes->GetStringAttribute(id, str_attr));
	}
	return(0);
}    

int wxBuilder::GetIntAttribute(int id, int *i_attr)
{                 
	if( m_attributes && id > -1)
	{
		return(m_attributes->GetIntAttribute(id, i_attr));
	}
	return(0);
}

int wxBuilder::GetColorAttribute(int id, int *i_attr)
{                 
	if( m_attributes && id > -1)
	{
		return(m_attributes->GetColorAttribute(id, i_attr));
	}
	return(0);
}
// wx uses color indexes to make colors happen...
// int wxBuilder::GetPixelAttribute(int id, Pixel *pix_attr)
// {
//     if ( m_attributes && id > -1)
//     {
//         return m_attributes->GetPixelAttribute(id, pix_attr);
//     }
//     return 0;
// }

int wxBuilder::GetRectAttribute(int id, int** rect_attr)  
{
	if( m_attributes && id > -1)
	{
		return(m_attributes->GetRectAttribute(id, rect_attr));
	}
	return(0);
}    

AData* wxBuilder::DeleteAData(AData* attrData)
{
	if(attrData)
	{
		attrData->Zap();
		delete attrData;
		attrData = NULL;        
	}
	return(NULL);
}

AData* wxBuilder::SetAttribute( int id, AData* attribute, bool allowDuplicates)
{
	if(m_attributes)
	{
		AData *attrData = m_attributes->SetAttribute(new TaggedAttr( id, attribute), allowDuplicates);
		// if this is a simple type, then delete it here
		attrData = DeleteAData(attrData);
		return(attrData);
	}
	return(NULL);
}


////////////////////////////////////////////////////////////////////////////////////
// 
//          C A C H E  D I S P L A Y   G R O U P
// 
////////////////////////////////////////////////////////////////////////////////////
void CacheDisplayGroup::AddDisplayRow(int cache_row, int cache_start_col, int cache_end_col)
{
  m_row_array.Add(new CacheDisplayRow(cache_row, cache_start_col, cache_end_col));
}

void CacheDisplayGroup::SetGroupHeight(const wxArrayInt& groupHeight)
{
  m_column_heights = groupHeight;
}
bool CacheDisplayGroup::HasGroupHeight()
{
  return m_column_heights.GetCount() > 0;
}


bool CacheDisplayGroup::hasEntry(int col, int last_col, int row)
{
  int num_heights = m_column_heights.GetCount();
  for(int ii = col; ii < num_heights && ii <= last_col; ii++)
  {
    // MEM 2009-03-25 124325 shouldn't be >= as that gives us an extra display row we start at 0, so 
    // the >= is already considered
    if(m_column_heights[ii] > row )
    {
      // fprintf(stderr, "m_column_heights[%d] = %d >= row(%d)\n", ii, m_column_heights[ii],  row );
      return true;
    }
  }
  return false;
}
int CacheDisplayGroup::CalculateDisplayRows(int start_ss_row)
{
  // start from scratch
  releaseDisplayRows();

  bool done = false;
  int col = 0;
  int last_col = m_last_col_index;
  int remaining_col = m_column_heights.GetCount() - last_col - 1;

  m_ss_row_start = start_ss_row;

  while(!done)
  {
    int row = 0; //  MEM 2009-03-25 124325 no change here, but this is a count NOT an actual index

    // the row numbers are inclusive
    for(int cache_row = m_starting_row; cache_row <= m_ending_row; cache_row++, row++)
    {
      // go through the column ranges 
      if( hasEntry(col, last_col, row))
      {
        // add the rows necessary for each column with in this range
        AddDisplayRow(cache_row, col, last_col);
      }
    }

    done = remaining_col <= 0;
    col = last_col;
    int next_column_range = (m_last_col_index > remaining_col) ? remaining_col : m_last_col_index;
    last_col = col + next_column_range;
    remaining_col = m_column_heights.GetCount() - last_col - 1;
    row = 0;
  }
  int num_display_rows = m_row_array.GetCount();
  m_ss_row_end = m_ss_row_start + num_display_rows;
  return num_display_rows;
}

// this totally assumes we'll be doing this in order....
void CacheDisplayGroup::IncDisplayColumnHeight(int which_col)
{
  if(m_column_heights.GetCount() > which_col)
  {
    m_column_heights[which_col] = m_column_heights[which_col]+1;
  }
  else
  {
    m_column_heights.Add(1);
  }
}
void CacheDisplayGroup::DebugDump()
{
  int nrows = m_row_array.GetCount();
  fprintf(stderr, "   CacheDisplayGroup::DebugDump Group(%d) dsply rows(%d) cache(%d - %d) last_col(%d) col_heights(%zd)\n", 
 		  GroupId(), nrows, m_starting_row, m_ending_row, m_last_col_index, m_column_heights.GetCount()  );
  for(int row = 0; row < nrows; row++)
  {
    CacheDisplayRow * displayRow = m_row_array.Item(row);
    if(displayRow)
    {
     displayRow->DebugDump(row+m_ss_row_start);
    }
  }  
}

#ifdef UNUSED_IDE_LIB_CODE
int CacheDisplayGroup::GetDisplayColCount()
{
  return m_last_col_index;
}
#endif // UNUSED_IDE_LIB_CODE
int CacheDisplayGroup::GetDisplayRowCount()
{
  return m_row_array.GetCount();
}


bool CacheDisplayGroup::Contains(int ss_row)
{
  return (m_ss_row_start <= ss_row && ss_row < m_ss_row_end);
}

/**
 * CacheDisplayGroup::SSCoordsToCacheCoords converts the given row and column to where the cache
 * table coordinates. 
 * 
 * @param ss_row    Sheet or Tree row
 * @param ss_col    Sheet or Tree column
 * @param cache_row reference to the cache_row. On return, this is set to the row coordinate of the cache cell.
 * @param cache_col reference to the cache_col. On return, this is set to the col coordinate of the cache cell.However, if the column is beyond what is handled by this diplay row, then it returns -1.
 * 
 * @return bool True if both cache_row and cache_col are > -1.
 */
bool CacheDisplayGroup::SSCoordsToCacheCoords(int ss_row, int ss_col, int& cache_row, int& cache_col)
{
  if(Contains(ss_row))
  {
    int offset = ss_row - m_ss_row_start;
    CacheDisplayRow * displayRow = GetDisplayRowByIndex(offset);
    if(displayRow)
    {
      cache_row = displayRow->GetCacheRow();
      cache_col = displayRow->GetCacheCol(ss_col);
      return (cache_col >= 0 && cache_col >= 0);
    }
  }
  return false;
}

CacheDisplayRow * CacheDisplayGroup::GetDisplayRowByIndex(int index)
{
  if(index >= 0 && index < m_row_array.GetCount())
  {
    return m_row_array.Item(index);
  }
  return NULL;
}


// Despite what the documentation was saying, I see no evidence that the chain of wxObjArray's are
// destructed. -- thanks for the leak
void CacheDisplayGroup::releaseDisplayRows()
{
  int max_row = m_row_array.GetCount();
  for(int ii = 0; ii < max_row; ii++)
  {
    CacheDisplayRow* row = (CacheDisplayRow*)m_row_array.Item(0);
    m_row_array.RemoveAt(0); // don't have to advance the index as it smushes for us.
    if(row)
    {
      delete row;
    }
  }
  m_row_array.Empty();
}

////////////////////////////////////////////////////////////////////////////////////
// 
//                         C A C H E   D I S P L A Y  R O W 
// 
////////////////////////////////////////////////////////////////////////////////////
CacheDisplayRow::CacheDisplayRow(int cache_row, int cache_start_col, int cache_end_col)
: m_cache_row(cache_row), m_start_cache_col(cache_start_col), m_end_cache_col(cache_end_col)
{
}

int CacheDisplayRow::GetCacheCol(int ss_col) 
{ 
  if(ss_col == 0)
  {
    return ss_col;
  } 
  if(m_start_cache_col + ss_col > m_end_cache_col)
  {
    return -1;
  }
  return m_start_cache_col + ss_col;
}


void CacheDisplayRow::DebugDump(int row)
{
  fprintf(stderr, "      CacheDisplayRow::DebugDump group row %d displays cache row % d from column (%d to %d)\n", 
 		  row, m_cache_row,  m_start_cache_col, m_end_cache_col );

}


////////////////////////////////////////////////////////////////////////////////////
// 
//                         C A C H E  D I S P L A Y  W R A P P E R 
// 
////////////////////////////////////////////////////////////////////////////////////
void CacheDisplayWrapper::CalculateDisplay(int max_ss_col)
{
  // We have cached how tall all of the groups are. For each
  // group we need to build up the skeleton of where to find the
  // data based upon what we cached and the 
  int ngroups = GetNumGroups();
  m_num_rows = 0; // number of display rows;
  m_num_cols = max_ss_col; // number of columns

  for(int group = 0; group < ngroups; group++)
  {
    CacheDisplayGroup * pg = GetDisplayGroup(group);
    if(pg)
    {
      int start_ss_row = m_num_rows;
      m_num_rows += pg->CalculateDisplayRows(start_ss_row);
    }
  }  
}

// Despite what the documentation was saying, I see no evidence that the chain of wxObjArray's are
// destructed. -- thanks for the leak
void CacheDisplayWrapper::Flush() 
{
  int max_group = m_group_array.GetCount();
  for(int ii = 0; ii < max_group; ii++)
  {
    CacheDisplayGroup* group = (CacheDisplayGroup*)m_group_array.Item(0);
    m_group_array.RemoveAt(0); // don't have to advance the index as it smushes for us.
    if(group)
    {
      delete group;
    }
  }
  m_group_array.Empty();
}

/**
 * GetDisplayGroup gets the display group at the given index. It returns NULL if group is out of bounds.
 * 
 * @param group  index for the group to get.
 * 
 * @return Ptr to display group or NULL
 */
CacheDisplayGroup* CacheDisplayWrapper::GetDisplayGroup(int group)
{
  if(group < GetNumGroups())
  {
    return m_group_array.Item(group);
  }
  return NULL;
}

void CacheDisplayWrapper::DebugDump()
{
  int ngroups = m_group_array.GetCount();
  fprintf(stderr, "TestWrapper::DebugDump has %d groups  %d rows  %d cols\n",ngroups,
          m_num_rows, m_num_cols );
  for(int group = 0; group < ngroups; group++)
  {
    CacheDisplayGroup * pg = m_group_array.Item(group);
    if(pg)
    {
      pg->DebugDump();
    }
  }  

}

bool CacheDisplayWrapper::SSCoordsToCacheCoords(int ss_row, int ss_col, int& cache_row, int& cache_col)
{
  int ngroups = m_group_array.GetCount();
  for(int group = 0; group < ngroups; group++)
  {
    CacheDisplayGroup * pg = m_group_array.Item(group);
    if(pg && pg->Contains(ss_row))
    {
      return pg->SSCoordsToCacheCoords(ss_row, ss_col, cache_row, cache_col);
    }
  }  
  return false;
}


