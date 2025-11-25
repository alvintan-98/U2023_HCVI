/*
** Copyright (C) LTXC 2012
**               ALL RIGHTS RESERVED
** Author: Mylene Marquez
** Module: GeneratedFinders.cpp
** Created: July 18, 2012
*/


 
#ifndef GEN_FINDERS_H
#include <GeneratedFinders.h>
#endif
#ifndef _WX_FILEDLG_H_BASE
#include <wx/filedlg.h>
#endif
#ifndef EWOBJECTFINDER_H
#include <ewObjectFinder.h>
#endif
#ifndef MULTILINETEXTDIALOG_H
#include <MultilineTextDialog.h>
#endif

#include <ev_motif_common.hxx>
#include <TIPattern.hxx>
#ifndef LTX_CONTROLS_HXX
#include <ltxControls.h>
#endif
#ifndef UNISON_FRAMEWORK_H
#include <UnisonFramework.h>
#endif


#include <wx/arrimpl.cpp> // this is a magic incantation which must be done!
WX_DEFINE_OBJARRAY(ListCtrlArray);
#define GENERATED_FINDER_HEIGHT 400
#define GENERATED_FINDER_WIDTH 250


IMPLEMENT_CLASS ( GeneratedFinder, wxDialog )
  
BEGIN_EVENT_TABLE(GeneratedFinder, wxDialog )
END_EVENT_TABLE()


