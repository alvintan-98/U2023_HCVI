/*
** Copyright (C) LTXC 2007  ALL RIGHTS RESERVED
** Author: Val  Greene
** Module: IdeCompileService.h
** Created: June 21, 2007 
*/

/** 
    This contains the compile service
*/

#pragma once

#ifndef EWDOCVIEWH 
#include "EWDocView.h"
#endif

#ifndef EWOBJECTFINDER_H
#include <ewObjectFinder.h>
#include "include/primitives.h"
#include "include/shmptr_template.hxx"
#include "include/symtab.hxx"
#endif

#ifndef IDEFOCUSCTRLS_H
#include "IdeFocusCtrls.h"
#endif

#include "IdeProcess.h"

#ifndef IDETAGS_H
#include "IdeTags.h"
#endif

#ifndef __WX__SIZERPROD__
#include "guibuilder.h"  
#endif

#include <queue>

class IdeFrame;
 


/**
   this is the interface to the process of compiling c++ files
 */
class IdeCompileDocument: public ewDocument
{
   DECLARE_DYNAMIC_CLASS(IdeCompileDocument)
 private:
  IdeFrame *m_frame;  ///< pointer to the main frame, to do process management
  CompileProcess *m_process; ///< the compile process that does the make
  int m_pid;          ///< process id of a running compile
  wxString m_cmd;     ///< what command we are doing
  bool     m_force_rebuild; ///< force a rebuild on all?
  bool     m_build_all; ///< is true if inital call doesn't list alo's
  bool     m_reload_all;
  bool     m_bDoReload;
  bool     m_cancel;

  ewBaseSymbolArray m_objectArray;

  bool m_is_not_running;
  bool m_ensureVisible; ///< true causes the cursor to be at the bottom of the transcript

protected:
  bool doSaveModified(bool silent = false); ///< check for unsaved files, if found ask to save, if not ok'd returns false, otherwise true

 public:
  IdeCompileDocument();
  ~IdeCompileDocument();
  wxSTD ostream& SaveObject(wxSTD ostream& ); // stub for service
  wxSTD istream& LoadObject(wxSTD istream& ); // stub for service 
  virtual bool OnSaveDocument(const wxString& filename); // stub for service
  virtual bool OnOpenDocument(const wxString& filename); // stub for service
  virtual bool OnCreate(const wxString& path, signed int userflags); // process user flags as the pid
  virtual bool OnUserFlags( signed int userflags ); // process user flags as the pid
  virtual bool IsModified(void) const; // stub for service
  virtual void Modify(bool mod); // stub for service
  virtual void SetFrame ( IdeFrame * );
  virtual void Build(ewBaseSymbolArray& baseArray, bool force); /// build only these app libs
  virtual void Reload(ewBaseSymbolArray& baseArray);
  virtual bool CanBuild();
  virtual void CancelBuild();  //SPR 126758
  bool GetCancel(){return m_cancel;}

  virtual void EnsureVisible(bool ensureVisible) {m_ensureVisible = ensureVisible;}

  virtual void SetCommand ( const wxString & ); ///< start the process
  virtual wxString GetCommand (); ///< return issuing command
  virtual void stop_process(); ///< stops the process, if running

  bool IsDone();
  void SetDone(bool done);
  bool IsReloaded() { return m_bDoReload; }

  void SetAppLibList(ewBaseSymbolArray& appList);
  void RunBuild(bool loadOnly=false);   // if loadOnly is set, then don't build, only reload

  void SetBuildAll(bool all) { m_build_all = all;} ///< configures whether fail when the alo list is empty
  bool IsBuildAll() {return m_build_all;}

  void SetReloadAll(bool all) { m_reload_all = all; }
  bool IsReloadAll() { return m_reload_all; }

  void SetRebuildFlag(bool rebuild) { m_force_rebuild = rebuild;} ///< configures whether to send the force rebuild command or not
  bool GetRebuildFlag() {return m_force_rebuild;}
  void BeginCompileApplicationLibrary(bool loadOnly = false); ///< start the process of compiling and loading the library
                                                              /// if loadOnly is set, then don't compile, on;y load

  void ClearLog();
};
 
 
class IdeCompileView : public ewView
{
 private:
  DECLARE_DYNAMIC_CLASS(IdeCompileView )
  wxAuiNotebook *m_frame;  ///< pointer to the parent wxWindow object
  IdeTranscript *m_editor; ///< render results
  wxToolBar *m_toolbar; // SPR 126758
  wxPanel *m_panel;
    void ShowContextMenu(const wxPoint& pos); // 125984
  
