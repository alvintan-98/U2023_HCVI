// Dpin96CntrResDoc.cpp: implementation of the CSCDpin96CntrREsDoc class.
//
//////////////////////////////////////////////////////////////////////
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"
#include "Dpin96CntrResDoc.h"
#include "Dpin96CntrResView.h"
#include "DcElement.h"
#include <wx/gdicmn.h>
#include "Block.h"
#include "wx/string.h"
#ifndef EMULATOR
#include "DPIN96CardImp.h"
#include <set>
#include <vector>
#include <map>
#endif
//===============================================================================
//              CSCDpin96CntrResDoc 
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCDpin96CntrResDoc, CSCDiagramDoc)


     const double CSCDpin96CntrResDoc::sm_dMinValue = -2.5;
     const double CSCDpin96CntrResDoc::sm_dMaxValue = +7.5;
     const double CSCDpin96CntrResDoc::sm_dValueRange =
         CSCDpin96CntrResDoc::sm_dMaxValue -
         CSCDpin96CntrResDoc::sm_dMinValue;

static const wxString sNamesArray[4][24] = 
{
	{"13.2V/2", "9V/2", "7V", "3.3V", "2.5V", "2V", "1.8V OM1", "1.8V OM0",
	"1.5V", "-3.3V/2", "-9V/10", "3.3V BP", "2.5V BP", "1.8V BP", "Logic Zero", "GND",
	"CAL FH", "CAL SH", "CAL FL", "CAL SL", "MON", "OM DIODE0", "OM DIODE1", "CAL DAC"},
	
	{"13.2V/2", "10V/2", "7V", "5V", "3.3V", "1.8V", "OPEN", "OPEN",
	"1.2V", "-3.3V/2", "-9V/6", "3.3V BP", "2.5V BP", "1.8V BP", "BP GND", "GND",
	"CAL FH", "CAL SH", "CAL FL", "CAL SL", "MON", "OPEN", "OPEN", "DAC"},

	{"13.2V/2", "2.5V", "7V", "5V", "3.3V", "1.8V", "OPEN", "OPEN",
	"1.2V", "-3.3V/2", "-7V/6", "3.3V BP", "2.5V BP", "1.8V BP", "BP GND", "GND",
    "CAL FH", "CAL SH", "CAL FL", "CAL SL", "MON", "PE GND", "LOCAL GND", "DAC"},

	{"?", "?", "?", "?", "?", "?", "?", "?",
	"?", "?", "?", "?", "?", "?", "?", "?",
	"?", "?", "?", "?", "?", "?", "?", "?"}
};

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCDpin96CntrResDoc::CSCDpin96CntrResDoc() :
CSCDiagramDoc(),
m_pCentral(NULL),
m_iCardNum(0),
m_AdcResl(0.0)
{
}

CSCDpin96CntrResDoc::CSCDpin96CntrResDoc(CSCInstDpin96 * pInstDpin96):
CSCDiagramDoc(pInstDpin96),
m_iCardNum(0)
{
	m_pCentral = new CSCDpin96CntrRes(DocInstDpin96());
	
	int iCardNum = pInstDpin96->GetPart7419Ver();

    if(iCardNum <= 1)
        m_iCardNum = iCardNum + 1;
    else
        m_iCardNum = 3;

#ifndef EMULATOR
    if ( pInstDpin96->Dpin96CardImpPtr()->getFeature()->getisDD109632Dash10() )
   	{
	// -2.5:+12.5	
	m_AdcResl = (15.0 / 0xFFFF);
    }else{
	// -2.5:+7.5	
	m_AdcResl = (10.0 / 0xFFFF);
    }
#endif
}

CSCDpin96CntrResDoc::~CSCDpin96CntrResDoc()
{
    ClearDiagram();
    delete m_pCentral;
}

#include <algorithm>
#include <functional>
using namespace std;

void
CSCDpin96CntrResDoc::Draw(wxDC * pDc)
{

    assert(pDc);
    CSCDcElement::SetDC((CSCDC *) pDc);


    int i;

    for (i = 0; i < BlockCount(); i++) {
        m_parrBlock[i]->Draw();
    }



#ifndef BLOCK_TEST
    wxPen pen = pDc->GetPen();

    pen.SetColour(wxColour(*wxRED));
    pDc->SetPen(pen);

    for (i = PMUF_0; i <= PMUF_6; i++)
        m_parrWire[i]->Draw();

    pen.SetColour(wxColour(*wxGREEN));
    pDc->SetPen(pen);

    for (i = PMUS_0; i <= PMUS_6; i++)
        m_parrWire[i]->Draw();

    pen.SetColour(wxColour(*wxBLUE));
    pDc->SetPen(pen);

    for (i = MON_0; i <= MON_3; i++)
        m_parrWire[i]->Draw();

    pen.SetColour(wxColour(*wxBLACK));
    pDc->SetPen(pen);

    for (i = WIRE_DAC; i < WireCount(); i++)
        m_parrWire[i]->Draw();

#endif
}



#define DIAG_OFF_X 0
#define DIAG_OFF_Y 0
#define SWITCH_STEP 17

#define GRID_STEP CONNECTION_STEP

#define FIRST_X_BLK GRID_STEP*9
#define FIRST_Y_BLK GRID_STEP

#define IO_DISTANCE_Y 20
#define IO_DISTANCE_Y 20

#define BLK_OFF_X 20
#define BLK_OFF_Y GRID_STEP*3

