//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
// Author: Val  Greene
// Module: IdeApplication.cpp
// Created: Jan 11, 2007
// Description:
//  custom status bar for the ide  

#include "stgcore/licensing/client/Check.h"
LICENSE_CHECK_WITH_GUI_ERROR("Development");

#ifndef IDEAPPLICATION_H
#include "IdeApplication.h"
#endif

#ifndef IDEIDS_H
#endif


#ifndef DAHANDLE_H
#include "UnisonGlobals.h"
#include "VarSupport.h"
#include <map>
#include <sstream>
#include <stdexcept>
#include "Mutex.h"
#include "utl_DataPlotSerialize.h"
#include "utl_PlotWSSerialize.h"
#endif
 
#ifndef PRIMITIVES_H
#endif
#ifndef TESTPROG_HXX
#endif
#ifndef _WX_UTILSH__
#include <wx/utils.h>
#endif


#ifdef __WXGTK__
// do some platform specific things... namely with X11 data structures
// so we can talk with enVision
#include <X11/Xlib.h>
extern Display *DisplayP; 
extern Window WindowID;
#endif

#include <wx/arrimpl.cpp> 

#include "crash_handler/CrashHandler.h"
#include <string>
#include "encryption/EncryptionInterface.h"

WX_DEFINE_OBJARRAY ( var_array );
WX_DEFINE_OBJARRAY ( plot_array );
WX_DEFINE_OBJARRAY ( workspace_array );

IMPLEMENT_DYNAMIC_CLASS(IdeCommandProcessor, ewCommandProcessor)

/** 
@mainpage
 
 
<H3>wxWidgets Document/view overview ( and EW derivitives )</H3>

Classes: wxDocument, wxView, wxDocTemplate, wxDocManager, wxDocParentFrame, wxDocChildFrame, wxDocMDIParentFrame, wxDocMDIChildFrame, wxCommand, wxCommandProcessor

The document/view framework is found in most application frameworks, because it can dramatically simplify the code required to build many kinds of application.

The idea is that you can model your application primarily in terms of documents to store data and provide interface-independent operations upon it, and views to visualise and manipulate the data. Documents know how to do input and output given stream objects, and views are responsible for taking input from physical windows and performing the manipulation on the document data. If a document's data changes, all views should be updated to reflect the change.

The framework can provide many user-interface elements based on this model. Once you have defined your own classes and the relationships between them, the framework takes care of popping up file selectors, opening and closing files, asking the user to save modifications, routing menu commands to appropriate (possibly default) code, even some default print/preview functionality and support for command undo/redo. The framework is highly modular, allowing overriding and replacement of functionality and objects to achieve more than the default behaviour.

These are the overall steps involved in creating an application based on the document/view framework:

 - 1. Define your own document and view classes, overriding a minimal set of member functions e.g. for input/output, drawing and initialization.
 - 2. Define any subwindows (such as a scrolled window) that are needed for the view(s). You may need to route some events to views or documents, for example OnPaint needs to be routed to wxView::OnDraw.
 - 3. Decide what style of interface you will use: Microsoft's MDI (multiple document child frames surrounded by an overall frame), SDI (a separate, unconstrained frame for each document), or single-window (one document open at a time, as in Windows Write).
 - 4. Use the appropriate wxDocParentFrame and wxDocChildFrame classes. Construct an instance of wxDocParentFrame in your wxApp::OnInit, and a wxDocChildFrame (if not single-window) when you initialize a view. Create menus using standard menu ids (such as wxID_OPEN, wxID_PRINT).
 - 5. Construct a single wxDocManager instance at the beginning of your wxApp::OnInit, and then as many wxDocTemplate instances as necessary to define relationships between documents and views. For a simple application, there will be just one wxDocTemplate. 

If you wish to implement Undo/Redo, you need to derive your own class(es) from wxCommand and use wxCommandProcessor::Submit instead of directly executing code. The framework will take care of calling Undo and Do functions as appropriate, so long as the wxID_UNDO and wxID_REDO menu items are defined in the view menu.

Here are a few examples of the tailoring you can do to go beyond the default framework behaviour:

    - Override wxDocument::OnCreateCommandProcessor to define a different Do/Undo strategy, or a command history editor.
    - Override wxView::OnCreatePrintout to create an instance of a derived wxPrintout class, to provide multi-page document facilities.
    - Override wxDocManager::SelectDocumentPath to provide a different file selector.
    - Limit the maximum number of open documents and the maximum number of undo commands. 

Note that to activate framework functionality, you need to use some or all of the wxWidgets predefined command identifiers in your menus.

wxPerl note: The document/view framework is available in wxPerl. To use it, you will need the following statements in your application code:

use Wx::DocView;
use Wx ':docview';   # import constants (optional)


<H2>wxDocument overview </H2>

Class: wxDocument

The wxDocument class can be used to model an application's file-based data. It is part of the document/view framework supported by wxWidgets, and cooperates with the wxView, wxDocTemplate and wxDocManager classes.

Using this framework can save a lot of routine user-interface programming, since a range of menu commands -- such as open, save, save as -- are supported automatically. The programmer just needs to define a minimal set of classes and member functions for the framework to call when necessary. Data, and the means to view and edit the data, are explicitly separated out in this model, and the concept of multiple views onto the same data is supported.

Note that the document/view model will suit many but not all styles of application. For example, it would be overkill for a simple file conversion utility, where there may be no call for views on documents or the ability to open, edit and save files. But probably the majority of applications are document-based.

See the example application in samples/docview.

To use the abstract wxDocument class, you need to derive a new class and override at least the member functions SaveObject and LoadObject. SaveObject and LoadObject will be called by the framework when the document needs to be saved or loaded.

Use the macros DECLARE_DYNAMIC_CLASS and IMPLEMENT_DYNAMIC_CLASS in order to allow the framework to create document objects on demand. When you create a wxDocTemplate object on application initialization, you should pass CLASSINFO(YourDocumentClass) to the wxDocTemplate constructor so that it knows how to create an instance of this class.

If you do not wish to use the wxWidgets method of creating document objects dynamically, you must override wxDocTemplate::CreateDocument to return an instance of the appropriate class.

<H2>wxView overview</H2>

Class: wxView

The wxView class can be used to model the viewing and editing component of an application's file-based data. It is part of the document/view framework supported by wxWidgets, and cooperates with the wxDocument, wxDocTemplate and wxDocManager classes.

See the example application in samples/docview.

To use the abstract wxView class, you need to derive a new class and override at least the member functions OnCreate, OnDraw, OnUpdate and OnClose. You will probably want to respond to menu commands from the frame containing the view.

Use the macros DECLARE_DYNAMIC_CLASS and IMPLEMENT_DYNAMIC_CLASS in order to allow the framework to create view objects on demand. When you create a wxDocTemplate object on application initialization, you should pass CLASSINFO(YourViewClass) to the wxDocTemplate constructor so that it knows how to create an instance of this class.

If you do not wish to use the wxWidgets method of creating view objects dynamically, you must override wxDocTemplate::CreateView to return an instance of the appropriate class.

<H2>wxDocTemplate overview</H2>

Class: wxDocTemplate

The wxDocTemplate class is used to model the relationship between a document class and a view class. The application creates a document template object for each document/view pair. The list of document templates managed by the wxDocManager instance is used to create documents and views. Each document template knows what file filters and default extension are appropriate for a document/view combination, and how to create a document or view.

For example, you might write a small doodling application that can load and save lists of line segments. If you had two views of the data -- graphical, and a list of the segments -- then you would create one document class DoodleDocument, and two view classes (DoodleGraphicView and DoodleListView). You would also need two document templates, one for the graphical view and another for the list view. You would pass the same document class and default file extension to both document templates, but each would be passed a different view class. When the user clicks on the Open menu item, the file selector is displayed with a list of possible file filters -- one for each wxDocTemplate. Selecting the filter selects the wxDocTemplate, and when a file is selected, that template will be used for creating a document and view.

For the case where an application has one document type and one view type, a single document template is constructed, and dialogs will be appropriately simplified.

wxDocTemplate is part of the document/view framework supported by wxWidgets, and cooperates with the wxView, wxDocument and wxDocManager classes.

See the example application in samples/docview.

To use the wxDocTemplate class, you do not need to derive a new class. Just pass relevant information to the constructor including CLASSINFO(YourDocumentClass) and CLASSINFO(YourViewClass) to allow dynamic instance creation. If you do not wish to use the wxWidgets method of creating document objects dynamically, you must override wxDocTemplate::CreateDocument and wxDocTemplate::CreateView to return instances of the appropriate class.

NOTE: the document template has nothing to do with the C++ template construct.

<H2>wxDocManager overview</H2>

Class: wxDocManager

The wxDocManager class is part of the document/view framework supported by wxWidgets, and cooperates with the wxView, wxDocument and wxDocTemplate classes.

A wxDocManager instance coordinates documents, views and document templates. It keeps a list of document and template instances, and much functionality is routed through this object, such as providing selection and file dialogs. The application can use this class 'as is' or derive a class and override some members to extend or change the functionality. Create an instance of this class near the beginning of your application initialization, before any documents, views or templates are manipulated.

There may be multiple wxDocManager instances in an application.

See the example application in samples/docview.

<h2>wxCommand overview</H2>

Classes: wxCommand, wxCommandProcessor

wxCommand is a base class for modelling an application command, which is an action usually performed by selecting a menu item, pressing a toolbar button or any other means provided by the application to change the data or view.

Instead of the application functionality being scattered around switch statements and functions in a way that may be hard to read and maintain, the functionality for a command is explicitly represented as an object which can be manipulated by a framework or application. When a user interface event occurs, the application submits a command to a wxCommandProcessor object to execute and store.

The wxWidgets document/view framework handles Undo and Redo by use of wxCommand and wxCommandProcessor objects. You might find further uses for wxCommand, such as implementing a macro facility that stores, loads and replays commands.

An application can derive a new class for every command, or, more likely, use one class parameterized with an integer or string command identifier.

<H2>wxCommandProcessor overview</H2>

Classes: wxCommandProcessor, wxCommand

wxCommandProcessor is a class that maintains a history of wxCommand instances, with undo/redo functionality built-in. Derive a new class from this if you want different behaviour.

<H2>wxFileHistory overview</H2>

Classes: wxFileHistory, wxDocManager

wxFileHistory encapsulates functionality to record the last few files visited, and to allow the user to quickly load these files using the list appended to the File menu.

Although wxFileHistory is used by wxDocManager, it can be used independently. You may wish to derive from it to allow different behaviour, such as popping up a scrolling list of files.

By calling wxFileHistory::UseMenu() you can associate a file menu with the file history. The menu will then be used for appending filenames that are added to the history. Please notice that currently if the history already contained filenames when UseMenu() is called (e.g. when initializing a second MDI child frame), the menu is not automatically initialized with the existing filenames in the history and so you need to call AddFilesToMenu() after UseMenu() explicitly in order to initialize the menu with the existing list of MRU files. (otherwise an assertion failure is raised in debug builds). The filenames are appended using menu identifiers in the range wxID_FILE1 to wxID_FILE9.

In order to respond to a file load command from one of these identifiers, you need to handle them using an event handler, for example:

BEGIN_EVENT_TABLE(wxDocParentFrame, wxFrame)
    EVT_MENU(wxID_EXIT, wxDocParentFrame::OnExit)
    EVT_MENU_RANGE(wxID_FILE1, wxID_FILE9, wxDocParentFrame::OnMRUFile)
END_EVENT_TABLE()

void wxDocParentFrame::OnExit(wxCommandEvent& WXUNUSED(event))
{
    Close();
}

void wxDocParentFrame::OnMRUFile(wxCommandEvent& event)
{
      wxString f(m_docManager->GetHistoryFile(event.GetId() - wxID_FILE1));
      if (!f.empty())
        (void)m_docManager->CreateDocument(f, wxDOC_SILENT);
}

wxWidgets predefined command identifiers

To allow communication between the application's menus and the document/view framework, several command identifiers are predefined for you to use in menus.

    - wxID_OPEN (5000)
    - wxID_CLOSE (5001)
    - wxID_NEW (5002)
    - wxID_SAVE (5003)
    - wxID_SAVEAS (5004)
    - wxID_REVERT (5005)
    - wxID_EXIT (5006)
    - wxID_UNDO (5007)
    - wxID_REDO (5008)
    - wxID_HELP (5009)
    - wxID_PRINT (5010)
    - wxID_PRINT_SETUP (5011)
    - wxID_PREVIEW (5012)

<H3>Framework Overview</H3>
Editorworks divides the user interface into several rectangular regions. Each 
rectangular region has a corresponding Editorworks manager and associated factory. 
Additionally, the WorkArea is divided into sections, each being controlled by a 
LayoutManager and contains developer defined editors. 

*/



