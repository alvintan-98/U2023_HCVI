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

#ifndef _PATTERN_LIST_HXX_
#define _PATTERN_LIST_HXX_

#include <stdio.h>
#include <stdlib.h>

#ifndef _Xm_h
#include <Xm/Xm.h>
#endif
#ifndef SYMTAB_HXX
#endif

class evm_pane_manager;

#include "cosmlib/thread_support/BasicThread.h"

#ifndef _tool_frames_hxx_
#include "tool_frames.hxx"
#endif

class PatListXmlParser;
class PatListSheet;
class PatListEditor;
class NewPatternDialog; // sbadalya 151384 01-10-2014
extern EW_Editor * patListBuilder(EW_LayoutManager * lo, void * toolkit_data, EW_Context * context);

//******************************************************************************
//
//     P S T H R E A D   C L A S S 
//
//******************************************************************************
class PSThread : public LTXC::Cosmos::BasicThread
{
    void Exec();

public:
    typedef void *(*PthreadFunc)(void*);

    void createThread();

    std::string& GetRunCommand() { return m_RunCommandLine; }

    PSThread(PthreadFunc start_routine, const std::string& commandLine, const std::string& name) :
        BasicThread(name), m_pthreadFunc(start_routine), m_RunCommandLine(commandLine) {};

    virtual ~PSThread(); 

private:
    // thread start function
    PthreadFunc m_pthreadFunc;

    // command line
    std::string m_RunCommandLine;

    private: // Disallow copies of any kind at base-class level.
        PSThread(const PSThread&);
        PSThread &operator=(const PSThread&);
};

//******************************************************************************
//
//     V  I  E  W  D  A  T  A     H  O  L  D  E  R 
//
//******************************************************************************
class PatListViewData : public TreeEditorViewData
{
    protected:
        void defolder(tree_node *parent, EVO_PatSetup *psetup);

        // need to know where the sash was
        int m_sash_position;

        virtual void clearView();

    public:
        PatListViewData(PSetupToolApp *);
        ~PatListViewData();

        /// needed by MakeEditorContet to create the PatListContext
        const char * GetContextName();
        const EW_Context * GetRootContext();

        /// some one thinks that the context has changed. Unregister your current
        /// tree, build your new tree, and register along the way
        virtual void ContextChanged(const EW_Context* cxt);
        virtual EW_Context * MakeEditorContext();

        void StoreView(EW_Editor* editor);
        void ApplyView(EW_Editor* editor);

        void ReLoadViewData(const char * key = NULL);
        void ReBuildViewData(EVO_PatSetup * psetup);

        int GetSashPosition() { return m_sash_position; }
        void SetSashPosition(int pos) { m_sash_position = pos; }
};

//******************************************************************************
//
//     P A T  L I S T   R O W   C O N T E X T 
//
//******************************************************************************
class PatListRowContext : public TreeRowContext
{
    protected:
        const char * m_pattern_row_str;
        PatListViewData * _sharedPatListView;

    public:
        PatListRowContext(const char * psetup_name, PatListViewData* sharedPatListView,
                          const char * pattern_row_id = NULL, int main_row=-1, int sub_row=-1);
        ~PatListRowContext();

        const char * GetPatternRowStr(){return m_pattern_row_str;}
        PatListViewData * GetEditorView() {return _sharedPatListView;}
};


#define PLIST_REPLACE_BEHAVIOR 0
#define PLIST_INSERT_BEHAVIOR PLIST_REPLACE_BEHAVIOR+1
#define PLIST_APPEND_BEHAVIOR PLIST_INSERT_BEHAVIOR+1

extern const char PLIST_NAME_COL;
//******************************************************************************
//
//     P  A  T  L  I  S  T     S   H   E   E   T
//
//******************************************************************************
class PatListSheet : public EditorSheet
{
    protected:
        ViewSheetAdapter *m_adapter; // talks w/ our cache table
        ev_object_finder *m_inherit_pattern_finder;
        ev_object_finder *m_template_pattern_finder;
        int m_pattern_finder_behavior;
        NewPatternDialog *newPatternDlg; // sbadalya 151384 01-10-2014
        Widget m_addPatternDlg;
        Widget m_pathSelectionDlg;
        bool m_bAddAsInherited;
        bool m_bAskForDelete;

        PSThread *m_pRecompileThread;

        // returns the object or NULL
        virtual BaseSymbol *getCellObject(int row, int col);
        virtual void spawnPatternTool(int ss_row, int ss_col);
        // now insert/append is trying to insert/append blank row
        //virtual void invokePatternFinder(int behavior);
        virtual void invokeInheritPatternFinder();
        virtual void invokeNewPatternDlg();
        virtual void invokeAddPatternDlg();
        void invokeFileSelectionDialog(bool bSource, const char *pPath);

        virtual evm_multimenu * create_popup_menu();
        virtual Boolean calculate_internals();

        virtual void makeCell(int ss_row, int ss_col);
        /// get our real view data
        virtual PatListViewData * getPatListViewData();

