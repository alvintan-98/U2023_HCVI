/////////////////////////////////////////////////////////////////////////////
// Name:       ewToolBar.hxx
// Purpose:     wxToolBar with get pisition ID capability
// Author:      Val Greene
// Copyright:   (c) Val Greene
// Licence:     wxWindows license
/////////////////////////////////////////////////////////////////////////////

// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifndef WX_PRECOMP
    #include "wx/wx.h"
#endif

#ifndef EWTOOLBAR_HXX
#include "ewToolBar.h"
#endif


#ifdef UNUSED_IDE_LIB_CODE
ewToolBar::ewToolBar(wxWindow *parent) 
: wxAuiToolBar(parent) // make sure we've got a parent
{
}
#endif // UNUSED_IDE_LIB_CODE

ewToolBar::~ewToolBar()
{
}

ewToolBar::ewToolBar( wxWindow *parent,
		      wxWindowID id,
		      const wxPoint& pos,
		      const wxSize& size,
		      signed int style,
		      const wxString& name )
: wxAuiToolBar(parent, id, pos, size, style) 
{
  // wxAuiToolBar doesn't include this in its API. Therefore, we have to make sure
  // we add the name to the control here. Otherwise, we end up with all of the toolbars
  // having the same name which screws up the auimanager's GetPane by name.
  SetName(name);
}

/// NOTE: MEM 2009-03-17 converted to wxAuiToolBar
/// this is the service we needed. I dont know why it wasnt
/// provided, but it was prolly an idealistic one.
int ewToolBar::GetPositionID ( int pos )
{
  wxCHECK_MSG( pos < GetToolCount(), false,
	       _T("invalid position in ewToolBar::GetPositionID ()") );
  wxAuiToolBarItem* barItem = FindToolByIndex(pos);
  if (barItem) 
    return barItem->GetId();

  return -1;
}

#ifdef UNUSED_IDE_LIB_CODE
/// convenience function that wxAuiToolBarItem MEM 2009-03-17 didn't supply
/// returns true if item represents a wxButton, otherwise false
bool ewToolBar::IsButton(wxAuiToolBarItem& item) const 
{
  wxWindow * window = item.GetWindow();
  return window ? window->IsKindOf(CLASSINFO(wxButton)) : false;
}
#endif // UNUSED_IDE_LIB_CODE
/// convenience function that wxAuiToolBarItem MEM 2009-03-17 didn't supply
/// returns true if item represents a wxControl, otherwise false
bool ewToolBar::IsControl(wxAuiToolBarItem& item) const
{
  wxWindow * window = item.GetWindow();
  return window ? window->IsKindOf(CLASSINFO(wxControl)) : false;
}
#ifdef UNUSED_IDE_LIB_CODE
/// convenience function that wxAuiToolBarItem MEM 2009-03-17 didn't supply
/// returns true if item represents a a separator, otherwise false
bool ewToolBar::IsSeparator(wxAuiToolBarItem& item) const
{  
  return item.GetKind() == wxITEM_SEPARATOR;
}
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
/// convenience function that wxAuiToolBarItem MEM 2009-03-17 didn't supply
int ewToolBar::GetStyle(wxAuiToolBarItem& item)  const
{
  return item.GetKind();
}
#endif // UNUSED_IDE_LIB_CODE
/// convenience function that wxAuiToolBarItem MEM 2009-03-17 didn't supply
/// returns a pointer to the window if it is a wxControl, otherwise NULL
wxControl * ewToolBar::GetControl(wxAuiToolBarItem& item) const
{
  if(IsControl(item))
  {
    return (wxControl*) item.GetWindow();
  }
  return NULL;
}


