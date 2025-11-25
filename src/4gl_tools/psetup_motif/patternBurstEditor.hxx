////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#pragma once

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

enum SESSION_DATA_TAG {
    PATTERN_SETUP_NAME = 0
};

class BurstSheet;
class BurstRowContext;

extern EW_Editor * burstBuilder(EW_LayoutManager * lo, void * toolkit_data, EW_Context * context);

//******************************************************************************
//
//     V  I  E  W  D  A  T  A     H  O  L  D  E  R 
//
//******************************************************************************
class BurstViewData : public EditorViewData
{
    protected:
        BurstRowContext * m_current_context;
        std::string m_psetup_name;

        // the burst panel supports 2 sheets. So we have to add the additional
        // savings here....
        // 
        // scrollbar settings
        int m_charEngineSheet_vsb;
        int m_charEngineSheet_hsb;

        // entry cell settings
        int m_charEngineSheet_entry_row;
        int m_charEngineSheet_entry_col;

        int m_num_charEngineSheet_rows;
        int m_num_charEngineSheet_cols;

        int *m_charEngineSheet_row_heights;
        int *m_charEngineSheet_col_widths;

        // need to know where the sash was
        int m_sash_position;

        virtual void clearView();

    public:
        BurstViewData(PSetupToolApp *);
        ~BurstViewData();

        /// needed by MakeEditorContet to create the BurstContext
        const char * GetContextName();
        const EW_Context * GetRowContext(int) { return (const EW_Context*)m_current_context;}

        // return root (EVO_PatSetup) object name
        const char * GetPSetupName() { return m_psetup_name.c_str(); }

        /// some one thinks that the context has changed. Unregister your current
        /// tree, build your new tree, and register along the way
        virtual void ContextChanged(const EW_Context* cxt);
        virtual EW_Context * MakeEditorContext();

        void StoreView(EW_Editor* editor);
        void ApplyView(EW_Editor* editor);
};

//******************************************************************************
//
//     B U R S T   R O W   C O N T E X T 
//
//******************************************************************************
class BurstRowContext : public EW_Context
{
    protected:
        BurstViewData * _sharedBurstView;

    public:
        BurstRowContext(const char * psetup_name, BurstViewData* sharedBurstView);
        ~BurstRowContext();

        BurstViewData * GetEditorView() {return _sharedBurstView;}
};

//******************************************************************************
//
//     B U R S T   S H E E T   A D A P T E R
//
//******************************************************************************
class    BurstSheetAdapter : public ViewSheetAdapter
{
    public:
        BurstSheetAdapter(){};
        ~BurstSheetAdapter() {};

        int SSRowToObj(int ss_row) { return ss_row - 1;}
};

//******************************************************************************
//
//     B U R S T    S   H   E   E   T
//
//******************************************************************************
class BurstSheet : public EditorSheet
{
    protected:
        BurstSheetAdapter *m_adapter; // talks w/ our cache table
        ev_object_finder * m_pattern_finder;
        ev_object_finder * m_label_finder;

        // returns the object or NULL
        virtual BaseSymbol *getCellObject(int row, int col) {return NULL;}
        virtual void spawnPatternTool(int ss_row, int ss_col);

        virtual evm_multimenu * create_popup_menu();
        virtual Boolean calculate_internals();
        const char * getColumnHeading(int ss_col);

        virtual void makeCell(int ss_row, int ss_col);
        virtual void zapCache();
        /// get our real view data
        virtual BurstViewData * getBurstViewData();

        /// get the view converted to TreeEditorViewData, but since the clock's view is not
        /// tree based, then return NULL
        virtual TreeEditorViewData * getTreeViewData() {return NULL;}

        /// get the view converted to the base class editor view
        virtual EditorViewData * getViewData(){return (EditorViewData*)getBurstViewData();}

        virtual Boolean storeCellText( int row, int col, const char *text,
                                       Boolean isCellOp, SHUndoEvent * doEvent=NULL);