 public:  
  IdeCompileView(); 
  ~IdeCompileView();
  IdeTranscript *GetEditor() const { return m_editor; }
  bool OnCreate(ewDocument *doc, signed int flags);
  bool OnClose(bool deleteWindow = true);
  void OnFind(wxFindDialogEvent& event);//AA.
  void OnFocusWindow( wxFocusEvent & event); //AA.
  void OnCommand (wxCommandEvent & );  // let the app/ui add commands
  virtual void OnDraw(wxDC*) { }
  virtual void ChangeAuiTitle( const wxString & ); ///< for aui gui changes
  void OnContextMenu(wxContextMenuEvent& event); // 125984

  bool IsSelectedMultiple();//AA.
  void SetStartFindInSelection(bool bFindInSelection);
  wxPanel *GetPanel() { return m_panel; }
  wxToolBar *GetToolbar() { return m_toolbar; } // SPR 126758
  void OnUpdate(ewView *sender, wxObject *hint = (wxObject *) NULL);

};


/**
   125883 This is the interface to the process of compiling c++ files
*/
class IdeCscopeDocument: public ewDocument
{
   DECLARE_DYNAMIC_CLASS(IdeCscopeDocument)
 private:
  IdeFrame *m_frame;        ///< pointer to the main frame, to do process management
  CscopeProcess *m_process; ///< the cscope process that does the make
  int m_pid;                ///< process id of a running compile
  wxString m_cmd;           ///< what command we are doing
  cscope_engine m_cse;      ///< the engine that handles the cscope program process
  int m_mode;               ///< what cscope mode were operating in
  wxString m_token;         ///< the last string/token we operated on 

 public:
  IdeCscopeDocument();
  ~IdeCscopeDocument();
  wxSTD ostream& SaveObject(wxSTD ostream& ); // stub for service
  wxSTD istream& LoadObject(wxSTD istream& ); // stub for service 
  virtual bool OnSaveDocument(const wxString& filename); // stub for service
  virtual bool OnOpenDocument(const wxString& filename); // stub for service
  virtual bool OnCreate(const wxString& path, signed int userflags); // process user flags as the pid
  virtual bool OnUserFlags( signed int userflags ); // process user flags as the pid
  virtual bool IsModified(void) const; // stub for service
  virtual void Modify(bool mod); // stub for service
  virtual void SetFrame ( IdeFrame * );
  virtual void SetCommand ( const wxString & ); ///< start the process
  virtual wxString GetCommand (); ///< return issuing command
  virtual void stop_process(); ///< stops the process, if running
  
  virtual void SetCscope ( int mode, const wxString &pattern ); ///< start the process
  virtual void SetCscopeMode ( int mode ); ///< set mode

  virtual void ApplicationLibrariesChanged(); // fish applibs and remake db   

  const wxString &GetToken(); 
  int GetMode() const;
};
 
 
class IdeCscopeView : public ewView
{
 private:

  DECLARE_DYNAMIC_CLASS(IdeCscopeView )

  wxAuiNotebook *m_frame;  ///< pointer to the parent wxWindow object
  IdeFileResults *m_editor; ///< render results
  wxToolBar *m_toolbar; // added 4-23-09 VG
  wxPanel *m_panel; 

  void ShowContextMenu(const wxPoint& pos);

 public:  

  IdeCscopeView(); 
  ~IdeCscopeView();
  IdeFileResults *GetEditor() const { return m_editor; }
  wxPanel *GetPanel() { return m_panel; }
  wxToolBar *GetToolbar() { return m_toolbar; } // added 4-23-09 VG
  
  bool OnCreate(ewDocument *doc, signed int flags);
  bool OnClose(bool deleteWindow = true);
  void OnCommand (wxCommandEvent & );  // let the app/ui add commands
  virtual void OnDraw(wxDC*) { }
  virtual void ChangeAuiTitle( const wxString & ); ///< for aui gui changes

  void OnToolbar (wxCommandEvent & );
  void OnContextMenu(wxContextMenuEvent& event);

};


/**
   126092 - Ctags browser
*/
class IdeCtagsDocument: public ewDocument
{
   DECLARE_DYNAMIC_CLASS(IdeCtagsDocument)
 private:
  IdeFrame *m_frame;        ///< pointer to the main frame, to do process management
  CtagsProcess *m_process;  ///< the process that invokes ctags
  int m_pid;                ///< process id of a running ctags
  wxString m_cmd;           ///< what command we are doing
  ctags_engine m_cse;       ///< the engine that handles the ctags program process

 public:
  IdeCtagsDocument();
  ~IdeCtagsDocument();
  wxSTD ostream& SaveObject(wxSTD ostream& ); // stub for service
  wxSTD istream& LoadObject(wxSTD istream& ); // stub for service 
  virtual void UpdateAllViews(ewView *sender = NULL, wxObject *hint = NULL);
  virtual bool OnSaveDocument(const wxString& filename); // stub for service
  virtual bool OnOpenDocument(const wxString& filename); // stub for service
  virtual bool OnCreate(const wxString& path, signed int userflags); // process user flags as the pid
  virtual void SetFrame ( IdeFrame * );
  virtual void StartCtagsProcess ( const wxString & ); ///< start the process
  virtual wxString GetCommand (); ///< return issuing command
  virtual void StopCtagsProcess(); ///< stops the process, if running
  
