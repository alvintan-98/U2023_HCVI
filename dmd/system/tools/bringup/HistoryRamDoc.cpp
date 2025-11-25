// HistoryRamDoc.cpp: implementation of the CSCHistoryRamDoc class.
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
#include "HistoryRamDoc.h"


using namespace std;

#include "HistoryRam.h"
using namespace std;
using namespace ngrid;

#include "HistoryRamView.h"


///////////////////////////////////////////////////////////////////////////////////
//        CSCHistoryRamDoc

IMPLEMENT_DYNAMIC_CLASS(CSCHistoryRamDoc, CSCInteractChnlDoc)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
    CSCHistoryRamDoc::CSCHistoryRamDoc(CSCInstDpin96 * pInstDpin96,
                                       int iAddrBeg, int iAddrEnd,
                                       wxString & strAddrRadix,
                                       const ChanRangeList * pChanRangeList):
CSCInteractChnlDoc(pInstDpin96, iAddrBeg, iAddrEnd, strAddrRadix,
                   pChanRangeList)
{
};

CSCHistoryRamDoc::~CSCHistoryRamDoc(void)
{
}

//////////////////////////////////////////////////////////////////////

void
CSCHistoryRamDoc::Init(int iSectInd)
{
#if 1
    CSCBringupFrame *pFrame = wxGetApp().GetFrame();

    m_pMemory =
        new CSCHistoryRam(DocInstDpin96(), m_pChanRangeList, iSectInd,
                          m_iRegAddrBeg, m_iRegAddrEnd);

    wxGrid *pGrid = ((CSCHistoryRamView *) GetFirstView())->GetGrid();

    pFrame->EnableDebug(false);
    m_pMemory->InitMemGrid(pGrid);
    pFrame->EnableDebug(true);
//???
    pGrid->ForceRefresh();
#endif
}
