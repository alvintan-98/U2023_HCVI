// PateComparatorDoc.cpp: implementation of the CSCPateComparatorDoc class.
//
//////////////////////////////////////////////////////////////////////

#ifdef BU_WXWIN_2_8
#include <wx/dcclient.h>
#endif

#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"
#include "PateComparatorDoc.h"
#include "DiagramView.h"
#include "DcElement.h"
#include <wx/gdicmn.h>
#include "Block.h"
#include "wx/string.h"

//////////////////////////////////////////////////////////////////////
//    CSCPateDriverDoc
//////////////////////////////////////////////////////////////////////

IMPLEMENT_DYNAMIC_CLASS(CSCPateComparatorDoc, CSCPateDoc)

    CSCPateComparatorDoc::CSCPateComparatorDoc()
{
}

CSCPateComparatorDoc::CSCPateComparatorDoc(CSCInstDpin96 * pInstDpin96,
                                           int iPin):
CSCPateDoc(pInstDpin96, iPin)
{
    m_pPate = new CSCDpin96PateComparator(pInstDpin96, m_iPin, m_pPE, this);
}

CSCPateComparatorDoc::~CSCPateComparatorDoc()
{
    ClearDiagram();
}

#include <algorithm>
#include <functional>
using namespace std;


#if 1

void
CSCPateComparatorDoc::Draw(wxDC * pDc)
{
#ifndef BLOCK_TEST

    assert(pDc);
    CSCDcElement::SetDC((CSCDC *) pDc);
    wxPen pen = pDc->GetPen();
    wxBrush CurrBrush(pDc->GetBrush());
    wxPen CurrPen(pDc->GetPen());
    int i;

    pDc->SetPen(wxPen(*wxBLUE, 3, wxSOLID));
    pDc->SetBrush(wxBrush(*wxBLUE, wxSOLID));
    for (i = BUS_WIRES_START + 1; i < WireCount(); i++) {
        m_parrWire[i]->Draw();  //Bus Wires
    }

    for (i = BUS_INTERSECT_START + 1; i <= BUS_BLOCKS_START; i++) {
        m_parrBlock[i]->Draw(); //Bus Intersects
    }

    pDc->SetPen(wxPen(*wxRED, 1, wxSOLID));
    for (i = 0; i <= BUS_WIRES_START; i++) {
        m_parrWire[i]->Draw();  //Wires
    }

    pDc->SetBrush(wxBrush(*wxRED, wxSOLID));
    for (i = INTERSECT_START + 1; i <= BUS_INTERSECT_START; i++) {
        m_parrBlock[i]->Draw(); //Intersects
    }

    pDc->SetPen(CurrPen);
    pDc->SetBrush(CurrBrush);
    for (i = 0; i <= INTERSECT_START; i++) {
        m_parrBlock[i]->Draw(); //Blocks
    }

    pDc->SetPen(wxPen(*wxBLACK, 3, wxSOLID));
    for (i = BUS_BLOCKS_START + 1; i < BlockCount(); i++) {
        m_parrBlock[i]->Draw(); //Bus Blocks
    }

#endif
}

#else //if 1

void
CSCPateComparatorDoc::Draw(wxDC * pDc)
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

#define GRID_STEP CONNECTION_STEP

#define FIRST_X_BLK GRID_STEP*9
#define FIRST_Y_BLK GRID_STEP*24

#define LAST_POINT_IN_VIEW_Y GRID_STEP*58

#ifndef BLOCK_TEST
void
CSCPateComparatorDoc::CreateBlocks()
{
    CSCBlock::setBlockScale(1.0);

    m_parrBlock = new CSCBlock *[BLOCKS];
    m_parrWire = new CSCWire *[WIRES];

    wxCoord xDiag = FIRST_X_BLK;
    wxCoord yDiag = FIRST_Y_BLK;

    wxPoint *pt;

    wxCoord x1, y1, x2, y2, x3, y3, x4, y4;

    ////////////////////////////////////////////////////////////

    m_parrBlock[PORT_COMP_B] = new CSCPortClr("COMP_B",
                                              CSCBlkLabel::LBL_LEFT,
                                              xDiag, yDiag,
                                              CSCBlock::CONNECT_0,
                                              CSCBlock::ORIGIN);

    xDiag = m_parrBlock[PORT_COMP_B]->ConnectX(0) + GRID_STEP;
    yDiag = m_parrBlock[PORT_COMP_B]->ConnectY(0);
    m_parrBlock[DIFF_OUTPUT_B] = new CSCDiffOutput(xDiag, yDiag,
                                                   CSCBlock::CONNECT_2,
                                                   CSCBlock::FLIP_H);

    x1 = m_parrBlock[PORT_COMP_B]->ConnectX(0);
    y1 = m_parrBlock[PORT_COMP_B]->ConnectY(0);
    x2 = m_parrBlock[DIFF_OUTPUT_B]->ConnectX(2);
    y2 = m_parrBlock[DIFF_OUTPUT_B]->ConnectY(2);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_PORT_COMP_B_TO_DIFF_OUTPUT_B] = new CSCWire(2, pt);

    xDiag = FIRST_X_BLK;
    yDiag = m_parrBlock[DIFF_OUTPUT_B]->ConnectY(3);
    m_parrBlock[PORT_COMP_B_] = new CSCPortClr("COMP_B*",
                                               CSCBlkLabel::LBL_LEFT,
                                               xDiag, yDiag,
                                               CSCBlock::CONNECT_0,
                                               CSCBlock::ORIGIN);

    x1 = m_parrBlock[PORT_COMP_B_]->ConnectX(0);
    y1 = m_parrBlock[PORT_COMP_B_]->ConnectY(0);
    x2 = m_parrBlock[DIFF_OUTPUT_B]->ConnectX(3);
    y2 = m_parrBlock[DIFF_OUTPUT_B]->ConnectY(3);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_PORT_COMP_B__TO_DIFF_OUTPUT_B] = new CSCWire(2, pt);

    xDiag = m_parrBlock[DIFF_OUTPUT_B]->ConnectX(0) + GRID_STEP * 4;
    yDiag = m_parrBlock[DIFF_OUTPUT_B]->ConnectY(0);
    m_parrBlock[MUX_SEL_C_BP_0] =
        new CSCMuxClr(CSCSwitch::SWITCHED_OFF, xDiag, yDiag,
                      CSCBlock::CONNECT_2, CSCBlock::REFLECTION, false);

    x1 = m_parrBlock[DIFF_OUTPUT_B]->ConnectX(0);
    y1 = m_parrBlock[DIFF_OUTPUT_B]->ConnectY(0);
    x2 = m_parrBlock[MUX_SEL_C_BP_0]->ConnectX(2);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_C_BP_0_TO_DIFF_OUTPUT_B] =
        new CSCWire(2, pt);

//0
    xDiag = m_parrBlock[MUX_SEL_C_BP_0]->ConnectX(0) + GRID_STEP * 2;
    yDiag = m_parrBlock[MUX_SEL_C_BP_0]->ConnectY(0);
    m_parrBlock[MUX_SEL_CB_FD] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_2,
                   CSCBlock::ROTATE_180);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_C_BP_0]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_C_BP_0_TO_MUX_SEL_CB_FD] =
        new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_CB_FD]->ConnectX(3);
    yDiag = m_parrBlock[MUX_SEL_CB_FD]->ConnectY(3) + GRID_STEP;
    m_parrBlock[REG_SEL_CB_FD] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_Sel_CB_FD, "Sel-CB-FD", FALSE,
                      CSCBlkLabel::LBL_BOTTOM_LEFT, CSCBlock::BLK_CPU_REG_SEL,
                      xDiag, yDiag, CSCBlock::CONNECT_0, CSCBlock::ROTATE_90);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = y1 - GRID_STEP;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_CB_FD_TO_REG_SEL_CB_FD] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_CB_FD]->ConnectX(1) + GRID_STEP * 2;
    yDiag = m_parrBlock[MUX_SEL_CB_FD]->ConnectY(1);
    m_parrBlock[DELAY_T_CB_FD] = new CSCDelay(xDiag, yDiag,
                                              CSCBlock::CONNECT_1,
                                              CSCBlock::FLIP_H,
                                              CSCDelay::TOP_BUS);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_CB_FD]->ConnectX(1);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_CB_FD_TO_DELAY_T_CB_FD] = new CSCWire(2, pt);

    xDiag = m_parrBlock[DELAY_T_CB_FD]->ConnectX(2);
    yDiag = m_parrBlock[DELAY_T_CB_FD]->ConnectY(2) - GRID_STEP;
    m_parrBlock[BUS_CB_FD] =
        new CSCCpuBusRed(CSCDpin96PinElectronics::CB_CB_FD, "CB-FD<3:0>", "0x0",
                         CSCBlkLabel::LBL_TOP, xDiag, yDiag,
                         CSCBlock::CONNECT_0, CSCBlock::ROTATE_270);

    x2 = xDiag;
    y2 = m_parrBlock[DELAY_T_CB_FD]->ConnectY(2);
    pt = new wxPoint[2];
    pt[0] = wxPoint(xDiag, yDiag);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[BUS_WIRE_FROM_DELAY_T_CB_FD_TO_BUS_CB_FD] = new CSCWire(2, pt);


    x1 = m_parrBlock[DELAY_T_CB_FD]->ConnectX(0);
    y1 = m_parrBlock[DELAY_T_CB_FD]->ConnectY(0);
    x2 = x1 + GRID_STEP * 2;
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_DELAY_T_CB_FD_TO_MUX_SEL_CB_CD] = new CSCWire(2, pt);

    xDiag = m_parrBlock[DELAY_T_CB_FD]->ConnectX(0) + GRID_STEP;
    yDiag = m_parrBlock[DELAY_T_CB_FD]->ConnectY(0);
    m_parrBlock[INTERSECT_0] = new CSCIntersection(xDiag, yDiag);

    x1 = m_parrBlock[MUX_SEL_CB_FD]->ConnectX(0);
    y1 = m_parrBlock[MUX_SEL_CB_FD]->ConnectY(0);
    x2 = xDiag;
    y2 = y1;
    x3 = x2;
    y3 = yDiag;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_MUX_SEL_CB_FD_TO_INTERSECT_0] = new CSCWire(3, pt);
