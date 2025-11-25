//
// Copyright (C) LTX Credence 2009
//               ALL RIGHTS RESERVED
//
// Author: Mylene Marquez
// Module: utlSupport.cxx
// Created: April 28, 2009
// Description: Encapsulates the utl support needed in the flow tool.
//
//

#ifndef UTL_FLOW_SUPPORT_HXX
#define UTL_FLOW_SUPPORT_HXX

/*
 * Required Motif Include Files
 */
#include <Xm/Xm.h>
#include <Xm/TextF.h>
#include <Xm/ArrowB.h>
#include <Xm/ScrollBar.h>
#include <Xm/Separator.h>
#include <Xm/CascadeB.h>
#include <Xm/PushB.h>
#include <Xm/Label.h>
#include <Xm/List.h>
#include <Xm/DrawingA.h>
#include <Xm/MainW.h>
#include <Xm/ScrolledW.h>
#include <Xm/Form.h>
#include <Xm/MessageB.h>
#include <Xm/FileSB.h>
#include <Xm/SelectioB.h>
#include <Xm/RowColumn.h>
#include <Xm/DialogS.h>
#include <Xm/MenuShell.h>
#include <Xm/Text.h>


//#include <EV_Comm.hxx>
#include <CacheTable.hxx>
#ifndef _gcm_enh_hxx_
#include <gcm_enh.hxx>
#endif
#ifndef _char_list_xt_hxx_
#include <char_list_xt.hxx>
#endif
#ifndef PM_CACHE_HXX
#include <pm_cache.hxx>
#endif
class moObjectFinderDialog;

moObjectFinderDialog * utl_create_object_finder(Widget parent, Gcm* gcm);

// new modeling for object creation
extern int creation_intent; // 0=none, Flownode=1, TestGroup=2, Subflow=3, Bin=4, CCTestGroup=5
void selNewUnisonTest( int which_test );
void selNewUnisonCCTest( int which_test );
void selNewSubflow();
void selNewBin();
void ReplaceBinCallback ( Widget, XtPointer, XtPointer );
void ReplaceSuspendCallback ( Widget, XtPointer, XtPointer );

#define TESTGROUP_NAME "TestGroup"           // 143919 2012-08-08 MEM
#define CTESTGROUP_NAME "ConcurrentTestGroup"// 143919 2012-08-08 MEM


enum {
  MINI_UTEST_ICON = 0,
  MINI_CTEST_ICON,
  MINI_EXEC_ICON,
  MINI_LOCK_ICON
};

// represents basic selection sheet
class SelectionSheet : public SpreadsheetInterface
{

private:
  int             m_lastClick;
  int             m_clickRow;
  int             m_clickCol;

protected:

  SheetAdapter         *m_sheet_adapter;
  const char **        _column_headings; // not our memory

  // here it would be nice to have wxArrayInt !!
  std::vector<bool>     m_selections;
  bool                  m_multi_selection;

  Gcm                    *_global_gcm;
  moObjectFinderDialog   *_parent_dlog;


  // support the drawing of the icons
  bool getIconDimensions(Pixmap pm, unsigned int *width, unsigned int *height);

  // support our selections... this is NOT the spreadsheet selection mechanism. In fact we don't use that in the listmode.
  void clearSelections(); ///< sets the selections to false
  Boolean is_double_click(int row, int col, Time currentTime);

  virtual const char *fetchCellText( int ss_row, int ss_col ) = 0;
  virtual void fetchCellStyle( int ss_row, int ss_col, SHStyleData *style) = 0;

  virtual CacheCell *makeHeadingCell(const char * heading); ///< makes a heading styled cell
  virtual CacheCell *makeGridCell(const char * heading, int index = -1); ///< makes a plain styled cell
  virtual void makeCache() = 0; ///< exoected to cycle through the content list(s) and create all cells in the cache w/ makeHeadingCell and makeGridCell

  virtual int getPixmapIndex( int row, int col ); ///< expect to convert row/col into an index into m_icons

