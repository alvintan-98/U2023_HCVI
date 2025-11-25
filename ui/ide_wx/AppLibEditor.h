/////////////////////////////////////////////////////////////////////////////
// Name:        FuncEditor.h
// Purpose:     Function Call object editting component
// Author:      Mylene Marquez
// Licence:	  LTX Propriorty Licence
/////////////////////////////////////////////////////////////////////////////

#ifndef APPLIBEDITOR_H
#define APPLIBEDITOR_H  

#ifndef _WX_WX_H_
#include <wx/wx.h>
#endif

#ifndef EWDOCVIEWH 
#endif
#ifndef IDETAGS_H
#include <IdeTags.h>
#endif

#ifndef EWOBJECTFINDER_H
#endif
#ifndef UNISON_FRAMEWORK_H
#endif


#ifndef _WX_LISTCTRL_H_BASE_
	#include <wx/listctrl.h>
#endif

#ifndef _WX_ARRSTR_H
	#include <wx/arrstr.h>
#endif

#include <wx/artprov.h>
#include <wx/imaglist.h>
#include <wx/notebook.h>
#include <wx/treebook.h>
#include <wx/textctrl.h>
#include <wx/splitter.h>

#ifndef _WX_MENU_H_BASE_
	#include <wx/menu.h>
#endif

#ifndef _WX_WXSTRINGH__
	#include <wx/string.h>
#endif

#ifndef ICONSUPPORTH
#endif
#ifndef LTX_CONTROLS_HXX
#include <ltxControls.h>
#endif

#ifndef IDEFOCUSCTRLS_H
	#include <IdeFocusCtrls.h>
#endif


class IdeFrame;
class AppLibDocument;
class AppLibWindow;
class AppLibView;


#define LIB_IS_OPTIMIZED 0
#define LIB_IS_DEBUG 1

class AppLibElement
{
  UTL_ApplicationLibrary * m_alo;
  bool m_needsCompile;
  bool m_isOptimized;
  bool m_needsReload;
  wxArrayString m_files;
  // This will contain the list of output files from the sources 
  // (but without the suffix, such as no .ii.o, .mid.o, .pre, etc)
  std::vector<std::string> m_destSources;
  std::vector<std::string> m_filesToMonitor;
  std::time_t m_lastUpdate;

  protected:

    void clear();

  public:

     // caller must call for semaphore since we read the status and file contents
     // of the library
     AppLibElement(UTL_ApplicationLibrary*bs);

     /////////////////// semaphore free safe services
     virtual ~AppLibElement();

     UTL_ApplicationLibrary * GetAppLib(){return m_alo;}
     bool NeedsCompile() {return m_needsCompile;}
     bool IsOptimized() {return m_isOptimized;}
     bool NeedsReload() { return m_needsReload; }
     wxArrayString& GetAllFiles() {return m_files;}

     void SetLibraryType(bool isOptimized)
     { 
       m_isOptimized = isOptimized;
     }
     void SetNeedsCompile(bool needs)
      { 
        m_needsCompile = needs;
      }
     void SetNeedsReload(bool reload)
     {
       m_needsReload = reload;
     }

     //////////////////// end safe zone
     
     // caller must call for semaphore
     void FillFiles();
     void Refresh();

     // Unlike NeedsCompile above, this checks all the dependent files
     // to see if we are still up to date or not
     bool CheckIfNeedsRecompileChanged();


};


// cache of application libray objects values. This allows us to reduce the number
// of time needCompilation is called
class AppLibCache
{
  ewBaseSymbolArray m_symbolArray;
  std::vector<std::shared_ptr<AppLibElement>> m_appLibArray;

  protected:
    // caller must get the semaphore before calling
    void rebuildObjectArray();
    // no semaphore for this
    void emptyCache(); // detachs the object pointers from the array

  public:

    AppLibCache() {}
    virtual ~AppLibCache();

    // The call emptyCache -- same as destrutor.
    void KillCache(){emptyCache();}; 

    void Destroy(){emptyCache();}// because we use a global, this helps see if leaking.

    // for all files in the cache, get the full name 
    void SearchFiles(grep_engine* grepper, wxDialog *watchDlog);
    void GetAllFileNames ( wxArrayString& fileNames );