/////

//1
    xDiag = m_parrBlock[DELAY_T_CB_FD]->ConnectX(0) + GRID_STEP * 2;
    yDiag = m_parrBlock[DELAY_T_CB_FD]->ConnectY(0);
    m_parrBlock[MUX_SEL_CB_CD] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_2,
                   CSCBlock::ROTATE_180);

    xDiag = m_parrBlock[MUX_SEL_CB_CD]->ConnectX(3);
    yDiag = m_parrBlock[MUX_SEL_CB_CD]->ConnectY(3) + GRID_STEP;
    m_parrBlock[REG_SEL_CB_CD] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_Sel_CB_CD, "Sel-CB-CD", FALSE,
                      CSCBlkLabel::LBL_BOTTOM_CENTER,
                      CSCBlock::BLK_CPU_REG_SEL, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::ROTATE_90);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = y1 - GRID_STEP;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_CB_CD_TO_REG_SEL_CB_CD] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_CB_CD]->ConnectX(1) + GRID_STEP * 2;
    yDiag = m_parrBlock[MUX_SEL_CB_CD]->ConnectY(1);
    m_parrBlock[DELAY_T_CB_CD] = new CSCDelay(xDiag, yDiag,
                                              CSCBlock::CONNECT_1,
                                              CSCBlock::FLIP_H,
                                              CSCDelay::TOP_BUS);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_CB_CD]->ConnectX(1);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_CB_CD_TO_DELAY_T_CB_CD] = new CSCWire(2, pt);

    xDiag = m_parrBlock[DELAY_T_CB_CD]->ConnectX(2);
    yDiag = m_parrBlock[DELAY_T_CB_CD]->ConnectY(2) - GRID_STEP;
    m_parrBlock[BUS_CB_CD] =
        new CSCCpuBusRed(CSCDpin96PinElectronics::CB_CB_CD, "CB-CD<4:0>", "0x0",
                         CSCBlkLabel::LBL_TOP, xDiag, yDiag,
                         CSCBlock::CONNECT_0, CSCBlock::ROTATE_270);

    x2 = xDiag;
    y2 = m_parrBlock[DELAY_T_CB_CD]->ConnectY(2);
    pt = new wxPoint[2];
    pt[0] = wxPoint(xDiag, yDiag);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[BUS_WIRE_FROM_DELAY_T_CB_CD_TO_BUS_CB_CD] = new CSCWire(2, pt);


    x1 = m_parrBlock[DELAY_T_CB_CD]->ConnectX(0);
    y1 = m_parrBlock[DELAY_T_CB_CD]->ConnectY(0);
    x2 = x1 + GRID_STEP * 2;
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_DELAY_T_CB_CD_TO_MUX_SEL_CB_FFEA] =
        new CSCWire(2, pt);

    xDiag = m_parrBlock[DELAY_T_CB_CD]->ConnectX(0) + GRID_STEP;
    yDiag = m_parrBlock[DELAY_T_CB_CD]->ConnectY(0);
    m_parrBlock[INTERSECT_1] = new CSCIntersection(xDiag, yDiag);

    x1 = m_parrBlock[MUX_SEL_CB_CD]->ConnectX(0);
    y1 = m_parrBlock[MUX_SEL_CB_CD]->ConnectY(0);
    x2 = xDiag;
    y2 = y1;
    x3 = x2;
    y3 = yDiag;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_MUX_SEL_CB_CD_TO_INTERSECT_1] = new CSCWire(3, pt);
/////

//2
    xDiag = m_parrBlock[DELAY_T_CB_CD]->ConnectX(0) + GRID_STEP * 2;
    yDiag = m_parrBlock[DELAY_T_CB_CD]->ConnectY(0);
    m_parrBlock[MUX_SEL_CB_FFEA] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_2,
                   CSCBlock::ROTATE_180);

    xDiag = m_parrBlock[MUX_SEL_CB_FFEA]->ConnectX(3);
    yDiag = m_parrBlock[MUX_SEL_CB_FFEA]->ConnectY(3) + GRID_STEP;
    m_parrBlock[REG_SEL_CB_FFEA] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_Sel_CB_FFEA, "Sel-CB-FFEA", FALSE,
                      CSCBlkLabel::LBL_BOTTOM_CENTER,
                      CSCBlock::BLK_CPU_REG_SEL, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::ROTATE_90);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = y1 - GRID_STEP;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_CB_FFEA_TO_REG_SEL_CB_FFEA] =
        new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_CB_FFEA]->ConnectX(1) + GRID_STEP * 2;
    yDiag = m_parrBlock[MUX_SEL_CB_FFEA]->ConnectY(1);
    m_parrBlock[DELAY_T_CB_FFEA] = new CSCDelay(xDiag, yDiag,
                                                CSCBlock::CONNECT_1,
                                                CSCBlock::FLIP_H,
                                                CSCDelay::TOP_BUS);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_CB_FFEA]->ConnectX(1);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_CB_FFEA_TO_DELAY_T_CB_FFEA] =
        new CSCWire(2, pt);

    xDiag = m_parrBlock[DELAY_T_CB_FFEA]->ConnectX(2);
    yDiag = m_parrBlock[DELAY_T_CB_FFEA]->ConnectY(2) - GRID_STEP;
    m_parrBlock[BUS_CB_FFEA] =
        new CSCCpuBusRed(CSCDpin96PinElectronics::CB_CB_FFEA, "CB-FFEA<4:0>", "0x0",
                         CSCBlkLabel::LBL_TOP, xDiag, yDiag,
                         CSCBlock::CONNECT_0, CSCBlock::ROTATE_270);

    x2 = xDiag;
    y2 = m_parrBlock[DELAY_T_CB_FFEA]->ConnectY(2);
    pt = new wxPoint[2];
    pt[0] = wxPoint(xDiag, yDiag);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[BUS_WIRE_FROM_DELAY_T_CB_FFEA_TO_BUS_CB_FFEA] =
        new CSCWire(2, pt);


    x1 = m_parrBlock[DELAY_T_CB_FFEA]->ConnectX(0);
    y1 = m_parrBlock[DELAY_T_CB_FFEA]->ConnectY(0);
    x2 = x1 + GRID_STEP * 2;
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_DELAY_T_CB_FFEA_TO_MUX_SEL_CH_MUX_0] =
        new CSCWire(2, pt);

    xDiag = m_parrBlock[DELAY_T_CB_FFEA]->ConnectX(0) + GRID_STEP;
    yDiag = m_parrBlock[DELAY_T_CB_FFEA]->ConnectY(0);
    m_parrBlock[INTERSECT_2] = new CSCIntersection(xDiag, yDiag);

    x1 = m_parrBlock[MUX_SEL_CB_FFEA]->ConnectX(0);
    y1 = m_parrBlock[MUX_SEL_CB_FFEA]->ConnectY(0);
    x2 = xDiag;
    y2 = y1;
    x3 = x2;
    y3 = yDiag;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_MUX_SEL_CB_FFEA_TO_INTERSECT_2] = new CSCWire(3, pt);