// the code below defines a IMPLEMENT_WXWIN_MAIN macro which you can use if
// your compiler really, really wants main() to be in your main program (e.g.
// hello.cpp). Now IMPLEMENT_APP should add this code if required.
#ifdef IMPLEMENT_WXWIN_MAIN
#undef IMPLEMENT_WXWIN_MAIN
#endif

// need to redirect the main to be a tr_main to be enVision.
#define IMPLEMENT_WXWIN_MAIN \
   __attribute__((visibility("default"))) int tr_main (int argc, char **argv) { return wxEntry(argc, argv); }

// Create a new application object: this macro will allow wxWidgets to create
// the application object during program execution (it's better than using a
// static object for many reasons) and also implements the accessor function
// wxGetApp() which will return the reference of the right type (i.e. MyApp and
// not wxApp)
 
/** @note IMPLEMENT_APP(className) is used in the wxWidgets 
    application class implementation file to make the application
    class known to wxWidgets for dynamic construction. You use
    this instead of the Old form: MyApp myApp; 
    the new form: IMPLEMENT_APP(MyApp)
*/ 
IMPLEMENT_APP( IdeApplication )

/** @note IMPLEMENT_CLASS(className, baseClassName) is used in
    a C++ implementation file to complete the declaration of a 
    class that has run-time type information. The same as 
    IMPLEMENT_ABSTRACT_CLASS.
*/
IMPLEMENT_CLASS(IdeApplication, wxApp)
 

// 128222 This function is used to supress the the warning messages
// (TestTool:23695): Gdk-WARNING **: gdkproperty-x11.c:300 invalid X atom: 8209592
// which occur from using ControlNotify in utlrt to report reset actions. 
// For unknown reasons, gdk often has issues with internal Xatoms during 
// the transport of the XClentMessage and emits this message to stderr. This
// is fixed in later versions of gtk/gdk. We'll capture and ignore it. 
#include <glib.h>
static void my_gnome_warnings  ( const gchar *, GLogLevelFlags, const gchar * /*message */, gpointer )
{
  // make the messages disappear...
  // fprintf ( stderr, "Got domain`%s` message `%s`\n", doma?doma:"NULL", messa?messa:"NULL" );
}

static void my_gnome_print_handler (const gchar * ) 
{
  // fprintf ( stderr, "Got print `%s`\n", messa?messa:"NULL" );
}

IdeApplication::IdeApplication() :
  m_plots(),     // array of plot/tabular objects 133179
  m_wks(),  // array of workspaces 
  m_name_num(0),        // counter for plot names
  m_obj_num(100),          // counter for plot handles
  m_plot_ws_names(),   // temporary -- so we can have multiple tabs of DAAD
  m_hot_workspace(-1),    // the hot/active workspace
  m_notebooktrans(0), 
  m_filmtrans(0), 
  m_screenshot(),
  m_syntaxModeVersion(0),
  m_workspaceTabHandleVersion(0),
  _created_bs(NULL) // 140515 MEM 2012-02-17
{

  //138212 supress g_print messages
  g_set_print_handler((GPrintFunc)my_gnome_print_handler );
  
  //128222 supress (TestTool:???): Gdk-WARNING **: gdkproperty-x11.c:300 invalid X atom: 8209592
  //by capturing them before they get out to stderr.
  g_log_set_handler ("Gdk", G_LOG_LEVEL_WARNING, (GLogFunc)my_gnome_warnings, NULL);
  // 138212 supress GnomePrintCupsPlugin-Message: The ppd file for the CUPS printer cp13 could not be loaded.
  g_log_set_handler ("GnomePrintCupsPlugin",(GLogLevelFlags)G_LOG_LEVEL_MESSAGE, (GLogFunc)my_gnome_warnings, NULL);
  //138212 supress  iconv does not support ppd character encoding: xxx  trying CSISOLatin1
  g_log_set_handler ("GnomePrint",(GLogLevelFlags)G_LOG_LEVEL_MESSAGE, (GLogFunc)my_gnome_warnings, NULL);
  g_log_set_handler ("GnomePrint",(GLogLevelFlags)G_LOG_LEVEL_WARNING, (GLogFunc)my_gnome_warnings, NULL);
  
  //138212 try a really big and gnomey hammer for all the messages that dont have a domain. 
  g_log_set_handler ( NULL, G_LOG_LEVEL_MESSAGE, (GLogFunc)my_gnome_warnings, NULL);
  g_log_set_handler ( NULL, G_LOG_LEVEL_WARNING, (GLogFunc)my_gnome_warnings, NULL);
  g_log_set_handler ( NULL, G_LOG_LEVEL_ERROR, (GLogFunc)my_gnome_warnings, NULL);

  // vsargsya 2014_02_27 SPR 151099 
  // to supress the following two messages when using libgnomeprintui for printing:
  // 1. Gtk-WARNING **: GtkSpinButton: setting an adjustment with non-zero page size is deprecated
  // 2. libgnomeprintui-CRITICAL **: gnome_paper_selector_load_paper_size: assertion `GNOME_IS_PAPER_SELECTOR (ps)' failed
  g_log_set_handler ("Gtk", G_LOG_LEVEL_WARNING, (GLogFunc)my_gnome_warnings, NULL);
  g_log_set_handler ( "libgnomeprintui", G_LOG_LEVEL_CRITICAL, (GLogFunc)my_gnome_warnings, NULL);
}
 
 
/** This must be provided by the application, and will usually 
    create the application's main window, optionally calling
    wxApp::SetTopWindow. You may use OnExit to clean up anything
    initialized here, provided that the function returns true.
    Notice that if you want to to use the command line processing 
    provided by wxWidgets you have to call the base class version 
    in the derived class OnInit().

    @return  bool true to continue processing, false to exit the
    application immediately.
*/
bool IdeApplication::OnInit()
{
  SetAppName ("ide");
  SetVendorName ("LTX Corporation");
  // initialization for plplot
  const char *cust_dir = getenv("CUSTOMER_DIR");
  if (cust_dir)
  {
      std::string plplot_dir = cust_dir;
#ifdef __x86_64__
      plplot_dir += "/lib64/vendor/plplot";
#else
      plplot_dir += "/lib/plplot";
#endif
      setenv ("PLPLOT_HOME", plplot_dir.c_str(), 0);
      setenv ("PLPLOT_DRV_DIR",  plplot_dir.c_str(), 0);
      setenv ("PLPLOT_LIB",  plplot_dir.c_str(), 0);
  }

#if wxUSE_SYSTEM_OPTIONS
    wxSystemOptions::SetOption(wxT("no-maskblt"), 1);
#endif
 
    wxInitAllImageHandlers();
#if wxUSE_LIBPNG
    wxImage::AddHandler(new wxPNGHandler);
#endif
#if wxUSE_LIBJPEG
    wxImage::AddHandler(new wxJPEGHandler);
#endif
#if wxUSE_GIF
    wxImage::AddHandler(new wxGIFHandler);
#endif

   //plot workspace service names
   m_plot_ws_names.Add( "DataAnalysis" );
   //   m_plot_ws_names.Add( "PlotWorkspaceBravo" );
   //   m_plot_ws_names.Add( "PlotWorkspaceCharlie" );
   //   m_plot_ws_names.Add( "PlotWorkspaceDelta" );
   //   m_plot_ws_names.Add( "PlotWorkspaceEcho" );
   //   m_plot_ws_names.Add( "PlotWorkspaceFoxtrot" );
   //  m_plot_ws_names.Add( "PlotWorkspaceGolf" );
   //   m_plot_ws_names.Add( "PlotWorkspaceHotel" );
   m_hot_workspace = -1;
   m_name_num = 0;  // plot auto name  number
   m_obj_num = 100; // plot object auto number
   //  SetAllPlotSites(); // enable all sites for viewing in plots
   
  //  wxFileSystem::AddHandler(new wxZipFSHandler);
   
   // CRASH HANDLER REPORT SETUP
   stgcore::CommUtils::CrashHandler::getInstance()->enableCrashReporting(true);
//   stgcore::CommUtils::CrashHandler::getInstance()->enableCoreDumps(true);
   stgcore::CommUtils::CrashHandler::getInstance()->setToolName("TestTool");
   stgcore::CommUtils::CrashHandler::getInstance()->setActionListSharing(true);

  stgcore::Encryption::StartClient();

   IdeFrame* frame = new IdeFrame(); // create application frame
   
#ifdef __WXGTK__ 
   DisplayP = (Display *)wxGetDisplay();
   WindowID = (Window)frame->GetId();  // this isnt right OR there is no handler for it.
   // fprintf ( stderr, "levelsToolApp::OnInit() DisplayP = %X, WindowID = %X\n", DisplayP, WindowID );
#endif

   frame->Layout ();  // open application frame
   frame->Show (true);
   SetTopWindow (frame);

 
   return true;
}


