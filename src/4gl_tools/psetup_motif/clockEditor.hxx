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

#ifndef _CLOCK_HXX_
#define _CLOCK_HXX_

#include <stdio.h>
#include <stdlib.h>

#ifndef _Xm_h
#include <Xm/Xm.h>
#endif
#ifndef SYMTAB_HXX
#endif

#ifndef _tool_frames_hxx_
#include "tool_frames.hxx"
#endif

#ifndef EVM_PANE_MANAGER_HXX
#include <evm_pane_manager.hxx>
#endif

// sbadalya 151315 02-12-2014
class spec_finder;

class ClockSheet;
class TimingRowContext;
const int TIMING_CONTROL_HEIGHT = 35;

extern EW_Editor * clockBuilder(EW_LayoutManager * lo, void * toolkit_data, EW_Context * context);

//******************************************************************************
//
//     V  I  E  W  D  A  T  A     H  O  L  D  E  R 
//
//******************************************************************************
class ClockViewData : public EditorViewData
{
    protected:
        TimingRowContext * m_current_context;

        // the clock panel supports 3 sheets. So we have to add the additional
        //  savings here....
        //  
        // scrollbar settings
        int m_instrSheet_vsb;
        int m_instrSheet_hsb;

        // entry cell settings
        int m_instrSheet_entry_row;
        int m_instrSheet_entry_col;

        int m_num_instrSheet_rows;
        int m_num_instrSheet_cols;

        int *m_instrSheet_row_heights;
        int *m_instrSheet_col_widths;

        // scrollbar settings
        int m_syncSheet_vsb;
        int m_syncSheet_hsb;

        // entry cell settings
        int m_syncSheet_entry_row;
        int m_syncSheet_entry_col;

        int m_num_syncSheet_rows;
        int m_num_syncSheet_cols;

        int *m_syncSheet_row_heights;
        int *m_syncSheet_col_widths;

        // need to know where the sash was
        int m_sash_position;
        int m_sash2_position;

        virtual void clearView();

    public:
        ClockViewData(PSetupToolApp *);
        ~ClockViewData();

        /// needed by MakeEditorContet to create the TimingContext
        const char * GetContextName();
        const EW_Context * GetRowContext(int) { return (const EW_Context*)m_current_context;}

        /// some one thinks that the context has changed. Unregister your current
        /// tree, build your new tree, and register along the way
        virtual void ContextChanged(const EW_Context* cxt);
        virtual EW_Context * MakeEditorContext();

        void StoreView(EW_Editor* editor);
        void ApplyView(EW_Editor* editor);

};

//******************************************************************************
//
//     T I M I N G   R O W   C O N T E X T 
//
//******************************************************************************
class TimingRowContext : public EW_Context
{
    protected:
        ClockViewData * _sharedTimingView;

    public:
        TimingRowContext(const char * psetup_name, ClockViewData* _sharedTimingView);
        ~TimingRowContext();

        ClockViewData * GetEditorView() {return _sharedTimingView;}
};

class    ClockSheetAdapter : public ViewSheetAdapter
{
    public:
        ClockSheetAdapter(){};
        ~ClockSheetAdapter() {};

        int SSRowToObj(int ss_row);
};

class    SyncSheetAdapter : public ViewSheetAdapter
{
    public:
        SyncSheetAdapter(){};
        ~SyncSheetAdapter() {};

        int SSRowToObj(int ss_row) { return ss_row - 1;}
};


class InstrumentSheetAdapter   : public ViewSheetAdapter
{
    public:
        InstrumentSheetAdapter(){};
        ~InstrumentSheetAdapter() {};

        int SSRowToObj(int ss_row) { return ss_row - 1;}
};

//******************************************************************************
//
//     C L O C K I N G    S   H   E   E   T
//
//******************************************************************************
class ClockSheet : public EditorSheet
{
    protected:
        ClockSheetAdapter *m_adapter; // talks w/ our cache table            
        pm_cache * m_icons;
        utlObjectFinderDialog * m_object_finder;

        // returns the object or NULL
        virtual BaseSymbol *getCellObject(int row, int col) {return NULL;}
        virtual Expr * getCellExpr( int ss_row, int ss_col );
    