/////

    xDiag = m_parrBlock[DELAY_T_CB_FFEA]->ConnectX(0) + GRID_STEP * 2;
    yDiag = m_parrBlock[DELAY_T_CB_FFEA]->ConnectY(0);
    m_parrBlock[MUX_SEL_CH_MUX_0] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_2,
                   CSCBlock::REFLECTION, false);

    xDiag = m_parrBlock[MUX_SEL_CH_MUX_0]->ConnectX(0) + GRID_STEP * 5;
    yDiag = m_parrBlock[MUX_SEL_CH_MUX_0]->ConnectY(0);
    m_parrBlock[MUX_SEL_MU_B] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_2,
                   CSCBlock::ROTATE_180, FALSE);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_CH_MUX_0]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_CH_MUX_0_TO_MUX_SEL_MU_B] =
        new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_CH_MUX_0]->ConnectX(0) + GRID_STEP;
    yDiag = m_parrBlock[MUX_SEL_CH_MUX_0]->ConnectY(0);
    m_parrBlock[INTERSECT_3] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = LAST_POINT_IN_VIEW_Y;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_INTERSECT_3_TO_END_BY_Y] = new CSCWire(2, pt);

    x1 = m_parrBlock[MUX_SEL_CH_MUX_0]->ConnectX(1);
    y1 = m_parrBlock[MUX_SEL_CH_MUX_0]->ConnectY(1);
    x2 = x1 + GRID_STEP * 4;
    y2 = y1;
    x3 = x2;
    y3 = LAST_POINT_IN_VIEW_Y;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_MUX_SEL_CH_MUX_0_TO_END_BY_Y] = new CSCWire(3, pt);

    xDiag = m_parrBlock[MUX_SEL_MU_B]->ConnectX(3);
    yDiag = m_parrBlock[MUX_SEL_MU_B]->ConnectY(3) - GRID_STEP;
    m_parrBlock[REG_SEL_MU_B] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_Sel_MU_B, "Sel-MU-B", FALSE,
                      CSCBlkLabel::LBL_TOP_LEFT, CSCBlock::BLK_CPU_REG_SEL,
                      xDiag, yDiag, CSCBlock::CONNECT_0,
                      CSCBlock::ROTATE_270);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[MUX_SEL_MU_B]->ConnectY(3);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_MU_B_TO_REG_SEL_MU_B] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_MU_B]->ConnectX(1) + GRID_STEP * 3;
    yDiag = m_parrBlock[MUX_SEL_MU_B]->ConnectY(1);
    m_parrBlock[MUX_CPU_CB] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_2,
                   CSCBlock::ROTATE_180);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_MU_B]->ConnectX(1);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_MU_B_TO_MUX_CPU_CB] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_CPU_CB]->ConnectX(1) + GRID_STEP;
    yDiag = m_parrBlock[MUX_CPU_CB]->ConnectY(1);
    m_parrBlock[REG_CPU_CB] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_CPU_CB, "CPU-CB", FALSE,
                      CSCBlkLabel::LBL_TOP_LEFT, CSCBlock::BLK_CPU_REG_DATA,
                      xDiag, yDiag, CSCBlock::CONNECT_0,
                      CSCBlock::ROTATE_180);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_CPU_CB]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_CPU_CB_TO_REG_CPU_CB] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_CPU_CB]->ConnectX(0) + GRID_STEP * 8;
    yDiag = m_parrBlock[MUX_CPU_CB]->ConnectY(0);
    m_parrBlock[COMP_PPMU_CB] = new CSCComparator(xDiag, yDiag,
                                                  CSCBlock::CONNECT_2,
                                                  CSCBlock::ROTATE_180);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_CPU_CB]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_CPU_CB_TO_COMP_PPMU_CB] = new CSCWire(2, pt);

    /////////////////////////////////////////////////////////////////////////  
