// Dpin96FailCounterDoc.cpp: implementation of the CSCDpin96FailCounterDoc class.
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
#include "Dpin96FailCounterDoc.h"
#include "Dpin96FailCounterView.h"
#include "Dpin96FailCounterMem.h"

IMPLEMENT_DYNAMIC_CLASS(CSCDpin96FailCounterDoc, CSCInteractChnlDoc)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
CSCDpin96FailCounterDoc::CSCDpin96FailCounterDoc(void)
{
}

CSCDpin96FailCounterDoc::CSCDpin96FailCounterDoc(CSCInstDpin96 * pInstDpin96,
												 const ChanRangeList * pChanRangeList):
CSCInteractChnlDoc(pInstDpin96, pChanRangeList)
{
}

CSCDpin96FailCounterDoc::~CSCDpin96FailCounterDoc(void)
{
}

//////////////////////////////////////////////////////////////////////

void
CSCDpin96FailCounterDoc::Init(int iSectInd)
{
    m_iSectInd = iSectInd;
	
    CSCBringupFrame *pFrame = wxGetApp().GetFrame();
	
    m_pMemory = new CSCDpin96FailCounterMem(DocInstDpin96(), m_pChanRangeList, m_iSectInd);
	
    pFrame->EnableDebug(false);
    m_pMemory->InitMemGrid(((CSCDpin96FailCounterView *) GetFirstView())->GetGrid());
    pFrame->EnableDebug(true);
}

