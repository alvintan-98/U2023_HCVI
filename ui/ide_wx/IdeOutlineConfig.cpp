/////////////////////////////////////////////////////////////////////////////
// Name   :     IdeOutlineConfig.cpp
// Purpose:     Immediate Mode Config Window
// Author :     Vardan Kurkchiyan
// Licence:     LTX Propriorty Licence
/////////////////////////////////////////////////////////////////////////////

#ifndef OUTLINECONFIG_H
	#include "IdeOutlineConfig.h"
#endif

#ifndef IDEOUTLINEEDITOR_H
#endif

#ifndef _WX_FILEDLG_H_BASE
	#include <wx/filedlg.h>
#endif

#ifndef IDEFRAME_H
#endif

#ifndef SUPPORT_DLOGS_H
	#include <SupportDlogs.h>
#endif
#ifndef IDEBROWSERSERVICEH
	#include "IdeBrowserService.h"
#endif
#ifndef IDECOMPILESERVICE_H
	#include "IdeCompileService.h"
#endif
#ifndef IDEDEBUGSERVICE_H
	#include "IdeDebugService.h"
#endif


#ifndef TESTPROG_HXX
#endif
#include <wx/toolbar.h>
#include <wx/splitter.h>
#include <EVSODescription.hxx>
#include <UTL_BaseMid.h>

#include <wx/arrimpl.cpp> // this is a magic incantation which must be done!

const int CONFIG_PANEL_BORDER = 3;
const int CONFIG_PANEL_SPACER = 1;

wxString OUTLINE_LIST_DOUBLE_CLICK_PROMPT = wxT("<Double click to edit>");
wxString OUTLINE_DOT_MESSAGE = wxT("The path to this Immediate Mode code is \".\" and it currently resolves to:  ");

wxString ConvertFilePath(UTL_ImmediateMode * im,const wxString& originalString, bool convertToRelative);

IMPLEMENT_DYNAMIC_CLASS( IdeOutlineConfigWindow, wxPanel )
BEGIN_EVENT_TABLE ( IdeOutlineConfigWindow, wxPanel )
	EVT_SET_FOCUS ( IdeOutlineConfigWindow::OnFocusWindow )
	EVT_CLOSE     ( IdeOutlineConfigWindow::OnClose )
END_EVENT_TABLE ()

/**
*                  I M M E D I A T E    M O D E    O B J E C T    W I N D O W
*/

IdeOutlineConfigWindow::IdeOutlineConfigWindow(ewView *vv, wxWindow *parentTab, bool tooltipEnable,  signed int tooltipDelay,
										 const wxPoint& pos, const wxSize& size, signed int )
: UnisonPanel (vv, parentTab, wxID_ANY, pos, size, wxTAB_TRAVERSAL | wxNO_BORDER, wxString(wxT("Outline Config Editor"))),
m_imageList(NULL), m_oldSize(wxDefaultSize), _contextControl(NULL)
{
	initWidgets();

	//////////////////////////////////////////////////////////////////
	//////////////////    Main Panel is this    //////////////////////
	//////////////////////////////////////////////////////////////////

	wxBoxSizer *mainSizer = new(std::nothrow) wxBoxSizer( wxVERTICAL); 
	mainSizer->AddSpacer(14);

	//////////////////////////////////////////////////////////////////
	//////////////            AppLib  Main Panel          ////////////
	//////////////////////////////////////////////////////////////////
	m_notebook = new(std::nothrow) wxNotebook(this, wxID_ANY, wxDefaultPosition, wxDefaultSize/*GetClientSize()*/, wxNB_TOP);
	disableRightClick(m_notebook); 

	mainSizer->Add(m_notebook, wxSizerFlags(1).Align(wxALIGN_CENTER_HORIZONTAL).Expand());

	//////////////////////////////////////////////////////////////////
	//////////////               First Page               ////////////
	//////////////////////////////////////////////////////////////////
	wxPanel * firstPage = createFirstPage(m_notebook);
	firstPage->Connect(firstPage->GetId(), wxEVT_CHILD_FOCUS,
					   wxChildFocusEventHandler(IdeOutlineConfigWindow::OnChildFocus),(wxObject*) NULL,this);
	disableRightClick(firstPage);
	m_notebook->AddPage(firstPage, wxT("Output Paths"), true);

	//////////////////////////////////////////////////////////////////
	//////////////              Third Page               ////////////
	//////////////////////////////////////////////////////////////////
	wxPanel * thirdPage = createThirdPage(m_notebook);
	m_notebook->AddPage(thirdPage, wxT("Compiler and Linker"));
	thirdPage->Connect(thirdPage->GetId(), wxEVT_CHILD_FOCUS,
					   wxChildFocusEventHandler(IdeOutlineConfigWindow::OnChildFocus),(wxObject*) NULL,this);
	disableRightClick(thirdPage);

	//////////////////////////////////////////////////////////////////
	//////////////              Fourth  Page               ////////////
	//////////////////////////////////////////////////////////////////
	wxPanel * fourthPage = createFourthPage(m_notebook);
	m_notebook->AddPage(fourthPage, wxT("Include Paths"));
	fourthPage->Connect(fourthPage->GetId(), wxEVT_CHILD_FOCUS,
						wxChildFocusEventHandler(IdeOutlineConfigWindow::OnChildFocus),(wxObject*) NULL,this);
	disableRightClick(fourthPage);

	//////////////////////////////////////////////////////////////////
	//////////////////        Finish It        //////////////////////
	//////////////////////////////////////////////////////////////////
	SetSizerAndFit(mainSizer);
	SetMinSize(wxDefaultSize);
	m_notebook->Layout();

	SetToolTipEnable(tooltipEnable, tooltipDelay);  
}




void IdeOutlineConfigWindow::OnChildFocus(wxChildFocusEvent& event)
{
	UnisonAuiChildFocusEvent(this);
	event.Skip(false);
}

wxWindowID IdeOutlineConfigWindow::GetChildId(wxWindowID whichOne)
{
	wxWindowID childId = 0; // return value should be less than 0 (according to wxw docs)
	switch (whichOne)
	{
		case CHILD_BUILD_PATH:
		{
			if(m_buildPath)
				childId = m_buildPath->GetId();
			break;
		}
		case CHILD_LIB_NAME:
		{
			if(m_linkedFilename)
				childId = m_linkedFilename->GetId();
			break;
		}
		case CHILD_SOURCE_PATH:
		{
			if(m_sourceFilename)
				childId = m_sourceFilename->GetId();
			break;
		}
		case CHILD_COMPILER_FLAGS:
		{
			if(m_compilerFlagsList)
				childId = m_compilerFlagsList->GetId();
			break;
		}
		case CHILD_LINKER_FLAGS:
		{
			if(m_linkerFlagsList)
				childId = m_linkerFlagsList->GetId();
			break;
		}
		case CHILD_LIB_PATHS:
		{
			if(m_linkerPathList)
				childId = m_linkerPathList->GetId();
			break;
		}
		case CHILD_INCLUDE_PATHS:
		{
			if(m_includesList)
				childId = m_includesList->GetId();
			break;
		}
	}

	return childId;
}
void IdeOutlineConfigWindow::setToolTipEnable(wxWindow* parent, bool tooltipEnable, signed int tooltipDelay)
{
	if ( parent )
	{
		const wxWindowList children = parent->GetChildren();
		int num_children = children.GetCount();
		for ( int ii = 0; ii < num_children; ii++ )
		{
			setToolTipEnable(children[ii], tooltipEnable, tooltipDelay);
		}

		wxToolTip * tip = parent->GetToolTip();
		if ( tip )
		{
			tip->Enable(tooltipEnable);
			tip->SetDelay(tooltipDelay);
		}
	}
}
void IdeOutlineConfigWindow::SetToolTipEnable(bool tooltipEnable, signed int tooltipDelay)
{
	setToolTipEnable(this, tooltipEnable, tooltipDelay);
}

