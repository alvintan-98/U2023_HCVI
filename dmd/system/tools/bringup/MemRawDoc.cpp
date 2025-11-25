// MemRawDoc.cpp: implementation of the CSCMemRawDoc class.
//
//////////////////////////////////////////////////////////////////////

// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif
#include "wx/txtstrm.h"

#if !wxUSE_DOC_VIEW_ARCHITECTURE
#error You must set wxUSE_DOC_VIEW_ARCHITECTURE to 1 in setup.h!
#endif

#include "BringupApp.h"
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"
#include "MemRawDoc.h"
#include "MemRawView.h"
#include "RawMemory.h"

IMPLEMENT_DYNAMIC_CLASS(CSCMemRawDoc, CSCInteractDoc)


CSCMemRawDoc::CSCMemRawDoc(CSCInstrument * pInst,
                               const wxString strRegName, int iRegAddrBeg,
                               int iRegAddrEnd, wxString strAddrRadix):
 CSCInteractDoc(pInst, iRegAddrBeg, iRegAddrEnd, strAddrRadix),
 m_strRegName(strRegName)
{
    m_iRegInd = pInst->RegIndex(strRegName.c_str());
};

CSCMemRawDoc::~CSCMemRawDoc(void)
{
}

void
CSCMemRawDoc::GetRegAttr(wxString & strRegName, int &iRegAddrBeg,
                         int &iRegAddrEnd)
{
    strRegName = m_strRegName;
    iRegAddrBeg = m_iRegAddrBeg;
    iRegAddrEnd = m_iRegAddrEnd;
};

bool
CSCMemRawDoc::IsReadOnly()
{
    return m_pInst->RegRdOnly(m_iRegInd);
}

void
CSCMemRawDoc::Init(int iSectInd)
{
    CSCBringupFrame *pFrame = wxGetApp().GetFrame();

    m_pMemory =
        new CSCRawMemory((CSCInstDpin96 *) pFrame->SelectedBoard(), m_iRegInd,
                         m_iRegAddrBeg, m_iRegAddrEnd, iSectInd,
                         pFrame->GetDpin96BurstRW());

    wxGrid *pGrid = ((CSCMemRawView *) GetFirstView())->GetGrid();

    pFrame->EnableDebug(false);
    m_pMemory->InitMemGrid(pGrid);
    pFrame->EnableDebug(true);

    //pGrid->AutoSizeColumns();
}
