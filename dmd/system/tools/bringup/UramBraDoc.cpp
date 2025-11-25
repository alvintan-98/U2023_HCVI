// UramBraDoc.cpp: implementation of the CSCUramBraDoc class.
//
//////////////////////////////////////////////////////////////////////

#include "UramBraDoc.h"
#include "Uram.h"
#include "BringupApp.h"
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"
#include "UramBraView.h"
using namespace std;

IMPLEMENT_DYNAMIC_CLASS(CSCUramBraDoc, CSCInteractDoc)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
    CSCUramBraDoc::CSCUramBraDoc(CSCInstDpin96 * pInstDpin96, int iMemOffset):
CSCInteractDoc(pInstDpin96),
m_iMemOffset(iMemOffset)
{

}

CSCUramBraDoc::~CSCUramBraDoc()
{

}

void
CSCUramBraDoc::Init(int iSectInd)
{
	m_pMemory = new CSCUramBra(DocInstDpin96(), iSectInd, m_iMemOffset);
	
	DataFromHw();
}

void
CSCUramBraDoc::SetRegVal(int iRegId, unsigned int uiVal)
{
    ((CSCUramBra *) m_pMemory)->SetFlgReg(iRegId, uiVal);
}

unsigned int
CSCUramBraDoc::GetRegVal(int iRegId)
{
    return ((CSCUramBra *) m_pMemory)->GetFlgReg(iRegId);
}

void
CSCUramBraDoc::SetAddrOff(unsigned int uiOffset)
{
    ((CSCUramBra *) m_pMemory)->SetAddrOff(uiOffset);
};

void
CSCUramBraDoc::DataFromHw()
{
	CSCBringupFrame *pFrame = wxGetApp().GetFrame();
	
	pFrame->EnableDebug(false);
	((CSCUramBraView *) GetFirstView())->SetCtrlsVal(pFrame->GetUramOff());
	pFrame->EnableDebug(true);
}

void
CSCUramBraDoc::DataToHw()
{
	CSCBringupFrame *pFrame = wxGetApp().GetFrame();
	
	pFrame->EnableDebug(false);
	((CSCUramBraView *) GetFirstView())->GetCtrlsVal(pFrame->GetUramOff());
	pFrame->EnableDebug(true);
}
