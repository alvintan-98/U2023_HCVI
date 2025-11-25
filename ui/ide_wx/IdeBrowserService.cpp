/////////////////////////////////////////////////////////////////////////////
// Name:        IdeBrowserService.cpp
// Purpose:     Controls for the browsers
// Author:      Val Greene
// Licence:	wxWindows Licence
/////////////////////////////////////////////////////////////////////////////

#include <wx/button.h>
#include <wx/clipbrd.h>

#ifndef IDEBROWSERSERVICEH
  #include "IdeBrowserService.h"
#endif
#ifndef _WX_FILEDLG_H_BASE
#include <wx/filedlg.h>
#endif

#ifndef TESTEDITOR_H
  #include "TestEditor.h"
#endif
#ifndef IDECOMPILESERVICE_H
  #include "IdeCompileService.h"
#endif
#ifndef EVO_EXTERNALREF_HXX
#endif

#ifndef ENVISIONSUPPORTH
#endif

#ifndef IDE_UTILITY_H
#endif

#ifndef APPLIBEDITOR_H
#include <AppLibEditor.h>
#endif

#ifndef IDEFRAME_H
#endif

#ifndef SUPPORT_DLOGS_H
  #include <SupportDlogs.h>
#endif

#ifndef TESTPROG_HXX
#endif
#ifndef FILESTUFF_H
  #include <filestuff.h>
#endif
#ifndef _ev_motif_common_hxx_
#include <ev_motif_common.hxx>
#endif
#ifndef WNID_HXX
#include <wnid.hxx>
#endif
#ifndef OBJECT_LOAD_HXX
#include <object_load.hxx>
#endif
#ifndef IDEAPPLICATION_H
#endif
#ifndef EVO_CTEST_HXX
#include <EVO_CTest.hxx>
#endif
#include "EVSODescription.hxx"
#include "DuplicateSymbolsValidation.h"
#include "wx/defs.h"
#include "wx/dialog.h"
#include "include/dev/ToolManager.h"
#include <iostream>
#include "PrivacyEnum.h"
#include "GetVisibleObjectPointers.h"
#include "encryption/EncryptionInterface.h"
#include "4gl/privacy_wrappers/IsDisplayAccessAllowed.h"

using namespace LTXC::GUI;
extern std::vector<ToolManager::LaunchPoint> mylaunchpoints;

wxTreeItemId &get_toplevel_item ( wxTreeListCtrl *, const wxString &, wxTreeItemId & );
extern ev_SiteNumber getSiteNumber() ;
extern void ChangeSiteID( ev_SiteNumber SiteID );

// MEM 2009-04-17 125276
extern wxString ConvertFilePath(UTL_ApplicationLibrary * alo, wxString& originalString, bool convertToRelative);
extern wxString getLoadFromPath( UTL_ApplicationLibrary * alo ) ;

void WaitForObjectProcessorDone();

BrowserTreeHouse::BrowserTreeHouse()
: tree_house()
{
}

BrowserTreeHouse::~BrowserTreeHouse()
{
  // have to delete all of the browser blobs
  int nn, nmax = elist->get_array_length();
  tree_node *tn = NULL, *next = NULL;

  for( nn=0; nn<nmax; nn++ )
  {
    tn = elist->get_widget (nn);
    if( tn )
      tn = tn->get_child();
    while( tn != NULL )
    {
      next = tn->get_next();
//      if( tn->get_type() == TF_TREE_FILE )
      {
        browserblob * blob = (browserblob *)tn->get_data();
        tn->set_data(NULL);
        if(blob)
        {
          delete blob;
        }
      }
      // folders will be dumped after
      tn = next;
    }
  }

  // NOW we're ready to be deleted
  Zap();
}

///118487 object browser

// things to make wx derived classes link
IMPLEMENT_DYNAMIC_CLASS(IdeBrowserDocument, ewDocument)
IMPLEMENT_DYNAMIC_CLASS(BrowserView, ewView)
IMPLEMENT_DYNAMIC_CLASS(IdeObjectsView, BrowserView)
IMPLEMENT_DYNAMIC_CLASS(IdeFilesView, BrowserView)
IMPLEMENT_DYNAMIC_CLASS(BrowserTreeListCtrl, wxTreeCtrl)

#include <wx/arrimpl.cpp> // this is a magic incantation which must be done!

browserblob::browserblob(browserblob::BT_CONTENT_TYPE type, const wxArrayString& columnStrings, const wxArrayString& variable,
                         int num, void *base, ev_type theType, bool bInTestProg)
: datablob(NULL, num, base), m_ext_ref_type(EVO_ExternalRef::EVO),
m_blob_type(type), _variable_strings(variable), m_envision_type(theType), m_in_testprog(bInTestProg), _item_strings(columnStrings)
{
  change_namm(columnStrings[0].c_str());
}


browserblob::browserblob(browserblob::BT_CONTENT_TYPE type, const wxArrayString& columnStrings,int num, void *base, ev_type theType, bool bInTestProg)
: datablob(NULL, num, base), m_ext_ref_type(EVO_ExternalRef::EVO),
m_blob_type(type), m_envision_type(theType), m_in_testprog(bInTestProg), _item_strings(columnStrings)
{
  change_namm(columnStrings[0].c_str());
  _variable_strings.Empty();
}
browserblob::~browserblob()
{
}

wxString browserblob::GetColumnString(int column)
{
  if(column >= 0 && column < _item_strings.GetCount())
  {
    return(_item_strings[column]);
  }
  return(wxEmptyString);
}

void browserblob::SetColumnString(wxString& itemText, int column)
{
  if(column >= 0 && column < _item_strings.GetCount())
  {
    _item_strings[column] = itemText;
  }
}

void browserblob::SetColumnStrings(wxArrayString& newstrings)
{
  _item_strings = newstrings;
}

void browserblob::SetVariableStrings(wxArrayString& newstrings)
{
  _variable_strings = newstrings;
}

bool browserblob::CanOpenFile()
{
  return(GetBlobType() == browserblob::BT_INCLUDE_FILE || GetBlobType() == browserblob::BT_SOURCE_FILE);
}

bool browserblob::IsPattern()
{
  return (GetType() == EV_TI_PATTERN || GetType() == EV_PATTERN_LV);
}

BrowserTreeItemData::BrowserTreeItemData(tree_node * node)
: _node(node)
{
}

BrowserTreeItemData::~BrowserTreeItemData()
{
}


BEGIN_EVENT_TABLE ( BrowserTreeListCtrl, wxTreeListCtrl )
EVT_TREE_ITEM_EXPANDED( wxID_ANY,        BrowserTreeListCtrl::OnFolderState )
EVT_TREE_ITEM_COLLAPSED( wxID_ANY,       BrowserTreeListCtrl::OnFolderState )
EVT_TREE_DELETE_ITEM( wxID_ANY,       BrowserTreeListCtrl::OnDeleteItem )
// EVT_TREE_ITEM_ACTIVATED( wxID_ANY,       bTreeCtrl::OnItemActivated )
EVT_TREE_ITEM_RIGHT_CLICK( wxID_ANY,     BrowserTreeListCtrl::OnItemRClick )
EVT_TREE_ITEM_MENU( wxID_ANY,            BrowserTreeListCtrl::OnItemMenu )
EVT_TREE_SEL_CHANGED( wxID_ANY, BrowserTreeListCtrl::OnSelectionChanged )
EVT_MENU_RANGE ( IDE_BROWSER_UNO_FIRST, IDE_BROWSER_UNO_LAST, BrowserTreeListCtrl::OnUnoMenu )
EVT_MENU_RANGE ( IDE_BROWSER_FIRST, IDE_BROWSER_LAST, BrowserTreeListCtrl::OnBrowserMenu )
EVT_MENU_RANGE ( IDE_BROWSER_3rdPartyMenu, IDE_BROWSER_3rdPartyMenu_LAST, BrowserTreeListCtrl::On3rdPartyMenu )
EVT_MENU_RANGE( EXPAND_ALL_ID, COLLAPSE_ALL_ID, BrowserTreeListCtrl::OnBrowserMenu )
EVT_MENU_RANGE( OVERLAY_FILE, OVERLAY_SELECTED, BrowserTreeListCtrl::OnBrowserMenu )
EVT_MENU_RANGE ( IDE_BROWSER_OBJECT_FIRST, IDE_BROWSER_OBJECT_LAST, BrowserTreeListCtrl::OnBrowserMenu )
EVT_MENU_RANGE ( IDE_BROWSER_ALIB_FIRST, IDE_BROWSER_ALIB_LAST, BrowserTreeListCtrl::OnAppLibCommand )
EVT_MENU_RANGE ( IDE_BROWSER_IMMEDIATE_FIRST, IDE_BROWSER_IMMEDIATE_LAST, BrowserTreeListCtrl::OnImmModeCommand )
EVT_MENU_RANGE ( IDE_BROWSER_FILES_FIRST, IDE_BROWSER_FILES_LAST, BrowserTreeListCtrl::OnFilesCommand )
END_EVENT_TABLE ()


BrowserTreeListCtrl::BrowserTreeListCtrl( wxWindow* parent,
                                          wxWindowID id,
                                          const wxPoint& pos,
                                          const wxSize& size,
                                          signed int style,
                                          const wxValidator& validator,
                                          const wxString& name )

//  : wxTreeCtrl ( parent, id, pos, size, style, validator, name ),
: wxTreeListCtrl ( parent, id, pos, size, style, validator, name ),
m_view (NULL), b_ignore_folder_state(false)
{
// 140515 MEM 2012-02-17 removed _create_bs

/// TODO: I commented this out b/c it was interferring with all the
/// wonderful features the default handler has. Val thinks he added this
/// to deal with editing the labels directly... not sure we want that for all
/// trees... makes sense for files, but may be not for object browser.
  // connect key handler
  // Connect ( GetId(), wxEVT_COMMAND_TREE_KEY_DOWN,
  //	    wxTreeEventHandler ( bTreeCtrl::OnKeyDown), NULL, this );
}


BrowserTreeListCtrl::~BrowserTreeListCtrl()
{
  //m_view = NULL;
}

bool BrowserTreeListCtrl::PopupMenu(wxMenu* menu, browserblob *clickedBlob, const wxPoint& pos)
{
  // hide popups on protected && !debug... 
  // popups give too many options such as Delete, Clone, Rename, etc
  if (stgcore::Encryption::IsProtectedProgram() && !stgcore::Encryption::IsRemoteDebug()) 
  {
    wxMenu secureMenu;
    secureMenu.SetTitle("Secure Menu");
    wxTreeItemId selectedId = GetSelection();
    secureMenu.Append( IDE_BROWSER_EXPAND_SELECTED, wxT("Expa&nd Selected"), wxT("Expand all selected folders"));
    secureMenu.Enable( IDE_BROWSER_EXPAND_SELECTED, selectedId.IsOk());
    secureMenu.Append( IDE_BROWSER_COLLAPSE_SELECTED, wxT("Colla&pse Selected"), wxT("Collapse all selected folders"));
    secureMenu.Enable( IDE_BROWSER_COLLAPSE_SELECTED,  selectedId.IsOk());
    secureMenu.AppendSeparator();
    secureMenu.Append( IDE_BROWSER_EXPAND_ALL, wxT("Expan&d All"), wxT("Expand all folders"));
    secureMenu.Append( IDE_BROWSER_COLLAPSE_ALL, wxT("Collap&se All"), wxT("Collapse all folders"));
    return wxWindow::PopupMenu(&secureMenu, pos);
  }
  else
  {
    if (stgcore::Encryption::IsProtectedProgram()) // still don't want some popups and this is a central spot
    {
      if (menu->FindItem(IDE_BROWSER_NEW_EXTERNAL_REF) != NULL) menu->Enable(IDE_BROWSER_NEW_EXTERNAL_REF, false);
    }

    return wxWindow::PopupMenu(menu, pos); // use wx default
  }
}

// copy the folder state from the source tree house to the target tree control
void BrowserTreeListCtrl::ReadFolderStates(wxTreeItemId& item)
{
  if(item.IsOk())
  {
    tree_node * node = GetTreeNodeFromId(item);

    // can't use HasChildren b/c if this is supposed to be a folder, but it is empty,
    // it will report false, so use the tree node data to guide
    if(node && node->get_type() == TF_TREE_FOLDER)
    {
      if(node->get_state() == TF_TREE_FOLDER_CLOSED)
      {
        Collapse(item);
      }
      else
      {
        Expand(item);

        wxTreeItemIdValue cookie;
        wxTreeItemId child = GetFirstChild(item, cookie);
        while(child.IsOk())
        {
          ReadFolderStates(child);
          child = GetNextChild(item, cookie);
        }
      }
    }
  }
}

void BrowserTreeListCtrl::UpdateAppLibStates()
{
  wxTreeItemId root = GetRootItem();
  UpdateAppLibStates(root);
}


// copy the folder state from the source tree house to the target tree control
// uses cached data
void BrowserTreeListCtrl::UpdateAppLibStates(wxTreeItemId& item)
{
  if(item.IsOk())
  {
    browserblob * blob = GetBrowserBlob(item);
    if(blob && blob->get_base() != NULL &&
       (blob->GetBlobType() == browserblob::BT_OBJECT || blob->GetBlobType() == browserblob::BT_APP_LIB))
    {
      BaseSymbol * bs =  (BaseSymbol *)blob->get_base();
      BrowserView * bview = (BrowserView*) GetView();
      if(blob->GetType() == EV_APPL_LIB && bview != NULL)
      {
        bview->updateAppLibItemState(item, bs);
      }
      return;
    }

    if(HasChildren(item))
    {
      wxTreeItemIdValue cookie;
      wxTreeItemId child = GetFirstChild(item, cookie);
      while(child.IsOk())
      {
        UpdateAppLibStates(child);
        child = GetNextChild(item, cookie);
      }
    }
  }
}

void BrowserTreeListCtrl::SetItemForeground(wxTreeItemId& item, const wxColour& newColor, browserblob::BT_CONTENT_TYPE type, bool recursive)
{
  browserblob * blob = GetBrowserBlob(item);
  if(item.IsOk() && newColor.IsOk())
  {
    if(blob && blob->GetBlobType() == type)
    {
      SetItemTextColour(item, newColor);
    }

    if(HasChildren(item) && recursive)
    {
      wxTreeItemIdValue cookie;
      wxTreeItemId child = GetFirstChild(item, cookie);
      while(child.IsOk())
      {
        SetItemForeground(child, newColor, type, recursive);
        child = GetNextChild(item, cookie);
      }
    }
  }
}

bool BrowserTreeListCtrl::SearchString(wxFindDialogEvent& event)
{
  int evFlags = event.GetFlags();

  int flags = 0;
  if(!(event.GetFlags() & wxFR_WHOLEWORD)) flags |= wxTL_MODE_FIND_PARTIAL;
  if(!(event.GetFlags() & wxFR_MATCHCASE)) flags |= wxTL_MODE_FIND_NOCASE;
  if(event.GetFlags() & wxFR_DOWN) flags |= wxTL_MODE_NAV_FULLTREE;// find next

  int dir = (evFlags & TT_FR_DOWN) == 0 ;
  bool whole_word = ( evFlags & TT_FR_WHOLEWORD) != 0 ;
  bool csen = (evFlags & wxFR_MATCHCASE) != 0;
  bool wrap = (evFlags & TT_FR_WRAP) != 0;
  bool regex = (evFlags & TT_FR_REGEXP) != 0;


  wxTreeItemId selectedItem =  GetSelection();
  wxTreeItemId beginItem;
  wxEventType type = event.GetEventType();
  if( selectedItem.IsOk())
  {
    beginItem = selectedItem;
  }else return false;

  wxTreeItemId foundItem = FindItemR (beginItem, event.GetFindString(), dir,
                                      whole_word, csen, wrap, regex, flags|wxTL_MODE_NAV_FULLTREE);

  if(!foundItem.IsOk())
  {
    wxBell();
    TTFindReplaceDialog * dlg = (TTFindReplaceDialog*)event.GetDialog();
    wxString strInfo = "There are no more matches.";
    dlg->SetInfoString(strInfo);
  }
  else
  {
    EnsureVisible(foundItem);
    SelectItem(foundItem);
  }
  return(true);
}


ewView *BrowserTreeListCtrl::GetView()
{
  return(m_view);
}

void BrowserTreeListCtrl::SetView(ewView *view)
{
  m_view = view;
}

// deals with the external ref browser behaviors. Can operate on Objects, Object Type folders
void BrowserTreeListCtrl::OnUnoMenu (wxCommandEvent &event)
{
  // never skip this one.
  event.Skip(false);

  // 140515 MEM 2012-02-17 clear the created base pointer since we're doing something different
  IdeApplication * ideApp = dynamic_cast<IdeApplication*>(wxTheApp);
  if (ideApp) ideApp->SetCreatedBaseSymbol(NULL);

  IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(!UnisonCanAccessSharedMemory() || !tryShmLock ) // is the semaphore avaliable?
  {
    if(frame)frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
    else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
    return;
  }
  int id = event.GetId();
  {

  wxArrayTreeItemIds selections; // items that were selected for the show menu
  GetSelections(selections);

  BrowserView * view = (BrowserView*)GetView();
  IdeBrowserDocument *bdoc = (IdeBrowserDocument*)view->GetDocument();
  switch( id )
  {
    case IDE_BROWSER_NEW_EXTERNAL_REF:
      {
        if (NewExternalRefDialog(this))
        {
            view->FillTree();
        }
      }
      break;
    case IDE_BROWSER_MOVE_TO_REF_OBJECT:
      {
                                                                  // do not allow new extref file creation on protected programs
        EVO_ExternalRef * targetExtRef = ewFindExternalRef(this, !stgcore::Encryption::IsProtectedProgram());

        if(targetExtRef)
        {
          // we already cached the selections. unselect everything so we don't include extraneous items
          UnselectAll();

          ewBaseSymbolArray objList;
          int answer = wxID_OK;
          bool askedOnce = false; // we only want to ask once per move operation

          for(int it = 0; it < selections.GetCount() && answer == wxID_OK; it++)
          {
            wxTreeItemId selectedId = selections[it];
            browserblob *blob = GetBrowserBlob(selectedId);
            tree_node * node = GetTreeNodeFromId(selectedId);

            // added check for blob !== NULL 2009-11-09 MEM
            if(blob &&
               (blob->GetBlobType() == browserblob::BT_OBJECT || blob->GetBlobType() == browserblob::BT_EXTERNAL_FILES)
               && BT_ACTION_HAS_MOVE(bdoc->GetPermission(blob->GetType())))
            {
              BaseSymbol * bs = (BaseSymbol*)blob->get_base();

              if(bs)
              {
                // 127373 1/18/2010
                // NeedsAdjust will return true if the object will require its
                if(!askedOnce && EVO_ExternalRef::NeedsAdjust(bs,targetExtRef))
                {
                  wxString message;
                  if (selections.GetCount() > 1)
                  {
                    message = wxT("Moving the selected objects will require adjustments to their relative paths. Ok to continue?");
                  }
                  else
                  {
                    message = wxString::Format( wxT("Moving %s will require adjustments to its relative path. Ok to continue?"), bs->GetName());
                  }

                  wxMessageDialog dialog(this, message, wxT("Moving to External Reference"), wxICON_QUESTION|wxCANCEL|wxOK);

                  {
                    SharedMemory::reverse_lock reverseShmLock;
                    answer = dialog.ShowModal();
                  }
                  dialog.Show(false);
                  dialog.Refresh();

                  askedOnce = true;
                }
                objList.Add(bs);
              }
            }
          }

          if(answer == wxID_OK)
          {
            wxString targetName = ewGetExtRefName(targetExtRef);

            for(int obj = 0; obj < objList.GetCount(); obj++)
            {
              BaseSymbol* bs = objList[obj];
              ewBaseSymbolArray subflow_contents;

              // if this is a shared subflow, then we'd better collect its test groups
              if(bs && bs->GetType() == EV_SHARED_SUBFLOW)
              {
                EVO_SharedSubFlow * ssubFlow = (EVO_SharedSubFlow *)bs;

                EVO_SubFlow * sf = ssubFlow->GetSubFlow(0);
                if(sf)
                {
                  int num_nodes = sf->GetNumberOfNodes();
                  for(int ii = 0; ii < num_nodes; ii++)
                  {
                    EVO_FlowNode * fnode = sf->GetFlowNode(ii);
                    if(fnode)
                    {
                      EVO_SharedFlowNode* shNode = fnode->GetSharedFlowNode();
                      if(ewIsATestGroup(shNode))
                      {
                        subflow_contents.Add(shNode);
                      }
                    }
                  }
                }
              }

              if (bs && EVO_ExternalRef::MoveObject(bs, targetExtRef))
              {
                if(bs->GetType() == EV_SHARED_SUBFLOW)
                {
                  subflow_contents.Add(bs);
                  bdoc->RemoveEnvisionObject(subflow_contents, BT_ACTION_MOVE, true);
                }
                else
                {
                  bdoc->RemoveEnvisionObject(bs, BT_ACTION_MOVE);
                }

                bdoc->AddEnvisionObject(bs, BT_SELECT_ITEM);
              }
              else if(bs && !targetName.IsEmpty())
              {
                wxString objName = bs->GetName();
                if(bs->GetType() == EV_EXTERNAL_REF)
                {
                  objName = ewGetExtRefName((EVO_ExternalRef*)bs);
                }
                wxString message = wxString::Format( wxT("Unable to move %s into %s"),
                                                     objName.IsEmpty() ? wxT("an object") : objName.c_str(),
                                                     targetName.c_str());
                wxLogMessage(message);

              }
            }
          }
        }
      }
      break;
    case IDE_BROWSER_MOVE_OUTOF_REF_OBJECT:
      {
        int answer = wxID_OK;
        bool askedOnce = false; // we only want to ask once per move operation

        // we already cached the selections. unselect everything so we don't include extraneous items
        UnselectAll();

        ewBaseSymbolArray obj_list;  // list of objects that will have the delete called on them
        ewBaseSymbolArray pending_move; // list of all objects (visible & nonvisible) that are scheduled for moving

        int has_objects = 0;       // so we know how to show the warnings
        int has_external_refs = 0;// so we know how to show the warnings
        bool has_subflows = false; // so we know how to show the warnings

        DeNestSelected(selections, has_objects, has_external_refs, obj_list, pending_move, has_subflows);

        for(int it = 0; it < obj_list.GetCount() && answer == wxID_OK && !askedOnce; it++)
        {
          BaseSymbol* bs = obj_list[it];

          // 127373 1/18/2010
          // NeedsAdjust will return true if the object will require its
          if(EVO_ExternalRef::NeedsAdjust(bs, NULL))
          {
            wxString message;
            if (selections.GetCount() > 1)
            {
              message = wxT("Moving the selected objects will require adjustments to their relative paths. Ok to continue?");
            }
            else
            {
              message = wxString::Format( wxT("Moving %s will require adjustments to it's relative paths. Ok to continue?"), bs->GetName());
            }

            wxMessageDialog dialog(this, message, wxT("Moving to Test Program"), wxICON_QUESTION|wxCANCEL|wxOK);

            {
              SharedMemory::reverse_lock reverseShmLock;
              answer = dialog.ShowModal();
            }
            dialog.Show(false);
            dialog.Refresh();

            askedOnce = true;
          }
        }
        if(answer == wxID_OK)
        {
          for(int it = 0; it < obj_list.GetCount(); it++)
          {
            BaseSymbol* bs = obj_list[it];

            ewBaseSymbolArray subflow_contents;

            // if this is a shared subflow, then we'd better collect its test groups
            if(bs && bs->GetType() == EV_SHARED_SUBFLOW)
            {
              EVO_SharedSubFlow * ssubFlow = (EVO_SharedSubFlow *)bs;

              EVO_SubFlow * sf = ssubFlow->GetSubFlow(0);
              if(sf)
              {
                int num_nodes = sf->GetNumberOfNodes();
                for(int ii = 0; ii < num_nodes; ii++)
                {
                  EVO_FlowNode * fnode = sf->GetFlowNode(ii);
                  if(fnode)
                  {
                    EVO_SharedFlowNode* shNode = fnode->GetSharedFlowNode();
                    if(ewIsATestGroup(shNode))
                    {
                      subflow_contents.Add(shNode);
                    }
                  }
                }
              }
            }

            if (BT_ACTION_HAS_MOVE(bdoc->GetPermission(bs->GetType())))
            {
              if (EVO_ExternalRef::MoveObjectToBegin(bs))
              {
                if(bs && bs->GetType() == EV_SHARED_SUBFLOW)
                {
                  subflow_contents.Add(bs);
                  bdoc->RemoveEnvisionObject(subflow_contents, BT_ACTION_MOVE, true);
                }
                else
                {
                  bdoc->RemoveEnvisionObject(bs, BT_ACTION_MOVE);
                }
                bdoc->AddEnvisionObject(bs, BT_SELECT_ITEM);
              }
              else if(bs)
              {
                wxString objName = bs->GetName();
                if(bs->GetType() == EV_EXTERNAL_REF)
                {
                  objName = ewGetExtRefName((EVO_ExternalRef*)bs);
                }
                wxString message = wxString::Format( wxT("Unable to move %s into the Test Program"),
                                                     objName.IsEmpty() ? wxT("an object") : objName.c_str());
                wxLogMessage(message);
              }
            }
          }
        }
      }
      break;
  }
}
  if (id == IDE_BROWSER_NEW_EXTERNAL_REF)
  {
    // WaitFor... releases the semaphore for us
	  WaitForObjectProcessorDone();
  }
}
void BrowserTreeListCtrl::closeBaseSymbols(const ewBaseSymbolArray& bsList)
{
  BrowserView * view = (BrowserView*)GetView();
  if(view == NULL ){ return;}

  ewDocManager * docManager = view->GetDocumentManager();
  if(docManager == NULL ){ return;}

  IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(!UnisonCanAccessSharedMemory() || !tryShmLock ) // is the semaphore avaliable?
  {
   if(frame)frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
   else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
   return;
  }

  for(int ii = 0; ii < bsList.GetCount(); ii++)
  {
    BaseSymbol* bs = bsList[ii];
    if(bs && bs->GetDisplayName())
    {
      ewDocument * doc = (ewDocument *)docManager->FindDocument(bs->GetDisplayName(), ewDOCVIEW_OBJECT);
      while(doc != NULL)
      {
        docManager->CloseDocument(doc, true);
        doc = (ewDocument *)docManager->FindDocument(bs->GetDisplayName(), ewDOCVIEW_OBJECT);
      }
    }
  }
}

bool ListContainsType(ewBaseSymbolArray& obj_list, ev_type this_type)
{
  for(int obj = 0; obj < obj_list.GetCount(); obj++)
  {
      BaseSymbol * bs = obj_list[obj];
      if(bs && bs->GetType() == this_type)
      {
        return true;
      }
  }
  return false;
}
void BrowserTreeListCtrl::DeNestSelected(wxArrayTreeItemIds& selections, int& has_objects, int& has_external_refs,
                                         ewBaseSymbolArray& obj_list, ewBaseSymbolArray& pending, bool& has_subflows)
{
  has_subflows = false;

        int num_selected = selections.GetCount();

        for(int obj = 0; obj < num_selected; obj++)
        {
            wxTreeItemId itemId = selections[obj];
            browserblob * itemBlob = GetBrowserBlob(itemId);
            if(itemBlob->GetBlobType() == browserblob::BT_OBJECT
               || itemBlob->GetBlobType() == browserblob::BT_APP_LIB
               || itemBlob->GetBlobType() == browserblob::BT_IMM_MODE
               || itemBlob->GetBlobType() == browserblob::BT_EXTERNAL_FILES)
            {
        BaseSymbol * bs = (BaseSymbol*)itemBlob->get_base();

        // make sure it isn't in an external ref already in the list
      if(ewBaseSymbolIndex(pending,bs) == wxNOT_FOUND)
        {
            if(bs->GetType() == EV_EXTERNAL_REF)
            {
              has_external_refs++;

              // add the full contents of the nest this includes objects in nested external references
              ewGetExternalRefContents((EVO_ExternalRef*)bs, pending, true);
            }
            else
            {
              has_objects++;

          // If this is a subflow, then we need to flag that its contents are pending delete too.
          // this will allow us to close any open editor that contains one of these.
          if(bs->GetType() == EV_SHARED_SUBFLOW)
          {
            has_subflows = true;
            EVO_SharedSubFlow * ssubFlow = (EVO_SharedSubFlow *)bs;
            EVO_SubFlow * sf = ssubFlow->GetFirstSubFlow();
            if(sf)
            {
              int num_nodes = sf->GetNumberOfNodes();
              for(int ii = 0; ii < num_nodes; ii++)
              {
                EVO_FlowNode * fnode = sf->GetFlowNode(ii);
                if(fnode)
                {
                  EVO_SharedFlowNode *sharedFlowNode = fnode->GetSharedFlowNode();
                  pending.Add(sharedFlowNode);
                }
              }
            }
          }
            }
            obj_list.Add(bs);
            pending.Add(bs);
        }
      }

    if(!has_subflows)
    {
      // check the whole list as we only did a quick check
      has_subflows = ListContainsType(obj_list, EV_SHARED_SUBFLOW);
    }
  }
}

void BrowserTreeListCtrl::On3rdPartyMenu(wxCommandEvent& event)
{
  wxTreeItemId selection = GetSelection();

  if (selection.IsOk())
  {
	browserblob *bdata = (browserblob *)GetBrowserBlob((wxTreeItemId&)selection);
	if (bdata)
	{
	  // this is either an object name or a file name
	  wxString itemText;
	  if (bdata->CanOpenFile())
	  {
		itemText = bdata->GetVariableString(0);
	  }
	  else
	  {
		itemText = GetItemText(selection);
	  }

	  int which_lp = (int)event.GetId() - IDE_BROWSER_3rdPartyMenu; // get the lp index to use
	  if (which_lp >= 0 && which_lp < mylaunchpoints.size())
	  {
		ToolManager::LaunchPoint lp = mylaunchpoints[which_lp];
		string result;
		if (lp.GetObjectType().empty())
		{
		  result = lp.LaunchTool();
		}
		else
		{
		  result = lp.LaunchTool(itemText.c_str());
		}
		if (!result.empty())
		{
		  UnisonSetStatusText(result.c_str());
		}
	  }
	}
  }
}