        // get the text of the object or NULL
        virtual const char* getCellObjectText(int row, int col, ev_ExprDisplayMode displayMode,
                                              Boolean autoCreateOK = True);

        int columnToBurstMenu(int ss_col);

        void setupNumMenu(int, int);
        void setupActionMenu(int ss_row, int ss_col);
        void setupLabelMenu(int ss_row, int ss_col);
        void setupPatternMenu(int ss_row, int ss_col);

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

        bool getRequiredData(EVO_PatSetup **psetup, int &burst_index);
        void refreshBrowser();
        UTL::BURST_ACTION getPreviousRowAction(int ss_row);
        void fillPatternLabel(EVO_TIPattern *pat_ptr, char_list_xt *LabelItems);
        void setBurstLabel(const char *label_str);
        void setAction(const char *action_name);

    public:
        BurstSheet(EW_Editor* ed,Arg args[], Cardinal ac, Widget sheet, Gcm *gcm, int numRows);
        ~BurstSheet();

        void FetchCellStyle( int ss_row, int ss_col, SHStyleData *style);
        virtual void DrawCell(int ss_row, int ss_col);
        virtual void PostBGMenu(int row, int col, XEvent *event );
        virtual ViewSheetAdapter * GetSheetAdapter()  {return m_adapter;}

        Boolean MouseEvent(int ss_row, int ss_col, XEvent *event);

        void SetBestGuessColWidths();
        virtual void InsertMainRow(int row_index);

        virtual int GetNumOfObjectRows();
        virtual int GetNumOfDisplayRows();
        virtual int GetNumOfObjectCols();
        virtual int GetNumOfDisplayCols();

        void ProcessInsertRows(int nRowsToProcess, int atRow);
        void ProcessDeleteRows(int nDeleted, int fromRow);

        virtual PSetXMLEvtHandler * GetXMLEvtHandler();

        Boolean CanAutoAddRow(int , int ) { return True; }
        Boolean IsAllowed(EW_ENTRY_ID entry_id);
        virtual void EntryCellChange(int ss_row, int ss_col);
        virtual Boolean DoCustomCut();

        void SetAction(int ss_row, const char *action_name);
        void SetLabel(int ss_row, const char *label, bool bStart);

        void InsertActionRows();
        void AppendActionRows();
        void DeleteActionRows();
        void Unhide();

        void AbortDialogs();
        void DisableDialogs(Boolean enable);

        void invokeLabelFinder();
        void invokePatternFinder();

        void spawnExprTool(int ss_row, int ss_col);

        static void labelFinder_changeCB(Widget, XtPointer client, XtPointer call );
        static void labelFinder_mapCB(Widget, XtPointer client_data, XtPointer );
        static void patternFinder_changeCB(Widget, XtPointer client, XtPointer call );
        static void patternFinder_mapCB(Widget, XtPointer client_data, XtPointer );

        static void do_number_menu( Widget, XtPointer, XtPointer );
        static void do_action_menu( Widget, XtPointer, XtPointer );
        static void do_action_sub_menu( Widget, XtPointer, XtPointer );
        static void do_label_menu( Widget, XtPointer, XtPointer );
        static void do_pattern_menu( Widget, XtPointer, XtPointer );
};

//******************************************************************************
//
//     C H A R E N G I N E    S   H   E   E   T
//
//******************************************************************************
class CharEngineSheet : public EditorSheet
{
    protected:
        ViewSheetAdapter *m_adapter; // talks w/ our cache table

        // returns the object or NULL
        virtual BaseSymbol *getCellObject(int row, int col) {return NULL;}

        virtual evm_multimenu * create_popup_menu();
        virtual Boolean calculate_internals();

        virtual void makeCell(int ss_row, int ss_col);
        virtual void zapCache();
        /// get our real view data
        virtual BurstViewData * getBurstViewData();

