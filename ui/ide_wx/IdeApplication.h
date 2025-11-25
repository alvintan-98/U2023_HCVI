/*
** Copyright (C) Trillium A Division of LTX 2007
**               ALL RIGHTS RESERVED
** Author: Val  Greene
** Module: IdeApplication.h
** Created: Feb 26, 2007
*/

/** @file IdeApplication.h 
    This is the wx widgets application object

*/

#pragma once

#ifndef _WX_WX_H_
#include <wx/wx.h>
#endif
#ifndef _WX_APP_H_BASE_
#include <wx/app.h>
#endif
#ifndef _WX_SYSOPT_H_
#include <wx/sysopt.h>
#endif
#ifndef _WX_IMAGE_H_
#include <wx/image.h>
#endif

#ifndef IDEPLOTTER_H
#include <IdePlotter.h>
#endif

#include "wx/process.h"
#include "wx/timer.h"
#include <vector>
#include <exception>

#define NO_PTOBJ_HANDLE -1
#define NO_WS_HANDLE    -1
#define MAX_WS_PTOBJS    9
 
#define PTOBJ_EMPTY 0 // manifestation types for an entry
#define PTOBJ_PLOT  1 // plotting object
#define PTOBJ_TEXT  2 // text object
#define PTOBJ_HTML  3 // html object (syntax mode only)
#define PTOBJ_LAST  4


#define UR_VAR1_DATA  0x000000001 // variable change reasons,  data changed
#define UR_VAR2_CFG   0x000000002 // var config changed
#define UR_VAR3_OTHR  0x000000004 // other change
#define UR_VAR4       0x000000008 // unknown change
#define UR_PLT1_DATA  0x000000100 // plot proxy object change reasons data changed
#define UR_PLT2_VAR   0x000000200 // var data has changed  
#define UR_PLT3_COMP  0x000000400 // composition changed ( add, delete vars )
#define UR_PLT4_OTHR  0x000000800 // other change???
#define UR_WKS1_DATA  0x000010000 // workspace proxy object change reasons
#define UR_WKS2_VAR   0x000020000 // var changed
#define UR_WKS3_PLOT  0x000040000 // plot changed
#define UR_WKS4_COMP  0x000080000 // obj composition changed
#define UR_APP1_COMP  0x001000000 // system change reasons
#define UR_APP2_DATA  0x002000000
#define UR_SYS3       0x004000000
#define UR_SYS4       0x008000000

class IdeFrame;
class DAHandle;

class ShutdownAppException : public std::exception
{
public:
    ShutdownAppException() {}
};

// use wx array types 
WX_DECLARE_OBJARRAY( plot_element *, var_array );
WX_DECLARE_OBJARRAY( plot_proxy_object *, plot_array );
WX_DECLARE_OBJARRAY( workspace_proxy_object *, workspace_array );

// container for a plot or tabular or empty object
// a place holder for a shareable unison object
class plot_proxy_object
{
 protected :
  var_array m_vars;    // array of plot elements
  signed int m_displaytrans; // does the main display need a refresh
  signed int m_thumbtrans;   // does thumbnail need a refresh
  signed int m_titletrans;
  wxString m_name;     // name of the object
  int m_ptype;         // is it empty, plot, text 
  wxString m_group;    // group/context name for the object
  int m_handle;        // handle for this plot
  int m_grouphandle;   // handle for group
  bool m_locked;       // flag that the user wants this data persistant
  unsigned int m_updatereason; // bit flag telling what changed
  DAPlotConfig m_config;
  std::vector< std::vector<DAPlotAxisConfig> > m_axisConfig;
  int m_namemode;      // autoname empty plot to 1st dataset mode
  version_type m_syntaxModeVersion; // saved version type from syntax mode
  int m_syntaxModeHandle;
  vector <int> m_workspaceHandles;  // List of all workspaces where the plot exists

