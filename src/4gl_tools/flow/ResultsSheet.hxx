////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////

#ifndef _RESULTSSHEET_HXX_
#define _RESULTSSHEET_HXX_

#include <stdio.h>
#include <stdlib.h>

#ifndef _Xm_h
#include <Xm/Xm.h>
#endif
#ifndef SYMTAB_HXX
#endif
#ifndef MOTIF_EDITOR_WORKS_HXX
#include <MotifEditorworks.hxx>
#endif
#ifndef Spreadsheet_HXX
#endif
#ifndef EVM_MULTIMENU_HXX
#endif
#ifndef _gcm_enh_hxx_
#endif


#ifndef _spec_finder_hxx_
#endif

#include "CalObjectDlog.hxx"

#include "4gl/privacy_wrappers/Wrap_EVO_SubFlow.h"

#define MAX_UNDO_LABEL_LEN 25

class    ViewSheetAdapter : public SheetAdapter
{
    public:
        ViewSheetAdapter();
        ~ViewSheetAdapter();

        virtual int SSRowToView(int ss_row)  { return ss_row;}
		virtual void ZapRow(int ss_row, int from_col, int to_col);

};


//******************************************************************************
//
//      E   D   I   T      S   H   E   E   T
//
//******************************************************************************
class EditorSSheet : public SpreadsheetInterface
{
    //private:

    protected:
        int m_lastClick;
        int m_clickRow;
        int m_clickCol;
        int m_freeze_col;

        // BSB. Use this flag to allow paste for cells if needed
        Boolean m_bEnablePaste;

        evm_multimenu * m_popup_menu;
        TransCounter64  m_last_system_tc;
        Gcm*            _gcm;

        // derived class can specify a special paste handler
        SHPasteHandler * m_paste_handler;

        int m_setRow; // last successful row sent to StoreCellText for enterUndoOperation
        int m_setCol;// last successful col sent to StoreCellText for enterUndoOperation

        // returns the object or NULL
        virtual BaseSymbol *getCellObject(int row, int col) =0;
        virtual Expr * getCellExpr( int ss_row, int ss_col )
                            {return NULL;};

        virtual evm_multimenu * create_popup_menu() = 0;

        virtual void setMinFreezeCol(int col) {m_freeze_col = col;}

        // get the text of the object or NULL
        virtual const char* getCellObjectText(int row, int col, ev_ExprDisplayMode displayMode,
                                              Boolean autoCreateOK = True) =0;

        // sets the text into the object cell. returns True if successful,
        // false otherwise.
        virtual Boolean storeCellText( int row, int col, const char *text,
                                       Boolean isCellOp, SHUndoEvent * doEvent=NULL)
                                        {return True;}

        // returns True if the cell has been clicked on again
        // within the double click time
        virtual Boolean is_double_click(int row, int col, Time currentTime);

        // allow derived classes to update their internal data structures based on
        // the current m_object_holder.
        virtual Boolean calculate_internals() {return False;};

        // redraw a cell if it has an expression with a tc > old system tc
        virtual void RedrawCellTC ( int, int, TransCounter64 ) {};

	    // data hiding API to access the cached system TC
        void set_system_tc (TransCounter64 value ) { m_last_system_tc = value; }
        TransCounter64 get_system_tc () { return m_last_system_tc; }

        // determines the range of visible cells
        virtual Boolean getVisibleBoundary(int &fromRow, int &fromCol, int &toRow, int &toCol,
                                           int offset_x = 0, int offset_y = 0);

        // locates the named object and checks it for use in the
        // sheet. Sends error message to status and returns NULL if error
        virtual BaseSymbol * findProposedObject(const char * name);

        // returns bs->GetName() or cadenceptr->GetMidName()
        virtual const char * getName(BaseSymbol *bs);

        // Used by envision_object_list callback to enter the data
        virtual void got_object_string( int row, int col, char * object_name,
                                        ev_type object_type);

