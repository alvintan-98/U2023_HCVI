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

// supports embedded spreadsheets in the GDT block diagram 2007-11-30 MEM

#include <Xm/ScrollBar.h>
#include <Xm/ScrolledW.h>
#include <Xm/CascadeB.h>
#include <Xm/MainW.h>
#include <Xm/Separator.h>
#include <Xm/Text.h>
#include <Xm/Form.h>
#include <Xm/Label.h>
#include <Xm/ToggleB.h>
#include <Xm/TextF.h>
#include <Xm/DialogS.h>
#include <Xm/RowColumn.h>

#include <sheet_frames.hxx>
#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <Xm/Xm.h>
extern Pixel evm_color_active, evm_color_ro, evm_color_app; 
extern Pixel evm_color_bg, evm_color_fg, evm_color1, evm_color2, evm_color3, evm_color4, evm_color5;


void GdtSheetPropertyModel::add_row_node(int row_id)
{
    append_tail(new GdtSheetPropertyRowNode(row_id));
}
void GdtSheetPropertyModel::remove_row_node(int row_index)
{
    GdtSheetPropertyRowNode * node = get_row_node(row_index);
    if(node)
    {
        delete node;
        clear_index(row_index);
    }
}
GdtSheetPropertyRowNode * GdtSheetPropertyModel::get_row_node(int row_index)
{
   return (GdtSheetPropertyRowNode *)get_index(row_index);
}
GdtSheetPropertyModel::GdtSheetPropertyModel(int num_cols)
: m_num_cols(num_cols)
{
}
GdtSheetPropertyModel::~GdtSheetPropertyModel()
{
    int num_rows = get_num_rows();
    for(int rr = 0; rr < num_rows; rr++)
    {
        remove_row_node(rr);
    }
}

int GdtSheetPropertyModel::GetObjRow(int row_index)
{
    GdtSheetPropertyRowNode * node = get_row_node(row_index);
    if(node)
    {
        return node->GetObjRow();
    }
    return -1;
}

int GdtSheetPropertyModel::get_num_rows()
{
    return get_non_null();
}


/**
 * Recalculates the dimension of the spreadsheet. zaps the cache
 * and prepares for redraw. Doesn't actually do the redraw
 * 
 * @param GDTPropertyRef pointer to the represented property or
 *                       NULL
 * 
 * @return -- True if resize was performed
 */
Boolean GdtSheetControl::SetObject(gdt_tree_house *gdttree, int index, int propnum, int num_rows, int num_cols)
{
    int old_num_rows = NRows();
    int old_num_cols = NCols();
    
    setPropertyRef(gdttree, index, propnum);
    Zap();

    makeMap(num_rows, num_cols);

    num_rows = m_model->get_num_rows();
    num_cols = m_model->get_num_cols();

    SetDimensions(num_rows, num_cols);

    return (num_rows != old_num_rows || num_cols != old_num_cols);
}

/**
 * Zap the sheet's cache and redraw if suppressRedraw is False
 * 
 * @param suppressRedraw -- if false, then redraw, else suppress
 *                       the redraw.
 */
void GdtSheetControl::FlushContents(Boolean suppressRedraw)
{
    Zap();

    if(!suppressRedraw)
    {
        RedrawAll();
    }
}
int GdtSheetControl::GetNumOfObjectRows() 
{ 
    if(m_model)
    {
        return m_model->get_num_rows();
    }
    return 0; 
}

int GdtSheetControl::GetNumOfObjectCols() 
{ 
    if(m_model)
    {
        return m_model->get_num_cols();
    }
    return 0; 
}

int GdtSheetControl::GetNumOfDisplayRows() { return GetNumOfObjectRows();}
int GdtSheetControl::GetNumOfDisplayCols() { return GetNumOfObjectCols();}

void GdtSheetControl::Zap()
{
    m_adapter->Zap();
}


void GdtSheetControl::makeMap(int num_rows, int num_cols)
{
    if(m_model)
    {
        delete m_model;
    }

    m_model = new GdtSheetPropertyModel(num_cols);

    for(int rr = 0; rr < num_rows; rr++)
    {
        m_model->add_row_node(rr);
    }
}