  virtual void GenerateCtags (); ///< start the process

  virtual void GenerateCtagsFileList(); // fish applibs and remake db   
  virtual void LoadCtagsReffile(); // read the ctags output results and populate the btree in the view
  // get list of functions in a file, specify no file to get all functions in all files
  // function list is the list of symbols, locations is a list of filename:lineNumber synchronized with the functionList array
  virtual void GetCtagsFunctionList(wxArrayString &functionList, wxArrayString &locations, const wxString &fileArg = wxT("")); 
};
 

struct IdeCtagsFileData
{
  wxString name;
  wxString file;
  wxString type;
  signed int lineNumber;
  wxString reference;
  wxString refType;
};

//
// wxTreeListCtrl, wrappered with event handlers and some extra functionality.
class CtagsTreeCtrl : public wxTreeListCtrl
{
 private:
    wxTimer        m_wakeUpTimer;
 protected :

    DECLARE_DYNAMIC_CLASS( CtagsTreeCtrl )  
  DECLARE_EVENT_TABLE() 

  ewView *m_view;
  wxSortedArrayString openNodes;

  // enum of the images in the ctags tree image list
  enum CtagsImg {
      CtagsImgNone = -1,
      CtagsImgClass,
      CtagsImgDefine,
      CtagsImgEnum,
      CtagsImgMember,
      CtagsImgStructure,
      CtagsImgVariable,
      CtagsImgFunction,
      CtagsImgFile,
      CtagsImgMax
  };

  wxTreeItemId var_folder;
  wxTreeItemId def_folder;
  wxTreeItemId struct_folder;
  wxTreeItemId enum_folder;
  wxTreeItemId func_folder;
  wxTreeItemId files_folder;

  std::queue<IdeCtagsFileData> ctagsQueue;
  int initialQueueSize;
  
  public :
  CtagsTreeCtrl ( wxWindow* parent = NULL, 
	      wxWindowID id = wxID_ANY, 
	      const wxPoint& pos = wxDefaultPosition, 
	      const wxSize& size = wxDefaultSize,
	      signed int style = wxTR_DEFAULT_STYLE,
	      const wxValidator& validator = wxDefaultValidator,
	      const wxString& name = "CtagsTreeCtrl" );
  ~CtagsTreeCtrl();

  ewView *GetView(); 
  void SetView(ewView *);
  void OnItemMenu(wxTreeEvent& event);
  void OnItemActivated(wxTreeEvent& event);  
  void OnExpand(wxCommandEvent &event);// 125523
  void OnTimer(wxTimerEvent& idl);

  // search for an immediate child of the parentNode, with option to create the child if not found
  bool FindChild (const wxTreeItemId& parentNode, wxString type, wxTreeItemId& childNode, bool createIfNotFound = false, int image = -1);
  void SaveAllOpenNodes ();
  void SaveOpenNodes (wxTreeItemId node);
  void RestoreAllOpenNodes ();
  void RestoreOpenNodes (wxTreeItemId node);

  bool SearchString(wxFindDialogEvent& event);//AA.

  void ReadFileIntoTree(wxString reffile);
};

//
// this is the item data for nodes in the ctags tree control widget
class CtagsItemData : public wxTreeItemData
{
 private:

    wxString m_path;      	// file name for tag
    unsigned int m_line;  	// line number for tag

 public:
    CtagsItemData(const wxString& path, unsigned int line) { m_path = path; m_line = line; };
    ~CtagsItemData() {};

    wxString& GetPath() {return m_path;}
    int GetLine() {return m_line;}
};

class IdeCtagsView : public ewView
{
 private:
     DECLARE_EVENT_TABLE() 
  DECLARE_DYNAMIC_CLASS(IdeCtagsView )

  wxAuiNotebook *m_frame;   ///< pointer to the parent wxWindow object
  CtagsTreeCtrl *m_editor; ///< render results
  wxImageList *m_imagelist;   ///< where to keep the icons

 public:  

  IdeCtagsView(); 
  ~IdeCtagsView();
  CtagsTreeCtrl *GetEditor() const { return m_editor; }

  // get the view's set of menu handles that are supported at the moment
  virtual exIdHandles GetMenuHandles();

  bool OnCreate(ewDocument *doc, signed int flags);
  virtual void OnDraw(wxDC*) { } // required virtual function
  bool OnClose(bool deleteWindow = true);

  void OnExpand(wxCommandEvent &event);// 125523
  void OnFind(wxFindDialogEvent& event); // 125523

  wxString GetSelectedStr();//AA.

};


