// CSCPpmuDoc.cpp: implementation of the CSCPpmuDoc class.
//
//////////////////////////////////////////////////////////////////////

#ifdef BU_WXWIN_2_8
#include <wx/dcclient.h>
#endif

#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"
#include "PpmuDoc.h"
#include "PpmuView.h"
#include "DcElement.h"
#include <wx/gdicmn.h>
#include "Block.h"
#include "wx/string.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

//===============================================================================
//              CSCPpmuDoc 
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCPpmuDoc, CSCPateDoc)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
    CSCPpmuDoc::CSCPpmuDoc()
{


}

CSCPpmuDoc::CSCPpmuDoc(CSCInstDpin96 * pInstDpin96, int iPin):
CSCPateDoc(pInstDpin96, iPin)
{
    m_pPate = new CSCDpin96Ppmu(pInstDpin96, m_iPin, m_pPE, this);
}

CSCPpmuDoc::~CSCPpmuDoc()
{
    ClearDiagram();
}

#include <algorithm>
#include <functional>
using namespace std;

void
CSCPpmuDoc::Draw(wxDC * pDc)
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

#ifndef BLOCK_TEST
void
CSCPpmuDoc::CreateBlocks()
{
    CSCBlock::setBlockScale(1.0);

    wxCoord GRID_STEP = CSCBlock::Unit(CONNECTION_STEP);

    wxCoord FIRST_X_BLK = GRID_STEP * 10;
    wxCoord FIRST_Y_BLK = GRID_STEP * 4;

    wxCoord LAST_POINT_IN_VIEW_Y = GRID_STEP * 35;

    m_parrBlock = new CSCBlock *[BLOCKS];
    m_parrWire = new CSCWire *[WIRES];

    wxCoord xDiag;
    wxCoord yDiag;
    wxCoord x1, y1, x2, y2, x3, y3, x4, y4;
    wxPoint *pt;

    xDiag = FIRST_X_BLK;
    yDiag = FIRST_Y_BLK;
    m_parrBlock[DAC_V_FI] = new CSCDacClr(CSCDpin96PinElectronics::DAC_V_FI, "V-FI",
                                          "0",
                                          CSCBlkLabel::LBL_LEFT,
                                          xDiag,
                                          yDiag,
                                          CSCBlock::CONNECT_0,
                                          CSCBlock::ORIGIN);

    xDiag = m_parrBlock[DAC_V_FI]->ConnectX(0) + GRID_STEP * 2;
    yDiag = m_parrBlock[DAC_V_FI]->ConnectY(0);
    m_parrBlock[MUX_SEL_EXT_DAC_0] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_0,
                   CSCBlock::ORIGIN, false);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[DAC_V_FI]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_DAC_V_FI_TO_MUX_SEL_EXT_DAC_0] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_EXT_DAC_0]->ConnectX(3);
    yDiag = m_parrBlock[MUX_SEL_EXT_DAC_0]->ConnectY(3) + GRID_STEP * 2;
    m_parrBlock[MUX_SEL_EXT_DAC_1] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_3,
                   CSCBlock::FLIP_V, false);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[MUX_SEL_EXT_DAC_0]->ConnectY(3);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_EXT_DAC_0_TO_MUX_SEL_EXT_DAC_1] =
        new CSCWire(2, pt);

    xDiag = m_parrBlock[DAC_V_FI]->ConnectX(0);
    yDiag = m_parrBlock[MUX_SEL_EXT_DAC_1]->ConnectY(0);
    m_parrBlock[DAC_V_FV] = new CSCDacClr(CSCDpin96PinElectronics::DAC_V_FV, "V-FV",
                                          "0",
                                          CSCBlkLabel::LBL_LEFT,
                                          xDiag,
                                          yDiag,
                                          CSCBlock::CONNECT_0,
                                          CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_EXT_DAC_1]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_EXT_DAC_1_TO_DAC_V_FV] = new CSCWire(2, pt);


    xDiag = m_parrBlock[MUX_SEL_EXT_DAC_0]->ConnectX(3);
    yDiag = m_parrBlock[MUX_SEL_EXT_DAC_0]->ConnectY(3) + GRID_STEP;
    m_parrBlock[INTERSECT_SEL_EXT_DAC] = new CSCIntersection(xDiag, yDiag);

    xDiag = m_parrBlock[DAC_V_FI]->ConnectX(0);
    yDiag = m_parrBlock[MUX_SEL_EXT_DAC_0]->ConnectY(3) + GRID_STEP;
    m_parrBlock[REG_SEL_EXT_DAC] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_SEL_EXT_DAC, "Sel-Ext-DAC", FALSE,
                      CSCBlkLabel::LBL_LEFT_CENTER, CSCBlock::BLK_CPU_REG_SEL,
                      xDiag, yDiag, CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_EXT_DAC_0]->ConnectX(3);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_INTERSECT_SEL_EXT_DAC_TO_REG_SEL_EXT_DAC] =
        new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_EXT_DAC_1]->ConnectX(1) - GRID_STEP;
    yDiag = m_parrBlock[MUX_SEL_EXT_DAC_1]->ConnectY(1);
    m_parrBlock[INTERSECT_MUX_SEL_EXT_DAC_1] =
        new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_EXT_DAC_1]->ConnectX(1);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_EXT_DAC_1_TO_INTERSECT_MUX_SEL_EXT_DAC_1] =
        new CSCWire(2, pt);

    x1 = m_parrBlock[MUX_SEL_EXT_DAC_0]->ConnectX(1);
    y1 = m_parrBlock[MUX_SEL_EXT_DAC_0]->ConnectY(1);
    x2 = x1 - GRID_STEP;
    y2 = y1;
    x3 = x2;
    y3 = LAST_POINT_IN_VIEW_Y;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_MUX_SEL_EXT_DAC_1_TO_END_BY_Y] = new CSCWire(3, pt);

    xDiag =
        m_parrBlock[MUX_SEL_EXT_DAC_0]->ConnectX(2) + GRID_STEP * 2 +
        m_parrBlock[MUX_SEL_EXT_DAC_0]->Width();
    yDiag = m_parrBlock[REG_SEL_EXT_DAC]->ConnectY(0);
    m_parrBlock[MUX_FI_FV_0] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_2,
                   CSCBlock::FLIP_V);

    x1 = m_parrBlock[MUX_SEL_EXT_DAC_0]->ConnectX(2);
    y1 = m_parrBlock[MUX_SEL_EXT_DAC_0]->ConnectY(2);
    x2 = x1 + GRID_STEP;
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[MUX_FI_FV_0]->ConnectY(1);
    x4 = m_parrBlock[MUX_FI_FV_0]->ConnectX(1);
    y4 = y3;
    pt = new wxPoint[4];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    pt[3] = wxPoint(x4, y4);
    m_parrWire[WIRE_FROM_MUX_SEL_EXT_DAC_0_TO_MUX_FI_FV_0] =
        new CSCWire(4, pt);

    x1 = m_parrBlock[MUX_SEL_EXT_DAC_1]->ConnectX(2);
    y1 = m_parrBlock[MUX_SEL_EXT_DAC_1]->ConnectY(2);
    x2 = x1 + GRID_STEP;
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[MUX_FI_FV_0]->ConnectY(0);
    x4 = m_parrBlock[MUX_FI_FV_0]->ConnectX(0);
    y4 = y3;
    pt = new wxPoint[4];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    pt[3] = wxPoint(x4, y4);
    m_parrWire[WIRE_FROM_MUX_SEL_EXT_DAC_1_TO_MUX_FI_FV_0] =
        new CSCWire(4, pt);

    xDiag = m_parrBlock[MUX_FI_FV_0]->ConnectX(2) + GRID_STEP * 6;
    yDiag = m_parrBlock[MUX_FI_FV_0]->ConnectY(2);
    m_parrBlock[COMP_PPMU_EN] = new CSCPpmuComp(xDiag, yDiag,
                                                CSCBlock::CONNECT_0,
                                                CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_FI_FV_0]->ConnectX(2);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_FI_FV_0_TO_COMP_PPMU_EN] = new CSCWire(2, pt);

    xDiag =
        m_parrBlock[MUX_FI_FV_0]->ConnectX(2) +
        (m_parrBlock[COMP_PPMU_EN]->ConnectX(0) -
         m_parrBlock[MUX_FI_FV_0]->ConnectX(2)) / 2;
    yDiag = m_parrBlock[MUX_FI_FV_0]->ConnectY(2);
    m_parrBlock[TEXT_VF] =
        new CSCTextBlock("VF", xDiag, yDiag, CSCTextBlock::TXT_TOP_CENTER);

    xDiag = m_parrBlock[COMP_PPMU_EN]->ConnectX(1);
    yDiag = m_parrBlock[COMP_PPMU_EN]->ConnectY(1) + GRID_STEP * 3;
    m_parrBlock[MUX_LOOP] = new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag,
                                       CSCBlock::CONNECT_2,
                                       CSCBlock::FLIP_H, FALSE);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1 - GRID_STEP;
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[COMP_PPMU_EN]->ConnectY(1);
    x4 = x1;
    y4 = y3;
    pt = new wxPoint[4];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    pt[3] = wxPoint(x4, y4);
    m_parrWire[WIRE_FROM_COMP_PPMU_EN_TO_MUX_LOOP] = new CSCWire(4, pt);

    xDiag = m_parrBlock[MUX_LOOP]->ConnectX(2) - GRID_STEP / 2;
    yDiag = m_parrBlock[MUX_LOOP]->ConnectY(2);
    m_parrBlock[TEXT_FEEDBACK] =
        new CSCTextBlock("Feedback", xDiag, yDiag,
                         CSCTextBlock::TXT_BOTTOM_LEFT);

    xDiag = m_parrBlock[COMP_PPMU_EN]->ConnectX(3);
    yDiag = m_parrBlock[COMP_PPMU_EN]->ConnectY(3) - GRID_STEP;
    m_parrBlock[REG_PPMU_EN] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_PPMU_EN, "PPMU-En", FALSE,
                      CSCBlkLabel::LBL_TOP_CENTER, CSCBlock::BLK_CPU_REG_EN,
                      xDiag, yDiag, CSCBlock::CONNECT_0,
                      CSCBlock::ROTATE_270);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[COMP_PPMU_EN]->ConnectY(3);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_COMP_PPMU_EN_TO_REG_PPMU_EN] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_LOOP]->ConnectX(3);
    yDiag = m_parrBlock[MUX_LOOP]->ConnectY(3) + GRID_STEP;
    m_parrBlock[REG_LOOP] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_LOOP, "Loop", FALSE,
                      CSCBlkLabel::LBL_BOTTOM_CENTER,
                      CSCBlock::BLK_CPU_REG_SEL, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::ROTATE_90);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[MUX_LOOP]->ConnectY(3);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_LOOP_TO_REG_LOOP] = new CSCWire(2, pt);

    xDiag = m_parrBlock[COMP_PPMU_EN]->ConnectX(2) + GRID_STEP;
    yDiag = m_parrBlock[COMP_PPMU_EN]->ConnectY(2);
    m_parrBlock[INTERSECT_MUX_LOOP] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[MUX_LOOP]->ConnectY(0);
    x3 = m_parrBlock[MUX_LOOP]->ConnectX(0);
    y3 = y2;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_MUX_LOOP_TO_INTERSECT_MUX_LOOP] = new CSCWire(3, pt);

    xDiag = m_parrBlock[COMP_PPMU_EN]->ConnectX(2) + GRID_STEP * 8;
    yDiag = m_parrBlock[COMP_PPMU_EN]->ConnectY(2);
    m_parrBlock[ISENSE] = new CSCISense(xDiag, yDiag, CSCBlock::CONNECT_0);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[COMP_PPMU_EN]->ConnectX(2);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_COMP_PPMU_EN_TO_ISENSE] = new CSCWire(2, pt);

    xDiag =
        m_parrBlock[COMP_PPMU_EN]->ConnectX(2) + GRID_STEP +
        (m_parrBlock[ISENSE]->ConnectX(0) -
         (m_parrBlock[COMP_PPMU_EN]->ConnectX(2) + GRID_STEP)) / 2;
    yDiag = m_parrBlock[ISENSE]->ConnectY(0);
    m_parrBlock[TETX_VOP_AMP] =
        new CSCTextBlock("V Op Amp", xDiag, yDiag,
                         CSCTextBlock::TXT_TOP_CENTER);

    xDiag = m_parrBlock[ISENSE]->ConnectX(3);
    yDiag = m_parrBlock[ISENSE]->ConnectY(3);
    m_parrBlock[BUS_IR] = new CSCCpuBusRed(CSCDpin96PinElectronics::CB_IR, "IR<7:0>",
                                           "0",
                                           CSCBlkLabel::LBL_TOP,
                                           xDiag,
                                           yDiag,
                                           CSCBlock::CONNECT_0,
                                           CSCBlock::ROTATE_270);

    xDiag =
        m_parrBlock[ISENSE]->ConnectX(2) - GRID_STEP -
        m_parrBlock[MUX_LOOP]->Width();
    yDiag = m_parrBlock[MUX_LOOP]->ConnectY(1);
    m_parrBlock[MUX_FI_FV_1] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_2,
                   CSCBlock::ROTATE_180);

    x1 = m_parrBlock[MUX_FI_FV_1]->ConnectX(1);
    y1 = m_parrBlock[MUX_FI_FV_1]->ConnectY(1);
    x2 = m_parrBlock[ISENSE]->ConnectX(2);
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[ISENSE]->ConnectY(2);
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_ISENSE_TO_MUX_FI_FV_1] = new CSCWire(3, pt);

    x1 = m_parrBlock[MUX_FI_FV_1]->ConnectX(2);
    y1 = m_parrBlock[MUX_FI_FV_1]->ConnectY(2);
    x2 = m_parrBlock[MUX_LOOP]->ConnectX(1);
    y2 = m_parrBlock[MUX_LOOP]->ConnectY(1);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_FI_FV_1_TO_MUX_LOOP] = new CSCWire(2, pt);

    xDiag =
        m_parrBlock[MUX_LOOP]->ConnectX(1) +
        (m_parrBlock[MUX_FI_FV_1]->ConnectX(2) -
         m_parrBlock[MUX_LOOP]->ConnectX(1)) / 2;
    yDiag = m_parrBlock[MUX_LOOP]->ConnectY(1);
    m_parrBlock[TEXT_V_FB] =
        new CSCTextBlock("V-FB", xDiag, yDiag, CSCTextBlock::TXT_TOP_CENTER);

    xDiag = m_parrBlock[MUX_FI_FV_1]->ConnectX(1) + GRID_STEP;
    yDiag = m_parrBlock[MUX_FI_FV_1]->ConnectY(1);
    m_parrBlock[TEXT_MI] =
        new CSCTextBlock(" MI", xDiag, yDiag, CSCTextBlock::TXT_TOP_RIGHT);

    xDiag = m_parrBlock[MUX_FI_FV_1]->ConnectX(0) + GRID_STEP;
    yDiag = m_parrBlock[MUX_FI_FV_1]->ConnectY(0);
    m_parrBlock[TEXT_MV] =
        new CSCTextBlock(" MV", xDiag, yDiag, CSCTextBlock::TXT_BOTTOM_RIGHT);

    xDiag = m_parrBlock[ISENSE]->ConnectX(1) + GRID_STEP * 23;
    yDiag = m_parrBlock[ISENSE]->ConnectY(1);
    m_parrBlock[SWITCH_SV] =
        new CSCPpmuSwitch(CSCSwitchState::SWITCHED_UNKNOWN, xDiag, yDiag,
                          CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[ISENSE]->ConnectX(1);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_ISENSE_TO_SWITCH_SV] = new CSCWire(2, pt);

    xDiag =
        m_parrBlock[ISENSE]->ConnectX(1) +
        (m_parrBlock[SWITCH_SV]->ConnectX(0) -
         m_parrBlock[ISENSE]->ConnectX(1)) / 2;
    yDiag = m_parrBlock[ISENSE]->ConnectY(1);
    m_parrBlock[TEXT_PPMU_F] =
        new CSCTextBlock("PPMU-F", xDiag, yDiag,
                         CSCTextBlock::TXT_TOP_CENTER);

    xDiag = m_parrBlock[SWITCH_SV]->ConnectX(1) + GRID_STEP * 3;
    yDiag = m_parrBlock[SWITCH_SV]->ConnectY(0);
    m_parrBlock[PORT_DOUT] = new CSCPortClr("DOUT",
                                            CSCBlkLabel::LBL_RIGHT_CENTER,
                                            xDiag, yDiag,
                                            CSCBlock::CONNECT_0,
                                            CSCBlock::ROTATE_180);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[SWITCH_SV]->ConnectX(1);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_SWITCH_SV_TO_PORT_DOUT] = new CSCWire(2, pt);

    xDiag = m_parrBlock[SWITCH_SV]->ConnectX(2);
    yDiag =
        m_parrBlock[SWITCH_SV]->ConnectY(1) + GRID_STEP * 2 +
        m_parrBlock[MUX_FI_FV_0]->Width();
    m_parrBlock[MUX_SV] =
        new CSCMuxClr(CSCSwitchState::SWITCHED_UNKNOWN, xDiag, yDiag,
                      CSCBlock::CONNECT_2, CSCBlock::RFLCT_R90);

    xDiag = m_parrBlock[SWITCH_SV]->ConnectX(1) + GRID_STEP;
    yDiag = m_parrBlock[SWITCH_SV]->ConnectY(1);
    m_parrBlock[INTERSECT_PORT_DOUT] = new CSCIntersection(xDiag, yDiag);

    xDiag = m_parrBlock[SWITCH_SV]->ConnectX(0) - GRID_STEP;
    yDiag = m_parrBlock[SWITCH_SV]->ConnectY(0);
    m_parrBlock[INTERSECT_MUX_SV_0] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[MUX_SV]->ConnectY(0) - GRID_STEP;
    x3 = m_parrBlock[MUX_SV]->ConnectX(0);
    y3 = y2;
    x4 = x3;
    y4 = m_parrBlock[MUX_SV]->ConnectY(0);
    pt = new wxPoint[4];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    pt[3] = wxPoint(x4, y4);
    m_parrWire[WIRE_FROM_INTERSECT_MUX_SV_0_TO_MUX_SV] = new CSCWire(4, pt);

    xDiag = m_parrBlock[SWITCH_SV]->ConnectX(1) + GRID_STEP;
    yDiag = m_parrBlock[MUX_SV]->ConnectY(1) - GRID_STEP;
    m_parrBlock[INTERSECT_MUX_SV_1] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SV]->ConnectX(1);
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[MUX_SV]->ConnectY(1);
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_INTERSECT_MUX_SV_1_TO_MUX_SV] = new CSCWire(3, pt);

    xDiag = m_parrBlock[SWITCH_SV]->ConnectX(0) - GRID_STEP * 5;
    yDiag = m_parrBlock[SWITCH_SV]->ConnectY(2) - GRID_STEP;