 public:
  plot_proxy_object( int typ, const wxString &name );
  plot_proxy_object( const plot_proxy_object& other );
  virtual ~plot_proxy_object();
   void SetHandle ( int nn ) { m_handle=nn; }
   bool GetLocked() const;
  wxString &GetGroup() { return m_group;  } 
  wxString &GetName() { return m_name; }
  int GetGroupHandle () const { return m_grouphandle; }
  int GetHandle () const { return m_handle; }
  int GetSyntaxHandle () const { return m_syntaxModeHandle; }
  int GetPType() const { return m_ptype; }
  signed int GetDisplayTransaction() const;
  signed int GetThumbnailTransaction() const;
  signed int GetTitleTransaction() const;
  void IncTransaction( unsigned int reason = 0 );
  void NotifyNewData (int usage_handle);
  void NotifyRemoveVariable (int usage_handle);
  void SetName ( const wxString &name, int user=0 ); // did the user change the name?
  void SetGroup ( const wxString &name );
  void SetPType ( int val );
  void SetLocked ( bool sc );
  int PromoteType ( int typ );   // promote an empty to a plot or text
  int Zap(); // clears the variables out of the object true if successful
  int GetNameMode() const { return m_namemode; }  // for auto rename action
  void AddWorkspaceToList     (int workspace_handle);  // If this is a new workspace location, add the handle to the plot's list. TRUE = added successfully
  bool RemoveWorkspaceFromList(int workspace_handle);  // Remove the workspace handle from the plot's list.                       TRUE = Value existed and was removed
  bool IsPlotInMultipleWorkspaces ();                  // Does this plot exist in more than one workspace?

  int NumVars() const;  
  DAHandle* GetVar( int nn );
  UTL::BasicVar GetData ( int nn );
  bool HasValidData ( int nn );
  wxString GetVariableName ( int nn );
  int GetVariableIndexBySyntaxHandle ( SyntaxHandle syntaxHandle );
  int GetVariableIndexByElement ( plot_element *);
  int DeleteVar( int nn );   // true if successful
  void AddVar ( const wxString &name, const wxString &file, int line=0, int position=0, int args=-1 );
  void AddVar ( DAHandle*, int args=-1 );
  void AddVar ( const plot_element &other );
  int MoveVar ( int var_index, plot_proxy_object *dest_proxy ); // move plot_element

  bool GetReceivesUpdates(); // true if any of the vars in this plot will get updated by the test program
  void DebugDump ( const wxString & );
  DAPlotConfig GetConfig() { return m_config;  }
  void SetConfig (DAPlotConfig config);
  bool CheckAxisConfig (::PLOT_AXIS axis, int idx = -1);
  DAPlotAxisConfig GetAxisConfig (::PLOT_AXIS axis, int idx = 0) const;
  int GetNumAxisConfig (::PLOT_AXIS axis) const;
  void SetAxisConfig (::PLOT_AXIS axis, int idx, DAPlotAxisConfig config);
  DAPlotDataConfig GetElementConfig ( int idx );
  void SetElementConfig ( int idx, DAPlotDataConfig config );
  plot_element *GetArrayVar( int nn );
  bool UpdateFromSyntaxMode ( const utl_DataPlotSerializeData& other);
  void UpdateDefaultConfiguration(); // apply usable configuration to plot
};

class workspace_proxy_object
{
 protected :
  wxString m_name; // workspace name
  int m_handle; // workspace handle
  plot_array m_plots; // array of plot elements
  std::vector<wxRect> m_custom; // for syntax mode locked workspaces
  int m_hot_plot_handle; // last plot selected hot, or accessed hot
  int m_hot_text_handle; // last text selected hot, or accessed hot
  signed int m_transaction;  // has data changed
  unsigned int m_updatereason; // bit flag telling what changed
  int m_autoname; // autoname plots into workspaces relative
  version_type m_syntaxModeVersion; // saved version type from syntax mode
  int m_syntaxModeHandle;
  bool m_lockedws; // true if a locked workspace
  