GeneratedFinder::GeneratedFinder(wxWindow *parent, int theId, FinderContext * finderContext)
:wxDialog(parent, theId, wxT("GeneratedFinder"), wxDefaultPosition, wxSize(510,GENERATED_FINDER_HEIGHT), wxDEFAULT_DIALOG_STYLE|wxRESIZE_BORDER),
  m_is_inited(false),m_selection_title(NULL), m_caption_text(NULL), m_selection_text(NULL), bIgnoreFillRequest(false)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( finderContext == NULL || !finderContext->IsValid() || !UnisonCanAccessSharedMemory() || !tryShmLock ) // is the semaphore avaliable?
  {
    return;
  }

  if(finderContext->ShowsRequiresTestObject())
  {
    return; // Finder Requires a Test Object which it doesn't have and Errortool has popped up. 
            // nothing more to do here
  }

  // hook up the connection to the object and get the initial settings for the finder's widgets
  _finderContext = finderContext;
  wxString title = finderContext->GetTitle();
  wxString caption = finderContext->GetCaption();
  int numberOfLists = finderContext->GetNumberOfLists();

  wxString selectedTitle = finderContext->GetSelectedTitle();
  wxString selectedString = finderContext->GetSelectedString();

  wxArrayString listTitles;
  wxArrayInt listAttributes;
  ExprFinderMetaData *finderMetaData = finderContext->GetMetaData();
  if(finderMetaData)
  {
    for(int ii = 0; ii < numberOfLists; ii++)
    {
      listTitles.Add(finderMetaData->GetListTitle(ii));
      listAttributes.Add(finderContext->GetAttributes(ii));
    }
  }

  // update the title with real data
  if(!title.IsEmpty())
  {
    SetTitle(title);
  }

  // build our guibuilder string based on the data from the object
  wxString gbfString = "V{";  	

  // create the main caption
  if(!caption.IsEmpty())
  {
    gbfString += "\'";
    gbfString += caption;
    gbfString += "\'+:m_caption_text  ";
  }

  // Now add the lists
  wxArrayString controlNames;
  if(numberOfLists > 0)
  {
    gbfString +=   "H{  ";
    for(int ii = 0; ii < numberOfLists; ii++)
    {
      wxString name = wxString::Format("generatedList%d", ii);

      int attribute = listAttributes[ii];
      int style = wxLC_REPORT | wxLC_NO_HEADER | wxHSCROLL | wxVSCROLL | wxBORDER_SUNKEN;
      if(attribute & ExprFinderMetaData::SINGLE_SELECTION)
      {
        style |= wxLC_SINGLE_SEL;
      }
  
       // not setup to do the MULTI_COLUMN yet

      wxListCtrl * listPtr = new wxListCtrl ( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, 
                                              style,wxDefaultValidator, name.c_str() ); 

      listPtr->Connect(listPtr->GetId(), wxEVT_COMMAND_LIST_ITEM_SELECTED, 
                                 wxListEventHandler (GeneratedFinder::OnListSelect), NULL, this );
      listPtr->Connect(listPtr->GetId(), wxEVT_COMMAND_LIST_ITEM_DESELECTED, 
                                  wxListEventHandler (GeneratedFinder::OnListDeselect), NULL, this );
      listPtr->Connect(listPtr->GetId(), wxEVT_COMMAND_LIST_ITEM_ACTIVATED, 
                                   wxListEventHandler (GeneratedFinder::OnListActivated), NULL, this );
      listPtr->Connect(listPtr->GetId(), wxEVT_SIZE, 
                                    wxSizeEventHandler (GeneratedFinder::OnSize), NULL, this );

      listPtr->ClearAll();
      listPtr->InsertColumn(0, name);
      listPtr->SetColumnWidth(0, 200);
      resizeColumn(listPtr);

      m_list_ctrl.Add(listPtr);
      gbfString +=  wxString::Format("V{ '%s'< $%d+,2:%s }+,1",listTitles[ii].IsEmpty() ? " ": listTitles[ii].c_str(), ii+1,  name.c_str());
    }
    gbfString +=   " }+,5 "; 
  }


  if(!selectedTitle.IsEmpty())
  {
    gbfString += wxString::Format("'%s'+:m_selection_title", selectedTitle.c_str());
    gbfString += "[------------------------------]+:m_selection_text ";
  }

  gbfString += "      <hdiv>.2tb+                                    "
        "       H{                                                           "
        "			G(1,2){[_CANCEL_]:m_cancelButton [_OK_]:m_okButton}            "
        "        }}                                                          ";

  wxGuiBuilder gbf(gbfString.c_str());  

  if(numberOfLists > 0)
   {
     for(int ii = 0; ii < numberOfLists; ii++)
     {
       gbf << wxGbWindowStub( ii+1, m_list_ctrl[ii] );  // Subsitute in the specObjects List 
     }
  }

  if(!selectedTitle.IsEmpty())
  {
    gbf << wxGbStaticText(wxT("m_selection_title"), &m_selection_title, wxID_ANY);
    gbf << wxGbTextCtrl(wxT("m_selection_text"), &m_selection_text, wxID_ANY);
  }

  if(!caption.IsEmpty())
   {
     gbf << wxGbStaticText(wxT("m_caption_text"), &m_caption_text, wxID_ANY);
   }

  if( !gbf.Build(this, wxID_ANY))// make the dialog appear, if built inproperly
    return;

  SetSizer( gbf.GetSizer()); // install sizer into dialog box at declared dialog box size
  SetSize(wxSize(GENERATED_FINDER_WIDTH*numberOfLists, GENERATED_FINDER_HEIGHT));

  Centre(); // centers the dialog box on the display.
  m_is_inited = true;

  // fill the lists here
   Expr * ee = finderContext->GetCellExpr();
   for(int ii = 0; ii < numberOfLists; ii++)
   {
     wxArrayInt selectedEntries;
     FillList(_finderContext->GetListEntries(ii, ee), ii, selectedEntries);
     HighlightSelectedItems(ii, selectedEntries);
   }

   if(m_selection_text)
   {
     wxString selectedString = _finderContext->GetSelectedString();
     m_selection_text->ChangeValue(selectedString);
   }
}

void GeneratedFinder::OnListActivated(wxListEvent& event)
{
  // just tell the dialog to close, nothing else needs to be done here
   EndModal(wxID_OK);
}

wxString GeneratedFinder::ConvertForInput()
{
  if(IsValid())
  {
    ExprFinderMetaData* finderMetaData = NULL;
    if(_finderContext)
    {
      finderMetaData = _finderContext->GetMetaData();
      if(finderMetaData)
      { 
        wxString selectionText;
        if(m_selection_text)
        {
          // get the string from our text widget
          selectionText = m_selection_text->GetValue();
        }
        else
        {
          // some finders don't have the selection text widget so get it from the tool
          selectionText = finderMetaData->GetSelectedString();
        }

        // add the double quotes if the objects needs it that way
        if(finderMetaData->ValueNeedsQuotes())
        {
          return(wxString::Format(wxT("\'%s\'"),
                                  selectionText.IsEmpty()? wxEmptyString:selectionText.c_str())); 
        }
        else
        {
          // otherwise get the converted string from the object
          return  finderMetaData->ConvertSelectedForSetValue();
        }
      }
    }
  }
  return(wxEmptyString);
}

