////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 2007 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
#pragma once

#include <stdio.h>
#include <stdlib.h>

#ifndef _Xm_h
#include <Xm/Xm.h>
#endif
#ifndef SYMTAB_HXX
#include <symtab.hxx>
#endif
#ifndef CACHE_TABLE_HXX
#include <CacheTable.hxx>
#include "include/SaUi_Utility.hxx"
#include "mtplib/expr_fundemental_type.hxx"
#include "mtplib/ev_ExprDisplayMode.hxx"
#include "include/expr.hxx"
#include "include/pointer_base.hxx"
#include "include/spreadsheet.hxx"
#include "mtplib/ev_type.h"
#endif
#ifndef MOTIF_EDITOR_WORKS_HXX
#include <MotifEditorworks.hxx>
#include "include/primitives.h"
#include "include/evm_multimenu.hxx"
#include "include/tr_typedefs.h"
#include "include/Editorworks.hxx"
#include "include/pointer_base.hxx"
#include "include/spreadsheet.hxx"
#include "include/SaUi_Utility.hxx"
#include "mtplib/expr_fundemental_type.hxx"
#include "mtplib/ev_ExprDisplayMode.hxx"
#include "include/expr.hxx"
#include "mtplib/ev_type.h"
#endif
#ifndef Spreadsheet_H
#include <spreadsheet.hxx>
#endif
#ifndef EVM_MULTIMENU_HXX
#include <evm_multimenu.hxx>
#include "include/SaUi_Utility.hxx"
#endif
#ifndef EVM_PANE_MANAGER_HXX
#include <evm_pane_manager.hxx>
#endif
#ifndef _gcm_enh_hxx_
#include <gcm_enh.hxx>
#endif

#ifndef WFDESCRIPTION_HXX
#include <WFDescription.hxx>
#endif

#include "globalWid.hxx"

#ifndef _tool_frames_hxx_
#include "tool_frames.hxx"
#include "include/primitives.h"
#include "include/evm_messagebox.hxx"
#include "include/evm_multimenu.hxx"
#include "include/ev_object_finder.hxx"
#include "include/EV_Comm.hxx"
#include "include/Multisite.hxx"
#include "include/spreadsheet.hxx"
#include "include/common_code.hxx"
#include "include/evm_noname.hxx"
#include "include/bgo_base.hxx"
#include "mtplib/expr_fundemental_type.hxx"
#include "include/expr.hxx"
#include "include/symtab.hxx"
#include "include/EVO_SyncReference.hxx"
#include "include/l_list.hxx"
#include "include/fm_tool_help.h"
#include "include/Spec.hxx"
#include "include/gcm_enh.hxx"
#include "4gl_tools/psetup_motif/globalWid.hxx"
#include "include/tr_typedefs.h"
#include "include/pm_cache.hxx"
#include "include/Editorworks.hxx"
#include "include/pointer_base.hxx"
#include "include/ProgRes.hxx"
#include "mtplib/ev_ExprDisplayMode.hxx"
#include "include/TestProg.hxx"
#include "include/SwTestObject.hxx"
#include "include/evm_dashboard.hxx"
#include "mtplib/ev_type.h"
#endif
#ifndef _spec_finder_hxx_
#include <spec_finder.hxx>
#include "include/primitives.h"
#include "include/tr_typedefs.h"
#include "include/EV_Comm.hxx"
#include "include/Multisite.hxx"
#include "include/PatNames.hxx"
#include "include/TestProg_TRIL.hxx"
#include "include/PatternLabels.hxx"
#include "include/Spec.hxx"
#endif

#include "pinModesEditor.hxx"

typedef UNO_WaveformTable::PeriodInfo PeriodInfo;
typedef PeriodInfo::DataField DataField;
typedef UNO_WaveformRow::WS_DataFields WS_DataFields;
typedef UNO_WaveformRow::WS_Component WS_Component;

class WaveformTableXmlParser;
class WaveformTableSheet;
class WFTControlSheet;
class WFTGraphicsView;
extern EW_Editor* waveformTableBuilder(EW_LayoutManager * lo, void * toolkit_data, EW_Context * context);

//******************************************************************************
//
//     V  I  E  W  D  A  T  A     H  O  L  D  E  R 
//
//******************************************************************************
class WaveformTableViewData;
class WaveformTableInternalViewData  : public TreeEditorViewData
{
    WaveformTableViewData *  _sharedWaveformTableView;

    protected:
        int m_max_columns;
        int m_h_sash_position;
        int m_v_sash_position;
        int m_num_main_rows;
        std::string m_psetup_name;

        void defolder(tree_node *parent, UNO_WaveformTable *wft);

    public:
        WaveformTableInternalViewData(PSetupToolApp *);
        ~WaveformTableInternalViewData();

        /// needed by MakeEditorContet to create the PatListContext
        const char * GetContextName();

        // return parent EVO_PatSetup object name
        const char * GetPSetupName() { return m_psetup_name.c_str(); }

        /// some one thinks that the context has changed. Unregister your current
        /// tree, build your new tree, and register along the way
        virtual void ContextChanged(const EW_Context* );
        virtual EW_Context * MakeEditorContext();

        void StoreView(EW_Editor* );
        void ApplyView(EW_Editor* );

        int GetNumColumns() {return m_max_columns;}

        void ReBuildViewData(UNO_WaveformTable * wft, const EW_Context * ctx = nullptr);
        void ReLoadViewData();
        WaveformTableViewData * GetParentView() { return _sharedWaveformTableView;}
        int GetNumMainRows() {return m_num_main_rows;}
};