void IdeOutlineConfigWindow::initWidgets()
{
	// all of the widgets go here
	m_notebook = NULL;

	// first page widgets
	m_sourceFilename = NULL;
	m_sourceFilesBrowser = NULL;
	m_linkedFilename = NULL;
	m_linkedPathBrowser = NULL;
	m_buildPath = NULL;
	m_buildPathButton = NULL;

	// third page widgets
	m_compilerFlagsList = NULL;
	m_linkerFlagsList = NULL;
	m_linkerPathList = NULL;
	m_compilerFlagsUp = NULL;
	m_compilerFlagsDown = NULL;
	m_compilerFlagsDelete = NULL;
	m_linkerFlagsUp = NULL;
	m_linkerFlagsDown = NULL;
	m_linkerFlagsDelete = NULL;
	m_linkerSearchUp = NULL;
	m_linkerSearchDown = NULL;
	m_linkerSearchAdd = NULL;
	m_linkerSearchRemove = NULL;          


	// fourth page widgets
	m_includesList = NULL;
	m_includeDirsAdd = NULL;
	m_includeDirsRemove = NULL;          
	m_includeDirsUp = NULL;
	m_includeDirsDown = NULL; 
}

//////////////////////////////////////////////////////////////////
//////////////    R E M O V E   R I G H T  C L I C K    //////////
//////////////////////////////////////////////////////////////////

void IdeOutlineConfigWindow::IgnoreRightClick(wxMouseEvent& event)
{
	if ( event.ButtonDown(wxMOUSE_BTN_RIGHT) )
	{
		event.Skip(false);
		event.StopPropagation();
	}
}

// temporarily turning off the default context menu since this behavior is not yet defined.
void IdeOutlineConfigWindow::disableRightClick(wxWindow * control)
{
	if ( control )
	{
		control->Connect(control->GetId(), wxEVT_RIGHT_DOWN, wxMouseEventHandler( IdeOutlineConfigWindow::IgnoreRightClick), NULL, this);
	}
}

wxPanel * IdeOutlineConfigWindow::createFirstPage(wxNotebook *notebook)
{
	wxPanel *page = new(std::nothrow) wxPanel(notebook, wxID_ANY);
	wxBoxSizer *pageSizer = new(std::nothrow) wxBoxSizer(wxVERTICAL);
	pageSizer->AddSpacer(5);// 2009-08-04 MEM 126336 

	/// start with the source path
	wxBoxSizer *tmpHSizer = new(std::nothrow) wxBoxSizer(wxHORIZONTAL);

	m_dotText = new(std::nothrow) wxTextCtrl(page, wxID_ANY, OUTLINE_DOT_MESSAGE, wxDefaultPosition, wxDefaultSize,
							   wxBORDER_NONE|wxTE_READONLY|wxTE_MULTILINE|wxTE_WORDWRAP);
	disableRightClick(m_dotText);
	m_dotText->SetWindowStyleFlag(wxBORDER_NONE|wxTE_READONLY|wxTE_MULTILINE);
	m_dotText->SetBackgroundColour(page->GetBackgroundColour());
	pageSizer->Add(m_dotText,  wxSizerFlags(0).Expand().Align(wxALIGN_LEFT|wxALIGN_RIGHT).Border(wxLEFT|wxRIGHT, CONFIG_PANEL_BORDER));
	pageSizer->AddSpacer(5);

	// now get on with the rest of the page
	wxStaticText * label = new(std::nothrow) wxStaticText(page, wxID_ANY,wxT("Immediate Source File Path:"));
	pageSizer->Add(label,  wxSizerFlags(0).Align(wxALIGN_LEFT).Border(wxLEFT, CONFIG_PANEL_BORDER));

	tmpHSizer = new(std::nothrow) wxBoxSizer(wxHORIZONTAL);
	m_sourceFilename = new(std::nothrow) FocusTextCtrl(page, wxID_ANY);
	m_sourceFilename->SetWindowStyle(wxTE_PROCESS_ENTER);
	disableRightClick(m_sourceFilename);

	m_sourceFilename->Connect(m_sourceFilename->GetId(), wxEVT_COMMAND_TEXT_ENTER, 
							  wxCommandEventHandler (IdeOutlineConfigWindow::OnEnterKeyText), NULL, this );

	m_sourceFilename->Connect(m_sourceFilename->GetId(), wxEVT_KILL_FOCUS, 
							  wxFocusEventHandler (IdeOutlineConfigWindow::OnFocusKillText), NULL, this );

	m_sourceFilename->Connect(m_sourceFilename->GetId(), wxEVT_RIGHT_DOWN, wxMouseEventHandler( IdeOutlineConfigWindow::OnContextMenu), NULL, this);

	tmpHSizer->Add(m_sourceFilename, wxSizerFlags(1).Align(wxALIGN_LEFT).Expand().Border(wxLEFT, CONFIG_PANEL_BORDER));
	tmpHSizer->AddSpacer(4);
	m_sourceFilesBrowser = new(std::nothrow) wxButton(page, wxID_ANY, wxT("Browse..."));
	m_sourceFilesBrowser->Connect(m_sourceFilesBrowser->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
								 wxCommandEventHandler (IdeOutlineConfigWindow::OnSelectDirectory), NULL, this );
	disableRightClick(m_sourceFilesBrowser);

	tmpHSizer->Add(m_sourceFilesBrowser, wxSizerFlags(0));
	pageSizer->Add(tmpHSizer, wxSizerFlags(0).Expand().Border(wxRIGHT, CONFIG_PANEL_BORDER));

	label = new(std::nothrow) wxStaticText(page, wxID_ANY,wxT("Immediate Library Path:"));
	pageSizer->Add(label,  wxSizerFlags(0).Align(wxALIGN_LEFT).Border(wxLEFT, CONFIG_PANEL_BORDER));


	tmpHSizer = new(std::nothrow) wxBoxSizer(wxHORIZONTAL);
	m_linkedFilename = new(std::nothrow) FocusTextCtrl(page, wxID_ANY);
	m_linkedFilename->SetWindowStyle(wxTE_PROCESS_ENTER);
	disableRightClick(m_linkedFilename);

	m_linkedFilename->Connect(m_linkedFilename->GetId(), wxEVT_COMMAND_TEXT_ENTER, 
							  wxCommandEventHandler (IdeOutlineConfigWindow::OnEnterKeyText), NULL, this );

	m_linkedFilename->Connect(m_linkedFilename->GetId(), wxEVT_KILL_FOCUS, 
							  wxFocusEventHandler (IdeOutlineConfigWindow::OnFocusKillText), NULL, this );

	m_linkedFilename->Connect(m_linkedFilename->GetId(), wxEVT_RIGHT_DOWN, wxMouseEventHandler( IdeOutlineConfigWindow::OnContextMenu), NULL, this);

	tmpHSizer->Add(m_linkedFilename, wxSizerFlags(1).Align(wxALIGN_LEFT).Expand().Border(wxLEFT, CONFIG_PANEL_BORDER));
	tmpHSizer->AddSpacer(4);
	m_linkedPathBrowser = new(std::nothrow) wxButton(page, wxID_ANY, wxT("Browse..."));
	m_linkedPathBrowser->Connect(m_linkedPathBrowser->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
								 wxCommandEventHandler (IdeOutlineConfigWindow::OnSelectDirectory), NULL, this );
	disableRightClick(m_linkedPathBrowser);

	tmpHSizer->Add(m_linkedPathBrowser, wxSizerFlags(0));
	pageSizer->Add(tmpHSizer, wxSizerFlags(0).Expand().Border(wxRIGHT, CONFIG_PANEL_BORDER));

	pageSizer->AddSpacer(10);
	label = new(std::nothrow) wxStaticText(page, wxID_ANY,wxT("Build Path:"));
	pageSizer->Add(label,  wxSizerFlags(0).Align(wxALIGN_LEFT).Border(wxLEFT, CONFIG_PANEL_BORDER));

	tmpHSizer = new(std::nothrow) wxBoxSizer(wxHORIZONTAL);
	m_buildPath = new(std::nothrow) FocusTextCtrl(page, wxID_ANY);
	disableRightClick(m_buildPath);
	m_buildPath->Connect(m_buildPath->GetId(), wxEVT_COMMAND_TEXT_ENTER, 
						 wxCommandEventHandler (IdeOutlineConfigWindow::OnEnterKeyText), NULL, this );

	m_buildPath->Connect(m_buildPath->GetId(), wxEVT_KILL_FOCUS, 
						 wxFocusEventHandler (IdeOutlineConfigWindow::OnFocusKillText), NULL, this );
	m_buildPath->Connect(m_buildPath->GetId(), wxEVT_RIGHT_DOWN, wxMouseEventHandler( IdeOutlineConfigWindow::OnContextMenu), NULL, this);

	m_buildPath->SetWindowStyle(wxTE_PROCESS_ENTER);
	tmpHSizer->Add(m_buildPath, wxSizerFlags(1).Align(wxALIGN_LEFT).Expand().Border(wxLEFT, CONFIG_PANEL_BORDER));
	tmpHSizer->AddSpacer(4);
	m_buildPathButton = new(std::nothrow) wxButton(page, wxID_ANY, wxT("Browse..."));
	m_buildPathButton->Connect(m_buildPathButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
							   wxCommandEventHandler (IdeOutlineConfigWindow::OnSelectDirectory), NULL, this );
	disableRightClick(m_buildPathButton);
	tmpHSizer->Add(m_buildPathButton, wxSizerFlags(0));
	pageSizer->Add(tmpHSizer, wxSizerFlags(0).Expand().Border(wxRIGHT, CONFIG_PANEL_BORDER));
	page->SetSizerAndFit(pageSizer);
	page->SetMinSize(wxDefaultSize);// recover from fit call
	return page;
}

