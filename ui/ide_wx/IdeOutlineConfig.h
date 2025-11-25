/////////////////////////////////////////////////////////////////////////////
// Name   :     IdeOutlineConfig.h
// Purpose:     Immediate Mode Config Window
// Author :     Vardan Kurkchiyan
// Licence:     LTX Propriorty Licence
/////////////////////////////////////////////////////////////////////////////

#ifndef OUTLINECONFIG_H
#define OUTLINECONFIG_H  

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
class IdeOutlineConfigWindow;
class IdeOutlineView;


#define LIB_IS_OPTIMIZED 0
#define LIB_IS_DEBUG 1

class OutlineListCtrl : public UnisonListCtrl  
{
	DECLARE_CLASS(OutlineListCtrl)
		DECLARE_EVENT_TABLE()

	protected:
		bool m_usesBlankAttr; // not all of the lists will be editable
	public:

		// ctor, dtors
		OutlineListCtrl(wxWindow *parent,const wxWindowID id,const wxPoint& pos,const wxSize& size,signed int style,ewView *view, bool usesBlankAttr = true )
			: UnisonListCtrl (parent, id, pos, size, style, view), m_usesBlankAttr(usesBlankAttr) {}

		virtual ~OutlineListCtrl(){} ///< destructor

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

		// Parent wrapper funtions
		int GetLinkerPathListId();
		int GetIncludePathListId();
		void DoPopupMenu(wxWindow *win, const wxPoint& pos, wxArrayInt& itemList);
};

class OutlineFlagsListCtrl : public OutlineListCtrl  
{
	DECLARE_CLASS(OutlineFlagsListCtrl)
		DECLARE_EVENT_TABLE()

	protected:
		void showContextMenu(const wxPoint& pos);

	public:

		// ctor, dtors
		OutlineFlagsListCtrl(wxWindow *parent,const wxWindowID id,const wxPoint& pos,const wxSize& size,signed int style,ewView *view );

		virtual ~OutlineFlagsListCtrl(){} ///< destructor

		// virtual functions
		virtual wxString OnGetItemText(long item, long column) const; ///< VIRTUAL list required, returns string

		// event handlers
		void OnCommand ( wxCommandEvent& event);
		void OnContextMenu(wxContextMenuEvent& event);
};

#define UN_FILE_LIST_COL_0 0
#define UN_FILE_LIST_COL_1 1
class OutlineFileListCtrl : public OutlineListCtrl  
{
	DECLARE_CLASS(OutlineFileListCtrl)
		DECLARE_EVENT_TABLE()

	protected:
		void showContextMenu(const wxPoint& pos);

	public:  
		// ctor, dtors
		OutlineFileListCtrl(wxWindow *parent,const wxWindowID id,const wxPoint& pos,const wxSize& size,signed int style,ewView *view ); ///< constructor
		virtual ~OutlineFileListCtrl(); ///< destructor

		// virtual functions
		virtual wxString OnGetItemText(long item, long column) const; ///< VIRTUAL list required, returns string

		// event handlers
		void OnCommand ( wxCommandEvent& event);
		void OnContextMenu(wxContextMenuEvent& event);
};

class OutlineDirListCtrl : public OutlineListCtrl  
{
	DECLARE_CLASS(OutlineDirListCtrl)
		DECLARE_EVENT_TABLE()

	protected:							 /// 
		virtual void showContextMenu(const wxPoint& pos);

	public:

		// ctor, dtors
		OutlineDirListCtrl(wxWindow *parent,const wxWindowID id,const wxPoint& pos,const wxSize& size,signed int style,ewView *view, bool usesBlankAttr = true ); ///< constructor
		virtual ~OutlineDirListCtrl(); ///< destructor

		// virtual functions
		virtual wxString OnGetItemText(long item, long column) const; ///< VIRTUAL list required, returns string

		// event handlers
		void OnCommand ( wxCommandEvent& event);
		void OnContextMenu(wxContextMenuEvent& event);
};



/** Unison application library editor control that interfaces
 *       with the aui editorfarm notebook.
 */
class IdeOutlineConfigWindow : public UnisonPanel  
{ 
	DECLARE_DYNAMIC_CLASS(IdeOutlineConfigWindow)
		DECLARE_EVENT_TABLE()
	private:
		wxImageList *m_imageList;	// test editor specific images like the result expr button icons
		wxSize m_oldSize;

