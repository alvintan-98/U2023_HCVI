/////////////////////////////////////////////////////////////////////////////
// Name:        IdeStcEditor.h
// Purpose:     html (findHtmlWindow) viewing component
// Author:      Val Greene
// Licence:	wxWindows Licence
/////////////////////////////////////////////////////////////////////////////
 
#ifndef IDEHTMLEDITOR_H
#define IDEHTMLEDITOR_H   

#ifndef findhtmlwindow_hxx
#include "findHtmlWindow.h"
#endif

#ifndef EWDOCVIEWH 
#include "EWDocView.h"
#endif

class IdeFrame;

/** html viewer control that interfaces with the aui 
    editorfarm notebook. 
*/
class HtmlWindow : public wxHtmlWindow 
{ 
  DECLARE_EVENT_TABLE()
 private:
  ewView *m_view; ///< the view the STC is associated with.

 public:
  /** HtmlWindow constructor
      @param vv  is the view this controls is linked to
      @param parentw  is the aui notebook tab in the editor farm
      @param pos  is the position (aui notbook will override this)
      @param size  is the size of the control (aui notbook will override this)
      @param style  is the window styles flag
  */
   HtmlWindow(ewView *vv, wxWindow *parentw, const wxPoint& pos, const wxSize& size, signed int style);
   void OnFocusWindow( wxFocusEvent & event); // focus 
   ewView *GetView() const { return m_view; }

   
   // special cased so we don't use a deleted view 
   ewView * StartClosing() {ewView * tmp = m_view; m_view = NULL; return tmp;}// SPR 132944 01/10/2011
   void CancelClosing(ewView* view) { m_view = view;} // SPR 132944 01/10/2011
};

/** The ewView class can be used to model the viewing and editing component 
    of an application's file-based data. It is part of the document/view framework 
    and cooperates with the ewDocument, ewDocTemplate and ewDocManager classes.
*/
class IdeHtmlView : public ewView
{
  DECLARE_DYNAMIC_CLASS(IdeHtmlView)
private:
  wxWindow  *m_parent;  ///< pointer to the parent wxWindow object
  HtmlWindow *m_html;   ///< pointer to the StcWindow
      
 public:  
  IdeHtmlView();
  ~IdeHtmlView();
  HtmlWindow  *GetEditor() const { return m_html; }
  bool OnCreate(ewDocument *doc, signed int flags);
  void OnDraw(wxDC *dc);
  void OnUpdate(ewView *sender, wxObject *hint = (wxObject *) NULL);
  bool OnClose(bool deleteWindow = true);
  void OnFind(wxFindDialogEvent& event); 
  virtual void ChangeAuiTitle( const wxString & ) ; ///< for aui gui changes
  virtual void ChangeAuiBitmap( ewViewIcons ); ///< for aui gui changes
};

/** The ewDocument class can be used to model an application's object and 
    file-based data. It is part of the document/view framework, and cooperates 
    with the ewView, ewDocTemplate and ewDocManager classes.
 */
class IdeHtmlDocument: public ewDocument
{
  DECLARE_DYNAMIC_CLASS(IdeHtmlDocument)
 private:

 public:
  IdeHtmlDocument() {}
  ~IdeHtmlDocument() {}

  wxSTD ostream& SaveObject(wxSTD ostream& stream);
  wxSTD istream& LoadObject(wxSTD istream& stream);
  virtual bool OnSaveDocument(const wxString& filename);
  virtual bool OnOpenDocument(const wxString& filename);
  virtual bool IsModified(void) const;
  virtual void Modify(bool mod);
};


/** The ewDocument class can be used to display context sensitive 
  help as a service.
*/
class IdeHelpDocument: public ewDocument
{
  DECLARE_DYNAMIC_CLASS(IdeHelpDocument)
 private:

 public:
  IdeHelpDocument() {}
  ~IdeHelpDocument() {}
  wxSTD ostream& SaveObject(wxSTD ostream& stream);
  wxSTD istream& LoadObject(wxSTD istream& stream);
  virtual bool OnSaveDocument(const wxString& filename);
  virtual bool OnOpenDocument(const wxString& filename);
  virtual bool IsModified(void) const;
  virtual void Modify(bool mod);

  virtual void SetContextHtml ( const wxString& );
  virtual void SetContextText ( const wxString& );
  virtual void ClearHelp ();
 
};





#endif
