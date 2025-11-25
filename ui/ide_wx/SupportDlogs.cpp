
/*
** Copyright (C) LTX 2007
**               ALL RIGHTS RESERVED
** Author: Mylene Marquez
** Module: SupportDlogs.h
** Created: Sept 4, 2008
** 06/25/09 Denise Nguyen   Port SpecFinder from xmotif to wxWidget
*/



#ifndef SUPPORT_DLOGS_H
#include <SupportDlogs.h>
#endif

// wxWidgets
#include <wx/filedlg.h>
#include <wx/tglbtn.h>
#include <wx/splitter.h>
#include <wx/tokenzr.h>

#ifndef DEVICE_HXX
#endif
#ifndef EWOBJECTFINDER_H
#endif
#ifndef MULTILINETEXTDIALOG_H
#include <MultilineTextDialog.h>
#endif
#include <ev_motif_common.hxx>
#include <UTL_FocusFrequency.h>
#include <UTL_RFDSPRecorder.h>
#include <TIPattern.hxx>
#ifndef LTX_CONTROLS_HXX
#include <ltxControls.h>
#endif

#include <algorithm>
#include <sstream>
#include "cosmlib/file/FileUtil.h"
#include "tpra/tpra.h"

//126103 add dont save dont tell dialog
//125523 made common because the browsers use this too
ewDontAskDlog ::ewDontAskDlog(wxWindow* parent,
            			    wxWindowID id,
                            const wxString& title,
                            const wxString& preferenceTag,
            			    const wxPoint& pos,
            			    const wxSize& size,
            			    signed int style,
            			    const wxString& name)
  : guibuilderDialog (parent, id, title, pos, size, style, name), m_preference_tag(preferenceTag)
{
}

// destructor, doesnt have anything to delete
ewDontAskDlog::~ewDontAskDlog()
{
}

// map function to set initial values, etc
void ewDontAskDlog::MapDialog()
{
  wxCheckBox *l_check = ( wxCheckBox *)FindWindowById ( GetHandle("check"), this );

  IdeFrame *paren = (IdeFrame *)GetParent();

  // 151889 MEM 2014-03-26 in support of TPRA check that l_check isn't NULL
  if ( paren && l_check)
  {
      // read config, set check button value
      l_check->SetValue( paren->GetSettings()->GetBool ( m_preference_tag ));
  }
}

// 151889 MEM 2014-03-26 in support of TPRA
// application method to bring up the dialog box
// msg must be in the 'blah blah blah'  guibuilder syntax or it won't parse
int LtxCancelOKDialog ( wxWindow *parent,
                       const wxString& title, // string that goes in title bar
                       const wxString& msg,   // message in the center of the dialog
                       int defaultButtonId ) // wxID_CANCEL or wxID_OK
{
  // check the project state -- it should be good!
  int returncode = wxID_ANY;  // the results of the dialog box interaction

  // initialize the class

  /**
  *  NOTE: wxGuiBuilder doesn't work properly for right
  *  alignments. We need to fake it out. So, I put in an empty
  *  static string in front of the Cancel and OK buttons so that
  *  they would be some what to the left. This isn't perfect and
  *  if you FIX this, please test EVERY SINGLE PLACE THIS FUNCTION
  *  is used to make sure the dialogs each look good!!!!
  */
  wxString gbfString = 	"V{                                                                     "
                       "   %w.r<                                                                "
                       "    <spc>   '";
  gbfString += msg;
  gbfString +=   "'    <spc>                                                                    "
                 "    <hdiv>+                                                                   "
		   "    H{'                                    ' <spc>  [_OK_] [_CANCEL_]> }+ "
		   "}                                                                              ";

  wxGuiBuilder gbf(gbfString);

  signed int def_x = -1, def_y = -1, def_w = 350, def_h = 90; // dialog box config
  // create the custom dialog box
  ewDontAskDlog *bdialog = new ewDontAskDlog( parent, wxID_ANY, title, "",
                                            wxPoint(def_x,def_y), wxSize(def_w,def_h) ,
                                            wxDEFAULT_DIALOG_STYLE | wxSTAY_ON_TOP);//  |  wxRESIZE_BORDER );

  if( gbf.Build( bdialog, wxID_ANY)) // build the guibuilder collection
  {
    bdialog->SetSizer(gbf.GetSizer());
    if(def_x == -1 && def_y == -1) // center initally, then use config numbers
      bdialog->Centre();

    // give a little room on both sides
    wxSize bestEffective = bdialog->GetEffectiveMinSize();
    bestEffective.SetWidth(bestEffective.GetWidth()+LTX_DIALOG_DOUBLE_BORDER);
    bdialog->SetMaxSize(bestEffective);
    bdialog->SetMinSize ( bestEffective ); // use programmer minimum, not config size

    // set our default button
    wxButton *button =  ( wxButton *)wxWindow::FindWindowById(defaultButtonId, bdialog);
    if(button)
    {
      button->SetDefault();
    }
    // call the map method, preset states, assign event handlers
    bdialog->MapDialog();

    // show dialog and capture results 
    SharedMemory::reverse_lock reverseShmLock;
    returncode = bdialog->ShowModal();  

    // call the unmap method (none yet)
    bdialog->UnmapDialog();
    bdialog->Refresh(); // update the visual disappearance immediately

    if( returncode == wxID_CANCEL || returncode == wxID_ANY ) // cancel or escape
    {
      bdialog->Destroy();
      return(returncode); // do nothing
    }
    else if( returncode == wxID_OK ) // do the dialog function
    {
      bdialog->Destroy();
    }
  }
  return(returncode);
}


// application method to bring up the dialog box
// msg must be in the 'blah blah blah'  guibuilder syntax or it won't parse
int LtxDontAskDialog ( IdeFrame *parent,
                       const wxString& title, // string that goes in title bar
                       const wxString& msg,   // message in the center of the dialog
                       const wxString& prefTag,// tag for bool in the ide settings
                       int defaultButtonId ) // wxID_CANCEL or wxID_OK
{
  // check the project state -- it should be good!
  int returncode = wxID_ANY;  // the results of the dialog box interaction

  // initialize the class
  wxString gbfString = 	"V{                                                                     "
                       "   %w.r<                                                                "
                       "    <spc>   '";
  gbfString += msg;
  gbfString +=   "'    <spc>                                                                    "
                 "    <hdiv>+                                                                   "
		   "    H{ [ ] 'Don\\'t Ask Again'+<:check  <spc> [_CANCEL_]> [_OK_]> }+                 "
		   "}                                                                              ";

  wxGuiBuilder gbf(gbfString);

  // define controls which we need to perform actions on
  wxCheckBox *m_check = NULL;

  // tell the guibuilder about them
  gbf << wxGbCheckBox(wxT("check"), &m_check );

  signed int def_x = -1, def_y = -1, def_w = 350, def_h = 90; // dialog box config
  // create the custom dialog box
  ewDontAskDlog *bdialog = new ewDontAskDlog( parent, wxID_ANY, title, prefTag,
                                            wxPoint(def_x,def_y), wxSize(def_w,def_h) ,
                                            wxDEFAULT_DIALOG_STYLE | wxSTAY_ON_TOP);//  |  wxRESIZE_BORDER );

  if( gbf.Build( bdialog, wxID_ANY)) // build the guibuilder collection
  {
    bdialog->SetSizer(gbf.GetSizer());
    if(def_x == -1 && def_y == -1) // center initally, then use config numbers
      bdialog->Centre();

    // give a little room on both sides
    wxSize bestEffective = bdialog->GetEffectiveMinSize();
    bestEffective.SetWidth(bestEffective.GetWidth()+LTX_DIALOG_DOUBLE_BORDER);
    bdialog->SetMaxSize(bestEffective);
    bdialog->SetMinSize ( bestEffective ); // use programmer minimum, not config size

    // register our controls of interest ( are the ids valid earlier?)
    bdialog->RegisterControl ( "check", m_check->GetId() );

    // set our default button
    wxButton *button =  ( wxButton *)wxWindow::FindWindowById(defaultButtonId, bdialog);
    if(button)
    {
      button->SetDefault();
    }
    // call the map method, preset states, assign event handlers
    bdialog->MapDialog();

    // show dialog and capture results 
    SharedMemory::reverse_lock reverseShmLock;
    returncode = bdialog->ShowModal();  

    // call the unmap method (none yet)
    bdialog->UnmapDialog();
    bdialog->Refresh(); // update the visual disappearance immediately

    if( returncode == wxID_CANCEL || returncode == wxID_ANY ) // cancel or escape
    {
      bdialog->Destroy();
      return(returncode); // do nothing
    }
    else if( returncode == wxID_OK ) // do the dialog function
    {
      parent->GetSettings()->SetBool ( prefTag, m_check->GetValue() );
      bdialog->Destroy();
    }
  }
  return(returncode);
}


void LTXShowListDialog(wxWindow *parent,wxString& caption, wxArrayString& choices)
{
  wxDialog dlg(parent, wxID_ANY, caption, wxDefaultPosition, wxSize(300,290), wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER | wxSTAY_ON_TOP);
  wxListBox *choiceList = new wxListBox ( &dlg, wxID_ANY, wxDefaultPosition, wxDefaultSize, choices, wxLB_SINGLE,
                 wxDefaultValidator, wxT("choiceList"));

  wxGuiBuilder gbf(
		     "   V{                                                             "
		     "  %w<                                          "
		     " H{ 'Items'  <spc>+}.lt+                       "
		     " $1+,1:choiceList                              "
		     " <hdiv>+                                       "
                     " H{ [_OK_]}.1a                      "
		     " }+,1  														   "
		     );

  gbf << wxGbWindowStub(1, choiceList );

  if( gbf.Build(&dlg, wxID_ANY))
  {
    dlg.SetSizer(gbf.GetSizer());
    dlg.SetMinSize ( wxSize(200,290) );
    dlg.Centre();
    SharedMemory::reverse_lock reverseShmLock;
    dlg.ShowModal(); // show dialog and capture results
  }
}

//////////////////////////////////////////////////////////////////
//////////////       U N I S O N  L I S T       //////////////////
//////////////////////////////////////////////////////////////////

IMPLEMENT_CLASS( UnsoListCtrl, wxListCtrl )

BEGIN_EVENT_TABLE(UnsoListCtrl, wxListCtrl )
EVT_SIZE(           UnsoListCtrl::OnSize )
END_EVENT_TABLE()



UnsoListCtrl::UnsoListCtrl( wxWindow *parent,signed int style )
: wxListCtrl (parent, wxID_ANY, wxDefaultPosition, wxDefaultSize, style)
{
  m_unloaded_attr.SetTextColour(*wxLIGHT_GREY);
  ResetCache();
}

void UnsoListCtrl::AddUnsoToCache(const char *unso, const char *path, SearchPathLibStatus status )
{
  m_loaded.Add((int)status);
  m_paths.Add(path);
  m_unsos.Add(unso);

  SetItemCount(m_unsos.GetCount());
}

void UnsoListCtrl::ResetCache()
{
  m_loaded.Empty();
  m_paths.Empty();
  m_unsos.Empty();

  SetItemCount(0);
}

void UnsoListCtrl::OnSize(wxSizeEvent &event)
{
/**
*   The EVT_SIZE handler function will be called when the window
*   has been resized. You may wish to use this for frames to
*   resize their child windows as appropriate.
*
*   Note that the size passed is of the whole window: call
*   wxWindow::GetClientSize for the area which may be used by
*   the application.
*
*   When a window is resized, usually only a small part of the
*   window is damaged and you may only need to repaint that
*   area. However, if your drawing depends on the size of the
*   window, you may need to clear the DC explicitly and repaint
*   the whole window. In which case, you may need to call
*   wxWindow::Refresh to invalidate the entire window.
*/
    int new_size = event.GetSize().GetWidth();
    new_size -= GetColumnWidth(0);
    new_size -= GetColumnWidth(1);
    SetColumnWidth(2, new_size);
    Refresh();

  event.Skip();
}