#ifdef INTERACTIVE_SV_SWITCH
    m_parrBlock[EXT_SIGNAL_SV] =
        new CSCExternalSvSignal(CSCDpin96PinElectronics::CR_CPU_SV, "SV",
                                CSCBlkLabel::LBL_TOP_LEFT, xDiag, yDiag,
                                CSCBlock::CONNECT_0, CSCBlock::ORIGIN);
#else
    m_parrBlock[EXT_SIGNAL_SV] =
        new CSCExternalSignal("SV", xDiag, yDiag, CSCBlock::CONNECT_0,
                              CSCBlock::ORIGIN);
#endif

    m_parrBlock[INTERSECT_EXT_SIGNAL_SV] =
        new CSCIntersection(xDiag + GRID_STEP, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[SWITCH_SV]->ConnectX(2);
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[SWITCH_SV]->ConnectY(2);
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_EXT_SIGNAL_SV_TO_SWITCH_SV] = new CSCWire(3, pt);

    x1 = xDiag + GRID_STEP;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[MUX_SV]->ConnectY(3);
    x3 = m_parrBlock[MUX_SV]->ConnectX(3);
    y3 = y2;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_INTERSECT_EXT_SIGNAL_SV_TO_MUX_SV] =
        new CSCWire(3, pt);

    xDiag = m_parrBlock[MUX_SV]->ConnectX(2) - GRID_STEP * 3;
    yDiag = m_parrBlock[MUX_SV]->ConnectY(2) + GRID_STEP * 5;
    m_parrBlock[CLAMPS_MODULE] =
        new CSCClampsModule("FI V-Clamps", CSCBlkLabel::LBL_TOP, xDiag, yDiag,
                            CSCBlock::CONNECT_3, CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SV]->ConnectX(2);
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[MUX_SV]->ConnectY(2);
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_MUX_SV_TO_CLAMPS_MODULE] = new CSCWire(3, pt);

    xDiag = m_parrBlock[CLAMPS_MODULE]->ConnectX(0) - GRID_STEP * 2;
    yDiag = m_parrBlock[CLAMPS_MODULE]->ConnectY(0);
    m_parrBlock[DAC_V_CL_LO] =
        new CSCDacClr(CSCDpin96PinElectronics::DAC_V_CL_LO, "V-Cl-Lo", "0",
                      CSCBlkLabel::LBL_LEFT_CENTER, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[CLAMPS_MODULE]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_CLAMPS_MODULE_TO_DAC_V_CL_LO] = new CSCWire(2, pt);

    xDiag = m_parrBlock[DAC_V_CL_LO]->ConnectX(0);
    yDiag = m_parrBlock[CLAMPS_MODULE]->ConnectY(2);
    m_parrBlock[DAC_V_CL_HI] =
        new CSCDacClr(CSCDpin96PinElectronics::DAC_V_CL_HI, "V-Cl-Hi", "0",
                      CSCBlkLabel::LBL_LEFT_CENTER, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[CLAMPS_MODULE]->ConnectX(2);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_CLAMPS_MODULE_TO_DAC_V_CL_HI] = new CSCWire(2, pt);

    xDiag = m_parrBlock[CLAMPS_MODULE]->ConnectX(1) - GRID_STEP * 10;
    yDiag = m_parrBlock[CLAMPS_MODULE]->ConnectY(1);
    m_parrBlock[AND_V_CL_EN] = new CSCAnd(xDiag, yDiag,
                                          CSCBlock::CONNECT_2,
                                          CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[CLAMPS_MODULE]->ConnectX(1);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_CLAMPS_MODULE_TO_AND_V_CL_EN] = new CSCWire(2, pt);

    xDiag = m_parrBlock[AND_V_CL_EN]->ConnectX(0) - GRID_STEP;
    yDiag = m_parrBlock[AND_V_CL_EN]->ConnectY(0) - GRID_STEP;
    m_parrBlock[REG_V_CL_EN] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_CL_EN, "V-Cl-En", FALSE,
                      CSCBlkLabel::LBL_TOP, CSCBlock::BLK_CPU_REG_EN, xDiag,
                      yDiag, CSCBlock::CONNECT_0, CSCBlock::ROTATE_270);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[AND_V_CL_EN]->ConnectY(0);
    x3 = m_parrBlock[AND_V_CL_EN]->ConnectX(0);
    y3 = y2;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_AND_V_CL_EN_TO_REG_V_CL_EN] = new CSCWire(3, pt);

    xDiag = m_parrBlock[DAC_V_FI]->ConnectX(0);
    yDiag = m_parrBlock[AND_V_CL_EN]->ConnectY(1);
    m_parrBlock[REG_FI_FV] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_FI_FV, "FI/FV*", FALSE,
                      CSCBlkLabel::LBL_LEFT_CENTER, CSCBlock::BLK_CPU_REG_SEL,
                      xDiag, yDiag, CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[AND_V_CL_EN]->ConnectX(1);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_AND_V_CL_EN_TO_REG_FI_FV] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_FI_FV_0]->ConnectX(3);
    yDiag = m_parrBlock[AND_V_CL_EN]->ConnectY(1);
    m_parrBlock[INTERSECT_MUX_FI_FV_0] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[MUX_FI_FV_0]->ConnectY(3);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_FI_FV_0_TO_INTERSECT_MUX_FI_FV_0] =
        new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_FI_FV_1]->ConnectX(3);
    yDiag = m_parrBlock[AND_V_CL_EN]->ConnectY(1);
    m_parrBlock[INTERSECT_MUX_FI_FV_1] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[MUX_FI_FV_1]->ConnectY(3);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_FI_FV_1_TO_INTERSECT_MUX_FI_FV_1] =
        new CSCWire(2, pt);

    xDiag = m_parrBlock[COMP_PPMU_EN]->ConnectX(2);
    yDiag = m_parrBlock[AND_V_CL_EN]->ConnectY(1) + GRID_STEP * 4;
    m_parrBlock[SWITCH_EN_EXT_FORCE] =
        new CSCPpmuSwitch(CSCSwitch::SWITCHED_OFF, xDiag, yDiag,
                          CSCBlock::CONNECT_2, CSCBlock::ROTATE_180);

    xDiag = m_parrBlock[ISENSE]->ConnectX(1) + GRID_STEP;
    yDiag = m_parrBlock[ISENSE]->ConnectY(1);
    m_parrBlock[INTERSECT_ISENSE] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[SWITCH_EN_EXT_FORCE]->ConnectY(0);
    x3 = m_parrBlock[SWITCH_EN_EXT_FORCE]->ConnectX(0);
    y3 = y2;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_SWITCH_EN_EXT_FORCE_TO_INTERSECT_ISENSE] =
        new CSCWire(3, pt);

    xDiag = m_parrBlock[DAC_V_FI]->ConnectX(0) + GRID_STEP;
    yDiag = m_parrBlock[SWITCH_EN_EXT_FORCE]->ConnectY(1);
    m_parrBlock[INTERSECT_SWITCH_EN_EXT_FORCE] =
        new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[SWITCH_EN_EXT_FORCE]->ConnectX(1);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_SWITCH_EN_EXT_FORCE_TO_INTERSECT_SWITCH_EN_EXT_FORCE]
        = new CSCWire(2, pt);

    xDiag = m_parrBlock[SWITCH_EN_EXT_FORCE]->ConnectX(2);
    yDiag = m_parrBlock[SWITCH_EN_EXT_FORCE]->ConnectY(2) + GRID_STEP;
    m_parrBlock[REG_EN_EXT_FORCE] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_EN_EXT_FORCE, "En-Ext-Force", FALSE,
                      CSCBlkLabel::LBL_BOTTOM_CENTER,
                      CSCBlock::BLK_CPU_REG_EN, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::ROTATE_90);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[SWITCH_EN_EXT_FORCE]->ConnectY(2);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_SWITCH_EN_EXT_FORCE_TO_REG_EN_EXT_FORCE] =
        new CSCWire(2, pt);

    xDiag = m_parrBlock[SWITCH_SV]->ConnectX(1);
    yDiag = m_parrBlock[REG_EN_EXT_FORCE]->ConnectY(0);
    m_parrBlock[AMPLIFIER_MVF] = new CSCAmplifier(xDiag, yDiag,
                                                  CSCBlock::CONNECT_0,
                                                  CSCBlock::ROTATE_180);

    m_parrBlock[INTERSECT_AMPLIFIER_MVF] =
        new CSCIntersection(xDiag + GRID_STEP, yDiag);

    x1 = xDiag + GRID_STEP;
    y1 = yDiag;
    x2 = m_parrBlock[AMPLIFIER_MVF]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_INTERSECT_AMPLIFIER_MVF_TO_AMPLIFIER_MVF] =
        new CSCWire(2, pt);

    xDiag = m_parrBlock[AMPLIFIER_MVF]->ConnectX(0) + GRID_STEP;
    yDiag = m_parrBlock[AMPLIFIER_MVF]->ConnectY(0) + GRID_STEP * 3;
    m_parrBlock[SWITCH_EN_EXT_SENSE] =
        new CSCPpmuSwitch(CSCSwitch::SWITCHED_OFF, xDiag, yDiag,
                          CSCBlock::CONNECT_0, CSCBlock::ROTATE_270);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[PORT_DOUT]->ConnectY(0);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_INTERSECT_PORT_DOUT_TO_SWITCH_EN_EXT_SENSE] =
        new CSCWire(2, pt);

    xDiag = m_parrBlock[SWITCH_EN_EXT_SENSE]->ConnectX(2) + GRID_STEP;
    yDiag = m_parrBlock[SWITCH_EN_EXT_SENSE]->ConnectY(2);
    m_parrBlock[REG_EN_EXT_SENSE] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_EN_EXT_SENSE, "En-Ext-Sense", FALSE,
                      CSCBlkLabel::LBL_RIGHT_CENTER, CSCBlock::BLK_CPU_REG_EN,
                      xDiag, yDiag, CSCBlock::CONNECT_0,
                      CSCBlock::ROTATE_180);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[SWITCH_EN_EXT_SENSE]->ConnectX(2);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_SWITCH_EN_EXT_SENSE_TO_REG_EN_EXT_SENSE] =
        new CSCWire(2, pt);

    xDiag = m_parrBlock[PORT_DOUT]->ConnectX(0);
    yDiag = m_parrBlock[SWITCH_EN_EXT_SENSE]->ConnectY(1) + GRID_STEP * 3;
    m_parrBlock[PORT_EXT_SENSE] = new CSCPortClr("EXT SENSE",
                                                 CSCBlkLabel::LBL_RIGHT,
                                                 xDiag, yDiag,
                                                 CSCBlock::CONNECT_0,
                                                 CSCBlock::ROTATE_180);

    xDiag = m_parrBlock[SWITCH_EN_EXT_SENSE]->ConnectX(0);
    m_parrBlock[INTERSECT_PORT_EXT_SENSE] = new CSCIntersection(xDiag, yDiag);

    xDiag = m_parrBlock[DAC_V_FV]->ConnectX(0);
    yDiag = m_parrBlock[PORT_EXT_SENSE]->ConnectY(0);
    m_parrBlock[PORT_EXT_FORCE] = new CSCPortClr("EXT_FORCE",
                                                 CSCBlkLabel::LBL_LEFT,
                                                 xDiag, yDiag,
                                                 CSCBlock::CONNECT_0,
                                                 CSCBlock::ORIGIN);

    m_parrBlock[INTERSECT_PORT_EXT_FORCE] =
        new CSCIntersection(xDiag + GRID_STEP, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1 + GRID_STEP;
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_INTERSECT_PORT_EXT_FORCE_TO_PORT_EXT_FORCE] =
        new CSCWire(2, pt);

    x1 = m_parrBlock[SWITCH_EN_EXT_SENSE]->ConnectX(1);
    y1 = m_parrBlock[SWITCH_EN_EXT_SENSE]->ConnectY(1);
    x2 = x1;
    y2 = LAST_POINT_IN_VIEW_Y;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_SWITCH_EN_EXT_SENSE_TO_END_BY_Y] =
        new CSCWire(2, pt);

    xDiag = m_parrBlock[ISENSE]->ConnectX(1) + GRID_STEP;
    yDiag = m_parrBlock[AMPLIFIER_MVF]->ConnectY(0);
    m_parrBlock[MUX_SEL_MV] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_0,
                   CSCBlock::REFLECTION, FALSE);

    x1 = m_parrBlock[MUX_FI_FV_1]->ConnectX(0);
    y1 = m_parrBlock[MUX_FI_FV_1]->ConnectY(0);
    x2 = x1 + GRID_STEP;
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[MUX_SEL_MV]->ConnectY(2);
    x4 = m_parrBlock[MUX_SEL_MV]->ConnectX(2);
    y4 = y3;
    pt = new wxPoint[4];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    pt[3] = wxPoint(x4, y4);
    m_parrWire[WIRE_FROM_MUX_FI_FV_1_TO_MUX_SEL_MV] = new CSCWire(4, pt);

    xDiag = m_parrBlock[MUX_SEL_MV]->ConnectX(3);
    yDiag = m_parrBlock[MUX_SEL_MV]->ConnectY(3) + GRID_STEP;
    m_parrBlock[REG_SEL_MV] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_SEL_MV, "Sel-MV", FALSE,
                      CSCBlkLabel::LBL_LEFT_CENTER, CSCBlock::BLK_CPU_REG_SEL,
                      xDiag, yDiag, CSCBlock::CONNECT_0, CSCBlock::ROTATE_90);

    x1 = m_parrBlock[MUX_SEL_MV]->ConnectX(0);
    y1 = m_parrBlock[MUX_SEL_MV]->ConnectY(0);
    x2 = m_parrBlock[AMPLIFIER_MVF]->ConnectX(1);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_MV_TO_AMPLIFIER_MVF] = new CSCWire(2, pt);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[MUX_SEL_MV]->ConnectY(3);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_MV_TO_REG_SEL_MV] = new CSCWire(2, pt);

    xDiag = m_parrBlock[EXT_SIGNAL_SV]->ConnectX(0) + GRID_STEP * 2;
    yDiag = m_parrBlock[AMPLIFIER_MVF]->ConnectY(1);
    m_parrBlock[INTERSECT_TEXT_MVF] = new CSCIntersection(xDiag, yDiag);

    m_parrBlock[TEXT_MVF] =
        new CSCTextBlock("MVF",
                         xDiag + (m_parrBlock[AMPLIFIER_MVF]->ConnectX(1) -
                                  xDiag) / 2, yDiag,
                         CSCTextBlock::TXT_TOP_CENTER);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = LAST_POINT_IN_VIEW_Y;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_INTERSECT_TEXT_MVF_TO_END_BY_Y] = new CSCWire(2, pt);

    xDiag = m_parrBlock[AND_V_CL_EN]->ConnectX(2) + GRID_STEP;
    yDiag = m_parrBlock[PORT_EXT_SENSE]->ConnectY(0) - GRID_STEP;
    m_parrBlock[MUX_SEL_EXT_SENSE] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_1,
                   CSCBlock::FLIP_H);

    xDiag = m_parrBlock[MUX_SEL_EXT_SENSE]->ConnectX(3);
    yDiag = m_parrBlock[MUX_SEL_EXT_SENSE]->ConnectY(3) - GRID_STEP;
    m_parrBlock[REG_SEL_EXT_SENSE] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_SEL_EXT_SENSE, "Sel-Ext-Sense", FALSE,
                      CSCBlkLabel::LBL_TOP_LEFT, CSCBlock::BLK_CPU_REG_SEL,
                      xDiag, yDiag, CSCBlock::CONNECT_0,
                      CSCBlock::ROTATE_270);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[MUX_SEL_EXT_SENSE]->ConnectY(3);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_EXT_SENSE_TO_REG_SEL_EXT_SENSE] =
        new CSCWire(2, pt);

    x1 = m_parrBlock[MUX_SEL_EXT_SENSE]->ConnectX(2);
    y1 = m_parrBlock[MUX_SEL_EXT_SENSE]->ConnectY(2);
    x2 = x1 - GRID_STEP;
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[MUX_SEL_MV]->ConnectY(1);
    x4 = m_parrBlock[MUX_SEL_MV]->ConnectX(1);
    y4 = y3;
    pt = new wxPoint[4];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    pt[3] = wxPoint(x4, y4);
    m_parrWire[WIRE_FROM_MUX_SEL_MV_TO_MUX_SEL_EXT_SENSE] =
        new CSCWire(4, pt);

    m_parrBlock[TEXT_MVS] =
        new CSCTextBlock("MVS ", x2, y2, CSCTextBlock::TXT_TOP_LEFT);

    xDiag = m_parrBlock[MUX_SEL_EXT_SENSE]->ConnectX(1) + GRID_STEP;
    yDiag = m_parrBlock[PORT_EXT_SENSE]->ConnectY(0);
    m_parrBlock[INTERSECT_MUX_SEL_EXT_SENSE] =
        new CSCIntersection(xDiag, yDiag);

    x1 = m_parrBlock[MUX_SEL_EXT_SENSE]->ConnectX(1);
    y1 = m_parrBlock[MUX_SEL_EXT_SENSE]->ConnectY(1);
    x2 = xDiag;
    y2 = y1;
    x3 = x2;
    y3 = LAST_POINT_IN_VIEW_Y;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_MUX_SEL_EXT_SENSE_TO_END_BY_Y_0] =
        new CSCWire(3, pt);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[PORT_EXT_SENSE]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_EXT_SENSE_TO_PORT_EXT_SENSE] =
        new CSCWire(2, pt);

    x1 = m_parrBlock[MUX_SEL_EXT_SENSE]->ConnectX(0);
    y1 = m_parrBlock[MUX_SEL_EXT_SENSE]->ConnectY(0);
    x2 = m_parrBlock[EXT_SIGNAL_SV]->ConnectX(0) + GRID_STEP;;
    y2 = y1;
    x3 = x2;
    y3 = LAST_POINT_IN_VIEW_Y;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_MUX_SEL_EXT_SENSE_TO_END_BY_Y_1] =
        new CSCWire(3, pt);

    DataFromHw();

}
#else