    std::shared_ptr<AppLibElement> GetCacheElement(int index);

    // rebuild the list of objects first if true. Otherwise just rebuild the needsCompile 
    // and isOptimized. Caller must get the semaphore before calling
    void Refresh( bool rebuildObjects = false);
    void Refresh( BaseSymbol*bs);

    // set the library type in the library...
    // caller must have the semaphore
    void  SetLibraryType(ewBaseSymbolArray&, bool isOptimized);
    // caller must have the semaphore
    void SetLibraryType(bool isOptimized); // sets them all

    // caller must get the semaphore before calling
    void AddLibraryStatus(BaseSymbol*bs);

    /// returns index where base symbol is stored or wxNOT_FOUND if not there
    // doesn't use a semaphore as it reads the cached status
    int Contains(BaseSymbol*bs);

    // doesn't use a semaphore as it reads the cached status
    bool NeedsCompile(BaseSymbol*);
    bool NeedsCompile(int index);

    // doesn't use a semaphore as it reads the cached status
    bool IsOptimized(BaseSymbol*);

     // doesn't use a semaphore as it reads the cached status
    void CopyBaseSymbolArray(ewBaseSymbolArray& dest, bool needsCompileOnly);

    // doesn't use a semaphore as it clears the cached status
    void RemoveLibraryStatus(BaseSymbol*bs);

    // Checks dependent files to see if any libraries need updating
    // Note: This returns true if the status has changed from not needing
    // recompilation to now needing it. This is to reduce UI refreshes.
    bool CheckIfAnyNeedCompilingChanged();
};

extern AppLibCache globalAppLibCache;


/** Adds ApplicationLibrary specific handling to the unison
 *  list control
 */
class AppLibListCtrl : public UnisonListCtrl  
{
  DECLARE_CLASS(AppLibListCtrl)
  DECLARE_EVENT_TABLE()
  
 protected:
    bool m_usesBlankAttr; // not all of the lists will be editable
 public:
  
  // ctor, dtors
  AppLibListCtrl(wxWindow *parent,const wxWindowID id,const wxPoint& pos,const wxSize& size,signed int style,ewView *view, bool usesBlankAttr = true )
                : UnisonListCtrl (parent, id, pos, size, style, view), m_usesBlankAttr(usesBlankAttr) {}

  virtual ~AppLibListCtrl(){} ///< destructor
  AppLibView * GetAppLibView() {return (AppLibView*)GetView();}

  // virtual functions
  virtual wxListItemAttr *OnGetItemAttr(long item) const; ///< VIRTUAL list required 
  virtual int OnGetItemImage(long item) const; ///< VIRTUAL list required, returns icon index
  virtual int OnGetItemColumnImage(long item, long column) const; ///< VIRTUAL list required, returns icon index

  virtual bool UsesBlankAttr() {return m_usesBlankAttr;}

  /// gets the number of files from the view and sets the count 
  virtual void Reload();
  /// tells the view to rebuild its data and then calls Reload
  virtual void DoRefresh();
  virtual void ClearList();

  virtual void MoveSelected(int to_offset);

  // event handler entries 
  void OnListDClick(wxListEvent& event);
  void OnEditLabel(wxListEvent& event);
  void OnKeyDown(wxListEvent& event);

  void OnSize(wxSizeEvent& event);
  // added so that the controls tell the AUI manager that they've got focus. That way the pane will show as active
  void OnSetFocus(wxFocusEvent& event);

};

class AppLibFlagsListCtrl : public AppLibListCtrl  
{
  DECLARE_CLASS(AppLibFlagsListCtrl)
  DECLARE_EVENT_TABLE()
  
 protected:
    void showContextMenu(const wxPoint& pos);

 public:
  
  // ctor, dtors
  AppLibFlagsListCtrl(wxWindow *parent,const wxWindowID id,const wxPoint& pos,const wxSize& size,signed int style,ewView *view );

  virtual ~AppLibFlagsListCtrl(){} ///< destructor

  // virtual functions
  virtual wxString OnGetItemText(long item, long column) const; ///< VIRTUAL list required, returns string

  // event handlers
  void OnCommand ( wxCommandEvent& event);
  void OnContextMenu(wxContextMenuEvent& event);
};