int IdeOutlineConfigWindow::dirButtonToText(int buttonId)
{
	if ( buttonId == m_buildPathButton->GetId() )
	{
		return m_buildPath->GetId();
	} else if ( buttonId == m_linkedPathBrowser->GetId() )
	{
		return m_linkedFilename->GetId();
	} else if ( buttonId == m_sourceFilesBrowser->GetId() )
	{
		return m_sourceFilename->GetId();
	}
	return -1;
}
void IdeOutlineConfigWindow::OnEnterKeyText(wxCommandEvent& event)
{
	wxWindow *eventobject = (wxWindow*)event.GetEventObject();
	if ( eventobject && eventobject->IsKindOf(CLASSINFO(wxTextCtrl)) )
	{
		wxTextCtrl * textControl = (wxTextCtrl*)eventobject;
		wxString path = textControl->GetValue();
		// the entry is being typed in. Do not convert the string
		SetDirectory(textControl->GetId(), path);
	}
}

void IdeOutlineConfigWindow::OnContextMenu(wxMouseEvent& event)
{
	wxWindow *eventobject = (wxWindow*)event.GetEventObject();
	if ( eventobject && event.ButtonDown(wxMOUSE_BTN_RIGHT) )
	{
		showTextContextMenu(eventobject);    
	}
}

/// determines the availability of the specific menu items for the first page's text widget
void IdeOutlineConfigWindow::showTextContextMenu(wxWindow *win)
{
	bool canAccessSharedMemory = UnisonCanAccessSharedMemory();
	if ( !canAccessSharedMemory || win == NULL )
	{
		return;
	}

	_contextControl = NULL;

	if ( win->GetId() == m_linkedFilename->GetId() || win->GetId() == m_buildPath->GetId() || win->GetId() == m_sourceFilename->GetId() )
	{
		// so that we will know which control in the OnCommand
		_contextControl = (FocusTextCtrl*)win;

		wxMenu menu;
		menu.SetTitle (_T("Path Options"));
		wxMenuItem* absoluteItem = menu.Append( IDE_UNSO_ABSOLUTE_PATH, _T("Make Absolute"));
		wxMenuItem* relativeItem = menu.Append( IDE_UNSO_RELATIVE_PATH, _T("Make Relative"));

		wxString itemText = _contextControl->GetValue();
		if ( itemText.IsEmpty() )
		{
			itemText = "./";
		}
		bool isAbsolute = ::wxIsAbsolutePath(itemText);

		absoluteItem->Enable(!isAbsolute);
		relativeItem->Enable(isAbsolute);

		// if the coordinates are not specificed, the current mouse cursor position is used
		PopupMenu(&menu);
	}
}

void IdeOutlineConfigWindow::OnFocusKillText(wxFocusEvent& event)
{
	wxWindow *eventobject = (wxWindow*)event.GetEventObject();
	if ( eventobject && eventobject->IsKindOf(CLASSINFO(wxTextCtrl)) )
	{
		wxTextCtrl * textControl = (wxTextCtrl*)eventobject;
		if ( textControl->IsModified() )
		{
			wxString path = textControl->GetValue();
			// either they typed in the string or the string was already entered. don't convert
			SetDirectory(textControl->GetId(), path);
			textControl->DiscardEdits(); // clear the modified flag
		}
	}
}
OutlineListCtrl* IdeOutlineConfigWindow::listIdToListControl(int listId)
{
	OutlineListCtrl *listCtrl = ( OutlineListCtrl*)FindWindowById (listId );
	return listCtrl;
}


OutlineListCtrl* IdeOutlineConfigWindow::buttonIdToListControl(int buttonId)
{
	if ( buttonId == m_compilerFlagsDown->GetId() || buttonId == m_compilerFlagsUp->GetId() || buttonId == m_compilerFlagsDelete->GetId() )
	{
		return m_compilerFlagsList;
	} else if ( buttonId == m_linkerFlagsDown->GetId() || buttonId == m_linkerFlagsUp->GetId() || buttonId == m_linkerFlagsDelete->GetId() )
	{
		return m_linkerFlagsList;
	} else if ( buttonId == m_linkerSearchUp->GetId() || buttonId == m_linkerSearchDown->GetId() || buttonId == m_linkerSearchRemove->GetId() )
	{
		return m_linkerPathList;
	} else if ( buttonId == m_includeDirsUp->GetId() || buttonId == m_includeDirsDown->GetId() || buttonId == m_includeDirsRemove->GetId() )
	{
		return m_includesList;
	}
	return NULL;
}

void IdeOutlineConfigWindow::OnMoveUpButton(wxCommandEvent& event)
{
	wxWindow *eventobject = (wxWindow*)event.GetEventObject();
	if ( eventobject && eventobject->IsKindOf(CLASSINFO(wxButton)) )
	{
		// since there is no way to do this via the user data... 
		OutlineListCtrl *alctrl = buttonIdToListControl(eventobject->GetId());
		if ( alctrl ) alctrl->MoveSelected(-1);
	}
}


void IdeOutlineConfigWindow::OnMoveDownButton(wxCommandEvent& event)
{
	wxWindow *eventobject = (wxWindow*)event.GetEventObject();
	if ( eventobject && eventobject->IsKindOf(CLASSINFO(wxButton)) )
	{
		// since there is no way to do this via the user data... 
		OutlineListCtrl *alctrl = buttonIdToListControl(eventobject->GetId());
		if ( alctrl ) alctrl->MoveSelected(1);
	}
}

void IdeOutlineConfigWindow::OnDeleteButton(wxCommandEvent& event)
{
	wxWindow *eventobject = (wxWindow*)event.GetEventObject();
	if ( eventobject && eventobject->IsKindOf(CLASSINFO(wxButton)) )
	{
		// since there is no way to do this via the user data... 
		OutlineListCtrl *alctrl = buttonIdToListControl(eventobject->GetId());
		if ( alctrl ) removeSelectedItems(alctrl->GetId());
	}
}


void IdeOutlineConfigWindow::OnFileButton(wxCommandEvent& event)
{
	wxWindow *eventobject = (wxWindow*)event.GetEventObject();
	if ( eventobject && eventobject->IsKindOf(CLASSINFO(wxButton)) )
	{
		if ( eventobject->GetId() == m_includeDirsRemove->GetId() )
		{
			// go figure out who is selected and remov them
			removeSelectedItems(m_includesList->GetId());
		} else if ( eventobject->GetId() == m_linkerSearchRemove->GetId() )
		{
			// go figure out who is selected and remov them
			removeSelectedItems(m_linkerPathList->GetId());
		} else if ( eventobject->GetId() == m_includeDirsAdd->GetId() || eventobject->GetId() == m_linkerSearchAdd->GetId() )
		{
			wxString startingDir = GetLastVisitedDirectory();
			int listId = GetLinkerPathListId();

			if ( eventobject->GetId() == m_includeDirsAdd->GetId() )
			{
				listId = GetIncludePathListId();
			}

			wxGenericDirDialog dfile(this, "Select a path", startingDir, wxDD_DEFAULT_STYLE);
			SharedMemory::reverse_lock reverseShmLock;
			if ( dfile.ShowModal() == wxID_OK )
			{
				wxArrayString dirArray;
				dirArray.Add(dfile.GetPath());
				if ( !dirArray[0].IsEmpty() )
				{
					addItems(listId,dirArray,true);
					OutlineListCtrl * listCtrl = listIdToListControl(listId);
					if ( listCtrl )
					{
						listCtrl->SetSelectAll(false);
					}
					SetLastVisitedDirectory(dirArray[0]);
				}
			}
		}
	}
}
void IdeOutlineConfigWindow::OnSelectDirectory(wxCommandEvent& event)
{
	wxWindow *eventobject = (wxWindow*)event.GetEventObject();
	if ( eventobject && eventobject->IsKindOf(CLASSINFO(wxButton)) )
	{
		wxLogNull MakeDirDlogShowUpFaster; // magic to stop spinning on missing links (doesn't work)
		int textId = dirButtonToText(eventobject->GetId());

		wxString startingDir = GetLastVisitedDirectory();
		wxGenericDirDialog ddir(this,"Select a path", startingDir, wxDD_DEFAULT_STYLE);

		SharedMemory::reverse_lock reverseShmLock;
		if ( ddir.ShowModal() == wxID_OK )
		{
			wxString path = ddir.GetPath();
			// coming from the picker, then convert to relative
			SetDirectory(textId, path, true);
			if ( !path.IsEmpty() ) SetLastVisitedDirectory(path);
		}
	}
}