void GeneratedFinder::HighlightSelectedItems(int which_list, wxArrayInt& selectedEntries)
{
  if( which_list >= 0 && which_list < m_list_ctrl.GetCount())
   {
    wxListCtrl * listPtr = m_list_ctrl[which_list];

    if(listPtr)
     {
      // disconnecting because we don't want the setting messages to come through to us
      listPtr->Disconnect(listPtr->GetId(), wxEVT_COMMAND_LIST_ITEM_SELECTED, 
                                 wxListEventHandler (GeneratedFinder::OnListSelect), NULL, this );
      listPtr->Disconnect(listPtr->GetId(), wxEVT_COMMAND_LIST_ITEM_DESELECTED, 
                                  wxListEventHandler (GeneratedFinder::OnListDeselect), NULL, this );
      listPtr->Disconnect(listPtr->GetId(), wxEVT_COMMAND_LIST_ITEM_ACTIVATED, 
                                   wxListEventHandler (GeneratedFinder::OnListActivated), NULL, this );
       for(int ii = 0; ii < selectedEntries.GetCount(); ii++)
       {
         signed int item = selectedEntries[ii];
         int mask = wxLIST_STATE_FOCUSED | wxLIST_STATE_SELECTED;
         int state = wxLIST_STATE_FOCUSED | wxLIST_STATE_SELECTED;
         listPtr->SetItemState(item, state, mask);
         listPtr->EnsureVisible(item);
       }

       // connect them back up now that we're done
       listPtr->Connect(listPtr->GetId(), wxEVT_COMMAND_LIST_ITEM_SELECTED, 
                                  wxListEventHandler (GeneratedFinder::OnListSelect), NULL, this );
       listPtr->Connect(listPtr->GetId(), wxEVT_COMMAND_LIST_ITEM_DESELECTED, 
                                   wxListEventHandler (GeneratedFinder::OnListDeselect), NULL, this );
       listPtr->Connect(listPtr->GetId(), wxEVT_COMMAND_LIST_ITEM_ACTIVATED, 
                                    wxListEventHandler (GeneratedFinder::OnListActivated), NULL, this );
     }

  }
}

void GeneratedFinder::FillList(ExprFinderListEntryArray* list_data, int which_list, wxArrayInt& selectedEntries)
{
  // Note that we don't check list_data yet. We need to delete the current contents and then write the new stuff.
  // if there is no new stuff (i.e., list_data is NULL, we should have an empty list.
  if(which_list >= 0 && which_list < m_list_ctrl.GetCount())
  {
    wxListCtrl * listPtr = m_list_ctrl[which_list];
    if(listPtr)
    {
      wxListItem listItem;
      listPtr->GetColumn(0, listItem);
      listPtr->ClearAll();
      wxString name = listItem.GetText();
      listPtr->InsertColumn(0, name);
      resizeColumn(listPtr);

      // NOW check that list_data isn't NULL
      if(list_data != NULL)
      {
        for(int ii = 0; ii < list_data->LargestDefined()+1; ii++)
        {
          //(*list_data)[ii]->DebugDump(stderr);
          wxString entryText = (*list_data)[ii]->GetEntry();
          if(!entryText.IsEmpty())
          {
            signed int item = listPtr->InsertItem(ii, entryText);

            // store the selected items for highlighting outside of this call
            if ((*list_data)[ii]->IsSelected())
            {
              selectedEntries.Add(ii);
            }
          }
        }
      }
    }
  }
}