#ifndef BLOCK_TEST
void
CSCDpin96CntrResDoc::CreateBlocks()
{


    CSCBlock::setBlockScale(2.0);

    m_parrBlock = new CSCBlock *[BLOCKS];
    m_parrWire = new CSCWire *[WIRES];

    wxCoord xDiag = 0;
    wxCoord yDiag = SWITCH_STEP;


    //int iWr = -1;
    wxCoord x1, y1, x2, y2, x3, y3;

    xDiag = SWITCH_STEP * 5;
    m_parrBlock[PE_GROUP_0] =
        new CSCParallelRelay(CSCDpin96CntrRes::PE_GROUP_0, 5, 3,
                             CSCParallelRelay::SWITCHED_OFF, xDiag, yDiag,
                             CSCBlock::BASE_XY, CSCBlock::ORIGIN);

    xDiag += GRID_STEP * 30;

    m_parrBlock[PE_GROUP_1] =
        new CSCParallelRelay(CSCDpin96CntrRes::PE_GROUP_1, 5, 3,
                             CSCParallelRelay::SWITCHED_OFF, xDiag, yDiag,
                             CSCBlock::BASE_XY, CSCBlock::ORIGIN);

    xDiag += GRID_STEP * 30;


    m_parrBlock[PE_GROUP_2] =
        new CSCParallelRelay(CSCDpin96CntrRes::PE_GROUP_2, 5, 3,
                             CSCParallelRelay::SWITCHED_OFF, xDiag, yDiag,
                             CSCBlock::BASE_XY, CSCBlock::ORIGIN);

    xDiag += GRID_STEP * 30;

    m_parrBlock[PE_GROUP_3] =
        new CSCParallelRelay(CSCDpin96CntrRes::PE_GROUP_3, 5, 3,
                             CSCParallelRelay::SWITCHED_OFF, xDiag, yDiag,
                             CSCBlock::BASE_XY, CSCBlock::ORIGIN);

    xDiag = GRID_STEP * 40;
    yDiag = GRID_STEP * 20;

    m_parrBlock[ADC_CAL_FORCE_RELAY] = new CSCGroupRelay(20, 8, xDiag, yDiag,
                                                         CSCBlock::BASE_XY,
                                                         CSCBlock::ORIGIN,
                                                         CSCBlock::
                                                         BLK_CAL_RELAY);

    ((CSCGroupRelay *) m_parrBlock[ADC_CAL_FORCE_RELAY])->SetRelayCircuitId(0,
                                                                            CSCDpin96CntrRes::
                                                                            F_OHMS_1_MEG);
    ((CSCGroupRelay *) m_parrBlock[ADC_CAL_FORCE_RELAY])->SetRelayCircuitId(1,
                                                                            CSCDpin96CntrRes::
                                                                            F_OHMS_249_K);
    ((CSCGroupRelay *) m_parrBlock[ADC_CAL_FORCE_RELAY])->SetRelayCircuitId(2,
                                                                            CSCDpin96CntrRes::
                                                                            F_OHMS_62_K);
    ((CSCGroupRelay *) m_parrBlock[ADC_CAL_FORCE_RELAY])->SetRelayCircuitId(3,
                                                                            CSCDpin96CntrRes::
                                                                            F_OHMS_16_K);
    ((CSCGroupRelay *) m_parrBlock[ADC_CAL_FORCE_RELAY])->SetRelayCircuitId(4,
                                                                            CSCDpin96CntrRes::
                                                                            F_OHMS_3_9_K);
    ((CSCGroupRelay *) m_parrBlock[ADC_CAL_FORCE_RELAY])->SetRelayCircuitId(5,
                                                                            CSCDpin96CntrRes::
                                                                            F_OHMS_1_K);
    ((CSCGroupRelay *) m_parrBlock[ADC_CAL_FORCE_RELAY])->SetRelayCircuitId(6,
                                                                            CSCDpin96CntrRes::
                                                                            F_OHMS_255);
    ((CSCGroupRelay *) m_parrBlock[ADC_CAL_FORCE_RELAY])->SetRelayCircuitId(7,
                                                                            CSCDpin96CntrRes::
                                                                            F_OHMS_64);


    yDiag += 170;
    m_parrBlock[ADC_CAL_SENSE_RELAY] = new CSCGroupRelay(20, 8, xDiag, yDiag,
                                                         CSCBlock::BASE_XY,
                                                         CSCBlock::ORIGIN,
                                                         CSCBlock::
                                                         BLK_CAL_RELAY);

    ((CSCGroupRelay *) m_parrBlock[ADC_CAL_SENSE_RELAY])->SetRelayCircuitId(0,
                                                                            CSCDpin96CntrRes::
                                                                            S_OHMS_1_MEG);
    ((CSCGroupRelay *) m_parrBlock[ADC_CAL_SENSE_RELAY])->SetRelayCircuitId(1,
                                                                            CSCDpin96CntrRes::
                                                                            S_OHMS_249_K);
    ((CSCGroupRelay *) m_parrBlock[ADC_CAL_SENSE_RELAY])->SetRelayCircuitId(2,
                                                                            CSCDpin96CntrRes::
                                                                            S_OHMS_62_K);
    ((CSCGroupRelay *) m_parrBlock[ADC_CAL_SENSE_RELAY])->SetRelayCircuitId(3,
                                                                            CSCDpin96CntrRes::
                                                                            S_OHMS_16_K);
    ((CSCGroupRelay *) m_parrBlock[ADC_CAL_SENSE_RELAY])->SetRelayCircuitId(4,
                                                                            CSCDpin96CntrRes::
                                                                            S_OHMS_3_9_K);
    ((CSCGroupRelay *) m_parrBlock[ADC_CAL_SENSE_RELAY])->SetRelayCircuitId(5,
                                                                            CSCDpin96CntrRes::
                                                                            S_OHMS_1_K);
    ((CSCGroupRelay *) m_parrBlock[ADC_CAL_SENSE_RELAY])->SetRelayCircuitId(6,
                                                                            CSCDpin96CntrRes::
                                                                            S_OHMS_255);
    ((CSCGroupRelay *) m_parrBlock[ADC_CAL_SENSE_RELAY])->SetRelayCircuitId(7,
                                                                            CSCDpin96CntrRes::
                                                                            S_OHMS_64);

    xDiag = GRID_STEP * 23;
    yDiag += 170;
    m_parrBlock[CENTRAL_DAC] = new CSCCentralDac(1, "DAC",
                                                 "testvalue",
                                                 CSCBlkLabel::LBL_BOTTOM,
                                                 xDiag,
                                                 yDiag,
                                                 CSCBlock::BASE_XY,
                                                 CSCBlock::ORIGIN);

    xDiag = GRID_STEP * 78;
    yDiag = GRID_STEP * 20;
    m_parrBlock[ADC_IN_RELAY_2] = new CSCGroupRelay(20, 8, xDiag, yDiag,
                                                    CSCBlock::BASE_XY,
                                                    CSCBlock::ORIGIN);

    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_2])->SetRelayCircuitId(0,
                                                                       CSCDpin96CntrRes::
                                                                       CAL_FH);
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_2])->SetRelayCircuitId(1,
                                                                       CSCDpin96CntrRes::
                                                                       CAL_SH);
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_2])->SetRelayCircuitId(2,
                                                                       CSCDpin96CntrRes::
                                                                       CAL_FL);
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_2])->SetRelayCircuitId(3,
                                                                       CSCDpin96CntrRes::
                                                                       CAL_SL);
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_2])->SetRelayCircuitId(4,
                                                                       CSCDpin96CntrRes::
                                                                       MON);
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_2])->SetRelayCircuitId(5,
                                                                       CSCDpin96CntrRes::
                                                                       OM_DIODE0);
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_2])->SetRelayCircuitId(6,
                                                                       CSCDpin96CntrRes::
                                                                       OM_DIODE1);
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_2])->SetRelayCircuitId(7,
                                                                       CSCDpin96CntrRes::
                                                                       CAL_DAC);
    yDiag += 160;
    m_parrBlock[ADC_IN_RELAY_0] = new CSCGroupRelay(20, 8, xDiag, yDiag,
                                                    CSCBlock::BASE_XY,
                                                    CSCBlock::ORIGIN);

    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_0])->SetRelayCircuitId(0,
                                                                       CSCDpin96CntrRes::
                                                                       Supply_13_2V);
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_0])->SetRelayCircuitId(1,
                                                                       CSCDpin96CntrRes::
                                                                       Supply_9V);
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_0])->SetRelayCircuitId(2,
                                                                       CSCDpin96CntrRes::
                                                                       Supply_7V);
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_0])->SetRelayCircuitId(3,
                                                                       CSCDpin96CntrRes::
                                                                       Supply_3_3V);
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_0])->SetRelayCircuitId(4,
                                                                       CSCDpin96CntrRes::
                                                                       Supply_2_5V);
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_0])->SetRelayCircuitId(5,
                                                                       CSCDpin96CntrRes::
                                                                       Supply_2V);
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_0])->SetRelayCircuitId(6,
                                                                       CSCDpin96CntrRes::
                                                                       Supply_1_8V_Om0);
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_0])->SetRelayCircuitId(7,
                                                                       CSCDpin96CntrRes::
                                                                       Supply_1_8V_Om1);

    yDiag += 160;
    m_parrBlock[ADC_IN_RELAY_1] = new CSCGroupRelay(20, 8, xDiag, yDiag,
                                                    CSCBlock::BASE_XY,
                                                    CSCBlock::ORIGIN);

    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_1])->SetRelayCircuitId(0,
                                                                       CSCDpin96CntrRes::
                                                                       Supply_1_5V);
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_1])->SetRelayCircuitId(1,
                                                                       CSCDpin96CntrRes::
                                                                       Supply__3_3V);
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_1])->SetRelayCircuitId(2,
                                                                       CSCDpin96CntrRes::
                                                                       Supply__12V);
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_1])->SetRelayCircuitId(3,
                                                                       CSCDpin96CntrRes::
                                                                       Supply_3_3V_BP);
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_1])->SetRelayCircuitId(4,
                                                                       CSCDpin96CntrRes::
                                                                       Supply_2_5V_BP);
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_1])->SetRelayCircuitId(5,
                                                                       CSCDpin96CntrRes::
                                                                       Supply_1_8V_BP);
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_1])->SetRelayCircuitId(6,
                                                                       CSCDpin96CntrRes::
                                                                       Logical_Zero);
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_1])->SetRelayCircuitId(7,
                                                                       CSCDpin96CntrRes::
                                                                       Analog_GND);


    //DAC to ADC_IN_2
    x1 = m_parrBlock[CENTRAL_DAC]->ConnectX(0);
    y1 = m_parrBlock[CENTRAL_DAC]->ConnectY(0);
    x2 = m_parrBlock[ADC_IN_RELAY_2]->ConnectX(7);
    y2 = m_parrBlock[ADC_IN_RELAY_2]->ConnectY(7);
    wxPoint *pt = new wxPoint[4];

    pt[0] = wxPoint(x1 - 1, y1);
    pt[1] = wxPoint(x1 + SWITCH_STEP * 11, y1);
    pt[2] = wxPoint(x1 + SWITCH_STEP * 11, y2);
    pt[3] = wxPoint(x2, y2);

    m_parrWire[WIRE_DAC] = new CSCWire(4, pt);


    m_parrBlock[CENTRAL_ADC] = new CSCCentralADC(1, "ADC",
                                                 "testvalue",
                                                 CSCBlkLabel::LBL_BOTTOM,
                                                 m_parrBlock[ADC_IN_RELAY_0]->
                                                 ConnectX(11) +
                                                 SWITCH_STEP * 4,
                                                 m_parrBlock[ADC_IN_RELAY_0]->
                                                 ConnectY(11),
                                                 CSCBlock::CONNECT_0,
                                                 CSCBlock::ORIGIN);

    x1 = m_parrBlock[ADC_IN_RELAY_0]->ConnectX(11);
    y1 = m_parrBlock[ADC_IN_RELAY_0]->ConnectY(11);
    x2 = m_parrBlock[CENTRAL_ADC]->ConnectX(0);
    y2 = m_parrBlock[CENTRAL_ADC]->ConnectY(0);


    m_parrWire[WIRE_ADC] = new CSCWire(x1 - 1, y1, x2 + 1, y2); //->

    m_parrBlock[RESISTOR_1M] =
        new CSCResistor(m_parrBlock[ADC_CAL_FORCE_RELAY]->ConnectX(0) -
                        SWITCH_STEP * 9,
                        m_parrBlock[ADC_CAL_FORCE_RELAY]->ConnectY(0),
                        CSCBlock::CONNECT_1, CSCBlock::ORIGIN);

    x1 = m_parrBlock[RESISTOR_1M]->ConnectX(1);
    y1 = m_parrBlock[RESISTOR_1M]->ConnectY(1);
    x2 = m_parrBlock[ADC_CAL_FORCE_RELAY]->ConnectX(0);
    y2 = y1;

    m_parrWire[WIRE_RES1M_0] = new CSCWire(x1 - 1, y1, x2 + 1, y2);     //->


    m_parrBlock[RESISTOR_249K] =
        new CSCResistor(m_parrBlock[ADC_CAL_FORCE_RELAY]->ConnectX(1) -
                        SWITCH_STEP * 9,
                        m_parrBlock[ADC_CAL_FORCE_RELAY]->ConnectY(1),
                        CSCBlock::CONNECT_1, CSCBlock::ORIGIN);

    y1 = m_parrBlock[RESISTOR_249K]->ConnectY(1);

    m_parrWire[WIRE_RES249K_0] = new CSCWire(x1 - 1, y1, x2 + 1, y1);   //->

    m_parrBlock[RESISTOR_62K] =
        new CSCResistor(m_parrBlock[ADC_CAL_FORCE_RELAY]->ConnectX(2) -
                        SWITCH_STEP * 9,
                        m_parrBlock[ADC_CAL_FORCE_RELAY]->ConnectY(2),
                        CSCBlock::CONNECT_1, CSCBlock::ORIGIN);

    y1 = m_parrBlock[RESISTOR_62K]->ConnectY(1);

    m_parrWire[WIRE_RES62K_0] = new CSCWire(x1 - 1, y1, x2 + 1, y1);    //->

    m_parrBlock[RESISTOR_16K] =
        new CSCResistor(m_parrBlock[ADC_CAL_FORCE_RELAY]->ConnectX(3) -
                        SWITCH_STEP * 9,
                        m_parrBlock[ADC_CAL_FORCE_RELAY]->ConnectY(3),
                        CSCBlock::CONNECT_1, CSCBlock::ORIGIN);

    y1 = m_parrBlock[RESISTOR_16K]->ConnectY(1);

    m_parrWire[WIRE_RES16K_0] = new CSCWire(x1 - 1, y1, x2 + 1, y1);    //->

    m_parrBlock[RESISTOR_39K] =
        new CSCResistor(m_parrBlock[ADC_CAL_FORCE_RELAY]->ConnectX(4) -
                        SWITCH_STEP * 9,
                        m_parrBlock[ADC_CAL_FORCE_RELAY]->ConnectY(4),
                        CSCBlock::CONNECT_1, CSCBlock::ORIGIN);

    y1 = m_parrBlock[RESISTOR_39K]->ConnectY(1);

    m_parrWire[WIRE_RES39K_0] = new CSCWire(x1 - 1, y1, x2 + 1, y1);    //->

    m_parrBlock[RESISTOR_1K] =
        new CSCResistor(m_parrBlock[ADC_CAL_FORCE_RELAY]->ConnectX(5) -
                        SWITCH_STEP * 9,
                        m_parrBlock[ADC_CAL_FORCE_RELAY]->ConnectY(5),
                        CSCBlock::CONNECT_1, CSCBlock::ORIGIN);

    y1 = m_parrBlock[RESISTOR_1K]->ConnectY(1);

    m_parrWire[WIRE_RES1K_0] = new CSCWire(x1 - 1, y1, x2 + 1, y1);     //->

    m_parrBlock[RESISTOR_255] =
        new CSCResistor(m_parrBlock[ADC_CAL_FORCE_RELAY]->ConnectX(6) -
                        SWITCH_STEP * 9,
                        m_parrBlock[ADC_CAL_FORCE_RELAY]->ConnectY(6),
                        CSCBlock::CONNECT_1, CSCBlock::ORIGIN);

    y1 = m_parrBlock[RESISTOR_255]->ConnectY(1);

    m_parrWire[WIRE_RES255_0] = new CSCWire(x1 - 1, y1, x2 + 1, y1);    //->

    m_parrBlock[RESISTOR_64] =
        new CSCResistor(m_parrBlock[ADC_CAL_FORCE_RELAY]->ConnectX(7) -
                        SWITCH_STEP * 9,
                        m_parrBlock[ADC_CAL_FORCE_RELAY]->ConnectY(7),
                        CSCBlock::CONNECT_1, CSCBlock::ORIGIN);

    y1 = m_parrBlock[RESISTOR_64]->ConnectY(1);
    m_parrWire[WIRE_RES64_0] = new CSCWire(x1 - 1, y1, x2 + 1, y1);     //->

    //--------------------------------------------------

    x1 = m_parrBlock[RESISTOR_1M]->ConnectX(0);
    y1 = m_parrBlock[RESISTOR_1M]->ConnectY(0);
    x2 = x1 - GRID_STEP * 6;
    y2 = y1;

    m_parrWire[WIRE_RES1M_1] = new CSCWire(x1 - 1, y1, x2 + 1, y1);     //->

    x1 = m_parrBlock[RESISTOR_249K]->ConnectX(0);
    y1 = m_parrBlock[RESISTOR_249K]->ConnectY(0);
    x2 = x1 - GRID_STEP * 6;
    y2 = y1;

    m_parrWire[WIRE_RES249K_1] = new CSCWire(x1 - 1, y1, x2 + 1, y1);   //->

    x1 = m_parrBlock[RESISTOR_62K]->ConnectX(0);
    y1 = m_parrBlock[RESISTOR_62K]->ConnectY(0);
    x2 = x1 - GRID_STEP * 6;
    y2 = y1;

    m_parrWire[WIRE_RES62K_1] = new CSCWire(x1 - 1, y1, x2 + 1, y1);    //->

    x1 = m_parrBlock[RESISTOR_16K]->ConnectX(0);
    y1 = m_parrBlock[RESISTOR_16K]->ConnectY(0);
    x2 = x1 - GRID_STEP * 6;
    y2 = y1;

    m_parrWire[WIRE_RES16K_1] = new CSCWire(x1 - 1, y1, x2 + 1, y1);    //->

    x1 = m_parrBlock[RESISTOR_39K]->ConnectX(0);
    y1 = m_parrBlock[RESISTOR_39K]->ConnectY(0);
    x2 = x1 - GRID_STEP * 6;
    y2 = y1;

    m_parrWire[WIRE_RES39K_1] = new CSCWire(x1 - 1, y1, x2 + 1, y1);    //->

    x1 = m_parrBlock[RESISTOR_1K]->ConnectX(0);
    y1 = m_parrBlock[RESISTOR_1K]->ConnectY(0);
    x2 = x1 - GRID_STEP * 6;
    y2 = y1;

    m_parrWire[WIRE_RES1K_1] = new CSCWire(x1 - 1, y1, x2 + 1, y1);     //->

    x1 = m_parrBlock[RESISTOR_255]->ConnectX(0);
    y1 = m_parrBlock[RESISTOR_255]->ConnectY(0);
    x2 = x1 - GRID_STEP * 6;
    y2 = y1;

    m_parrWire[WIRE_RES255_1] = new CSCWire(x1 - 1, y1, x2 + 1, y1);    //->

    x1 = m_parrBlock[RESISTOR_64]->ConnectX(0);
    y1 = m_parrBlock[RESISTOR_64]->ConnectY(0);
    x2 = x1 - GRID_STEP * 6;
    y2 = y1;

    m_parrWire[WIRE_RES64_1] = new CSCWire(x1 - 1, y1, x2 + 1, y1);     //->

    y1 = m_parrBlock[RESISTOR_1M]->ConnectY(0);
    y2 = m_parrBlock[RESISTOR_64]->ConnectY(0) + GRID_STEP * 6;


    m_parrWire[WIRE_1M_TO_GROUND] = new CSCWire(x2, y1, x2, y2);        //to the ground

    m_parrBlock[CENTRAL_GROUND] = new CSCGround(x2,
                                                y2,
                                                CSCBlock::CONNECT_0,
                                                CSCBlock::ORIGIN);


    //----------------------------------------------------------

    x1 = m_parrBlock[RESISTOR_1M]->ConnectX(1) + SWITCH_STEP;
    y1 = m_parrBlock[RESISTOR_1M]->ConnectY(1);
    x2 = m_parrBlock[ADC_CAL_SENSE_RELAY]->ConnectX(0);
    y2 = m_parrBlock[ADC_CAL_SENSE_RELAY]->ConnectY(0);
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1 - 1, y1);
    pt[1] = wxPoint(x1 - 1, y2);
    pt[2] = wxPoint(x2, y2);

    m_parrWire[WIRE_RES1M_2] = new CSCWire(3, pt);

    x1 = m_parrBlock[RESISTOR_249K]->ConnectX(1) + SWITCH_STEP * 2;
    y1 = m_parrBlock[RESISTOR_249K]->ConnectY(1);
    x2 = m_parrBlock[ADC_CAL_SENSE_RELAY]->ConnectX(1);
    y2 = m_parrBlock[ADC_CAL_SENSE_RELAY]->ConnectY(1);
    wxPoint *pt1 = new wxPoint[3];

    pt1[0] = wxPoint(x1 - 1, y1);
    pt1[1] = wxPoint(x1 - 1, y2);
    pt1[2] = wxPoint(x2, y2);

    m_parrWire[WIRE_RES249K_2] = new CSCWire(3, pt1);


    x1 = m_parrBlock[RESISTOR_62K]->ConnectX(1) + SWITCH_STEP * 3;
    y1 = m_parrBlock[RESISTOR_62K]->ConnectY(1);
    x2 = m_parrBlock[ADC_CAL_SENSE_RELAY]->ConnectX(2);
    y2 = m_parrBlock[ADC_CAL_SENSE_RELAY]->ConnectY(2);
    wxPoint *pt2 = new wxPoint[3];

    pt2[0] = wxPoint(x1 - 1, y1);
    pt2[1] = wxPoint(x1 - 1, y2);
    pt2[2] = wxPoint(x2, y2);

    m_parrWire[WIRE_RES62K_2] = new CSCWire(3, pt2);

    x1 = m_parrBlock[RESISTOR_16K]->ConnectX(1) + SWITCH_STEP * 4;
    y1 = m_parrBlock[RESISTOR_16K]->ConnectY(1);
    x2 = m_parrBlock[ADC_CAL_SENSE_RELAY]->ConnectX(3);
    y2 = m_parrBlock[ADC_CAL_SENSE_RELAY]->ConnectY(3);
    wxPoint *pt3 = new wxPoint[3];

    pt3[0] = wxPoint(x1 - 1, y1);
    pt3[1] = wxPoint(x1 - 1, y2);
    pt3[2] = wxPoint(x2, y2);

    m_parrWire[WIRE_RES16K_2] = new CSCWire(3, pt3);


    x1 = m_parrBlock[RESISTOR_39K]->ConnectX(1) + SWITCH_STEP * 5;
    y1 = m_parrBlock[RESISTOR_39K]->ConnectY(1);
    x2 = m_parrBlock[ADC_CAL_SENSE_RELAY]->ConnectX(4);
    y2 = m_parrBlock[ADC_CAL_SENSE_RELAY]->ConnectY(4);
    wxPoint *pt4 = new wxPoint[3];

    pt4[0] = wxPoint(x1 - 1, y1);
    pt4[1] = wxPoint(x1 - 1, y2);
    pt4[2] = wxPoint(x2, y2);

    m_parrWire[WIRE_RES39K_2] = new CSCWire(3, pt4);


    x1 = m_parrBlock[RESISTOR_1K]->ConnectX(1) + SWITCH_STEP * 6;
    y1 = m_parrBlock[RESISTOR_1K]->ConnectY(1);
    x2 = m_parrBlock[ADC_CAL_SENSE_RELAY]->ConnectX(5);
    y2 = m_parrBlock[ADC_CAL_SENSE_RELAY]->ConnectY(5);
    wxPoint *pt5 = new wxPoint[3];

    pt5[0] = wxPoint(x1 - 1, y1);
    pt5[1] = wxPoint(x1 - 1, y2);
    pt5[2] = wxPoint(x2, y2);

    m_parrWire[WIRE_RES1K_2] = new CSCWire(3, pt5);

    x1 = m_parrBlock[RESISTOR_255]->ConnectX(1) + SWITCH_STEP * 7;
    y1 = m_parrBlock[RESISTOR_255]->ConnectY(1);
    x2 = m_parrBlock[ADC_CAL_SENSE_RELAY]->ConnectX(6);
    y2 = m_parrBlock[ADC_CAL_SENSE_RELAY]->ConnectY(6);
    wxPoint *pt6 = new wxPoint[3];

    pt6[0] = wxPoint(x1 - 1, y1);
    pt6[1] = wxPoint(x1 - 1, y2);
    pt6[2] = wxPoint(x2, y2);

    m_parrWire[WIRE_RES255_2] = new CSCWire(3, pt6);

    x1 = m_parrBlock[RESISTOR_64]->ConnectX(1) + SWITCH_STEP * 8;
    y1 = m_parrBlock[RESISTOR_64]->ConnectY(1);
    x2 = m_parrBlock[ADC_CAL_SENSE_RELAY]->ConnectX(7);
    y2 = m_parrBlock[ADC_CAL_SENSE_RELAY]->ConnectY(7);
    wxPoint *pt7 = new wxPoint[3];

    pt7[0] = wxPoint(x1 - 1, y1);
    pt7[1] = wxPoint(x1 - 1, y2);
    pt7[2] = wxPoint(x2, y2);

    m_parrWire[WIRE_RES64_2] = new CSCWire(3, pt7);


    x1 = m_parrBlock[ADC_CAL_FORCE_RELAY]->ConnectX(8);
    y1 = m_parrBlock[ADC_CAL_FORCE_RELAY]->ConnectY(8);
    x2 = m_parrBlock[ADC_CAL_FORCE_RELAY]->ConnectX(15);
    y2 = m_parrBlock[ADC_CAL_FORCE_RELAY]->ConnectY(15);

    m_parrWire[PMUF_5] = new CSCWire(x1, y1, x2, y2);   //->

    x1 = m_parrBlock[ADC_CAL_SENSE_RELAY]->ConnectX(8);
    y1 = m_parrBlock[ADC_CAL_SENSE_RELAY]->ConnectY(8);
    x2 = m_parrBlock[ADC_CAL_SENSE_RELAY]->ConnectX(15);
    y2 = m_parrBlock[ADC_CAL_SENSE_RELAY]->ConnectY(15);

    m_parrWire[PMUS_4] = new CSCWire(x1, y1, x2, y2);   //->

    x1 = m_parrBlock[ADC_IN_RELAY_2]->ConnectX(8);
    y1 = m_parrBlock[ADC_IN_RELAY_2]->ConnectY(8);
    x2 = m_parrBlock[ADC_IN_RELAY_2]->ConnectX(15);
    y2 = m_parrBlock[ADC_IN_RELAY_2]->ConnectY(15);

    m_parrWire[WIRE_ADC_IN_RELAY_2] = new CSCWire(x1, y1, x2, y2);      //->

    x1 = m_parrBlock[ADC_IN_RELAY_0]->ConnectX(8);
    y1 = m_parrBlock[ADC_IN_RELAY_0]->ConnectY(8);
    x2 = m_parrBlock[ADC_IN_RELAY_0]->ConnectX(15);
    y2 = m_parrBlock[ADC_IN_RELAY_0]->ConnectY(15);

    m_parrWire[WIRE_ADC_IN_RELAY_0] = new CSCWire(x1, y1, x2, y2);      //->

    x1 = m_parrBlock[ADC_IN_RELAY_1]->ConnectX(8);
    y1 = m_parrBlock[ADC_IN_RELAY_1]->ConnectY(8);
    x2 = m_parrBlock[ADC_IN_RELAY_1]->ConnectX(15);
    y2 = m_parrBlock[ADC_IN_RELAY_1]->ConnectY(15);

    m_parrWire[WIRE_ADC_IN_RELAY_1] = new CSCWire(x1, y1, x2, y2);      //->

    // PE_BLOCKs connections

    x1 = m_parrBlock[PE_GROUP_0]->ConnectX(3);
    y1 = m_parrBlock[PE_GROUP_0]->ConnectY(3);
    x2 = x1 + SWITCH_STEP * 4;
    y2 = y1;
    x3 = m_parrBlock[PE_GROUP_3]->ConnectX(3);
    y3 = m_parrBlock[PE_GROUP_3]->ConnectY(3);
    pt = new wxPoint[6];
    pt[0] = wxPoint(x1 - 1, y1);
    pt[1] = wxPoint(x2, y1);
    pt[2] = wxPoint(x2, y2 + SWITCH_STEP * 4);
    pt[3] = wxPoint(x3 + SWITCH_STEP * 4, y2 + SWITCH_STEP * 4);
    pt[4] = wxPoint(x3 + SWITCH_STEP * 4, y2);
    pt[5] = wxPoint(x3, y3);

    m_parrWire[PMUF_0] = new CSCWire(6, pt);

    x1 = m_parrBlock[PE_GROUP_1]->ConnectX(3);
    y1 = m_parrBlock[PE_GROUP_1]->ConnectY(3);
    x2 = x1 + SWITCH_STEP * 4;
    y2 = y1 + SWITCH_STEP * 4;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1 - 1, y1);
    pt[1] = wxPoint(x2, y1);
    pt[2] = wxPoint(x2, y2);

    m_parrWire[PMUF_1] = new CSCWire(3, pt);


    x1 = m_parrBlock[PE_GROUP_1]->ConnectX(4);
    y1 = m_parrBlock[PE_GROUP_1]->ConnectY(4);
    x2 = x1 + SWITCH_STEP * 3;
    y2 = y1 + SWITCH_STEP * 4;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1 - 1, y1);
    pt[1] = wxPoint(x2, y1);
    pt[2] = wxPoint(x2, y2);

    m_parrWire[PMUS_1] = new CSCWire(3, pt);


    x1 = m_parrBlock[PE_GROUP_1]->ConnectX(5);
    y1 = m_parrBlock[PE_GROUP_1]->ConnectY(5);
    x2 = x1 + SWITCH_STEP * 2;
    y2 = y1 + SWITCH_STEP * 4;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1 - 1, y1);
    pt[1] = wxPoint(x2, y1);
    pt[2] = wxPoint(x2, y2);

    m_parrWire[MON_1] = new CSCWire(3, pt);



    x1 = m_parrBlock[PE_GROUP_2]->ConnectX(3);
    y1 = m_parrBlock[PE_GROUP_2]->ConnectY(3);
    x2 = x1 + SWITCH_STEP * 4;
    y2 = y1 + SWITCH_STEP * 4;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1 - 1, y1);
    pt[1] = wxPoint(x2, y1);
    pt[2] = wxPoint(x2, y2);

    m_parrWire[PMUF_2] = new CSCWire(3, pt);


    x1 = m_parrBlock[PE_GROUP_2]->ConnectX(4);
    y1 = m_parrBlock[PE_GROUP_2]->ConnectY(4);
    x2 = x1 + SWITCH_STEP * 3;
    y2 = y1 + SWITCH_STEP * 4;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1 - 1, y1);
    pt[1] = wxPoint(x2, y1);
    pt[2] = wxPoint(x2, y2);

    m_parrWire[PMUS_2] = new CSCWire(3, pt);


    x1 = m_parrBlock[PE_GROUP_2]->ConnectX(5);
    y1 = m_parrBlock[PE_GROUP_2]->ConnectY(5);
    x2 = x1 + SWITCH_STEP * 2;
    y2 = y1 + SWITCH_STEP * 4;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1 - 1, y1);
    pt[1] = wxPoint(x2, y1);
    pt[2] = wxPoint(x2, y2);

    m_parrWire[MON_2] = new CSCWire(3, pt);



    x1 = m_parrBlock[PE_GROUP_0]->ConnectX(4);
    y1 = m_parrBlock[PE_GROUP_0]->ConnectY(4);
    x2 = x1 + SWITCH_STEP * 3;
    y2 = y1;
    x3 = m_parrBlock[PE_GROUP_3]->ConnectX(4);
    y3 = m_parrBlock[PE_GROUP_3]->ConnectY(4);
    pt = new wxPoint[6];
    pt[0] = wxPoint(x1 - 1, y1);
    pt[1] = wxPoint(x2, y1);
    pt[2] = wxPoint(x2, y2 + SWITCH_STEP * 4);
    pt[3] = wxPoint(x3 + SWITCH_STEP * 3, y2 + SWITCH_STEP * 4);
    pt[4] = wxPoint(x3 + SWITCH_STEP * 3, y2);
    pt[5] = wxPoint(x3, y3);

    m_parrWire[PMUS_0] = new CSCWire(6, pt);

    x1 = m_parrBlock[PE_GROUP_0]->ConnectX(5);
    y1 = m_parrBlock[PE_GROUP_0]->ConnectY(5);
    x2 = x1 + SWITCH_STEP * 2;
    y2 = y1;
    x3 = m_parrBlock[PE_GROUP_3]->ConnectX(5);
    y3 = m_parrBlock[PE_GROUP_3]->ConnectY(5);
    pt = new wxPoint[6];
    pt[0] = wxPoint(x1 - 1, y1);
    pt[1] = wxPoint(x2, y1);
    pt[2] = wxPoint(x2, y2 + SWITCH_STEP * 4);
    pt[3] = wxPoint(x3 + SWITCH_STEP * 2, y2 + SWITCH_STEP * 4);
    pt[4] = wxPoint(x3 + SWITCH_STEP * 2, y2);
    pt[5] = wxPoint(x3, y3);

    m_parrWire[MON_0] = new CSCWire(6, pt);


    x1 = m_parrBlock[ADC_IN_RELAY_2]->ConnectX(11);
    y1 = m_parrBlock[ADC_IN_RELAY_2]->ConnectY(11);
    x2 = x1 + SWITCH_STEP * 2;
    y2 = y1;
    x3 = m_parrBlock[ADC_IN_RELAY_1]->ConnectX(11);
    y3 = m_parrBlock[ADC_IN_RELAY_1]->ConnectY(11);
    pt = new wxPoint[4];
    pt[0] = wxPoint(x1 - 1, y1);
    pt[1] = wxPoint(x2, y1);
    pt[2] = wxPoint(x2, y3);
    pt[3] = wxPoint(x3, y3);

    m_parrWire[WIRE_ADC_2_TO_1] = new CSCWire(4, pt);