        virtual evm_multimenu * create_popup_menu();
        virtual Boolean calculate_internals(); 
        const char * getColumnHeading(int ss_col);
        EV_TS_DisplayFields getDataField(int ss_col);

        virtual void makeCell(int ss_row, int ss_col);
        virtual void zapCache();
        /// get our real view data
        virtual ClockViewData * getClockViewData();
        int SSRowToSubRow(int ss_row);

        /// get the view converted to TreeEditorViewData, but since the clock's view is not
        /// tree based, then return NULL
        virtual TreeEditorViewData * getTreeViewData() {return NULL;}

        /// get the view converted to the base class editor view
        virtual EditorViewData * getViewData(){return (EditorViewData*)getClockViewData();}

        virtual Boolean storeCellText( int row, int col, const char *text,
                                       Boolean isCellOp, SHUndoEvent * doEvent=NULL);

        // get the text of the object or NULL
        virtual const char* getCellObjectText(int row, int col, ev_ExprDisplayMode displayMode, 
                                              Boolean autoCreateOK = True);

        int columnToClockMenu(int ss_col);

        void setupNameMenu(int ss_row, int ss_col);
        void setupPPMenu(int ss_row, int ss_col);
        void setupExprMenu(int ss_row, int ss_col);
        void setupWfTsMenu(int ss_row, int ss_col);
        void setupDisCompressMenu(int ss_row, int ss_col);  //SPR161328 Add menu for Disable Compression field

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
         * @return False if an invalid row is given or if the result is non sensical.
         */
        virtual Boolean getSelectRegion(int fromRow, int toRow, int& fromMainRow, int& toMainRow);

        // does not include toRow
        void insertRows(int fromRow, int toRow, Boolean atEnd= False);
        // does not include toRow
        void deleteRows(int fromRow, int toRow);

        bool isWaveformRefExists(const char* wfr);

        int getMaxWFTablesByRow();

    public:
        ClockSheet(EW_Editor* ed,Arg args[], Cardinal ac, Widget sheet, Gcm *gcm, int numRows);
        ~ClockSheet();

        void FetchCellStyle( int ss_row, int ss_col, SHStyleData *style);
        virtual void DrawCell(int ss_row, int ss_col);
        virtual void PostBGMenu(int row, int col, XEvent *event );
        virtual ViewSheetAdapter * GetSheetAdapter()  {return m_adapter;}

        Boolean FetchCellOverlap(int ss_row, int ss_col, int &toRow, int &toCol,
                                 int &obscuringRow, int &obscuringCol);

        Boolean MouseEvent(int ss_row, int ss_col, XEvent *event);

        void SetBestGuessColWidths();
        virtual void InsertMainRow(int wf_index);

        virtual int GetNumOfObjectRows();
        virtual int GetNumOfDisplayRows();
        virtual int GetNumOfObjectCols();
        virtual int GetNumOfDisplayCols();

        void ProcessInsertRows(int nRowsToProcess, int atRow);
        void ProcessDeleteRows(int nDeleted, int fromRow);

        virtual PSetXMLEvtHandler * GetXMLEvtHandler();

        Boolean CanAutoAddRow(int , int ){return True;}
        Boolean IsAllowed(EW_ENTRY_ID entry_id);
        virtual void EntryCellChange(int ss_row, int ss_col);
        Boolean DoCustomCut();

        void SetToggle(Boolean toggleSet, int menu_id);
        void SetSelectedPrimary(Boolean enable);
        void SetSelectedDisableCompression(Boolean enable);  //SPR161328 Add menu for Disable Compression field 
        void invokeWaveformTableFinder();
        void InsertWaveformRefRows();
        void AppendWaveformRefRows();
        void DeleteWaveformRefRows();
        void InsertWaveformTableCols(bool atEnd = false);
        void DeleteWaveformTableCols();
        void Unhide();

        void AbortDialogs();
        void DisableDialogs(Boolean enable);

        const char *GetWaveformTableNameByRow(int ss_row);