// deals with the general browser behaviors. So far, these are non
// view specific.
void BrowserTreeListCtrl::OnBrowserMenu (wxCommandEvent &event)
{
  // never skip this one.
  event.Skip(false);

  // 140515 MEM 2012-02-17 Clear the created base symbol pointer as we're doing something different
  IdeApplication * ideApp = dynamic_cast<IdeApplication*>(wxTheApp);
  if (ideApp) ideApp->SetCreatedBaseSymbol(NULL);

  IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(!UnisonCanAccessSharedMemory() || !tryShmLock ) // is the semaphore avaliable?
  {
    if(frame)frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
    else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
    return;
  }

  BrowserView * view = (BrowserView*)GetView();
  if(view == NULL || frame == NULL){ return;}

  IdeBrowserDocument* bdoc = (IdeBrowserDocument*)view->GetDocument();
  wxArrayTreeItemIds selections; // items that were selected for the show menu
  GetSelections(selections);

  int id = event.GetId();
  switch( id )
  {
    case IDE_BROWSER_SAVE_SELECTED:
    case IDE_BROWSER_SAVE_AS_SELECTED:
      {
        view->DoObjectSave(id);
        event.Skip(false);
      }
      break;

    case OVERLAY_FILE:
    case OVERLAY_SELECTED:
       {
         view->DoObjectOverlay(id);
         event.Skip(false);
       }
       break;

    case COLLAPSE_ALL_ID:
    case IDE_BROWSER_COLLAPSE_ALL:
      {
        wxTreeItemId rootId = GetRootItem();
        if(IsExpanded(rootId))
        {
          CollapseAll (rootId);
        }
      }
      break;
    case EXPAND_ALL_ID:
    case IDE_BROWSER_EXPAND_ALL:
      {
        wxTreeItemId rootId = GetRootItem();
        ExpandAll(rootId);
      }
      break;
    case IDE_BROWSER_COLLAPSE_SELECTED:
      {
        int num_ids = selections.GetCount();
        for(int ii = 0; ii < num_ids; ii++)
        {
          wxTreeItemId itemId = selections.Item(ii);
          if(itemId.IsOk() && IsExpanded(itemId))
          {
            Collapse(itemId);
          }
        }
      }
      break;
    case IDE_BROWSER_EXPAND_SELECTED:
      {
        int num_ids = selections.GetCount();
        for(int ii = 0; ii < num_ids; ii++)
        {
          wxTreeItemId itemId = selections.Item(ii);
          if(itemId.IsOk())
          {
            Expand(itemId);
          }
        }
      }
      break;
    case IDE_BROWSER_NEW_OBJECT:
      {
        // IDE_BROWSER_NEW_OBJECT is called to create an object using the NewObjectDialog.
        // For new objects, it can be used on BT_PROGRAM_FILE folder, BT_OBJECT_FILES_FOLDER,  BT_OBJECT_TYPE_FOLDER or
        // the BT_OBJECT  blob types.
        // o- If this is a Test program folder or "Object Files" folder, then get the list of create-able type strings from the document.
        // o- If this is an object type folder, then we cycle through the selections and add the type string to the list of create-able type strings
        browserblob * blob = GetBrowserBlob(GetActiveItem());
        if(blob == NULL || bdoc == NULL){
          return;
        } // not sure how this could happen, but protect for as long as possible

        wxArrayString types_to_allow;
        wxString type_seed = wxEmptyString;

        int num_ids = selections.GetCount();
        bool hasSameParent = HaveSameParent(selections);
        bool allowed = view->IsAllowedOn(BT_ACTION_NEW, blob->GetType());

        // scope the allowed types to those selected.// 147751 MEM 2013-04-22 Added built in alias map and format set support
        if(allowed &&
           ((blob->GetBlobType() == browserblob::BT_OBJECT_TYPE_FOLDER && num_ids == 1)
            || ((blob->GetBlobType() == browserblob::BT_OBJECT || blob->GetBlobType() == browserblob::BT_ALIAS_MAP_FILE
                 ||  blob->GetBlobType() == browserblob::BT_FORMAT_SET_FILE) && hasSameParent)))
        {
          // we only allow this envision type
          ev_type theType = blob->GetType();
          types_to_allow.Add(ewObjectTypeName(theType));
        }
        else if((blob->GetBlobType() == browserblob::BT_APP_LIB_FOLDER && num_ids == 1)
                || (blob->GetBlobType() == browserblob::BT_APP_LIB))
        {
          types_to_allow.Add(ewObjectTypeName(EV_APPL_LIB));
        }
        else if((blob->GetBlobType() == browserblob::BT_IMM_MODE_FOLDER && num_ids == 1)
                || (blob->GetBlobType() == browserblob::BT_IMM_MODE))
        {
          types_to_allow.Add(ewObjectTypeName(EV_IMM_MODE));
        }
        else
        { // otherwise, show everything
          types_to_allow = bdoc->GetAllowedTypes();
        }

        int num_allowed = types_to_allow.GetCount();
        if(num_allowed > 0)
        {
          if(num_allowed == 1)
          {
            type_seed = types_to_allow.Item(0);
          }
          NewObjectDialog dlog(this, wxT("Name:"),wxT("Create a new object"), types_to_allow, type_seed);
          if(types_to_allow.GetCount() == 1)
          {
            wxString uniqueName = ewGenerateName(ewGetTypeFromString(type_seed));
            dlog.SetValue(uniqueName);
          }
          int returnCode = wxID_ANY;
          {
            SharedMemory::reverse_lock reverseShmLock;
            returnCode = dlog.ShowModal();
          }
          if(returnCode == wxID_OK)
          {
            // 140515 MEM 2012-02-17 The client message handling should do it all
            IdeApplication * ideApp = dynamic_cast<IdeApplication*>(wxTheApp);
            if (ideApp) ideApp->SetCreatedBaseSymbol(dlog.GetCreateBaseSymbol());
            view->FillTree();
          }
        }
      }
      break;
    case IDE_BROWSER_DELETE_OBJECT:
      {
        int answer = wxID_OK; // we have clean slate...
        ewBaseSymbolArray obj_list;  // list of objects that will have the delete called on them
        ewBaseSymbolArray pending_delete; // list of all objects (visible & nonvisible) that are scheduled for delete
        int has_objects = 0;       // so we know how to show the warnings
        int has_external_refs = 0;// so we know how to show the warnings
        bool has_subflows = false; // so we know how to show the warnings

        DeNestSelected(selections, has_objects, has_external_refs, obj_list, pending_delete, has_subflows);

        if(pending_delete.GetCount() <= 0)
        {
            return;
        }

        bool auto_save_check = frame->GetSettings()->GetBool("/Browser/AutoDelete");
        if(has_objects != 0 && has_subflows)
        {
          // check the project state -- it should be good!
          int returncode = wxID_ANY;  // the results of the dialog box interaction
          wxString msg = wxT("Deleting SubFlows will also delete the TestGroups and "\
                             "ConcurrentTestGroups contained in it.\n\nOK to delete ");
          if(pending_delete.GetCount() > 1)
          {
            msg += wxT("the selected objects from memory?");
          }
          else
          {
            msg += wxT("\"");
            msg += GetItemText(selections[0]);
            msg += wxT("\"");

            msg += wxT(" from memory?");
          }

          // create the custom dialog box
          returncode = wxMessageBox(  msg, wxT("Warning"), wxOK | wxCANCEL |wxCENTRE, frame );
          if( returncode != wxOK ) // cancel or escape
          {
            return; // do nothing
          }
        }
        else if (has_objects != 0 && auto_save_check == false ) // we should do the dialog box
        {
            wxString msg = wxT("This operation cannot be undone.\nOK to delete ");
            if(pending_delete.GetCount() > 1)
            {
              msg += wxT("the selected objects from memory?");
            }
            else
            {
              msg += wxT("\"");
              msg += GetItemText(selections[0]);
              msg += wxT("\"");

              msg += wxT(" from memory?");
            }
            answer = LtxDontAskDialog (frame, wxT("Warning"), msg, wxT("/Browser/AutoDelete"));
        }
        else
        {
          if (has_objects > 0) wxLogMessage(wxT("Delete warning was suppressed because AutoDelete was set"));
        }
        if(answer == wxID_OK)
        {
          wxBusyCursor wait_for_me;

          // close any open documents pertaining to the objects about to be deleted
          closeBaseSymbols(pending_delete);  // 143919 MEM 2012-08-08 .

          EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // 146032 04-15-2013 MEM warn there are a bunch of messages coming
          EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 04-15-2013 So no other messages are sent
          XFlush(DisplayP);            // now flush that message out quickly         // now actually "delete" them

          for(int obj = 0; obj < obj_list.GetCount(); obj++)
          {
              BaseSymbol * bs = obj_list[obj];
              if(bs && bs->GetType() == EV_EXTERNAL_REF)
              {
                EVO_ExternalRef * eref = (EVO_ExternalRef*)bs;
                wxString erefName = ewGetExtRefFullName(eref);
                wxString question = wxString::Format("Ok to delete %s and it's contents from memory?",
                                                     erefName.c_str());
                // ask question here
                if (LTXMessageDialog(question, wxT("Warning"), wxICON_QUESTION | wxOK | wxCANCEL, frame ) == wxID_OK)
                {
                  // if ok, then delete the external reference's contents here
                  eref->DeleteAllObjects();
                  ewSafeDestructor(bs);
                }
              }
              else if(BT_ACTION_HAS_DELETE(bdoc->GetPermission(ewGetType(bs))))
              {
                if(bs->GetType() == EV_IMM_MODE)
                {
                    frame->ImmediateObjectDeleted(bs);
                }
                ewSafeDestructor(bs);// now actually "delete" them
              }
            }
          EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 04-15-2013 So no other messages are sent
          EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST); // 146032 04-15-2013 MEM warn there are a bunch of messages coming
          XFlush(DisplayP);            // now flush that message out quickly
          }
          // collect the client messages....
        }
      break;
    case IDE_BROWSER_CUT_OBJECT: /// TODO: future phase will implement cut/copy/paste as momentos/mime objects
      break;
    case IDE_BROWSER_COPY_OBJECT:
      {
        int num_to_open = selections.GetCount();
        wxString mycontents;

        // copy the data into an all encompansing wxString separating items by \n's.
        for(int ii = 0; ii < num_to_open; ii++)
        {
          wxTreeItemId selectdId = selections.Item(ii);
          if(selectdId.IsOk())
          {
            mycontents.Append(GetItemText(selectdId));
            if(ii != num_to_open-1)
            {
              mycontents.Append("\n");
            }
          }
        }

        // now stuff this into the paste buffer
        if(!mycontents.IsEmpty()&& wxTheClipboard->Open())
        {
          // This data object is held by the clipboard, so do not delete them
          wxTheClipboard->SetData( new wxTextDataObject(mycontents));
          wxTheClipboard->Close();
        }
      }
      break;
    case IDE_BROWSER_OPEN_OBJECT:
      {

        int num_to_open = selections.GetCount();

        // go through them twice, first to initialize any test object
        // that needs it and then to actually open it

        SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
        for(int ii = 0; ii < num_to_open; ii++)
        {
          wxTreeItemId selectdId = selections.Item(ii);
          browserblob * blob = GetBrowserBlob(selectdId);

          // MEM 2012-04-16 SPR 142201 - fixed so I could open multiple TestGroups/ConcurrentTestGroups
          // at the same time.
          if(selectdId.IsOk() && blob && ewIsATestGroup((const BaseSymbol*)blob->get_base())
             && tryShmLock ) // is the semaphore avaliable?
          {
            // MEM 2012-04-16 SPR 142201 - fixed so I could open multiple TestGroups/ConcurrentTestGroups
            // at the same time.
            BaseSymbol * test = ewExtractTestGroup((BaseSymbol*)blob->get_base());

            // 143556 MEM 2012-07-25
            if(test && test->GetType() == EV_TESTGROUP)
            {
               UNO_TestGroup* tobj = (UNO_TestGroup*)test;
               if(tobj && !tobj->AmIRegistered())
               {
                 frame->SetCurrentObject(tobj);
                 tobj->IsBeingLoadedByTestTool();
                 frame->SetCurrentObject(NULL);
               }
            }
            // 143556 MEM 2012-07-25
            else if(test && test->GetType() == EV_CTESTGROUP)
            {
               UNO_CTestGroup* tobj = (UNO_CTestGroup*)test;
               if(tobj && !tobj->AmIRegistered())
               {
                 frame->SetCurrentObject(tobj);
                 tobj->IsBeingLoadedByTestTool();
                 frame->SetCurrentObject(NULL);
               }
            }
          }
        }

        frame->Update();
        for(int ii = 0; ii < num_to_open; ii++)
         {
           wxTreeItemId selectdId = selections.Item(ii);
           browserblob * blob = GetBrowserBlob(selectdId);

           // 147751 MEM 2013-04-22 Added built in alias map and format set support
           if(selectdId.IsOk() && blob &&
               ( blob->GetBlobType() == browserblob::BT_OBJECT
                 || blob->GetBlobType() == browserblob::BT_ALIAS_MAP_FILE
                 ||  blob->GetBlobType() == browserblob::BT_FORMAT_SET_FILE
                 ||  blob->GetBlobType() == browserblob::BT_APP_LIB
                 ||  blob->GetBlobType() == browserblob::BT_IMM_MODE))
            {
             ExamineItem(selectdId, true);
           }

           else if(selectdId.IsOk() && (blob &&
                  (blob->GetBlobType() == browserblob::BT_GLOBAL_PATHS)))
           {
             ExamineGlobalPaths();
           }

          }
        }
      break;
    case IDE_BROWSER_CLONE_OBJECT:
      {
        browserblob * blob = GetBrowserBlob(GetActiveItem());
        // 147751 MEM 2013-04-22 Added built in alias map and format set support
        if(blob == NULL || (blob->GetBlobType() != browserblob::BT_OBJECT
           && blob->GetBlobType() != browserblob::BT_ALIAS_MAP_FILE
           &&  blob->GetBlobType() != browserblob::BT_FORMAT_SET_FILE) || blob->get_base() == NULL
           || !view->IsAllowedOn(BT_ACTION_CLONE, blob->GetType())) {
          return;
        } // not sure how this could happen, but protect for as long as possible

        wxString seed = blob->GetType() != EV_NOTHING ? ewGenerateName(blob->GetType()) : wxString(wxEmptyString);
        wxString input = wxGetTextFromUser(wxT("Clone Name:"), wxT("Clone"), seed);

        SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
        if(!input.IsEmpty() && tryShmLock ) // is the semaphore avaliable?
        {
          BaseSymbol * obj = cloneFactory(input, (BaseSymbol*)blob->get_base());

          IdeApplication * ideApp = dynamic_cast<IdeApplication*>(wxTheApp);
          if (ideApp) ideApp->SetCreatedBaseSymbol(obj); // clear this out regardless what we're doing.

        }
      }
      break;
    case IDE_BROWSER_SHOW_ANCESTORS:
      {
        // show ancestor dialog
        wxTreeItemId itemId = GetActiveItem();
        browserblob * blob = GetBrowserBlob(itemId);
        // 147751 MEM 2013-04-22 Added built in alias map and format set support
        if(blob && (blob->GetBlobType() == browserblob::BT_OBJECT
                    || blob->GetBlobType() == browserblob::BT_ALIAS_MAP_FILE
                    || blob->GetBlobType() == browserblob::BT_FORMAT_SET_FILE) && blob->get_base())
        {
          BaseSymbol* bs = (BaseSymbol*)blob->get_base();
          if(bs->NumAncestors() < 1)
          {
            wxString msg = wxString::Format(wxT("%s does not have any ancestors"), bs->GetDisplayName()?bs->GetDisplayName(): "Selected object");   //hnalband: SPR158948 - fixed spelling error from "ansestors" to "ancestors".
            LTXMessageDialog(msg, wxT("Show Ancestors"), wxICON_INFORMATION , this);
          }
          else
          {
            wxArrayString choices;
            int num = bs->NumAncestors();
            for(int ii = 0; ii < num; ii++)
            {
              BaseSymbol * ancestorBs = ewBaseStatusObjToBaseSymbol(bs->GetAncestor(ii));
              if (ancestorBs && ancestorBs->GetDisplayName())
              {
                wxString theChoice = ewObjectTypeName(ancestorBs->GetType());
                theChoice += wxT(" : ");
                theChoice += ancestorBs->GetDisplayName();
                choices.Add(theChoice);
              }
            }
            choices.Sort();
            wxString caption = wxString::Format(wxT("%s"), wxT("Show Ancestors"));
            if(bs->GetDisplayName())
            {
              caption = wxString::Format(wxT("%s for \"%s\""), wxT("Show Ancestors"), bs->GetName());
            }
            LTXShowListDialog(this, caption, choices);
          }
        }
      }
      break;
    case IDE_BROWSER_RENAME_OBJECT:
      {
        wxTreeItemId itemId = GetActiveItem();
        browserblob * blob = GetBrowserBlob(itemId);
        if(blob == NULL || blob->GetBlobType() != browserblob::BT_OBJECT  || blob->get_base() == NULL
           || !view->IsAllowedOn(BT_ACTION_RENAME, blob->GetType())) {
          return;
        } // not sure how this could happen, but protect for as long as possible

        frame->renameObject((BaseSymbol*)blob->get_base());
      }
      break;
  }
  // instruct event processing that we have dealt with this event
  // and to go away and never darken our doors again.
  event.Skip(false);
}

void BrowserTreeListCtrl::OnAppLibCommand (wxCommandEvent &event)
{
  IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
  wxTreeItemId selectedItem = GetActiveItem();
  browserblob * blob = GetBrowserBlob(selectedItem);
  bool reload = false;

  int id = event.GetId();
  switch( id )
  {
    case IDE_BROWSER_ALIB_DEBUG_ALL:
    case IDE_BROWSER_ALIB_OPTIM_ALL:
      {
        if(!UnisonCanExecGhost() || UnisonCompileInProcess())
        {
          if (frame)frame->SetStatusText(wxT("Cannot change the library state while the system is busy"));
          return;
        }

        // figure out are we really doing all
        bool doAll = (blob &&
            (blob->GetBlobType() == browserblob::BT_APP_LIB_FOLDER
             || (blob->GetBlobType() == browserblob::BT_OBJECT_TYPE_FOLDER && blob->GetType() == EV_APPL_LIB)));

        int answer = wxID_OK;
        bool auto_save_check = frame->GetSettings()->GetBool("/Browser/AutoCompile");
        if(!auto_save_check)
        {
          wxString msg = wxT("Changing the library build type requires a rebuild \n"\
                             "and reload of the library. Ok to continue?");
          if(doAll)
          {
            msg = wxT("Changing the library build type requires a rebuild \n"\
                      "and reload of the libraries. Ok to continue?");
          }
          answer = LtxDontAskDialog (frame, wxT("Warning"), msg, wxT("/Browser/AutoCompile"));
        }

        SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
        if( answer != wxID_OK || !UnisonCanExecGhost() // requires READY
            || !tryShmLock)
        {
          return;
        }

        ewDocManager * docManager = m_view->GetDocumentManager();
        IdeCompileDocument *compileme = (IdeCompileDocument *)docManager->FindDocument("Compile", ewDOCVIEW_SERVICE );

        if(compileme == NULL) // create and initialize the service
        {
          compileme = (IdeCompileDocument *) docManager->CreateService( "Compile", wxDOC_SILENT, 0 );
          compileme->SetFrame( frame );
        }

        // figure out are we really doing all
        if(doAll)
        {
          // doing all
          globalAppLibCache.SetLibraryType(id == IDE_BROWSER_ALIB_OPTIM_ALL);
          ewBaseSymbolArray baseSymbolArray;
          if (compileme) compileme->Build(baseSymbolArray, true);
        }
        else
        {
          wxArrayTreeItemIds selectedItems;
          int numSelected = GetSelections(selectedItems);

          ewBaseSymbolArray baseSymbolArray;
          for(int ii = 0; ii < numSelected; ii++)
          {
            wxTreeItemId currentId = selectedItems[ii];
            browserblob * objBlob = GetBrowserBlob(currentId);
            if(objBlob && objBlob->GetType() == EV_APPL_LIB)
            {
              baseSymbolArray.Add((BaseSymbol*)objBlob->get_base());
            }
          }
          globalAppLibCache.SetLibraryType(baseSymbolArray, id == IDE_BROWSER_ALIB_OPTIM_ALL);
          if (compileme) compileme->Build(baseSymbolArray, true);
        }
      }
     break;
    case IDE_BROWSER_ALIB_RELOAD_ALL: reload = true;
    case IDE_BROWSER_ALIB_BUILD_ALL: /// Build All
    case IDE_BROWSER_ALIB_FORCE_ALL:
      {
        ewDocManager * docManager = m_view->GetDocumentManager();
        IdeCompileDocument *compileme = (IdeCompileDocument *)docManager->FindDocument("Compile", ewDOCVIEW_SERVICE );

        if(compileme == NULL) // create and initialize the service
        {
          compileme = (IdeCompileDocument *) docManager->CreateService( "Compile", wxDOC_SILENT, 0 );
          compileme->SetFrame( frame );
        }

        if(compileme != NULL)
        {
          if(blob &&
             (blob->GetBlobType() == browserblob::BT_APP_LIB_FOLDER
              || (blob->GetBlobType() == browserblob::BT_OBJECT_TYPE_FOLDER && blob->GetType() == EV_APPL_LIB)))
          {
            ewBaseSymbolArray baseSymbolArray;
            if (compileme) {
              if (reload)
                compileme->Reload(baseSymbolArray);
              else
                compileme->Build(baseSymbolArray, id == IDE_BROWSER_ALIB_FORCE_ALL);
            }

          }
          else
          {
            wxArrayTreeItemIds selectedItems;
            int numSelected = GetSelections(selectedItems);
            ewBaseSymbolArray baseSymbolArray;

            for(int ii = 0; ii < numSelected; ii++)
            {
              wxTreeItemId currentId = selectedItems[ii];
              browserblob * objBlob = GetBrowserBlob(currentId);
              if(objBlob && objBlob->GetType() == EV_APPL_LIB)
              {
                baseSymbolArray.Add((BaseSymbol*)objBlob->get_base());
              }
              }
            if (reload)
              compileme->Reload(baseSymbolArray);
            else
            compileme->Build(baseSymbolArray, id == IDE_BROWSER_ALIB_FORCE_ALL);
          }
        }
      }
      break;
  }
  event.Skip(false); // otherwise we'll never get out of the loop
}

void BrowserTreeListCtrl::OnImmModeCommand (wxCommandEvent &event)
{
  // never skip this one.
  event.Skip(false);

  // 140515 MEM 2012-02-17 Clear the created base symbol pointer as we're doing something different
  IdeApplication * ideApp = dynamic_cast<IdeApplication*>(wxTheApp);
  if (ideApp) ideApp->SetCreatedBaseSymbol(NULL);

  IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(!UnisonCanAccessSharedMemory() || !tryShmLock ) // is the semaphore avaliable?
  {
      wxMessageBox("Can not get semaphore");
    return;
  }

  BrowserView * view = (BrowserView*)GetView();
  if(view == NULL || frame == NULL){ return;}

  IdeBrowserDocument* bdoc = (IdeBrowserDocument*)view->GetDocument();

  wxArrayTreeItemIds selections; // items that were selected for the show menu
  int numSelected = GetSelections(selections);

  //IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
  //wxTreeItemId selectedItem = GetActiveItem();
  //browserblob * blob = GetBrowserBlob(selectedItem);
  //bool reload = false;

  int id = event.GetId();
  switch( id )
  {
    case IDE_BROWSER_IMMEDIATE_EXECUTE:
    {
        // Execute it!
        wxAuiNotebook *farm = (wxAuiNotebook *)wxWindow::FindWindowById(IDE_IMMEDIATEFARM);
        if(farm)
        {
            for(int item = 0; item < numSelected; item++)
            {
                wxTreeItemId currentId = selections[item];
                browserblob * blob = GetBrowserBlob(currentId);
                if(blob->GetBlobType() == browserblob::BT_IMM_MODE)
                {
                    ExamineItem(currentId);

                    wxWindow *wnd = farm->GetPage(farm->GetSelection());
                    if(wnd && wnd->IsKindOf(CLASSINFO(IdeOutlinePanel)))
                    {
                        IdeOutlinePanel *panel = (IdeOutlinePanel*)wnd;
                        panel->Execute();
                    }
                }
            }
        }

        break;
    }
  }
  event.Skip(false); // otherwise we'll never get out of the loop
}

void BrowserTreeListCtrl::OnFilesCommand(wxCommandEvent &event)
{
  IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
  if(!m_view || !m_view->IsKindOf(CLASSINFO(IdeFilesView)))
  {
    // only the file view will handle these calls
    event.Skip(false); // otherwise we'll never get out of the loop
    return;
  }

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( !UnisonCanAccessSharedMemory() || !tryShmLock ) // is the semaphore avaliable?
  {
    if(frame)frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
    else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
    return;
  }

  wxArrayTreeItemIds selectedItems;
  int numSelected = GetSelections(selectedItems);

  int id = event.GetId();
  switch( id )
  {
    case IDE_BROWSER_FILES_ADD:
      {
        wxTreeItemId selectedItem = GetActiveItem();
        browserblob * blob = GetBrowserBlob(selectedItem);

        if(blob && (blob->GetBlobType() == browserblob::BT_SOURCE_FOLDER
                    || blob->GetBlobType() == browserblob::BT_INCLUDE_FOLDER
                    || blob->GetBlobType() == browserblob::BT_INCLUDE_FILE
                    || blob->GetBlobType() == browserblob::BT_SOURCE_FILE))
        {
          wxTreeItemId parentId = GetItemParent(selectedItem);
          browserblob * parent_blob = GetBrowserBlob(parentId);

          if(parent_blob &&
             (parent_blob->GetBlobType() == browserblob::BT_SOURCE_FOLDER
              || parent_blob->GetBlobType() == browserblob::BT_INCLUDE_FOLDER))
          {
            // then we want the grand parent
            parentId = GetItemParent(parentId);
            parent_blob = GetBrowserBlob(parentId);
          }

          if(parent_blob && parent_blob->GetBlobType() == browserblob::BT_APP_LIB)
          {
            auto al = PrivacyWrapper<UTL_ApplicationLibrary>(static_cast<UTL_ApplicationLibrary *>(parent_blob->get_base()));
            if(al && al->IsDisplayAccessAllowed())
            {
              wxString sourceString = getLoadFromPath(static_cast<UTL_ApplicationLibrary*>(al->GetBasePointer()));

              wxLogNull MakeDirDlogShowUpFaster; // magic to stop spinning on missing links

              wxGenericFileDialog dfile(this, "Select a file", frame->GetLastDirectory(),sourceString,  
                                 "Source Files (*.c;*.cxx;*.cpp;*.cc;*.h;*.hxx;*.hpp;*.hh)|*.c;*.cxx;*.cpp;*.cc;*.h;*.hxx;*.hpp;*.hh| All Files (*)|*",  // hnalband: SPR156507 - was "Source Files (*.cpp;*.h)|*.cpp;*.h| All Files (*)|*".
                                 wxFD_MULTIPLE|wxFD_OPEN|wxFD_FILE_MUST_EXIST, 
                                 wxDefaultPosition);
              int returnCode = wxID_ANY;
              {
                SharedMemory::reverse_lock reverseShmLock;
                returnCode = dfile.ShowModal();
              }
              if(returnCode == wxID_OK)
              {
                wxArrayString pathArray;
                dfile.GetPaths(pathArray);

                wxString fullname = dfile.GetPath();
                if(!fullname.IsEmpty())
                {
                    // update our global
                    frame->SetLastDirectory(::wxPathOnly(fullname.c_str()));
                }

                ApplLibReturnCode retCode = ApplLib_Succeeded;//AA. SPR 145663
                std::list<wxString> lsDupFiles;
                // get on with our business
                for(int ii = 0; ii < pathArray.GetCount(); ii++)
                {
                  // first determine which way we need to go
                  wxFileName filename = pathArray[ii];
                  wxString ext = filename.GetExt();

                  wxString convertedFilePath = ConvertFilePath(static_cast<UTL_ApplicationLibrary*>(al->GetBasePointer()), pathArray[ii], true);
                  if(!ext.IsEmpty() && (ext.CmpNoCase("c")==0 || ext.CmpNoCase("cxx")==0 || ext.CmpNoCase("cpp")==0 || ext.CmpNoCase("cc")==0) )  // hnalband: SPR156507 - added comparison for "c", "cxx" and "cc".
                  {
                    retCode = al->addSourceFileFullname(convertedFilePath.c_str(), false);
                    if(retCode == ApplLib_DupFileName)//AA. SPR 145663
                    {
                      if(lsDupFiles.size() <= MAX_DUP_FILES)
                      {
                        lsDupFiles.push_back(convertedFilePath);
                      }
                    }
                  }
                  else if(!ext.IsEmpty() && (ext.CmpNoCase("h")==0 || ext.CmpNoCase("hxx")==0 || ext.CmpNoCase("hpp")==0 || ext.CmpNoCase("hh")==0))  // hnalband: SPR156507 - added comparison for "hxx", "hpp" and "hh".
                  {
                    retCode = al->addIncludeFileFullname(convertedFilePath.c_str());
                    if(retCode == ApplLib_DupFileName)//AA. SPR 145663
                    {
                      if(lsDupFiles.size() <= MAX_DUP_FILES)
                      {
                        lsDupFiles.push_back(convertedFilePath);
                      }
                    }
                  }
                }
                ShowDupFiles(lsDupFiles);//AA. SPR 145663

                globalAppLibCache.Refresh(al->GetBasePointer());
                IdeBrowserDocument * bdoc = (IdeBrowserDocument*)m_view->GetDocument();
                if (bdoc) bdoc->ApplicationLibrariesChanged(al, true);
              }
            }
          }
        }
        else if( blob && (blob->GetBlobType() == browserblob::BT_IMM_MODE_FOLDER
                    || blob->GetBlobType() == browserblob::BT_IMM_MODE ))
        {
            wxGenericFileDialog dfile(this, "Select a file", frame->GetLastDirectory(), "",
                    "Source Files (*.cpp)|*.cpp",
                    wxFD_MULTIPLE|wxFD_OPEN|wxFD_FILE_MUST_EXIST,
                    wxDefaultPosition);
            int returnCode = wxID_ANY;
            {
              SharedMemory::reverse_lock reverseShmLock;
              returnCode = dfile.ShowModal();
            }
            if(returnCode == wxID_OK)
            {
                wxArrayString pathArray;
                dfile.GetPaths(pathArray);

                wxString fullname = dfile.GetPath();
                if(!fullname.IsEmpty())
                {
                    // update our global
                    frame->SetLastDirectory(::wxPathOnly(fullname.c_str()));
                }

                for(int ii = 0; ii < pathArray.GetCount(); ii++)
                {
                    // first determine which way we need to go
                    wxFileName filename = pathArray[ii];
                    wxString ext = filename.GetExt();

                    if(!ext.IsEmpty() && ext.CmpNoCase("cpp") == 0 )
                    {
                        wxString bsName = filename.GetName();
                        wxString fullPath = filename.GetFullPath();
                        wxString currDir = "./";
                        SharedMemory::lock shmLock;

                        BaseSymbol * bs = TR_FindSymbol(bsName.c_str());
                        if(bs)
                        {
                            UTL_ImmediateMode *imo = (UTL_ImmediateMode *) bs;
                            currDir = imo->getLoadFromFile();

                            filename.MakeRelativeTo(currDir);
                            //bool nameConflict = true;
                            if( bs->GetType() == EV_IMM_MODE )
                            {
                                wxString imoPath = imo->getImmediateFilePath();
                                if(imoPath.CmpNoCase(fullPath) != 0)
                                {
                                    wxMessageBox("File name conflict detected, creating new file with similar name");
                                    //nameConflict = true;
                                }
                            }

                            // There is non IM base object named "Immediate" or duplicated name detected
                            bs = NULL;
                            bsName = wxEmptyString;

                            // Create new base object named "Immediate_some_index"
                            for(int i = 0; i < 10; i++)
                            {
                                bsName = wxString::Format("%s_%d", filename.GetName().c_str(), i);
                                BaseSymbol * bs = TR_FindSymbol(bsName);

                                if(bs == NULL)
                                {
                                    break;
                                }
                                else if(bs->GetType() == EV_IMM_MODE)
                                {
                                    UTL_ImmediateMode *imo = (UTL_ImmediateMode *) bs;
                                    wxString imoPath = imo->getImmediateFilePath();
                                    if(imoPath.CmpNoCase(fullPath) == 0)
                                    {
                                        break;
                                    }
                                }

                                bs = NULL;
                                bsName = wxEmptyString;
                            }
                        }

                        if(bs == NULL && !bsName.IsEmpty())
                        {
                            // Create new base object named "Immediate"
                            bs = ewObjectFactory(bsName, EV_IMM_MODE);
                            if(bs)
                            {
                                UTL_ImmediateMode *imo = (UTL_ImmediateMode *) bs;
                                imo->setImmediateFilePath(fullPath.c_str());
                            }

                            // 140515 MEM 2012-02-17 The client message handling should do it all
                            IdeApplication * ideApp = dynamic_cast<IdeApplication*>(wxTheApp);
                            if (ideApp) ideApp->SetCreatedBaseSymbol(bs);
                        }
                        else if(bs)
                        {
                            IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
                            //frame->SetCurrentObject(bs);
                            if(!bs->AmIRegistered() && WindowID != 0)
                            {
                                bs->Register();
                            }
                            ExamineObject ( bs, NULL );// find a tool for a basesymbol in IdeFrame.cxx
                            frame->SetCurrentObject(NULL);
                        }

                    }
                }
            }


        }
      }
      break;

    case IDE_BROWSER_FILES_REMOVE:
      {
            auto al = PrivacyWrapper<UTL_ApplicationLibrary>(NULL);
            for(int ii = 0; ii < selectedItems.GetCount(); ii++)
            {
              wxTreeItemId selectedItem = selectedItems[ii];
              browserblob * blob = GetBrowserBlob(selectedItem);
              if(blob && blob->get_base() &&
                 (blob->GetBlobType() == browserblob::BT_SOURCE_FILE
                  || blob->GetBlobType() == browserblob::BT_INCLUDE_FILE))
              {
                al = PrivacyWrapper<UTL_ApplicationLibrary>(static_cast<UTL_ApplicationLibrary *>(blob->get_base()));
                wxString fileName = GetItemText(selectedItem, 0);
                wxString ext = fileName.AfterLast('.');
            if(!ext.IsEmpty() && (ext.CmpNoCase("c")==0 || ext.CmpNoCase("cxx")==0 || ext.CmpNoCase("cpp")==0 || ext.CmpNoCase("cc")==0) )  // hnalband: SPR156507 - added comparison for "c", "cxx" and "cc".
                {
                  int num_files = al->getNumSourceFiles();
                  for(int ff = 0; ff < num_files; ff++)
                  {
                wxString indexedFile = al->getSourceFile(ff);
                if(indexedFile == fileName)
                {
                  al->removeSourceFile(ff);
                  break;
                }
              }
            }
            else if(!ext.IsEmpty() && (ext.CmpNoCase("h")==0 || ext.CmpNoCase("hxx")==0 || ext.CmpNoCase("hpp")==0 || ext.CmpNoCase("hh")==0))  // hnalband: SPR156507 - added comparison for "hxx", "hpp" and "hh".
            {
              int num_files = al->getNumIncludeFiles();
              for(int ff = 0; ff < num_files; ff++)
              {
                wxString indexedFile = al->getIncludeFile(ff);
                if(indexedFile == fileName)
                {
                  al->removeIncludeFile(ff);
                  break;
                }
              }
            }
          }
        }
        globalAppLibCache.Refresh(al->GetBasePointer());

        IdeBrowserDocument * bdoc = (IdeBrowserDocument*)m_view->GetDocument();
        if (bdoc) bdoc->ApplicationLibrariesChanged(al, true);
      }
      break;

    case IDE_BROWSER_FILES_OPEN:
      {
        for(int item = 0; item < numSelected; item++)
        {
          wxTreeItemId currentId = selectedItems[item];
          browserblob * blob = GetBrowserBlob(currentId);
          if(blob &&
             (blob->GetBlobType() == browserblob::BT_INCLUDE_FILE
              || blob->GetBlobType() == browserblob::BT_IMM_MODE
              || blob->GetBlobType() == browserblob::BT_SOURCE_FILE))
          {
            ExamineItem(currentId);
          }
        }
      }
      break;
  }
  event.Skip(false); // otherwise we'll never get out of the loop
}
//AA. SPR 145663
//If there are less than MAX_DUP_FILES files that were duplicates,
// the names are showed in the message box.
void ShowDupFiles(const std::list<wxString>& lsDupFiles)
{
  int dupFilesCount = lsDupFiles.size();
  if(dupFilesCount > 0)
  {
    wxString message;
    if(dupFilesCount <= MAX_DUP_FILES)
    {
      message = "The following files are already in Application Library Object:";
      std::list<wxString>::const_iterator it;
      for(it = lsDupFiles.begin(); it != lsDupFiles.end(); ++it)
      {
        message += "\n" + *it;
      }
    }else
    {
      message = "Several of the selected files are already in the Application"
                "Library Object";
    }
    wxMessageBox(message, wxString::Format(wxT("Warning")), wxOK);
  }
}

/**
 * convenience function to cause an object pointed at by the item
 * to be displayed.
 *
 * @param itemId
 *
 * @return true if we've called ExamineObject (note this doesn't mean it was successful)
 * returns false otherwise
 */