/** Override this member function for any processing which 
    needs to be done as the application is about to exit. 
    OnExit is called after destroying all application windows 
    and controls, but before wxWidgets cleanup. Note that 
    it is not called at all if OnInit failed.
    @return  the return value of this function is currently 
    ignored, return the same value as returned by the base
    class method if you override it.
*/
int IdeApplication::OnExit ()
{
  return 0;
}

int IdeApplication::NumPlots() const
{
  return m_plots.GetCount();
}
    
int IdeApplication::NumPlotWsNames() const
{
  return m_plot_ws_names.GetCount();
}

wxString IdeApplication::PlotWsName( int nn )
{
  if ( nn>= 0 && nn<m_plot_ws_names.GetCount() )
    return m_plot_ws_names[nn];
  
  return wxEmptyString;
} 

plot_proxy_object *IdeApplication::NewPlot ( int typ, const wxString &name )
{
  // check the name 
  plot_proxy_object *x1 = new plot_proxy_object ( typ, name );
  return x1;
}


#if 0 // don't use this, names are no longer guaranteed unique
plot_proxy_object *IdeApplication::ObtainPlot ( const wxString &name )
{
  int nn = 0;
  plot_proxy_object *obj=NULL;
  for ( nn=0; nn<m_plots.GetCount(); nn++)
    {
      obj = m_plots[nn];
      if (obj && obj->GetName().Cmp(name) == 0 ) 
	return m_plots[nn];
    }
  return NewPlot( PTOBJ_EMPTY, name );
}
#endif

plot_proxy_object *IdeApplication::GetPlotFromIndex( int nn )
{
  if ( nn < 0 || nn >= m_plots.GetCount() || m_plots.IsEmpty() ) 
    return NULL;
  return m_plots[nn];
}

plot_proxy_object *IdeApplication::GetPlotFromHandle( int handle ) 
{
  int nn = 0;
  plot_proxy_object *obj=NULL;
  for ( nn=0; nn<m_plots.GetCount(); nn++)
    {
      obj = m_plots[nn];
      if (obj && obj->GetHandle() == handle ) 
	return m_plots[nn];
    }
  return NULL;
}

plot_proxy_object *IdeApplication::GetPlotFromSyntaxHandle( int handle, const std::string &group ) 
{
  int nn = GetPlotIndexFromSyntaxHandle( handle, group );
  return GetPlotFromIndex( nn );
}

int IdeApplication::GetPlotIndexFromHandle( int handle ) const
{
  for ( int nn=0; nn<m_plots.GetCount(); nn++)
    {
      plot_proxy_object *obj = m_plots[nn];
      if (obj && obj->GetHandle() == handle ) 
	return nn;
    }
  return -1;
}

int IdeApplication::GetPlotIndexFromSyntaxHandle( int handle, const std::string &group ) const
{
  for ( int nn=0; nn<m_plots.GetCount(); nn++)
    {
      plot_proxy_object *obj = m_plots[nn];
      if (obj && ( obj->GetSyntaxHandle() == handle ) && ( group == obj -> GetGroup() ) ) 
          return nn;
    }
  return -1;
}

int IdeApplication::PushPlot (plot_proxy_object *myobj )
{
  if ( myobj )
    {
      myobj->SetHandle ( AutoHandle() );
      IncTransaction(UR_APP1_COMP);  // reason = plot was created
    }
  m_plots.Add ( myobj );
  return m_plots.GetCount() - 1; // assumed index
}

int IdeApplication::ClearVarsFromPlotHandle (int handle )
{
  plot_proxy_object *ppo = GetPlotFromHandle( handle ); 
  if (ppo)
    return ppo->Zap();
  return false;
}

int IdeApplication::RemovePlotHandle ( int whandle, int phandle, bool delete_from_syntax  )
{
  int nn=0, indx = GetPlotIndexFromHandle(phandle);
  
  for ( nn=0; nn<m_wks.GetCount(); nn++) // get it out of the workspaces
    {
      if ( m_wks[nn] ) m_wks[nn]->RemoveProxyHandle(phandle);
    }

  // and remove it from the plot list
  if ( indx >= 0 && indx < m_plots.GetCount() && !m_plots.IsEmpty() )
    {
      plot_proxy_object *foo = m_plots[indx];
      if (delete_from_syntax)
      {
          int syntaxHandle = foo->GetSyntaxHandle();
          if (syntaxHandle != -1) // This will be deleted by the messaging system
          {
              // only delete if no other plots use the same syntax mode handle
              bool found = false;
              for (int i = 0; i < m_plots.GetCount(); i++)
                  if (i != indx && m_plots[i] && m_plots[i]->GetSyntaxHandle() == syntaxHandle)
                  {
                      found = true;
                      break;
                  }
              if (!found) {
                  new DASyntaxModeOperationRequest(DASyntaxModeOperationRequest::DeletePlot, 
                                                   -1, syntaxHandle);
              }
          }
      }
      delete foo;
      m_plots[indx] = NULL;
      
      if (whandle == -1 || !IsLockedWs(whandle) ) // locked ws dont compress plot entries
      m_plots.RemoveAt(indx);

      IncTransaction(UR_APP1_COMP); // update the filmstrip
      return true;
    }
  return false;
}

// service to move vars within plots
int IdeApplication::MovePlotVar ( int src_plot_handle, int var_index, int dest_plot_handle ) 
{
  plot_proxy_object *src_plot = GetPlotFromHandle( src_plot_handle ); 
  plot_proxy_object *dest_plot = GetPlotFromHandle( dest_plot_handle ); 
  if ( src_plot && dest_plot )
    {
      int movr = src_plot->MoveVar (var_index, dest_plot); 
      return movr; // is ok
    }
  return 1; // didnt happen
} 

int IdeApplication::NumWorkspaces() const
{
  return m_wks.GetCount();
}

int IdeApplication::PushWorkspace ( workspace_proxy_object *myobj ) 
{
  if ( myobj )
    {
      IncTransaction(UR_APP1_COMP);
      myobj->SetHandle (AutoHandle());
      myobj->IncTransaction(UR_APP1_COMP);  // reason = ws was created
    }
  m_wks.Add ( myobj );
  return m_wks.GetCount() - 1; // assumed index
}

int IdeApplication::RemoveWorkspaceHandle ( int handle )
{
  if ( handle == m_hot_workspace ) // ita also the hot workspace
    m_hot_workspace = -1;

  int indx = GetWorkspaceIndexFromHandle (handle);
  if ( indx >= 0 && indx < m_wks.GetCount() && !m_wks.IsEmpty() )
    {
      workspace_proxy_object *wpo = m_wks [indx];
      if (wpo->IsLockedWs() ) // its locked, remove its contained plots
	{                     // this could use a dedicated method...
	  int nn = 0;
	  for ( nn=0; nn<10; nn++)
	    {
	      plot_proxy_object *ppn = wpo->GetProxy( nn );
	      if (ppn)
		{
		  RemovePlotHandle ( handle, ppn->GetHandle(), true ); 
		}
	    }
	}
    else
    {
      for (int nn=wpo->GetNumPlots()-1; nn>=0; --nn)
      {
        plot_proxy_object *ppo = wpo->GetProxy( nn );

        if (ppo)
        {
          // vector <int> ws_handles = ppo->GetWorkspaceList();
          // cout << "num workspaces where plot exists: " << ws_handles.size() << endl;
          
          // Delete the plot if it exists only in this one workspace
          // else, just remove the reference to the workspace from the plot object
          if (!ppo->IsPlotInMultipleWorkspaces())
          {
            //cout << "Removed plot: " << ppo->GetName() << endl;
            RemovePlotHandle ( wpo->GetHandle(), ppo->GetHandle(), true ); // Delete the plot
          }
          else                                              // Plot exists in more than one workspace, don't delete
            ppo->RemoveWorkspaceFromList(wpo->GetHandle()); // Just remove this workspace handle from the plot object
          //cout << "Successfully removed workspace handle" << endl;
        }
      }
    }
      // tell syntax mode to delete as well
      int syntaxHandle = wpo->GetSyntaxHandle();
      if (syntaxHandle != -1) {
          new DASyntaxModeOperationRequest(DASyntaxModeOperationRequest::DeleteWorkspace, syntaxHandle, -1);
      }
      delete wpo;
      m_wks [indx]=NULL;
      m_wks.RemoveAt(indx);
      IncTransaction(UR_APP1_COMP);
      return true;
    }
  return false;
}

int IdeApplication::AddWorkspacePlot ( int handle, int phandle ) 
{
  workspace_proxy_object *wpo = GetWorkspaceFromHandle( handle );
  plot_proxy_object *ppo = GetPlotFromHandle( phandle ); 
  if (wpo)
    {
      return wpo->AddProxy ( ppo, false );
    }
  return 0;
}

int IdeApplication::SetWorkspacePlot ( int handle, int phandle, int slot ) 
{
  workspace_proxy_object *wpo = GetWorkspaceFromHandle( handle );
  plot_proxy_object *ppo = GetPlotFromHandle( phandle ); 
  if (wpo)
    {
      return wpo->SetProxy( slot, ppo, false );
     }
  return false;
}

int IdeApplication::ClearWorkspaceSlot( int ws_handle, int slot, int and_remove )
{
  workspace_proxy_object *wpo = GetWorkspaceFromHandle( ws_handle );
  if (wpo)
    {
      if (and_remove)
	return wpo->RemoveSlot( slot );
      else
      return wpo->SetProxy( slot, NULL, false );
    }
  return false;
}

extern std::ostream &operator << (std::ostream &ost,  const utl_PlotWSSerializeData &val);
extern std::ostream &operator << (std::ostream &ost,  const utl_DataPlotSerializeData &val);
extern std::ostream &operator << (std::ostream &ost,  const SyntaxModeRegistry &val);


std::ostream &operator << (std::ostream &ost,  const SyntaxModeRegistry &val);
int GetPlotType ( const utl_DataPlotSerializeData& other)
{
    int rval = PTOBJ_EMPTY;
    switch (other.view)
    {
    case PLOT_DEFAULT_VIEW:
        {     
            switch (other.config.Type)
            {
            case WAVEFORM_PLOT:
            case WAVEFORM_HISTOGRAM:
            case WAVEFORM_3D:
                rval = PTOBJ_PLOT;
                break;
            case TEXT_PLOT:
                rval = PTOBJ_TEXT;
                break;
            case DEFAULT_BASIC_TYPE:
                {
                    if (!other.data_vector.empty())
                    {
                        switch (other.data_vector.front().config.Type)
                        {
                        case DEFAULT_PLOT_TYPE:
                        case SCATTER_PLOT:
                        case LINE_PLOT:
                        case STEP_PLOT:
                        case PAIRS_PLUSES_PLOT:
                        case PAIRS_CIRCLES_PLOT:
                        case PAIRS_LINE_PLOT:
                        case PAIRS_LINE_PLUSES_PLOT:
                        case PAIRS_LINE_CIRCLES_PLOT:
                        case SPECTRUM_PLOT:
                        case HISTOGRAM_PLOT:
                            rval = PTOBJ_PLOT;
                            break;
                        case BINARY_RADIX:
                        case OCTAL_RADIX:
                        case DECIMAL_RADIX:
                        case HEX_RADIX:
                        case SCIENTIFIC_FORMAT:
                        case ENGINEERING_FORMAT:
                        case VARIABLE_WIDTH:
                        case FIXED_WIDTH:
                            rval = PTOBJ_TEXT;
                            break;
                        case HTML_STRING:
			  rval = PTOBJ_HTML;
			  break;
                        default:
                            rval = PTOBJ_EMPTY;
                        }
                    }
                }
                break;
            case HTML_PLOT:
                rval = PTOBJ_HTML;
            }
        }
        break;
    case PLOT_TEXT_VIEW:    rval = PTOBJ_TEXT; break;
    case PLOT_SHEET_VIEW:   rval = PTOBJ_TEXT; break;
    case PLOT_WAVE_VIEW:    rval = PTOBJ_PLOT; break;
    }
    return rval;
}


