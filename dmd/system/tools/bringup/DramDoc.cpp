// DramDoc.cpp: implementation of the CSCDramDoc class.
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
#include "DramDoc.h"
#include "DramView.h"
#include "Dram.h"


///////////////////////////////////////////////////////////////////////////////////
//        CSCDramDoc

IMPLEMENT_DYNAMIC_CLASS(CSCDramDoc, CSCInteractChnlDoc)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
    CSCDramDoc::CSCDramDoc(CSCInstDpin96 * pInstDpin96, int iAddrBeg,
                           int iAddrEnd, wxString strAddrRadix,
                           const ChanRangeList * pChanRangeList):
CSCInteractChnlDoc(pInstDpin96, iAddrBeg, iAddrEnd, strAddrRadix,
                   pChanRangeList)
{
};

CSCDramDoc::~CSCDramDoc(void)
{
}

//////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////////
//        CSCDramRawDoc

IMPLEMENT_DYNAMIC_CLASS(CSCDramRawDoc, CSCInteractDoc)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
    CSCDramRawDoc::CSCDramRawDoc(CSCInstDpin96 * pInstDpin96, int iAddrBeg,
                                 int iAddrEnd, wxString strAddrRadix,
                                 int iDataWidth):
CSCInteractDoc(pInstDpin96, iAddrBeg, iAddrEnd, strAddrRadix),
m_iDataWidth(iDataWidth)
{
};

CSCDramRawDoc::~CSCDramRawDoc(void)
{

}

//////////////////////////////////////////////////////////////////////

void
CSCDramRawDoc::Init(int iSectInd)
{
    CSCBringupFrame *pFrame = wxGetApp().GetFrame();

#if defined(DPIN96_REV_B)       //if(m_iBitMode)
    m_pMemory =
        new CSCDramRaw(DocInstDpin96(), iSectInd, m_iRegAddrBeg, m_iRegAddrEnd,
                       /*m_iBitMode*2 */ m_iDataWidth);
#else
    m_pMemory =
        new CSCDramRawC(DocInstDpin96(), iSectInd, m_iRegAddrBeg, m_iRegAddrEnd,
                        /*7 */ m_iDataWidth);
#endif

    wxGrid *pGrid = ((CSCDramRawView *) GetFirstView())->GetGrid();

    pFrame->EnableDebug(false);
    m_pMemory->InitMemGrid(pGrid);
    pFrame->EnableDebug(true);

    //pGrid->AutoSizeColumns();
}

///////////////////////////////////////////////////////////////////////////////////
//        CSCDramFailCapRawDoc

IMPLEMENT_DYNAMIC_CLASS(CSCDramFailCapRawDoc, CSCDramRawDoc)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
    CSCDramFailCapRawDoc::CSCDramFailCapRawDoc(CSCInstDpin96 * pInstDpin96,
                                               int iAddrBeg, int iAddrEnd,
                                               wxString strAddrRadix):
CSCDramRawDoc(pInstDpin96, iAddrBeg, iAddrEnd, strAddrRadix,
              DRAM_3BIT_FAIL_CAPTURE_WIDTH)
{
};

CSCDramFailCapRawDoc::~CSCDramFailCapRawDoc(void)
{
}

//////////////////////////////////////////////////////////////////////

void
CSCDramFailCapRawDoc::Init(int iSectInd)
{
    CSCBringupFrame *pFrame = wxGetApp().GetFrame();

#if defined(DPIN96_REV_B)
    m_pMemory =
        new CSCDramRawFailCap(DocInstDpin96(), iSectInd, m_iRegAddrBeg,
                              m_iRegAddrEnd, m_iDataWidth);
#else
    m_pMemory =
        new CSCDramRawFailCapC(DocInstDpin96(), iSectInd, m_iRegAddrBeg,
                               m_iRegAddrEnd, m_iDataWidth);
#endif

    wxGrid *pGrid = ((CSCDramRawView *) GetFirstView())->GetGrid();

    pFrame->EnableDebug(false);
    m_pMemory->InitMemGrid(pGrid);
    pFrame->EnableDebug(true);

    //pGrid->AutoSizeColumns();
}

