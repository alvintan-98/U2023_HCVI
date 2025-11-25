// PateDiagAndTestDoc.cpp: implementation of the CSCPateDiagAndTestDoc class.
//
//////////////////////////////////////////////////////////////////////

#ifdef BU_WXWIN_2_8
#include <wx/dcclient.h>
#endif

#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"
#include "PateDiagAndTestDoc.h"
#include "system/tools/bringup/Dpin96PateDiagAndTest.h"
#include "DiagramView.h"
#include "DcElement.h"
#include <wx/gdicmn.h>
#include "Block.h"
#include "wx/string.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

IMPLEMENT_DYNAMIC_CLASS(CSCPateDiagAndTestDoc, CSCPateDoc)

    CSCPateDiagAndTestDoc::CSCPateDiagAndTestDoc()
{
}

CSCPateDiagAndTestDoc::CSCPateDiagAndTestDoc(CSCInstDpin96 * pInstDpin96,
                                             int iPin):
CSCPateDoc(pInstDpin96, iPin)
{
    m_pPate = new CSCDpin96PateDiagAndTest(pInstDpin96, m_iPin, m_pPE, this);
}

CSCPateDiagAndTestDoc::~CSCPateDiagAndTestDoc()
{
    ClearDiagram();
}

#include <algorithm>
#include <functional>
using namespace std;


#if 1

void
CSCPateDiagAndTestDoc::Draw(wxDC * pDc)
{
#ifndef BLOCK_TEST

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
    for (i = INTERSECT_START + 1; i < BlockCount(); i++) {
        m_parrBlock[i]->Draw();
    }

    pDc->SetBrush(CurrBrush);

    pen.SetColour(wxColour(*wxBLACK));
    pDc->SetPen(pen);

    for (i = 0; i <= INTERSECT_START; i++) {
        m_parrBlock[i]->Draw();
    }

#endif
}

#else //if 1

void
CSCPateDiagAndTestDoc::Draw(wxDC * pDc)
{
#ifndef BLOCK_TEST

    assert(pDc);
    CSCDcElement::SetDC((CSCDC *) pDc);

    int i;

    for (i = 0; i < BlockCount(); i++) {
        m_parrBlock[i]->Draw();
    }

    wxPen pen = pDc->GetPen();

    pen.SetColour(wxColour(*wxRED));
    pDc->SetPen(pen);

    for (i = 0; i < WireCount(); i++)
        m_parrWire[i]->Draw();

#endif
}

#endif //if1