/// represent the key - view data 
class WFTKeyMap 
{
        char * m_key;
        WaveformTableInternalViewData * _view_data; // right or wrong, this isn't ours to delete

    public:
        WFTKeyMap(const char * key, WaveformTableInternalViewData * viewData);
        ~WFTKeyMap();

        const char * GetKey() {return m_key;}
        WaveformTableInternalViewData * GetViewData() {return _view_data;}
};

/// derived from pointer_base to contain an expandable list of waveform table view data.
class WFTMapBase : public pointer_base
{
    protected:
        /// creates a new WFTKeyMap
        WFTKeyMap * alloc_map(const char * key, WaveformTableInternalViewData * viewData);

        /// deletes the key found and returns the viewData pointer for the app
        /// to delete it. returns NULL if nothing was found at that index.
        void dealloc_map(int index, Boolean remove_nulls = True);

        int getKeyMapIndex(const char * key);

    public:
        WFTMapBase();
        ~WFTMapBase();

        /// deletes the key found and returns the viewData pointer for the app
        /// to delete it. returns NULL if nothing was found at that index.
        WaveformTableInternalViewData * ClearView(int index, int remove_nulls = True);

        int GetNumMaps();
        WFTKeyMap * GetKeyMap(int index){ return (WFTKeyMap *)get_index(index);}
        WFTKeyMap * GetKeyMap(const char * key);

        /// insert the key - view data into the map base. b/c the viewData pointer belongs
        /// to the app, returns -1 if the key already exists and doesn't create the entry
        /// key is copied, but viewData pointer is used (so don't delete it!)
        int SetKeyMap(const char * key, WaveformTableInternalViewData * viewData);
};

/// specialized EditorViewData that contians multiple view datas.
/// this is used for the waveformtable stuff only. Although this is an EditorViewData,
/// the application should first get the internal view they want and operate on that one.
class WaveformTableViewData  : public EditorViewData
{
    WFTMapBase * m_map_base;

    protected:
    
    public:
        /// creates the pointer_base WFTMapBase to hold our individual waveform table view data
        WaveformTableViewData(PSetupToolApp *app);   

        /// delete the pointer base (note that the contained WaveformTableInternalViewData* are 
        /// not deleted. The application should first iterate through the container, 
        /// Clear each view and delete the WaveformTableInternalViewData instance returned.
        ~WaveformTableViewData();

        /// returns the number of maps currently held
        int GetNumViewData(){return m_map_base->GetNumMaps();}

        void ClearView() {}
        /// deletes the key found and returns the viewData pointer for the app
        /// to delete it. returns NULL if nothing was found at that index.
        WaveformTableInternalViewData * ClearInternalView(int index = -1, int remove_nulls = True)
                {return m_map_base->ClearView(index, remove_nulls);}

        void ReLoadViewData(const char * key = NULL);

        /// using the key, searches through the array of internal waveform tables.
        /// returns the corresponding pointer if found, returns NULL on error.
        WaveformTableInternalViewData * GetInternalViewData(const char * key);
        
        /// insert the key - view data into the map base. b/c the viewData pointer belongs
        /// to the app, returns -1 if the key already exists and doesn't create the entry
        /// key is copied, but viewData pointer is used (so don't delete it!)
        int SetInternalViewData(const char * key, WaveformTableInternalViewData * viewData);
};

//******************************************************************************
//
//      W A V E F O R M T A B L E    R O W   C O N T E X T 
//
//******************************************************************************
class WaveformTableRowContext : public TreeRowContext
{
    protected:
        WS_Component m_section;
        int m_num_span;
        int m_num_sections;
        WaveformTableViewData * _sharedWaveformTableView;
        const char *m_pin_row_str;

    public:
        WaveformTableRowContext( const char * wft_name, WaveformTableViewData * sharedWaveformTableView,
                                 int num_span, const char * pin_row_str = NULL,
                                 int main_row = -1, int sub_row=-1,
                                 WS_Component section = UNO_WaveformRow::WSC_LAST_FMT, int num_sections = 1 );
        ~WaveformTableRowContext();

        WS_Component GetSection() { return m_section; }
        int GetNumSections() { return m_num_sections; }
        int GetRowSpan() { return m_num_span; }

        const char * GetPinRowStr() { return m_pin_row_str; }
        WaveformTableInternalViewData * GetEditorView() { return _sharedWaveformTableView->GetInternalViewData(m_name); }
};

//******************************************************************************
//
//     Internal Support classes for drawing the wave forms
//
//******************************************************************************
#define MAX_DRIVE_EVENTS 47 // moved from 17 for LTXsj20050
#define MAX_COMPARE_EVENTS 10

#define WAVE_SAFE 0
#define WAVE_NOT_SAFE 11

#define XMODE_NORMAL    0x00
#define XMODE_INHERIT   0x01
#define XMODE_READONLY  0x02  // LTXtr14104 11-24-97 VG
#define XMODE_ERROR     0x04  // LTXtr14104 11-24-97 VG

#define DCE_DRIVE   0
#define DCE_COMPARE 1
#define DCE_NUM_STREAMS 2

// strictly for sorting a wave's strings
class  WAVE_STRING
{
    protected:
        double sig_time;
        int start_pixel;
        int trans_x;
        int trans_y;
        int width;

        char * time_string;

    public:
        WAVE_STRING();
        ~WAVE_STRING();