void
CSCPpmuDoc::CreateBlocks()
{
// CSCBlock::setBlockScale(1.0);

// m_parrBlock = new CSCBlock* [BLOCKS];
// m_parrBlock[0] = new CSCPort( "ABC", CSCBlkLabel::LBL_RIGHT, 50,50, CSCBlock::BASE_XY, CSCBlock::ORIGIN);
}
#endif

void
CSCPpmuDoc::SetCpuRegBlkState(CSCCpuReg * pCR, bool bState)
{
    pCR->SetState(bState);

    switch (pCR->CircuitId()) {
     case CSCDpin96PinElectronics::CR_EN_EXT_FORCE:
         {
             CSCPpmuSwitch *pChild =
                 (CSCPpmuSwitch *) GetArrayBlock(CSCPpmuDoc::
                                                 SWITCH_EN_EXT_FORCE);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_EN_EXT_SENSE:
         {
             CSCPpmuSwitch *pChild =
                 (CSCPpmuSwitch *) GetArrayBlock(CSCPpmuDoc::
                                                 SWITCH_EN_EXT_SENSE);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_SEL_EXT_DAC:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPpmuDoc::MUX_SEL_EXT_DAC_0);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             pChild = (CSCMux *) GetArrayBlock(CSCPpmuDoc::MUX_SEL_EXT_DAC_1);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_SEL_EXT_SENSE:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPpmuDoc::MUX_SEL_EXT_SENSE);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_FI_FV:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPpmuDoc::MUX_FI_FV_0);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             pChild = (CSCMux *) GetArrayBlock(CSCPpmuDoc::MUX_FI_FV_1);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_LOOP:
         {
             CSCMux *pChild = (CSCMux *) GetArrayBlock(CSCPpmuDoc::MUX_LOOP);

             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_SEL_MV:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPpmuDoc::MUX_SEL_MV);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
         /*case CSCDpin96Ppmu::CR_SEL_MU:
          * {
          * CSCMux* pChild = (CSCMux*)GetArrayBlock(CSCPpmuDoc::SEL_MU_MUX);
          * pChild->SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::SWITCHED_OFF);
          * break;
          * }
          * case CSCDpin96Ppmu::CR_SEL_MU_DIAG:
          * {
          * CSCMux* pChild = (CSCMux*)GetArrayBlock(CSCPpmuDoc::SEL_MU_DIAG_MUX);
          * pChild->SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::SWITCHED_OFF);
          * break;
          * }
          * case CSCDpin96Ppmu::CR_MI_MV:
          * {
          * CSCMux* pChild = (CSCMux*)GetArrayBlock(CSCPpmuDoc::MI_MV_MUX);
          * pChild->SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::SWITCHED_OFF);
          * break;
          * }
          * case CSCDpin96Ppmu::CR_SEL_MON:
          * {
          * CSCMux* pChild = (CSCMux*)GetArrayBlock(CSCPpmuDoc::SEL_MON_MUX);
          * pChild->SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::SWITCHED_OFF);
          * break;
          * } */
    }
}

