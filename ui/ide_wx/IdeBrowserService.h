/////////////////////////////////////////////////////////////////////////////
// Name:        IdeBrowserService.h
// Purpose:     browsers for the ide
// Author:      Val Greene
// Licence:	wxWindows Licence
/////////////////////////////////////////////////////////////////////////////
 
#ifndef IDEBROWSERSERVICEH
#define IDEBROWSERSERVICEH  

#ifndef _WX_AUI_H_
#include <wx/aui/aui.h>
#endif
#include "wx/log.h"
#include "wx/dirctrl.h"
#include "wx/treebase.h"
#ifndef TREELISTCTRL_H
#include "treelistctrl.h"
#endif
#ifndef EWDOCVIEWH 
#include "EWDocView.h"
#endif
#ifndef IDEIDS_H
#endif

#ifndef ICONSUPPORTH
#endif


#include <wx/treectrl.h>
#include <wx/dynarray.h>
#include <wx/filename.h>

#include <ev_tree.hxx>

#ifndef UTL_APPLICATIONLIBRARY_H
#endif

#include <UTL_ImmediateMode.h>

#ifndef EVO_EXTERNALREF_HXX
#endif
#ifndef EWOBJECTFINDER_H
#include <ewObjectFinder.h>
#endif

#include "4gl/privacy_wrappers/Wrap_UTL_ApplicationLibrary.h"

using namespace stgcore;

class IdeFrame;
class BrowserView;

typedef unsigned int BTAction;

#define BT_ACTION_NONE (0)
#define BT_ACTION_OPEN (1 << 0)
#define BT_ACTION_VIEW (1 << 1)
#define BT_ACTION_NEW (1 << 2)
#define BT_ACTION_CLONE (1 << 3)
#define BT_ACTION_RENAME (1 << 4)
#define BT_ACTION_DELETE (1 << 5)
#define BT_ACTION_CUT (1 << 6)
#define BT_ACTION_COPY (1 << 7)
#define BT_ACTION_MOVE (1 << 8)

#define BT_ACTION_ALL (BT_ACTION_OPEN | BT_ACTION_VIEW | BT_ACTION_NEW | BT_ACTION_MOVE | BT_ACTION_NEW | BT_ACTION_CLONE | BT_ACTION_RENAME | BT_ACTION_DELETE | BT_ACTION_COPY)
#define BT_ACTION_THEME (BT_ACTION_OPEN | BT_ACTION_VIEW | BT_ACTION_NEW | BT_ACTION_CLONE | BT_ACTION_COPY)  // 147751 MEM 2013-04-22 

#define BT_ACTION_IS_ALLOWED(action, x) ((action & x) != 0)
#define BT_ACTION_HAS_OPEN(x) (BT_ACTION_IS_ALLOWED(BT_ACTION_OPEN,x))
#define BT_ACTION_HAS_VIEW(x) (BT_ACTION_IS_ALLOWED(BT_ACTION_VIEW,x))
#define BT_ACTION_HAS_MOVE(x) (BT_ACTION_IS_ALLOWED(BT_ACTION_MOVE,x))
#define BT_ACTION_HAS_NEW(x) (BT_ACTION_IS_ALLOWED(BT_ACTION_NEW,x))
#define BT_ACTION_HAS_CLONE(x) (BT_ACTION_IS_ALLOWED(BT_ACTION_CLONE,x))
#define BT_ACTION_HAS_RENAME(x) (BT_ACTION_IS_ALLOWED(BT_ACTION_RENAME,x))
#define BT_ACTION_HAS_DELETE(x) (BT_ACTION_IS_ALLOWED(BT_ACTION_DELETE,x))
#define BT_ACTION_HAS_CUT(x)(BT_ACTION_IS_ALLOWED(BT_ACTION_CUT,x))
#define BT_ACTION_HAS_COPY(x)(BT_ACTION_IS_ALLOWED(BT_ACTION_COPY,x))

