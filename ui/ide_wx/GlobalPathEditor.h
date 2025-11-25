/////////////////////////////////////////////////////////////////////////////
// Name:        FuncEditor.h
// Purpose:     Function Call object editting component
// Author:      Mylene Marquez
// Licence:	  LTX Propriorty Licence
/////////////////////////////////////////////////////////////////////////////

#ifndef GLOBAL_PATHS_H
#define GLOBAL_PATHS_H  

#ifndef _WX_WX_H_
#include <wx/wx.h>
#endif

#ifndef EWDOCVIEWH 
	#include "EWDocView.h"
#endif
#ifndef IDETAGS_H
#include <IdeTags.h>
#endif

#ifndef ICONSUPPORTH
	#include <IconSupport.h>
#include "include/primitives.h"
#endif

#ifndef EWOBJECTFINDER_H
	#include <ewObjectFinder.h>
#include "include/primitives.h"
#include "include/shmptr_template.hxx"
#include "include/symtab.hxx"
#endif
#ifndef UNISON_FRAMEWORK_H
#include <UnisonFramework.h>
#include "include/EV_Comm.hxx"
#endif
#ifndef LTX_CONTROLS_HXX
#include <ltxControls.h>
#include "include/pointer_base.hxx"
#include "include/spreadsheet.hxx"
#include "include/expr.hxx"
#include "mtplib/ev_ExprDisplayMode.hxx"
#include "mtplib/expr_fundemental_type.hxx"
#include "include/CacheTable.hxx"
#include "mtplib/ev_type.h"
#endif

#ifndef _WX_LISTCTRL_H_BASE_
	#include <wx/listctrl.h>
#endif

#ifndef _WX_ARRSTR_H
	#include <wx/arrstr.h>
#endif

#include <wx/artprov.h>
#include <wx/imaglist.h>
#include <wx/treebook.h>
#include <wx/textctrl.h>


class GlobalPathView;
/** Adds Global Path specific handling to
 *  the unison list control
 */
class GlobalPathListCtrl : public UnisonListCtrl  
{
  DECLARE_CLASS(GlobalPathListCtrl)
  DECLARE_EVENT_TABLE()
  
 protected:
    bool m_usesBlankAttr; // not all of the lists will be editable
    wxListItemAttr m_row_attr; ///< so that the last row's font color is grey

 public:
  
  // ctor, dtors
  GlobalPathListCtrl(wxWindow *parent,const wxWindowID id,const wxPoint& pos,const wxSize& size,signed int style,ewView *view, 
                     bool usesBlankAttr = true );

  virtual ~GlobalPathListCtrl(){} ///< destructor
  GlobalPathView * GetGlobalPathView();
 void OnUpdate();

  // virtual functions
  virtual wxListItemAttr *OnGetItemAttr(long item) const; ///< VIRTUAL list required 
  virtual int OnGetItemImage(long item) const; ///< VIRTUAL list required, returns icon index
  virtual int OnGetItemColumnImage(long item, long column) const; ///< VIRTUAL list required, returns icon index
  virtual wxString OnGetItemText( long item, long col) const; 

  virtual bool UsesBlankAttr() {return m_usesBlankAttr;}
  void IgnoreRightClick(wxContextMenuEvent& event); // skips it

  /// gets the number of files from the view and sets the count 
  virtual void Reload();
  /// tells the view to rebuild its data and then calls Reload
  virtual void DoRefresh();
  virtual void ClearList();

  // event handler entries 
  void OnListDClick(wxListEvent& event);
  void OnEditLabel(wxListEvent& event);

  void OnSize(wxSizeEvent& event);
  // added so that the controls tell the AUI manager that they've got focus. That way the pane will show as active
  void OnSetFocus(wxFocusEvent& event);

};

/** Global Paths editor control that interfaces
*       with the aui console farm notebook.
*/
class GlobalPathWindow : public UnisonPanel  
{ 
	DECLARE_EVENT_TABLE()
private:

    // second page widgets
    GlobalPathListCtrl *m_pathsList;
    wxButton           *m_pathsAdd;

    int _pathsList_id;
    int _pathsAdd_id;


protected:

  /// helper function to ignore the right click in a text control
  void disableRightClick(wxWindow * control);
  void addItems(const wxArrayString& fileList, bool convertToRelative = false);
  void setToolTipEnable(wxWindow* parent, bool tooltipEnable, signed int tooltipDelay);

public:

	/** AppLibWindow constructor
			@param vv  is the view this controls is linked to
			@param parentw  is the aui notebook tab in the editor farm
			@param pos  is the position (aui notbook will override this)
			@param size  is the size of the control (aui notbook will override this)
			@param style  is the window styles flag
	*/
	GlobalPathWindow(ewView *vv, wxWindow *parentw, bool tooltipsEnable, signed int tooltipsDelay, const wxPoint& pos, const wxSize& size, signed int style);
	~GlobalPathWindow();
	ewView *GetView() const { return(m_view);}
  void OnUpdate();

	void OnFocusWindow( wxFocusEvent & event); // focus 
  void OnFileButton(wxCommandEvent& event);

  void IgnoreMouseDown(wxMouseEvent& event);// skips it
  void ReloadItemsList();
  void SetToolTipEnable(bool enable, signed int delay);

  /// let the applib's internal notebook tell the aui manager that it has the focus
  void OnChildFocus(wxChildFocusEvent& event);

	friend class GlobalPathView;
};
/** The ewView class can be used to model the viewing and editing component 
		of an application's file-based data. It is part of the document/view framework 
		and cooperates with the ewDocument, ewDocTemplate and ewDocManager classes.
*/
class GlobalPathView : public ewView
{
	DECLARE_DYNAMIC_CLASS(GlobalPathView)
  DECLARE_EVENT_TABLE()

	private:
	wxWindow     *m_parent;	 ///< pointer to the parent wxWindow object
	wxPanel      *m_panel;		///< pointer to the composite parent

  // controls
  wxArrayString m_paths;
  int _pathListId;

protected:
  bool addDirectories(const wxArrayString& fileList, bool resolve);

public:  
	GlobalPathView();
	~GlobalPathView();

  // set the control ids to simplify the interactions
  void SetPathListId(int listId) {_pathListId=listId;}
  // get the control ids to simplify the interactions
  int GetPathListId() {return _pathListId;}

  wxString GetItemText(signed int item, int col);
  
  /// returns the count of the files in the list (NOT paths) returns 0 if error
  int GetNumItems();

  // build path setters

  void RebuildItemsList(bool doReload=true);
  bool AddItems(const wxArrayString& itemArray, bool convertToRelative);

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
};


/** The ewDocument class can be used to model an application's object and 
		file-based data. It is part of the document/view framework, and cooperates 
		with the ewView, ewDocTemplate and ewDocManager classes.

		UTL integration

		the name of the document is the name of the test object.
 */
class GlobalPathDocument: public ewDocument
{
	DECLARE_DYNAMIC_CLASS(GlobalPathDocument)
	private:

protected: 

public:
	GlobalPathDocument();
	~GlobalPathDocument();

	virtual bool OnSaveDocument(const wxString& filename);
	virtual bool OnOpenDocument(const wxString& filename);
	virtual bool IsModified(void) const;
	virtual void Modify(bool mod);

  virtual void GlobalRefresh(); // this is a big hammer, reconstruct using the stored name

	virtual bool OnNewDocument(); 
  virtual bool ShouldIBeOpen();

  bool OnClientMessage(void * client_obj_ptr, int16 message1, int16 message2,
                                       int16 message3, int16 message4, int16 message5);
};













#endif //GLOBAL_PATHS_H