        static void do_name_menu( Widget, XtPointer, XtPointer );
        static void do_primary_menu( Widget, XtPointer, XtPointer );
        static void do_user_value_menu( Widget, XtPointer, XtPointer );
        static void do_wfts_menu( Widget, XtPointer, XtPointer );
        static void do_disable_compression_menu(Widget, XtPointer, XtPointer);  //SPR161328 Add menu for Disable Compression field 

        static void changeTimeSetCB(Widget, XtPointer clientData, XtPointer);
};

class SyncSheet : public EditorSheet
{
    protected:
        SyncSheetAdapter *m_adapter; // talks w/ our cache table            

        // returns the object or NULL
        virtual BaseSymbol *getCellObject(int row, int col) {return NULL;}
        virtual Expr * getCellExpr( int ss_row, int ss_col );
    
        virtual evm_multimenu * create_popup_menu();
        virtual Boolean calculate_internals(); 
        const char * getColumnHeading(int ss_col);
        EV_TS_DisplayFields getDataField(int ss_row, int ss_col);

        virtual void makeCell(int ss_row, int ss_col);
        virtual void zapCache();
        /// get our real view data
        virtual ClockViewData * getClockViewData();

        virtual EV_String * serialize(int ss_row, int main_row, int mode = 0);

        /// get the view converted to TreeEditorViewData, but since the clock's view is not
        /// tree based, then return NULL
        virtual TreeEditorViewData * getTreeViewData() {return NULL;}

        /// get the view converted to the base class editor view
        virtual EditorViewData * getViewData(){return (EditorViewData*)getClockViewData();}


        virtual Boolean storeCellText( int row, int col, const char *text,
                                       Boolean isCellOp, SHUndoEvent * doEvent=NULL);

        // get the text of the object or NULL
        virtual const char* getCellObjectText(int row, int col, ev_ExprDisplayMode displayMode, 
                                              Boolean autoCreateOK = True);

        int columnToSyncMenu(int ss_col);

        void setupNameMenu(int ss_row, int ss_col);
        void setupPPMenu(int ss_row, int ss_col);
        void setupExprMenu(int ss_row, int ss_col);

        virtual Boolean getSelectRegion(int fromRow, int toRow, int& fromMainRow, int& toMainRow);

        // does not include toRow
        void insertRows(int fromRow, int toRow, Boolean atEnd= False);
        // does not include toRow
        void deleteRows(int fromRow, int toRow);

        // sbadalya 151315 02-12-2014
        const char *GetCellString(int row, int col, ev_ExprDisplayMode mode);

    public:
        SyncSheet(EW_Editor* ed,Arg args[], Cardinal ac, Widget sheet, Gcm *gcm, int numRows);
        ~SyncSheet();

        void FetchCellStyle( int ss_row, int ss_col, SHStyleData *style);
        virtual void DrawCell(int ss_row, int ss_col);
        virtual void PostBGMenu(int row, int col, XEvent *event );
        virtual ViewSheetAdapter * GetSheetAdapter()  {return m_adapter;}

        void SetBestGuessColWidths();
        virtual void InsertMainRow(int wf_index);
        virtual PSetXMLEvtHandler * GetXMLEvtHandler();

        virtual int GetNumOfObjectRows();
        virtual int GetNumOfDisplayRows();
        virtual int GetNumOfObjectCols();
        virtual int GetNumOfDisplayCols();

        void SetToggle(Boolean toggleSet, int menu_id);
        void SetSelectedPrimary(Boolean enable);
        void InsertSyncRows();
        void AppendSyncRows();
        void DeleteSyncRows();
        void Unhide();
        Boolean CanAutoAddRow(int , int ){return True;}
        Boolean IsAllowed(EW_ENTRY_ID entry_id);
        void EntryCellChange(int ss_row, int ss_col);
        Boolean DoCustomCut();

        static void do_name_menu( Widget, XtPointer, XtPointer );
        static void do_primary_menu( Widget, XtPointer, XtPointer );
        static void do_user_value_menu( Widget, XtPointer, XtPointer );
};


class InstrumentSheet : public EditorSheet
{
    protected:
        InstrumentSheetAdapter*   m_adapter; // talks w/ our cache table            