#ifndef BLOCK_TEST
void
CSCPateDiagAndTestDoc::CreateBlocks()
{
    CSCBlock::setBlockScale(2.0);

    wxCoord GRID_STEP = CSCBlock::Unit(CONNECTION_STEP);

    wxCoord FIRST_X_BLK = GRID_STEP * 2;
    wxCoord FIRST_Y_BLK = GRID_STEP * 10;
    wxCoord LAST_POINT_IN_VIEW_Y = GRID_STEP * 27;

    m_parrBlock = new CSCBlock *[BLOCKS];
    m_parrWire = new CSCWire *[WIRES];

    wxCoord xDiag = FIRST_X_BLK;
    wxCoord yDiag = FIRST_Y_BLK;

    wxPoint *pt;

    wxCoord x1, y1, x2, y2, x3, y3, x4, y4;

    ////////////////////////////////////////////////////////////

    xDiag = FIRST_X_BLK;
    yDiag = FIRST_Y_BLK;
    m_parrBlock[EXT_SIGNAL_PMU_CA] =
        new CSCExternalSignal(" PMU-CA", xDiag, yDiag, CSCBlock::CONNECT_0,
                              CSCBlock::ORIGIN);

    x1 = m_parrBlock[EXT_SIGNAL_PMU_CA]->ConnectX(0);
    y1 = FIRST_Y_BLK;
    x2 = x1 + GRID_STEP * 4;
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_EXT_SIGNAL_PMU_CA_TO_COMP_PMU_CA] =
        new CSCWire(2, pt);

    xDiag = x2;
    yDiag = FIRST_Y_BLK;
    m_parrBlock[COMP_PMU_CA] = new CSCComparator(xDiag, yDiag,
                                                 CSCBlock::CONNECT_2,
                                                 CSCBlock::ROTATE_180);

    xDiag = m_parrBlock[COMP_PMU_CA]->ConnectX(0);
    yDiag = m_parrBlock[COMP_PMU_CA]->ConnectY(0) + GRID_STEP * 6;
    m_parrBlock[COMP_PMU_CB] = new CSCComparator(xDiag, yDiag,
                                                 CSCBlock::CONNECT_0,
                                                 CSCBlock::FLIP_H);

    x1 = m_parrBlock[COMP_PMU_CA]->ConnectX(0);
    y1 = m_parrBlock[COMP_PMU_CA]->ConnectY(0);
    x2 = x1 + GRID_STEP;
    y2 = y1;
    x3 = x2;
    y3 = yDiag;
    x4 = xDiag;
    y4 = y3;
    pt = new wxPoint[4];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    pt[3] = wxPoint(x4, y4);
    m_parrWire[WIRE_FROM_COMP_PMU_CA_TO_COMP_PMU_CB] = new CSCWire(4, pt);

    xDiag = FIRST_X_BLK;
    yDiag = m_parrBlock[COMP_PMU_CB]->ConnectY(2);
    m_parrBlock[EXT_SIGNAL_PMU_CB] =
        new CSCExternalSignal(" PMU-CB", xDiag, yDiag, CSCBlock::CONNECT_0,
                              CSCBlock::ORIGIN);

    x1 = m_parrBlock[EXT_SIGNAL_PMU_CB]->ConnectX(0);
    y1 = m_parrBlock[COMP_PMU_CB]->ConnectY(2);
    x2 = m_parrBlock[COMP_PMU_CB]->ConnectX(2);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_COMP_PMU_CB_TO_EXT_SIGNAL_PMU_CB] =
        new CSCWire(2, pt);

    xDiag = m_parrBlock[COMP_PMU_CA]->ConnectX(1) + GRID_STEP * 2;
    yDiag = m_parrBlock[COMP_PMU_CA]->ConnectY(1);
    m_parrBlock[DAC_CVA_PPMU] =
        new CSCDacClr(CSCDpin96PinElectronics::DAC_CVA_PPMU, "CVA-PPMU", "0",
                      CSCBlkLabel::LBL_RIGHT_CENTER, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::FLIP_H);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[COMP_PMU_CA]->ConnectX(1);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_COMP_PMU_CA_TO_DAC_CVA_PPMU] = new CSCWire(2, pt);

    xDiag = m_parrBlock[COMP_PMU_CB]->ConnectX(1) + GRID_STEP * 2;
    yDiag = m_parrBlock[COMP_PMU_CB]->ConnectY(1);
    m_parrBlock[DAC_CVB_PPMU] =
        new CSCDacClr(CSCDpin96PinElectronics::DAC_CVB_PPMU, "CVB-PPMU", "0",
                      CSCBlkLabel::LBL_RIGHT_CENTER, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::FLIP_H);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[COMP_PMU_CB]->ConnectX(1);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_COMP_PMU_CB_TO_DAC_CVB_PPMU] = new CSCWire(2, pt);

    xDiag = m_parrBlock[COMP_PMU_CA]->ConnectX(0) + GRID_STEP * 16;
    yDiag = m_parrBlock[COMP_PMU_CA]->ConnectY(0) + GRID_STEP * 3;
    m_parrBlock[MUX_SEL_MU] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_2,
                   CSCBlock::REFLECTION);

    xDiag = m_parrBlock[COMP_PMU_CA]->ConnectX(0) + GRID_STEP;
    m_parrBlock[INTERSECT_V_MU] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_MU]->ConnectX(2);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_INTERSECT_V_MU_MUX_SEL_MU] = new CSCWire(2, pt);

    xDiag = xDiag + (m_parrBlock[MUX_SEL_MU]->ConnectX(2) - xDiag) / 2;
    m_parrBlock[TEXT_V_MU] =
        new CSCTextBlock("V-MU", xDiag, yDiag, CSCTextBlock::TXT_TOP_CENTER);

    xDiag = m_parrBlock[MUX_SEL_MU]->ConnectX(3);
    yDiag = m_parrBlock[MUX_SEL_MU]->ConnectY(3) - GRID_STEP;
    m_parrBlock[REG_SEL_MU] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_SEL_MU, "Sel-MU", FALSE,
                      CSCBlkLabel::LBL_TOP_CENTER, CSCBlock::BLK_CPU_REG_SEL,
                      xDiag, yDiag, CSCBlock::CONNECT_0,
                      CSCBlock::ROTATE_270);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[MUX_SEL_MU]->ConnectY(3);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_MU_TO_REG_SEL_MU] = new CSCWire(2, pt);

    x1 = m_parrBlock[MUX_SEL_MU]->ConnectX(1);
    y1 = m_parrBlock[MUX_SEL_MU]->ConnectY(1);
    x2 = x1 + GRID_STEP * 4;
    y2 = y1;
    x3 = x2;
    y3 = LAST_POINT_IN_VIEW_Y;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_MUX_SEL_MU_TO_END_BY_Y] = new CSCWire(3, pt);

    xDiag = m_parrBlock[MUX_SEL_MU]->ConnectX(0) + GRID_STEP * 4;
    yDiag = m_parrBlock[MUX_SEL_MU]->ConnectY(0);
    m_parrBlock[MUX_SEL_MU_DIAG] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_2,
                   CSCBlock::REFLECTION);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_MU]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_MU_TO_MUX_SEL_MU_DIAG] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_MU_DIAG]->ConnectX(3);
    yDiag = m_parrBlock[MUX_SEL_MU_DIAG]->ConnectY(3) - GRID_STEP * 2;
    m_parrBlock[REG_SEL_MU_DIAG] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_SEL_MU_DIAG, "Sel-MU-Diag", FALSE,
                      CSCBlkLabel::LBL_TOP_CENTER, CSCBlock::BLK_CPU_REG_SEL,
                      xDiag, yDiag, CSCBlock::CONNECT_0,
                      CSCBlock::ROTATE_270);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[MUX_SEL_MU_DIAG]->ConnectY(3);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_MU_DIAG_TO_REG_SEL_MU_DIAG] =
        new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_MU]->ConnectX(0) + GRID_STEP * 3;
    yDiag = m_parrBlock[MUX_SEL_MU]->ConnectY(0);
    m_parrBlock[INTERSECT_V_SENSE] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = LAST_POINT_IN_VIEW_Y;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_INTERSECT_V_SENSE_TO_END_BY_Y] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_MU_DIAG]->ConnectX(0) + GRID_STEP * 4;
    yDiag = m_parrBlock[MUX_SEL_MU_DIAG]->ConnectY(0) - GRID_STEP * 3;
    m_parrBlock[MUX_MI_MV] = new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag,
                                        CSCBlock::CONNECT_2,
                                        CSCBlock::ROTATE_180, FALSE);

    x1 = m_parrBlock[MUX_SEL_MU_DIAG]->ConnectX(0);
    y1 = m_parrBlock[MUX_SEL_MU_DIAG]->ConnectY(0);
    x2 = x1 + GRID_STEP * 2;
    y2 = y1;
    x3 = x2;
    y3 = yDiag;
    x4 = xDiag;
    y4 = y3;
    pt = new wxPoint[4];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    pt[3] = wxPoint(x4, y4);
    m_parrWire[WIRE_FROM_MUX_SEL_MU_DIAG_TO_MUX_MI_MV] = new CSCWire(4, pt);

    m_parrBlock[TEXT_M] =
        new CSCTextBlock(" M", x2, y2, CSCTextBlock::TXT_TOP_RIGHT);

    xDiag = m_parrBlock[MUX_MI_MV]->ConnectX(3);
    yDiag = m_parrBlock[MUX_MI_MV]->ConnectY(3) - GRID_STEP;
    m_parrBlock[REG_MI_MV] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_MI_MV, "MI / MV*", FALSE,
                      CSCBlkLabel::LBL_TOP_CENTER, CSCBlock::BLK_CPU_REG_SEL,
                      xDiag, yDiag, CSCBlock::CONNECT_0,
                      CSCBlock::ROTATE_270);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[MUX_MI_MV]->ConnectY(3);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_MI_MV_TO_REG_MI_MV] = new CSCWire(2, pt);

    ////
    x1 = m_parrBlock[MUX_MI_MV]->ConnectX(1);
    y1 = m_parrBlock[MUX_MI_MV]->ConnectY(1);
    x2 = x1 + GRID_STEP * 3;
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_MI_MV_TO_EXT_SIGNAL_MI] = new CSCWire(2, pt);

    m_parrBlock[EXT_SIGNAL_MI] =
        new CSCExternalSignal("MI ", x2, y2, CSCBlock::CONNECT_0,
                              CSCBlock::ROTATE_180);
    ////

    ////
    x1 = m_parrBlock[MUX_MI_MV]->ConnectX(0);
    y1 = m_parrBlock[MUX_MI_MV]->ConnectY(0);
    x2 = x1 + GRID_STEP * 3;
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_MI_MV_TO_EXT_SIGNAL_MV] = new CSCWire(2, pt);

    m_parrBlock[EXT_SIGNAL_MV] =
        new CSCExternalSignal("MV ", x2, y2, CSCBlock::CONNECT_0,
                              CSCBlock::ROTATE_180);
    ////

    xDiag = x2 + GRID_STEP;
    yDiag = m_parrBlock[MUX_SEL_MU_DIAG]->ConnectY(1);
	m_parrBlock[MUX15IN] = new CSCMultiMux(
		xDiag, yDiag, CSCBlock::CONNECT_16, 16, -1, CSCBlock::FLIP_H, true);


    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_MU_DIAG]->ConnectX(1);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_MU_DIAG_TO_MUX15IN] = new CSCWire(2, pt);

    xDiag =
        m_parrBlock[MUX_SEL_MU_DIAG]->ConnectX(1) + (xDiag -
                                                     m_parrBlock
                                                     [MUX_SEL_MU_DIAG]->
                                                     ConnectX(1)) / 2;
    yDiag = m_parrBlock[MUX_SEL_MU_DIAG]->ConnectY(1);
    m_parrBlock[TEXT_TEST_AND_CAL] =
        new CSCTextBlock("Test & Cal", xDiag, yDiag,
                         CSCTextBlock::TXT_TOP_CENTER);


    xDiag = m_parrBlock[MUX15IN]->ConnectX(17);
    yDiag = m_parrBlock[MUX15IN]->ConnectY(17);
    m_parrBlock[BUS_MU_DIAG] =
        new CSCCpuBusRed(CSCDpin96PinElectronics::CB_MU_DIAG, "MU-Diag<3:0>", "0",
                         CSCBlkLabel::LBL_TOP, xDiag, yDiag,
                         CSCBlock::CONNECT_0, CSCBlock::ROTATE_270);
