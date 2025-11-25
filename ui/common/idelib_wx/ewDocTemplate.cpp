//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Val  Greene
// Module: xbin.cxx
// Created: Jun 02, 2005
// Description:  source code for the re-engineered docview
//   framework to make the core be non-file based.
//

#ifndef EWDOCVIEWH
#include "EWDocView.h"
#endif
 
#ifndef _WX_APP_H_BASE_
#include "wx/app.h"
#endif
#ifndef   _WX_CONFBASE_H_
#include "wx/confbase.h"
#endif
#ifndef _WX_FILEH__
#include "wx/file.h"
#endif
#ifndef   _WX_FFILE_H_
#include "wx/ffile.h"
#endif
#ifndef _WX_FILEDLG_H_BASE_
#include "wx/filedlg.h"
#endif
#ifndef _WX_INTL_H_
#include "wx/intl.h"
#endif
#ifndef _WX_LOG_H_
#include "wx/log.h"
#endif
#ifndef _WX_MENU_H_BASE_
#include "wx/menu.h"
#endif
#ifndef _WX_PRINTDLG_H_BASE_
#include "wx/printdlg.h"
#endif
#ifndef _WX_PRNTBASEH__
#include "wx/prntbase.h"
#endif
#ifndef _WX_WXSTRINGH__
#include "wx/string.h"
#endif
#ifndef _WX_UTILSH__
#include "wx/utils.h"
#endif
#ifndef _WX_MSGDLG_H_BASE_
#include "wx/msgdlg.h"
#endif
#ifndef _WX_CHOICDLG_H_BASE_
#include "wx/choicdlg.h"
#endif
#ifndef _WX_DC_H_BASE_
#include "wx/dc.h"
#endif
#ifndef _WX_DIALOG_H_BASE_
#include "wx/dialog.h"
#endif

#ifndef UTILITY_H
#endif

#if wxUSE_STD_IOSTREAM
#include "wx/ioswrap.h"
#if wxUSE_IOSTREAMH
#include <fstream.h>
#else
#include <fstream>
#endif
#else
#include "wx/wfstream.h"
#endif

#ifndef UNISON_FRAMEWORK_H
#include <UnisonFramework.h>
#endif

#ifndef ENVISIONSUPPORTH
#include <enVisionSupport.h>
#endif

#include "encryption/EncryptionInterface.h"
#include "encryption/IsEncryptedFile.h"
#include "4gl/privacy_wrappers/IsDisplayAccessAllowed.h"

#include <boost/filesystem.hpp>
namespace bfs = boost::filesystem;

// ----------------------------------------------------------------------------
// wxWidgets macros
// ----------------------------------------------------------------------------
 
IMPLEMENT_ABSTRACT_CLASS(ewDocTemplate, wxObject)
 
// ----------------------------------------------------------------------------
// function prototypes
// ----------------------------------------------------------------------------

static inline wxString FindExtension(const wxChar *path);
 
// ----------------------------------------------------------------------------
// local functions
// ----------------------------------------------------------------------------


/** FindExtension is a utility function for ewDocTemplate 
    @param path is the full path to the file (or object)
    @return will return the extension string (minus the dot) if it has any
*/
static wxString FindExtension(const wxChar *path)
{
  wxString ext;
  // This function splits a full file name into components: the path 
  // (including possible disk/drive specification under Windows), 
  // the base name and the extension. Any of the output parameters 
  // (path, name or ext) may be NULL if you are not interested in the 
  // value of a particular component.
  wxSplitPath(path, NULL, NULL, &ext);
  
  // VZ: extensions are considered not case sensitive - is this really a good
  //     idea?
  return ext.MakeLower();
}



