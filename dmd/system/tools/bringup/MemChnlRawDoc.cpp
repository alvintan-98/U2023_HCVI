// MemChnlRawDoc.cpp: implementation of the CSCMemChnlRawDoc class.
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
#include "MemChnlRawDoc.h"
#include "MemChnlRawView.h"
#include "ChannelMemory.h"
#include "RegisterMap.h"

/////////////////////////////////////////////////////////////////////////////////////////////////
//  CSCMemChnlRawDoc


IMPLEMENT_DYNAMIC_CLASS(CSCMemChnlRawDoc, CSCInteractChnlDoc)

    CSCMemChnlRawDoc::CSCMemChnlRawDoc(CSCInstDpin96 * pInstDpin96,
                                       const wxString strRegName,
                                       const ChanRangeList * pChanRangeList,
                                       int iRegAddrBeg, int iRegAddrEnd,
                                       wxString strAddrRadix):
CSCInteractChnlDoc(pInstDpin96, iRegAddrBeg, iRegAddrEnd, strAddrRadix,
                   pChanRangeList),
m_strRegName(strRegName)
{
};

CSCMemChnlRawDoc::~CSCMemChnlRawDoc(void)
{
}

void
CSCMemChnlRawDoc::GetRegAttr(wxString & strRegName, int &iRegAddrBeg,
                             int &iRegAddrEnd)
{
    strRegName = m_strRegName;
    iRegAddrBeg = m_iRegAddrBeg;
    iRegAddrEnd = m_iRegAddrEnd;
};

void
CSCMemChnlRawDoc::Init(wxString strRegName, int iSectInd)
{
    int iRegInd = CSCRegisterMap::FindDpin96RegInd(strRegName.c_str());

    CSCBringupFrame *pFrame = wxGetApp().GetFrame();

    m_pMemory =
        new CSCChannelMemory((CSCInstDpin96 *) pFrame->SelectedBoard(),
                             iRegInd, m_pChanRangeList,
                             pFrame->GetReadDataRadix(), iSectInd,
                             pFrame->GetDpin96BurstRW(), m_iRegAddrBeg,
                             m_iRegAddrEnd);

    wxGrid *pGrid = ((CSCMemChnlRawView *) GetFirstView())->GetGrid();

    pFrame->EnableDebug(false);
    m_pMemory->InitMemGrid(pGrid);
    pFrame->EnableDebug(true);

    //pGrid->AutoSizeColumns();

}

/////////////////////////////////////////////////////////////////////////////////////////////////
//  CSCRegChnlRawDoc

IMPLEMENT_DYNAMIC_CLASS(CSCRegChnlRawDoc, CSCInteractChnlDoc)

    CSCRegChnlRawDoc::CSCRegChnlRawDoc(CSCInstrument * pInst,
                                       const wxString strRegName,
                                       const ChanRangeList * pChanRangeList):
CSCInteractChnlDoc(pInst, pChanRangeList),
m_strRegName(strRegName)
{
    m_iRegInd = pInst->RegIndex(strRegName.c_str());
};

CSCRegChnlRawDoc::~CSCRegChnlRawDoc(void)
{
}

void
CSCRegChnlRawDoc::GetRegAttr(wxString & strRegName)
{
    strRegName = m_strRegName;
};

void
CSCRegChnlRawDoc::Init(wxString strRegName, int iSectInd)
{
    int iRegInd = m_pInst->RegIndex(strRegName.c_str());

    CSCBringupFrame *pFrame = wxGetApp().GetFrame();

    m_pMemory = new CSCChnlReg(DocInstDpin96(), iRegInd,
                       m_pChanRangeList, iSectInd);

    wxGrid *pGrid = ((CSCRegChnlRawView *) GetFirstView())->GetGrid();

    pFrame->EnableDebug(false);
    m_pMemory->InitMemGrid(pGrid);
    pFrame->EnableDebug(true);
}

bool
CSCRegChnlRawDoc::IsReadOnly()
{
    return m_pInst->RegRdOnly(m_iRegInd);
}

