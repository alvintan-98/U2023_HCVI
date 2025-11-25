// Dpin96ScanDataDoc.cpp: implementation of the CSCDpin96ScanDataDoc class.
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
#include "Dpin96ScanDataDoc.h"
#include "Dpin96ScanDataView.h"
#include "Dpin96ScanData.h"


using namespace ngrid;


///////////////////////////////////////////////////////////////////////////////////
//        CSCTgHistoryRamDoc

IMPLEMENT_DYNAMIC_CLASS(CSCDpin96ScanDataDoc, CSCInteractDoc)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
CSCDpin96ScanDataDoc::CSCDpin96ScanDataDoc(CSCInstDpin96 * pInstDpin96,
                                           int iAddrBeg, int iAddrEnd,
                                           wxString strAddrRadix):
CSCInteractDoc(pInstDpin96, iAddrBeg, iAddrEnd, strAddrRadix)
{
}

CSCDpin96ScanDataDoc::~CSCDpin96ScanDataDoc(void)
{
}

//////////////////////////////////////////////////////////////////////

void
CSCDpin96ScanDataDoc::Init(int iSectInd)
{
	CSCBringupFrame *pFrame = wxGetApp().GetFrame();
	
	m_pMemory =
		new CSCDpin96ScanData(DocInstDpin96(), iSectInd, m_iRegAddrBeg,
		m_iRegAddrEnd);
	
	wxGrid *pGrid = ((CSCDpin96ScanDataView *) GetFirstView())->GetGrid();
	
	pFrame->EnableDebug(false);
	m_pMemory->InitMemGrid(pGrid);
	pFrame->EnableDebug(true);
	
	pGrid->ForceRefresh();
}
