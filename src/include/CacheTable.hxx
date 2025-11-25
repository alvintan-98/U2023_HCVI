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

#ifndef CACHE_TABLE_HXX
#define CACHE_TABLE_HXX




#include <ev_tree.hxx>
#include <TagAttribute.hxx>

#ifndef DO_SAUILIB
#include <Mid.hxx>
#else
#endif


#ifndef __WXGTK__
// 116488 these are technologies that dont exist when using wxWidgets in UTL

#else
// make some fake things in the wx environment
typedef unsigned long Pixel;
typedef char Boolean;
#endif

enum BUILDER_ID {
    META_BUILDER = 0,
    OBJECT_BUILDER,
    EXPR_BUILDER
};

enum CACHE_ORIENTATION {
    ROW_ORIENTATION = 0,
    COL_ORIENTATION
};

enum CACHE_CELL_TYPE {
    META_CELL = 0,
    EV_OBJECT_CELL,
    EV_EXPR_CELL
};

#ifndef __WXGTK__
// 116488 these are technologies that dont exist when using  wxWidgets in UTL

class CacheCell;
// the builder takes in an attribute array and walks th
typedef  CacheCell* (*CACHE_BUILDER_FUNC)(AttributeArray *);

class CacheCellWorker {
    public:
        CACHE_BUILDER_FUNC m_build_function;
        CacheCellWorker(CACHE_BUILDER_FUNC funcptr);
        ~CacheCellWorker() {};

        CacheCell * run(AttributeArray * attrs);
};

class CacheCellBuilder : public Builder {

  int m_num_builders;
  CacheCellWorker ** m_builder_array;

  protected:

  public:
    CacheCellBuilder();
    CacheCellBuilder(int num_builders, CACHE_BUILDER_FUNC* builder_list ); // allocate the number of builder types
    ~CacheCellBuilder();

    void AddBuilder(CacheCellWorker *);

    virtual CacheCell * MakeCacheCell(); // iterates through the builders
#ifndef DO_SAUILIB
    virtual void FishExpr(Expr * ee, ev_ExprDisplayMode mode = ev_ShowValue, ev_SiteNumber site = 1);
#endif
    static CacheCell * metaBuilder( AttributeArray * attrArray );
    static CacheCell * objectBuilder( AttributeArray * attrArray );
    static CacheCell * exprBuilder( AttributeArray * attrArray );

    virtual void DebugDump();
};

class CacheCell
{
    protected:
        int m_cell_type; // Meta, ev Object, expr
        SHStyleData * m_style;

        char * m_display_string;
        char * m_cmd_string;

        int m_style_flags;
        int m_base_style;
        shDisplayMode m_display_mode; // MEM 2009-05-04 124564
        Pixel m_bg_color;
        Pixel m_fg_color;
        Pixel m_fg_font;
        int m_text_location[4];
        int m_alignment;
        int m_justification;
        int m_marker_corner,m_marker2_draw,m_marker3_draw;
        int m_spare_1, m_spare_2;
        char *m_spare_str1;
        char *m_spare_str2;
        Pixel m_marker1_color,m_marker2_color,m_marker3_color, m_control_color, m_border_mark_color,
            m_top_shadow_color, m_bottom_shadow_color;

        int m_time_stamp; // placeholder for aging of cache.

    public:
    CacheCell(AttributeArray *attrArray);
    virtual ~CacheCell();

    virtual int GetSpare1() {return m_spare_1;}
    virtual int GetSpare2() {return m_spare_2;}

    virtual char* GetSpareString1() {return m_spare_str1;}
    virtual char* GetSpareString2() {return m_spare_str2;}

    virtual int FetchCellCacheType() {return m_cell_type;}
    virtual const char * FetchCellDisplayStr() { return m_display_string;}
    virtual const char * FetchCellCmdStr() { return m_cmd_string; }
    virtual const char * FetchCellString(ev_ExprDisplayMode mode);
    virtual const SHStyleData *FetchCellStyle();
    virtual void StoreCellDisplayStr( const char * str );// makes copy of string
    virtual void StoreCellCmdStr( const char * str );// makes copy of string

    void zap_cache_cell();
    virtual void zap();
};

class ObjectCacheCell : public CacheCell
{
    protected:
        ev_type m_obj_type;
        Boolean m_obj_exists;

    public:
    ObjectCacheCell(AttributeArray* attrArray);
    virtual ~ObjectCacheCell();
    virtual ev_type FetchEvObjType() {return m_obj_type;}
    virtual Boolean FetchObjectExists() {return m_obj_exists;}

    void zap_cache_cell();
    virtual void zap();
};

#ifndef DO_SAUILIB
class ExprCacheCell : public CacheCell
{
    protected:
        ExprFundementalType m_fundemental;
        char * m_val_string;
        Boolean m_expr_exists;
        Boolean m_attr_set;
        Boolean m_is_param;

        TransCounter64 m_tc;