bool IdeApplication::
UpdateFromSyntaxMode ( const SyntaxModeRegistry* registry )
{
    if (!registry)
        return false;

    // don't update data analysis if we are in a protected program AND in non remote debug
    if (stgcore::Encryption::IsProtectedProgram() && !stgcore::Encryption::IsRemoteDebug())
        return false;

    if (registry->GetTransactionCount() != m_syntaxModeVersion)
    {

        std::vector<utl_PlotWSSerializeData> ws = registry->Workspaces();
        //
        // remove syntax mode workspaces which are no longer in the registry
        for ( int nn=0; nn<m_wks.GetCount(); nn++)
        {
            int syntaxHandle = m_wks[nn] ? m_wks[nn]->GetSyntaxHandle() : -1;
            if (syntaxHandle != -1 && !registry->HasWorkspace(syntaxHandle))
            {
                RemoveWorkspaceHandle (m_wks[nn]->GetHandle());
                nn--;
            }
        }
        //
        // remove syntax mode plots which are no longer in the registry
        for( int nn=0; nn< m_plots.GetCount(); nn++)
        {
            if ( m_plots[nn] != NULL )
            {
                int syntaxHandle = m_plots[nn]->GetSyntaxHandle();
                std::string group = m_plots[nn]->GetGroup().mb_str();
                auto reg_plots = registry -> Plots();
                int npl = reg_plots.size();
                bool found = false;
                for (int pi = 0; pi < npl; pi++) 
                {
                    if ((reg_plots[pi].handle == syntaxHandle) && (reg_plots[pi].group == group)) 
                    {
                        found = true;
                        break;
                    }
                }
                if (found == false)
                {
	            RemovePlotHandle (-1, m_plots[nn]->GetHandle());
                    nn--;
                }
            }
        }
        //
        // Add/Update the workspaces which are in the registry
        for (vector<utl_PlotWSSerializeData>::const_iterator workspaceIter = ws.begin(); 
              workspaceIter != ws.end(); workspaceIter++)
            UpdateFromSyntaxMode (*workspaceIter);
        //
        // Add/Update the plots which are in the registry. These are only the
        // plots which are not included in syntax mode workspaces, the plots
        // which are in workspaces were updated as part of the workspace update
        std::vector<utl_DataPlotSerializeData> plots = registry->Plots();
        for (vector<utl_DataPlotSerializeData>::const_iterator plotIter = plots.begin(); 
              plotIter != plots.end(); plotIter++)
            UpdateFromSyntaxMode (*plotIter);
        //
        // Set the Hot Workspace if specified
        int hot_ws_handle = -1;
        if (registry->GetWorkspaceTabHandleVersion() != m_workspaceTabHandleVersion)
        {
            workspace_proxy_object *hot_ws = 
                GetWorkspaceFromSyntaxHandle(registry->GetWorkspaceTabHandle());
            if (hot_ws)
            {
                SetHotWorkspace (hot_ws);
                hot_ws_handle = hot_ws -> GetHandle();
            }
            m_workspaceTabHandleVersion = registry->GetWorkspaceTabHandleVersion();
        }
        //
        // Update the version ID
        m_syntaxModeVersion = registry->GetTransactionCount();
        //
        // Refresh the displays
        UnisonFrame * uframe = UnisonGetFrame();
        ewDocManager *docmgr = (uframe) ? uframe->GetDocManager() : NULL; 
        IdePlotDocument *plotdoc = (docmgr) ? (IdePlotDocument*)docmgr->FindDocument(PlotWsName(0), ewDOCVIEW_SERVICE ) : NULL;  
        if (plotdoc == NULL)
            plotdoc = (IdePlotDocument*)docmgr->CreateService(PlotWsName(0), wxDOC_SILENT, ewOS_UNKNOWN );
        if (plotdoc)
            plotdoc->UpdateAllViews();
        if ((hot_ws_handle >= 0) && (hot_ws_handle != GetHotWorkspaceHandle(true))) // It is possible that the delete of a workspace will reset the hot tab
        {
            SetHotWorkspaceHandle(hot_ws_handle);
            if (plotdoc)
                plotdoc->UpdateAllViews();
        }
        
        return true;
    }
    return false;
}

//
// Search for plots that have the same syntax mode handle as the argument
// and invoke UpdateFromSyntaxMode on each. If none exist, create one.
bool IdeApplication::
UpdateFromSyntaxMode ( const utl_DataPlotSerializeData& other )
{
    bool found = false;
    for ( int nn=0; nn<m_plots.GetCount(); nn++)
    {
        if (m_plots[nn] && m_plots[nn]->GetSyntaxHandle() == other.handle)
        {
            m_plots[nn]->UpdateFromSyntaxMode (other);
            found = true;
        }
    }
    if (!found)
    {
        plot_proxy_object *plot = NewPlot (GetPlotType(other), other.name);
        plot->UpdateFromSyntaxMode (other);
    }
    return true;
}

//
// Search for workspaces that have the same syntax mode handle as the argument
// and invoke UpdateFromSyntaxMode on each. If none exist, create one.
bool IdeApplication::
UpdateFromSyntaxMode ( const utl_PlotWSSerializeData& other)
{
    workspace_proxy_object *obj=NULL;
    bool found = false;
    for ( int nn=0; nn < m_wks.GetCount(); nn++)
    {
        if (m_wks[nn] && m_wks[nn]->GetHandle() == other.handle ) 
        {
            m_wks[nn]->UpdateFromSyntaxMode (other);
            found = true;
        }
    }
    if (!found)
    {
        workspace_proxy_object *ws = ObtainWorkspace (other.tabName);
        ws->UpdateFromSyntaxMode(other);
    }
    return true;
}

workspace_proxy_object *IdeApplication::GetWorkspaceFromIndex( int nn )
{
  if ( nn < 0 || nn >= m_wks.GetCount() || m_wks.IsEmpty() ) return NULL;
  return m_wks[nn];
}

workspace_proxy_object *IdeApplication::GetWorkspaceFromHandle( int handle )
{
  int nn = 0;
  workspace_proxy_object *obj=NULL;
  for ( nn=0; nn<m_wks.GetCount(); nn++)
    {
      obj = m_wks[nn];
      if (obj && obj->GetHandle() == handle ) 
	return m_wks[nn];
    }
  return NULL;
}

workspace_proxy_object *IdeApplication::GetWorkspaceFromSyntaxHandle( int handle )
{
  int nn = GetWorkspaceIndexFromSyntaxHandle(handle);
  return GetWorkspaceFromIndex(nn);
}

int IdeApplication::GetWorkspaceIndexFromHandle( int handle ) const 
{
  int nn = 0;
  workspace_proxy_object *obj=NULL;
  for ( nn=0; nn<m_wks.GetCount(); nn++)
    {
      obj = m_wks[nn];
      if (obj && obj->GetHandle() == handle ) 
	return nn;
    }
  return -1;
}

int IdeApplication::GetWorkspaceIndexFromSyntaxHandle( int syntaxModeHandle ) const 
{
  int nn = 0;
  workspace_proxy_object *obj=NULL;
  for ( nn=0; nn<m_wks.GetCount(); nn++)
    {
      obj = m_wks[nn];
      if (obj && obj->GetSyntaxHandle() == syntaxModeHandle ) 
	return nn;
    }
  return -1;
}

void IdeApplication::SetHotWorkspace ( workspace_proxy_object *ws ) 
{
  if (ws)
    SetHotWorkspaceHandle ( ws->GetHandle() );
  else SetHotWorkspaceHandle ( -1 );
}

void IdeApplication::SetHotWorkspaceHandle ( int hot )
{
  m_hot_workspace = hot;
}

int IdeApplication::GetHotWorkspaceHandle( bool can_be_locked )
{
  workspace_proxy_object *hws = GetWorkspaceFromHandle( m_hot_workspace ); 
  if ( hws && (hws->IsLockedWs() == true) && (can_be_locked == false) )
    return -1;

  return m_hot_workspace;
}

workspace_proxy_object *IdeApplication::GetHotWorkspace( bool can_be_locked )
{
  workspace_proxy_object *hws = GetWorkspaceFromHandle( m_hot_workspace ); 
  if ( hws && (hws->IsLockedWs() == true) && (can_be_locked == false) )
    return NULL;
  return hws;
}  

// support for locked workspaces
bool IdeApplication::IsLockedWs( int handle )
{
  if (handle < 0 ) return false;

  workspace_proxy_object *ws = GetWorkspaceFromHandle( handle );
  if (ws)
    return ws->IsLockedWs();
  
  return false;
}

bool IdeApplication::PlotInLockedWs ( int phandle )
{
  // search all ws, if the handle is found in a locked one, return true.
  int nn = 0;
  workspace_proxy_object *obj=NULL;
  for ( nn=0; nn<m_wks.GetCount(); nn++)
    {
      obj = m_wks[nn];
      if (obj && obj->IsLockedWs() )
	{ 
	  plot_proxy_object *ppo = obj->GetProxyByHandle( phandle );
	  if (ppo)
	    return true;
	}
    }
  return false;
}




// get non-locked or ws not loaded from file
workspace_proxy_object *IdeApplication::GetOtherWorkspace()
{
  int nn = 0;
  workspace_proxy_object *obj=NULL;
  for ( nn=0; nn< m_wks.GetCount(); nn++)
    {
      obj = m_wks[nn];
      if (obj 
	  && obj->IsLockedWs() == false   // not locked ws
	  //    || obj->GetSyntaxHandle() == -1 ) // not syntax mode plot
	  ) // not a loaded plot?
 	return m_wks[nn];
    }
  return ObtainWorkspace("");
}


