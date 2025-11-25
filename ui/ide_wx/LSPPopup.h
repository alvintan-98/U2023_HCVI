//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2011 by LTX-Credence                                                //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module : Guided Programming module for TestTool
// Created: 07 28 2011
// Description:
//             
//
// History:
//            2011/07/28  vkurkchi Created.
//
//////////////////////////////////////////////////////////////////////////////////////
#pragma once
// GP includes
#include "LSPSharedObjects.h"
#include <cctype>
#include <algorithm>

// WX includes
#include <wx/dialog.h>
#include <wx/popupwin.h>
#include <wx/listctrl.h>
#include <wx/bmpbuttn.h>
#include <wx/stattext.h>
#include <wx/msgdlg.h> // wxMessageBox
#include <wx/dcclient.h> // ClientDC used to calculate text control sizes
#include <wx/richtext/richtextctrl.h>
#include <wx/renderer.h>
#include <wx/sizer.h>
#include <wx/timer.h>

// STL includes
#include <set>
#include <map>

namespace stgcore { namespace LSP 
{
class GuiImpl;

struct FuncDesc;

class GPRenderer : public wxDelegateRendererNative{
	public:
		GPRenderer() : wxDelegateRendererNative() {}
		virtual ~GPRenderer(){}
		virtual void DrawItemSelectionRect (wxWindow *win, wxDC &dc, const wxRect &rect, int flags = 0){
		if((flags & wxCONTROL_FOCUSED) == 0){
			flags = wxCONTROL_FOCUSED | flags;
		}

			wxDelegateRendererNative::DrawItemSelectionRect(win, dc, rect, flags);
		}
};

// Class get focus on self and pass key events to the parent while mouse events handled in this widget
class GPListBox : public wxListView {
	public:
		GPListBox(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, signed int style = wxLC_REPORT);
		virtual ~GPListBox();

	public:
		int GetRowHeight();
		bool SelectItem(signed int index);
		bool UnSelect(signed int index);

	private:
		// Double click event add selected word to current text
		void OnMouseMotion(wxMouseEvent& event);

	public:
		virtual bool Show(bool show = true);
		virtual void SetScrollbar(int orient, int pos, int thumbSz, int range, bool refresh = true);

	public:
		std::map<int, int> GpIcIndex;

	private:
		GPRenderer *m_customRenderer;
		wxRendererNative *m_oldRenderer;
	private:
		DECLARE_EVENT_TABLE()
};

// Arglist is a list of pairs : TYPE val_name
#define ArgList std::list< std::pair<std::string, std::string> >

typedef wxStaticText GPStaticText;

class GPBitmapBtn : public wxBitmapButton{
public:
	GPBitmapBtn() : wxBitmapButton(){}
	GPBitmapBtn(wxWindow *parent,
			wxWindowID id,
			const wxBitmap& bitmap,
			const wxPoint& pos = wxDefaultPosition,
			const wxSize& size = wxDefaultSize,
			signed int style = wxBU_AUTODRAW,
			const wxValidator& validator = wxDefaultValidator,
			const wxString& name = wxButtonNameStr)
				:wxBitmapButton(parent, id, bitmap, pos, size, style, validator,name){}
	virtual ~GPBitmapBtn(){}

public:
	void OnMouseAny(wxMouseEvent &event);
private:
	DECLARE_EVENT_TABLE()
};

class GPTextCtrl : public wxRichTextCtrl{
	public:
		GPTextCtrl(wxWindow *parent, wxWindowID id, const wxString &value = wxEmptyString,
			const wxPoint &pos = wxDefaultPosition, const wxSize &size = wxDefaultSize,
			signed int style = 0, int maxWidth = -1, int maxWidthBackup = -1, int maxHeight = -1, int maxHeightBackup = -1);
		virtual ~GPTextCtrl();

	public:
		// Interface funcions
		bool SetLabel(const wxString &text, bool smartResize = false);
		bool UpdateSize(const wxString &text, int maxWidth = -1, int maxHeight = -1, bool force = false);
		int  TotalHeight(wxString str = "");
		int  TotalWidth(wxString str = "");

		// Inherited members
		virtual void AppendText(const wxString &text);
		virtual wxSize DoGetBestSize() const;
		virtual void SetScrollbars(int pxPerUnitX, int pxPerUnitY,
								   int noUnitsX, int noUnitY,
								   int xPos, int yPos, bool refresh = true);

	private:
		// Event handlers
		void OnMouseAny(wxMouseEvent &event);
		// Utilities
		bool AddLine(int defWidth, int defHeight, int maxHeight = -1);

	private:
		std::list< std::pair<int,int> > lineSz;
		int m_xOffset;
		int m_yOffset;
		int m_maxHeight;
		int m_maxHeightBackup;
		int m_maxWidth;
		int m_maxWidthBackup;

	private:
		DECLARE_EVENT_TABLE()
};

// Class defines List Box behaviour, i.e. what to do when it gets scroll command from scintilla or 
// how ot calculate LB position

class GPToolTipWindow : public wxPopupWindow{
	public:
		GPToolTipWindow(wxWindow *parent, stgcore::LSP::GuiImpl *gui, const wxString &tip,
			const wxPoint &pref_pos = wxDefaultPosition, const wxPoint & alt_pos = wxDefaultPosition,
			const wxColor &bgColor = *wxWHITE, const wxColor &fgColor = *wxBLACK);
	public:
		wxString GetTip();
	private:
		GPTextCtrl *m_tip;
};

class GPPopupArgWindow;
class GPPopupListWindow : public wxPopupWindow{
	public:
		GPPopupListWindow( wxWindow *parent, stgcore::LSP::GuiImpl *gui );
		virtual ~GPPopupListWindow();

