////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1995 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#ifndef _PSETUP_TOOL_HXX
#define _PSETUP_TOOL_HXX

#include <stdio.h>
#include <stdlib.h>

#ifndef _Xm_h
#include <Xm/Xm.h>
#endif

#ifndef SYMTAB_HXX
#endif
#ifndef MOTIF_EDITOR_WORKS_HXX
#endif
#ifndef Spreadsheet_H
#endif
#ifndef EVM_MULTIMENU_HXX
#endif
#ifndef _gcm_enh_hxx_
#endif

// sbadalya 151082 12-11-2013
class fast_help;



#ifndef _BROWSER_HXX_
#include "browser.hxx"
#endif

#ifndef _CLOCK_HXX_
#include "clockEditor.hxx"
#endif

#ifndef _PATTERN_LIST_HXX_
#include "patListEditor.hxx"
#endif

#ifndef _PIN_MODES_HXX_
#endif

#include "waveformTableEditor.hxx"

#ifndef _SYNC_REF_HXX_
#include "syncRefEditor.hxx"
#endif

#ifndef _ALIAS_MAP_HXX_
#include "aliasMapEditor.hxx"
#endif

#ifndef _FORMAT_SET_HXX_
#include "formatSetEditor.hxx"
#endif

#ifndef _PAT_BURST_LIST_HXX_
#include "patBurstListEditor.hxx"
#endif

#include "patternBurstEditor.hxx"
#include "waveformFormatSetEditor.hxx"
#include "waveformAliasMapEditor.hxx"

enum editorCommands {
    ED_OP_TOGGLE_BROWSER = 0,
    ED_OP_EXPAND,
    ED_OP_COLLAPSE,
    ED_OP_OPEN_FOLDER,
    ED_OP_CLOSE_FOLDER,
    ED_OP_AUTO_COMPUTE,
    ED_OP_PERIOD
};

/// undo operation that is intended to toggle between view states such as browser enabled/disabled
/// editor expand/collapse
class editorCommandOp : public UndoOperation 
{     
protected:
  int m_view_command;
  void * _arg1; // 1st command argument
  void * _arg2; // 2nd command argument
    
public:
  editorCommandOp(int command, void * arg1, void* arg2, int group, const char * label );
  virtual ~editorCommandOp() {}
  undoApplyResult Apply(UndoList*);
};

enum deepCommands {
    DEEP_CLEAR_COMMAND = 0,
    DEEP_PASTE_COMMAND,
    DEEP_REPLACE_COMMAND
};
/// undo operation that is intended to toggle between view states such as browser enabled/disabled
/// editor expand/collapse
class deepCommandOp : public UndoOperation 
{     
protected:
  EditorSheet * _sheet;
  int m_view_command;
  int m_main_row;   // in terms of the object
  int m_sub_row;
  EV_String* m_undoData; // 2nd command argument
  int m_option; // spare argument for sheet use.

public:
    /// deepCommandOp owns the undoData. caller relinquishes ownership!
  deepCommandOp(int command, EditorSheet * sheet, int main_row, int sub_row,
                EV_String* undoData, int groupId, const char * label);
  virtual ~deepCommandOp();
  undoApplyResult Apply(UndoList*);
  int GetOption() {return m_option;}
  void SetOption(int option) {m_option = option;}

};

// have to do this b/c of the defaults vs FetchCellText cause the undo checksum to fail.
class sheetUndoOp : public UndoOperation 
{     
protected:
  EditorSheet * _sheet;
  int row;
  int col;
  char *deletedText;

public:
  sheetUndoOp(EditorSheet * sheet, int ss_row, int ss_col, const char * newText,
              const char *oldText, int undoGroupID=0, const char *undoLabel=LABEL_WITH_CONTENT);

  virtual ~sheetUndoOp();
  undoApplyResult Apply(UndoList*);
};
class PSetupLayout : public EW_MotifLayout
{
    EW_MotifEditor *         _activeEditor;
    EW_MotifEditor *         _activeBrowser;