bool BrowserTreeListCtrl::ExamineItem(const wxTreeItemId& itemId, bool isMultiOpen)
{
  if(itemId.IsOk())
  {
    browserblob * bdata = (browserblob*) GetBrowserBlob((wxTreeItemId&)itemId);

    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if(!OpenFile(bdata) && tryShmLock ) // is the semaphore avaliable?
    {
      // if we weren't able to open this as a file, then try as an object
      wxString itemText = GetItemText(itemId);
      // Is it immediate mode file?
      if(bdata && bdata->GetBlobType() == browserblob::BT_IMM_MODE )
      {
          // ImmediateMode format is 'immediate_object_name' + '.cpp', we don't need '.cpp' extension at this point
          itemText = itemText.BeforeLast('.');
      }
      BaseSymbol *what = TR_FindSymbol ( itemText.c_str() );

      // 142001 04-02-2012 MEM removed unneded if statement

      if( what && what->GetType() != EV_NOTHING)
      {
        IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
        if(isMultiOpen)
        {
          frame->SetCurrentObject(what);
        }
        if(!what->AmIRegistered() && WindowID != 0)
        {
          what->Register();
        }
        ExamineObject ( what, NULL );// find a tool for a basesymbol in IdeFrame.cxx
        frame->SetCurrentObject(NULL);
        return(true);
      }
      else if(bdata && bdata->GetBlobType() == browserblob::BT_GLOBAL_PATHS)
      {
        ExamineGlobalPaths();
      }
    }
  }
  return(false);
}

/**
 * convenience function to open a source file
 *
 * @param bdata browserblob pointer to the tree representaion of the file
 *
 * returns true if file is opened otherwise false
 *
 */
bool BrowserTreeListCtrl::OpenFile(browserblob * bdata)
{
  if(bdata == NULL || !bdata->CanOpenFile())
  {
    return(false);
  }

  wxString fileString = bdata->GetVariableString(0);
  if(!wxFileExists(fileString) && !fileString.IsEmpty())
  {
    wxString filePath = wxPathOnly(fileString);
    wxLogNull MakeDirDlogShowUpFaster; // magic to stop spinning on missing links
    wxGenericFileDialog dfile(this, "Select the file", filePath, wxEmptyString,
                       "Source Files (*.c;*.cxx;*.cpp;*.cc;*.h;*.hxx;*.hpp;*.hh)|*.c;*.cxx;*.cpp;*.cc;*.h;*.hxx;*.hpp;*.hh| All Files (*)|*",  // hnalband: SPR156507 - was "Source Files (*.cpp;*.h)|*.cpp;*.h| All Files (*)|*".
                       wxFD_OPEN|wxFD_FILE_MUST_EXIST, wxDefaultPosition);

    int returnCode = wxID_ANY;
    {
      SharedMemory::reverse_lock reverseShmLock;
      returnCode = dfile.ShowModal();
    }
    if(returnCode == wxID_OK)
    {
      // returns the full path (directory and filename) of the selected file.
      fileString = dfile.GetPath();
    }
  }
  if(wxFileExists(fileString) && !fileString.IsEmpty())
  {
    ewView *ewview = GetView();
    // try to get a context
    ewContext * context = NULL;
    return(ewview->GetDocumentManager()->CreateDocument( fileString.c_str(), NULL, wxDOC_SILENT, 0 ));
  }
  return(false);
}

// for whatever reason, using a wxLogMessage in this event handler causes
// an event cascade to the log window,
void BrowserTreeListCtrl::OnItemActivated( wxTreeEvent& event )
{
  wxObject *eventobject = event.GetEventObject();

  if( !UnisonCanAccessSharedMemory() )
  {
    IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
    wxLogMessage(wxT("Cannot access object while system is busy."));

    if(frame)frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
    else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
    event.Skip(eventobject == NULL || eventobject != this); // otherwise we'll never get out of the loop
    return;
  }

  if(eventobject && eventobject == this) // cheap test
  {
    wxTreeItemId hitId = event.GetItem();
    if(!ExamineItem(hitId))
    {
    }
  }
  event.Skip(false); // dont call anymore event handlers downstream
}


/**
 * convenience function to fish the blob type out of the
 * treeitem
 *
 * @param itemId
 *
 * @return browserblob::BT_UNKNOWN if not found or error
 */
browserblob::BT_CONTENT_TYPE BrowserTreeListCtrl::GetBrowserBlobType(wxTreeItemId& itemId)
{
  browserblob * blob = GetBrowserBlob(itemId);
  if(blob)
  {
    return(blob->GetBlobType());
  }
  return(browserblob::BT_UNKNOWN);
}


/**
 * convenience function to fish the blob object out of the
 * treeitem
 *
 * @param itemId
 *
 * @return NULL if not found or error
 */
browserblob * BrowserTreeListCtrl::GetBrowserBlob(wxTreeItemId& itemId)
{
  BrowserTreeItemData * itemData = (BrowserTreeItemData*)GetTreeListItemDataFromId(itemId);
  if(itemData)
  {
    return(itemData->GetBlobData());
  }
  return(NULL);
}


/**
 * convenience function to fish the tree_node object
 * out of the treeitem
 *
 * @param itemId
 *
 * @return NULL if not found or error
 */
tree_node * BrowserTreeListCtrl::GetTreeNodeFromId(wxTreeItemId& itemId)
{
  BrowserTreeItemData * itemData = (BrowserTreeItemData*)GetTreeListItemDataFromId(itemId);
  if(itemData)
  {
    return(itemData->GetNode());
  }
  return(NULL);
}


// sorting
// this function is called to compare 2 items and should return -1, 0
// or +1 if the first item is less than, equal to or greater than the
// second one. The base class version performs alphabetic comparaison
// of item labels (GetText)
int BrowserTreeListCtrl::OnCompareItems (const wxTreeItemId& item1, const wxTreeItemId& item2)
{
  // I expect this to grow when I implement the hierarchy file setting. In the mean time,
  // this will just deal with setting the uno files are the beginning of the list
  if(item1.IsOk() && item2.IsOk())
  {
    browserblob * b1 = GetBrowserBlob((wxTreeItemId&)item1);
    browserblob * b2 = GetBrowserBlob((wxTreeItemId&)item2);
    if(b1 && b2)
    {
      // we special handle if one item is an external file and the other is not. This will force the external file
      // items to the top.
      if(b1->GetBlobType() == browserblob::BT_EXTERNAL_FILES && b2->GetBlobType() != browserblob::BT_EXTERNAL_FILES)
      {
        return(-1);
      }
      else if(b1->GetBlobType() != browserblob::BT_EXTERNAL_FILES && b2->GetBlobType() == browserblob::BT_EXTERNAL_FILES)
      {
        return(1);
      }

      // if neither or both are external files, then the regular text compare takes over.
      const char * s1 = (const char *) b1->GetColumnString(0).mb_str();
      const char * s2 = (const char *) b2->GetColumnString(0).mb_str();
      if ( s1 == NULL && s2 == NULL ) return 0;
      if ( s1 == NULL ) return 1;      // This stuff makes the
      if ( s2 == NULL ) return -1;     // empty and NULL strings get
      if ( s1[0] == '\0' && s2[0] == '\0' ) return 0;   // put at the bottom of the list
      if ( s1[0] == '\0' ) return 1;    //  a VG special.  6-26-02
      if ( s2[0] == '\0' ) return -1;
      char *Ls1 = NULL;  /* Local copies of strings */
      char *Ls2 = NULL;
      /* Now check that s1 and s2 have strlen > 0 */
      int Len_s1 = strlen(s1);
      int Len_s2 = strlen(s2);
      if ( Len_s1==0 ) return (-1); /* don't crash if no length */
      if ( Len_s2==0 ) return (1);
      /* make local copies of the strings with pad  */
      /* We will add a pad of MAXDIG characters to the length of s1 & s2   */
      if ( Ls1 = (char *)malloc(Len_s1+5+1) )
      {
      	strcpy(Ls1,s1);
      }
      else
      {
      	fprintf(stderr,"Malloc failed !! out of memory\n"); return(0);
      }
      if ( Ls2 = (char *)malloc(Len_s2+5+1) )
      {
      	strcpy(Ls2,s2);
      }
      else
      {
      	fprintf(stderr,"Malloc failed !! out of memory\n"); return(0);
      }
      /* The malloc errors above should be handled better  */

      /* change the strings, add enough 0s to make the number MAXDIG long*/
      //m_view->GetEditor()->AddZerosBeforeNumber(Ls1);
	  AddZerosBeforeNumber(Ls1);
      AddZerosBeforeNumber(Ls2);

      int return_int = strcmp(Ls1,Ls2);
      /* do standard strcmp on local strings */
      if ( Ls1 )
      {
      	free(Ls1); Ls1 = NULL;
      } /* Free these babies */
      if ( Ls2 )
      {
      	free(Ls2); Ls2 = NULL;
      }
      return return_int; /* return standard strcmp on local strings */
      //return(b1Text.Cmp(b2->GetColumnString(0)));
    }
  }
  return(0);

}

wxString BrowserTreeListCtrl::OnGetItemText( wxTreeItemData* data, signed int column) const
{
  int num_rows = GetCount();
  BrowserTreeItemData * myData = (BrowserTreeItemData *)data;

  wxString msg = wxEmptyString;
  if(myData && myData->GetNode())
  {
    tree_node*node = myData->GetNode();
    if(node && node->get_data())
    {
      browserblob* blob =  (browserblob*)node->get_data();
      if(column == 1 && blob->IsPattern() && getDisplayMode() != ev_ShowValue && blob->GetVariableCount() > 0)
      {
        msg = blob->GetVariableString(0);
        if(msg.IsEmpty())
         {
           msg = blob->GetColumnString(column);
         }
      }
      else
      {
        msg = blob->GetColumnString(column);
      }
    }
  }
    return(msg);
  }

// returns true if all in array of same id. Otherwise returns false
// if only 1 item in array, returns true, if no items in array, returns false
bool BrowserTreeListCtrl::HaveSameParent(wxArrayTreeItemIds& items)
{
  bool sameParent = true;
  int num_items = items.GetCount();

  // take care of the trivial cases here
  if(num_items == 1){
    return(true);
  }
  if(num_items <= 0){
    return(false);
  }

  wxTreeItemId currentId = items.Item(0);
  wxTreeItemId previous = currentId;
  for(int ii = 0; ii < num_items && sameParent != false; ii++)
  {
    currentId = items.Item(ii);
    if(previous.IsOk() && currentId.IsOk())
    {
      sameParent = GetItemParent(currentId) == GetItemParent(previous);
    }
    previous = currentId;
  }
  return(sameParent);
}


void BrowserTreeListCtrl::createGenericMenu(wxMenu& menu, bool canAccessSharedMemory, bool canExecGhost, bool fileCommandsOk)
{
    BTAction allowed =(canExecGhost) ? BT_ACTION_NEW :BT_ACTION_NONE;

    menu.Append( IDE_BROWSER_NEW_OBJECT,  wxT("&New Object..."));
    menu.Enable( IDE_BROWSER_NEW_OBJECT, BT_ACTION_HAS_NEW(allowed) );
    if(fileCommandsOk)
    {
      menu.Append( IDE_BROWSER_NEW_EXTERNAL_REF,  wxT("New External Re&ference..."));
      menu.Enable( IDE_BROWSER_NEW_EXTERNAL_REF, BT_ACTION_HAS_NEW(allowed) );
    }

    wxTreeItemId selectedId = GetSelection();

    menu.AppendSeparator();
    menu.Append( IDE_BROWSER_COPY_OBJECT, wxT("&Copy"), wxT("Copy the string on to the clipboard"));
    menu.Enable( IDE_BROWSER_COPY_OBJECT, canAccessSharedMemory && selectedId.IsOk()); // this is only a name string copy
    menu.AppendSeparator();
    menu.Append( IDE_BROWSER_EXPAND_SELECTED, wxT("Expa&nd Selected"), wxT("Expand all selected folders"));
    menu.Enable( IDE_BROWSER_EXPAND_SELECTED, selectedId.IsOk());
    menu.Append( IDE_BROWSER_COLLAPSE_SELECTED, wxT("Colla&pse Selected"), wxT("Collapse all selected folders"));
    menu.Enable( IDE_BROWSER_COLLAPSE_SELECTED,  selectedId.IsOk());
    menu.AppendSeparator();
    menu.Append( IDE_BROWSER_EXPAND_ALL, wxT("Expan&d All"), wxT("Expand all folders"));
    menu.Append( IDE_BROWSER_COLLAPSE_ALL, wxT("Collap&se All"), wxT("Collapse all folders"));
}

void BrowserTreeListCtrl::createAppLibFolderMenu(wxMenu& menu, bool canExecGhost, bool canCompile)
{
    menu.Append( IDE_BROWSER_NEW_OBJECT, wxT("&New Application Library..."), wxT("Creates a new Application Library object"));
    menu.Enable( IDE_BROWSER_NEW_OBJECT, canExecGhost );
    menu.AppendSeparator();
    menu.Append( IDE_BROWSER_ALIB_BUILD_ALL, wxT("&Build All"), wxT("Builds all dirty Application Library objects"));
    menu.Enable( IDE_BROWSER_ALIB_BUILD_ALL, canCompile );
    menu.Append( IDE_BROWSER_ALIB_FORCE_ALL, wxT("&Force Rebuild All"), wxT("Forces a rebuild on all the Application Library objects"));
    menu.Enable( IDE_BROWSER_ALIB_FORCE_ALL, canCompile );
    menu.Append( IDE_BROWSER_ALIB_RELOAD_ALL, wxT("&Reload All"), wxT("Reload all the Application Library objects"));
    menu.Enable( IDE_BROWSER_ALIB_RELOAD_ALL, canCompile );

    menu.AppendSeparator();
    menu.Append( IDE_BROWSER_ALIB_OPTIM_ALL, wxT("Set All &Optimized"), wxT("Sets all Application Library objects to Optimized type"));
    menu.Enable( IDE_BROWSER_ALIB_OPTIM_ALL, canExecGhost && canExecGhost);
    menu.Append( IDE_BROWSER_ALIB_DEBUG_ALL, wxT("Set All &Debug"), wxT("Sets all Application Library objects to Debug type"));
    menu.Enable( IDE_BROWSER_ALIB_DEBUG_ALL, canExecGhost && canExecGhost);
    menu.AppendSeparator();
    menu.Append( IDE_BROWSER_EXPAND_SELECTED, wxT("Expa&nd Selected"), wxT("Expand all selected folders"));
    menu.Append( IDE_BROWSER_COLLAPSE_SELECTED, wxT("Colla&pse Selected"), wxT("Collapse all selected folders"));

    menu.AppendSeparator();
    menu.Append( IDE_BROWSER_EXPAND_ALL, wxT("Expan&d All"), wxT("Expand all folders"));
    menu.Append( IDE_BROWSER_COLLAPSE_ALL, wxT("Collap&se All"), wxT("Collapse all folders"));
}

void BrowserTreeListCtrl::createAppLibMenu(wxMenu& menu, bool canExecGhost, bool canBuild, wxString& selectedText)
{
    menu.Append( IDE_BROWSER_NEW_OBJECT, wxT("&New Application Library..."), wxT("Creates a new Application Library object"));
    menu.Enable( IDE_BROWSER_NEW_OBJECT, canExecGhost);
    menu.AppendSeparator();

    wxString title = wxT("&Build Selected");
    if (!selectedText.IsEmpty())
    {
        title = wxString::Format(wxT("&Build %s"), selectedText.c_str());
    }
    menu.Append( IDE_BROWSER_ALIB_BUILD_ALL, title, wxT("Builds the seleceted dirty Application Library"));
    menu.Enable( IDE_BROWSER_ALIB_BUILD_ALL, canBuild );

    title = wxT("&Force Rebuild");
    if (!selectedText.IsEmpty())
    {
        title = wxString::Format(wxT("&Force Rebuild %s"), selectedText.c_str());
    }
    menu.Append( IDE_BROWSER_ALIB_FORCE_ALL,title, wxT("Forces a rebuild on the selected Application Library"));
    menu.Enable( IDE_BROWSER_ALIB_FORCE_ALL, canBuild );

    title = wxT("&Reload");
    if (!selectedText.IsEmpty())
    {
        title = wxString::Format(wxT("&Reload %s"), selectedText.c_str());
    }
    menu.Append( IDE_BROWSER_ALIB_RELOAD_ALL,title, wxT("Reload the selected Application Library"));
    menu.Enable( IDE_BROWSER_ALIB_RELOAD_ALL, canBuild );
    menu.AppendSeparator();

    title = wxT("Set &Optimized");
    if (!selectedText.IsEmpty())
    {
        title = wxString::Format(wxT("Set %s &Optimized"), selectedText.c_str());
    }
    menu.Append( IDE_BROWSER_ALIB_OPTIM_ALL, title, wxT("Sets the selected Application Library object to Optimized type"));
    menu.Enable( IDE_BROWSER_ALIB_OPTIM_ALL, canExecGhost);
    title = wxT("Set &Debug");

    if (!selectedText.IsEmpty())
    {
        title = wxString::Format(wxT("Set %s &Debug"), selectedText.c_str());
    }
    menu.Append( IDE_BROWSER_ALIB_DEBUG_ALL, title, wxT("Sets the selected Application Library object to Debug type"));
    menu.Enable( IDE_BROWSER_ALIB_DEBUG_ALL, canExecGhost );

    menu.AppendSeparator();
    menu.Append( IDE_BROWSER_DELETE_OBJECT, wxT("&Delete"));
    menu.Enable( IDE_BROWSER_DELETE_OBJECT,canExecGhost);
    menu.AppendSeparator();
    menu.Append( IDE_BROWSER_EXPAND_SELECTED, wxT("Expa&nd Selected"), wxT("Expand all selected folders"));
    menu.Append( IDE_BROWSER_COLLAPSE_SELECTED, wxT("Colla&pse Selected"), wxT("Collapse all selected folders"));
}

void BrowserTreeListCtrl::createImmModeFilesFolderMenu(wxMenu& menu, bool canExecGhost, bool canAccessSharedMemory)
{
    bool isDebug = false;
    ewView *viewx = GetView();
    if(viewx)
    {
      ewDocManager * docmgr = viewx->GetDocumentManager();
      if(docmgr)
      {
        IdeDebugDocument *debugdoc = (IdeDebugDocument*)docmgr->FindDocument("DebugService", ewDOCVIEW_SERVICE );
        if(debugdoc)
        {
          isDebug = debugdoc->GetDebuggerOn();
        }
      }
    }

    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    menu.Append( IDE_BROWSER_NEW_OBJECT, wxT("&New File"), wxT("Creates a new Immediate Mode File"));
    menu.Enable( IDE_BROWSER_NEW_OBJECT, canAccessSharedMemory &&  tryShmLock && isDebug);
    menu.Append( IDE_BROWSER_FILES_ADD, wxT("&Add File(s)..."), wxT("Add existing Immediate Mode File"));
    menu.Enable( IDE_BROWSER_FILES_ADD, canAccessSharedMemory &&  tryShmLock && isDebug);
    menu.AppendSeparator();
    menu.Append( IDE_BROWSER_EXPAND_SELECTED, wxT("Expa&nd Selected"), wxT("Expand all selected folders"));
    menu.Append( IDE_BROWSER_COLLAPSE_SELECTED, wxT("Colla&pse Selected"), wxT("Collapse all selected folders"));

    menu.AppendSeparator();
    menu.Append( IDE_BROWSER_EXPAND_ALL, wxT("Expan&d All"), wxT("Expand all folders"));
    menu.Append( IDE_BROWSER_COLLAPSE_ALL, wxT("Collap&se All"), wxT("Collapse all folders"));
}

void BrowserTreeListCtrl::createImmModeFilesMenu(wxMenu& menu, bool canExecGhost, bool canAccessSharedMemory, wxString& selectedText)
{
    bool isDebug = false;
    ewView *viewx = GetView();
    if(viewx)
    {
      ewDocManager * docmgr = viewx->GetDocumentManager();
      if(docmgr)
      {
        IdeDebugDocument *debugdoc = (IdeDebugDocument*)docmgr->FindDocument("DebugService", ewDOCVIEW_SERVICE );
        if(debugdoc)
        {
          isDebug = debugdoc->GetDebuggerOn();
        }
      }
    }

    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    menu.Append( IDE_BROWSER_FILES_ADD, wxT("&Add File(s)..."), wxT("Add existing Immediate Mode File"));
    menu.Enable( IDE_BROWSER_FILES_ADD, canAccessSharedMemory && canExecGhost && tryShmLock && isDebug );
    menu.Append( IDE_BROWSER_FILES_OPEN, wxT("&Open File"));
    menu.Enable( IDE_BROWSER_FILES_OPEN, isDebug );  // 152193
    menu.Append( IDE_BROWSER_DELETE_OBJECT, wxT("&Remove File"));
    menu.Enable( IDE_BROWSER_DELETE_OBJECT, canAccessSharedMemory && canExecGhost && tryShmLock && isDebug );
    menu.AppendSeparator();

    menu.Append( IDE_BROWSER_IMMEDIATE_EXECUTE, wxT("&Execute"));
    menu.Enable( IDE_BROWSER_IMMEDIATE_EXECUTE, (isDebug || EV_CURTP->AtBreakPoint()) && canAccessSharedMemory);

}

void BrowserTreeListCtrl::createObjectFolderMenu(wxMenu& menu, bool canAccessSharedMemory,bool canExecGhost,
                                                 bool fileCommandsOk, bool canBuild, BTAction perms, wxString& selectedText)
{
  BTAction allowed =(canAccessSharedMemory)? BT_ACTION_NEW :BT_ACTION_NONE;
  allowed |= (canAccessSharedMemory)? BT_ACTION_MOVE :BT_ACTION_NONE;

  // new object is always available in some form. If this particular object type allows creation,
  // then indicate that the object finder will will be typed to this type
  if (!selectedText.IsEmpty()) // 151895 07-15-2014 vkurkchi, flag should not be checked in 'if'
  {
    wxString contextMenuString = wxString::Format(wxT("&New %s..."),selectedText.c_str());
    menu.Append( IDE_BROWSER_NEW_OBJECT, contextMenuString);
    menu.Enable( IDE_BROWSER_NEW_OBJECT, BT_ACTION_HAS_NEW(perms));// 151895 07-15-2014 vkurkchi, canExecGhost is not enough to make this decision
  }
  // otherwise, indicate that the object finder will not be constrained
  else
  {
    menu.Append( IDE_BROWSER_NEW_OBJECT,  wxT("&New Object..."));
    menu.Enable( IDE_BROWSER_NEW_OBJECT,  BT_ACTION_HAS_NEW(perms));// 151895 07-15-2014 vkurkchi, canExecGhost is not enough to make this decision
  }

  if(fileCommandsOk)
  {
    menu.Append( IDE_BROWSER_NEW_EXTERNAL_REF, wxT("New External Re&ference..."));
    menu.Enable( IDE_BROWSER_NEW_EXTERNAL_REF, canExecGhost);
  }
  menu.AppendSeparator();

  if( canBuild )
  {
    menu.Append( IDE_BROWSER_ALIB_BUILD_ALL, wxT("&Build All"), wxT("Builds all dirty Application Library objects"));
    menu.Enable( IDE_BROWSER_ALIB_BUILD_ALL, canBuild );
    menu.Append( IDE_BROWSER_ALIB_FORCE_ALL, wxT("&Force Rebuild All"), wxT("Forces a rebuild on all the Application Library objects"));
    menu.Enable( IDE_BROWSER_ALIB_FORCE_ALL, canBuild );
    menu.Append( IDE_BROWSER_ALIB_RELOAD_ALL, wxT("&Reload All"), wxT("Reload all the Application Library objects"));
    menu.Enable( IDE_BROWSER_ALIB_RELOAD_ALL, canBuild );
    menu.AppendSeparator();
    menu.Append( IDE_BROWSER_ALIB_OPTIM_ALL, wxT("Set All &Optimized"), wxT("Sets all Application Library objects to Optimized type"));
    menu.Enable( IDE_BROWSER_ALIB_OPTIM_ALL, canExecGhost && canBuild );
    menu.Append( IDE_BROWSER_ALIB_DEBUG_ALL, wxT("Set All &Debug"), wxT("Sets all Application Library objects to Debug type"));
    menu.Enable( IDE_BROWSER_ALIB_DEBUG_ALL, canExecGhost && canBuild );
    menu.AppendSeparator();
  }

    menu.Append( IDE_BROWSER_COPY_OBJECT, wxT("&Copy"), wxT("Copy the string on to the clipboard"));
    menu.Enable( IDE_BROWSER_COPY_OBJECT, canAccessSharedMemory); // this is only a name string copy

    menu.AppendSeparator();

    menu.Append( IDE_BROWSER_EXPAND_SELECTED, wxT("Expa&nd Selected"), wxT("Expand all selected folders"));
    menu.Append( IDE_BROWSER_COLLAPSE_SELECTED, wxT("Colla&pse Selected"), wxT("Collapse all selected folders"));
}

void BrowserTreeListCtrl::createExternalRefMenu(wxMenu& menu, bool canAccessSharedMemory, bool canExecGhost)
{
    BTAction allowed =(canExecGhost)? BT_ACTION_NEW :BT_ACTION_NONE;
    allowed |= (canExecGhost)? BT_ACTION_DELETE :BT_ACTION_NONE;
    allowed |= (canExecGhost)? BT_ACTION_MOVE :BT_ACTION_NONE;

    menu.Append( IDE_BROWSER_NEW_OBJECT,  wxT("&New Object..."));
    menu.Enable( IDE_BROWSER_NEW_OBJECT, canExecGhost );

    menu.Append( IDE_BROWSER_NEW_EXTERNAL_REF, wxT("New External Re&ference..."));
    menu.Enable( IDE_BROWSER_NEW_EXTERNAL_REF, canExecGhost );
    menu.AppendSeparator();

    menu.Append( IDE_BROWSER_COPY_OBJECT, wxT("&Copy"), wxT("Copy the string on to the clipboard"));
    menu.Enable( IDE_BROWSER_COPY_OBJECT, canAccessSharedMemory); // this is only a name string copy

    menu.AppendSeparator();

    menu.Append( IDE_BROWSER_MOVE_TO_REF_OBJECT, wxT("&Move To External Reference..."));
    menu.Enable( IDE_BROWSER_MOVE_TO_REF_OBJECT, BT_ACTION_HAS_MOVE(allowed) );

    // SPR 156146
    // if external reference is on test programlevel
    // "Move To &Test Program" is disabled
    wxTreeItemId treeItemId = GetActiveItem();
    browserblob* blb = GetBrowserBlob(treeItemId);

    menu.Append( IDE_BROWSER_MOVE_OUTOF_REF_OBJECT, wxT("Move To &Test Program"));
    if (blb && blb->InTestProg())
    {
      menu.Enable( IDE_BROWSER_MOVE_OUTOF_REF_OBJECT, false);
    }
    else
    {
      menu.Enable( IDE_BROWSER_MOVE_OUTOF_REF_OBJECT, BT_ACTION_HAS_MOVE(allowed));
    }

    menu.AppendSeparator();

    menu.Append( IDE_BROWSER_DELETE_OBJECT, wxT("&Delete"));
    menu.Enable( IDE_BROWSER_DELETE_OBJECT,BT_ACTION_HAS_DELETE(allowed) && canExecGhost);

    menu.AppendSeparator();

    menu.Append( IDE_BROWSER_EXPAND_SELECTED, wxT("Expa&nd Selected"), wxT("Expand all selected folders"));
    menu.Append( IDE_BROWSER_COLLAPSE_SELECTED, wxT("Colla&pse Selected"), wxT("Collapse all selected folders"));
}

void BrowserTreeListCtrl::createObjectMenu(wxMenu& menu, bool canAccessSharedMemory, bool canExecGhost, bool fileCommandsOk,
                                                 bool canBuild, bool needsCompile, BTAction perms, wxString& selectedText)
{
    BTAction allowed =(canExecGhost) && BT_ACTION_HAS_NEW(perms)? BT_ACTION_NEW : BT_ACTION_NONE;
    allowed |= (canExecGhost) && BT_ACTION_HAS_DELETE(perms)? BT_ACTION_DELETE: BT_ACTION_NONE;
    allowed |= (canAccessSharedMemory) && BT_ACTION_HAS_OPEN(perms)? BT_ACTION_OPEN: BT_ACTION_NONE;
    allowed |= (canAccessSharedMemory) ? BT_ACTION_COPY : BT_ACTION_NONE;
    allowed |= (canExecGhost) && BT_ACTION_HAS_MOVE(perms)? BT_ACTION_MOVE : BT_ACTION_NONE;

    allowed |= (canExecGhost && !selectedText.IsEmpty() && BT_ACTION_HAS_CLONE(perms)) ? BT_ACTION_CLONE : BT_ACTION_NONE;

    // modified to deal with ditry application libraries not being allowed to be renamed
    allowed |= (canExecGhost && !selectedText.IsEmpty() && BT_ACTION_HAS_RENAME(perms)
                && (!canBuild || !needsCompile))  ? BT_ACTION_RENAME : BT_ACTION_NONE;

    menu.Append( IDE_BROWSER_NEW_OBJECT,  wxT("&New Object..."));
    menu.Enable( IDE_BROWSER_NEW_OBJECT, BT_ACTION_HAS_NEW(allowed) ); // 151895 07-15-2014 vkurkchi, canExecGhost is not enough to make this decision

    menu.Append( IDE_BROWSER_OPEN_OBJECT, wxT("&Open..."));
    menu.Enable( IDE_BROWSER_OPEN_OBJECT, BT_ACTION_HAS_OPEN(allowed));

    menu.AppendSeparator();

    if(canBuild)
    {
        wxString title = wxT("&Build Selected");
        if (!selectedText.IsEmpty())
        {
          title = wxString::Format(wxT("&Build %s"), selectedText.c_str());
        }
        menu.Append( IDE_BROWSER_ALIB_BUILD_ALL, title, wxT("Builds the seleceted dirty Application Library"));
        menu.Enable( IDE_BROWSER_ALIB_BUILD_ALL, canBuild );

        title = wxT("&Force Rebuild");
        if (!selectedText.IsEmpty())
        {
          title = wxString::Format(wxT("&Force Rebuild %s"), selectedText.c_str());
        }
        menu.Append( IDE_BROWSER_ALIB_FORCE_ALL,title, wxT("Forces a rebuild on the selected Application Library"));
        menu.Enable( IDE_BROWSER_ALIB_FORCE_ALL, canBuild );

        title = wxT("&Reload");
        if (!selectedText.IsEmpty())
        {
          title = wxString::Format(wxT("&Reload %s"), selectedText.c_str());
        }
        menu.Append( IDE_BROWSER_ALIB_RELOAD_ALL,title, wxT("Reload the selected Application Library"));
        menu.Enable( IDE_BROWSER_ALIB_RELOAD_ALL, canBuild );

        menu.AppendSeparator();

        title = wxT("Set &Optimized");
        if (!selectedText.IsEmpty())
        {
          title = wxString::Format(wxT("Set %s &Optimized"), selectedText.c_str());
        }
        menu.Append( IDE_BROWSER_ALIB_OPTIM_ALL,title, wxT("Sets the selected Application Library objects to Optimized type"));
        menu.Enable( IDE_BROWSER_ALIB_OPTIM_ALL, canExecGhost && canBuild);

        title = wxT("Set &Debug");
        if (!selectedText.IsEmpty())
        {
          title = wxString::Format(wxT("Set %s &Debug "), selectedText.c_str());
        }
        menu.Append( IDE_BROWSER_ALIB_DEBUG_ALL, title, wxT("Sets the selected Application Library objects to Debug type"));
        menu.Enable( IDE_BROWSER_ALIB_DEBUG_ALL, canExecGhost  && canBuild);
        menu.AppendSeparator();
    }

    menu.Append( IDE_BROWSER_COPY_OBJECT, wxT("&Copy"), wxT("Copy the string on to the clipboard"));
    menu.Enable( IDE_BROWSER_COPY_OBJECT, canAccessSharedMemory); // this is only a name string copy

    menu.AppendSeparator();
    if(fileCommandsOk)
    {
        menu.Append( IDE_BROWSER_MOVE_TO_REF_OBJECT, wxT("&Move To External Reference..."));
        menu.Enable( IDE_BROWSER_MOVE_TO_REF_OBJECT,  BT_ACTION_HAS_MOVE(allowed));

        menu.Append( IDE_BROWSER_MOVE_OUTOF_REF_OBJECT, wxT("Move To &Test Program"));
        menu.Enable( IDE_BROWSER_MOVE_OUTOF_REF_OBJECT, BT_ACTION_HAS_MOVE(allowed));

        menu.AppendSeparator();
    }
    wxString contextString = wxT("C&lone...");
    if(!selectedText.IsEmpty())
    {
      contextString = wxString::Format(wxT("C&lone %s..."), selectedText.c_str());
    }
    menu.Append( IDE_BROWSER_CLONE_OBJECT, contextString);
    menu.Enable( IDE_BROWSER_CLONE_OBJECT, BT_ACTION_HAS_CLONE(allowed));

    contextString = wxT("&Rename...");
    if(!selectedText.IsEmpty())
    {
      contextString = wxString::Format(wxT("&Rename %s..."), selectedText.c_str());
    }
    menu.Append( IDE_BROWSER_RENAME_OBJECT, contextString);
    menu.Enable( IDE_BROWSER_RENAME_OBJECT, BT_ACTION_HAS_RENAME(allowed));

    menu.AppendSeparator();

    menu.Append( IDE_BROWSER_DELETE_OBJECT, wxT("&Delete"));
    menu.Enable( IDE_BROWSER_DELETE_OBJECT, BT_ACTION_HAS_DELETE(allowed));

    // 143556 MEM 2012-07-25 Removed Expand/Collapse on an object

    menu.AppendSeparator();

    menu.Append( IDE_BROWSER_SHOW_ANCESTORS, wxT("&Show Ancestors..."), wxT("Show object's Ancestors"));
    menu.Enable( IDE_BROWSER_SHOW_ANCESTORS,canAccessSharedMemory);
}

void BrowserTreeListCtrl::add3rdPartyMenus(wxMenu& menu, wxString& objectType)
{
  bool bNeedSeparator = true;
  for (int ii = 0; ii < mylaunchpoints.size(); ii++ )
  {
	ToolManager::LaunchPoint lp = mylaunchpoints[ii];

	if (lp.GetObjectType().compare(objectType.c_str())==0)
	{
	  string menu_item =  lp.GetMenuItem();
      if (menu_item.compare("default") != 0)
      {	  
	  if (bNeedSeparator)
	  {
		menu.AppendSeparator();		
		bNeedSeparator = false;					
	  }

	  menu.Append( IDE_BROWSER_3rdPartyMenu+ii, menu_item);
	}					  
  }
}
}