//MON
    x1 = m_parrBlock[ADC_CAL_FORCE_RELAY]->ConnectX(8) + SWITCH_STEP * 4;
    y1 = m_parrBlock[PE_GROUP_0]->ConnectY(5) + SWITCH_STEP * 4;
    x2 = m_parrBlock[ADC_IN_RELAY_2]->ConnectX(4);
    y2 = m_parrBlock[ADC_IN_RELAY_2]->ConnectY(4);

    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x1, y2);
    pt[2] = wxPoint(x2, y2);


    m_parrWire[MON_3] = new CSCWire(3, pt);


    m_parrBlock[CENTRAL_SWITCH] =
        new CSCParallelRelay(0, 5, 2, CSCParallelRelay::SWITCHED_OFF,
                             m_parrBlock[ADC_IN_RELAY_1]->ConnectX(0),
                             m_parrBlock[ADC_IN_RELAY_1]->ConnectY(11) +
                             SWITCH_STEP * 6 + 2, CSCBlock::BASE_XY,
                             CSCBlock::ORIGIN, CSCBlock::CAL_BUS_RELAY);

//PMUS
    x1 = m_parrBlock[ADC_CAL_FORCE_RELAY]->ConnectX(8) + SWITCH_STEP * 5;
    y1 = m_parrBlock[PE_GROUP_0]->ConnectY(5) + SWITCH_STEP * 3;
    x2 = m_parrBlock[CENTRAL_SWITCH]->ConnectX(1);
    y2 = m_parrBlock[CENTRAL_SWITCH]->ConnectY(1);

    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1 + 1);
    pt[1] = wxPoint(x1, y2);
    pt[2] = wxPoint(x2, y2);


    m_parrWire[PMUS_3] = new CSCWire(3, pt);