/**
   ewDocTemplate
   @param manager  A ptr to the docmanager for which this template was created.
   @param type declared type of template ewDOCVIEW_FILE, ewDOCVIEW_OBJECT or ewDOCVIEW_SERVICE
   @param descr  A short description of this template.
   @param filter  The file filter (such as *.txt) to be used in file selector dialogs, unused for obj,services. 
   @param dir  The default directory for files of this type. This fiels is unused for obj,services.
   @param ext  The default extension for files of this type. For objects, it is
             the ev_type name, for services, it is the name of the service.
   @param docTypeName  The named type of the document associated with this template. For objects it  
             is the ev_type name, and services, the name of the service.
   @param viewTypeName  The named type of the view associated with this template.
   @param docClassInfo  Run-time class information for dynamic document creation
   @param viewClassInfo  Run-time class information for dynamic view creation
   @param flags  The flags passed to the constructor. flags are :
      - ewTEMPLATE_VISIBLE can be shown in user dialogs (default)
      - ewTEMPLATE_NONEW has no New... ability 
      - ewTEMPLATE_NOSAVE has no Save or save as ability  
*/
ewDocTemplate::ewDocTemplate(ewDocManager *manager,
			     const ewTemplateType type, 
			     const wxString& descr,
			     const wxString& filter,
			     const wxString& dir, 
			     const wxString& ext,
			     const wxString& docTypeName,
			     const wxString& viewTypeName,
			     wxClassInfo *docClassInfo,
			     wxClassInfo *viewClassInfo, 
           bool canReOpen,
			     signed int flags,
           int docHistory,
			     int *menuEnables )
  :  m_canReOpen(canReOpen),
     m_flags(flags),
     m_type(type),
     m_description(descr),
     m_defaultExt(ext),
     m_fileFilter (filter),
     m_directory(dir),
     m_docTypeName(docTypeName),
     m_viewTypeName(viewTypeName),
     m_documentManager(manager ),
     m_docClassInfo(docClassInfo),
     m_viewClassInfo(viewClassInfo),
     m_ExtNumber(0),
     m_document_history(docHistory),
     m_menuEnables (menuEnables)
{ 
  m_documentManager->AssociateTemplate(this);

  if (m_type == ewDOCVIEW_OBJECT )  // hmmm there should be a pattern for this.
    {
   
      if ( m_defaultExt.Cmp("TestGroup") == 0 )  //  143919 2012-08-08 MEM Test templates are named TestGroup
	SetExtensionNumber ( ewOS_OBJTEST ); 
      else if ( m_defaultExt.Cmp("ApplicationLibrary") == 0 ) 
	SetExtensionNumber ( ewOS_OBJAPPLIB ); 
      else if ( m_defaultExt.Cmp("ImmediateMode") == 0 ) 
	SetExtensionNumber ( ewOS_OBJIMMMODE ); 
      else if ( m_defaultExt.Cmp("FunctionCall") == 0 ) 
        SetExtensionNumber ( evOS_OBJFUNCCALL ); 
      else if ( m_defaultExt.Cmp("WaferDescriptor") == 0 ) 
        SetExtensionNumber ( evOS_OBJWAFERDESCRIPTOR ); 
	  else if ( m_defaultExt.Cmp("LimitTable") == 0 ) 
        SetExtensionNumber ( evOS_LIMITTABLE ); 
	  else if ( m_defaultExt.Cmp("ConcurrentTestGroup") == 0 )  //  143919 2012-08-08 MEM CTest templates are named ConcurrentTestGroup
        SetExtensionNumber ( ewOS_OBJCONCURTEST );
    else if ( m_defaultExt.Cmp("DeviceSetup") == 0 )
        SetExtensionNumber ( evOS_OBJDEVICE_SETUP );
    }
  else if (m_type == ewDOCVIEW_SERVICE )
    {
      if ( m_defaultExt.Cmp("Console") == 0 ) 
	SetExtensionNumber ( ewOS_SERVCONSOLE ); 
      else if ( m_defaultExt.Cmp("Project") == 0 ) 
	SetExtensionNumber ( ewOS_SERVPROJECT  ); 
      else if ( m_defaultExt.Cmp("Compile") == 0 ) 
	SetExtensionNumber ( ewOS_SERVCOMPILE ); 
      else if ( m_defaultExt.Cmp("Debug") == 0 ) 
	SetExtensionNumber ( ewOS_SERVDEBUG ); 
      else if ( m_defaultExt.Cmp("Tags") == 0 ) 
	SetExtensionNumber ( ewOS_SERVTAGS ); 
      else if ( m_defaultExt.Cmp("Directory") == 0 ) 
	SetExtensionNumber ( ewOS_SERVDIR ); 
      else if ( m_defaultExt.Cmp("FindInFiles") == 0 ) 
	SetExtensionNumber ( ewOS_SERVFINDINFILES ); 
      else if ( m_defaultExt.Cmp("ShellCmd") == 0 ) 
	SetExtensionNumber ( ewOS_SERVSHELLCMD ); 
      else if ( m_defaultExt.Cmp("Doxygen") == 0 ) 
	SetExtensionNumber ( ewOS_SERVDOXYGEN ); 
      else if ( m_defaultExt.Cmp("Bin List") == 0 ) 
        SetExtensionNumber ( evOS_SERVBIN ); 
      else if ( m_defaultExt.Cmp("GlobalPaths") == 0 ) 
        SetExtensionNumber ( evOS_SERVGLOBALPATH ); 
      else if ( m_defaultExt.Cmp("ObjectPrivacy") == 0 ) 
        SetExtensionNumber ( evOS_PRIVACYFLAGS ); 
    }

//   fprintf ( stderr,"ewDocTemplate::ewDocTemplate( %s %d ) %s %d\n", 
// 	    GetDescription().c_str(),
// 	    m_type,
// 	    GetDefaultExtension().c_str(),
// 	    GetExtensionNumber() );
}