/* wxCoord iW, iH;
   CSCDcElement::GetDC()->GetTextExtent( "0", &iW, &iH );
   m_parrBlock[REG_PPMU_CB] = new CSCTextBlock("0", m_parrBlock[COMP_PPMU_CB]->ConnectX(2) - iW, 
      m_parrBlock[COMP_PPMU_CB]->ConnectY(2) - iH);
   
   CSCDcElement::GetDC()->GetTextExtent( "PPMU-CB", &iW, &iH );
   m_parrBlock[TEXT_PPMU_CB] = new CSCTextBlock("PPMU-CB", m_parrBlock[COMP_PPMU_CB]->ConnectX(2) - iW - m_parrBlock[REG_PPMU_CB]->Width(), 
      m_parrBlock[COMP_PPMU_CB]->ConnectY(2) - iH);*/

    wxCoord iW, iH;

    CSCDcElement::GetDC()->GetTextExtent("0", &iW, &iH);
    m_parrBlock[REG_PPMU_CB] = new CSCTextBlock("0", x1, y1);
    m_parrBlock[TEXT_PPMU_CB] = new CSCTextBlock("PPMU-CB", x1 - iW * 2, y1);
    ///////////////////////////////////////////////////////////////////////////////////

    xDiag = m_parrBlock[COMP_PPMU_CB]->ConnectX(1) + GRID_STEP * 2;
    yDiag = m_parrBlock[COMP_PPMU_CB]->ConnectY(1);
    m_parrBlock[DAC_CVB_PPMU] =
        new CSCDacClr(CSCDpin96PinElectronics::DAC_CVB_PPMU, "CVB-PPMU", "0",
                      CSCBlkLabel::LBL_RIGHT, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::FLIP_H);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[COMP_PPMU_CB]->ConnectX(1);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_COMP_PPMU_CB_TO_DAC_CVB_PPMU] = new CSCWire(2, pt);

    xDiag = m_parrBlock[COMP_PPMU_CB]->ConnectX(0);
    yDiag = m_parrBlock[COMP_PPMU_CB]->ConnectY(0) + GRID_STEP * 6;
    m_parrBlock[COMP_PPMU_CA] = new CSCComparator(xDiag, yDiag,
                                                  CSCBlock::CONNECT_0,
                                                  CSCBlock::FLIP_H);

    x1 = m_parrBlock[COMP_PPMU_CB]->ConnectX(0);
    y1 = m_parrBlock[COMP_PPMU_CB]->ConnectY(0);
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
    m_parrWire[WIRE_FROM_COMP_PPMU_CB_TO_COMP_PPMU_CA] = new CSCWire(4, pt);

    xDiag = m_parrBlock[COMP_PPMU_CA]->ConnectX(1) + GRID_STEP * 2;
    yDiag = m_parrBlock[COMP_PPMU_CA]->ConnectY(1);
    m_parrBlock[DAC_CVA_PPMU] =
        new CSCDacClr(CSCDpin96PinElectronics::DAC_CVA_PPMU, "CVA-PPMU", "0",
                      CSCBlkLabel::LBL_RIGHT, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::FLIP_H);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[COMP_PPMU_CA]->ConnectX(1);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_COMP_PPMU_CA_TO_DAC_CVA_PPMU] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_CPU_CB]->ConnectX(1);
    yDiag = m_parrBlock[COMP_PPMU_CA]->ConnectY(2);
    m_parrBlock[MUX_CPU_CA] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_0,
                   CSCBlock::REFLECTION);

    x1 = m_parrBlock[COMP_PPMU_CA]->ConnectX(2);
    y1 = yDiag;
    x2 = xDiag;
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_COMP_PPMU_CA_TO_MUX_CPU_CA] = new CSCWire(2, pt);

    //m_parrBlock[TEXT_PPMU_CA] = new CSCTextBlock("PPMU-CA", x1 - GRID_STEP, y2 - GRID_STEP/4);

    x1 = m_parrBlock[COMP_PPMU_CA]->ConnectX(2);
    y1 = m_parrBlock[COMP_PPMU_CA]->ConnectY(2);
    m_parrBlock[REG_PPMU_CA] = new CSCTextBlock("0", x1, y1);
    m_parrBlock[TEXT_PPMU_CA] = new CSCTextBlock("PPMU-CA", x1 - iW * 2, y1);

    xDiag = m_parrBlock[COMP_PPMU_CB]->ConnectX(0) + GRID_STEP;
    yDiag = m_parrBlock[COMP_PPMU_CB]->ConnectY(0) + GRID_STEP * 3;
    m_parrBlock[INTERSECT_4] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1 + GRID_STEP * 7;
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_INTERSECT_4_TO_TEXT_V_MU] = new CSCWire(2, pt);

    m_parrBlock[EXT_SIGNAL_V_MU] =
        new CSCExternalSignal("V-MU", x2, y2, CSCBlock::CONNECT_0,
                              CSCBlock::ROTATE_180);

    xDiag = m_parrBlock[REG_CPU_CB]->ConnectX(0);
    yDiag = m_parrBlock[MUX_CPU_CA]->ConnectY(1);
    m_parrBlock[REG_CPU_CA] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_CPU_CA, "CPU-CA", FALSE,
                      CSCBlkLabel::LBL_BOTTOM_LEFT,
                      CSCBlock::BLK_CPU_REG_DATA, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::ROTATE_180);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_CPU_CA]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_CPU_CA_TO_REG_CPU_CA] = new CSCWire(2, pt);

    x1 = m_parrBlock[MUX_CPU_CB]->ConnectX(3);
    y1 = m_parrBlock[MUX_CPU_CB]->ConnectY(3);
    x2 = m_parrBlock[MUX_CPU_CA]->ConnectX(3);
    y2 = m_parrBlock[MUX_CPU_CA]->ConnectY(3);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_CPU_CB_TO_MUX_CPU_CA] = new CSCWire(2, pt);

    xDiag = m_parrBlock[REG_CPU_CB]->ConnectX(0);
    yDiag = m_parrBlock[COMP_PPMU_CB]->ConnectY(0) + GRID_STEP * 3;
    m_parrBlock[REG_SEL_CPU_C] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_Sel_CPU_C, "Sel-CPU-C", FALSE,
                      CSCBlkLabel::LBL_RIGHT_CENTER,
                      CSCBlock::BLK_CPU_REG_SEL, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::ROTATE_180);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_CPU_CB]->ConnectX(3);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_REG_SEL_CPU_C_TO_INTERSECT_5] = new CSCWire(2, pt);

    m_parrBlock[INTERSECT_5] = new CSCIntersection(x2, y2);

    xDiag = m_parrBlock[COMP_PPMU_CA]->ConnectX(0);
    yDiag = m_parrBlock[COMP_PPMU_CA]->ConnectY(1) + GRID_STEP * 6;
    m_parrBlock[COMP_RT_CB] = new CSCComparator(xDiag, yDiag,
                                                CSCBlock::CONNECT_1,
                                                CSCBlock::ROTATE_180);

    xDiag = m_parrBlock[COMP_RT_CB]->ConnectX(1) + GRID_STEP * 2;
    yDiag = m_parrBlock[COMP_RT_CB]->ConnectY(1);
    m_parrBlock[DAC_CVB] = new CSCDacClr(CSCDpin96PinElectronics::DAC_CVB, "CVB", "0",
                                         CSCBlkLabel::LBL_RIGHT,
                                         xDiag, yDiag,
                                         CSCBlock::CONNECT_0,
                                         CSCBlock::FLIP_H);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[COMP_RT_CB]->ConnectX(1);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_COMP_RT_CB_TO_DAC_CVB] = new CSCWire(2, pt);

    ///////
    xDiag = m_parrBlock[COMP_RT_CB]->ConnectX(0);
    yDiag = m_parrBlock[COMP_RT_CB]->ConnectY(0) + GRID_STEP * 6;
    m_parrBlock[COMP_RT_CA] = new CSCComparator(xDiag, yDiag,
                                                CSCBlock::CONNECT_0,
                                                CSCBlock::FLIP_H);

    x1 = m_parrBlock[COMP_RT_CB]->ConnectX(0);
    y1 = m_parrBlock[COMP_RT_CB]->ConnectY(0);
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
    m_parrWire[WIRE_FROM_COMP_RT_CB_TO_COMP_RT_CA] = new CSCWire(4, pt);

    xDiag = m_parrBlock[COMP_RT_CA]->ConnectX(1) + GRID_STEP * 2;
    yDiag = m_parrBlock[COMP_RT_CA]->ConnectY(1);
    m_parrBlock[DAC_CVA] = new CSCDacClr(CSCDpin96PinElectronics::DAC_CVA, "CVA", "0",
                                         CSCBlkLabel::LBL_RIGHT,
                                         xDiag, yDiag,
                                         CSCBlock::CONNECT_0,
                                         CSCBlock::FLIP_H);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[COMP_RT_CA]->ConnectX(1);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_COMP_RT_CA_TO_DAC_CVA] = new CSCWire(2, pt);

    xDiag = m_parrBlock[COMP_RT_CB]->ConnectX(0) + GRID_STEP * 2;
    yDiag = m_parrBlock[COMP_RT_CB]->ConnectY(0) + GRID_STEP * 3;
    m_parrBlock[PORT_DOUT] = new CSCPortClr("DOUT",
                                            CSCBlkLabel::LBL_RIGHT_CENTER,
                                            xDiag, yDiag,
                                            CSCBlock::CONNECT_0,
                                            CSCBlock::ROTATE_180);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[COMP_RT_CB]->ConnectX(0) + GRID_STEP;
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_PORT_DOUT_TO_INTERSECT_6] = new CSCWire(2, pt);

    m_parrBlock[INTERSECT_6] = new CSCIntersection(x2, y2);

    x1 = m_parrBlock[MUX_SEL_C_BP_0]->ConnectX(1);
    y1 = m_parrBlock[MUX_SEL_C_BP_0]->ConnectY(1);
    x2 = x1 + GRID_STEP;
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[COMP_RT_CB]->ConnectY(2);
    x4 = m_parrBlock[COMP_RT_CB]->ConnectX(2);
    y4 = y3;
    pt = new wxPoint[4];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    pt[3] = wxPoint(x4, y4);
    m_parrWire[WIRE_FROM_COMP_RT_CB_TO_MUX_SEL_C_BP_0] = new CSCWire(4, pt);

    //texts

    //xDiag = m_parrBlock[COMP_RT_CB]->ConnectX(2) - GRID_STEP*2;
    //yDiag = m_parrBlock[COMP_RT_CB]->ConnectY(2) - GRID_STEP/4;
    //m_parrBlock[TEXT_RT_CB] = new CSCTextBlock("RT-CB", xDiag, yDiag);

    x1 = m_parrBlock[COMP_RT_CB]->ConnectX(2);
    y1 = m_parrBlock[COMP_RT_CB]->ConnectY(2);
    m_parrBlock[REG_RT_CB] = new CSCTextBlock("0", x1, y1);
    m_parrBlock[TEXT_RT_CB] = new CSCTextBlock("RT-CB", x1 - iW * 2, y1);

    x1 = m_parrBlock[COMP_RT_CA]->ConnectX(2);
    y1 = m_parrBlock[COMP_RT_CA]->ConnectY(2);
    m_parrBlock[REG_RT_CA] = new CSCTextBlock("0", x1, y1);
    m_parrBlock[TEXT_RT_CA] = new CSCTextBlock("RT-CA", x1 - iW * 2, y1);

    //yDiag = m_parrBlock[COMP_RT_CA]->ConnectY(2) - GRID_STEP/4;
    //m_parrBlock[TEXT_RT_CA] = new CSCTextBlock("RT-CA", xDiag, yDiag);

    //

    x1 = m_parrBlock[MUX_SEL_MU_B]->ConnectX(0);
    y1 = m_parrBlock[MUX_SEL_MU_B]->ConnectY(0);
    x2 = x1 + GRID_STEP;
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[COMP_RT_CB]->ConnectY(2);
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_MUX_SEL_MU_B_TO_INTERSECT_7] = new CSCWire(3, pt);

    m_parrBlock[INTERSECT_7] = new CSCIntersection(x3, y3);

    xDiag = m_parrBlock[MUX_SEL_MU_B]->ConnectX(0);
    yDiag = m_parrBlock[COMP_RT_CA]->ConnectY(2) + GRID_STEP * 7;
    m_parrBlock[MUX_SEL_MU_A] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_1,
                   CSCBlock::ROTATE_180);

    xDiag = m_parrBlock[MUX_SEL_MU_A]->ConnectX(3);
    yDiag = m_parrBlock[MUX_SEL_MU_A]->ConnectY(3) + GRID_STEP;
    m_parrBlock[REG_SEL_MU_A] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_Sel_MU_A, "Sel-MU-A", FALSE,
                      CSCBlkLabel::LBL_BOTTOM_LEFT, CSCBlock::BLK_CPU_REG_SEL,
                      xDiag, yDiag, CSCBlock::CONNECT_0, CSCBlock::ROTATE_90);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = y1 - GRID_STEP;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_MU_A_TO_REG_SEL_MU_A] = new CSCWire(2, pt);

    x1 = m_parrBlock[MUX_CPU_CA]->ConnectX(2);
    y1 = m_parrBlock[MUX_CPU_CA]->ConnectY(2);
    x2 = x1 - GRID_STEP;
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[MUX_SEL_MU_A]->ConnectY(1);
    x4 = m_parrBlock[MUX_SEL_MU_A]->ConnectX(1);
    y4 = y3;
    pt = new wxPoint[4];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    pt[3] = wxPoint(x4, y4);
    m_parrWire[WIRE_FROM_MUX_CPU_CA_TO_MUX_SEL_MU_A] = new CSCWire(4, pt);

    x1 = m_parrBlock[MUX_SEL_MU_A]->ConnectX(0);
    y1 = m_parrBlock[MUX_SEL_MU_A]->ConnectY(0);
    x2 = x1 + GRID_STEP;
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[COMP_RT_CA]->ConnectY(2);
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_MUX_SEL_MU_A_TO_INTERSECT_8] = new CSCWire(3, pt);

    m_parrBlock[INTERSECT_8] = new CSCIntersection(x3, y3);

    xDiag = m_parrBlock[MUX_SEL_CH_MUX_0]->ConnectX(0);
    yDiag = m_parrBlock[MUX_SEL_MU_A]->ConnectY(2);
    m_parrBlock[MUX_SEL_CH_MUX_1] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_0,
                   CSCBlock::ROTATE_180, false);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_MU_A]->ConnectX(2);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_MU_A_TO_MUX_SEL_CH_MUX_1] =
        new CSCWire(2, pt);

    x1 = m_parrBlock[MUX_SEL_CH_MUX_1]->ConnectX(1);
    y1 = m_parrBlock[MUX_SEL_CH_MUX_1]->ConnectY(1);
    x2 = x1 + GRID_STEP * 3;
    y2 = y1;
    x3 = x2;
    y3 = LAST_POINT_IN_VIEW_Y;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_MUX_SEL_CH_MUX_1_TO_END_BY_Y] = new CSCWire(3, pt);

    xDiag = m_parrBlock[MUX_SEL_CH_MUX_1]->ConnectX(0) + GRID_STEP * 2;
    yDiag = m_parrBlock[MUX_SEL_CH_MUX_1]->ConnectY(0);
    m_parrBlock[INTERSECT_9] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = LAST_POINT_IN_VIEW_Y;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_INTERSECT_9_TO_END_BY_Y] = new CSCWire(2, pt);

    x1 = m_parrBlock[MUX_SEL_CH_MUX_0]->ConnectX(3);
    y1 = m_parrBlock[MUX_SEL_CH_MUX_0]->ConnectY(3);
    x2 = m_parrBlock[MUX_SEL_CH_MUX_1]->ConnectX(3);
    y2 = m_parrBlock[MUX_SEL_CH_MUX_1]->ConnectY(3);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_CH_MUX_0_TO_MUX_SEL_CH_MUX_1] =
        new CSCWire(2, pt);

    x1 = m_parrBlock[MUX_SEL_CH_MUX_0]->ConnectX(3);
    y1 = m_parrBlock[COMP_RT_CB]->ConnectY(0) + GRID_STEP * 3;
    m_parrBlock[INTERSECT_10] = new CSCIntersection(x1, y1);

    xDiag = m_parrBlock[MUX_SEL_CH_MUX_0]->ConnectX(3) - GRID_STEP;
    yDiag = m_parrBlock[COMP_RT_CB]->ConnectY(0) + GRID_STEP * 3;
    m_parrBlock[REG_SEL_CH_MUX] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_Sel_Ch_Mux, "Sel-Ch-Mux", FALSE,
                      CSCBlkLabel::LBL_LEFT, CSCBlock::BLK_CPU_REG_SEL, xDiag,
                      yDiag, CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    pt = new wxPoint[2];
    pt[0] = wxPoint(xDiag, yDiag);
    pt[1] = wxPoint(x1, y1);
    m_parrWire[WIRE_FROM_REG_SEL_CH_MUX_TO_INTERSECT_10] = new CSCWire(2, pt);

    //
    x1 = m_parrBlock[MUX_SEL_C_BP_0]->ConnectX(3);
    y1 = m_parrBlock[COMP_RT_CB]->ConnectY(0) + GRID_STEP * 3;
    m_parrBlock[INTERSECT_11] = new CSCIntersection(x1, y1);

    xDiag = m_parrBlock[MUX_SEL_C_BP_0]->ConnectX(3) + GRID_STEP;
    yDiag = m_parrBlock[COMP_RT_CB]->ConnectY(0) + GRID_STEP * 3;
    m_parrBlock[REG_SEL_C_BP] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_Sel_C_BP, "Sel-C-BP", FALSE,
                      CSCBlkLabel::LBL_RIGHT_CENTER,
                      CSCBlock::BLK_CPU_REG_SEL, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::ROTATE_180);

    pt = new wxPoint[2];
    pt[0] = wxPoint(xDiag, yDiag);
    pt[1] = wxPoint(x1, y1);
    m_parrWire[WIRE_FROM_REG_SEL_C_BP_TO_INTERSECT_11] = new CSCWire(2, pt);