//PMUF
    x1 = m_parrBlock[ADC_CAL_FORCE_RELAY]->ConnectX(8) + SWITCH_STEP * 6;
    y1 = m_parrBlock[PE_GROUP_0]->ConnectY(5) + SWITCH_STEP * 2;
    x2 = m_parrBlock[CENTRAL_SWITCH]->ConnectX(0);
    y2 = m_parrBlock[CENTRAL_SWITCH]->ConnectY(0);

    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1 + 2);
    pt[1] = wxPoint(x1, y2);
    pt[2] = wxPoint(x2, y2);


    m_parrWire[PMUF_3] = new CSCWire(3, pt);


    //FORCE TO PMUF
    x1 = m_parrBlock[ADC_CAL_FORCE_RELAY]->ConnectX(11);
    y1 = m_parrBlock[ADC_CAL_FORCE_RELAY]->ConnectY(11);
    x2 = m_parrBlock[ADC_CAL_FORCE_RELAY]->ConnectX(8) + SWITCH_STEP * 6;
    y2 = y1;

    m_parrWire[PMUF_4] = new CSCWire(x1 + 1, y1, x2, y2);


    //SENSE TO PMUS
    x1 = m_parrBlock[ADC_CAL_SENSE_RELAY]->ConnectX(11);
    y1 = m_parrBlock[ADC_CAL_SENSE_RELAY]->ConnectY(11);
    x2 = m_parrBlock[ADC_CAL_FORCE_RELAY]->ConnectX(8) + SWITCH_STEP * 5;
    y2 = y1;

    m_parrWire[PMUS_5] = new CSCWire(x1, y1, x2, y2);

    //IN_2 to PMUF
    x1 = m_parrBlock[ADC_IN_RELAY_2]->ConnectX(0);
    y1 = m_parrBlock[ADC_IN_RELAY_2]->ConnectY(0);
    x2 = m_parrBlock[ADC_CAL_FORCE_RELAY]->ConnectX(8) + SWITCH_STEP * 6;
    y2 = y1;

    m_parrWire[PMUF_6] = new CSCWire(x1 - 1, y1, x2, y2);

    //IN_2 to PMUS
    x1 = m_parrBlock[ADC_IN_RELAY_2]->ConnectX(1);
    y1 = m_parrBlock[ADC_IN_RELAY_2]->ConnectY(1);
    x2 = m_parrBlock[ADC_CAL_FORCE_RELAY]->ConnectX(8) + SWITCH_STEP * 5;
    y2 = y1;

    m_parrWire[PMUS_6] = new CSCWire(x1 - 1, y1, x2, y2);