///////////////////////////////////////////////////////////////////////////////////
//        CSCDramFailCapDoc

IMPLEMENT_DYNAMIC_CLASS(CSCDramFailCapDoc, CSCInteractChnlDoc)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
    CSCDramFailCapDoc::CSCDramFailCapDoc(CSCInstDpin96 * pInstDpin96,
                                         int iAddrBeg, int iAddrEnd,
                                         wxString strAddrRadix,
                                         const ChanRangeList *
                                         pChanRangeList):
CSCInteractChnlDoc(pInstDpin96, iAddrBeg, iAddrEnd, strAddrRadix,
                   pChanRangeList)
{
};

CSCDramFailCapDoc::~CSCDramFailCapDoc(void)
{
}

//////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////////
//        CSCDramCDoc

IMPLEMENT_DYNAMIC_CLASS(CSCDramCDoc, CSCInteractDoc)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
    CSCDramCDoc::CSCDramCDoc(CSCInstDpin96 * pInstDpin96, int iAddrBeg,
                             int iAddrEnd, wxString strAddrRadix,
                             const ChanRangeList * pChanRangeList):
CSCInteractChnlDoc(pInstDpin96, iAddrBeg, iAddrEnd, strAddrRadix,
                   pChanRangeList)
{
};

CSCDramCDoc::~CSCDramCDoc(void)
{
}

//////////////////////////////////////////////////////////////////////

void
CSCDramCDoc::Init(int iSectInd)
{
    CSCBringupFrame *pFrame = wxGetApp().GetFrame();

    m_pMemory =
        new CSCDramC(DocInstDpin96(), m_pChanRangeList, iSectInd, m_iRegAddrBeg,
                     m_iRegAddrEnd);

    wxGrid *pGrid = ((CSCDramCView *) GetFirstView())->GetGrid();

    pFrame->EnableDebug(false);
    m_pMemory->InitMemGrid(pGrid);
    pFrame->EnableDebug(true);

    pGrid->ForceRefresh();
}

///////////////////////////////////////////////////////////////////////////////////
//        CSCDramCFailCapDoc

IMPLEMENT_DYNAMIC_CLASS(CSCDramCFailCapDoc, CSCInteractDoc)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
    CSCDramCFailCapDoc::CSCDramCFailCapDoc(CSCInstDpin96 * pInstDpin96,
                                           int iAddrBeg, int iAddrEnd,
                                           wxString strAddrRadix,
                                           const ChanRangeList *
                                           pChanRangeList):
CSCInteractChnlDoc(pInstDpin96, iAddrBeg, iAddrEnd, strAddrRadix,
                   pChanRangeList)
{
};

CSCDramCFailCapDoc::~CSCDramCFailCapDoc(void)
{
}

//////////////////////////////////////////////////////////////////////
void
CSCDramCFailCapDoc::CreateMem(int iSectInd)
{
  m_pMemory =
        new CSCDramFailCapC(DocInstDpin96(), m_pChanRangeList, iSectInd,
                            m_iRegAddrBeg, m_iRegAddrEnd);
}

void
CSCDramCFailCapDoc::Init()
{
    wxGrid *pGrid = ((CSCDramCFailCapView *) GetFirstView())->GetGrid();

    CSCBringupFrame *pFrame = wxGetApp().GetFrame();

    pFrame->EnableDebug(false);
    m_pMemory->InitMemGrid(pGrid);
    pFrame->EnableDebug(true);
    pGrid->ForceRefresh();
}

bool
CSCDramCFailCapDoc::CompareDocParams(wxString & strViewTitle,
                                     CSCInstrument * pInst,
                                     int iAddrBeg, int iAddrEnd,
                                     const ChanRangeList * pChanRangeList
                                     )
{
    return CSCInteractDoc::CompareDocParams(strViewTitle, pInst,
                                            iAddrBeg, iAddrEnd)
        && m_pChanRangeList == pChanRangeList
        && CompareContextMode();
};

bool
CSCDramCFailCapDoc::CompareContextMode()
{
  return ((CSCDramFailCapC*)m_pMemory)->GetContextMode()==
    ((CSCDramFailCapC*)m_pMemory)->FixContextMode();
}


