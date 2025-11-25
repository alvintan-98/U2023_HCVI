// VIS16MainDiagramDoc.cpp: implementation of the CSCVIS16MainDiagramDoc class.
//
//////////////////////////////////////////////////////////////////////

#include "VIS16MainDiagramDoc.h"
#include "DiagramView.h"

#include "DcElement.h"
#include <wx/gdicmn.h>
#include "Block.h"
#include "BringupFrame.h"

#include "InstVIS16.h"

IMPLEMENT_DYNAMIC_CLASS(CSCVIS16MainDiagramDoc, CSCDiagramDoc)

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

wxString
    CSCVIS16MainDiagramDoc::sm_s_vRange[4] = {
    "2 V",
    "6 V",
	 "20 V",
	 "60 V"
};

wxString
    CSCVIS16MainDiagramDoc::sm_s_vPosSupply[3] = {
    "24 V",
    "32 V",
	 "72 V"
};

wxString
    CSCVIS16MainDiagramDoc::sm_s_vNegSupply[3] = {
    "-24 V",
    "-32 V",
	 "-72 V"
};

wxString
    CSCVIS16MainDiagramDoc::sm_s_iRange[7] = {
    "300 nA",
    "3 uA",
	 "300 uA",
	 "3 mA",
	 "30 mA",
	 "100 mA",
	 "300 mA"
};

wxString
    CSCVIS16MainDiagramDoc::sm_s_OGT_HL[4] = {
    "On",
    "Off",
	 "External",
	 "Timer"
};

wxString
    CSCVIS16MainDiagramDoc::sm_s_SlewRate[2] = {
    "Slow",
	 "Fast"
};

wxString
    CSCVIS16MainDiagramDoc::sm_s_SettlingTime[4] = {
    "Very Slow",
    "Slow",
	 "Fast",
	 "Very Fast"
};

CSCVIS16MainDiagramDoc::CSCVIS16MainDiagramDoc()
{
}

CSCVIS16MainDiagramDoc::~CSCVIS16MainDiagramDoc()
{
	delete m_pVisChnl;
	ClearDiagram();
}

CSCVIS16MainDiagramDoc::CSCVIS16MainDiagramDoc(CSCInstVIS16 *pInstVis16, int iPin):
CSCDiagramDoc(pInstVis16),
m_iPin(iPin)
{
	m_pVisChnl = new CSCVisChnl(pInstVis16, iPin);
}

#include <algorithm>
#include <functional>
using namespace std;