/////0

    xDiag = m_parrBlock[DELAY_T_CB_FFEA]->ConnectX(0);
    yDiag = m_parrBlock[MUX_SEL_CH_MUX_1]->ConnectY(2);
    m_parrBlock[DELAY_T_CA_FFEA] = new CSCDelay(xDiag, yDiag,
                                                CSCBlock::CONNECT_0,
                                                CSCBlock::FLIP_H,
                                                CSCDelay::TOP_BUS);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_CH_MUX_1]->ConnectX(2);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_CH_MUX_1_TO_DELAY_T_CA_FFEA] =
        new CSCWire(2, pt);

    xDiag = m_parrBlock[DELAY_T_CA_FFEA]->ConnectX(2);
    yDiag = m_parrBlock[DELAY_T_CA_FFEA]->ConnectY(2) - GRID_STEP;
    x2 = xDiag;
    y2 = yDiag + GRID_STEP;
    pt = new wxPoint[2];
    pt[0] = wxPoint(xDiag, yDiag);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[BUS_WIRE_FROM_DELAY_T_CA_FFEA_TO_BUS_CA_FFEA] =
        new CSCWire(2, pt);

    m_parrBlock[BUS_CA_FFEA] =
        new CSCCpuBusRed(CSCDpin96PinElectronics::CB_CA_FFEA, "CA-FFEA<4:0>", "0x0",
                         CSCBlkLabel::LBL_TOP, xDiag, yDiag,
                         CSCBlock::CONNECT_0, CSCBlock::ROTATE_270);

    x1 = m_parrBlock[MUX_SEL_CB_FFEA]->ConnectX(1);
    y1 = m_parrBlock[DELAY_T_CA_FFEA]->ConnectY(1);
    x2 = m_parrBlock[DELAY_T_CA_FFEA]->ConnectX(1);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_DELAY_T_CA_FFEA_TO_MUX_SEL_CA_FFEA] =
        new CSCWire(2, pt);

    xDiag = x1;
    yDiag = y1;
    m_parrBlock[MUX_SEL_CA_FFEA] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_1,
                   CSCBlock::ROTATE_180);

    xDiag = m_parrBlock[MUX_SEL_CA_FFEA]->ConnectX(3);
    yDiag = m_parrBlock[MUX_SEL_CA_FFEA]->ConnectY(3) + GRID_STEP;
    m_parrBlock[REG_SEL_CA_FFEA] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_Sel_CA_FFEA, "Sel-CA-FFEA", FALSE,
                      CSCBlkLabel::LBL_BOTTOM_CENTER,
                      CSCBlock::BLK_CPU_REG_SEL, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::ROTATE_90);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = y1 - GRID_STEP;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_REG_SEL_CA_FFEA_TO_MUX_SEL_CA_FFEA] =
        new CSCWire(2, pt);

    xDiag = m_parrBlock[DELAY_T_CA_FFEA]->ConnectX(0) + GRID_STEP;
    yDiag = m_parrBlock[DELAY_T_CA_FFEA]->ConnectY(0);
    m_parrBlock[INTERSECT_12] = new CSCIntersection(xDiag, yDiag);

    x1 = m_parrBlock[MUX_SEL_CA_FFEA]->ConnectX(0);
    y1 = m_parrBlock[MUX_SEL_CA_FFEA]->ConnectY(0);
    x2 = xDiag;
    y2 = y1;
    x3 = x2;
    y3 = yDiag;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_MUX_SEL_CA_FFEA_TO_INTERSECT_12] =
        new CSCWire(3, pt);

/////1

    xDiag = m_parrBlock[DELAY_T_CB_CD]->ConnectX(0);
    yDiag = m_parrBlock[MUX_SEL_CA_FFEA]->ConnectY(2);
    m_parrBlock[DELAY_T_CA_CD] = new CSCDelay(xDiag, yDiag,
                                              CSCBlock::CONNECT_0,
                                              CSCBlock::FLIP_H,
                                              CSCDelay::TOP_BUS);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_CA_FFEA]->ConnectX(2);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_CA_FFEA_TO_DELAY_T_CA_CD] =
        new CSCWire(2, pt);

    xDiag = m_parrBlock[DELAY_T_CA_CD]->ConnectX(2);
    yDiag = m_parrBlock[DELAY_T_CA_CD]->ConnectY(2) - GRID_STEP;
    x2 = xDiag;
    y2 = yDiag + GRID_STEP;
    pt = new wxPoint[2];
    pt[0] = wxPoint(xDiag, yDiag);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[BUS_WIRE_FROM_DELAY_T_CA_CD_TO_BUS_CA_CD] = new CSCWire(2, pt);

    m_parrBlock[BUS_CA_CD] =
        new CSCCpuBusRed(CSCDpin96PinElectronics::CB_CA_CD, "CA-CD<4:0>", "0x0",
                         CSCBlkLabel::LBL_TOP, xDiag, yDiag,
                         CSCBlock::CONNECT_0, CSCBlock::ROTATE_270);

    x1 = m_parrBlock[MUX_SEL_CB_CD]->ConnectX(1);
    y1 = m_parrBlock[DELAY_T_CA_CD]->ConnectY(1);
    x2 = m_parrBlock[DELAY_T_CA_CD]->ConnectX(1);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_DELAY_T_CA_CD_TO_MUX_SEL_CA_CD] = new CSCWire(2, pt);

    xDiag = x1;
    yDiag = y1;
    m_parrBlock[MUX_SEL_CA_CD] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_1,
                   CSCBlock::ROTATE_180);

    xDiag = m_parrBlock[MUX_SEL_CA_CD]->ConnectX(3);
    yDiag = m_parrBlock[MUX_SEL_CA_CD]->ConnectY(3) + GRID_STEP;
    m_parrBlock[REG_SEL_CA_CD] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_Sel_CA_CD, "Sel-CA-CD", FALSE,
                      CSCBlkLabel::LBL_BOTTOM_CENTER,
                      CSCBlock::BLK_CPU_REG_SEL, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::ROTATE_90);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = y1 - GRID_STEP;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_REG_SEL_CA_CD_TO_MUX_SEL_CA_CD] = new CSCWire(2, pt);

    xDiag = m_parrBlock[DELAY_T_CA_CD]->ConnectX(0) + GRID_STEP;
    yDiag = m_parrBlock[DELAY_T_CA_CD]->ConnectY(0);
    m_parrBlock[INTERSECT_13] = new CSCIntersection(xDiag, yDiag);

    x1 = m_parrBlock[MUX_SEL_CA_CD]->ConnectX(0);
    y1 = m_parrBlock[MUX_SEL_CA_CD]->ConnectY(0);
    x2 = xDiag;
    y2 = y1;
    x3 = x2;
    y3 = yDiag;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_MUX_SEL_CA_CD_TO_INTERSECT_13] = new CSCWire(3, pt);