/** destructor - removes this template from the docmanager
 */
ewDocTemplate::~ewDocTemplate()
{
  m_menuEnables = NULL;
  m_documentManager->DisassociateTemplate(this);
}


#ifdef UNUSED_IDE_LIB_CODE
/** GetMenuSettings() returns the menu settings that this
    type of template supports. It uses this data for menu composition
    and management */
int *ewDocTemplate::GetMenuEnables() { return m_menuEnables; }
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
void ewDocTemplate::SetMenuEnables( int *mset) { m_menuEnables = mset; }
#endif // UNUSED_IDE_LIB_CODE


/** is the template visible in the user interface
 */
bool ewDocTemplate::IsVisible() const 
{ 
  return ((m_flags & ewTEMPLATE_VISIBLE) == ewTEMPLATE_VISIBLE); 
}

#ifdef UNUSED_IDE_LIB_CODE
/** does the template support save or save as operations
 */
bool ewDocTemplate::IsSave() const 
{ 
  return ((m_flags & ewTEMPLATE_NOSAVE ) != ewTEMPLATE_NOSAVE ); 
}
#endif // UNUSED_IDE_LIB_CODE

/** does the template support new operations
 */
bool ewDocTemplate::IsNew() const 
{
  return ((m_flags & ewTEMPLATE_NONEW ) != ewTEMPLATE_NONEW ); 
}

/** does the template support both new open and save operations
 */
bool ewDocTemplate::IsWritable() const 
{ 
  return ((m_flags & (ewTEMPLATE_NOSAVE | ewTEMPLATE_NONEW) ) != (ewTEMPLATE_NOSAVE | ewTEMPLATE_NONEW) ); 
}

/** Tries to dynamically construct an object of the right class.
    Creates a new instance of the associated document class. If you have not 
    supplied a wxClassInfo parameter to the template constructor, you will 
    need to override this function to return an appropriate document instance.
    This function calls wxDocTemplate::InitDocument which in turns calls 
    wxDocument::OnCreate.
    @param path  the location of the document in the file system
    @param userflags  are additional user flags to pass to lower objects
    @return ewDocument * pointer to a document, or NULL if it fails
 */
ewDocument *ewDocTemplate::CreateDocument(const wxString& path, const ewContext *context, signed int userflags)
{
  // If the program is protected, check access to the file or base symbol
  // See SPR 186649 for details on why this check was changed
  if (stgcore::Encryption::IsProtectedProgram())
  {
    // Boost filesystem exists can throw exceptions for OS / device related errors
    // If one of those occurs but we were passed a base symbol, we want to still check TR_FindSymbol
    bool fileExists = false;

    try
    {
      // If the path is a file, verify that we have access to it
      if (bfs::exists(path.c_str()))
      {
        // If the file is protected, return
        if (!stgcore::Encryption::IsRemoteDebug()
            && stgcore::Encryption::IsEncryptedFile(path.c_str()))
            return nullptr;
        fileExists = true;
      }
    }
    catch(...) {}

    // Otherwise, if the file does not exist...
    if (!fileExists)
    {
      // verify if we have access to the base symbol
      try
      {
        // If we can't get shared memory (such as if the service_loop has not started yet), return early
        // This will mean that if the user is in debug mode and the service loop is taking awhile to restart,
        // opening base symbols won't work until the service loop has released the semaphore
        if (!UnisonCanAccessSharedMemory())
          return nullptr; // don't deadlock

        SharedMemory::lock shmLock;
        // check if there is a symbol and it's not allowed so we shouldn't be creating this object
        BaseSymbol* bsym = TR_FindSymbol(path.c_str());
        // For some objects set to private, they still have viewable data so we still want to open those
        // Ex. LimitTable
        if (bsym && !stgcore::PrivacyWrappers::IsPartialDisplayAccessAllowed(bsym))
          return nullptr;
      }
      // If there were any exceptions, assume we do not have access
      catch(...)
      {
        return nullptr;
      }
    }
  }

  ewDocument *doc = DoCreateDocument();
  if ( doc == NULL )
    return (ewDocument *) NULL;
  
  if (InitDocument(doc, context, path, userflags))
    {
      return doc;
    }
  else
    {
      return (ewDocument *) NULL;
    }
}

