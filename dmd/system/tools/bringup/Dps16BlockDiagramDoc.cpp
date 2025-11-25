// SCDps16BlockDiagramDoc.cpp: implementation of the CSCDps16BlockDiagramDoc class.
//
//////////////////////////////////////////////////////////////////////
#ifdef BU_WXWIN_2_8
#include <wx/dcclient.h>
#endif

#include "Dps16BlockDiagramDoc.h"
#include "Dps16BlockDiagramView.h"
#include "DcElement.h"
#include <wx/gdicmn.h>
#include "Block.h"
#include "BringupFrame.h"

#include "InstDps16.h"
#include "Dps16Diag.h"


IMPLEMENT_DYNAMIC_CLASS(CSCDps16BlockDiagramDoc, CSCDiagramDoc)

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCDps16BlockDiagramDoc::CSCDps16BlockDiagramDoc()
{
}

CSCDps16BlockDiagramDoc::~CSCDps16BlockDiagramDoc()
{
	ClearDiagram();
    delete m_pDps16Diag;
}

CSCDps16BlockDiagramDoc::CSCDps16BlockDiagramDoc(CSCInstDps16 *pInstDps16, int iPin):
CSCDiagramDoc(pInstDps16),
m_iPin(iPin)
{
    m_pDps16Diag = new CSCDps16Diag(pInstDps16, iPin);
}

#include <algorithm>
#include <functional>
using namespace std;