//------------PE-------
    m_parrBlock[TEXT_0] = new CSCTextBlock("PMUF 0-23",
                                           m_parrBlock[PE_GROUP_0]->
                                           ConnectX(0),
                                           m_parrBlock[PE_GROUP_0]->
                                           ConnectY(0));

    m_parrBlock[TEXT_1] = new CSCTextBlock("PMUS 0-23",
                                           m_parrBlock[PE_GROUP_0]->
                                           ConnectX(1),
                                           m_parrBlock[PE_GROUP_0]->
                                           ConnectY(1));

    m_parrBlock[TEXT_2] = new CSCTextBlock("MON 0-23",
                                           m_parrBlock[PE_GROUP_0]->
                                           ConnectX(2),
                                           m_parrBlock[PE_GROUP_0]->
                                           ConnectY(2));

    m_parrBlock[TEXT_3] = new CSCTextBlock("PMUF 24-47",
                                           m_parrBlock[PE_GROUP_1]->
                                           ConnectX(0),
                                           m_parrBlock[PE_GROUP_1]->
                                           ConnectY(0));

    m_parrBlock[TEXT_4] = new CSCTextBlock("PMUS 24-47",
                                           m_parrBlock[PE_GROUP_1]->
                                           ConnectX(1),
                                           m_parrBlock[PE_GROUP_1]->
                                           ConnectY(1));

    m_parrBlock[TEXT_5] = new CSCTextBlock("MON 24-47",
                                           m_parrBlock[PE_GROUP_1]->
                                           ConnectX(2),
                                           m_parrBlock[PE_GROUP_1]->
                                           ConnectY(2));

    m_parrBlock[TEXT_6] = new CSCTextBlock("PMUF 48-71",
                                           m_parrBlock[PE_GROUP_2]->
                                           ConnectX(0),
                                           m_parrBlock[PE_GROUP_2]->
                                           ConnectY(0));

    m_parrBlock[TEXT_7] = new CSCTextBlock("PMUS 48-71",
                                           m_parrBlock[PE_GROUP_2]->
                                           ConnectX(1),
                                           m_parrBlock[PE_GROUP_2]->
                                           ConnectY(1));

    m_parrBlock[TEXT_8] = new CSCTextBlock("MON 48-71",
                                           m_parrBlock[PE_GROUP_2]->
                                           ConnectX(2),
                                           m_parrBlock[PE_GROUP_2]->
                                           ConnectY(2));

    m_parrBlock[TEXT_9] = new CSCTextBlock("PMUF 72-95",
                                           m_parrBlock[PE_GROUP_3]->
                                           ConnectX(0),
                                           m_parrBlock[PE_GROUP_3]->
                                           ConnectY(0));

    m_parrBlock[TEXT_10] = new CSCTextBlock("PMUS 72-95",
                                            m_parrBlock[PE_GROUP_3]->
                                            ConnectX(1),
                                            m_parrBlock[PE_GROUP_3]->
                                            ConnectY(1));

    m_parrBlock[TEXT_11] = new CSCTextBlock("MON 72-95",
                                            m_parrBlock[PE_GROUP_3]->
                                            ConnectX(2),
                                            m_parrBlock[PE_GROUP_3]->
                                            ConnectY(2));
    //-----------------FORSE------
    m_parrBlock[TEXT_12] = new CSCTextBlock("1M",
                                            m_parrBlock[RESISTOR_1M]->
                                            ConnectX(0),
                                            m_parrBlock[RESISTOR_1M]->
                                            ConnectY(0));
    m_parrBlock[TEXT_13] =
        new CSCTextBlock("249K", m_parrBlock[RESISTOR_249K]->ConnectX(0),
                         m_parrBlock[RESISTOR_249K]->ConnectY(0));
    m_parrBlock[TEXT_14] =
        new CSCTextBlock("62K", m_parrBlock[RESISTOR_62K]->ConnectX(0),
                         m_parrBlock[RESISTOR_62K]->ConnectY(0));
    m_parrBlock[TEXT_15] =
        new CSCTextBlock("16K", m_parrBlock[RESISTOR_16K]->ConnectX(0),
                         m_parrBlock[RESISTOR_16K]->ConnectY(0));
    m_parrBlock[TEXT_16] =
        new CSCTextBlock("3.9K", m_parrBlock[RESISTOR_39K]->ConnectX(0),
                         m_parrBlock[RESISTOR_39K]->ConnectY(0));
    m_parrBlock[TEXT_17] =
        new CSCTextBlock("1K", m_parrBlock[RESISTOR_1K]->ConnectX(0),
                         m_parrBlock[RESISTOR_1K]->ConnectY(0));
    m_parrBlock[TEXT_18] =
        new CSCTextBlock("255", m_parrBlock[RESISTOR_255]->ConnectX(0),
                         m_parrBlock[RESISTOR_255]->ConnectY(0));
    m_parrBlock[TEXT_19] =
        new CSCTextBlock("64", m_parrBlock[RESISTOR_64]->ConnectX(0),
                         m_parrBlock[RESISTOR_64]->ConnectY(0));

    //------------ADC_IN_RELAY_2-------------

    m_parrBlock[TEXT_20] = new CSCTextBlock("CAL FH",
                                            m_parrBlock[ADC_IN_RELAY_2]->
                                            ConnectX(0),
                                            m_parrBlock[ADC_IN_RELAY_2]->
                                            ConnectY(0));
    m_parrBlock[TEXT_21] =
        new CSCTextBlock("CAL SH", m_parrBlock[ADC_IN_RELAY_2]->ConnectX(1),
                         m_parrBlock[ADC_IN_RELAY_2]->ConnectY(1));
    m_parrBlock[TEXT_22] =
        new CSCTextBlock("CAL FL", m_parrBlock[ADC_IN_RELAY_2]->ConnectX(2),
                         m_parrBlock[ADC_IN_RELAY_2]->ConnectY(2));
    m_parrBlock[TEXT_23] =
        new CSCTextBlock("CAL SL", m_parrBlock[ADC_IN_RELAY_2]->ConnectX(3),
                         m_parrBlock[ADC_IN_RELAY_2]->ConnectY(3));
    m_parrBlock[TEXT_24] =
        new CSCTextBlock("MON", m_parrBlock[ADC_IN_RELAY_2]->ConnectX(4),
                         m_parrBlock[ADC_IN_RELAY_2]->ConnectY(4));
    m_parrBlock[TEXT_25] =
        new CSCTextBlock("OM DIODE0",
                         m_parrBlock[ADC_IN_RELAY_2]->ConnectX(5),
                         m_parrBlock[ADC_IN_RELAY_2]->ConnectY(5));
    m_parrBlock[TEXT_26] =
        new CSCTextBlock("OM DIODE1",
                         m_parrBlock[ADC_IN_RELAY_2]->ConnectX(6),
                         m_parrBlock[ADC_IN_RELAY_2]->ConnectY(6));
    m_parrBlock[TEXT_27] =
        new CSCTextBlock("CAL DAC", m_parrBlock[ADC_IN_RELAY_2]->ConnectX(7),
                         m_parrBlock[ADC_IN_RELAY_2]->ConnectY(7));

    //------------ADC_IN_RELAY_0-------------

    m_parrBlock[TEXT_28] = new CSCTextBlock("12V/2",
                                            m_parrBlock[ADC_IN_RELAY_0]->
                                            ConnectX(0),
                                            m_parrBlock[ADC_IN_RELAY_0]->
                                            ConnectY(0));
    m_parrBlock[TEXT_29] =
        new CSCTextBlock("9V/2", m_parrBlock[ADC_IN_RELAY_0]->ConnectX(1),
                         m_parrBlock[ADC_IN_RELAY_0]->ConnectY(1));
    m_parrBlock[TEXT_30] =
        new CSCTextBlock("7V", m_parrBlock[ADC_IN_RELAY_0]->ConnectX(2),
                         m_parrBlock[ADC_IN_RELAY_0]->ConnectY(2));
    m_parrBlock[TEXT_31] =
        new CSCTextBlock("3.3V", m_parrBlock[ADC_IN_RELAY_0]->ConnectX(3),
                         m_parrBlock[ADC_IN_RELAY_0]->ConnectY(3));
    m_parrBlock[TEXT_32] =
        new CSCTextBlock("2.5V", m_parrBlock[ADC_IN_RELAY_0]->ConnectX(4),
                         m_parrBlock[ADC_IN_RELAY_0]->ConnectY(4));
    m_parrBlock[TEXT_33] =
        new CSCTextBlock("2V", m_parrBlock[ADC_IN_RELAY_0]->ConnectX(5),
                         m_parrBlock[ADC_IN_RELAY_0]->ConnectY(5));
    m_parrBlock[TEXT_34] =
        new CSCTextBlock("1.8V OM1", m_parrBlock[ADC_IN_RELAY_0]->ConnectX(6),
                         m_parrBlock[ADC_IN_RELAY_0]->ConnectY(6));
    m_parrBlock[TEXT_35] =
        new CSCTextBlock("1.8V OM0", m_parrBlock[ADC_IN_RELAY_0]->ConnectX(7),
                         m_parrBlock[ADC_IN_RELAY_0]->ConnectY(7));

    //------------ADC_IN_RELAY_1-------------

    m_parrBlock[TEXT_36] = new CSCTextBlock("1.5V",
                                            m_parrBlock[ADC_IN_RELAY_1]->
                                            ConnectX(0),
                                            m_parrBlock[ADC_IN_RELAY_1]->
                                            ConnectY(0));
    m_parrBlock[TEXT_37] =
        new CSCTextBlock("-3.3V/2", m_parrBlock[ADC_IN_RELAY_1]->ConnectX(1),
                         m_parrBlock[ADC_IN_RELAY_1]->ConnectY(1));
    m_parrBlock[TEXT_38] =
        new CSCTextBlock("-9V/10", m_parrBlock[ADC_IN_RELAY_1]->ConnectX(2),
                         m_parrBlock[ADC_IN_RELAY_1]->ConnectY(2));
    m_parrBlock[TEXT_39] =
        new CSCTextBlock("3.3V BP", m_parrBlock[ADC_IN_RELAY_1]->ConnectX(3),
                         m_parrBlock[ADC_IN_RELAY_1]->ConnectY(3));
    m_parrBlock[TEXT_40] =
        new CSCTextBlock("2.5V BP", m_parrBlock[ADC_IN_RELAY_1]->ConnectX(4),
                         m_parrBlock[ADC_IN_RELAY_1]->ConnectY(4));
    m_parrBlock[TEXT_41] =
        new CSCTextBlock("1.8V BP", m_parrBlock[ADC_IN_RELAY_1]->ConnectX(5),
                         m_parrBlock[ADC_IN_RELAY_1]->ConnectY(5));
    m_parrBlock[TEXT_42] =
        new CSCTextBlock("Logic Zero",
                         m_parrBlock[ADC_IN_RELAY_1]->ConnectX(6),
                         m_parrBlock[ADC_IN_RELAY_1]->ConnectY(6));
    m_parrBlock[TEXT_43] =
        new CSCTextBlock("GND", m_parrBlock[ADC_IN_RELAY_1]->ConnectX(7),
                         m_parrBlock[ADC_IN_RELAY_1]->ConnectY(7));

    m_parrBlock[TEXT_44] = new CSCTextBlock("FORCE BACKPLANE CAL BUS", 0, 0);
    m_parrBlock[TEXT_44]->Place(m_parrBlock[CENTRAL_SWITCH]->ConnectX(3) +
                                m_parrBlock[TEXT_44]->Width(),
                                m_parrBlock[CENTRAL_SWITCH]->ConnectY(3));


    m_parrBlock[TEXT_45] = new CSCTextBlock("SENSE BACKPLANE CAL BUS", 0, 0);
    m_parrBlock[TEXT_45]->Place(m_parrBlock[CENTRAL_SWITCH]->ConnectX(4) +
                                m_parrBlock[TEXT_45]->Width(),
                                m_parrBlock[CENTRAL_SWITCH]->ConnectY(4));

    m_parrBlock[TEXT_46] = new CSCTextBlock("PMUF",
                                            m_parrBlock[PE_GROUP_0]->
                                            ConnectX(3) + SWITCH_STEP * 7,
                                            m_parrBlock[PE_GROUP_0]->
                                            ConnectY(3) + SWITCH_STEP * 4 +
                                            1);

    m_parrBlock[TEXT_47] = new CSCTextBlock("PMUS",
                                            m_parrBlock[PE_GROUP_0]->
                                            ConnectX(3) + SWITCH_STEP * 7,
                                            m_parrBlock[PE_GROUP_0]->
                                            ConnectY(3) + SWITCH_STEP * 5);

    m_parrBlock[TEXT_48] = new CSCTextBlock("MON",
                                            m_parrBlock[PE_GROUP_0]->
                                            ConnectX(3) + SWITCH_STEP * 7,
                                            m_parrBlock[PE_GROUP_0]->
                                            ConnectY(3) + SWITCH_STEP * 6 -
                                            1);

    m_parrBlock[TEXT_49] = new CSCTextBlock("Force",
                                            m_parrBlock[ADC_CAL_FORCE_RELAY]->
                                            BlockX() + SWITCH_STEP * 4,
                                            m_parrBlock[ADC_CAL_FORCE_RELAY]->
                                            BlockY());

    m_parrBlock[TEXT_50] = new CSCTextBlock("Sense",
                                            m_parrBlock[ADC_CAL_SENSE_RELAY]->
                                            BlockX() + SWITCH_STEP * 4,
                                            m_parrBlock[ADC_CAL_SENSE_RELAY]->
                                            BlockY());

	InitBlocks();
	
    DataFromHw();
}
#else

