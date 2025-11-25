// OutputText.cpp: implementation of the CSCOutputText class.
//
//////////////////////////////////////////////////////////////////////
#include <wx/docmdi.h>
#include <wx/toolbar.h>
#include <wx/menu.h>
#include "wx/intl.h"

#include "BringupFrame.h"       //only for hide
#include "OutputText.h"
#include "Tester.h"


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCOutputText, wxTextCtrl)    
    EVT_MENU(ID_CLEAR, CSCOutputText::OnClear)
    EVT_UPDATE_UI(ID_CLEAR, CSCOutputText::OnUpdateClear)

    EVT_MENU(ID_HIDE, CSCOutputText::OnHide)

    EVT_MENU(wxID_SELECTALL, CSCOutputText::OnSelectAll)
    EVT_UPDATE_UI(wxID_SELECTALL, CSCOutputText::OnUpdateSelectAll)

END_EVENT_TABLE()
 /* *INDENT-ON* */

CSCOutputText::CSCOutputText(wxWindow * pParent, wxWindowID id,
                             const wxString & sValue, const wxPoint & pos,
                             const wxSize & size, long style)
    :
wxTextCtrl(pParent, id, sValue, pos, size, style)
{
    SetDefaultStyle(*wxBLACK);
    m_pCharBuf = m_arrCharBuf;
}



CSCOutputText::~CSCOutputText()
{

}


void
CSCOutputText::OnClear(wxCommandEvent & WXUNUSED(event))
{
    Clear();
}

void
CSCOutputText::OnUpdateClear(wxUpdateUIEvent & event)
{
    event.Enable(!GetValue().IsEmpty());
}


void
CSCOutputText::OnSelectAll(wxCommandEvent & event)
{
#ifdef __WXMSW__
    event.Skip();
#else
    SelectAll();
#endif
}

void
CSCOutputText::OnUpdateSelectAll(wxUpdateUIEvent & event)
{
#ifdef __WXMSW__
    event.Skip();
#else
    event.Enable(!GetValue().IsEmpty());
#endif
}

void
CSCOutputText::OnHide(wxCommandEvent & WXUNUSED(event))
{
    Hide();

    CSCBringupFrame *pParent = (CSCBringupFrame *) GetParent();
    wxSizeEvent evt;

    pParent->OnSize(evt);
    pParent->GetToolBar()->ToggleTool(ID_HIDE, false);
}

/*
void CSCOutputText::HideOutput()
{
 // m_bHide = true;
  Hide(); 
    
  //((CSCBringupFrame*)GetParent())->SendSizeEvent();  //works only under windows
  wxSizeEvent evt;
  ((CSCBringupFrame*)GetParent())->OnSize(evt);
}

void CSCOutputText::ShowOutput()
{
//  m_bHide = false;
  Show();   

  wxSizeEvent evt;
  ((CSCBringupFrame*)GetParent())->OnSize(evt);
}*/

void
CSCOutputText::Init(CSCBuTester * pTester)
{
    wxString s;
    int iCount = pTester->InstrumentCount();

    if (iCount == 0) {
        s = "No instrument was detected\n";
    } else {
        s = "The following instruments are detected:";
        int i;
        char *pInst = pTester->InstInfoList();

        for (i = 0; i < iCount; ++i) {
            s += "\n    ";
            s += pInst + MAX_INST_INFO_CHAR * i;
        }
        s += "\n\n";
    }
    AppendText(s);

}


// ----------------------------------------------------------------------------
// streambuf methods implementation
// ----------------------------------------------------------------------------
///CSC {
#ifdef __WXGTK__
#undef NO_TEXT_WINDOW_STREAM
#endif
///CSC }
#ifndef NO_TEXT_WINDOW_STREAM

int
CSCOutputText::overflow(int c)
{

    *m_pCharBuf = (wxChar) c;
    m_pCharBuf++;

    if (c == '\n') {
        *m_pCharBuf = 0;

        ::wxMutexGuiEnter();
        AppendText(m_arrCharBuf);
        ::wxMutexGuiLeave();
        m_pCharBuf = m_arrCharBuf;
    }
    //AppendText((wxChar)c);

    // return something different from EOF
    return 0;
}

#endif // NO_TEXT_WINDOW_STREAM