typedef unsigned int BTSelection;
#define BT_SELECT_NONE (0)
#define BT_SELECT_ITEM (1 << 0)
#define BT_SELECT_PARENT (1 << 1)

#define BT_SELECTION_IS_ALLOWED(selection, x) ((selection & x) != 0)
#define BT_SELECTION_HAS_ITEM(x) (BT_SELECTION_IS_ALLOWED(BT_SELECT_ITEM,x))
#define BT_SELECTION_HAS_PARENT(x) (BT_SELECTION_IS_ALLOWED(BT_SELECT_PARENT,x))

//AA. SPR 145663
#define MAX_DUP_FILES 5 //number of duplicate file names in the pop up
// global function
void ShowDupFiles(const std::list<wxString>& lsDupFiles);

// we use this class to cache the envision data for the particular item
class browserblob : public datablob 
{
  wxArrayString _item_strings;
  wxArrayString _variable_strings;
  EVO_ExternalRef::ExternalRefType m_ext_ref_type; // deal with the silent destruction of ext refs belonging to pattern objects

public:
  enum BT_CONTENT_TYPE {
    BT_UNKNOWN,
    BT_PROGRAM_FILE, // testprog.una
    BT_OBJECT_FILES_FOLDER, // Object Files
    BT_APP_LIB_FOLDER,  // Application Libraries
    BT_IMM_MODE_FOLDER,  // Application Libraries
    BT_GLOBAL_PATHS,   // Global Paths
    BT_PATTERN_FOLDER, // Pattern Files
    BT_PATTERN_MAP,    // Pattern Map Object Name inside the Pattern Files folder
    BT_PATTERN_FILE,   // Pattern File
    BT_EXTERNAL_FILES,  // object file.uno
    BT_OBJECT_TYPE_FOLDER, // ev_type name
    BT_OBJECT, // object name
    BT_APP_LIB, // Application Library object name inside the Application Libraries folder
    BT_IMM_MODE, // Application Library object name inside the Application Libraries folder
    BT_SOURCE_FOLDER, // Source Files folder inside the Application Library object name folder
    BT_SOURCE_FILE, // source file inside Source Files folder
    BT_INCLUDE_FOLDER, // Include Files folder inside the Application Library object name folder
    BT_INCLUDE_FILE,  // include file inside Include Files folder 

     // 147751 MEM 2013-04-22 added the support for the globally loaded items
    BT_GLOBALS_FOLDER, // Globally Loaded
    BT_UNSO_FOLDER,  // Global Libraries
    BT_UNSO_FILE,    // unso 
    BT_THEMES_FOLDER, // Global Themes
    BT_THEMES_TYPE,  // AliasMap or FormatSet folder in Global themes
    BT_ALIAS_MAP_FILE, // AliasMap object in the Globally Loaded
    BT_FORMAT_SET_FILE // FormatSet object in the Globally Loaded
  };

private:
    BT_CONTENT_TYPE m_blob_type; 
    ev_type m_envision_type;
    bool m_in_testprog;

public:
  browserblob(BT_CONTENT_TYPE type, const wxArrayString& columnStrings,int num=-1, void *base=NULL, ev_type theType=EV_NOTHING, bool bInTestProg=true);
  browserblob(BT_CONTENT_TYPE type, const wxArrayString& columnStrings, const wxArrayString& variable, int num=-1, void *base=NULL, ev_type theType=EV_NOTHING, bool bInTestProg=true);
  virtual ~browserblob();

  wxString& GetVariableString(int index) { return _variable_strings.Item(index);}
  int GetVariableCount() { return _variable_strings.GetCount();}
  void SetVariableStrings(wxArrayString& newstrings);

  wxString GetColumnString(int column);
  void SetColumnString(wxString& itemText, int column = 0);
  void SetColumnStrings(wxArrayString& newstrings);

  // pattern objects are attached to external references. When the pattern object is deleted,
  // the eternal reference is deleted. However, we don't want a separate message as that would
  // screw up the moving into and out of the other external references
  bool IsExtRef(EVO_ExternalRef::ExternalRefType refType) {return m_ext_ref_type == refType;}
  void SetExtRefType(EVO_ExternalRef::ExternalRefType refType){m_ext_ref_type = refType;}

