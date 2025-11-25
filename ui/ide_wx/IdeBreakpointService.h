/*
** Copyright (C) LTX 2007  ALL RIGHTS RESERVED
** Author: Val  Greene
** Module: IdeBreakpointService.h
** Created:  May 24, 2007 
*/

/** 
    This contains the debugger integration services
*/

#ifndef IDEBREAKPOINTSERVICE_H
#define IDEBREAKPOINTSERVICE_H 

#include <UnisonFramework.h>
#include <ltxControls.h>

#ifndef IDEFOCUSCTRLS_H
#endif

#ifndef EWDOCVIEWH
#endif

#ifndef SHEET_WORKS_HXX
#endif

#ifndef DEBUGGERSUPPORT_H
#endif

#ifndef __WX__SIZERPROD__
#include "guibuilder.h"  
#endif

#include <wx/sheet/sheet.h>
#include <wx/sheet/sheettbl.h>
#include <wx/tokenzr.h>
#include <wx/datetime.h>

//this file is needed to make the wxArray work
#ifndef _DYNARRAY_H
#include "wx/dynarray.h"
#endif

class IdeFrame;
class wxenVisionSheet;
class IdeDebugDocument;
class BrkWindow;
class DebugBreakpointView;
class breakpointTable;


// foundation class for new breakpoint dialog box
// and a home for control event handlers
// And have instance specific control handles
class newBreakpointDlog : public guibuilderDialog 
{
 
 public:
  newBreakpointDlog( wxWindow* parent, 
		     wxWindowID id, 
		     const wxString& title, 
		     const wxPoint& pos = wxDefaultPosition, 
		     const wxSize& size = wxDefaultSize, 
		     signed int style = wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER | wxSTAY_ON_TOP, 
		     const wxString& name = "NewBreakpoint");
  virtual ~newBreakpointDlog();

  // dialog event handlers - event handlers are not virtual.
  void OnButtonClick(wxCommandEvent& event );  

  virtual void MapDialog();

};




/**
  encapsulate the breakpoint mechinisms in a document
  since we want the breakpoints to be programmable even
  if we are not in the debugger or at specific objects.
 */
class IdeBreakpointDocument: public ewDocument
{
   DECLARE_DYNAMIC_CLASS(IdeBreakpointDocument)
 private:
  breakpointTable *m_brktable;        ///< breakpoint data interface
 public:
  IdeBreakpointDocument();
  virtual ~IdeBreakpointDocument();
  wxSTD ostream& SaveObject(wxSTD ostream& ); 
  wxSTD istream& LoadObject(wxSTD istream& ); 
  virtual bool OnSaveDocument(const wxString& filename);
  virtual bool OnOpenDocument(const wxString& filename);
  virtual bool OnCreate(const wxString& path, signed int userflags); // process user flags as the pid
  virtual bool OnUserFlags( signed int userflags ); // process user flags as the pid
  virtual bool IsModified(void) const;
  virtual void Modify(bool mod);
  virtual breakpointTable *GetBrkTable() const { return m_brktable; }

  virtual void UpdateDocuments();  // fix breakpoint and curpos marker on all open documents
 };

/// the holder panel to make thw wxsheet behave
/// sizewise in an aui tab 
class BrkWindow : public UnisonPanel
{ 
  DECLARE_EVENT_TABLE()
 private:
  UnisonSheet *m_grid;  ///< the wxsheet 
  wxToolBar   *m_toolbar;  ///< pointer for embedded toolbar 125933 
 protected:
  virtual void ShowContextMenu(wxWindow*, const wxPoint& pos, const wxSheetCoords& coords);
 public:
  BrkWindow(ewView *vv, wxWindow *parentw, const wxPoint& pos, const wxSize& size, signed int style);
  void OnFocusWindow( wxFocusEvent & event); // focus 
  void OnFind(wxFindDialogEvent& event);
  ewView *GetView() const { return m_view; }
  UnisonSheet *GetSheet() const { return m_grid; }
  wxToolBar *GetToolbar() { return m_toolbar; } // 125933 
  void OnCellRightDown( wxSheetEvent& ev ); // popup
  void MenuCommand (wxCommandEvent & );
};

/// debug breakpoint editor
class DebugBreakpointView : public ewView
{
  DECLARE_DYNAMIC_CLASS(DebugBreakpointView)
private:
  wxWindow     *m_parent;   ///< pointer to aui tab window
  UnisonPanel  *m_panel;    ///< pointer to the composite parent
 public:  
   DebugBreakpointView();
  ~DebugBreakpointView();
  UnisonPanel *GetEditor() const { return m_panel; }
  bool OnCreate(ewDocument *doc, signed int flags);
  void OnUpdate(ewView *sender, wxObject *hint = (wxObject *) NULL);
  bool OnClose(bool deleteWindow = true);
  void OnFind(wxFindDialogEvent& event); 
  void OnDraw(wxDC*) { }
  virtual void ChangeAuiTitle( const wxString & ); ///< for aui gui changes
  virtual void ChangeAuiBitmap( ewViewIcons ); ///< for aui gui changes
};


class breakAdapter : public SheetAdapterWx
{
 public:
  breakAdapter(){}
  ~breakAdapter(){}
  virtual int SSRowToCache(int ss_row);
  virtual int SSColToCache(int ss_col);
  virtual int CacheRowToObj(int cache_row);
  virtual int CacheColToObj(int cache_col);
};

class breakpointTable : public LTXSheetCacheTable
{
private:
  IdeFrame *m_doc;
public:
  breakpointTable (IdeFrame *);
  virtual ~breakpointTable();
  int GetNumberRows();
  int GetNumberCols();
  void SetValue( const wxSheetCoords&, const wxString& ); 
  wxString GetValue( const wxSheetCoords& coords );
  bool IsEmptyCell( const wxSheetCoords& ) { return FALSE; }
  virtual wxSheetCellAttr GetAttr( const wxSheetCoords&, wxSheetAttr_Type );
  virtual void makeCell( int grid_row, int grid_col );
  virtual void RefreshTable();
  virtual breakAdapter *GetAdapter() { return (breakAdapter*)GetSheetAdapter(); }
  virtual void SetAdapter( breakAdapter * adapter) { SetSheetAdapter(adapter); }

  virtual void FlushCache();
  virtual void ApplyColumnWidths();
  virtual void Rebuild(bool redrawTable = true);
};




/*
** Local Variables:
** c-file-style: "Ellemtel"
** mode: c
** End:
*/

#endif
