////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////

#ifndef _FORMAT_SET_HXX_
#define _FORMAT_SET_HXX_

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
#endif
#ifndef _gcm_enh_hxx_
#include <gcm_enh.hxx>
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

class FormatSetRowContext;
class FormatSetSheet;

extern EW_Editor * formatSetBuilder(EW_LayoutManager * molo, void * toolkit_data, EW_Context * context);

//******************************************************************************
//
//     V  I  E  W  D  A  T  A     H  O  L  D  E  R 
//
//******************************************************************************
class FormatSetViewData : public EditorViewData
{
    protected:
        FormatSetRowContext * m_current_context;

        // the formatset panel supports 2 sheets. So we have to add the additional
        // savings here....

        // scrollbar settings
        int m_cmpSheet_vsb;
        int m_cmpSheet_hsb;

        // entry cell settings
        int m_cmpSheet_entry_row;
        int m_cmpSheet_entry_col;

        int m_num_cmpSheet_rows;
        int m_num_cmpSheet_cols;

        int *m_cmpSheet_row_heights;
        int *m_cmpSheet_col_widths;

        // current page type
        evWaveformFormatType m_page_type;

        virtual void clearView();

    public:
        FormatSetViewData(PSetupToolApp *);
        ~FormatSetViewData();

        /// needed by MakeEditorContet to create the FormatSetRowContext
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
//     F O R M A T S E T   R O W   C O N T E X T 
//
//******************************************************************************
class FormatSetRowContext : public EW_Context
{
    protected:
        FormatSetViewData * _sharedFormatSetView;

    public:
        FormatSetRowContext(const char * pfs_name, FormatSetViewData* sharedFormatSetView);
        ~FormatSetRowContext();

        FormatSetViewData * GetEditorView() { return _sharedFormatSetView; }
};

//******************************************************************************
//
//     F O R M A T S E T   S H E E T   A D A P T E R 
//
//******************************************************************************
class    FormatSetSheetAdapter : public ViewSheetAdapter
{
    public:
        FormatSetSheetAdapter() {};
        ~FormatSetSheetAdapter() {};

        int SSRowToObj(int ss_row);
        int SSRowToSubRow(int ss_row);
};

//******************************************************************************
//
//      F O R M A T S E T   E D I T O R
//
//******************************************************************************
class FormatSetEditor : public PSetupEditor
{
    protected:
        evm_tab_manager * m_tab_manager;

        // for now laying the two pages out this way
        FormatSetSheet * m_drive_sheet;
        FormatSetSheet * m_compare_sheet;

        FormatSetSheet * makePage(const char * name, evWaveformFormatType sheet_type, Gcm *gcm);

    public:

        FormatSetEditor(EW_LayoutManager * lo, Widget parent, 
                     EW_Context * context, Gcm *gcm);
        ~FormatSetEditor();

        virtual EditorSheet * GetSheet();
        FormatSetSheet * GetDrvSheet() { return  m_drive_sheet; }
        FormatSetSheet * GetCmpSheet() { return  m_compare_sheet; }

        evWaveformFormatType GetSelectedTabType();
        bool SetSelectedTabType(const evWaveformFormatType type);

        evm_tab_manager* GetTabManager()     { return m_tab_manager; }

        Boolean IsAllowed(EW_ENTRY_ID entry_id);

        virtual void SetEditorMenus(EW_EntryValue * value );
        void ShowContents(Boolean suppressUpdates=False);

        virtual void onMenuSelect(EW_Event *, EW_Element * from_element);
        virtual void onToolbarSelect(EW_Event *event, EW_Element * from_element);

        /// by default must redraw all
        virtual void FlushContents(Boolean suppressRedraw=False);
        virtual void SetContext(EW_Context* ctx);

        void Unhide();

        Widget GetDrvHSB();
        Widget GetDrvVSB();
        Widget GetCmpHSB();
        Widget GetCmpVSB();

        virtual void ResetInternals(Boolean suppressRedraw=False);
        void AbortDialogs();
        void DisableDialogs(Boolean enable);

        /// handles the page changes between Drive and Compare
        static void page_changed_cb(Widget, XtPointer clientData, XtPointer calldata);
};

//******************************************************************************
//
//      F O R M A T S E T   S H E E T
//
//******************************************************************************
class FormatSetSheet : public EditorSheet
{
protected:
    evWaveformFormatType m_type;
    FormatSetSheetAdapter *m_adapter; // talks w/ our cache table