  virtual Boolean can_double_click() { return True;}

public:
  enum {
    HEADING_ROW = 0,
    BEGIN_DATA_ROW = 1
  };
  SelectionSheet( Gcm *gcm, moObjectFinderDialog *parent, bool multiselection, const char ** columnHeadings, Widget spreadsheet, Widget hscrollBar, Widget vscrollBar );
  ~SelectionSheet();

	virtual Boolean CanEntryCellChange(int, int ) { return true;}

  virtual int GetNumOfDisplayRows() = 0;
  virtual int GetNumOfDisplayCols() = 0;

  virtual char *FetchCellText( int row, int col, Boolean useValue, Boolean isCellOp);
  virtual void FetchCellStyle( int ss_row, int ss_col, SHStyleData *style);

  /// rebuild the cache based upon  the parent dialog.
  virtual void Reset(const char * seed = NULL, bool suppressRedraw=false);

  /// searches the sheet starting at row 1 and in the given column
  virtual int FindString(const char * string, int col = 0);

  virtual Pixmap GetPixmap( int row, int col ); ///< expect to convert row/col into an index into m_icons

  // SelectionSheet controlled selections
  virtual void ToggleSelection(int row, int col, bool suppressRedraw=false);
  virtual void SetSelection( const char * seed, bool suppressRedraw=false);
  virtual void SetSelection(int row, bool selectIt, bool suppressRedraw=false);
  virtual bool IsSelected(int row, int col);
  virtual bool IsMultiSelection();

  // default doesn't expand
  virtual Boolean CanPasteClipboard() {return False;};

  virtual void SelectionChange();
  virtual void DrawCell(int row, int col);
  virtual Boolean MouseEvent(int row, int col, XEvent *event);
  virtual Boolean KeyEvent(int row, int col, const char *keyChars,XEvent *event);

};

class TypeSelectionSheet : public SelectionSheet
{

protected:
  virtual const char *fetchCellText( int ss_row, int ss_col );
  virtual void fetchCellStyle( int ss_row, int ss_col, SHStyleData *style);
  virtual void makeCache(); ///< exoected to cycle through the content list(s) and create all cells in the cache w/ makeHeadingCell and makeGridCell
  virtual Boolean can_double_click() { return False;}

public:
  TypeSelectionSheet( Gcm *gcm, moObjectFinderDialog *parent, const char ** columnHeadings, Widget spreadsheet, Widget hscrollBar, Widget vscrollBar );
 ~TypeSelectionSheet();

  void ResizeEvent(bool suppressRedraw=false);

  int GetNumOfObjectRows();
  int GetNumOfDisplayRows();
  int GetNumOfDisplayCols(){return 1;}
};

class ObjectSelectionSheet : public SelectionSheet
{
protected:
  virtual const char *fetchCellText( int ss_row, int ss_col );
  virtual void fetchCellStyle( int ss_row, int ss_col, SHStyleData *style);
  virtual void makeCache(); ///< exoected to cycle through the content list(s) and create all cells in the cache w/ makeHeadingCell and makeGridCell

public:
  ObjectSelectionSheet( Gcm *gcm, moObjectFinderDialog *parent, const char ** columnHeadings, Widget spreadsheet, Widget hscrollBar, Widget vscrollBar );
 virtual ~ObjectSelectionSheet();

  void ResizeEvent(bool suppressRedraw=false);

  int GetNumOfObjectRows();
  int GetNumOfDisplayRows();
  int GetNumOfDisplayCols(){return 2;}

   // 138372
  virtual void ToggleSelection(int row, int col, bool suppressRedraw=false);
  virtual void SetSelection(int row, bool selectIt, bool suppressRedraw=false);

  // sbadalya 149918 11-26-2013
  virtual void Reset(const char * seed = NULL, bool suppressRedraw=false);
};

/**
 * This class was created to mimic the ewObjectFinder as exact as is reasonably possibe.
 */
class moObjectFinderDialog
{
  /// main dialog
    Widget          m_dlog_box;
    Widget          m_selection_box;
    Widget          m_main_form;

    Widget          m_createPolicyLabel;
    Widget          m_radioBox;
    Widget          m_inheritButton;
    Widget          m_cloneButton;
    Widget          m_filter_box;

    bool m_is_inited;