/////2

    xDiag = m_parrBlock[DELAY_T_CB_FD]->ConnectX(0);
    yDiag = m_parrBlock[MUX_SEL_CA_CD]->ConnectY(2);
    m_parrBlock[DELAY_T_CA_FD] = new CSCDelay(xDiag, yDiag,
                                              CSCBlock::CONNECT_0,
                                              CSCBlock::FLIP_H,
                                              CSCDelay::TOP_BUS);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_CA_CD]->ConnectX(2);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_CA_CD_TO_DELAY_T_CA_FD] = new CSCWire(2, pt);

    xDiag = m_parrBlock[DELAY_T_CA_FD]->ConnectX(2);
    yDiag = m_parrBlock[DELAY_T_CA_FD]->ConnectY(2) - GRID_STEP;
    x2 = xDiag;
    y2 = yDiag + GRID_STEP;
    pt = new wxPoint[2];
    pt[0] = wxPoint(xDiag, yDiag);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[BUS_WIRE_FROM_DELAY_T_CA_FD_TO_BUS_CA_FD] = new CSCWire(2, pt);

    m_parrBlock[BUS_CA_FD] =
        new CSCCpuBusRed(CSCDpin96PinElectronics::CB_CA_FD, "CA-FD<3:0>", "0x0",
                         CSCBlkLabel::LBL_TOP, xDiag, yDiag,
                         CSCBlock::CONNECT_0, CSCBlock::ROTATE_270);

    x1 = m_parrBlock[MUX_SEL_CB_FD]->ConnectX(1);
    y1 = m_parrBlock[DELAY_T_CA_FD]->ConnectY(1);
    x2 = m_parrBlock[DELAY_T_CA_FD]->ConnectX(1);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_DELAY_T_CA_FD_TO_MUX_SEL_CA_FD] = new CSCWire(2, pt);

    xDiag = x1;
    yDiag = y1;
    m_parrBlock[MUX_SEL_CA_FD] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_1,
                   CSCBlock::ROTATE_180);

    xDiag = m_parrBlock[MUX_SEL_CA_FD]->ConnectX(3);
    yDiag = m_parrBlock[MUX_SEL_CA_FD]->ConnectY(3) + GRID_STEP;
    m_parrBlock[REG_SEL_CA_FD] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_Sel_CA_FD, "Sel-CA-FD", FALSE,
                      CSCBlkLabel::LBL_BOTTOM_CENTER,
                      CSCBlock::BLK_CPU_REG_SEL, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::ROTATE_90);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = y1 - GRID_STEP;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_REG_SEL_CA_FD_TO_MUX_SEL_CA_FD] = new CSCWire(2, pt);

    xDiag = m_parrBlock[DELAY_T_CA_FD]->ConnectX(0) + GRID_STEP;
    yDiag = m_parrBlock[DELAY_T_CA_FD]->ConnectY(0);
    m_parrBlock[INTERSECT_14] = new CSCIntersection(xDiag, yDiag);

    x1 = m_parrBlock[MUX_SEL_CA_FD]->ConnectX(0);
    y1 = m_parrBlock[MUX_SEL_CA_FD]->ConnectY(0);
    x2 = xDiag;
    y2 = y1;
    x3 = x2;
    y3 = yDiag;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_MUX_SEL_CA_FD_TO_INTERSECT_14] = new CSCWire(3, pt);

////

    xDiag = m_parrBlock[MUX_SEL_C_BP_0]->ConnectX(0);
    yDiag = m_parrBlock[MUX_SEL_CA_FD]->ConnectY(2);
    m_parrBlock[MUX_SEL_C_BP_1] =
        new CSCMuxClr(CSCSwitch::SWITCHED_OFF, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::ROTATE_180, FALSE);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_CA_FD]->ConnectX(2);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_CA_FD_TO_MUX_SEL_C_BP_1] =
        new CSCWire(2, pt);

    x1 = m_parrBlock[MUX_SEL_C_BP_1]->ConnectX(1);
    y1 = m_parrBlock[MUX_SEL_C_BP_1]->ConnectY(1);
    x2 = x1 + GRID_STEP;
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[COMP_RT_CA]->ConnectY(2);
    x4 = m_parrBlock[COMP_RT_CA]->ConnectX(2);
    y4 = y3;
    pt = new wxPoint[4];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    pt[3] = wxPoint(x4, y4);
    m_parrWire[WIRE_FROM_COMP_RT_CA_TO_MUX_SEL_C_BP_1] = new CSCWire(4, pt);

    x1 = m_parrBlock[MUX_SEL_C_BP_0]->ConnectX(3);
    y1 = m_parrBlock[MUX_SEL_C_BP_0]->ConnectY(3);
    x2 = m_parrBlock[MUX_SEL_C_BP_1]->ConnectX(3);
    y2 = m_parrBlock[MUX_SEL_C_BP_1]->ConnectY(3);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_C_BP_0_TO_MUX_SEL_C_BP_1] =
        new CSCWire(2, pt);

    xDiag = m_parrBlock[DIFF_OUTPUT_B]->ConnectX(0);
    yDiag = m_parrBlock[MUX_SEL_C_BP_1]->ConnectY(2);
    m_parrBlock[DIFF_OUTPUT_A] = new CSCDiffOutput(xDiag, yDiag,
                                                   CSCBlock::CONNECT_0,
                                                   CSCBlock::ROTATE_180);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_C_BP_1]->ConnectX(2);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_SEL_C_BP_1_TO_DIFF_OUTPUT_A] =
        new CSCWire(2, pt);