  bool InTestProg() {return m_in_testprog;}

  ev_type GetType() {return m_envision_type;}
  browserblob::BT_CONTENT_TYPE GetBlobType() const {return m_blob_type;}
  bool CanOpenFile();
  bool IsPattern();
};

class BrowserTreeItemData : public wxTreeItemData
{
  public:
	BrowserTreeItemData(tree_node * node = NULL);
	~BrowserTreeItemData();

  tree_node* GetNode() { return _node;}
  void SetNode(tree_node*node) { _node = node;}

  browserblob * GetBlobData() { return (_node != NULL) ? (browserblob*)_node->get_data():NULL;}

private:
  tree_node * _node; 
};


// subclass to add event handlers and other
// generic controls for the views
//class bTreeCtrl : public wxTreeCtrl
class BrowserTreeListCtrl : public wxTreeListCtrl
{
 protected :

  DECLARE_DYNAMIC_CLASS( BrowserTreeListCtrl )  
  DECLARE_EVENT_TABLE() 

  //140515 MEM 2012-02-17 moved the _created_bs to the IdeApplication class
  ewView *m_view;
  wxTreeItemId _active_node_id; // item that the mouse was clicked on for the show menu
  bool b_ignore_folder_state; // see SetIgnoreFolderState below

  protected:

  virtual void createGenericMenu(wxMenu& menu, bool canAccessSharedMemory, bool canExecGhost,bool fileCommandsOk);
  virtual void createAppLibFolderMenu(wxMenu& menu, bool canExecGhost, bool canCompile);
  virtual void createAppLibMenu(wxMenu& menu, bool canExecGhost,bool canCompile, wxString& selectedText);
  virtual void createImmModeFilesFolderMenu(wxMenu& menu, bool canAccessSharedMemory, bool canCompile);
  virtual void createImmModeFilesMenu(wxMenu& menu, bool canAccessSharedMemory,bool canCompile, wxString& selectedText);
  virtual void createObjectFolderMenu(wxMenu& menu, bool cannAccessSharedMemory, bool canAccessGhost, bool fileCommandsOk, bool canBuild, BTAction perms, wxString& selectedText);
  virtual void createExternalRefMenu(wxMenu& menu, bool canAccessSharedMemory, bool canAccessGhost);
  virtual void createObjectMenu(wxMenu& menu, bool cannAccessSharedMemory, bool canAccessGhost, bool fileCommandsOk, 
                                bool canBuild, bool needsCompile, BTAction perms, wxString& selectedText);
  virtual void closeBaseSymbols(const ewBaseSymbolArray& bsList);

  virtual void add3rdPartyMenus(wxMenu& menu, wxString& objectType);

  public :
  BrowserTreeListCtrl ( wxWindow* parent = NULL, 
                	      wxWindowID id = wxID_ANY, 
                	      const wxPoint& pos = wxDefaultPosition, 
                	      const wxSize& size = wxDefaultSize,
                	      signed int style = wxTR_DEFAULT_STYLE,
                	      const wxValidator& validator = wxDefaultValidator,
                	      const wxString& name = "BrowserTreeListCtrl" );
  virtual ~BrowserTreeListCtrl();

  ///convenience function to fish the blob object out of the
  virtual browserblob::BT_CONTENT_TYPE GetBrowserBlobType(wxTreeItemId& itemId);

  ///convenience function to fish the blob object out of the
  virtual browserblob * GetBrowserBlob(wxTreeItemId& target);

  ///convenience function to fish the tree_node object
  virtual tree_node * GetTreeNodeFromId(wxTreeItemId& target);

  // delete the treenode from the view's tree_house
  virtual void DeleteTreeNode(tree_node *node);

  /// convenience function to cause an object pointed at by the item
  virtual bool ExamineItem(const wxTreeItemId& itemId, bool isMultiOpen = false);