// returns true if we did a menu, otherwise false
/// ShowMenu shows the menu corresponding to where the mouse point is.
bool BrowserTreeListCtrl::ShowMenu(wxTreeItemId& itemId, const wxPoint& pt)
{
  bool wasHandled = false;
  bool canAccessSharedMemory = UnisonCanAccessSharedMemory();
  bool canExecGhost = UnisonCanExecGhost(); // must be READY
  bool compileInProcress = UnisonCompileInProcess();

  // 140515 MEM 2012-02-17 clear the created base symbol pointer as we're doing something different
  IdeApplication * ideApp = dynamic_cast<IdeApplication*>(wxTheApp);
  if (ideApp) ideApp->SetCreatedBaseSymbol(NULL); // clear this out regardless what we're doing.

  IdeBrowserDocument *browserDoc = NULL;
  BrowserView * view = (BrowserView*)GetView();
  if(view && view->GetDocument())
  {
    browserDoc = (IdeBrowserDocument *)view->GetDocument();
  }

  if(browserDoc == NULL) return(wasHandled);

  int flags = 0;
  HitTest(pt, flags);

  _active_node_id = itemId;
  wxArrayTreeItemIds selections; // items that were selected for the show menu
  int num_selected = GetSelections(selections);
  bool hasSameParent = HaveSameParent(selections);
  bool fileCommandsOk = m_view->IsKindOf(CLASSINFO(IdeFilesView));

  browserblob * mouseBlob = GetBrowserBlob(itemId);

  // if we didn't hit on an item at all, the item could be null or
  // the hit test flags should indicate we weren't on an item label or icon
  if(!itemId.IsOk() || mouseBlob == NULL
     || (flags & wxTREE_HITTEST_ONITEM) == 0
     || (mouseBlob &&
         ( mouseBlob->GetBlobType() == browserblob::BT_PROGRAM_FILE
           || mouseBlob->GetBlobType() == browserblob::BT_OBJECT_FILES_FOLDER
           || mouseBlob->GetBlobType() == browserblob::BT_PATTERN_FILE
           || mouseBlob->GetBlobType() == browserblob::BT_PATTERN_FOLDER)))
  {
    wxMenu menu;

    if (!itemId.IsOk() || (flags & wxTREE_HITTEST_ONITEM) == 0) UnselectAll();
    createGenericMenu(menu, canAccessSharedMemory, canExecGhost && !compileInProcress, fileCommandsOk);

    PopupMenu(&menu, mouseBlob, pt);
    wasHandled = true;
  }
  else if(!itemId.IsOk() || mouseBlob == NULL
     || (flags & wxTREE_HITTEST_ONITEM) == 0
     || (mouseBlob &&
         (mouseBlob->GetBlobType() == browserblob::BT_GLOBAL_PATHS)))
  {
    wxMenu menu;

    if (!itemId.IsOk() || (flags & wxTREE_HITTEST_ONITEM) == 0) UnselectAll();
    BTAction allowed = canExecGhost;

    menu.Append( IDE_BROWSER_OPEN_OBJECT, wxT("&Open..."));
    menu.Enable( IDE_BROWSER_OPEN_OBJECT, BT_ACTION_HAS_OPEN(allowed));

    PopupMenu(&menu, mouseBlob, pt);
    wasHandled = true;
  }
  else
  {
        bool inTestProg = mouseBlob->InTestProg();
        bool canBuild = !compileInProcress && !WaitForDebugger();
        switch(mouseBlob->GetBlobType())
        {
            case browserblob::BT_APP_LIB_FOLDER:
                {
                    wxMenu menu;
                    createAppLibFolderMenu(menu, canExecGhost && canBuild, canBuild);
                    PopupMenu(&menu, mouseBlob, pt);
                    wasHandled = true;
                }
                break;
            case browserblob::BT_IMM_MODE_FOLDER:
                {
                    wxMenu menu;
                    createImmModeFilesFolderMenu(menu, canExecGhost, canAccessSharedMemory);
                    PopupMenu(&menu, mouseBlob, pt);
                    wasHandled = true;
                }
                break;
            case browserblob::BT_OBJECT_TYPE_FOLDER:
                {
                    BTAction perms = BT_ACTION_ALL;

                    wxMenu menu;
                    wxString selectedText = wxEmptyString;
                    if(num_selected == 1)
                    {
                        // make sure we show the TestGroup/ConcurrentTestGroup if that's what is here
                        selectedText = ewGetDisplayTypeName(mouseBlob->GetType());
                        if(!ewAllowsTestGroup(mouseBlob->GetType()))
                        {
                          perms = view->GetPermission(mouseBlob->GetType());
                        }
                    }

                    if(mouseBlob->GetType() == EV_IMM_MODE)
                    {
                        bool isDebug = false;
                        if(view)
                        {
                            ewDocManager * docmgr = view->GetDocumentManager();
                            if(docmgr)
                            {
                                IdeDebugDocument *debugdoc = (IdeDebugDocument*)docmgr->FindDocument("DebugService", ewDOCVIEW_SERVICE );
                                if(debugdoc)
                                {
                                    isDebug = debugdoc->GetDebuggerOn();
                                }
                            }
                        }
                        if(!isDebug)
                        {
                            perms = perms & ~(BT_ACTION_NEW);
                        }
                    }

                    createObjectFolderMenu(menu, canAccessSharedMemory, canExecGhost && canBuild,
                                           fileCommandsOk,
                                           mouseBlob->GetType() == EV_APPL_LIB && canBuild,
                                           perms, selectedText);
                    PopupMenu(&menu, mouseBlob, pt);
                    wasHandled = true;
                }
                break;
           // 147751 MEM 2013-04-22  added support for themes
          case browserblob::BT_THEMES_FOLDER: // Global Themes
              {
                  BTAction perms = BT_ACTION_THEME;
                  fileCommandsOk = false;

                  wxMenu menu;
                  wxString selectedText = wxEmptyString;

                  createObjectFolderMenu(menu, canAccessSharedMemory, canExecGhost && canBuild,
                                         fileCommandsOk,
                                         mouseBlob->GetType() == EV_APPL_LIB && canBuild,
                                         perms, selectedText);
                  PopupMenu(&menu, mouseBlob, pt);
                  wasHandled = true;
              }
              break;
           // 147751 MEM 2013-04-22 these are the leaves that go in the themes branch
          case browserblob::BT_THEMES_TYPE: // alias map or format set
               {
                   BTAction perms = BT_ACTION_THEME;
                   fileCommandsOk = false;

                   wxMenu menu;
                   wxString selectedText = wxEmptyString;
                   if(num_selected == 1)
                   {
                       // make sure we show the TestGroup/ConcurrentTestGroup if that's what is here
                       selectedText = ewGetDisplayTypeName(mouseBlob->GetType());
                       if(!ewAllowsTestGroup(mouseBlob->GetType()))
                       {
                         perms = view->GetPermission(mouseBlob->GetType());
                       }
                   }

                   createObjectFolderMenu(menu, canAccessSharedMemory, canExecGhost && canBuild,
                                          fileCommandsOk,
                                          mouseBlob->GetType() == EV_APPL_LIB && canBuild,
                                          perms, selectedText);
                   PopupMenu(&menu, mouseBlob, pt);
                   wasHandled = true;
               }
               break;

            case browserblob::BT_APP_LIB:
                {
                    wxMenu menu;
                    wxString selectedText = wxEmptyString;
                    if(num_selected == 1)
                    {
                        selectedText = GetItemText(itemId);
                    }
                    createAppLibMenu(menu, canExecGhost && canBuild, canBuild, selectedText);
                    PopupMenu(&menu, mouseBlob, pt);
                    wasHandled = true;
                }
                break;
            case browserblob::BT_IMM_MODE:
                {
                    wxMenu menu;
                    wxString selectedText = wxEmptyString;
                    if(num_selected == 1)
                    {
                        selectedText = GetItemText(itemId);
                    }
                    createImmModeFilesMenu(menu, canExecGhost, canAccessSharedMemory, selectedText);
                    PopupMenu(&menu, mouseBlob, pt);
                    wasHandled = true;
                }
                break;
            case browserblob::BT_SOURCE_FOLDER:
            case browserblob::BT_INCLUDE_FOLDER:
            case browserblob::BT_SOURCE_FILE:
            case browserblob::BT_INCLUDE_FILE:
                {
                    if( fileCommandsOk)
                    {
                        wxMenu menu;
                        if(mouseBlob->GetBlobType() == browserblob::BT_SOURCE_FOLDER
                           || mouseBlob->GetBlobType() == browserblob::BT_INCLUDE_FOLDER)
                        {
                            menu.Append( IDE_BROWSER_FILES_ADD, wxT("&Add File(s)..."));
                            menu.Enable( IDE_BROWSER_FILES_ADD, canAccessSharedMemory );
                            menu.AppendSeparator();
                            menu.Append( IDE_BROWSER_EXPAND_SELECTED, wxT("Expa&nd Selected"), wxT("Expand all selected folders"));
                            menu.Append( IDE_BROWSER_COLLAPSE_SELECTED, wxT("Colla&pse Selected"), wxT("Collapse all selected folders"));
                        }
                        else
                        {
                            menu.Append( IDE_BROWSER_FILES_ADD, wxT("&Add File(s)..."));
                            menu.Enable( IDE_BROWSER_FILES_ADD, canAccessSharedMemory );
                            menu.Append( IDE_BROWSER_FILES_OPEN, wxT("&Open File"));
                            menu.Enable( IDE_BROWSER_FILES_OPEN, true );

                            menu.AppendSeparator();

                            menu.Append( IDE_BROWSER_FILES_REMOVE, wxT("&Remove File"));
                            menu.Enable( IDE_BROWSER_FILES_REMOVE, canAccessSharedMemory );
							
							wxString textFile = wxT("TextFile");
							add3rdPartyMenus(menu, textFile);							
                        }
                        PopupMenu(&menu, mouseBlob, pt);
                        wasHandled = true;
                    }
                }
                break;
            case browserblob::BT_EXTERNAL_FILES:
                {
                    if( fileCommandsOk)
                    {
                        wxMenu menu;
                        createExternalRefMenu(menu, canAccessSharedMemory, canExecGhost && canBuild);

                        PopupMenu(&menu, mouseBlob, pt);
                        wasHandled = true;
                    }
                }
                break;
            case browserblob::BT_OBJECT:
                {
                    BTAction perms = BT_ACTION_ALL;
                    bool needsCompile = false;

                    wxString selectedText = wxEmptyString;
                    if(num_selected == 1)
                    {
                      selectedText = GetItemText(itemId);
                      perms = view->GetPermission(mouseBlob->GetType());

                      // so we know if the app lib is dirty
                      if(mouseBlob->GetType() == EV_APPL_LIB)
                      {
                        BaseSymbol * bs = (BaseSymbol*)mouseBlob->get_base();
                        needsCompile = globalAppLibCache.NeedsCompile(bs);
                      }
                    }
                    if(mouseBlob->GetType() == EV_IMM_MODE)
                    {
                        bool isDebug = false;
                        if(view)
                        {
                            ewDocManager * docmgr = view->GetDocumentManager();
                            if(docmgr)
                            {
                                IdeDebugDocument *debugdoc = (IdeDebugDocument*)docmgr->FindDocument("DebugService", ewDOCVIEW_SERVICE );
                                if(debugdoc)
                                {
                                    isDebug = debugdoc->GetDebuggerOn();
                                }
                            }
                        }
                        if(!isDebug)
                        {
                            perms = perms & ~(BT_ACTION_OPEN);
                            perms = perms & ~(BT_ACTION_NEW);
                            perms = perms & ~(BT_ACTION_DELETE);
                        }
                    }
                    wxMenu menu;
                    createObjectMenu(menu, canAccessSharedMemory, canExecGhost && canBuild,
                                     fileCommandsOk, mouseBlob->GetType() == EV_APPL_LIB && canBuild,
                                     needsCompile, perms, selectedText);

					wxString typeName = ewObjectTypeName ( mouseBlob->GetType()); // ev_type name
					add3rdPartyMenus(menu, typeName);							

                    PopupMenu(&menu, mouseBlob, pt);
                    wasHandled = true;
                }
                break;
                // 147751 MEM 2013-04-22 Added built in alias map and format set support
          case browserblob::BT_ALIAS_MAP_FILE:
          case browserblob::BT_FORMAT_SET_FILE:
              {
                  BTAction perms = BT_ACTION_THEME;
                  bool needsCompile = false;
                  fileCommandsOk = false;

                  wxString selectedText = wxEmptyString;
                  if(num_selected == 1)
                  {
                    selectedText = GetItemText(itemId);
                  }
                  wxMenu menu;
                  createObjectMenu(menu, canAccessSharedMemory, canExecGhost && canBuild,
                                   fileCommandsOk, mouseBlob->GetType() == EV_APPL_LIB && canBuild,
                                   needsCompile, perms, selectedText);
                  PopupMenu(&menu, mouseBlob, pt);
                  wasHandled = true;
              }
              break;

        }
  }
  return(wasHandled);
}

void BrowserTreeListCtrl::OnItemMenu(wxTreeEvent& event)
{
  // the pop-up menu should be dealt with on the right mouse click down.
  // this message is received on the right mouse click release, so make sure no one
  // does anything with this, so tell it that the even was NOT skipped
  event.Skip(false);
}

void BrowserTreeListCtrl::NotifySetFocusEvent( /*wxFocusEvent& event*/ )
{
  // tell the docmanager that this is the focused view
  ewView *viewx = GetView();
  if(viewx )
  {
    ewDocManager *edm = viewx->GetDocumentManager();
    if(edm)
    {
      edm->ActivateView( viewx, true );
    }
  }
}

/// TODO: We programmatically select items when we move them, so this fires off.
/// if we do anything with this event, we may need to set some sort of ignore
void BrowserTreeListCtrl::OnSelectionChanged(wxTreeEvent& event)
{
  if(event.GetEventObject() == this)
  {
    BrowserView * view = (BrowserView*)GetView();
    if(view)
    {
      view->UpdateMenus();
    }

    // setting Skip to false, causes us to stop processing the event.
    // in this case, we always want to stop processing this event EVEN if
    // we didn't do anything
    event.Skip(false);
  }
}


void BrowserTreeListCtrl::OnDeleteItem(wxTreeEvent& event)
{
  if(event.GetEventObject() != this)
  {
    // tell the event processing to keep looking for the correct tree list control
    event.Skip(true);
    return;
  }
  wxTreeItemId itemId = event.GetItem();
  BrowserTreeItemData * itemData = (BrowserTreeItemData*)GetTreeListItemDataFromId(itemId);

  BrowserView * view = (BrowserView *)GetView();
  if(itemData && itemData->GetNode() && view)
  {
    itemData->SetNode(NULL);
   // SetItemData(itemId, NULL);

    // delete itemData; whatever called OnDeleteItem will delete item which deleted the item Data
  }

  // tell the event processing that we've taken care of this.
  event.Skip(false);
}
  // when we are re-FillTree, then we move the m_tree_house aside and set m_tree_house to NULL.
  // THEN, we delete the root. Eventually, the message comes down and we actually delete the item.
  // However, in the case of the FillTree, we don't want to do that b/c we need to copy the folder
  // states. Use this for times not related to FillTree or delete of the tree such as when you're
  // deleting a single item from the tree.
void BrowserTreeListCtrl::DeleteTreeNode(tree_node *node)
{
  BrowserView * view = (BrowserView *)GetView();

  if(node && view->m_tree_house)
    {
    if(node->get_type() == TF_TREE_FOLDER)
    {
      view->m_tree_house->remove_folder(node);
    }
    view->m_tree_house->disconnect_links(node);
    delete node;
    node = NULL;
    /// TODO: Probably should be deleting the mouseBlob as well!!
  }
}

void BrowserTreeListCtrl::OnFolderState(wxTreeEvent& event)
{
  if(event.GetEventObject() != this )
  {
    // tell the event processing to keep looking for the correct tree list control
    event.Skip(true);
    return;
  }

  if(IgnoreFolderState())
  {
    return;
  }
  wxTreeItemId itemId = event.GetItem();
  tree_node *node = GetTreeNodeFromId(itemId);
  BrowserView * view = (BrowserView *)GetView();
  if(view && node && node->get_type() == TF_TREE_FOLDER)
  {
    if(event.GetEventType() == wxEVT_COMMAND_TREE_ITEM_COLLAPSED )
    {
      node->set_state(TF_TREE_FOLDER_CLOSED);
      view->m_tree_house->rebuild_visible();
    }
    else if(event.GetEventType() == wxEVT_COMMAND_TREE_ITEM_EXPANDED)
    {
      node->set_state(TF_TREE_FOLDER_OPENED);
      view->m_tree_house->rebuild_visible();
    }
  }
  // tell the event processing that we've taken care of this.
  event.Skip(false);
}

void BrowserTreeListCtrl::OnItemRClick(wxTreeEvent& event)
{
  if(event.GetEventObject() != this)
  {
    // tell the event processing to keep looking for the correct tree list control
    event.Skip(true);
    return;
  }

  wxTreeItemId itemId = event.GetItem();
  wxTreeItemData *item = itemId.IsOk() ? (wxTreeItemData *)GetItemData(itemId) : NULL;

  bool wasHandled = ShowMenu(itemId, event.GetPoint());

  ewView * view = GetView();
  if(view && wasHandled)
  {
    IdeBrowserDocument *browserDoc = (IdeBrowserDocument *)view->GetDocument();
    if(browserDoc != NULL && browserDoc->NeedsService() != 0)
    {
      // cause the views to be updated... this should probably be removed when we
      // get the envision client messaging working AND we get real objects.
      browserDoc->UpdateAllViews();
    }
  }

  // setting Skip to false, causes us to stop processing the event.
  // in this case, we always want to stop processing this event EVEN if
  // we didn't do anything
  event.Skip(false);
}

//////////////////////////////////////////////////////////////////
//
//
// browser views
//
//
//////////////////////////////////////////////////////////////////
//
BEGIN_EVENT_TABLE ( BrowserView, ewView )
EVT_MENU_RANGE( EXPAND_ALL_ID, COLLAPSE_ALL_ID, BrowserView::OnExpand )
EVT_MENU_RANGE( BUILD_DEBUG_ID, VALIDATE_DUPLICATES_ID, BrowserView::OnAppLibCommand )
EVT_MENU_RANGE( IDE_BROWSER_EXPAND_ALL, IDE_BROWSER_COLLAPSE_ALL, BrowserView::OnExpand )
EVT_MENU_RANGE( IDE_BROWSER_SAVE_SELECTED, IDE_BROWSER_SAVE_AS_SELECTED, BrowserView::OnObjectSave)
EVT_MENU_RANGE( OVERLAY_FILE, OVERLAY_SELECTED, BrowserView::OnOverlay)
END_EVENT_TABLE ()

// 147751 MEM 2013-04-22 Added new color to support themes
BrowserView::BrowserView()
: ewView(), m_frame(NULL),m_editor(NULL), m_imagelist(NULL), m_tree_house(NULL), m_auto_ext_launch(true), m_auto_int_launch(true), m_themes_fg(*wxLIGHT_GREY)
{
  m_tree_house = new BrowserTreeHouse();

  Connect( wxID_ANY, wxEVT_COMMAND_FIND, wxFindDialogEventHandler( BrowserView::OnFind));
  Connect( wxID_ANY, wxEVT_COMMAND_FIND_NEXT, wxFindDialogEventHandler( BrowserView::OnFind));

  // 147751 MEM 2013-04-22 getting the righ color
  IdeConfigAccess * access = NULL;
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if(frame)
  {
    access = frame->GetConfigAccess();
  }
  m_themes_fg = access ? access->GetColor ( EX_INSENSITIVE_FONT_COLOR ): LTXConfigAccess::get_named_color( 10 ); // dark grey
}

BrowserView::~BrowserView()
{
  m_frame = NULL;
  m_editor = NULL;
  if (m_imagelist) {  //SPR162500
    delete m_imagelist;
  m_imagelist = NULL;
  } 
  if(m_tree_house)
  {
    m_tree_house->recalculate_folder_cache();
    delete m_tree_house;
  }
  m_tree_house = NULL;
}

void BrowserView::ApplicationLibrariesChanged(PrivacyWrapper<UTL_ApplicationLibrary>)
{
  UpdateAppLibStates();
}

extern int16 my_sender_id;
extern  int16 sender_id;
extern int16 command_id;

bool BrowserView::DoObjectSave(int save_id)
{
  IdeBrowserDocument *bdoc = (IdeBrowserDocument*)GetDocument();
  ewView *wkView = UnisonGetWorkspaceView(BROWSER_WORKSPACE);

  bool amCurrentView = (bdoc == GetDocumentManager()->GetCurrentDocument()) && (wkView == this);
  if ( !UnisonCanAccessSharedMemory() || !amCurrentView || m_editor == NULL || bdoc == NULL)
  {
    return false;
  }


  if(save_id == IDE_BROWSER_SAVE_SELECTED)
  {
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if(!tryShmLock) // is the semaphore avaliable?
    {
      return false;
    }
	{

    wxBusyCursor wait_for_me;

    int object_saved = 0;
    wxString buf = selected_objects_into_list( object_saved );
    if( object_saved == 0 || buf.c_str() == NULL ) return false;

    wxString buffer = wxString::Format( "-p %d%s", object_saved, buf.c_str() );

    EV_CURTP->EVXStateNotification(EVX_PROGRAM_SAVING, "Program saving");
    my_sender_id = ev_create_new_wnid(getenv("DISPLAY"),WindowID,EV_X_OT);
    sender_id = my_sender_id;
    command_id = 1;
    RunObjectProcessor( buffer.c_str() );
	}
  // WaitFor... releases the semaphore for us
	WaitForObjectProcessorDone();
    EV_CURTP->EVXStateNotification( EVX_PROGRAM_SAVED,EV_NS( tr_sp->envif_filename ));
  }
  else if (save_id == IDE_BROWSER_SAVE_AS_SELECTED)
  {
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if(frame == NULL){return false;}

    wxBusyCursor wait_for_me;
    int object_saved = 0;

    wxString buf = selected_objects_into_list( object_saved );
    if( object_saved == 0 || buf.c_str() == NULL ) return false;


    // SPR 128287 begin changes to use the new save as... object processor service
    wxString startingDir = frame->GetLastDirectory();
    wxString descrBuf = wxT("Unison Files (*.uno)|*.uno|Envision Files (*.evo)|*.evo");
    wxString fullname;
    wxGenericFileDialog dfile(frame, "Select a file", startingDir.c_str(), wxEmptyString,
                              descrBuf, wxFD_OPEN, wxDefaultPosition);
    int returnCode = wxID_ANY;
    {
      SharedMemory::reverse_lock reverseShmLock;
      returnCode = dfile.ShowModal();
    }
    if(returnCode == wxID_OK)
    {
      fullname = dfile.GetPath();
      frame->SetLastDirectory(::wxPathOnly(fullname));
    }
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if(!fullname.IsEmpty() && tryShmLock ) // is the semaphore avaliable?
    {

      wxArrayTreeItemIds selections; // items that were selected for the show menu
      m_editor->GetSelections(selections);

      ewBaseSymbolArray obj_list;  // list of objects that will have the save called for them on them
      ewBaseSymbolArray nested_list; // list of all objects (visible & nonvisible) that are scheduled for save

      int has_objects = 0;       // so we know how to show the warnings
      int has_external_refs = 0;// so we know how to show the warnings
      bool has_subflows = 0;

      // we already cached the selections. unselect everything so we don't include extraneous items
      m_editor->UnselectAll();
      m_editor->DeNestSelected(selections, has_objects, has_external_refs, obj_list, nested_list, has_subflows);

      // SPR 128287 added a new file saving service in object processor.
      wxString buffer = wxString::Format(  "-f %s %d%s",
                                           fullname.c_str(), object_saved, buf.c_str() );

      EV_CURTP->EVXStateNotification(EVX_PROGRAM_SAVING, "Program saving");
      my_sender_id = ev_create_new_wnid(getenv("DISPLAY"),WindowID,EV_X_OT);
      sender_id = my_sender_id;
      command_id = 1;
      RunObjectProcessor( buffer.c_str() );
      // WaitFor... releases the semaphore for us
	  WaitForObjectProcessorDone();
      EV_CURTP->EVXStateNotification( EVX_PROGRAM_SAVED,EV_NS( tr_sp->envif_filename ));
    }
  }
  return true;
}

void BrowserView::OnObjectSave(wxCommandEvent& event)
{
  bool success = DoObjectSave(event.GetId());
  event.Skip(!success);
}

//******************************************************************************
wxString BrowserView::selected_objects_into_list( int& the_object_saved)
{
  int count = 0;
//  Source_Selection* ss = Source_Selection::instance();
//  ss->reset_all();
  wxString buf;

  wxArrayTreeItemIds selections; // items that were selected for the show menu
  m_editor->GetSelections(selections);

  ewBaseSymbolArray obj_list;  // list of objects that will have the save called for them on them
  ewBaseSymbolArray nested_list; // list of all objects (visible & nonvisible) that are scheduled for save

  int has_objects = 0;       // so we know how to show the warnings
  int has_external_refs = 0;// so we know how to show the warnings
  bool has_subflows = false; // so we know how to show the warnings

  m_editor->DeNestSelected(selections, has_objects, has_external_refs, obj_list, nested_list,has_subflows);

  int num = obj_list.GetCount();

  for ( int nn=0; nn<num; nn++ )
	{
    BaseSymbol * bs = obj_list[nn];
    if( bs )
    {
      wxString node_name = bs->GetName();
      if( !node_name.IsEmpty() )
      {
        BaseSymbol * obj = TR_FindSymbol( node_name.c_str() );
        if( obj ) /// its real-ish, process...
        {
          buf += wxT( " " );
          buf += node_name.c_str();
          count ++; // bump the count
        }
      }
      else if( bs->GetType() == EV_EXTERNAL_REF )
      {
        node_name = bs->GetFullName();
        if( !node_name.IsEmpty() )
        {
          BaseSymbol * obj = TR_FindSymbol( node_name.c_str() );
          if( obj ) /// its real-ish, process...
          {
            buf += wxT( " " );
            buf += node_name.c_str();
            count ++; // bump the count
          }
        }
      }
    }
  }

   the_object_saved = count;  // upperArea->get_num_objects() - ss->total_files();
   return buf;
} // selected_objects_into_list

bool BrowserView::DoObjectOverlay(int overlay_id)
{
  IdeBrowserDocument *bdoc = (IdeBrowserDocument*)GetDocument();
  ewView *wkView = UnisonGetWorkspaceView(BROWSER_WORKSPACE);

  bool amCurrentView = (bdoc == GetDocumentManager()->GetCurrentDocument()) && (wkView == this);
  if (!amCurrentView)
  {
    return false;
  }

  IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
  if( !UnisonCanExecGhost() || m_editor == NULL || bdoc == NULL || frame == NULL)
  {
    if(frame)frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
    else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
    return false;
  }

  if(overlay_id == OVERLAY_FILE)
  {
     // 133372 02-22-2011 MEM am not using the string from the ProgramControl service.
      // the service returns the filter string like: "*.(un[ao])|lib*.(un,ut}.so)".
      // but wx file filters need to look like:
     wxString filter = wxT("Object Files (*.un[oa])|*.uno;*.una| Application Libraries (lib*.{un.,ut}so)|lib*.un.so;lib*.utso");

    // 133372 02-22-2011 MEM give our string to the wx file selection dialog
    ExternalRefFileDialog dfile(frame, "Select a file", frame->GetLastDirectory(), wxEmptyString,
                                 filter, wxFD_OPEN|wxFD_FILE_MUST_EXIST, wxDefaultPosition);

    int returnCode = wxID_ANY;
    {
      SharedMemory::reverse_lock reverseShmLock;
      returnCode = dfile.ShowModal();
    }
    if(returnCode == wxID_OK)
    {
      wxBusyCursor wait_for_me;
      // returns the full path (directory and filename) of the selected file.
      wxString fullname = dfile.GetPath();
      if(!fullname.IsEmpty())
      {
          // update our global
          frame->SetLastDirectory(::wxPathOnly(fullname.c_str()));
          wxString new_filename;
          if ( evm_need_to_evaluate(fullname.c_str()) )
             new_filename = evm_evaluate(fullname.c_str());
          else
             new_filename = fullname;

          overlay_file( (char*)new_filename.c_str(), dfile.GetAutoCompile(),0, dfile.GetNeedsExtRef());
       }
    }
    return true;
  }

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (overlay_id == OVERLAY_SELECTED && tryShmLock ) // is the semaphore avaliable?
  {
    wxBusyCursor wait_for_me;

    int object_saved = 0;
    wxString buf = selected_objects_into_list( object_saved );
    if( object_saved == 0 || buf.c_str() == NULL ) return false;

    wxString buffer = wxString::Format( "-g %d%s", object_saved, buf.c_str() );

    my_sender_id = ev_create_new_wnid(getenv("DISPLAY"),WindowID,EV_X_OT);
    sender_id = my_sender_id;
    command_id = 1;
    // call ev_central to save... hello ? ev_central are you there, hello... hello... hell-o...
  //  wxString msg = wxString::Format("OVERLAY_SELECTED message to ObjectProcessor: %s", buffer.c_str());
 //   wxLogMessage(buffer.c_str());
    RunObjectProcessor( buffer.c_str() );
    // WaitFor... releases the semaphore for us
    WaitForObjectProcessorDone();
  }
  return true;
}

void BrowserView::OnOverlay(wxCommandEvent& event)
{
  bool success = DoObjectOverlay(event.GetId());
  event.Skip(!success);
}


void BrowserView::overlay_file( char *filename, int the_autocompile, int auto_bins, int wantExtRef )
{
  if( !UnisonCanExecGhost() || m_editor == NULL)
  {
    IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
    if(frame)frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
    else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
    return;
  }
   //int16 my_sender_id;
   //int16 sender_id;

   char command_arg[PATH_MAX];
   EV_TESTPROGSTATE state = (EV_TESTPROGSTATE)-1;

   bool bObjProcRun = false;
   if ( EV_CURTP != NULL ) {
	   SharedMemory::lock shmLock;
      state = EV_CURTP->GetState();

      if ( state == EV_TP_READY ) {
         /*my_sender_id =*/ ev_create_new_wnid(getenv("DISPLAY"),WindowID,EV_X_OT);
         //sender_id = my_sender_id;
         command_id = 1;
         memset(command_arg,0,sizeof(command_arg));
         sprintf(command_arg,"-o %s", EV_NS(filename));
         bObjProcRun = RunObjectProcessor( command_arg, the_autocompile , auto_bins, wantExtRef );
      }
	}
   if (bObjProcRun)
   {
     // WaitFor... releases the semaphore for us
	   WaitForObjectProcessorDone();
   }
}

//------------------------------------------------------------------------------
// PURPOSE: To spawn the ObjectProcessor with all the arguments necessary.
// RECEIVE: the_argument - the switch and the fullpath or the object list.
bool BrowserView::RunObjectProcessor( const char* the_argument, int the_autocompile, int auto_bins, int wantExtRef )
{
   const char* ObjProc = ObjectProcessProcessName_Args( the_autocompile, auto_bins, wantExtRef );
      char buf[20000] = "";
      sprintf( buf, "%s%s", ObjProc, EV_NS( the_argument ));

      wxLogMessage(buf);

	ObjectProcessorLauncher(buf);
	return true;
} // RunObjectProcessor */

void BrowserView::OnAppLibCommand(wxCommandEvent& event)
{
  IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );

  int id = event.GetId();
  switch( id )
  {
    case BUILD_DEBUG_ID:
    case BUILD_OPTIMIZE_ID:
      {
        // figure out are we really doing all
        int answer = wxID_OK;
        bool auto_save_check = frame->GetSettings()->GetBool("/Browser/AutoCompile");
        if(!auto_save_check)
        {
          wxString msg = wxT("Changing the library build type requires a rebuild \n"\
                             "and reload of the libraries. Ok to continue?");
          answer = LtxDontAskDialog (frame, wxT("Warning"), msg, wxT("/Browser/AutoCompile"));
        }
        SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
        if( answer != wxID_OK || !UnisonCanExecGhost() || !tryShmLock)
        {
          return;
        }

        globalAppLibCache.SetLibraryType(id == BUILD_OPTIMIZE_ID);

        ewDocManager * docManager = GetDocumentManager();
        // although the applib documents don't do anything specific for compile complete,
        // we need this to kick any open AppLib and the browsers
        // this lets the rest of the system ignore this message if they don't care
        docManager->UpdateAllViews((wxObject*)exVIEW_REASON_COMPILE_STATUS);

        IdeCompileDocument *compileme = (IdeCompileDocument *)docManager->FindDocument("Compile", ewDOCVIEW_SERVICE );

        if(compileme == NULL) // create and initialize the service
        {
          compileme = (IdeCompileDocument *) docManager->CreateService( "Compile", wxDOC_SILENT, 0 );
          compileme->SetFrame( frame );
        }

        // doing all
        ewBaseSymbolArray baseSymbolArray;
        if (compileme) compileme->Build(baseSymbolArray, true);
          // we processed this so stop processing it
         event.Skip(false);
      }
     break;
      case VALIDATE_DUPLICATES_ID:
      {
        ewBaseSymbolArray baseArray;
        globalAppLibCache.CopyBaseSymbolArray(baseArray, false);
        std::vector<std::string> libraryNames;
        for(int ii = 0; ii < baseArray.GetCount(); ii++)
        {
            auto appLibObj = PrivacyWrapper<UTL_ApplicationLibrary>(static_cast<UTL_ApplicationLibrary *>(baseArray[ii]));
            if (appLibObj)
                libraryNames.push_back(appLibObj->getDescription()->get_dll_filename());
        }
        DuplicateSymbolsValidation (libraryNames);
      }
      break;
  }
}