void
CSCDpin96CntrResDoc::CreateBlocks()
{
    CSCBlock::setBlockScale(1.0);

    m_parrBlock = new CSCBlock *[BLOCKS];
    m_parrBlock[0] =
        new CSCPort("ABC", CSCBlkLabel::LBL_RIGHT, 50, 50, CSCBlock::BASE_XY,
                    CSCBlock::ORIGIN);
}
#endif

void
CSCDpin96CntrResDoc::InitBlocks()
{
	((CSCGroupRelay *) m_parrBlock[ADC_CAL_FORCE_RELAY])->SetRelayName(0,
                                                                       "Force 1M");
    ((CSCGroupRelay *) m_parrBlock[ADC_CAL_FORCE_RELAY])->SetRelayName(1,
                                                                       "Force 249K");
    ((CSCGroupRelay *) m_parrBlock[ADC_CAL_FORCE_RELAY])->SetRelayName(2,
                                                                       "Force 62K");
    ((CSCGroupRelay *) m_parrBlock[ADC_CAL_FORCE_RELAY])->SetRelayName(3,
                                                                       "Force 16K");
    ((CSCGroupRelay *) m_parrBlock[ADC_CAL_FORCE_RELAY])->SetRelayName(4,
                                                                       "Force 3.9K");
    ((CSCGroupRelay *) m_parrBlock[ADC_CAL_FORCE_RELAY])->SetRelayName(5,
                                                                       "Force 1K");
    ((CSCGroupRelay *) m_parrBlock[ADC_CAL_FORCE_RELAY])->SetRelayName(6,
                                                                       "Force 255");
    ((CSCGroupRelay *) m_parrBlock[ADC_CAL_FORCE_RELAY])->SetRelayName(7,
                                                                       "Force 64");

    ((CSCGroupRelay *) m_parrBlock[ADC_CAL_SENSE_RELAY])->SetRelayName(0,
                                                                       "Sense 1M");
    ((CSCGroupRelay *) m_parrBlock[ADC_CAL_SENSE_RELAY])->SetRelayName(1,
                                                                       "Sense 249K");
    ((CSCGroupRelay *) m_parrBlock[ADC_CAL_SENSE_RELAY])->SetRelayName(2,
                                                                       "Sense 62K");
    ((CSCGroupRelay *) m_parrBlock[ADC_CAL_SENSE_RELAY])->SetRelayName(3,
                                                                       "Sense 16K");
    ((CSCGroupRelay *) m_parrBlock[ADC_CAL_SENSE_RELAY])->SetRelayName(4,
                                                                       "Sense 3.9K");
    ((CSCGroupRelay *) m_parrBlock[ADC_CAL_SENSE_RELAY])->SetRelayName(5,
                                                                       "Sense 1K");
    ((CSCGroupRelay *) m_parrBlock[ADC_CAL_SENSE_RELAY])->SetRelayName(6,
                                                                       "Sense 255");
    ((CSCGroupRelay *) m_parrBlock[ADC_CAL_SENSE_RELAY])->SetRelayName(7,
                                                                       "Sense 64");

//------------RELAY_2-------------


    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_2])->SetRelayName(0,
                                                                  sNamesArray[m_iCardNum][16].c_str());
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_2])->SetRelayName(1,
                                                                  sNamesArray[m_iCardNum][17].c_str());
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_2])->SetRelayName(2,
                                                                  sNamesArray[m_iCardNum][18].c_str());
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_2])->SetRelayName(3,
                                                                  sNamesArray[m_iCardNum][19].c_str());
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_2])->SetRelayName(4,
																  sNamesArray[m_iCardNum][20].c_str());
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_2])->SetRelayName(5,
                                                                  sNamesArray[m_iCardNum][21].c_str());
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_2])->SetRelayName(6,
                                                                  sNamesArray[m_iCardNum][22].c_str());
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_2])->SetRelayName(7,
                                                                  sNamesArray[m_iCardNum][23].c_str());