    // hold on to where our editors are, delete == unmanage NOT a real delete
    Browser *                 _browser;
    WaveformTableEditor *     _wftEditor;
    PatListEditor *           _pListEditor;
    PinModesEditor *          _pinModesEditor;
    ClockEditor *             _clockEditor;
    SyncRefEditor *           _syncRefEditor;
    AliasMapEditor *          _aliasMapEditor;
    FormatSetEditor *         _formatSetEditor;
    PatBurstListEditor *      _patBurstListEditor;
    BurstEditor *             _burstEditor;
    WaveformFormatSetEditor * _waveformFormatSetEditor;
    WaveformAliasMapEditor * _waveformAliasMapEditor;

    protected:
        Boolean hasCachedEditor(EW_Context * view_context);
        PSetupEditor * makeCachedEditor(EW_Context * view_context);
        PSetupEditor * getCachedEditor(EW_Context * view_context);

    public:
        /// construct a motif ew layout manager
        PSetupLayout(EW_Element *parent, Widget Pwidget);
        ~PSetupLayout();  

        int InsertContext ( EW_AXIS axis, int tznum, int tnum, EW_Context *context );
        void DeleteEditor ( EW_AXIS axis, int tznum, int tnum );

        void CloseActiveEditor();

        EW_MotifEditor * GetActiveEditor() {return _activeEditor;}
        void SetActiveEditor(EW_MotifEditor * ed) {_activeEditor = ed;}

        EW_MotifEditor * GetActiveBrowser() {return _activeBrowser;}
         void SetActiveBrowser(EW_MotifEditor * ed) {_activeBrowser = ed;}


        /**
         * Returns the cached editor of that type. If the editor has not been created/cached,
         * then we return NULL.
         * 
         * @param editor_type
         * 
         * @return 
         */
        PSetupEditor * GetCachedEditor(int editor_type);
};


/// this is the basis of the EW_MotifApplication
class PSetupToolApp : public EW_MotifApplication
{ 
    Pixmap m_cellpatt;
    pm_cache * m_icons;

    UndoList * m_SharedUndoList;
    BrowserViewData * m_SharedBrowserView;
    PatListViewData * m_SharedPatListView;
    PinModesViewData * m_SharedPinModesView;
    ClockViewData * m_SharedClockView;
    WaveformTableViewData * m_SharedWFTViewData; // how are you going to associate the tree?
    SyncRefViewData * m_SharedSyncView;
    AliasMapViewData * m_SharedAliasView;
    FormatSetViewData * m_SharedFormatView;
    PatBurstListViewData * m_SharedPatBurstListView;
    BurstViewData * m_SharedBurstView;
    WaveformFormatSetViewData * m_SharedWFSView;
    WaveformAliasMapViewData * m_SharedWAMView;

    ev_ExprDisplayMode m_display_mode;
    Widget _pinFinderDlog;
    Expr * _pinFinderExpr;

    Widget m_compileReportBox;
    Widget m_reportPinsText;
    Widget _reportPinFinder;

    // these widgets are for the Locate Pin... dialog
    Widget m_searchPinsBox; // Location selection box widget
    Widget m_searchPinsText; // text string in the Location box
    Widget m_goToFirstButton;
    Widget m_wrapSearchButton;
    Widget m_allRowsButton;
    Widget m_searchPinsframe;
    Widget m_searchPinsFramelabel;
    Widget SearchPinSubFinder;
    Expr * _SearchPinFinderExpr;

    // sbadalya 151082 12-11-2013
    fast_help *fastHelp;

    protected:

        virtual void getToolbarConfig(EW_EntryConfig ** config, int * num_config);
        virtual void getToolbarEntryConfig(EW_ENTRY_ID bar_id, EW_EntryConfig ** entryArray, int * num_entries);

        virtual void onFileMenuSelect(EW_ENTRY_ID entry_id , EW_Element * from_element);
        virtual void onEditMenuSelect(EW_ENTRY_ID entry_id , EW_Element * from_element);
        virtual void onViewMenuSelect(EW_ENTRY_ID entry_id , EW_Element * from_element);
        virtual void onSetupMenuSelect(EW_ENTRY_ID entry_id , EW_Element * );
        virtual void onPatternMenuSelect(EW_ENTRY_ID entry_id , EW_Element * );
        virtual void onOptionsMenuSelect(EW_ENTRY_ID entry_id , EW_Element * from_element);
        virtual void onHelpMenuSelect(EW_ENTRY_ID entry_id , EW_Element * from_element);