/**  Initialises the document, calling wxDocument::OnCreate. 
     This is called from wxDocTemplate::CreateDocument.
     @param doc  pointer to the document
     @param path  the location of the document in the file system
     @param userflags are user additional flags to pass to lower objects
     @return true if the doc can be created, false on failure.
*/
bool ewDocTemplate::InitDocument(ewDocument* doc, const ewContext * context, const wxString& path, signed int userflags)
{
  doc->SetFilename(path);
  doc->SetDocumentTemplate(this);
  doc->SetContext(context);
  GetDocumentManager()->AddDocument(doc);
  doc->SetCommandProcessor(doc->OnCreateCommandProcessor());
  
  if (doc->OnCreate(path, userflags))
    return true;
  else
    {
      if (GetDocumentManager()->GetDocuments().Member(doc))
	doc->DeleteAllViews();
      return false;
    }
}


/** Creates a new instance of the associated view class. If you 
    have not supplied a wxClassInfo parameter to the template 
    constructor, you will need to override this function to return
    an appropriate view instance.
    @param doc  pointer to the document
    @param userflags  are additional user flags to pass to lower objects
    @return  returns a view, or NULL on failure. 
*/
ewView *ewDocTemplate::CreateView(ewDocument *doc, signed int userflags)
{
  ewView *view = DoCreateView();
  if ( view == NULL )
    return (ewView *) NULL;
  
  view->SetDocument(doc);
  if (view->OnCreate(doc, userflags))
    {
      return view;
    }
  else
    {
      delete view;
      return (ewView *) NULL;
    }
}

/** for services and objects, we are expecting exact
    name matching, as opposed to files, which can
    use wildcarding.
*/
bool ewDocTemplate::ExtMatchesTemplate(const wxString& extn )
{
  if ( GetDefaultExtension().Cmp (extn) == 0 )
    return true;
   
  return false;
}

/** The default (very primitive) format detection: check is 
    the extension is that of the template (VG) Added the ability
    to specify '*' in a template filter and match any file
    extension.
    @param path filename of the offending file.
    @return true if the extention matches, false if they do not match
*/
bool ewDocTemplate::FileMatchesTemplate(const wxString& path)
{
  // m_defaultExt == DefaultExtension
  // FindExtension() return the (lower case)extension string 
  //   (minus the dot) if it has any...
  // Need an exception if the template m_defaultExt is '*',
  //   and have it allow anything...
  //   fprintf ( stderr, "ewDocTemplate::FileMatchesTemplate(%s) ext=%s\n", 
  // 		path.c_str(), GetDefaultExtension().c_str() );	
  if ( GetDefaultExtension().Cmp ("*") == 0 )
    return true;
   
  return GetFileFilter().Find(FindExtension(path)) != wxNOT_FOUND; // hnalband: SPR156507 - was return (GetDefaultExtension().IsSameAs(FindExtension(path));
}

/**
   Creates an document or object based upon the 
   supplied class information in m_docClassInfo, from the constructor.
   @return pointer to a new document on success, NULL on failure.
*/
ewDocument *ewDocTemplate::DoCreateDocument()
{
  if (!m_docClassInfo)
    return (ewDocument *) NULL;
  
  return (ewDocument *)m_docClassInfo->CreateObject();
}

/**
   creates a view based upon the supplied class information
   in the template constructor.
   @return pointer to a new view on success, NULL on failure.
*/
ewView *ewDocTemplate::DoCreateView()
{
  if (!m_viewClassInfo)
    return (ewView *) NULL;
  
  return (ewView *)m_viewClassInfo->CreateObject();
}


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