        /// get the view converted to TreeEditorViewData, but since the clock's view is not
        /// tree based, then return NULL
        virtual TreeEditorViewData * getTreeViewData() {return NULL;}

        /// get the view converted to the base class editor view
        virtual EditorViewData * getViewData(){return (EditorViewData*)getBurstViewData();}

        virtual Boolean storeCellText( int row, int col, const char *text,
                                       Boolean isCellOp, SHUndoEvent * doEvent=NULL);

        // get the text of the object or NULL
        virtual const char* getCellObjectText(int row, int col, ev_ExprDisplayMode displayMode,
                                              Boolean autoCreateOK = True);

        int toCharEngineMenu(int, int);

        void setupCharEngineMenu(int ss_row, int ss_col);

    public:
        CharEngineSheet(EW_Editor* ed,Arg args[], Cardinal ac, Widget sheet, Gcm *gcm, int numRows);
        ~CharEngineSheet();

        void FetchCellStyle( int ss_row, int ss_col, SHStyleData *style);
        virtual void PostBGMenu(int row, int col, XEvent *event );
        virtual ViewSheetAdapter * GetSheetAdapter()  {return m_adapter;}

        void SetBestGuessColWidths();

        virtual int GetNumOfObjectRows();
        virtual int GetNumOfDisplayRows();
        virtual int GetNumOfObjectCols();
        virtual int GetNumOfDisplayCols();

        void Unhide() { SetBestGuessColWidths(); }
        Boolean CanAutoAddRow(int , int ) { return False; }
        Boolean IsAllowed(EW_ENTRY_ID entry_id);
        virtual void EntryCellChange(int ss_row, int ss_col);

        static void do_charEngine_menu( Widget, XtPointer, XtPointer );
};

//******************************************************************************
//
//      B U R S T   E D I T O R
//
//******************************************************************************
class BurstEditor : public PSetupEditor
{
    protected:
        evm_pane_manager * m_pane_manager;

        BurstSheet*         m_burst_sheet;
        CharEngineSheet*    m_charEngine_sheet;

        Widget spreadsheet;

        Widget _charEngineVSB;
        Widget _charEngineHSB;


    public:
        BurstEditor(EW_LayoutManager * lo, Widget parent,
                    EW_Context * context, Gcm *gcm);
        ~BurstEditor();

        BurstSheet*       GetSheet()           { return m_burst_sheet; }
        CharEngineSheet*  GetCharEngineSheet() { return m_charEngine_sheet; }
        evm_pane_manager* GetPaneManager()     { return m_pane_manager; }

        Boolean IsAllowed(EW_ENTRY_ID entry_id);

        virtual void SetEditorMenus(EW_EntryValue * value );

        virtual void onMenuSelect(EW_Event *, EW_Element * from_element);
        virtual void onToolbarSelect(EW_Event *event, EW_Element * from_element);

        /// by default must redraw all
        virtual void FlushContents(Boolean suppressRedraw=False);
        virtual void SetContext(EW_Context* ctx);

        virtual void PushContext(EW_Context *cxt);
        void Unhide();

        Widget GetCharEngineVSB() {return _charEngineVSB;}
        Widget GetCharEngineHSB() {return _charEngineHSB;}

        virtual void ResetInternals(Boolean suppressRedraw=False);
        void AbortDialogs();
        void DisableDialogs(Boolean enable);
};

//******************************************************************************
//
//     PBurstXmlParser
//
//******************************************************************************

/** The XMLEvtHandler consists of a bunch of callback methods, which 
    are to be overridden to respond to various events that occur over 
    the course of parsing the file. You must subclass this so as you
    can read the contents of the file. There are default empty
    implementations for each method, so you only need to override the
    ones you really need. 
*/
class PBurstXmlParser : public PSetXMLEvtHandler
{
 private :
  char * m_pattern_string;

 public:
  PBurstXmlParser(BurstSheet *sheet );
  virtual ~PBurstXmlParser();
  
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