workspace_proxy_object *IdeApplication::ObtainWorkspace( const wxString &name )
{
  int nn = 0;
  workspace_proxy_object *obj=NULL;
  if (!name.IsEmpty())  // try to find it first, if not empty
    {
      for ( nn=0; nn< m_wks.GetCount(); nn++)
	{
	  obj =  m_wks[nn];
	  if (obj && obj->GetName().Cmp(name) == 0 ) 
	    return m_wks[nn];
	}
    }
  wxString MyName = "Workspace";
  if ( !name.IsEmpty() ) MyName = name;
  AutoNameWS ( MyName );
  workspace_proxy_object *w1 = new workspace_proxy_object( MyName );
  PushWorkspace ( w1 );
  return w1;
}

void IdeApplication::AutoNameWS ( wxString &name )
{
  // the string can already have contents,
  // append unique stuff on it
  m_name_num++;
  name.Append ( wxString::Format ( "_%d", m_name_num)  );
}
 
int IdeApplication::AutoHandle()
{
  m_obj_num++;
  return m_obj_num;
}


 
void IdeApplication::DebugDump ( const wxString &mess )
{
  wxLogMessage( wxT("IdeApplication::DebugDump()  0x%tX %s"),  (uintptr_t)this, mess.c_str() );
      int nn = 0;
      for( nn=0; nn< m_plots.GetCount(); nn++)
	wxLogMessage( wxT("    m_plots[%d] %d = `%s` 0x%tX"),
		      nn, m_plots[nn] ? m_plots[nn]->GetPType():-1, 
		      m_plots[nn] ? m_plots[nn]->GetName().c_str():"NULL", (uintptr_t)(m_plots[nn]) );
      for( nn=0; nn< m_wks.GetCount(); nn++)
	wxLogMessage( wxT("    m_wks[%d] = `%s` 0x%tX"),
		      nn, m_wks[nn]? m_wks[nn]->GetName().c_str():"NULL", (uintptr_t)(m_wks[nn]) );
       wxLogMessage( "\n" );
  
}


int IdeApplication::ClearWorkspace( int ws_handle ) 
{
    IncTransaction(UR_APP1_COMP);
  workspace_proxy_object *wpo = GetWorkspaceFromHandle( ws_handle );
  if (wpo)
    {
      return wpo->Zap();
    }
  return false;
}


signed int IdeApplication::GetNotebookTransaction() const
{
    return m_notebooktrans;
}

signed int IdeApplication::GetFilmTransaction() const
{
    return m_filmtrans;
}

void IdeApplication::IncTransaction( unsigned int reason )
{
    if (reason == UR_APP1_COMP)
    {
        m_notebooktrans++;
        m_filmtrans++;
    }
    else if (reason == UR_APP2_DATA)
    {
        m_filmtrans++;
    }
}



// =========================================================
//
//   plot_proxy_object  -- the data container for a plot or tabular entry
//
// =========================================================

plot_proxy_object::plot_proxy_object(int typ, const wxString &name )
  :  m_vars(),          // array of plot elements
     m_handle(NO_PTOBJ_HANDLE), // unique handle of this object
     m_displaytrans(0), // does the main display need a refresh
     m_thumbtrans(0),   // does thumbnail need a refresh
     m_titletrans(0),
     m_name (name),     // name of the object
     m_ptype(typ),      // is it empty, plot, text 
     m_group("Debug"),  // group/context name for the object
     m_grouphandle(0),  // handle for group -- Debug group is always 0
     m_locked(false),   // flag that the user wants this data persistant
     m_axisConfig (3, vector<DAPlotAxisConfig>(1,DAPlotAxisConfig())), // init to 3 vectors (one for each axis) with 1 element each
  m_namemode(0),
    m_syntaxModeVersion(0),
    m_syntaxModeHandle(-1)
{  
    IdeApplication *ea = (IdeApplication *)wxTheApp;
    if (ea)
        ea->PushPlot (this);
}

plot_proxy_object::plot_proxy_object( const plot_proxy_object& other )
  :  m_vars(),          // array of plot elements
     m_handle(NO_PTOBJ_HANDLE), // unique handle of this object
     m_displaytrans(0), // does the main display need a refresh
     m_thumbtrans(0),   // does thumbnail need a refresh
     m_titletrans(0),
     m_name (other.m_name),     // name of the object
     m_ptype(other.m_ptype),      // is it empty, plot, text 
     m_group(other.m_group),  // group/context name for the object
     m_grouphandle(other.m_grouphandle),  // handle for group
     m_locked(other.m_locked),   // flag that the user wants this data persistant
     m_config (other.m_config),
     m_axisConfig (3, vector<DAPlotAxisConfig>(1,DAPlotAxisConfig())),
     m_namemode(other.m_namemode),
     m_syntaxModeVersion(other.m_syntaxModeVersion),
     m_syntaxModeHandle(other.m_syntaxModeHandle)
{
  // generate a group handle
  if (!m_group.IsEmpty()) m_grouphandle = ev_Hash( m_group.c_str(), m_group.Len() );
  else m_grouphandle = 0;  

    IdeApplication *ea = (IdeApplication *)wxTheApp;
    if (ea)
        ea->PushPlot (this);

    for (int i = 0; i < other.m_vars.GetCount(); i++)
        AddVar (*other.m_vars[i]);

    for (int i = 0; i < other.GetNumAxisConfig(::X_PLOT_AXIS); i++)
         SetAxisConfig (::X_PLOT_AXIS, i, other.GetAxisConfig (::X_PLOT_AXIS, 0));

    for (int i = 0; i < other.GetNumAxisConfig(::Y_PLOT_AXIS); i++)
        SetAxisConfig (::Y_PLOT_AXIS, i, other.GetAxisConfig (::Y_PLOT_AXIS, 0));

    for (int i = 0; i < other.GetNumAxisConfig(::Z_PLOT_AXIS); i++)
        SetAxisConfig (::Z_PLOT_AXIS, i, other.GetAxisConfig (::Z_PLOT_AXIS, 0));

}

plot_proxy_object::~plot_proxy_object() 
{
    for (int i = 0; i < m_vars.GetCount(); i++)
        delete m_vars[i];
}

// apply usable configuration to plot
void plot_proxy_object::UpdateDefaultConfiguration()  
{
}

void plot_proxy_object::AddVar ( const wxString &name, const wxString &file, int line, int position, int args )
{
  if ( m_namemode == 0 && m_vars.GetCount() == 0) // autorename plot 
    {
      wxString newname;
      if ( m_ptype == PTOBJ_EMPTY )
	newname = name;
      else if ( m_ptype == PTOBJ_PLOT )
	{
	  newname = "Plot_";
	  newname.Append ( name );
	}
      else if ( m_ptype == PTOBJ_TEXT )
	{
	  newname = "Text_";
	  newname.Append ( name );
	}
      SetName ( newname, 1 ); // set the new name and tag it so it wont get autonamed again
    }
 
  m_vars.Add ( new plot_element (name, m_handle, DHFullData, file, line, position, args) );

  UpdateDefaultConfiguration();  

  IncTransaction(UR_PLT3_COMP);
}

void plot_proxy_object::AddVar ( DAHandle *entry, int args )
{
  if (entry)
    {
      m_vars.Add ( new plot_element (entry, m_handle, DHFullData, args) );
      IncTransaction(UR_PLT3_COMP);
    }
}

void plot_proxy_object::AddVar ( const plot_element &other )
{
    m_vars.Add ( new plot_element (other, m_handle, DHFullData) );
    IncTransaction(UR_PLT3_COMP);
}

bool plot_proxy_object::GetReceivesUpdates() // true if any of the vars in this plot will get updated by the test program
{
    for (int nn = 0; nn < m_vars.GetCount(); nn++)
        if (m_vars[nn] && m_vars[nn]->GetReceivesUpdates())
            return true;
    return false;
}

// move plot_element
int plot_proxy_object::MoveVar ( int var_index, plot_proxy_object *dest_proxy )  
{
  if ( dest_proxy ) 
    {
      plot_element *pe = GetArrayVar(var_index); // get the plot_element[var_index]  
      if (pe)
	{
	  dest_proxy->AddVar ( *pe );  // and add it to the dest_proxy
	  m_vars[var_index] = NULL; // remove it from the local list.
	  m_vars.RemoveAt(var_index ); // remove space in container
	  return 0;
	}
    }
  return 1; // failed
}

void plot_proxy_object::SetName ( const wxString &name, int user ) 
{
  m_name = name; 
  m_namemode = user; 
  IncTransaction( UR_PLT1_DATA ); // reason - data changed
  //
  // this change requires the filmstrip be redrawn, so
  // bump the applications transaction count
  IdeApplication *ea = (IdeApplication *)wxTheApp;
  if (ea)
      ea->IncTransaction( UR_APP2_DATA );
}

void plot_proxy_object::SetGroup ( const wxString &name )
{
  m_group = name; 
  // generate a group handle
  if (!m_group.IsEmpty()) m_grouphandle = ev_Hash( m_group.c_str(), m_group.Len() );
  else m_grouphandle = 0;
  //
  // this change requires the filmstrip be redrawn, so
  // bump the applications transaction count
  IdeApplication *ea = (IdeApplication *)wxTheApp;
  if (ea)
      ea->IncTransaction( UR_APP2_DATA );
}


void plot_proxy_object::SetPType ( int val )
{ 
  m_ptype = val; 
  IncTransaction( UR_PLT1_DATA ); // reason - data changed
}

int plot_proxy_object::NumVars() const
{
  return m_vars.GetCount();
}

int plot_proxy_object::Zap() // clears the variables out of the object
{
  //     for (vector<plot_element*>::iterator m_varsIter = m_vars.begin(); m_varsIter != m_vars.end(); m_varsIter++)
  //         if (*m_varsIter)
  //             delete *m_varsIter;
  m_workspaceHandles.clear();
  m_vars.Clear();
  IncTransaction(UR_PLT3_COMP);
  return 0;
}

plot_element *plot_proxy_object::GetArrayVar( int nn ) 
{
  if (nn >= 0 && nn < m_vars.GetCount() && m_vars[nn] != NULL )
    return m_vars[nn];
  
  return NULL;
}

DAHandle* plot_proxy_object::GetVar( int nn )
{
  if (nn >= 0 && nn < m_vars.GetCount() && m_vars[nn] != NULL)
    return m_vars[nn]->GetVar();
  
  return NULL;
}

UTL::BasicVar plot_proxy_object::GetData( int nn )
{
  if (nn >= 0 && nn < m_vars.GetCount() && m_vars[nn] != NULL)
    return m_vars[nn]->GetData();

  return UTL_VOID;
}

bool plot_proxy_object::HasValidData( int nn )
{
    if (nn == -1) // -1 means check to see if any var has valid data
    {
        for (int i = 0; i < m_vars.GetCount(); i++)
            if (m_vars[i]->HasValidData())
                return true;
    }
    else  if (nn >= 0 && nn < m_vars.GetCount() && m_vars[nn] != NULL)
      return m_vars[nn]->HasValidData();
  return false;
}


