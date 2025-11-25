// BringupDoc.cpp: implementation of the CSCBringupDoc class.
//
//////////////////////////////////////////////////////////////////////

// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "wx/txtstrm.h"

#if !wxUSE_DOC_VIEW_ARCHITECTURE
#error You must set wxUSE_DOC_VIEW_ARCHITECTURE to 1 in setup.h!
#endif

#include <wx/ffile.h>
#include <wx/filedlg.h>
#include <wx/intl.h>

#include "wx/mdi.h"
#include "wx/docview.h"
#include "wx/docmdi.h"

#include "BringupApp.h"
#include <wx/thread.h>
#include "BringupDoc.h"
#include "BringupView.h"
#ifndef __WXMSW__
using namespace bu;
#endif

IMPLEMENT_DYNAMIC_CLASS(CSCBringupDoc, wxDocument)

     wxString CSCBringupDoc::m_strLastSaveAsDir = "";


// Since text windows have their own method for saving to/loading from files,
// we override OnSave/OpenDocument instead of Save/LoadObject
     bool CSCBringupDoc::OnSaveDocument(const wxString & sFilename)
{
    CSCBringupView *pView = (CSCBringupView *) GetFirstView();

    if (!pView->GetTextEdit()->SaveFile(sFilename))
        return FALSE;

    //SetDocumentSaved(TRUE);
    Modify(FALSE);
    m_savedYet = TRUE;
    return TRUE;
}

bool
CSCBringupDoc::OnOpenDocument(const wxString & sFilename)
{
    CSCBringupView *pView = (CSCBringupView *) GetFirstView();

    SetFilename(sFilename, TRUE);

#ifndef __WXMSW__
    wxFFile file(sFilename);
    int iCount = 0;

    if (file.IsOpened()) {
        do {
            wxWord word;

            iCount = file.Read(&word, 2);
            if (word & 0x0080) {
                //wxMessageBox("Can not load this file");
                _MessageBox("Can not load this file");
                return false;
            }
        } while (iCount == 2);

    }
#endif

    if (!pView->GetTextEdit()->LoadFile(sFilename))
        return FALSE;

    //SetFilename(sFilename, TRUE);
    Modify(FALSE);
    m_savedYet = TRUE;          //  wxDocument::OnOpenDocument
    UpdateAllViews();
    return TRUE;
}

bool
CSCBringupDoc::IsModified(void) const
{
    CSCBringupView *pView = (CSCBringupView *) GetFirstView();

    if (pView) {
        bool b_ret_value = (wxDocument::IsModified()
                            || pView->GetTextEdit()->IsModified());

        wxFrame *pf = (wxFrame *) pView->GetFrame();
        wxString s_title = pf->GetTitle();      // get document title

        if (b_ret_value)        // if we have changes in document
        {
            if (s_title.Last() != '*')  // change titile if it's first time
            {
                s_title += wxT("*");
                pf->SetTitle(s_title);
            }
        } else {
            if (s_title.Last() == '*')  // change titile if it's first time
            {
                s_title.RemoveLast();
                pf->SetTitle(s_title);
            }
        }

        return b_ret_value;
    } else
        return wxDocument::IsModified();
}

void
CSCBringupDoc::Modify(bool bMod)
{
    CSCBringupView *pView = (CSCBringupView *) GetFirstView();

    wxDocument::Modify(bMod);

    if (!bMod && pView && pView->GetTextEdit())
        pView->GetTextEdit()->DiscardEdits();
}

bool
CSCBringupDoc::SaveAs()
{
    wxDocTemplate *docTemplate = GetDocumentTemplate();

    if (!docTemplate)
        return FALSE;

    wxString tmp = wxFileSelector(_("Save as"),
                                  m_strLastSaveAsDir,
                                  wxFileNameFromPath(GetFilename()),
                                  docTemplate->GetDefaultExtension(),
                                  docTemplate->GetFileFilter(),
                                  wxSAVE | wxOVERWRITE_PROMPT,
                                  GetDocumentWindow());

    if (tmp.IsEmpty())
        return FALSE;

    wxString fileName(tmp);
    wxString path, name, ext;

    wxSplitPath(fileName, &path, &name, &ext);

    wxString sDefExt = docTemplate->GetDefaultExtension();

    if ((ext.IsEmpty() || ext == wxT("")) && sDefExt != "*") {
        fileName += wxT(".");
        fileName += sDefExt;
    }

    SetFilename(fileName);
    SetTitle(wxFileNameFromPath(fileName));

    GetDocumentManager()->AddFileToHistory(fileName);
    m_strLastSaveAsDir = path;

    // Notify the views that the filename has changed
    wxNode *node = m_documentViews.GetFirst();

    while (node) {
        wxView *view = (wxView *) node->GetData();

        view->OnChangeFilename();
        node = node->GetNext();
    }

    return OnSaveDocument(m_documentFile);
}