        int get_trans_x() { return trans_x;}
        void set_trans_x(int x) {trans_x = x;}

        int get_trans_y() {return trans_y;}
        void set_trans_y(int y) {trans_y = y;}

        double get_sig_time() {return sig_time;}
        void set_sig_time(double value) {sig_time = value;}

        int get_start_pixel() {return start_pixel;}
        void set_start_pixel(int pixel) {start_pixel = pixel;}

        int get_width() {return width;}
        void set_width( int w ) {width = w;}

        const char * get_time_string() { return time_string;}
        void set_time_string(const char * value);
} ;

class StreamData
{
    int             m_DCEType;             // COMPARE vs DRIVE
    int             m_cursor;              // next available location
    int             m_max_size;            // size that all of the arrays are created

    UTL_StateType * m_events_array;        // array to copy events into
    double        * m_time_array;          // where states end, in pixels
    char         ** m_string_array;        // where the timing strings are kept
    int           * m_offset;              // where we store the string offsets
    int           * m_event_flavor;         // each event must have a flavor - drive, compare

    protected:
        int calculate_width(const char * string);
        int setStreamType(UTL_StateType state);

    public:
        StreamData(int dce_type, int max_size);
        ~StreamData();

        int GetDCEType() { return m_DCEType;}
        int GetNumEntries() { return m_cursor;}
        int GetMaxSize() {return m_max_size;}

        UTL_StateType GetStateEvent(int locus);
        double        GetEventTime(int locus);
        const char *  GetTimeString(int locus);
        int           IsDrive(int locus);
        int           IsCompare(int locus);

        void JamComputedTime(int locus, double computed);

        // puts the state, time, and string into the next array spot
        void PutEvent(UTL_StateType state, double ntime, const char * string);
};

// for app specific waveform descriptions 10-22-93 VG
class user_wave_defs 
{
private :

    StreamData * m_Drive;
    StreamData * m_Compare;

    StreamData * get_dce(int dce);

public :
  user_wave_defs ();
  ~user_wave_defs ();

  int get_num(int dce);

  void put_event ( int dce, UTL_StateType state, double ntime, const char * time_string ); // set state and built location
  int is_compare(int dce, int marker_num);
  
  UTL_StateType get_state( int dce, int marker_num );
  double get_time( int dce, int state_num );
  const char * get_string(int dce, int state_num);
  
  void JamComputedTime( int dce,int state_num, double computed );

  void create_wave_structures( int scaling_factor );
  void destroy_wave_structures();
};

// database of events for a row
class signal_row
{
    protected :
        char *name;
        user_wave_defs *wave;
        char *T0_name;
        double T0_value;
        char *Cn_name;
        double Cn_value;
    public:
        signal_row() : name(NULL), wave(NULL),
            T0_name(NULL), T0_value(TR_NO_FLOAT),
            Cn_name(NULL), Cn_value(TR_NO_FLOAT) { }
        virtual ~signal_row();
        void set_wave(user_wave_defs *);
        user_wave_defs* get_wave();
        void set_T0_name(char *);
        void set_T0_value(double);
        void set_Cn_name(char *);
        void set_Cn_value(double);
        void render(Display *, Window, GC, double ppt, int, int, int, int, int);
}; 

// expandable array of signals
class signal_list : public pointer_base
{
    protected :
        int last_add;
        double m_largest_time; // used incase there is no T0;
        double m_T0;
        signal_row* alloc_node();
        void dealloc_node(int at_index);

    public :
        signal_list();
        virtual ~signal_list();
        virtual void Zap();
        virtual signal_row* get_signal_row(int);
        void set_row(int position);

        double GetT0() { return m_T0;}
        void SetT0(double t0) { m_T0 = t0;}
        double GetLargestTime() { return m_largest_time;}
        void SetLargestTime(double value);
}; 
//******************************************************************************
//
//     W A V E F O R M T A B L E    S   H   E   E   T
//
//******************************************************************************
extern const char WFT_PINS_COL;

class TSViewSheetAdapter : public ViewSheetAdapter
{
    public:
        TSViewSheetAdapter() {}
        ~TSViewSheetAdapter() {}

        virtual int SSRowToView(int ss_row)  { return ss_row;} // only even rows have meaning
};

class WFTAliasSelectorDlg; // sbadalya 152491 03-25-2014
class WFRInheritanceDlg;

class WaveformTableSheet : public EditorSheet
{
    protected:
        int m_mode; // cell entry (-1), undo (0), or paste (1)
        TSViewSheetAdapter *m_adapter; // talks w/ our cache table            
        signal_list * m_signal_list;
        spec_finder * m_spec_finder;
        Expr *specFinderExpr; // sbadalya 151314 02-10-2014
        WFTAliasSelectorDlg * m_pAliasSelector; // sbadalya 152491 03-25-2014
        // used when user changes format fields
        bool m_bFormatChangesSerialization;

        WFTGraphicsView * m_graphicsSheet;

        // returns the object or NULL
        virtual BaseSymbol *getCellObject(int row, int col) {return NULL;}
        virtual Expr * getCellExpr( int ss_row, int ss_col ) ;

        virtual void adjustRows(Boolean suppressRedraw);
    
        virtual evm_multimenu * create_popup_menu();
        virtual Boolean calculate_internals(); 

        Boolean isLabelRow(int ss_row);
        WS_DataFields getWaveformTableField(int ss_row, int ss_col);
        int  getWaveformTableEdge(int ss_col);

