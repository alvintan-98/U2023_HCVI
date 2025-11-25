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

#include <CacheTable.hxx>
#ifndef DO_SAUILIB
#include <ev_motif_common.hxx>
#endif

// CacheCell's are built by the application and placed into the CacheTable. When
// the cell's data is needed, the CacheCell is retrieved from the CacheTable and
// the CacheCell's sets and gets are used. By convention, the CacheCell's sets and
// gets are StoreCellXXX and FetchCellXXX respectively.


// b/c this doubles as the default CacheCell constructor, make sure you initialize everything
// first using the init function
CacheCell::CacheCell(AttributeArray *attrArray)
: m_cell_type(META_CELL), m_cmd_string(NULL), m_display_string(NULL),
m_style_flags(0), m_base_style(-1), m_display_mode((shDisplayMode)-1), m_bg_color((Pixel)-1), m_fg_color((Pixel)-1),
m_fg_font((Pixel)-1), m_style(NULL), m_alignment(-1), m_justification(-1),
m_marker_corner(-1),m_marker1_color((Pixel)-1),m_marker2_color((Pixel)-1),m_marker3_color((Pixel)-1),
m_marker2_draw(-1),m_marker3_draw(-1), m_control_color((Pixel)-1), m_border_mark_color((Pixel)-1),
m_top_shadow_color((Pixel)-1), m_bottom_shadow_color((Pixel)-1),
m_spare_str1(NULL), m_spare_str2(NULL),m_spare_1(0), m_spare_2(0)
{
    memset(m_text_location, 0, sizeof(m_text_location));
    if(attrArray)
    {
        const char * str_attr = NULL;
        int int_attr = -1;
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
        if(attrArray->GetIntAttribute(ATTR_BASE_STYLE, &m_base_style))
        {
        }
        if(attrArray->GetIntAttribute(ATTR_DISPLAY_MODE, &int_attr))  // MEM 2009-05-04 124564
        {
          switch (int_attr)
          {
            case SH_TEXT_MODE:
            case SH_GRAPHICS_MODE:
            case SH_MIXED_MODE:
            case SH_TOGGLE_BUTTON_MODE:
            case SH_COMBO_BOX_MODE:
            case SH_SPIN_BOX_MODE:
              m_display_mode = (shDisplayMode)int_attr;
              break;
          }
        }
        if(attrArray->GetIntAttribute(ATTR_STYLE_FLAGS, &m_style_flags))
        {
        }
        if(attrArray->GetPixelAttribute(ATTR_BG_COLOR, &m_bg_color))
        {
        }
        if(attrArray->GetPixelAttribute(ATTR_FG_COLOR, &m_fg_color))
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
        if(attrArray->GetPixelAttribute(ATTR_MARKER_1_COLOR, &m_marker1_color))
        {
        }
        if(attrArray->GetPixelAttribute(ATTR_MARKER_2_COLOR, &m_marker2_color))
        {
        }
        if(attrArray->GetPixelAttribute(ATTR_MARKER_3_COLOR, &m_marker3_color))
        {
        }
        if(attrArray->GetIntAttribute(ATTR_MARKER2_DRAW, &m_marker2_draw))
        {
        }
        if(attrArray->GetIntAttribute(ATTR_MARKER3_DRAW, &m_marker3_draw))
        {
        }
        if(attrArray->GetPixelAttribute(ATTR_CONTROL_COLOR, &m_control_color))
        {
        }
        if(attrArray->GetPixelAttribute(ATTR_BORDER_MARK_COLOR, &m_border_mark_color))
        {
        }
        if(attrArray->GetPixelAttribute(ATTR_TOP_SHADOW_COLOR, &m_top_shadow_color))
        {
        }
        if(attrArray->GetPixelAttribute(ATTR_BOTTOM_SHADOW_COLOR, &m_bottom_shadow_color))
        {
        }
        if(attrArray->GetIntAttribute(ATTR_SPARE_1, &m_spare_1))
        {
        }
        if(attrArray->GetIntAttribute(ATTR_SPARE_2, &m_spare_2))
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

        // create it and fill it in
        m_style = new SHStyleData(SH_STY_PLAIN);
        if(m_base_style != -1) m_style->changeBaseStyle(m_base_style);

        // yes, I noticed that this should automatically get set. However, that only happens when
        // you create the shstyledata. We don't, so make sure we update the display mode as well
        if(m_display_mode != -1) m_style->changeDisplayMode(m_display_mode); // MEM 2009-05-04 124564

        if(m_style_flags) m_style->setFlags (m_style_flags);
        if(m_bg_color != -1) m_style->changeBackground(m_bg_color);
        if(m_fg_color != -1) m_style->changeForeground(m_fg_color);
        if(m_justification != -1) m_style->changeTextJustify((shJustifyType)m_justification);
        if(m_alignment != -1)m_style->changeTextVertAlign((shAlignType)m_alignment);

        if(m_marker_corner!=-1)m_style->changeMarker1Corners(m_marker_corner);
        if(m_marker1_color!=-1)m_style->changeMarker1Color(m_marker1_color);
        if(m_marker2_color!=-1)m_style->changeMarker2Color(m_marker2_color);
   //     if(m_marker3_color!=-1)m_style->changeMarker3Color(m_marker3_color);
        if(m_marker2_draw!=-1)m_style->changeMarker2Display((shMarker2Display)m_marker2_draw);
   //     if(m_marker3_draw!=-1)m_style->changeMarker3Display((shMarker2Display)m_marker3_draw);

        if(m_control_color!=-1)m_style->changeControlColor(m_control_color);
        if(m_border_mark_color!=-1)m_style->changeBorderMarkColor(m_border_mark_color);
        if(m_top_shadow_color!=-1)m_style->changeTopShadowColor(m_top_shadow_color);
        if(m_bottom_shadow_color!=-1)m_style->changeBottomShadowColor(m_bottom_shadow_color);

        m_style->changeTextLocation( m_text_location[0]/* left */,  m_text_location[1] /* top */,
                                     m_text_location[2] /* right */,  m_text_location[3] /* bottom */ );
    }
}