wxString plot_proxy_object::GetVariableName( int nn )
{
  wxString rval = "NoName";
  if (!m_vars.IsEmpty() && nn >= 0 && nn < m_vars.GetCount() && m_vars[nn] != NULL)
  {
      if (m_vars[nn]->getLocked())
          rval = "[L]";
      else if (m_vars[nn]->GetReceivesUpdates() == false)
          rval = "[F]";
      else
          rval = "";
      rval.Append (m_vars[nn]->getName());
  }
  return rval;
}

int plot_proxy_object::DeleteVar( int nn )
{
  if ( !m_vars.IsEmpty() && nn >= 0 && nn < m_vars.GetCount() )
    {
      plot_element *foo = m_vars[nn]; 
      delete foo;  // remove element
      m_vars[nn] = NULL;
      m_vars.RemoveAt(nn); // remove space in container
      IncTransaction( UR_PLT3_COMP ); // reason = composition, plot deleted var 
      return true;
    }
  return false;
}

int plot_proxy_object::PromoteType ( int typ ) 
{
  if (typ != GetPType() )
    {
      SetPType ( typ );
      int nn=0;
      for (nn=0; nn<m_vars.GetCount(); nn++) // reregister thumb data
	{
	  plot_element *mype = m_vars[nn];
	  if (mype)
	    {
	      if (typ ==PTOBJ_PLOT ) 
		mype->SetThumbDependency ( GetHandle(), DHPlotThumbData );
	      else if (typ ==PTOBJ_TEXT ) 
		mype->SetThumbDependency ( GetHandle(), DHTabularThumbData );
	    } 
	}
      IncTransaction(UR_PLT1_DATA); // reason, plot data changed 
    }
  return GetPType ();
}


int plot_proxy_object::GetVariableIndexBySyntaxHandle ( SyntaxHandle syntaxHandle )
{
    for (int idx = 0; idx < m_vars.size(); idx++)
    {
        if (syntaxHandle == m_vars[idx]->getSyntaxHandle())
            return idx;
    }
    return -1;
}

int plot_proxy_object::GetVariableIndexByElement ( plot_element *element)
{
    for (int idx = 0; idx < m_vars.size(); idx++)
        if (m_vars[idx] == element)
            return idx;
    return -1;
//    int rval = m_vars.Index (element);
//    return  (rval != wxNOT_FOUND) ? rval : -1;
}

void plot_proxy_object::
SetLocked ( bool sc ) 
{ 
    m_locked = sc; 
    IncTransaction( UR_PLT3_COMP ); // reason = composition, plot locked
    int nn=0;
    for (nn=0; nn<m_vars.GetCount(); nn++)
      if (m_vars[nn])
	m_vars[nn]->setLocked(sc);
}

bool plot_proxy_object::
GetLocked() const { 
    return m_locked; 
}

void plot_proxy_object::IncTransaction( unsigned int reason ) 
{
    switch (reason)
    {
    case UR_PLT3_COMP:
        m_titletrans++;
        m_displaytrans++;
        m_thumbtrans++;
        break;
    case UR_VAR1_DATA:
    case UR_VAR2_CFG:
    case UR_VAR3_OTHR:
    case UR_VAR4:
    case UR_PLT1_DATA:
    case UR_PLT2_VAR:
    case UR_PLT4_OTHR:
    default:
        m_displaytrans++;
        m_thumbtrans++;
        break;
    }
}
 
void plot_proxy_object::NotifyNewData (int usage_handle)
{
    for (int nn=0; nn<m_vars.GetCount(); nn++)
    {
       if (m_vars[nn] && m_vars[nn]->IsThumbHandle (usage_handle))
           m_thumbtrans++;
       if (m_vars[nn] && m_vars[nn]->IsPlotHandle (usage_handle))
            m_displaytrans++;
    }
}

void plot_proxy_object::NotifyRemoveVariable (int usage_handle)
{
    for (int nn=0; nn<m_vars.GetCount(); nn++)
    {
       if (m_vars[nn] && (m_vars[nn]->IsThumbHandle (usage_handle) || m_vars[nn]->IsPlotHandle (usage_handle)))
       {
           IdeApplication *ea = (IdeApplication *)wxTheApp;
           if (ea)
               ea->SetPlotStatus ( wxString::Format ("Variable: %s is not of a supported type.", 
                                                     GetVariableName(nn).c_str()));
           DeleteVar (nn);
       }
    }
}

signed int plot_proxy_object::GetDisplayTransaction() const
{
    return m_displaytrans;
}

signed int plot_proxy_object::GetThumbnailTransaction() const
{
    return m_thumbtrans;
}

signed int plot_proxy_object::GetTitleTransaction() const
{
    return m_titletrans;
}

/*
 * This method adds the workspace handle to the plot's list of unique locations.
 */ 
void plot_proxy_object::AddWorkspaceToList (int wsh)
{
  m_workspaceHandles.push_back(wsh);  
}

/*
 * This method removes the workspace handle from the plot's list of unique locations.
 * 
 * Returns:  TRUE      If the handle was removed successfully
 *           FALSE     If the handle was not removed (or did not exist)
 */ 
bool plot_proxy_object::RemoveWorkspaceFromList (int wsh)
{
  bool removed_workspace = false;
  
  for (vector<int>::iterator it = m_workspaceHandles.begin(); it!=m_workspaceHandles.end(); ++it) 
  {
    if (*it == wsh)
    {
      m_workspaceHandles.erase(it);  
      removed_workspace = true;
      break;
    }
  }
  return (removed_workspace);
}

/*
 * This method checks whether or not a plot exists in multiple workspaces
 * 
 * Returns:  TRUE      Plot exists in more than one workspace
 *           FALSE     Plot exists in           one workspace
 */ 
bool plot_proxy_object::IsPlotInMultipleWorkspaces ()
{
  bool multiple_workspaces = false;
  // A crash was seen here by closing all plots and creating a new one, exact sequence of events unknown
  if (m_workspaceHandles.empty())
    return multiple_workspaces;
  vector<int>::iterator it = m_workspaceHandles.begin();
  int first_handle         = *it;
  
  for (it = m_workspaceHandles.begin()+1; it<m_workspaceHandles.end(); ++it) 
  {
    if (*it != first_handle)
    {
      multiple_workspaces = true;
      //cout << "plot_proxy_object::IsPlotInMultipleWorkspaces   Plot is in multiple workspaces" << endl;
      break;
    }
  }
  return (multiple_workspaces);
}

void plot_proxy_object::DebugDump ( const wxString &mess )
{
      wxLogMessage( wxT("plot_proxy_object::DebugDump() `%s` handle=%d 0x%tX  %s"),
		    m_name.c_str(), m_handle, (uintptr_t)this, mess.c_str() );
      wxLogMessage( wxT("   type=%d, m_displaytrans=%d, m_titletrans=%d, m_thumbtrans=%d, group=%s "), 
		    m_ptype, m_displaytrans, m_titletrans, m_thumbtrans, m_group.c_str() );
      int nn=0;
      char inc[80];
      for (nn=0; nn<m_vars.GetCount(); nn++)
	{
	  sprintf ( inc, "    Var[%d]", nn );
          m_vars[nn]->DebugDump( inc );

	}

}

 









workspace_proxy_object::workspace_proxy_object( const wxString &name)
  : m_name (name),
    m_handle(NO_WS_HANDLE),
    m_plots(),
    m_hot_plot_handle(NO_PTOBJ_HANDLE),
    m_hot_text_handle(NO_PTOBJ_HANDLE),  
    m_transaction(0),  // has data changed
    m_autoname(0),
    m_syntaxModeVersion(0),
    m_syntaxModeHandle(-1),
    m_lockedws(false)
{
}

workspace_proxy_object::~workspace_proxy_object() 
{
}

void workspace_proxy_object::IncTransaction( unsigned int reason ) 
{
  m_updatereason |= reason;  // add the reason, if known
  m_transaction++;
}
 
signed int workspace_proxy_object::GetTransaction() const
{
  return m_transaction;
}

void workspace_proxy_object::SetName (const wxString &name) 
{
  m_name = name;
//  IncTransaction(UR_WKS1_DATA); // reason ws data changed
}

const wxString &workspace_proxy_object::GetName() const // 144051 vsargsya 2013-07-03
{
  return m_name;
}

void workspace_proxy_object::SetHandle( int handle ) 
{
  m_handle = handle;
}

int workspace_proxy_object::GetHandle() const
{
  return m_handle;
}

int workspace_proxy_object::GetSyntaxHandle() const
{
  return m_syntaxModeHandle;
}

void workspace_proxy_object::SetHotPlot ( plot_proxy_object *obj, bool and_inc )
{
  if ( obj ) 
    m_hot_plot_handle = obj->GetHandle();
  else m_hot_plot_handle = NO_PTOBJ_HANDLE;
}

void workspace_proxy_object::SetHotText ( plot_proxy_object *obj, bool and_inc ) 
{
  if ( obj ) 
    m_hot_text_handle = obj->GetHandle();
  else m_hot_text_handle = NO_PTOBJ_HANDLE;
}

void workspace_proxy_object::SetHotPlotHandle ( int handle, bool and_inc)
{
  m_hot_plot_handle = handle;
}

void workspace_proxy_object::SetHotTextHandle ( int handle, bool and_inc) 
{
  m_hot_text_handle = handle;
}

plot_proxy_object *workspace_proxy_object::GetHotPlot()
{
  IdeApplication *ea = (IdeApplication *)wxTheApp;
  if (ea && m_hot_plot_handle != NO_PTOBJ_HANDLE )
    return ea->GetPlotFromHandle(m_hot_plot_handle );
  return NULL;
}

plot_proxy_object *workspace_proxy_object::GetHotText() 
{
  IdeApplication *ea = (IdeApplication *)wxTheApp;
  if (ea && m_hot_text_handle != NO_PTOBJ_HANDLE )
    return ea->GetPlotFromHandle(m_hot_text_handle );
  return NULL;
}

int workspace_proxy_object::GetHotPlotHandle () const
{
  return m_hot_plot_handle;
}

int workspace_proxy_object::GetHotTextHandle () const
{
  return m_hot_text_handle;
}

int workspace_proxy_object::NumProxy() const 
{
  return m_plots.GetCount();
}

int workspace_proxy_object::AddProxy ( plot_proxy_object *obj, bool make_hot )
{
//   wxLogMessage( wxT("workspace_proxy_object::AddProxy(%X,%d) current number of plots = %d"), 
// 		obj, make_hot, m_plots.GetCount() );

  if ( m_plots.GetCount() < MAX_WS_PTOBJS )
    {
      int nvalid = 0;
      for (int ii = 0; ii < m_plots.GetCount(); ii++)
        if (m_plots[ii] != nullptr)
            nvalid++;
      if (nvalid == 0)   // if the array is empty, there is no reason to preserve locked plots
          m_plots.Clear();
      m_plots.Add(obj);
      obj->AddWorkspaceToList(this->GetHandle());
      if (make_hot)
	{
	  if (obj && ( obj->GetPType() == PTOBJ_EMPTY || obj->GetPType() == PTOBJ_PLOT ) ) 
	    SetHotPlot(obj);
	  if (obj && ( obj->GetPType() == PTOBJ_EMPTY || obj->GetPType() == PTOBJ_TEXT ) ) 
	    SetHotText(obj);
	}
      IncTransaction(UR_WKS4_COMP); // reason composition, added plot
      return m_plots.GetCount() - 1;
    }
  else
    {
      // now handle the error condition downstream based on the return value.
      //   wxLogMessage( wxT("workspace_proxy_object::AddProxy(%X) fails, number of plots = %d"), 
      //		    obj, m_plots.GetCount() );
    }

  return NO_PTOBJ_HANDLE;
}

