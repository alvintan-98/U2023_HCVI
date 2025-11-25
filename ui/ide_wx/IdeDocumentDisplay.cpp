//
// Copyright (C) Trillium A Division of LTX 2009
//               ALL RIGHTS RESERVED
//
// Author: Pete Reiter
// Module: IdeDocumentDisplay.cpp
// Created: Jul 27, 2009
// Description:
//  document display class for TestTool  
//  add mozilla-xproperty interface to work with WebWorks help docs 130006

#ifndef IDEFRAME_H
#include "IdeFrame.h"
#endif

#ifndef IDEDOCUMENTDISPLAY_H
#include "IdeDocumentDisplay.h"
#endif
  

//
// Array of Strings, path to default display apps
IdeDocumentDisplay::IdeDocumentDisplay() : useExistingWindow(true), useInternalHtmlViewer(false)
{
  wxString htmlViewer;
  wxString pdfViewer;
  
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if (frame) // get user programs from config 126465
    {
      IdeSettings *settings = frame->GetSettings();
      if (settings)
	{
	  htmlViewer = settings->GetString("/App/Program/HtmlViewer");
	  pdfViewer = settings->GetString("/App/Program/PdfViewer");
	}
    }

    const char * path =  getenv("PATH");
    applications.SetCount(IdeDisplayTypeMax);
    // HTML
    if (htmlViewer.IsEmpty()) // backup
	htmlViewer = tr_find_file ( path, "firefox");
    if (htmlViewer.IsEmpty()) // the user did not specify a browser
        htmlViewer = tr_find_file ( path, "mozilla");
    if (htmlViewer.IsEmpty()) // backup
	htmlViewer = tr_find_file ( path, "seamonkey"); // may not be installed in our distribution
    if (!htmlViewer.IsEmpty())
	applications[IdeDisplayTypeHTML] = htmlViewer;

    // PDF
    if (pdfViewer.IsEmpty()) // the user did not specify a pdf viewer 
        pdfViewer = tr_find_file ( path, "acroread");
    if (pdfViewer.IsEmpty()) // backup
	pdfViewer = tr_find_file ( path, "ggv");
    if (pdfViewer.IsEmpty()) // backup
	pdfViewer = tr_find_file ( path, "kpdf");
    if (!pdfViewer.IsEmpty())
	applications[IdeDisplayTypePDF] = pdfViewer;
};

IdeDocumentDisplay::~IdeDocumentDisplay()
{
    applications.Clear(); // empty array and deallocate elements
}

IdeDocumentDisplay::DocumentDisplayTypes IdeDocumentDisplay::FindFileType (wxString fileName)
{
    const char *htmlExtensions[] = { "htm", "html", "HTM", "HTML" };
    const char *pdfExtensions[] =  { "pdf", "PDF" };
  
    wxArrayString htmlExtensionsArray ( sizeof(htmlExtensions)/sizeof(const char*), htmlExtensions );
    wxArrayString pdfExtensionsArray ( sizeof(pdfExtensions)/sizeof(const char*), pdfExtensions);
    wxString extension = fileName.AfterLast('.');
    // remove possible html anchor reference 1-12, 12-2-09 VG
    if ( extension.Find("#") != wxNOT_FOUND )
      extension = extension.BeforeFirst('#');

    for (wxArrayString::iterator extIter = htmlExtensionsArray.begin(); extIter != htmlExtensionsArray.end(); extIter++)
	if (*extIter == extension)
	    return IdeDisplayTypeHTML;
    for (wxArrayString::iterator extIter = pdfExtensionsArray.begin(); extIter != pdfExtensionsArray.end(); extIter++)
	if (*extIter == extension)
	    return IdeDisplayTypePDF;

    return IdeDisplayTypeUnknown;
}

//
// wxExecute is flakey on Linux. This is a substitute.
int IdeDocumentDisplay::myExecute (wxString cmd, int sync)
{
  int rval = -2; //-1;
  // studipo wxExecute is FLAKI in wxGTK, use this instead (from forum)
  // http://wxforum.shadonet.com/viewtopic.php?t=20145
  if (sync == wxEXEC_SYNC)
    {
      FILE *fp = NULL;
      fp = popen( cmd.c_str(), "r");
      if ( fp )
	{
	  rval = pclose(fp);
	  return rval; // 1-12
	}
    }
  else // wxEXEC_ASYNC
    {
      wxString sysCmd = wxString::Format ("%s &", cmd.c_str());
      rval = system (sysCmd.c_str());
      return rval; // 1-12
    }
  return rval;
}