        int columnToWFTMenu(int ss_row, int ss_col);
        virtual Boolean columnToggles(int col) {return col == WFT_PINS_COL;}

        const char * getColumnHeading(int ss_col);
        virtual void makeCell(int ss_row, int ss_col);

        /// get our real view data
        virtual WaveformTableInternalViewData * getWaveformTableViewData();

        /// get the view converted to TreeEditorViewData
        virtual WaveformTableInternalViewData * getTreeViewData() {return (WaveformTableInternalViewData*)getWaveformTableViewData();}

        /// get the view converted to the base class editor view
        virtual EditorViewData * getViewData(){return (EditorViewData*)getWaveformTableViewData();}

        virtual Boolean storeCellText( int row, int col, const char *text,
                                       Boolean isCellOp, SHUndoEvent * doEvent=NULL);

        // get the text of the object or NULL
        virtual const char* getCellObjectText(int row, int col, ev_ExprDisplayMode displayMode, 
                                              Boolean autoCreateOK = True);

        void zapCache();
        void rebuildSignalList();

        evWaveformFormatType getRowFormatType(int ss_row);

        void setup_menu(int menu, int ss_row, int ss_col);
        void setupFormatMenu(int row, int col); // sbadalya 152167 03-10-2014
        void setupNameMenu(int ss_row, int ss_col);
        void setupNumMenu(int ss_row, int ss_col);
        void setupAliasMenu(int ss_row, int ss_col);
        void setupDirectionMenu(int ss_row, int ss_col);
        void setupTagMenu(int ss_row, int ss_col);

        void rebuildAllFormatsMenu(int ss_row, evWaveformFormatType which);
        int getMainRow(int ss_row);
        void setMainRow(int main_row);
        int getMaxMainRows();
        virtual EV_String * serialize(int ss_row, int main_row, int mode = 0);

        /**
         * Convert spreadsheet row numbers to object main row numbers
         * 
         * @param fromRow   Starting spreadsheet row
         * @param toRow     Ending spreadsheet row
         * @param fromMainRow
         *                  Staring main object row
         * @param toMainRow Ending object main row.
         * 
         * @return False if an invalid row is given or if the 
         *         WaveformTableSheetresult is non sensical.
         */
        virtual Boolean getSelectRegion(int fromRow, int toRow, int& fromMainRow, int& toMainRow);

        void insertRows(int fromRow, int toRow, Boolean atEnd = False);
        void deleteRows(int fromRow, int toRow);

        /// deletes the selected rows in reverse order
        void reverseDeleteSelected();

        bool setPins(UNO_WaveformTable *wft, int main_row, const char *pin_string);

        PSET_CHOICE_STRING * getDirectionChoice();
        PSET_CHOICE_STRING * getTimingChoice();
        PSET_CHOICE_STRING * getStatesChoice(evWaveformFormatType which, bool bEntry);
        PSET_CHOICE_STRING *makeFormatChoice(evWaveformFormatType which, bool bEntry = false);

        void fillStatesSubMenu(int smenu, PSET_CHOICE_STRING *choices);

        Boolean isBlankAndEditableCell(int ss_row, int ss_col);

        // sbadalya 152167 03-10-2014
        // show at most first 5 drive/compare format names in menu
        void FillFirstFormats(int row, bool readOnly);

    public:
        WaveformTableSheet(EW_Editor* ed,Arg args[], Cardinal ac, Widget sheet, Gcm *gcm, int numRows);
        ~WaveformTableSheet();

        spec_finder * GetSpecFinder() {return m_spec_finder;}
        void CopyExprNameToClipboard(int ss_row, int ss_col);
        void spawnExprTool(int ss_row, int ss_col);

        void FetchCellStyle( int ss_row, int ss_col, SHStyleData *style);
        Boolean MouseEvent(int ss_row, int ss_col, XEvent *event);
        void CtrlMouseLEvent(int ss_row, int ss_col, XEvent *event);

        //virtual Boolean SetObject(int suppressRedraw=False);
        virtual void UpdateDisplay();
        virtual void FlushContents(Boolean suppressRedraw = False);

        // tells the graphics sheet that a scroll has occurred.
        virtual void VScrolledEvent();

        virtual void DrawCell(int ss_row, int ss_col);
        virtual void EntryCellChange(int ss_row, int ss_col);
        virtual void PostBGMenu(int row, int col, XEvent *event );
        virtual Boolean FetchCellOverlap(int ss_row, int ss_col, int &toRow, int &toCol,
                                         int &obscuringRow, int &obscuringCol);

        virtual void SelectionChange();
        /**
          * helper function to ask the sheet if the menu entry is
          * allowed
          */
        virtual Boolean IsAllowed(EW_ENTRY_ID entry_id);

        /// close all of the sheet's private dialogs
        virtual void AbortDialogs();
        virtual void DisableDialogs(Boolean enable);

        /**
         * Setting the pins to the empty string is supposed to remove the entire block.
         * 
         * @param row    ss row to be cut.
         */
        void DeepClear(int ss_row, int groupId, const char * lWaveformTableSheetabel);
        void InsertMainRow(int main_row);

        virtual PSetXMLEvtHandler * GetXMLEvtHandler();

        virtual Boolean CanAutoAddRow(int row, int );
        virtual Boolean CanAutoAddCol(int , int col);
        virtual Boolean DoCustomCut();
        