    public:
    ExprCacheCell(AttributeArray* attrArray);
    virtual ~ExprCacheCell();

    virtual ExprFundementalType FetchCellExprFund() { return m_fundemental;}
    virtual Boolean FetchCellIsParam() { return m_is_param; }

    virtual Boolean FetchCellExprExists() {return m_expr_exists;}
    virtual void StoreCellExprExists(Boolean exists) { m_expr_exists = exists;}

    virtual Boolean FetchCellAttrSet() {return m_attr_set;}
    virtual void StoreCellAttrSet(Boolean set) { m_attr_set = set;}

    virtual TransCounter64 FetchCellTC() {return m_tc;}
    virtual void StoreCellTC( int64 tc ) { m_tc = TransCounter64(tc);}

    virtual const char * FetchCellValueString() {return m_val_string;}
    virtual void StoreCellValueString(const char * string); // makes copy of string

    void zap_cache_cell();
    virtual void zap();
};

#endif
// CacheItem represents a single set of cells. Depending upon table orientation, those
// cells are either a row of cells going across in columns
class CacheItem : public pointer_base
{
    SHStyleData * m_item_style;
    int           m_item_style_index;

    virtual void dealloc_cell ( int item );

    virtual void init();// default initializer. All fields must be initialized to safe values.
    public:

    CacheItem();
    ~CacheItem();

    virtual CacheCell * GetCell(int item);
    virtual void SetCell(CacheCell * cell, int item); // cell==NULL deletes current cell, it owns cell now
    virtual void ZapItem();     // deletes all cells in the item

    virtual void SetItemStyle(const SHStyleData *style);
    virtual void SetItemStyleIndex(int style_index) {m_item_style_index = style_index;}
    virtual const SHStyleData * GetItemStyle() { return m_item_style; }
    virtual int GetItemStyleIndex( ) { return m_item_style_index; }
};


// CacheTable represents either a row oriented or column oriented table of cache cells.
// That is it is an array of rows or columns. All accesses should use the spreadsheet's
// row and columns. Based upon the orientation, the table will convert to element and item
// where item is either the row of cells or column of cells. Element specifies the particular
// cell in the item.  -- thanks eclipse. Note that the cells are lazily filled meaning not
// until asked for it.
class CacheTable : public pointer_base
{
    CACHE_ORIENTATION m_orientation;

    virtual CacheItem * get_item(int item);
    virtual void dealloc_item( int item );

    virtual int SSToElement(int ss_row, int ss_col); // get the element number based on orientation
    virtual int SSToItem(int ss_row, int ss_col); // get the item number based on orientation

    public:

    CacheTable(CACHE_ORIENTATION orientation = ROW_ORIENTATION);
    ~CacheTable();

    virtual CACHE_ORIENTATION GetOrientation() { return m_orientation;} // not sure why you would need this
                                                                        // publicly know,but in case
    virtual CacheCell * GetCell(int ss_row, int ss_col);
    virtual void SetCell(CacheCell * cell, int ss_row, int ss_col);

    // These functions require knowledge of what the orientation of your table is. The
    // set of cells represented by the CacheItem can have a style or style index which
    // can be stored and fetched as your application sees fit
    virtual void SetItemStyle(SHStyleData * style, int item);
    virtual void SetItemStyleIndex(int style_index, int item);
    virtual const SHStyleData * GetItemStyle( int item ); // NULL if not found
    virtual int GetItemStyleIndex( int item ); // -1 if not found

    virtual void Zap(); // zap everything
    virtual void ZapCell(int ss_row, int ss_col) { SetCell(NULL, ss_row, ss_col);}
};
#endif // wxgtk - utl


#ifndef __WXGTK__
// these are technologies that dont exist when using  wxWidgets in UTL

// one to one mapping to the cachetable
class SheetAdapter
{
    protected:
      CacheTable       *m_cacheTable;

    public:

    SheetAdapter(CACHE_ORIENTATION orientation = ROW_ORIENTATION);

    virtual ~SheetAdapter();

    virtual int SSRowToCache(int ss_row)
            { return ss_row;}
    virtual int SSColToCache(int ss_col)
            { return ss_col;}

    virtual CACHE_ORIENTATION GetOrientation()
            { return m_cacheTable->GetOrientation();}
    virtual CacheCell * GetCell(int ss_row, int ss_col)
            { return m_cacheTable->GetCell(SSRowToCache(ss_row), SSColToCache(ss_col));}
    virtual void SetCell(CacheCell * cell, int ss_row, int ss_col)
            {m_cacheTable->SetCell(cell, SSRowToCache(ss_row), SSColToCache(ss_col));}

    virtual void Zap()
            { m_cacheTable->Zap();} // zap everything
    virtual void ZapCell(int ss_row, int ss_col)
            {SetCell(NULL, ss_row, ss_col);}

    /// convenience function to zap all cells on a row from column to column
    virtual void ZapRow(int row, int fromCol, int toCol);
};


#endif

#endif // CACHE_TABLE_HXX