 public :
  workspace_proxy_object( const wxString &name);
  ~workspace_proxy_object();
  const wxString &GetName() const; // 144051 vsargsya 2013-07-03
  void SetHandle( int );
  int GetHandle() const;
  int GetSyntaxHandle() const;
  void SetHotPlot ( plot_proxy_object *, bool and_inc = true );
  void SetHotText ( plot_proxy_object *, bool and_inc = true );
  void SetHotPlotHandle ( int, bool and_inc = true );
  void SetHotTextHandle ( int, bool and_inc = true );
  plot_proxy_object *GetHotPlot();
  plot_proxy_object *GetHotText();
  int GetHotPlotHandle () const;
  int GetHotTextHandle () const;
  int NumProxy() const;
  plot_proxy_object *GetProxy( int slot );
  int GetProxyHandle( int slot );
  int AddProxy ( plot_proxy_object *, bool make_hot = false ); // returns handle if successful
  int AddProxy ( plot_proxy_object *, wxRect layout, bool make_hot = false ); // returns handle if successful
  int SetProxy ( int,  plot_proxy_object *, bool make_hot = false ); // true if successful
  signed int GetTransaction() const;
  void IncTransaction( unsigned int reason = 0 );
  void AddUpdateReason ( unsigned int reason ) { m_updatereason |= reason; }
  unsigned int GetUpdateReason() const { return m_updatereason; }
  void ClearUpdateReason() {  m_updatereason=0; }
  void SetName (const wxString &name); 
  bool RemoveProxyHandle( int ); // removes handle, true if handle was present
  int Zap(); // clears plots out of workspace true if successful
  plot_proxy_object *GetProxyByHandle( int handle );
  plot_proxy_object *GetProxyBySyntaxHandle ( int syntax_handle );
  int NumCustom() const; 
  wxRect GetCustom( int slot );
  void DebugDump ( const wxString & );
  bool RemoveSlot( int slot );
  void AutoNamePlot ( wxString &name );
  bool UpdateFromSyntaxMode ( const utl_PlotWSSerializeData& other);
  bool IsLockedWs() const { return m_lockedws; }  // support for locked workspaces
  void SetLockedWs ( bool val = true );
  int GetNumPlots() const {return m_plots.GetCount();}
};


class IdeCommandProcessor : public ewCommandProcessor
{

  DECLARE_DYNAMIC_CLASS(IdeCommandProcessor)
  DECLARE_NO_COPY_CLASS(IdeCommandProcessor)

protected:
  ewDocument * m_doc;
public:

  IdeCommandProcessor(ewDocument * doc = NULL, int maxCommands = -1)
  : ewCommandProcessor(maxCommands), m_doc(doc) {}

  virtual ~IdeCommandProcessor() {}

  // Sets the Undo/Redo menu strings for the current menu.The document's 
  // default SetMenuStrings does nothing
  virtual void SetMenuStrings() { if (m_doc) m_doc->SetMenuStrings();}
};


/** The top level class for the ide, it is derived from wxApp.

    The wxApp class represents the application itself. It is used to:    
    - set and get application-wide properties; 
    - implement the windowing system message or event loop; 
    - initiate application processing via wxApp::OnInit; 
    - allow default processing of events not handled by other objects in the application. 
    
    You should use the macro IMPLEMENT_APP(appClass) in your application 
    implementation file to tell wxWidgets how to create an instance of your 
    application class. Use DECLARE_APP(appClass) in a header file if you want 
    the wxGetApp function (which returns a reference to your application object) 
    to be visible to other files.
*/


class IdeApplication : public wxApp
{
  /** @note the wxWidgets DECLARE_CLASS macro is used inside a class 
      declaration to declare that the class should be made known to  
      the class hierarchy, but objects of this class cannot be created 
      dynamically. The same as DECLARE_ABSTRACT_CLASS.
  */
   DECLARE_CLASS(IdeApplication)

private:
   // IdeFrame* m_frame was cleaned up to work off of the GetTopWindow derived main window stored as App->SetTopWindow

  plot_array m_plots;     // array of plot/tabular objects 133179
  workspace_array m_wks;  // array of workspaces 
  int m_name_num;         // counter for plot names
  int m_obj_num;          // counter for plot handles
  wxArrayString m_plot_ws_names; // temporary -- so we can have multiple tabs of DAAD
  int m_hot_workspace;    // the hot/active workspace
  signed int m_notebooktrans;
  signed int m_filmtrans;
  bool m_plotsites[UTL::MAX_SUPPORTED_SITES]; // array of plot view sites
  wxImage m_screenshot;  // to take screen shots of controls
  version_type m_syntaxModeVersion;
  version_type m_workspaceTabHandleVersion;

  // 140515 MEM 2012-02-13 transient pointer to a new object created by the browser for use in the client message
  BaseSymbol * _created_bs;

public:
    IdeApplication ();

