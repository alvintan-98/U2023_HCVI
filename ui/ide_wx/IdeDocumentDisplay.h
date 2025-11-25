/*
** Copyright (C) Trillium A Division of LTX 2009
**               ALL RIGHTS RESERVED
** Author: Pete Reiter
** Module: IdeDocumentDiplay .h
** Created: Jul 27, 2009
*/

/** @file IdeDocumentDisplay.h 
    Document display class for TestTool

*/

#ifndef IDEDOCUMENTDISPLAY_H
#define IDEDOCUMENTDISPLAY_H

#ifndef _WX_WX_H_
#include <wx/wx.h>
#endif
#include <primitives.h>

class IdeDocumentDisplay
{
 public:
    enum DocumentDisplayTypes
    {
	IdeDisplayTypeUnknown = -1,
	IdeDisplayTypeHTML = 0,
	IdeDisplayTypePDF,
	IdeDisplayTypeMax
    };
    //
    // Constructor
    IdeDocumentDisplay();
    ~IdeDocumentDisplay();
    //
    // Accessor functions
    void SetUseExistingWindow (bool arg) { useExistingWindow = arg; };
    bool GetUseExistingWindow () { return useExistingWindow; };
    void SetUseInternalHtmlViewer (bool arg) { useInternalHtmlViewer = arg; }; // not yet supported
    bool GetUseInternalHtmlViewer () { return useInternalHtmlViewer; }; // not yet supported
    //
    // Display the requested document, it will try to derive the type from the file extension,
    // if you don't give it a type.
    void ShowDocument (wxString fileName, DocumentDisplayTypes type = IdeDisplayTypeUnknown);


 private:
    bool useExistingWindow;     // use existing window or spawn a new app (mozilla fails at re-using windows)
    bool useInternalHtmlViewer; // not yet supported
    wxArrayString applications; // array indexed by DocumentDisplayTypes
    //
    // Helper function. Parse out the extension from a filename and return the file type
    DocumentDisplayTypes FindFileType (wxString fileName);
    int myExecute (wxString cmd, int sync = wxEXEC_ASYNC); // substitute for wxExecute, which seems flakey

};

#endif