CacheCell::~CacheCell()
{
    zap();
}
void  CacheCell::zap()
{
    this->zap_cache_cell();
}
void  CacheCell::zap_cache_cell()
{
    if(m_cmd_string)
    {
        delete [] m_cmd_string;  m_cmd_string = NULL;
    }
    if(m_display_string)
    {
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
    if(m_style)
    {
        delete m_style;
        m_style = NULL;
    }
}
const SHStyleData *CacheCell::FetchCellStyle()
{
    return(m_style);
}

const char * CacheCell::FetchCellString(ev_ExprDisplayMode mode)
{
    if(mode == ev_ShowExpr)
    {
        return(FetchCellCmdStr());
    }
    return(FetchCellDisplayStr());
}

void CacheCell::StoreCellCmdStr(const  char * str)
{
    if(m_cmd_string)
    {
        delete [] m_cmd_string; m_cmd_string = NULL;
    }
    m_cmd_string = SHStrDup(str);
}
void CacheCell::StoreCellDisplayStr( const char * str)
{
    if(m_display_string)
    {
        delete [] m_display_string; m_display_string = NULL;
    }
    m_display_string = SHStrDup(str);
}
ObjectCacheCell::ObjectCacheCell(AttributeArray* attrArray)
: CacheCell(attrArray), m_obj_exists(False),  m_obj_type(EV_NOTHING)
{
    m_cell_type = EV_OBJECT_CELL;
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
ObjectCacheCell::~ObjectCacheCell()
{
    zap();
}
void  ObjectCacheCell::zap()
{
    zap_cache_cell();
}
 void  ObjectCacheCell::zap_cache_cell()
{
    CacheCell::zap_cache_cell();
}

#ifndef DO_SAUILIB
ExprCacheCell::ExprCacheCell(AttributeArray* attrArray)
: CacheCell(attrArray)
{
    m_val_string = NULL;
    m_fundemental = (ExprFundementalType)0;
    m_tc.Reset();
    m_expr_exists = False;
    m_attr_set = False;
    m_is_param = False;

    m_cell_type = EV_EXPR_CELL;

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
            if(m_style && m_attr_set)
            {
                m_style->setFlags(SH_BORDER_MARK);
            }
        }
        if(attrArray->GetBoolAttribute(ATTR_IS_PARAM, (Boolean*)&m_is_param))
        {
        }
    }
}
ExprCacheCell::~ExprCacheCell()
{
    zap();
}
 void  ExprCacheCell::zap()
 {
    zap_cache_cell();
}
 void  ExprCacheCell::zap_cache_cell()
 {
    CacheCell::zap_cache_cell();
    if(m_val_string)
    {
        delete [] m_val_string;  m_val_string = NULL;
    }
}