// return the text for the given column of the given item
wxString UnsoListCtrl::OnGetItemText(long item, long column) const
{
  if(item < m_unsos.GetCount())
  {
    switch(column)
    {
      case 0:
        {
          // for now I'm not actually providing why it is not valid
          return m_loaded[item] == Lib_Loaded ? "Y" : "N" ;
        }
      case 1:
        {
          return m_unsos[item];
        }
       case 2:
        {
          return m_paths[item];
        }
    }
  }
  return wxEmptyString;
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
wxListItemAttr *UnsoListCtrl::OnGetItemAttr( long item ) const
{
	if( item < 0 ) return(NULL);

  if (m_loaded[item] != Lib_Loaded) return (wxListItemAttr *)&m_unloaded_attr;

	return(NULL);
}


/** Selects or unselects all list entries,
    @param enable true means select all, false means unselect all
*/
void UnsoListCtrl::SetSelectAll(bool enable)
{
  int mask = wxLIST_STATE_FOCUSED | wxLIST_STATE_SELECTED;
  int state = enable ? wxLIST_STATE_FOCUSED | wxLIST_STATE_SELECTED : 0;
  int num_items = GetItemCount();

  for(int ii = 0; ii < num_items; ii++)
  {
    SetItemState(ii, state, mask);
  }
}

/** select all items in the given range, unselect those
    not in the range
    @param from_item is the starting index in the list
    @param num is the number of following indexes to act upon
*/
void  UnsoListCtrl::SelectRange(int from_item, int num)
{
  int mask = wxLIST_STATE_FOCUSED | wxLIST_STATE_SELECTED;
  int state = wxLIST_STATE_FOCUSED | wxLIST_STATE_SELECTED;

  int num_items = GetItemCount();
  if(num_items > 0 && num > 0 && from_item >= 0 && from_item+num >= 0 && from_item+num < num_items)
  {
    for(int ii = 0; ii < num_items; ii++)
    {
     SetItemState(ii, (ii >= from_item && ii < (from_item+num)) ? state : 0, mask);
    }
  }
}

/** returns an array of int of the selected items indices
 *  note that this assumes the last item is the dummy row */
int UnsoListCtrl::GetSelections(wxArrayString& itemList)
{
  signed int item = -1;
  for(;;)
  {
    item = GetNextItem(item, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
    if(item == -1 || item > GetItemCount()-1){
      break;
    }
    wxString tmp = OnGetItemText(item, 1);
    itemList.Add(tmp); // collect the entries
  }
  return itemList.GetCount();
}




IMPLEMENT_CLASS ( UnisonUnsoDialog, wxDialog )

BEGIN_EVENT_TABLE(UnisonUnsoDialog, wxDialog )
END_EVENT_TABLE()

/** LtxGetMultipleSelection
 * multiple selection dialog with a cancel, none, all, ok button set.
 * parent - parent window to use
 * caption - dialog caption
 * message - dialog message
 * choices - array of strings to choose from
 * selected - input: array of indices indicating who is selected
 *            output: array of indices indicating who is now selected
 * newItem - String to be added by caller
 * size - size of the dialog
 * returns returns return code from dlg.ShowModal
 */
UnisonUnsoDialog::UnisonUnsoDialog(wxWindow *parent, const wxString& caption, const wxSize& size)
:wxDialog(parent, wxID_ANY, caption, wxDefaultPosition, size, wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER),
   m_unsoListCtrl(NULL)
{

  m_unsoListCtrl = new UnsoListCtrl ( this,
                  wxLC_REPORT | wxLC_VIRTUAL | wxHSCROLL | wxVSCROLL | wxBORDER_SUNKEN );

  m_unsoListCtrl->InsertColumn(0, wxT("Loaded"));
  m_unsoListCtrl->SetColumnWidth(0, 60);
  m_unsoListCtrl->InsertColumn(1, wxT("Libraries"));
  m_unsoListCtrl->SetColumnWidth(1, 300);
  m_unsoListCtrl->InsertColumn(2, wxT("Paths"));
  m_unsoListCtrl->SetColumnWidth(2, 300);


  wxString gbfString = "V{ %w<                        "
		                   "  $1+,1:unsoList              "
                       "  <hdiv>+                     "
                       "  H{ [_CANCEL_] [_OK_]}.1a    "
		                   " }+,1  												";

  wxGuiBuilder gbf( gbfString.c_str() );

  gbf << wxGbWindowStub(1, m_unsoListCtrl );

  if( gbf.Build(this, wxID_ANY))
  {
    SetMinSize( wxSize(100, 100) );
    SetSizer(gbf.GetSizer());
    Centre();

    m_unsoListCtrl->Connect(m_unsoListCtrl->GetId(), wxEVT_COMMAND_LISTBOX_DOUBLECLICKED,
                       wxCommandEventHandler(UnisonUnsoDialog::OnDoubleClick), NULL, this);

    fill_list();

  }
}


void UnisonUnsoDialog::fill_list()
{
  UTL_ApplLibSearchPath * srchPath = EV_CURTP->getSearchPath();
  if(srchPath == NULL || m_unsoListCtrl == NULL){return;}

  m_unsoListCtrl->ResetCache();

  int num_libs = srchPath->getNumFoundLibs();
  for(int ii = 0; ii < num_libs; ++ii)
  {
    SearchPathLibStatus status;
    EV_RefString file, path;
    if(srchPath->getFoundLib(ii, status, file, path))
    {
      m_unsoListCtrl->AddUnsoToCache(file.getSafeString(), path.getSafeString(), status);
    }
  }
  m_unsoListCtrl->Refresh();
}

int UnisonUnsoDialog::GetSelections(wxArrayString& aSelections)
{
 return m_unsoListCtrl->GetSelections(aSelections);
}


void UnisonUnsoDialog::OnDoubleClick(wxCommandEvent& event)
{
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  if(eventobject && eventobject->IsKindOf(CLASSINFO(wxListCtrl)))
  {
    // just tell the dialog to close, nothing else needs to be done here
    EndModal(wxID_OK);
  }
}


IMPLEMENT_CLASS ( WaitForGhostDialog, wxDialog )

BEGIN_EVENT_TABLE(WaitForGhostDialog, wxDialog )
END_EVENT_TABLE()


WaitForGhostDialog::WaitForGhostDialog(wxWindow *parent, int theId, const wxString& title, const wxString& caption, const wxPoint& pos, const wxSize& size, signed int style)
:wxDialog(parent, theId, title, pos, size, style)
{
  wxString gbfString = "V{  	H{\'";
  gbfString += caption;
  gbfString += "\'}.1a   <hdiv>+   H{[_CANCEL_]-} }";

  wxGuiBuilder gbf(gbfString.c_str());

  if( !gbf.Build(this, wxID_ANY))// make the dialog appear, if built properly
    return;
  gbf.GetSizer()->Fit(this);
  SetSizer( gbf.GetSizer()); // install sizer into dialog box at declared dialog box size
  SetMinSize (size ); // dlg->GetClientSize() );
  Centre(); // centers the dialog box on the display.
}

void WaitForGhostDialog::OnInternalIdle()
{
  IdeFrame *mainFrame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
  if(UnisonCanExecGhost()&& mainFrame && !mainFrame->InReset() && !mainFrame->IsToolIssuedReset())
  {
    EndDialog(wxID_OK);
  }
}

/** LtxEditBreakpointsDialog
 * parent - parent window to use
 * selected - input: array of indices indicating who is selected
 *            output: array of indices indicating who is now selected
 * choices - array of strings to choose from
 * newItem - String to be added by caller
 * returns returns return code from dlg.ShowModal
 */

int LtxEditBreakpointsDialog (wxWindow *parent, const wxArrayString& choices, wxArrayInt& selected, wxString& newBP)
{
  static wxSize lastSize(300, 310);

  SharedMemory::reverse_lock reverseShmLock;

  wxString msg = wxString::Format(wxT("V{\'CTRL+click to toggle selections\'} \n H{\'Enter a new Breakpoint name:\' <spc>+}.l+"));
  UnisonSelectionDlog dlg(parent, wxT("Breakpoint Finder"), msg, choices, selected, newBP, 0, lastSize);

  int returncode = dlg.ShowModal(); // show dialog and capture results
  if(returncode == wxID_OK)      // OK button handling
  {
    // read selected items from dialog and set selected list
    selected.clear();
    dlg.GetSelections (selected);
    newBP = dlg.GetSelectionString();
  }

  lastSize = dlg.GetSize();
  return returncode;
}

/**
 * This dialog is the  same code found in wxMessageBox with the exception
 * of the immediate pop-down and hiding of the dialog. This dialog is useful
 * when you are getting input from the user that will/may cause a long
 * execution of something to occur. For example, when the user does an
 * M3->Delete, I use this dialog to ask if they really want to do that. If
 * they click OK, then we go off and delete the object(s). Depending upon
 * the object, that may be several seconds.
 *
 * @param message
 * @param caption
 * @param style
 * @param parent
 *
 * @return
 */
int LTXMessageDialog(const wxString& message, const wxString& caption, signed int style, wxWindow *parent )
{
    signed int decorated_style = style;

    if ( ( style & ( wxICON_EXCLAMATION | wxICON_HAND | wxICON_INFORMATION | wxICON_QUESTION ) ) == 0 )
    {
        decorated_style |= ( style & wxYES ) ? wxICON_QUESTION : wxICON_INFORMATION ;
    }

    wxMessageDialog dialog(parent, message, caption, decorated_style);

    SharedMemory::reverse_lock reverseShmLock;
    int ans = dialog.ShowModal();
    dialog.Show(false);
    dialog.Refresh();

    return ans;
}



void ewObjectCommentDialog(wxWindow* parent, BaseSymbol * obj)
{
  if(obj == NULL){return;}
  static wxSize sessionSize(400,300);
  wxString value = wxEmptyString;
  if(AtSourceBreakpoint()){return;}

  {
    SharedMemory::lock shmLock;
    value = obj->GetComment();
  }
  wxString caption = wxT("Object Comments");
  LtxMultilineTextDialog dlog(parent, wxID_ANY, wxEmptyString, caption, value,
                         wxDEFAULT_DIALOG_STYLE  | wxRESIZE_BORDER, wxOK, false, sessionSize);
  SharedMemory::reverse_lock reverseShmLock;
  if (dlog.ShowModal() == wxID_OK)
  {
    if(AtSourceBreakpoint()){return;}

    SharedMemory::lock shmLock;
    wxString newValue = dlog.GetTextString();
    obj->PutComment(newValue.c_str());
  }
  sessionSize = dlog.GetSize();

}

/******************************************************************************
 * pin_get_base_name                                                      *
 *                                                                            *
 * This frequently-used snippet has been factored out from code in this file. *
 ******************************************************************************/
void pin_get_base_name(wxString& baseName, const wxString& name)
{
  // get all characters after the first occurence of ch
  // (returns empty string if ch not found)
  baseName = name.AfterFirst(' ');
  if(baseName.IsEmpty())
  {
    baseName = name;
  }
}

/***************************************************************************
 * pin_is_prefixed                                                     *
 *                                                                         *
 * This frequently-used test has been factored out from code in this file. *
 ***************************************************************************/
bool pin_is_prefixed(const wxString& name)
{
   return !name.IsEmpty() && ((name[0] == '+') || (name[0] == '-'));
}

/************************************************************************
 *                                                                      *
 * cycle_pin_name                                                 *
 *                                                                      *
 * Get the next name in the pin selection cycle:                        *
 *                                                                      *
 *   current     next                                                   *
 *   =======    =====                                                   *
 *     foo      + foo                                                   *
 *     + foo    - foo                                                   *
 *     - foo    foo                                                     *
 *                                                                      *
 ************************************************************************/
void cycle_pin_name(wxString& newName, wxString& oldName)
{
   if (oldName.IsEmpty()) {
      return;
   }
   wxString baseName;
   pin_get_base_name(baseName, oldName);
   if(oldName[0] == '+')
   {
     newName.sprintf("- %s", baseName.c_str());
   }
   else if(oldName[0] == '-')
   {
     newName = baseName;
   }
   else
   {
     newName.sprintf("+ %s", baseName.c_str());
   }

}

/// does not support Apply
int ewPinFinder( wxWindow * parent, Expr* pin_expr_ptr, wxString& pin_expr_string)
{
  SharedMemory::reverse_lock reverseShmLock;
  // create the dialog from UnisonPinFinder subclass
  UnisonPinFinder dlg( parent, pin_expr_ptr, false);

  int answer = wxID_CANCEL;
  if(dlg.IsReady())
  {
    answer = dlg.ShowModal();
    if (answer  == wxID_OK )
    {
      //update the
      pin_expr_string = dlg.GetSelectionText();
    }
  }

	return answer;
}

/////////////////////////////////////////////////////////////////////////////////
////////////////////     U N I S O N   P I N   F I N D E R      /////////////////
/////////////////////////////////////////////////////////////////////////////////
//
IMPLEMENT_CLASS ( UnisonPinFinder, wxDialog )

BEGIN_EVENT_TABLE(UnisonPinFinder, wxDialog )
EVT_MENU_RANGE (IDE_PINFINDER_FIRST, IDE_PINFINDER_LAST, UnisonPinFinder::OnCommand )
END_EVENT_TABLE()

#define LARGE_STRING 8192

UnisonPinFinder::UnisonPinFinder(wxWindow* parent,  Expr *pin_expr_ptr, bool bAppend)
: wxDialog(parent, wxID_ANY, wxT("Pin Finder"), wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE|wxRESIZE_BORDER),
  m_completedInit(false), m_pfAdapterBoardChoice(NULL), m_pfGroupsList(NULL), m_pfPinsList(NULL), m_pin_info_ptr(NULL)
{
    wxArrayString adapterChoices;
    m_pin_info_ptr = new char_pointer();
    wxArrayString tmpArray;
    wxString abname;
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if(UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
    {
      // fill in the names of the adapter boards
      ewObjectNames (adapterChoices, EV_LOADBOARD );

      Loadboard *lb = (Loadboard*)EV_CURTP->GetActiveLoadboard();
      if(lb && lb->GetName())
      {
        abname = lb->GetName();
      }
    }

   	wxGuiBuilder gbf(
                    "   V{ "
                    "     %w>"
                    "     H{$1+,1 }+  "
                    "     H{%w>"
                    "       'Pin Groups'+,1 'Pins'+,1}+"
  									"     H{%w>"
                    "        $2+,1:pfGroupsList $3+,1:pfPinsList }+,1	    "
                    "     'Selected Pin Expression:'+         "
                    "      [------------]+:pfSelectionText"
  									"  	   H{ [_CANCEL_]:pfCancelButton[_APPLY_]:pfApplyButton [_OK_]:pfOkButton}	"
  									"   }+,1																                                          "
  									);

    m_pfAdapterBoardChoice = new wxChoice(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, adapterChoices,
                                          0, wxDefaultValidator, wxT("pfAdapterBoardChoice"));
    m_pfAdapterBoardChoice->Connect(m_pfAdapterBoardChoice->GetId(), wxEVT_COMMAND_CHOICE_SELECTED,
                               wxCommandEventHandler (UnisonPinFinder::OnChoiceChanged), NULL, this );

    m_pfAdapterBoardChoice->SetStringSelection(abname);


    getPinGroupList(tmpArray);
    m_pfGroupsList = new PinFinderListCtrl ( this, wxID_ANY, wxDefaultPosition, wxDefaultSize,
  				wxLC_REPORT | wxHSCROLL | wxVSCROLL | wxBORDER_SUNKEN,
                wxString(wxT("pfGroupsList")), tmpArray);
    m_pfGroupsList->Connect(m_pfGroupsList->GetId(), wxEVT_COMMAND_LISTBOX_SELECTED,
                wxCommandEventHandler (UnisonPinFinder::OnSelectPin), NULL, this );

    getPinList(tmpArray, abname);
    m_pfPinsList = new PinFinderListCtrl ( this, wxID_ANY, wxDefaultPosition, wxDefaultSize,
                wxLC_REPORT | wxHSCROLL | wxVSCROLL | wxBORDER_SUNKEN,
                wxString(wxT("pfPinsList")), tmpArray);
    m_pfPinsList->Connect(m_pfPinsList->GetId(), wxEVT_COMMAND_LISTBOX_SELECTED,
                wxCommandEventHandler (UnisonPinFinder::OnSelectPin), NULL, this );

    gbf << wxGbWindowStub( 1, m_pfAdapterBoardChoice );  // Subsitute in the combo widget
    gbf << wxGbWindowStub( 2, m_pfGroupsList );  // Subsitute in the object list
    gbf << wxGbWindowStub( 3, m_pfPinsList );  // Subsitute in the object list
    gbf << wxGbTextCtrl(wxT("pfSelectionText"), &m_pfSelectionText, wxID_ANY);
  	if( gbf.Build(this, wxID_ANY))
  	{
  		SetSizer(gbf.GetSizer());
  		SetMinSize ( wxSize(555,485) ); // dlg->GetClientSize() );
  	    Centre();
    }
    m_completedInit = true;

    if(m_pfSelectionText)
    {
      m_pfSelectionText->SetWindowStyle(wxTE_PROCESS_ENTER);
      m_pfSelectionText->Connect(m_pfSelectionText->GetId(), wxEVT_COMMAND_TEXT_ENTER,
                                 wxCommandEventHandler(UnisonPinFinder::OnTextEnter), NULL, this);
    }
    if(!bAppend)
    {
      wxButton * appendButton = (wxButton*)FindWindowById(wxID_APPLY, this);
      if(appendButton && appendButton->IsKindOf(CLASSINFO(wxButton)))
      {
        appendButton->Enable(false);
      }
    }

    if (pin_expr_ptr != (Expr *)NULL && UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?) 
    {
      const char *input_string = pin_expr_ptr->GetString();
      if (input_string != NULL)
      {
        int buffer[LARGE_STRING][3];
        char error_buf[2000];
        int result = pin_expr_ptr->GetPinTerms(buffer, LARGE_STRING, error_buf, 2000);
        for (int index = 0; index < result; index++)
        {
           char string[LARGE_STRING];
           wxString tmpString;

           tr_strncpy(string, (char *)(input_string + buffer[index][0]), buffer[index][1] + 1);
           tmpString.sprintf(wxT("%c %s"), buffer[index][2] == 1 ? '+' : '-', EV_NS(string));
           add_pin1(tmpString);
        }
      }
    }

}

UnisonPinFinder::~UnisonPinFinder()
{
  if(m_pin_info_ptr)
  {
    delete m_pin_info_ptr;
    m_pin_info_ptr = NULL;
  }
}

/// returns the text that is in the selection text field
wxString UnisonPinFinder::GetSelectionText()
{
  if(m_pfSelectionText)
  {
    return m_pfSelectionText->GetValue();
  }
  return wxEmptyString;
}

/// handler for the pop-up menu
void UnisonPinFinder::OnCommand(wxCommandEvent& event)
{
  // caveat:
  //
  // this is legacy behavior and may be reassessed in some future project. In which
  // case you might need to modify the motif version
  //
  if(!UnisonCanAccessSharedMemory())
  {
    return;
  }
  switch(event.GetId())
  {
    case IDE_PINFINDER_SELECT_ALL :
    {
      // the pins list only, walk and "select" each possible pin
      // get the selected load board
      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
      if (tryShmLock ) // is the semaphore avaliable?
      {
        wxArrayString pinList;
        wxString abname = m_pfAdapterBoardChoice->GetStringSelection();
        getPinList(pinList, abname);
        int num_pins = pinList.GetCount();
        for(int ii = 0; ii < num_pins; ii++)
        {
          wxString selectedPin = wxString("+ ") + pinList[ii];
          set_pin_name(selectedPin);
        }
        m_pfPinsList->RefreshAll();
      }
    }
    break;
    case IDE_PINFINDER_INVERT :
    {
      // note legacy behavior cycles the states for all currently selected groups
      // once the group is no longer selected, it stops cycling.
      //
      // additionally, cycle for ALL pins regardless whether they are selected or not

      int num_groups = m_pfGroupsList->GetItemCount();
      for(int gg = 0; gg < num_groups; gg++)
      {
        wxString itemString = m_pfGroupsList->GetItem(gg);
        if(pin_is_prefixed(itemString)) // only those already selected
        {
          toggle_item(itemString);
        }
      }

      int num_pins = m_pfPinsList->GetItemCount();
      for(int ii = 0; ii < num_pins; ii++)
      {
        // note that in the pins list, we take all comers
        wxString itemString = m_pfPinsList->GetItem(ii);
        toggle_item(itemString);
      }

      m_pfPinsList->RefreshAll();
      m_pfGroupsList->RefreshAll();
    }
    break;
    case IDE_PINFINDER_CLEAR :
    {
      // note legacy behavior cycles the states for all currently selected groups
      // once the group is no longer selected, it stops cycling.
      //
      // additionally, cycle for ALL pins regardless whether they are selected or not
      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
      if (tryShmLock ) // is the semaphore avaliable?
      {
        // reset the groups
        wxArrayString tmpArray;
        getPinGroupList(tmpArray);
        int num_groups = tmpArray.GetCount();
        for(int gg = 0; gg < num_groups; gg++)
        {
          set_pin_name(tmpArray[gg]);
        }

        // reset the pins
        wxString abname = m_pfAdapterBoardChoice->GetStringSelection();
        getPinList(tmpArray, abname);
        int num_pins = tmpArray.GetCount();
        for(int ii = 0; ii < num_pins; ii++)
        {
          set_pin_name(tmpArray[ii]);
        }
        m_pfPinsList->RefreshAll();
        m_pfGroupsList->RefreshAll();
      }
    }
	break;
  }

}
/// user changed the adapterboard selection
void UnisonPinFinder::OnChoiceChanged(wxCommandEvent& event)
{
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  if(eventobject && m_pfAdapterBoardChoice &&
     eventobject->IsKindOf(CLASSINFO(wxChoice))
     && eventobject->GetId() == m_pfAdapterBoardChoice->GetId()
     && m_pfPinsList)
  {
    if( !UnisonCanAccessSharedMemory() )
    {
      return;
    }


    wxArrayString pinList;

    // get the selected load board
    wxString abname = event.GetString();
    getPinList(pinList, abname);

    m_pfPinsList->SetItemList(pinList);
    m_pfPinsList->Refresh();
  }
}

/************************************************************************
 *  function : toggle_item                                              *
 *  Purpose:   This function will toggle a pin from '+' to '-' to delete*
 *             from each of the list widgets.                           *
 ************************************************************************/
void UnisonPinFinder::toggle_item(wxString& oldpinname)
{
  wxString newpinname;
 // wxLogMessage (wxT("wx_toggle_item (%s)"), oldpinname.c_str() );

  cycle_pin_name(newpinname, oldpinname);
  set_pin_name(newpinname);
}
/************************************************************************
 *  function : set_pin_name                                             *
 *  Purpose:   This function sets the pin to the new state              *
 ************************************************************************/
void UnisonPinFinder::set_pin_name(wxString& newpinname)
{
  if (pin_is_prefixed(newpinname)) {
     add_pin1(newpinname);
  }
  else {
     delete_pin1(newpinname);
  }
}

// these are the 3 different states that the pin can be in
#define NUM_PIN_NAME_VARIANTS 3
/***************************************************************************
 *  function : rename_list_item                                            *
 *  Purpose:   This function will rename a given pin or pin group to the   *
 *             selected value in the list widgets.                         *
 *                                                                         *
 * This was originally written in motif. However, in wx, this is a virtual *
 * list. This means that the change needs to made to the wxArrayString not *
 * to the items in the list control.                                       *
 *                                                                         *
 ***************************************************************************/
void UnisonPinFinder::rename_list_item(wxString& name)
{
   wxString tmppinname = name;
   wxString nextpinname;
   PinFinderListCtrl *wgt[2];

   wgt[0] = m_pfGroupsList;
   wgt[1] = m_pfPinsList;

   // try each flavor of the string on each list: '+','-',''
   for (int variant = 0; variant < NUM_PIN_NAME_VARIANTS; ++variant)
   {
      for (int ww = 0; ww < 2; ++ww)
      {
        signed int item = wgt[ww]->FindItem(0, tmppinname);
        if(item != wxNOT_FOUND)
        {
          /// change the string in the controls internal storage
          wgt[ww]->ReplaceItemString(item, name);
          return;
        }
      }
      cycle_pin_name(nextpinname, tmppinname);
      tmppinname = nextpinname;
   }
}

/************************************************************************
 *  function : add_pin1                                                 *
 *  Purpose:   This function will rename a given pin or pin group to the*
 *             selected value in the list widgets and then update the   *
 *             char_pointer list with this new value.  The selected pin *
 *             expression in the char_pointer list will then be         *
 *             displayed in the text field of the dialog box.           *
 ************************************************************************/
void UnisonPinFinder::add_pin1(wxString& name)
{
  wxString pinname;
  wxString pinfromlist;
  wxString tmpBuffer;

  rename_list_item(name);
  pin_get_base_name(pinname, name);

  for (int ii=0; ii<m_pin_info_ptr->get_non_null(); ii++)
  {
    pin_get_base_name(pinfromlist, wxString(m_pin_info_ptr->get_string(ii)));

    // if the 2 base names match
    if (pinname.Cmp(pinfromlist) == 0)
    {
       // then set this string to the modified string
       m_pin_info_ptr->set_string( ii, (char*)name.c_str() );
       // traverse the list of stored pin strings making 1 string
       tmpBuffer.sprintf(wxT("%s"), EV_NS(m_pin_info_ptr->print()));
       // set that as our string buffer
       m_pfSelectionText->SetValue(tmpBuffer);
       return;
     }
  }

  // in the event that our selected string storage doesn't conatin this string (also if empty)
  // then insert it into the pin storage container
   m_pin_info_ptr->insert_string( m_pin_info_ptr->get_non_null(), (char*)name.c_str());
   m_pin_info_ptr->compress_pins();
   // traverse the list of stored pin strings making 1 string
   tmpBuffer.sprintf(wxT("%s"), EV_NS(m_pin_info_ptr->print()));
   // set that as our string buffer
   m_pfSelectionText->SetValue(tmpBuffer);
}

/************************************************************************
 *  function : delete_pin1                                          *
 *  Purpose:   This function will rename a given pin or pin group to the*
 *             selected value in the list widgets and unhighlight this  *
 *             value then update the char_pointer list by deleting this *
 *             value.  The selected pin expression in the char_pointer  *
 *             list will then be displayed in the text field of the     *
 *             dialog box.                                              *
 ************************************************************************/
void UnisonPinFinder::delete_pin1(wxString& name)
{
   wxString pinfromlist;
   wxString tmpBuffer;
  // wxLogMessage(wxT("delete_pin1 (%s), m_pin_info_ptr = 0x%X"), name.c_str(), (int)m_pin_info_ptr );

   rename_list_item(name);
   for (int ii=0; ii<m_pin_info_ptr->get_non_null(); ii++) {
      pin_get_base_name(pinfromlist, m_pin_info_ptr->get_string(ii)); // 115513 AE 12-06-07
      if (pinfromlist.Cmp(name) == 0) {
         m_pin_info_ptr->set_string( ii, (char*)NULL );
         break;
      }
   }
   m_pin_info_ptr->compress_pins();
   // traverse the list of stored pin strings making 1 string
   tmpBuffer.sprintf(wxT("%s"), EV_NS(m_pin_info_ptr->print()));
   // set that as our string buffer
   m_pfSelectionText->SetValue(tmpBuffer);
}


void UnisonPinFinder::OnSelectPin(wxCommandEvent& event)
{
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  if(eventobject && eventobject->IsKindOf(CLASSINFO(PinFinderListCtrl)))
  {
    PinFinderListCtrl* pflist = (PinFinderListCtrl*)eventobject;

    int index = event.GetInt();
    wxString itemString = pflist->GetItem(index);
    toggle_item(itemString);
    pflist->DeselectAll();
    pflist->ClearCurrent();
    Refresh();
  }
}

void UnisonPinFinder::OnTextEnter(wxCommandEvent& event)
{
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  if(eventobject && eventobject->IsKindOf(CLASSINFO(wxTextCtrl)))
  {
    // just tell the dialog to close, nothing else needs to be done here
    EndModal(wxID_OK);
  }
}

static int ascendingSort(const wxString& first, const wxString& second)
{
  return first.Cmp(second);
}

void UnisonPinFinder::getPinList(wxArrayString& pinList, const wxString& abname)
{

  pinList.Empty();
  if( !UnisonCanAccessSharedMemory() )
  {
    return;
  }

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (tryShmLock ) // is the semaphore avaliable?
  {
    // get the selected load board

    Loadboard *lb = (Loadboard*)EV_CURTP->GetActiveLoadboard();
    if(!abname.IsEmpty())
    {
      lb = ( Loadboard *) TR_FindSymbol ( abname.c_str(), EV_LOADBOARD ); // cvt to enVision
    }
    if( lb )// unpack adapterboard pins
    {
      PackagePin *lp = NULL;
      int nn=0, npins = lb->NumOfPins();
      for(nn=0; nn<npins; nn++)
      {
        lp = lb->GetPin ( nn ); // get pin
        if( lp && lp->GetPinName() ) // add name, if any
        {
          pinList.Add(lp->GetPinName());
        }
      }
    }
    pinList.Sort(ascendingSort);
  }
}

void UnisonPinFinder::getPinGroupList(wxArrayString& pinGroupsList)
{
  pinGroupsList.Empty();

  ewObjectNames (pinGroupsList, EV_PIN_GROUP );
}
///////////////////////////////////////////////////////////////////
//////////////    P I N    F I N D E R   L I S T     //////////////
///////////////////////////////////////////////////////////////////

IMPLEMENT_CLASS( PinFinderListCtrl, wxVListBox )
BEGIN_EVENT_TABLE ( PinFinderListCtrl, wxVListBox )
//EVT_LIST_ITEM_ACTIVATED( wxID_ANY,    PinFinderListCtrl::OnListDClick)
EVT_CONTEXT_MENU( PinFinderListCtrl::OnContextMenu)
END_EVENT_TABLE ()



PinFinderListCtrl::PinFinderListCtrl(wxWindow *parent,const wxWindowID id,const wxPoint& pos,
                   const wxSize& size,signed int style, const wxString& name, wxArrayString& listItems )
: wxVListBox (parent, id, pos, size, style, name)
{
  _items = listItems;
  SetItemCount(_items.GetCount());
}

void PinFinderListCtrl::OnContextMenu(wxContextMenuEvent& event)
{
  wxMenu menu(wxT("Pin Selection Options"));
  /*wxMenuItem* item =*/ menu.Append( IDE_PINFINDER_SELECT_ALL, _T("Select All"));
  /*item =*/ menu.Append( IDE_PINFINDER_INVERT, _T("Invert Selections"));
  /*item =*/ menu.Append( IDE_PINFINDER_CLEAR, _T("Clear"));

	wxPoint point = event.GetPosition();
	// If from keyboard
	if(point.x == -1 && point.y == -1) {
		wxSize size = GetSize();
		point.x = size.x / 2;
		point.y = size.y / 2;
	}
	else {
		point = ScreenToClient(point);
	}

  PopupMenu(&menu, point.x, point.y);
  event.Skip(true);
}

/// total replacement. note that the pin char_pointer is not updated with this.
void PinFinderListCtrl::SetItemList(wxArrayString& listItems)
{
  _items = listItems;
   SetItemCount(_items.GetCount());
}

void PinFinderListCtrl::ReplaceItemString(signed int item, wxString& listItem)
{
  if(item >= 0 && item < _items.GetCount())
  {
    _items[item] = listItem;
  }
}
/// we need to be able to clear the current "cell" so that additional clicks to the same item
/// will work as expected
void PinFinderListCtrl::ClearCurrent()
{
  DoSetCurrent(wxNOT_FOUND);
}
int PinFinderListCtrl::FindItem(int startRow, const wxString& itemString)
{
  for(int item = startRow; item < _items.GetCount(); item++)
  {
    if(_items[item].Cmp(itemString) == 0)
    {
      return item;
    }
  }
  return wxNOT_FOUND;
}

void PinFinderListCtrl::OnDrawBackground(wxDC& dc, const wxRect& rect, size_t item) const
{
  PinFinderListCtrl* non_const_this = (PinFinderListCtrl*)this;

  wxColour selectionBackground = non_const_this->GetSelectionBackground();

  // I promise not to modify the string!
  wxString itemString = non_const_this->GetItem(item);
  if(!itemString.IsEmpty())
  {
    if(pin_is_prefixed(itemString))
		{
      dc.SetBrush(wxBrush(selectionBackground, wxSOLID));
      dc.SetPen(wxPen(selectionBackground));
    }
    else
    {
      wxVisualAttributes attr = non_const_this->GetClassDefaultAttributes();
      wxColor background = attr.colBg.IsOk()?attr.colBg : *wxWHITE;
      dc.SetBrush(wxBrush(background, wxSOLID));
      dc.SetPen(*wxWHITE_PEN);
    }
    dc.DrawRectangle(rect);
  }
}

void PinFinderListCtrl::OnDrawItem(wxDC& dc, const wxRect& rect, size_t item) const
{
  PinFinderListCtrl* non_const_this = (PinFinderListCtrl*)this;

  // I promise not to modify the string!
  wxString itemString = non_const_this->GetItem(item);
  if(!itemString.IsEmpty())
  {
    if(pin_is_prefixed(itemString))
		{
      dc.SetBrush(*wxTRANSPARENT_BRUSH);
      dc.SetPen(*wxWHITE_PEN);
      dc.SetTextForeground(*wxWHITE);
    }
    else
    {
      dc.SetBrush(*wxTRANSPARENT_BRUSH);
      dc.SetPen(*wxBLACK_PEN);
      dc.SetTextForeground(*wxBLACK);
    }
    dc.DrawLabel(itemString, rect);
  }
}
wxCoord PinFinderListCtrl::OnMeasureItem(size_t) const
{
  wxVisualAttributes vAttr = GetDefaultAttributes();
  wxCoord height = vAttr.font.GetPixelSize().GetHeight();
 // wxLogMessage(wxT("PinFinderListCtrl::OnMeasureItem height is: %d\n"), height);
  return height;
}

wxString PinFinderListCtrl::GetItem(int item)
{
	if( item < 0 || item >= _items.GetCount()) return(wxEmptyString);
  return _items[item];
}



IMPLEMENT_CLASS ( CancelDialog, wxDialog )

BEGIN_EVENT_TABLE(CancelDialog, wxDialog )
END_EVENT_TABLE()


CancelDialog::CancelDialog(wxWindow *parent, int theId, const wxString& title, const wxString& caption, const wxPoint& pos,
                           const wxSize& size, signed int style)
:wxDialog(parent, theId, title, pos, size, style)
{
  wxString gbfString = "V{  	H{\'";
  gbfString += caption;
  gbfString += "\'}.1a   <hdiv>+   H{[_CANCEL_]-} }";

  wxGuiBuilder gbf(gbfString.c_str());

  if( !gbf.Build(this, wxID_ANY))// make the dialog appear, if built properly
    return;
  gbf.GetSizer()->Fit(this);
  SetSizer( gbf.GetSizer()); // install sizer into dialog box at declared dialog box size
  SetMinSize (size ); // dlg->GetClientSize() );
  Centre(); // centers the dialog box on the display.
  SetModal(false);
}

/////////////////////////////////////////////////////////////////////////////////
////////////////////     U N I S O N   S P E C   F I N D E R    /////////////////
/////////////////////////////////////////////////////////////////////////////////
//



IMPLEMENT_CLASS ( UnisonSpecFinder, wxDialog )

BEGIN_EVENT_TABLE(UnisonSpecFinder, wxDialog )
  EVT_LIST_ITEM_SELECTED (wxID_ANY,  UnisonSpecFinder::OnListSelection )

END_EVENT_TABLE()

#define LARGE_STRING 8192

UnisonSpecFinder::UnisonSpecFinder(wxWindow* parent, const wxString &spec_expr, const wxString &spec_value, const ExprTypeArray* pSpec_expr_type, const ExprType& spec_expr_type)
: wxDialog(parent, wxID_ANY, wxT("Spec Finder"), wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE|wxRESIZE_BORDER),
  m_sfSpecExprStr(spec_expr), m_sfSpecValueStr(spec_value), m_sfSpecExprTypeArray(pSpec_expr_type),m_sfSpecExprType(spec_expr_type), m_sfSpecValueText(NULL), m_sfParamValueUnit(NULL), m_sfSpecObjectsList(NULL), m_sfParamValuesList(NULL), m_sfSpecValueTextStr(NULL), m_screeningMethod(0), m_firstRound(true)

{
  make_dialog();
}

void UnisonSpecFinder::make_dialog()
{
    m_sfSpecValueTextStr = new char_pointer();
    wxGuiBuilder gbf(
"                         V{                                                            "
"                                H{                                                                                  "
"                                      V{'  Type / Unit To Look For:'< 'Spec Objects'< $1+,2:sfSpecObjectsList }+,1"
"                                      V{'  Any Type / Any Unit'<:sfParamValueUnit'Parameter Values'< $2+,2:sfParamValuesList }+,1"
"                                 }+,5                                                                              "
"                                H{                                             "
"                                      V{'Spec Value'.ltr [------------------------------]+:sfSpecValueText}+,1"
"                                 }+                                            "
"                                 <hdiv>.2tb+                                                                        "
"                                H{ [_CANCEL_]:sfCancelButton [_APPLY_]:sfApplyButton [_OK_]:sfOkButton}        "
"                            }+,1     "
                            );

    m_sfSpecObjectsList = new wxListCtrl ( this, wxID_ANY, wxDefaultPosition, wxDefaultSize,
  							                     wxLC_REPORT | wxLC_NO_HEADER | wxLC_SORT_ASCENDING | wxLC_SINGLE_SEL | wxHSCROLL | wxVSCROLL | wxBORDER_SUNKEN,
                                                 wxDefaultValidator, "sfSpecObjectsList" );

    m_sfSpecObjectsList->Connect(m_sfSpecObjectsList->GetId(), wxEVT_COMMAND_LISTBOX_SELECTED,
                               wxListEventHandler (UnisonSpecFinder::OnListSelection), NULL, this );

    m_sfParamValuesList = new wxListCtrl ( this, wxID_ANY, wxDefaultPosition, wxDefaultSize,
                                               wxLC_REPORT | wxLC_NO_HEADER | wxLC_SORT_ASCENDING | wxLC_SINGLE_SEL | wxHSCROLL |  wxVSCROLL | wxBORDER_SUNKEN,
                                               wxDefaultValidator, "sfParamValuesList" );


    m_sfParamValuesList->Connect(m_sfParamValuesList->GetId(), wxEVT_COMMAND_LISTBOX_SELECTED,
                               wxListEventHandler (UnisonSpecFinder::OnListSelection), NULL, this );

    gbf << wxGbWindowStub( 1, m_sfSpecObjectsList );  // Subsitute in the specObjects List
    gbf << wxGbStaticText(wxT("sfParamValueUnit"), &m_sfParamValueUnit);
    gbf << wxGbWindowStub( 2, m_sfParamValuesList );  // Subsitute in the paramValues List
    gbf << wxGbTextCtrl  (wxT("sfSpecValueText"), &m_sfSpecValueText);
    gbf << wxGbButton(wxT("sfApplyButton"), &m_sfApplyButton);  // Subsitute in our new button

  	if( gbf.Build(this, wxID_ANY))
  	{
        gbf.GetSizer()->Fit(this);
        SetSizer( gbf.GetSizer()); // install sizer into dialog box at declared dialog box size
        SetMinSize ( wxSize(510,240) ); // dlg->GetClientSize() );
        Centre(); // centers the dialog box on the display.

    }
    if (m_sfApplyButton) {
        m_sfApplyButton->Connect(m_sfApplyButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                           wxCommandEventHandler( UnisonSpecFinder::OnButtonClick), NULL, this);
        m_sfApplyButton->Enable(false);  // for now
    }

    if(m_sfSpecValueText)
    {
      m_sfSpecValueText->SetWindowStyle(wxTE_PROCESS_ENTER);
    }
    fillSpecObjectsList();
    m_firstRound = false;

}

UnisonSpecFinder::~UnisonSpecFinder()
{
  if(m_sfSpecValueTextStr)
  {
    delete m_sfSpecValueTextStr;
    m_sfSpecValueTextStr = NULL;
  }
}

/// returns the text that is in the selection text field
wxString UnisonSpecFinder::GetSpecValueText()
{
  if(m_sfSpecValueTextStr)
  {
    return m_sfSpecValueText->GetValue();
  }
  return wxEmptyString;
}


void UnisonSpecFinder::OnListSelection(wxListEvent& event)
{
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  wxListCtrl *paren = (wxListCtrl *)eventobject;
  int selectedIndex = event.GetIndex();
  wxString selectedStr;
  if(paren && paren->GetId() == m_sfSpecObjectsList->GetId())
  {
      selectedStr = m_sfSpecObjectsList->GetItemText(selectedIndex);
      if (!selectedStr.IsEmpty())
         fillParamValuesList(selectedStr);
      m_sfSpecObjectsList->RefreshItems(0, m_sfSpecObjectsList->GetItemCount() -1);
  }
  else if(paren && paren->GetId() == m_sfParamValuesList->GetId())
  {
      selectedStr = m_sfParamValuesList->GetItemText(selectedIndex);

      if (!selectedStr.IsEmpty())
      {
         // then set this string to the text box
         m_sfSpecValueTextStr->set_string( 0, (char*)selectedStr.c_str() );
         // set that as our string buffer
         m_sfSpecValueText->SetValue(selectedStr);
      }
      m_sfParamValuesList->RefreshItems(0, m_sfParamValuesList->GetItemCount() -1);
  }

}



void UnisonSpecFinder::getSpecObjectsList(wxArrayString& specObjectsList)
{
  specObjectsList.Empty();

  // fill in the spec objects
  ewObjectNames (specObjectsList, EV_SPEC );
}

EVO_Spec *env_spec (char *specName )
{
  if(!UnisonCanAccessSharedMemory())
  {
    return NULL;
  }
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (tryShmLock ) // is the semaphore avaliable?
  {
    return ( ( specName && strlen( specName ) ) ? (EVO_Spec*) TR_FindSymbol ( specName, EV_SPEC ) : NULL );
  }
  return NULL;
}


bool UnisonSpecFinder::specObjectHasParamValues(wxString& specObjectStr)
{
   EVO_Spec *specObj = NULL;            // obj_spec
   EVO_Parameter *specParam = NULL;     // parm_spec
   const char *exprExpr     = NULL;     // expr_expr
   const char *exprValue    = NULL;     // expr_value

   const char *paramExpr   = NULL;      // parm_expr_expr
   const char *paramValue = NULL;       // param_expr_value
   const char *specType  = NULL;        // type_spec
                                        //
   wxArrayString ourType;          // our_type
   wxArrayString exprTypeName;     // expr_type_name

   ExprType exprTypeSpec;            // expr_type_spec
   Expr *specExpr = NULL;            // expr_spec

   if(!UnisonCanAccessSharedMemory())
   {
     return false;
   }
   SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
   if(tryShmLock ) // is the semaphore avaliable?
   {
     if (m_sfSpecExprTypeArray != NULL) {
       int num_expr_types = m_sfSpecExprTypeArray->LargestDefined();
       for(int ii = 0; ii <= num_expr_types; ii++)
       {
         const ExprType* mytype = (*m_sfSpecExprTypeArray)[ii].dref();
         if (mytype != NULL) ourType.Add(mytype->PrintType());
       }
     }
     else if(m_sfSpecExprType != 0)
     {
       ourType.Add(m_sfSpecExprType.PrintType());
     }

     specObj = env_spec ( (char*)specObjectStr.c_str() );
     int count = specObj->NumberOfParameters();

     if(count > 0 && ourType.IsEmpty())
     {
       // we have parameters but didn't pass anything in as a type. Say yes to the spec
       return true;
     }
     if ((count > 0) && (!ourType.IsEmpty()) && !m_sfSpecExprStr.IsEmpty() && !m_sfSpecValueStr.IsEmpty() )
     {
         for ( int listIdx = 0; listIdx < count; listIdx ++ )
         {
            specParam = specObj->GetParameter(listIdx);
            // If the user leaves a blank row in the spec sheet,
            // the EVO_Parameter for that row will be NULL.  2004-01-26 jhj
            specExpr = specParam ?
                specParam->GetExpr ( EVO_Parameter::SELECTED ) :
                NULL;
            if ( specExpr )
            {
                exprTypeSpec = specExpr->GetExprType();
                specType = exprTypeSpec.PrintType();
                paramValue = specExpr->DisplayCell(ev_ShowValue);
                if (m_sfSpecExprStr == EV_NS(specParam->GetName()) &&
                    m_sfSpecValueStr == EV_NS(paramValue))
                {
                    switch (m_screeningMethod) {
                    case 1: // passed in ExprType was ANY_REAL
                        if (exprTypeSpec.IsAnyRealCompatible())
                            return true;
                        break;

                    case 2: // passed in ExprType was integer or unsigned
                        if (specExpr->IsIntegerScalar())
                            return true;
                        break;
                    default:// compare the passed in type to the spec type
                        return ourType.Index(EV_NS(specType)) != wxNOT_FOUND;
                        break;
                    }
                }
            }
        }
     }
   }
   return false;
}
void UnisonSpecFinder::setUnitValueName(const wxString& exprTypeName, const wxArrayString& unitNames  )
{
    wxString typeValueUnit;

    typeValueUnit = wxString::Format("%s / ", ( exprTypeName.IsEmpty() ? "Any Type" : exprTypeName.c_str()));

    if(unitNames.IsEmpty())
    {
      typeValueUnit += "Any Unit";
    }
    else
    {
      for(int ii = 0; ii < unitNames.GetCount(); ii++)
      {
        typeValueUnit += unitNames[ii];
        if(ii+1 < unitNames.GetCount())
        {
          typeValueUnit += ",";
        }
      }
    }

    if (m_sfParamValueUnit)
        m_sfParamValueUnit->SetLabel(wxT(typeValueUnit.c_str()));
}





void UnisonSpecFinder::fillSpecObjectsList()
{
  if(!UnisonCanAccessSharedMemory())
  {
    return;
  }
  wxArrayString specObjectsList;
  // First retrieve all specObject
  getSpecObjectsList(specObjectsList);

  // then clear the old list if any
  m_sfSpecObjectsList->ClearAll();

  // Determine the type
  if ( m_sfSpecExprTypeArray != NULL )
  {
    const ExprType* mytype = (*m_sfSpecExprTypeArray)[0].dref();
      if (mytype && mytype->HasTheAnyRealType() )
          m_screeningMethod = 1;
      else if ( mytype && (mytype->GetType() == EXPR_INTEGER || mytype->GetType() == EXPR_UNSIGNED ))
          m_screeningMethod = 2;
  }
  else if(m_sfSpecExprType != 0)
  {
    if (m_sfSpecExprType.HasTheAnyRealType() )
         m_screeningMethod = 1;
     else if (m_sfSpecExprType.GetType() == EXPR_INTEGER || m_sfSpecExprType.GetType() == EXPR_UNSIGNED )
       m_screeningMethod = 2;
  }

  // Then fill out the list again with new data
  bool found = false;

  m_sfSpecObjectsList->InsertColumn(0, wxT("SpecObjects"));
  m_sfSpecObjectsList->SetColumnWidth(0, 300);

  for (int itemIdx = 0; itemIdx < specObjectsList.GetCount(); itemIdx++) {
      wxString specObjectStr = specObjectsList[itemIdx];
      m_sfSpecObjectsList->InsertItem(itemIdx, specObjectStr);

      if ( !found ) {
         m_sfSpecObjectsList->SetItemState(itemIdx, wxLIST_STATE_SELECTED, wxLIST_STATE_SELECTED);
         if ( specObjectHasParamValues(specObjectStr) ) {
            // filled paramValuesList
            fillParamValuesList(specObjectStr);

            if(m_sfParamValuesList->GetSelectedItemCount() <= 0)
            {
              // Select the object
              m_sfParamValuesList->SetItemState(0, wxLIST_STATE_SELECTED, wxLIST_STATE_SELECTED);
            }
            // update found flag
            found = true;
         }
      }
  }
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (found && tryShmLock ) // is the semaphore avaliable?
  {  // Display the selected param value
    const char *eExpr = NULL;
    const char *eValue = NULL;
    char buffer[1024];   // TODO Find defined constant
    sprintf( buffer, "%s %s", EV_NS(m_sfSpecExprStr.c_str()), EV_NS(m_sfSpecValueStr.c_str()) );
    // then set this string to the text box
    m_sfSpecValueTextStr->set_string( 0, buffer );
    // set that as our string buffer
    m_sfSpecValueText->SetValue(wxString(buffer));
  }
}


void UnisonSpecFinder::fillParamValuesList( wxString& specObjName )
{
   EVO_Spec *specObj = NULL;          // obj_spec
   EVO_Parameter *specParam = NULL;   // parm_spec
   const char *exprExpr     = NULL;   // expr_expr
   const char *exprValue    = NULL;   // expr_value

   const char *paramExpr   = NULL;    // parm_expr_expr
   const char *paramValue = NULL;     // param_expr_value
   const char *specType  = NULL;      // type_spec

   wxArrayString ourType;        // our_type
   wxArrayString exprTypeName;   // expr_type_name

   ExprType exprTypeSpec;             // expr_type_spec
   Expr *specExpr = NULL;             // expr_spec

   wxString specParamNameComp;
   char_list_xt *SubItems = NULL;

   m_sfParamValuesList->ClearAll();
   m_sfSpecValueText->SetValue("");

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (tryShmLock ) // is the semaphore avaliable?
  {
    if (m_sfSpecExprTypeArray != NULL)
    {
      int num_expr_types = m_sfSpecExprTypeArray->LargestDefined();
      for(int ii = 0; ii <= num_expr_types; ii++)
      {
        const ExprType* mytype = (*m_sfSpecExprTypeArray)[ii].dref();
        if(mytype)
        {
          ourType.Add(mytype->PrintType());
          exprTypeName.Add(FundementalTypeName ( mytype->GetType() ));
        }
      }
    }
    else if(m_sfSpecExprType != 0)
    {
       ourType.Add(m_sfSpecExprType.PrintType());
       exprTypeName.Add(FundementalTypeName ( m_sfSpecExprType.GetType() ));
    }

      wxString theEmpty;
      setUnitValueName(exprTypeName.IsEmpty() ? theEmpty : exprTypeName[0], ourType);
      specObj = env_spec ( (char*)specObjName.c_str() );
      int count = specObj->NumberOfParameters();
      int entry = 0;
      char buffer[1024];
      if (count > 0)
      {
         SubItems = new char_list_xt ( 0, OBJECT_NAME_LENGTH );
         for ( int listIdx = 0; listIdx < count; listIdx ++ )
         {
           specParam = specObj->GetParameter(listIdx);
           specExpr = specParam ?
               specParam->GetExpr ( EVO_Parameter::SELECTED ) :
               NULL;
           if ( specExpr )
           {
               exprTypeSpec = specExpr->GetExprType();
               //               printf ("[%s]: ", FundementalTypeName ( exprTypeSpec.GetType()) );
               specType = exprTypeSpec.PrintType();
               if ( specType == NULL )
                   specType = "";
                //               printf ("[%s}\n ", specType);

               paramValue = specExpr->DisplayCell(ev_ShowValue);
               if ( ourType.IsEmpty() )
               {
                   sprintf (buffer,"%s %s",EV_NS(specParam->GetName()), EV_NS((char*)specExpr->DisplayCell(ev_ShowValue) ));
                   SubItems->grow_list( entry + 1 );
                   SubItems->set_entry ( entry, buffer);
                   entry++;
               } else {
                   boolean match = FALSE;
                   switch ( m_screeningMethod )
                   {
                       case 1: // ANY_REAL: defined in /vobs/ltx_ui/mtplib/expr_fundemental_type.hxx
                           match = exprTypeSpec.IsAnyRealCompatible();
                           break;
                       case 2: // INTEGER: defined in /vobs/ltx_ui/mtplib/expr_fundemental_type.hxx
                           match = specExpr->IsIntegerScalar();
                           break;
                       default:
                             match = ourType.Index( EV_NS(specType) ) != wxNOT_FOUND;
                   }
                   if ( match )
                   {
                       sprintf (buffer,"%s %s",EV_NS(specParam->GetName()), EV_NS((char*)specExpr->DisplayCell(ev_ShowValue) ));
                       SubItems->grow_list( entry + 1 );
                       SubItems->set_entry ( entry, buffer);
                       entry++;

                       if  ( m_firstRound && (specParamNameComp.IsEmpty())
                           && m_sfSpecExprStr == EV_NS(specParam->GetName())
                           && m_sfSpecValueStr == EV_NS(paramValue))
                            specParamNameComp = wxString ( buffer );

                   }
               }
           }
       }
       if (entry > 0)
       {
           int foundMatchIndex = 0;
           SubItems->sort_list();
           int nn = 0, len = SubItems->list_length();
           m_sfParamValuesList->InsertColumn(0, wxT("ParamValues"));
           m_sfParamValuesList->SetColumnWidth(0, 300);

           for ( nn=0; nn<len; nn++)  // copy into wx consumable form
           {
               m_sfParamValuesList->InsertItem(nn, SubItems->get_entry(nn) );
               if (specParamNameComp.CompareTo(SubItems->get_entry(nn)) == 0) {
                   foundMatchIndex = nn;
               }
           }
           if ( specParamNameComp )
           {
               m_sfParamValuesList->SetItemState(foundMatchIndex, wxLIST_STATE_SELECTED, wxLIST_STATE_SELECTED);
           }
       }
       delete SubItems;
       SubItems = NULL;
    }

  }
}



void UnisonSpecFinder::OnButtonClick(wxCommandEvent& event)
{
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  wxButton * button = (wxButton*)eventobject;
  if(button && button->IsKindOf(CLASSINFO(wxButton)))
  {
	if(button->GetId() == m_sfApplyButton->GetId())
	{
          ;  // TODO  Will decided when apply is used
	}
  }
}



int ewSpecFinder( wxWindow * parent, const wxString &expr_str, const wxString &value_str, const ExprTypeArray* pTypeArray, const ExprType &expr_type, wxString& specParamValueStr)
{
  SharedMemory::reverse_lock reverseShmLock;
  static const char blank = ' ';
	// create the dialog from UnisonSpecFinder subclass
	UnisonSpecFinder dlg( parent, expr_str, value_str, pTypeArray, expr_type);

    int answer = wxID_CANCEL;
 //   if(dlg.IsReady())
    {
       answer = dlg.ShowModal();
       if (answer  == wxID_OK)
       {
           //update param value: Just pass back the expr not value
           specParamValueStr = (dlg.GetSpecValueText()).BeforeFirst(blank);
       }
    }
	return answer;
}


UnisonFileDialog::UnisonFileDialog(wxWindow * parent,const wxString& message, const wxString& defaultDir,
                                       const wxString& defaultFile,const wxString& wildCard,signed int style,
                                       const wxPoint& pos)
: wxGenericFileDialog(parent, message, defaultDir, defaultFile, wildCard, style, pos)
{
}


void UnisonFileDialog::customize()
{
  int index = getInsertionPoint(GetSizer());
  if(index != wxNOT_FOUND)
  {
    addCustomControls(GetSizer(), index);
  }
}

int UnisonFileDialog::getInsertionPoint(wxSizer * sizer)
{
  if(sizer)
  {
    int index = 0;

    wxSizerItemList childrenList = sizer->GetChildren();
    wxSizerItemList::compatibility_iterator node = childrenList.GetFirst();
    while (node)
    {
      wxSizerItem *item = node->GetData();
      if (item->GetWindow() && item->GetWindow()->IsKindOf(CLASSINFO(wxFileCtrl)))
      {
          return index;
      }
      node = node->GetNext();
      index++;
    }
  }
  return wxNOT_FOUND;
}

ExternalRefFileDialog::ExternalRefFileDialog(wxWindow * parent,const wxString& message, const wxString& defaultDir,
                                       const wxString& defaultFile,const wxString& wildCard,signed int style,
                                       const wxPoint& pos)
: UnisonFileDialog(parent, message, defaultDir, defaultFile, wildCard, style, pos),
  m_autoCompileOff(NULL), m_autoCompileOn(NULL),m_needExtRefOff(NULL),m_needExtRefOn(NULL)
{
  customize();
}
void ExternalRefFileDialog::addCustomControls(wxSizer * sizer, int& index)
{
  int offset=1;
  sizer->InsertSpacer(index+offset, 20);offset++;

  wxPanel * autoCompilePanel = new wxPanel(this, wxID_ANY);
  wxBoxSizer * autoCompileSizer = new wxBoxSizer(wxHORIZONTAL);
  autoCompileSizer->Add( new wxStaticText(autoCompilePanel,  wxID_ANY, wxT("AutoCompilation of Dynamic-Linked Method: ")), wxSizerFlags(0));
  m_autoCompileOff = new wxRadioButton(autoCompilePanel, wxID_ANY, wxT("Off"));
  autoCompileSizer->Add(m_autoCompileOff, wxSizerFlags(1).Expand());
  m_autoCompileOn = new wxRadioButton(autoCompilePanel, wxID_ANY, wxT("On"));
  autoCompileSizer->Add(m_autoCompileOn, wxSizerFlags(1).Expand());
  autoCompilePanel->SetSizer(autoCompileSizer);
  sizer->Insert(index+offset, autoCompilePanel, wxSizerFlags(0).DoubleHorzBorder());offset++;

  wxPanel * needExtRefPanel = new wxPanel(this, wxID_ANY);
  wxBoxSizer * needExtRefSizer = new wxBoxSizer(wxHORIZONTAL);
  needExtRefSizer->Add( new wxStaticText(needExtRefPanel,wxID_ANY,  wxT("Create External Reference: ")), wxSizerFlags(0));
  m_needExtRefOff = new wxRadioButton(needExtRefPanel, wxID_ANY, wxT("Off"));
  needExtRefSizer->Add(m_needExtRefOff, wxSizerFlags(1).Expand());
  m_needExtRefOn = new wxRadioButton(needExtRefPanel, wxID_ANY, wxT("On"));
  needExtRefSizer->Add(m_needExtRefOn, wxSizerFlags(1).Expand());
  m_needExtRefOn->SetValue(true);

  needExtRefPanel->SetSizer(needExtRefSizer);
  sizer->Insert(index+offset, needExtRefPanel, wxSizerFlags(0).DoubleHorzBorder());

  sizer->InsertSpacer(index+offset, 4);offset++;
  sizer->Fit( this );
  sizer->SetSizeHints( this );
}

bool ExternalRefFileDialog::GetAutoCompile()
{
  return m_autoCompileOn->GetValue();
}


bool ExternalRefFileDialog::GetNeedsExtRef()
{
  return m_needExtRefOn->GetValue();
}


void make_version_dialog(IdeFrame *parent)
{
  wxString version_info = "<error getting version info>";

  char* szAboutText = GetVersionString("TestTool");
  if(szAboutText)
  {
      version_info = szAboutText;
      delete[] szAboutText;
  }

  // initialize the class
  wxString gbfString = 	"V{ "
                       "    H{ '";
  gbfString += version_info;
  gbfString +=        "'},1"
                       " <hdiv>+ "
		                   " H{ [_OK_] }"
		                   "} ";

  wxGuiBuilder gbf(gbfString);

  // create the custom dialog box
  wxDialog *bdialog = new wxDialog( parent, wxID_ANY, wxT("TestTool"),
                                            wxDefaultPosition, wxSize(550, 90),
                                            wxDEFAULT_DIALOG_STYLE | wxSTAY_ON_TOP);//  |  wxRESIZE_BORDER );

  if( gbf.Build( bdialog, wxID_ANY)) // build the guibuilder collection
  {
    bdialog->SetSizer(gbf.GetSizer());
    bdialog->Centre();
    SharedMemory::reverse_lock reverseShmLock;
    bdialog->ShowModal();
  }
}


/////////////////////////////////////////////////////////////////////////////////
////////////////////     U N I S O N   M S D I  P A T T E R N   F I N D E R    /////////////////
/////////////////////////////////////////////////////////////////////////////////



IMPLEMENT_CLASS ( MsdiPatternFinder, wxDialog )

BEGIN_EVENT_TABLE(MsdiPatternFinder, wxDialog )
  EVT_LIST_ITEM_SELECTED (wxID_ANY,  MsdiPatternFinder::OnListSelection )
END_EVENT_TABLE()


MsdiPatternFinder::MsdiPatternFinder(wxWindow* parent, EVO_PatSetup *psetup, wxString& seed)
: wxDialog(parent, wxID_ANY, wxT("Pattern and Pattern Label Finder"), wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE|wxRESIZE_BORDER),
  m_psetup_object(psetup),m_patternList(NULL),m_labelList(NULL), m_patternValueText(NULL), m_psetupNameText(NULL)
{
    wxGuiBuilder gbf(
"   V{                                                              "
"       'Parent PatternSetup: not set'.15tl+:m_psetupNameText    "
"       H{                                                          "
"           V{'Pattern'< $1+,2:m_patternList }+,1                   "
"           V{'Pattern Label'< $2+,2:m_labelList }+,1                       "
"       }+,1                                                        "
"       'Selected Pattern or Pattern Label:'.15l+                       "
"       H{[------------------------------]+,1:m_patternValueText}+  "
"       <hdiv>.2tb+                                                 "
"        H{ [_CANCEL_]:m_cancelButton [_OK_]:m_okButton}            "
"      }+,1     "
    );

    m_patternList = new wxListCtrl ( this, wxID_ANY, wxDefaultPosition, wxDefaultSize,
  							                     wxLC_REPORT | wxLC_NO_HEADER | wxLC_SORT_ASCENDING | wxLC_SINGLE_SEL | wxHSCROLL | wxVSCROLL | wxBORDER_SUNKEN,
                                                 wxDefaultValidator, "m_patternList" );

    m_patternList->Connect(m_patternList->GetId(), wxEVT_COMMAND_LIST_ITEM_SELECTED,
                               wxListEventHandler (MsdiPatternFinder::OnListSelection), NULL, this );
    m_patternList->Connect(m_patternList->GetId(), wxEVT_COMMAND_LIST_ITEM_DESELECTED,
                                wxListEventHandler (MsdiPatternFinder::OnListSelection), NULL, this );
    m_patternList->Connect(m_patternList->GetId(), wxEVT_SIZE,
                       wxSizeEventHandler( MsdiPatternFinder::OnSize ), NULL, this);

    m_labelList = new wxListCtrl ( this, wxID_ANY, wxDefaultPosition, wxDefaultSize,
                                               wxLC_REPORT | wxLC_NO_HEADER | wxLC_SINGLE_SEL | wxHSCROLL |  wxVSCROLL | wxBORDER_SUNKEN,
                                               wxDefaultValidator, "m_labelList" );

    m_labelList->Connect(m_labelList->GetId(), wxEVT_COMMAND_LIST_ITEM_SELECTED,
                               wxListEventHandler (MsdiPatternFinder::OnListSelection), NULL, this );
    m_labelList->Connect(m_labelList->GetId(), wxEVT_COMMAND_LIST_ITEM_DESELECTED,
                                wxListEventHandler (MsdiPatternFinder::OnListSelection), NULL, this );
    m_labelList->Connect(m_labelList->GetId(), wxEVT_COMMAND_LIST_ITEM_ACTIVATED,
                                 wxListEventHandler (MsdiPatternFinder::OnListActivated), NULL, this );

    gbf << wxGbWindowStub( 1, m_patternList );  // Subsitute in the pseq List
    gbf << wxGbWindowStub( 2, m_labelList );  // Subsitute in the burst List
    gbf << wxGbTextCtrl(wxT("m_patternValueText"), &m_patternValueText, wxID_ANY);
    gbf << wxGbStaticText(wxT("m_psetupNameText"), &m_psetupNameText, wxID_ANY);

  	if( gbf.Build(this, wxID_ANY))
  	{
        gbf.GetSizer()->Fit(this);
        SetSizer( gbf.GetSizer()); // install sizer into dialog box at declared dialog box size
        SetMinSize ( wxSize(500,375) ); // dlg->GetClientSize() );
        Centre(); // centers the dialog box on the display.
    }

    if(m_patternValueText)
    {
      m_patternValueText->SetWindowStyle(wxTE_PROCESS_ENTER);
      m_patternValueText->Connect(m_patternValueText->GetId(), wxEVT_COMMAND_TEXT_ENTER,
                              wxCommandEventHandler( MsdiPatternFinder::OnTextEnter), NULL, this);
      m_patternValueText->SetFocus();
    }

    // set up the prompt here
    if(m_psetup_object != NULL && UnisonCanAccessSharedMemory())
    {
      SharedMemory::lock shmLock;

      const char * name = m_psetup_object->GetName();
      if(name && *name)
      {
        wxString prompt = wxString::Format(wxT("Choose either a pattern or pattern label from PatternSetup: %s."),
                                           name);
        m_psetupNameText->SetLabel(prompt);
      }
    }


    m_patternList->ClearAll();
    m_patternList->InsertColumn(0, wxT("Patterns"));
    m_patternList->SetColumnWidth(0, 200);

    wxSortedArrayString sorted_patterns;
    GetPatternsFromPatSetup(m_psetup_object, sorted_patterns);

    for(int ii = 0; ii < sorted_patterns.GetCount(); ii++)
    {
      m_patternList->InsertItem(ii, sorted_patterns[ii] );
    }

    signed int item = wxNOT_FOUND;
    wxString patternSeed = seed.BeforeFirst('.');
    if(!patternSeed.IsEmpty())
    {

      item = m_patternList->FindItem(0, patternSeed);
      m_patternValueText->ChangeValue(patternSeed);
      m_patternValueText->SelectAll();
    }

    item = item == wxNOT_FOUND ? 0 : item;
    int mask = wxLIST_STATE_FOCUSED | wxLIST_STATE_SELECTED;
    int state = wxLIST_STATE_FOCUSED | wxLIST_STATE_SELECTED;
    m_patternList->SetItemState(item, state, mask);
    m_patternList->EnsureVisible(item);
    mapDialog(seed);
}

MsdiPatternFinder::~MsdiPatternFinder()
{
}


void MsdiPatternFinder::OnSize(wxSizeEvent& event)
{
  if(event.GetId() == m_patternList->GetId())
  {
    int  used_width = m_patternList->GetSize().GetWidth();
    int scroll_bar = (m_patternList->GetCountPerPage() >= m_patternList->GetItemCount()) ? 2 : 16;
    m_patternList->SetColumnWidth(0, used_width-scroll_bar);
  }
  else if(event.GetId() == m_labelList->GetId())
  {
    int  used_width = m_labelList->GetSize().GetWidth();
    int scroll_bar = (m_labelList->GetCountPerPage() >= m_labelList->GetItemCount()) ? 2 : 16;
    m_labelList->SetColumnWidth(0, used_width-scroll_bar);
  }
  // don't let the others do their thing...
  event.Skip();
}

void MsdiPatternFinder::GetPatternsFromPatSetup (const EVO_PatSetup *psetup, wxSortedArrayString& sorted_patterns)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(psetup == NULL || !UnisonCanAccessSharedMemory() || !tryShmLock) {
    return;
  }
  wxArrayString  patterns;

  int num_pattern_list_rows = psetup -> GetNumPatternListRows ();
  for(int ii = 0; ii < num_pattern_list_rows; ++ii)
  {
      const char *pattern_name = psetup -> GetPatternListRowObjectName (ii);
      // PrintPatternLabels (fout, pattern_name);
      patterns.Add(pattern_name);
  }

  sorted_patterns = patterns;
  sorted_patterns.Sort();
}
// use for single selection lists
wxString GetSelectedItem(wxListCtrl* alist)
{
  signed int item = -1;
  for(;;)
  {
    item = alist->GetNextItem(item, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
    if(item == -1 || item == alist->GetItemCount()){
      break;
    }
    return alist->GetItemText(item); // we've got a selection
  }
  return wxEmptyString;

}

void MsdiPatternFinder::GetPatternLabels(wxString& selected_pattern, wxArrayString& labels)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(selected_pattern.IsEmpty() || !UnisonCanAccessSharedMemory() || !tryShmLock) {
    return;
  }

	EVO_TIPattern *ti_pat = (EVO_TIPattern *)TR_FindSymbol (selected_pattern.c_str(), EV_TI_PATTERN);
	if (ti_pat != NULL && ti_pat -> GetGenericPatternFlag () == true)
  {
    PatternLV *pat_lv = ti_pat -> GetGenericPatternLVI ();
    if(pat_lv != NULL)
    {
      //fprintf (fout, "Pattern: %s\n", EV_NS(pattern_name));
      int num_labels = pat_lv -> GetNumLabels ();
      for(int ii = 0; ii < num_labels; ++ii)
      {
        const char *label_name = pat_lv -> GetLabelName (ii);
        if(label_name != NULL)
        {
        //  if(ii == 0)
        //    fprintf (fout, "  contains %d labels\n", num_labels);
          labels.Add(label_name);
         // fprintf (fout, "    %d: %s\n", ii, label_name);
        }
      }
    }
  }
}

void MsdiPatternFinder::mapDialog(const wxString& seed)
{
  m_labelList->ClearAll();
  m_labelList->InsertColumn(0, wxT("Pattern Labels"));
  m_labelList->SetColumnWidth(0, m_patternList->GetColumnWidth(0));

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(m_psetup_object == NULL || !UnisonCanAccessSharedMemory() || !tryShmLock) {return;}

  wxString selected_pattern = GetSelectedItem(m_patternList);

  // fill in the pattern's labels
  if(!selected_pattern.IsEmpty())
  {
    wxArrayString labels;
    GetPatternLabels(selected_pattern, labels);

    for(int ii = 0; ii < labels.GetCount(); ii++)
    {
      m_labelList->InsertItem(ii, labels[ii] );
    }
  }


  signed int item = wxNOT_FOUND;
  wxString labelSeed = seed.AfterFirst('.');
  if(!labelSeed.IsEmpty())
  {
    item = m_labelList->FindItem(0, labelSeed);

    m_patternValueText->ChangeValue(seed);
    m_patternValueText->SelectAll();

    if(item != wxNOT_FOUND )
    {
      int mask = wxLIST_STATE_FOCUSED | wxLIST_STATE_SELECTED;
      int state = wxLIST_STATE_FOCUSED | wxLIST_STATE_SELECTED;
      m_labelList->SetItemState(item, state, mask);
      m_labelList->EnsureVisible(item);
    }
  }
}

void MsdiPatternFinder::OnListActivated(wxListEvent& event)
{
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  wxListCtrl *lctrl = (wxListCtrl *)eventobject;

  // if this is the pattern burst list, then update the threadlist
  if(lctrl && lctrl->GetId() == m_labelList->GetId() )
  {
    // just tell the dialog to close, nothing else needs to be done here
     EndModal(wxID_OK);
  }
}

void MsdiPatternFinder::OnListSelection(wxListEvent& event)
{
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  wxListCtrl *lctrl = (wxListCtrl *)eventobject;

  // if this is the pattern burst list, then update the threadlist
  if(lctrl && lctrl->GetId() == m_patternList->GetId())
  {
      mapDialog();
      m_patternList->RefreshItems(0, m_patternList->GetItemCount() -1);
  }
  else if(lctrl && lctrl->GetId() == m_labelList->GetId() )
  {
     m_labelList->RefreshItems(0, m_labelList->GetItemCount() -1);
  }

  wxString selected_pattern = GetSelectedItem(m_patternList);
  wxString selected_label = GetSelectedItem(m_labelList);

  wxString selectionString = selected_pattern;
  if(!selected_label.IsEmpty())
  {
    selectionString += wxT(".");
    selectionString += selected_label;
  }
  m_patternValueText->SetValue(selectionString);
}

void MsdiPatternFinder::OnTextEnter(wxCommandEvent& event)
{
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  if(eventobject && eventobject->IsKindOf(CLASSINFO(wxTextCtrl)))
  {
    // just tell the dialog to close, nothing else needs to be done here
    EndModal(wxID_OK);
  }
}




/////////////////////////////////////////////////////////////////////////////////
///////////////////////////   RFFOCUSFREQUENCY SUPPORT     //////////////////////
/////////////////////////////////////////////////////////////////////////////////

/* XPM */
static const char *ff_record_on_icon[]={
"40 40 31 1",
". c None",
"q c #000000",
"d c #009933",
"A c #0b0c0c",
"s c #161818",
"t c #222424",
"o c #2e3131",
"x c #393d3d",
"v c #454a49",
"w c #515656",
"r c #5c6362",
"z c #686f6e",
"p c #737b7b",
"y c #7f8887",
"n c #8b9494",
"u c #96a1a0",
"e c #987a55",
"B c #a2adac",
"h c #a6604b",
"g c #aa5947",
"C c #adbab9",
"j c #b34840",
"b c #b8403d",
"a c #b88381",
"m c #b98381",
"c c #b9a4a3",
"k c #b9a5a3",
"# c #b9adab",
"l c #b9adac",
"f c #b9b5b4",
"i c #b9b6b4",
"..............#abbbbbba#................",
"............cbbbbbbbbbbbbc..............",
"...........bbbbbbbbbbbbbbbb.............",
"..........bbbbbbbbbbbbbbbbbb............",
".........bbbbbbbbdebbbbbbbbbb...........",
"........fbbbbbbbbdddgbbbbbbbbf..........",
"........bbbbbbbbbdddddgbbbbbbb..........",
"........bbbbbbbbbdddddddbbbbbb..........",
"........bbbbbbbbbddddddddbbbbb..........",
"........bbbbbbbbbdddddddbbbbbb..........",
"........bbbbbbbbbdddddbbbbbbbb..........",
"........bbbbbbbbbdddhbbbbbbbbb..........",
"........ibbbbbbbbdjbbbbbbbbbbi..........",
".........bbbbbbbbbbbbbbbbbbbb...........",
"..........bbbbbbbbbbbbbbbbbb............",
"...........bbbbbbbbbbbbbbbb.............",
"............kbbbbbbbbbbbbk..............",
"..............lmbbbbbbml................",
"........................................",
"........................................",
"........................................",
"........................................",
"..................................n.....",
".oooop...........................nqr....",
".qsrtqp..........................nqr....",
".qo.nqr.uvor...vor..woxy..ozvp.vowqr....",
".qtnoq..AtwqrBAArw.tAwoqy.qAtptAwtqr....",
".qqqq..zqvrsozqp..uqw.Cqo.qv.uqw.nqr....",
".qo.At.rqvrrprqn..nqr..qo.qr.nqr.nqr....",
".qo.pqrnqonp.nqtnp.Asywqz.qr..qsnxqr....",
".qo..oq.rAqs..pAqv.utqAw..qr..pAAvqr....",
"........................................",
"........................................",
"..............woxy.popxou...............",
".............tAwoqyrqtwqs...............",
".............qw..qorqn.oq...............",
".............qr..qorqn.oq...............",
".............Asywqzrqn.oq...............",
"..............tqAw.rqn.oq...............",
"........................................"};


/* XPM */
static const char *ff_record_off_icon[]={
"40 40 150 2",
"Qt c None",
".m c #000000",
".e c #010101",
".d c #010202",
".M c #020202",
".E c #020303",
".7 c #030303",
".l c #040404",
".n c #050505",
".r c #050606",
"#l c #060606",
".z c #070707",
"#E c #070808",
"#k c #090909",
".c c #090a0a",
"#n c #0a0a0a",
"#W c #0b0b0b",
".f c #0b0c0c",
".s c #0c0c0c",
"#Z c #0d0d0d",
"#g c #0e0e0e",
"#G c #0f0f0f",
"#b c #101010",
"#5 c #101111",
".X c #111111",
"#p c #141616",
".L c #151515",
"ad c #151616",
"#N c #161818",
".F c #171717",
"#v c #171919",
".5 c #181818",
".b c #191b1b",
".4 c #1a1a1a",
"#c c #1b1b1b",
"#R c #1b1d1d",
"#6 c #1d1d1d",
".P c #1d1f1f",
"#s c #1e1e1e",
".g c #1e2020",
"ah c #1e2120",
".y c #1f1f1f",
"ag c #202020",
"#L c #212121",
"am c #222424",
".t c #232323",
".k c #242727",
".D c #272a2a",
"#y c #282828",
"#Q c #292929",
".Y c #292c2c",
"#u c #2b2b2b",
"#O c #2c2c2c",
".W c #2d2d2d",
"#m c #2e2e2e",
"aj c #2e3131",
".8 c #303030",
"aa c #313131",
".x c #323232",
".Q c #333333",
"af c #353535",
".q c #363a3a",
".u c #373737",
"ao c #393d3d",
".K c #3c3c3c",
"#P c #3e3e3e",
".G c #3f3f3f",
".0 c #414545",
"#r c #424242",
"#f c #424746",
"#M c #434343",
".A c #434747",
".a c #434848",
"#D c #444444",
"#z c #454545",
"aq c #454a49",
".6 c #464b4a",
"#S c #474c4c",
".v c #484848",
".h c #484d4c",
"#w c #494949",
".3 c #4b4b4b",
"#K c #4d4d4d",
"#d c #4e4e4e",
"#4 c #4e5353",
"#o c #4e5453",
".H c #4f4f4f",
".V c #505050",
".w c #515151",
"ar c #515656",
"a# c #525252",
"#a c #535353",
"#X c #535959",
"#t c #555555",
"#V c #595959",
"#F c #5c5c5c",
"al c #5c6362",
"#T c #606060",
"as c #686f6e",
".U c #6c6c6c",
"#C c #6d6d6d",
"ae c #6e6e6e",
"#j c #727272",
"ak c #737b7b",
"#H c #767676",
"ac c #7e8787",
"a. c #7f7f7f",
"an c #7f8887",
".j c #818a8a",
".I c #848484",
".o c #858f8e",
"#3 c #8a8a8a",
"#7 c #8b8b8b",
"ai c #8b9494",
".# c #919b9b",
".i c #949e9e",
"ap c #96a1a0",
"#Y c #98a3a2",
"#e c #99a4a3",
"#0 c #9b9b9b",
".p c #9da8a7",
"#x c #9e9e9e",
"#2 c #9f9f9f",
".B c #a2adac",
".C c #a4afaf",
".9 c #a7a7a7",
".J c #aaaaaa",
".O c #aab6b5",
".N c #abb7b6",
"#U c #acacac",
"at c #adbab9",
".Z c #afbbba",
".1 c #b0b0b0",
"ab c #b0bcbb",
".R c #b2b2b2",
"#h c #b3bcb3",
"#i c #b5b5b5",
"## c #b8b8b8",
"#J c #bbbbbb",
"#q c #bfbfbf",
"#B c #c0c0c0",
"#9 c #c1c1c1",
"#A c #c5c5c5",
".T c #c6c6c6",
".2 c #c7c7c7",
"#I c #c8c8c8",
"#8 c #cacaca",
"#1 c #cacbca",
"#. c #cccccc",
".S c #cecece",
"QtQtQtQtQtQtQtQtQtQtQtQtQt.#.a.b.c.d.e.d.f.g.h.iQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQtQtQtQtQtQt.j.k.l.m.m.m.m.m.m.m.m.m.n.k.oQtQtQtQtQtQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQtQtQtQt.p.q.r.e.e.s.t.u.v.w.v.x.y.s.e.e.z.A.BQtQtQtQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQtQtQt.C.D.E.e.F.G.H.I.J.I.w.w.w.w.H.K.L.M.E.D.NQtQtQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQtQt.O.P.m.z.Q.H.w.w.R.S.T.U.w.w.w.V.W.z.X.l.m.Y.ZQtQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQtQt.0.m.M.u.w.w.w.w.1.S.S.2.U.w.3.4.e.e.5.x.M.M.6QtQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQt.i.7.m.8.w.w.w.w.w.9#.#..S###a#b.m.e#c#d.V.W.m.7#eQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQt#f.M#g.w.w.w.w.w.w.9.S#h#i#j#k.e#l#m.H.w.w.w#n.M#oQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQt#p.M#m.w.w.w.w.w.w.9.S#q#r.M.e#s#t.w.w.w.w.w#u.M#vQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQt.d.e#w.w.w.w.w.w.w.9#x#y.e.M#z#A#B#C.w.w.w.w#D.e#EQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQt.m.m.w.w.w.w.w.w.V#F#n.M#G#H#I.S.S#J.w.w.w.w#K.e.7QtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQt.d.m.v.w.w.w.w.3.4.M.e#L#x.S.S.S.S.S.w.w.w.w#M.e#EQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQt#N.M#O.w.w.w#P#b.m.M#z.T.S.S.S.S.S.w.w.w.w.w#Q.M#RQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQt#S.M#g.w.V.W.l.e#l#T#I.S.S.S.S#U#V.w.w.w.w.w#W.M#XQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQt#Y.l.e#O.4.e.m#Z#P#0.S.S.S#1#2#F.w.w.w.w.V#Q.m.l.pQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQtQt.0.m.m.m.e#c#d.w.I.S.S#.#3.w.w.w.w.w.w.x.M.m#4QtQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQtQt.O#5.m.e#6#K.w.w#7#8#9a.a#.w.w.w.w.Haa.l.m.YabQtQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQtQtQtacad.M.e.F.G.Hae#7ae.w.w.w.w.H.K.L.M.E.D.NQtQtQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQtQtQtQt.p.q.r.e.e.s.taf.v.w.vaaag.s.e.e.z.A.BQtQtQtQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQtQtQtQtQtQt.j.k.7.m.m.m.m.m.m.m.m.m.l.k.oQtQtQtQtQtQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQtQtQtQtQtQtQtQt.#.h.b#k.d.e.d.fah.h.#QtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtai.BQtQtQtQtQt",
"ajajajajakQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtai.malQtQtQtQtQt",
".m#Nalam.makQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtai.malQtQtQtQtQt",
".majQtai.malQtanaoajanQtQtanaoajanQtapaqajaqapQtakajakaoapQtaqajar.malQtQtQtQtQt",
".mamaiaj.m.Ban.maoao.maian.mamalas.B.f#Nal#N.f.Bal.m.fajapam.faram.malQtQtQtQtQt",
".m.m.m.mapQtao.malal.malao.m.BQtQtas.manQtan.malal.makQtap.marQtai.malQtQtQtQtQt",
".maj.B.famQtaj.malalalaiaj.mQtQtQtal.maiQtai.malal.maiQtai.malQtai.malQtQtQtQtQt",
".majQtak.malal.marQtQtQtal.maqaianap.majaiaj.mapal.maiQtat.m#Naiao.malQtQtQtQtQt",
".majQtQtaj.mQtaq.m.mamQtQtar.m.makQtak#N.m#NakQtal.maiQtQtak.f.faq.malQtQtQtQtQt",
"QtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtaiQtQtQtaiQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtan.m.malQt.f.majQtQtQtQtQtQtQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtaj.mQtQtal.manQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQtQtQtQtQtQtasajajasQtar.f.majar#N.mamakQtQtQtQtQtQtQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQtQtQtQtQtar.maqaq.marak#N.malakaj.maqaiQtQtQtQtQtQtQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQtQtQtQtQt.famQtQtam.mQtaj.mQtQtal.maiQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQtQtQtQtQt.majQtQtaj.mQtaj.mQtQtal.maiQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQtQtQtQtQtao.makak.maoQtaj.mQtQtal.maiQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQt",
"QtQtQtQtQtQtQtQtQtQtQtao.m.maoQtQtaj.mQtQtal.maiQtQtQtQtQtQtQtQtQtQtQtQtQtQtQtQt"};

/* XPM */
static const char *sort_asc_xpm[] = {
/* columns rows colors chars-per-pixel */
"16 16 2 1",
". c #ACA899",
"  c #FF0000",
/* pixels */
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"        .       ",
"       ...      ",
"      .....     ",
"     .......    ",
"    .........   ",
"                ",
"                ",
"                ",
"                ",
"                "

};

/* XPM */
static const char *sort_desc_xpm[] = {
/* columns rows colors chars-per-pixel */
"16 16 2 1",
". c #ACA899",
"  c #FF0000",
/* pixels */
"                ",
"                ",
"                ",
"                ",
"                ",
"                ",
"    .........   ",
"     .......    ",
"      .....     ",
"       ...      ",
"        .       ",
"                ",
"                ",
"                ",
"                ",
"                "

};
bool sortAsc;
int currentColumnSorted;

bool comparePorts(const RFFocusFreqRecord *src, const RFFocusFreqRecord *dest)
{

    if (src == NULL || dest == NULL)
        return false;
    if (sortAsc)
        return  (((src->port - dest->port) >= 0) ? false : true);
    return  (((src->port - dest->port) <= 0) ? false : true);
}

bool compareOptPorts(const RFFocusFreqRecord *src, const RFFocusFreqRecord *dest)
{
    if (src == NULL || dest == NULL)
        return false;
    if (sortAsc)
        return (((src->optPort - dest->optPort) >= 0) ? false : true);
    return (((src->optPort - dest->optPort) <= 0) ? false : true);
}

bool compareFrequencies(const RFFocusFreqRecord *src, const RFFocusFreqRecord *dest)
{
    if (src == NULL || dest == NULL)
        return false;
    if (sortAsc)
        return  (((src->frequency - dest->frequency) >= 0) ? false : true);
    return (((src->frequency - dest->frequency) <= 0) ? false : true);
}

bool compareModes(const RFFocusFreqRecord *src, const RFFocusFreqRecord *dest)
{
    if (src == NULL || dest == NULL)
        return false;
    wxString srcStr = src->columnStr[MODE_COLUMN];
    wxString destStr = dest->columnStr[MODE_COLUMN];

    if (sortAsc)
        return (((srcStr.Cmp(destStr)) >= 0) ? false : true);
    return (((srcStr.Cmp(destStr)) <= 0) ? false : true);
}


IMPLEMENT_CLASS( RFFocusFreqListCtrl, wxListCtrl )
BEGIN_EVENT_TABLE ( RFFocusFreqListCtrl, wxListCtrl )
EVT_LIST_COL_CLICK(wxID_ANY, RFFocusFreqListCtrl::OnColumnClick)
END_EVENT_TABLE ()

RFFocusFreqListCtrl::RFFocusFreqListCtrl(wxWindow *parent,const wxWindowID id,const wxPoint& pos,
                      const wxSize& size,signed int style, const wxValidator &validator, const wxString &name)
: wxListCtrl (parent, id, pos, size, style, validator, name)
{
    sortAsc = true;
    currentColumnSorted = PORT_COLUMN;
    m_ffRecordList.clear();
    m_imageList.Add(wxBitmap(sort_asc_xpm), wxColor(255,0,0));
    m_imageList.Add(wxBitmap(sort_desc_xpm), wxColor(255,0,0));

    SetImageList(&m_imageList, wxIMAGE_LIST_SMALL);
    Connect(wxEVT_COMMAND_LIST_COL_CLICK,
            wxListEventHandler(RFFocusFreqListCtrl::OnColumnClick), NULL, this);

    BuildHeader();

}



RFFocusFreqListCtrl::~RFFocusFreqListCtrl()
{
    ClearList();
    ClearListData();
}



void RFFocusFreqListCtrl::ClearListData()
{
    for (int i = 0; i < m_ffRecordList.size(); i++)
    {
        RFFocusFreqRecord *data = m_ffRecordList[i];
        delete data;
    }
    m_ffRecordList.clear();

}


void RFFocusFreqListCtrl::Cleanup(bool resetSort)
{
    ClearListData();
    ClearList();
    //DoRefresh();
    if (resetSort) {
        SetColumnImage(currentColumnSorted, -1);
        sortAsc = true;
        currentColumnSorted = PORT_COLUMN;
        SetColumnImage(currentColumnSorted, 0);
    }
}


void RFFocusFreqListCtrl::FillFocusFrequencyList()
{
   // Retrieve the current object from test
   UTL_FocusFrequencies *m_ffObject = EV_CURTP->GetFocusFrequencyObject();
   if (!m_ffObject)
       return;

   Cleanup(false);
   // Query the current number of recording ff datas
   int numFFRecords = m_ffObject->GetNumberOfFocusFreqData();
   wxString tmpBuf;
   // Fill up the local m_ffRecordList with the retrieval information
   for (int i = 0; i < numFFRecords; i++)
   {
       UTL_FocusFreqData *src = m_ffObject->GetFocusFreqData(i);
       RFFocusFreqRecord *data = new RFFocusFreqRecord;
       data->port = src->GetPort();
       tmpBuf.Printf("%5d", data->port);
       data->columnStr.Add(tmpBuf);
       data->optPort = src->GetOptionalPort();
       tmpBuf.Printf("%5d", data->optPort);
       data->columnStr.Add(tmpBuf);
       data->frequency = src->GetFrequency();
       tmpBuf.Printf("%25.19sHz", f2eng(data->frequency, 16));
       data->columnStr.Add(tmpBuf);
       tmpBuf.Printf("%s", src->GetMode());
       data->columnStr.Add(tmpBuf);
       m_ffRecordList.push_back(data);
   }
  // if there are data, then sort them in asc order based on PORT
  if (m_ffRecordList.size() > 0) {
      Sort(currentColumnSorted);
  }
  // transfer data from m_ffRecordList to display list
  Reload();
}


void RFFocusFreqListCtrl::SetColumnImage(int col, int image)
{
    wxListItem item;
    item.SetMask(wxLIST_MASK_IMAGE);
    item.SetImage(image);
    SetColumn(col, item);
}


void RFFocusFreqListCtrl::Sort(int col)
{
    switch (col) {
    case PORT_COLUMN:
        sort(m_ffRecordList.begin(), m_ffRecordList.end(), comparePorts);
        break;
    case OPTPORT_COLUMN:
        sort(m_ffRecordList.begin(), m_ffRecordList.end(), compareOptPorts);
        break;
    case FREQUENCY_COLUMN:
        sort(m_ffRecordList.begin(), m_ffRecordList.end(), compareFrequencies);
        break;
    case MODE_COLUMN:
        sort(m_ffRecordList.begin(), m_ffRecordList.end(), compareModes);
        break;
    default:
        return;
    }
}
// Handle sort based on indicated column
void RFFocusFreqListCtrl::OnColumnClick(wxListEvent& event)
{
    SetColumnImage(currentColumnSorted, -1);
    int col = event.GetColumn();
    if (col == currentColumnSorted)
        sortAsc = !sortAsc;
    else
        sortAsc = true;
    currentColumnSorted = col;
    Sort(col);
    SetColumnImage(currentColumnSorted, sortAsc ? 0 : 1);
    DoRefresh();
}


wxString RFFocusFreqListCtrl::OnGetItemText(long item, long column) const
{
        if( item < 0 ) return(wxEmptyString);
        if( !m_ffRecordList.size())     return(wxEmptyString);

        RFFocusFreqRecord *data = m_ffRecordList.at(item);
        if (column >= PORT_COLUMN && column < MAX_FFLIST_COLUMN)
            return(data->columnStr[column]);
        return wxEmptyString;
}

void RFFocusFreqListCtrl::BuildHeader()
{
    // Retrieve the current object from test
    UTL_FocusFrequencies *m_ffObject = EV_CURTP->GetFocusFrequencyObject();
    if (!m_ffObject)
        return;

    // Build header
    wxListItem litem;
    //signed int item = 0;
    char **FFListHeader = m_ffObject->GetHeaderStringArray();
    for (int i = PORT_COLUMN; i < MAX_FFLIST_COLUMN; i++) {
        litem.SetId(i);
        litem.SetText(FFListHeader[i]);
        litem.SetWidth(FFListSize[i]);
        if (i == currentColumnSorted)
            litem.SetImage(sortAsc ? 0 : 1);
        else
            litem.SetImage(-1);
        /*item =*/ InsertColumn(i, litem);
    }
}


// update header and display the list with the data from m_ffRecordList
void RFFocusFreqListCtrl::Reload()
{
    SetItemCount(m_ffRecordList.size());    // since we are wxLC_VIRTUAL, we need to update this manually.
    // Fill up listCtrl
    int num_items = m_ffRecordList.size();
    signed int item = 0;
    for (unsigned int i = 0; i < num_items; i++) {
        RFFocusFreqRecord *data = m_ffRecordList.at(i);
        item = InsertItem(item, data->columnStr[PORT_COLUMN]);
        for (int j = OPTPORT_COLUMN; j < MAX_FFLIST_COLUMN; j++) {
            SetItem(item, j, data->columnStr[j]);
        }
    }
}
  /// tells the list to refresh its display
void RFFocusFreqListCtrl::DoRefresh()
{
    RefreshItems(0, m_ffRecordList.size());
}


void RFFocusFreqListCtrl::ClearList()
{
    DeleteAllItems();
    SetItemCount(0);

}


IMPLEMENT_CLASS ( RFFocusFrequencyDlg, wxDialog )

BEGIN_EVENT_TABLE(RFFocusFrequencyDlg, wxDialog )
    EVT_CLOSE(RFFocusFrequencyDlg::OnClose)
    EVT_SIZE(RFFocusFrequencyDlg::OnSize)
END_EVENT_TABLE()


RFFocusFrequencyDlg::~RFFocusFrequencyDlg()
{
    if (m_recordOnBmp)
    {
        delete m_recordOnBmp;
        m_recordOnBmp = nullptr;
    }
    if (m_recordOffBmp)
    {
        delete m_recordOffBmp;
        m_recordOffBmp = nullptr;
    }
    if (m_recordStatus)
    {
        delete m_recordStatus;
        m_recordStatus = nullptr;
    }
    if (m_ffList)
    {
        delete m_ffList;
        m_ffList = nullptr;
    }
}

RFFocusFrequencyDlg::RFFocusFrequencyDlg(wxWindow *parent ) :
 wxDialog(parent, wxID_ANY, wxT("Record Focus Frequencies"), wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE|wxRESIZE_BORDER),
 m_recordStatus(NULL), m_statusText(NULL), m_fileNameText(NULL), m_ffList(NULL), m_suffixFileNameText(NULL),
 m_recordButton(NULL), m_saveButton(NULL), m_cancelButton(NULL)
{
  wxGuiBuilder gbf(
             " V{%w<"
             " H'Status'{$1,1:m_recordStatus 'Click <Record> or press <Enter> to enable recording...',7:statusText}+"
             " $2+,1:m_ffList"
             " H{'FileName:'[------------------]+,2:fileNameText'_RFCALCFG.csv':suffixFileNameText}+"
             " <hdiv>+"
             " H{ ['Record']:recordButton ['Save']:saveButton [_CANCEL_]:cancelButton }"
             " }+,2"
             );

  m_recordOnBmp = new wxBitmap(ff_record_on_icon); // recordOn_xpm);
  m_recordOffBmp = new wxBitmap(ff_record_off_icon); // recordOff_xpm);
  m_recordStatus = new wxStaticBitmap(this,  wxID_ANY, *m_recordOffBmp, wxDefaultPosition, wxSize(40,40));

  m_ffList = new RFFocusFreqListCtrl( this, wxID_ANY, wxDefaultPosition, wxDefaultSize,
                      wxLC_REPORT | wxLC_VIRTUAL | wxLC_SORT_ASCENDING | wxLC_SINGLE_SEL | wxHSCROLL | wxVSCROLL | wxBORDER_SUNKEN,
                      wxDefaultValidator, "ffList" );

  gbf << wxGbWindowStub(1, m_recordStatus);
  gbf << wxGbStaticText(wxT("statusText"), &m_statusText);
  gbf << wxGbWindowStub(2, m_ffList );
  gbf << wxGbTextCtrl(wxT("fileNameText"), &m_fileNameText);
  gbf << wxGbStaticText(wxT("suffixFileNameText"), &m_suffixFileNameText);
  gbf << wxGbButton(wxT("recordButton"), &m_recordButton);
  gbf << wxGbButton(wxT("saveButton"), &m_saveButton);
  gbf << wxGbButton(wxT("cancelButton"), &m_cancelButton);


  if( gbf.Build(this, wxID_ANY))
  {
    SetSizerAndFit(gbf.GetSizer());
    SetMinSize ( wxSize(680,500) );
    Centre();
  }
  if (m_recordStatus) {
      m_recordStatus->Enable(true);
  }
  if (m_recordButton) {
      m_recordButton->Connect(m_recordButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                           wxCommandEventHandler( RFFocusFrequencyDlg::OnRecord), NULL, this);
      m_recordButton->Enable(true);  // for now
      m_recordButton->SetToolTip(wxT("Enable recording of rf frequencies"));
  }
  if (m_saveButton) {
      m_saveButton->Connect(m_saveButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                            wxCommandEventHandler( RFFocusFrequencyDlg::OnSave), NULL, this);
      m_saveButton->Enable(false);  // for now
      m_saveButton->SetToolTip(wxT("Save file and close window"));
  }
  if (m_cancelButton) {
      m_cancelButton->Connect(m_cancelButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                            wxCommandEventHandler( RFFocusFrequencyDlg::OnCancel), NULL, this);
      m_cancelButton->Enable(true);
      m_cancelButton->SetToolTip(wxT("Close window without saving"));
  }

  if ( UnisonCanAccessSharedMemory() )
  {
    SharedMemory::lock shmLock;
    wxString programName;
    programName.Printf("%s_%s", EV_CURTP->GetProgName(), EV_CURTP->GetActiveLoadboard()->GetName());
    if (m_fileNameText) {
        m_fileNameText->AppendText(programName);
        m_fileNameText->SetInsertionPointEnd();
        m_fileNameText->SetFocus();
        m_fileNameText->SetWindowStyle(wxTE_PROCESS_ENTER | wxTE_RIGHT);
        m_fileNameText->SetToolTip(wxT("File will be saved in your program directory"));

        m_fileNameText->Connect(m_fileNameText->GetId(), wxEVT_COMMAND_TEXT_ENTER,
                         wxCommandEventHandler(RFFocusFrequencyDlg::OnRecord), NULL, this);
        m_fileNameText->Connect(m_fileNameText->GetId(), wxEVT_KILL_FOCUS,
                         wxCommandEventHandler(RFFocusFrequencyDlg::OnKillFocus), NULL, this);
        m_fileNameText->Connect(m_fileNameText->GetId(), wxEVT_SET_FOCUS,
                         wxCommandEventHandler(RFFocusFrequencyDlg::OnSetFocus), NULL, this);
    }
  }
  BuildStatusMessages();
  FillFocusFrequencyList();


}


void RFFocusFrequencyDlg::SetStatus(STATUS_ID id)
{
    if (m_statusText) {
        m_statusText->SetLabel(m_statusMsgStr[id]);
    }
}
void RFFocusFrequencyDlg::BuildStatusMessages()
{

    static const char* statusMessage[5] = {
        "Click <Record> or press <Enter> to enable recording...",
        "Record mode ON.  Run your test program to capture rf frequencies...",
        "Recording in progress...",
        "Collected rf frequencies.  Re-run to continue capturing, or [Save] to create file and close",
        "Save rf frequencies in progress ..."
    };

    for (int i = 0; i < 5; i++) {
        wxString tmpBuf(statusMessage[i]);
        m_statusMsgStr.Add(tmpBuf);
    }
    SetStatus(STATUS_RECORD_OFF);
}

/// returns the text that is in the selection text field plus static suffix fileName
wxString RFFocusFrequencyDlg::GetFileNameText() const
{
  wxString fileNameStr("");
  std::string progDir = EV_CURTP->GetDir();
  if (!progDir.empty()) {
     size_t found = progDir.find_last_of("/\\");
     if (found) {
        fileNameStr += progDir.substr(0, found);
        fileNameStr += "/";
     }
  }
  fileNameStr += m_fileNameText->GetValue();
  fileNameStr += m_suffixFileNameText->GetLabelText();

  return fileNameStr;
}


void RFFocusFrequencyDlg::OnSave(wxCommandEvent& event)
{
   wxString fileName = GetFileNameText();
   SetStatus(STATUS_SAVE);
   UTL_FocusFrequencies *ffObj = EV_CURTP->GetFocusFrequencyObject();
   if (ffObj)
       ffObj->SaveFocusFreqFile(fileName.ToAscii());

   if (m_ffList) {
       m_ffList->Cleanup();
   }
   SetStatus(STATUS_RECORD_OFF);
   m_saveButton->Enable(false);

   Show(false);
}


void RFFocusFrequencyDlg::OnRecord(wxCommandEvent& event)
{
   UTL_FocusFrequencies *ffObj = EV_CURTP->GetFocusFrequencyObject();
   if (ffObj) {
       ffObj->PrepareToRecord();
   }
   SetStatus(STATUS_PREPARE_RECORD);
   m_recordStatus->SetBitmap(*m_recordOnBmp);
   m_recordButton->Enable(false);
   m_fileNameText->SetInsertionPoint(m_fileNameText->GetLastPosition());
}


void RFFocusFrequencyDlg::OnCancel(wxCommandEvent& event)
{
    Cleanup();
}


void RFFocusFrequencyDlg::OnClose(wxCloseEvent& event)
{
    Cleanup();
}


void RFFocusFrequencyDlg::OnSize(wxSizeEvent& event)
{
    event.Skip();
    if (m_ffList)
        m_ffList->Refresh();

}

void RFFocusFrequencyDlg::OnKillFocus(wxCommandEvent &e)
{
    m_fileNameText->SetInsertionPoint(m_fileNameText->GetLastPosition());

}


void RFFocusFrequencyDlg::OnSetFocus(wxCommandEvent &e)
{
    m_fileNameText->SetInsertionPointEnd();
    m_fileNameText->SelectAll();
    m_fileNameText->SetFocus();
}

void RFFocusFrequencyDlg::Cleanup()
{
    UTL_FocusFrequencies *ffObj = EV_CURTP->GetFocusFrequencyObject();
    if (ffObj)
        ffObj->TerminateRecording();
    m_recordStatus->SetBitmap(*m_recordOffBmp);
    SetStatus(STATUS_RECORD_OFF);
    m_saveButton->Enable(false);
    m_recordButton->Enable(true);
    m_fileNameText->SetFocus();
    if (m_ffList)
        m_ffList->Cleanup();
    Show(false);
}


void RFFocusFrequencyDlg::FillFocusFrequencyList()
{
    if (m_ffList)
        m_ffList->FillFocusFrequencyList();
}


void RFFocusFrequencyDlg::UpdateAfterTestDone()
{
    UTL_FocusFrequencies *ffObj = EV_CURTP->GetFocusFrequencyObject();
    if (ffObj) {
        if (ffObj->AmIRecording() == true)
        {
            FillFocusFrequencyList();
            m_saveButton->Enable(true);
            SetStatus(STATUS_RECORD_DONE);
        }
    }
}

void RFFocusFrequencyDlg::UpdateStartTest()
{
    UTL_FocusFrequencies *ffObj = EV_CURTP->GetFocusFrequencyObject();
    if (ffObj) {
        if (ffObj->AmIRecording() == true)
            SetStatus(STATUS_RECORD_ON);
    }
}




// ------------------------------------------------------------------------------
IMPLEMENT_CLASS( DSPFreqListCtrl, wxListCtrl )
BEGIN_EVENT_TABLE ( DSPFreqListCtrl, wxListCtrl )
    EVT_LIST_ITEM_SELECTED(wxID_ANY, DSPFreqListCtrl::OnRowClick)
END_EVENT_TABLE ()

DSPFreqListCtrl::DSPFreqListCtrl(wxWindow *parent,
                                 wxWindowID id,
                                 const wxPoint& pos,
                                 const wxSize& size,
                                 int style, 
                                 const wxValidator &validator, 
                                 const wxString &name,
                                 wxTextCtrl *textCtrl)
    : wxListCtrl (parent, id, pos, size, style, validator, name)
    , m_textDisplay(textCtrl)
    , m_resyncCount(0)
{
    sortAsc = true;
    currentColumnSorted = PORT_COLUMN;
    m_ffRecordList.clear();
    m_imageList.Add(wxBitmap(sort_asc_xpm),  wxColor(255,0,0));
    m_imageList.Add(wxBitmap(sort_desc_xpm), wxColor(255,0,0));

    SetImageList(&m_imageList, wxIMAGE_LIST_SMALL);
    
    // Build columns
    int ii = 0;
    InsertColumn ( ii++, "Resync",            wxLIST_FORMAT_CENTER, 60);
    InsertColumn ( ii++, "Sync Group",        wxLIST_FORMAT_CENTER, 90);
    InsertColumn ( ii++, "RF Setup",          wxLIST_FORMAT_CENTER, 90);
    InsertColumn ( ii++, "Type",              wxLIST_FORMAT_CENTER, 65);
    InsertColumn ( ii++, "RF Freq (MHz)",     wxLIST_FORMAT_CENTER, 115);
    InsertColumn ( ii++, "Conv Rate (MHz)",   wxLIST_FORMAT_CENTER, 125);
    InsertColumn ( ii++, "Total Dec",         wxLIST_FORMAT_CENTER);
    InsertColumn ( ii++, "Block 1",           wxLIST_FORMAT_CENTER);
    InsertColumn ( ii++, "Block 2",           wxLIST_FORMAT_CENTER);
    InsertColumn ( ii++, "Sample Rate (MHz)", wxLIST_FORMAT_CENTER, 135);
    InsertColumn ( ii++, "Slot",              wxLIST_FORMAT_CENTER, 60);
    InsertColumn ( ii++, "  Test ID",         wxLIST_FORMAT_LEFT,   200);
}

DSPFreqListCtrl::~DSPFreqListCtrl()
{
    ClearList();
    ClearListData();
}

void DSPFreqListCtrl::ClearList()
{
    DeleteAllItems();
    SetItemCount(0);
}

void DSPFreqListCtrl::ClearListData()
{
    for (int i = 0; i < m_ffRecordList.size(); ++i)
    {
        RFDspFreqRecord *data = m_ffRecordList[i];
        delete data;
    }

    m_ffRecordList.clear();
}

void DSPFreqListCtrl::Cleanup(bool resetSort)
{
    ClearListData();
    ClearList();

    if (resetSort) 
    {
        SetColumnImage(currentColumnSorted, -1);
        sortAsc = true;
        currentColumnSorted = PORT_COLUMN;
        SetColumnImage(currentColumnSorted, 0);
    }
}

void DSPFreqListCtrl::FillDspFrequencyList()
{
    // Retrieve the current object from test
    UTL_RFDSPRecordList *dspObj = EV_CURTP->GetRFDSPRecordListObject();
    if (!dspObj)
       return;
    
    Cleanup(false);

    // Query the current number of recording ff datas
    int numRecords = dspObj->getNumRecords();

    // Fill up the local m_ffRecordList with the retrieval information
    for (int i = 0; i < numRecords; ++i)
    {
        UTL_RFDSPRecord *src = dspObj->GetRFDSPRecord(i);
        if (!src)
            continue;

        RFDspFreqRecord *data = new RFDspFreqRecord;

        // Replace the commas in the TestID path because they'll
        // mess up the CSV file
        wxString testID       = src->getTestID();
        testID.Replace(",", " |");

        // UTL_RFDSPRecord::getMeasureType() has data packed [meastype],[measfreq],[setupname]
        wxStringTokenizer tokenizer(src->getMeasureType(), ",");

        if (tokenizer.CountTokens() >= 3)
        {
            wxString token     = tokenizer.NextToken();
            data->measureType  = token;
            token              = tokenizer.NextToken();
            data->rfFreq       = token;
            
            token              = "";
            while (tokenizer.HasMoreTokens())
                token += tokenizer.NextToken();

            data->measureSetup = token;
        }

        data->resync          = src->getResyncNeeded();
        data->syncGroup       = src->getGroupNumber();
        data->converterRate   = src->getConverterRate()/1e6;
        data->adcDecimation   = src->getDecimationADC();
        data->fpgaDecimation  = src->getDecimationFPGA();
        data->totalDecimation = data->adcDecimation * data->fpgaDecimation;
        data->sampleRate      = src->getSampleRate()/1e6;
        data->suggestionText  = src->getSuggestionText();
        data->slot            = src->getInstrumentSlot();
        data->testID          = testID;
        
        m_ffRecordList.push_back(data);
        
        // Keep track of the resync count
        if (data->resync)
            ++m_resyncCount;
    }

    // transfer data from m_ffRecordList to display list
    Reload();
}

void DSPFreqListCtrl::SetColumnImage(int col, int image)
{
    wxListItem item;
    item.SetMask(wxLIST_MASK_IMAGE);
    item.SetImage(image);
    SetColumn(col, item);
}

wxString DSPFreqListCtrl::FormatTestID(const wxString &input)
{
    wxString returnString = input;
    returnString.Replace("|", "\n");
    return returnString;
}

void DSPFreqListCtrl::OnRowClick(wxListEvent& event)
{
    if (event.GetIndex() < m_ffRecordList.size())
    {
        m_textDisplay->Clear();
        m_textDisplay->AppendText(m_ffRecordList[event.GetIndex()]->suggestionText);
        m_textDisplay->AppendText("\nProgram Path\n------------\n ");
        m_textDisplay->AppendText(FormatTestID(m_ffRecordList[event.GetIndex()]->testID));
        m_textDisplay->SetInsertionPoint(0);
    }
}

wxString DSPFreqListCtrl::OnGetItemText(long row, long column) const
{
    if (row >= m_ffRecordList.size())
        return(wxEmptyString);
    
    RFDspFreqRecord *data = m_ffRecordList.at(row);
    
    if (!data)
        return wxEmptyString;

	std::stringstream ss;

    switch (column)
    {
        case RESYNC_COL:
            ss << (data->resync ? "YES" : "---");
            break;

        case SYNC_GROUP_COL:
            ss << data->syncGroup;
            break;

        case MEAS_SETUP_COL:
            ss << data->measureSetup;
            break;

        case MEAS_TYPE_COL:
            ss << data->measureType;
            break;

        case RF_FREQ_COL:
            ss << data->rfFreq;
            break;

        case CONV_RATE_COL:
            ss << data->converterRate;
            break;

        case TOTAL_DEC_COL:
            ss << data->totalDecimation;
            break;

        case ADC_DEC_COL:
            ss << data->adcDecimation;
            break;

        case FPGA_DEC_COL:
            ss << data->fpgaDecimation;
            break;

        case SAMPLE_RATE_COL:
            ss << data->sampleRate;
            break;

        case SLOT_COL:
            ss << data->slot;
            break;

        case TEST_ID_COL:
            ss << data->testID;
            break;
    }

	return wxT(ss.str());
}

void DSPFreqListCtrl::BuildHeader()
{
    // Retrieve the current object from test
    UTL_FocusFrequencies *m_ffObject = EV_CURTP->GetFocusFrequencyObject();
    if (!m_ffObject)
        return;

    // Build header
    wxListItem litem;
    char **FFListHeader = m_ffObject->GetHeaderStringArray();

    for (int i = PORT_COLUMN; i < MAX_FFLIST_COLUMN; i++) 
    {
        litem.SetId(i);
        litem.SetText(FFListHeader[i]);
        litem.SetWidth(FFListSize[i]);

        if (i == currentColumnSorted)
            litem.SetImage(sortAsc ? 0 : 1);
        else
            litem.SetImage(-1);

        /*item =*/ InsertColumn(i, litem);
    }
}

// update header and display the list with the data from m_ffRecordList
void DSPFreqListCtrl::Reload()
{
    SetItemCount(m_ffRecordList.size());    // since we are wxLC_VIRTUAL, we need to update this manually.
}

/// tells the list to refresh its display
void DSPFreqListCtrl::DoRefresh()
{
    RefreshItems(0, m_ffRecordList.size());
}


IMPLEMENT_CLASS ( RFDspFrequencyDlg, wxDialog )

BEGIN_EVENT_TABLE(RFDspFrequencyDlg, wxDialog )
    EVT_SIZE         (RFDspFrequencyDlg::OnSize)
    EVT_IDLE         (RFDspFrequencyDlg::OnIdle)
    EVT_TOGGLEBUTTON (DSP_ID_RECORD, RFDspFrequencyDlg::OnRecord)
END_EVENT_TABLE()


RFDspFrequencyDlg::RFDspFrequencyDlg(wxWindow *parent ) 
    : wxDialog(parent, wxID_ANY, wxT("Record RF DSP Frequencies Used in Test Program"), wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE|wxRESIZE_BORDER)
    , m_firstLoad    (true)
    , m_uiDrawn      (false)
    , m_recordStatus (nullptr)
    , m_statusText   (nullptr)
    , m_ffList       (nullptr)
    , m_recordButton (nullptr)
    , m_saveButton   (nullptr)
    , m_quitButton   (nullptr)
{
	wxBoxSizer *statusSizer  = new wxBoxSizer(wxHORIZONTAL);
	wxBoxSizer *contentSizer = new wxBoxSizer(wxHORIZONTAL);
	wxBoxSizer *buttonSizer  = new wxBoxSizer(wxHORIZONTAL);
	wxBoxSizer *mainSizer    = new wxBoxSizer(wxVERTICAL);
    
	wxPanel *mainWidget   = new wxPanel(this, 
                                        wxID_ANY,
                                        wxDefaultPosition, 
                                        wxDefaultSize);

    m_vSplitter = new wxSplitterWindow(mainWidget,
                                       wxID_ANY, 
                                       wxDefaultPosition, 
                                       wxDefaultSize, 
                                       wxSP_3D);

    m_recordOnBmp     = new wxBitmap(ff_record_on_icon);  // recordOn_xpm);
    m_recordOffBmp    = new wxBitmap(ff_record_off_icon); // recordOff_xpm);
    m_recordStatus    = new wxStaticBitmap(mainWidget, wxID_ANY, *m_recordOffBmp, wxDefaultPosition, wxSize(40,40));
    m_statusText      = new wxStaticText  (mainWidget, wxID_ANY, "Click [Record] to begin recording...");
    m_resyncCountText = new wxStaticText  (mainWidget, wxID_ANY, "Resync count: ");
    m_recordButton    = new wxToggleButton(mainWidget, DSP_ID_RECORD, "Record");
    m_saveButton      = new wxButton      (mainWidget, wxID_ANY, "Save");
    m_quitButton      = new wxButton      (mainWidget, wxID_ANY, "Quit");
    m_helpButton      = new wxButton      (mainWidget, wxID_ANY, "Help");

    m_resultsText = new wxTextCtrl (m_vSplitter, wxID_ANY, wxEmptyString, wxDefaultPosition,
									wxDefaultSize, wxTE_MULTILINE | wxTE_READONLY | wxTE_DONTWRAP);

    m_ffList = new DSPFreqListCtrl (m_vSplitter, wxID_ANY, wxDefaultPosition, wxDefaultSize,
                                    wxLC_REPORT | wxLC_VIRTUAL | wxLC_SORT_ASCENDING | wxLC_SINGLE_SEL | wxHSCROLL | wxVSCROLL | wxBORDER_SUNKEN,
                                    wxDefaultValidator, "ffList", m_resultsText );
                                    
    wxFont font(10, wxFONTFAMILY_MODERN, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL);
    m_resultsText->SetFont(font);

	m_vSplitter->SplitVertically(m_ffList, m_resultsText);

    statusSizer->Add(m_recordStatus, 0); 

    statusSizer->Add(m_statusText, 1, +wxLEFT | wxALIGN_CENTER_VERTICAL | wxALIGN_LEFT, 6);

    // Bottom button row
    buttonSizer->Add(m_resyncCountText, 0, wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);
    buttonSizer->AddStretchSpacer();
    buttonSizer->Add(m_recordButton, 0, +wxLEFT | wxALIGN_CENTER, 6);
    buttonSizer->Add(m_saveButton,   0, +wxLEFT | wxALIGN_CENTER, 6);
    buttonSizer->Add(m_quitButton,   0, +wxLEFT | wxALIGN_CENTER, 6);
    buttonSizer->AddStretchSpacer();
    buttonSizer->Add(m_helpButton, 0, +wxLEFT | wxALIGN_RIGHT, 6);

    contentSizer->Add(m_vSplitter, wxSizerFlags(1).Expand());

    mainSizer->Add(statusSizer,  0, +wxALL | wxALIGN_TOP, 6);
    mainSizer->Add(contentSizer, wxSizerFlags(1).Expand());
    mainSizer->Add(buttonSizer,  wxSizerFlags(0).Expand().Border(wxALL, 9));
    
    mainWidget->SetSizerAndFit(mainSizer);
    
    this->SetSize(wxSize(1400, 600));
    Centre();

	m_vSplitter->SetSashGravity(0.9);  // Left side absorbs 90% of growth

    if (m_recordStatus)
        m_recordStatus->Enable(true);

    if (m_recordButton) 
    {
        m_recordButton->SetToolTip(wxT("Enable recording of DSP frequencies"));
    }

    if (m_saveButton) 
    {
        m_saveButton->Connect(m_saveButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                            wxCommandEventHandler( RFDspFrequencyDlg::OnSave), NULL, this);
        m_saveButton->Enable(false);  // Don't enable until there's data
        m_saveButton->SetToolTip(wxT("Save results to CSV"));
    }

    if (m_quitButton) 
    {
        m_quitButton->Connect(m_quitButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                            wxCommandEventHandler( RFDspFrequencyDlg::OnQuit), NULL, this);
        m_quitButton->Enable(true);
        m_quitButton->SetToolTip(wxT("Close window without saving"));
    }

    if (m_helpButton) 
    {
        m_helpButton->Connect(m_helpButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                            wxCommandEventHandler( RFDspFrequencyDlg::OnHelp), NULL, this);
        m_helpButton->Enable(true);
        m_helpButton->SetToolTip(wxT("Launch help documentation"));
    }
    
    BuildStatusMessages();
    FillDspFrequencyList();
}

RFDspFrequencyDlg::~RFDspFrequencyDlg()
{
    delete m_recordOnBmp;
    delete m_recordOffBmp;
    delete m_recordStatus;
    delete m_ffList;

    m_recordOnBmp  = nullptr;
    m_recordOffBmp = nullptr;
    m_recordStatus = nullptr;
    m_ffList       = nullptr;
}

void RFDspFrequencyDlg::OnIdle(wxIdleEvent &event)
{
    if (!m_uiDrawn)
    {
        // Need to set the sash position AFTER the ui is drawn
        m_uiDrawn = true;
        m_vSplitter->SetSashPosition(1035);
    }
}
        
void RFDspFrequencyDlg::SetStatus(STATUS_ID id)
{
    if (m_statusText)
        m_statusText->SetLabel(m_statusMsgStr[id]);

    // Report the resync total at the end of a run
    if (id == STATUS_RECORD_DONE && m_resyncCountText)
    {
        wxString resyncText = "Resync count: ";
        resyncText << m_ffList->GetResyncCount();
        m_resyncCountText->SetLabel(resyncText);
    }
}

void RFDspFrequencyDlg::BuildStatusMessages()
{
    static const char* statusMessage[5] = {
        "Click [Record] to begin recording...",
        "Record mode ON.  Run your test program to capture DSP frequencies...",
        "Recording in progress...",
        "Collected DSP frequencies",
        "Saving DSP frequencies ..."
    };

    for (int i = 0; i < 5; ++i) 
    {
        wxString tmpBuf(statusMessage[i]);
        m_statusMsgStr.Add(tmpBuf);
    }
    SetStatus(STATUS_RECORD_OFF);
}

void RFDspFrequencyDlg::OnSave(wxCommandEvent& event)
{
    wxString filename = wxString(EV_CURTP->GetProgName()) + "_rfdsp.csv";

    wxFileDialog dialog(this,
                        "Save CSV report", 
                        wxGetCwd(), 
                        filename, 
                        "CSV|*.csv|ALL|*.*",
                        wxFD_SAVE | wxFD_CHANGE_DIR);

    if (dialog.ShowModal() == wxID_OK)
    {
        // Open the file for writing
        std::ofstream output(dialog.GetPath().c_str(), std::ios::out);

        // Check if the file open failed
        if (!output.is_open())
            return;

        std::stringstream ss;

        ss << "Total resyncs,     " << m_ffList->GetResyncCount() << "\n";
        ss << "   Resync,     " << "Sync Group,         " << "Meas Setup,               " << "Meas Type,     " << "RF Freq (MHz),     " << "Conv Rate (MHz),     " << "Total,      " << "Block 1,    " << "Block 2,      " << "Sample Rate (MHz),    "  << "DIG Slot,      "  << "Test ID\n\n";

        std::vector<RFDspFreqRecord*> ffRecordList = m_ffList->GetDspRecords();

        for (size_t i=0; i < ffRecordList.size(); ++i)
        {
            ss << std::setw(8)  << (ffRecordList[i]->resync ? "YES" : "---") << ",";
            ss << std::setw(12) << ffRecordList[i]->syncGroup << ",";
            ss << std::setw(30) << ffRecordList[i]->measureSetup << ",";
            ss << std::setw(15) << ffRecordList[i]->measureType << ",";
            ss << std::setw(18) << ffRecordList[i]->rfFreq << ",";
            ss << std::setw(18) << ffRecordList[i]->converterRate << ",";
            ss << std::setw(14) << ffRecordList[i]->totalDecimation << ",";
            ss << std::setw(11) << ffRecordList[i]->adcDecimation << ",";
            ss << std::setw(11) << ffRecordList[i]->fpgaDecimation << ",";
            ss << std::setw(18) << ffRecordList[i]->sampleRate << ",";
            ss << std::setw(16) << ffRecordList[i]->slot << ",";
            ss << "          "  << ffRecordList[i]->testID;
            ss << "\n";
        }

        output << ss.rdbuf();
        output.close();    
    }
}

void RFDspFrequencyDlg::OnRecord(wxCommandEvent& event)
{
    UTL_RFDSPRecordList *ffObj = EV_CURTP->GetRFDSPRecordListObject();

    if (ffObj)
        ffObj->prepareToRecord();

    SetStatus(STATUS_PREPARE_RECORD);
    m_recordStatus->SetBitmap(*m_recordOnBmp);
}

void RFDspFrequencyDlg::OnHelp(wxCommandEvent& event)
{
    RFDspHelpDialog dlog(this);

    int returncode = dlog.ShowModal(); // show help dialog

    if (returncode == wxID_OK) // OK button handling
    {

    }
}

void RFDspFrequencyDlg::OnQuit(wxCommandEvent& event)
{
    Cleanup();
}

void RFDspFrequencyDlg::OnSize(wxSizeEvent& event)
{
    event.Skip();

    if (m_ffList)
        m_ffList->Refresh();
}

void RFDspFrequencyDlg::Cleanup()
{
    UTL_RFDSPRecordList *ffObj = EV_CURTP->GetRFDSPRecordListObject();
    if (ffObj)
        ffObj->terminateRecording();

    m_recordStatus->SetBitmap(*m_recordOffBmp);

    SetStatus(STATUS_RECORD_OFF);

    m_saveButton->Enable(false);
    m_recordButton->Enable(true);

    if (m_ffList)
        m_ffList->Cleanup();

    m_resultsText->Clear();

    Show(false);
}

void RFDspFrequencyDlg::FillDspFrequencyList()
{
    if (m_ffList)
        m_ffList->FillDspFrequencyList();

    if (m_ffList->GetItemCount() > 0 && m_firstLoad)
    {
        // Select first row
        m_ffList->SetItemState(0, (wxLIST_STATE_SELECTED), (wxLIST_STATE_SELECTED));
        m_firstLoad = false;
    }
}

void RFDspFrequencyDlg::UpdateAfterTestDone()
{
    UTL_RFDSPRecordList *ffObj = EV_CURTP->GetRFDSPRecordListObject();

    if (!ffObj)
        return;

    if (ffObj->amIRecording())
    {
        m_ffList->ResetResyncCount();

        FillDspFrequencyList();

        m_recordButton->SetValue(false);
        m_saveButton->Enable(true);
        m_recordStatus->SetBitmap(*m_recordOffBmp);

        SetStatus(STATUS_RECORD_DONE);

        // Stop the recording
        ffObj->terminateRecording();
    }
}

void RFDspFrequencyDlg::UpdateStartTest()
{
    UTL_RFDSPRecordList *ffObj = EV_CURTP->GetRFDSPRecordListObject();
    if (ffObj) 
    {
        if (ffObj->amIRecording() == true)
            SetStatus(STATUS_RECORD_ON);
    }
}

/* --------------------------------------
 * RF-DSP HELP DIALOG (with PNG)
 * --------------------------------------
 */
IMPLEMENT_CLASS ( RFDspHelpDialog, wxDialog )

BEGIN_EVENT_TABLE(RFDspHelpDialog, wxDialog )

END_EVENT_TABLE()

RFDspHelpDialog::RFDspHelpDialog(wxWindow *parent)
    : wxDialog(parent, wxID_ANY, wxT("RF DSP Recorder Help"), wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE)
{
	wxImage image;
	wxString path = wxFindFile(getenv("BITMAP_PATH"), "", "dsp_resync_help.png" );

    if (path != wxEmptyString)
		image.LoadFile(path, wxBITMAP_TYPE_PNG);

	m_helpBitmap = new wxStaticBitmap(this, wxID_ANY, image);

    wxGuiBuilder gbf(wxT(
    		"  H{                                                                        	"
            "     V{ $1                                                                    	"
            "        %w.r<                                                               	"
            "        <hdiv>.5tb+                                                         "
			// "		H{['Open help document'].50lr|:helpButton ''>+ [_OK_:'Done'].40l>+:okButton}|,1						"
			"		H{[_OK_:'Close'].40l>+:okButton}|,1						"
            "      }                                                                     "
            "   }                                                                        "));

	gbf << wxGbWindowStub(1, m_helpBitmap);

	// gbf << wxGbButton(wxT("helpButton"), &m_helpButton);
	gbf << wxGbButton(wxT("okButton"), &m_closeButton);

	if( gbf.Build(this, wxID_ANY ))
	{
		SetSizer(gbf.GetSizer());
        SetSizerAndFit(gbf.GetSizer());
        Centre();
	}

	// Help button
	// m_helpButton->Connect(m_helpButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
				// wxCommandEventHandler(RFDspHelpDialog::OnHelp), NULL, this);

	// OK button
	m_closeButton->SetFocus();
}


RFDspHelpDialog::~RFDspHelpDialog()
{
}

wxString RFDspHelpDialog::wxFindFile(const wxString &path,  const wxString &sub_dir, const wxString &filename)
{
   if ((path.IsEmpty()) || (filename.IsEmpty())) return wxEmptyString;

   wxStringTokenizer tokenizer(path, ":");
   while (tokenizer.HasMoreTokens())
   {
      wxString token = tokenizer.GetNextToken();
      wxString check_path = token;
      if(!sub_dir.IsEmpty())
      {
        check_path += "/";
        check_path += sub_dir;
      }
      check_path += "/";
      check_path += filename;

      if(wxFileExists(check_path))
      {
        return check_path;
      }
   }
   // If we didn't find the rts_icons directory, make one last check in CWD/rts_icons
   // if (sub_dir == wxT("rts_icons")){
		// wxString old_path = m_icon_dir + wxT("/") + filename;
		// if (wxFileExists(old_path))
			// return old_path;
   // }
    return wxEmptyString;
}


// --------------------------------------------------------------

void ChangeNameDialog::ModifyName (wxCommandEvent &evt)
{
	newName = txtName->GetLineText(0);
	//Close();
	evt.Skip();
}
void ChangeNameDialog::EnterKeyHandler (wxCommandEvent &evt)
{
	newName = txtName->GetLineText(0);
	SetReturnCode(wxID_OK);
	EndModal(wxID_OK);
	evt.Skip();
}
ChangeNameDialog ::ChangeNameDialog (wxWindow *parent, wxWindowID id, const wxString &title, const wxString &label, wxString &currName)
: wxDialog(parent,id,title)
{
	wxString strGBF;

	strGBF = "V{";
	strGBF += "	<hdiv>";
	strGBF += " 'Enter New Name' ";
	strGBF += "[-\'";
	strGBF+= currName;
	strGBF += "\'-]+,0:nameTxt ";
	strGBF += "H{ [_OK_]:okBtn  [_CANCEL_] }";
	strGBF += "}+,1";

	wxGuiBuilder gbf (strGBF);
	static unsigned int  ID_CHANGE = wxNewId();
	gbf << wxGbTextCtrl("nameTxt",&txtName,wxID_ANY,wxDefaultSize);
	gbf << wxGbButton("okBtn",&m_okBtn,wxID_OK);

	Connect(wxID_OK,wxEVT_COMMAND_BUTTON_CLICKED,wxCommandEventHandler (ChangeNameDialog::ModifyName));

	if( gbf.Build(this, wxID_ANY)) // make the dialog appear, if built properly
	{
		gbf.GetSizer()->Fit(this);
		SetSizer( gbf.GetSizer()); // install sizer into dialog box at declared dialog box size
		SetMinSize ( wxSize(300,100) );

		Centre(); // centers the dialog box on the display.

		txtName->SetWindowStyle(txtName->GetWindowStyle() | wxTE_PROCESS_ENTER);
		txtName->SetFocus();
		Connect( wxEVT_COMMAND_TEXT_ENTER,wxCommandEventHandler(ChangeNameDialog::EnterKeyHandler),NULL, this);

	}
}

//===============================================================
//       DetectExtModifDlg
//===============================================================

BEGIN_EVENT_TABLE(DetectExtModifDlg, wxDialog)
   EVT_BUTTON( wxOK, DetectExtModifDlg::OnButtonClick)
   EVT_BUTTON( wxCANCEL, DetectExtModifDlg::OnButtonClick)
END_EVENT_TABLE()

DetectExtModifDlg::DetectExtModifDlg(wxWindow * parent, wxString title, wxString message, wxString action, bool bActionDflt)
    : wxDialog(parent, wxID_ANY, title, wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE|wxSTAY_ON_TOP) // MEM 01-17-2012 Force pop to top
	,m_pCapturedWindow(NULL)
{
    wxBoxSizer *bszMain = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer *bszMessage = new wxBoxSizer( wxHORIZONTAL);

	wxBitmap bitmap = wxArtProvider::GetIcon(wxART_QUESTION, wxART_MESSAGE_BOX);
	wxStaticBitmap *icon = new wxStaticBitmap(this, wxID_ANY, bitmap);
	bszMessage->Add( icon, 0, wxCENTER );

    wxStaticText* stMessage = new wxStaticText( this, wxID_ANY, message, wxDefaultPosition, wxDefaultSize, 0 );
	bszMessage->Add( stMessage, 0, +wxALIGN_CENTER | wxLEFT, 5 );

	bszMain->Add( bszMessage, 0, +wxALIGN_CENTER|wxALL, 5 );

    wxBoxSizer *bszButtons = new wxBoxSizer( wxHORIZONTAL );

    wxButton *btnCancel = new wxButton( this, wxID_CANCEL, wxT("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    bszButtons->Add( btnCancel, 0, +wxALIGN_CENTER|wxALL, 5 );

    wxButton* btnAction = new wxButton( this, wxID_OK, action, wxDefaultPosition, wxDefaultSize, 0 );
    bszButtons->Add( btnAction, 0, +wxALIGN_CENTER|wxALL, 5 );

    bszMain->Add( bszButtons, 0, +wxALIGN_CENTER|wxBOTTOM, 5 );

    SetSizer(bszMain);

    bszMain->SetSizeHints(this);
    bszMain->Fit(this);

	if(bActionDflt) {
		btnAction->SetDefault();
		btnAction->SetFocus();
	}
	else
	{
		btnCancel->SetDefault();
		btnCancel->SetFocus();
	}

//  if( !HasCapture() )
//  {
//      m_pCapturedWindow = wxWindow::GetCapture();
//      m_ptMousePosition = ::wxGetMousePosition();
//      CaptureMouse();
//  }
}

DetectExtModifDlg::~DetectExtModifDlg()
{
}

void DetectExtModifDlg::OnButtonClick(wxCommandEvent & event)
{
//  if(m_pCapturedWindow) {
//      ReleaseMouse();
//      if(m_pCapturedWindow->IsKindOf(CLASSINFO(wxAuiTabCtrl)))
//      {
//          wxMouseEvent evt(wxEVT_LEFT_UP);
//          evt.m_x = m_ptMousePosition.x;
//          evt.m_y = m_ptMousePosition.y;
//          m_pCapturedWindow->AddPendingEvent(evt);
//      }
//  }
    SetReturnCode(event.GetId());
	Close();
}


//---------------------------------------------------------------
// This dialog is invoked from Services->Set Default Objects...
//---------------------------------------------------------------
LTXSetDefaultObjectsDialog::LTXSetDefaultObjectsDialog( IdeFrame* parent,
                                                        wxWindowID id,
                                                        const wxString& title,
                                                        const wxPoint& pos,
                                                        const wxSize& size,
                                                        signed int style,
                                                        const wxString& name)
: guibuilderDialog(parent, id, title, pos, size, style, name), m_parent(parent)
{
    wxGuiBuilder
    gbf(
       "V{                                                              "
       "   F(,3 c1,1){ %w.2a                                            "
       "      'Default Adapterboard'>  [------------]+:dlt ['...']:dlb      "
       "      'Default BinMap'>  [------------]+:dbt ['...']:dbb      "
       "      'Default Flow'>  [------------]+:dnt ['...']:dnb      "
       "      'Default WaferMap'>  [------------]+:dwt ['...']:dwb      "
       // 2013-04-02 MEM SPR 146870 Removed Default PatternMap setting
       "      'Default LimitTable'>  [------------]+:dltt ['...']:dltb    "
       "    }+,1                                                        "
       "	<hdiv>+                                                       "
       "    H{ [_CANCEL_] [_OK_] }>                                     "
       "}                                                               "
       );

    // tell the guibuilder about them
    gbf << wxGbButton(wxT("dlb"), &m_dlb);
    gbf << wxGbButton(wxT("dbb"), &m_dbb);
    gbf << wxGbButton(wxT("dnb"), &m_dnb);
    gbf << wxGbButton(wxT("dwb"), &m_dwb);
    // 2013-04-02 MEM SPR 146870 Removed Default PatternMap setting
    gbf << wxGbButton(wxT("dltb"), &m_dltb);
    gbf << wxGbTextCtrl( wxT("dlt"), &m_dlt );
    gbf << wxGbTextCtrl( wxT("dbt"), &m_dbt );
    gbf << wxGbTextCtrl( wxT("dnt"), &m_dnt );
    gbf << wxGbTextCtrl( wxT("dwt"), &m_dwt );
    // 2013-04-02 MEM SPR 146870 Removed Default PatternMap setting
    gbf << wxGbTextCtrl( wxT("dltt"), &m_dltt );

    if ( gbf.Build( this, wxID_ANY)) // build the guibuilder collection
    {
        // set dialog size and location from the config
        // 2013-04-02 MEM SPR 146870 since we removed the default pattern map, shrink this a little.
        signed int def_x = -1, def_y = -1, def_w = 500, def_h = 250; // dialog box config
        wxSize minsize(def_w,def_h);
        if ( m_parent->GetSettings()->IsOk ("/DefaultObjsDialog/x") == wxConfigBase::Type_Integer )
            def_x = m_parent->GetSettings()->GetLong ( "/DefaultObjsDialog/x" );
        if ( m_parent->GetSettings()->IsOk ("/DefaultObjsDialog/y") == wxConfigBase::Type_Integer )
            def_y = m_parent->GetSettings()->GetLong ( "/DefaultObjsDialog/y" );
        if ( m_parent->GetSettings()->IsOk ("/DefaultObjsDialog/w") == wxConfigBase::Type_Integer )
            def_w = m_parent->GetSettings()->GetLong ( "/DefaultObjsDialog/w" );
        if ( m_parent->GetSettings()->IsOk ("/DefaultObjsDialog/h") == wxConfigBase::Type_Integer )
            def_h = m_parent->GetSettings()->GetLong ( "/DefaultObjsDialog/h" );
        SetSizer(gbf.GetSizer());
        SetMinSize ( minsize ); // use programmer minimum, not config size
        if (def_x == -1 && def_y == -1) // center initally, then use config numbers
            Centre();
        else
            SetSize (def_x, def_y, def_w, def_h);
        // register our controls of interest ( are the ids valid earlier?)
        RegisterControl ( "dlb", m_dlb->GetId() );
        RegisterControl ( "dbb", m_dbb->GetId() );
        RegisterControl ( "dnb", m_dnb->GetId() );
        RegisterControl ( "dwb", m_dwb->GetId() );
        // 2013-04-02 MEM SPR 146870 Removed Default PatternMap setting
        RegisterControl ( "dltb", m_dltb->GetId() );
        RegisterControl ( "dlt", m_dlt->GetId() );
        RegisterControl ( "dbt", m_dbt->GetId() );
        RegisterControl ( "dnt", m_dnt->GetId() );
        RegisterControl ( "dwt", m_dwt->GetId() );
        // 2013-04-02 MEM SPR 146870 Removed Default PatternMap setting
        RegisterControl ( "dltt", m_dltt->GetId() );
        // initialize map from the button ID to the object type (used by the callback function)
        buttonIdToTypeMap[m_dlb->GetId()] = EV_LOADBOARD;
        buttonIdToTypeMap[m_dbb->GetId()] = EV_BIN_MAP;
        buttonIdToTypeMap[m_dnb->GetId()] = EV_NEW_FLOW;
        buttonIdToTypeMap[m_dwb->GetId()] = EV_WAFER_DESCRIPTOR;
        // 2013-04-02 MEM SPR 146870 Removed Default PatternMap setting
        buttonIdToTypeMap[m_dltb->GetId()] = EV_LIMIT_TABLE;
        // initialize map from the object type to the text widget
        texts[EV_LOADBOARD] = m_dlt;
        texts[EV_BIN_MAP] = m_dbt;
        texts[EV_NEW_FLOW] = m_dnt;
        texts[EV_WAFER_DESCRIPTOR] = m_dwt;
        // 2013-04-02 MEM SPR 146870 Removed Default PatternMap setting
        texts[EV_LIMIT_TABLE] = m_dltt;
    }
    // wire the buttons up to the callback function
    Connect( m_dlb->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
             wxCommandEventHandler ( LTXSetDefaultObjectsDialog::OnButtonClick), NULL, this );
    Connect( m_dbb->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
             wxCommandEventHandler ( LTXSetDefaultObjectsDialog::OnButtonClick), NULL, this );
    Connect( m_dnb->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
             wxCommandEventHandler ( LTXSetDefaultObjectsDialog::OnButtonClick), NULL, this );
    Connect( m_dwb->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
             wxCommandEventHandler ( LTXSetDefaultObjectsDialog::OnButtonClick), NULL, this );
    // 2013-04-02 MEM SPR 146870 Removed Default PatternMap setting
    Connect( m_dltb->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
             wxCommandEventHandler ( LTXSetDefaultObjectsDialog::OnButtonClick), NULL, this );

    Connect( wxID_OK, wxEVT_COMMAND_BUTTON_CLICKED,
             wxCommandEventHandler ( LTXSetDefaultObjectsDialog::OnOK), NULL, this );
    Connect( wxID_CANCEL, wxEVT_COMMAND_BUTTON_CLICKED,
             wxCommandEventHandler ( LTXSetDefaultObjectsDialog::OnCancel), NULL, this );
    PopulateDialog();
}

// dialog event handlers - event handlers are not virtual.
void LTXSetDefaultObjectsDialog::OnButtonClick(wxCommandEvent& event ) {
    ev_type type = buttonIdToTypeMap[event.GetId()]; // use map to get the object type from the button id
    wxArrayString arrytypes;                         // array of object types for the finder
    arrytypes.Add(ewObjectTypeName(type));           // initalize array types to the object type
    wxArrayString objectlist;                        // return list of objects
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (tryShmLock ) // is the semaphore avaliable?
    {
        //
        // invoke the object finder. Multi select is not enabled, so there will be 0 or 1 return objects
        if (ewFindObjectName2( this, arrytypes, objectlist, "", false, false) == 1)
										texts[type]->SetValue (objectlist[0]);
    }
};

void LTXSetDefaultObjectsDialog::PopulateDialog() {
    //
    // read current values for each field out of the TestProg object in shared memory
    // Populate the text fields with the values
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (tryShmLock ) // is the semaphore avaliable?
    {
        BaseSymbol *object;
								// SPR 159503
        //object = EV_CURTP->GetDefaultLoadboard();
        //texts[EV_LOADBOARD]->SetValue (object ? object->GetName() : "");								
								object = EV_CURTP->GetActiveLoadboard();
								EV_CURTP->SetDefaultLoadboard(object);
        texts[EV_LOADBOARD]->SetValue (object ? object->GetName() : "");
								object = EV_CURTP->GetDefaultBinMap();
        texts[EV_BIN_MAP]->SetValue (object ? object->GetName() : "");
        object = EV_CURTP->GetDefaultNewFlow();
        texts[EV_NEW_FLOW]->SetValue (object ? object->GetName() : "");
        object = EV_CURTP->GetDefaultWaferMap();
        texts[EV_WAFER_DESCRIPTOR]->SetValue (object ? object->GetName() : "");
        // 2013-04-02 MEM SPR 146870 Removed Default PatternMap setting
        object = EV_CURTP->GetDefaultLimitTable();
        texts[EV_LIMIT_TABLE]->SetValue (object ? object->GetName() : "");
    }
};

void LTXSetDefaultObjectsDialog::SaveWindowSettings()
{
    wxSize xsize = GetSize(); // save the current size back to config
    wxPoint xpos = GetPosition();
    m_parent->GetSettings()->ObtainLong ("/DefaultObjsDialog/x", 0, xpos.x );
    m_parent->GetSettings()->ObtainLong ("/DefaultObjsDialog/y", 0, xpos.y );
    m_parent->GetSettings()->ObtainLong ("/DefaultObjsDialog/w", 0, xsize.GetWidth() );
    m_parent->GetSettings()->ObtainLong ("/DefaultObjsDialog/h", 0, xsize.GetHeight() );

}

void LTXSetDefaultObjectsDialog::OnOK(wxCommandEvent& event ) {
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (tryShmLock ) // is the semaphore avaliable?
    {
        wxString objectName;
        BaseSymbol *object;
        objectName = texts[EV_LOADBOARD]->GetValue();
        if (!objectName.IsEmpty() && ((object = TR_FindSymbol(objectName.c_str(), EV_LOADBOARD))))
            EV_CURTP->SetDefaultLoadboard (object);
        objectName = texts[EV_BIN_MAP]->GetValue();
        if (!objectName.IsEmpty() && ((object = TR_FindSymbol(objectName.c_str(), EV_BIN_MAP))))
            EV_CURTP->SetDefaultBinMap (object);
        objectName = texts[EV_NEW_FLOW]->GetValue();
        if (!objectName.IsEmpty() && ((object = TR_FindSymbol(objectName.c_str(), EV_NEW_FLOW))))
            EV_CURTP->SetDefaultNewFlow (object);
        objectName = texts[EV_WAFER_DESCRIPTOR]->GetValue();
        if (!objectName.IsEmpty() && ((object = TR_FindSymbol(objectName.c_str(), EV_WAFER_DESCRIPTOR))))
            EV_CURTP->SetDefaultWaferMap (object);
        // 2013-04-02 MEM SPR 146870 Removed Default PatternMap setting
        objectName = texts[EV_LIMIT_TABLE]->GetValue();
        if (!objectName.IsEmpty() && ((object = TR_FindSymbol(objectName.c_str(), EV_LIMIT_TABLE))))
            EV_CURTP->SetDefaultLimitTable (object);
    }
    SaveWindowSettings();
    event.Skip();
}

void LTXSetDefaultObjectsDialog::OnCancel(wxCommandEvent& event ) {
    SaveWindowSettings();
    event.Skip();
}


/////////////////////////////////////////////////////////////////////////////
// Support for Program Release Association
// 151889 MEM 2014-02-20
//---------------------------------------------------------------
// This dialog is invoked from Services->Set Qualified OS...
//---------------------------------------------------------------
LTXSetQualifiedOSDialog::LTXSetQualifiedOSDialog( IdeFrame* parent,
                                                        wxWindowID id,
                                                        const wxString& title,
                                                        const wxPoint& pos,
                                                        const wxSize& size,
                                                        signed int style,
                                                        const wxString& name)
//: guibuilderDialog(parent, id, title, pos, size, style, name), m_parent(parent)
: wxDialog(parent, id, title, pos, wxSize(400,120), style, name), m_parent(parent)
{
	wxBoxSizer * topSizer = new wxBoxSizer(wxVERTICAL);

	// currently running widgets
	wxStaticText * running = new wxStaticText(this, wxID_ANY, wxT("Running:   "), wxDefaultPosition, wxDefaultSize);
	topSizer->Add(running, wxSizerFlags(0).Align(wxALIGN_LEFT).Border(wxLEFT, 5));
	m_loaded_running_os = new wxTextCtrl(this, wxID_ANY, wxT(""),wxDefaultPosition, wxDefaultSize, wxTE_AUTO_SCROLL|wxTE_BESTWRAP|wxTE_READONLY|wxTE_MULTILINE);
	topSizer->Add(m_loaded_running_os, wxSizerFlags(1).Expand().Align(wxALIGN_LEFT).Border(wxTOP|wxBOTTOM, 8).Border(wxLEFT|wxRIGHT, 5));

	// add the buttons
	wxBoxSizer * buttonSizer = new wxBoxSizer(wxHORIZONTAL);
	m_set = new wxButton(this, wxID_ANY, _("Set"), wxDefaultPosition, wxDefaultSize, 0, wxDefaultValidator, _T("Set"));
	buttonSizer->Add(m_set, wxSizerFlags(0).Align(wxALIGN_RIGHT).Border(wxALL, 5));
	m_clear = new wxButton(this, wxID_ANY, _("Clear"), wxDefaultPosition, wxDefaultSize, 0, wxDefaultValidator, _T("Clear"));
	buttonSizer->Add(m_clear, wxSizerFlags(0).Align(wxALIGN_RIGHT).Border(wxALL, 5));
	m_cancel = new wxButton(this, wxID_CANCEL, _("Close"), wxDefaultPosition, wxDefaultSize, 0, wxDefaultValidator, _T("Close"));
	buttonSizer->Add(m_cancel, wxSizerFlags(0).Align(wxALIGN_RIGHT).Border(wxALL, 5));
	topSizer->Add(buttonSizer, wxSizerFlags(0).Align(wxALIGN_RIGHT));

    // set our default button
    m_cancel->SetDefault();

	// finish stuff off.wxDefaultPosition
	SetSizer(topSizer); // put this level of sizer in the panel
	SetMinSize(wxDefaultSize);

	m_set->SetToolTip(wxT("Sets the test program's qualified OS to the currently running OS. "));
	m_clear->SetToolTip(wxT("Clears the test program's qualified OS settings. "));
	m_cancel->SetToolTip(wxT("Closes the dialog. "));

    m_loaded_running_os->Connect(m_loaded_running_os->GetId(), wxEVT_RIGHT_DOWN,
								 wxMouseEventHandler(LTXSetQualifiedOSDialog::OnRightDown), NULL,m_loaded_running_os);

	// wire the buttons up to the callback function
	Connect( m_cancel->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
			 wxCommandEventHandler ( LTXSetQualifiedOSDialog::OnCancel), NULL, this );
	Connect( m_clear->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
			 wxCommandEventHandler ( LTXSetQualifiedOSDialog::OnButtonClick), NULL, this );
	Connect( m_set->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
			 wxCommandEventHandler ( LTXSetQualifiedOSDialog::OnButtonClick), NULL, this );

  PopulateDialog();

}

void LTXSetQualifiedOSDialog::OnRightDown( wxMouseEvent& ev)
{
   wxPoint point = ev.GetPosition();

   wxWindow* eventwindow = (wxWindow*)ev.GetEventObject();
   if (eventwindow == NULL)
   {
	 return;
   }
	// If from keyboard
	if(point.x == -1 && point.y == -1) {
		wxSize size = GetSize();
		point.x = size.x / 2;
		point.y = size.y / 2;
	}
	else {
		point = ScreenToClient(point);
	}

   wxMenu menu;
   wxMenuItem* item = menu.Append( wxID_COPY, _T("Copy"));
   menu.Enable(item->GetId(), true);
   eventwindow->PopupMenu(&menu);
}

// 151889 MEM 2014-02-20  fill in the tool
void LTXSetQualifiedOSDialog::PopulateDialog()
{
    // read current values for each field out of the TestProg object in shared memory
    // Populate the text fields with the values
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (!tryShmLock) // is the semaphore avaliable?
        return;

    // loaded os
    std::ostringstream strm;
    strm << "Version:\t\t" << LTXC::Cosmos::FileUtil::getTargetName() << std::endl
         << "BuildNumber:\t" <<  LTXC::Cosmos::FileUtil::getBuildNumber();
    m_loaded_running_os->ChangeValue(strm.str());

    // now, update which buttons are enabled.
    std::string tpraFile = UTL::TPRA::ReplaceUnaWithTpra(EV_CURTP->GetAioDefaultFullFilename(), true);
    m_clear->Enable(!tpraFile.empty()); // enable if tpra file exists
}

// 151889 MEM 2014-02-20 Works for the session only ??? copied from LTXSetDefaultObjects. There
// is no IdeConfig support behind it.
void LTXSetQualifiedOSDialog::SaveWindowSettings()
{
    wxSize xsize = GetSize(); // save the current size back to config
    wxPoint xpos = GetPosition();
    m_parent->GetSettings()->ObtainLong ("/QualifiedOSDialog/x", 0, xpos.x );
    m_parent->GetSettings()->ObtainLong ("/QualifiedOSDialog/y", 0, xpos.y );
    m_parent->GetSettings()->ObtainLong ("/QualifiedOSDialog/w", 0, xsize.GetWidth() );
    m_parent->GetSettings()->ObtainLong ("/QualifiedOSDialog/h", 0, xsize.GetHeight() );
}



// 151889 MEM 2014-02-20 - Either the Set or Clear buttons were called
void LTXSetQualifiedOSDialog::OnButtonClick(wxCommandEvent& event )
{
  IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
  wxString msg = "Setting the qualified version cannot be undone. \nPress Ok to continue. ";

  if (event.GetId() == m_clear->GetId())
  {
	msg = "Clearing the qualified version cannot be undone. \nPress Ok to continue. ";
  }

  if (LtxCancelOKDialog(this, "Warning", msg, wxID_CANCEL ) == wxID_OK)
  {
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if (tryShmLock ) // is the semaphore avaliable?
	{
		if (event.GetId() == m_set->GetId())
		{
		  EV_CURTP->SetQualifiedAssociations();
		}
		else if (event.GetId() == m_clear->GetId())
		{
		  EV_CURTP->ClearQualifiedReleaseVersion();
		}
		PopulateDialog();
	}
  }
}

// 151889 MEM 2014-02-20 - Cancel button was called
void LTXSetQualifiedOSDialog::OnCancel(wxCommandEvent& event ) {
    SaveWindowSettings();
    event.Skip();
}


//========================================================================================