Boolean GdtSheetControl::getBgColor(unsigned int color_mask, Pixel*newColor)
{
    Boolean changedColor = True;

    switch ( color_mask)
    {
      case 0:
         *newColor = evm_color_bg;
      break;
      case 1:
        *newColor = evm_color1;
      break;
      case 2:
        *newColor = evm_color2;
      break;
      case 3:
        *newColor = evm_color3;
      break;
      case 4:
        *newColor = evm_color4;
      break;
      case 5:
         *newColor = evm_color5;
       break;
      default:
        changedColor = False;
        break;
     }
    return changedColor;
}



Boolean GdtSheetControl::getFgColor(unsigned int color_mask, Pixel*newColor)
{
    Boolean changedColor = True;

    switch ( color_mask)
    {
      case 0:
         *newColor = evm_color_fg;
      break;
      case 1:
        *newColor = evm_color1;
      break;
      case 2:
        *newColor = evm_color2;
      break;
      case 3:
        *newColor = evm_color3;
      break;
      case 4:
        *newColor = evm_color4;
      break;
      case 5:
         *newColor = evm_color5;
       break;
      default:
        changedColor = False;
        break;
     }
    return changedColor;
}

void GdtSheetControl::makeCell(int ss_row, int ss_col)
{
    if(  m_adapter == NULL || m_model == NULL){return;}
    GdtTableCell gtc;
    gtc.Zap();

    int propn = GetPropertyNum();
    int iindex = GetPropertyIndex();
    gdt_tree_house * treeHouse = GetTreeHouse();

    TR_DEBUG5( OPERATOR_TOOL, BIT_16,0, "GdtSheetControl::makeCell (%d,%d) tree 0x%X, prop %d, iindex %d",
	       ss_row, ss_col,treeHouse, propn, iindex );
    
    
    if(propn < 0 || iindex < 0 || treeHouse == NULL){return;}

    // obj_row could == -1 !
    int obj_row = m_model->GetObjRow(ss_row);
    int obj_col = m_model->GetObjCol(ss_col);
    if(obj_row == -1 || obj_col == -1){return;}

    SharedMemory::lock shmLock;

    CacheCellBuilder builder;

    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));  

    // cell attributes
    const char * cell_string = treeHouse->read_string(iindex, propn, obj_row, obj_col );
    builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(cell_string)));
    builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(cell_string)));

    gtc.SetBits(treeHouse->read_attr(iindex, propn, obj_row, obj_col ));

    // base style and style flags
    if(gtc.GetHeader())
    {
        // baseStyle
        builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(SH_STY_COL_HEADING));
    }
    else if(gtc.GetReadOnly()|| gtc.GetEmpty())
    {
        builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_READ_ONLY));
    }

    // if this is a combo, then override the base style
    if(gtc.GetEnumIndex() != GDTC_ENUMNONE)
    {
        builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(SH_STY_COMBO_BOX));
        builder.SetAttribute(ATTR_SPARE_1, new IntAData(gtc.GetEnumIndex()));
    }

    Pixel newColor = 0;

    // back ground color
    if(gtc.GetApplied())
    {
      if (!gtc.GetHeader()) // dont set apply color on header even if apply is set.
        builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(evm_color_app));        
    }
    else if(gtc.GetReadOnly())
    {
        builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(evm_color_ro));        
    }
    else if( getBgColor(gtc.GetBackground(), &newColor))
    {
        builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));        
    }

    // foreground color
    if(getFgColor(gtc.GetForeground(), &newColor))
    {
        builder.SetAttribute(ATTR_FG_COLOR,new PixelAData(newColor));        
    }

    CacheCell * cell = builder.MakeCacheCell();
    if( cell )
    {
        m_adapter->SetCell(cell, ss_row, ss_col);
    }
}

GdtSheetControl::GdtSheetControl(Gcm*  global_gcm)
: _gcm(global_gcm), m_index(-1), m_prop_num(-1), _gdttree(NULL), m_model(NULL)
{
    m_adapter = new GdtSheetControlAdapter();

    SetDimensions(1,1);
  
    SetRowHeading( SH_NO_HEADING );
    ScrollHorizontally(0);
    SetColHeading( SH_NO_HEADING );
    makeMap(1,1);
}