int workspace_proxy_object::AddProxy ( plot_proxy_object *obj, wxRect layout, bool make_hot )
{
    int idx = AddProxy (obj);
    if (idx != NO_PTOBJ_HANDLE)
        {
            obj->AddWorkspaceToList(this->GetHandle());
            if (m_custom.size() <= idx)
                m_custom.resize(idx+1);
            m_custom[idx] = layout;
        }
    return idx;
}

int workspace_proxy_object::SetProxy ( int slot, plot_proxy_object *obj, bool make_hot )
{
  if ( slot >= 0 
       && slot < m_plots.GetCount() 
       && slot < MAX_WS_PTOBJS
       && !m_plots.IsEmpty() )
    {
      m_plots[slot] = obj;
      if (make_hot)
	{
	  if (obj && ( obj->GetPType() == PTOBJ_EMPTY || obj->GetPType() == PTOBJ_PLOT ) ) 
	    SetHotPlot(obj);
	  if (obj && ( obj->GetPType() == PTOBJ_EMPTY || obj->GetPType() == PTOBJ_TEXT ) ) 
	    SetHotText(obj);
	} 
      IncTransaction(UR_WKS4_COMP); // reason composition, added plot
      return true;
    }
  else if ( m_plots.IsEmpty() && slot == 0 )  // can be a set operation 
    {
      m_plots.Add(obj);
      obj->AddWorkspaceToList(this->GetHandle());
      if (make_hot)
	{
	  if (obj && ( obj->GetPType() == PTOBJ_EMPTY || obj->GetPType() == PTOBJ_PLOT ) ) 
	    SetHotPlot(obj);
	  if (obj && ( obj->GetPType() == PTOBJ_EMPTY || obj->GetPType() == PTOBJ_TEXT ) ) 
	    SetHotText(obj);
	} 
      IncTransaction(UR_WKS4_COMP); // reason composition, added plot
      return true;
    }
  else 
    {
      wxLogMessage( wxT("workspace_proxy_object::SetProxy(slot=%d,%tX) fails, number of plots = %zu"), 
		    slot, (uintptr_t)obj, m_plots.GetCount() );
    }
  return false;
}

plot_proxy_object *workspace_proxy_object::GetProxy( int slot ) 
{
  if ( slot >= 0 && slot < m_plots.GetCount() && !m_plots.IsEmpty() && m_plots[slot] )
    return m_plots[slot];
  return NULL;
}

int workspace_proxy_object::GetProxyHandle( int slot )
{
  if ( slot >= 0 && slot < m_plots.GetCount() && !m_plots.IsEmpty() && m_plots[slot] )
    return m_plots[slot]->GetHandle();
  return NO_PTOBJ_HANDLE;
}

plot_proxy_object *workspace_proxy_object::GetProxyByHandle( int handle ) 
{
  int nn = 0;
  for ( nn=0; nn<m_plots.GetCount(); nn++ )
    {
      if ( m_plots[nn] && m_plots[nn]->GetHandle() == handle )
	{
	  return m_plots[nn]; 
	}
    }
  return NULL;
}

plot_proxy_object *workspace_proxy_object::GetProxyBySyntaxHandle( int syntaxModeHandle ) 
{
  int nn = 0;
  for ( nn=0; nn<m_plots.GetCount(); nn++ )
  {
      if ( m_plots[nn] && m_plots[nn]->GetSyntaxHandle() == syntaxModeHandle )
      {
          return m_plots[nn]; 
      }
  }
  return NULL;
}


// removes handle, true if handle was present
// fyi : ignores the fact that there may be duplicates.
bool workspace_proxy_object::RemoveProxyHandle( int handle ) 
{
  int nn = 0;
  bool didit = false;
  for ( nn = (m_plots.GetCount()-1); nn >= 0; nn-- ) // go backwards so we can delete
    {                                                //   array elements without losing count
      if ( GetProxyHandle(nn) == handle )
	{
	  if (handle == m_hot_plot_handle) m_hot_plot_handle = NO_PTOBJ_HANDLE;
	  if (handle == m_hot_text_handle) m_hot_text_handle = NO_PTOBJ_HANDLE;
	  
	  m_plots[nn] = NULL;
	  if ( !IsLockedWs() )  // locked ws dont remove spaces
	    m_plots.RemoveAt(nn);

	  //          m_plots.Detach(nn); // remove plot from array, but don't delete it
 	  didit = true;       // we changed something
	}
    }

  if ( didit ) // handle was found
      IncTransaction(UR_WKS4_COMP); // reason composition, removed plot

  return didit;	 
}

// Locked workspaces can only be set from syntax mode.
void workspace_proxy_object::SetLockedWs ( bool val ) 
{
  m_lockedws = val;
}

int workspace_proxy_object::NumCustom() const 
{
  return m_custom.size();
}

wxRect workspace_proxy_object::GetCustom( int slot )
{
    return (m_custom.size() > slot) ? m_custom[slot] : wxRect(0, 0, 0, 0);
}

bool workspace_proxy_object::RemoveSlot( int slot ) 
{
  if ( slot >= 0 && slot < m_plots.GetCount() )
    {
      m_plots[slot] = NULL;
      if ( !IsLockedWs() )  // locked ws dont remove spaces
      m_plots.RemoveAt( slot );
      IncTransaction(UR_WKS4_COMP); 
      return true;
    }
  return false;
}

void workspace_proxy_object::AutoNamePlot ( wxString &name )
{
  // the string can already have contents,
  // append unique stuff on it
  m_autoname++;
  name.Append ( wxString::Format ( "_%d", m_autoname )  );
}

bool workspace_proxy_object::
UpdateFromSyntaxMode ( const utl_PlotWSSerializeData& other)
{
    IdeApplication *ea = (IdeApplication *)wxTheApp;
    if (!ea)
        return false; // should never happen
    if (other.version != m_syntaxModeVersion)
    {
        // only set up configuration if the workspace is brand new. This prevents interactive
        // changes to the configuration from being overwritten by later syntax mode updates
        if (m_syntaxModeHandle != other.handle)
        {
            m_name = other.tabName;
            m_syntaxModeHandle = other.handle;
        }

        // PAR HELP - what if they switched from locked to unlocked or vice versa?
        //            what if the layout changed?

        if (other.locked)
        {
	    SetLockedWs ( true );  // tag this workspace_proxy_object as locked.
            for (vector<utl_PlotWSSerializeData::LockedDataPlotStruct>::const_iterator lockedPlotsIter = other.lockedPlots.begin(); lockedPlotsIter != other.lockedPlots.end(); lockedPlotsIter++)
            {
                // update the plot itself
                ea->UpdateFromSyntaxMode (lockedPlotsIter->plot);
                // add it to the workspace if necessary
                if (GetProxyBySyntaxHandle(lockedPlotsIter->plot.handle) == NULL)
                {
                    plot_proxy_object *plot = ea->GetPlotFromSyntaxHandle (lockedPlotsIter->plot.handle, lockedPlotsIter->plot.group );
                    utl_DataPlot::Rectangle rect = lockedPlotsIter->rect;
                    wxRect layout (wxPoint(rect.p1.x, rect.p1.y), wxPoint(rect.p2.x, rect.p2.y));
                    AddProxy(plot, layout);
                }
            }
        }
        else
        {
	    SetLockedWs ( false );  // tag this workspace_proxy_object as unlocked.
            for (vector<utl_PlotWSSerializeData::UnlockedDataPlotStruct>::const_iterator unlockedPlotsIter = other.unlockedPlots.begin(); unlockedPlotsIter != other.unlockedPlots.end(); unlockedPlotsIter++)
            {
                if (unlockedPlotsIter->valid)
                {
                    // update the plot itself
                    ea->UpdateFromSyntaxMode (unlockedPlotsIter->plot);
                    // add it to the workspace if necessary
                    if (GetProxyBySyntaxHandle(unlockedPlotsIter->plot.handle) == NULL)
                    {
                        plot_proxy_object *plot = ea->GetPlotFromSyntaxHandle (unlockedPlotsIter->plot.handle, unlockedPlotsIter->plot.group );
                        AddProxy(plot);
                    }
                }
            }
        }
        m_syntaxModeVersion = other.version;
        return true;
    }
    else
        return false;
}

void plot_proxy_object::SetConfig (DAPlotConfig config) 
{
    IncTransaction(UR_WKS3_PLOT); // plot config changed
    m_config = config; 
}

bool plot_proxy_object::CheckAxisConfig (::PLOT_AXIS axis, int idx)
{
    if (axis >= m_axisConfig.size())
        return false;

    if (idx >= 0 && idx >= m_axisConfig[axis].size() && idx < 100)
        m_axisConfig[axis].insert(m_axisConfig[axis].begin()+idx, DAPlotAxisConfig());
    return true;
}

DAPlotAxisConfig plot_proxy_object::
GetAxisConfig (::PLOT_AXIS axis, int idx) const
{
    if (idx < 0 || idx >= GetNumAxisConfig(axis))
        return DAPlotAxisConfig();

    return m_axisConfig[axis][idx];
}

int plot_proxy_object::
GetNumAxisConfig (::PLOT_AXIS axis) const
{
    return m_axisConfig[axis].size();
}

void plot_proxy_object::
SetAxisConfig (::PLOT_AXIS axis, int idx, DAPlotAxisConfig config)
{
    CheckAxisConfig (axis, idx);
    m_axisConfig[axis][idx] = config; 
    IncTransaction(UR_WKS3_PLOT); // plot config changed
}

DAPlotDataConfig plot_proxy_object::
GetElementConfig ( int idx )
{
    return m_vars[idx]->GetConfig();
}

void plot_proxy_object::
SetElementConfig ( int idx, DAPlotDataConfig config )
{
    m_vars[idx]->SetConfig(config);
    IncTransaction(UR_VAR2_CFG); // data config changed
}