void BrowserView::OnExpand(wxCommandEvent& event)
{
    if(event.GetId() == EXPAND_ALL_ID || event.GetId() == COLLAPSE_ALL_ID
     || event.GetId() == IDE_BROWSER_EXPAND_ALL || event.GetId() == IDE_BROWSER_COLLAPSE_ALL)
    {
        if(m_editor)
        {
            m_editor->ProcessEvent(event);
        }
        // we processed this so stop processing it
         event.Skip(false);
    }
}
void BrowserView::updateDependentColumns(wxTreeItemId& item, unsigned int what)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( !UnisonCanAccessSharedMemory() || m_editor == NULL
      || !tryShmLock ) // is the semaphore avaliable?)
  {
    IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
    if(frame)frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
    else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
    return;
  }

  if(item.IsOk() && m_editor)
  {
    browserblob * blob = m_editor->GetBrowserBlob(item);
    if(blob)
    {
      if(what & ideBV_OBJECT_USAGE &&
         (blob->GetBlobType() == browserblob::BT_APP_LIB || blob->GetBlobType() == browserblob::BT_OBJECT))
      {
        BaseSymbol * base = (BaseSymbol*)blob->get_base();
        if(base)
        {
          // 143919 MEM 2012-08-08 -- should have been caught before this but this is safe too
          if(ewIsATestGroup(base))
          {
            EVO_SharedFlowNode *sharedFlowNode = (EVO_SharedFlowNode *)base;
            if (sharedFlowNode->IsTempObj()) return;
          }
            wxString usage = wxString::Format( "%d", base?base->NumAncestors():0);
            blob->SetColumnString(usage,2);
        }
      }
      if(what & ideBV_PATHS)
      {
        if(blob->GetBlobType() == browserblob::BT_PROGRAM_FILE)
        {
          if(IsKindOf(CLASSINFO(IdeFilesView)))
          {
            IdeFilesView * filesBrowser = (IdeFilesView*)this;

            wxArrayString columnStrings;
            filesBrowser->getTestProgramStrings(columnStrings);

            blob->SetColumnStrings(columnStrings);
          }
        }
        else if(blob->GetBlobType() == browserblob::BT_INCLUDE_FOLDER)
        {
          if(IsKindOf(CLASSINFO(IdeFilesView)))
          {
            IdeFilesView * filesBrowser = (IdeFilesView*)this;
            filesBrowser->updateIncludeFolder(item);
          }
          return;
        }
        else if(blob->GetBlobType() == browserblob::BT_SOURCE_FOLDER)
        {
          if(IsKindOf(CLASSINFO(IdeFilesView)))
          {
            IdeFilesView * filesBrowser = (IdeFilesView*)this;
            filesBrowser->updateSourceFolder(item);
          }
          return;
        }
        else if (blob->GetBlobType() == browserblob::BT_APP_LIB || blob->GetBlobType() == browserblob::BT_OBJECT)
        {
          BaseSymbol * base = (BaseSymbol*)blob->get_base();
          if(base)
          {
            ev_type theType = blob->GetType();
            wxArrayString columnStrings;
            wxString usage = wxString::Format( "%d", base?base->NumAncestors():0);

            wxString pathCopy; // we have to copy the fullpath name out or it changes
            wxArrayString variables;

            EVO_ExternalRef * eref = base?(EVO_ExternalRef*)base->GetExternalRef():NULL;
            if(eref)
            {
              wxFileName filename = ewGetExtRefFullName(eref);
              if(filename.HasName())
              {
                pathCopy = filename.GetFullPath();
              }
            }

            if(base && (theType == EV_TI_PATTERN || theType == EV_PATTERN_LV))
            {
              pathCopy = GetPatternPath(base, ev_ShowValue);
              variables.Add(GetPatternPath(base, ev_ShowExpr));
              blob->SetVariableStrings(variables);
            }

            wxString objName = base->GetName();
            setColumnStrings(columnStrings, objName.c_str(), pathCopy.c_str(), usage.c_str(),  (base?base->GetComment():NULL));
            blob->SetColumnStrings(columnStrings);
          }
        }
      }
    }

    if(m_editor->HasChildren(item))
    {
      wxTreeItemIdValue cookie = NULL;
      wxTreeItemId child = m_editor->GetFirstChild(item, cookie);
      while (child.IsOk())
      {
        updateDependentColumns(child, what);
        child = m_editor->GetNextChild(item, cookie);
      }
    }
  }
}

/// checks that the sysmbol in in the cache. If it is, then the
/// itme is updated. otherwise, there is no change to the item
void BrowserView::updateAppLibItemState(wxTreeItemId& item, BaseSymbol * bs)
{
  int index = globalAppLibCache.Contains(bs);
  if(index != wxNOT_FOUND)
  {
    stgcore::Privacy privacy = bs ? bs->GetDerivedPrivacy() : stgcore::Privacy::Public;
    int mini = ev_type2mini(EV_APPL_LIB, privacy);

    // Don't show dirty icon for DCV apps 163665
    if (globalAppLibCache.NeedsCompile(bs) && privacy == stgcore::Privacy::Public &&
        !EV_CURTP->IsBoardDiagnostic())
      mini = MINI_DIRTY_APPLIB;
    m_editor->SetItemImage(item, GetImageIndex(mini));
    m_editor->SetItemBold(item, !globalAppLibCache.IsOptimized(bs));
  }
}

int BrowserView::indexAppLibId(wxTreeItemId& item)
{
  int max = m_app_lib_ids.GetCount();
  for(int ii = 0; ii < max; ii++)
  {
    if (item == m_app_lib_ids[ii])
      return ii;
  }
  return wxNOT_FOUND;
}
void BrowserView::addAppLibId(wxTreeItemId& item)
{
  int index = indexAppLibId(item);
  if(index == wxNOT_FOUND)
  {
    m_app_lib_ids.Add(item);
  }
}
void BrowserView::removeAppLibId(wxTreeItemId& item)
{
  int index = indexAppLibId(item);
  if(index != wxNOT_FOUND)
  {
    m_app_lib_ids.RemoveAt(index);
  }
}

// for each of the view's stored tree id's, update the icon and font.
// doesn't use a semaphore
void BrowserView::updateAppLibIds()
{
  int max_id = m_app_lib_ids.GetCount();
  for(int ii = 0; ii < max_id; ii++)
  {
    wxTreeItemId item = m_app_lib_ids[ii];
    browserblob * blob = m_editor->GetBrowserBlob(item);
    if(blob && blob->get_base())
    {
      updateAppLibItemState(item, (BaseSymbol *)blob->get_base());
    }
  }
}

// doesn't use a semaphore
void BrowserView::UpdateAppLibStates()
{
  updateAppLibIds();
  m_editor->Refresh();
}

void BrowserView::UpdateDependentColumns(unsigned int what)
{
  if( !UnisonCanAccessSharedMemory() || m_editor == NULL)
  {
    IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
    if(frame)frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
    else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
    return;
  }

  wxTreeItemId rootId = m_editor->GetRootItem();
  if(!rootId.IsOk() )
  {
    return;
  }

  updateDependentColumns(rootId, what);
  m_editor->Refresh();
}

void BrowserView::OnFind(wxFindDialogEvent& event)
{
  wxEventType type = event.GetEventType();
  if( m_editor && ( type == wxEVT_COMMAND_FIND || type == wxEVT_COMMAND_FIND_NEXT ) )
  {
    if(m_editor->SearchString(event))
    {
    }
    // we processed this so stop processing it
    event.Skip(false);
  }
}

/// callable to update the menus based upon the current state of the test editor
void BrowserView::UpdateMenus()
{
  IdeFrame *mainFrame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
  exIdHandles viewMenuHandles;
  IdeBrowserDocument * bdoc = (IdeBrowserDocument*)GetDocument();
  ewView *wkView = UnisonGetWorkspaceView(BROWSER_WORKSPACE);
  bool canExecGhost = UnisonCanExecGhost();
  bool compileInProcess = UnisonCompileInProcess();
  bool protectedProg = stgcore::Encryption::IsProtectedProgram();

  if(mainFrame && mainFrame->GetDocManager() && bdoc)
  {
    bool inReset = mainFrame->InReset();
    bool amCurrentView = (bdoc == mainFrame->GetDocManager()->GetCurrentDocument()) && (wkView == this);
    ex_menubar_manager * menu_bar_manager = mainFrame->GetDocManager()->GetMenuManager();
    if(menu_bar_manager && amCurrentView && m_editor)
    {
      exIdHandles viewMenuHandles;

      viewMenuHandles.Add(IDE_BROWSER_SAVE_SELECTED);
      if (!protectedProg)
      {
        viewMenuHandles.Add(IDE_BROWSER_SAVE_AS_SELECTED);
        viewMenuHandles.Add(OVERLAY_SELECTED);
      }

      wxArrayTreeItemIds selections;
      if(m_editor->GetSelections(selections) > 0)
      {
         // if we've got a flow node and it's not at a source breakpoing
         // and not secure
         if(canExecGhost && !WaitForDebugger() && !compileInProcess && !inReset)
         {
           menu_bar_manager->enable_on(viewMenuHandles);
         }
         else
         {
           menu_bar_manager->enable_off(viewMenuHandles);
         }
      }

      viewMenuHandles.Empty();

      viewMenuHandles.Add(OVERLAY_FILE);
      viewMenuHandles.Add(LIBRARY_MENU_ID);
      viewMenuHandles.Add(BUILD_DEBUG_ID);
      viewMenuHandles.Add(BUILD_OPTIMIZE_ID);

      viewMenuHandles.Add(VALIDATE_MENU_ID);
      viewMenuHandles.Add(VALIDATE_DUPLICATES_ID);

      // if we've got a flow node and it's not at a source breakpoing
      if(canExecGhost && !WaitForDebugger() && !compileInProcess && !inReset && !protectedProg)
      {
        menu_bar_manager->enable_on(viewMenuHandles);
      }
      else
      {
        menu_bar_manager->enable_off(viewMenuHandles);
      }
    }
  }
}

exIdHandles BrowserView::GetMenuHandles()
{
  exIdHandles viewMenuHandles;
  ewDocument * doc = GetDocument();
  ewView *wkView = UnisonGetWorkspaceView(BROWSER_WORKSPACE);

  bool amCurrentView = (doc == GetDocumentManager()->GetCurrentDocument()) && (wkView == this);
  IdeFrame *mainFrame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );

  // add Find and Find Again
  viewMenuHandles.Add(FIND_MENU_ID);
  viewMenuHandles.Add(FINDAGAIN_MENU_ID);
  viewMenuHandles.Add(FINDAGAINBACK_MENU_ID);

  viewMenuHandles.Add(EXPAND_ALL_ID);
  viewMenuHandles.Add(COLLAPSE_ALL_ID);

  wxArrayTreeItemIds selections;
  if(mainFrame && amCurrentView && m_editor && !WaitForDebugger())
  {
    bool inReset = mainFrame->InReset();

    bool canExecGhost = UnisonCanExecGhost();
    bool compileInProcess = UnisonCompileInProcess();

    if(canExecGhost && !compileInProcess && inReset)
    {
      viewMenuHandles.Add(OVERLAY_FILE);
      viewMenuHandles.Add(LIBRARY_MENU_ID);
      viewMenuHandles.Add(BUILD_OPTIMIZE_ID);
      viewMenuHandles.Add(BUILD_DEBUG_ID);

      viewMenuHandles.Add(VALIDATE_MENU_ID);
      viewMenuHandles.Add(VALIDATE_DUPLICATES_ID);
      if ( m_editor->GetSelections(selections) > 0)
      {
        viewMenuHandles.Add(IDE_BROWSER_SAVE_SELECTED);
        viewMenuHandles.Add(IDE_BROWSER_SAVE_AS_SELECTED);
        viewMenuHandles.Add(OVERLAY_SELECTED);
      }
    }
  }
  return(viewMenuHandles);
}

// helper to keep track of which types can have which operation done on them
// by default we use the browser document's IsAllowedOn, derived classes
// can override this
bool BrowserView::IsAllowedOn(BTAction action, ev_type theType)
{
  IdeBrowserDocument * browserDoc = (IdeBrowserDocument*)GetDocument();
  if(browserDoc)
  {
    return(browserDoc->IsAllowedOn(action, theType));
  }
  return(false);
}
// helper to return the bits of what this type can do returns BT_ACTION_NONE if error
BTAction BrowserView::GetPermission(ev_type theType)
{
  IdeBrowserDocument * browserDoc = (IdeBrowserDocument*)GetDocument();
  if(browserDoc)
  {
    return browserDoc->GetPermission(theType);
  }
  return(BT_ACTION_NONE);
}


// convenience function fish the parent tree_node out of the objectFolder treeitem
// returns NULL if not found or error
tree_node * BrowserView::GetTreeNodeFromId(wxTreeItemId& target)
{
  if(m_editor == NULL){
    return(NULL);
  }
  return(m_editor->GetTreeNodeFromId(target));
}

int BrowserView::GetImageIndex(int image)
{
  return(m_mini_map.Index(image));
}
void BrowserView::RenameObject(BaseSymbol*bs)
{
  if(bs == NULL){return;}
}

// 147751 MEM 2013-04-22 Added built in alias map and format set support
wxTreeItemId  BrowserView::addObjectFolder(wxTreeItemId& parentFolder, wxString& typeString, bool bInTestProg, bool bIsTheme)
{
  wxTreeItemId objectFolder;
  tree_node * parent_node = GetTreeNodeFromId(parentFolder);

  if(parent_node)
  {
    // now add the Objects child
    wxArrayString columnStrings;
    setColumnStrings(columnStrings, typeString);

    ev_type theType = ewGetTypeFromString(typeString);
    browserblob::BT_CONTENT_TYPE contentType = browserblob::BT_OBJECT_TYPE_FOLDER;

    // 147751 MEM 2013-04-22 Added theme support
    if(bIsTheme)
    {
      contentType = browserblob::BT_THEMES_TYPE; // this way we know it has special properties
    }
    browserblob * blobber = new browserblob(contentType, columnStrings, -1, NULL, theType, bInTestProg);
    tree_node * objects_node =  m_tree_house->create_node ( TF_TREE_FOLDER, blobber); // creates  a folder|file and tags it with data.
    if(objects_node)
    {
      objects_node->set_state(TF_TREE_FOLDER_CLOSED);
    }
    m_tree_house->into_folder_last(objects_node, parent_node); // inserts as last entry in target folder

    BrowserTreeItemData* btiData = new BrowserTreeItemData(objects_node);
    objectFolder = m_editor->AppendItem( parentFolder, typeString, -1, -1, btiData);
  }
  return(objectFolder);
}

void BrowserView::setColumnStrings(wxArrayString& columnStrings, const char *name, const char *path, const char* usage, const char* comment)
{
  columnStrings.Add(name);
  columnStrings.Add(path);
  columnStrings.Add(usage);
  columnStrings.Add(comment);
}


// 147751 MEM 2013-04-22 Added theme support
/// helper to quickly load all of the object into a single folder. Caller is responsible for all check and the caller must
/// first grab the mutex
wxTreeItemId BrowserView::addObjectChildren(wxTreeItemId& parentFolder, BaseSymbol** base_list, int numobj,
                                            ev_type theType, bool bInTestProg, bool bIsTheme)
{
  wxTreeItemId objectFolder;

  for(int nn=0; nn<numobj; nn++)
  {
    BaseSymbol * bs = base_list[nn];
    if( bs != NULL && bs->GetDisplayName())  {

      // 143556 MEM 2012-07-25 Don't show the clipboard/momeno versions.
      if(ewIsATestGroup(theType))
      {
        EVO_SharedFlowNode *sharedFlowNode = (EVO_SharedFlowNode *)bs;

        if(sharedFlowNode->IsTempObj() ||
           (bs->GetDisplayName()
            && strstr(bs->GetDisplayName(), flownode_momento::getTempNamePrefix()) != NULL))
        {
          continue;
        }
      }

      // Special case where we do not want to display anonymous inlined DeviceSetups
      if (theType == EV_DEVICE_SETUP && static_cast<UNO_DeviceSetup*>(bs)->IsAnonymous())
        continue;

      // 147751 MEM 2013-04-22 This is used in the object portion of the Files browser as well as the
      // Objects browser. In the case of the Files browser, we don't want to show the objects in the
      // objects section. Whereas, in the Objects browser, we do.
      if(!bIsTheme && ewIsReadOnly(bs))
      {
        continue;
      }

      // returns shared flow node name if EV_FLOWNODE/EV_UTEST/EV_CTEST
      wxString name = bs->GetDisplayName();

      if(!objectFolder.IsOk() && !name.IsEmpty())
      {
        wxString typeString = ewGetDisplayTypeName(theType);
        objectFolder = addObjectFolder(parentFolder, typeString);
      }
      if(objectFolder.IsOk())
      {
        int mini = ev_type2mini(theType, bs->GetDerivedPrivacy());
        browserblob::BT_CONTENT_TYPE item_type = browserblob::BT_OBJECT;

        // 147751 MEM 2013-04-22 Added built in alias map and format set support
        if(ewIsReadOnly(bs))
        {
          if(theType == EV_ALIAS_MAP)
          {
            item_type = browserblob::BT_ALIAS_MAP_FILE;
          }
          else
          {
            item_type = browserblob::BT_FORMAT_SET_FILE;
          }
        }

        wxTreeItemId objItem = addItem(objectFolder, TF_TREE_FILE, name, GetImageIndex(mini), item_type, bs, theType, bInTestProg);
        if(theType == EV_APPL_LIB)
        {
          addAppLibId(objItem);
          updateAppLibItemState( objItem, bs);
        }
      }
    }
  }
  return objectFolder;
}

// always returns false
bool BrowserView::updateSettings()
{
  IdeFrame * frame = (IdeFrame*)UnisonGetFrame();
  if(frame && frame->GetSettings())
  {
    m_auto_ext_launch = frame->GetSettings()->GetBool("/Browser/AutoExternalEditor");
    m_auto_int_launch = frame->GetSettings()->GetBool("/Browser/AutoInternalEditor");
  }
  return(false);
}

wxString BrowserView::GetSelectedStr()
{
  wxTreeItemId selectedItem =  m_editor->GetSelection();
  wxString itemText="";
  if(selectedItem.IsOk())
  {
    itemText = m_editor->GetItemText (selectedItem);//AA.
  }
  return itemText;
}

// 144500 vsargsya 2012-03-29
bool BrowserView::IsInBrowser(BaseSymbol*bs)
{
  return false;
}


IdeObjectsView::IdeObjectsView()
: BrowserView()
{
  SetViewName(wxT("Objects"));
}

/// the object view is simplier. We just look for the object type folder and change the object there
void IdeObjectsView::RenameObject(BaseSymbol*bs)
{
  if(bs == NULL){return;}
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( !UnisonCanAccessSharedMemory()  || !tryShmLock ) // is the semaphore avaliable?
  {
    IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
    if(frame)frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
    else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
    return;
  }

  wxString type = ewGetDisplayTypeName(ewGetType(bs));
  wxTreeItemId rootId = m_editor->GetRootItem();
  wxTreeItemId objectTypeFolder = findChild(rootId, type);
  if(objectTypeFolder.IsOk())
  {
    wxTreeItemId objectId = findObject(objectTypeFolder, bs, false);
    browserblob * blob = m_editor->GetBrowserBlob(objectId);
    if(objectId.IsOk() && blob && blob->get_base() == bs)
    {
      wxString name = bs->GetDisplayName();
      m_editor->SetItemText(objectId, name);

      blob->SetColumnString(name, 0);
      m_editor->SortChildren(m_editor->GetItemParent(objectId));
      m_editor->Refresh();
    }
  }
}


wxString BrowserView::GetPatternPath(BaseSymbol * base, ev_ExprDisplayMode mode)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (!tryShmLock) // is the semaphore avaliable?
    return wxEmptyString;

  wxString pathCopy = wxEmptyString;
  // patterns are handled differntly
  if( mode == ev_ShowValue )  // Value
  {
    if( base->GetCacheSaveFlag() )
    {
      pathCopy = wxString::Format( "%s",EV_NS( evm_evaluate(base->GetAioPathEvc() ) ));
      if( pathCopy.EndsWith("/"))
        pathCopy.Truncate(pathCopy.Length()-1);
    }
    else if((base->GetAioPathName() != NULL ) && ( strcmp(base->GetAioPathName(), "") != 0 )
      && ( base->ResolveAIOFilePath() == NULL ))
    {
      pathCopy = wxString::Format( "%s", EV_NS(evm_evaluate( base->GetAioPathName() ) ));
      if( pathCopy.EndsWith("/"))
        pathCopy.Truncate(pathCopy.Length()-1);
    }
    else
    {
      pathCopy = dir_part( base->ResolveAIOFilePath() );
    }
  }
  else
  {
    if( base->GetCacheSaveFlag() )
    {
      pathCopy = base->GetAioPathEvc();
    }
    else if( base->GetAioPathName() != NULL && strcmp(base->GetAioPathName(), "") != 0 )
    {
      pathCopy = base->GetAioPathName();
    }
  }

  // if this isn't a path, then return it showning it as relative
  if(wxIsalpha(pathCopy[0]))
  {
    pathCopy.Prepend("./");
  }

  return pathCopy;
}

// add an object item. objName is the first column, there is no path, the usage and comment come
// from the passed in object.
wxTreeItemId IdeObjectsView::addItem (wxTreeItemId& parentFolder, int icon_type,  wxString& objName, int image_index,
                                      browserblob::BT_CONTENT_TYPE item_type, BaseSymbol * base, ev_type theType, bool bInTestProg)
{
  wxTreeItemId fileId;

  // fish the parent tree_node out of the parentFolder treeitem
  tree_node * parent_node = GetTreeNodeFromId(parentFolder);
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(parent_node && !objName.IsEmpty()  && tryShmLock ) // is the semaphore avaliable?
  {
    wxArrayString columnStrings;
    wxString usage = wxString::Format( "%d", base?base->NumAncestors():0);

    wxString pathCopy; // we have to copy the fullpath name out or it changes
    wxArrayString variables;

    EVO_ExternalRef * eref = base?(EVO_ExternalRef*)base->GetExternalRef():NULL;
    if(eref)
    {
      wxFileName filename = ewGetExtRefFullName(eref);
      if(filename.HasName())
      {
        pathCopy = filename.GetFullPath();
      }
    }

    if(base && (theType == EV_TI_PATTERN || theType == EV_PATTERN_LV))
    {
      pathCopy = GetPatternPath(base, ev_ShowValue);
      variables.Add(GetPatternPath(base, ev_ShowExpr));
    }

    setColumnStrings(columnStrings, objName.c_str(), pathCopy.c_str(), usage.c_str(),  (base?base->GetComment():NULL));

    browserblob * blobber = new browserblob(item_type,columnStrings, variables, -1, base, theType, bInTestProg);
    tree_node *node = m_tree_house->create_node ( icon_type, blobber ); // creates  a folder|file and tags it with data.
    if(node && icon_type == TF_TREE_FOLDER)
    {
      node->set_state(TF_TREE_FOLDER_CLOSED);
    }

    m_tree_house->into_folder_last(node, parent_node); // inserts as last entry in target folder

    BrowserTreeItemData * btiData = new BrowserTreeItemData(node);
    fileId = m_editor->AppendItem( parentFolder, objName, image_index, -1, btiData);

    // 147751 MEM 2013-04-22 Added built in alias map and format set support
    if(item_type == browserblob::BT_ALIAS_MAP_FILE || item_type == browserblob::BT_FORMAT_SET_FILE)
    {
      m_editor->SetItemTextColour(fileId, m_themes_fg);
    }

    if(base && theType == EV_APPL_LIB)
    {
      addAppLibId(fileId);
      updateAppLibItemState(fileId, base);
    }
  }
  return(fileId);
}
IdeObjectsView::~IdeObjectsView()
{
}



bool IdeObjectsView::OnCreate(ewDocument *doc, signed int )
{
  // land this service in the browser farm
  wxAuiNotebook *farm = (wxAuiNotebook *)wxWindow::FindWindowById(IDE_BROWSERFARM);
  if(farm && doc)
  {
    m_frame = farm;

    if(m_editor) delete m_editor; // just checking....

    m_editor = new BrowserTreeListCtrl( farm, IDE_BROWSER_OBJECT,
                                        wxDefaultPosition,
                                        wxDefaultSize,
                                        wxTR_HAS_BUTTONS | wxTR_HIDE_ROOT | wxTR_VIRTUAL | wxTR_MULTIPLE); // wxTR_EDIT_LABELS );
    if(m_editor)
    {
      m_editor->SetView (this);
      m_imagelist = new wxImageList(16, 16, true);

      m_mini_map.Clear();
      m_mini_map.Alloc(MINI_LAST_VALID+2); // allocate space for all possible
      // minis + the 2 file/folder icons
      // go through the list of possible mini's and add them
      // to a mini to index map
      for(int mini = 0; mini <= MINI_LAST_VALID; mini++)
      {
        int index = m_imagelist->Add( wxBitmap(mini2xpm (mini) ) );
        m_mini_map.Insert(index, mini);
      }

      int index = m_imagelist->Add(wxArtProvider::GetBitmap( wxART_NORMAL_FILE,wxART_OTHER, wxSize(16,16)) );   // fallback
      m_mini_map.Insert(index, NORMAL_FILE_ICON);
      index = m_imagelist->Add(wxArtProvider::GetBitmap( wxART_EXECUTABLE_FILE, wxART_OTHER, wxSize(16,16)) );
      m_mini_map.Insert(index, EXEC_FILE_ICON);

      m_editor->SetImageList (m_imagelist); // and assign

      // used only for wxTreeListCtrl ...
      m_editor->AddColumn (_T("Object") );
      m_editor->SetColumnEditable (0, false);
      m_editor->SetColumnAlignment (0, wxALIGN_LEFT);
      m_editor->SetColumnWidth ( 0, 250 ); // autosize with resize event handler?

      // indent is the number of pixels the children are indented relative to
      // the parents position. SetIndent() also redraws the control
      // immediately.
      m_editor->SetIndent (1);

      m_editor->AddColumn (_T("Paths") );
      m_editor->SetColumnEditable (1, false);
      m_editor->SetColumnAlignment (1, wxALIGN_LEFT);
      m_editor->SetColumnWidth ( 1, 200 ); // autosize with resize event handler?

      m_editor->AddColumn (_T("Usage") );
      m_editor->SetColumnEditable (2, false);
      m_editor->SetColumnAlignment (2, wxALIGN_LEFT);
      m_editor->SetColumnWidth ( 2, 60 ); // autosize with resize event handler?

      m_editor->AddColumn (_T("Comments") );
      m_editor->SetColumnEditable (3, false);
      m_editor->SetColumnAlignment (3, wxALIGN_LEFT);
      m_editor->SetColumnWidth (3, 300 ); // autosize with resize event handler?


      m_editor->Connect (  m_editor->GetId(), wxEVT_COMMAND_TREE_ITEM_ACTIVATED,
                           wxTreeEventHandler ( BrowserTreeListCtrl::OnItemActivated), NULL, m_editor );

      SetWindow(m_editor);
      wxString title = "Objects";
      // doc->GetPrintableName(title);
      farm->AddPage( m_editor, title );

      FillTree();
      return(true); // success
    }
  }
  return(false); // didnt work
}



// The default selection is none
void IdeObjectsView::AddEnvisionObject(BaseSymbol* bs, BTSelection selectIt)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( !UnisonCanAccessSharedMemory() || !tryShmLock ) // is the semaphore avaliable?
  {
    IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
    if(frame)frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
    else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
    return;
  }

  wxTreeItemId rootId = m_editor->GetRootItem();
  if(!rootId.IsOk() || bs == NULL)
  {
    return;
  }


  ev_type theType = bs->GetType();
  wxString name = bs->GetName();

  // 143556 MEM Note that there is no change here. We want to ignore UTEST & CTEST types
  if(!ewIsATestGroup(bs) && !IsAllowedOn(BT_ACTION_VIEW, theType) || name.IsEmpty() || theType == EV_UTEST
     || theType == EV_CTEST)
  {
    return; // get out as fast as you can
  }

  // it may be that we are adding a new type
  wxTreeItemId objectItemId = addObjectItem(rootId, bs); // always added to test prog
  if(objectItemId.IsOk())
  {
    // if this is a shared_subflow, then we have to unpack it to gain access to the TestGroups/ConcurrentTestGroups
    if(bs->GetType() == EV_SHARED_SUBFLOW)
    {
      unpack_subflow(rootId, bs, true); // if we're called from here, we ARE in the test prog
    }

    m_editor->SortChildren(rootId);  // this sorts the object files in case we added a new type
    wxTreeItemId objectTypeFolderId = m_editor->GetItemParent(objectItemId);
    m_editor->SortChildren(objectTypeFolderId); // this sorts the object Type folder' children

    // if the user has moved this object, then it will have the ITEM selected unless this was
    // a group move in which case, it will have the PARENT selected.
    FakeMouseClick(objectItemId,selectIt);

    // 140515 MEM 2012-02-17 otherwise, select it will be NONE and this is being
    // created by THIS tool in THIS browser AND we were configure to responde,
    // then invoke the editor if configured to do so
    IdeApplication * ideApp = dynamic_cast<IdeApplication*>(wxTheApp);
    if(ideApp && ideApp->GetCreatedBaseSymbol() == bs)
    {
      ideApp->SetCreatedBaseSymbol(NULL);
      m_editor->EnsureVisible(objectItemId);
      m_editor->SelectItem(objectItemId);

      if(isAutoLaunch(hasInternalEditor(bs)))
      {
        ExamineObject(bs, NULL);
      }
    }

    m_editor->Refresh();
  }
}

// whatever we call in this function, the bs pointer is no longer valid. We
// use this function when we receive a message from the test program that an
// object was deleted. Note that the object has already been deleted. We use
// this function to help identify distinquishing points that we've cached
void IdeObjectsView::RemoveEnvisionObject(BaseSymbol* bs, unsigned int action, bool forceDelete)
{
  SetForceDelete(forceDelete);

  wxBusyCursor wait_for_me;
  if(bs)
  {
    // this is a  bit of an optimization. The first time through, we set the
    // deletedType when we actually
    ev_type deletedType = EV_NOTHING;

    // we'll look in the object files for things pointing to this object
    wxTreeItemId rootId = m_editor->GetRootItem();

    if(rootId.IsOk())
    {
      if(removeChild(rootId, bs, deletedType, action))
      {
        m_tree_house->recalculate_folder_cache();
        m_tree_house->rebuild_visible();
      }
    }
  }
  SetForceDelete(false);
}

void IdeObjectsView::FillTree()
{

  // 144566 MEM 2012-09-18 for tracking the FillTree thing.
  if(GetDocumentManager()->GetEwdvDebug() & EWDV_DEBUG_08)
  {
    wxLogMessage(wxT("IdeObjectsView::FillTree Begin FillTree"));
  }

  if( m_editor == NULL ) return; // dont bother
  if( !UnisonCanAccessSharedMemory() )
  {
    IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
    if(frame)frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
    else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
    return;
  }

  // 141340 MEM 2012-03-13 Added this to gather up what is currently selected. We'll base
  // the EnsureVisible on the same point location. This means we can properly show scrollbar
  // after a deletion..
  wxTreeItemId selectedItem = m_editor->GetSelection();
  wxRect rect;
  if(selectedItem.IsOk())
  {
    m_editor->GetBoundingRect (selectedItem, rect);
  }


  // when we are re-FillTree, then we move the m_tree_house aside and set m_tree_house to NULL.
  // Collapse and delete everything (except the root)
  BrowserTreeHouse * existing_tree_house = m_tree_house->get_root_node()?m_tree_house : NULL;
  if(!existing_tree_house)  //SPR162500
  {
    delete m_tree_house;
    m_tree_house = NULL;
  }
  m_tree_house = new BrowserTreeHouse;

  // make sure we don't listen to OnFolderState messages during this portion of the Fill.
  m_editor->SetIgnoreFolderState(true);

  // create a tree_node + create a browsertreeitemdata + create a treeitemid
  tree_node *root_node = m_tree_house->create_root ( "Test Program" ); // creates the top level folder.

  // Get the wxTree control root. If we don't have one, then we'll create it.
  wxTreeItemId rootx = m_editor->GetRootItem();
  if(!rootx.IsOk())
  {
    // here we create a wxTree control root, stick the referencee to the tree_house root in it
    // Note that the tree_node belongs to the tree_house and not the wxTree control
    BrowserTreeItemData * myData = new BrowserTreeItemData();
    myData->SetNode(root_node);
    rootx = m_editor->AddRoot ("Test Program", -1, -1, myData ); // this will be hidden.
  }
  else
  {
    // So we have a root. Then, clean up tree. CollapseAndReset deletes all of tthe wxTree control's
    // elements EXCEPT the root.
    m_editor->CollapseAndReset(m_editor->GetRootItem());
    BrowserTreeItemData * myData = (BrowserTreeItemData*) m_editor->GetTreeListItemDataFromId(rootx);
    if(myData)
    {
      // Note that the tree_node belongs to the tree_house and not the wxTree control
      myData->SetNode(root_node);// the current node will be destroyed when the BrowserTreeHouse is deleted.
    }
  }

  m_app_lib_ids.Empty();

  int numobj = 0;
  int loop = EV_NOTHING;  // do all the object types
  for( loop = EV_BEGIN_VALUES; loop <EV_END_VALUES; loop++)
  {
    // special case the external ref type for this view
    if(IsAllowedOn(BT_ACTION_VIEW, (ev_type)loop) && (ev_type)loop != EV_EXTERNAL_REF)
    {
      // collect ext ref info...
      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
      if(!ewSystemEvtype((ev_type)loop)  && tryShmLock ) // is the semaphore avaliable?
      {
        // 143556 2012-07-25 MEM removed big special handling of TestGroups/ConcurrentTestGroups
        // when there wasn't a ev_type of those two.
        bool getAnonymous = true;

        // We do not want to get anonymous Device Setup's in the "Objects" browser tab
        if ((ev_type)loop == EV_DEVICE_SETUP)
            getAnonymous = false;

        numobj = TR_GetNumOfNames( (ev_type)loop, NULL, NULL, getAnonymous );
        if( numobj > 0 )
        {
          BaseSymbol** base_list = new BaseSymbol*[ numobj ];
          memset( base_list, 0, sizeof( BaseSymbol* ) * numobj );


          numobj = EV_GetObjectPtrList( base_list, numobj, (ev_type)loop, NULL, getAnonymous );
          if( numobj > 0 )
          {
            // 147751 MEM 2013-04-22 Updated to read in the themes
            wxTreeItemId objectFolder = addObjectChildren(rootx, base_list, numobj, (ev_type)loop, true, true);
            m_editor->SortChildren(objectFolder);
            m_editor->Collapse(objectFolder);
          }
          delete [] base_list;
      }
    }
  }
  }

  m_editor->SortChildren(rootx);

  // copy the folder state from the source tree house to the target tree control
  m_editor->Expand(rootx);
  resolve(existing_tree_house, m_tree_house);

  // now update the wxTree control's understanding of who is open/closed
  m_editor->ReadFolderStates(rootx);

  // NOW listen to OnFolderState
  m_editor->SetIgnoreFolderState(false);

  // 141340 MEM 2012-03-13 added this section to update the browser sizing so if we're
  // supposed to get scroll bars, we actually do
  int flags = 0, column = 0;
  wxPoint point;
  point = rect.GetPosition();
  wxTreeItemId hitItem = m_editor->HitTest(point,flags,column);
  if(hitItem.IsOk())
  {
    m_editor->EnsureVisible(hitItem);
  }
  else m_editor->EnsureVisible(rootx);
  // end browser sizing update
  // get rid of the old tree house
  if(existing_tree_house)
  {
    delete existing_tree_house;
    existing_tree_house = NULL;  //SPR162500
  }

  // 144566 MEM 2012-09-18 end of the FillTree thing.
  if(GetDocumentManager()->GetEwdvDebug() & EWDV_DEBUG_08)
  {
    wxLogMessage(wxT("IdeObjectsView::FillTree End FillTree"));
  }

}