#define UN_FILE_LIST_COL_0 0
#define UN_FILE_LIST_COL_1 1
class AppLibFileListCtrl : public AppLibListCtrl  
{
  DECLARE_CLASS(AppLibFileListCtrl)
  DECLARE_EVENT_TABLE()
    
 protected:
  void showContextMenu(const wxPoint& pos);

 public:  
  // ctor, dtors
  AppLibFileListCtrl(wxWindow *parent,const wxWindowID id,const wxPoint& pos,const wxSize& size,signed int style,ewView *view ); ///< constructor
  virtual ~AppLibFileListCtrl(); ///< destructor

  // virtual functions
  virtual wxString OnGetItemText(long item, long column) const; ///< VIRTUAL list required, returns string
  
    // event handlers
  void OnCommand ( wxCommandEvent& event);
  void OnContextMenu(wxContextMenuEvent& event);
};

class AppLibDirListCtrl : public AppLibListCtrl  
{
  DECLARE_CLASS(AppLibDirListCtrl)
  DECLARE_EVENT_TABLE()
    
 protected:							 /// 
  virtual void showContextMenu(const wxPoint& pos);

 public:
  
  // ctor, dtors
  AppLibDirListCtrl(wxWindow *parent,const wxWindowID id,const wxPoint& pos,const wxSize& size,signed int style,ewView *view, bool usesBlankAttr = true ); ///< constructor
  virtual ~AppLibDirListCtrl(); ///< destructor

  // virtual functions
  virtual wxString OnGetItemText(long item, long column) const; ///< VIRTUAL list required, returns string

  // event handlers
  void OnCommand ( wxCommandEvent& event);
  void OnContextMenu(wxContextMenuEvent& event);
};



/** Unison application library editor control that interfaces
*       with the aui editorfarm notebook.
*/
class AppLibWindow : public UnisonPanel  
{ 
	DECLARE_EVENT_TABLE()
private:
  	wxImageList *m_imageList;	// test editor specific images like the result expr button icons
    wxSize m_oldSize;

    // all of the widgets go here
    wxNotebook  *m_notebook;
    wxTextCtrl * m_dotText;
    
    // first page widgets
    FocusTextCtrl *m_linkedFilename;
    wxButton   *m_linkedPathBrowser;    
    FocusTextCtrl *m_buildPath;
    wxButton   *m_buildPathButton;

    // second page widgets
    AppLibFileListCtrl *m_sourceFilesList;
    wxButton   *m_sourceFileAdd;
    wxButton   *m_sourceFileRemove; 

    AppLibFileListCtrl *m_includeFilesList;
    wxButton   *m_includeFileAdd;
    wxButton   *m_includeFileRemove;          

    // third page widgets
    wxChoice    *m_unsoConfiguration;
    AppLibListCtrl  *m_compilerFlagsList;
    AppLibListCtrl  *m_linkerFlagsList;
    AppLibDirListCtrl  *m_linkerPathList;
    wxBitmapButton    *m_compilerFlagsUp;
    wxBitmapButton    *m_compilerFlagsDown;
    wxBitmapButton    *m_compilerFlagsDelete;
    wxBitmapButton    *m_linkerFlagsUp;
    wxBitmapButton    *m_linkerFlagsDown;
    wxBitmapButton    *m_linkerFlagsDelete;
    wxBitmapButton    *m_linkerSearchUp;
    wxBitmapButton    *m_linkerSearchDown;
    wxButton          *m_linkerSearchAdd;
    wxButton          *m_linkerSearchRemove;          


    // fourth page widgets
    AppLibDirListCtrl   *m_includesList;
    wxButton        *m_includeDirsAdd;
    wxButton        *m_includeDirsRemove;          
    wxBitmapButton  *m_includeDirsUp;
    wxBitmapButton  *m_includeDirsDown;          

    // fifth page widgets
     AppLibDirListCtrl   *m_dependentList;
     wxButton        *m_dependentAdd;
     wxButton        *m_dependentRemove;          
     wxBitmapButton  *m_dependentUp;
     wxBitmapButton  *m_dependentDown;  

     AppLibDirListCtrl   *m_unsoList;
     wxButton        *m_unsoAdd;
     wxButton        *m_unsoRemove;          
     wxBitmapButton  *m_unsoUp;
     wxBitmapButton  *m_unsoDown;  