void IdeOutlineConfigWindow::addItems( int whichListId, const wxArrayString& fileList, bool convertToRelative)
{
	IdeOutlineView * view =  (IdeOutlineView *)GetView();
	if ( view == NULL )
	{
		return;
	}

	view->AddItems(whichListId, fileList, convertToRelative);
}

namespace
{
	int IntBackwardsSort(int *n1, int* n2)
	{
		return *n2 - *n1;
	}
}

void IdeOutlineConfigWindow::removeSelectedItems(int listId)
{
	IdeOutlineConfigWindow * non_const_this = (IdeOutlineConfigWindow *)this;
	IdeOutlineView * view =  (IdeOutlineView *)non_const_this->GetView();
	if ( view == NULL )
	{
		return;
	}

	if ( m_includesList && listId == m_includesList->GetId() )
	{
		wxArrayInt itemList;
		int num_items = m_includesList->GetSelections(itemList);

		// reverse our selected index list because we don't want the indices to keep changeing
		itemList.Sort(IntBackwardsSort);
		for ( int ii = 0; ii < num_items; ii++ )
		{
			view->RemoveItem(listId, itemList[ii]);
		}
		view->RebuildItemsList(listId);
		view->DoUpdateViews();
		m_includesList->SetSelectAll(false);
	} else if ( m_linkerPathList && listId == m_linkerPathList->GetId() )
	{
		wxArrayInt itemList;
		int num_items = m_linkerPathList->GetSelections(itemList);

		// reverse our selected index list because we don't want the indices to keep changeing
		itemList.Sort(IntBackwardsSort);
		for ( int ii = 0; ii < num_items; ii++ )
		{
			view->RemoveItem(listId, itemList[ii]);
		}
		view->RebuildItemsList(listId);
		view->DoUpdateViews();
		m_linkerPathList->SetSelectAll(false);
	} else if ( m_compilerFlagsList && listId == m_compilerFlagsList->GetId() )
	{
		wxArrayInt itemList;
		int num_items = m_compilerFlagsList->GetSelections(itemList);

		// reverse our selected index list because we don't want the indices to keep changeing
		itemList.Sort(IntBackwardsSort);
		for ( int ii = 0; ii < num_items; ii++ )
		{
			view->RemoveItem(listId, itemList[ii]);
		}
		view->RebuildItemsList(listId);
		view->DoUpdateViews();
		m_compilerFlagsList->SetSelectAll(false);
	} else if ( m_linkerFlagsList && listId == m_linkerFlagsList->GetId() )
	{
		wxArrayInt itemList;
		int num_items = m_linkerFlagsList->GetSelections(itemList);

		// reverse our selected index list because we don't want the indices to keep changeing
		itemList.Sort(IntBackwardsSort);
		for ( int ii = 0; ii < num_items; ii++ )
		{
			view->RemoveItem(listId, itemList[ii]);
		}
		view->RebuildItemsList(listId);
		view->DoUpdateViews();
		m_linkerFlagsList->SetSelectAll(false);
	}
}

void IdeOutlineConfigWindow::SetDirectory(int whichId, const wxString& path, bool convertToRelative)
{
	IdeOutlineView * view =  (IdeOutlineView *)GetView();
	if ( view )  // make it wake up and smell the context change?
	{
		ewDocument * docx = view->GetDocument();

		if ( docx && docx->IsKindOf(CLASSINFO(IdeOutlineDocument)) )
		{
			IdeOutlineDocument *doc = (IdeOutlineDocument*) docx;
			view->SetDirectory(whichId, path, convertToRelative);
		}
			
	}
}