  virtual void DeNestSelected(wxArrayTreeItemIds& selections, int& has_objects, int& has_external_refs, 
                              ewBaseSymbolArray& obj_list, ewBaseSymbolArray& pending, bool& has_subflows);

  // changing the folder state causes OnFolderState to be called. This allows us to keep the 
  // treehouse in sync with the control. However, if we're building the tree, then we are going the
  // opposite way and we don't need to keep rebuilding crap. So, SetIgnoreFolderState(true) will cause
  // us to ignore OnFolderState -- make sure you SetIgnoreFolderState(false) when you're done!
  virtual bool IgnoreFolderState() { return b_ignore_folder_state;}
  virtual void SetIgnoreFolderState(bool state) { b_ignore_folder_state= state;}

  /// convenience function to open a source file
  virtual bool OpenFile(browserblob * bdata);

  virtual wxTreeItemId& GetActiveItem() {return _active_node_id;}
  virtual bool HaveSameParent(wxArrayTreeItemIds& items);

  bool SearchString(wxFindDialogEvent& event);

  // 140515 MEM 2012-02-17 moved the Set/GetCreatedBaseSymbol to the IdeApplication class

  virtual void SetItemForeground(wxTreeItemId& item, const wxColour& newcolor, browserblob::BT_CONTENT_TYPE type, bool recursive=true);
  virtual void ReadFolderStates(wxTreeItemId& item);
  virtual void UpdateAppLibStates(wxTreeItemId& item);
  virtual void UpdateAppLibStates();
  virtual bool PopupMenu(wxMenu* menu, browserblob * clickedBlob, const wxPoint& pos = wxDefaultPosition);

  ewView *GetView(); 
  void SetView(ewView *);
  void OnItemActivated(wxTreeEvent& event);
  void OnItemMenu(wxTreeEvent& event);
  void OnItemRClick(wxTreeEvent& event);
  void OnSelectionChanged(wxTreeEvent& event);

  /// folder has either been collapsed or expanded. event id distinquishes which
  void OnFolderState(wxTreeEvent& event);
  void OnDeleteItem(wxTreeEvent& event);

  void NotifySetFocusEvent( );

  void OnBrowserMenu (wxCommandEvent &event);
  void On3rdPartyMenu (wxCommandEvent &event);
  void OnUnoMenu (wxCommandEvent &event);

  void OnFilesCommand (wxCommandEvent &event);
  void OnAppLibCommand (wxCommandEvent &event);

  void OnImmModeCommand (wxCommandEvent &event);

  bool ShowMenu(wxTreeItemId& itemId, const wxPoint& pt); // void ShowMenu(wxTreeItemId id, const wxPoint& pt);
   
  virtual wxString OnGetItemText( wxTreeItemData* data, signed int column) const;

  // sorting
  // this function is called to compare 2 items and should return -1, 0
  // or +1 if the first item is less than, equal to or greater than the
  // second one. The base class version performs alphabetic comparaison
  // of item labels (GetText)
  virtual int OnCompareItems (const wxTreeItemId& item1, const wxTreeItemId& item2);

  // special cased so we don't use a deleted view (this only handles the default view
  ewView * StartClosing() {ewView * tmp = m_view; m_view = NULL; return tmp;} // SPR 132944 01/10/2011
  void CancelClosing(ewView* view) { m_view = view;} // SPR 132944 01/10/2011

};

enum {
  ideBV_NONE = 0,
  ideBV_OBJECT_USAGE = 1 << 0,
  ideBV_PATHS = 1 << 1, 
  ideBV_ALL_COLUMNS = ideBV_OBJECT_USAGE | ideBV_PATHS
};

class BrowserTreeHouse : public tree_house
{
public:

  BrowserTreeHouse();
  virtual ~BrowserTreeHouse();

};

class BrowserView : public ewView
{
  DECLARE_DYNAMIC_CLASS(BrowserView )
  DECLARE_EVENT_TABLE() 
 
private:

protected:
    wxArrayTreeItemIds m_app_lib_ids; 
    wxColour m_themes_fg;  // 147751 MEM 2013-04-22 dark grey color from settings
    