void
CSCVIS16MainDiagramDoc::Draw(wxDC * pDc)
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
CSCVIS16MainDiagramDoc::CreateBlocks()
{
	CSCBlock::setBlockScale(1.2);
	m_parrBlock = new CSCBlock* [BLOCKS];
	m_parrWire = new CSCWire* [WIRES];

	m_parrBlock[TEXT_LOW] = new CSCTextBlock(
		"Low", 381, 501, CSCTextBlock::TXT_BOTTOM_RIGHT, CSCBlock::ORIGIN);

	m_parrBlock[TEXT_HIGH] = new CSCTextBlock(
		"High", 372, 118, CSCTextBlock::TXT_BOTTOM_RIGHT, CSCBlock::ORIGIN);

	m_parrBlock[BLOCK_EXTERNAL_SIGNAL_0] = new CSCExternalSignal(
		"HI_F_CHx",
		706, 134, CSCBlock::BASE_XY, CSCBlock::R180);

	m_parrBlock[BLOCK_EXTERNAL_SIGNAL_1] = new CSCExternalSignal(
		"HI_S_CHx",
		706, 230, CSCBlock::BASE_XY, CSCBlock::R180);

	m_parrBlock[BLOCK_EXTERNAL_SIGNAL_2] = new CSCExternalSignal(
		"LO_S_CHx",
		706, 398, CSCBlock::BASE_XY, CSCBlock::R180);

	m_parrBlock[BLOCK_EXTERNAL_SIGNAL_3] = new CSCExternalSignal(
		"LOW_F_CHx",
		706, 494, CSCBlock::BASE_XY, CSCBlock::R180);

	m_parrBlock[BLOCK_RESISTOR_1M_0] = new CSCResistor1(
		-1, false, "1M", CSCBlkLabel::LBL_RIGHT_CENTER,
		380, 414, CSCBlock::BASE_XY, CSCBlock::R90);

	m_parrBlock[BLOCK_RESISTOR_100R_0] = new CSCResistor1(
		-1, false, "100R", CSCBlkLabel::LBL_RIGHT_CENTER,
		428, 414, CSCBlock::BASE_XY, CSCBlock::R90);

	m_parrBlock[BLOCK_RESISTOR_1M_1] = new CSCResistor1(
		-1, false, "1M", CSCBlkLabel::LBL_RIGHT_CENTER,
		380, 190, CSCBlock::BASE_XY, CSCBlock::R90);

	m_parrBlock[BLOCK_RESISTOR_100R_1] = new CSCResistor1(
		-1, false, "100R", CSCBlkLabel::LBL_RIGHT_CENTER,
		428, 190, CSCBlock::BASE_XY, CSCBlock::R90);

	m_parrBlock[SWITCH_LO_S_CHX] = new CSCSwitch1(
		-1, CSCSwitchState::SWITCHED_OFF,
		546, 393, CSCBlock::BASE_XY, CSCBlock::ORIGIN);

	m_parrBlock[SWITCH_HI_F_CHX] = new CSCSwitch1(
		-1, CSCSwitchState::SWITCHED_OFF,
		546, 129, CSCBlock::BASE_XY, CSCBlock::ORIGIN);

	m_parrBlock[SWITCH_HI_S_CHX] = new CSCSwitch1(
		-1, CSCSwitchState::SWITCHED_OFF,
		546, 218, CSCBlock::BASE_XY, CSCBlock::RFLCT_R180);

	m_parrBlock[BLOCK_CLAMP_LOW] = new CSCClamp(
		491, 413, CSCBlock::BASE_XY, CSCBlock::R90);

	m_parrBlock[BLOCK_CLAMP_HIGH] = new CSCClamp(
		491, 184, CSCBlock::BASE_XY, CSCBlock::R90);

	m_parrBlock[SWITCH_100R_H] = new CSCSwitch(
		-1, " ", CSCSwitchState::SWITCHED_OFF, CSCBlkLabel::LBL_LEFT_CENTER,
		425, 145, CSCBlock::BASE_XY, CSCBlock::R90);

	m_parrBlock[SWITCH_100R_L] = new CSCSwitch(
		-1, " ", CSCSwitchState::SWITCHED_OFF, CSCBlkLabel::LBL_LEFT_CENTER,
		425, 462, CSCBlock::BASE_XY, CSCBlock::R90);

	m_parrBlock[SWITCH_CLAMP_L] = new CSCSwitch(
		-1, " ", CSCSwitchState::SWITCHED_OFF, CSCBlkLabel::LBL_LEFT_CENTER,
		489, 462, CSCBlock::BASE_XY, CSCBlock::R90);

	m_parrBlock[SWITCH_CLAMP_H] = new CSCSwitch(
		-1, " ", CSCSwitchState::SWITCHED_OFF, CSCBlkLabel::LBL_LEFT_CENTER,
		489, 145, CSCBlock::BASE_XY, CSCBlock::R90);

	m_parrBlock[BLOCK_WIDGET_VRANGE] = new CSCWidgetBlkCombo(
	"vRange", "60 V", 4, CSCBlkLabel::LBL_LEFT_CENTER, 256, 25,
	CSCBlock::BASE_XY, CSCWidgetBlk::LEFT_LAYOUT, CSCWidgetBlk::NO_CONNECTION);

	m_parrBlock[BLOCK_WIDGET_VPOSSUPPLY] = new CSCWidgetBlkCombo(
	"vPosSupply", "24 V", 4, CSCBlkLabel::LBL_LEFT_CENTER, 256, 48,
	CSCBlock::BASE_XY, CSCWidgetBlk::LEFT_LAYOUT, CSCWidgetBlk::NO_CONNECTION);

	m_parrBlock[BLOCK_WIDGET_VNEGSUPPLY] = new CSCWidgetBlkCombo(
	"vNegSupply", "-24 V", 4, CSCBlkLabel::LBL_LEFT_CENTER, 256, 72,
	CSCBlock::BASE_XY, CSCWidgetBlk::LEFT_LAYOUT, CSCWidgetBlk::NO_CONNECTION);

	m_parrBlock[BLOCK_WIDGET_IRANGE] = new CSCWidgetBlkCombo(
	"iRange", "300 mA", 5, CSCBlkLabel::LBL_LEFT_CENTER, 420, 25,
	CSCBlock::BASE_XY, CSCWidgetBlk::LEFT_LAYOUT, CSCWidgetBlk::NO_CONNECTION);

	m_parrBlock[BLOCK_WIDGET_OGT_HIGH] = new CSCWidgetBlkCombo(
	"OGT_High", "External", 6, CSCBlkLabel::LBL_TOP_CENTER, 578, 92,
	CSCBlock::BASE_XY, CSCWidgetBlk::LEFT_LAYOUT, CSCWidgetBlk::BOTTOM_CONNECTION);

	m_parrBlock[BLOCK_WIDGET_OGT_LOW] = new CSCWidgetBlkCombo(
	"OGT_Low", "External", 6, CSCBlkLabel::LBL_BOTTOM_CENTER, 529, 513,
	CSCBlock::BASE_XY, CSCWidgetBlk::LEFT_LAYOUT, CSCWidgetBlk::TOP_CONNECTION);

	m_parrBlock[BLOCK_WIDGET_SETTLING_TIME] = new CSCWidgetBlkCombo(
	"Settling Time", "Very Slow", 7, CSCBlkLabel::LBL_TOP_CENTER, 113, 402,
	CSCBlock::BASE_XY, CSCWidgetBlk::LEFT_LAYOUT, CSCWidgetBlk::NO_CONNECTION);

	m_parrBlock[BLOCK_WIDGET_SLEW_RATE] = new CSCWidgetBlkCombo(
	"Slew Rate", "Slow", 4, CSCBlkLabel::LBL_TOP_CENTER, 26, 402,
	CSCBlock::BASE_XY, CSCWidgetBlk::LEFT_LAYOUT, CSCWidgetBlk::NO_CONNECTION);

	m_parrBlock[BLOCK_WIDGET_VGATE] = new CSCWidgetBlkCombo(
	"VGate", "External", 6, CSCBlkLabel::LBL_LEFT_CENTER, 53, 273,
	CSCBlock::BASE_XY, CSCWidgetBlk::LEFT_LAYOUT, CSCWidgetBlk::RIGHT_CONNECTION);

	m_parrBlock[BLOCK_WIDGET_IGATE] = new CSCWidgetBlkCombo(
	"IGate", "External", 6, CSCBlkLabel::LBL_LEFT_CENTER, 53, 305,
	CSCBlock::BASE_XY, CSCWidgetBlk::LEFT_LAYOUT, CSCWidgetBlk::RIGHT_CONNECTION);

	m_parrBlock[BLOCK_WIDGET_MGATE] = new CSCWidgetBlkCombo(
	"MGate", "External", 6, CSCBlkLabel::LBL_LEFT_CENTER, 53, 337,
	CSCBlock::BASE_XY, CSCWidgetBlk::LEFT_LAYOUT, CSCWidgetBlk::RIGHT_CONNECTION);

	m_parrBlock[BLOCK_TIME_RECT] = new CSCRectBlk(
		14, 4, 96, 496, CSCBlock::BASE_XY, CSCRectBlk::NO_CONNECTION, CSCBlock::ORIGIN);

	m_parrBlock[BLOCK_VIS16_VFORCE] = new CSCVIS16VForce(
		14, 224, 241, CSCBlock::BASE_XY, CSCBlock::ORIGIN);

	m_parrBlock[BLOCK_WIDGET_OUTPUT_VOLTAGE] = new CSCWidgetBlkDouble(
	"Output Voltage", "xx.xxxxxx mV", 9, CSCBlkLabel::LBL_TOP_CENTER, 243, 316,
	CSCBlock::BASE_XY, CSCWidgetBlk::LEFT_LAYOUT, CSCWidgetBlk::NO_CONNECTION);

	m_parrBlock[BLOCK_RECT_1] = new CSCRectBlk(
		14, 9, 170, 8, CSCBlock::BASE_XY, CSCRectBlk::BOTTOM_CONNECTION, CSCBlock::ORIGIN);

	m_parrBlock[WIDGET_BLK_TIME] = new CSCWidgetBlkDouble(
	"Time", "xxx.xxx mS", 8, CSCBlkLabel::LBL_LEFT_CENTER, 143, 508,
	CSCBlock::BASE_XY, CSCWidgetBlk::LEFT_LAYOUT, CSCWidgetBlk::NO_CONNECTION);

	m_parrBlock[INTERSECTION0] = new CSCIntersection(
		495, 135, true);

	m_parrBlock[INTERSECTION1] = new CSCIntersection(
		431, 135, true);

	m_parrBlock[INTERSECTION2] = new CSCIntersection(
		383, 135, true);

	m_parrBlock[INTERSECTION3] = new CSCIntersection(
		558, 175, true);

	m_parrBlock[INTERSECTION4] = new CSCIntersection(
		495, 231, true);

	m_parrBlock[INTERSECTION5] = new CSCIntersection(
		431, 231, true);

	m_parrBlock[INTERSECTION6] = new CSCIntersection(
		383, 231, true);

	m_parrBlock[INTERSECTION7] = new CSCIntersection(
		383, 495, true);

	m_parrBlock[INTERSECTION8] = new CSCIntersection(
		383, 399, true);

	m_parrBlock[INTERSECTION9] = new CSCIntersection(
		431, 399, true);

	m_parrBlock[INTERSECTION10] = new CSCIntersection(
		431, 495, true);

	m_parrBlock[INTERSECTION11] = new CSCIntersection(
		495, 495, true);

	m_parrBlock[INTERSECTION12] = new CSCIntersection(
		495, 399, true);

	m_parrBlock[BLOCK_RECT_0] = new CSCRectBlk(
		19, 4, 9, 377, CSCBlock::BASE_XY, CSCRectBlk::TOP_CONNECTION, CSCBlock::ORIGIN);

	m_parrBlock[BLOCK_WIDGET_INEGLIMIT] = new CSCWidgetBlkDouble(
	"iNegLimit", "xxx.xxxx mA", 11, CSCBlkLabel::LBL_LEFT_CENTER, 420, 72,
	CSCBlock::BASE_XY, CSCWidgetBlk::LEFT_LAYOUT, CSCWidgetBlk::NO_CONNECTION);

	m_parrBlock[BLOCK_WIDGET_IPOSLIMIT] = new CSCWidgetBlkDouble(
	"iPosLimit", "xxx.xxxxxx mA", 11, CSCBlkLabel::LBL_LEFT_CENTER, 420, 48,
	CSCBlock::BASE_XY, CSCWidgetBlk::LEFT_LAYOUT, CSCWidgetBlk::NO_CONNECTION);

	m_parrBlock[BLOCK_RECT_2] = new CSCRectBlk(
		20, 9, 340, 8, CSCBlock::BASE_XY, CSCRectBlk::BOTTOM_CONNECTION, CSCBlock::ORIGIN);



	wxPoint* pt;

	pt = new wxPoint[2];
	pt[0] = wxPoint(240, 104);
	pt[1] = wxPoint(240, 241);
	m_parrWire[Wire0] = new CSCWire(2, pt);

	pt = new wxPoint[5];
	pt[0] = wxPoint(104, 377);
	pt[1] = wxPoint(104, 368);
	pt[2] = wxPoint(215, 368);
	pt[3] = wxPoint(215, 332);
	pt[4] = wxPoint(224, 332);
	m_parrWire[Wire1] = new CSCWire(5, pt);

	pt = new wxPoint[4];
	pt[0] = wxPoint(118, 344);
	pt[1] = wxPoint(199, 344);
	pt[2] = wxPoint(199, 322);
	pt[3] = wxPoint(224, 322);
	m_parrWire[Wire2] = new CSCWire(4, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(224, 312);
	pt[1] = wxPoint(118, 312);
	m_parrWire[Wire3] = new CSCWire(2, pt);

	pt = new wxPoint[4];
	pt[0] = wxPoint(118, 280);
	pt[1] = wxPoint(200, 280);
	pt[2] = wxPoint(200, 302);
	pt[3] = wxPoint(224, 302);
	m_parrWire[Wire4] = new CSCWire(4, pt);

	pt = new wxPoint[3];
	pt[0] = wxPoint(330, 241);
	pt[1] = wxPoint(330, 136);
	pt[2] = wxPoint(546, 136);
	m_parrWire[Wire5] = new CSCWire(3, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(574, 136);
	pt[1] = wxPoint(705, 136);
	m_parrWire[Wire6] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(496, 145);
	pt[1] = wxPoint(496, 136);
	m_parrWire[Wire7] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(432, 145);
	pt[1] = wxPoint(432, 136);
	m_parrWire[Wire8] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(432, 191);
	pt[1] = wxPoint(432, 170);
	m_parrWire[Wire9] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(384, 191);
	pt[1] = wxPoint(384, 136);
	m_parrWire[Wire10] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(496, 184);
	pt[1] = wxPoint(496, 170);
	m_parrWire[Wire11] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(559, 217);
	pt[1] = wxPoint(559, 151);
	m_parrWire[Wire12] = new CSCWire(2, pt);

	pt = new wxPoint[3];
	pt[0] = wxPoint(360, 241);
	pt[1] = wxPoint(360, 232);
	pt[2] = wxPoint(546, 232);
	m_parrWire[Wire13] = new CSCWire(3, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(574, 232);
	pt[1] = wxPoint(705, 232);
	m_parrWire[Wire14] = new CSCWire(2, pt);

	pt = new wxPoint[3];
	pt[0] = wxPoint(608, 111);
	pt[1] = wxPoint(608, 176);
	pt[2] = wxPoint(559, 176);
	m_parrWire[Wire15] = new CSCWire(3, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(496, 219);
	pt[1] = wxPoint(496, 232);
	m_parrWire[Wire16] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(432, 218);
	pt[1] = wxPoint(432, 232);
	m_parrWire[Wire17] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(384, 218);
	pt[1] = wxPoint(384, 232);
	m_parrWire[Wire18] = new CSCWire(2, pt);

	pt = new wxPoint[3];
	pt[0] = wxPoint(360, 393);
	pt[1] = wxPoint(360, 400);
	pt[2] = wxPoint(546, 400);
	m_parrWire[Wire19] = new CSCWire(3, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(705, 400);
	pt[1] = wxPoint(574, 400);
	m_parrWire[Wire20] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(559, 415);
	pt[1] = wxPoint(559, 513);
	m_parrWire[Wire21] = new CSCWire(2, pt);

	pt = new wxPoint[3];
	pt[0] = wxPoint(705, 496);
	pt[1] = wxPoint(330, 496);
	pt[2] = wxPoint(330, 393);
	m_parrWire[Wire22] = new CSCWire(3, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(384, 442);
	pt[1] = wxPoint(384, 496);
	m_parrWire[Wire23] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(384, 415);
	pt[1] = wxPoint(384, 400);
	m_parrWire[Wire24] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(432, 415);
	pt[1] = wxPoint(432, 400);
	m_parrWire[Wire25] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(432, 442);
	pt[1] = wxPoint(432, 462);
	m_parrWire[Wire26] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(432, 487);
	pt[1] = wxPoint(432, 496);
	m_parrWire[Wire27] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(496, 487);
	pt[1] = wxPoint(496, 496);
	m_parrWire[Wire28] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(496, 448);
	pt[1] = wxPoint(496, 462);
	m_parrWire[Wire29] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(496, 413);
	pt[1] = wxPoint(496, 400);
	m_parrWire[Wire30] = new CSCWire(2, pt);

	pt = new wxPoint[4];
	pt[0] = wxPoint(270, 241);
	pt[1] = wxPoint(270, 113);
	pt[2] = wxPoint(440, 113);
	pt[3] = wxPoint(440, 104);
	m_parrWire[Wire31] = new CSCWire(4, pt);

	InitBlocks();

	DataFromHw();
}

void
CSCVIS16MainDiagramDoc::InitBlocks()
{
	((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_IGATE])->InitCombo(sm_s_OGT_HL, 4);
	((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_IRANGE])->InitCombo(sm_s_iRange, 7);
	((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_MGATE])->InitCombo(sm_s_OGT_HL, 4);
	((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_OGT_HIGH])->InitCombo(sm_s_OGT_HL, 4);
	((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_OGT_LOW])->InitCombo(sm_s_OGT_HL, 4);
	((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_SETTLING_TIME])->InitCombo(sm_s_SettlingTime, 4);
	((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_SLEW_RATE])->InitCombo(sm_s_SlewRate, 2);
	((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_VGATE])->InitCombo(sm_s_OGT_HL, 4);
	((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_VNEGSUPPLY])->InitCombo(sm_s_vNegSupply, 3);
	((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_VPOSSUPPLY])->InitCombo(sm_s_vPosSupply, 3);
	((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_VRANGE])->InitCombo(sm_s_vRange, 4);

	((CSCWidgetBlkDouble*)m_parrBlock[BLOCK_WIDGET_INEGLIMIT])->SetDataType(6, "A");
	((CSCWidgetBlkDouble*)m_parrBlock[BLOCK_WIDGET_IPOSLIMIT])->SetDataType(6, "A");
	((CSCWidgetBlkDouble*)m_parrBlock[BLOCK_WIDGET_OUTPUT_VOLTAGE])->SetDataType(6, "V");
	((CSCWidgetBlkDouble*)m_parrBlock[WIDGET_BLK_TIME])->SetDataType(3, "S");

	SetDoubleToWidgetBlkDouble(((CSCWidgetBlkDouble*)m_parrBlock[WIDGET_BLK_TIME]), 0.0);
}

void
CSCVIS16MainDiagramDoc::DataFromHw()
{
	CSCVisChnl::EGateState eGate; 
	bool bFS;

    GetMainFrame()->EnableDebug(false);
	((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_VRANGE])->SetComboValue(m_pVisChnl->getVRange());

	
	((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_IRANGE])->SetComboValue(m_pVisChnl->getIClampRange());
	
	((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_VPOSSUPPLY])->SetComboValue(m_pVisChnl->getPosSupply());

	((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_VNEGSUPPLY])->SetComboValue(m_pVisChnl->getNegSupply());

	SetDoubleToWidgetBlkDouble(((CSCWidgetBlkDouble*)m_parrBlock[BLOCK_WIDGET_IPOSLIMIT]), m_pVisChnl->getIPosClamp());


	SetDoubleToWidgetBlkDouble(((CSCWidgetBlkDouble*)m_parrBlock[BLOCK_WIDGET_INEGLIMIT]), m_pVisChnl->getINegClamp());


	eGate = m_pVisChnl->getOGateHigh();
	((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_OGT_HIGH])->SetComboValue(eGate);
	((CSCSwitch1 *)m_parrBlock[SWITCH_HI_F_CHX])->SetState(eGate == CSCVisChnl::On);
	((CSCSwitch1 *)m_parrBlock[SWITCH_HI_S_CHX])->SetState(eGate == CSCVisChnl::On);




	eGate = m_pVisChnl->getOGateLow();
	((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_OGT_LOW])->SetComboValue(eGate);
	((CSCSwitch1 *)m_parrBlock[SWITCH_LO_S_CHX])->SetState(eGate == CSCVisChnl::On);



	((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_VGATE])->SetComboValue(m_pVisChnl->getVGate());

	((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_IGATE])->SetComboValue(m_pVisChnl->getIGate());

	((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_MGATE])->SetComboValue(m_pVisChnl->getMGate());

	SetDoubleToWidgetBlkDouble(((CSCWidgetBlkDouble*)m_parrBlock[BLOCK_WIDGET_OUTPUT_VOLTAGE]), m_pVisChnl->getVForce());
	
	bFS = m_pVisChnl->getLinkFS();

	((CSCSwitch *)m_parrBlock[CSCVIS16MainDiagramDoc::SWITCH_100R_H])->SetState(bFS);
	((CSCSwitch *)m_parrBlock[CSCVIS16MainDiagramDoc::SWITCH_100R_L])->SetState(bFS);

	bFS = m_pVisChnl->getClampFS();

	((CSCSwitch *)m_parrBlock[CSCVIS16MainDiagramDoc::SWITCH_CLAMP_H])->SetState(bFS);
	((CSCSwitch *)m_parrBlock[CSCVIS16MainDiagramDoc::SWITCH_CLAMP_L])->SetState(bFS);

	((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_SLEW_RATE])->SetComboValue(m_pVisChnl->getSlewRate());

	((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_SETTLING_TIME])->SetComboValue(m_pVisChnl->getSettlingTime());
    GetMainFrame()->EnableDebug(true);

	((CSCDiagramView*)GetFirstView())->Refresh();
}

void
CSCVIS16MainDiagramDoc::DataToHw()
{
    GetMainFrame()->EnableDebug(false);
	
	m_pVisChnl->setVRange((CSCVisChnl::EVRange)((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_VRANGE])->GetComboValue());
	
	m_pVisChnl->setIClampRange((CSCVisChnl::EIRange)((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_IRANGE])->GetComboValue());
	
	m_pVisChnl->setPosSupply((CSCVisChnl::ESupply)((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_VPOSSUPPLY])->GetComboValue());
	
	m_pVisChnl->setNegSupply((CSCVisChnl::ESupply)((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_VNEGSUPPLY])->GetComboValue());
	
	m_pVisChnl->setIPosClamp(GetDoubleFromWidgetBlkDouble((CSCWidgetBlkDouble*)m_parrBlock[BLOCK_WIDGET_IPOSLIMIT]));
	
	m_pVisChnl->setINegClamp(GetDoubleFromWidgetBlkDouble((CSCWidgetBlkDouble*)m_parrBlock[BLOCK_WIDGET_INEGLIMIT]));
	
	m_pVisChnl->setOGateHigh((CSCVisChnl::EGateState)((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_OGT_HIGH])->GetComboValue());
	
	m_pVisChnl->setOGateLow((CSCVisChnl::EGateState)((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_OGT_LOW])->GetComboValue());
	
	m_pVisChnl->setVGate((CSCVisChnl::EGateState)((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_VGATE])->GetComboValue());
	
	m_pVisChnl->setIGate((CSCVisChnl::EGateState)((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_IGATE])->GetComboValue());
	
	m_pVisChnl->setMGate((CSCVisChnl::EGateState)((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_MGATE])->GetComboValue());
	
	m_pVisChnl->setVForce(GetDoubleFromWidgetBlkDouble((CSCWidgetBlkDouble*)m_parrBlock[BLOCK_WIDGET_OUTPUT_VOLTAGE])); 
	
	m_pVisChnl->setLinkFS(!!((CSCSwitch *)m_parrBlock[CSCVIS16MainDiagramDoc::SWITCH_100R_H])->GetState());
	
	m_pVisChnl->setClampFS(!!((CSCSwitch *)m_parrBlock[CSCVIS16MainDiagramDoc::SWITCH_CLAMP_H])->GetState());

	m_pVisChnl->setSlewRate((CSCVisChnl::ETiming)((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_SLEW_RATE])->GetComboValue());

	m_pVisChnl->setSettlingTime((CSCVisChnl::ETiming)((CSCWidgetBlkCombo*)m_parrBlock[BLOCK_WIDGET_SETTLING_TIME])->GetComboValue());
    
	GetMainFrame()->EnableDebug(true);
}

bool
CSCVIS16MainDiagramDoc::CompareDocParams(wxString & strViewTitle,
                             CSCInstVIS16 * pInstVis16, int iPin)
{
    return CSCDiagramDoc::CompareDocParams(strViewTitle, pInstVis16) && m_iPin == iPin;
}