        void SetField(int main_row, int sub_row, WS_DataFields field, WS_Component section,
                      int edge, char * field_string);
        void SetFormat(int main_row, int sub_row, WS_Component section, char * format_string);
        void SetTag(int main_row, int sub_row, char * tag_string);
        void SetAlias(int main_row, char * alias_string);
        void SetDirection(int main_row, int sub_row, char * dir_string);

        signal_list * GetSignalList() { return m_signal_list; }

        ViewSheetAdapter * GetSheetAdapter()  { return m_adapter; }
        void SetBestGuessColWidths();

        virtual int GetNumOfDisplayRows() { return GetNumOfObjectRows() + 1; }
        virtual int GetNumOfObjectRows();
        virtual int GetNumOfObjectCols();
        virtual int GetNumOfDisplayCols();
        virtual int GetNumMainRows();

        void ProcessInsertRows(int nRowsToProcess, int atRow);
        void ProcessDeleteRows(int nDeleted, int fromRow);
        void MoveCursorDown(bool bSelect = true);
        void SetToggle(Boolean toggleSet, int menu_id);

        void SetMode(int mode) {m_mode = mode;}
        int GetMode() {return m_mode;}

        void SetGraphics(WFTGraphicsView * graphics) { m_graphicsSheet = graphics; }
        WFTGraphicsView * GetGraphics() { return m_graphicsSheet; }
        virtual void UpdateGraphics(); // convenience function to blast the graphics view


        void spawnPackageTool(int ss_row, int ss_col);
        void invokeSpecParamFinder(int ss_row, int ss_col);
        void invokeAliasFinder(int ss_row, int ss_col);
        void invokeWFRInheritanceDlg();
        void setFormat(const char *formatStr);
        void setEventState(const char *stateStr);
        void deleteAliasSection();

        /**
         * Creates and displays the Locate Pin dialog (do not confuse
         * this with its sub Pin Finder dialog.... sheesh
         * 
         * @param seed   String to start searching for.
         */
        void invokePinSearch(const char * seed);

        void SearchPins(boolean bGoToFirst, boolean bWrapOk, boolean bGoDown, EV_Pgid pgid);

        void InsertWFTRow();
        void AppendWFTRow();
        void DeleteWFTRow();
        void Unhide();

        void Inherit();
        void MakeLocal();

        static void do_number_menu( Widget, XtPointer, XtPointer );
        static void do_tag_menu( Widget, XtPointer, XtPointer );
        static void do_pin_menu( Widget, XtPointer, XtPointer );
        static void do_alias_menu( Widget, XtPointer, XtPointer );
        static void do_direction_menu( Widget, XtPointer, XtPointer );
        static void do_format_menu( Widget, XtPointer, XtPointer );
        //static void do_used_drv_formats_menu( Widget, XtPointer, XtPointer );
        //static void do_used_cmp_formats_menu( Widget, XtPointer, XtPointer );
        static void do_all_cmp_formats_menu( Widget, XtPointer, XtPointer );
        static void do_all_drv_formats_menu( Widget, XtPointer, XtPointer );
        static void do_event_states_menu( Widget, XtPointer, XtPointer );
        static void do_set_state_menu( Widget, XtPointer, XtPointer );
        static void do_timing_menu( Widget, XtPointer, XtPointer );
        static void spec_finder_cb( Widget, XtPointer client, XtPointer );
        static void do_alias_section_menu( Widget, XtPointer client, XtPointer );
        // hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
        //static void menu_shmoo(Widget, XtPointer client, XtPointer);

        static void aliasSelectorCB(Widget, XtPointer, XtPointer);

        friend class WaveformTableXmlParser;
};


//******************************************************************************
//
//     W A V E F O R M T A B L E  G R A P H I C S  S   H   E   E   T
//
//******************************************************************************
class WFTGraphicsView : public EditorSheet
{
    protected:
        WaveformTableSheet*   _parentSheet;
        ViewSheetAdapter *m_adapter; // talks w/ our cache table            
        double        m_master_tpp; // how much time a pixel is
        int           m_extended_periods;
        int           m_cycle_width;

        double        m_zoom_level;
        double        m_zoom_by;

        void makeCell(int ss_row, int ss_col);
        virtual BaseSymbol *getCellObject(int, int) {return NULL;}

        /**
         * Calculates the canvas size and then setCanvasWidth. call this any time
         * that the number of extended cycles, the zoom level, or the widget width
         * change. 
         * 
         * @param suppressRedraw - default is False meaning we'll redraw
         */
        void adjustCanvas(Boolean suppressRedraw=False);

        int getCycleWidth();
    
        virtual evm_multimenu * create_popup_menu(){return NULL;}
        virtual void adjustRows(Boolean suppressRedraw=False);

        /// get our real view data
        virtual WaveformTableInternalViewData * getWaveformTableViewData();

        /// get the view converted to TreeEditorViewData
        virtual WaveformTableInternalViewData * getTreeViewData() {return (WaveformTableInternalViewData*)getWaveformTableViewData();}

        /// get the view converted to the base class editor view
        virtual EditorViewData * getViewData(){return (EditorViewData*)getWaveformTableViewData();}

        // graphics don't do storecelltext
        virtual Boolean storeCellText( int, int, const char *,Boolean, SHUndoEvent *){return True;}

        // get the text of the object or NULL
        virtual const char* getCellObjectText(int row, int col, ev_ExprDisplayMode displayMode, 
                                              Boolean autoCreateOK = True);

        ViewSheetAdapter * GetSheetAdapter()  {return m_adapter;}
        void autoscale_cycle(  );