    bool m_auto_ext_launch;
    bool m_auto_int_launch;

    wxWindow *m_frame; ///< pointer to the parent wxWindow object
    BrowserTreeListCtrl *m_editor; ///< pointer to the wxTreeListCtrl 
    wxImageList *m_imagelist;   ///< where to keep the icons
    wxArrayInt m_mini_map; // map of mini define to imagelist index    
    BrowserTreeHouse * m_tree_house; 

    bool m_force_delete; // used to indicate that the delete is coming in from ClientMessage and must
                         // remove the items from the list

    virtual wxTreeItemId addItem (wxTreeItemId&, int,wxString&, int,browserblob::BT_CONTENT_TYPE, BaseSymbol *, ev_type, bool bInTestProg=true) {return NULL;}

     // 147751 MEM 2013-04-22 added support for themes
    virtual wxTreeItemId addObjectFolder(wxTreeItemId& parentFolder, wxString& typeString, bool bInTestProg=true, bool bIsTheme=false);

    /// helper to quickly load all of the object into a single folder. Caller is responsible for all check and the caller must      
    /// grab the mutex
    ///  // 147751 MEM 2013-04-22 added support for themes
    virtual wxTreeItemId addObjectChildren(wxTreeItemId& objectFolder, BaseSymbol** base_list, int num_obj, ev_type theType, 
                                           bool bInTestProg=true, bool bIsTheme=true);

     // 147751 MEM 2013-04-22 added support for themes
    virtual wxTreeItemId addObjectItem(wxTreeItemId& parentId, BaseSymbol*obj, bool bInTestProg=true, bool bIsTheme=false);
    virtual wxTreeItemId findChild(wxTreeItemId& item, wxString& string);

    virtual void setColumnStrings(wxArrayString& columnStrings, const char * name, const char * path=NULL, const char * usage=NULL, const char * comment=NULL);

    virtual bool updateSettings();
    bool isAutoExtLaunch() {return m_auto_ext_launch;}
    bool isAutoIntLaunch() {return m_auto_int_launch;}
    bool isAutoLaunch(bool lookingForInternal) {return lookingForInternal?isAutoIntLaunch():isAutoExtLaunch();}
    bool hasInternalEditor(BaseSymbol*);

    virtual bool removeChild(wxTreeItemId& item, void *objectPtr, ev_type& theType, unsigned int action);
    virtual wxTreeItemId findObject(wxTreeItemId& item, BaseSymbol* bs, bool recursive=true);
    void updateDependentColumns(wxTreeItemId& item, unsigned int what);
    virtual void resolve(tree_house *source, tree_house * target);
    void unpack_subflow(wxTreeItemId& objectFilesId, BaseSymbol* bs, bool bTestProg);

    // over lay support
    bool RunObjectProcessor( const char* the_argument, int the_autocompile = 0, int auto_bins = 0, int wantExtRef = 0 );
    void overlay_file( char *filename, int the_autocompile, int auto_bins, int wantExtRef );

    wxString selected_objects_into_list( int& the_object_saved);

    /// checks that the sysmbol in in the cache. If it is, then the 
    /// itme is updated. otherwise, there is no change to the item
    void updateAppLibItemState(wxTreeItemId& item, BaseSymbol*bs);

    void updateAppLibIds();
    void removeAppLibId(wxTreeItemId& item);
    void addAppLibId(wxTreeItemId& item);
    int indexAppLibId(wxTreeItemId& item);

public:  
  BrowserView();
  virtual ~BrowserView();

  BrowserTreeListCtrl *GetEditor() const { return m_editor; }
  tree_house * GetDataSource() const {return m_tree_house;}

  virtual void SetForceDelete(bool force) {m_force_delete = force;}
  virtual bool IsForceDelete(){return m_force_delete;}

  wxString GetPatternPath(BaseSymbol * base, ev_ExprDisplayMode mode);