    // returns the object or NULL
    virtual BaseSymbol *getCellObject(int row, int col) {return NULL;}

    virtual evm_multimenu * create_popup_menu();
    virtual Boolean calculate_internals();
    const char * getColumnHeading(int ss_col);

    virtual void makeCell(int ss_row, int ss_col);
    virtual void zapCache();

    // get the view converted to the base class editor view
    virtual EditorViewData * getViewData() { return (EditorViewData*)getFormatSetViewData(); }
    // get the view converted to TreeEditorViewData, but since the formatset's view is not
    // tree based, then return NULL
    virtual TreeEditorViewData * getTreeViewData() { return NULL; }
    // get our real view data
    virtual FormatSetViewData * getFormatSetViewData();

    UNO_FormatSet * getFormatSetObject();
    int getMaxNumEvents();
    // Is included through the Theme interface?
    Boolean IsReadOnly();

    virtual Boolean storeCellText(int row, int col, const char *text,
                                  Boolean isCellOp, SHUndoEvent * doEvent=NULL);

    // get the text of the object or NULL
    virtual const char* getCellObjectText(int row, int col, ev_ExprDisplayMode displayMode,
                                          Boolean autoCreateOK = True);

    int columnToFSetMenu(int ss_col);

    void setupNameMenu(int ss_row, int ss_col);
    void setupNumDataMenu(int ss_row, int ss_col);
    void setupEntryStateMenu(int ss_row, int ss_col);
    void setupEventsMenu(int ss_row, int ss_col);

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

    int getMainRow(int ss_row);
    int getMaxMainRows();

    // does not include toRow
    void insertRows(int fromRow, int toRow, Boolean atEnd= False);
    // does not include toRow
    void deleteRows(int fromRow, int toRow);

    void GetFSetStates(int ss_row, int ss_col, std::vector<const char *> &states);
    void RebuildFSetStatesSubMenu(int ss_row, int ss_col);

    void setState(const char *stateStr);

    Widget m_HelpDlg;
    void showHelpDlg(int ss_col);

   public:
       FormatSetSheet(EW_Editor* ed,Arg args[], Cardinal ac, Widget sheet, Gcm *gcm, evWaveformFormatType type);
       ~FormatSetSheet();

       void FetchCellStyle( int ss_row, int ss_col, SHStyleData *style);
       virtual void PostBGMenu(int row, int col, XEvent *event );
       virtual ViewSheetAdapter * GetSheetAdapter()  {return m_adapter;}

       Boolean FetchCellOverlap(int ss_row, int ss_col, int &toRow, int &toCol,
                                int &obscuringRow, int &obscuringCol);

       virtual void SelectionChange();

       //Boolean MouseEvent(int ss_row, int ss_col, XEvent *event);
       
       void SetBestGuessColWidths();
       virtual void InsertMainRow(int fs_index);

       void SetNumDataFiled(int, const char*);
       bool SetEventField(int, int, int, const char*);

       void MoveCursorDown();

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

       void AbortDialogs();
       void DisableDialogs(Boolean enable);

       void InsertFormatSetRows();
       void AppendFormatSetRows();
       void DeleteFormatSetRows();

       void InsertEventCols(bool atEnd = False);
       void DeleteEventCols();

       void Unhide();

       static void do_name_menu( Widget, XtPointer, XtPointer );
       static void do_num_data_menu( Widget, XtPointer, XtPointer );
       static void do_available_menu( Widget, XtPointer, XtPointer );
       static void do_direction_menu( Widget, XtPointer, XtPointer );
       static void do_entry_state_menu( Widget, XtPointer, XtPointer );
       static void do_events_menu( Widget, XtPointer, XtPointer );
       static void do_set_state_menu( Widget, XtPointer, XtPointer );
};

//******************************************************************************
//
//     FormatSetXmlParser
//
//******************************************************************************

/** The XMLEvtHandler consists of a bunch of callback methods, which 
    are to be overridden to respond to various events that occur over 
    the course of parsing the file. You must subclass this so as you
    can read the contents of the file. There are default empty
    implementations for each method, so you only need to override the
    ones you really need. 
*/
class FormatSetXmlParser : public PSetXMLEvtHandler
{
 private :
  char * m_fset_string;

  protected:

 public:
  FormatSetXmlParser(FormatSetSheet *sheet );
  virtual ~FormatSetXmlParser();
  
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