        double getZoomLevel() { return m_zoom_level;}
        void incZoomLevel() {m_zoom_level *= m_zoom_by;}
        void decZoomLevel() {m_zoom_level /= m_zoom_by;}

      //  int getCycleWidth(){return m_cycle_width;}
        void setCycleWidth(int pixels){m_cycle_width = pixels;}


        /// wrapper to stay in same nomenclatue
        void setCanvasWidth(int width, Boolean suppressRedraw = False);

        /// how much of the canvas is visible. In reality, this is the width of our widget.
        int getViewPortWidth();

        Boolean isLabelRow(int ss_row);

    public:
        WFTGraphicsView(EW_Editor* ed,WaveformTableSheet * parentSheet, Arg args[], Cardinal ac,
                        Widget sheet, Gcm *gcm, int numRows);
        ~WFTGraphicsView();

        // draws the object's icon
        virtual void DrawCell(int row, int col);
        virtual void UpdateDisplay();

        virtual void FetchCellStyle( int ss_row, int ss_col, SHStyleData *style);
        virtual Boolean FetchCellOverlap(int ss_row, int ss_col, int &toRow, int &toCol,
                                         int &obscuringRow, int &obscuringCol);

        double GetTimePerPixel () { return m_master_tpp; }
        void SetTimePerPixel(double tpp) { m_master_tpp = tpp; }
        void SetExtendedPeriods(int value);
        int GetExtendedPeriods() { return m_extended_periods; }
        void AdjustExtendedCycles(); // 120890 06-13-2008 AE 

        void ZoomIn();
        void ZoomOut();

        virtual int GetNumOfDisplayRows(){return GetNumOfObjectRows()+1;}
        virtual int GetNumOfObjectRows();
        virtual int GetNumOfObjectCols();
        virtual int GetNumOfDisplayCols(){return GetNumOfObjectCols();}
        static void resize_handler(Widget, XtPointer , XEvent *event);
};

//******************************************************************************
//
//     W A V E F O R M T A B L E    S   H   E   E   T
//
//******************************************************************************
enum {
    WFT_CTRL_CLK_T0_COL = 0,
    WFT_CTRL_UVALUE_T0_COL,
    WFT_CTRL_FREQ_T0_COL,
    WFT_CTRL_PERIOD_T0_COL,
    WFT_CTRL_CLK_Cn_COL,
    WFT_CTRL_UVALUE_Cn_COL,
    WFT_CTRL_FREQ_Cn_COL,
    WFT_CTRL_PERIOD_Cn_COL,
    WFT_CTRL_COLS_NUMBER
};

class WFTControlSheet : public EditorSheet
{
    protected:
        ViewSheetAdapter *m_adapter; // talks w/ our cache table            
        spec_finder *m_spec_finder; 

        const char * getColumnHeading(int ss_col);

        // returns the object or NULL
        virtual BaseSymbol *getCellObject(int row, int col) { return NULL; }
        Boolean calculate_internals(){return True;}
        int columnToWFTControlMenu(int mous_col);
    
        virtual void makeCell(int ss_row, int ss_col);
        const EW_Context * getRowContext(int ss_row);

        virtual Boolean storeCellText( int row, int col, const char *text,
                                       Boolean isCellOp, SHUndoEvent * doEvent=NULL);

        // get the text of the object or NULL
        virtual const char* getCellObjectText(int row, int col, ev_ExprDisplayMode displayMode, 
                                              Boolean autoCreateOK = True);
        /// get our real view data
        virtual WaveformTableInternalViewData * getWaveformTableViewData();

        /// get the view converted to TreeEditorViewData
        virtual TreeEditorViewData * getTreeViewData() { return (TreeEditorViewData*)getWaveformTableViewData(); }

        /// get the view converted to the base class editor view
        virtual EditorViewData * getViewData() { return (EditorViewData*)getWaveformTableViewData(); }

        evm_multimenu * create_popup_menu();

        bool getClockType(int ss_row, int ss_col, Clocking::Clock &type);
        bool getDataField(int ss_col, DataField &field);

        void setupMenu(int ss_row, int ss_col);

    public:
        WFTControlSheet(EW_Editor* ed,Arg args[], Cardinal ac, Widget sheet, Gcm *gcm, int numRows);
        ~WFTControlSheet();

        void FetchCellStyle( int ss_row, int ss_col, SHStyleData *style);
        virtual void PostBGMenu(int row, int col, XEvent *event );
        void AbortDialogs();
        virtual void DisableDialogs(Boolean enable);

        void CtrlMouseLEvent(int ss_row, int ss_col, XEvent *event);

        ViewSheetAdapter * GetSheetAdapter()  {return m_adapter;}
        void SetBestGuessColWidths();
        virtual void Unhide();
        /**
          * helper function to ask the sheet if the menu entry is
          * allowed
          */
        virtual Boolean IsAllowed(EW_ENTRY_ID entry_id);

        virtual int GetNumOfObjectRows();
        virtual int GetNumOfDisplayRows();

        virtual int GetNumOfObjectCols();
        virtual int GetNumOfDisplayCols();

        virtual Expr * getCellExpr( int ss_row, int ss_col );

        void invokeSpecParamFinder(int ss_row, int ss_col);
        void CopyExprNameToClipboard(int ss_row, int ss_col);
        void spawnExprTool(int ss_row, int ss_col);