        /// get the view converted to TreeEditorViewData
        virtual TreeEditorViewData * getTreeViewData() { return (TreeEditorViewData*)getPatListViewData(); }
        /// get the view converted to the base class editor view
        virtual EditorViewData * getViewData() { return (EditorViewData*)getPatListViewData(); }

        const char * getColumnHeading(int ss_col);

        virtual Boolean storeCellText( int row, int col, const char *text,
                                       Boolean isCellOp, SHUndoEvent * doEvent=NULL );

        // get the text of the object or NULL
        virtual const char* getCellObjectText(int row, int col, ev_ExprDisplayMode displayMode,
                                              Boolean autoCreateOK = True);

        int columnToPListMenu(int ss_col);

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
         * @return False if an invalid row is given or if the result is non sensical.
         */
        virtual Boolean getSelectRegion(int fromRow, int toRow, int& fromMainRow, int& toMainRow);

        virtual Boolean columnToggles(int col) {return col == PLIST_NAME_COL;}

        void insertRows(int fromRow, int toRow, Boolean atEnd = False);
        void deleteRows(int fromRow, int toRow);

        void InsertSubRow(bool atEnd = false);
        void DeleteSubRows();

        /// deletes the selected rows in reverse order
        void reverseDeleteSelected();

        void setupNumMenu(int ss_row, int ss_col);
        void setupNameMenu(int ss_row, int ss_col);
        void setupMultiMenu(int ss_row, int);
        void setupFileNameMenu(int ss_row, int);
        void setupFilePathMenu(int ss_row, int);

        Boolean isBlankAndEditableCell(int ss_row, int ss_col);

    public:
        PatListSheet(EW_Editor* ed,Arg args[], Cardinal ac, Widget sheet, Gcm *gcm, int numRows);
        ~PatListSheet();

        void FetchCellStyle( int ss_row, int ss_col, SHStyleData *style);

        virtual void DrawCell(int ss_row, int ss_col);
        virtual void EntryCellChange(int ss_row, int ss_col);
        virtual void PostBGMenu(int row, int col, XEvent *event );
        Boolean MouseEvent(int row, int col, XEvent *event);

        Boolean IsAllowed(EW_ENTRY_ID entry_id);
        Boolean DoCustomCut();

        /**
         * Setting the pins to the empty string is supposed to remove the entire block.
         *
         * @param row    main row to be cut.
         */
        void DeepClear(int main_row, int groupId, const char * label);
        virtual void InsertMainRow(int main_row);

        virtual PSetXMLEvtHandler * GetXMLEvtHandler();
        Boolean SetPattern(int ss_row, int main_row, int sub_row, const char * patternName, int groupId, const char * label);

        void SetPerSite(int main_row, int sub_row, char * persite_string);
        void SetFileName(int main_row, int sub_row, char * file_name);
        void SetSrcFilePath(int main_row, int sub_row, char * src_path);
        void SetBinFilePath(int main_row, int sub_row, char * bin_path);
        void MoveCursorDown();

        void SetPatternFinderBehavior( int behave) { m_pattern_finder_behavior = behave;}
        int GetPatternFinderBehavior() {return m_pattern_finder_behavior;}
        virtual void Unhide();

        virtual Boolean CanAutoAddRow(int row, int );

        virtual ViewSheetAdapter * GetSheetAdapter()  {return m_adapter;}
        void SetBestGuessColWidths();

        virtual void FlushContents(Boolean suppressRedraw = False);

        virtual int GetNumOfObjectRows();
        virtual int GetNumOfDisplayRows();

        virtual int GetNumOfObjectCols();
        virtual int GetNumOfDisplayCols();
        virtual int GetNumMainRows();

        void MarkForReloadPattern(bool bAllPatterns = false, bool bForce = false);
        void RecompilePattern(bool bAllPatterns = false, bool bForce = false);

        void createNewPattern();
        bool addPattern();

        void AddAsInherited(bool b) { m_bAddAsInherited = b; }

        void setPatternListRowPath(const char *path);

        void SetToggle(Boolean toggleSet, int menu_id);
        void InsertPatternRows(bool bEnd = false);
        void DeletePatternRows();
        void SetSelectedReload(Boolean enable);

        void AbortDialogs();
        void DisableDialogs(Boolean enable);

        // tell the browser we've restructured
        void UpdateBrowser();

        void spawnExprTool(int ss_row, int ss_col);

        static void do_number_menu( Widget, XtPointer, XtPointer );
        static void do_name_menu( Widget, XtPointer, XtPointer );
        static void do_multi_menu( Widget, XtPointer, XtPointer );
        static void do_file_name_menu( Widget, XtPointer, XtPointer );
        static void do_file_path_menu( Widget, XtPointer, XtPointer );

        static void patternFinder_changeCB(Widget, XtPointer client, XtPointer call );
        static void patternFinder_mapCB( Widget, XtPointer client_data, XtPointer );
        static void add_pattern_ok_cb( Widget, XtPointer, XtPointer);
        static void pathSelection_ok_cb( Widget, XtPointer, XmFileSelectionBoxCallbackStruct *);
        static void newPatternDlgOkCallback( Widget, XtPointer, XtPointer);