//
    xDiag = FIRST_X_BLK;
    yDiag = m_parrBlock[DIFF_OUTPUT_A]->ConnectY(3);
    m_parrBlock[PORT_COMP_A_] = new CSCPortClr("COMP_A*",
                                               CSCBlkLabel::LBL_LEFT,
                                               xDiag, yDiag,
                                               CSCBlock::CONNECT_0,
                                               CSCBlock::ORIGIN);

    x1 = m_parrBlock[PORT_COMP_A_]->ConnectX(0);
    y1 = m_parrBlock[PORT_COMP_A_]->ConnectY(0);
    x2 = m_parrBlock[DIFF_OUTPUT_A]->ConnectX(3);
    y2 = m_parrBlock[DIFF_OUTPUT_A]->ConnectY(3);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_PORT_COMP_A__TO_DIFF_OUTPUT_A] = new CSCWire(2, pt);

    xDiag = FIRST_X_BLK;
    yDiag = m_parrBlock[DIFF_OUTPUT_A]->ConnectY(2);
    m_parrBlock[PORT_COMP_A] = new CSCPortClr("COMP_A",
                                              CSCBlkLabel::LBL_LEFT,
                                              xDiag, yDiag,
                                              CSCBlock::CONNECT_0,
                                              CSCBlock::ORIGIN);

    x1 = m_parrBlock[PORT_COMP_A]->ConnectX(0);
    y1 = m_parrBlock[PORT_COMP_A]->ConnectY(0);
    x2 = m_parrBlock[DIFF_OUTPUT_A]->ConnectX(2);
    y2 = m_parrBlock[DIFF_OUTPUT_A]->ConnectY(2);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_PORT_COMP_A_TO_DIFF_OUTPUT_A] = new CSCWire(2, pt);

    x1 = m_parrBlock[DIFF_OUTPUT_B]->ConnectX(4);
    y1 = m_parrBlock[DIFF_OUTPUT_B]->ConnectY(4);
    x2 = m_parrBlock[DIFF_OUTPUT_A]->ConnectX(4);
    y2 = m_parrBlock[DIFF_OUTPUT_A]->ConnectY(4);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[BUS_WIRE_FROM_DIFF_OUTPUT_B_TO_DIFF_OUTPUT_A_0] =
        new CSCWire(2, pt);

    wxCoord x5, y5, x6, y6;

    x1 = m_parrBlock[DIFF_OUTPUT_B]->ConnectX(1);
    y1 = m_parrBlock[DIFF_OUTPUT_B]->ConnectY(1);
    x2 = x1;
    y2 = y1 - GRID_STEP;
    x3 = m_parrBlock[DIFF_OUTPUT_B]->ConnectX(0) + GRID_STEP - 1;
    y3 = y2;
    x4 = x3;
    y4 = m_parrBlock[DIFF_OUTPUT_A]->ConnectY(1) + GRID_STEP;
    x5 = m_parrBlock[DIFF_OUTPUT_A]->ConnectX(1);
    y5 = y4;
    x6 = x5;
    y6 = m_parrBlock[DIFF_OUTPUT_A]->ConnectY(1);
    pt = new wxPoint[6];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    pt[3] = wxPoint(x4, y4);
    pt[4] = wxPoint(x5, y5);
    pt[5] = wxPoint(x6, y6);
    m_parrWire[BUS_WIRE_FROM_DIFF_OUTPUT_B_TO_DIFF_OUTPUT_A_1] =
        new CSCWire(6, pt);

    xDiag = m_parrBlock[DIFF_OUTPUT_B]->ConnectX(4);
    yDiag = m_parrBlock[REG_SEL_C_BP]->ConnectY(0) - GRID_STEP * 2;
    m_parrBlock[BUS_INTERSECT_0] = new CSCIntersection(xDiag, yDiag);

    m_parrBlock[BUS_PORT_VOH] = new CSCPortClr("VOH",
                                               CSCBlkLabel::LBL_LEFT,
                                               FIRST_X_BLK, yDiag,
                                               CSCBlock::CONNECT_0,
                                               CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = FIRST_X_BLK;
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[BUS_WIRE_FROM_BUS_INTERSECT_0_TO_BUS_PORT_VOH] =
        new CSCWire(2, pt);

    xDiag = m_parrBlock[DIFF_OUTPUT_B]->ConnectX(0) + GRID_STEP - 1;
    yDiag = m_parrBlock[REG_SEL_C_BP]->ConnectY(0) + GRID_STEP * 2;
    m_parrBlock[BUS_INTERSECT_1] = new CSCIntersection(xDiag, yDiag);

    m_parrBlock[BUS_PORT_VOL] = new CSCPortClr("VOL",
                                               CSCBlkLabel::LBL_LEFT,
                                               FIRST_X_BLK, yDiag,
                                               CSCBlock::CONNECT_0,
                                               CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = FIRST_X_BLK;
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[BUS_WIRE_FROM_BUS_INTERSECT_1_TO_BUS_PORT_VOL] =
        new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_C_BP_0]->ConnectX(2) - GRID_STEP;
    yDiag = m_parrBlock[MUX_SEL_C_BP_0]->ConnectY(2);
    m_parrBlock[INTERSECT_15] = new CSCIntersection(xDiag, yDiag);

    x1 = m_parrBlock[MUX_SEL_C_BP_0]->ConnectX(2) + GRID_STEP * 2;
    y1 = m_parrBlock[MUX_SEL_C_BP_0]->ConnectY(2) - GRID_STEP * 15;
    x2 = xDiag;
    y2 = y1;
    x3 = x2;
    y3 = yDiag;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_INTERSECT_15_TO_MUX_SEL_C_DIAG] = new CSCWire(3, pt);

    m_parrBlock[MUX_SEL_C_DIAG] = new CSCMux(CSCSwitch::SWITCHED_OFF, x1, y1,
                                             CSCBlock::CONNECT_1,
                                             CSCBlock::ORIGIN, false);

    xDiag = m_parrBlock[MUX_SEL_C_BP_0]->ConnectX(2) - GRID_STEP * 2;
    yDiag = m_parrBlock[MUX_SEL_C_BP_1]->ConnectY(2);
    m_parrBlock[INTERSECT_16] = new CSCIntersection(xDiag, yDiag);

    x1 = m_parrBlock[MUX_SEL_C_DIAG]->ConnectX(0);
    y1 = m_parrBlock[MUX_SEL_C_DIAG]->ConnectY(0);
    x2 = xDiag;
    y2 = y1;
    x3 = x2;
    y3 = yDiag;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_INTERSECT_16_TO_MUX_SEL_C_DIAG] = new CSCWire(3, pt);

    xDiag = m_parrBlock[MUX_SEL_C_DIAG]->ConnectX(3);
    yDiag = m_parrBlock[MUX_SEL_C_DIAG]->ConnectY(3) + GRID_STEP;
    m_parrBlock[REG_SEL_C_DIAG] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_Sel_C_Diag, "Sel-C-Diag", FALSE,
                      CSCBlkLabel::LBL_BOTTOM_CENTER,
                      CSCBlock::BLK_CPU_REG_SEL, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::ROTATE_90);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = y1 - GRID_STEP;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_REG_SEL_C_DIAG_TO_MUX_SEL_C_DIAG] =
        new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_C_BP_0]->ConnectX(2) + GRID_STEP;
    yDiag = m_parrBlock[MUX_SEL_C_BP_0]->ConnectY(2) - GRID_STEP * 7;
    m_parrBlock[TEXT_CB] = new CSCTextBlock("CB", xDiag, yDiag);

    xDiag = m_parrBlock[MUX_SEL_C_BP_0]->ConnectX(2) - GRID_STEP * 5 / 2;
    m_parrBlock[TEXT_CA] = new CSCTextBlock("CA", xDiag, yDiag);

//
    xDiag = m_parrBlock[MUX_SEL_C_DIAG]->ConnectX(2) + GRID_STEP * 8;
    yDiag = m_parrBlock[MUX_SEL_C_DIAG]->ConnectY(2);
    m_parrBlock[AND_RING_EN] = new CSCAnd(xDiag, yDiag,
                                          CSCBlock::CONNECT_0,
                                          CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_C_DIAG]->ConnectX(2);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_AND_RING_EN_TO_MUX_SEL_C_DIAG] = new CSCWire(2, pt);

    xDiag = m_parrBlock[AND_RING_EN]->ConnectX(1) - GRID_STEP;
    yDiag = m_parrBlock[AND_RING_EN]->ConnectY(1);
    m_parrBlock[REG_RING_EN] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_Ring_En, "Ring-En", FALSE,
                      CSCBlkLabel::LBL_BOTTOM_RIGHT,
                      CSCBlock::BLK_CPU_REG_DATA, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[AND_RING_EN]->ConnectX(1);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_REG_RING_EN_TO_AND_RING_EN] = new CSCWire(2, pt);

///////////////

    xDiag = m_parrBlock[AND_RING_EN]->ConnectX(2) + GRID_STEP * 8;
    yDiag = m_parrBlock[AND_RING_EN]->ConnectY(2);
    m_parrBlock[XOR_EDGE_PAR_0] = new CSCXor(xDiag, yDiag,
                                             CSCBlock::CONNECT_0,
                                             CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[AND_RING_EN]->ConnectX(2);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_AND_RING_EN_TO_XOR_EDGE_PAR_0] = new CSCWire(2, pt);

    xDiag = m_parrBlock[XOR_EDGE_PAR_0]->ConnectX(1) - GRID_STEP * 2;
    yDiag = m_parrBlock[XOR_EDGE_PAR_0]->ConnectY(1);
    m_parrBlock[REG_EDGE_PAR] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_Edge_Par, "Edge-Par", FALSE,
                      CSCBlkLabel::LBL_BOTTOM_RIGHT,
                      CSCBlock::BLK_CPU_REG_DATA, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[XOR_EDGE_PAR_0]->ConnectX(1);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_REG_EDGE_PAR_TO_XOR_EDGE_PAR_0] = new CSCWire(2, pt);

    xDiag = m_parrBlock[XOR_EDGE_PAR_0]->ConnectX(2) + GRID_STEP * 3;
    yDiag = m_parrBlock[XOR_EDGE_PAR_0]->ConnectY(2);
    m_parrBlock[ONE_SHOT_0] =
        new CSCOneShotModule(CSCBlkLabel::LBL_BOTTOM_CENTER, xDiag, yDiag,
                             CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[XOR_EDGE_PAR_0]->ConnectX(2);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_XOR_EDGE_PAR_0_TO_ONE_SHOT_0] = new CSCWire(2, pt);

    xDiag = m_parrBlock[ONE_SHOT_0]->ConnectX(1) + GRID_STEP * 10;
    yDiag = m_parrBlock[ONE_SHOT_0]->ConnectY(1);
    m_parrBlock[OR3IN_0] = new CSCOr3In(xDiag, yDiag,
                                        CSCBlock::CONNECT_1,
                                        CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[ONE_SHOT_0]->ConnectX(1);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_OR3IN_0_TO_ONE_SHOT_0] = new CSCWire(2, pt);

//
    xDiag = m_parrBlock[OR3IN_0]->ConnectX(2) - GRID_STEP;
    yDiag = m_parrBlock[OR3IN_0]->ConnectY(2);
    m_parrBlock[REG_CPU_PULSE] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_CPU_Pulse, "CPU-Pulse", FALSE,
                      CSCBlkLabel::LBL_LEFT_CENTER,
                      CSCBlock::BLK_CPU_REG_DATA, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[OR3IN_0]->ConnectX(2);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_OR3IN_0_TO_REG_CPU_PULSE] = new CSCWire(2, pt);

