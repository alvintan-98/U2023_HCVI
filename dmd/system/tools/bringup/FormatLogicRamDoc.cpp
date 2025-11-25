// FormatLogicRamDoc.cpp: implementation of the CSCFormatLogicRamDoc class.
//
//////////////////////////////////////////////////////////////////////
#include "FormatLogicRamDoc.h"
#include "FormatLogicRamView.h"
#include "BringupApp.h"
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"

IMPLEMENT_DYNAMIC_CLASS(CSCFormatLogicRamDoc, CSCInteractDoc)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
CSCFormatLogicRamDoc::CSCFormatLogicRamDoc(CSCInstDpin96 * pInstDpin96):
CSCInteractDoc(pInstDpin96)
{

}

CSCFormatLogicRamDoc::~CSCFormatLogicRamDoc()
{

}

void
CSCFormatLogicRamDoc::Init(int iSectInd)
{
    CSCBringupFrame *pFrame = wxGetApp().GetFrame();

    m_pMemory = new CSCFormatLogicRam(DocInstDpin96(), iSectInd);

    wxGrid *pGrid = ((CSCFormatLogicRamView *) GetFirstView())->GetGrid();

    pFrame->EnableDebug(false);
    m_pMemory->InitMemGrid(pGrid);
    m_pMemory->HwToTable();
    pFrame->EnableDebug(true);
}
