/////////////////////////////////////////////////////////////////////////////
// Name:        IdeFocusCtrls.h
// Purpose:     controls which participate in the ewDocView system
// Author:      Val Greene
// Licence:	wxWindows Licence
/////////////////////////////////////////////////////////////////////////////
 
#ifndef IDEFOCUSCTRLS_H
#define IDEFOCUSCTRLS_H   

#ifndef _WX_AUI_H_
#include <wx/aui/aui.h>
#endif
////#include "virtualdirtreectrl.h" 
#include "wx/log.h"
#include "wx/dirctrl.h"

#ifndef TREELISTCTRL_H
#include "treelistctrl.h"
#endif
#ifndef EWDOCVIEWH 
#include "EWDocView.h"
#endif
#ifndef IDEIDS_H
#include "IdeIds.h"
#endif

#include <wx/treectrl.h>

class IdeFrame;

//// not used ...
/* class FocusDirTree : public wxVirtualDirTreeCtrl  */
/* { */
/*   DECLARE_EVENT_TABLE()  */
/*  public: */
/*   FocusDirTree (wxWindow* parent,  */
/* 		wxWindowID id,  */
/* 		const wxPoint& pos = wxDefaultPosition, */
/* 		const wxSize& size = wxDefaultSize,  */
/* 		long style = wxTR_HAS_BUTTONS | wxTR_FULL_ROW_HIGHLIGHT, */
/* 		const wxValidator& validator = wxDefaultValidator, */
/* 		const wxString& name = "FocusDirTree")  */
/* 	:  wxVirtualDirTreeCtrl ( parent, id, pos, size,style,validator,name ) */
/* 	{ */
/* 	} */
/*   void OnFocusWindow( wxFocusEvent & event);  */
/* }; */

class FocusGenericDirTree : public wxGenericDirCtrl  
{
  DECLARE_EVENT_TABLE() 
  private:
  ewView *m_view; ///< the view the control is associated with.
  public:
  FocusGenericDirTree(ewView *vv, wxWindow* parent, 
		      const wxWindowID id = -1, 
		      const wxString& dir = wxDirDialogDefaultFolderStr, 
		      const wxPoint& pos = wxDefaultPosition,
		      const wxSize& size = wxDefaultSize, 
		      signed int style = +wxDIRCTRL_3D_INTERNAL|wxSUNKEN_BORDER,
		      const wxString& filter = wxEmptyString, 
		      int defaultFilter = 0, 
		      const wxString& name = "FocusGenericDirTree" ) ;
  void OnFocusWindow( wxFocusEvent & event); 
  ewView *GetView() const { return m_view; }
  void OnBeginDrag (wxTreeEvent& event);
  void OnDClick (wxTreeEvent& event);
  bool SaveFile ( const wxString & ) { return false; } // ewDocView stubbed out for now...
};

/// TODO: I don't think this class is needed now that the active workspace has been 
/// implemented.
class FocusTextCtrl : public wxTextCtrl
{
    DECLARE_EVENT_TABLE() 

    ewView * m_view; // needed by SetFocus to tell document manager make this veiw
                     // active, NOTE: this could be NULL as it might not belong
  public:
  FocusTextCtrl(wxWindow* parent, wxWindowID id,
		const wxString& value = "", 
		const wxPoint& pos = wxDefaultPosition, 
		const wxSize& size = wxDefaultSize, 
		signed int style = 0, 
		const wxValidator& validator = wxDefaultValidator, 
		const wxString& name =  "FocusTextCtrl",
        bool useFixedWidthFont = false );     
  void SetView(ewView* view) {m_view = view;}
 // void SetFocus();
};


/**  
     ewDocView view for a directory browser
*/


class IdeDirectoryView : public ewView
{
  DECLARE_DYNAMIC_CLASS(IdeDirectoryView)
private:
  wxWindow  *m_frame; ///< pointer to the parent wxWindow object
  FocusGenericDirTree *m_editor; ///< pointer to the FocusGenericDirTree 
      
 public:  
  IdeDirectoryView(): ewView(), m_frame(NULL), m_editor(NULL) { }  
  ~IdeDirectoryView() { m_frame = NULL; m_editor = NULL; } 
  FocusGenericDirTree *GetEditor() const { return m_editor; }
  virtual void OnDraw(wxDC*) { }
  bool OnCreate(ewDocument *doc, signed int flags);
  bool OnClose(bool deleteWindow = true);
};

class IdeDirectoryDocument: public ewDocument
{
   DECLARE_DYNAMIC_CLASS(IdeDirectoryDocument)
 private:
  
 public:
  IdeDirectoryDocument() {}
  ~IdeDirectoryDocument() {}
  wxSTD ostream& SaveObject(wxSTD ostream& stream);
  wxSTD istream& LoadObject(wxSTD istream& stream);
  virtual bool OnSaveDocument(const wxString& filename);
  virtual bool OnOpenDocument(const wxString& filename);
  virtual bool IsModified(void) const;
  virtual void Modify(bool mod);
};

// MEM 2009-04-17 125276 removed IdeProjectView b/c we're not doing the IdeProject model

#endif
