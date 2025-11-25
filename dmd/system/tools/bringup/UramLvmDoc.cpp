// UramLvmDoc.cpp: implementation of the CSCUramLvmDoc class.
//
//////////////////////////////////////////////////////////////////////

#include "Uram.h"

using namespace std;
using namespace ngrid;

#include "UramLvmDoc.h"
#include "UramLvmView.h"
#include "BringupApp.h"
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"


IMPLEMENT_DYNAMIC_CLASS(CSCUramLvmDoc, CSCInteractDoc)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
    CSCUramLvmDoc::CSCUramLvmDoc(CSCInstDpin96 * pInstDpin96, int iAddrBeg,
                                 int iAddrEnd, wxString strAddrRadix):
CSCInteractDoc(pInstDpin96, iAddrBeg, iAddrEnd, strAddrRadix)
{

}

CSCUramLvmDoc::~CSCUramLvmDoc()
{

}


void
CSCUramLvmDoc::Init(int iSectInd)
{
    CSCBringupFrame *pFrame = wxGetApp().GetFrame();

    m_pMemory =
        new CSCUramLvm(DocInstDpin96(), iSectInd, m_iRegAddrBeg, m_iRegAddrEnd);

    wxGrid *pGrid = ((CSCUramLvmView *) GetFirstView())->GetGrid();

    pFrame->EnableDebug(false);
    m_pMemory->InitMemGrid(pGrid);
    pFrame->EnableDebug(true);
    pGrid->ForceRefresh();

}
