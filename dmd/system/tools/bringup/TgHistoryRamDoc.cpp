// HistoryRamIIDoc.cpp: implementation of the CSCHistoryRamDoc class.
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
#include "TgHistoryRamDoc.h"


#include "TgHistoryRam.h"

using namespace std;
using namespace ngrid;

#include "TgHistoryRamView.h"


///////////////////////////////////////////////////////////////////////////////////
//        CSCTgHistoryRamDoc

IMPLEMENT_DYNAMIC_CLASS(CSCTgHistoryRamDoc, CSCInteractDoc)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
    CSCTgHistoryRamDoc::CSCTgHistoryRamDoc(CSCInstDpin96 * pInstDpin96,
                                           int iAddrBeg, int iAddrEnd,
                                           wxString strAddrRadix):
CSCInteractDoc(pInstDpin96, iAddrBeg, iAddrEnd, strAddrRadix)
{
};

CSCTgHistoryRamDoc::~CSCTgHistoryRamDoc(void)
{
}

//////////////////////////////////////////////////////////////////////

void
CSCTgHistoryRamDoc::Init(int iSectInd)
{
#if 1
    CSCBringupFrame *pFrame = wxGetApp().GetFrame();

    m_pMemory =
        new CSCTgHistoryRam(DocInstDpin96(), iSectInd, m_iRegAddrBeg,
                            m_iRegAddrEnd);

    wxGrid *pGrid = ((CSCTgHistoryRamView *) GetFirstView())->GetGrid();

    pFrame->EnableDebug(false);
    m_pMemory->InitMemGrid(pGrid);
    pFrame->EnableDebug(true);

    pGrid->ForceRefresh();
#endif
}