/////////////

    static const char *chMux15InLabels[] = {
        "CVA      ",
        "CVB      ",
        "CVA-PPMU ",
        "CVB-PPMU ",
        "V-FV     ",
        "V-FI     ",
        "Va-Tj    ",
        "Vb-Tj    ",
        "V-Cl-Hi  ",
        "V-Cl-Lo  ",
        "Vref3    ",
        "Vres0    ",
        "VBias    ",
        "DUT_GND  ",
        "DAC-AP   ",
        "DAC-AN   "
    };

    xDiag = m_parrBlock[MUX15IN]->ConnectX(0) + GRID_STEP * 6;
    x1 = m_parrBlock[MUX15IN]->ConnectX(0);
    x2 = xDiag;

    for (int i = 0; i < 16; i++) {
        yDiag = m_parrBlock[MUX15IN]->ConnectY(i);
        m_parrBlock[((EPateDiagAndTestElements) (EXT_SIGNAL_CVA + i))] =
            new CSCExternalSignal(chMux15InLabels[i], xDiag, yDiag,
                                  CSCBlock::CONNECT_0, CSCBlock::ROTATE_180);

        y1 = yDiag;
        y2 = y1;
        pt = new wxPoint[2];
        pt[0] = wxPoint(x1, y1);
        pt[1] = wxPoint(x2, y2);
        m_parrWire[((EPateDiagAndTestElements)
                    (WIRE_FROM_MUX15IN_TO_EXT_SIGNAL_CVA + i))] =
            new CSCWire(2, pt);
    }