//------------RELAY_0-------------


    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_0])->SetRelayName(0,
                                                                  sNamesArray[m_iCardNum][0].c_str());
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_0])->SetRelayName(1,
                                                                  sNamesArray[m_iCardNum][1].c_str());
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_0])->SetRelayName(2,
                                                                  sNamesArray[m_iCardNum][2].c_str());
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_0])->SetRelayName(3,
                                                                  sNamesArray[m_iCardNum][3].c_str());
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_0])->SetRelayName(4,
                                                                  sNamesArray[m_iCardNum][4].c_str());
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_0])->SetRelayName(5,
                                                                  sNamesArray[m_iCardNum][5].c_str());
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_0])->SetRelayName(6,
                                                                  sNamesArray[m_iCardNum][6].c_str());
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_0])->SetRelayName(7,
                                                                  sNamesArray[m_iCardNum][7].c_str());


//------------RELAY_1-------------



    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_1])->SetRelayName(0,
                                                                  sNamesArray[m_iCardNum][8].c_str());
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_1])->SetRelayName(1,
                                                                  sNamesArray[m_iCardNum][9].c_str());
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_1])->SetRelayName(2,
                                                                  sNamesArray[m_iCardNum][10].c_str());
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_1])->SetRelayName(3,
                                                                  sNamesArray[m_iCardNum][11].c_str());
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_1])->SetRelayName(4,
                                                                  sNamesArray[m_iCardNum][12].c_str());
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_1])->SetRelayName(5,
                                                                  sNamesArray[m_iCardNum][13].c_str());
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_1])->SetRelayName(6,
                                                                  sNamesArray[m_iCardNum][14].c_str());
    ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_1])->SetRelayName(7,
                                                                  sNamesArray[m_iCardNum][15].c_str());

	 //------------ADC_IN_RELAY_2-------------

    ((CSCTextBlock *) m_parrBlock[TEXT_20])->ChangeLabel(sNamesArray[m_iCardNum][16].c_str());	 
    ((CSCTextBlock *) m_parrBlock[TEXT_21])->ChangeLabel(sNamesArray[m_iCardNum][17].c_str());
    ((CSCTextBlock *) m_parrBlock[TEXT_22])->ChangeLabel(sNamesArray[m_iCardNum][18].c_str());
    ((CSCTextBlock *) m_parrBlock[TEXT_23])->ChangeLabel(sNamesArray[m_iCardNum][19].c_str());
    ((CSCTextBlock *) m_parrBlock[TEXT_24])->ChangeLabel(sNamesArray[m_iCardNum][20].c_str());
    ((CSCTextBlock *) m_parrBlock[TEXT_25])->ChangeLabel(sNamesArray[m_iCardNum][21].c_str());
    ((CSCTextBlock *) m_parrBlock[TEXT_26])->ChangeLabel(sNamesArray[m_iCardNum][22].c_str());
    ((CSCTextBlock *) m_parrBlock[TEXT_27])->ChangeLabel(sNamesArray[m_iCardNum][23].c_str());

    //------------ADC_IN_RELAY_0-------------

    ((CSCTextBlock *) m_parrBlock[TEXT_28])->ChangeLabel(sNamesArray[m_iCardNum][0].c_str());
    ((CSCTextBlock *) m_parrBlock[TEXT_29])->ChangeLabel(sNamesArray[m_iCardNum][1].c_str());
    ((CSCTextBlock *) m_parrBlock[TEXT_30])->ChangeLabel(sNamesArray[m_iCardNum][2].c_str());
    ((CSCTextBlock *) m_parrBlock[TEXT_31])->ChangeLabel(sNamesArray[m_iCardNum][3].c_str());
    ((CSCTextBlock *) m_parrBlock[TEXT_32])->ChangeLabel(sNamesArray[m_iCardNum][4].c_str());
    ((CSCTextBlock *) m_parrBlock[TEXT_33])->ChangeLabel(sNamesArray[m_iCardNum][5].c_str());
    ((CSCTextBlock *) m_parrBlock[TEXT_34])->ChangeLabel(sNamesArray[m_iCardNum][6].c_str());
    ((CSCTextBlock *) m_parrBlock[TEXT_35])->ChangeLabel(sNamesArray[m_iCardNum][7].c_str());

    //------------ADC_IN_RELAY_1-------------

    ((CSCTextBlock *) m_parrBlock[TEXT_36])->ChangeLabel(sNamesArray[m_iCardNum][8].c_str());
    ((CSCTextBlock *) m_parrBlock[TEXT_37])->ChangeLabel(sNamesArray[m_iCardNum][9].c_str());
    ((CSCTextBlock *) m_parrBlock[TEXT_38])->ChangeLabel(sNamesArray[m_iCardNum][10].c_str());
    ((CSCTextBlock *) m_parrBlock[TEXT_39])->ChangeLabel(sNamesArray[m_iCardNum][11].c_str());
    ((CSCTextBlock *) m_parrBlock[TEXT_40])->ChangeLabel(sNamesArray[m_iCardNum][12].c_str());
    ((CSCTextBlock *) m_parrBlock[TEXT_41])->ChangeLabel(sNamesArray[m_iCardNum][13].c_str());
    ((CSCTextBlock *) m_parrBlock[TEXT_42])->ChangeLabel(sNamesArray[m_iCardNum][14].c_str());
    ((CSCTextBlock *) m_parrBlock[TEXT_43])->ChangeLabel(sNamesArray[m_iCardNum][15].c_str());
}

