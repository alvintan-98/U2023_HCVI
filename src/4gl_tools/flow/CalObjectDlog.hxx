//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
// Author: Mylene Marquez
// Module: CalObjectDlog.cxx
// Created: May 10, 2006
// Description: Encapsulates the dialog for Calibration Object Selection,
// creation, and composition. Allows for further extentions if so desired
//

#ifndef CAL_OBJ_DLOG_HXX
#define CAL_OBJ_DLOG_HXX

#include <Xm/DialogS.h>
#include <Xm/ScrolledW.h>
#include <Xm/ScrollBar.h>
#include <Xm/SelectioB.h>

#include <evm_tab_manager.hxx>
#include <CacheTable.hxx>
#include <ev_motif_common.hxx>
#include <support_arrays.hxx>

class CalObjectDlog;

class flow_row;

// everyting magical
#define CAL_BUTTON_HEIGHT 136   // height to leave for the OK button in the selection resize handler
#define CAL_SELECTION_WIDTH 18  // width of the selection toggle column
#define SHEET_SCROLLBAR_WIDTH 16 // width of the sheet's vertical scrollbar
#define CAL_COMPOSITE_WIDTH 32  // width of the composite toggle column
#define DEF_CONTENT_WIDTH  60   // default composite contents column width
#define CAL_NAME_WIDTH     150  // default cal object name column width for the composition page

enum {
    CAL_SELECTION_COL = 0,
    CAL_NAME_COL,
    CAL_COMPOSITE_COL,
    CAL_CONTENTS_COL
};

enum {
      CAL_FIND_BEHAVIOR = 0,
      CAL_INSERT_BEHAVIOR,
      CAL_APPEND_BEHAVIOR
};

// envision helpers
extern EVO_Calibration * flowTool_get_cal_object(const char * string);
extern void flowTool_set_seleted_cal(const char * string);
extern Boolean flowTool_isSelected(const char * selected_cal, const char * other_cal);

// this is our content provider -- contiguous listing
class StringList : public pointer_base
{
    protected:
        virtual void clearString(int at);
	flow_row *alloc_flow_row( EVO_FlowNode *xfn );
	void dealloc_flow_row ( int at_index );

//SPR143462, tasatrya, 02/24/2014
private:
	bool CheckForSubFlow(EVO_FlowNode* pFlowNode);
	bool CheckForTestGroup(EVO_FlowNode* pFlowNode);

    public:

        StringList();
        ~StringList();

        virtual void CompressStringList();
        virtual void DeleteString(int at, Boolean compressIt = False);
        virtual const char * GetString(int at);
        virtual void AppendString(char * string, Boolean allowDuplicate = False);
        virtual void ReplaceString(const char * was, const char * is);
        virtual void ZapStringList();
        virtual void SortStringList();
        virtual int NumStrings();
        virtual int  FindString( const char* the_ptr) const;

	//SPR 143463 LM 27.08.2013
	void set_flow_row ( int position, EVO_FlowNode *zfn=NULL  );
	const char* get_flow_row_string ( int position, int expr_value, int column, int portnumber, BaseSymbol* basesym, int site_number );
	void clear_array();
	EVO_FlowNode *get_row_flownode( int position );  // 2-1-95 VG
	void set_flow_row_string (int position, int column, int portnumber, const char* string, BaseSymbol* basesym, int site_number);

        // override find_index
        int  find_index( const void* the_ptr = NULL ) const;

	void swap_flow_rows(int position1, int position2);

//SPR143462, tasatrya, 02/24/2014
	const char* GetName(EVO_FlowNode* pFlowNode);
};

// represents the sheet in the calibration table page
class EditorSheet : public SpreadsheetInterface
{
    protected:

    SHStyleData     *m_default_style;
    int             m_max_composite_cols;
    CacheTable      *m_cache_table;
    SHPasteHandler  *m_paste_handler;
    evm_multimenu   *m_popup_menu;

    int             m_lastClick;
    int             m_clickRow;
    int             m_clickCol;

    Gcm             *m_global_gcm;
    CalObjectDlog   *m_parent_dlog;

    // allow derived classes to update their internal data structures based on
    // the current m_object_holder.
    virtual Boolean calculate_internals() {return False;};
    virtual void fillCache(StringList *calItems) = 0;
    virtual evm_multimenu * createSheetMenu() = 0;
    virtual void adjustColumns(Boolean) = 0;
    virtual const char * getCellText( int ss_row, int ss_col );
    virtual Boolean isReadOnly(int ss_row, int ss_col);

    virtual CacheCell *MakeSelectCell(const char * cal_name, const char * selected_cal,
                                      EVO_FlowNode * selected_fn, Boolean isSelected);
    virtual CacheCell *MakeNameCell(const char * cal_name, const char * selected_cal);

    virtual void free_table();
    virtual CacheTable * make_table();
    virtual CacheTable * zap_table(); // free then make the cache table

    virtual Boolean checkNodeSelected(); // sheet cell or graphic flow node selected?
    public:
        XtCallbackProc m_delete_cal_ok;

