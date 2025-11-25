#ifndef _ALIAS_MAP_HXX_
#define _ALIAS_MAP_HXX_

#include <stdio.h>
#include <stdlib.h>

#include "pinModesEditor.hxx"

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
#ifndef EVM_PANE_MANAGER_HXX
#include <evm_pane_manager.hxx>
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

class AliasMapRowContext;
class AliasMapSheet;

extern EW_Editor * aliasMapBuilder(EW_LayoutManager * lo, void * toolkit_data, EW_Context * context);

//******************************************************************************
//
//     V  I  E  W  D  A  T  A     H  O  L  D  E  R
//
//******************************************************************************
class AliasMapViewData : public EditorViewData
{
	protected:
		AliasMapRowContext * m_current_context;

        virtual void clearView();

    public:
        AliasMapViewData(PSetupToolApp *);
        ~AliasMapViewData();

		/// needed by MakeEditorContet to create the SyncRefContext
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
//     A  L  I  A  S   M  A  P   R O W   C O N T E X T
//
//******************************************************************************
class AliasMapRowContext : public EW_Context
{
    protected:
        AliasMapViewData * _sharedAliasMapView;

    public:
        AliasMapRowContext(const char * psetup_name, AliasMapViewData* sharedAliasMapView);
        ~AliasMapRowContext();

        AliasMapViewData * GetEditorView() {return _sharedAliasMapView;}
};

//******************************************************************************
//
//     A  L  I  A  S   M  A  P    E  D  I  T  O  R
//
//******************************************************************************
class AliasMapEditor : public PSetupEditor
{
    protected:

        AliasMapSheet * m_sheet;
        Widget spreadsheet;

    public:

        AliasMapEditor(EW_LayoutManager * lo, Widget parent, EW_Context * context, Gcm *gcm);
        ~AliasMapEditor();

        EditorSheet * GetSheet() { return (EditorSheet*)m_sheet; }

        Boolean IsAllowed(EW_ENTRY_ID entry_id);

        virtual void SetEditorMenus(EW_EntryValue * value );
        void ShowContents();

        virtual void onMenuSelect(EW_Event *, EW_Element * from_element);
        virtual void onToolbarSelect(EW_Event *event, EW_Element * from_element);

        /// by default must redraw all
        virtual void SetContext(EW_Context* ctx);
        void AbortDialogs();
        void DisableDialogs(Boolean enable);
        virtual void ResetInternals(Boolean suppressRedraw=False);
};

//******************************************************************************
//
//     A  L  I  A  S   M  A  P     S   H   E   E   T
//
//******************************************************************************
class AliasMapSheet : public EditorSheet
{
    protected:
        ViewSheetAdapter *m_adapter; // talks w/ our cache table

        const char * getColumnHeading(int ss_col);

        // returns the object or NULL
        virtual BaseSymbol *getCellObject(int row, int col) { return NULL; }
        // get the text of the object or NULL
        virtual const char* getCellObjectText(int row, int col, ev_ExprDisplayMode displayMode,
                                              Boolean autoCreateOK = True);
        virtual Boolean storeCellText( int row, int col, const char *text,
                                       Boolean isCellOp, SHUndoEvent * doEvent=NULL);

        // get the view converted to the base class editor view
        virtual EditorViewData * getViewData() { return (EditorViewData*)getAliasMapViewData(); }
        virtual TreeEditorViewData * getTreeViewData() { return NULL; }
        // get our real view data
        virtual AliasMapViewData * getAliasMapViewData();

        virtual void makeCell(int ss_row, int ss_col);
        virtual void zapCache();
        virtual Boolean FetchCellOverlap(int ss_row, int ss_col, int &toRow, int &toCol,
                                         int &obscuringRow, int &obscuringCol);

        virtual evm_multimenu * create_popup_menu();
        int columnToAliasMapMenu(int ss_row, int ss_col);
        void setupGroupsMenus(int ss_row, int ss_col);
        void setupMenus(int ss_row, int ss_col, int menu);

        UNO_AliasMap * GetAliasMap();