        virtual BaseSymbol *getCellObject(int row, int col) {return NULL;}
        virtual Expr * getCellExpr( int ss_row, int ss_col );
    
        virtual evm_multimenu * create_popup_menu();
        virtual Boolean calculate_internals(); 
        const char * getColumnHeading(int ss_col);
        EV_IR_DataFields getDataField(int ss_row, int ss_col);

        virtual void makeCell(int ss_row, int ss_col);
        virtual void zapCache()  {  if(m_adapter) m_adapter->Zap();  }
        /// get our real view data
        virtual ClockViewData * getClockViewData();

        virtual EV_String * serialize(int ss_row, int main_row, int mode = 0);

        /// get the view converted to TreeEditorViewData, but since the clock's view is not
        /// tree based, then return NULL
        virtual TreeEditorViewData * getTreeViewData() {return NULL;}
   
        /// get the view converted to the base class editor view
        virtual EditorViewData * getViewData(){return (EditorViewData*)getClockViewData();}
    
    
        virtual Boolean storeCellText( int row, int col, const char *text,
                                       Boolean isCellOp, SHUndoEvent * doEvent=NULL);
    
        // get the text of the object or NULL
        virtual const char* getCellObjectText(int row, int col, ev_ExprDisplayMode displayMode, 
                                              Boolean autoCreateOK = True);

        int columnToInstrumentMenu(int ss_col);

        //void setupTagMenu(int ss_row, int ss_col);
        void setupNameMenu(int ss_row, int ss_col);
        void setupPPMenu(int ss_row, int ss_col);
        void setupExprMenu(int ss_row, int ss_col);

        virtual Boolean getSelectRegion(int fromRow, int toRow, int& fromMainRow, int& toMainRow);

        // does not include toRow
        void insertRows(int fromRow, int toRow, Boolean atEnd= False);
        // does not include toRow
        void deleteRows(int fromRow, int toRow);

        // sbadalya 151315 02-12-2014
        const char *GetCellString(int row, int col, ev_ExprDisplayMode mode);

    public:
        InstrumentSheet(EW_Editor* ed,Arg args[], Cardinal ac, Widget sheet, Gcm *gcm, int numRows);
        ~InstrumentSheet();

        void FetchCellStyle( int ss_row, int ss_col, SHStyleData *style);
        virtual void DrawCell(int ss_row, int ss_col);
        virtual void PostBGMenu(int row, int col, XEvent *event );
        virtual ViewSheetAdapter * GetSheetAdapter()  {return m_adapter;}
        
        void SetBestGuessColWidths();
        virtual void InsertMainRow(int wf_index);
        virtual PSetXMLEvtHandler * GetXMLEvtHandler();
        
        virtual int GetNumOfObjectRows();
        virtual int GetNumOfDisplayRows();
        virtual int GetNumOfObjectCols();
        virtual int GetNumOfDisplayCols();

        void InsertInstrRows();
        void AppendInstrRows();
        void DeleteInstrRows();
        void Unhide();
//        Boolean CanAutoAddRow(int , int ){return True;}
        Boolean IsAllowed(EW_ENTRY_ID entry_id);
        void EntryCellChange(int ss_row, int ss_col);
        Boolean DoCustomCut();

// Do we need this at all???? (aararaty)     void SetToggle(Boolean toggleSet, int menu_id);

        void SetSelectedPrimary(Boolean enable);
    //        void DeepClear(int ss_row, int groupId, const char * label);

        //static void do_tag_menu( Widget, XtPointer, XtPointer );
        static void do_name_menu( Widget, XtPointer, XtPointer );
        static void do_primary_menu( Widget, XtPointer, XtPointer );
        static void do_user_value_menu( Widget, XtPointer, XtPointer );
};


//******************************************************************************
//
//      C  l  O  C  K   E  D  I  T  O  R
//
//******************************************************************************
class ClockEditor : public PSetupEditor
{
    protected:
        evm_pane_manager * m_pane_manager;

        ClockSheet*      m_clock_sheet;
        InstrumentSheet* m_instr_sheet;
        SyncSheet*       m_sync_sheet;