//
// Display the document
void IdeDocumentDisplay::ShowDocument (wxString fileName, DocumentDisplayTypes type)
{
    if (fileName.IsEmpty()) // no file given, just give up
	return;

    if (type == IdeDisplayTypeUnknown) // no file type passed in, try to derive it from the file extension
	type = FindFileType (fileName);

    if (type == IdeDisplayTypeUnknown) // still no file type, print an error (but it will try to display
	                               //  anyway, by passing the file name to the html viewer)
	wxLogError ("Unknown file type for file %s", fileName.c_str());// error

    //
    // Display PDF files
    if (type == IdeDisplayTypePDF)
    {
	if (!applications.IsEmpty() && (applications.GetCount() > IdeDisplayTypePDF))
	{
	    wxString app = applications[IdeDisplayTypePDF];
	    if (!app.IsEmpty())
	    {
		wxString execCmd;
		//
		// acrobat reader re-uses existing instances by default, ggv/kpdf open a new
		// window by default and have no option to do otherwise.
		if (useExistingWindow || !app.Contains (wxT("acroread")))
		{
		    execCmd = wxString::Format ("%s %s", app.c_str(), fileName.c_str());
		}
		else
		{   // only acroread understands this argument
		    execCmd = wxString::Format ("%s -openInNewWindow %s", app.c_str(), fileName.c_str());
		}
		int pid = myExecute (execCmd.c_str(), wxEXEC_ASYNC);
		if (pid < 0)
		    wxLogError ("Failed to spawn application to display file: %s", fileName.c_str()); // error
	    }
	    else
		wxLogError ("No application available to display pdf files"); // error, no application available to handle file type
	}
	else
	    wxLogError ("No application available to display pdf files"); // error, no application available to handle file type
    }
    else // Display anything that's not PDF with our web browser.
    {
	if (useInternalHtmlViewer)
	{	
	    // invoke internal html viewer on fileName
	    IdeFrame *framei = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
	    if (framei) // 126465
	      framei->GetDocManager()->CreateDocument( fileName, NULL, wxDOC_SILENT );
	}
	else
	{
	    if (!applications.IsEmpty() &&(applications.GetCount() > IdeDisplayTypeHTML))
	    {
		wxString app = applications[IdeDisplayTypeHTML];
		if (!app.IsEmpty())
		{   // invoke document in existing web browser window, doesn't actually seem to work in mozilla
		    if (useExistingWindow && 
			(app.Contains(wxT("mozilla")) || app.Contains(wxT("firefox")) || app.Contains(wxT("seamonkey"))))
		    {
			wxString execCmd;
			// check for existing instance of mozilla
			wxString pingCmd = wxString::Format ("%s -remote \"ping()\"", app.c_str());
			int status = myExecute (pingCmd, wxEXEC_SYNC);
			if (status == 0) 			// mozilla is already running, use existing instance
			    execCmd = wxString::Format ("%s -remote \"openurl(%s,new-tab)\"", app.c_str(), fileName.c_str());
			else					// mozilla not running, start a new instance
			    execCmd = wxString::Format ("%s %s", app.c_str(), fileName.c_str());

			//127448 this command is sometimes failing, even though it does its job...
			// if I add a wxLogMessage in myExecute, it passes, weird. 1-12-10 VG
			int pid = myExecute (execCmd.c_str(), wxEXEC_ASYNC);
			if (pid < 0)
			    wxLogError ("Failed to spawn application to display file : %s, Error code %d",
					 fileName.c_str(), pid ); // error
		    }
		    else
		    {   // invoke a new process to display file
			wxString execCmd = wxString::Format ("%s %s", app.c_str(), fileName.c_str());
			int pid = myExecute (execCmd.c_str(), wxEXEC_ASYNC);
			if (pid < 0)
			    wxLogError ("Failed to spawn application to display file: %s, Error Code %d ",
					fileName.c_str(), pid); // error
		    }
		}
		else
		    wxLogError ("No application available to display html files"); // error, no application available to handle file type
	    }
	    else
		wxLogError ("No application available to display html files"); // error, no application available to handle file type
	}
    }
}




