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

#ifndef _SYNC_REF_HXX_
#define _SYNC_REF_HXX_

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

#include "pinModesEditor.hxx"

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

const int SREF_NAME_MENU = 0;
const int SREF_TYPE_MENU = 1;
const int SREF_PINS_MENU = 2;
const int SREF_DEST_MENU = 3;
const int SREF_GLB_FLAG_MENU = 4; 
const int SREF_GROUP_ID_MENU = 5; 

class SyncRefSheet;
class SyncRefRowContext;

extern EW_Editor * syncRefBuilder(EW_LayoutManager * lo, void * toolkit_data, EW_Context * context);

//******************************************************************************
//
//     V  I  E  W  D  A  T  A     H  O  L  D  E  R 
//
//******************************************************************************
class SyncRefViewData : public EditorViewData
{
	protected:
		SyncRefRowContext * m_current_context;

        virtual void clearView();

    public:
        SyncRefViewData(PSetupToolApp *);
        ~SyncRefViewData();

		/// needed by MakeEditorContet to create the SyncRefContext
        const char * GetContextName();
        const EW_Context * GetRowContext(int) { return (const EW_Context*)m_current_context;}

        /// some one thinks that the context has changed. Unregister your current
        /// tree, build your new tree, and register along the way
        virtual void ContextChanged(const EW_Context* cxt);
        virtual EW_Context * MakeEditorContext();

        void StoreView(EW_Editor* editor);
        void ApplyView(EW_Editor* editor);

     //   void ReBuildViewData(EVO_PatSetup * psetup);
};

//******************************************************************************
//
//     S  Y  N  C   R  E  F   R O W   C O N T E X T 
//
//******************************************************************************
class SyncRefRowContext : public EW_Context
{
    protected:
        SyncRefViewData * _sharedSyncRefView;

    public:
        SyncRefRowContext(const char * psetup_name, SyncRefViewData* _sharedSyncRefView);
        ~SyncRefRowContext();

        SyncRefViewData * GetEditorView() {return _sharedSyncRefView;}
};

class    SyncRefAdapter : public ViewSheetAdapter
{
	public:
		SyncRefAdapter(){};
		~SyncRefAdapter(){};

		int SSRowToObj(int ss_row);
};

//******************************************************************************
//
//     S  Y  N  C   R  E  F     S   H   E   E   T
//
//******************************************************************************
class SyncRefSheet : public EditorSheet
{
    protected:
        SyncRefAdapter *m_adapter; // talks w/ our cache table            
        pm_cache * m_icons;
        ev_object_finder *_pin_group_finder; // custom pin finder

        Widget _pinStringFinderDlog;
        Widget _ABnameList;
        Widget _ABnameLabel;

        // returns the object or NULL
        virtual BaseSymbol *getCellObject(int row, int col) {return NULL;}
        virtual Expr * getCellExpr( int ss_row, int ss_col );
    
        virtual evm_multimenu * create_popup_menu();
        virtual Boolean calculate_internals(); 
		const char * getColumnHeading(int ss_col);

        virtual void makeCell(int ss_row, int ss_col);
        virtual void zapCache();
        /// get our real view data
        virtual SyncRefViewData * getSyncRefViewData();

        /// get the view converted to the base class editor view
        virtual EditorViewData * getViewData(){return (EditorViewData*)getSyncRefViewData();}
        virtual TreeEditorViewData * getTreeViewData() {return NULL;}

        virtual Boolean storeCellText( int row, int col, const char *text,
                                       Boolean isCellOp, SHUndoEvent * doEvent=NULL);

        // get the text of the object or NULL
        virtual const char* getCellObjectText(int row, int col, ev_ExprDisplayMode displayMode, 
                                              Boolean autoCreateOK = True);
		int columnToSyncRefMenu(int ss_col);
        PSET_CHOICE_STRING *getSyncRefChoice(int ss_col);
        PSET_CHOICE_STRING * makeSyncRefChoice(EV_SR_Col_DataFields col);
        EV_SR_Col_DataFields getSyncRefColumn(int ss_col);
        const char * getColumnHeading(int, int ss_col);
        const char * getSyncRefPrefix(int ss_col);
        Boolean isStandardString(int ss_col, const char * text);
        char * convertSyncRefEntry(int ss_col, const char * text);