    // helper called by the constructor.... got tired of adding things there.
    void initWidgets();
    int dirButtonToText(int buttonId);

    // used like an id 
    FocusTextCtrl * _contextControl; // so we know which text field is the target of the context menu's OnCommand

protected:

  /// convenience function that associates the various buttons with the list controls. returns NULL if not found
  AppLibListCtrl* buttonIdToListControl(int buttonId);
  /// convenience function that associates the various list id's with the list controls. returns NULL if not found
  AppLibListCtrl* listIdToListControl(int listId);

  wxPanel * createFirstPage(wxNotebook *notebook);
  wxPanel * createSecondPage(wxNotebook *notebook);
  wxPanel * createThirdPage(wxNotebook *notebook);
  wxPanel * createFourthPage(wxNotebook *notebook);
  wxPanel * createFifthPage(wxNotebook *notebook);

  /// helper function to ignore the right click in a text control
  void disableRightClick(wxWindow * control);

  /// default is to the leave the string unconverted
  void setDirectory(int whichId, const wxString& path, bool convertToRelative = false);

  /// display the text menu context text menu... sets the _contextControl pointer.
  void showTextContextMenu(wxWindow*win);

  void addItems( int whichListId, const wxArrayString& fileList, bool convertToRelative = false);
  void removeSelectedItems(int listId);

  void setToolTipEnable(wxWindow* parent, bool tooltipEnable, signed int tooltipDelay);

public:

	// decode the update hint based upon the current state
	enum {
		AL_DO_NOTHING = 0,
        AL_CONFIG_CHANGED = 0x0001,
		AL_REBUILD_ALL = 0x0100
	};
	/** AppLibWindow constructor
			@param vv  is the view this controls is linked to
			@param parentw  is the aui notebook tab in the editor farm
			@param pos  is the position (aui notbook will override this)
			@param size  is the size of the control (aui notbook will override this)
			@param style  is the window styles flag
	*/
	AppLibWindow(ewView *vv, wxWindow *parentw, bool tooltipsEnable, signed int tooltipsDelay, const wxPoint& pos, const wxSize& size, signed int style);
	~AppLibWindow();
	ewView *GetView() const { return(m_view);}
	void DoRefresh();	 // get the sheet to redraw
  UTL_ApplicationLibrary * GetContext();

  bool DoUnsoDialog(wxArrayString& unsoArray);

  /// helper function to get to the document's cached last visited
  wxString GetLastVisitedDirectory();
  void SetLastVisitedDirectory(const wxString& newDir);

/*    void OnGridContextMenu( wxSheetEvent& event); // void OnGridContextMenu(wxContextMenuEvent& event); */
	void OnCommand ( wxCommandEvent& event);
	void OnFocusWindow( wxFocusEvent & event); // focus 
  void OnChoiceChanged(wxCommandEvent& event); // configuration mode changed
  void OnEnterKeyText(wxCommandEvent& event);
  void OnFocusKillText(wxFocusEvent& event);
  void OnContextMenu(wxMouseEvent& event);

  void IgnoreRightClick(wxMouseEvent& event); // skips it
  void OnSelectDirectory(wxCommandEvent& event);
  void OnFileButton(wxCommandEvent& event);
  void OnLibraryButton(wxCommandEvent& event);
  void OnMoveUpButton(wxCommandEvent& event);
  void OnMoveDownButton(wxCommandEvent& event);
  void OnDeleteButton(wxCommandEvent& event);

  void OnSplitterEvent(wxSplitterEvent& event); // 2009-08-04 MEM 126336

  // first page widget access
  void SetLinkedFilename(const wxString& filename);
  void SetDotMessage(const char * alo_path);
  void SetLibraryType(bool isOptimized);

  void SetBuildPath(const wxString& dirname);

  // second page widgets
  int GetSourceFilesListId() {return m_sourceFilesList == NULL ? wxNOT_FOUND : m_sourceFilesList->GetId();}
  int GetIncludeFilesListId() {return m_includeFilesList == NULL ? wxNOT_FOUND : m_includeFilesList->GetId();}
  int GetLinkerPathListId() {return m_linkerPathList == NULL ? wxNOT_FOUND : m_linkerPathList->GetId();}
  int GetDependentListId() {return m_dependentList == NULL ? wxNOT_FOUND : m_dependentList->GetId();}
  int GetUnsoListId() {return m_unsoList == NULL ? wxNOT_FOUND : m_unsoList->GetId();}