//
    xDiag = m_parrBlock[OR3IN_0]->ConnectX(0) - GRID_STEP * 3;
    yDiag = m_parrBlock[OR3IN_0]->ConnectY(0) - GRID_STEP * 2;
    m_parrBlock[AND_EN_SV] = new CSCAnd(xDiag, yDiag,
                                        CSCBlock::CONNECT_2,
                                        CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1 + GRID_STEP;
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[OR3IN_0]->ConnectY(0);
    x4 = m_parrBlock[OR3IN_0]->ConnectX(0);
    y4 = y3;
    pt = new wxPoint[4];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    pt[3] = wxPoint(x4, y4);
    m_parrWire[WIRE_FROM_AND_EN_SV_TO_OR3IN_0] = new CSCWire(4, pt);

    xDiag = m_parrBlock[AND_EN_SV]->ConnectX(1) - GRID_STEP;
    yDiag = m_parrBlock[AND_EN_SV]->ConnectY(1);
    m_parrBlock[REG_EN_SV] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_En_Sv, "En-SV", FALSE,
                      CSCBlkLabel::LBL_LEFT_CENTER,
                      CSCBlock::BLK_CPU_REG_DATA, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[AND_EN_SV]->ConnectX(1);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_REG_EN_SV_TO_AND_EN_SV] = new CSCWire(2, pt);

    x1 = m_parrBlock[AND_EN_SV]->ConnectX(0);
    y1 = m_parrBlock[AND_EN_SV]->ConnectY(0);
    x2 = x1 - GRID_STEP * 9;
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_AND_EN_SV_TO_TEXT_RING_TRIG] = new CSCWire(2, pt);

    m_parrBlock[EXT_SIGNAL_RING_TRIG] =
        new CSCExternalSignal("Ring-Trig", x2, y2, CSCBlock::CONNECT_0,
                              CSCBlock::ORIGIN);

    xDiag = m_parrBlock[OR3IN_0]->ConnectX(3) + GRID_STEP * 4;
    yDiag = m_parrBlock[OR3IN_0]->ConnectY(3) + GRID_STEP * 2;
    m_parrBlock[XOR_RING] = new CSCXor(xDiag, yDiag,
                                       CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1 - GRID_STEP * 2;
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[OR3IN_0]->ConnectY(3);
    x4 = m_parrBlock[OR3IN_0]->ConnectX(3);
    y4 = y3;
    pt = new wxPoint[4];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    pt[3] = wxPoint(x4, y4);
    m_parrWire[WIRE_FROM_OR3IN_0_TO_XOR_RING] = new CSCWire(4, pt);

    xDiag = m_parrBlock[REG_EDGE_PAR]->ConnectX(0) + GRID_STEP;
    yDiag = m_parrBlock[REG_EDGE_PAR]->ConnectY(0);
    m_parrBlock[INTERSECT_17] = new CSCIntersection(xDiag, yDiag);

    x1 = m_parrBlock[XOR_RING]->ConnectX(1);
    y1 = m_parrBlock[XOR_RING]->ConnectY(1);
    x2 = xDiag;
    y2 = y1;
    x3 = x2;
    y3 = yDiag;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_INTERSECT_17_TO_XOR_RING] = new CSCWire(3, pt);

    ////
    x1 = m_parrBlock[XOR_RING]->ConnectX(2);
    y1 = m_parrBlock[XOR_RING]->ConnectY(2);
    x2 = x1 + GRID_STEP * 4;
// x2 = x1 + GRID_STEP*5;
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_XOR_RING_TO_TEXT_RING] = new CSCWire(2, pt);

    m_parrBlock[EXT_SIGNAL_RING] =
        new CSCExternalSignal("Ring", x2, y2, CSCBlock::CONNECT_0,
                              CSCBlock::ROTATE_180);

    ////

    ///////////////////////////////////////////////////////////
    DataFromHw();
}

#else

void
CSCPateComparatorDoc::CreateBlocks()
{
}

#endif

void
CSCPateComparatorDoc::SetCpuRegBlkState(CSCCpuReg * pCR, bool bState)
{
    pCR->SetState(bState);

    switch (pCR->CircuitId()) {
     case CSCDpin96PinElectronics::CR_Sel_CB_FD:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateComparatorDoc::
                                          MUX_SEL_CB_FD);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }

     case CSCDpin96PinElectronics::CR_Sel_CB_CD:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateComparatorDoc::
                                          MUX_SEL_CB_CD);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }

     case CSCDpin96PinElectronics::CR_Sel_CB_FFEA:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateComparatorDoc::
                                          MUX_SEL_CB_FFEA);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }

     case CSCDpin96PinElectronics::CR_Sel_CA_FD:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateComparatorDoc::
                                          MUX_SEL_CA_FD);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }

     case CSCDpin96PinElectronics::CR_Sel_CA_CD:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateComparatorDoc::
                                          MUX_SEL_CA_CD);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }

     case CSCDpin96PinElectronics::CR_Sel_CA_FFEA:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateComparatorDoc::
                                          MUX_SEL_CA_FFEA);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }

     case CSCDpin96PinElectronics::CR_Sel_C_BP:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateComparatorDoc::
                                          MUX_SEL_C_BP_0);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             pChild =
                 (CSCMux *) GetArrayBlock(CSCPateComparatorDoc::
                                          MUX_SEL_C_BP_1);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }

     case CSCDpin96PinElectronics::CR_Sel_Ch_Mux:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateComparatorDoc::
                                          MUX_SEL_CH_MUX_0);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             pChild =
                 (CSCMux *) GetArrayBlock(CSCPateComparatorDoc::
                                          MUX_SEL_CH_MUX_1);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }

     case CSCDpin96PinElectronics::CR_Sel_MU_A:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateComparatorDoc::MUX_SEL_MU_A);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }

     case CSCDpin96PinElectronics::CR_Sel_MU_B:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateComparatorDoc::MUX_SEL_MU_B);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }

     case CSCDpin96PinElectronics::CR_Sel_CPU_C:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateComparatorDoc::MUX_CPU_CA);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             pChild =
                 (CSCMux *) GetArrayBlock(CSCPateComparatorDoc::MUX_CPU_CB);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }

     case CSCDpin96PinElectronics::CR_Sel_C_Diag:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateComparatorDoc::
                                          MUX_SEL_C_DIAG);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
    }
}

void
CSCPateComparatorDoc::DataToHw()
{
    CSCBringupFrame *pMainFrame = GetMainFrame();
    int i;
    bool bCpuRegs[CSCDpin96PateComparator::COPM_CPU_REGISTERS];
    unsigned int uiDacs[CSCDpin96PateComparator::COPM_DACS];
    unsigned int uiBusData[CSCDpin96PateComparator::COPM_CPU_BUSES];

    for (i = DAC_CVA; i <= DAC_CVB_PPMU; i++)
        uiDacs[i - DAC_CVA] = ((CSCDac *) (m_parrBlock[i]))->GetIntValue();

    for (i = REG_SEL_MU_A; i <= REG_CPU_PULSE; i++) {
        bCpuRegs[i - REG_SEL_MU_A] =
            ((bool) ((CSCCpuReg *) m_parrBlock[i])->GetState());
    }


    for (i = BUS_CA_FD; i <= BUS_CB_FFEA; i++)
        uiBusData[i - BUS_CA_FD] =
            ((CSCCpuBusBlue *) (m_parrBlock[i]))->GetIntValue();

    //CSCBuCommon::Str2Uint(uiData, ((CSCCpuBusBlue*)(m_parrBlock[i]))->GetBlockDataStr());

    pMainFrame->EnableDebug(false);
    ((CSCDpin96PateComparator *) GetDpin96Pate())->ToHW(uiDacs, bCpuRegs,
                                                        uiBusData);
    pMainFrame->EnableDebug(true);
}

void
CSCPateComparatorDoc::DataFromHw()
{
    unsigned int uiDacDataArr[CSCDpin96PateComparator::COPM_DACS];
    memset(uiDacDataArr, 0, CSCDpin96PateComparator::COPM_DACS * sizeof(int));

    unsigned int uiBusData[CSCDpin96PateComparator::COPM_CPU_BUSES];
    memset(uiBusData, 0,
           CSCDpin96PateComparator::COPM_CPU_BUSES * sizeof(int));

    bool bCrData[CSCDpin96PateComparator::COPM_CPU_REGISTERS];

    memset(bCrData, 0,
           CSCDpin96PateComparator::COPM_CPU_REGISTERS * sizeof(bool));
    int i;

    CSCBringupFrame *pMainFrame = GetMainFrame();
    CSCDiagramView *pPateDriverView = (CSCDiagramView *) GetFirstView();
    wxClientDC dc(pPateDriverView->Drawing());

    dc.SetFont(pPateDriverView->GetFont());

    pMainFrame->EnableDebug(false);
    ((CSCDpin96PateComparator *) GetDpin96Pate())->FromHW(uiDacDataArr,
                                                          bCrData, uiBusData);
    pMainFrame->EnableDebug(true);


    for (i = DAC_CVA; i <= DAC_CVB_PPMU; i++) {
        CSCDac *pDac = (CSCDac *) m_parrBlock[i];
        unsigned int uiVal = uiDacDataArr[i - DAC_CVA];

        pDac->SetIntValue(uiVal,
                          m_pPE->DacValToStr((CSCDpin96PinElectronics::EDac) pDac->CircuitId(),uiVal, GetMainFrame()->GetReadDataRadix()), 
						  &dc);
    }

    for (i = REG_SEL_MU_A; i <= REG_CPU_PULSE; i++) {
        if (i == REG_CPU_PULSE)
            continue;

        SetCpuRegBlkState(((CSCCpuReg *) m_parrBlock[i]),
                          bCrData[i - REG_SEL_MU_A]);
    }

    for (i = REG_RT_CA; i <= REG_PPMU_CB; i++)
        ((CSCTextBlock *) m_parrBlock[i])->
            SetString(bCrData[i - REG_SEL_MU_A] ? "1" : "0");


    CSCBuCommon::EDataRadix radix = pMainFrame->GetReadDataRadix();
    if (radix == CSCBuCommon::DATA_FLOAT)
        radix = CSCBuCommon::DATA_HEX;

    for (i = BUS_CA_FD; i <= BUS_CB_FFEA; i++) {
        CSCCpuBusBlue *pCpuBus = (CSCCpuBusBlue *) m_parrBlock[i];
        unsigned int uiVal = uiBusData[i - BUS_CA_FD];

        pCpuBus->SetIntValue(uiVal, CSCBuCommon::Uint2Str(uiVal, radix), &dc);
    }
    pPateDriverView->Drawing()->Refresh();
}
