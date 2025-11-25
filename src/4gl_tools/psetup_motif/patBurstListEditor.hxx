////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////

#ifndef _PAT_BURST_LIST_HXX_
#define _PAT_BURST_LIST_HXX_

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

class PatBurstListRowContext;
class PatBurstListSheet;

extern EW_Editor * patBurstListBuilder(EW_LayoutManager * molo, void * toolkit_data, EW_Context * context);

//******************************************************************************
//
//     V  I  E  W  D  A  T  A     H  O  L  D  E  R 
//
//******************************************************************************
class PatBurstListViewData : public EditorViewData
{
    protected:
        PatBurstListRowContext * m_current_context;

    public:
        PatBurstListViewData(PSetupToolApp *);
        ~PatBurstListViewData();

        /// needed by MakeEditorContet to create the PatBurstListRowContext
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
//     P A T B U R S T L I S T   R O W   C O N T E X T 
//
//******************************************************************************
class PatBurstListRowContext : public EW_Context
{
    protected:
        PatBurstListViewData * _sharedPatBurstListView;

    public:
        PatBurstListRowContext(const char * pb_name, PatBurstListViewData* sharedPatBurstListView);
        ~PatBurstListRowContext();

        PatBurstListViewData * GetEditorView() { return _sharedPatBurstListView; }
};

//******************************************************************************
//
//     P A T B U R S T L I S T   S H E E T   A D A P T E R 
//
//******************************************************************************
class    PatBurstListSheetAdapter : public ViewSheetAdapter
{
    public:
        PatBurstListSheetAdapter() {};
        ~PatBurstListSheetAdapter() {};

        int SSRowToObj(int ss_row) { return ss_row - 1;}
};

//******************************************************************************
//
//     P A T B U R S T L I S T   S H E E T
//
//******************************************************************************
class PatBurstListSheet : public EditorSheet
{
protected:
    PatBurstListSheetAdapter *m_adapter;
    ev_object_finder * m_pburst_finder;
    pm_cache * m_icons;
    // use as flag too (is new burst row inherited ?)
    std::string m_parentPSetup;

    // returns the object or NULL
    virtual BaseSymbol *getCellObject(int row, int col) {return NULL;}

    virtual evm_multimenu * create_popup_menu();
    virtual Boolean calculate_internals();
    const char * getColumnHeading(int ss_col);

    virtual void makeCell(int ss_row, int ss_col);
    virtual void zapCache();

    // get the view converted to the base class editor view
    virtual EditorViewData * getViewData() { return (EditorViewData*)getPatBurstListViewData(); }
    // get the view converted to TreeEditorViewData, but since the patternBurstlist's view is not
    // tree based, then return NULL
    virtual TreeEditorViewData * getTreeViewData() { return NULL; }
    // get our real view data
    virtual PatBurstListViewData * getPatBurstListViewData();

    EVO_PatSetup * getPSetupObject();

    virtual Boolean storeCellText(int row, int col, const char *text,
                                  Boolean isCellOp, SHUndoEvent * doEvent=NULL);

    // get the text of the object or NULL
    virtual const char* getCellObjectText(int row, int col, ev_ExprDisplayMode displayMode,
                                          Boolean autoCreateOK = True);

    int columnToPatBurstListMenu(int ss_col);

    void setupNumMenu(int, int);
    void setupNameMenu(int, int);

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

    bool patBurstExists(const char * name);
    bool setInheritedParentName(const char * burst_name);

    // sbadalya 154742 11-17-2014
    Boolean isBlankAndEditableCell(int row, int col);

  public:
      PatBurstListSheet(EW_Editor* ed,Arg args[], Cardinal ac, Widget sheet, Gcm *gcm);
      ~PatBurstListSheet();

      void FetchCellStyle( int ss_row, int ss_col, SHStyleData *style);
      virtual void DrawCell(int ss_row, int ss_col);
      virtual void PostBGMenu(int row, int col, XEvent *event );
      virtual ViewSheetAdapter * GetSheetAdapter()  {return m_adapter;}

      Boolean MouseEvent(int ss_row, int ss_col, XEvent *event);

      void SetBestGuessColWidths();
      virtual void InsertMainRow(int pb_index);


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

      void InsertPatBurstRows();
      void AppendPatBurstRows();
      void DeletePatBurstRows();

      void SetPerSite(int, const char*);
      void SetParentPSetup(const char *parentPSetup) { m_parentPSetup = parentPSetup; }

      void AbortDialogs();
      void DisableDialogs(Boolean enable);
      void Unhide();

      void invokePatBurstFinder();

      static void patBurstFinder_changeCB(Widget, XtPointer client, XtPointer call );
      static void patBurstFinder_mapCB(Widget, XtPointer client_data, XtPointer );

      static void do_number_menu( Widget, XtPointer, XtPointer );
      static void do_name_menu( Widget, XtPointer, XtPointer );
};

//******************************************************************************
//
//     P A T B U R S T L I S T   E D I T O R
//
//******************************************************************************
class PatBurstListEditor : public PSetupEditor
{
    protected:
        PatBurstListSheet * m_pburst_list_sheet;
        Widget spreadsheet;

    public:

        PatBurstListEditor(EW_LayoutManager * lo, Widget parent,
                           EW_Context * context, Gcm *gcm);
        ~PatBurstListEditor();

        virtual EditorSheet * GetSheet() { return m_pburst_list_sheet; }

        Boolean IsAllowed(EW_ENTRY_ID entry_id);

        virtual void SetEditorMenus(EW_EntryValue * value );

        virtual void onMenuSelect(EW_Event *, EW_Element * from_element);
        virtual void onToolbarSelect(EW_Event *event, EW_Element * from_element);

        virtual void SetContext(EW_Context* ctx);

        void AbortDialogs();
        void DisableDialogs(Boolean enable);

        void RefreshBrowser();
};

//******************************************************************************
//
//     PatBurstListXmlParser
//
//******************************************************************************

/** The XMLEvtHandler consists of a bunch of callback methods, which 
    are to be overridden to respond to various events that occur over 
    the course of parsing the file. You must subclass this so as you
    can read the contents of the file. There are default empty
    implementations for each method, so you only need to override the
    ones you really need. 
*/
class PatBurstListXmlParser : public PSetXMLEvtHandler
{
 private :
  char * m_pburst_string;
  // inherited pattern setup name
  char * m_parent_psetup;

  protected:

 public:
  PatBurstListXmlParser(PatBurstListSheet *sheet );
  virtual ~PatBurstListXmlParser();
  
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