void GeneratedFinder::OnListSelect( wxListEvent& event)
{
  int which_list = wxNOT_FOUND;
  wxListCtrl * listCtrl = NULL;
  for (int ii = 0; ii < m_list_ctrl.GetCount(); ii++)
  {
    if(event.GetId() == m_list_ctrl[ii]->GetId())
    {
      listCtrl = m_list_ctrl[ii];
      which_list = ii;
    }
  }
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(_finderContext == NULL || !_finderContext->IsValid() || !UnisonCanAccessSharedMemory() || !tryShmLock ) // is the semaphore avaliable?
   {
     return;
   }


  if(listCtrl && event.GetEventType() == wxEVT_COMMAND_LIST_ITEM_SELECTED && which_list != wxNOT_FOUND)
  { 
    // send the selection down to the object but only if we haven't already come into this handler
    if (!bIgnoreFillRequest)
    {
      wxArrayInt selectedIndices = getSelectedFromList(listCtrl);
      _finderContext->SetSelected(which_list, selectedIndices);
    }

    // this is where we handle the result of the user click something in the target list
    Expr * ee = _finderContext->GetCellExpr();
    ExprFinderMetaData *finderMetaData = _finderContext->GetMetaData();
    if(finderMetaData)
    {
      wxArrayInt selectedEntries;

      // fill all those to the left
      for(int ii = which_list+1; ii < m_list_ctrl.GetCount(); ii++)
      {
        selectedEntries.Empty();
        FillList(_finderContext->GetListEntries(ii, ee), ii, selectedEntries);
        HighlightSelectedItems(ii, selectedEntries);
      }

      if(m_selection_text)
      {
        wxString selectedString = _finderContext->GetSelectedString();
        m_selection_text->ChangeValue(selectedString);
      }
    }
  }
}


void GeneratedFinder::resizeColumn(wxListCtrl *listCtrl)
{
  if(listCtrl)
   {
     int  used_width = listCtrl->GetSize().GetWidth();
     int scroll_bar = (listCtrl->GetCountPerPage() >= listCtrl->GetItemCount()) ? 2 : 16;
     listCtrl->SetColumnWidth(0, used_width-scroll_bar);
   }
}

void GeneratedFinder::OnSize(wxSizeEvent& event)
{
  //int which_list = wxNOT_FOUND;
  wxListCtrl * listCtrl = NULL;
  for (int ii = 0; ii < m_list_ctrl.GetCount(); ii++)
  {
    if(event.GetId() == m_list_ctrl[ii]->GetId())
    {
      listCtrl = m_list_ctrl[ii];
      //which_list = ii;
    }
  }
  if(listCtrl)
  {
    resizeColumn(listCtrl);
  }
  
  // don't let the others do their thing...
  event.Skip();
}

void GeneratedFinder::debugEntries(int which_list)
{
  fprintf(stderr,  "          debugEntries for list %d\n", which_list);
  Expr * ee = _finderContext->GetCellExpr();
  ExprFinderMetaData *finderMetaData = _finderContext->GetMetaData();
  if(finderMetaData)
  {
    ExprFinderListEntryArray* list_data = _finderContext->GetListEntries(which_list, ee);
    for(int ii = 0; ii < list_data->LargestDefined()+1; ii++)
    {
      wxString entry = (*list_data)[ii]->GetEntry();
      bool bIsSelected = (*list_data)[ii]->IsSelected();

      fprintf(stderr, "          entry %d, %s %s\n", ii, entry.c_str(), bIsSelected?"Selected": "Not Selected");
    }
  }
}


void GeneratedFinder::DebugDump()
{
  fprintf(stderr, "Generated Finder - %s inited  FinderContext (%p)\n", m_is_inited? "IS" : "is NOT", _finderContext);
  fprintf(stderr, "  Has %zd lists:\n", m_list_ctrl.GetCount());
  for (int ii = 0; ii < m_list_ctrl.GetCount(); ii++)
  {
    debugEntries(ii);
  }
  fprintf(stderr, "  Has m_selection_title (%p)\n", m_selection_title);
  fprintf(stderr, "  Has m_selection_text (%p)\n", m_selection_text);
  fprintf(stderr, "  Has m_caption_text (%p)\n",m_caption_text);
}