void IdeObjectsView::OnUpdate(ewView *, wxObject *hint)
{
  std::intptr_t int_ti_fy = reinterpret_cast<std::intptr_t>(hint);
  if( int_ti_fy == exVIEW_REASON_CONFIG_ANY) // config changes mean update our cache and recolor background as necessary
  {
    // update the settings
    updateSettings();
  }
  else if(int_ti_fy == exVIEW_REASON_DISPLAY_MODE) // The pattern files will need to be redrawn. they are based upon
                                                   // OnGetItemText so will fish out value or expression string
  {
    m_editor->Refresh();
  }
  else if(int_ti_fy == exVIEW_REASON_GLOBAL_REFRESH)
  {
    FillTree();
  }
  else if(int_ti_fy == exVIEW_REASON_COMPILE_STATUS)
  {
    UpdateAppLibStates();
  }
}


bool IdeObjectsView::OnClose(bool deleteWindow  )
{
 // if(!GetDocument()->Close())
 //   return(false);

  Activate(false);

  if(deleteWindow)
  {
    // tell the aui to remove the page this view occupies
    wxAuiNotebook* ctrl = (wxAuiNotebook*)m_editor->GetParent();
    /** @bug in the future, this control parent may not
  be an auinotebook, just a regular pane, will this
  then be crash code ? */
    if( ctrl && GetWindow() != NULL)
    {
      int page = ctrl->GetPageIndex(m_editor );
      if( page >= 0 )
      {
        ctrl->DeletePage(page);
        SetWindow(NULL);
        return(true);
      }
    }
    // delete m_frame; // should this be auinotebook->DeletePage(n) ??
    // return true;
  }
  return(true);
}
// 144500 vsargsya 2012-03-29
bool IdeObjectsView::IsInBrowser(BaseSymbol* bs)
{
  wxString type = ewGetDisplayTypeName(ewGetType(bs));
  wxTreeItemId rootId = m_editor->GetRootItem();
  wxTreeItemId objectTypeFolder = findChild(rootId, type);

  if(objectTypeFolder.IsOk())
  {
    wxTreeItemId objectId = findObject(objectTypeFolder, bs, false);
    browserblob * blob = m_editor->GetBrowserBlob(objectId);

    if(objectId.IsOk() && blob && blob->get_base() == bs)
      return true;
  }
  return false;
}

///////////////////////////
//
//  B  IDE_BROWSER_FILES
//
///////////////////////////

IdeFilesView::IdeFilesView()
: BrowserView(), m_ext_ref_fg(*wxBLUE)
{
  m_mini_map.Clear();

  SetViewName(wxT("Files"));
}


IdeFilesView::~IdeFilesView()
{
}

// returns true if we need to update the fg color
bool IdeFilesView::updateSettings()
{
  bool needsUpdate = false;

  IdeFrame * frame = (IdeFrame*)UnisonGetFrame();
  if(frame && frame->GetSettings())
  {
    wxColour newColour = frame->GetSettings()->GetColorString("/Browser/File Browser/ExternalReferenceColor[COLOR]");
    needsUpdate = (newColour != m_ext_ref_fg);
    m_ext_ref_fg = newColour;
    m_auto_ext_launch = frame->GetSettings()->GetBool("/Browser/AutoExternalEditor");
    m_auto_int_launch = frame->GetSettings()->GetBool("/Browser/AutoInternalEditor");
  }
  return(needsUpdate);
}

bool IdeFilesView::OnCreate(ewDocument *doc, signed int )
{
  // land this service in the browser farm
  wxAuiNotebook *farm = (wxAuiNotebook *)wxWindow::FindWindowById(IDE_BROWSERFARM);
  if(farm && doc)
  {
    m_frame = farm;

    updateSettings();
    if(m_editor) delete m_editor; // just checking....

    m_editor = new BrowserTreeListCtrl( farm, IDE_BROWSER_FILES,
                                        wxDefaultPosition,
                                        wxDefaultSize,
                                        wxTR_HAS_BUTTONS | wxTR_HIDE_ROOT | wxTR_VIRTUAL | wxTR_MULTIPLE); // wxTR_EDIT_LABELS );
    if(m_editor)
    {
      m_editor->SetView (this);
      m_imagelist = new wxImageList(16, 16, true);
      m_mini_map.Clear();
      m_mini_map.Alloc(MINI_LAST_VALID+2); // allocate space for all possible
      // minis + the 2 file/folder icons
      // go through the list of possible mini's and add them
      // to a mini to index map
      for(int mini = 0; mini <= MINI_LAST_VALID; mini++)
      {
        int index = m_imagelist->Add( wxBitmap(mini2xpm (mini) ) );
        m_mini_map.Insert(index, mini);
      }

      int index = m_imagelist->Add(wxArtProvider::GetBitmap( wxART_NORMAL_FILE,wxART_OTHER, wxSize(16,16)) );   // fallback
      m_mini_map.Insert(index, NORMAL_FILE_ICON);
      index = m_imagelist->Add(wxArtProvider::GetBitmap( wxART_EXECUTABLE_FILE, wxART_OTHER, wxSize(16,16)) );
      m_mini_map.Insert(index, EXEC_FILE_ICON);

      m_editor->SetImageList (m_imagelist); // and assign

      // used only for wxTreeListCtrl ...
      m_editor->AddColumn (_T("Files") );
      m_editor->SetColumnEditable (0, false);
      m_editor->SetColumnAlignment (0, wxALIGN_LEFT);
      m_editor->SetColumnWidth ( 0, 250 ); // autosize with resize event handler?

      // indent is the number of pixels the children are indented relative to
      // the parents position. SetIndent() also redraws the control
      // immediately.
      m_editor->SetIndent (1);

      m_editor->AddColumn (_T("Paths") );
      m_editor->SetColumnEditable (1, false);
      m_editor->SetColumnAlignment (1, wxALIGN_LEFT);
      m_editor->SetColumnWidth ( 1, 200 ); // autosize with resize event handler?

      m_editor->AddColumn (_T("Usage") );
      m_editor->SetColumnEditable (2, false);
      m_editor->SetColumnAlignment (2, wxALIGN_LEFT);
      m_editor->SetColumnWidth ( 2, 60 ); // autosize with resize event handler?

      m_editor->AddColumn (_T("Comments") );
      m_editor->SetColumnEditable (3, false);
      m_editor->SetColumnAlignment (3, wxALIGN_LEFT);
      m_editor->SetColumnWidth (3, 300 ); // autosize with resize event handler?

      // used only for wxTreeListCtrl ...

      m_editor->Connect (  m_editor->GetId(), wxEVT_COMMAND_TREE_ITEM_ACTIVATED,
                           wxTreeEventHandler ( BrowserTreeListCtrl::OnItemActivated), NULL, m_editor );

      SetWindow(m_editor);
      wxString title = "Files";
      // doc->GetPrintableName(title);
      farm->AddPage( m_editor, title );

      _staticStrings.Add( wxT("Object Files")); // BT_OBJECT_FILES_FOLDER_STRING
      _staticStrings.Add( wxT("Application Libraries")); // BT_APP_LIB_FOLDER_STRING
      _staticStrings.Add( wxT("Immediate Mode Files")); // BT_IMM_MODE_FOLDER_STRING
      _staticStrings.Add( wxT("Pattern Files")); // BT_PATTERN_FILES_FOLDER_STRING
      _staticStrings.Add( wxT("Global Paths")); // BT_GLOBAL_PATHS_STRING
      _staticStrings.Add( wxT("Global Libraries")); // BT_UNSO_STRING
      _staticStrings.Add( wxT("Global Themes")); // BT_THEMES_STRING



      FillTree( ); // add content
      return(true); // success
    }
  }
  return(false); // didnt work
}

// This item is part of the basic structure. It is either the Test program name, Object Files folder, Application Library Folder
// or Pattern Files folder
wxTreeItemId IdeFilesView::addStaticItem (wxTreeItemId& parentFolder, int icon_type,  wxArrayString& columnStrings, int image_index,
                                          browserblob::BT_CONTENT_TYPE item_type, BaseSharedObject * base)
{
  wxTreeItemId fileId;

  // fish the parent tree_node out of the parentFolder treeitem
  tree_node * parent_node = GetTreeNodeFromId(parentFolder);
  if(parent_node && columnStrings.GetCount() > 0 && !columnStrings[0].IsEmpty())
  {
    browserblob * blobber = new browserblob(item_type, columnStrings, -1, base, EV_TEST_PROG, true);
    tree_node *node = m_tree_house->create_node ( icon_type, blobber ); // creates  a folder|file and tags it with data.
    if(node && icon_type == TF_TREE_FOLDER)
    {
      node->set_state(TF_TREE_FOLDER_CLOSED);
    }

    m_tree_house->into_folder_last(node, parent_node); // inserts as last entry in target folder

    BrowserTreeItemData * btiData = new BrowserTreeItemData(node);
    fileId = m_editor->AppendItem( parentFolder, columnStrings[0], image_index, -1, btiData);
  }
  return(fileId);
}

// add an item. This is a wrapper for the next api
wxTreeItemId IdeFilesView::addItem(wxTreeItemId& parentFolder, int icon_type, const wxArrayString& columnStrings,
                                   int image_index, browserblob::BT_CONTENT_TYPE item_type, BaseSymbol*base, ev_type theType, bool bInTestProg)
{
  wxArrayString variables;
  variables.Empty();
  return(addItem(parentFolder, icon_type, columnStrings, variables, image_index, item_type, base, theType, bInTestProg));
}

// add an item that contains item specific variable data -- for example, the source and include files
// contain the full absolute path so we can double click and get it.
wxTreeItemId IdeFilesView::addItem(wxTreeItemId& parentFolder, int icon_type, const wxArrayString& columnStrings, const wxArrayString& variable,
                                   int image_index, browserblob::BT_CONTENT_TYPE item_type, BaseSymbol*base, ev_type theType, bool bInTestProg)
{
  wxTreeItemId fileId;

  // fish the parent tree_node out of the parentFolder treeitem
  tree_node * parent_node = GetTreeNodeFromId(parentFolder);
  if(parent_node && !columnStrings[0].IsEmpty())
  {
    browserblob * blobber = new browserblob(item_type, columnStrings, variable, -1, base, theType, bInTestProg);
    tree_node *node = m_tree_house->create_node ( icon_type, blobber ); // creates  a folder|file and tags it with data.
    if(node && icon_type == TF_TREE_FOLDER)
    {
      node->set_state(TF_TREE_FOLDER_CLOSED);
    }

    m_tree_house->into_folder_last(node, parent_node); // inserts as last entry in target folder

    BrowserTreeItemData * btiData = new BrowserTreeItemData(node);
    fileId = m_editor->AppendItem( parentFolder, columnStrings[0], image_index, -1, btiData);

    if(item_type == browserblob::BT_EXTERNAL_FILES)
    {
      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
      if(base && tryShmLock ) // is the semaphore avaliable?
      {
        EVO_ExternalRef * eref = (EVO_ExternalRef*)base;
        blobber->SetExtRefType(eref->get_external_type_val());
      }
      m_editor->SetItemTextColour (fileId, m_ext_ref_fg);
    }
  }
// 147751 MEM 2013-04-22 Added built in alias map and format set support
  if(item_type == browserblob::BT_ALIAS_MAP_FILE || item_type == browserblob::BT_FORMAT_SET_FILE)
  {
    m_editor->SetItemTextColour(fileId, m_themes_fg);
  }

  return(fileId);
}


// add an object item. objName is the first column, there is no path, the usage and comment come
// from the passed in object.
wxTreeItemId IdeFilesView::addItem (wxTreeItemId& parentFolder, int icon_type,  wxString& objName, int image_index,
                                    browserblob::BT_CONTENT_TYPE item_type, BaseSymbol * base, ev_type theType, bool bInTestProg)
{
  wxTreeItemId fileId;

  // fish the parent tree_node out of the parentFolder treeitem
  tree_node * parent_node = GetTreeNodeFromId(parentFolder);
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(parent_node && !objName.IsEmpty() && tryShmLock ) // is the semaphore avaliable?
  {
    wxArrayString columnStrings;
    wxString usage = wxString::Format( "%d", base?base->NumAncestors():0);

    setColumnStrings(columnStrings, objName.c_str(), NULL, usage.c_str(),  (base?base->GetComment():NULL));
    browserblob * blobber = new browserblob(item_type,columnStrings, -1, base, theType, bInTestProg);
    tree_node *node = m_tree_house->create_node ( icon_type, blobber ); // creates  a folder|file and tags it with data.
    if(node && icon_type == TF_TREE_FOLDER)
    {
      node->set_state(TF_TREE_FOLDER_CLOSED);
    }

    m_tree_house->into_folder_last(node, parent_node); // inserts as last entry in target folder

    BrowserTreeItemData * btiData = new BrowserTreeItemData(node);
    fileId = m_editor->AppendItem( parentFolder, objName, image_index, -1, btiData);

    if(item_type == browserblob::BT_EXTERNAL_FILES)
    {
      m_editor->SetItemTextColour (fileId, m_ext_ref_fg);
    }
 // 147751 MEM 2013-04-22 Added built in alias map and format set support
    if(item_type == browserblob::BT_ALIAS_MAP_FILE || item_type == browserblob::BT_FORMAT_SET_FILE)
    {
      m_editor->SetItemTextColour(fileId, m_themes_fg);
    }
  }
  return(fileId);
}

void IdeFilesView::getTestProgramStrings(wxArrayString& columnStrings)
{
  wxFileName filename;
  filename.Assign(getTestProgPathname());
  setColumnsFilename(columnStrings, filename);

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(columnStrings.GetCount() < 1 || columnStrings[0].IsEmpty() && tryShmLock ) // is the semaphore avaliable?
  {
    columnStrings.Empty(); // in case it is full of empties

    // assume this is a brand new program
    wxString tmp =  GetAIODefaultPath();
    if(!wxEndsWithPathSeparator(tmp.c_str()))
    {
      tmp += wxT("/");
    }
    tmp += GetAIODefaultFile();
    filename.Assign(tmp.c_str());
    setColumnsFilename(columnStrings, filename);
  }
}

 // 147751 MEM 2013-04-22 get the main folder string for the globally loaded items
void IdeFilesView::getGlobalStrings(wxArrayString& columnStrings)
{
  columnStrings.Empty();

  columnStrings.Add(wxT("Globally Loaded"));
}

 // 147751 MEM 2013-04-22 build the main sections in the globally loaded folder
void IdeFilesView::initGlobalBranch()
{
  wxTreeItemId rootId = m_editor->GetRootItem();
  //wxString fileName = getTestProgPathname();

  wxArrayString columnStrings;
  getGlobalStrings(columnStrings);

  m_globalExtrasId = addStaticItem(rootId, TF_TREE_FOLDER, columnStrings, -1, browserblob::BT_GLOBALS_FOLDER);
  if(m_globalExtrasId.IsOk())
  {
    // better to rebuild the one than the whole thing
    tree_node * top_node = GetTreeNodeFromId(m_globalExtrasId);
    if(top_node)
    {
      top_node->set_state(TF_TREE_FOLDER_OPENED);
      m_tree_house->rebuild_visible();
    }

    columnStrings.Empty();
    setColumnStrings(columnStrings, getStaticFolderString(BT_GLOBAL_PATHS_STRING).c_str());
    /*wxTreeItemId globalPathsId =*/ addStaticItem(m_globalExtrasId, TF_TREE_FILE, columnStrings, MINI_GLOBAL_PATH, browserblob::BT_GLOBAL_PATHS);

    columnStrings.Empty();
    setColumnStrings(columnStrings, getStaticFolderString(BT_UNSO_STRING).c_str());
    /*wxTreeItemId unsoFilesId =*/ addStaticItem(m_globalExtrasId, TF_TREE_FOLDER, columnStrings, -1, browserblob::BT_UNSO_FOLDER);

    columnStrings.Empty();
    setColumnStrings(columnStrings, getStaticFolderString(BT_THEMES_STRING).c_str());
    /*wxTreeItemId themesId =*/ addStaticItem(m_globalExtrasId, TF_TREE_FOLDER, columnStrings, -1, browserblob::BT_THEMES_FOLDER);
  }
}


// helper to add the test program name to the widget and tree house
void IdeFilesView::initTestProgramBranch()
{
  wxTreeItemId rootId = m_editor->GetRootItem();
  //wxString fileName = getTestProgPathname();

  wxArrayString columnStrings;
  getTestProgramStrings(columnStrings);

  m_testProgramId = addStaticItem(rootId, TF_TREE_FOLDER, columnStrings, -1, browserblob::BT_PROGRAM_FILE);
  if(m_testProgramId.IsOk())
  {
    // better to rebuild the one than the whole thing
    tree_node * top_node = GetTreeNodeFromId(m_testProgramId);
    if(top_node)
    {
      top_node->set_state(TF_TREE_FOLDER_OPENED);
      m_tree_house->rebuild_visible();
    }

    columnStrings.Empty();
    setColumnStrings(columnStrings, getStaticFolderString(BT_OBJECT_FILES_FOLDER_STRING).c_str());
    /*wxTreeItemId objectFilesId =*/ addStaticItem(m_testProgramId, TF_TREE_FOLDER, columnStrings, -1, browserblob::BT_OBJECT_FILES_FOLDER);

    columnStrings.Empty();
    setColumnStrings(columnStrings, getStaticFolderString(BT_APP_LIB_FOLDER_STRING).c_str());
    /*wxTreeItemId appLibFilesId =*/ addStaticItem(m_testProgramId, TF_TREE_FOLDER, columnStrings, -1, browserblob::BT_APP_LIB_FOLDER);

    columnStrings.Empty();
    setColumnStrings(columnStrings, getStaticFolderString(BT_IMM_MODE_FOLDER_STRING).c_str());
    /*wxTreeItemId immModeFilesId =*/ addStaticItem(m_testProgramId, TF_TREE_FOLDER, columnStrings, -1, browserblob::BT_IMM_MODE_FOLDER);

    columnStrings.Empty();
    setColumnStrings(columnStrings, getStaticFolderString(BT_PATTERN_FILES_FOLDER_STRING).c_str());
    /*wxTreeItemId patternFilesId =*/ addStaticItem(m_testProgramId, TF_TREE_FOLDER, columnStrings, -1, browserblob::BT_PATTERN_FOLDER);
  }
}

void IdeFilesView::setColumnsFilename(wxArrayString& columnStrings, wxFileName& filename, const char* usage, const char* comment)
{
  setColumnStrings(columnStrings, filename.GetFullName().c_str(), filename.GetFullPath().c_str(), usage, comment);
}

void IdeFilesView::unpack_eref(wxTreeItemId& objectFilesId, EVO_ExternalRef* eref, bool bTestProg)
{
  wxString msg;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(eref == NULL || !tryShmLock ) // is the semaphore avaliable?
    {return;}

  int num = eref->total_files (); // do all evsos or whatever.
 // fprintf(stderr, "unpack_eref: %d files, fullname = %s",  num, eref->GetFullName());
//  fflush(stderr);

  wxFileName filename = ewGetExtRefFullName(eref);
 // fprintf(stderr, ", fullpath = %s\n", filename.GetFullPath().c_str());
 // fflush(stderr);

  wxArrayString columnStrings;
  setColumnsFilename(columnStrings, filename);

 // fprintf(stderr, "unpack_eref num_files(%d) filename %s\n",
 //         num, filename.GetFullName().IsEmpty()?"empty string" : filename.GetFullName().c_str());

  wxTreeItemId erefId = addItem(objectFilesId, TF_TREE_FOLDER, columnStrings, -1, browserblob::BT_EXTERNAL_FILES, eref, EV_EXTERNAL_REF, bTestProg);
  if(erefId.IsOk())
  {
    for(int jj=0; jj<num; jj++)
    {
      BaseSymbol * objx = eref->get_object_list(jj); // get the head of the list
      while( objx )                   // and walk it.
      {
        BaseSymbol * eobj = objx->GetExternalRef();  // is it a member of an external ref ?

        if(objx->GetType() == EV_EXTERNAL_REF)
        {
          EVO_ExternalRef * ref = (EVO_ExternalRef*)objx;
          unpack_eref(erefId, ref, false); // if we're called from here, we're NOT in the test prog, we're in an external ref
        }
        else
        {
          addObjectItem(erefId, objx, false);
        }

        if(objx->GetType() == EV_SHARED_SUBFLOW)
        {
          unpack_subflow(erefId, objx, false); // if we're called from here, we're NOT in the test prog, we're in an external ref
        }
        objx = objx->GetNextEvaObject();
      }
    }
    m_editor->SortChildren(erefId);
    // should just include the external files and the object types
    wxTreeItemIdValue cookie = NULL;
    wxTreeItemId ofid = m_editor->GetFirstChild(erefId,cookie);
    while(ofid.IsOk())
    {
      m_editor->SortChildren(ofid);
      ofid = m_editor->GetNextChild(erefId,cookie);
    }
  }
}
void BrowserView::unpack_subflow(wxTreeItemId& objectFilesId, BaseSymbol* bs, bool bTestProg)
{
  wxString msg;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(bs == NULL || !tryShmLock ) // is the semaphore avaliable?
    {return;}

  wxString type = ewObjectTypeName(bs->GetType());
  wxString name = bs->GetName();

  if(bs->GetType() == EV_SHARED_SUBFLOW)
  {
    EVO_SharedSubFlow * ssubFlow = (EVO_SharedSubFlow *)bs;

    EVO_SubFlow * sf = ssubFlow->GetSubFlow(0);
    if(sf)
    {
      int num_nodes = sf->GetNumberOfNodes();
      for(int ii = 0; ii < num_nodes; ii++)
      {
        EVO_SharedFlowNode *sharedFlowNode = NULL;
        EVO_FlowNode * fnode = sf->GetFlowNode(ii);
        if(fnode)
        {
          sharedFlowNode = fnode->GetSharedFlowNode();
        }
        if(ewIsATestGroup(sharedFlowNode))
        {
          addObjectItem(objectFilesId, sharedFlowNode, bTestProg);
        }
      }
    }
  }
}


// copy the folder state from the source tree house to the target tree house
// in this case, folders are considered a match if the names of the parent's match
// and the folder's names match
void BrowserView::resolve(tree_house *source, tree_house * target)
{
  if(source != NULL && target != NULL)
  {
    int num_source_folders = source->num_folders();
    int num_target_folders = target->num_folders();
    for(int ii = 0; ii < num_source_folders; ii++)
    {
      wxString src_folder_name;
      wxString src_parent_name;

      tree_node * src_node = source->get_folder_node(ii);
      if(src_node && src_node->get_data())
      {
        browserblob * src_blob = (browserblob*)src_node->get_data();
        src_folder_name = src_blob->GetColumnString(0);

        tree_node * parent_node = src_node->get_parent();
        if(parent_node && parent_node->get_data())
        {
          browserblob * parent_blob = (browserblob*)parent_node->get_data();
          src_parent_name = parent_blob->GetColumnString(0);
        }
      }

      if (!src_folder_name.IsEmpty())
      {
         for(int jj = 0; jj < num_target_folders; jj++)
         {
           tree_node * target_node = target->get_folder_node(jj);
           if(target_node && target_node->get_data())
           {
             browserblob * target_blob = (browserblob*)target_node->get_data();
             wxString target_folder_name = target_blob->GetColumnString(0);

             if(src_folder_name.Cmp(target_folder_name) == 0)
             {
               wxString target_parent_name;

               tree_node * parent_node = target_node->get_parent();
               if(parent_node && parent_node->get_data())
               {
                 browserblob * parent_blob = (browserblob*)parent_node->get_data();
                 target_parent_name = parent_blob->GetColumnString(0);
               }

               // either both parents are empty or they match names
               // MEM 2009-10-26 b/c Object view doesn't have parents with names??
               // so was collapsing
               if( ((src_parent_name.IsEmpty() && target_parent_name.IsEmpty())
                   || (src_parent_name.Cmp(target_parent_name) == 0))
                  && src_folder_name.Cmp(target_folder_name) == 0)
               {
                 target_node->set_state(src_node->get_state());
                 break;
               }
             }
           }
         }
      }
    }
  }
}


// helper to search in this node's children by the given objectPtr
bool BrowserView::removeChild(wxTreeItemId& item, void *objectPtr, ev_type& theType, unsigned int action)
{
  wxTreeItemIdValue cookie = NULL;
  if(item.IsOk() )
  {
    if(!m_editor->HasChildren(item))
    {
      browserblob *blob = m_editor->GetBrowserBlob(item);
      if(blob != NULL && blob->get_base() == objectPtr)
      {
        theType = blob->GetType();
        if(!IsAllowedOn(action, theType) && !IsForceDelete())
        {
          return(false); // we would have done it if allowed
        }
        tree_node * node = GetTreeNodeFromId(item);
        m_editor->DeleteTreeNode(node);
        m_editor->Delete(item);
        removeAppLibId(item);
        return(true);
      }
    }
    else
    {
      wxTreeItemId childId = m_editor->GetFirstChild(item, cookie);
      while(childId.IsOk())
      {
        browserblob *blob = m_editor->GetBrowserBlob(childId);
        if(blob != NULL)
        {
          if(m_editor->HasChildren(childId))
          {
            // this is either
            // an object type folder - in which case we just null the object pointer
            if(blob->GetBlobType() == browserblob::BT_OBJECT_TYPE_FOLDER)
            {
              // now go through the children
              if(removeChild(childId, objectPtr, theType, action))
              {
                // if we don't have anything left in it, then delete it.
                // If this is a move, then let the move handler deal with this or we'll crash
                if(!m_editor->HasChildren(childId) )//&& BT_ACTION_HAS_DELETE(action) )
                {
                  tree_node * node = GetTreeNodeFromId(childId);
                  m_editor->DeleteTreeNode(node);
                  m_editor->Delete(childId);
                  removeAppLibId(childId);
                }
                return(true);
              }
            }

            else if(blob->GetBlobType() == browserblob::BT_EXTERNAL_FILES)
            {
              // are we actually removing this external ref???
              if(blob->get_base() == objectPtr)
              {
                // SPR 156146
                // if statement is necessary for deleting external file content
                // otherwise crash will occurr
                if(removeChild(childId, objectPtr, theType, action))
                {
                  tree_node * node = GetTreeNodeFromId(childId);
                  m_editor->DeleteTreeNode(node);
                  m_editor->Delete(childId);
                  return(true);
                }
              }
              // now go through the children
              else if(removeChild(childId, objectPtr, theType, action))
              {
                // if we've deleted a pattern object, then make sure we get rid of the corresponding
                // external reference
                if(blob->IsExtRef(EVO_ExternalRef::PATTERN) && !m_editor->HasChildren(childId))
                {
                  tree_node * node = GetTreeNodeFromId(childId);
                  m_editor->DeleteTreeNode(node);
                  m_editor->Delete(childId);
                  removeAppLibId(childId);
                }
                return(true);
              }
            }
            // or
            // an application library object folder,
            else if(blob->GetBlobType() == browserblob::BT_APP_LIB
                    && blob->get_base() == objectPtr)
            {
              tree_node * node = GetTreeNodeFromId(childId);
              // SPR 156246
              // remove Source and Include before Application Library
              tree_node* srcNode = node->get_child();
              if (srcNode)
              {
                tree_node* incNode = srcNode->get_next();
                m_editor->DeleteTreeNode(srcNode);
                if (incNode)
                {
                  m_editor->DeleteTreeNode(incNode);
                }
              }

              m_editor->DeleteTreeNode(node);
              m_editor->Delete(childId);
              removeAppLibId(childId);
              return(true);
            }
            // or
            // a pattern map folder
            else if(blob->GetBlobType() == browserblob::BT_PATTERN_MAP
                    && blob->get_base() == objectPtr)
            {
              tree_node * node = GetTreeNodeFromId(childId);
              m_editor->DeleteTreeNode(node);
              m_editor->Delete(childId);
              return(true);
            }
          }
          else if(blob->get_base() == objectPtr)
          {
            theType = blob->GetType();
            if(!IsAllowedOn(action, theType) && !IsForceDelete())
            {
              return(false); // we would have done it if allowed
            }
            tree_node * node = GetTreeNodeFromId(childId);
            m_editor->DeleteTreeNode(node);

            m_editor->Delete(childId);
            removeAppLibId(childId);
            return(true);
          }
        }

        // no child has matched yet, check the rest....
        childId = m_editor->GetNextChild(item, cookie);
      }
    }
  }
  return(false);
}

wxTreeItemId BrowserView::findObject(wxTreeItemId& item, BaseSymbol* bs, bool recursive)
{
  wxTreeItemId foundChild;
  if(item.IsOk() && m_editor->HasChildren(item))
  {
    wxTreeItemIdValue cookie = NULL;
    wxTreeItemId child = m_editor->GetFirstChild(item, cookie);
    while(child.IsOk())
    {
      browserblob * blob = m_editor->GetBrowserBlob(child);
      if(blob->get_base() == bs)
      {
        return(child);
      }

      if(recursive && m_editor->HasChildren(child))
      {
        foundChild = findObject(child, bs);
        if(foundChild.IsOk())
        {
          return(foundChild);
        }
      }

      child = m_editor->GetNextChild(item, cookie);
    }
  }
  return(foundChild);

}

bool BrowserView::hasInternalEditor(BaseSymbol* bs)
{
  if(bs == NULL){
    return(false);
  }

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( !UnisonCanAccessSharedMemory()  || !tryShmLock ) // is the semaphore avaliable?
  {
    IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
    if(frame)frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
    else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
    return(false);
  }

  // only read the object if sem is available.
  switch( bs->GetType() )
  {
    case EV_TESTGROUP : // 143919 MEM 2012-08-08 TestGroup goes to the ide
    case EV_CTESTGROUP : // 143919 MEM 2012-08-08 ConcurrentTestGroup goes to the ide
    case EV_FUNCTION_CALL : // function call goes to ide
    case EV_APPL_LIB : // application library goes to ide
      return(true);
  }
  return(false);
}


// helper to search in this node's children by the given name
wxTreeItemId BrowserView::findChild(wxTreeItemId& item, wxString& string)
{
  wxTreeItemIdValue cookie = NULL;
  wxTreeItemId foundChild;
  if(item.IsOk() && m_editor->HasChildren(item))
  {
    wxTreeItemId firstChild = m_editor->GetFirstChild(item, cookie);
    if(firstChild.IsOk())
    {
      // for some strange reason, FindItem skips the first one?? or, we don't to look at just this level -- ugh!
      // manually check the first child
      wxString itemText = m_editor->GetItemText(firstChild);
      if(itemText.Cmp (string) == 0) return(firstChild);

      // the first child doesn't match, check the rest....
      foundChild = m_editor->FindItem(firstChild, string, wxTL_MODE_NAV_LEVEL);
    }
  }
  return(foundChild);
}

// 147751 MEM 2013-04-22 Added theme support
wxTreeItemId BrowserView::addObjectItem(wxTreeItemId& parentId, BaseSymbol*obj, bool bInTestProg, bool bIsTheme)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( !UnisonCanAccessSharedMemory()  || !tryShmLock ) // is the semaphore avaliable?
  {
    IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
    if(frame)frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
    else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
    return(wxTreeListItem*)NULL;
  }

  if(parentId.IsOk() && obj != NULL && obj->GetName() &&
     (ewIsATestGroup(obj) || IsAllowedOn(BT_ACTION_VIEW, obj->GetType())))
  {
    ev_type theType = obj->GetType();

    // 143556 MEM 2012-07-25 Don't show the clipboard/momeno versions.
    if(ewIsATestGroup(theType))
    {
      EVO_SharedFlowNode *sharedFlowNode = (EVO_SharedFlowNode *)obj;
      if (sharedFlowNode->IsTempObj()) return(wxTreeListItem*)NULL;
    }

    if(obj->GetDisplayName()
      && strstr(obj->GetDisplayName(), flownode_momento::getTempNamePrefix()) != NULL)
    {
      return(wxTreeListItem*)NULL;
    }

    // 143556 MEM 2012-07-25
    wxString typeString = ewObjectTypeName(theType);

    wxTreeItemId theTypeFolderId = findChild(parentId, typeString);
    if(!theTypeFolderId.IsOk())
    {
      // 147751 MEM 2013-04-22 Added theme support
      theTypeFolderId = addObjectFolder(parentId, typeString, bInTestProg, bIsTheme);
    }
    wxTreeItemId tmpId = findObject(theTypeFolderId, obj);
    if(tmpId.IsOk())
    {
      // object is already in the folder... ignore
      return(tmpId);
    }

    int mini = ev_type2mini(theType, obj->GetDerivedPrivacy());
    int image_id = GetImageIndex(mini);

    // 147751 MEM 2013-04-22 Added built in alias map and format set support
    browserblob::BT_CONTENT_TYPE contentType = browserblob::BT_OBJECT;
    if(bIsTheme)
    {
      if(theType == EV_ALIAS_MAP)
      {
        contentType = browserblob::BT_ALIAS_MAP_FILE;
      }
      else
      {
        contentType = browserblob::BT_FORMAT_SET_FILE;
      }
    }

    wxString objname = obj->GetDisplayName();
     // 147751 MEM 2013-04-22 use the contentType variable
    wxTreeItemId objFileId = addItem(theTypeFolderId, TF_TREE_FILE,objname,
                                     image_id, contentType, obj, theType, bInTestProg);
    if(objFileId.IsOk() && theType == EV_APPL_LIB)
    {
      addAppLibId(objFileId);
      updateAppLibItemState(objFileId, obj);
    }
    return(objFileId);
  }
  return(wxTreeListItem*)NULL;
}