wxPanel * IdeOutlineConfigWindow::createThirdPage(wxNotebook * notebook)
{
	wxPanel *page = new(std::nothrow) wxPanel(notebook, wxID_ANY);
	wxBoxSizer *pageSizer = new(std::nothrow) wxBoxSizer(wxVERTICAL);


	// ---------------------------------------------------------------------------------------------
	// add the compiler flags list 
	// ---------------------------------------------------------------------------------------------
	wxBoxSizer *tmpHSizer = new(std::nothrow) wxBoxSizer(wxHORIZONTAL);
	m_compilerFlagsList = new(std::nothrow) OutlineFlagsListCtrl ( page, wxID_ANY, wxDefaultPosition, wxDefaultSize, 
													wxLC_REPORT | wxLC_EDIT_LABELS| wxLC_VIRTUAL 
													| wxSUNKEN_BORDER | wxHSCROLL | wxVSCROLL,
													GetView());  
	m_compilerFlagsList->InsertColumn ( 0, "Compiler Flags" ); // stupido
	m_compilerFlagsList->SetColumnWidth(0, 400);
	tmpHSizer->Add(m_compilerFlagsList,  wxSizerFlags(1).Expand().HorzBorder());

	// compiler flags list up button
	wxFlexGridSizer * flexGridSizer = new(std::nothrow) wxFlexGridSizer(5,1, CONFIG_PANEL_BORDER, CONFIG_PANEL_BORDER);
	flexGridSizer->AddSpacer(CONFIG_PANEL_SPACER);
	m_compilerFlagsUp = new(std::nothrow) wxBitmapButton(page, wxID_ANY, wxArtProvider::GetBitmap(wxART_GO_UP), 
										   wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW);
	m_compilerFlagsUp->Connect(m_compilerFlagsUp->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
							   wxCommandEventHandler (IdeOutlineConfigWindow::OnMoveUpButton), NULL, this );
	disableRightClick(m_compilerFlagsUp);
	m_compilerFlagsUp->SetToolTip(wxT("Move selected compiler flags up in the list"));

	flexGridSizer->Add(m_compilerFlagsUp,wxSizerFlags(0));

	// compiler flags list down button
	m_compilerFlagsDown = new(std::nothrow) wxBitmapButton(page, wxID_ANY, wxArtProvider::GetBitmap(wxART_GO_DOWN), 
											 wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW);
	m_compilerFlagsDown->Connect(m_compilerFlagsDown->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
								 wxCommandEventHandler (IdeOutlineConfigWindow::OnMoveDownButton), NULL, this );
	disableRightClick(m_compilerFlagsDown);
	m_compilerFlagsDown->SetToolTip(wxT("Move selected compiler flags down in the list"));

	flexGridSizer->Add(m_compilerFlagsDown,wxSizerFlags(0));

	m_compilerFlagsDelete = new(std::nothrow) wxBitmapButton(page, wxID_ANY, wxArtProvider::GetBitmap("gtk-delete"),
											   wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW);
	m_compilerFlagsDelete->Connect(m_compilerFlagsDelete->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
								   wxCommandEventHandler (IdeOutlineConfigWindow::OnDeleteButton), NULL, this );
	disableRightClick(m_compilerFlagsDelete);
	m_compilerFlagsDelete->SetToolTip(wxT("Remove selected compiler flags from the list"));
	flexGridSizer->Add(m_compilerFlagsDelete,wxSizerFlags(0));


	flexGridSizer->AddSpacer(CONFIG_PANEL_SPACER);
	flexGridSizer->AddGrowableRow(0, 1);
	flexGridSizer->AddGrowableRow(4, 1);
	tmpHSizer->Add(flexGridSizer, wxSizerFlags(0).Expand());
	pageSizer->Add(tmpHSizer, wxSizerFlags(1).Expand().Border());

	// ---------------------------------------------------------------------------------------------
	// add the linker flags list 
	// ---------------------------------------------------------------------------------------------  
	tmpHSizer = new(std::nothrow) wxBoxSizer(wxHORIZONTAL);
	m_linkerFlagsList = new(std::nothrow) OutlineFlagsListCtrl (page, wxID_ANY, wxDefaultPosition, wxDefaultSize, 
												 wxLC_REPORT | wxLC_EDIT_LABELS| wxLC_VIRTUAL 
												 | wxSUNKEN_BORDER | wxHSCROLL | wxVSCROLL,
												 GetView());  
	m_linkerFlagsList->InsertColumn ( 0, "Linker Flags" ); // stupido
	m_linkerFlagsList->SetColumnWidth(0, 400);

	tmpHSizer->Add(m_linkerFlagsList,  wxSizerFlags(1).Expand().HorzBorder());

	// linker flags list up button
	flexGridSizer = new(std::nothrow) wxFlexGridSizer(5,1, CONFIG_PANEL_BORDER, CONFIG_PANEL_BORDER);
	flexGridSizer->AddSpacer(CONFIG_PANEL_SPACER);

	m_linkerFlagsUp = new(std::nothrow) wxBitmapButton(page, wxID_ANY, wxArtProvider::GetBitmap(wxART_GO_UP), 
										 wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW);
	m_linkerFlagsUp->Connect(m_linkerFlagsUp->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
							 wxCommandEventHandler (IdeOutlineConfigWindow::OnMoveUpButton), NULL, this );
	disableRightClick(m_linkerFlagsUp);
	m_linkerFlagsUp->SetToolTip(wxT("Move selected linker flags up in the list"));

	flexGridSizer->Add(m_linkerFlagsUp,wxSizerFlags(0));

	// linker flags list down button
	m_linkerFlagsDown = new(std::nothrow) wxBitmapButton(page, wxID_ANY, wxArtProvider::GetBitmap(wxART_GO_DOWN), 
										   wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW);
	m_linkerFlagsDown->Connect(m_linkerFlagsDown->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
							   wxCommandEventHandler (IdeOutlineConfigWindow::OnMoveDownButton), NULL, this );
	disableRightClick(m_linkerFlagsDown);

	m_linkerFlagsDown->SetToolTip(wxT("Move selected linker flags down in the list"));

	flexGridSizer->Add(m_linkerFlagsDown,wxSizerFlags(0));

	// linker delete item button
	m_linkerFlagsDelete = new(std::nothrow) wxBitmapButton(page, wxID_ANY, wxArtProvider::GetBitmap("gtk-delete"),
											 wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW);
	m_linkerFlagsDelete->Connect(m_linkerFlagsDelete->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
								 wxCommandEventHandler (IdeOutlineConfigWindow::OnDeleteButton), NULL, this );
	disableRightClick(m_linkerFlagsDelete);
	m_linkerFlagsDelete->SetToolTip(wxT("Remove selected linker flags from the list"));

	flexGridSizer->Add(m_linkerFlagsDelete,wxSizerFlags(0));

	flexGridSizer->AddSpacer(CONFIG_PANEL_SPACER);
	flexGridSizer->AddGrowableRow(0, 1);
	flexGridSizer->AddGrowableRow(4, 1);
	tmpHSizer->Add(flexGridSizer, wxSizerFlags(0).Expand());
	pageSizer->Add(tmpHSizer, wxSizerFlags(1).Expand().Border());

	// ---------------------------------------------------------------------------------------------
	// add the library search list 
	// ---------------------------------------------------------------------------------------------
	pageSizer->AddSpacer(5);

	tmpHSizer = new(std::nothrow) wxBoxSizer(wxHORIZONTAL);
	m_linkerPathList = new(std::nothrow) OutlineDirListCtrl ( page, wxID_ANY, wxDefaultPosition, wxDefaultSize, 
											   wxLC_REPORT | wxLC_EDIT_LABELS| wxLC_VIRTUAL 
											   | wxSUNKEN_BORDER | wxHSCROLL | wxVSCROLL,
											   GetView());  
	m_linkerPathList->InsertColumn ( 0, "Linker Paths" ); // stupido
	m_linkerPathList->SetColumnWidth(0, 400);

	tmpHSizer->Add(m_linkerPathList,  wxSizerFlags(1).Align(wxALIGN_LEFT).Expand().HorzBorder());

	flexGridSizer = new(std::nothrow) wxFlexGridSizer(4,1, CONFIG_PANEL_BORDER, CONFIG_PANEL_BORDER);
	flexGridSizer->AddSpacer(CONFIG_PANEL_SPACER);
	// library search list up button
	m_linkerSearchUp = new(std::nothrow) wxBitmapButton(page, wxID_ANY, wxArtProvider::GetBitmap(wxART_GO_UP), 
										  wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW);
	m_linkerSearchUp->Connect(m_linkerSearchUp->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
							  wxCommandEventHandler (IdeOutlineConfigWindow::OnMoveUpButton), NULL, this );
	disableRightClick(m_linkerSearchUp);
	m_linkerSearchUp->SetToolTip(wxT("Move selected linker paths up in the list"));

	flexGridSizer->Add(m_linkerSearchUp,wxSizerFlags(0));
	// library search list down button
	m_linkerSearchDown = new(std::nothrow) wxBitmapButton(page, wxID_ANY, wxArtProvider::GetBitmap(wxART_GO_DOWN), 
											wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW);
	m_linkerSearchDown->Connect(m_linkerSearchDown->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
								wxCommandEventHandler (IdeOutlineConfigWindow::OnMoveDownButton), NULL, this );
	disableRightClick(m_linkerSearchDown);
	m_linkerSearchDown->SetToolTip(wxT("Move selected linker paths down in the list"));

	flexGridSizer->Add(m_linkerSearchDown,wxSizerFlags(0));
	flexGridSizer->AddSpacer(CONFIG_PANEL_SPACER);
	flexGridSizer->AddGrowableRow(0, 1);
	flexGridSizer->AddGrowableRow(3, 1);
	tmpHSizer->Add(flexGridSizer, wxSizerFlags(0).Expand());
	pageSizer->Add(tmpHSizer, wxSizerFlags(1).Expand().Border());

	// ---------------------------------------------------------------------------------------------
	// add the library search Add Remove buttons 
	// ---------------------------------------------------------------------------------------------

	wxGridSizer* gridSizer = new(std::nothrow) wxGridSizer(1, 2, CONFIG_PANEL_BORDER, CONFIG_PANEL_BORDER);
	m_linkerSearchAdd = new(std::nothrow) wxButton(page, wxID_ANY, wxT("Add Path..."));
	m_linkerSearchAdd->Connect(m_linkerSearchAdd->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
							   wxCommandEventHandler (IdeOutlineConfigWindow::OnFileButton), NULL, this );
	disableRightClick(m_linkerSearchAdd);

	gridSizer->Add(m_linkerSearchAdd, wxSizerFlags(0));

	m_linkerSearchRemove = new(std::nothrow) wxButton(page, wxID_ANY, wxT("Remove Path"));
	m_linkerSearchRemove->Connect(m_linkerSearchRemove->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
								  wxCommandEventHandler (IdeOutlineConfigWindow::OnFileButton), NULL, this );
	disableRightClick(m_linkerSearchRemove);
	m_linkerSearchRemove->SetToolTip(wxT("Remove selected linker paths from the list"));

	gridSizer->Add(m_linkerSearchRemove, wxSizerFlags(0));
	pageSizer->Add(gridSizer, wxSizerFlags(0).Align(wxALIGN_CENTER_HORIZONTAL).Border());
	// ---------------------------------------------------------------------------------------------

	page->SetSizerAndFit(pageSizer);
	page->SetMinSize(wxDefaultSize);// recover from fit call

	return page;
}

