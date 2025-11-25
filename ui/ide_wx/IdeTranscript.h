/*
** Copyright (C) Trillium A Division of LTX 2007
**               ALL RIGHTS RESERVED
**
** Author: Val  Greene
** Module: IdeTranscript.h
** Created: Feb 26, 2007
*/

/** Description:
    list item to save compiliation results, other stuff that needs
    has the doubleclick to get to the file type behavior.
*/

#ifndef IDETRANSCRIPT_H
#define IDETRANSCRIPT_H

#ifndef _WX_LISTCTRL_H_BASE_
#include <wx/listctrl.h>
#endif
 
#ifndef _WX_ARRSTR_H
#include <wx/arrstr.h>
#endif
#include <wx/dir.h>

#include <wx/artprov.h>
#include "wx/imaglist.h"

#ifndef _WX_MENU_H_BASE_
#include <wx/menu.h>
#endif
#ifndef _WX_WXSTRINGH__
#include <wx/string.h>
#endif
#ifndef EWDOCVIEWH 
#include "EWDocView.h"
#endif

#include <vector>

// this file lives in /vobs/ui/common/idelib_wx/DebuggerSupport.cpp 
int evm_is_source_file ( const wxString &filename );
 
class ewDocManager;
class IdeFrame;
 
class IdeFileResults : public wxListCtrl  
{
  DECLARE_CLASS(IdeFileResults)
  DECLARE_EVENT_TABLE()
    
  private:
  wxArrayString m_listdata;
  ewDocManager *m_docmgr;

protected:
  ewView *m_view;

 public:
  IdeFileResults(wxWindow *parent,
		 const wxWindowID id,
		 const wxPoint& pos,
		 const wxSize& size,
		 signed int style, 
		 ewDocManager * );
  virtual ~IdeFileResults();
  void OnListDClick(wxListEvent& event);
  void OnFocusWindow( wxFocusEvent & event); 
  
  virtual wxListItemAttr * OnGetItemAttr(long item) const;
  virtual wxString OnGetItemText(long item, long column) const;
  virtual int OnGetItemImage(long item) const;
  virtual int OnGetItemColumnImage(long item, long column) const;
  
  virtual int OnAppendItemText(const wxString & );
  virtual void ClearList();
  int decode_file_line ( const wxString &str, wxString& filename ); 


  // special cased so we don't use a deleted view (this only handles the default view
  ewView * StartClosing() {ewView * tmp = m_view; m_view = NULL; return tmp;}  // SPR 134144 03-23-2011
  void CancelClosing(ewView* view) { m_view = view;} // SPR 134144 03-23-2011

};


/**
   this is the interface to the process of compiling c++ files
 */
class FindInFilesDocument: public ewDocument
{
   DECLARE_DYNAMIC_CLASS(FindInFilesDocument)
 private:

     IdeFrame *m_frame;  ///< pointer to the main frame, to do process management

protected:

 public:
  FindInFilesDocument();
  ~FindInFilesDocument();
  wxSTD ostream& SaveObject(wxSTD ostream& ); // stub for service
  wxSTD istream& LoadObject(wxSTD istream& ); // stub for service 
  virtual bool OnSaveDocument(const wxString& filename); // stub for service
  virtual bool OnOpenDocument(const wxString& filename); // stub for service
  virtual bool OnCreate(const wxString& path, signed int userflags); // process user flags as the pid
  virtual bool OnUserFlags( signed int userflags ); // process user flags as the pid
  virtual bool IsModified(void) const; // stub for service
  virtual void Modify(bool mod); // stub for service
  virtual void SetFrame ( IdeFrame * );