		// all of the widgets go here
		wxNotebook  *m_notebook;
		wxTextCtrl * m_dotText;

		// first page widgets
		FocusTextCtrl *m_sourceFilename;
		wxButton   *m_sourceFilesBrowser;
		FocusTextCtrl *m_linkedFilename;
		wxButton   *m_linkedPathBrowser;
		FocusTextCtrl *m_buildPath;
		wxButton   *m_buildPathButton;

		// third page widgets
		OutlineListCtrl  *m_compilerFlagsList;
		OutlineListCtrl  *m_linkerFlagsList;
		OutlineDirListCtrl  *m_linkerPathList;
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
		OutlineDirListCtrl   *m_includesList;
		wxButton        *m_includeDirsAdd;
		wxButton        *m_includeDirsRemove;          
		wxBitmapButton  *m_includeDirsUp;
		wxBitmapButton  *m_includeDirsDown;          

		// helper called by the constructor.... got tired of adding things there.
		void initWidgets();
		int dirButtonToText(int buttonId);

		// used like an id 
		FocusTextCtrl * _contextControl; // so we know which text field is the target of the context menu's OnCommand

	protected:

		/// convenience function that associates the various buttons with the list controls. returns NULL if not found
		OutlineListCtrl* buttonIdToListControl(int buttonId);
		/// convenience function that associates the various list id's with the list controls. returns NULL if not found
		OutlineListCtrl* listIdToListControl(int listId);

		wxPanel * createFirstPage(wxNotebook *notebook);
		wxPanel * createSecondPage(wxNotebook *notebook);
		wxPanel * createThirdPage(wxNotebook *notebook);
		wxPanel * createFourthPage(wxNotebook *notebook);
		wxPanel * createFifthPage(wxNotebook *notebook);

		/// helper function to ignore the right click in a text control
		void disableRightClick(wxWindow * control);

		/// default is to the leave the string unconverted
		void SetDirectory(int whichId, const wxString& path, bool convertToRelative = false);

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
		/** IdeOutlineConfigWindow constructor
		  @param vv  is the view this controls is linked to
		  @param parentw  is the aui notebook tab in the editor farm
		  @param pos  is the position (aui notbook will override this)
		  @param size  is the size of the control (aui notbook will override this)
		  @param style  is the window styles flag
		 */
		IdeOutlineConfigWindow(ewView *vv = NULL, wxWindow *parentw = NULL, bool tooltipsEnable = true, signed int tooltipsDelay = 1000, const wxPoint& pos = wxDefaultPosition , const wxSize& size = wxDefaultSize, signed int style = 0);
		~IdeOutlineConfigWindow();
		ewView *GetView() const { return(m_view);}

		/// helper function to get to the document's cached last visited
		wxString GetLastVisitedDirectory();
		void SetLastVisitedDirectory(const wxString& newDir);

		void OnFocusWindow( wxFocusEvent & event); // focus 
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

		void OnClose(wxCloseEvent &event);

		// first page widget access
		void SetLinkedFilename(const wxString& filename);
		void SetSourceFilePath(const wxString& filename);
		void SetDotMessage(const char * alo_path);

		void SetBuildPath(const wxString& dirname);

		// second page widgets

		int GetLinkerPathListId() {return m_linkerPathList == NULL ? wxNOT_FOUND : m_linkerPathList->GetId();}

		void ReloadItemsList(int listId);


		// third page widgets
		int GetIncludePathListId() {return m_includesList == NULL ? wxNOT_FOUND : m_includesList->GetId();}

		void SetToolTipEnable(bool enable, signed int delay);

		// let the applib's internal notebook tell the aui manager that it has the focus
		void OnChildFocus(wxChildFocusEvent& event);

		//GetChildId staff
		enum
		{
			CHILD_BUILD_PATH = 0,
			CHILD_LIB_NAME,
			CHILD_SOURCE_PATH,
			CHILD_COMPILER_FLAGS,
			CHILD_LINKER_FLAGS,
			CHILD_LIB_PATHS,
			CHILD_INCLUDE_PATHS
		};
		enum {
			OC_DO_NOTHING = 0,
			OC_CONFIG_CHANGED = 0x0001,
			OC_REBUILD_ALL = 0x0100
		};

		wxWindowID GetChildId(wxWindowID whichOne);


		friend class IdeOutlineView;
};


#endif // OUTLINECONFIG_H