bool plot_proxy_object::
UpdateFromSyntaxMode ( const utl_DataPlotSerializeData& other)
{
    if (other.version != m_syntaxModeVersion)
    {
        // This will re-write the axis configuration every time from
        // syntax mode.  SPR 164542
        if (true) //m_syntaxModeHandle != other.handle)
        {
            m_name = other.name.c_str();
            m_config = DAPlotConfig(other.config);
            m_syntaxModeHandle = other.handle;
            m_group = other.group.c_str();

	    // generate a group handle
	    if (!m_group.IsEmpty()) m_grouphandle = ev_Hash( m_group.c_str(), m_group.Len() );
	    else m_grouphandle = 0;  

            m_ptype = GetPlotType (other);
            for (utl_DataPlotSerializeData::axis_map_type::const_iterator axisIter = other.axis_config.begin(); axisIter != other.axis_config.end(); axisIter++)
            {
                UTL::PLOT_AXIS axis = axisIter->first.first;
                int axis_idx = axisIter->first.second;
                DAPlotAxisConfig axis_config = DAPlotAxisConfig(axisIter->second);
                SetAxisConfig (axis, axis_idx, axis_config);
            }
        }
        for (vector<utl_DataPlotSerializeData::DataStruct>::const_iterator data_vectorIter = other.data_vector.begin(); data_vectorIter != other.data_vector.end(); data_vectorIter++)
        {
            SyntaxHandle syntaxHandle = SyntaxHandle(other.handle, data_vectorIter->id);
            int idx = GetVariableIndexBySyntaxHandle(syntaxHandle);
            if (idx == -1)
            {
                DAHandle *var = DAHandle::ObtainDAHandle (syntaxHandle, data_vectorIter->name);
                AddVar(var);
                idx = GetVariableIndexBySyntaxHandle(syntaxHandle);
                DAPlotDataConfig config(data_vectorIter->config);
                SetElementConfig ( idx, config );
            }
        }
        m_syntaxModeVersion = other.version;

//          bool show_in_finder; // PAR - HELP
        return true;
    }
    else
        return false;
}

void workspace_proxy_object::DebugDump (  const wxString &mess  )
{
       wxLogMessage( wxT("workspace_proxy_object::DebugDump() `%s` handle=%d 0x%tX  %s"),
		     m_name.c_str(), m_handle, (uintptr_t)this, mess.c_str() );
      wxLogMessage( wxT("    m_transaction=%d, hotplot=%d, hottext=%d"), 
		    m_transaction, m_hot_plot_handle, m_hot_text_handle );
      int nn=0;
      for( nn=0; nn< m_plots.GetCount(); nn++)
	{
	  wxLogMessage( wxT("   plot[%d] = "), nn);
	  if ( m_plots[nn] ) m_plots[nn]->DebugDump("from workspace_proxy_object");
	  
// 	wxLogMessage( wxT("   plot[%d] = `%s` 0x%X"),
// 		      nn, m_plots[nn]? m_plots[nn]->GetName().c_str():"NULL", m_plots[nn] );
	}
      wxLogMessage( "\n" );
   
}

// clears plots out of workspace
int workspace_proxy_object::Zap()  
{
  int nn = 0;
  for ( nn=0; nn<m_plots.GetCount(); nn++ ) // do the work of clear
    {
      // plot_proxy_object *foo = m_plots[nn];
      //delete foo;
      m_plots[nn] = NULL;
    }
  m_plots.Clear();
  m_hot_plot_handle = NO_PTOBJ_HANDLE;
  m_hot_text_handle = NO_PTOBJ_HANDLE;
  IncTransaction(UR_WKS4_COMP); // reson composition, removed plots
  return true;
}


#if 0 
// interface to control plot view sites
// this should be the max sites in the test prog...
void IdeApplication::SetAllPlotSites()
{
  int nn=0;
  for ( nn=0; nn<UTL::MAX_SUPPORTED_SITES; nn++)
    m_plotsites[nn] = true;
}

void IdeApplication::SetPlotSite1()
{
  int nn=0;
  for ( nn=0; nn<UTL::MAX_SUPPORTED_SITES; nn++)
    if (nn==1) m_plotsites[nn] = true;
    else 
      m_plotsites[nn] = false;
}

void IdeApplication::SetPlotSite ( int site, bool state )
{
  if ( site>= 1 && site < UTL::MAX_SUPPORTED_SITES )
    m_plotsites[site] = state; 
}

bool IdeApplication::GetPlotSite ( int site )
{
  if ( site>= 1 && site < UTL::MAX_SUPPORTED_SITES )
    return m_plotsites[site]; // array of plot view sites
  return false;
}


int IdeApplication::GetNthSite ( int index )  // returns viewable sites in order
{
  int count = -1;
  int validsite = -1;
  for ( int nn=1; nn< UTL::MAX_SUPPORTED_SITES; nn++)
    {
      if ( m_plotsites[nn] == true ) // count valid sites
	{
	  validsite = nn; 
	  count++;
	}
      if ( index == count ) return validsite;
    }
  return -1;
}

#endif

void IdeApplication::SetPlotStatus( const wxString &str, int bkg_color ) // update the status bar with the text string
{
    UnisonFrame * uframe = UnisonGetFrame();
    ewDocManager *docmgr = (uframe) ? uframe->GetDocManager() : NULL; 
    IdePlotDocument *plotdoc = (docmgr) ? (IdePlotDocument*)docmgr->FindDocument(PlotWsName(0), ewDOCVIEW_SERVICE ) : NULL;  
    IdePlotView *viewx = (plotdoc) ? (IdePlotView*)plotdoc->GetFirstView() : NULL;
    if (viewx)
        viewx->SetPlotStatus (str, bkg_color);
}


const wxImage &IdeApplication::TakeScreenshot ( wxWindow *target, int off1, int off2 )
{
  if (target == NULL)
    { 
      return m_screenshot; // no screenshots today
    }

  wxPoint framepos = target->GetScreenPosition();
  wxSize framesize = target->GetClientSize();
  
  target->Refresh(); // force some redraws
  target->Update(); // force some more stuff
  wxTheApp->Yield(); // let the events get processed

  //... NOW you can take the picture... 3-8-2010
  
  //the size is for the wxFrame, the window border and titlebar
  // heights need to be added, if supplied
  if ( off1 > 0 || off2 > 0 ) 
    framesize.IncBy ( off1, off2 ); // shotgun it
  
  wxBitmap bitmap( framesize.GetWidth(), framesize.GetHeight(), -1);
  if ( bitmap.Ok() ) 
    {
      wxMemoryDC memDC;
      memDC.SelectObject(bitmap);      
      wxScreenDC screenDC;
      memDC.Blit(0, 0, framesize.GetWidth(), framesize.GetHeight(), &screenDC, framepos.x, framepos.y);
      m_screenshot = bitmap.ConvertToImage();
      m_screenshot.SetOption(wxIMAGE_OPTION_QUALITY, 96); // if we convert, make it hi quality
    }
  return m_screenshot;
}



std::ostream &operator << (std::ostream &ost,  const utl_PlotAxisConfig &val)
{
     ost << " Mode=" << val.Mode << " Label=" << val.Label
         << " Units=" << val.Units << " Mult=" << val.Multiplier << " Offset=" << val.Offset << " TT=" << val.TotalTicks
         << " NMT=" << val.NumMajorTicks << " Width=" << val.Width << " Prec=" << val.Precision
         << " Min=" << val.Min << " Max=" << val.Max << " DisplayAsLog=" << val.DisplayAsLog;
    return ost;
}

std::ostream &operator << (std::ostream &ost,  const utl_PlotConfig &val)
{
     ost << "title=" << val.Title << " subtitle=" << val.SubTitle << " type=" << val.Type;
     ost << " bg=" << val.BGColor << " persistence=" << val.Persistence;
     ost << " legend=" << val.Legend;
     ost << (val.EnableVertGrid ? ",VertGrid" : ",NoVertGrid");
     ost << (val.EnableHorizGrid ? ",HorizGrid" : ",NoHorizGrid");
     ost << "swap x/y=" << val.SwapXandY << ", ";
     return ost;
}

std::ostream &operator << (std::ostream &ost,  const utl_DataPlotSerializeData &val)
{
    ost << "Plot: " << val.name << " hdl=" << val.handle << " tc=" << val.version;
    ost << " view=" << val.view << " config=(" << val.config << ")" << endl; 
    ost << "Axes:" << endl;
    for (utl_DataPlotSerializeData::axis_map_type::const_iterator axisIter = val.axis_config.begin(); axisIter != val.axis_config.end(); axisIter++)
    {
        ost << "Axis=" << axisIter->first.first;
        ost << " which=" << axisIter->first.second;
        utl_PlotAxisConfig val = axisIter->second;
        ost << val << endl;
    }
    ost << " Data: " << endl;
    for (vector<utl_DataPlotSerializeData::DataStruct>::const_iterator dataIter = val.data_vector.begin(); dataIter != val.data_vector.end(); dataIter++)
    {
        ost << dataIter->name << "(id=" << dataIter->id << ",";
        ost << "type=" << dataIter->config.Type << ", ";
        ost << "color=" << dataIter->config.Color << ", ";
        ost << "width=" << dataIter->config.Width << ", ";
        ost << "precision=" << dataIter->config.Precision << ", ";
        ost << "axes=" << dataIter->config.XAxisIndex << "," 
            << dataIter->config.YAxisIndex << "," 
            << dataIter->config.ZAxisIndex << "), " << endl;
    }
    return ost;
}

std::ostream &operator << (std::ostream &ost,  const utl_PlotWSSerializeData &val)
{
    ost << "Workspace: tabName=" <<  val.tabName << endl
    << " hdl=" << val.handle 
    << " tc=" << val.version << endl;
    if (val.locked)
    {
        ost << "Locked plots:" << endl;
        for (std::vector<utl_PlotWSSerializeData::LockedDataPlotStruct>::const_iterator plotsIter = val.lockedPlots.begin(); plotsIter != val.lockedPlots.end(); plotsIter++)
            ost << plotsIter->plot << endl;
    }
    else
    {
        ost << "Unlocked plots:" << endl;
        for (std::vector<utl_PlotWSSerializeData::UnlockedDataPlotStruct>::const_iterator plotsIter = val.unlockedPlots.begin(); plotsIter != val.unlockedPlots.end(); plotsIter++)
            if (plotsIter->valid)
                ost << plotsIter->plot << endl;
    }
    return ost;
}

std::ostream &operator << (std::ostream &ost,  const SyntaxModeRegistry &val)
{
    ost << "SyntaxModeRegistry: tc=" << val.GetTransactionCount() << endl;
    std::vector<utl_DataPlotSerializeData> plots = val.Plots();
    for (std::vector<utl_DataPlotSerializeData>::const_iterator plotsIter = plots.begin(); plotsIter != plots.end(); plotsIter++)
    {
        ost << *plotsIter << endl;
    }
    std::vector<utl_PlotWSSerializeData> workspaces = val.Workspaces();
    for (std::vector<utl_PlotWSSerializeData>::const_iterator workspaceIter = workspaces.begin(); workspaceIter != workspaces.end(); workspaceIter++)
    {
        ost << *workspaceIter << endl;
    }    return ost;
}  

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