    TypeSelectionSheet   *m_typeSelectionSheet;
    ObjectSelectionSheet *m_objectSelectionSheet;
    Gcm                  *m_global_gcm;

    /// shown in the m_typeSelectionSheet and is a list of enVision type strings
    char_list_xt * m_allowed_types;

    /// shown in the m_objectSelectionSheet as column 0 and is the names of the objects of the allowed types
    char_list_xt * m_object_names;

    /// shown in the m_objectSelectionSheet as column 1 and is the type of the corresponding named object in column 0
    char_list_xt * m_object_types;

    std::vector<bool> m_privates;

    bool DoRegexFilter(const char* objectName);
    void updateCreationPolicy();
    void updateTypeList(int * allowedTypes, int num_allowed, bool * selectedTypes, int num_selected); ///<update the m_allowed_types string list with these types
    void syncObjectList(const char * seed = NULL); ///< synchronize syncObjectList to the allowed types in m_allowed_types
    void enableNewButton(bool enable); ///< enable the New... button on the main dialog


    //  143919 2012-08-08 MEM removed anyhing to do with the New dialog because of use model change.

protected:

    Pixel           _bg_color, _fg_color, _sel_color;
    pm_cache        *m_icons;
    int             m_create_type; // what we are creating

    // create the main sections of the moObjectFinderDialog.
    // create_dlog is the over all dialog
    bool create_dlog(Widget parent);

    static void filterItems_CB(Widget, XtPointer, XtPointer);

    // this is the callback function passed in by the last Show. We save this so
    // we can remove it on the next Show command in case the caller provides a different callback
    XtCallbackProc _user_callback;

    //  143919 2012-08-08 MEM removed anyhing to do with the New dialog because of use model change.

    // make the icons and put them in the shared pm_cache
    void makeIcons(Gcm * g_gcm);

    // change testgroup name to see if the ok button should be enabled
    static void change_tgname ( Widget, XtPointer, XtPointer );
public:

  // pass the parent for the dlog. Probably going to be a main_window variation
  moObjectFinderDialog(Widget parent, Gcm* gcm);
  ~moObjectFinderDialog();

  // because creation and construction are done differnetly
  bool IsOk() {return m_is_inited;}

  //  void Show(int *allowedTypes, int num_allowed, bool *selectedTypes, int num_selected, XtCallbackProc user_callback);
  void ShowFinder(int *allowedTypes, bool *selectedTypes, int num_selected, XtCallbackProc user_callback);
  void Hide();
  void CallUserCb();

  // get the pixmap at index which. return None if error
  Pixmap GetPixmap( int which );
  int GetPixmapIndex(int the_type, bool privateObj = false);

  void filterSyncObjectList();

  char_list_xt * GetAllowdTypes() {return m_allowed_types;}

  /// shown in the m_objectSelectionSheet as column 0 and is the names of the objects of the allowed types
  char_list_xt * GetObjectNames() {return m_object_names;}

  /// shown in the m_objectSelectionSheet as column 1 and is the type of the corresponding named object in column 0
  char_list_xt * GetObjectTypes() {return m_object_types;}

  std::vector<bool> GetPrivates() { return m_privates; }

  void SelectionChanged(SelectionSheet* whichSheet);

  Widget GetSelectionBox() {return m_selection_box;}
   Widget GetMainForm() {return m_main_form;}
  TypeSelectionSheet* GetTypeList() {return m_typeSelectionSheet;}
  ObjectSelectionSheet* GetObjectList() {return m_objectSelectionSheet;}

  const char *GetSelectedDefault(); //138372 returns the text for the current selection in the objects list
  void SetTestGroupName ( const char *); //138372 support for testgroup name

  Widget GetSelectionText(); //138372 convienence func to get this widget
  void EnableOKButton ( bool ); // 138994 API to manage OK button
  bool IsOkEnabled() const; // 138994 manage OK button

  bool IsInherit() const; // 144993 returns true if the inherit button is selected else false

  //  143919 2012-08-08 MEM removed anyhing to do with the New dialog because of use model change.

  int GetCreateType() const;
  void SetCreateType (int);

  friend class TypeSelectionSheet;
  friend class ObjectSelectionSheet;
  friend class SelectionSheet;
};

#endif