void
CSCDps16BlockDiagramDoc::Draw(wxDC * pDc)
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
CSCDps16BlockDiagramDoc::CreateBlocks()
{
	CSCBlock::setBlockScale(1.0);
	m_parrBlock = new CSCBlock* [BLOCKS];
	m_parrWire = new CSCWire* [WIRES];

	m_parrBlock[GROUND_0] = new CSCGround(
		222, 193, CSCBlock::BASE_XY, CSCBlock::ORIGIN);

	m_parrBlock[COMPARATOR0_LARGE_0] = new CSCComparator0(
		165, 112, CSCBlock::BASE_XY, CSCBlock::RFLCT_R180, "-1x", true);

	m_parrBlock[TEXT_3V_PLUS_1] = new CSCTextBlock(
		"0 +3V", 123, 280, CSCTextBlock::TXT_BOTTOM_RIGHT, CSCBlock::ORIGIN);

	m_parrBlock[TEXT_3V_PLUS_0] = new CSCTextBlock(
		"0 +3V", 123, 111, CSCTextBlock::TXT_BOTTOM_RIGHT, CSCBlock::ORIGIN);

	m_parrBlock[TEXT_3V_MINUS] = new CSCTextBlock(
		"0 -3V", 199, 288, CSCTextBlock::TXT_BOTTOM_RIGHT, CSCBlock::ORIGIN);

	m_parrBlock[COMPARATOR0_0] = new CSCComparator0(
		164, 292, CSCBlock::BASE_XY, CSCBlock::RFLCT_R180, "-1x", false);

	m_parrBlock[COMPARATOR0_1] = new CSCComparator0(
		221, 296, CSCBlock::BASE_XY, CSCBlock::RFLCT_R180, " ", false);

	m_parrBlock[TEXT_0v_NO_LIMIT] = new CSCTextBlock(
		"0V - No limit", 274, 248, CSCTextBlock::TXT_BOTTOM_RIGHT, CSCBlock::ORIGIN);

	m_parrBlock[TEXT_3V_MAX_LIMIT] = new CSCTextBlock(
		"-3V - Max limit", 273, 272, CSCTextBlock::TXT_BOTTOM_RIGHT, CSCBlock::ORIGIN);

	m_parrBlock[AMPLIFIER0_0] = new CSCAmplifier0(
		337, 24, CSCBlock::BASE_XY, CSCBlock::R180, "+1x");

	m_parrBlock[TEXT_VSENSE] = new CSCTextBlock(
		"Vsense+", 491, 26, CSCTextBlock::TXT_BOTTOM_RIGHT, CSCBlock::ORIGIN);

	m_parrBlock[TEXT_LO_RNG] = new CSCTextBlock(
		"Lo Rng", 535, 80, CSCTextBlock::TXT_BOTTOM_RIGHT, CSCBlock::ORIGIN);

	m_parrBlock[TEXT_IRANGE_SENSE] = new CSCTextBlock(
		"IRange Sense", 531, 139, CSCTextBlock::TXT_BOTTOM_RIGHT, CSCBlock::ORIGIN);

	m_parrBlock[TEXT_0_6_V] = new CSCTextBlock(
		"0-6V", 632, 112, CSCTextBlock::TXT_BOTTOM_RIGHT, CSCBlock::ORIGIN);

	m_parrBlock[ARROW_0] = new CSCDPS16Arrow(
		679, 148, CSCBlock::BASE_XY, CSCBlock::ORIGIN);

	m_parrBlock[TEXT_HI_RANGE] = new CSCTextBlock(
		"Hi Rng", 541, 167, CSCTextBlock::TXT_BOTTOM_RIGHT, CSCBlock::ORIGIN);

	m_parrBlock[COMPARATOR1_0] = new CSCComparator1(
		564, 217, CSCBlock::BASE_XY, CSCBlock::RFLCT_R90);

	m_parrBlock[TEXT_ILIMIT] = new CSCTextBlock(
		"ILimit", 400, 327, CSCTextBlock::TXT_BOTTOM_RIGHT, CSCBlock::ORIGIN);

	m_parrBlock[TEXT_CAL] = new CSCTextBlock(
		"Cal", 263, 464, CSCTextBlock::TXT_BOTTOM_RIGHT, CSCBlock::ORIGIN);

	m_parrBlock[EXT_DMM] = new CSCDPS16ExtDMMBlock(
		149, 389, CSCBlock::BASE_XY, CSCBlock::ORIGIN);

	m_parrBlock[GROUND_REFERENCE] = new CSCGround(
		391, 425, CSCBlock::BASE_XY, CSCBlock::ORIGIN);

	m_parrBlock[TEXT_GROUND_REFERENCE] = new CSCTextBlock(
		"Gnd Reference", 369, 402, CSCTextBlock::TXT_BOTTOM_RIGHT, CSCBlock::ORIGIN);

	m_parrBlock[GROUND_1] = new CSCGround(
		532, 499, CSCBlock::BASE_XY, CSCBlock::ORIGIN);

	m_parrBlock[V3_REFERENCE] = new CSCDPS163VReferenceBlock(
		365, 472, CSCBlock::BASE_XY, CSCBlock::ORIGIN);

	m_parrBlock[INTERSECTION0] = new CSCIntersection(
		623, 153, true);

	m_parrBlock[INTERSECTION1] = new CSCIntersection(
		623, 281, true);

	m_parrBlock[INTERSECTION2] = new CSCIntersection(
		313, 439, true);

	m_parrBlock[INTERSECTION3] = new CSCIntersection(
		313, 391, true);

	m_parrBlock[DAC_FV_OFFSET] = new CSCDac0(
		-1, "FV Offset", " ", CSCBlkLabel::LBL_TOP_CENTER,
		8, 213, CSCBlock::BASE_XY, CSCBlock::ORIGIN, false, false);

	m_parrBlock[DAC_ILIMIT_OFFSET] = new CSCDac0(
		-1, "ILimit Offset", " ", CSCBlkLabel::LBL_TOP_CENTER,
		8, 341, CSCBlock::BASE_XY, CSCBlock::ORIGIN, false, false);

	m_parrBlock[DAC_FV_GAIN] = new CSCDac0(
		-1, "FV Gain", " ", CSCBlkLabel::LBL_TOP_CENTER,
		8, 173, CSCBlock::BASE_XY, CSCBlock::ORIGIN, false, false);

	m_parrBlock[RESISTOR_30K] = new CSCResistor0(
		-1, false, "30K", CSCBlkLabel::LBL_LEFT_CENTER,
		477, 419, CSCBlock::BASE_XY, CSCBlock::R90);

	m_parrBlock[RESISTOR_3K] = new CSCResistor0(
		-1, false, "3K", CSCBlkLabel::LBL_LEFT_CENTER,
		509, 419, CSCBlock::BASE_XY, CSCBlock::R90);

	m_parrBlock[RESISTOR_30] = new CSCResistor0(
		-1, false, "30", CSCBlkLabel::LBL_LEFT_CENTER,
		557, 419, CSCBlock::BASE_XY, CSCBlock::R90);

	m_parrBlock[RESISTOR_3_] = new CSCResistor0(
		-1, false, "3", CSCBlkLabel::LBL_LEFT_CENTER,
		589, 419, CSCBlock::BASE_XY, CSCBlock::R90);

	m_parrBlock[RESISTOR_1] = new CSCResistor0(
		-1, false, " ", CSCBlkLabel::LBL_TOP_CENTER,
		234, 142, CSCBlock::BASE_XY, CSCBlock::ORIGIN);

	m_parrBlock[INTERSECTION4] = new CSCIntersection(
		558, 489, true);

	m_parrBlock[INTERSECTION5] = new CSCIntersection(
		510, 489, true);

	m_parrBlock[INTERSECTION6] = new CSCIntersection(
		534, 489, true);

	m_parrBlock[INTERSECTION7] = new CSCIntersection(
		313, 415, true);

	m_parrBlock[INTERSECTION8] = new CSCIntersection(
		607, 153, true);

	m_parrBlock[DAC_FV] = new CSCDac0(
		CSCDps16Diag::CI_FV_DAC, "FV", " 0.0", CSCBlkLabel::LBL_TOP_CENTER,
		8, 114, CSCBlock::BASE_XY, CSCBlock::ORIGIN, true, true);

	m_parrBlock[DAC_ILIMIT] = new CSCDac0(
		CSCDps16Diag::CI_ILimit_DAC, "ILimit", "0.0", CSCBlkLabel::LBL_TOP_CENTER,
		8, 282, CSCBlock::BASE_XY, CSCBlock::ORIGIN, false, true);

	m_parrBlock[INTERSECTION9] = new CSCIntersection(
		510, 409, true);

	m_parrBlock[INTERSECTION10] = new CSCIntersection(
		510, 367, true);

	m_parrBlock[INTERSECTION11] = new CSCIntersection(
		590, 409, true);

	m_parrBlock[INTERSECTION12] = new CSCIntersection(
		590, 391, true);

	m_parrBlock[INTERSECTION13] = new CSCIntersection(
		503, 193, true);

	m_parrBlock[SWITCH_200UA] = new CSCSwitch(
		-1, "200uA", CSCSwitchState::SWITCHED_OFF, CSCBlkLabel::LBL_LEFT_CENTER,
		473, 451, CSCBlock::BASE_XY, CSCBlock::R90);

	m_parrBlock[SWITCH_2MA] = new CSCSwitch(
		-1, "2mA", CSCSwitchState::SWITCHED_OFF, CSCBlkLabel::LBL_LEFT_CENTER,
		505, 451, CSCBlock::BASE_XY, CSCBlock::R90);

	m_parrBlock[SWITCH_200MA] = new CSCSwitch(
		-1, "200mA", CSCSwitchState::SWITCHED_OFF, CSCBlkLabel::LBL_LEFT_CENTER,
		553, 451, CSCBlock::BASE_XY, CSCBlock::R90);

	m_parrBlock[SWITCH_2A] = new CSCSwitch(
		-1, "2A", CSCSwitchState::SWITCHED_OFF, CSCBlkLabel::LBL_LEFT_CENTER,
		585, 451, CSCBlock::BASE_XY, CSCBlock::R90);

	m_parrBlock[RESISTOR_0] = new CSCResistor0(
		-1, false, " ", CSCBlkLabel::LBL_TOP_CENTER,
		234, 158, CSCBlock::BASE_XY, CSCBlock::ORIGIN);

	m_parrBlock[RESISTOR_2] = new CSCResistor0(
		-1, false, " ", CSCBlkLabel::LBL_TOP_CENTER,
		263, 49, CSCBlock::BASE_XY, CSCBlock::R90);

	m_parrBlock[SWITCH_6] = new CSCSwitch(
		-1, " ", CSCSwitchState::SWITCHED_OFF, CSCBlkLabel::LBL_TOP_CENTER,
		331, 410, CSCBlock::BASE_XY, CSCBlock::ORIGIN);

	m_parrBlock[SWITCH_7] = new CSCSwitch(
		-1, " ", CSCSwitchState::SWITCHED_OFF, CSCBlkLabel::LBL_TOP_CENTER,
		331, 386, CSCBlock::BASE_XY, CSCBlock::ORIGIN);

	m_parrBlock[SWITCH_8] = new CSCSwitch(
		-1, " ", CSCSwitchState::SWITCHED_OFF, CSCBlkLabel::LBL_TOP_CENTER,
		331, 362, CSCBlock::BASE_XY, CSCBlock::ORIGIN);

	m_parrBlock[SWITCH_5] = new CSCSwitch(
		-1, " ", CSCSwitchState::SWITCHED_OFF, CSCBlkLabel::LBL_TOP_CENTER,
		331, 434, CSCBlock::BASE_XY, CSCBlock::ORIGIN);

	m_parrBlock[SWITCH_LO_CAL_BUS] = new CSCSwitch(
		-1, "Lo Cal Bus", CSCSwitchState::SWITCHED_OFF, CSCBlkLabel::LBL_TOP_LEFT,
		636, 308, CSCBlock::BASE_XY, CSCBlock::ORIGIN);

	m_parrBlock[SWITCH_HI_CAL_BUS] = new CSCSwitch(
		-1, "Hi Cal Bus", CSCSwitchState::SWITCHED_OFF, CSCBlkLabel::LBL_TOP_LEFT,
		633, 276, CSCBlock::BASE_XY, CSCBlock::ORIGIN);

	m_parrBlock[SWITCH_DPS_OUTPUT] = new CSCSwitch(
		-1, "DpsOutput", CSCSwitchState::SWITCHED_OFF, CSCBlkLabel::LBL_BOTTOM_LEFT,
		632, 148, CSCBlock::BASE_XY, CSCBlock::ORIGIN);

	m_parrBlock[SWITCH_4] = new CSCSwitch(
		-1, " ", CSCSwitchState::SWITCHED_OFF, CSCBlkLabel::LBL_TOP_CENTER,
		226, 410, CSCBlock::BASE_XY, CSCBlock::ORIGIN);

	m_parrBlock[SWITCH_0] = new CSCSwitch(
		-1, " ", CSCSwitchState::SWITCHED_OFF, CSCBlkLabel::LBL_TOP_CENTER,
		283, 474, CSCBlock::BASE_XY, CSCBlock::ORIGIN);

	m_parrBlock[INTERSECTION14] = new CSCIntersection(
		543, 193, true);

	m_parrBlock[INTERSECTION15] = new CSCIntersection(
		599, 193, true);

	m_parrBlock[INTERSECTION16] = new CSCIntersection(
		558, 193, true);

	m_parrBlock[COMPARATOR0_LARGE_1] = new CSCComparator0(
		281, 120, CSCBlock::BASE_XY, CSCBlock::RFLCT_R180, " ", true);

	m_parrBlock[SWITCH_C] = new CSCSwitch(
		CSCDps16Diag::CI_Switch_C, " ", CSCSwitchState::SWITCHED_OFF, CSCBlkLabel::LBL_TOP_CENTER,
		602, 164, CSCBlock::BASE_XY, CSCBlock::R90);

	m_parrBlock[SWITCH_B] = new CSCSwitch(
		CSCDps16Diag::CI_Switch_B, " ", CSCSwitchState::SWITCHED_OFF, CSCBlkLabel::LBL_TOP_CENTER,
		513, 210, CSCBlock::BASE_XY, CSCBlock::ORIGIN);

	m_parrBlock[SWITCH_A] = new CSCSwitch(
		CSCDps16Diag::CI_Switch_A, " ", CSCSwitchState::SWITCHED_OFF, CSCBlkLabel::LBL_TOP_CENTER,
		490, 113, CSCBlock::BASE_XY, CSCBlock::R90);

	m_parrBlock[RESISTOR_IR0_2A] = new CSCResistor0(
		CSCDps16Diag::CI_IRange_2A, false, "2A", CSCBlkLabel::LBL_TOP_CENTER,
		570, 192, CSCBlock::BASE_XY, CSCBlock::ORIGIN);

	m_parrBlock[RESISTOR_IR1_200mA] = new CSCResistor0(
		CSCDps16Diag::CI_IRange_200mA, false, "200mA", CSCBlkLabel::LBL_TOP_CENTER,
		513, 192, CSCBlock::BASE_XY, CSCBlock::ORIGIN);

	m_parrBlock[RESISTOR_IR2_2mA] = new CSCResistor0(
		CSCDps16Diag::CI_IRange_2mA, false, "2mA", CSCBlkLabel::LBL_TOP_CENTER,
		570, 104, CSCBlock::BASE_XY, CSCBlock::ORIGIN);

	m_parrBlock[RESISTOR_IR3_200uA] = new CSCResistor0(
		CSCDps16Diag::CI_IRange_200uA, false, "200uA", CSCBlkLabel::LBL_TOP_CENTER,
		513, 104, CSCBlock::BASE_XY, CSCBlock::ORIGIN);

	m_parrBlock[DOT_RECT_EXT] = new CSCDPS16DotRectBlock(
		"External to DPS16", 120, 376, 11, 8, CSCBlock::BASE_XY, CSCBlock::ORIGIN, true);

	m_parrBlock[DOT_BLOCK_MEZ] = new CSCDPS16DotRectBlock(
		"Mezzanine", 480, 62, 17, 8, CSCBlock::BASE_XY, CSCBlock::ORIGIN, false);

	m_parrBlock[INTERSECTION17] = new CSCIntersection(
		264, 143, true);

	m_parrBlock[INTERSECTION18] = new CSCIntersection(
		264, 159, true);

	m_parrBlock[INTERSECTION19] = new CSCIntersection(
		495, 151, true);



	wxPoint* pt;

	pt = new wxPoint[3];
	pt[0] = wxPoint(234, 160);
	pt[1] = wxPoint(225, 160);
	pt[2] = wxPoint(225, 193);
	m_parrWire[Wire0] = new CSCWire(3, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(201, 416);
	pt[1] = wxPoint(226, 416);
	m_parrWire[Wire1] = new CSCWire(2, pt);

	pt = new wxPoint[3];
	pt[0] = wxPoint(255, 312);
	pt[1] = wxPoint(265, 312);
	pt[2] = wxPoint(265, 160);
	m_parrWire[Wire2] = new CSCWire(3, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(265, 144);
	pt[1] = wxPoint(265, 71);
	m_parrWire[Wire3] = new CSCWire(2, pt);

	pt = new wxPoint[3];
	pt[0] = wxPoint(265, 49);
	pt[1] = wxPoint(265, 40);
	pt[2] = wxPoint(337, 40);
	m_parrWire[Wire4] = new CSCWire(3, pt);

	pt = new wxPoint[3];
	pt[0] = wxPoint(96, 164);
	pt[1] = wxPoint(96, 184);
	pt[2] = wxPoint(90, 184);
	m_parrWire[Wire5] = new CSCWire(3, pt);

	pt = new wxPoint[4];
	pt[0] = wxPoint(90, 224);
	pt[1] = wxPoint(128, 224);
	pt[2] = wxPoint(128, 152);
	pt[3] = wxPoint(165, 152);
	m_parrWire[Wire6] = new CSCWire(4, pt);

	pt = new wxPoint[4];
	pt[0] = wxPoint(90, 352);
	pt[1] = wxPoint(128, 352);
	pt[2] = wxPoint(128, 312);
	pt[3] = wxPoint(164, 312);
	m_parrWire[Wire7] = new CSCWire(4, pt);

	pt = new wxPoint[3];
	pt[0] = wxPoint(353, 440);
	pt[1] = wxPoint(370, 440);
	pt[2] = wxPoint(370, 472);
	m_parrWire[Wire8] = new CSCWire(3, pt);

	pt = new wxPoint[3];
	pt[0] = wxPoint(353, 416);
	pt[1] = wxPoint(394, 416);
	pt[2] = wxPoint(394, 425);
	m_parrWire[Wire9] = new CSCWire(3, pt);

	pt = new wxPoint[4];
	pt[0] = wxPoint(331, 368);
	pt[1] = wxPoint(314, 368);
	pt[2] = wxPoint(314, 480);
	pt[3] = wxPoint(305, 480);
	m_parrWire[Wire10] = new CSCWire(4, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(258, 480);
	pt[1] = wxPoint(283, 480);
	m_parrWire[Wire11] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(248, 416);
	pt[1] = wxPoint(331, 416);
	m_parrWire[Wire12] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(331, 440);
	pt[1] = wxPoint(314, 440);
	m_parrWire[Wire13] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(331, 392);
	pt[1] = wxPoint(314, 392);
	m_parrWire[Wire14] = new CSCWire(2, pt);

	pt = new wxPoint[3];
	pt[0] = wxPoint(496, 113);
	pt[1] = wxPoint(496, 106);
	pt[2] = wxPoint(513, 106);
	m_parrWire[Wire15] = new CSCWire(3, pt);

	pt = new wxPoint[3];
	pt[0] = wxPoint(559, 419);
	pt[1] = wxPoint(559, 410);
	pt[2] = wxPoint(591, 410);
	m_parrWire[Wire16] = new CSCWire(3, pt);

	pt = new wxPoint[4];
	pt[0] = wxPoint(479, 473);
	pt[1] = wxPoint(479, 490);
	pt[2] = wxPoint(591, 490);
	pt[3] = wxPoint(591, 473);
	m_parrWire[Wire17] = new CSCWire(4, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(559, 473);
	pt[1] = wxPoint(559, 490);
	m_parrWire[Wire18] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(511, 473);
	pt[1] = wxPoint(511, 490);
	m_parrWire[Wire19] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(535, 499);
	pt[1] = wxPoint(535, 490);
	m_parrWire[Wire20] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(591, 451);
	pt[1] = wxPoint(591, 441);
	m_parrWire[Wire21] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(559, 451);
	pt[1] = wxPoint(559, 441);
	m_parrWire[Wire22] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(511, 451);
	pt[1] = wxPoint(511, 441);
	m_parrWire[Wire23] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(479, 451);
	pt[1] = wxPoint(479, 441);
	m_parrWire[Wire24] = new CSCWire(2, pt);

	pt = new wxPoint[3];
	pt[0] = wxPoint(479, 419);
	pt[1] = wxPoint(479, 410);
	pt[2] = wxPoint(511, 410);
	m_parrWire[Wire25] = new CSCWire(3, pt);

	pt = new wxPoint[3];
	pt[0] = wxPoint(513, 194);
	pt[1] = wxPoint(496, 194);
	pt[2] = wxPoint(496, 135);
	m_parrWire[Wire26] = new CSCWire(3, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(511, 419);
	pt[1] = wxPoint(511, 368);
	m_parrWire[Wire27] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(591, 419);
	pt[1] = wxPoint(591, 392);
	m_parrWire[Wire28] = new CSCWire(2, pt);

	pt = new wxPoint[3];
	pt[0] = wxPoint(504, 194);
	pt[1] = wxPoint(504, 216);
	pt[2] = wxPoint(513, 216);
	m_parrWire[Wire29] = new CSCWire(3, pt);

	pt = new wxPoint[3];
	pt[0] = wxPoint(544, 194);
	pt[1] = wxPoint(544, 216);
	pt[2] = wxPoint(535, 216);
	m_parrWire[Wire30] = new CSCWire(3, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(654, 154);
	pt[1] = wxPoint(679, 154);
	m_parrWire[Wire31] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(632, 154);
	pt[1] = wxPoint(608, 154);
	m_parrWire[Wire32] = new CSCWire(2, pt);

	pt = new wxPoint[4];
	pt[0] = wxPoint(371, 40);
	pt[1] = wxPoint(624, 40);
	pt[2] = wxPoint(624, 314);
	pt[3] = wxPoint(636, 314);
	m_parrWire[Wire33] = new CSCWire(4, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(633, 282);
	pt[1] = wxPoint(624, 282);
	m_parrWire[Wire34] = new CSCWire(2, pt);

	pt = new wxPoint[4];
	pt[0] = wxPoint(655, 282);
	pt[1] = wxPoint(687, 282);
	pt[2] = wxPoint(687, 392);
	pt[3] = wxPoint(353, 392);
	m_parrWire[Wire35] = new CSCWire(4, pt);

	pt = new wxPoint[3];
	pt[0] = wxPoint(608, 186);
	pt[1] = wxPoint(608, 194);
	pt[2] = wxPoint(592, 194);
	m_parrWire[Wire36] = new CSCWire(3, pt);

	pt = new wxPoint[3];
	pt[0] = wxPoint(592, 106);
	pt[1] = wxPoint(608, 106);
	pt[2] = wxPoint(608, 164);
	m_parrWire[Wire37] = new CSCWire(3, pt);

	pt = new wxPoint[4];
	pt[0] = wxPoint(353, 368);
	pt[1] = wxPoint(664, 368);
	pt[2] = wxPoint(664, 314);
	pt[3] = wxPoint(658, 314);
	m_parrWire[Wire38] = new CSCWire(4, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(535, 106);
	pt[1] = wxPoint(570, 106);
	m_parrWire[Wire39] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(535, 194);
	pt[1] = wxPoint(570, 194);
	m_parrWire[Wire40] = new CSCWire(2, pt);

	pt = new wxPoint[5];
	pt[0] = wxPoint(221, 316);
	pt[1] = wxPoint(209, 316);
	pt[2] = wxPoint(209, 351);
	pt[3] = wxPoint(580, 351);
	pt[4] = wxPoint(580, 251);
	m_parrWire[Wire41] = new CSCWire(5, pt);

	pt = new wxPoint[4];
	pt[0] = wxPoint(600, 194);
	pt[1] = wxPoint(600, 208);
	pt[2] = wxPoint(584, 208);
	pt[3] = wxPoint(584, 217);
	m_parrWire[Wire42] = new CSCWire(4, pt);

	pt = new wxPoint[4];
	pt[0] = wxPoint(559, 194);
	pt[1] = wxPoint(559, 208);
	pt[2] = wxPoint(576, 208);
	pt[3] = wxPoint(576, 217);
	m_parrWire[Wire43] = new CSCWire(4, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(234, 144);
	pt[1] = wxPoint(223, 144);
	m_parrWire[Wire44] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(165, 136);
	pt[1] = wxPoint(123, 136);
	m_parrWire[Wire45] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(221, 308);
	pt[1] = wxPoint(198, 308);
	m_parrWire[Wire46] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(164, 304);
	pt[1] = wxPoint(123, 304);
	m_parrWire[Wire47] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(339, 152);
	pt[1] = wxPoint(496, 152);
	m_parrWire[Wire48] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(281, 144);
	pt[1] = wxPoint(256, 144);
	m_parrWire[Wire49] = new CSCWire(2, pt);

	pt = new wxPoint[2];
	pt[0] = wxPoint(281, 160);
	pt[1] = wxPoint(256, 160);
	m_parrWire[Wire50] = new CSCWire(2, pt);

	DataFromHw();
}

void
CSCDps16BlockDiagramDoc::DataFromHw()
{
	double dFV = 0;
	double dILimit = 0;
	CSCDps16Diag::ECircuitId CrId = CSCDps16Diag::CI_IRange_2A;

    CSCBringupFrame *pMainFrame = GetMainFrame();
    CSCDps16BlockDiagramView *pView = (CSCDps16BlockDiagramView *) GetFirstView();
    wxClientDC dc(pView->Drawing());

    dc.SetFont(pView->GetFont());

    pMainFrame->EnableDebug(false);
    m_pDps16Diag->FromHW(dFV, dILimit, CrId);
    pMainFrame->EnableDebug(true);

	((CSCDac0 *)m_parrBlock[DAC_FV])->SetValue(dFV, wxString::Format("%lf", dFV).c_str());
	((CSCDac0 *)m_parrBlock[DAC_ILIMIT])->SetValue(dILimit, wxString::Format("%lf", dILimit).c_str());
	
	SetIRangeBlockStates(CrId);	

    pView->Drawing()->Refresh();
}

void
CSCDps16BlockDiagramDoc::DataToHw()
{
    CSCBringupFrame *pMainFrame = GetMainFrame();
    int i;
	double dFV = ((CSCDac0 *)m_parrBlock[DAC_FV])->GetValue();
	double dILimit = ((CSCDac0 *)m_parrBlock[DAC_ILIMIT])->GetValue();
	
	for(i = RESISTOR_IR0_2A; i <= RESISTOR_IR3_200uA && !((CSCResistor0 *)m_parrBlock[i])->GetState(); i++);

    pMainFrame->EnableDebug(false);
    m_pDps16Diag->ToHW( dFV, dILimit, (CSCDps16Diag::ECircuitId)((CSCResistor0 *)m_parrBlock[i])->CircuitId());
    pMainFrame->EnableDebug(true);
}

bool
CSCDps16BlockDiagramDoc::CompareDocParams(wxString & strViewTitle,
                             CSCInstDps16 * pInstDps16, int iPin)
{
    return CSCDiagramDoc::CompareDocParams(strViewTitle, pInstDps16) && m_iPin == iPin;
}

void
CSCDps16BlockDiagramDoc::SetDacVal(CSCDac0 * pDac, double dVal)
{
    GetMainFrame()->EnableDebug(false);
    m_pDps16Diag->SetDacValue((CSCDps16Diag::ECircuitId)pDac->CircuitId(), dVal);
    GetMainFrame()->EnableDebug(true);

    pDac->SetValue(dVal, wxString::Format("%lf", dVal).c_str());
}

void
CSCDps16BlockDiagramDoc::SetIRange(CSCResistor0 *pIR)
{

    GetMainFrame()->EnableDebug(false);
    m_pDps16Diag->SetIRange((CSCDps16Diag::ECircuitId)pIR->CircuitId());
    GetMainFrame()->EnableDebug(true);

	SetIRangeBlockStates(pIR->CircuitId());
}

void
CSCDps16BlockDiagramDoc::SetIRangeBlockStates(int iCI)
{
	//0 -> open,
	//1 -> close
	const static int iSwirchStates[4][3]=
	{
		{0, 1, 1},
		{0, 0, 1},
		{1, 0, 0},
		{1, 0, 0}
	};

	for(int i = 0; i < 4; i++)
	{
		CSCResistor0 *pRes = (CSCResistor0 *)m_parrBlock[i + RESISTOR_IR0_2A];
		bool bState = pRes->CircuitId() == iCI;

		pRes->SetState(bState);
		
		if(bState)
		{
			for(int s = 0; s < 3; s++)
			{
				((CSCSwitch *)m_parrBlock[s + SWITCH_A])->SetState((CSCSwitchState::EState)iSwirchStates[i][s]);
			}
		}
	}
}