        void onObjectToolbarSelect(EW_ENTRY_ID entry_id , EW_Element * from_element);
        void onStandardToolbarSelect(EW_ENTRY_ID entry_id , EW_Element * from_element);

        virtual void getMenubarConfig(EW_EntryConfig ** config, int * num_config);
        virtual void getMenubarEntryConfig(EW_ENTRY_ID bar_id, EW_EntryConfig ** entryArray, int * num_entries);

        virtual void setAppMenus(EW_EntryValue * appEntries, int num_entries, EW_EntryValue * value);
        virtual EW_EditorFactory * createEditorFactory();

        EW_LayoutManager * createLayoutManager();
        void updateEditorHooks(EW_Editor * ed = NULL);
        Boolean editorChanged(const EW_Context *cxt);

        Widget finish_tester_report_dlog();
        void compile_report();
        void invoke_compile_report_pgfinder( );
        void ok_pgfinder(const char * str);

        void invokeTesterReport();
        void validateObject();
        void toggleBrowser();

    public:
        PSetupToolApp(Widget mainForm, Widget editorForm, Widget mainWindow);
        ~PSetupToolApp();

        /// returns the editor in the editor position. Returns NULL if error
        EW_Editor * GetActiveEditor();

        /// set or clear the cursor on the tool, current editor, and browser if enabled.
        void SetWatchCursor(Boolean setIt);

        /// uses the editor type in the context to locate the view data to return
        /// \todo when I get to testSetView data, I may need to open this for an index
        EditorViewData * GetViewData(EW_TYPE editor_type, const char * context_key);

        /// the WaveformTableViewData managements is a little different. It contains an 
        /// array of WaveformTableInternalViewData - one for each waveformtable. However I need
        /// the constructor for the WaveformTableRowContext to have a pointer to the
        /// master WaveformTableViewData so this is a special case
        WaveformTableViewData * GetWaveformTableViewData() {return m_SharedWFTViewData;}

        /// resets the views to intialized state -- useful for when you close the object,
        /// but not the tool
        void ClearViews();

        /// zaps all of the caches -- not a structure change!!
        void ZapAllCaches();

        /// returns the view data associated with the currently viewed editor.
        /// returns NULL if error
        //EditorViewData * GetEditorView();
        void ReloadObject();

        /// main function that orchestrates the loading of view data into
        /// an editor given the context
        void UpdateEditorView(const EW_Context * cxt);

        /// Use the browser to locate the editor and use the browser sheet's ChangeEntryCell
        /// to affect the change rather than have the individuals do it...
        void BrowseToEditor(const char * name, int editor_type, const char * parent_name = NULL);

        /// Use the browser to locate the editor and use the browser sheet's ChangeEntryCell
        /// to affect the change rather than have the individuals do it..
        void BrowseToEditor(int editor_type);

        /// releases all pointers and memory associated with viewing the object
        void CloseObject();
        void ResetInternals();
        void AbortDialogs();

        void CloseActiveEditor();
        /// closes the browser if the ed pointer matches the browser.
        /// otherwise it closes the active editor
        void CloseEditor(EW_Editor * ed);

        void LoadEditor(const EW_Context * context);

        /**
         * Returns the cached editor of that type. If the editor has not been created/cached,
         * then we return NULL.
         * 
         * @param editor_type
         * 
         * @return 
         */
        PSetupEditor * GetCachedEditor(int editor_type);

        ///////////////////////////////////////
        // Browser handling
        ///////////////////////////////////////
        
        /// returns the editor in the browser position
        Browser * GetBrowser();

        /// specialty function to return the browser view data
        BrowserViewData * GetBrowserView() {return m_SharedBrowserView;}

        /// updates both the browserview and displays the browser
        Boolean UpdateBrowserView(const EW_Context* ctx);

