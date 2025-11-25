////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

// a place to put generic utility type functions
#ifndef _WX_WX_H_
#include <wx/wx.h>
#endif
#ifndef UTILITY_H
#endif
#ifndef _WX_APP_H_BASE_
#include "wx/app.h"
#endif
#ifndef _WX_DIALOG_H_BASE_
#include "wx/dialog.h"
#endif
#include <wx/filename.h>

#include <ev_motif_common.hxx>

#ifdef UNUSED_IDE_LIB_CODE
/// take the input string and return an expanded version
/// note that this function returns an internal static wxString
wxString& GetEvaluated(const char * input_path)
{
  static wxString evaluated_path = wxEmptyString;
  evaluated_path = input_path?input_path : wxEmptyString;

  if (input_path !=  NULL && evm_need_to_evaluate((char*)input_path))
  {
	evaluated_path = evm_evaluate((char*)input_path);
  }
  return evaluated_path;
}
#endif // UNUSED_IDE_LIB_CODE



/** Try to get a more suitable parent frame than the top window,
    for selection dialogs. Otherwise you may get an unexpected
    window being activated when a dialog is shown.
    @return a wxWindow to parent from.
*/
wxWindow* evFindSuitableParent()
{
  wxWindow* parent = wxTheApp->GetTopWindow();
  wxWindow* focusWindow = wxWindow::FindFocus();
  if (focusWindow)
    {
      while (focusWindow &&
	     !focusWindow->IsKindOf(CLASSINFO(wxDialog)) &&
	     !focusWindow->IsKindOf(CLASSINFO(wxFrame)))
	focusWindow = focusWindow->GetParent();
      if (focusWindow)
	parent = focusWindow;
    }
  return parent;
}

#ifdef UNUSED_IDE_LIB_CODE
wxString GetResolvedPath(const wxString& path, const wxString& sourceString)
{
  wxFileName fullname = path;
  wxString filePath = path;

  // if this is a file, then strip off the file. Otherwise, leave everything intact
  if (!fullname.IsDir())
  {
    filePath = wxPathOnly(path);
  }

// convert the fullpath to something relative to the source path
// RETURNS: resolving into a relative path.  To resolve a path_to_be_resolved
//          into a relative path where the starting point is the_from_path.
// RECEIVE: the_from_path     -- the full pathname.  It is a starting path or
//                               the path where a relative path is referencing
//                               from.
//          the_resolved_path -- the full pathname.  It is a path to be resolved
//                               into a relative path
  EV_RefString relativePath = resolvingPath( sourceString.c_str(), filePath.c_str() );
  wxString resolvedPath = relativePath.getSafeString();
  return resolvedPath;
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
wxString GetResolvedFile(const wxString& path, const wxString& sourceString)
{
  wxString filePath = wxPathOnly(path);
  wxString fileName = wxFileNameFromPath(path);

// convert the fullpath to something relative to the source path
// RETURNS: resolving into a relative path.  To resolve a path_to_be_resolved
//          into a relative path where the starting point is the_from_path.
// RECEIVE: the_from_path     -- the full pathname.  It is a starting path or
//                               the path where a relative path is referencing
//                               from.
//          the_resolved_path -- the full pathname.  It is a path to be resolved
//                               into a relative path
  EV_RefString relativePath = resolvingPath( sourceString.c_str(), filePath.c_str() );
  wxString relativeFile = relativePath.getSafeString();
  if(!relativeFile.IsEmpty())
  {
    relativeFile += "/";
  }
  relativeFile += fileName;
  return relativeFile;
}
#endif // UNUSED_IDE_LIB_CODE