void
CSCDpin96CntrResDoc::DataFromHw()
{
    int iIC_PE_GRP_SEL = 0;
    int iANS_ADC_IN_RLY_CNTL = 0;
    int iANS_ADC_CAL_RLY_CNTL = 0;
    bool bBI_CAL_BUS_RLY = 0;
    unsigned int iANS_DAC = 0;
    unsigned int iANS_ADC_DAT = 0;

    GetMainFrame()->EnableDebug(false);
    m_pCentral->FormHW(iIC_PE_GRP_SEL,
                       iANS_ADC_IN_RLY_CNTL,
                       iANS_ADC_CAL_RLY_CNTL,
                       bBI_CAL_BUS_RLY, iANS_DAC, iANS_ADC_DAT);
    GetMainFrame()->EnableDebug(true);

    int i;

    for (i = 0; i < 4; i++)
        ((CSCParallelRelay *) m_parrBlock[i])->
            SetState((CSCSwitchState::EState) ! !(iIC_PE_GRP_SEL & (1 << i)));

    for (i = 0; i < 8; i++) {
        ((CSCGroupRelay *) m_parrBlock[ADC_CAL_SENSE_RELAY])->SetRelayState(i,
                                                                            (CSCSwitchState::
                                                                             EState)
                                                                            !
                                                                            !
                                                                            (iANS_ADC_CAL_RLY_CNTL
                                                                             &
                                                                             (1
                                                                              <<
                                                                              (i
                                                                               <<
                                                                               1))));
        ((CSCGroupRelay *) m_parrBlock[ADC_CAL_FORCE_RELAY])->SetRelayState(i,
                                                                            (CSCSwitchState::
                                                                             EState)
                                                                            !
                                                                            !
                                                                            (iANS_ADC_CAL_RLY_CNTL
                                                                             &
                                                                             (1
                                                                              <<
                                                                              ((i << 1) + 1))));

        ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_0])->SetRelayState(i,
                                                                       (CSCSwitchState::
                                                                        EState)
                                                                       !
                                                                       !
                                                                       (iANS_ADC_IN_RLY_CNTL
                                                                        & (1
                                                                           <<
                                                                           i)));
        ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_1])->SetRelayState(i,
                                                                       (CSCSwitchState::
                                                                        EState)
                                                                       !
                                                                       !
                                                                       (iANS_ADC_IN_RLY_CNTL
                                                                        & (1
                                                                           <<
                                                                           (i
                                                                            +
                                                                            8))));
        ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_2])->SetRelayState(i,
                                                                       (CSCSwitchState::
                                                                        EState)
                                                                       !
                                                                       !
                                                                       (iANS_ADC_IN_RLY_CNTL
                                                                        & (1
                                                                           <<
                                                                           (i
                                                                            +
                                                                            16))));
    }

    ((CSCParallelRelay *) m_parrBlock[CENTRAL_SWITCH])->
        SetState((CSCSwitchState::EState) bBI_CAL_BUS_RLY);

    //CSCBringupFrame* pFrame = wxGetApp().GetFrame();

    ((CSCCentralDac *) m_parrBlock[CENTRAL_DAC])->SetValue(iANS_DAC,
                                                           DataByRadixToStr
                                                           (iANS_DAC));
    ((CSCCentralADC *) m_parrBlock[CENTRAL_ADC])->SetValue(iANS_ADC_DAT,
                                                           DataByRadixToStr
                                                           (iANS_ADC_DAT));


    CSCDpin96CntrResView *pCentralView =
        (CSCDpin96CntrResView *) GetFirstView();
    pCentralView->Drawing()->Refresh();
}

//-------------------------

void
CSCDpin96CntrResDoc::SetAdcRelayState(CSCRelay * pRelay, bool bState)
{
    GetMainFrame()->EnableDebug(false);
    m_pCentral->setADCRelay(bState,
                            (CSCDpin96CntrRes::EAdcRelay) (pRelay->
                                                           CircuitId()));
    GetMainFrame()->EnableDebug(true);
    pRelay->SetState((CSCSwitchState::EState) bState);
}


//-----------------------------
void
CSCDpin96CntrResDoc::SetCalRelayState(CSCRelay * pRelay, bool bState,
                                      bool bBoth)
{
    CSCDpin96CntrRes::EAdcCalRlyRes eIdF = CSCDpin96CntrRes::OHMS_NULL;
    CSCDpin96CntrRes::EAdcCalRlyRes eIdS = CSCDpin96CntrRes::OHMS_NULL;
    int iVal = pRelay->CircuitId();
    int i = 0;

    //int temp = -1;

    while (iVal != 1) {
        iVal = iVal >> 1;
        i++;
    }

    if ((i % 2) == 0) {
        eIdS = (CSCDpin96CntrRes::EAdcCalRlyRes) pRelay->CircuitId();
    } else {
        eIdF = (CSCDpin96CntrRes::EAdcCalRlyRes) pRelay->CircuitId();
    }

    pRelay->SetState((CSCSwitchState::EState) bState);

    if (bBoth) {
        if (eIdF != CSCDpin96CntrRes::OHMS_NULL) {
            eIdS = (CSCDpin96CntrRes::EAdcCalRlyRes) (eIdF >> 1);
            ((CSCGroupRelay *) m_parrBlock[ADC_CAL_SENSE_RELAY])->
                SetRelayState(pRelay->RlyIndx(),
                              (CSCSwitchState::EState) bState);
        } else if (eIdS != CSCDpin96CntrRes::OHMS_NULL) {
            eIdF = (CSCDpin96CntrRes::EAdcCalRlyRes) (eIdS << 1);
            ((CSCGroupRelay *) m_parrBlock[ADC_CAL_FORCE_RELAY])->
                SetRelayState(pRelay->RlyIndx(),
                              (CSCSwitchState::EState) bState);
        }
    }
    GetMainFrame()->EnableDebug(false);
    m_pCentral->setCalResRelays(bState, eIdF, eIdS);
    GetMainFrame()->EnableDebug(true);
}

//-----------------------------
void
CSCDpin96CntrResDoc::SetParallelRelayState(CSCParallelRelay * pParRelay,
                                           bool bState)
{
    GetMainFrame()->EnableDebug(false);
    m_pCentral->setPPmuBankRelay(bState,
                                 (CSCDpin96CntrRes::EPeGroup) (pParRelay->
                                                               CircuitId()));
    GetMainFrame()->EnableDebug(true);
    pParRelay->SetState((CSCSwitchState::EState) bState);
}


//------------------------------
void
CSCDpin96CntrResDoc::SetBPCalBusRelayState(CSCParallelRelay * pParRelay,
                                           bool bState)
{
    GetMainFrame()->EnableDebug(false);
    m_pCentral->setBPCalBusRelay(bState);
    GetMainFrame()->EnableDebug(true);
    pParRelay->SetState((CSCSwitchState::EState) bState);
}
//------------------------------

bool
CSCDpin96CntrResDoc::SetDacVal(CSCCentralDac * pDac, unsigned int uiVal)
{
    GetMainFrame()->EnableDebug(false);
    m_pCentral->setVRefVolt(uiVal);
    GetMainFrame()->EnableDebug(true);

    pDac->SetValue(uiVal, DataByRadixToStr(uiVal));
    return true;
}

double
CSCDpin96CntrResDoc::IntToFloat(unsigned int uiVal)
{
  
    return (uiVal * m_AdcResl - 2.5);
}

unsigned int
CSCDpin96CntrResDoc::FloatToInt(double dVal)
{

    return (unsigned int) ((dVal + 2.5) / m_AdcResl);

}

/*
wxString CSCDpin96CntrResDoc::GetDacVal()
{
   GetMainFrame()->EnableDebug(false);
   unsigned int data = m_pCentral->getVRefVolt();
   GetMainFrame()->EnableDebug(true);
   return CSCBuCommon::Uint2Str(data, GetMainFrame()->GetReadDataRadix());
}
*/
//------------------------------
bool
CSCDpin96CntrResDoc::SetAdcVal(CSCCentralADC * pADC)
{
    unsigned int uiVal = 0;

    GetMainFrame()->EnableDebug(false);
    m_pCentral->getADCMeasResult(uiVal);
    GetMainFrame()->EnableDebug(true);

    pADC->SetValue(uiVal, DataByRadixToStr(uiVal));

    return true;
}

void
CSCDpin96CntrResDoc::DataToHw()
{

    int iIC_PE_GRP_SEL = 0;
    int iANS_ADC_IN_RLY_CNTL = 0;
    int iANS_ADC_CAL_RLY_CNTL = 0;
    bool bBI_CAL_BUS_RLY = false;
    int iANS_DAC = 0;

    int i;

    for (i = 0; i < 4; i++)
        iIC_PE_GRP_SEL |=
            ((int) ((CSCParallelRelay *) m_parrBlock[i])->GetState()) << i;

    for (i = 0; i < 8; i++) {
        iANS_ADC_CAL_RLY_CNTL |=
            (((int) ((CSCGroupRelay *) m_parrBlock[ADC_CAL_SENSE_RELAY])->
              GetRelayState(i)) << (i << 1)) | (((int) ((CSCGroupRelay *)
                                                        m_parrBlock
                                                        [ADC_CAL_FORCE_RELAY])->
                                                 GetRelayState(i)) << ((i <<
                                                                        1) +
                                                                       1));

        iANS_ADC_IN_RLY_CNTL |=
            (((int) ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_0])->
              GetRelayState(i)) << i) | (((int) ((CSCGroupRelay *)
                                                 m_parrBlock
                                                 [ADC_IN_RELAY_1])->
                                          GetRelayState(i)) << (i +
                                                                8)) |
            (((int) ((CSCGroupRelay *) m_parrBlock[ADC_IN_RELAY_2])->
              GetRelayState(i)) << (i + 16));
    }

    iANS_DAC = ((CSCCentralDac *) m_parrBlock[CENTRAL_ADC])->GetValue();

    GetMainFrame()->EnableDebug(false);
    m_pCentral->ToHW(iIC_PE_GRP_SEL,
                     iANS_ADC_IN_RLY_CNTL,
                     iANS_ADC_CAL_RLY_CNTL, bBI_CAL_BUS_RLY, iANS_DAC);
    GetMainFrame()->EnableDebug(true);
}

void
CSCDpin96CntrResDoc::ShowDataByRadix()
{
    unsigned int uiData;

    uiData = ((CSCCentralDac *) m_parrBlock[CENTRAL_DAC])->GetValue();
    ((CSCCentralDac *) m_parrBlock[CENTRAL_DAC])->
        SetBlockDataStr(DataByRadixToStr(uiData));

    uiData = ((CSCCentralADC *) m_parrBlock[CENTRAL_ADC])->GetValue();
    ((CSCCentralADC *) m_parrBlock[CENTRAL_ADC])->
        SetBlockDataStr(DataByRadixToStr(uiData));
}

wxString
CSCDpin96CntrResDoc::DataByRadixToStr(unsigned int uiData)
{
    CSCBuCommon::EDataRadix radix = GetMainFrame()->GetReadDataRadix();
    if (radix == CSCBuCommon::DATA_FLOAT)
        return wxString::Format("%f", IntToFloat(uiData));
    else
        return CSCBuCommon::Uint2Str(uiData, radix);
}