void GeneratedFinder::OnListDeselect( wxListEvent& event)
{
  int which_list = wxNOT_FOUND;
  wxListCtrl * listCtrl = NULL;
  for (int ii = 0; ii < m_list_ctrl.GetCount(); ii++)
  {
    if(event.GetId() == m_list_ctrl[ii]->GetId())
    {
      listCtrl = m_list_ctrl[ii];
      which_list = ii;
    }
  }
  if(_finderContext && listCtrl && event.IsSelection() && which_list != wxNOT_FOUND)
  { 
    wxArrayInt selectedIndices = getSelectedFromList(listCtrl);
    _finderContext->SetSelected(which_list, selectedIndices);

    Expr * ee = _finderContext->GetCellExpr();
    ExprFinderMetaData *finderMetaData = _finderContext->GetMetaData();
    if(finderMetaData)
    {
      // first fill in the list that is being manipulated by the user
      wxArrayInt selectedEntries;
      FillList(_finderContext->GetListEntries(which_list, ee), which_list, selectedEntries);

      // fill all those to the left based upon what the user did in the above list
      for(int ii = which_list+1; ii < m_list_ctrl.GetCount(); ii++)
      {
        selectedEntries.Empty();
        FillList(_finderContext->GetListEntries(ii, ee), ii, selectedEntries);
      }

      // update the selection text widget if there is one
      if(m_selection_text)
      {
        wxString selectedString = _finderContext->GetSelectedString();
        m_selection_text->ChangeValue(selectedString);
      }
    }
  }
}

// returns what the list widget thinks is selected
wxArrayInt GeneratedFinder::getSelectedFromList(wxListCtrl * listCtrl) 
{
  wxArrayInt selectedIndices;
  if(listCtrl)
  {
    int num_selected = listCtrl->GetSelectedItemCount();
    signed int item = -1;
    for(int sel = 0; sel < num_selected; sel++)
    {
      item = listCtrl->GetNextItem(item, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
      if(item != wxNOT_FOUND)
      {
        selectedIndices.Add(item); 
      }
    }
  }
  return selectedIndices;
}

/////////////////////////////////////  FinderContext ///////////////////////////////////////////////

// returns the title string from the object
wxString FinderContext::GetTitle()
{
  if(_finderMetaData)
  {
    return _finderMetaData->GetTitle();
  }
  return wxEmptyString;
}

// returns the caption string from the object
wxString FinderContext::GetCaption()
{
  if(_finderMetaData)
  {
    return _finderMetaData->GetCaption();
  }
  return wxEmptyString;
}
// returns an array of list entries from the object or NULL
ExprFinderListEntryArray* FinderContext::GetListEntries(int which, Expr *expr)
{
  if(_finderMetaData)
  {
    return _finderMetaData->GetListEntries(which, expr);
  }
  return NULL;
}

// returns the number of lists the object thinks this finder has
int FinderContext::GetNumberOfLists()
{
  if(_finderMetaData)
  {
    return _finderMetaData->GetNumberOfLists();
  }
  return 0;
}

// returns the title for the selection text widget if the object thinks there is one
wxString FinderContext::GetSelectedTitle()
{
  if(_finderMetaData)
  {
    return _finderMetaData->GetSelectedTitle();
  }
  return wxEmptyString;
}

// returns the selection string from the object
wxString FinderContext::GetSelectedString()
{
  if(_finderMetaData)
  {
    return _finderMetaData->GetSelectedString();
  }
  return wxEmptyString;
}

// returns the converted string for entry into the expression
wxString FinderContext::ConvertSelectedForSetValue()
{
  if(_finderMetaData)
  {
    return _finderMetaData->ConvertSelectedForSetValue();
  }
  return wxEmptyString;
}

// get the attributes for the list indexed by which
int FinderContext::GetAttributes(int which) const
{
  if(_finderMetaData)
   {
     return _finderMetaData->GetAttributes(which);
   }
   return 0;
}

// tell the object what is selected in the list
void FinderContext::SetSelected(int which_list, wxArrayInt& selectedIndices)
{
  if(_finderMetaData && selectedIndices.GetCount())
  {
     int numSelected = selectedIndices.GetCount();
     int *whichEntries = new int[numSelected];
     for(int ii = 0; ii < numSelected; ii++)
     {
       whichEntries[ii] = selectedIndices[ii];
     }

    _finderMetaData->SetSelected(which_list, whichEntries, numSelected); 

  }

}