void BrowserView::FakeMouseClick(wxTreeItemId& item, BTSelection selectIt)
{
  // if the user has moved this object, then it will have the ITEM selected unless this was
  // a group move in which case, it will have the PARENT selected.
  if(BT_SELECTION_HAS_PARENT(selectIt))
  {
    wxTreeItemId parent = m_editor->GetItemParent(item);
    if(parent.IsOk())
    {
      m_editor->EnsureVisible(parent);

      // the SelectItem function will toggle the highlight so make sure this isn't already selected
      if(!m_editor->IsSelected(parent))
      {
        wxTreeItemId last;
        m_editor->SelectItem(parent, last, false);
      }
      m_editor->MakeItemCurrent(parent);
    }
  }
  else if(BT_SELECTION_HAS_ITEM(selectIt))
  {
    m_editor->EnsureVisible(item);

    // the SelectItem function will toggle the highlight so make sure this isn't already selected
    if(!m_editor->IsSelected(item))
    {
      wxTreeItemId last;
      m_editor->SelectItem(item, last, false);
    }
    m_editor->MakeItemCurrent(item);
  }
}

// The default selection is none
void IdeFilesView::AddEnvisionObject(BaseSymbol* bs, BTSelection selectIt)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( !UnisonCanAccessSharedMemory() || !tryShmLock ) // is the semaphore avaliable?
  {
    IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
    if(frame)frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
    else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
    return;
  }

  if(bs && m_testProgramId.IsOk())
  {
    ev_type theType = bs->GetType();

    // this is a special case. Most like a new object has been created (or uno was read in)
    // If we create a new TestGroup, we get the EV_FLOWNODE, EV_UTEST/EV_CTEST
    // make sure to ignore the EV_UTEST/EV_CTEST and operate on the EV_FLOWNODE
    if((!ewIsATestGroup(bs) && !IsAllowedOn(BT_ACTION_VIEW, theType))
       || theType == EV_UTEST || theType == EV_CTEST)
    {
      return; // get out as fast as you can
    }
    // first, add to the object folder, I think this should be top level???? may be not with an overlay.
    wxString child_string =getStaticFolderString(BT_OBJECT_FILES_FOLDER_STRING);
    wxTreeItemId objectFilesId = findChild(m_testProgramId, child_string);

    if(!bs->GetExternalRef())// always added to test prog
    {
      // this is an external reference being moved or created at the test program level
      if(bs->GetType() == EV_EXTERNAL_REF)
      {
        EVO_ExternalRef* eref = (EVO_ExternalRef*)bs;
        unpack_eref(objectFilesId,eref);// always added to test prog
        m_editor->SortChildren(objectFilesId);  // this sorts the object files since we added a new uno folder

        wxTreeItemId tmpId = findObject(objectFilesId, bs); // this is recursive by default
        if(tmpId.IsOk()) FakeMouseClick(tmpId,selectIt); // select the external reference file or parent
      }
      else
      {
        // this is an envision object being moved or created at the test program level
        wxTreeItemId objectItemId = addObjectItem(objectFilesId, bs); // always added to test prog
        m_editor->SortChildren(objectFilesId);  // this sorts the object files in case we added a new type
        if(objectItemId.IsOk())
        {
          // if this is a shared_subflow, then we have to unpack it to gain access to the TestGroups/ConcurrentTestGroups
          if(bs->GetType() == EV_SHARED_SUBFLOW)
          {
            unpack_subflow(objectFilesId, bs, true); // if we're called from here, we ARE in the test prog
          }
          wxTreeItemId objectTypeFolderId = m_editor->GetItemParent(objectItemId);
          m_editor->SortChildren(objectTypeFolderId); // this sorts the object Type folder' children

          // if the user has moved this object, then it will have the ITEM selected unless this was
          // a group move in which case, it will have the PARENT selected.
          FakeMouseClick(objectItemId,selectIt);

          // 140515 MEM 2012-02-17 otherwise, select it will be NONE and this is
          // being created by THIS tool in THIS browser AND we were configured to
          // respond, then invoke the editor if configured to do so
          IdeApplication * ideApp = dynamic_cast<IdeApplication*>(wxTheApp);
          if(ideApp && ideApp->GetCreatedBaseSymbol() == bs)
          {
            ideApp->SetCreatedBaseSymbol(NULL);
            m_editor->EnsureVisible(objectItemId);
            m_editor->SelectItem(objectItemId);

            if(isAutoLaunch(hasInternalEditor(bs)))
            {
              bool examineBaseSymbol = true;
              // Immediate Mode objects need to be handled separately
              if(bs && bs->GetType() == EV_IMM_MODE)
              {
                UTL_ImmediateMode* imo = (UTL_ImmediateMode*) bs;
                if(imo && imo->isTemporary())
                  examineBaseSymbol = false;
              }

              if(examineBaseSymbol)
              {
                ExamineObject(bs, NULL);
              }
            }
          }
        }
      }
    }
    else
    {
      // this gets added to the external ref pointed to by bs
      wxTreeItemId eRefItemId = findObject(objectFilesId, bs->GetExternalRef()); // this is recursive by default
      if(bs->GetType() == EV_EXTERNAL_REF) // if bs is also an external ref...
      {
        EVO_ExternalRef* eref = (EVO_ExternalRef*)bs;
        unpack_eref(eRefItemId, eref, false); // add to the external ref... the one this external ref is linked to -- don't get confused!
        m_editor->SortChildren(eRefItemId);  // keep this folder sorted

        wxTreeItemId tmpId = findObject(eRefItemId, bs); // this is recursive by default
        if(tmpId.IsOk()) FakeMouseClick(tmpId,selectIt); // select the external reference file or parent
      }
      else
      {
        // we need to see if this has already been adde
        wxTreeItemId objectItemId = addObjectItem(eRefItemId, bs, false); // always added to external ref

        if(objectItemId.IsOk())
        {
          // if this is a shared_subflow, then we have to unpack it to gain access to the TestGroups/ConcurrentTestGroups
          if(bs->GetType() == EV_SHARED_SUBFLOW)
          {
            unpack_subflow(eRefItemId, bs, false); // if we're called from here, we are NOT in the test prog
          }

          wxTreeItemId objectTypeFolderId = m_editor->GetItemParent(objectItemId);
          m_editor->SortChildren(objectTypeFolderId); // this sorts the object Type folder' children
          m_editor->SortChildren(eRefItemId); // this sorts the external reference folder' children

          // if the user has moved this object, then it will have the ITEM selected unless this was
          // a group move in which case, it will have the PARENT selected.
          FakeMouseClick(objectItemId,selectIt);
        }
      }
    }
    // add to the applib folder if appropriate
    if(theType == EV_APPL_LIB)
    {
      child_string = getStaticFolderString(BT_APP_LIB_FOLDER_STRING);
      wxTreeItemId appLibrariesId = findChild(m_testProgramId, child_string);
      if(appLibrariesId.IsOk())
      {
        auto alo = PrivacyWrapper<UTL_ApplicationLibrary>(static_cast<UTL_ApplicationLibrary *>(bs));
        addAppLibrary(appLibrariesId, alo);
        m_editor->SortChildren(appLibrariesId);
      }
    }

    // add to the applib folder if appropriate
    else if(theType == EV_IMM_MODE)
    {
      child_string = getStaticFolderString(BT_IMM_MODE_FOLDER_STRING);
      wxTreeItemId immModeId = findChild(m_testProgramId, child_string);
      if(immModeId.IsOk())
      {
        UTL_ImmediateMode * imo = (UTL_ImmediateMode *)bs;
        addImmediateModeObject(immModeId, imo);
        m_editor->SortChildren(immModeId);
      }
    }

    // 146870 2013-04-03 converted from PatternMap to PatternSetup
    // add to the pattern map folder if appropriate
    else if(theType == EV_PAT_SETUP)
    {
      child_string = getStaticFolderString(BT_PATTERN_FILES_FOLDER_STRING);
      wxTreeItemId patternId = findChild(m_testProgramId, child_string);
      if(patternId.IsOk())
      {
        EVO_PatSetup * pmo = (EVO_PatSetup *)bs;
        addPatternMap(patternId, pmo);
        m_editor->SortChildren(patternId);
      }
    }


    m_editor->Refresh();
  }
}

// 146870 2013-04-03 converted from PatternMap to PatternSetup
wxTreeItemId IdeFilesView::addPatternMap(wxTreeItemId& parent, EVO_PatSetup *pmo )
{
  wxTreeItemId pmId;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(pmo == NULL || m_editor == NULL || !parent.IsOk() ||  !tryShmLock ) // is the semaphore avaliable?
  {
    return(pmId);
  }

  // add the applib folder
  wxString child_string = pmo->GetName();
  pmId = addItem(parent, TF_TREE_FOLDER, child_string, GetImageIndex(ev_type2mini(EV_PAT_SETUP, pmo->GetDerivedPrivacy())), 
                  browserblob::BT_PATTERN_MAP, pmo, pmo->GetType());

  if (!stgcore::PrivacyWrappers::IsDisplayAccessAllowed(pmo)) return pmId;

  //------------------------------------------------------------
  // Setup the default path for this pattern map's display
  // If the entry's path is empty, then we substitue the pattern map's
  // path setting. The precedence is to next use the pattern map's
  // default EVO path, if empty, then use the pattern map's loaded
  // from path, if that is empty, then use the test program's path
  //------------------------------------------------------------
  wxFileName defaultEvoPath;
  defaultEvoPath.SetPath(pmo->GetDefaultSourcePath());

  if(defaultEvoPath.GetPath().IsEmpty())
  {
    defaultEvoPath.Assign(pmo->GetAioLoadFromFile());
  }
  if(defaultEvoPath.GetPath().IsEmpty())
  {
    defaultEvoPath.SetPath(GetAIODefaultPath());
  }
  if(!defaultEvoPath.GetPath().StartsWith(wxT("/")) && !defaultEvoPath.GetPath().StartsWith(wxT(".")))
  {
    defaultEvoPath.SetPath(defaultEvoPath.GetPath() + wxT("./"));
  }


  //------------------------------------------------------------
  // Returns the number of rows in the PatternMap object. This
  // includes local and inherited rows. Each row can be queried
  // to see if the row is local or inherited.
  //------------------------------------------------------------
  int num_rows = pmo->GetNumPatternListRows();

  // KISS: I could create a better datastructure that would allow me to track if the file is inherited or not.
  // however, I don't know if the ROI is worth it, so I'm not doing it at this time.
  // storage allows us to do faster manipluation on the data before we put it into the widget and tree.
  wxArrayString storage;
  storage.Alloc(num_rows * 4);

  for(int row = 0; row < num_rows; row++)
  {
    int num_segments = pmo->GetNumPatternListSubRows(row);

    // we start with seg = -1 to get the main row
    for(int seg = -1; seg < num_segments; seg++)
    {
      // because there may be many of these, I am refraining from converting
      // from the envision char * to wxString
      const char * gotpath = pmo->GetPatternListRowSourcePath(row, seg);
      const char * gotname = pmo->GetPatternListRowSourceFile(row, seg);

      if(gotname && *gotname)
      {
        wxFileName filename;
        filename.SetName(gotname);
        wxString ext = PatternLV::GetSrcExtS(); // returns ".uno"

        // Ths was changed in the UOD project and will need to be fixed for UOX
        filename.SetExt(ext.AfterLast('.')); // get all characters after the last occurence of ch (returns the whole string if ch not found)

      // if the segment entry's path is not filled in, then use the default
        if(gotpath && *gotpath)
        {
          filename.SetPath(gotpath);
        }
        else
        {
          filename.SetPath(defaultEvoPath.GetPath());
        }

        // now get the string we want to show
        wxString fullPath = filename.GetFullPath();
        if(!fullPath.StartsWith(wxT(".")) && !fullPath.StartsWith(wxT("/")))
        {
          fullPath.Prepend(wxString(wxT("./")));
        }
        storage.Add(fullPath);
      } // end of the entry
    } // end of this segment
  }// end of this row

  int max_patterns = storage.GetCount();
  storage.Sort();

  // remove duplicates
  for(int cursor = 0; cursor < max_patterns - 1; cursor++)
  {
    int next = cursor+1;
    while(!storage[cursor].IsEmpty() && next < max_patterns && storage[cursor].Cmp(storage[next])==0)
    {
      storage[next] = wxEmptyString;
      next++;
    }
  }

  // actually put it into the tree and widget
  for(int pf = 0; pf < max_patterns; pf++)
  {
    if(!storage[pf].IsEmpty())
    {
      wxFileName filename = storage[pf];
      wxArrayString columnStrings;
      setColumnsFilename(columnStrings, filename);

      /*wxTreeItemId itemId =*/ addItem(pmId, TF_TREE_FILE,columnStrings, GetImageIndex(NORMAL_FILE_ICON),
                                    browserblob::BT_PATTERN_FILE, pmo, pmo->GetType());
    }
  }
  return(pmId);
}


/// the files view is more complex. First, we have to look at
/// the Objects files recursively until we find it
/// if this is an AppLib, we have to also look in the AppLib folder
/// Finally, if this is a pattern map we also have to look in the Pattern Files folder
void IdeFilesView::RenameObject(BaseSymbol*bs)
{
  if(bs == NULL){return;}
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( !UnisonCanAccessSharedMemory() ||  !tryShmLock ) // is the semaphore avaliable?
  {
    IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
    if(frame)frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
    else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
    return;
  }

  wxString child_string =getStaticFolderString(BT_OBJECT_FILES_FOLDER_STRING);
  wxTreeItemId objectFilesId = findChild(m_testProgramId, child_string);

  if(objectFilesId.IsOk())
  {
    wxTreeItemId objectId = findObject(objectFilesId, bs, true);
    browserblob * blob = m_editor->GetBrowserBlob(objectId);
    if(objectId.IsOk() && blob && blob->get_base() == bs)
    {
      wxString name = bs->GetDisplayName();
      m_editor->SetItemText(objectId, name);

      blob->SetColumnString(name, 0);
      m_editor->SortChildren(m_editor->GetItemParent(objectId));
    }
  }

  if(bs->GetType() == EV_APPL_LIB)
  {
    child_string = getStaticFolderString(BT_APP_LIB_FOLDER_STRING);
    wxTreeItemId appLibrariesId = findChild(m_testProgramId, child_string);
    if(appLibrariesId.IsOk())
    {
      wxTreeItemId objectId = findObject(appLibrariesId, bs, true);
      browserblob * blob = m_editor->GetBrowserBlob(objectId);
      if(objectId.IsOk() && blob && blob->get_base() == bs)
      {
        wxString name = bs->GetName();
        m_editor->SetItemText(objectId, name);

        blob->SetColumnString(name, 0);
        m_editor->SortChildren(m_editor->GetItemParent(objectId));
      }
    }
   }
  m_editor->Refresh();
}

// whatever we call in this function, the bs pointer is no longer valid. We
// use this function when we receive a message from the test program that an
// object was deleted. Note that the object has already been deleted. We use
// this function to help identify distinquishing points that we've cached
void IdeFilesView::RemoveEnvisionObject(BaseSymbol* bs, unsigned int action, bool forceDelete)
{
  SetForceDelete(forceDelete);

  wxBusyCursor wait_for_me;
  if(bs)
  {
    // this is a  bit of an optimization. The first time through, we set the
    // deletedType when we actually
    ev_type deletedType = EV_NOTHING;

    // we'll look in the object files for things pointing to this object
    wxString child_string = getStaticFolderString(BT_OBJECT_FILES_FOLDER_STRING);
    wxTreeItemId objectFilesId = findChild(m_testProgramId, child_string);

    if(objectFilesId.IsOk())
    {
      if(removeChild(objectFilesId, bs, deletedType, action))
      {
        m_tree_house->recalculate_folder_cache();
        m_tree_house->rebuild_visible();
      }
    }

    if(deletedType == EV_APPL_LIB)
    {
      child_string = getStaticFolderString(BT_APP_LIB_FOLDER_STRING);
      wxTreeItemId applibId = findChild(m_testProgramId, child_string);

      if(applibId.IsOk())
      {
        if(removeChild(applibId, bs, deletedType, action))
        {
          m_tree_house->recalculate_folder_cache();
          m_tree_house->rebuild_visible();
        }
      }
    }
  }
  SetForceDelete(false);
}


/// dumps and redraws all
void IdeFilesView::FillTree( )
{

  // 144566 MEM 2012-09-18 for tracking the FillTree thing.
  if(GetDocumentManager()->GetEwdvDebug() & EWDV_DEBUG_08)
  {
    wxLogMessage(wxT("IdeFilesView::FillTree Begin FillTree"));
  }

  if( m_editor == NULL ) return; // dont bother

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( !UnisonCanAccessSharedMemory() || !tryShmLock ) // is the semaphore avaliable?
  {
    IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
    if(frame)frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
    else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
    return;
  }

  // 141340 MEM 2012-03-13 Added this to gather up what is currently selected. We'll base
  // the EnsureVisible on the same point location. This means we can properly show scrollbar
  // after a deletion..
  wxTreeItemId selectedItem = m_editor->GetSelection();
  wxRect rect;
  if(selectedItem.IsOk())
  {
    m_editor->GetBoundingRect (selectedItem, rect);
  }
  // when we are re-FillTree, then we move the m_tree_house aside and set m_tree_house to NULL.
  // Collapse and delete everything (except the root)
  BrowserTreeHouse * existing_tree_house = m_tree_house->get_root_node()?m_tree_house : NULL;
  if(!existing_tree_house)  //SPR162500
  {
    delete m_tree_house;
    m_tree_house = NULL;
  }
  m_tree_house = new BrowserTreeHouse;

  // make sure we don't listen to OnFolderState messages during this portion of the Fill.
  m_editor->SetIgnoreFolderState(true);

  // create a tree_node + create a browsertreeitemdata + create a treeitemid
  tree_node *root_node = m_tree_house->create_root ( "Test Program" ); // creates the top level folder.

  // Get the wxTree control root. If we don't have one, then we'll create it.
  wxTreeItemId rootx = m_editor->GetRootItem();
  if(!rootx.IsOk())
  {
    // here we create a wxTree control root, stick the referencee to the tree_house root in it
    // Note that the tree_node belongs to the tree_house and not the wxTree control
    BrowserTreeItemData * myData = new BrowserTreeItemData();
    myData->SetNode(root_node);
    rootx = m_editor->AddRoot ("Test Program", -1, -1, myData ); // this will be hidden.
  }
  else
  {
    // So we have a root. Then, clean up tree. CollapseAndReset deletes all of tthe wxTree control's
    // elements EXCEPT the root.
    m_editor->CollapseAndReset(m_editor->GetRootItem());
    BrowserTreeItemData * myData = (BrowserTreeItemData*) m_editor->GetTreeListItemDataFromId(rootx);
    if(myData)
    {
      // Note that the tree_node belongs to the tree_house and not the wxTree control
      myData->SetNode(root_node);// the current node will be destroyed when the BrowserTreeHouse is deleted.
    }
  }

  m_app_lib_ids.Empty();

  // re/build the static folders
  initTestProgramBranch();
  initGlobalBranch();  // 147751 MEM 2013-04-22

  tree_node* parentnode = NULL;
  //BaseSymbol *eref = NULL;
  EVO_ExternalRef *ref = NULL;

  wxString child_string = getStaticFolderString(BT_OBJECT_FILES_FOLDER_STRING);
  wxTreeItemId objectFilesId = findChild(m_testProgramId, child_string);

  // Fill the tree based on how they are found in the files
  BaseSymbol *objx = EV_CURTP->GetFirstObjectInEva();
  while( objx ) // walk the dinosaur...
  {
    // Per Gary, we'll show all the external refs first.
    //eref = objx->GetExternalRef();  // is it a member of an external ref ?

    // if this came from an external ref, then go find it so we can start there.
    if(objx->GetType() == EV_EXTERNAL_REF)
    {
      EVO_ExternalRef * ref = (EVO_ExternalRef*)objx;
      unpack_eref(objectFilesId, ref); // this is in the test prog
    }
    else
    {
      addObjectItem(objectFilesId, objx); // use default, this is in the test prog
    }
    // if this is a shared_subflow, then we have to unpack it to gain access to the TestGroups/ConcurrentTestGroups
    if(objx->GetType() == EV_SHARED_SUBFLOW)
    {
      unpack_subflow(objectFilesId, objx, true); // if we're called from here, we ARE in the test prog
    }

    // get the next object
    objx = objx->GetNextEvaObject(); // next!
  }
  m_editor->SortChildren(objectFilesId);

  // should just include the external files and the object types
  wxTreeItemIdValue cookie = NULL;
  wxTreeItemId ofid = m_editor->GetFirstChild(objectFilesId,cookie);
  while(ofid.IsOk())
  {
    m_editor->SortChildren(ofid);
    ofid = m_editor->GetNextChild(objectFilesId,cookie);
  }

  // Fill in the Application Libraries specially
  child_string = getStaticFolderString(BT_IMM_MODE_FOLDER_STRING);
  wxTreeItemId immModeId = findChild(m_testProgramId, child_string);
  if(immModeId.IsOk())
  {
    int num = TR_GetNumOfNames ( EV_IMM_MODE );
    BaseSymbol** obj_list = new BaseSymbol*[ num ];
    memset( obj_list, 0, sizeof( BaseSymbol* ) * num );
    int numobj = EV_GetObjectPtrList( obj_list, num, EV_IMM_MODE, NULL, TRUE );

    for(int im = 0; im < numobj; im++)
    {
      if(obj_list[im] != NULL)
      {
          UTL_ImmediateMode *imo = (UTL_ImmediateMode *) obj_list[im];
          addImmediateModeObject(immModeId, imo);
      }
    }
    delete [] obj_list;
    obj_list = NULL;
  }

  // Fill in the Application Libraries specially
  child_string = getStaticFolderString(BT_APP_LIB_FOLDER_STRING);
  wxTreeItemId appLibrariesId = findChild(m_testProgramId, child_string);
  if(appLibrariesId.IsOk())
  {
    int num = TR_GetNumOfNames ( EV_APPL_LIB );
    BaseSymbol** obj_list = new BaseSymbol*[ num ];
    memset( obj_list, 0, sizeof( BaseSymbol* ) * num );
    int numobj = EV_GetObjectPtrList( obj_list, num, EV_APPL_LIB, NULL, TRUE );

    for(int al = 0; al < numobj; al++)
    {
      if(obj_list[al] != NULL)
      {
        auto alo = PrivacyWrapper<UTL_ApplicationLibrary>(static_cast<UTL_ApplicationLibrary *>(obj_list[al]));
        addAppLibrary(appLibrariesId, alo);
      }
    }
    delete [] obj_list;
    obj_list = NULL;
  }

  // 146870 2013-04-03 converted from PatternMap to PatternSetup
  // Fill in the Pattern files specially
  child_string = getStaticFolderString(BT_PATTERN_FILES_FOLDER_STRING);
  wxTreeItemId patternId = findChild(m_testProgramId, child_string);
  if(patternId.IsOk())
  {
    int num = TR_GetNumOfNames ( EV_PAT_SETUP );
    BaseSymbol** obj_list = new BaseSymbol*[ num ];
    memset( obj_list, 0, sizeof( BaseSymbol* ) * num );
    int numobj = EV_GetObjectPtrList( obj_list, num, EV_PAT_SETUP, NULL, TRUE );

    for(int pm = 0; pm < numobj; pm++)
    {
      if(obj_list[pm] != NULL)
      {
        EVO_PatSetup * pmo = (EVO_PatSetup *)obj_list[pm];
        addPatternMap(patternId, pmo);
      }
    }
    delete [] obj_list;
    obj_list = NULL;
  }

 // 147751 MEM 2013-04-22 Adding the UNSO's that are globablly loaded
  child_string = getStaticFolderString(BT_UNSO_STRING);
  wxTreeItemId unsoFilesId = findChild(m_globalExtrasId, child_string);
  UTL_ApplLibSearchPath * srchPath = EV_CURTP->getSearchPath();

  if(unsoFilesId.IsOk() && srchPath != NULL)
  {
    int num_libs = srchPath->getNumFoundLibs();
    for(int ii = 0; ii < num_libs; ii++)
    {
      SearchPathLibStatus status;
      EV_RefString file, path;
      if(srchPath->getFoundLib(ii, status, file, path))
      {
        wxArrayString columnStrings;
        setColumnStrings(columnStrings, file.getSafeString(), path.getSafeString());
        /*wxTreeItemId libId =*/ addItem(unsoFilesId, TF_TREE_FILE, columnStrings,-1, browserblob::BT_UNSO_FILE);
      }
    }
  }

   // 147751 MEM 2013-04-22 adding the contents of themes
  child_string = getStaticFolderString(BT_THEMES_STRING);
  wxTreeItemId themesId = findChild(m_globalExtrasId, child_string);

  if(themesId.IsOk())
  {
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if( tryShmLock ) // is the semaphore avaliable?
    {
      int numobj = TR_GetNumOfNames( EV_ALIAS_MAP, NULL, NULL, true );
      if( numobj > 0 )
      {
        BaseSymbol** base_list = new BaseSymbol*[ numobj ];
        memset( base_list, 0, sizeof( BaseSymbol* ) * numobj );

        numobj = EV_GetObjectPtrList( base_list, numobj, EV_ALIAS_MAP, NULL, true );
        for(int ii = 0; ii < numobj; ii++)
        {
          UNO_AliasMap * amap = (UNO_AliasMap*)base_list[ii];
          if(amap && amap->IsReadOnly())
          {
            addObjectItem(themesId, amap, false, true);
          }
        }
        delete [] base_list;
      }

      numobj = TR_GetNumOfNames( EV_FORMAT_SET, NULL, NULL, true );
      if( numobj > 0 )
      {
        BaseSymbol** base_list = new BaseSymbol*[ numobj ];
        memset( base_list, 0, sizeof( BaseSymbol* ) * numobj );

        numobj = EV_GetObjectPtrList( base_list, numobj, EV_FORMAT_SET, NULL, true );
        for(int ii = 0; ii < numobj; ii++)
        {
          UNO_FormatSet * fset = (UNO_FormatSet*)base_list[ii];
          if(fset && fset->IsReadOnly())
          {
            addObjectItem(themesId, fset, false, true);
          }
        }
        delete [] base_list;
      }
    }
  }

  // copy the folder state from the source tree house to the target tree control
  m_editor->Expand(m_testProgramId);
  resolve(existing_tree_house, m_tree_house);

  // now update the wxTree control's understanding of who is open/closed
  m_editor->ReadFolderStates(m_testProgramId);

   // 147751 MEM 2013-04-22 now update the wxTree control's understanding of who is open/closed
   m_editor->ReadFolderStates(m_globalExtrasId);

  // NOW listen to OnFolderState
  m_editor->SetIgnoreFolderState(false);


  // 141340 MEM 2012-03-13 added this section to update the browser sizing so if we're
  // supposed to get scroll bars, we actually do
  int flags = 0, column = 0;
  wxPoint point;
  point = rect.GetPosition();
  wxTreeItemId hitItem = m_editor->HitTest(point,flags,column);
  if(hitItem.IsOk())
  {
    m_editor->EnsureVisible(hitItem);
  }
  else m_editor->EnsureVisible(m_testProgramId);
  // end browser sizing update

  // get rid of the old tree house
  if (existing_tree_house)
  {
    delete existing_tree_house;
    existing_tree_house = NULL;  //SPR162500
  }

  // 144566 MEM 2012-09-18 end of the FillTree thing.
  if(GetDocumentManager()->GetEwdvDebug() & EWDV_DEBUG_05)
  {
    wxLogMessage(wxT("IdeFilesView::FillTree End FillTree"));
  }

}


wxTreeItemId IdeFilesView::addAppLibrary(wxTreeItemId& parent, PrivacyWrapper<UTL_ApplicationLibrary> alo )
{
  wxTreeItemId alId;
  if(alo == NULL || m_editor == NULL || !parent.IsOk()){
    return(alId);
  }

  // add the applib folder
  int mini = ev_type2mini(EV_APPL_LIB, alo->GetDerivedPrivacy());

  wxString child_string = alo->GetName();
  alId = addItem(parent, TF_TREE_FOLDER, child_string, GetImageIndex(mini), browserblob::BT_APP_LIB, alo->GetBasePointer(), alo->GetType());
  addAppLibId(alId);

  updateAppLibItemState(alId, alo->GetBasePointer());

  child_string = wxT("Source Files");
  wxArrayString columnStrings;
  setColumnStrings(columnStrings, child_string);

  wxTreeItemId sourceFolderId = addItem(alId, TF_TREE_FOLDER, columnStrings, -1, browserblob::BT_SOURCE_FOLDER, alo->GetBasePointer(), alo->GetType());
  addSourceFiles(sourceFolderId, alo);
  m_editor->SortChildren(sourceFolderId);

  child_string = wxT("Include Files");

  columnStrings.Empty();
  setColumnStrings(columnStrings, child_string);
  wxTreeItemId includeFolderId = addItem(alId, TF_TREE_FOLDER, columnStrings, -1, browserblob::BT_INCLUDE_FOLDER, alo->GetBasePointer(), alo->GetType());
  addIncludeFiles(includeFolderId, alo);
  m_editor->SortChildren(includeFolderId);

  return(alId);
}

wxTreeItemId IdeFilesView::addImmediateModeObject(wxTreeItemId& parent, UTL_ImmediateMode *imo )
{
  wxTreeItemId imId;
  if(imo == NULL || m_editor == NULL || !parent.IsOk()){
    return(imId);
  }

  // add the applib folder
  int mini = MINI_IMMMODE;

  wxString child_string = imo->GetRealDisplayName();
  imId = addItem(parent, TF_TREE_FOLDER, child_string, /*GetImageIndex(mini)*/ -1, browserblob::BT_IMM_MODE, imo, imo->GetType());
  m_editor->SortChildren(imId);
  return(imId);
}

void IdeFilesView::addSourceFiles(wxTreeItemId&  parent, PrivacyWrapper<UTL_ApplicationLibrary> alo )
{
  if(alo == NULL || m_editor == NULL || !parent.IsOk()){
    return;
  }

  //------------------------------------------------------------
  // Setup the load in path for this application library object display
  //------------------------------------------------------------
  wxFileName defaultALOPath;
  defaultALOPath.Assign(getLoadFromPath(static_cast<UTL_ApplicationLibrary*>(alo->GetBasePointer())));

  int max_group_files = alo->getNumSourceFiles();
  for(int ss = 0; ss < max_group_files; ss++)
  {
    EV_RefString srcRefString = alo->getSourceFileFullname(ss, false);
    if(!srcRefString.isEmpty())
    {
      wxString sourceFilename = srcRefString.getSafeString();
      wxArrayString variables;
      variables.Add(ConvertFilePath(static_cast<UTL_ApplicationLibrary*>(alo->GetBasePointer()), sourceFilename, false));

      wxArrayString columnStrings;
      wxFileName filename = sourceFilename;
      setColumnsFilename(columnStrings, filename);
      addItem(parent, TF_TREE_FILE, columnStrings, variables, GetImageIndex(NORMAL_FILE_ICON), browserblob::BT_SOURCE_FILE, alo->GetBasePointer(), alo->GetType());
    }
  }
}

void IdeFilesView::addIncludeFiles(wxTreeItemId&  parent, PrivacyWrapper<UTL_ApplicationLibrary> alo )
{
  if(alo == NULL || m_editor == NULL || !parent.IsOk()){
    return;
  }

  int max_group_files = alo->getNumIncludeFiles();

  for(int hh = 0; hh < max_group_files; hh++)
  {
    EV_RefString incRefString = alo->getIncludeFileFullname(hh);

    if(!incRefString.isEmpty())
    {
      wxString includeFilename = incRefString.getSafeString();
      wxArrayString variables;
      variables.Add(ConvertFilePath(static_cast<UTL_ApplicationLibrary*>(alo->GetBasePointer()), includeFilename, false));

      wxArrayString columnStrings;
      wxFileName filename = includeFilename;
      setColumnsFilename(columnStrings, filename);

      addItem(parent, TF_TREE_FILE, columnStrings, variables, GetImageIndex(NORMAL_FILE_ICON), browserblob::BT_INCLUDE_FILE, alo->GetBasePointer(), alo->GetType());
    }
  }
}

void IdeFilesView::updateIncludeFolder(wxTreeItemId& item)
{
  browserblob *blob = m_editor->GetBrowserBlob(item);
  wxString child_string = wxT("Include Files");
  wxTreeItemId includeFolderId = findChild(item, child_string);
  if(includeFolderId.IsOk() && blob && blob->GetType() == EV_APPL_LIB)
  {
    auto alo = PrivacyWrapper<UTL_ApplicationLibrary>(static_cast<UTL_ApplicationLibrary *>(blob->get_base()));
    tree_node * node = GetTreeNodeFromId(includeFolderId);
    /// CCTEST TODO IdeFilesView::updateIncludeFolder needs to be able to delete the treenodes
  //  m_editor->DeleteTreeNodeChildren(node);

    m_editor->DeleteChildren(includeFolderId);

    int max_group_files = alo->getNumIncludeFiles();
    for(int hh = 0; hh < max_group_files; hh++)
    {
      EV_RefString incRefString = alo->getIncludeFileFullname(hh);

      if(!incRefString.isEmpty())
      {
        wxString includeFilename = incRefString.getSafeString();
        wxArrayString variables;
        variables.Add(ConvertFilePath(static_cast<UTL_ApplicationLibrary*>(alo->GetBasePointer()), includeFilename, false));

        wxArrayString columnStrings;
        wxFileName filename = includeFilename;
        setColumnsFilename(columnStrings, filename);

        addItem(includeFolderId, TF_TREE_FILE, columnStrings, variables, GetImageIndex(NORMAL_FILE_ICON), browserblob::BT_INCLUDE_FILE, alo->GetBasePointer(), alo->GetType());
      }
    }
    m_editor->SortChildren(includeFolderId);
  }
}