wxPanel * IdeOutlineConfigWindow::createFourthPage(wxNotebook * notebook)
{
	wxPanel *page = new(std::nothrow) wxPanel(notebook, wxID_ANY);
	wxBoxSizer *pageSizer = new(std::nothrow) wxBoxSizer(wxVERTICAL);
	pageSizer->AddSpacer(10);
	pageSizer->AddSpacer(10);

	// ---------------------------------------------------------------------------------------------
	// add the include path list 
	// ---------------------------------------------------------------------------------------------

	m_includesList = new(std::nothrow) OutlineDirListCtrl( page, wxID_ANY, wxDefaultPosition, wxDefaultSize, 
											wxLC_REPORT | wxLC_EDIT_LABELS| wxLC_VIRTUAL 
											| wxSUNKEN_BORDER | wxHSCROLL | wxVSCROLL,
											GetView());  
	m_includesList->InsertColumn( 0, "Include Paths" );	// stupido
	m_includesList->SetColumnWidth(0, 400);
	m_includesList->Show();

	wxBoxSizer* tmpHSizer = new(std::nothrow) wxBoxSizer(wxHORIZONTAL);
	tmpHSizer->Add(m_includesList, wxSizerFlags(1).Align(wxALIGN_LEFT).Expand().HorzBorder());

	wxFlexGridSizer *flexGridSizer = new(std::nothrow) wxFlexGridSizer(4,1, CONFIG_PANEL_BORDER, CONFIG_PANEL_BORDER);
	flexGridSizer->AddSpacer(CONFIG_PANEL_SPACER);

	// add the up button
	m_includeDirsUp = new(std::nothrow) wxBitmapButton(page, wxID_ANY, wxArtProvider::GetBitmap(wxART_GO_UP),
										 wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW);
	m_includeDirsUp->Connect(m_includeDirsUp->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
							 wxCommandEventHandler (IdeOutlineConfigWindow::OnMoveUpButton), NULL, this );
	disableRightClick(m_includeDirsUp);
	m_includeDirsUp->SetToolTip(wxT("Move selected include paths up in the list"));

	flexGridSizer->Add(m_includeDirsUp, wxSizerFlags(0));

	// add the down button
	m_includeDirsDown = new(std::nothrow) wxBitmapButton(page, wxID_ANY, wxArtProvider::GetBitmap(wxART_GO_DOWN),wxDefaultPosition, 
										   wxDefaultSize, wxBU_AUTODRAW);
	m_includeDirsDown->Connect(m_includeDirsDown->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
							   wxCommandEventHandler (IdeOutlineConfigWindow::OnMoveDownButton), NULL, this );
	disableRightClick(m_includeDirsDown);
	m_includeDirsDown->SetToolTip(wxT("Move selected include paths down in the list"));

	flexGridSizer->Add(m_includeDirsDown, wxSizerFlags(0));
	flexGridSizer->AddSpacer(CONFIG_PANEL_SPACER);
	flexGridSizer->AddGrowableRow(0, 1);
	flexGridSizer->AddGrowableRow(3, 1);

	tmpHSizer->Add(flexGridSizer,  wxSizerFlags(0).Expand());
	pageSizer->Add(tmpHSizer,  wxSizerFlags(1).Align(wxALIGN_LEFT).Expand().Border());

	// ---------------------------------------------------------------------------------------------
	// add the include paths Add Remove buttons 
	// ---------------------------------------------------------------------------------------------

	wxGridSizer* gridSizer = new(std::nothrow) wxGridSizer(1, 2, CONFIG_PANEL_BORDER, CONFIG_PANEL_BORDER);
	m_includeDirsAdd = new(std::nothrow) wxButton(page, wxID_ANY, wxT("Add Path..."));
	m_includeDirsAdd->Connect(m_includeDirsAdd->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
							  wxCommandEventHandler (IdeOutlineConfigWindow::OnFileButton), NULL, this );
	disableRightClick(m_includeDirsAdd);

	gridSizer->Add(m_includeDirsAdd, wxSizerFlags(0));

	m_includeDirsRemove = new(std::nothrow) wxButton(page, wxID_ANY, wxT("Remove Path"));
	m_includeDirsRemove->Connect(m_includeDirsRemove->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
								 wxCommandEventHandler (IdeOutlineConfigWindow::OnFileButton), NULL, this );
	disableRightClick(m_includeDirsRemove);
	m_includeDirsRemove->SetToolTip(wxT("Remove selected include paths from the list"));

	gridSizer->Add(m_includeDirsRemove, wxSizerFlags(0));
	pageSizer->Add(gridSizer, wxSizerFlags(0).Align(wxALIGN_CENTER_HORIZONTAL).Border());

	page->SetSizerAndFit(pageSizer);
	page->SetMinSize(wxDefaultSize);

	return page;
}

IdeOutlineConfigWindow::~IdeOutlineConfigWindow()
{
	IdeOutlineView *viewx = (IdeOutlineView *)GetView();
	if(viewx)
	{
		viewx->ConfigClosed();
	}

	if ( m_imageList )
	{
		delete m_imageList;
		m_imageList = NULL;
	}
}

wxString IdeOutlineConfigWindow::GetLastVisitedDirectory()
{
	ewView *viewx = GetView();
	if ( viewx )  // make it wake up and smell the context change?
	{
	}
	return wxEmptyString;
}
void IdeOutlineConfigWindow::SetLastVisitedDirectory(const wxString& newDir)
{
	ewView *viewx = GetView();
	if ( viewx )  // make it wake up and smell the context change?
	{
	}
}

void IdeOutlineConfigWindow::OnFocusWindow( wxFocusEvent &event ) 
{ 
	// tell the docmanager that this is the focused view
	ewView *viewx = GetView();
	if ( viewx )
	{
		ewDocManager *edm = viewx->GetDocumentManager();
		if ( edm )
		{
			edm->ActivateView( viewx, true ); 
		}
	}
	event.Skip(); // text editor did this, we should too?
}



void IdeOutlineConfigWindow::OnClose(wxCloseEvent& event)
{
	IdeOutlineView *viewx = (IdeOutlineView *)GetView();
	if(viewx)
	{
		viewx->ConfigClosed();
	}

	wxMessageBox("OnClose");
	wxAuiNotebook* ctrl = (wxAuiNotebook*)GetParent();
	if ( ctrl )
	{
		int page = ctrl->GetPageIndex(this);
		if ( page >= 0 )
		{
			ctrl->DeletePage(page);
		}
	}
}

//////////////////////// setters for the first page text control
void IdeOutlineConfigWindow::SetLinkedFilename(const wxString& filename)
{
	if ( m_linkedFilename )
	{
		// make sure we don't set the dirty flag
		m_linkedFilename->ChangeValue(filename);
	}
}
void IdeOutlineConfigWindow::SetBuildPath(const wxString& dirname)
{
	if ( m_buildPath )
	{
		// make sure we don't set the dirty flag
		m_buildPath->ChangeValue(dirname);
	}
}
void IdeOutlineConfigWindow::SetSourceFilePath(const wxString& dirname)
{
	if ( m_sourceFilename )
	{
		// make sure we don't set the dirty flag
		m_sourceFilename->ChangeValue(dirname);
	}
}
void IdeOutlineConfigWindow::SetDotMessage(const char * aloPath)
{
	wxString pathStr = aloPath;
	wxString fullText = OUTLINE_DOT_MESSAGE + pathStr;

	m_dotText->ChangeValue(fullText);
}

////////////////// reread the target list /////////////////////
void IdeOutlineConfigWindow::ReloadItemsList(int listId)
{
	if ( m_linkerPathList && listId == m_linkerPathList->GetId() )
	{
		m_linkerPathList->Reload();
	} else if ( m_includesList && listId == m_includesList->GetId() )
	{
		m_includesList->Reload();
	} else if ( m_compilerFlagsList && listId == m_compilerFlagsList->GetId() )
	{
		m_compilerFlagsList->Reload();
	} else if ( m_linkerFlagsList && listId == m_linkerFlagsList->GetId() )
	{
		m_linkerFlagsList->Reload();
	}
}


/****************************************************************************************************************
*            												I M M    L I S T
****************************************************************************************************************/
IMPLEMENT_CLASS(OutlineListCtrl, UnisonListCtrl)

BEGIN_EVENT_TABLE ( OutlineListCtrl, UnisonListCtrl )
EVT_LIST_END_LABEL_EDIT( wxID_ANY,    OutlineListCtrl::OnEditLabel)
EVT_LIST_ITEM_ACTIVATED( wxID_ANY,    OutlineListCtrl::OnListDClick) 
EVT_LIST_KEY_DOWN(wxID_ANY,    OutlineListCtrl::OnKeyDown)
EVT_SIZE(                             OutlineListCtrl::OnSize)
EVT_SET_FOCUS(OutlineListCtrl::OnSetFocus)
END_EVENT_TABLE ()