  void ReloadItemsList(int listId);


  // third page widgets
//  int GetConfiguration();
 // void SetConfiguration(int configMode);
  int GetIncludePathListId() {return m_includesList == NULL ? wxNOT_FOUND : m_includesList->GetId();}

  void SetToolTipEnable(bool enable, signed int delay);

  /// let the applib's internal notebook tell the aui manager that it has the focus
  void OnChildFocus(wxChildFocusEvent& event);


	friend class AppLibView;
};


/** The ewView class can be used to model the viewing and editing component 
		of an application's file-based data. It is part of the document/view framework 
		and cooperates with the ewDocument, ewDocTemplate and ewDocManager classes.
*/
class AppLibView : public ewView
{
	DECLARE_DYNAMIC_CLASS(AppLibView)
  DECLARE_EVENT_TABLE()

	private:
	wxWindow     *m_parent;	 ///< pointer to the parent wxWindow object
	wxPanel      *m_panel;		///< pointer to the composite parent

  // controls
  wxArrayString m_sourceFiles;
  wxArrayString m_sourceFilePaths;

  wxArrayString m_includeFiles;
  wxArrayString m_includeFilePaths;
  wxArrayString m_compilerFlags;
  wxArrayString m_linkerFlags;
  wxArrayString m_includePaths;
  wxArrayString m_linkerPaths;

  wxArrayString m_dependentLibraries;
  wxArrayString m_unsoLibraries;

  int m_sourceFilesListId;
  int m_includeFilesListId;
  int m_compilerFlagsListId;
  int m_linkerFlagsListId;
  int m_linkerPathListId;
  int m_includePathListId;
  int m_dependentListId;
  int m_unsoListId;

protected:
  bool addFiles( int listId, const wxArrayString& fileList, bool resolve);
  bool addDirectories( int listId, const wxArrayString& fileList, bool resolve);
  bool addFlags( int listId, const wxArrayString& fileList);
  bool addDependents(int listId, const wxArrayString& aloNameList);
  bool addUnsos(int listId, const wxArrayString& aloNameList);

  bool replaceFile( int listId, const wxString& fileName, signed int index);
  bool replaceDirectory( int listId, const wxString& directoryName, signed int index);
  bool replaceFlag( int listId, const wxString& directoryName, signed int index);
  bool replaceDepends( int listId, const wxString& itemText, signed int index);
  bool replaceUnsos( int listId, const wxString& itemText, signed int index);

  bool removeUnso(int whichList, signed int whichItem);
  bool removeDependent(int whichList, signed int whichItem);
  bool removeDirectory(int listId, signed int itemId);
  bool removeFile(int listId, signed int itemId);
  bool removeFlag(int listId, signed int itemId);

  bool moveFlag( int whichList, int from_item, int num_items, int to_itemw);
  bool moveDirectory(int listId, int from_item, int num_items, int to_item);
  bool moveDepends( int listId, int from_item, int num_items, int to_item);
  bool moveUnso( int listId, int from_item, int num_items, int to_item);

  void doSourceFilesPopupMenu(wxWindow *win, const wxPoint& pos,wxArrayInt& itemList);


public:  
	AppLibView();
	~AppLibView();

  UTL_ApplicationLibrary * GetContext();
  void SetObject( UTL_ApplicationLibrary * alo, int do_what = AppLibWindow::AL_REBUILD_ALL);

  // set the control ids to simplify the interactions
  void SetSourceFilesListId(int listId) {m_sourceFilesListId=listId;}
  void SetIncludeFilesListId(int listId) {m_includeFilesListId=listId;}
  void SetCompilerFlagsListId(int listId) {m_compilerFlagsListId=listId;}
  void SetLinkerFlagsListId(int listId) {m_linkerFlagsListId=listId;}
  void SetLinkerPathListId(int listId) {m_linkerPathListId=listId;}
  void SetIncludePathListId(int listId) {m_includePathListId=listId;}
  void SetDependentListId(int listId) {m_dependentListId=listId;}
  void SetUnsoListId(int listId) {m_unsoListId = listId;}