        Boolean IsReadOnly();
        int GetNumberOfGroups();
        int GetNumRowsInGroup(int group_index);
        Boolean IsHeadingRow(int ss_row);
        int GetGroupIDByHeadingRow(int ss_row);
        int SSRowToSubRow(int ss_row, int & group_index);
        Boolean IsLastSubRow(int group_index, int sub_row_id);
        int GetMaxNumData();

        virtual EV_String * serialize(int ss_row, int main_row, int mode = 0);

        virtual Boolean calculate_internals();
        virtual Boolean getSelectRegion(int fromRow, int toRow, int& fromGroupIndex, int& toGroupIndex);

        void insertGroups(int fromRow, int toRow, Boolean atEnd = False);
        void deleteGroups(int fromRow, int toRow);

        void insertRows(int fromRow, int toRow, Boolean atEnd= False);
        void deleteRows(int fromRow, int toRow);

        PSET_CHOICE_STRING * getAliasMapChoice(int ss_row, int ss_col);
        PSET_CHOICE_STRING * getSourceChoice();
        PSET_CHOICE_STRING * getDirectionChoice();
        PSET_CHOICE_STRING * getScanChoice();
        PSET_CHOICE_STRING * getDataChoice();
        PSET_CHOICE_STRING * getRefAliasChoice(int ss_row);

        // For Data 1 ... Data 8 columns only
        bool m_bSerializeData;

        Widget m_ParameterCommentDlg;
        void showParameterHelpDlg(int ss_col);

        // using for Insert/Append/Delete groups
        int m_curRowSel;
        int m_curColSel;

        // refresh, clear undo/redo list, unselect
        void ResetSheet(Boolean suppressRedraw = False);

        // sbadalya 153094 06-30-2014
        bool CanClearData(int groupIndex);
        void ClearData();

    public:
        AliasMapSheet(EW_Editor* ed, Arg args[], Cardinal ac, Widget sheet, Gcm *gcm, int numRows);
        ~AliasMapSheet();

        virtual ViewSheetAdapter * GetSheetAdapter() { return m_adapter; }

        Boolean DoCustomCut();
        void SetBestGuessColWidths();
        virtual void InsertSubRow(int group_index, int alias_index);

        Boolean IsAllowed(EW_ENTRY_ID entry_id);
        void Unhide();
        virtual void EntryCellChange(int ss_row, int ss_col);
        void FetchCellStyle( int ss_row, int ss_col, SHStyleData *style);
        void MoveCursorDown();

        virtual void PostBGMenu(int row, int col, XEvent *event );

        void UpdateDisplay();
        virtual void FlushContents(Boolean suppressRedraw=False);

        virtual int GetNumOfDisplayRows();
        virtual int GetNumOfDisplayCols();

        void ProcessInsertRows(int nRowsToProcess, int atRow);
        void ProcessDeleteRows(int nDeleted, int fromRow);

        virtual PSetXMLEvtHandler * GetXMLEvtHandler();

        void SetData(int ss_row, int data);

        // functions used by the custom paste handler
        virtual Boolean CanAutoAddRow(int row, int col); // automatically add row?
        virtual Boolean CanPasteCell(int row, int col); // ok to call SetCellText?

        virtual void SelectReallyPastedCells();

        void AbortDialogs();
        void DisableDialogs(Boolean enable);

        void InsertGroups();
        void AppendGroups();
        void DeleteGroups();

        void InsertAliasRow();
        void AppendAliasRow();
        void DeleteAliasRow();

        static void do_groups_menu( Widget, XtPointer, XtPointer );
        static void do_alias_menu( Widget, XtPointer, XtPointer );
        static void do_amap_cnt_menu( Widget, XtPointer, XtPointer );
};

//******************************************************************************
//
//     AliasMapXmlParser
//
//******************************************************************************

/** The XMLEvtHandler consists of a bunch of callback methods, which 
    are to be overridden to respond to various events that occur over 
    the course of parsing the file. You must subclass this so as you
    can read the contents of the file. There are default empty
    implementations for each method, so you only need to override the
    ones you really need. 
*/
class AliasMapXmlParser : public PSetXMLEvtHandler
{
 private :
     char * m_alias_string;

  protected:

 public:
  AliasMapXmlParser(AliasMapSheet *sheet );
  virtual ~AliasMapXmlParser();
  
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