void ExprCacheCell::StoreCellValueString(const char * string) // makes copy of string
{
    if(m_val_string)
    {
        delete [] m_val_string; m_val_string = NULL;
    }
    m_val_string = SHStrDup(string);
}
#endif

// CacheItem represents either a row or a column of cells
// depending upon the CacheTable's orientation.
CacheItem::CacheItem()
{
    init();
    // since we won't be growing this very wide, then keep the
    // increment small... see if this works ok
    set_grow_size(PTR_BASE_GROW);
}
void CacheItem::init()
{
    m_item_style = NULL;
    m_item_style_index = -1;
}
CacheItem::~CacheItem()
{
    ZapItem();
}
void CacheItem::SetItemStyle(const SHStyleData *style)
{
    if(m_item_style == NULL)
    {
        m_item_style = new SHStyleData(style);
    }
    else
    {
        *m_item_style = *style;
    }
}
// wrapper for the pointer_base get_index for maintainability
CacheCell * CacheItem::GetCell(int element)
{
    return(CacheCell*)get_index(element);
}
void CacheItem::SetCell(CacheCell * cell, int element)
{
    dealloc_cell(element);
    if(cell)
    {
        set_index( element, (void*)cell );
    }
}
void CacheItem::ZapItem()
{
    int last = get_array_length();
    for( int ii = 0; ii < last; ii++ )
    {
        dealloc_cell(ii);
    }
}
void CacheItem::dealloc_cell ( int element )
{
    CacheCell * cell = GetCell(element);
    if( cell )
    {
        delete cell;
        clear_index(element);
    }
}

