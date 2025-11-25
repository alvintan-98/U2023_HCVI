  // DiagramDoc.cpp: implementation of the CSCDiagramDoc class.
//
//////////////////////////////////////////////////////////////////////

#include "DiagramDoc.h"
#include "DiagramView.h"
#include "Block.h"
#include <wx/gdicmn.h>
#include <wx/log.h>


//===============================================================================
//              CSCDiagramDoc 
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCDiagramDoc, CSCInteractDocBase)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
CSCDiagramDoc::CSCDiagramDoc():
m_parrBlock(NULL), m_parrWire(NULL)
{

}

CSCDiagramDoc::CSCDiagramDoc(CSCInstrument * pInst):
CSCInteractDocBase(pInst), m_parrBlock(NULL), m_parrWire(NULL)
{
}

CSCDiagramDoc::~CSCDiagramDoc()
{
}

void
CSCDiagramDoc::Draw(wxDC * pDc)
{
}

void
CSCDiagramDoc::ClearDiagram()
{
    int i;

    for (i = 0; i < BlockCount(); i++)
        delete m_parrBlock[i];

    delete[]m_parrBlock;

    for (i = 0; i < WireCount(); i++)
        delete m_parrWire[i];

    delete[]m_parrWire;
}


CSCBlock *
CSCDiagramDoc::HitTest(const wxPoint & point)
{
    assert(BlockCount());

    CSCBlock *pBlk = NULL;

    for (int i = 0; i < BlockCount(); i++) {
        if ((pBlk = m_parrBlock[i]->HitTest(point)))
            break;
    }
    return pBlk;
}

double
CSCDiagramDoc::GetDoubleFromWidgetBlkDouble(CSCWidgetBlkDouble* p)
{
	double dRetVal, dUnit;
	char cMeasure[5];
	strcpy(cMeasure, p->GetMeasure().GetData());

	CSCBuCommon::StrToDouble(p->GetValueStr().c_str(), dRetVal, dUnit, cMeasure);

	return dRetVal*dUnit;
}

void 
CSCDiagramDoc::SetDoubleToWidgetBlkDouble(CSCWidgetBlkDouble* p, double dValue)
{
	p->SetValueStr(CSCBuCommon::DoubleToStr(dValue, p->GetPrecision(), true) + p->GetMeasure());
}