  // get the control ids to simplify the interactions
  int GetSourceFilesListId() {return m_sourceFilesListId;}
  int GetIncludeFilesListId() {return m_includeFilesListId;}
  int GetCompilerFlagsListId() {return m_compilerFlagsListId;}
  int GetLinkerFlagsListId() {return m_linkerFlagsListId;}
  int GetLinkerPathListId() {return m_linkerPathListId;}
  int GetIncludePathListId() {return m_includePathListId;}
  int GetDependentListId() {return m_dependentListId;}
  int GetUnsoListId() {return m_unsoListId;}

  wxString GetItemText(int listId, signed int item, int col);
  
  /// returns the count of the files in the list (NOT paths) returns 0 if error
  int GetNumItems(int listId);

  // build path setters
  void SetBuildPath(const wxString& path, bool resolve);
  void SetUnsoPath(const wxString& path, bool resolve);

  void RebuildItemsList(int listId, bool doReload=true);
  bool RemoveItem(int listId, signed int whichItem, bool updateView=false);
  void ReplaceItem( int listId, const wxString& itemText, signed int index);
  bool AddItems( int whichList, const wxArrayString& itemArray, bool convertToRelative);
  bool MoveItems( int whichList, int from_item, int num_items, int to_item, bool updateView);

  void DoPopupMenu(wxWindow *win, const wxPoint& pos, wxArrayInt& itemList);
  void ConvertPath(int listId,wxArrayInt& itemList, bool convertToRelative);

  void DoUpdateViews();

	wxPanel *GetEditor() const { return(m_panel);}
	bool OnCreate(ewDocument *doc, signed int flags);
	void OnDraw(wxDC *dc);
	void OnUpdate( ewView *sender, wxObject *hint = (wxObject *) NULL);
	bool OnClose(bool deleteWindow = true);
	void OnFind(wxFindDialogEvent& event); 
	void OnCommand (wxCommandEvent & );

  void OnChangeFilename();

	virtual void ChangeAuiTitle( const wxString & ); ///< for aui gui changes
	virtual void ChangeAuiBitmap( ewViewIcons ); ///< for aui gui changes

  virtual void UpdateMenus(); 
  virtual void UpdateToolbars();

  virtual exIdHandles  GetMenuHandles();
  virtual exIdHandles  GetToolbarHandles();
  virtual BaseSymbol * GetBaseSymbol();

};


/** The ewDocument class can be used to model an application's object and 
		file-based data. It is part of the document/view framework, and cooperates 
		with the ewView, ewDocTemplate and ewDocManager classes.

		UTL integration

		the name of the document is the name of the test object.
 */
class AppLibDocument: public ewDocument
{
	DECLARE_DYNAMIC_CLASS(AppLibDocument)
	private:
	UTL_ApplicationLibrary * m_app_lib_obj;
  wxString m_app_lib_name; // used in recovery after overlay 

protected: 
  wxString m_last_directory_visited; 
  wxString initLastVisitedDirectory();

public:
	AppLibDocument();
	~AppLibDocument();

	wxSTD ostream& SaveObject(wxSTD ostream& stream);
	wxSTD istream& LoadObject(wxSTD istream& stream);
	virtual bool OnSaveDocument(const wxString& filename);
	virtual bool OnOpenDocument(const wxString& filename);
	virtual bool IsModified(void) const;
	virtual void Modify(bool mod);

	virtual bool ValidBaseSymbol(bool checkEmpty = false);

  virtual void GlobalRefresh(); // this is a big hammer, reconstruct using the stored name

	virtual UTL_ApplicationLibrary *GetObject();
	virtual int SetObject( UTL_ApplicationLibrary *);
	virtual bool OnNewDocument(); 
	virtual void DebugDump ();

	// default for handling a client message is to do nothing and return false
	bool OnClientMessage( void* client_obj_ptr, int16 message1, int16 message2,
												int16 message3, int16 message4, int16 message5 );
	virtual void RegisterObjects();
	virtual void UnregisterObjects();

  wxString GetLastVisitedDirectory();
  void SetLastVisitedDirectory(const wxString& newDir) { m_last_directory_visited = newDir;}
};



#endif // FUNCCALLEDITOR_H