  size_t Traverse(wxDir& theDir, wxDirTraverser& sink, wxDialog* cancelDialog, int flags = wxDIR_DEFAULT);
  size_t CheckDirectory(wxDir& theDir, wxDirTraverser& sink, wxDialog* cancelDialog, int flags = wxDIR_DEFAULT);

};
 
 
class FindInFilesView : public ewView
{
 private:
  DECLARE_DYNAMIC_CLASS(FindInFilesView )
  wxAuiNotebook *m_frame;  ///< pointer to the parent wxWindow object
  IdeFileResults *m_editor; ///< render results
  void ShowContextMenu(const wxPoint& pos); // 125984

public:  
  FindInFilesView(); 
  ~FindInFilesView();
  IdeFileResults *GetEditor() const { return m_editor; }
  bool OnCreate(ewDocument *doc, signed int flags);
  bool OnClose(bool deleteWindow = true);
  void OnCommand (wxCommandEvent & );  // let the app/ui add commands
  virtual void OnDraw(wxDC*) { }
  virtual void ChangeAuiTitle( const wxString & ); ///< for aui gui changes
  void OnContextMenu(wxContextMenuEvent& event); // 125984
};


// for results that have embedded warning/error entries with
// icons taggin thous entries
// *Note* with the m_only_source_files flag addition, it will 
// by default only look at files with common extenstions for
// text source files.  To turn it off, use the method
// SetOnlySourceFlag(false); after the IdeTranscript is constructed.
class IdeTranscript : public wxListCtrl  
{
  DECLARE_CLASS(IdeTranscript)
  DECLARE_EVENT_TABLE()

 private:
    wxArrayString m_listdata;
    ewDocManager *m_docmgr;
    wxImageList *m_imagelist;
    int m_warn, m_error; 
    int m_only_source_files;  //125984 
    bool m_bFirstTime;//AA. flag is used to set selection scope, when start find in selection
    std::vector<int> m_selItem;
 public:
    IdeTranscript(wxWindow *parent,
		  const wxWindowID id,
		  const wxPoint& pos,
		  const wxSize& size,
		  signed int style, ewDocManager * );
  virtual ~IdeTranscript();

  void SetFirstTimeFlag(bool bFirstTime){m_bFirstTime=bFirstTime;}
  void OnListDClick(wxListEvent& event);
  void OnListSelected(wxListEvent& event);
  void OnListContextMenu(wxContextMenuEvent& event);

  virtual wxListItemAttr * OnGetItemAttr(long item) const;
  virtual wxString OnGetItemText(long item, long column) const;
  virtual int OnAppendItemText(const wxString &, bool checkForErrors = false, bool ensureVisible = false );
  virtual void ClearList();
  int decode_file_line ( const wxString &str, wxString& filename, const wxString & buildPath = wxString() ); 

  virtual int OnGetItemImage(long item) const;
  virtual int OnGetItemColumnImage(long item, long column) const;
  virtual int GetNumWarn();
  virtual int GetNumError();

  virtual int OnlySourceFlag(); //125984 
  virtual void SetOnlySourceFlag(int );

  bool SearchString(wxFindDialogEvent& event);//AA.
  signed int FindItemR(signed int start, const wxString& str, int dir, 
                             bool whole_word, bool csen, bool wrap, bool sel_lines, bool regex );//AA.
  int FindInSelection(signed int start, const wxString& str, int dir, 
                             bool whole_word, bool csen, bool wrap, bool sel_lines, bool regex );//AA.

  bool GetNextFindItem(int& pos, int dir, bool wrap, int count);//AA.
  bool GetNextFindItemInSel(std::vector<int>::iterator& itSel, int dir, bool wrap);//AA.


};


// for results of doing a "ps -ef" command and selecting 
// one of them. For debug other process dialog.
class IdePsList : public wxListCtrl  
{
  DECLARE_CLASS(IdePsList)
  DECLARE_EVENT_TABLE()
    
 private:
  wxArrayString m_listdata;
  
 public:
  IdePsList (wxWindow *parent,
	     const wxWindowID id,
	     const wxPoint& pos,
	     const wxSize& size,
	     signed int style );

  virtual ~IdePsList();
  void OnListDClick(wxListEvent& event);
  void OnListSelected(wxListEvent& event);  
  virtual wxString OnGetItemText(long item, long column) const;
  virtual wxListItemAttr * OnGetItemAttr(long item) const;
  virtual int OnAppendItemText(const wxString & );
  virtual void ClearList();
  int decode_pid_line ( const wxString &str );
};


/*
** Local Variables:
** c-file-style: "Ellemtel"
** mode: c
** End:
*/
#endif