        bool IsRecompilingNow();
        bool IsNamespaceEditable();

        friend class PatListXmlParser;
};

//******************************************************************************
//
//      P  A  T  L  I  S  T    E  D  I  T  O  R
//
//******************************************************************************
class PatListEditor : public PSetupEditor
{
    protected:
        evm_pane_manager * m_pane_manager;
        PatListSheet * m_pat_list_sheet;

        Widget _control_form;
        Widget namespaceButton; // sbadalya 152607 05-12-2015
        Widget _namespace_txt;
        Widget _default_source_path_btn;
        Widget _default_source_path_txt;
        Widget _default_binary_path_btn;
        Widget _default_binary_path_txt;
        Widget spreadsheet;
        Widget _output_text;

        ev_object_finder *namespaceSelDlg; // sbadalya 152607 05-12-2015

        Widget _path_selection_dialog;
        Widget _recompile_all_dialog;
        Widget _mark_all_dialog;

        Widget m_focused_widget;

        // create cut/copy/paste popup menu for text widgets (+ "search" and "clear" for output txt)
        Widget createTxtWidgetsPopup(Widget parent_widget, const char *pMenuName, bool bOutput = false);

        Widget m_namespace_popup;
        Widget m_src_path_popup;
        Widget m_bin_path_popup;
        Widget m_output_txt_popup;

    public:
        PatListEditor( EW_LayoutManager * lo, Widget parent,
                       EW_Context * context, Gcm *gcm );
        ~PatListEditor();

        void SetFocusedWidget(Widget w) { m_focused_widget = w; }

        EditorSheet * GetSheet() { return m_pat_list_sheet;}
        evm_pane_manager *GetPaneManager() { return m_pane_manager; }

        virtual void SetEditorMenus(EW_EntryValue * value );
        Boolean IsAllowed(EW_ENTRY_ID entry_id);

        virtual void onMenuSelect(EW_Event *, EW_Element * from_element);
        virtual void onToolbarSelect(EW_Event *event, EW_Element * from_element);

        /**
         * Get rid of the single sheet's cache and resize the sheet to empty conditions.
         */
        virtual void FlushContents(Boolean suppressRedraw = False);
        virtual void SetContext(EW_Context* ctx);
        void ShowContents(Boolean suppressUpdates=False);

        virtual void PushContext(EW_Context *cxt);

        void AbortDialogs();
        void DisableDialogs(Boolean enable);

        static void pattern_control_cb( Widget , XtPointer , XtPointer );
        static void paths_select_ok_cb( Widget , XtPointer ,
                                        XmFileSelectionBoxCallbackStruct * );
        static void force_recompile( Widget , XtPointer , XtPointer );
        static void recompile_as_needed( Widget , XtPointer , XtPointer );
        static void force_mark( Widget , XtPointer , XtPointer );
        static void mark_as_needed( Widget , XtPointer , XtPointer );
        static void txt_popup( Widget, XtPointer, XEvent *, Boolean * );
        static void txt_menu_cb( Widget , XtPointer , XtPointer );
        static void search_cb( Widget , XtPointer , XtPointer );
        static void case_sensitive_cb( Widget , XtPointer , XtPointer );

        void DoAction(Widget w);
        void PSetupNamespaceChange();
        void PSetupDefSourcePathChange();
        void PSetupDefBinaryPathChange();

        void invokeRecompileDlg();
        void invokeMarkForReloadDlg();

        void ShowOutputWindow(bool bShow = true);
        void ShowSearchDialog();
        void AddMsgToOutputWindow(const std::string &msg);

        // sbadalya 152607 05-12-2015
        Widget GetNamespaceBtnWidget() { return namespaceButton; }
        Widget GetNamespaceTxtWidget() { return _namespace_txt; }
        void ShowNamespaceFinder(); // invoke the Namespace finder dialog
        static void NamespaceFinderMapCb(Widget, XtPointer, XtPointer);
        static void NamespaceFinderDlgCb(Widget, XtPointer, XtPointer);

        // OutputDisplay titlebar support
        static void TitleBarPressEvents( Widget widget, XtPointer client, XtPointer data );

        static void search_string_changed_cb(Widget, XtPointer, XtPointer);
        // if find string is empty disable ok and highlight buttons
        static void searchBox_SetButtonsSensitive();
};

//******************************************************************************
//
//     PatListXmlParser
//
//******************************************************************************

/** The XMLEvtHandler consists of a bunch of callback methods, which 
    are to be overridden to respond to various events that occur over 
    the course of parsing the file. You must subclass this so as you
    can read the contents of the file. There are default empty
    implementations for each method, so you only need to override the
    ones you really need. 
*/
class PatListXmlParser : public PSetXMLEvtHandler
{
    private :
  boolean m_isa;
  bool m_isInherited;
  char * m_pattern_string;

  protected:

    public:
  PatListXmlParser(PatListSheet *sheet );
  virtual ~PatListXmlParser();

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
