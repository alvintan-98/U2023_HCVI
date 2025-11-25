////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 2007 by LTX                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#ifndef _SHEET_FRAMES_HXX_
#define _SHEET_FRAMES_HXX_

// supports embedded spreadsheets in the GDT block diagram 2007-11-303 MEM
// This file is for Sheet controls used in the Graphical Debug Tool

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <X11/Intrinsic.h>
#include <Xm/Xm.h>
#include <tool_frames.hxx>

#ifndef EVO_GDT_HXX
#endif

class GdtSheetControl;

class GdtSheetPropertyRowNode 
{
protected:
    int m_obj_row;
public:
    GdtSheetPropertyRowNode( int obj_row) { m_obj_row = obj_row;}
    ~GdtSheetPropertyRowNode(){}

    int GetObjRow() {return m_obj_row;}
};

/// pretty basic, some what non-dynamic class to map the ss row numbers to the object row numbers
class GdtSheetPropertyModel : public pointer_base
{
protected:
    int m_num_cols;
    void add_row_node(int row_id);
    void remove_row_node(int row_index);
    GdtSheetPropertyRowNode * get_row_node(int row_index);

public:
    GdtSheetPropertyModel(int num_cols);
    ~GdtSheetPropertyModel();

    int get_num_rows();
    int get_num_cols() {return m_num_cols;}

    int GetObjRow(int row_index);
    int GetObjCol(int col_index){return col_index;} // this is for completeness only at this time.

    friend class GdtSheetControl;
};

class GdtSheetControlAdapter : public SheetAdapter
{
    public:
        GdtSheetControlAdapter(){}
        ~GdtSheetControlAdapter() {}
};


/// uses passed in gcm which assumes GCM_FONT and tool colors have been initialized. Additionally,
/// requires that the gcm have a m_heading_color index which is also passed in.
class GdtSheetControl : public SpreadsheetInterface
{
    GdtSheetControlAdapter * m_adapter;
    Gcm*                    _gcm;
    int                     m_index;
    int                     m_prop_num;

    GdtSheetPropertyModel  * m_model;
    gdt_tree_house *       _gdttree;
    
protected:

    /**
     * Build the individual cell to put in the cache
     * @param ss_row
     * @param ss_col
     */
    virtual void makeCell(int ss_row, int ss_col);

    /**
     * given the bits sent in, determine the background color to be
     * returned.
     * 
     * 
     * @return Boolean False if no color change is needed, otherwise
     *         True
     */
    virtual Boolean getBgColor(unsigned int , Pixel*);

    /**
      * given the bits sent in, determine the foreground color to be
      * returned.
      * 
      * 
      * @return Boolean False if no color change is needed, otherwise
      *         True
      */
    virtual Boolean getFgColor(unsigned int , Pixel*);

    /**
     * Sets the current property being viewed. Doesn't update
     * anything
     */
    virtual void setPropertyRef(gdt_tree_house *gdttree, int index, int propnum) 
                {_gdttree = gdttree; m_index = index;m_prop_num=propnum;}

    /**
     * Delete any currently existing property map and create a new
     * one based upon the currently set GDTPropertyRef
     */
    virtual void makeMap(int num_rows, int num_cols);

    /**
     * return the cell's string
     * @param ss_row
     * @param ss_col
     * 
     * @return const char*
     */
    const char * getCellText(int ss_row, int ss_col);

    /**
     * 
     * @return gdt_tree_house*
     */
    gdt_tree_house * GetTreeHouse() {return _gdttree;}

public:

    GdtSheetControl(Gcm*  global_gcm);
    ~GdtSheetControl();

    /**
     * Returns the current property num being viewed.
     * which might be -1
     */
    int GetPropertyNum() {return m_prop_num;}

    /**
     * Returns the current property index being viewed.
     * which might be -1
     * 
     * @return int
     */
    int GetPropertyIndex() { return m_index;}
    /**
     * Recalculates the dimension of the spreadsheet. zaps the cache
     * and prepares for redraw. Doesn't actually do the redraw
     * 
     * @param suppressRedraw
     * 
     * @return -- True if resize was performed
     */
    Boolean SetObject(gdt_tree_house * gdttree, int index, int propnum, int num_rows, int num_cols);

    /**
     * zaps the sheet's cache
     */
    virtual void Zap();

    /**
     * Zap the sheet's cache and redraw if suppressRedraw is False
     * 
     * @param suppressRedraw -- if false, then redraw, else suppress
     *                       the redraw.
     */
    virtual void FlushContents(Boolean suppressRedraw = False);
            
    // returns the number of rows in the object. returns 0 if no
    // object found. 
    virtual int GetNumOfObjectRows();

    // returns the number of columns in the object. returns 0 if no
    // object found;
    virtual int GetNumOfObjectCols();

    virtual int GetNumOfDisplayRows();
    virtual int GetNumOfDisplayCols();

    virtual void FetchCellStyle(int row, int col, SHStyleData *style);
    virtual char * FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp);
    virtual Boolean StoreCellText(int row, int col, const char *text, Boolean isCellOp, SHUndoEvent *undo);

#if 0

    virtual void SetBestGuessColWidths();

#endif
};


#endif // _SHEET_FRAMES_HXX_