    // MEM 2009-03-17 so everyone (library or application side) can get a frame from
    // UnisonFramework.cpp you'll find one for the library side that returns a UnisonFrame == IdeFrame
    IdeFrame* GetIdeFrame() {return (IdeFrame*)GetTopWindow();}

    virtual bool OnInit();
    virtual int OnExit ();
    
    void AutoNameWS ( wxString &name );
    int AutoHandle();
    int NumPlotWsNames() const;
    wxString PlotWsName( int nn );
    
    // data analysis editor support
    int NumPlots() const;
    
    plot_proxy_object *NewPlot ( int typ, const wxString &name ); 
 // PAR - don't use this, names are no longer guaranteed unique
 // plot_proxy_object *ObtainPlot ( const wxString &name ); 
    int PushPlot ( plot_proxy_object * ); 
    plot_proxy_object *GetPlotFromIndex( int indx); 
    plot_proxy_object *GetPlotFromHandle( int handle ); 
    plot_proxy_object *GetPlotFromSyntaxHandle( int handle, const std::string &group ); 
    int GetPlotIndexFromHandle( int ) const;
    int GetPlotIndexFromSyntaxHandle( int, const std::string & ) const;

    int ClearVarsFromPlotHandle (int handle ); // true if successful
    int RemovePlotHandle ( int wsh, int plth, bool delete_from_syntax = false );   // true if successful
    int MovePlotVar ( int src_plot_handle, int var_index, int dest_plot_handle ); // service to move vars
    
    int NumWorkspaces() const;
    int PushWorkspace ( workspace_proxy_object * );
    int RemoveWorkspaceHandle ( int ); // true if successful
    workspace_proxy_object *GetWorkspaceFromIndex( int indx ); 
    workspace_proxy_object *GetWorkspaceFromHandle( int handle ); 
    workspace_proxy_object *GetWorkspaceFromSyntaxHandle( int SyntaxHandle ); 
    int GetWorkspaceIndexFromHandle( int ) const;
    int GetWorkspaceIndexFromSyntaxHandle ( int ) const;
    void SetHotWorkspace ( workspace_proxy_object * );
    void SetHotWorkspaceHandle ( int );
    int GetHotWorkspaceHandle( bool can_be_locked = true );
    workspace_proxy_object *GetHotWorkspace( bool can_be_locked = true );
    workspace_proxy_object *ObtainWorkspace( const wxString &name );
    int AddWorkspacePlot ( int handle, int phandle ); 
    int SetWorkspacePlot ( int handle, int phandle, int slot ); 
    int ClearWorkspaceSlot( int ws_handle, int slot, int and_remove ); // true if successful
    workspace_proxy_object *GetOtherWorkspace(); // get non-locked or ws not loaded from file
    bool IsLockedWs( int handle ); // support for locked workspaces
    bool PlotInLockedWs ( int phandle );

    bool UpdateFromSyntaxMode ( const SyntaxModeRegistry* registry );
    bool UpdateFromSyntaxMode ( const utl_DataPlotSerializeData& other );
    bool UpdateFromSyntaxMode ( const utl_PlotWSSerializeData& other);
    int ClearWorkspace( int ws_handle ); // true if successful

    signed int GetNotebookTransaction() const;
    signed int GetFilmTransaction() const;
    void IncTransaction( unsigned int reason = 0 );

    // // 140515 MEM 2012-02-13 since we create the list item on the client message, 
    // store a pointer to the newly created item so we can distiquish between a create 
    // in this tool vs a create in a different tool
    virtual void SetCreatedBaseSymbol(BaseSymbol*bs){_created_bs = bs;}
    virtual BaseSymbol* GetCreatedBaseSymbol() {return _created_bs;}

    // void SetAllPlotSites();  // interface to control plot view sites
    // void SetPlotSite1(); 
    // void SetPlotSite ( int site, bool state ); // set site state 
    // bool GetPlotSite ( int site ); // get site state 
    // int GetNthSite ( int index ); // returns viewable sites in order
    void SetPlotStatus ( const wxString &str, int bkg_color = 0 ); // update the status bar with the text string

    const wxImage &TakeScreenshot ( wxWindow *target, int off1 = 0, int off2 = 0 );
    void DebugDump ( const wxString & );
};