void
CSCPpmuDoc::DataToHw()
{
    CSCBringupFrame *pMainFrame = GetMainFrame();
    int i;
    bool bCpuRegs[CSCDpin96Ppmu::PPMU_CPU_REGISTERS];
    unsigned int uiDacs[CSCDpin96Ppmu::PPMU_DACS];
    unsigned int uiData;
    wxString sData;

    for (i = REG_EN_EXT_FORCE; i <= REG_PPMU_EN; i++) {
        bCpuRegs[i - REG_EN_EXT_FORCE] =
            ((bool) ((CSCCpuReg *) m_parrBlock[i])->GetState());
    }

#ifdef INTERACTIVE_SV_SWITCH
    i -= REG_EN_EXT_FORCE;
    bCpuRegs[i] =
        !!(((CSCExternalSvSignal *) m_parrBlock[EXT_SIGNAL_SV])->
           GetState() & 1);
#endif

    for (i = DAC_V_CL_HI; i <= DAC_V_FI; i++)
        uiDacs[i - DAC_V_CL_HI] =
            ((CSCDac *) (m_parrBlock[i]))->GetIntValue();

    CSCBuCommon::Str2Uint(uiData,
                          ((CSCCpuBusBlue *) (m_parrBlock[BUS_IR]))->
                          GetBlockDataStr());

    pMainFrame->EnableDebug(false);
    GetDpin96Ppmu()->ToHW(uiDacs, bCpuRegs, uiData);
    pMainFrame->EnableDebug(true);
}