        // Moved from etest_frames
        virtual int getIconDimensions(Pixmap pm, unsigned int *width, unsigned int *height);

        // Used by envision_object_list to pass the sheet context to
        // the function
        static void got_object_cb(Widget widget, XtPointer client, XmSelectionBoxCallbackStruct *cbs);

        // Define if derived needs to update columns
        // after being resized.
        virtual void adjustColumns(Boolean suppressRedraw) {}

        //  Define if derived needs to update columns
         // after being resized.
        virtual void adjustRows(Boolean suppressRedraw) {}

        /// returns true if the column answers to toggle events false otherwise
        virtual Boolean columnToggles(int /*col*/) {return False;}

        /// zap the sheet's casche table
        virtual void zapCache();

        /// returns the sheet's adapater.
        virtual ViewSheetAdapter * GetSheetAdapter() = 0;

        // returns the pixmap for the corresponding row (None)
        virtual Pixmap GetPixMap(ev_type);
        virtual Pixmap GetPixMap(ExprFundementalType);

    public:
        // the xresources with the interface provides heading for column
        EditorSSheet( Arg args[], Cardinal ac, Widget sheet, Gcm *gcm,
                    const char ** headings, int numRows, int numCols,
                    shHeadings row_heading_type = SH_NO_HEADING);
        ~EditorSSheet();

        // does this editor handle this type of event?
       virtual Boolean IsMyEvent(EW_Event::EW_EVENT_ID) {return False;}

        /**
         * Recalculates the dimension of the spreadsheet. No redraw is done if suppressRedraw is True
         *
         * @param suppressRedraw
         *
         * @return -- True if resize was performed
         */
        Boolean SetObject(int suppressRedraw=False);

        /**
         * Virtualized wrapper for SetObject.
         */
        virtual void UpdateDisplay();

        /**
         * Zap the sheet's cache and redraw if suppressRedraw is False
         *
         * @param suppressRedraw -- if false, then redraw, else suppress
         *                       the redraw.
         */
        virtual void FlushContents(Boolean suppressRedraw = False);

        // returns the number of rows in the object. returns 0 if no
        // object found.
        virtual int GetNumOfObjectRows() { return 0; }

        // returns the number of columns in the object. returns 0 if no
        // object found;
        virtual int GetNumOfObjectCols() { return 0;}

        virtual int GetNumOfDisplayRows() { return GetNumOfObjectRows();}
        virtual int GetNumOfDisplayCols() { return GetNumOfObjectCols();}

        virtual void Unhide(){};

        // set the display mode so proper representation is returned
        virtual void SetDisplayMode(int suppressRedraw = False);

        void SpawnTool(int row,int col);

        // invokes the appropriate finder for the target expression
        virtual void InvokeExpr(int row, int col) {}

        // looks for double clicks and Spawns tool if found
        virtual Boolean MouseEvent (int row, int col, XEvent *event);

        virtual void EntryCellChange(int row, int col);

        // draws the object's icon
        virtual void DrawCell(int row, int col);

        // gets the string for the target cell. Caller must delete [] returned
        // string.
        virtual char *FetchCellText( int row, int col, Boolean useValue, Boolean isCellOp);

        // stores the data into the target cell
        virtual Boolean StoreCellText(int row, int col, const char *text,
                                      Boolean isCellOp, SHUndoEvent* undo=NULL);

        virtual Boolean IsCellSelectable(int row, int col);
        virtual Boolean IsCellWriteable(int row, int col);

        virtual void AdvanceSeekCell( int dir );
        virtual void ResetSeekPosition();

        // default doesn't expand
        virtual Boolean CanPasteClipboard();

        virtual void Freeze();

        // BSB
        virtual void EnablePaste(Boolean bEnable = True) { m_bEnablePaste = bEnable; }
        Boolean GetEnablePasteFlag() { return m_bEnablePaste; }
        virtual void SelectReallyPastedCells() {}
};