///////////////

    xDiag = m_parrBlock[MUX_SEL_MU]->ConnectX(2) - GRID_STEP * 3;
    yDiag = m_parrBlock[MUX15IN]->ConnectY(15) + GRID_STEP * 2;
    m_parrBlock[MUX_SEL_MON] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_0,
                   CSCBlock::REFLECTION);

    xDiag = m_parrBlock[MUX_SEL_MU_DIAG]->ConnectX(2) - GRID_STEP;
    yDiag = m_parrBlock[MUX_SEL_MON]->ConnectY(2);
    m_parrBlock[TEXT_V_SENSE] =
        new CSCTextBlock("V-Sense ", xDiag, yDiag,
                         CSCTextBlock::TXT_LEFT_CENTER);

    xDiag = m_parrBlock[MUX_SEL_MU]->ConnectX(2) - GRID_STEP * 2;
    yDiag = m_parrBlock[MUX_SEL_MU]->ConnectY(2);
    m_parrBlock[INTERSECT_MUX_SEL_MON] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = xDiag;
    y2 = m_parrBlock[MUX_SEL_MON]->ConnectY(0);
    x3 = m_parrBlock[MUX_SEL_MON]->ConnectX(0);
    y3 = y2;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_INTERSECT_MUX_SEL_MON_TO_MUX_SEL_MON] =
        new CSCWire(3, pt);

    x1 = m_parrBlock[MUX_SEL_MON]->ConnectX(1);
    y1 = m_parrBlock[MUX_SEL_MON]->ConnectY(1);
    x2 = xDiag;
    y2 = y1;
    x3 = x2;
    y3 = LAST_POINT_IN_VIEW_Y;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_MUX_SEL_MON_TO_END_BY_Y] = new CSCWire(3, pt);

    xDiag = m_parrBlock[MUX_SEL_MON]->ConnectX(3);
    yDiag = m_parrBlock[MUX_SEL_MON]->ConnectY(3) - GRID_STEP;
    m_parrBlock[REG_SEL_MON] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_SEL_MON, "Sel-Mon", FALSE,
                      CSCBlkLabel::LBL_TOP_CENTER, CSCBlock::BLK_CPU_REG_SEL,
                      xDiag, yDiag, CSCBlock::CONNECT_0,
                      CSCBlock::ROTATE_270);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[MUX_SEL_MON]->ConnectY(3);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_MON_TO_REG_SEL_MON] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_MON]->ConnectX(2) - GRID_STEP * 2;
    yDiag = m_parrBlock[MUX_SEL_MON]->ConnectY(2);
    m_parrBlock[AMPLIFIER] = new CSCAmplifier(xDiag, yDiag,
                                              CSCBlock::CONNECT_0,
                                              CSCBlock::ROTATE_180);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_MON]->ConnectX(2);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_MON_TO_AMPLIFIER] = new CSCWire(2, pt);

    xDiag = m_parrBlock[AMPLIFIER]->ConnectX(1) - GRID_STEP * 2;
    yDiag = m_parrBlock[AMPLIFIER]->ConnectY(1);
    m_parrBlock[SWITCH_MON_OE] =
        new CSCPpmuSwitch(CSCSwitchState::SWITCHED_OFF, xDiag, yDiag,
                          CSCBlock::CONNECT_1, CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[AMPLIFIER]->ConnectX(1);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_AMPLIFIER_TO_SWITCH_MON_OE] = new CSCWire(2, pt);

    xDiag = m_parrBlock[SWITCH_MON_OE]->ConnectX(2);
    yDiag = m_parrBlock[SWITCH_MON_OE]->ConnectY(2) - GRID_STEP;
    m_parrBlock[REG_MON_OE] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_MON_OE, "Mon-OE", FALSE,
                      CSCBlkLabel::LBL_TOP_CENTER, CSCBlock::BLK_CPU_REG_DATA,
                      xDiag, yDiag, CSCBlock::CONNECT_0,
                      CSCBlock::ROTATE_270);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[SWITCH_MON_OE]->ConnectY(2);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_SWITCH_MON_OE_TO_REG_MON_OE] = new CSCWire(2, pt);

    xDiag = m_parrBlock[SWITCH_MON_OE]->ConnectX(0) - GRID_STEP * 2;
    yDiag = m_parrBlock[SWITCH_MON_OE]->ConnectY(0);
    m_parrBlock[PORT_MONITOR] = new CSCPortClr("MONITOR",
                                               CSCBlkLabel::LBL_LEFT,
                                               xDiag, yDiag,
                                               CSCBlock::CONNECT_0,
                                               CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[SWITCH_MON_OE]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_SWITCH_MON_OE_TO_PORT_MONITOR] = new CSCWire(2, pt);