void IdeFilesView::updateSourceFolder(wxTreeItemId& item)
{
  browserblob *blob = m_editor->GetBrowserBlob(item);
  wxString child_string = wxT("Source Files");
  wxTreeItemId sourceFolderId = findChild(item, child_string);
  if(sourceFolderId.IsOk() && blob && blob->GetType() == EV_APPL_LIB)
  {
    auto alo = PrivacyWrapper<UTL_ApplicationLibrary>(static_cast<UTL_ApplicationLibrary *>(blob->get_base()));
    tree_node * node = GetTreeNodeFromId(sourceFolderId);
    /// CCTEST TODO IdeFilesView::updateSourceFolder needs to be able to delete the treenodes
  //  m_editor->DeleteTreeNodeChildren(node);
    m_editor->DeleteChildren(sourceFolderId);

    //------------------------------------------------------------
    // Setup the load in path for this application library object display
    //------------------------------------------------------------
    wxFileName defaultALOPath;
    defaultALOPath.Assign(getLoadFromPath(static_cast<UTL_ApplicationLibrary*>(alo->GetBasePointer())));

    int max_group_files = alo->getNumSourceFiles();
    for(int ss = 0; ss < max_group_files; ss++)
    {
      EV_RefString srcRefString = alo->getSourceFileFullname(ss, false);
      if(!srcRefString.isEmpty())
      {
        wxString sourceFilename = srcRefString.getSafeString();
        wxArrayString variables;
        variables.Add(ConvertFilePath(static_cast<UTL_ApplicationLibrary*>(alo->GetBasePointer()), sourceFilename, false));

        wxArrayString columnStrings;
        wxFileName filename = sourceFilename;
        setColumnsFilename(columnStrings, filename);
        addItem(sourceFolderId, TF_TREE_FILE, columnStrings, variables, GetImageIndex(NORMAL_FILE_ICON), browserblob::BT_SOURCE_FILE, alo->GetBasePointer(), alo->GetType());
      }
    }
    m_editor->SortChildren(sourceFolderId);
  }
}

void IdeFilesView::ApplicationLibrariesChanged(PrivacyWrapper<UTL_ApplicationLibrary> alo)
{
  // update the icons and font of the application libraries
  updateAppLibIds();

  // update the contents of the library's tree
  wxString appLibFolderString = getStaticFolderString(BT_APP_LIB_FOLDER_STRING);
  wxTreeItemId appLibrariesId = findChild(m_testProgramId, appLibFolderString);
  if(appLibrariesId.IsOk() && alo)
  {
    wxTreeItemId aloFolderId = findObject(appLibrariesId, alo->GetBasePointer(), false);
    if(aloFolderId.IsOk())
    {
      updateAppLibSubTree(aloFolderId);
    }
  }
}

// calls the functions to update the contents of the application library's folder
bool IdeFilesView::updateAppLibSubTree(wxTreeItemId& item)
{
  browserblob *blob = m_editor->GetBrowserBlob(item);
  if(blob && blob->GetBlobType()== browserblob::BT_APP_LIB)
  {
    updateSourceFolder(item);
    updateIncludeFolder(item);
    return(true);
  }
  return(false);
}

void IdeFilesView::OnUpdate(ewView *, wxObject *hint)
{
  std::intptr_t int_ti_fy = reinterpret_cast<std::intptr_t>(hint);
  if( int_ti_fy == exVIEW_REASON_CONFIG_ANY) // if there is a hint sent, check to see if you can handle the hint
  {
    // update the settings
    if(updateSettings())
    {
      // go through and update the masses.....
      wxTreeItemId root = m_editor->GetRootItem();
      m_editor->SetItemForeground(root, m_ext_ref_fg, browserblob::BT_EXTERNAL_FILES, true);
    }
  }
  else if(int_ti_fy == exVIEW_REASON_DISPLAY_MODE)
  {
    m_editor->Refresh();
  }
  else if(int_ti_fy == exVIEW_REASON_GLOBAL_REFRESH)
  {
    FillTree();
  }
  else if(int_ti_fy == exVIEW_REASON_COMPILE_STATUS)
  {
    // this should mean that we are in the OnClientMessage handling
    // and that we have the semaphore... make sure we do
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if( UnisonCanAccessSharedMemory() && tryShmLock )
    {
      globalAppLibCache.Refresh();
    }
    UpdateAppLibStates();
  }
}

bool IdeFilesView::OnClose(bool deleteWindow  )
{
  //wxLogMessage( wxT(" IdeFilesView::OnClose()") );

 // if(!GetDocument()->Close())
 //   return(false);

  Activate(false);

  if(deleteWindow)
  {
    // tell the aui to remove the page this view occupies
    wxAuiNotebook* ctrl = (wxAuiNotebook*)m_editor->GetParent();
    /** @bug in the future, this control parent may not
  be an auinotebook, just a regular pane, will this
  then be crash code ? */
    if( ctrl && GetWindow() != NULL)
    {
      int page = ctrl->GetPageIndex(m_editor );
      if( page >= 0 )
      {
        ctrl->DeletePage(page);
        SetWindow(NULL);
        return(true);
      }
    }
    // delete m_frame; // should this be auinotebook->DeletePage(n) ??
    // return true;
  }
  return(true);
}

// 144500 vsargsya 2012-03-29
bool IdeFilesView::IsInBrowser(BaseSymbol* bs)
{
	wxString child_string = getStaticFolderString(BT_OBJECT_FILES_FOLDER_STRING);
	wxTreeItemId objectFilesId = findChild(m_testProgramId, child_string);

	if (objectFilesId.IsOk())
  {
		wxTreeItemId objectId = findObject(objectFilesId, bs, true);
		browserblob *blob = m_editor->GetBrowserBlob(objectId);

		if (objectId.IsOk() && blob && blob->get_base() == bs)
			return true;
	}
	return false;
}

/////////////////////////////////////////////////////////
//
//
// IdeBrowserDocument
//
//
/////////////////////////////////////////////////////////


BEGIN_EVENT_TABLE ( IdeBrowserDocument, ewDocument )
EVT_TIMER     ( wxID_ANY, IdeBrowserDocument::OnCheckNeedsRecompileTimer )
END_EVENT_TABLE ()

IdeBrowserDocument::IdeBrowserDocument()
: ewDocument(), m_tp_saving_received(false), m_checkIfNeedRecompilationChanged(NULL)
{
  initType2ActionsArray();

  m_checkIfNeedRecompilationChanged = new wxTimer(this, wxID_ANY);
  m_checkIfNeedRecompilationChanged->Start(2000, wxTIMER_CONTINUOUS);
}


// Warning: this MUST be called before any of the views are created
void IdeBrowserDocument::initType2ActionsArray()
{
  if(_evTypeActions.GetCount() >0){
    return;
  } // only do this once

  // we use the SetCount rather than the Alloc here because the way we
  // set the values doesn't set the count. So, later on when we ask for the
  // number in _evTypeActions, it would still say 0. SetCount actually sets
  // the count size appropriately.
  _evTypeActions.SetCount(EV_END_TYPES); // make it big enough for everything.
  for(int ii = 0; ii < EV_END_TYPES; ii++)
  {
    _evTypeActions[ii] = BT_ACTION_NONE;
  }

  _evTypeActions[EV_LOADBOARD] = BT_ACTION_ALL;
  _evTypeActions[EV_PIN_GROUP] = BT_ACTION_ALL;
  _evTypeActions[EV_LEVELS] = BT_ACTION_ALL;
//  _evTypeActions[EV_PATTERN_GROUP] = BT_ACTION_NONE; // 146644 MEM 02-12-2013 left in so we can see it's not handled
  _evTypeActions[EV_SPEC] = BT_ACTION_OPEN|BT_ACTION_VIEW|BT_ACTION_NEW|BT_ACTION_DELETE|BT_ACTION_MOVE|BT_ACTION_COPY;
  _evTypeActions[EV_PARAM] = BT_ACTION_OPEN|BT_ACTION_VIEW|BT_ACTION_MOVE|BT_ACTION_DELETE|BT_ACTION_COPY;
  _evTypeActions[EV_PIN_TYPE] = BT_ACTION_ALL;
  _evTypeActions[EV_TEST_OPTIONS] = BT_ACTION_VIEW|BT_ACTION_COPY; // opvar
  _evTypeActions[EV_SHMOO] = BT_ACTION_ALL;
  _evTypeActions[EV_RESERVED_WORD] = BT_ACTION_NONE;
  _evTypeActions[EV_MID_TEST_METHOD] = BT_ACTION_NONE;
  _evTypeActions[EV_MASK] = BT_ACTION_ALL;
//  _evTypeActions[EV_TEST] = BT_ACTION_NONE; // 143919 MEM 2012-08-08 left in so we can see it's no handled
//  _evTypeActions[EV_TRIGGER] = BT_ACTION_NONE; // 146644 MEM 02-12-2013 left in so we can see it's not handled
  _evTypeActions[EV_PIN] = BT_ACTION_VIEW|BT_ACTION_NEW|BT_ACTION_CLONE|BT_ACTION_RENAME|BT_ACTION_COPY|BT_ACTION_DELETE|BT_ACTION_MOVE;
  _evTypeActions[EV_ICON] = BT_ACTION_NONE;
  _evTypeActions[EV_LOG] = BT_ACTION_VIEW|BT_ACTION_RENAME|BT_ACTION_COPY|BT_ACTION_DELETE|BT_ACTION_MOVE;
//  _evTypeActions[EV_PAT_SEQ] = BT_ACTION_NONE; // 146644 MEM 02-12-2013 left in so we can see it's not handled
  _evTypeActions[EV_TEST_PROG] = BT_ACTION_NONE;
  _evTypeActions[EV_AXIS] = BT_ACTION_ALL;
  _evTypeActions[EV_WFCAPTURE] = BT_ACTION_ALL;
//  _evTypeActions[EV_THREAD] = BT_ACTION_NONE; // 146644 MEM 02-12-2013 left in so we can see it's not handled
//  _evTypeActions[EV_HARDWARE] = BT_ACTION_NONE; // 146644 MEM 02-12-2013 left in so we can see it's not handled
  _evTypeActions[EV_SEARCH] = BT_ACTION_NONE;
  _evTypeActions[EV_TI_PATTERN] = BT_ACTION_VIEW|BT_ACTION_MOVE|BT_ACTION_COPY;
  _evTypeActions[EV_PATTERN_LV] = BT_ACTION_VIEW|BT_ACTION_MOVE|BT_ACTION_COPY;
  // 146644 MEM 02-12-2013 for UDIG change EV_WAVEFORM_TABLE to EV_UWAVEFORM_TABLE and changed access
  _evTypeActions[EV_UWAVEFORM_TABLE] = BT_ACTION_ALL;  // 147751 MEM 2013-04-22
  _evTypeActions[EV_WAFER_DESCRIPTOR] = BT_ACTION_ALL;
 // _evTypeActions[EV_WFC_TABLE] = // removed // 147751 MEM 2013-04-22 left somewhat so we can see it's not handled
//  _evTypeActions[EV_SIGNAL_HEADER] = BT_ACTION_NONE; // 146644 MEM 02-12-2013 left in so we can see it's not handled
  _evTypeActions[EV_NEW_FLOW] = BT_ACTION_ALL;
  _evTypeActions[EV_BIN] = BT_ACTION_ALL;
  _evTypeActions[EV_PIN_STATE] = BT_ACTION_ALL;
  _evTypeActions[EV_BIN_MAP] = BT_ACTION_ALL;
  _evTypeActions[EV_MARGIN] = BT_ACTION_ALL;
//  _evTypeActions[EV_EXPR_CONTEXT] = BT_ACTION_NONE; // 146644 MEM 02-12-2013 left in so we can see it's not handled
  _evTypeActions[EV_CALIBRATION] = BT_ACTION_NONE;
  _evTypeActions[EV_MEMORY_DESCRIPTOR] = BT_ACTION_ALL;
  _evTypeActions[EV_MEMORY_BITMAP] = BT_ACTION_ALL;
  _evTypeActions[EV_CONNECTION_SETUP] = BT_ACTION_NONE;
  _evTypeActions[EV_EXTERNAL_REF] = BT_ACTION_VIEW|BT_ACTION_COPY|BT_ACTION_NEW|BT_ACTION_MOVE;
  _evTypeActions[EV_PATTERN_DEBUG] = BT_ACTION_ALL;
  _evTypeActions[EV_MSD_OBJ] = BT_ACTION_VIEW|BT_ACTION_NEW|BT_ACTION_COPY|BT_ACTION_CLONE|BT_ACTION_RENAME|BT_ACTION_MOVE|BT_ACTION_DELETE;
  _evTypeActions[EV_GDT] =  BT_ACTION_VIEW|BT_ACTION_OPEN|BT_ACTION_RENAME|BT_ACTION_COPY|BT_ACTION_NEW|BT_ACTION_MOVE|BT_ACTION_DELETE;
  _evTypeActions[EV_PAT_SETUP] = BT_ACTION_ALL;
//  _evTypeActions[EV_TIMESET] = BT_ACTION_NONE; // 146644 MEM 02-12-2013 left in so we can see it's not handled
  _evTypeActions[EV_ALIAS_MAP] = BT_ACTION_ALL;
  _evTypeActions[EV_SYNC_REFERENCE] = BT_ACTION_ALL;
  // 143919 MEM 2012-08-08 left in so we can see it's no handled
 // _evTypeActions[EV_UTEST] = BT_ACTION_VIEW|BT_ACTION_CLONE|BT_ACTION_RENAME|BT_ACTION_OPEN|BT_ACTION_COPY|BT_ACTION_NEW|BT_ACTION_DELETE;
  _evTypeActions[EV_FUNCTION_CALL] = BT_ACTION_ALL;
  _evTypeActions[EV_APPL_LIB] = BT_ACTION_VIEW|BT_ACTION_OPEN|BT_ACTION_RENAME|BT_ACTION_COPY|BT_ACTION_NEW|BT_ACTION_MOVE|BT_ACTION_DELETE;
  _evTypeActions[EV_IMM_MODE] = BT_ACTION_VIEW|BT_ACTION_OPEN|BT_ACTION_RENAME|BT_ACTION_COPY|BT_ACTION_NEW|BT_ACTION_MOVE|BT_ACTION_DELETE;
  _evTypeActions[EV_BREAKPOINT] = BT_ACTION_VIEW|BT_ACTION_CLONE|BT_ACTION_RENAME|BT_ACTION_COPY|BT_ACTION_NEW|BT_ACTION_MOVE|BT_ACTION_DELETE;
  _evTypeActions[EV_LIMIT_TABLE] = BT_ACTION_VIEW|BT_ACTION_CLONE|BT_ACTION_RENAME|BT_ACTION_OPEN|BT_ACTION_COPY|BT_ACTION_NEW|BT_ACTION_MOVE|BT_ACTION_DELETE;

// 143919 MEM 2012-08-08 left in so we can see it's no handled
  // _evTypeActions[EV_CTEST] = BT_ACTION_VIEW|BT_ACTION_CLONE|BT_ACTION_RENAME|BT_ACTION_OPEN|BT_ACTION_COPY|BT_ACTION_NEW|BT_ACTION_DELETE;
  _evTypeActions[EV_SHARED_SUBFLOW] = BT_ACTION_ALL;

  // 143919 MEM 2012-08-08 now that we have a real ev_type representation
  _evTypeActions[EV_TESTGROUP] = BT_ACTION_VIEW|BT_ACTION_CLONE|BT_ACTION_RENAME|BT_ACTION_OPEN|BT_ACTION_COPY|BT_ACTION_NEW|BT_ACTION_DELETE;
  _evTypeActions[EV_CTESTGROUP] = BT_ACTION_VIEW|BT_ACTION_CLONE|BT_ACTION_RENAME|BT_ACTION_OPEN|BT_ACTION_COPY|BT_ACTION_NEW|BT_ACTION_DELETE;

  _evTypeActions[EV_FORMAT_SET] = BT_ACTION_ALL;  // 147751 MEM 2013-04-22
  _evTypeActions[EV_DEVICE_SETUP] = BT_ACTION_ALL;

  // we don't use EV_SHARED_FLOWNODE for the CTest and UTest as those come in via those ev_types
//  _evTypeActions[EV_SHARED_FLOWNODE] = BT_ACTION_ALL; I added the commented out version so I know I thought to deal with TestGroups this way.
// however I'm not fully supporting them so decided not to. When we fully support them, then comment this out.
 // _evTypeActions[EV_SUBFLOW] = BT_ACTION_ALL;

#if 0
  fprintf(stdout, "TypeId\tTypeString\tOpen\tView\tMove\tNew\tClone\tRename\tDelete\tCopy\n");
  for(int ii = 0; ii < EV_END_TYPES; ii++)
  {
    // type id type string
    fprintf(stdout, "%d\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n",
            ii, ewObjectTypeName((ev_type)ii).c_str(),
            BT_ACTION_HAS_OPEN(_evTypeActions[ii]) ? "Yes" : "No",
            BT_ACTION_HAS_VIEW(_evTypeActions[ii]) ? "Yes" : "No",
            BT_ACTION_HAS_MOVE(_evTypeActions[ii]) ? "Yes" : "No",
            BT_ACTION_HAS_NEW(_evTypeActions[ii]) ? "Yes" : "No",
            BT_ACTION_HAS_CLONE(_evTypeActions[ii]) ? "Yes" : "No",
            BT_ACTION_HAS_RENAME(_evTypeActions[ii]) ? "Yes" : "No",
            BT_ACTION_HAS_DELETE(_evTypeActions[ii]) ? "Yes" : "No",
            //     BT_ACTION_HAS_CUT(_evTypeActions[ii]) ? "Yes" : "No",
            BT_ACTION_HAS_COPY(_evTypeActions[ii]) ? "Yes" : "No");
  }
#endif
}


void IdeBrowserDocument::OnCheckNeedsRecompileTimer(wxTimerEvent &WXUNUSED(event))
{
  if (globalAppLibCache.CheckIfAnyNeedCompilingChanged())
    UpdateAppLibStates();
}
// only need to cache this the first time it is used.
wxArrayString& IdeBrowserDocument::GetAllowedTypes()
{
  if(_allowedTypes.GetCount() == 0)
  {
    if( _evTypeActions.GetCount() < EV_END_TYPES)
    {
      initType2ActionsArray();
    }
    for(int ii = 0; ii < EV_END_TYPES; ii++)
    {
      if(BT_ACTION_HAS_NEW(_evTypeActions[ii]))
      {
        wxString typeString = ewObjectTypeName((ev_type)ii);
        _allowedTypes.Add(typeString);
      }
    }
    _allowedTypes.Sort();
  }
  return(_allowedTypes);
}

// helper to keep track of which types can have which operation done on them
// by default we use the browser document's IsAllowedOn, derived classes
// can override this
bool IdeBrowserDocument::IsAllowedOn(BTAction action, ev_type theType)
{
  if(theType > EV_NOTHING && theType < _evTypeActions.GetCount())
  {
    return(BT_ACTION_IS_ALLOWED(action, _evTypeActions[theType]));
  }
  return(false);
}

// helper to return the bits of what this type can do returns BT_ACTION_NONE if error
BTAction IdeBrowserDocument::GetPermission(ev_type theType)
{
  if(theType > EV_NOTHING && theType < _evTypeActions.GetCount())
  {
    return _evTypeActions[theType];
  }
  return(BT_ACTION_NONE);
}

// it doesn't matter if this view is active, we still need to tell the contents
// that is has changed.
void IdeBrowserDocument::ApplicationLibrariesChanged(PrivacyWrapper<UTL_ApplicationLibrary> alo, bool updateEditor)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( !UnisonCanAccessSharedMemory()  || !tryShmLock ) // is the semaphore avaliable?
  {
    return;
  }

  // update the cached values for existing alo's
  globalAppLibCache.Refresh(true);

  wxList::compatibility_iterator node = m_documentViews.GetFirst();
  while(node && alo)
  {
    ewView *view = (ewView *)node->GetData();
    if(view && view->IsKindOf(CLASSINFO(BrowserView)))
    {
      BrowserView * bview = (BrowserView*)view;
      bview->ApplicationLibrariesChanged(alo);
    }
    node = node->GetNext();
  }
  if(updateEditor && alo)
  {
      wxString name = alo->GetName();
      AppLibDocument * alibDoc = (AppLibDocument *)GetDocumentManager()->FindDocument(name, ewDOCVIEW_OBJECT );
      if(alibDoc)
      {
        alibDoc->UpdateAllViews (NULL, NULL);
      }
  }
  UpdateAppLibDatabasesAndDocs();
}

void IdeBrowserDocument::UpdateAppLibDatabasesAndDocs()
{
    // rememeber that we need the semaphore before calling GenerateDatabase.
    // generate list of files in the application libraries and store in a file for use
    // by ctags and cscope
    ApplicationFileDatabase db0(ApplicationFileDatabase::AllFilesCache);
    db0.GenerateDatabase();
    ApplicationFileDatabase db1(ApplicationFileDatabase::ApplicationFilesCache);
    db1.GenerateDatabase();

    //125883 big hammer update, this will need to become focused later.
    //see similar code in /vobs/ui/ide_wx/AppLibEditor.cpp
    IdeCscopeDocument *cscopeme = (IdeCscopeDocument *)GetDocumentManager()->FindDocument("Cscope", ewDOCVIEW_SERVICE );
    if (cscopeme)
    {
	cscopeme->ApplicationLibrariesChanged();  // rebuild the cscope database
    }
    IdeCtagsDocument *ctags = (IdeCtagsDocument *)GetDocumentManager()->FindDocument("Ctags", ewDOCVIEW_SERVICE );
    if (ctags)
    {
	ctags->UpdateAllViews();
    }
}
IdeBrowserDocument::~IdeBrowserDocument()
{
  m_checkIfNeedRecompilationChanged->Stop();
  delete m_checkIfNeedRecompilationChanged;
}

// We aren't going to track changes to secure (non-visible) AppLibs...they shouldn't 
// be editable/compilable anyway. Also, rebuilt the tags on changes so we don't
// show funcs/vars after closing remote debug and hiding libs.
void IdeBrowserDocument::UpdateAppLibCache()
{
  ewBaseSymbolArray nowHiddenArray, nowVisibleArray;
  globalAppLibCache.CopyBaseSymbolArray(nowHiddenArray, false);
  std::vector<BaseSymbol*> objList = GetVisibleObjectPointers(EV_APPL_LIB);
  for (auto it = objList.begin(); it != objList.end(); ++it)
  {
    int foundAt = ewBaseSymbolIndex(nowHiddenArray, *it);
    if (foundAt != wxNOT_FOUND)
      nowHiddenArray.RemoveAt(foundAt);
    else
      nowVisibleArray.Add(*it);
  }
  if (nowHiddenArray.GetCount() > 0 || nowVisibleArray.GetCount() > 0)
  {
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if( UnisonCanAccessSharedMemory()  &&  tryShmLock ) // is the semaphore avaliable?
    {
      for (int i = 0; i < nowHiddenArray.GetCount(); ++i)
      {
        globalAppLibCache.RemoveLibraryStatus(nowHiddenArray[i]);
      }
      for (int i = 0; i < nowVisibleArray.GetCount(); ++i)
      {
        globalAppLibCache.AddLibraryStatus(nowVisibleArray[i]);
      }
      UpdateAppLibDatabasesAndDocs();
    }
  }
}

bool IdeBrowserDocument::OnClientMessage(void* client_obj_ptr, int16 message1, int16 message2,
                                         int16 message3, int16 message4, int16 message5)
{
  if(GetDocumentManager()->GetEwdvDebug() & EWDV_DEBUG_08)
  {
    wxLogMessage(wxT("IdeBrowserDocument::OnClientMessage() message1 = %d %s message2 = %d sem = %d message3 = %d message4 = %d message5 = %d"),
               message1, EV_Name_ev_action(message1), message2, SharedMemory::Locked(), message3, message4, message5);
  }
  BaseSymbol * objPtr = (BaseSymbol *)client_obj_ptr;
  bool wasHandled = false;
  IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( !UnisonCanAccessSharedMemory()  ||  !tryShmLock ) // is the semaphore avaliable?
  {
    if(frame)frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
    else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
    return(false);
  }


  // 135783 2011-08-02 MEM Need to be able to see that this message is an ev_type message.
  // EV_TEST_PROG messages are handled differently
  if(message1 != EV_TEST_PROG && ewIsEvType((ev_type)message1))
  {
    // RemoveEnvisionObject(objPtr, BT_ACTION_DELETE, true);
    wxList::compatibility_iterator node = m_documentViews.GetFirst();
    while(node)
    {
      BrowserView *view = (BrowserView *)node->GetData();
      view->RenameObject(objPtr);
      node = node->GetNext();
    }
    wasHandled = true;
  }
  else
  {
    switch(message1)
    {
      case EV_GLOBAL_REFRESH:
        UpdateAppLibCache(); // Security refresh can cause AppLib data to become hidden
        break;
      case EV_RENAME:
        {
          wasHandled = true;
        }
        break;
      case EV_DISPLAY_SITE_CHANGE : // multisite work
        {
          UpdateDependentColumns(ideBV_PATHS);
          wasHandled = true;
        }
        break;
      case EV_END_SAVE_TP:
        {
           // do flush and rebuild here.... paths will need to be re-computed etc.
           UpdateDependentColumns(ideBV_PATHS);
           UpdateAppLibStates();
        }
        break;
      case EV_TEST_PROG:
        {
          switch(message2)
          {

            case EV_TP_NT_SHOW_STATE:
              {
                // this is a message combination. First, the EV_TP_SAVING is received.
                // however, we have to wait until the ending EV_TP_READY is received before flushing
                if(message3 == EV_TP_SAVING)
                {
                  m_tp_saving_received = true;
                }
                if(message3 == EV_TP_READY)
                {
                  if(m_tp_saving_received)
                  {
                    // do flush and rebuild here.... paths will need to be re-computed etc.
                    UpdateDependentColumns(ideBV_PATHS);
                    m_tp_saving_received = false;
                  }
                }
              }
              wasHandled = true;
              break;


          case EV_TP_NT_ENDLIBCOMPILE:
             {
               // 144566 MEM 09-17-2012 Per Diana S. the only objects being created/destroyed/renamed are the exec objectes.
               // currently, the TestTool doesn't hold pointers to the exec objects so we don't need to do anything in the
               // Browsers.
              wasHandled = true;
            }
            break;
          // 144500 vsargsya 2012-03-29
    		  case  EV_RENAME:
            if ( IsInBrowser( objPtr ) )
    			  {
    				  RenameObject(objPtr);
    				  wasHandled = true;
    				  break;
    			  }

            case EV_TP_NT_ENDBATCH:  // 146032 04-15-2013 MEM now that the bunches are done...
              {
                // 140515 MEM 2012-02-17 otherwise, select it will be NONE and this is
                // being created by THIS tool in THIS browser AND we were configured to
                // respond, then invoke the editor if configured to do so
                IdeApplication * ideApp = dynamic_cast<IdeApplication*>(wxTheApp);
                if(ideApp && ideApp->GetCreatedBaseSymbol() != NULL)
                {
                  AddEnvisionObject(ideApp->GetCreatedBaseSymbol());
                }
                else
                {
                  GetDocumentManager()->QuitDocuments(); // quit all invalid object documents.
                  {
                    //  objPtr will NOT be valid, so don't use it directly
                    if(GetDocumentManager()->GetEwdvDebug() & EWDV_DEBUG_08)
                    {
                      wxLogMessage(wxT("%s::OnClientMessage Delete object 0x%08tX"), "IdeBrowserDocument", (uintptr_t)objPtr);
                    }

                    // RemoveEnvisionObject(objPtr, BT_ACTION_DELETE, true);
                    wxList::compatibility_iterator node = m_documentViews.GetFirst();
                    while(node)
                    {
                      BrowserView *view = (BrowserView *)node->GetData();
                      view->FillTree();
                      node = node->GetNext();
                    }

                  }
                }
                wasHandled = true;
              }
              break;
          }
        }
        break;
      case EV_DISCONNECT:
  	    if (message2 ==EV_BEGIN_ACTIONS )
  	    {
          UnisonSetOverlay(true);
        }
        else if (message2 == EV_END_ACTIONS ) // suppose to reanimate object zapped via overlay
        {
          UnisonSetOverlay(false);
        }
        break;
    }
  }
  return(wasHandled); // the browser doesn't deal directly with these events.It just freshes up
}

bool IdeBrowserDocument::OnOpenDocument(const wxString& filename)
{
  //get number of views ... is it 1? YES!
  wxList views = GetViews();

  // and if it is, can we drop in the new ones here?
  // lets try it!
  ewView *bview = NULL;
  wxClassInfo *bviewClassInfo = CLASSINFO(IdeObjectsView);
  if(bviewClassInfo)
  {
    bview = (ewView *)bviewClassInfo->CreateObject();
    if(bview)
    {
      bview->SetDocument(this);
      if(bview->OnCreate(this, 0))
        AddView(bview);
    }
  }

  SetFilename(filename, true);
  Modify(false);
  SavedYet(true); // fix docview save chain

  // UpdateAllViews();
  return(true);
}


bool IdeBrowserDocument::OnSaveDocument(const wxString& )
{
  Modify(false);
  return(true);
}

bool IdeBrowserDocument::IsModified(void) const { return(false);} // always
void IdeBrowserDocument::Modify(bool) {}

void IdeBrowserDocument::AddEnvisionObject(BaseSymbol* bs, BTSelection selectIt )
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(bs && tryShmLock)
  {
    // 143919 MEM 2012-08-07 Figure out that we don't support this object sooner than later
    if(!BT_ACTION_HAS_VIEW(GetPermission(bs->GetType())))
    {
      return;
    }

    // 143919 MEM 2012-08-07 We do not show the temporary objects
    if(ewIsATestGroup(bs))
    {
        EVO_SharedFlowNode *sharedFlowNode = (EVO_SharedFlowNode *)bs;
        if (sharedFlowNode->IsTempObj()) return;
    }

    if(bs->GetType() == EV_APPL_LIB)
    {
      UTL_ApplicationLibrary * alo = (UTL_ApplicationLibrary*)bs;
      globalAppLibCache.AddLibraryStatus(alo);
    }

  wxList::compatibility_iterator node = m_documentViews.GetFirst();
  while(node)
  {
    BrowserView *view = (BrowserView *)node->GetData();

      // 144566 MEM 2012-09-18 Fixed the screwed up logic. we only want to do this IFF this is the
      // files view AND the object lives in an exteranl reference
      // SPR 156146
      // in case of nested external references bs->GetExternalRef() is NULL for nested reference
      // and BasedSymbol type should be checked
      ev_type bsType = ewGetType(bs);
      if( view && view->IsKindOf(CLASSINFO(IdeFilesView)) && bsType == EV_EXTERNAL_REF)
      {
        // 143919 MEM 2012-08-07 We're doing a full filltree here because I don't know where to put the
        // new object if it belongs in some external reference. Do the FillTree.
        view->FillTree();

        // 144566 MEM 2012-09-18 Do the best we can to open this object
        IdeApplication * ideApp = dynamic_cast<IdeApplication*>(wxTheApp);
        if(ideApp && ideApp->GetCreatedBaseSymbol() == bs)
        {
          ideApp->SetCreatedBaseSymbol(NULL);
          if(view->isAutoLaunch(view->hasInternalEditor(bs)))
          {
            ExamineObject(bs, NULL);
          }
        }
      }
      else if(view)
      {
        // 143919 MEM 2012-08-07 if this is the objects view or if this is a program object
        // then AddEnvisionObject will still work.
    view->AddEnvisionObject(bs, selectIt);
    view->UpdateDependentColumns(ideBV_OBJECT_USAGE);
      }
    node = node->GetNext();
    }
  }
}

void IdeBrowserDocument::UpdateDependentColumns(unsigned int what)
{
  wxList::compatibility_iterator node = m_documentViews.GetFirst();
  while(node)
  {
    BrowserView *view = (BrowserView *)node->GetData();
    view->UpdateDependentColumns(what);
    node = node->GetNext();
  }
}

// iterates through both views to update the stored app lib ids to
// match the current state of the globalAppLibCache
void IdeBrowserDocument::UpdateAppLibStates()
{
  wxList::compatibility_iterator node = m_documentViews.GetFirst();
  while(node)
  {
    BrowserView *view = (BrowserView *)node->GetData();
    view->UpdateAppLibStates();
    node = node->GetNext();
  }
}

void IdeBrowserDocument::RemoveEnvisionObject(BaseSymbol* bs, unsigned int action, bool forceDelete)
{
  globalAppLibCache.RemoveLibraryStatus(bs);

  wxList::compatibility_iterator node = m_documentViews.GetFirst();
  while(node)
  {
    BrowserView *view = (BrowserView *)node->GetData();
    view->RemoveEnvisionObject(bs, action, forceDelete);
    view->UpdateDependentColumns(ideBV_OBJECT_USAGE);
    node = node->GetNext();
  }
}

void IdeBrowserDocument::RemoveEnvisionObject(ewBaseSymbolArray& bs_array, unsigned int action, bool forceDelete)
{
  for(int ii = 0; ii < bs_array.GetCount(); ii++)
   {
     BaseSymbol* bs = bs_array[ii];
     globalAppLibCache.RemoveLibraryStatus(bs);
  }

  wxList::compatibility_iterator node = m_documentViews.GetFirst();
  while(node)
  {
    BrowserView *view = (BrowserView *)node->GetData();
    for(int ii = 0; ii < bs_array.GetCount(); ii++)
    {
      BaseSymbol* bs = bs_array[ii];
      view->RemoveEnvisionObject(bs, action, forceDelete);
    }
    view->UpdateDependentColumns(ideBV_OBJECT_USAGE);
    node = node->GetNext();
  }
}


void IdeBrowserDocument::RenameObject(BaseSymbol*bs)
{
  if(bs == NULL){return;}

  wxList::compatibility_iterator node = m_documentViews.GetFirst();
  while(node)
  {
   BrowserView *view = (BrowserView *)node->GetData();
   view->RenameObject(bs);
   node = node->GetNext();
  }
}

// 144500 vsargsya 2012-03-29
bool IdeBrowserDocument::IsInBrowser(BaseSymbol* bs)
{
	for (wxList::compatibility_iterator node = m_documentViews.GetFirst(); node; node = node->GetNext())
    if (((BrowserView *)node->GetData())->IsInBrowser(bs))
      return true;

	return false;
}