        EditorSheet( Gcm *gcm, CalObjectDlog *parent, int numRows, int numCols );
        ~EditorSheet();

        virtual void start_delete_calibration(int ss_row);
        virtual void start_rename_calibration();
        virtual void start_create_calibration();

        virtual int GetNumOfDisplayRows();
        virtual int GetNumOfDisplayCols() = 0;
        virtual void ReDimension(Boolean suppressRedraw);

        virtual void  SetCalSelection(int ss_row, const char * text);
        virtual void SetCalName(int ss_row, const char *text);
        virtual const char * GetCalName(int ss_row =-1); // returns the string for the row
                                                         // if row not provided uses EntryCell
        virtual char *FetchCellText( int row, int col, Boolean useValue, Boolean isCellOp);
        virtual void FetchCellStyle( int ss_row, int ss_col, SHStyleData *style);

        // default doesn't expand
        virtual Boolean CanPasteClipboard() {return False;};

        static void do_create_ok( Widget w, XtPointer client_data, XtPointer call_data);
        static void do_rename_ok( Widget w, XtPointer client_data, XtPointer call_data);
        static void cancelPromptcb( Widget w, XtPointer client_data, XtPointer call_data);
        static void focus_cb ( Widget , XtPointer client, XtPointer call_data );
};

class CalSelectionSheet : public EditorSheet
{
    protected:

        virtual void fillCache(StringList *calItems);
        virtual CacheCell *MakeHeadingCell(int column);
        void adjustColumns(Boolean suppressRedraw);
        evm_multimenu * createSheetMenu();

    public:
        CalSelectionSheet(Gcm * gcm, CalObjectDlog *parent, Widget spreadsheet,
                          Widget hscrollBar, Widget vscrollBar);
        ~CalSelectionSheet();

        virtual int GetNumOfDisplayCols();
        virtual void setup_menu_0(int ss_row, int ss_col);

        void PostBGMenu(int , int , XEvent * event);
        Boolean StoreCellText(int ss_row, int ss_col, const char *text, Boolean, SHUndoEvent* );

      static void sheet_structure_handler( Widget, XtPointer data, XEvent *event);
      static void do_selection_menu( Widget w, XtPointer client_data, XmAnyCallbackStruct * );
      static void deleteCalCallback( Widget w, XtPointer client_data, XtPointer call_data);

      friend class CalObjectDlog;
};


class CalObjectDlog
{
    Widget          m_dlog_box;
    Widget          m_main_form;
    Widget          m_flow_node;

    Widget          m_prompt_box;
    Widget          m_cal_finder_box;

    StringList          *m_content_provider;
    evm_tab_manager     *m_tab_mgr;


    CalSelectionSheet   *m_calSelectionSheet;
    Gcm                 *m_global_gcm;

    protected:

        // these three function create the main sections of the CalObjectDlog.
        // create_dlog is the over all dialog
        void create_dlog(Widget parent, const char * title, const char * dlog_name);
        // add_selection_page creates the selection page
        void add_selection_page(int page_num, const char * tab_name, Widget manager);

        // these two functions create the prompt dialog
        Widget create_prompt_dlog(Widget parent, const char *title, const char *dlog_name);
        virtual void fill_list();

        StringList * GetContentProvider() { return m_content_provider;}

    public:

    // pass the parent for the dlog. Probably going to be a main_window variation
    // dlog_name is the X name of the dialog allowing for you to have multiples if
    // you needed and still be ok w/ GUITEST. by default dlog_name is calibrationSelectionDialog
    CalObjectDlog(Widget parent, Gcm *gcm, const char * dlog_name = NULL);
    ~CalObjectDlog();

    void RefreshAll(); // zap the cache and redraw on both sheets
    void Sort();

    //  zap the cache and release all envision pointers -- must be semaphore free!!
    //  particularly for the overlay feature
    void FillCache();
    void ReDimension(Boolean suppressRedraw = False);
    void RedrawAll();

    Widget GetDlog() {return m_dlog_box;}

    void Show();
    void Hide();
    void EnableDlog(); // 141922
    void DisableDlog(); // 141922
    EditorSheet * GetSelectionSheet() {return m_calSelectionSheet;}

    void RefocusPrompt( const char * new_title, EditorSheet * sheet,  const char * string,
                        XtCallbackProc ok_cb, XtCallbackProc cancel_cb);
    void ShowPrompt() {XtManageChild(m_prompt_box );}
    void HidePrompt() {XtUnmanageChild(m_prompt_box);}
    Widget BoxGetChild( int which ) { return XmSelectionBoxGetChild( m_prompt_box, which );}

    virtual const char * get_selected_cal();
    virtual EVO_FlowNode * get_selected_flownode();

    static void map_calibration( Widget w, XtPointer client_data, XtPointer );
    static void change_calibration( Widget w, XtPointer client_data, XtPointer );
    static void resize_handler ( Widget, XtPointer , XEvent *event) ;

    friend class EditorSheet;
};

#endif // CAL_OBJ_DLOG_HXX