        // sbadalya 151315 02-12-2014
        spec_finder *specParamFinder;
        Expr *specFinderExpr;

        Widget _control_form;
        Widget _autoCompute;
        Widget _frequencyRadio;
        Widget _periodRadio;
        Widget spreadsheet;

        Widget _syncVSB;
        Widget _syncHSB;
        Widget _instrVSB;
        Widget _instrHSB;


    public:

        ClockEditor(EW_LayoutManager * lo, Widget parent, 
                     EW_Context * context, Gcm *gcm);
        ~ClockEditor();

        ClockSheet*       GetSheet()           { return m_clock_sheet;  }
        InstrumentSheet*  GetInstrumentSheet() { return m_instr_sheet;  }
        SyncSheet*        GetSyncSheet()       { return m_sync_sheet;   }
        evm_pane_manager* GetPaneManager()     { return m_pane_manager; }

        Boolean IsAllowed(EW_ENTRY_ID entry_id);

        virtual void SetEditorMenus(EW_EntryValue * value );
        void ShowContents(Boolean suppressUpdates=False);
        void ApplyControlWidget(Widget w, Boolean value);

        virtual void onMenuSelect(EW_Event *, EW_Element * from_element);
        virtual void onToolbarSelect(EW_Event *event, EW_Element * from_element);

        /// by default must redraw all
        virtual void FlushContents(Boolean suppressRedraw=False);
        virtual void SetContext(EW_Context* ctx);

        virtual void PushContext(EW_Context *cxt);
        void Unhide();

        Widget GetSyncVSB() {return _syncVSB;}
        Widget GetSyncHSB() {return _syncHSB;}
        Widget GetInstrVSB() {return _instrVSB;}
        Widget GetInstrHSB() {return _instrHSB;}

        virtual void ResetInternals(Boolean suppressRedraw=False);
        void AbortDialogs();
        void DisableDialogs(Boolean enable);

        // sbadalya 151315 02-12-2014
        void spawnExprTool(const char *exprName);
        void CopyExprNameToClipboard(const char *exprName);
        void invokeSpecParamFinder(const char *exprString);
        bool isSpecParamFinderManaged();
        static void specFinderCb( Widget, XtPointer client, XtPointer );
        static void focusChangedCb(Widget w, XtPointer clientData, XtPointer);

        static void timing_control_cb(Widget w, XtPointer client_data, XtPointer call_data);

};



//******************************************************************************
//
//     ClockingXmlParser
//
//******************************************************************************

/** The XMLEvtHandler consists of a bunch of callback methods, which 
    are to be overridden to respond to various events that occur over 
    the course of parsing the file. You must subclass this so as you
    can read the contents of the file. There are default empty
    implementations for each method, so you only need to override the
    ones you really need. 
*/
class ClockingXmlParser : public PSetXMLEvtHandler
{
 private :
  char * m_waveformRef_string;

  protected:

 public:
  ClockingXmlParser(ClockSheet *sheet );
  virtual ~ClockingXmlParser();
  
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
//     SyncTimeSetXmlParser
//
//******************************************************************************

/** The XMLEvtHandler consists of a bunch of callback methods, which 
    are to be overridden to respond to various events that occur over 
    the course of parsing the file. You must subclass this so as you
    can read the contents of the file. There are default empty
    implementations for each method, so you only need to override the
    ones you really need. 
*/
class SyncTimeSetXmlParser : public PSetXMLEvtHandler
{
 private :
  char * m_tset_string;

  protected:

 public:
  SyncTimeSetXmlParser(SyncSheet *sheet );
  virtual ~SyncTimeSetXmlParser();
  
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
//     InstrumentTimeSetXmlParser
//
//******************************************************************************

class InstrumentTimeSetXmlParser : public PSetXMLEvtHandler
{
 private :
  char * m_pinName_string;
  //char *m_tag_string;

  protected:

 public:
  InstrumentTimeSetXmlParser(InstrumentSheet *sheet );
  virtual ~InstrumentTimeSetXmlParser();
  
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

#endif