        static void do_t0_menu( Widget, XtPointer, XtPointer);
        static void spec_finder_cb( Widget, XtPointer client, XtPointer );
        // hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
        //static void menu_shmoo(Widget, XtPointer client, XtPointer);
};


//******************************************************************************
//
//      W A V E F O R M T A B L E    E D I T O R
//
//******************************************************************************
#define RWID 16
#define BHGT 16

class WaveformTableEditor : public PSetupEditor
{
    protected:
        evm_pane_manager * m_h_pane_manager; // <contol shhet> | <main_sheet + graphic sheet>
        evm_pane_manager * m_v_pane_manager; // <main_sheet> | <graphic sheet>
        WFTControlSheet *m_wft_control_sheet;
        WFTGraphicsView *m_graphics_view;

        WaveformTableSheet * m_waveform_table_sheet;
        Widget spreadsheet;
        Widget controlSpreadsheet;
        Widget _Z1Button;
        Widget _z2Button;

    public:

        WaveformTableEditor(EW_LayoutManager * lo, Widget parent, 
                     EW_Context * context, Gcm *gcm);
        ~WaveformTableEditor();

        EditorSheet * GetSheet() { return m_waveform_table_sheet;}
        WFTControlSheet * GetControlSheet() { return m_wft_control_sheet;}
        WFTGraphicsView * GetGraphicsSheet() {return m_graphics_view;}
        signal_list * GetSignalList();

        void SetWatchCursor(Boolean setIt);

        evm_pane_manager *GetHPaneManager() { return m_h_pane_manager; }
        evm_pane_manager *GetVPaneManager() { return m_v_pane_manager; }
        Boolean IsAllowed(EW_ENTRY_ID entry_id);

        virtual void SetEditorMenus(EW_EntryValue * value );
        virtual void onMenuSelect(EW_Event *, EW_Element * from_element);
        virtual void onToolbarSelect(EW_Event *event, EW_Element * from_element);

        virtual void FlushContents(Boolean suppressRedraw = False);
        virtual void ResetInternals(Boolean suppressRedraw = False);

        virtual void UpdateGraphics(); // convenience function to blast the graphics view
        void UpdateMainTable();

        virtual void SetContext(EW_Context* ctx);

        void PrepareUnmanage();

        virtual void PushContext(EW_Context *cxt);

        /// close all of the sheet's private dialogs
        virtual void AbortDialogs();
        virtual void DisableDialogs(Boolean enable);
        /**
         * returns the entry cell's string IF the entry cell is a pin cell else NULL.
         * Caller must delete returned string.
         * 
         * @return char * if success, else NULL
         */
        char * GetActivePinString();

        void DoZoom(Widget zoomButton);
        void Unhide();

        static void ZoomGraphics(Widget, XtPointer, XtPointer);
};

//******************************************************************************
//
//     WaveformTableXmlParser
//
//******************************************************************************

/** The XMLEvtHandler consists of a bunch of callback methods, which 
    are to be overridden to respond to various events that occur over 
    the course of parsing the file. You must subclass this so as you
    can read the contents of the file. There are default empty
    implementations for each method, so you only need to override the
    ones you really need. 
*/
class WaveformTableXmlParser : public PSetXMLEvtHandler
{
 private :
  WS_Component m_section;
  char * m_pin_string;

  protected:

 public:
  WaveformTableXmlParser(WaveformTableSheet *sheet);
  virtual ~WaveformTableXmlParser();
  
  /** Called when a start element is encountered. `name' contains name of
      the element, and `attrs' element's attributes. `attrs' is an array
      of strings, each a pair with the attribute name first, with its
      value in the element following.
  */
  void OnStartElement(const XML_Char* name, const XML_Char** attrs);
  
  /** Called when an end element is encountered. See above.
   */
  void OnEndElement(const XML_Char* name);
  
  /**  A block of plain text. -- note, it will need white space removed */
  void OnCharacterData(const XML_Char* data, int len);
};

//******************************************************************************
//
//     WFTAliasSelectorDlg
//
//******************************************************************************
// sbadalya 152491 03-25-2014
// change WFTSelector to WFTAliasSelectorDlg (use only for alias selection)
class WFTAliasSelectorDlg
{
private:
    WaveformTableSheet *parentSheet;
    UNO_AliasMap *aliasMap;
    bool multipleAliasMaps;

    Widget selectionBox; // main widget
    Widget form;
    Widget groupList;
    Widget dirList;
    Widget label;

    void CreateDialog(Widget parent);
    Widget GetChild(unsigned char which);
    void UpdateLists();
    void SetTextString(const char *value);
    void InitSelections(const char *initStr);
    void ToggleGroup(const char *choice, Boolean isSelected);
    void ToggleDirection();
    void SplitByCommas(const char *buf, std::string &inAliases,
                       std::string &outAliases, std::string &allAliases);

    static void ResizeHandler(Widget, XtPointer, XEvent*);
    static void GroupSelCallback(Widget, XtPointer, XtPointer);
    static void DirSelCallback(Widget, XtPointer, XtPointer);

public:
    WFTAliasSelectorDlg(WaveformTableSheet *sheet, Widget parent, XtCallbackProc usercallback);
    ~WFTAliasSelectorDlg() {}

    void Show(const char *initStr = NULL);
    void Hide();
    Boolean IsManaged();
    void Disable(Boolean enable);
    std::string GetTextString();

    // sbadalya 151584 01-31-2014
    void SetAliasMap(UNO_AliasMap *am, bool multiple) { aliasMap = am; multipleAliasMaps = multiple; }
    UNO_AliasMap *GetAliasMap() { return aliasMap; }
};