        /// displays the browser to show the context as viewed by the browserView
        void LoadBrowser(BrowserViewData * browserView);

        void CloseBrowser(Boolean addUndo = True);
        void DoBrowserToggle(Boolean addUndo = True);
        void Expand_cb(Boolean expand, Boolean addUndo = True);

        /// wrapper to ask the menu if the browser is enabled.
        Boolean BrowserEnabled(); 


        /// display the tool's pin finder. It sets the editor as the XmNuserData and
        /// uses seed for the seeing the pinfinder's selection
        void ShowPinFinder(EW_Editor * editor, const char * seed);
        static void pinFinderDlogCB(Widget w, XtPointer, XtPointer );
        Boolean IsPinFinderEnabled();


        void hidePinSearch();

        void invokeSearchPinFinder(); // sub pin finder in the Locate dialog
        /**
         * Return the text contained in the searchpins text field. Caller must call XtFree 
         * on the returned memory.
         * 
         * @return m_searchPinsText char* string
         */
        char * getSearchPinsText();
        Widget GetPinSearchDlog(const char * seed);

        /// does the work for set_search_dir
        void SetSearchPinsDirections();

        /// does the work for search_pis
        void SearchPins();

       /**
         * Return the searchpins text widget.
         * 
         * @return 
         */
        Widget GetSearchPinsTextWidget(){return  m_searchPinsText;}

        ///////////////////////////////////////
         // Menu and Event handling
         ///////////////////////////////////////

        virtual void onMenuSelect(EW_Event *, EW_Element * from_element);
        virtual void onToolbarSelect(EW_Event *event , EW_Element * from_element);

        virtual void HandleEvent(EW_Event * event, EW_Element * from_element );
        virtual void HandleEvent(EW_Event::EW_EVENT_ID, EW_Element * from_element );

        virtual void UpdateValues(EW_EntryValue * values, int num_values);
        void  config_toolbar(Display *dpy, const char *toolName, const char *barName, 
                             EW_ENTRY_ID barId, EW_TOOLBAR_VISIBILITY default_toolbar);
        void SetNonToolBar(EW_ENTRY_ID entry_id, Boolean set);

        void SetDisplayMode(EW_ENTRY_ID entry_id);

        UndoList * GetUndoList() {return m_SharedUndoList;}

        virtual ev_ExprDisplayMode GetDisplayMode(){return m_display_mode;}

        void MakeIcons(Gcm * g_gcm);
        Pixmap GetPixmap( int which );

        // sbadalya 151082 12-11-2013
        void ToggleToolTip();
        void AddToolTip(Widget widget, const char* tip);

        /// client_data is expected to be a pointer to the PSetupToolApp
        static void ok_compile_reportCB( Widget, XtPointer client_data, XtPointer);
        /// client_data is expected to be a pointer to the PSetupToolApp
        static void ok_pgfinderCB( Widget, XtPointer client_data, XtPointer);
        /// client_data is expected to be a pointer to the PSetupToolApp
        static void compile_report_pgfinderCB( Widget, XtPointer client_data, XtPointer);


        // locate pin dialog callbacks
        static void GetPinFromFinder( Widget , XtPointer client, XtPointer );

        /**
         *  This is the heart of the Pin Search Dlog. It is the
         *  interface between what the user has specified for their
         *  search and the pin modes or timeset sub object.
         * 
         * @param client_data - should be PSetupToolApp
         * @param call_data - Xm callback structure containing the reason this was called (ok or cancel)
         */
        static void search_pins( Widget, XtPointer client_data, XtPointer);
        static void set_search_dir( Widget , XtPointer, XtPointer);
        /**
         * callback for the SearchPin sub Pin Finder dialog box defined in 
         * ev_motif_common.hxx. It specifically deals with setting the Pin/Pingroup
         * search string to the selected value. When using this, it must be derived
         * from the spreadsheet WIDGET used for the PinsModeSheet.
         * 
         * @param w
         * @param cb_data
         */
        static void UpdatePinSearch_cb ( Widget /*w*/, XtPointer client_data, XtPointer cb_data );


};

#endif