        void setupNameMenu(int ss_row, int ss_col);
        void setupCCPMenu(int menu, int ss_row, int ss_col);
        void setupPinsMenu(int ss_row, int ss_col);
        void setupDestMenu(int ss_row, int ss_col);
        void setupGblFlagMenu(int ss_row, int ss_col);

        void insertRows(int fromRow, int toRow);
        void deleteRows(int fromRow, int toRow);

        void create_pin_group_finder();
        void fillABList();

    public:
        SyncRefSheet(EW_Editor* ed, Arg args[], Cardinal ac, Widget sheet, Gcm *gcm, int numRows);
        ~SyncRefSheet();

        void FetchCellStyle( int ss_row, int ss_col, SHStyleData *style);
        virtual void DrawCell(int ss_row, int ss_col);
        virtual void PostBGMenu(int row, int col, XEvent *event );
        virtual ViewSheetAdapter * GetSheetAdapter()  {return m_adapter;}

        Boolean MouseEvent(int ss_row, int ss_col, XEvent *event);
        virtual void FlushContents(Boolean suppressRedraw=False);

		void SetBestGuessColWidths();
        void UpdateDisplay();

        virtual int GetNumOfObjectRows();
		virtual int GetNumOfDisplayRows();
		virtual int GetNumOfObjectCols();
        virtual int GetNumOfDisplayCols();

        void InsertSyncRefRows();
        void AppendSyncRefRows();
        void DeleteSyncRefRows();

        void ProcessInsertRows(int nRowsToProcess, int atRow);
        void ProcessDeleteRows(int nDeleted, int fromRow);

        /// invokes the custom pin string finder
        void invokePinStringFinder(char * seed);
        void AdapterNameListSelected(const char * abname);
        void pin_group_map();

        Boolean CanAutoAddRow(int , int );
        Boolean IsAllowed(EW_ENTRY_ID entry_id);
        virtual void EntryCellChange(int ss_row, int ss_col);

        void SetToggle(Boolean toggleSet, int menu_id);
        void Unhide();
        void SetSelectedGlobalFlag(Boolean enable);
        void AbortDialogs();

		static void do_name_menu( Widget, XtPointer, XtPointer );
		static void do_ccp_menu( Widget, XtPointer, XtPointer );
		static void do_pins_menu( Widget, XtPointer, XtPointer );
        static void do_dest_menu( Widget, XtPointer, XtPointer );

        static void do_gbl_flag_menu(Widget, XtPointer clientData, XtPointer);   
        static void pinExprFinderDlogCB(Widget w, XtPointer, XtPointer call );
        static void pinStringFinderDlogCB(Widget w, XtPointer, XtPointer call );
        static void ABnameListSelectionCB(Widget, XtPointer client, XtPointer calldata);
        static void pin_group_mapCB( Widget, XtPointer client_data, XtPointer );

};


//******************************************************************************
//
//     S  Y  N  C   R  E  F    E  D  I  T  O  R
//
//******************************************************************************
class SyncRefEditor : public PSetupEditor
{
    protected:
        SyncRefSheet * m_sheet;
        Widget spreadsheet;

    public:

        SyncRefEditor(EW_LayoutManager * lo, Widget parent, EW_Context * context, Gcm *gcm);
        ~SyncRefEditor();

        SyncRefSheet * GetSheet() { return m_sheet;}

        Boolean IsAllowed(EW_ENTRY_ID entry_id);

        virtual void SetEditorMenus(EW_EntryValue * value );
		void ShowContents();

        virtual void onMenuSelect(EW_Event *, EW_Element * from_element);
        virtual void onToolbarSelect(EW_Event *event, EW_Element * from_element);

        /// by default must redraw all
        virtual void FlushContents(Boolean suppressRedraw=False);
        virtual void SetContext(EW_Context* ctx);
        void AbortDialogs();

};

#endif