void
CSCPpmuDoc::DataFromHw()
{
    unsigned int uiDacDataArr[CSCDpin96Ppmu::PPMU_DACS];
    memset(uiDacDataArr, 0, CSCDpin96Ppmu::PPMU_DACS * sizeof(int));

    bool bCrData[CSCDpin96Ppmu::PPMU_CPU_REGISTERS];

    memset(bCrData, 0, CSCDpin96Ppmu::PPMU_CPU_REGISTERS * sizeof(bool));
    unsigned int uiBusData = 0;
    int i;

    CSCBringupFrame *pMainFrame = GetMainFrame();

    pMainFrame->EnableDebug(false);
    GetDpin96Ppmu()->FromHW(uiDacDataArr, bCrData, uiBusData);
    pMainFrame->EnableDebug(true);

    CSCPpmuView *pPpmuView = (CSCPpmuView *) GetFirstView();
    wxClientDC dc(pPpmuView->Drawing());

    dc.SetFont(pPpmuView->GetFont());

    for (i = DAC_V_CL_HI; i <= DAC_V_FI; i++) {
        CSCDac *pDac = (CSCDac *) m_parrBlock[i];
        unsigned int uiVal = uiDacDataArr[i - DAC_V_CL_HI];

        pDac->SetIntValue(uiVal,
                          m_pPE->DacValToStr((CSCDpin96PinElectronics::EDac) pDac->CircuitId(), uiVal, GetMainFrame()->GetReadDataRadix()), 
						  &dc);
    }


    for (i = REG_EN_EXT_FORCE; i <= REG_PPMU_EN; i++) {
        SetCpuRegBlkState(((CSCCpuReg *) m_parrBlock[i]),
                          bCrData[i - REG_EN_EXT_FORCE]);
    }

    i -= REG_EN_EXT_FORCE;

#ifdef INTERACTIVE_SV_SWITCH
    ((CSCExternalSvSignal *) m_parrBlock[EXT_SIGNAL_SV])->
        SetState(((int) bCrData[i + 1] << 1) | (int) bCrData[i]);
#endif

    if (bCrData[i + 1])         //UNKNOWN // CR_SEL_RT_SV 
    {
        ((CSCPpmuSwitch *) m_parrBlock[SWITCH_SV])->
            SetState(CSCSwitchState::SWITCHED_UNKNOWN);
        ((CSCMux *) m_parrBlock[MUX_SV])->
            SetState(CSCSwitchState::SWITCHED_UNKNOWN);
    } else                      //Open or CLosed   // CR_CPU_SV
    {
        ((CSCPpmuSwitch *) m_parrBlock[SWITCH_SV])->
            SetState((CSCSwitchState::EState) bCrData[i]);
        ((CSCMux *) m_parrBlock[MUX_SV])->
            SetState((CSCSwitchState::EState) bCrData[i]);
    }


    CSCBuCommon::EDataRadix radix = pMainFrame->GetReadDataRadix();
    if (radix == CSCBuCommon::DATA_FLOAT)
        radix = CSCBuCommon::DATA_HEX;

    ((CSCCpuBusBlue *) (m_parrBlock[BUS_IR]))->SetIntValue(uiBusData,
                                                           CSCBuCommon::
                                                           Uint2Str(uiBusData,
                                                                    radix),
                                                           &dc);
    pPpmuView->Drawing()->Refresh();
}