  tree_node * GetTreeNodeFromId(wxTreeItemId& target);
  /// returns the image id's index in the view's imagelist
  int GetImageIndex(int image);

  // get the view's set of menu handles that are supported at the moment
  virtual exIdHandles GetMenuHandles();
  virtual void UpdateMenus();

  virtual void UpdateDependentColumns(unsigned int what);
  virtual void UpdateAppLibStates();
  virtual void AddEnvisionObject(BaseSymbol*, BTSelection selectIt=BT_SELECT_NONE ){}
  virtual void RemoveEnvisionObject(BaseSymbol*, unsigned int action=BT_ACTION_DELETE, bool forceDelete=false ){}
  virtual void RenameObject(BaseSymbol*bs);

  // helper to keep track of the types that can be created
  virtual bool IsAllowedOn(BTAction action, ev_type theType);

  // helper to return the bits of what this type can do returns BT_ACTION_NONE if error
  BTAction GetPermission(ev_type theType);

  // helper to let us programmatically select/make current/view the item or parent's item
  virtual void FakeMouseClick(wxTreeItemId& item, BTSelection selectIt);

 // virtual void ExpandAll(bool expand);

  void OnDraw(wxDC*) { }
  void OnFind(wxFindDialogEvent& event);
  void OnExpand(wxCommandEvent& event);
  void OnAppLibCommand(wxCommandEvent& event);

  void OnOverlay(wxCommandEvent& event);
  bool DoObjectOverlay(int overlay_id);

  void OnObjectSave(wxCommandEvent& event);
  bool DoObjectSave(int save_id);

  virtual void FillTree() {}
  virtual void ApplicationLibrariesChanged(PrivacyWrapper<UTL_ApplicationLibrary> alo);

  wxString GetSelectedStr();//AA.

  // 144500 vsargsya 2012-03-29
  // check to see if the object is in browser
  virtual bool IsInBrowser(BaseSymbol* bs);

  friend class IdeBrowserDocument; // 144566 MEM 2012-09-18
  friend class BrowserTreeListCtrl;

};

// subclass views for object,files,source,uber? 
//
//   -contains
//      -user interface (tree or treelist control)
//      -description of tree composition
//      -ids for entries, used for syncronization
//
// the ID of the tree tells the browser type :
//  A  IDE_BROWSER_OBJECT  
//  B  IDE_BROWSER_FILES 
//  C  IDE_BROWSER_SOURCE 
//  D  IDE_BROWSER_HEIRARCHY 
//  E  IDE_BROWSER_CUSTOM 

class IdeObjectsView : public BrowserView
{
  DECLARE_DYNAMIC_CLASS(IdeObjectsView )
 
private:

protected:
  // add an object item. objName is the first column, there is no path, the usage and comment come
  // from the passed in object.
  wxTreeItemId addItem (wxTreeItemId& parentFolder, int icon_type,  wxString& objName, int image_index,
                                      browserblob::BT_CONTENT_TYPE item_type, BaseSymbol * base, ev_type theType, bool bInTestProg=true);
 public:  
  IdeObjectsView();
  virtual ~IdeObjectsView();

  void OnFind(wxFindDialogEvent& ); // derived view can define what happens at the find event

  virtual void AddEnvisionObject(BaseSymbol*, BTSelection selectIt=BT_SELECT_NONE );
  virtual void RemoveEnvisionObject(BaseSymbol*, unsigned int action=BT_ACTION_DELETE, bool forceDelete=false );
  virtual void RenameObject(BaseSymbol*bs);


  bool OnCreate(ewDocument *doc, signed int flags); 
  bool OnClose(bool deleteWindow = true);
  void OnUpdate(ewView *, wxObject *);
  void FillTree();

  // 144500 vsargsya 2012-03-29
  virtual bool IsInBrowser(BaseSymbol* bs);
};

enum {
  BT_OBJECT_FILES_FOLDER_STRING = 0,
  BT_APP_LIB_FOLDER_STRING,
  BT_IMM_MODE_FOLDER_STRING,
  BT_PATTERN_FILES_FOLDER_STRING,
   // 147751 MEM 2013-04-22 added support for themes
  BT_GLOBAL_PATHS_STRING,
  BT_UNSO_STRING,
  BT_THEMES_STRING
};