/** 
		clears the arrays that hold the object names and
		icon indexes.
*/
void OutlineListCtrl::ClearList() 
{
	SetItemCount(0);
}

/// make us turn into edit mode
void OutlineListCtrl::OnListDClick(wxListEvent& event) 
{ 
	Edit(event.GetIndex());
}

void OutlineListCtrl::DoRefresh() ///< gets fresh composition data from the view
{
	OutlineDirListCtrl * non_const_this = (OutlineDirListCtrl*)this;
	IdeOutlineView * view =  (IdeOutlineView *)non_const_this->GetView();
	if ( view == NULL )
	{
		return;
	}

	view->RebuildItemsList(GetId());
	Reload();
}

void OutlineListCtrl::Reload()
{
	ClearList(); 
	OutlineDirListCtrl * non_const_this = (OutlineDirListCtrl*)this;
	IdeOutlineView * view =  (IdeOutlineView *)non_const_this->GetView();
	if ( view == NULL )
	{
		return;
	}

	int num_items = view->GetNumItems(GetId());
	SetItemCount(num_items);  // since we are wxLC_VIRTUAL, we need to update this manually.
}

// if negative, then we're moving up. else move down.
void OutlineListCtrl::MoveSelected(int to_offset)
{
	OutlineDirListCtrl * non_const_this = (OutlineDirListCtrl*)this;
	IdeOutlineView * view =  (IdeOutlineView *)non_const_this->GetView();
	if ( view == NULL )
	{
		return;
	}

	signed int item = -1;
	signed int from_row = wxNOT_FOUND;
	wxArrayInt selected;

	signed int num_rows = 0;
	for ( ;; )
	{
		item = GetNextItem(item, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
		if ( item == -1 || item == GetItemCount()-1 )
		{
			break;
		}

		num_rows++;

		if ( from_row == wxNOT_FOUND ) from_row = item;
	}
	if ( num_rows > 0 )
	{
		if ( view->MoveItems(GetId(), from_row, num_rows, from_row+to_offset, true) )
		{
			SelectRange(from_row+to_offset, num_rows);    
		}
	}
}


/** 
	This function may be overloaded in the derived class for a control 
	with wxLC_VIRTUAL style. It should return the attribute for the for 
	the specified item or NULL to use the default appearance parameters.
	wxListCtrl will not delete the pointer or keep a reference of it. 
		You can return the same wxListItemAttr pointer for every 
	OnGetItemAttr call.
		The base class version always returns NULL.

	@param  item is the row index in the list control
	@return  returns an wxListItemAttr or NULL.
*/
wxListItemAttr *OutlineListCtrl::OnGetItemAttr( long item ) const 
{
	if ( item < 0 )	return(NULL);
	wxString fileName = OnGetItemText(item, 0);

	if ( m_usesBlankAttr && fileName.Cmp(OUTLINE_LIST_DOUBLE_CLICK_PROMPT)== 0 )
	{
		return(wxListItemAttr *)&m_blank_row_attr;
	}
	return(NULL);
} 

/**
	 This function must be overloaded in the derived class for a 
	 control with wxLC_VIRTUAL style having an image list (if the 
	 control doesn't have an image list, it is not necessary to overload 
	 it). It should return the index of the items image in the controls 
	 image list or -1 for no image. In a control with wxLC_REPORT 
	 style, OnGetItemImage only gets called for the first column of
	 each line.
	 The base class version always returns -1.

	 @param  item is the row index in the list control.
	 @return  returns the icon index for the row in the imagelist. or -1
 */
int OutlineListCtrl::OnGetItemImage(long item) const
{
	return(-1);
}

/**
	 Overload this function in the derived class for a control with 
	 wxLC_VIRTUAL and wxLC_REPORT styles in order to specify the 
	 image index for the given line and column.
	 The base class version always calls OnGetItemImage for the 
	 first column, else it returns -1.
	 @param  item is the row index in the list control.
	 @return  returns the icon index for the row in the imagelist. or -1
*/
int OutlineListCtrl::OnGetItemColumnImage(long item, long ) const
{
	return(-1);
} 

void OutlineListCtrl::OnSize(wxSizeEvent& event)
{
	wxSize newSize = event.GetSize();

	int num_columns = GetColumnCount();
	if ( num_columns > 0 )
	{
		int reserved_size = 0;
		for ( int cc = 0; cc < num_columns - 1; cc++ )
		{
			reserved_size += GetColumnWidth(cc);
		}
		int new_width = newSize.GetWidth() - reserved_size;
		if ( new_width > 0 ) SetColumnWidth(num_columns-1, new_width);

	}

	event.Skip();
}

void OutlineListCtrl::OnKeyDown(wxListEvent& event)
{
	OutlineDirListCtrl * non_const_this = (OutlineDirListCtrl*)this;
	IdeOutlineView * view =  (IdeOutlineView *)non_const_this->GetView();
	if ( view == NULL || event.IsEditCancelled() )
	{
		return;
	}

	int keyCode = event.GetKeyCode();
	signed int index = event.GetIndex();

	wxListItem oldItem;
	oldItem.SetId(index);
	GetItem(oldItem);
	wxString oldString = oldItem.GetText();

	wxListCtrl * listctrl = (wxListCtrl*)wxWindow::FindWindowById(GetId(), NULL);
	if ( listctrl && listctrl->IsKindOf(CLASSINFO(UnisonListCtrl)) )
	{
		UnisonListCtrl * uniListCtrl = (UnisonListCtrl*)listctrl;
		if ( uniListCtrl && /*view &&*/ !event.GetText().IsEmpty() && oldString.Cmp(OUTLINE_LIST_DOUBLE_CLICK_PROMPT) != 0 
			 && event.GetKeyCode() == WXK_DELETE )
		{
			wxString msg = wxString::Format(wxT("Ok to remove selected items?"));
			int answer = wxMessageBox(msg, wxString::Format(wxT("Warning")), wxOK|wxCANCEL|wxICON_QUESTION,this);
			if ( answer == wxOK )
			{
				wxArrayInt itemList;
				int num_items = uniListCtrl->GetSelections(itemList);

				// reverse our selected index list because we don't want the indices to keep changeing
				itemList.Sort(IntBackwardsSort);
				for ( int ii = 0; ii < num_items; ii++ )
				{
					view->RemoveItem(GetId(), itemList[ii]);
				}
				view->RebuildItemsList(GetId());
				view->DoUpdateViews();
				uniListCtrl->SetSelectAll(false);
			}
		}
	}

	event.Skip();
}


// event handlers
void OutlineListCtrl::OnEditLabel(wxListEvent& event)
{
	OutlineDirListCtrl * non_const_this = (OutlineDirListCtrl*)this;
	IdeOutlineView * view =  (IdeOutlineView *)non_const_this->GetView();
	if ( view == NULL || event.IsEditCancelled() )
	{
		return;
	}

	signed int index = event.GetIndex();

	wxListItem oldItem;
	oldItem.SetId(index);
	GetItem(oldItem);
	wxString oldString = oldItem.GetText();

	if ( !event.GetText().IsEmpty() )
	{
		// if the oldstring is not the prompt, then this is a replace
		if ( oldString.Cmp(OUTLINE_LIST_DOUBLE_CLICK_PROMPT) != 0 )
		{
			view->ReplaceItem(GetId(), event.GetText(), index);
		} else
		{
			if ( event.GetText().Cmp(OUTLINE_LIST_DOUBLE_CLICK_PROMPT) == 0 )
			{
				event.Veto();
			}
			// else this is a simple append
			else
			{
				wxArrayString fileArray;
				fileArray.Add(event.GetText());
				if ( view->AddItems(GetId(), fileArray, false) )
				{
					Reload(); // to update the number of items in the virtual list
					EnsureVisible(GetItemCount()-1);
					SelectRange(GetItemCount()-1, 1); // select last
					RefreshItems(0, GetItemCount()-1);
				}
			}
		}
	}
	// if the event string is empty, then we're deleting the file
	else
	{
		// make sure there's a file at the location
		if ( oldString.Cmp(OUTLINE_LIST_DOUBLE_CLICK_PROMPT) != 0 )
		{
			if ( view->RemoveItem(GetId(), event.GetIndex(), true) )
			{
				SelectRange(GetItemCount(), 1);	// select last
				RefreshItems(0, GetItemCount());
			}
		} else event.Veto();
	}
}
/// List control tells the AUI manager that they've got focus. 
/// That way the pane will show as active
void OutlineListCtrl::OnSetFocus(wxFocusEvent& event)
{
	// call the virtual handler
	UnisonAuiChildFocusEvent(this);
	event.Skip(false);
}

int OutlineListCtrl::GetLinkerPathListId() {
	if(GetParent() != NULL)
	{
		IdeOutlineConfigWindow *pParent = (IdeOutlineConfigWindow *)GetParent();
		return pParent->GetChildId(IdeOutlineConfigWindow::CHILD_LIB_PATHS);
	}
	return wxNOT_FOUND;
}

int OutlineListCtrl::GetIncludePathListId() {
	if(GetParent() != NULL)
	{
		IdeOutlineConfigWindow *pParent = (IdeOutlineConfigWindow *)GetParent();
		return pParent->GetChildId(IdeOutlineConfigWindow::CHILD_INCLUDE_PATHS);
	}
	return wxNOT_FOUND;
}

void OutlineListCtrl::DoPopupMenu(wxWindow *win, const wxPoint& pos, wxArrayInt& itemList)
{
	if(GetParent() != NULL)
	{
		OutlineDirListCtrl * non_const_this = (OutlineDirListCtrl*)this;
		IdeOutlineView * view =  (IdeOutlineView *)non_const_this->GetView();

		if (  win && view &&
			( win->GetId() == GetIncludePathListId() || win->GetId() == GetLinkerPathListId() ) )
		{
			if ( !UnisonCanAccessSharedMemory() )
				return;
	
			wxMenu menu;
			menu.SetTitle (_T("Path Options"));
		
			wxMenuItem* absoluteItem = menu.Append( IDE_UNSO_ABSOLUTE_PATH, _T("Make Absolute"));
			wxMenuItem* relativeItem = menu.Append( IDE_UNSO_RELATIVE_PATH, _T("Make Relative"));
		
			bool enableAbsolute = false;
			bool enableRelative = false;
		
			int num_items = itemList.GetCount();
			for ( int ii = 0; ii < num_items && !(enableRelative && enableAbsolute); ii++ )
			{
				int item = itemList[ii];
				wxString itemText = view->GetItemText(win->GetId(), item, 1); 
				bool absoluteItem = ::wxIsAbsolutePath(itemText);
		
				// yes, these are switched on purpose. If there is at least one absolute path, then enable the 
				// relative menu.
				// If there is at lease one relative path, then enable the absolute menu
				if ( absoluteItem )
				{
					enableRelative = true;
				} else
				{
					enableAbsolute = true;
				}
			}
			absoluteItem->Enable(enableAbsolute);
			relativeItem->Enable(enableRelative);
			win->PopupMenu(&menu, pos.x, pos.y);
		}
	}
}
/****************************************************************************************************************
*            													A P P  L I B   D I R   L I S T
****************************************************************************************************************/
BEGIN_EVENT_TABLE ( OutlineDirListCtrl, OutlineListCtrl )
EVT_CONTEXT_MENU(                     OutlineDirListCtrl::OnContextMenu)
EVT_MENU_RANGE (IDE_UNSO_FIRST, IDE_UNSO_LAST, OutlineDirListCtrl::OnCommand )
END_EVENT_TABLE ()

IMPLEMENT_CLASS( OutlineDirListCtrl, OutlineListCtrl )

// ctor, dtors
OutlineDirListCtrl::OutlineDirListCtrl(wxWindow *parent,const wxWindowID id,const wxPoint& pos,const wxSize& size,
									 signed int style,ewView *view, bool usesBlankAttr ) 
: OutlineListCtrl (parent, id, pos, size, style,view, usesBlankAttr)
{
}

OutlineDirListCtrl::~OutlineDirListCtrl() 
{
	m_view = NULL;
}  


void OutlineDirListCtrl::OnContextMenu(wxContextMenuEvent& event)
{
	wxPoint point = event.GetPosition();
	// If from keyboard
	if ( point.x == -1 && point.y == -1 )
	{
		wxSize size = GetSize();
		point.x = size.x / 2;
		point.y = size.y / 2;
	} else
	{
		point = ScreenToClient(point);
	}
	showContextMenu(point);
}

void OutlineDirListCtrl::OnCommand ( wxCommandEvent& event) 
{
	OutlineDirListCtrl * non_const_this = (OutlineDirListCtrl*)this;
	bool canAccessSharedMemory = UnisonCanAccessSharedMemory();

	IdeOutlineView * view =  (IdeOutlineView *)non_const_this->GetView();
	if ( view == NULL || !canAccessSharedMemory ) return;

	if ( GetId() == GetLinkerPathListId() || GetId() == GetIncludePathListId() )
	{
		wxArrayInt itemList;
		GetSelections(itemList);

		switch ( event.GetId() )
		{
		case IDE_UNSO_RELATIVE_PATH:
		case IDE_UNSO_ABSOLUTE_PATH:
			{
				//view->ConvertPath(GetId(),itemList, event.GetId() == IDE_UNSO_RELATIVE_PATH);
			}
			break;
		}
	}
}

void OutlineDirListCtrl::showContextMenu(const wxPoint& pos)
{
	OutlineDirListCtrl * non_const_this = (OutlineDirListCtrl*)this;
	bool canAccessSharedMemory = UnisonCanAccessSharedMemory();

	IdeOutlineView * view =  (IdeOutlineView *)non_const_this->GetView();
	if ( view == NULL || !canAccessSharedMemory ) return;

	wxArrayInt itemList;
	GetSelections(itemList);

    DoPopupMenu(non_const_this, pos, itemList);
}

/**
	 This function must be overloaded in the derived class for a control 
	 with wxLC_VIRTUAL style. It should return the string containing the 
	 text of the given column for the specified item.
	 
	 @param  item is the row index in the list control.
	 @return  returns a string from the virtual datasource.
*/
wxString OutlineDirListCtrl::OnGetItemText( long item, long col) const 
{
	wxLogMessage( wxT("IdeTranscript::OnGetItemText (%ld,%ld)"), item, col  );
	OutlineFileListCtrl * non_const_this = (OutlineFileListCtrl*)this;
	IdeOutlineView * view =  (IdeOutlineView *)non_const_this->GetView();

	if ( item < 0 || view == NULL )
		return(wxEmptyString);

	return view->GetItemText(GetId(), item, col);
}


/****************************************************************************************************************
*            													A P P  L I B   D I R   L I S T
****************************************************************************************************************/
BEGIN_EVENT_TABLE ( OutlineFlagsListCtrl, OutlineListCtrl )
EVT_CONTEXT_MENU( OutlineFlagsListCtrl::OnContextMenu )
END_EVENT_TABLE ()


IMPLEMENT_CLASS( OutlineFlagsListCtrl, OutlineListCtrl )

// ctor, dtors
OutlineFlagsListCtrl::OutlineFlagsListCtrl(wxWindow *parent,const wxWindowID id,const wxPoint& pos,const wxSize& size,
										 signed int style,ewView *view ) : OutlineListCtrl (parent, id, pos, size, style,view)
{
}

void OutlineFlagsListCtrl::OnContextMenu(wxContextMenuEvent& event)
{
	wxPoint point = event.GetPosition();
	// If from keyboard
	if ( point.x == -1 && point.y == -1 )
	{
		wxSize size = GetSize();
		point.x = size.x / 2;
		point.y = size.y / 2;
	} else
	{
		point = ScreenToClient(point);
	}
	showContextMenu(point);
}

void OutlineFlagsListCtrl::showContextMenu(const wxPoint& WXUNUSED(pos))
{
	bool canAccessSharedMemory = UnisonCanAccessSharedMemory();

	/// TODO: OutlineFlagsListCtrl::showContextMenu no popups have been defined for this
}

/**
	 This function must be overloaded in the derived class for a control 
	 with wxLC_VIRTUAL style. It should return the string containing the 
	 text of the given column for the specified item.
	 
	 @param  item is the row index in the list control.
	 @return  returns a string from the virtual datasource.
*/
wxString OutlineFlagsListCtrl::OnGetItemText( long item, long col) const 
{
	OutlineFileListCtrl * non_const_this = (OutlineFileListCtrl*)this;
	IdeOutlineView * view =  (IdeOutlineView *)non_const_this->GetView();
	if ( item < 0 || view == NULL )	
		return(wxEmptyString);

	return view->GetItemText(GetId(), item, col);
}