CacheTable::CacheTable(CACHE_ORIENTATION orientation)
: m_orientation(orientation)
{
    // since we won't be growing this very wide, then keep the
    // increment small... see if this works ok
    set_grow_size(PTR_BASE_GROW);
}
CacheTable::~CacheTable()
{
    Zap();
}
// get the CacheCell from the address
CacheCell * CacheTable::GetCell(int ss_row, int ss_col)
{
    CacheCell * cell = NULL;
    int item = SSToItem(ss_row, ss_col);
    int element = SSToElement(ss_row, ss_col);

    CacheItem * it = (CacheItem*)get_item(item);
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
void CacheTable::SetCell(CacheCell * cell, int ss_row, int ss_col)
{
    int item = SSToItem(ss_row, ss_col);
    int element = SSToElement(ss_row, ss_col);

    CacheItem * it = get_item(item);
    if(it == NULL && cell)
    {
        // create the new row/column here
        set_index( item, (void*)new CacheItem() );
        it = get_item(item);
    }
    // now set the cell into the item
    if(it)
    {
        it->SetCell(cell, element);
    }
}
// wrapper for the pointer_base get_index for maintainability
CacheItem * CacheTable::get_item(int item)
{
    return(CacheItem*)get_index(item);
}
void CacheTable::dealloc_item( int item )
{
    CacheItem * it = get_item(item);
    if( it )
    {
        delete it;
        clear_index(item);
    }
}
void CacheTable::Zap()
{
    int last = get_array_length();
    for( int ii = 0; ii < last; ii++ )
    {
        dealloc_item(ii);
    }
}
void CacheTable::SetItemStyle(SHStyleData * style, int item)
{
    CacheItem * it = get_item(item);
    if( it == NULL && style)
    {
        // create the new row/column here
        set_index( item, (void*)new CacheItem() );
        it = get_item(item);
    }
    if( it )
    {
        it->SetItemStyle(style);
    }
}
void CacheTable::SetItemStyleIndex(int style_index, int item)
{
    CacheItem * it = get_item(item);
    if( it == NULL )
    {
        // create the new row/column here
        set_index( item, (void*)new CacheItem() );
        it = get_item(item);
    }
    if( it )
    {
        it->SetItemStyleIndex(style_index);
    }
}
const SHStyleData * CacheTable::GetItemStyle( int item )
{
    CacheItem * it = get_item(item);
    if( it )
    {
        return(it->GetItemStyle());
    }
    return(NULL);
}
int CacheTable::GetItemStyleIndex( int item )
{
    CacheItem * it = get_item(item);
    if( it )
    {
        return(it->GetItemStyleIndex());
    }
    return(-1);
}

// if this is row oriented, then the ss_row designates the CacheItem
// and ss_col designates the element in the CacheItem. Otherwise, it
// is the reverse.
int CacheTable::SSToItem(int ss_row, int ss_col)
{
    if(m_orientation == ROW_ORIENTATION) return(ss_row);
    return(ss_col);
}
// if this is row oriented, then the ss_row designates the CacheItem
// and ss_col designates the element in the CacheItem. Otherwise, it
// is the reverse.
int CacheTable::SSToElement(int ss_row, int ss_col)
{
    if(m_orientation == ROW_ORIENTATION) return(ss_col);
    return(ss_row);
}

/**     C A C H E B U I L D E R - builds the CacheCell based upon the attributes
 */

CacheCellWorker::CacheCellWorker(CACHE_BUILDER_FUNC funcptr)
: m_build_function(funcptr)
{
}

CacheCell * CacheCellWorker::run(AttributeArray * attributeArray)
{
    if(m_build_function && attributeArray)
    {
        CacheCell* cell = (*m_build_function)(attributeArray);

        return(cell);
    }
    return(NULL);
}

CacheCell * CacheCellBuilder::metaBuilder(AttributeArray * attrArray)
{
    CacheCell * cell = NULL;
    int builder_id = -1;
    int cell_id = -1;
    if(attrArray && attrArray->GetIntAttribute(ATTR_BUILDER_ID, &builder_id)
        && attrArray->GetIntAttribute(ATTR_CACHE_CELL, &cell_id))
    {
        if(builder_id == META_BUILDER && cell_id == META_CELL)
        {
            cell = new CacheCell(attrArray);
        }
    }
    return(cell);
}
CacheCell * CacheCellBuilder::objectBuilder(AttributeArray * attrArray)
{
    CacheCell * cell = NULL;
    int builder_id = -1;
    int cell_id = -1;
    if(attrArray && attrArray->GetIntAttribute(ATTR_BUILDER_ID, &builder_id)
        && attrArray->GetIntAttribute(ATTR_CACHE_CELL, &cell_id))
    {
        if(builder_id == OBJECT_BUILDER && cell_id == EV_OBJECT_CELL)
        {
            cell = new ObjectCacheCell(attrArray);
        }
    }
    return(cell);
}
CacheCell * CacheCellBuilder::exprBuilder(AttributeArray * attrArray)
{
    CacheCell * cell = NULL;
    int builder_id = -1;
    int cell_id = -1;
    if(attrArray && attrArray->GetIntAttribute(ATTR_BUILDER_ID, &builder_id)
        && attrArray->GetIntAttribute(ATTR_CACHE_CELL, &cell_id))
    {
        if(builder_id == EXPR_BUILDER && cell_id == EV_EXPR_CELL)
        {
#ifndef DO_SAUILIB
            cell = new ExprCacheCell(attrArray);
#endif
        }
    }
    return(cell);
}
CacheCellBuilder::CacheCellBuilder()
{
    m_num_builders = 3;
    if(m_num_builders)
    {
        m_builder_array = new CacheCellWorker*[m_num_builders];
        memset(m_builder_array, 0, sizeof(CacheCellWorker*) * m_num_builders);

        m_builder_array[0] = new CacheCellWorker(&metaBuilder);
        m_builder_array[1] = new CacheCellWorker(&objectBuilder);
        m_builder_array[2] = new CacheCellWorker(&exprBuilder);
    }
}

CacheCellBuilder::CacheCellBuilder(int num_builders, CACHE_BUILDER_FUNC* func_array)
: m_builder_array(NULL)
{
    m_num_builders = num_builders;
    if(m_num_builders && func_array)
    {
        m_builder_array = new CacheCellWorker*[m_num_builders];
        memset(m_builder_array, 0, sizeof(CacheCellWorker*) * m_num_builders);

        for(int ii = 0; ii < m_num_builders; ii++)
        {
            m_builder_array[ii] = new CacheCellWorker(func_array[ii]);
        }
    }
}

CacheCellBuilder::~CacheCellBuilder()
{
    if(m_attributes)
    {
        delete m_attributes;  // TaggedAttrs are deleted but the data * are not
        m_attributes = NULL;
    }
    if(m_num_builders && m_builder_array)
    {
        for(int ii = 0; ii < m_num_builders; ii++)
        {
            if(m_builder_array[ii] != NULL) delete m_builder_array[ii];
        }
        delete [] m_builder_array;
    }
}


void CacheCellBuilder::DebugDump()
{
    fprintf( stderr, "CacheCellBuilder::DebugDump - \n");
    fprintf( stderr, "\tNumAttributes = %d\n", m_attributes?m_attributes->NumAttributes():0);
}
CacheCell *CacheCellBuilder::MakeCacheCell()
{
    // iterate through the builders. First one to return a cache cell wins
    if(m_attributes && m_builder_array)
    {
        for(int ii = 0; ii < m_num_builders; ii++)
        {
            if(m_builder_array[ii])
            {
                CacheCell * cell = m_builder_array[ii]->run(m_attributes);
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

#ifndef DO_SAUILIB
// convenience function which is encouraged.
void CacheCellBuilder::FishExpr(Expr * ee, ev_ExprDisplayMode mode, ev_SiteNumber)
{
    if(ee && m_attributes )
    {
        SetAttribute(ATTR_EXPR_EXISTS, new BoolAData(True));

        // reduce the number of times we touch the expression as much as possible
        // incase there is an error in the parsing of the expression. By doing
        // it this way, we reduce to 2 or 3 calls to the DisplayCell
        const char * display_string = ee->DisplayCell(mode);
        const char * cmd_string = display_string;
        const char * val_string = display_string;

        if(mode != ev_ShowExpr)
        {
            cmd_string = ee->DisplayCell(ev_ShowExpr);
        }
        if(mode != ev_ShowValue)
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
	TransCounter64 tc = ee->GetTransactionCount();
        SetAttribute(ATTR_EXPR_TC, new Int64AData(tc.GetInt64()));
        SetAttribute(ATTR_EXPR_FUND, new IntAData(ee->GetFundementalType()));
        SetAttribute(ATTR_EXPR_ATT_SET, new BoolAData(ee->IsAttributeSet()));

        if( cmd_string != NULL && evm_is_spec_param((char*)cmd_string) )
        {
            SetAttribute(ATTR_IS_PARAM, new BoolAData(True));
        }
    }
}
#endif

SheetAdapter::SheetAdapter(CACHE_ORIENTATION orientation)
{
    m_cacheTable = new CacheTable(orientation);
}

SheetAdapter::~SheetAdapter()
{
    if(m_cacheTable)
    {
        delete m_cacheTable;
        m_cacheTable = NULL;
    }
}
void SheetAdapter::ZapRow(int row, int fromCol, int toCol)
{
    // figure out what order
    int startCol = (fromCol < toCol) ?fromCol : toCol;
    int endCol = (fromCol < toCol) ? toCol : fromCol;

    for(int col = startCol; col < endCol; col++)
    {
        ZapCell(row, col);
    }
}

