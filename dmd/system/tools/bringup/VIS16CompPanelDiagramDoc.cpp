// VIS16CompPanelDiagramDoc.cpp: implementation of the CSCVIS16CompPanelDiagramDoc class.
//
//////////////////////////////////////////////////////////////////////

#include "VIS16CompPanelDiagramDoc.h"

#include "DcElement.h"
#include <wx/gdicmn.h>
#include "Block.h"

#include "InstVIS16.h"
#include "DiagramView.h"



IMPLEMENT_DYNAMIC_CLASS(CSCVIS16CompPanelDiagramDoc, CSCDiagramDoc)

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCVIS16CompPanelDiagramDoc::CSCVIS16CompPanelDiagramDoc()
{
}

CSCVIS16CompPanelDiagramDoc::~CSCVIS16CompPanelDiagramDoc()
{
	delete m_pVisChnl;
	ClearDiagram();
}

CSCVIS16CompPanelDiagramDoc::CSCVIS16CompPanelDiagramDoc(CSCInstVIS16 *pInstVis16, int iPin):
CSCDiagramDoc(pInstVis16),
m_iPin(iPin)
{
	m_pVisChnl = new CSCVisChnl(pInstVis16, iPin);
}

#include <algorithm>
#include <functional>
using namespace std;

void
CSCVIS16CompPanelDiagramDoc::Draw(wxDC * pDc)
{
    assert(pDc);
    CSCDcElement::SetDC((CSCDC *) pDc);

    wxPen pen = pDc->GetPen();
    int i;

    pen.SetColour(wxColour(*wxRED));
    pDc->SetPen(pen);

    for (i = 0; i < WireCount(); i++) {
        m_parrWire[i]->Draw();
    }

    wxBrush CurrBrush(pDc->GetBrush());

    pDc->SetBrush(wxBrush(*wxRED, wxSOLID));

    //Intersections
    for (i = INTERSECT_START; i < BlockCount(); i++) {
        m_parrBlock[i]->Draw();
    }

    pDc->SetBrush(CurrBrush);

    pen.SetColour(wxColour(*wxBLACK));
    pDc->SetPen(pen);

    for (i = 0; i < INTERSECT_START; i++) {
        m_parrBlock[i]->Draw();
    }
}