//  B  IDE_BROWSER_FILES 
class IdeFilesView : public BrowserView
{
  DECLARE_DYNAMIC_CLASS(IdeFilesView )
    // the ID of the tree tells the browser type
  private:
    wxColour m_ext_ref_fg;
    wxTreeItemId  m_testProgramId;
    wxTreeItemId  m_globalExtrasId;  // 147751 MEM 2013-04-22 
    wxArrayString _staticStrings;

protected:
    void addSourceFiles(wxTreeItemId&  parent, PrivacyWrapper<UTL_ApplicationLibrary> alo);
    void addIncludeFiles(wxTreeItemId&  parent, PrivacyWrapper<UTL_ApplicationLibrary> alo);
    void updateSourceFolder(wxTreeItemId& item);
    void updateIncludeFolder(wxTreeItemId& item);

    wxTreeItemId addAppLibrary(wxTreeItemId&  parent, PrivacyWrapper<UTL_ApplicationLibrary> alo );
    wxTreeItemId addImmediateModeObject(wxTreeItemId& parent, UTL_ImmediateMode *imo );
    bool updateAppLibSubTree(wxTreeItemId& item);

    // add the test program to the tree
    wxTreeItemId addStaticItem(wxTreeItemId& parent, int iconType, wxArrayString& columnStrings,  int image_id, 
                          browserblob::BT_CONTENT_TYPE itemType, BaseSharedObject*base=NULL);

    // add an object item. objName is the first column, there is no path, the usage and comment come
    // from the passed in object.
    wxTreeItemId addItem(wxTreeItemId& parent, int iconType, wxString& objName,  int image_id, 
                         browserblob::BT_CONTENT_TYPE itemType, BaseSymbol*base=NULL, 
                         ev_type theType=EV_NOTHING, bool bInTestProg=true);

    // add an item. This is a wrapper for the next api
     wxTreeItemId addItem(wxTreeItemId& parent, int iconType, const wxArrayString& columnStrings, int image_id, 
                          browserblob::BT_CONTENT_TYPE itemType, BaseSymbol*base=NULL, 
                          ev_type theType=EV_NOTHING, bool bInTestProg = true);

    // add an item that contains item specific variable data -- for example, the source and include files
    // contain the full absolute path so we can double click and get it.
    wxTreeItemId addItem(wxTreeItemId& parent, int iconType, const wxArrayString& columnStrings, 
                         const wxArrayString& variable, int image_id, 
                         browserblob::BT_CONTENT_TYPE itemType, BaseSymbol*base=NULL, 
                         ev_type theType=EV_NOTHING, bool bInTestProg = true);

    void initTestProgramBranch();
    void initGlobalBranch();  // 147751 MEM 2013-04-22 
    void getTestProgramStrings(wxArrayString& columnStrings);
    void getGlobalStrings(wxArrayString& columnStrings);  // 147751 MEM 2013-04-22 

    virtual void setColumnsFilename(wxArrayString& columnStrings, wxFileName& filename, const char* usage=NULL, const char * comment=NULL);

    void unpack_eref(wxTreeItemId& externalRefFolderId, EVO_ExternalRef* eref, bool bInTestProg=true);

    wxString& getStaticFolderString(int index) {return _staticStrings.Item(index);}
    bool updateSettings();

 public:  
  IdeFilesView();
  virtual ~IdeFilesView();

  void FillTree();
  void OnFind(wxFindDialogEvent& ); // derived view can define what happens at the find event

  virtual void AddEnvisionObject(BaseSymbol*, BTSelection selectIt=BT_SELECT_NONE );
  virtual void RemoveEnvisionObject(BaseSymbol*, unsigned int action=BT_ACTION_DELETE, bool forceDelete=false );
  virtual void RenameObject(BaseSymbol*bs);

