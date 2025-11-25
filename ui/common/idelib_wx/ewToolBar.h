/////////////////////////////////////////////////////////////////////////////
// Name:        ewToolBar.h
// Purpose:     wxToolBar with get pisition ID capability
// Author:      Val Greene
// Copyright:   (c) Val Greene
// Licence:     wxWindows license
/////////////////////////////////////////////////////////////////////////////

#ifndef EWTOOLBAR_HXX
#define EWTOOLBAR_HXX 

#ifndef _WX_TOOLBAR_H_BASE_
#include "wx/toolbar.h"
#endif
#include <wx/aui/aui.h>

class WXDLLIMPEXP_CORE ewToolBar : public wxAuiToolBar 
{

 public:
#ifdef UNUSED_IDE_LIB_CODE
  ewToolBar(wxWindow *parent);
#endif // UNUSED_IDE_LIB_CODE
  
  ewToolBar( wxWindow *parent,
	     wxWindowID id,
	     const wxPoint& pos = wxDefaultPosition,
	     const wxSize& size = wxDefaultSize,
	     signed int style = wxTB_HORIZONTAL,
	     const wxString& name = wxToolBarNameStr );
  
  virtual ~ewToolBar();


#ifdef UNUSED_IDE_LIB_CODE
  bool IsButton(wxAuiToolBarItem& item) const ;
#endif // UNUSED_IDE_LIB_CODE
  bool IsControl(wxAuiToolBarItem& item) const;
#ifdef UNUSED_IDE_LIB_CODE
  bool IsSeparator(wxAuiToolBarItem& item) const;
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
  int GetStyle(wxAuiToolBarItem& item) const;
#endif // UNUSED_IDE_LIB_CODE

  wxControl * GetControl(wxAuiToolBarItem& item) const;
  
  int GetPositionID ( int position );
  
};


#endif // EWTOOLBAR_HXX 