	// Interface
	public:
		void SetSelectionList(const std::list<GPListElem> &lst);
		void ResetSelectionList();
		wxString GetSelectedText();
		int GetSelectedItemIndex();
		bool SelectFirstItem();
		bool SelectLastItem();
		bool SelectNextItem(int count = 0);
		bool SelectPreviousItem(int count = 0);
		bool SelectPageUp();
		bool SelectPageDown();
		void RefreshList(std::string word);
		void Scroll(int scrollDirection, int count = 3);
		int GetVisibleRowsCount();
		int GetItemCount();
		void GuiInitiateCompletion();
		void SetBuddy(GPPopupArgWindow *buddy);

		void SetToolTip(int row,const wxString &tip);
		wxString GetToolTip(int row);
		bool ShowToolTip(bool show, wxPoint pos = wxDefaultPosition);
		bool ShowKbdToolTip(bool show, int row = -1);
		void StartKbdToolTipTimer();
		void SetToolTipEnabled(bool enable);

		void UpdateSizes();
		bool UpdatePosition();

	// Inherited members
	public:
		virtual void SetPosition(const wxPoint &position);
		virtual bool Show(bool show = true);
		virtual void CaptureMouse();
		virtual void ReleaseMouse( );
		virtual void Popup(wxWindow *focus = NULL);
		virtual void Dismiss( );
		/*virtual bool ProcessEvent(wxEvent &event);*/
	protected:
		virtual void DoGetPosition(int *x, int *y) const;

	// Event handlers
	private:
		void OnMouse(wxMouseEvent& event);
		void OnPaint(wxPaintEvent &event);
		void OnToolTipTimer(wxTimerEvent &event);
		void OnKbdToolTipTimer(wxTimerEvent &event);
		/*void OnIdle(wxIdleEvent &event);*/

	private:
		// Utilities
		void TemporaryReleaseMouse();
		void ClearAllElements();

	// Member variables
	private:
		GPListBox		 *m_listBox;
		stgcore::LSP::GuiImpl			 *m_gui;
		GPPopupArgWindow *m_Buddy;
		wxStaticText     *m_gpHintText;
		std::map< int, wxString> m_tTip;

		wxTimer			 m_TTimer;
		wxTimer			 m_KbdTTimer;
		GPToolTipWindow	 *m_TTipWnd;
		bool			 m_ttip_enabled;

		enum {
			gpID_ARGL_TIMER = -2000,
			gpID_ARGL_KBD_TIMER,
		};

	private:
		DECLARE_EVENT_TABLE()
};


class GPPopupArgWindow : public wxPopupWindow 
{
	public:
		GPPopupArgWindow( wxWindow* parent, stgcore::LSP::GuiImpl *gui );
		virtual ~GPPopupArgWindow();

	public: // Popup interface
		void SelectNextEnumElement();
		void SelectPrevEnumElement();
		void SelectFirstEnumElement();
		void SelectLastEnumElement();

		void ShowNextArgList();
		void ShowPrevArgList();
		void ShowFirstArgList();
		void ShowLastArgList();

		void ScrollArgList(int direction);

		void SetFuncList(const std::list<FuncDesc> &lst);
		void SetFuncName(const std::string &fname);
		void SetCurrentArgIndex(int argIndex);
		void SetCurrentListIndex(int listIndex);

		int GetCurrentArgIndex();
		int GetCurrentListIndex();

		// Enum list interface
		bool ShowEnumList(bool show = true);
		void SetEnumList(const std::set<std::string> &enumList);
		void ResetEnumList();
		void HideEnumList();
		bool IsEnumListShown();
		wxString GetSelectedEnum();
		void RefreshEnumList(std::string word);

		void HasMouseDragElement(wxMouseEvent& event);

		bool UpdateArgs();
		void UpdateSizes(bool reposition = false);
		void UpdatePosition();
		void UpdateEnumList();

		void TemporaryReleaseMouse();

	// Virtual function inherited from parent
	public:
		virtual bool Show(bool show = true);
		virtual void Popup(wxWindow *focus = NULL);
		virtual void Dismiss( );
		virtual void CaptureMouse();
		virtual void ReleaseMouse( );
		virtual void SetFocus();
		virtual void SetPosition(const wxPoint &position);
	protected:
		virtual void DoGetPosition(int *x, int *y) const;

	// Event handlers
	private:
		void OnMouse(wxMouseEvent& event);
		void OnBtnNext(wxCommandEvent &event);
		void OnBtnPrev(wxCommandEvent &event);
		void OnPaint(wxPaintEvent &event);

	// Utilities
	private:
		void CreateHorizontalLayout();
		bool TryToUpdateArgs(int width, int height, wxString seperator = ", ", wxString newLine = "\n", bool force = false);

	// Member variables
	private:
		GPBitmapBtn *m_btnNextArgL;
		GPStaticText *m_textSel;
		GPBitmapBtn *m_btnPrevArgL;
		GPTextCtrl *m_textArgLst;

		stgcore::LSP::GuiImpl *m_gui;
		std::list<FuncDesc> m_lstArgs;
		std::string m_strFName;

		int m_nCurrentItem;
		int m_nCurrentArg;
		int m_border;// Default border width

		bool m_bIsHorizontal;

		enum {
			gpID_ARG_WND = -1000,
			gpID_ARG_NBTN,
			gpID_ARG_PBTN,
			gpID_ARG_CNTR,
			gpID_ARG_LST,
			gpID_ARG_LST_BEF,
			gpID_ARG_LST_SEL,
			gpID_ARG_LST_AFT,

			gpID_TIMER,
		};

		GPPopupListWindow *m_lstEnumList;


	private:
		DECLARE_EVENT_TABLE()
};

}}