  // 146870 2013-04-03 converted from PatternMap to PatternSetup
  wxTreeItemId addPatternMap(wxTreeItemId& parent, EVO_PatSetup *pmo );

  void ApplicationLibrariesChanged(PrivacyWrapper<UTL_ApplicationLibrary> alo);

  bool OnCreate(ewDocument *doc, signed int flags); 
  bool OnClose(bool deleteWindow = true);
  void OnUpdate(ewView *, wxObject *);

  // 144500 vsargsya 2012-03-29
  virtual bool IsInBrowser(BaseSymbol* bs);

  friend class BrowserTreeListCtrl;
  friend class BrowserView;
};

// the embodment of the symbol table 118487
//  -enVision symbol table 
//   x -object contents
//    -some organization information
//    -aio object to file association
//
//  -source file asset information 
//   x -file proxies
//    -classes
//    -methods
//    -functions
//    -variables
//    -structs
//    -asset lookup information
//    -system asset lookup
//
//  -services 
//    -objprocessor = load,save,overlay
//  x  -objprocessor = move objects in aio files
//    -cache source file organization information 
//    -cache source file asset information
//  x  -maintain object consistancy
//    -maintain organization consistancy
//  x  -tree, tree entry, entry id factory.
//
//  -commands 
//    -act upon items
//    -browser service requests


class EVO_ExternalRef;

class IdeBrowserDocument : public ewDocument
{
   DECLARE_DYNAMIC_CLASS(IdeBrowserDocument)
   DECLARE_EVENT_TABLE()
private:

protected:
     wxArrayInt _evTypeActions;
     wxArrayString _allowedTypes;

     bool m_tp_saving_received;

     // Check every so often to see if any files have changed in an applib
     // and update the views if they have
     wxTimer * m_checkIfNeedRecompilationChanged;

     void initType2ActionsArray();

public:
  IdeBrowserDocument(); 
  ~IdeBrowserDocument();

  wxSTD ostream& SaveObject(wxSTD ostream& stream);
  wxSTD istream& LoadObject(wxSTD istream& stream);

  virtual bool OnSaveDocument(const wxString& filename);
  virtual bool OnOpenDocument(const wxString& filename);
  virtual bool IsModified(void) const;
  virtual void Modify(bool mod);

  void OnCheckNeedsRecompileTimer(wxTimerEvent &WXUNUSED(event));

  // helper to keep track of which types can have which operation done on them
  // by default we use the browser document's IsAllowedOn, derived classes
  // can override this
  bool IsAllowedOn(BTAction action, ev_type theType);

  // helper to return the bits of what this type can do returns BT_ACTION_NONE if error
  BTAction GetPermission(ev_type theType);

  // returns the type strings that the tool can create
  wxArrayString& GetAllowedTypes();

  /// make the browser update with object creation and deletion
  virtual bool OnClientMessage(void* client_obj_ptr, int16 message1, int16 message2,
							   int16 message3, int16 message4, int16 message5);

  virtual void AddEnvisionObject(BaseSymbol* bs, BTSelection selectIt=BT_SELECT_NONE );
  virtual void RemoveEnvisionObject(BaseSymbol* bs, unsigned int action=BT_ACTION_DELETE, bool forceDelete=false);
  virtual void RemoveEnvisionObject(ewBaseSymbolArray& bs_array, unsigned int action=BT_ACTION_DELETE, bool forceDelete=false);
  virtual void RenameObject(BaseSymbol*bs);
  virtual void UpdateDependentColumns(unsigned int what);
  virtual void UpdateAppLibStates();
  void UpdateAppLibCache();
  void UpdateAppLibDatabasesAndDocs();

  // view specific updates 
  /// tell the files view to rebuild the contents of the source and include folders for this library
  virtual void ApplicationLibrariesChanged(PrivacyWrapper<UTL_ApplicationLibrary> alo, bool updateEditor);

  // 144500 vsargsya 2012-03-29
  // check to see if the object is in any view
  virtual bool IsInBrowser(BaseSymbol* bs);

  friend class BrowserView;
};

#endif