///////////////////////////////////////////////////////////
    DataFromHw();
}

#else

void
CSCPateDiagAndTestDoc::CreateBlocks()
{
}

#endif

void
CSCPateDiagAndTestDoc::SetCpuRegBlkState(CSCCpuReg * pCR, bool bState)
{
    pCR->SetState(bState);

    switch (pCR->CircuitId()) {
     case CSCDpin96PinElectronics::CR_MON_OE:
         {
             CSCPpmuSwitch *pChild =
                 (CSCPpmuSwitch *) GetArrayBlock(SWITCH_MON_OE);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }

     case CSCDpin96PinElectronics::CR_SEL_MON:
         {
             CSCMux *pChild = (CSCMux *) GetArrayBlock(MUX_SEL_MON);

             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_SEL_MU:
         {
             CSCMux *pChild = (CSCMux *) GetArrayBlock(MUX_SEL_MU);

             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_SEL_MU_DIAG:
         {
             CSCMux *pChild = (CSCMux *) GetArrayBlock(MUX_SEL_MU_DIAG);

             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_MI_MV:
         {
             CSCMux *pChild = (CSCMux *) GetArrayBlock(MUX_MI_MV);

             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     default:
         break;
    }
}

void
CSCPateDiagAndTestDoc::DataToHw()
{
    CSCBringupFrame *pMainFrame = GetMainFrame();
    int i;
    bool bCpuRegs[CSCDpin96PateDiagAndTest::DT_CPU_REGISTERS];
    unsigned int uiDacs[CSCDpin96PateDiagAndTest::DT_DACS];
    unsigned int uiMU_Diag = 0;

    for (i = DAC_CVA_PPMU; i <= DAC_CVB_PPMU; i++)
        uiDacs[i - DAC_CVA_PPMU] =
            ((CSCDac *) (m_parrBlock[i]))->GetIntValue();

    for (i = REG_MON_OE; i <= REG_MI_MV; i++) {
        bCpuRegs[i - REG_MON_OE] =
            ((bool) ((CSCCpuReg *) m_parrBlock[i])->GetState());
    }

    uiMU_Diag = ((CSCCpuBusBlue *) (m_parrBlock[BUS_MU_DIAG]))->GetIntValue();

    pMainFrame->EnableDebug(false);
    ((CSCDpin96PateDiagAndTest *) GetDpin96Pate())->ToHW(uiDacs, bCpuRegs,
                                                         uiMU_Diag);
    pMainFrame->EnableDebug(true);
}

void
CSCPateDiagAndTestDoc::DataFromHw()
{
    unsigned int uiDacDataArr[CSCDpin96PateDiagAndTest::DT_DACS];
    memset(uiDacDataArr, 0, sizeof(uiDacDataArr));

    unsigned int uiMU_Diag = 0;

    bool bCrData[CSCDpin96PateDiagAndTest::DT_CPU_REGISTERS];

    memset(bCrData, 0, sizeof(bCrData));
    int i;

    CSCBringupFrame *pMainFrame = GetMainFrame();
    CSCDiagramView *pPateDriverView = (CSCDiagramView *) GetFirstView();
    wxClientDC dc(pPateDriverView->Drawing());

    dc.SetFont(pPateDriverView->GetFont());

    pMainFrame->EnableDebug(false);
    ((CSCDpin96PateDiagAndTest *) GetDpin96Pate())->FromHW(uiDacDataArr,
                                                           bCrData, uiMU_Diag);
    pMainFrame->EnableDebug(true);


    for (i = DAC_CVA_PPMU; i <= DAC_CVB_PPMU; i++) {
        CSCDac *pDac = (CSCDac *) m_parrBlock[i];
        unsigned int uiVal = uiDacDataArr[i - DAC_CVA_PPMU];

        pDac->SetIntValue(uiVal,
                          m_pPE->DacValToStr((CSCDpin96PinElectronics::EDac) pDac->CircuitId(), uiVal, GetMainFrame()->GetReadDataRadix()), &dc);
    }

    for (i = REG_MON_OE; i <= REG_MI_MV; i++) {
        SetCpuRegBlkState(((CSCCpuReg *) m_parrBlock[i]),
                          bCrData[i - REG_MON_OE]);
    }
    CSCBuCommon::EDataRadix radix = pMainFrame->GetReadDataRadix();
    if (radix == CSCBuCommon::DATA_FLOAT)
        radix = CSCBuCommon::DATA_HEX;

    ((CSCCpuBusBlue *) m_parrBlock[BUS_MU_DIAG])->SetIntValue(uiMU_Diag,
                                                              CSCBuCommon::
                                                              Uint2Str
                                                              (uiMU_Diag,
                                                               radix), &dc);

    ((CSCMultiMux*)m_parrBlock[MUX15IN])->SetValue(uiMU_Diag);

    pPateDriverView->Drawing()->Refresh();
}
