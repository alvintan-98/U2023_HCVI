/////////////////////////////////////////////////////////////////////////////
// Name:        findHtmlWindow.hxx
// Purpose:     html with find capibility sample
// Author:      JimMarlowe_of_mars@yahoo.com
// Copyright:   (c) JimMarlowe_of_mars
// Licence:     wxWindows license
/////////////////////////////////////////////////////////////////////////////

// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifndef WX_PRECOMP
    #include "wx/wx.h"
#endif

#ifndef findhtmlwindow_hxx
#endif

#ifdef UNUSED_IDE_LIB_CODE
SearchVisitor::SearchVisitor ( const wxHtmlCell *head ) 
  : m_head( head), 
    m_whereami()
{
}

SearchVisitor::~SearchVisitor ()
{
  m_head = NULL;
}

void SearchVisitor::SetSearchStart (const wxHtmlCell *head)
{
  m_head = head;
  m_whereami.set_handle (-1);  // set search locale to be the head of the list.
  m_whereami.set_cell (head);
}

void SearchVisitor::ResetSearch()
{
  m_head = NULL;
  m_whereami.set_handle (-1);  // set search locale to be the head of the list.
  m_whereami.set_cell (NULL);
}

int SearchVisitor::IsSearching(const wxHtmlCell *head )
{
  return (m_head == head);
}

const wxHtmlCell *SearchVisitor::GetSearchResult()
{
  return m_whereami.get_cell();
}