////////////////////////////////////////////////////////////////////////////////
///         Waveform Row Inheritance
////////////////////////////////////////////////////////////////////////////////

// uses the global gcm

class WFRInheritanceAdapter : public SheetAdapter
{
    public:
        WFRInheritanceAdapter() {}
        ~WFRInheritanceAdapter() {}

        virtual int SSRowToObj(int ss_row) { return ss_row - 1; }
};

//////////////////////////////////////////////////////////////////////////
////////////////////// WFRInheritanceRowsSheet ///////////////////////////
//////////////////////////////////////////////////////////////////////////
class WFRInheritanceRowsSheet : public SpreadsheetInterface
{
    WFRInheritanceAdapter * m_adapter;
    WFRInheritanceDlg * m_parentDlog;
    std::vector <int> m_vRowsRealIndex;
    std::string m_selected_wft_name;

protected:

    const char * getColumnHeading(int ss_col);
    virtual void makeCell(int ss_row, int ss_col);
    const char * getCellText(int row, int col);

    void zapCache();
    void makeAllCells();
    void fillRowsArray();
    Boolean redimension();

    WFRInheritanceDlg * getParentDlog() { return m_parentDlog; }

    evm_multimenu * m_popup_menu;
    virtual evm_multimenu * create_popup_menu();

    virtual void SelectionChange();

public:

    WFRInheritanceRowsSheet(WFRInheritanceDlg *parent, Widget sheet, Widget HSB, Widget VSB);
    ~WFRInheritanceRowsSheet();

    virtual void Unhide();

    const char *GetSelectedWFTName() { return m_selected_wft_name.c_str(); }
    void SelectAll();
    void Refresh(const char *selected_wft_name);

    virtual void EntryCellChange(int ss_row, int ss_col);
    virtual Boolean CanEntryCellChange(int row, int col);
    virtual void FetchCellStyle(int row, int col, SHStyleData *style);
    virtual void PostBGMenu(int row, int col, XEvent *event );
    virtual char * FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp);
    
    virtual int GetNumOfObjectRows();
    virtual int GetNumOfDisplayRows();
    virtual int GetNumOfObjectCols();
    virtual int GetNumOfDisplayCols();

    void GetSelRealRowsList(std::vector<int> &rowList);

    // this go around is readonly
    virtual Boolean StoreCellText(int, int, const char *, Boolean, SHUndoEvent *) { return True; }

    static void do_Rows_menu( Widget, XtPointer, XtPointer );
};

//////////////////////////////////////////////////////////////////////////
////////////////////// WFRInheritanceTablesSheet /////////////////////////
//////////////////////////////////////////////////////////////////////////
class WFRInheritanceTablesSheet : public SpreadsheetInterface
{
    WFRInheritanceAdapter * m_adapter;
    WFRInheritanceDlg * m_parentDlog;
    std::vector <std::string> m_vTables;

protected:

    virtual void makeCell(int ss_row, int ss_col);
    const char * getCellText(int row, int col);

    void zapCache(bool bList = true);
    void makeAllCells();
    void fillWFTsArray();
    Boolean redimension();

    WFRInheritanceDlg * getParentDlog() { return m_parentDlog;}

public:

    WFRInheritanceTablesSheet(WFRInheritanceDlg *parent, Widget sheet, Widget HSB, Widget VSB);
    ~WFRInheritanceTablesSheet();

    virtual void Unhide();

    const char *GetSelectedWFTName();
    void Refresh();

    virtual void EntryCellChange(int ss_row, int ss_col);
    virtual Boolean CanEntryCellChange(int row, int col);
    virtual void FetchCellStyle(int row, int col, SHStyleData *style);
    // for single selection behaviour
    virtual char * FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp);
    
    virtual int GetNumOfObjectRows();
    virtual int GetNumOfDisplayRows();
    virtual int GetNumOfObjectCols();
    virtual int GetNumOfDisplayCols();

    // this go around is readonly
    virtual Boolean StoreCellText(int, int, const char *, Boolean, SHUndoEvent *) { return True; }
};

//////////////////////////////////////////////////////////////////////////
////////////////////// WFRInheritanceDlg /////////////////////////////////
//////////////////////////////////////////////////////////////////////////
class WFRInheritanceDlg 
{
protected:
    Widget  _wfrInheritanceForm;
    Widget  _okButton;
    Widget  _applyButton;

    WFRInheritanceRowsSheet * m_RowsSheet;
    WFRInheritanceTablesSheet * m_TablesSheet;
    std::string m_active_wft_name; // active WaveformTable

    void finalize_dlog(Widget workArea);

public:
    // pass the basis for the dialog. This will be the wfRowInheritForm
    WFRInheritanceDlg(Widget mainForm, Widget workArea, Widget okButton, Widget applyButton);
    ~WFRInheritanceDlg();

    WFRInheritanceRowsSheet * getRowsSheet() { return m_RowsSheet; }
    WFRInheritanceTablesSheet * getTablesSheet() { return m_TablesSheet; }

    void UnhideSheetsCols();

    void Show(const char *active_wft_name);
    void Refresh(const char *active_wft_name);
    void Hide();
    void Disable(Boolean enable);
    Boolean IsManaged();

    const char *GetActiveWFTName() { return m_active_wft_name.c_str(); }
    void GetSelectionInfo(std::string &sel_wft_name, std::vector<int> &rowList);
};