//******************************************************************************
//
//     RESULTS   S H E E T   A D A P T E R
//
//******************************************************************************
class    ResultsSheetAdapter : public ViewSheetAdapter
{
    public:
        ResultsSheetAdapter() {};
        ~ResultsSheetAdapter() {};

        int SSRowToObj(int ss_row);
        int SSRowToSubRow(int ss_row);
};

//******************************************************************************
//
//      RESULTS   S H E E T
//
//******************************************************************************
class ResultsSheet : public EditorSSheet
{
protected:
    //evWaveformFormatType m_type;
    ResultsSheetAdapter *m_adapter; // talks w/ our cache table

	int LargestPortCount, ViewPort;

	StringList * m_content_provider;

	pm_cache * m_icon_bin;
	pm_cache * m_icon_test;
	pm_cache * m_icon_ctest;

    int expr_display;

	int m_row;
	int m_col;

	bool changed; //SPR152032 24.02.2014 Lidia

	PrivacyWrapper<EVO_SubFlow> local_flow;
	int site_num;
	int *sort;

    header_array *current_view;  // pointer to mode cache

    // returns the object or NULL
    virtual BaseSymbol *getCellObject(int row, int col) {return NULL;}

    virtual evm_multimenu * create_popup_menu();
    virtual Boolean calculate_internals();
    const char * getColumnHeading(int ss_col);

    virtual void makeCell(int ss_row, int ss_col);

    virtual Boolean storeCellText(int row, int col, const char *text,
                                  Boolean isCellOp, SHUndoEvent * doEvent=NULL);

    // get the text of the object or NULL
    virtual const char* getCellObjectText(int row, int col, ev_ExprDisplayMode displayMode,
                                          Boolean autoCreateOK = True);

    void setupMenus(int ss_row, int ss_col);

    void spawnTool(int ss_row, int ss_col);

	int getRow() {return m_row;}
	int getCol() {return m_col;}

   public:
       ResultsSheet(Widget sheet, Gcm *gcm, Arg args[], Cardinal ac);
       ~ResultsSheet();

       void FetchCellStyle( int ss_row, int ss_col, SHStyleData *style);

	   virtual void DrawCell(int ss_row, int ss_col);
       virtual void PostBGMenu(int row, int col, XEvent *event );
       virtual ViewSheetAdapter * GetSheetAdapter()  {return m_adapter;}

	   void set_flow ( PrivacyWrapper<EVO_SubFlow> floptr );

	   void fillCache();

	   void init_header ();  //sets or restores original flow header

	   void set_port_view ( int view );

	   EVO_FlowNode *get_subflow_flownode ( int xindex );

       virtual void SelectionChange();

       Boolean MouseEvent(int ss_row, int ss_col, XEvent *event);

       static void do_name_menu( Widget, XtPointer, XtPointer );
	   static void do_sheet_menu( Widget, XtPointer, XtPointer );

	   void set_site_num ( int number );
	   void qSort(StringList * sList, int low, int high, int ss_col);
	   void Reverse(StringList * sList, int high);

	   void set_string ( int app_row, int app_col, const char *string );

	   int GetNumOfDisplayRows();
	   int GetNumOfDisplayCols();

	   Boolean DoCustomCut();
	   void GoTo();
	   void setExprDisplay ( int display_mode ) { expr_display = display_mode; } // flag for expr-value mode
	   int  getExprDisplay () { return (expr_display); }
	   const char *get_string ( int app_row, int app_col, int ExprMode );

	   void adjustColumns(Boolean suppressRedraw);

	   void ReDimension(Boolean suppressRedraw);

	   void RefreshAll(EVO_SubFlow *floptr);

	   void SetChanged(bool value) {changed = value;} //SPR152032 24.02.2014 Lidia

	   //SPR143462, tasatrya, 11/19/2013
	   const char* GetFlowNodeName(int row){ return m_content_provider->GetName(m_content_provider->get_row_flownode(row)); }
	   EVO_FlowNode* GetFlowNode(int row){ return m_content_provider->get_row_flownode(row); }
};

#endif