GdtSheetControl::~GdtSheetControl()
{
    if(m_adapter)
    {
        delete m_adapter;
        m_adapter = NULL;
    }
}
void GdtSheetControl::FetchCellStyle(int ss_row, int ss_col, SHStyleData *style)
{
    style->baseStyle = SH_STY_PLAIN; // start by setting the default style

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    if( cell == NULL )
    {
        // make cell here since we're doing lazy caching
        makeCell(ss_row, ss_col);

        // see if we can get it now
        cell = m_adapter->GetCell(ss_row, ss_col);
    }
    if( cell )
    {
        const SHStyleData * cell_style = cell->FetchCellStyle();
        if( cell_style )
        {
            *style = *cell_style;

            if(cell->GetSpare1())
            {
                int combo_enum = cell->GetSpare1();
                
            }
        }
    }
}

const char * GdtSheetControl::getCellText(int ss_row, int ss_col)
{
    CacheCell * cell = NULL;
    cell = m_adapter->GetCell(ss_row, ss_col);
    if( cell == NULL )
    {
        // make cell here since we're doing lazy caching
        makeCell(ss_row, ss_col);

        // see if we can get it now
        cell = m_adapter->GetCell(ss_row, ss_col);
    }
    if( cell )
    {
        return(cell->FetchCellString(ev_ShowValue));
    }
    return(NULL);
}

char * GdtSheetControl::FetchCellText(int ss_row, int ss_col, Boolean, Boolean)
{
    return (SHStrDup(getCellText(ss_row, ss_col)));
}
#if 0
void GdtSheetControl::SetBestGuessColWidths()
{
    int num_rows = NRows();
    int num_cols = NCols();

    int * minWidths = new int[num_cols+1];
    memset(minWidths, 0, sizeof(int)*(num_cols+1));

    for(int cc = 0; cc < num_cols; cc++  )
    {
        if(cc == 0 || cc == 2)
        {
            minWidths[cc] = 30;
            continue;
        }

        int textWidth = 45;// by default I'm not going smaller than this
        for(int rr = 1; rr < num_rows; rr++)
        {
            int rowWidth = -1;
            int left= 0, top=0, right=0, bottom=0;
            if(GetCellLocation(rr, cc, left, top, right, bottom))
            {
                SHStyleData style;
                style.baseStyle = SH_STY_PLAIN;
                GetCellStyleData(rr, cc, &style);

                const char* text = getCellText(rr, cc);
                if(text)
                {
                    // give a couple of pixels for space
                    rowWidth = XTextWidth(style.font, text, strlen(text))+2;
                }
                textWidth = max(rowWidth,textWidth);
            }
        }
        minWidths[cc] = textWidth;
    }
    SetColMinWidths((const int*)minWidths, True, 0,INT_MAX, False,True);
}

#endif


Boolean GdtSheetControl::StoreCellText( int ss_row, int ss_col, const char *text,
                                   Boolean, SHUndoEvent *)
{
    bool isSuccess = false;
    const char *got = getCellText(ss_row, ss_col ); 
    if( got == NULL && text && strlen(text) == 0 ) // object string is NULL, 
    {
        return(True); // and the entered string == "", just return, dont tell the object
    }

    if(  ( got && got[0] != '\0') && ( text && text[0] != '\0') ) // both got and text 
    {   //have contents, current and new equal contents
        if( strcmp ( got, text ) == 0 ) {
            return(True); // just return, there is no change, do not tell the object.
        }
    }

    // copy the got string b/c we're about to blast it
#if 0
    char * safe_got = SHStrDup(got);
    int groupId = 0;
    const char *label = NULL;
    if(doEvent)
    {
        groupId = doEvent->GetGroupId();
        label = doEvent->GetLabel();
        if(label == LABEL_WITH_CONTENT) { 
            label = NULL;
        }
    }
    if(groupId == 0 && undoList){
        groupId = undoList->GetUndoGroupID();
    }
#endif

    SharedMemory::lock shmLock;

    if(  m_adapter == NULL || m_model == NULL){return True;}

    int propn = GetPropertyNum();
    int iindex = GetPropertyIndex();
    gdt_tree_house * treeHouse = GetTreeHouse();
    if(propn < 0 || iindex < 0 || treeHouse == NULL){return True;}

    // obj_row could == -1 !
    int obj_row = m_model->GetObjRow(ss_row);
    int obj_col = m_model->GetObjCol(ss_col);
    if(obj_row == -1 || obj_col == -1){return True;}

    treeHouse->write_string(iindex, propn, text, obj_row, obj_col );
    m_adapter->ZapCell(ss_row, ss_col);

#if 0
    delete [] safe_got;
    safe_got = NULL;
#endif

    return True;
}