int SearchVisitor::SearchHtml( wxString str, int casesens )
{
  int count = 0, match = 0;
  const wxHtmlCell *cellNext = NULL;
  const wxHtmlCell *cell = NULL;

  int starting_from = m_whereami.get_handle();
  int wildcards = (str.Find('?') >= 0 || str.Find('*') >= 0);
  
  wxBusyCursor wait_for_me;

  wxHtmlContainerCell *walk_container = (wxHtmlContainerCell *)m_head;
  while ( walk_container )
    {
      cell = walk_container->GetFirstChild();
      while ( cell ) // container cells dont often (like never) have text to search.
	{
	  count++;
	  if ( !cell->IsFormattingCell() && count > starting_from ) // its visible
	    {
	      if (casesens)
		{
		  if ( wildcards ) // use wildcards
		    {
		      if ( cell->ConvertToText((wxHtmlSelection*)NULL).Matches( str.c_str()) )
			{
			  m_whereami.set_handle (count);
			  m_whereami.set_cell(cell);
			  return 1;
			}
		    }
		  else 
		    if ( cell->ConvertToText((wxHtmlSelection*)NULL).Find( str.c_str())!= wxNOT_FOUND )
		      {
			m_whereami.set_handle (count);
			m_whereami.set_cell(cell);
			return 1;
		      }
		}
	      else 
		{
		  wxString up1 = cell->ConvertToText((wxHtmlSelection*)NULL);
		  wxString up2 = str;
		  up1.MakeUpper();
		  up2.MakeUpper();
		  if ( wildcards ) // use '?','*' wildcards
		    {
		      if ( up1.Matches(up2) )
			{
			  m_whereami.set_handle (count);
			  m_whereami.set_cell(cell);
			  return 1;
			}
		    }
		  else
		    if ( up1.Find(up2) != wxNOT_FOUND )
		      {
			m_whereami.set_handle (count);
			m_whereami.set_cell(cell);
			return 1;
		      }
		}
	    }
	  cellNext = cell->GetFirstChild();
	  while ( cellNext )
	    {
	      count++;
	      if ( !cellNext->IsFormattingCell() && count > starting_from ) // its visible, and not the last match...
		{
		  if (casesens)
		    {
		      if ( wildcards ) // use  // use '?','*' wildcards
			{
			  if ( cellNext->ConvertToText((wxHtmlSelection*)NULL).Matches( str.c_str()) )
			    {
			      m_whereami.set_handle (count);
			      m_whereami.set_cell(cellNext);
			      return 1;
			    }
			}
		      else
			if (cellNext->ConvertToText((wxHtmlSelection*)NULL).Find(str.c_str())!= wxNOT_FOUND )
			  {
			    m_whereami.set_handle(count);
			    m_whereami.set_cell(cellNext);
			    return 1;
			  }
		    }
		  else
		    {
		      wxString up1 = cellNext->ConvertToText((wxHtmlSelection*)NULL);
		      wxString up2 = str;
		      up1.MakeUpper();
		      up2.MakeUpper();
		      if ( wildcards ) // use wildcards
			{
			  if ( up1.Matches(up2) )
			    {
			      m_whereami.set_handle (count);
			      m_whereami.set_cell(cellNext);
			      return 1;
			    }
			}
		      else
			if ( up1.Find(up2)!= wxNOT_FOUND )
			  {
			    m_whereami.set_handle (count);
			    m_whereami.set_cell(cellNext);
			    return 1;
			  }
		    }
		}
	      cellNext = cellNext->GetNext(); 
	    }
	  cell = cell->GetNext();
	}
      walk_container = (wxHtmlContainerCell *)walk_container->GetNext(); // there is only one...
    }
  return 0;
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
BEGIN_EVENT_TABLE(findHtmlWindow, wxHtmlWindow)
  EVT_SIZE ( findHtmlWindow::OnSize )
END_EVENT_TABLE()
  
findHtmlWindow::findHtmlWindow(wxWindow *parent, 
			       wxWindowID id, 
			       const wxPoint& pos, 
			       const wxSize& size, 
			       long style, 
			       const wxString& name)
  : wxHtmlWindow(parent, id, pos, size , style, name),
    sv() 
{ 
  //Connect( wxEVT_SIZE, wxSizeEventHandler(findHtmlWindow::OnSize)); 
}




// can we get it to just hilight the chars in the string???
// look in wxHtmlWordCell::Draw()
void findHtmlWindow::Hilight (const wxHtmlCell *matchcell )
{
  if (matchcell)
    {
      if ( m_selection ) // clear previous selection
	{
	  wxDELETE(m_selection);
	  m_selection = NULL;
	  Refresh();  // with a major hammer...
	}
      //  delete m_selection;
      m_selection = new wxHtmlSelection();
      m_selection->Set(matchcell, matchcell);
      RefreshRect(wxRect(CalcScrolledPosition(matchcell->GetAbsPos()),
			 wxSize(matchcell->GetWidth(), matchcell->GetHeight())));
    }
}

void findHtmlWindow::ScrollTo (const wxHtmlCell *matchcell )
{
  if(matchcell)
    {
      const wxHtmlCell *cell2 = matchcell;
      int yy = cell2->GetPosY();
      for (yy = 0; cell2 != NULL; cell2 = cell2->GetParent()) yy += cell2->GetPosY();
      Scroll(-1, yy / wxHTML_SCROLL_STEP);
    }
}

void findHtmlWindow::ResetSearch()
{
  sv.ResetSearch();
}

// Im not going to handle backward searching at this time, but will include
// it in the API for future consideration.
int findHtmlWindow::FindString ( wxString str, int casesen, int scroll_hilight )
{
  if ( !sv.IsSearching ( (const wxHtmlCell *) GetInternalRepresentation()) ) // empty or page changed
    sv.SetSearchStart ( (const wxHtmlCell *) GetInternalRepresentation() ); // should it do it when the search word changes?
  int got = sv.SearchHtml ( str, casesen );
  if (scroll_hilight)
    {
      Hilight ( sv.GetSearchResult() );
      ScrollTo ( sv.GetSearchResult() );
    }
  return got;
}

// did this slow down loading noticibly? or 
// was it something else? 
void findHtmlWindow::OnSize( wxSizeEvent& event )
{
  int xx = 0, yy = 0;
  GetViewStart(&xx,&yy);
  
  // said to be needed in wx2.7, but in 2.8.0, is not required.
  // event.Skip();

  Scroll(xx, yy);
}
#endif // UNUSED_IDE_LIB_CODE