void
CSCVIS16CompPanelDiagramDoc::CreateBlocks()
{
	CSCBlock::setBlockScale(2.0);
	m_parrBlock = new CSCBlock* [BLOCKS];
	m_parrWire = new CSCWire* [WIRES];

	m_parrBlock[BLOCK_COMP_3] = new CSCComparator0(
		450, 456, CSCBlock::BASE_XY, CSCBlock::ORIGIN, " ", false);

	m_parrBlock[BLOCK_COMP_2] = new CSCComparator0(
		450, 344, CSCBlock::BASE_XY, CSCBlock::RFLCT_R180, " ", false);

	m_parrBlock[BLOCK_COMP_1] = new CSCComparator0(
		450, 184, CSCBlock::BASE_XY, CSCBlock::ORIGIN, " ", false);

	m_parrBlock[BLOCK_COMP_0] = new CSCComparator0(
		450, 72, CSCBlock::BASE_XY, CSCBlock::RFLCT_R180, " ", false);

	m_parrBlock[TEXT_LH_0] = new CSCTextBlock(
		"L", 580, 96, CSCTextBlock::TXT_BOTTOM_RIGHT, CSCBlock::ORIGIN);

	m_parrBlock[BLOCK_RECT_0] = new CSCRectBlk(
		3, 2, 550, 88, CSCBlock::BASE_XY, CSCRectBlk::LEFT_CONNECTION, CSCBlock::ORIGIN);

	m_parrBlock[TEXT_LH_1] = new CSCTextBlock(
		"H", 578, 208, CSCTextBlock::TXT_BOTTOM_RIGHT, CSCBlock::ORIGIN);

	m_parrBlock[BLOCK_RECT_1] = new CSCRectBlk(
		3, 2, 550, 200, CSCBlock::BASE_XY, CSCRectBlk::LEFT_CONNECTION, CSCBlock::ORIGIN);

	m_parrBlock[TEXT_LH_2] = new CSCTextBlock(
		"L", 580, 368, CSCTextBlock::TXT_BOTTOM_RIGHT, CSCBlock::ORIGIN);

	m_parrBlock[BLOCK_RECT_2] = new CSCRectBlk(
		3, 2, 550, 360, CSCBlock::BASE_XY, CSCRectBlk::LEFT_CONNECTION, CSCBlock::ORIGIN);

	m_parrBlock[TEXT_LH_3] = new CSCTextBlock(
		"H", 578, 480, CSCTextBlock::TXT_BOTTOM_RIGHT, CSCBlock::ORIGIN);

	m_parrBlock[BLOCK_RECT_3] = new CSCRectBlk(
		3, 2, 550, 472, CSCBlock::BASE_XY, CSCRectBlk::LEFT_CONNECTION, CSCBlock::ORIGIN);

	m_parrBlock[INTERSECTION0] = new CSCIntersection(
		414, 158, true);

	m_parrBlock[INTERSECTION1] = new CSCIntersection(
		414, 430, true);

	m_parrBlock[TEXT_V_MEAS_ADC_0] = new CSCTextBlock(
		"V_MEAS_ADC_CHx", 80, 150, CSCTextBlock::TXT_BOTTOM_RIGHT, CSCBlock::ORIGIN);

	m_parrBlock[TEXT_V_MEAS_ADC_1] = new CSCTextBlock(
		"V_MEAS_ADC_CHx", 80, 422, CSCTextBlock::TXT_BOTTOM_RIGHT, CSCBlock::ORIGIN);

	m_parrBlock[TEXT_VRANGE] = new CSCTextBlock(
		"VRANGE:", 70, 23, CSCTextBlock::TXT_BOTTOM_RIGHT, CSCBlock::ORIGIN);

	m_parrBlock[TEXT_VRANGE_VALUE] = new CSCTextBlock(
		"60V", 148, 23, CSCTextBlock::TXT_BOTTOM_RIGHT, CSCBlock::ORIGIN);

	m_parrBlock[TEXT_IRANGE_VALUE] = new CSCTextBlock(
		"60V", 147, 287, CSCTextBlock::TXT_BOTTOM_RIGHT, CSCBlock::ORIGIN);

	m_parrBlock[TEXT_IRANGE] = new CSCTextBlock(
		"IRANGE:", 69, 287, CSCTextBlock::TXT_BOTTOM_RIGHT, CSCBlock::ORIGIN);

	m_parrBlock[BLOCK_WDG_VOH_V1] = new CSCWidgetBlkDouble(
	"VOH/COMP_V1_IN_CHx", "-xx.xxxxxx mV", 9, CSCBlkLabel::LBL_TOP_CENTER, 88, 96,
	CSCBlock::BASE_XY, CSCWidgetBlk::LEFT_LAYOUT, CSCWidgetBlk::NO_CONNECTION);

	m_parrBlock[BLOCK_WDG_VOL_V2] = new CSCWidgetBlkDouble(
	"VOL/COMP_V2_IN_CHx", "-xx.xxxxxx mV", 9, CSCBlkLabel::LBL_TOP_CENTER, 88, 224,
	CSCBlock::BASE_XY, CSCWidgetBlk::LEFT_LAYOUT, CSCWidgetBlk::NO_CONNECTION);

	m_parrBlock[BLOCK_WDG_IOH_I1] = new CSCWidgetBlkDouble(
	"IOH/COMP_I1_IN_CHx", "-xxx.xxxxxx mA", 10, CSCBlkLabel::LBL_TOP_CENTER, 72, 368,
	CSCBlock::BASE_XY, CSCWidgetBlk::LEFT_LAYOUT, CSCWidgetBlk::NO_CONNECTION);

	m_parrBlock[BLOCK_WDG_IOL_I2] = new CSCWidgetBlkDouble(
	"IOL/COMP_I2_IN_CHx", "-xxx.xxxxxx mA", 10, CSCBlkLabel::LBL_TOP_CENTER, 72, 496,
	CSCBlock::BASE_XY, CSCWidgetBlk::LEFT_LAYOUT, CSCWidgetBlk::NO_CONNECTION);



	wxPoint* pt;

	pt = new wxPoint[4];
	pt[0] = wxPoint(450, 208);
	pt[1] = wxPoint(416, 208);
	pt[2] = wxPoint(416, 112);
	pt[3] = wxPoint(450, 112);
	m_parrWire[Wire0] = new CSCWire(4, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(450, 96);
	pt[1] = wxPoint(242, 96);
	m_parrWire[Wire1] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(416, 160);
	pt[1] = wxPoint(242, 160);
	m_parrWire[Wire2] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(450, 224);
	pt[1] = wxPoint(242, 224);
	m_parrWire[Wire3] = new CSCWire(2, pt);

	pt = new wxPoint[4];
	pt[0] = wxPoint(450, 480);
	pt[1] = wxPoint(416, 480);
	pt[2] = wxPoint(416, 384);
	pt[3] = wxPoint(450, 384);
	m_parrWire[Wire4] = new CSCWire(4, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(450, 368);
	pt[1] = wxPoint(242, 368);
	m_parrWire[Wire5] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(416, 432);
	pt[1] = wxPoint(242, 432);
	m_parrWire[Wire6] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(450, 496);
	pt[1] = wxPoint(242, 496);
	m_parrWire[Wire7] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(550, 104);
	pt[1] = wxPoint(518, 104);
	m_parrWire[Wire8] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(550, 216);
	pt[1] = wxPoint(518, 216);
	m_parrWire[Wire9] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(550, 376);
	pt[1] = wxPoint(518, 376);
	m_parrWire[Wire10] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(550, 488);
	pt[1] = wxPoint(518, 488);
	m_parrWire[Wire11] = new CSCWire(2, pt);

	InitBlocks();

	DataFromHw();
}

void
CSCVIS16CompPanelDiagramDoc::InitBlocks()
{
	((CSCWidgetBlkDouble*)m_parrBlock[BLOCK_WDG_VOH_V1])->SetDataType(6, "V");
	((CSCWidgetBlkDouble*)m_parrBlock[BLOCK_WDG_VOL_V2])->SetDataType(6, "V");
	((CSCWidgetBlkDouble*)m_parrBlock[BLOCK_WDG_IOH_I1])->SetDataType(6, "A");
	((CSCWidgetBlkDouble*)m_parrBlock[BLOCK_WDG_IOL_I2])->SetDataType(6, "A");
}

void
CSCVIS16CompPanelDiagramDoc::DataFromHw()
{
	((CSCTextBlock*)m_parrBlock[TEXT_VRANGE_VALUE])->SetString(CSCVisChnl::sm_dVRangesStr[m_pVisChnl->getVRange()]);

	SetDoubleToWidgetBlkDouble(((CSCWidgetBlkDouble*)m_parrBlock[BLOCK_WDG_VOH_V1]), m_pVisChnl->getVOH());
	SetDoubleToWidgetBlkDouble(((CSCWidgetBlkDouble*)m_parrBlock[BLOCK_WDG_VOL_V2]), m_pVisChnl->getVOL());

	((CSCTextBlock*)m_parrBlock[TEXT_IRANGE_VALUE])->SetString(CSCVisChnl::sm_dIRangesStr[m_pVisChnl->getIClampRange()]);

	SetDoubleToWidgetBlkDouble(((CSCWidgetBlkDouble*)m_parrBlock[BLOCK_WDG_IOH_I1]), m_pVisChnl->getIOH());
	SetDoubleToWidgetBlkDouble(((CSCWidgetBlkDouble*)m_parrBlock[BLOCK_WDG_IOL_I2]), m_pVisChnl->getIOL());

	ComparatorOutput();

	((CSCDiagramView*)GetFirstView())->Refresh();
}

void
CSCVIS16CompPanelDiagramDoc::DataToHw()
{
	wxString strVRange = ((CSCTextBlock*)m_parrBlock[TEXT_VRANGE_VALUE])->GetString();

	m_pVisChnl->setVOH(strVRange, GetDoubleFromWidgetBlkDouble(((CSCWidgetBlkDouble*)m_parrBlock[BLOCK_WDG_VOH_V1])));
	m_pVisChnl->setVOL(strVRange, GetDoubleFromWidgetBlkDouble(((CSCWidgetBlkDouble*)m_parrBlock[BLOCK_WDG_VOL_V2])));

	wxString strIRange = ((CSCTextBlock*)m_parrBlock[TEXT_IRANGE_VALUE])->GetString();
	
	m_pVisChnl->setIOH(strIRange, GetDoubleFromWidgetBlkDouble(((CSCWidgetBlkDouble*)m_parrBlock[BLOCK_WDG_IOH_I1])));
	m_pVisChnl->setIOL(strIRange, GetDoubleFromWidgetBlkDouble(((CSCWidgetBlkDouble*)m_parrBlock[BLOCK_WDG_IOL_I2])));
}

bool
CSCVIS16CompPanelDiagramDoc::CompareDocParams(wxString & strViewTitle,
                             CSCInstVIS16 * pInstVis16, int iPin)
{
    return CSCDiagramDoc::CompareDocParams(strViewTitle, pInstVis16) && m_iPin == iPin;
}

void CSCVIS16CompPanelDiagramDoc::ComparatorOutput()
{
	unsigned int uiCompState = m_pVisChnl->getCompState();
	((CSCTextBlock*)m_parrBlock[TEXT_LH_0])->SetString(uiCompState & 0x1 ? "H" : "L");
	((CSCTextBlock*)m_parrBlock[TEXT_LH_1])->SetString(uiCompState & 0x2 ? "H" : "L");
	((CSCTextBlock*)m_parrBlock[TEXT_LH_2])->SetString(uiCompState & 0x4 ? "H" : "L");
	((CSCTextBlock*)m_parrBlock[TEXT_LH_3])->SetString(uiCompState & 0x8 ? "H" : "L");
}
