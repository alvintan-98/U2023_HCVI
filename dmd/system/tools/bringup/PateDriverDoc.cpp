// PateDriverDoc.cpp: implementation of the CSCPateDriverDoc class.
//
//////////////////////////////////////////////////////////////////////

#ifdef BU_WXWIN_2_8
#include <wx/dcclient.h>
#endif

#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"
#include "PateDriverDoc.h"
#include "PateDriverView.h"
#include "DcElement.h"
#include <wx/gdicmn.h>
#include "Block.h"
#include "wx/string.h"

//////////////////////////////////////////////////////////////////////
//    CSCPateDriverDoc
//////////////////////////////////////////////////////////////////////

IMPLEMENT_DYNAMIC_CLASS(CSCPateDriverDoc, CSCPateDoc)

    CSCPateDriverDoc::CSCPateDriverDoc()
{
}

CSCPateDriverDoc::CSCPateDriverDoc(CSCInstDpin96 * pInstDpin96, int iPin):
CSCPateDoc(pInstDpin96, iPin)
{
    m_pPate = new CSCDpin96PateDriver(pInstDpin96, m_iPin, m_pPE, this);
}

CSCPateDriverDoc::~CSCPateDriverDoc()
{
    ClearDiagram();
}

#include <algorithm>
#include <functional>
using namespace std;

void
CSCPateDriverDoc::Draw(wxDC * pDc)
{
#ifndef BLOCK_TEST

    assert(pDc);
    CSCDcElement::SetDC((CSCDC *) pDc);
    wxPen pen = pDc->GetPen();
    int i;

    pen.SetColour(wxColour(*wxRED));
    pDc->SetPen(pen);

    for (i = 0; i <= BUS_WIRES_START; i++) {
        m_parrWire[i]->Draw();
    }

    wxBrush CurrBrush(pDc->GetBrush());

    pDc->SetBrush(wxBrush(*wxRED, wxSOLID));

    //Intersections
    for (i = INTERSECT_START + 1; i < BlockCount(); i++) {
        m_parrBlock[i]->Draw();
    }

    pDc->SetBrush(CurrBrush);

    pDc->SetPen(wxPen(*wxBLUE, 3, wxSOLID));
    for (i = BUS_WIRES_START + 1; i < WireCount(); i++) {
        m_parrWire[i]->Draw();  //Bus Wires
    }

    pen.SetColour(wxColour(*wxBLACK));
    pDc->SetPen(pen);

    for (i = 0; i <= INTERSECT_START; i++) {
        m_parrBlock[i]->Draw();
    }

#endif
}

#define GRID_STEP CONNECTION_STEP

#define FIRST_X_BLK GRID_STEP*6
#define FIRST_Y_BLK GRID_STEP*4

#define LAST_POINT_IN_VIEW_Y GRID_STEP*55

#ifndef BLOCK_TEST
void
CSCPateDriverDoc::CreateBlocks()
{
    CSCBlock::setBlockScale(1.0);       //2.0

    m_parrBlock = new CSCBlock *[BLOCKS];
    m_parrWire = new CSCWire *[WIRES];

    wxCoord xDiag = FIRST_X_BLK;
    wxCoord yDiag = FIRST_Y_BLK;

    wxPoint *pt;

    int iWr = -1;
    wxCoord x1, y1, x2, y2, x3, y3, x4, y4;

    m_parrBlock[PORT_DATA] = new CSCPortClr("DATA",
                                            CSCBlkLabel::LBL_LEFT,
                                            xDiag, yDiag,
                                            CSCBlock::CONNECT_0,
                                            CSCBlock::ORIGIN);

    xDiag = m_parrBlock[PORT_DATA]->ConnectX(0) + GRID_STEP * 3;
    yDiag = m_parrBlock[PORT_DATA]->ConnectY(0) + GRID_STEP * 2;
    m_parrBlock[ON_CHIP_TERM_1] =
        new CSCOnChipTerm(xDiag, yDiag, CSCBlock::CONNECT_2);

    x1 = m_parrBlock[ON_CHIP_TERM_1]->ConnectX(2);      // from ON_CHIP_TERM_1 to intersect0
    y1 = m_parrBlock[ON_CHIP_TERM_1]->ConnectY(2);
    y2 = y1 - GRID_STEP * 2;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x1, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    m_parrBlock[INTERSECT_0] = new CSCIntersection(x1, y2);

    x1 = m_parrBlock[ON_CHIP_TERM_1]->ConnectX(1);      // from ON_CHIP_TERM_1 to intersect1
    y1 = m_parrBlock[ON_CHIP_TERM_1]->ConnectY(1);
    y2 = y1 + GRID_STEP * 2;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x1, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    m_parrBlock[INTERSECT_1] = new CSCIntersection(x1, y2);

    xDiag = m_parrBlock[ON_CHIP_TERM_1]->ConnectX(2) + GRID_STEP * 3;
    yDiag =
        m_parrBlock[ON_CHIP_TERM_1]->ConnectY(2) +
        CSCBlock::Unit(CSCBlock::getFootLength());
    m_parrBlock[COMP_Z_1] =
        new CSCComparator(xDiag, yDiag, CSCBlock::CONNECT_0,
                          CSCBlock::ORIGIN);

    xDiag = m_parrBlock[PORT_DATA]->ConnectX(0);
    yDiag = m_parrBlock[ON_CHIP_TERM_1]->ConnectY(1) + GRID_STEP * 2;
    m_parrBlock[PORT_DATA_] = new CSCPortClr("DATA*",
                                             CSCBlkLabel::LBL_LEFT,
                                             xDiag, yDiag,
                                             CSCBlock::CONNECT_0,
                                             CSCBlock::ORIGIN);

    xDiag = m_parrBlock[ON_CHIP_TERM_1]->ConnectX(0);
    yDiag = m_parrBlock[ON_CHIP_TERM_1]->ConnectY(0);
    m_parrBlock[BUS_DZ] = new CSCCpuBusBlue(CSCDpin96PinElectronics::CB_DZ, "DZ<1:0>",
                                            "0x0",
                                            CSCBlkLabel::LBL_LEFT,
                                            xDiag,
                                            yDiag,
                                            CSCBlock::CONNECT_0,
                                            CSCBlock::ORIGIN);

/* xDiag = m_parrBlock[ON_CHIP_TERM_1]->ConnectX(0) - GRID_STEP;
   yDiag = m_parrBlock[ON_CHIP_TERM_1]->ConnectY(0);
   m_parrBlock[REG_DZ] = new CSCCpuReg( 0, "DZ<1:0>", FALSE,  
      CSCBlkLabel::LBL_LEFT,
      CSCBlock::BLK_CPU_REG_SEL,
      xDiag, yDiag,
      CSCBlock::CONNECT_0,
      CSCBlock::ORIGIN);

   x1 = xDiag; //from REG_DZ to ON_CHIP_TERM_1
   y1 = yDiag;
   x2 = x1 + GRID_STEP;
   pt = new wxPoint [2];
   pt[0] = wxPoint(x1,y1);
   pt[1] = wxPoint(x2,y1);
   m_parrWire[++iWr] = new CSCWire(2, pt);*/

    x1 = m_parrBlock[PORT_DATA]->ConnectX(0);   // from PORT_DATA to COMP_Z_1
    y1 = m_parrBlock[PORT_DATA]->ConnectY(0);
    x2 = m_parrBlock[COMP_Z_1]->ConnectX(0) - GRID_STEP;
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[COMP_Z_1]->ConnectY(0);
    x4 = m_parrBlock[COMP_Z_1]->ConnectX(0);
    y4 = y3;
    pt = new wxPoint[4];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    pt[3] = wxPoint(x4, y4);
    m_parrWire[++iWr] = new CSCWire(4, pt);

    x1 = m_parrBlock[PORT_DATA_]->ConnectX(0);  // from PORT_DATA_ to COMP_Z_1
    y1 = m_parrBlock[PORT_DATA_]->ConnectY(0);
    x2 = m_parrBlock[COMP_Z_1]->ConnectX(1) - GRID_STEP;
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[COMP_Z_1]->ConnectY(1);
    x4 = m_parrBlock[COMP_Z_1]->ConnectX(1);
    y4 = y3;
    pt = new wxPoint[4];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    pt[3] = wxPoint(x4, y4);
    m_parrWire[++iWr] = new CSCWire(4, pt);

    xDiag = m_parrBlock[COMP_Z_1]->ConnectX(2) + GRID_STEP * 5;
    yDiag = m_parrBlock[COMP_Z_1]->ConnectY(2);
    m_parrBlock[MUX_SEL_D] = new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag,
                                        CSCBlock::CONNECT_0,
                                        CSCBlock::ORIGIN);

    x2 = m_parrBlock[COMP_Z_1]->ConnectX(2);
    pt = new wxPoint[2];
    pt[0] = wxPoint(xDiag, yDiag);
    pt[1] = wxPoint(x2, yDiag);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    x1 = xDiag - GRID_STEP * 4;
    m_parrBlock[INTERSECT_2] = new CSCIntersection(x1, yDiag);

    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, yDiag);
    pt[1] = wxPoint(x1, LAST_POINT_IN_VIEW_Y);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    x1 = m_parrBlock[MUX_SEL_D]->ConnectX(1);
    y1 = m_parrBlock[MUX_SEL_D]->ConnectY(1);
    x2 = x1 - GRID_STEP * 3;
    y2 = y1;
    x3 = x2;
    y3 = LAST_POINT_IN_VIEW_Y;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[++iWr] = new CSCWire(3, pt);

    x1 = x2 = m_parrBlock[MUX_SEL_D]->ConnectX(3);
    y1 = m_parrBlock[MUX_SEL_D]->ConnectY(3);
    y2 = y1 - GRID_STEP;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = x2;
    yDiag = y2;
    m_parrBlock[REG_SEL_D] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_SEL_D, "Sel-D", FALSE,
                      CSCBlkLabel::LBL_TOP, CSCBlock::BLK_CPU_REG_SEL, xDiag,
                      yDiag, CSCBlock::CONNECT_0, CSCBlock::ROTATE_270);

    xDiag = m_parrBlock[MUX_SEL_D]->ConnectX(2) + GRID_STEP * 2;
    yDiag = m_parrBlock[MUX_SEL_D]->ConnectY(2);
    m_parrBlock[MUX_HOLD_D] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_0,
                   CSCBlock::ORIGIN);

    x1 = m_parrBlock[MUX_SEL_D]->ConnectX(2);
    y1 = yDiag;
    x2 = xDiag;
    y2 = yDiag;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    x1 = m_parrBlock[MUX_HOLD_D]->ConnectX(3);
    y1 = m_parrBlock[MUX_HOLD_D]->ConnectY(3);
    x2 = x1;
    y2 = y1 - GRID_STEP;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = x2;
    yDiag = y2;
    m_parrBlock[REG_HOLD_D] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_HOLD_D, "Hold-D", FALSE,
                      CSCBlkLabel::LBL_TOP, CSCBlock::BLK_CPU_REG_SEL, xDiag,
                      yDiag, CSCBlock::CONNECT_0, CSCBlock::ROTATE_270);

    xDiag = m_parrBlock[MUX_HOLD_D]->ConnectX(2) + GRID_STEP * 3;
    yDiag = m_parrBlock[MUX_HOLD_D]->ConnectY(1) + GRID_STEP * 2;;
    m_parrBlock[MUX_D_DIAG] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_0,
                   CSCBlock::ORIGIN);

    xDiag = m_parrBlock[MUX_D_DIAG]->ConnectX(0) - GRID_STEP * 2;
    yDiag = m_parrBlock[MUX_D_DIAG]->ConnectY(0);
    m_parrBlock[INTERSECT_3] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[MUX_HOLD_D]->ConnectY(2);
    x3 = m_parrBlock[MUX_HOLD_D]->ConnectX(2);
    y3 = y2;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[++iWr] = new CSCWire(3, pt);

    xDiag = m_parrBlock[MUX_HOLD_D]->ConnectX(1);       //from mux_hold_d to mux_d_diag
    yDiag = m_parrBlock[MUX_HOLD_D]->ConnectY(1);
    x1 = xDiag - GRID_STEP;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[MUX_D_DIAG]->ConnectY(0);
    x3 = m_parrBlock[MUX_D_DIAG]->ConnectX(0);
    y3 = y2;
    pt = new wxPoint[4];
    pt[0] = wxPoint(xDiag, yDiag);
    pt[1] = wxPoint(x1, y1);
    pt[2] = wxPoint(x2, y2);
    pt[3] = wxPoint(x3, y3);
    m_parrWire[++iWr] = new CSCWire(4, pt);

    x1 = m_parrBlock[MUX_D_DIAG]->ConnectX(3);  //from mux_d_diag to reg_d_diag
    y1 = m_parrBlock[MUX_D_DIAG]->ConnectY(3);
    x2 = x1;
    y2 = y1 - GRID_STEP;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = x2;
    yDiag = y2;
    m_parrBlock[REG_D_DIAG] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_D_DIAG, "D-Diag", FALSE,
                      CSCBlkLabel::LBL_TOP, CSCBlock::BLK_CPU_REG_SEL, xDiag,
                      yDiag, CSCBlock::CONNECT_0, CSCBlock::ROTATE_270);

    xDiag = m_parrBlock[MUX_D_DIAG]->ConnectX(1) - GRID_STEP;
    yDiag = m_parrBlock[MUX_D_DIAG]->ConnectY(1);
    m_parrBlock[INTERSECT_4] = new CSCIntersection(xDiag, yDiag);

    x1 = m_parrBlock[MUX_D_DIAG]->ConnectX(1);  //to text ring
    y1 = m_parrBlock[MUX_D_DIAG]->ConnectY(1);
    x2 = m_parrBlock[MUX_SEL_D]->ConnectX(2);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y1);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    m_parrBlock[EXT_SIGNAL_RING] =
        new CSCExternalSignal("Ring", x2, y1, CSCBlock::CONNECT_0,
                              CSCBlock::ORIGIN);

///////////////////////////////////////////////////////////0

    xDiag = m_parrBlock[MUX_D_DIAG]->ConnectX(2) + GRID_STEP * 6;
    yDiag = m_parrBlock[MUX_D_DIAG]->ConnectY(2);
    m_parrBlock[MUX_SEL_D_FFEA] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_0,
                   CSCBlock::FLIP_V);

    x1 = m_parrBlock[MUX_D_DIAG]->ConnectX(2);  //from MUX_D_DIAG to MUX_SEL_D_FFEA
    y1 = m_parrBlock[MUX_D_DIAG]->ConnectY(2);
    x2 = xDiag;
    y2 = yDiag;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_D_DIAG]->ConnectX(2) + GRID_STEP;
    yDiag = m_parrBlock[MUX_D_DIAG]->ConnectY(2);
    m_parrBlock[INTERSECT_5] = new CSCIntersection(xDiag, yDiag);

    xDiag = m_parrBlock[MUX_SEL_D_FFEA]->ConnectX(1) - GRID_STEP;
    yDiag = m_parrBlock[MUX_SEL_D_FFEA]->ConnectY(1);
    m_parrBlock[DELAY_T_D_FFEA] = new CSCDelay(xDiag, yDiag,
                                               CSCBlock::CONNECT_1,
                                               CSCBlock::ORIGIN,
                                               CSCDelay::TOP_BUS);

    xDiag = m_parrBlock[DELAY_T_D_FFEA]->ConnectX(2);
    yDiag = m_parrBlock[DELAY_T_D_FFEA]->ConnectY(2) - GRID_STEP;
    x2 = xDiag;
    y2 = yDiag + GRID_STEP;
    pt = new wxPoint[2];
    pt[0] = wxPoint(xDiag, yDiag);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[BUS_WIRE_0] = new CSCWire(2, pt);

    m_parrBlock[BUS_D_FFEA] =
        new CSCCpuBusRed(CSCDpin96PinElectronics::CB_D_FFEA, "D-FFEA<3:0>", "0x0",
                         CSCBlkLabel::LBL_TOP_LEFT, xDiag, yDiag,
                         CSCBlock::CONNECT_0, CSCBlock::ROTATE_270);

    x1 = m_parrBlock[MUX_D_DIAG]->ConnectX(2) + GRID_STEP;      //from INTERSECT_5 to DELAY_T_D_FFEA
    y1 = m_parrBlock[MUX_D_DIAG]->ConnectY(2);
    x2 = x1;
    y2 = m_parrBlock[DELAY_T_D_FFEA]->ConnectY(0);
    x3 = m_parrBlock[DELAY_T_D_FFEA]->ConnectX(0);
    y3 = y2;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[++iWr] = new CSCWire(3, pt);

    x1 = m_parrBlock[DELAY_T_D_FFEA]->ConnectX(1);      //from MUX_SEL_D_FFEA to DELAY_T_D_FFEA
    y1 = m_parrBlock[DELAY_T_D_FFEA]->ConnectY(1);
    x2 = m_parrBlock[MUX_SEL_D_FFEA]->ConnectX(1);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    x1 = m_parrBlock[MUX_SEL_D_FFEA]->ConnectX(3);
    y1 = m_parrBlock[MUX_SEL_D_FFEA]->ConnectY(3);
    x2 = x1;
    y2 = y1 + GRID_STEP;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = x2;
    yDiag = y2;
    m_parrBlock[REG_SEL_D_FFEA] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_SEL_D_FFEA, "Sel-D-FFEA", FALSE,
                      CSCBlkLabel::LBL_LEFT_BOTTOM, CSCBlock::BLK_CPU_REG_SEL,
                      xDiag, yDiag, CSCBlock::CONNECT_0, CSCBlock::ROTATE_90);
//////////////////////////////////////////////////1
    xDiag = m_parrBlock[MUX_SEL_D_FFEA]->ConnectX(2) + GRID_STEP * 2;
    yDiag = m_parrBlock[MUX_SEL_D_FFEA]->ConnectY(2);
    m_parrBlock[DELAY_T_D_CFEA] = new CSCDelay(xDiag, yDiag,
                                               CSCBlock::CONNECT_0,
                                               CSCBlock::ORIGIN,
                                               CSCDelay::TOP_BUS);

    x1 = m_parrBlock[MUX_SEL_D_FFEA]->ConnectX(2);
    y1 = m_parrBlock[MUX_SEL_D_FFEA]->ConnectY(2);
    x2 = xDiag;
    y2 = yDiag;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);


    xDiag = m_parrBlock[DELAY_T_D_CFEA]->ConnectX(2);
    yDiag = m_parrBlock[DELAY_T_D_CFEA]->ConnectY(2) - GRID_STEP;
    x2 = xDiag;
    y2 = yDiag + GRID_STEP;
    pt = new wxPoint[2];
    pt[0] = wxPoint(xDiag, yDiag);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[BUS_WIRE_1] = new CSCWire(2, pt);

    m_parrBlock[BUS_D_CFEA] =
        new CSCCpuBusRed(CSCDpin96PinElectronics::CB_D_CFEA, "D-CFEA<3:0>", "0x0",
                         CSCBlkLabel::LBL_TOP_LEFT, xDiag, yDiag,
                         CSCBlock::CONNECT_0, CSCBlock::ROTATE_270);

    xDiag = m_parrBlock[DELAY_T_D_CFEA]->ConnectX(1) + GRID_STEP;
    yDiag = m_parrBlock[DELAY_T_D_CFEA]->ConnectY(1);
    m_parrBlock[MUX_SEL_D_CFEA] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_1,
                   CSCBlock::FLIP_V);

    xDiag = m_parrBlock[MUX_SEL_D_FFEA]->ConnectX(2) + GRID_STEP;
    yDiag = m_parrBlock[MUX_SEL_D_FFEA]->ConnectY(2);
    m_parrBlock[INTERSECT_6] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[MUX_SEL_D_CFEA]->ConnectY(0);
    x3 = m_parrBlock[MUX_SEL_D_CFEA]->ConnectX(0);
    y3 = y2;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[++iWr] = new CSCWire(3, pt);

    x1 = m_parrBlock[DELAY_T_D_CFEA]->ConnectX(1);
    y1 = m_parrBlock[DELAY_T_D_CFEA]->ConnectY(1);
    x2 = x1 + GRID_STEP;
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    x1 = m_parrBlock[MUX_SEL_D_CFEA]->ConnectX(3);
    y1 = m_parrBlock[MUX_SEL_D_CFEA]->ConnectY(3);
    x2 = x1;
    y2 = y1 + GRID_STEP;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = x2;
    yDiag = y2;
    m_parrBlock[REG_SEL_D_CFEA] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_SEL_D_CFEA, "Sel-D-CFEA", FALSE,
                      CSCBlkLabel::LBL_LEFT_BOTTOM, CSCBlock::BLK_CPU_REG_SEL,
                      xDiag, yDiag, CSCBlock::CONNECT_0, CSCBlock::ROTATE_90);
//////////////////////////////////////////////////2
    xDiag = m_parrBlock[MUX_SEL_D_CFEA]->ConnectX(2) + GRID_STEP * 2;
    yDiag = m_parrBlock[MUX_SEL_D_CFEA]->ConnectY(2);
    m_parrBlock[DELAY_T_D_FD] = new CSCDelay(xDiag, yDiag,
                                             CSCBlock::CONNECT_0,
                                             CSCBlock::ORIGIN,
                                             CSCDelay::TOP_BUS);

    x1 = m_parrBlock[MUX_SEL_D_CFEA]->ConnectX(2);
    y1 = m_parrBlock[MUX_SEL_D_CFEA]->ConnectY(2);
    x2 = xDiag;
    y2 = yDiag;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);


    xDiag = m_parrBlock[DELAY_T_D_FD]->ConnectX(2);
    yDiag = m_parrBlock[DELAY_T_D_FD]->ConnectY(2) - GRID_STEP;
    x2 = xDiag;
    y2 = yDiag + GRID_STEP;
    pt = new wxPoint[2];
    pt[0] = wxPoint(xDiag, yDiag);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[BUS_WIRE_2] = new CSCWire(2, pt);

    m_parrBlock[BUS_D_FD] =
        new CSCCpuBusRed(CSCDpin96PinElectronics::CB_D_FD, "D-FD<3:0>", "0x0",
                         CSCBlkLabel::LBL_TOP_LEFT, xDiag, yDiag,
                         CSCBlock::CONNECT_0, CSCBlock::ROTATE_270);

    xDiag = m_parrBlock[DELAY_T_D_FD]->ConnectX(1) + GRID_STEP;
    yDiag = m_parrBlock[DELAY_T_D_FD]->ConnectY(1);
    m_parrBlock[MUX_SEL_D_FD] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_1,
                   CSCBlock::FLIP_V);

    xDiag = m_parrBlock[MUX_SEL_D_CFEA]->ConnectX(2) + GRID_STEP;
    yDiag = m_parrBlock[MUX_SEL_D_CFEA]->ConnectY(2);
    m_parrBlock[INTERSECT_7] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[MUX_SEL_D_FD]->ConnectY(0);
    x3 = m_parrBlock[MUX_SEL_D_FD]->ConnectX(0);
    y3 = y2;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[++iWr] = new CSCWire(3, pt);

    x1 = m_parrBlock[DELAY_T_D_FD]->ConnectX(1);
    y1 = m_parrBlock[DELAY_T_D_FD]->ConnectY(1);
    x2 = x1 + GRID_STEP;
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    x1 = m_parrBlock[MUX_SEL_D_FD]->ConnectX(3);
    y1 = m_parrBlock[MUX_SEL_D_FD]->ConnectY(3);
    x2 = x1;
    y2 = y1 + GRID_STEP;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = x2;
    yDiag = y2;
    m_parrBlock[REG_SEL_D_FD] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_SEL_D_FD, "Sel-D-FD", FALSE,
                      CSCBlkLabel::LBL_LEFT_BOTTOM, CSCBlock::BLK_CPU_REG_SEL,
                      xDiag, yDiag, CSCBlock::CONNECT_0, CSCBlock::ROTATE_90);
//////////////////////////////////////////////////3

    xDiag = m_parrBlock[MUX_SEL_D_FD]->ConnectX(2) + GRID_STEP * 2;
    yDiag = m_parrBlock[MUX_SEL_D_FD]->ConnectY(2);
    m_parrBlock[DELAY_T_D_CD] = new CSCDelay(xDiag, yDiag,
                                             CSCBlock::CONNECT_0,
                                             CSCBlock::ORIGIN,
                                             CSCDelay::TOP_BUS);

    x1 = m_parrBlock[MUX_SEL_D_FD]->ConnectX(2);
    y1 = m_parrBlock[MUX_SEL_D_FD]->ConnectY(2);
    x2 = xDiag;
    y2 = yDiag;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);


    xDiag = m_parrBlock[DELAY_T_D_CD]->ConnectX(2);
    yDiag = m_parrBlock[DELAY_T_D_CD]->ConnectY(2) - GRID_STEP;
    x2 = xDiag;
    y2 = yDiag + GRID_STEP;
    pt = new wxPoint[2];
    pt[0] = wxPoint(xDiag, yDiag);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[BUS_WIRE_3] = new CSCWire(2, pt);

    m_parrBlock[BUS_D_CD] =
        new CSCCpuBusRed(CSCDpin96PinElectronics::CB_D_CD, "D-CD<4:0>", "0x0",
                         CSCBlkLabel::LBL_TOP_LEFT, xDiag, yDiag,
                         CSCBlock::CONNECT_0, CSCBlock::ROTATE_270);

    xDiag = m_parrBlock[DELAY_T_D_CD]->ConnectX(1) + GRID_STEP;
    yDiag = m_parrBlock[DELAY_T_D_CD]->ConnectY(1);
    m_parrBlock[MUX_SEL_D_CD] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_1,
                   CSCBlock::FLIP_V);

    xDiag = m_parrBlock[MUX_SEL_D_FD]->ConnectX(2) + GRID_STEP;
    yDiag = m_parrBlock[MUX_SEL_D_FD]->ConnectY(2);
    m_parrBlock[INTERSECT_8] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[MUX_SEL_D_CD]->ConnectY(0);
    x3 = m_parrBlock[MUX_SEL_D_CD]->ConnectX(0);
    y3 = y2;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[++iWr] = new CSCWire(3, pt);

    x1 = m_parrBlock[DELAY_T_D_CD]->ConnectX(1);
    y1 = m_parrBlock[DELAY_T_D_CD]->ConnectY(1);
    x2 = x1 + GRID_STEP;
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    x1 = m_parrBlock[MUX_SEL_D_CD]->ConnectX(3);
    y1 = m_parrBlock[MUX_SEL_D_CD]->ConnectY(3);
    x2 = x1;
    y2 = y1 + GRID_STEP;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = x2;
    yDiag = y2;
    m_parrBlock[REG_SEL_D_CD] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_SEL_D_CD, "Sel-D-CD", FALSE,
                      CSCBlkLabel::LBL_LEFT_BOTTOM, CSCBlock::BLK_CPU_REG_SEL,
                      xDiag, yDiag, CSCBlock::CONNECT_0, CSCBlock::ROTATE_90);
//////////////////////////////////////////////////

    xDiag = m_parrBlock[MUX_SEL_D_CD]->ConnectX(2) + GRID_STEP * 6;
    yDiag = m_parrBlock[MUX_SEL_D_CD]->ConnectY(2);
    m_parrBlock[MUX_SEL_EN_OR] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_0,
                   CSCBlock::ORIGIN);

    xDiag = m_parrBlock[MUX_SEL_EN_OR]->ConnectX(3);
    yDiag = m_parrBlock[MUX_SEL_EN_OR]->ConnectY(3) - GRID_STEP;
    m_parrBlock[REG_SEL_EN_OR] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_SEL_EN_OR, "Sel-En-OR", FALSE,
                      CSCBlkLabel::LBL_TOP, CSCBlock::BLK_CPU_REG_SEL, xDiag,
                      yDiag, CSCBlock::CONNECT_0, CSCBlock::ROTATE_270);

    x1 = xDiag;
    y1 = yDiag;
    x2 = xDiag;
    y2 = yDiag + GRID_STEP;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_EN_OR]->ConnectX(1) - GRID_STEP;
    yDiag = m_parrBlock[MUX_SEL_EN_OR]->ConnectY(1);
    m_parrBlock[OR_1] = new CSCOr(xDiag, yDiag,
                                  CSCBlock::CONNECT_2, CSCBlock::ORIGIN);

    x1 = xDiag;                 //from MUX_SEL_EN_OR to OR_1
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_EN_OR]->ConnectX(1);
    y2 = yDiag;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_D_CD]->ConnectX(2) + GRID_STEP;
    yDiag = m_parrBlock[MUX_SEL_D_CD]->ConnectY(2);
    m_parrBlock[INTERSECT_9] = new CSCIntersection(xDiag, yDiag);

    x1 = m_parrBlock[OR_1]->ConnectX(0);        //from mux_sel_d_cd to or_1
    y1 = m_parrBlock[OR_1]->ConnectY(0);
    x2 = xDiag;
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[MUX_SEL_D_CD]->ConnectY(2);
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[++iWr] = new CSCWire(3, pt);

    x1 = m_parrBlock[MUX_SEL_D_CD]->ConnectX(2);        //from mux_sel_d_cd to mux_sel_en_or
    y1 = m_parrBlock[MUX_SEL_D_CD]->ConnectY(2);
    x2 = m_parrBlock[MUX_SEL_EN_OR]->ConnectX(0);
    y2 = m_parrBlock[MUX_SEL_EN_OR]->ConnectY(0);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_EN_OR]->ConnectX(2) + GRID_STEP;
    yDiag = m_parrBlock[MUX_SEL_EN_OR]->ConnectY(2);
    m_parrBlock[INTERSECT_10] = new CSCIntersection(xDiag, yDiag);

    xDiag = m_parrBlock[MUX_SEL_EN_OR]->ConnectX(2) + GRID_STEP * 7;
    yDiag = m_parrBlock[MUX_SEL_EN_OR]->ConnectY(2);
    m_parrBlock[MUX_SEL_D_OR] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_0,
                   CSCBlock::ORIGIN);

    xDiag = m_parrBlock[MUX_SEL_D_OR]->ConnectX(1) - GRID_STEP;
    yDiag = m_parrBlock[MUX_SEL_D_OR]->ConnectY(1);
    m_parrBlock[OR_2] = new CSCOr(xDiag, yDiag,
                                  CSCBlock::CONNECT_2, CSCBlock::ORIGIN);

    xDiag = m_parrBlock[MUX_SEL_EN_OR]->ConnectX(2) + GRID_STEP;
    yDiag = m_parrBlock[OR_2]->ConnectY(0);
    m_parrBlock[INTERSECT_11] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[OR_2]->ConnectX(0);
    y2 = yDiag;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_D_OR]->ConnectX(1);
    yDiag = m_parrBlock[MUX_SEL_D_OR]->ConnectY(1);
    x1 = xDiag;
    y1 = yDiag;
    x2 = xDiag - GRID_STEP;
    y2 = yDiag;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    x1 = m_parrBlock[MUX_SEL_EN_OR]->ConnectX(2) + GRID_STEP;
    y1 = m_parrBlock[MUX_SEL_EN_OR]->ConnectY(2);
    x2 = x1;
    y2 = LAST_POINT_IN_VIEW_Y;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    x1 = m_parrBlock[MUX_SEL_EN_OR]->ConnectX(2);
    y1 = m_parrBlock[MUX_SEL_EN_OR]->ConnectY(2);
    x2 = m_parrBlock[MUX_SEL_D_OR]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_D_OR]->ConnectX(3);
    yDiag = m_parrBlock[MUX_SEL_D_OR]->ConnectY(3) - GRID_STEP * 2;
    m_parrBlock[REG_SEL_D_OR] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_SEL_D_OR, "Sel-D-OR", FALSE,
                      CSCBlkLabel::LBL_TOP, CSCBlock::BLK_CPU_REG_SEL, xDiag,
                      yDiag, CSCBlock::CONNECT_0, CSCBlock::ROTATE_270);

    x1 = xDiag;
    y1 = yDiag;
    x2 = xDiag;
    y2 = m_parrBlock[MUX_SEL_D_OR]->ConnectY(3);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);
///////////////////////////////////////////////////xor
    xDiag = m_parrBlock[MUX_SEL_D_OR]->ConnectX(2) + GRID_STEP;
    yDiag = m_parrBlock[MUX_SEL_D_OR]->ConnectY(2);
    m_parrBlock[XOR_1] = new CSCXor(xDiag, yDiag,
                                    CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_D_OR]->ConnectX(2);
    y2 = m_parrBlock[MUX_SEL_D_OR]->ConnectY(2);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    /////////////////////////////////////////////
    xDiag = m_parrBlock[XOR_1]->ConnectX(2) + GRID_STEP;
    yDiag = m_parrBlock[XOR_1]->ConnectY(2);
    m_parrBlock[MUX_SEL_D_BP] =
        new CSCMuxClr(CSCSwitch::SWITCHED_OFF, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    x1 = xDiag;                 //from xor_1 to mux_sel_d_bp
    y1 = yDiag;
    x2 = m_parrBlock[XOR_1]->ConnectX(2);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_D_BP]->ConnectX(3);
    yDiag = m_parrBlock[MUX_SEL_D_BP]->ConnectY(3) - GRID_STEP;
    m_parrBlock[REG_SEL_D_BP] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_SEL_D_BP, "Sel-D-BP", FALSE,
                      CSCBlkLabel::LBL_TOP, CSCBlock::BLK_CPU_REG_SEL, xDiag,
                      yDiag, CSCBlock::CONNECT_0, CSCBlock::ROTATE_270);

    x1 = xDiag;                 //from mux to reg sel_d_bp
    y1 = yDiag;
    x2 = xDiag;
    y2 = yDiag + GRID_STEP;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    x1 = m_parrBlock[MUX_SEL_D_BP]->ConnectX(1);        //from MUX_SEL_D_BP to INTERSECT_12
    y1 = m_parrBlock[MUX_SEL_D_BP]->ConnectY(1);
    x2 = m_parrBlock[COMP_Z_1]->ConnectX(2) + GRID_STEP;
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    m_parrBlock[INTERSECT_12] = new CSCIntersection(x2, y2);
    /////////////////////////////////////////////

    xDiag = m_parrBlock[MUX_SEL_D_BP]->ConnectX(2) + GRID_STEP * 8;
    yDiag = m_parrBlock[MUX_SEL_D_BP]->ConnectY(2);
    m_parrBlock[MUX_SEL_RT_D] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_1,
                   CSCBlock::ORIGIN);

    x1 = xDiag;                 //WIRE_FROM_MUX_SEL_D_BP_TO_MUX_SEL_RT_D
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_D_BP]->ConnectX(2);
    y2 = yDiag;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    m_parrBlock[TEXT_RT_D] = new CSCTextBlock("RT-D",
                                              x2 + GRID_STEP * 5,
                                              y2 + GRID_STEP * 3 / 2);

    xDiag = m_parrBlock[MUX_SEL_RT_D]->ConnectX(3);
    yDiag = m_parrBlock[MUX_SEL_RT_D]->ConnectY(3) - GRID_STEP;
    m_parrBlock[REG_SEL_RT_D] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_SEL_RT_D, "Sel-RT-D", FALSE,
                      CSCBlkLabel::LBL_TOP, CSCBlock::BLK_CPU_REG_SEL, xDiag,
                      yDiag, CSCBlock::CONNECT_0, CSCBlock::ROTATE_270);

    x1 = xDiag;
    y1 = yDiag;
    x2 = xDiag;
    y2 = yDiag + GRID_STEP;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_RT_D]->ConnectX(0) - GRID_STEP;
    yDiag = m_parrBlock[MUX_SEL_RT_D]->ConnectY(0);
    m_parrBlock[REG_CPU_D] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_CPU_D, "CPU-D", FALSE,
                      CSCBlkLabel::LBL_LEFT, CSCBlock::BLK_CPU_REG_DATA,
                      xDiag, yDiag, CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_RT_D]->ConnectX(0);
    y2 = yDiag;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    //m_parrBlock[TEXT_CPU_D] = new CSCTextBlock("CPU-D",
    //x1 + GRID_STEP*5, y1 - GRID_STEP/2);

    xDiag = m_parrBlock[MUX_SEL_RT_D]->ConnectX(2) + GRID_STEP * 8;
    yDiag = m_parrBlock[MUX_SEL_RT_D]->ConnectY(2) + GRID_STEP * 6;
    m_parrBlock[DRIVERD_1] = new CSCDriverD(xDiag, yDiag,
                                            CSCBlock::CONNECT_0,
                                            CSCBlock::ORIGIN);

    x1 = m_parrBlock[MUX_SEL_RT_D]->ConnectX(2);
    y1 = m_parrBlock[MUX_SEL_RT_D]->ConnectY(2);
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
    m_parrWire[++iWr] = new CSCWire(4, pt);

    m_parrBlock[TEXT_DATA] = new CSCTextBlock("Data",
                                              xDiag - GRID_STEP * 2,
                                              yDiag - GRID_STEP / 4);

    xDiag = m_parrBlock[DRIVERD_1]->ConnectX(6);
    yDiag = m_parrBlock[DRIVERD_1]->ConnectY(6) - GRID_STEP * 2;
    m_parrBlock[INTERSECT_13] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[DRIVERD_1]->ConnectY(6);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = xDiag - GRID_STEP * 5;
    yDiag = yDiag;
    m_parrBlock[DAC_DVL_DRV] =
        new CSCDacClr(CSCDpin96PinElectronics::DAC_DVL, "DVL", "-0.500000",
                      CSCBlkLabel::LBL_TOP_LEFT, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[DRIVERD_1]->ConnectX(7);
    y2 = yDiag;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[DRIVERD_1]->ConnectX(7);
    yDiag = m_parrBlock[DRIVERD_1]->ConnectY(7) - GRID_STEP * 7;
    m_parrBlock[INTERSECT_14] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[DRIVERD_1]->ConnectY(7);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[DAC_DVL_DRV]->ConnectX(0);
    yDiag = yDiag;
    m_parrBlock[DAC_DVH_DRV] =
        new CSCDacClr(CSCDpin96PinElectronics::DAC_DVH, "DVH", "-0.500000",
                      CSCBlkLabel::LBL_TOP_LEFT, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    xDiag = m_parrBlock[DRIVERD_1]->ConnectX(5) + GRID_STEP * 3;
    yDiag = m_parrBlock[DAC_DVH_DRV]->ConnectY(0);
    m_parrBlock[PORT_DVH] = new CSCPortClr("DVH",
                                           CSCBlkLabel::LBL_RIGHT,
                                           xDiag, yDiag,
                                           CSCBlock::CONNECT_0,
                                           CSCBlock::REFLECTION);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[DAC_DVH_DRV]->ConnectX(0);;
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[DRIVERD_1]->ConnectX(5) + GRID_STEP * 3;
    yDiag = m_parrBlock[DAC_DVL_DRV]->ConnectY(0);
    m_parrBlock[PORT_DVL] = new CSCPortClr("DVL",
                                           CSCBlkLabel::LBL_RIGHT,
                                           xDiag, yDiag,
                                           CSCBlock::CONNECT_0,
                                           CSCBlock::REFLECTION);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[DAC_DVL_DRV]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[DRIVERD_1]->ConnectX(5) + GRID_STEP * 3;
    yDiag = m_parrBlock[DRIVERD_1]->ConnectY(5);
    m_parrBlock[PORT_DOUT] = new CSCPortClr("DOUT",
                                            CSCBlkLabel::LBL_RIGHT,
                                            xDiag, yDiag,
                                            CSCBlock::CONNECT_0,
                                            CSCBlock::REFLECTION);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[DRIVERD_1]->ConnectX(5);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[DRIVERD_1]->ConnectX(1) - GRID_STEP * 8;
    yDiag = m_parrBlock[DRIVERD_1]->ConnectY(1);
    m_parrBlock[REG_DR_MODE] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_DR_MODE, "Dr-Mode", FALSE,
                      CSCBlkLabel::LBL_LEFT, CSCBlock::BLK_CPU_REG_DATA,
                      xDiag, yDiag, CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[DRIVERD_1]->ConnectX(1);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[DRIVERD_1]->ConnectX(3);
    yDiag = m_parrBlock[DRIVERD_1]->ConnectY(3) + GRID_STEP * 2;
    m_parrBlock[INTERSECT_15] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[DRIVERD_1]->ConnectY(3);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[DAC_DVL_DRV]->ConnectX(0);
    yDiag = yDiag;
    m_parrBlock[DAC_VTT_DRV] =
        new CSCDacClr(CSCDpin96PinElectronics::DAC_VTT, "VTT", "-0.500000",
                      CSCBlkLabel::LBL_BOTTOM_LEFT, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    xDiag = m_parrBlock[PORT_DVL]->ConnectX(0);
    yDiag = yDiag;
    m_parrBlock[PORT_VTT] = new CSCPortClr("VTT",
                                           CSCBlkLabel::LBL_RIGHT,
                                           xDiag, yDiag,
                                           CSCBlock::CONNECT_0,
                                           CSCBlock::REFLECTION);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[DAC_VTT_DRV]->ConnectX(0);
    y2 = m_parrBlock[DAC_VTT_DRV]->ConnectY(0);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_RT_D]->ConnectX(2);
    yDiag = m_parrBlock[DRIVERD_1]->ConnectY(2) + GRID_STEP * 6;
    m_parrBlock[MUX_SEL_RT_EN] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_2,
                   CSCBlock::ORIGIN);

    x1 = m_parrBlock[DRIVERD_1]->ConnectX(2);
    y1 = m_parrBlock[DRIVERD_1]->ConnectY(2);
    x2 = xDiag + GRID_STEP;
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
    m_parrWire[++iWr] = new CSCWire(4, pt);

    m_parrBlock[TEXT_EN] = new CSCTextBlock("En",
                                            x1 - GRID_STEP * 8 / 3,
                                            y1 + GRID_STEP * 3 / 2);

    xDiag = m_parrBlock[MUX_SEL_RT_EN]->ConnectX(0) - GRID_STEP;
    yDiag = m_parrBlock[MUX_SEL_RT_EN]->ConnectY(0);
    m_parrBlock[REG_CPU_EN] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_CPU_EN, "CPU-En", FALSE,
                      CSCBlkLabel::LBL_LEFT, CSCBlock::BLK_CPU_REG_DATA,
                      xDiag, yDiag, CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_RT_EN]->ConnectX(0);
    y2 = yDiag;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_RT_EN]->ConnectX(1) - GRID_STEP * 3;
    yDiag = m_parrBlock[MUX_SEL_RT_EN]->ConnectY(1) + GRID_STEP * 3 / 2;
    m_parrBlock[TEXT_RT_EN] = new CSCTextBlock("RT-En", xDiag, yDiag);

    xDiag = m_parrBlock[MUX_SEL_RT_EN]->ConnectX(3);
    yDiag = m_parrBlock[MUX_SEL_RT_EN]->ConnectY(3) - GRID_STEP;
    m_parrBlock[REG_SEL_RT_EN] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_SEL_RT_EN, "Sel-RT-En", FALSE,
                      CSCBlkLabel::LBL_LEFT, CSCBlock::BLK_CPU_REG_SEL, xDiag,
                      yDiag, CSCBlock::CONNECT_0, CSCBlock::ROTATE_270);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[MUX_SEL_RT_EN]->ConnectY(3);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[DRIVERD_1]->ConnectX(4) - GRID_STEP;
    yDiag = m_parrBlock[DRIVERD_1]->ConnectY(4) + GRID_STEP * 12;
    m_parrBlock[INVERSED_AND_1] = new CSCAnd2Inv1I(xDiag, yDiag,
                                                   CSCBlock::CONNECT_3,
                                                   CSCBlock::FLIP_V);

    x1 = m_parrBlock[DRIVERD_1]->ConnectX(4);
    y1 = m_parrBlock[DRIVERD_1]->ConnectY(4);
    x2 = x1;
    y2 = m_parrBlock[INVERSED_AND_1]->ConnectY(3);
    x3 = m_parrBlock[INVERSED_AND_1]->ConnectX(3);
    y3 = y2;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[++iWr] = new CSCWire(3, pt);

    xDiag = m_parrBlock[INVERSED_AND_1]->ConnectX(3) + GRID_STEP * 13 / 2;      // (6 + 1/2)*GRID_STEP
    yDiag = m_parrBlock[INVERSED_AND_1]->ConnectY(3) - GRID_STEP / 4;
    m_parrBlock[TEXT_FAST_HIZ] = new CSCTextBlock("Fast-HiZ", xDiag, yDiag);

    xDiag = m_parrBlock[INVERSED_AND_1]->ConnectX(2) - GRID_STEP * 2;
    yDiag = m_parrBlock[INVERSED_AND_1]->ConnectY(2) - GRID_STEP;
    m_parrBlock[REG_FAST_HIZ_EN] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_FAST_HIZ_EN, "Fast-HiZ-En", FALSE,
                      CSCBlkLabel::LBL_LEFT, CSCBlock::BLK_CPU_REG_DATA,
                      xDiag, yDiag, CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1 + GRID_STEP;
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[INVERSED_AND_1]->ConnectY(2);
    x4 = m_parrBlock[INVERSED_AND_1]->ConnectX(2);
    y4 = y3;
    pt = new wxPoint[4];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    pt[3] = wxPoint(x4, y4);
    m_parrWire[++iWr] = new CSCWire(4, pt);

    xDiag = m_parrBlock[REG_FAST_HIZ_EN]->ConnectX(0);
    yDiag = m_parrBlock[INVERSED_AND_1]->ConnectY(1);
    m_parrBlock[REG_EN_EXT_SENSE] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_EN_EXT_SENSE, "En-Ext-Sense", FALSE,
                      CSCBlkLabel::LBL_LEFT, CSCBlock::BLK_CPU_REG_DATA,
                      xDiag, yDiag, CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[INVERSED_AND_1]->ConnectX(1);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[INVERSED_AND_1]->ConnectX(0) - GRID_STEP * 4;
    yDiag = m_parrBlock[INVERSED_AND_1]->ConnectY(0) + GRID_STEP * 2;
    m_parrBlock[AND1INV1I_HIZ_OVRD] = new CSCAnd1Inv1I(xDiag, yDiag,
                                                       CSCBlock::CONNECT_2,
                                                       CSCBlock::ORIGIN);

    x1 = xDiag;                 //from INVERSED_AND_1 to AND1INV1I_HIZ_OVRD
    y1 = yDiag;
    x2 = m_parrBlock[INVERSED_AND_1]->ConnectX(0) - GRID_STEP;
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[INVERSED_AND_1]->ConnectY(0);
    x4 = m_parrBlock[INVERSED_AND_1]->ConnectX(0);
    y4 = y3;
    pt = new wxPoint[4];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    pt[3] = wxPoint(x4, y4);
    m_parrWire[++iWr] = new CSCWire(4, pt);

    xDiag = m_parrBlock[AND1INV1I_HIZ_OVRD]->ConnectX(0) - GRID_STEP;
    yDiag = m_parrBlock[AND1INV1I_HIZ_OVRD]->ConnectY(0);
    m_parrBlock[REG_HIZ_OVRD] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_HIZ_OVRD, "HiZ-Override", FALSE,
                      CSCBlkLabel::LBL_LEFT, CSCBlock::BLK_CPU_REG_DATA,
                      xDiag, yDiag, CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[AND1INV1I_HIZ_OVRD]->ConnectX(0);
    y2 = yDiag;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[AND1INV1I_HIZ_OVRD]->ConnectX(1) - GRID_STEP * 2;
    yDiag = m_parrBlock[AND1INV1I_HIZ_OVRD]->ConnectY(1) + GRID_STEP;
    m_parrBlock[INTERSECT_16] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[AND1INV1I_HIZ_OVRD]->ConnectY(1);
    x3 = m_parrBlock[AND1INV1I_HIZ_OVRD]->ConnectX(1);
    y3 = y2;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[++iWr] = new CSCWire(3, pt);

    /////////////////////////////////////////////////////////////////////////

    xDiag = m_parrBlock[MUX_SEL_D_BP]->ConnectX(0);
    yDiag = m_parrBlock[AND1INV1I_HIZ_OVRD]->ConnectY(1) + GRID_STEP;
    m_parrBlock[MUX_SEL_RT_SV] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_2,
                   CSCBlock::ORIGIN, false);

    xDiag = m_parrBlock[MUX_SEL_RT_SV]->ConnectX(0) - GRID_STEP;
    yDiag = m_parrBlock[MUX_SEL_RT_SV]->ConnectY(0);
    m_parrBlock[REG_CPU_SV] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_CPU_SV, "CPU-SV", FALSE,
                      CSCBlkLabel::LBL_LEFT, CSCBlock::BLK_CPU_REG_DATA,
                      xDiag, yDiag, CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_RT_SV]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_RT_SV]->ConnectX(3);
    yDiag = m_parrBlock[MUX_SEL_RT_SV]->ConnectY(3) + GRID_STEP;
    m_parrBlock[REG_SEL_RT_SV] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_SEL_RT_SV, "SEL-RT-SV", FALSE,
                      CSCBlkLabel::LBL_RIGHT_BOTTOM,
                      CSCBlock::BLK_CPU_REG_SEL, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::ROTATE_90);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[MUX_SEL_RT_SV]->ConnectY(3);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    x1 = m_parrBlock[PORT_VTT]->ConnectX(0);
    y1 = m_parrBlock[MUX_SEL_RT_SV]->ConnectY(2);
    x2 = m_parrBlock[MUX_SEL_RT_SV]->ConnectX(2);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    m_parrBlock[EXT_SIGNAL_SV] =
        new CSCExternalSignal("SV", x1, y2, CSCBlock::CONNECT_0,
                              CSCBlock::ROTATE_180);

    ////////////////////////////////////////////////////////////////////////

    xDiag = m_parrBlock[MUX_SEL_EN_OR]->ConnectX(0);
    yDiag = m_parrBlock[MUX_SEL_RT_SV]->ConnectY(1);
    m_parrBlock[MUX_SEL_SV_EN] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_2,
                   CSCBlock::FLIP_V);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_RT_SV]->ConnectX(1);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    //xDiag = x2 - GRID_STEP*4;
    xDiag = m_parrBlock[MUX_SEL_RT_SV]->ConnectX(1) - GRID_STEP * 3;
    yDiag = m_parrBlock[MUX_SEL_RT_SV]->ConnectY(1) + GRID_STEP * 3 / 2;
    m_parrBlock[TEXT_RT_SV] = new CSCTextBlock("RT-SV", xDiag, yDiag);

    xDiag = m_parrBlock[MUX_SEL_SV_EN]->ConnectX(3);
    yDiag = m_parrBlock[MUX_SEL_SV_EN]->ConnectY(3) + GRID_STEP;
    m_parrBlock[REG_SEL_SV_EN] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_SEL_SV_EN, "Sel-SV-En", FALSE,
                      CSCBlkLabel::LBL_LEFT_BOTTOM, CSCBlock::BLK_CPU_REG_SEL,
                      xDiag, yDiag, CSCBlock::CONNECT_0, CSCBlock::ROTATE_90);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[MUX_SEL_SV_EN]->ConnectY(3);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);
/////////////////////////////////////////////////////////

    xDiag = m_parrBlock[MUX_SEL_D_BP]->ConnectX(2);
    yDiag = m_parrBlock[MUX_SEL_RT_EN]->ConnectY(1);
    m_parrBlock[MUX_SEL_EN_BP] =
        new CSCMuxClr(CSCSwitch::SWITCHED_OFF, xDiag, yDiag,
                      CSCBlock::CONNECT_2, CSCBlock::ORIGIN);

    x1 = xDiag;                 //WIRE_FROM_MUX_SEL_RT_EN_TO_MUX_SEL_EN_BP
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_RT_EN]->ConnectX(1);;
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_EN_BP]->ConnectX(3);
    yDiag = m_parrBlock[MUX_SEL_EN_BP]->ConnectY(3) - GRID_STEP;
    m_parrBlock[REG_SEL_EN_BP] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_SEL_EN_BP, "Sel-En-BP", FALSE,
                      CSCBlkLabel::LBL_TOP, CSCBlock::BLK_CPU_REG_SEL, xDiag,
                      yDiag, CSCBlock::CONNECT_0, CSCBlock::ROTATE_270);

    x1 = xDiag;                 //WIRE_FROM__MUX_SEL_EN_BP_TO_REG_SEL_EN_BP
    y1 = yDiag;
    x2 = xDiag;
    y2 = yDiag + GRID_STEP;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_D_OR]->ConnectX(2);
    yDiag = m_parrBlock[DRIVERD_1]->ConnectY(0);
    m_parrBlock[MUX_D_XOR] = new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag,
                                        CSCBlock::CONNECT_2,
                                        CSCBlock::ROTATE_90, false);

    xDiag = m_parrBlock[MUX_D_XOR]->ConnectX(1);
    yDiag = m_parrBlock[MUX_SEL_EN_BP]->ConnectY(0);
    m_parrBlock[INTERSECT_17] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;                 // from mux to intersect17
    y1 = yDiag;
    x2 = xDiag;
    y2 = m_parrBlock[MUX_D_XOR]->ConnectY(1);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    x1 = m_parrBlock[OR_2]->ConnectX(1);
    y1 = m_parrBlock[OR_2]->ConnectY(1);
    x2 = m_parrBlock[MUX_SEL_EN_OR]->ConnectX(2) + GRID_STEP * 2;
    y2 = y1;
    x3 = x2;
    y3 = LAST_POINT_IN_VIEW_Y;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[++iWr] = new CSCWire(3, pt);

    x1 = m_parrBlock[XOR_1]->ConnectX(1);       //from XOR_1 to MUX_D_XOR
    y1 = m_parrBlock[XOR_1]->ConnectY(1);
    x2 = m_parrBlock[MUX_D_XOR]->ConnectX(2);
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[MUX_D_XOR]->ConnectY(2);
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[++iWr] = new CSCWire(3, pt);

    xDiag = m_parrBlock[MUX_D_XOR]->ConnectX(3) + GRID_STEP;
    yDiag = m_parrBlock[MUX_D_XOR]->ConnectY(3);
    m_parrBlock[REG_D_XOR] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_D_XOR, "D-XOR", FALSE,
                      CSCBlkLabel::LBL_RIGHT, CSCBlock::BLK_CPU_REG_SEL,
                      xDiag, yDiag, CSCBlock::CONNECT_0,
                      CSCBlock::ROTATE_180);

    x1 = xDiag;                 //from mux to reg
    y1 = yDiag;
    x2 = xDiag - GRID_STEP;
    y2 = yDiag;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_D_XOR]->ConnectX(0);
    yDiag = m_parrBlock[MUX_D_XOR]->ConnectY(0) + GRID_STEP;
    m_parrBlock[REG_CPU_XOR] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_CPU_XOR, "CPU-XOR", FALSE,
                      CSCBlkLabel::LBL_BOTTOM_RIGHT,
                      CSCBlock::BLK_CPU_REG_DATA, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::ROTATE_90);

    x1 = xDiag;                 //from mux to reg
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[MUX_D_XOR]->ConnectY(0);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_D_CD]->ConnectX(2);
    yDiag = m_parrBlock[MUX_SEL_EN_BP]->ConnectY(0);
    m_parrBlock[MUX_SEL_EN_CD] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_2,
                   CSCBlock::FLIP_V);

    x1 = xDiag;                 //WIRE_FROM__MUX_SEL_EN_BP_TO_MUX_SEL_EN_CD
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_EN_BP]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_EN_CD]->ConnectX(2) + GRID_STEP;
    yDiag = m_parrBlock[MUX_SEL_EN_CD]->ConnectY(2);
    m_parrBlock[INTERSECT_18] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[OR_1]->ConnectY(1);
    x3 = m_parrBlock[OR_1]->ConnectX(1);
    y3 = y2;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[++iWr] = new CSCWire(3, pt);

    xDiag = m_parrBlock[MUX_SEL_EN_CD]->ConnectX(3);
    yDiag = m_parrBlock[MUX_SEL_EN_CD]->ConnectY(3) + GRID_STEP;
    m_parrBlock[REG_SEL_EN_CD] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_SEL_EN_CD, "Sel-En-CD", FALSE,
                      CSCBlkLabel::LBL_LEFT_BOTTOM, CSCBlock::BLK_CPU_REG_SEL,
                      xDiag, yDiag, CSCBlock::CONNECT_0, CSCBlock::ROTATE_90);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1, y2 = m_parrBlock[MUX_SEL_EN_CD]->ConnectY(3);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    /////////////////////////////////////////////////////////////0

    xDiag = m_parrBlock[DELAY_T_D_CD]->ConnectX(1);
    yDiag = m_parrBlock[MUX_SEL_EN_CD]->ConnectY(1);
    m_parrBlock[DELAY_T_EN_CD] = new CSCDelay(xDiag, yDiag,
                                              CSCBlock::CONNECT_1,
                                              CSCBlock::ORIGIN,
                                              CSCDelay::TOP_BUS);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_EN_CD]->ConnectX(1);
    y2 = yDiag;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);


    xDiag = m_parrBlock[DELAY_T_EN_CD]->ConnectX(2);
    yDiag = m_parrBlock[DELAY_T_EN_CD]->ConnectY(2) - GRID_STEP;
    x2 = xDiag;
    y2 = yDiag + GRID_STEP;
    pt = new wxPoint[2];
    pt[0] = wxPoint(xDiag, yDiag);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[BUS_WIRE_4] = new CSCWire(2, pt);

    m_parrBlock[BUS_EN_CD] =
        new CSCCpuBusRed(CSCDpin96PinElectronics::CB_EN_CD, "En-CD<4:0>", "0x0",
                         CSCBlkLabel::LBL_TOP_LEFT, xDiag, yDiag,
                         CSCBlock::CONNECT_0, CSCBlock::ROTATE_270);



    xDiag = m_parrBlock[MUX_SEL_D_FD]->ConnectX(2);
    yDiag = m_parrBlock[DELAY_T_EN_CD]->ConnectY(0);
    m_parrBlock[MUX_SEL_EN_FD] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_2,
                   CSCBlock::FLIP_V);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[DELAY_T_EN_CD]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_EN_FD]->ConnectX(3);
    yDiag = m_parrBlock[MUX_SEL_EN_FD]->ConnectY(3) + GRID_STEP;
    m_parrBlock[REG_SEL_EN_FD] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_SEL_EN_FD, "Sel-En-FD", FALSE,
                      CSCBlkLabel::LBL_LEFT_BOTTOM, CSCBlock::BLK_CPU_REG_SEL,
                      xDiag, yDiag, CSCBlock::CONNECT_0, CSCBlock::ROTATE_90);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1, y2 = m_parrBlock[MUX_SEL_EN_FD]->ConnectY(3);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_EN_FD]->ConnectX(2) + GRID_STEP;
    yDiag = m_parrBlock[MUX_SEL_EN_FD]->ConnectY(2);
    m_parrBlock[INTERSECT_19] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[MUX_SEL_EN_CD]->ConnectY(0);
    x3 = m_parrBlock[MUX_SEL_EN_CD]->ConnectX(1);;
    y3 = y2;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[++iWr] = new CSCWire(3, pt);

    /////////////////////////////////////////////////////////////1

    xDiag = m_parrBlock[DELAY_T_D_FD]->ConnectX(1);
    yDiag = m_parrBlock[MUX_SEL_EN_FD]->ConnectY(1);
    m_parrBlock[DELAY_T_EN_FD] = new CSCDelay(xDiag, yDiag,
                                              CSCBlock::CONNECT_1,
                                              CSCBlock::ORIGIN,
                                              CSCDelay::TOP_BUS);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_EN_FD]->ConnectX(1);
    y2 = yDiag;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);


    xDiag = m_parrBlock[DELAY_T_EN_FD]->ConnectX(2);
    yDiag = m_parrBlock[DELAY_T_EN_FD]->ConnectY(2) - GRID_STEP;
    x2 = xDiag;
    y2 = yDiag + GRID_STEP;
    pt = new wxPoint[2];
    pt[0] = wxPoint(xDiag, yDiag);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[BUS_WIRE_5] = new CSCWire(2, pt);

    m_parrBlock[BUS_EN_FD] =
        new CSCCpuBusRed(CSCDpin96PinElectronics::CB_EN_FD, "En-FD<3:0>", "0x0",
                         CSCBlkLabel::LBL_TOP_LEFT, xDiag, yDiag,
                         CSCBlock::CONNECT_0, CSCBlock::ROTATE_270);


    xDiag = m_parrBlock[MUX_SEL_D_CFEA]->ConnectX(2);
    yDiag = m_parrBlock[DELAY_T_EN_FD]->ConnectY(0);
    m_parrBlock[MUX_SEL_EN_CFEA] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_2,
                   CSCBlock::FLIP_V);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[DELAY_T_EN_FD]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_EN_CFEA]->ConnectX(3);
    yDiag = m_parrBlock[MUX_SEL_EN_CFEA]->ConnectY(3) + GRID_STEP;
    m_parrBlock[REG_SEL_EN_CFEA] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_SEL_EN_CFEA, "Sel-En-CFEA", FALSE,
                      CSCBlkLabel::LBL_LEFT_BOTTOM, CSCBlock::BLK_CPU_REG_SEL,
                      xDiag, yDiag, CSCBlock::CONNECT_0, CSCBlock::ROTATE_90);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1, y2 = m_parrBlock[MUX_SEL_EN_CFEA]->ConnectY(3);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_EN_CFEA]->ConnectX(2) + GRID_STEP;
    yDiag = m_parrBlock[MUX_SEL_EN_CFEA]->ConnectY(2);
    m_parrBlock[INTERSECT_20] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[MUX_SEL_EN_FD]->ConnectY(0);
    x3 = m_parrBlock[MUX_SEL_EN_FD]->ConnectX(1);;
    y3 = y2;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[++iWr] = new CSCWire(3, pt);

    /////////////////////////////////////////////////////////////2

    xDiag = m_parrBlock[DELAY_T_D_CFEA]->ConnectX(1);
    yDiag = m_parrBlock[MUX_SEL_EN_CFEA]->ConnectY(1);
    m_parrBlock[DELAY_T_EN_CFEA] = new CSCDelay(xDiag, yDiag,
                                                CSCBlock::CONNECT_1,
                                                CSCBlock::ORIGIN,
                                                CSCDelay::TOP_BUS);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_EN_CFEA]->ConnectX(1);
    y2 = yDiag;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);


    xDiag = m_parrBlock[DELAY_T_EN_CFEA]->ConnectX(2);
    yDiag = m_parrBlock[DELAY_T_EN_CFEA]->ConnectY(2) - GRID_STEP;
    x2 = xDiag;
    y2 = yDiag + GRID_STEP;
    pt = new wxPoint[2];
    pt[0] = wxPoint(xDiag, yDiag);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[BUS_WIRE_6] = new CSCWire(2, pt);

    m_parrBlock[BUS_EN_CFEA] =
        new CSCCpuBusRed(CSCDpin96PinElectronics::CB_EN_CFEA, "En-CFEA<3:0>", "0x0",
                         CSCBlkLabel::LBL_TOP_LEFT, xDiag, yDiag,
                         CSCBlock::CONNECT_0, CSCBlock::ROTATE_270);


    xDiag = m_parrBlock[MUX_SEL_D_FFEA]->ConnectX(2);
    yDiag = m_parrBlock[DELAY_T_EN_CFEA]->ConnectY(0);
    m_parrBlock[MUX_SEL_EN_FFEA] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_2,
                   CSCBlock::FLIP_V);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[DELAY_T_EN_CFEA]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_EN_FFEA]->ConnectX(3);
    yDiag = m_parrBlock[MUX_SEL_EN_FFEA]->ConnectY(3) + GRID_STEP;
    m_parrBlock[REG_SEL_EN_FFEA] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_SEL_EN_FFEA, "Sel-En-FFEA", FALSE,
                      CSCBlkLabel::LBL_LEFT_BOTTOM, CSCBlock::BLK_CPU_REG_SEL,
                      xDiag, yDiag, CSCBlock::CONNECT_0, CSCBlock::ROTATE_90);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1, y2 = m_parrBlock[MUX_SEL_EN_FFEA]->ConnectY(3);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_EN_FFEA]->ConnectX(2) + GRID_STEP;
    yDiag = m_parrBlock[MUX_SEL_EN_FFEA]->ConnectY(2);
    m_parrBlock[INTERSECT_21] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[MUX_SEL_EN_CFEA]->ConnectY(0);
    x3 = m_parrBlock[MUX_SEL_EN_CFEA]->ConnectX(1);;
    y3 = y2;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[++iWr] = new CSCWire(3, pt);

/////////////////////////////////////////////////////////////3

    xDiag = m_parrBlock[DELAY_T_D_FFEA]->ConnectX(1);
    yDiag = m_parrBlock[MUX_SEL_EN_FFEA]->ConnectY(1);
    m_parrBlock[DELAY_T_EN_FFEA] = new CSCDelay(xDiag, yDiag,
                                                CSCBlock::CONNECT_1,
                                                CSCBlock::ORIGIN,
                                                CSCDelay::TOP_BUS);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_EN_FFEA]->ConnectX(1);
    y2 = yDiag;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);


    xDiag = m_parrBlock[DELAY_T_EN_FFEA]->ConnectX(2);
    yDiag = m_parrBlock[DELAY_T_EN_FFEA]->ConnectY(2) - GRID_STEP;
    x2 = xDiag;
    y2 = yDiag + GRID_STEP;
    pt = new wxPoint[2];
    pt[0] = wxPoint(xDiag, yDiag);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[BUS_WIRE_7] = new CSCWire(2, pt);

    m_parrBlock[BUS_EN_FFEA] =
        new CSCCpuBusRed(CSCDpin96PinElectronics::CB_EN_FFEA, "En-FFEA<3:0>", "0x0",
                         CSCBlkLabel::LBL_TOP_LEFT, xDiag, yDiag,
                         CSCBlock::CONNECT_0, CSCBlock::ROTATE_270);


    xDiag = m_parrBlock[MUX_D_DIAG]->ConnectX(2);
    yDiag = m_parrBlock[DELAY_T_EN_FFEA]->ConnectY(0);
    m_parrBlock[MUX_EN_DIAG] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_2,
                   CSCBlock::FLIP_V, false);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[DELAY_T_EN_FFEA]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_EN_DIAG]->ConnectX(3);
    yDiag = m_parrBlock[MUX_EN_DIAG]->ConnectY(3) - GRID_STEP;
    m_parrBlock[REG_EN_DIAG] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_EN_DIAG, "En-Diag", FALSE,
                      CSCBlkLabel::LBL_TOP, CSCBlock::BLK_CPU_REG_SEL, xDiag,
                      yDiag, CSCBlock::CONNECT_0, CSCBlock::ROTATE_270);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1, y2 = m_parrBlock[MUX_EN_DIAG]->ConnectY(3);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_EN_DIAG]->ConnectX(2) + GRID_STEP;
    yDiag = m_parrBlock[MUX_EN_DIAG]->ConnectY(2);
    m_parrBlock[INTERSECT_22] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[MUX_SEL_EN_FFEA]->ConnectY(0);
    x3 = m_parrBlock[MUX_SEL_EN_FFEA]->ConnectX(1);;
    y3 = y2;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[++iWr] = new CSCWire(3, pt);

/////////////////////////////////////////////////////////

    x1 = m_parrBlock[MUX_D_DIAG]->ConnectX(1) - GRID_STEP;
    y1 = m_parrBlock[MUX_D_DIAG]->ConnectY(1);
    x2 = x1;
    y2 = m_parrBlock[MUX_EN_DIAG]->ConnectY(1);
    x3 = m_parrBlock[MUX_EN_DIAG]->ConnectX(1);
    y3 = y2;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[++iWr] = new CSCWire(3, pt);

    xDiag = m_parrBlock[MUX_HOLD_D]->ConnectX(2);
    yDiag = m_parrBlock[MUX_EN_DIAG]->ConnectY(0);
    m_parrBlock[MUX_HOLD_EN] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_2,
                   CSCBlock::ORIGIN);

    xDiag = m_parrBlock[MUX_HOLD_EN]->ConnectX(3);
    yDiag = m_parrBlock[MUX_HOLD_EN]->ConnectY(3) - GRID_STEP;
    m_parrBlock[REG_HOLD_EN] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_HOLD_EN, "Hold-En", FALSE,
                      CSCBlkLabel::LBL_TOP, CSCBlock::BLK_CPU_REG_SEL, xDiag,
                      yDiag, CSCBlock::CONNECT_0, CSCBlock::ROTATE_270);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[MUX_HOLD_EN]->ConnectY(3);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    x1 = m_parrBlock[MUX_HOLD_EN]->ConnectX(2);
    y1 = m_parrBlock[MUX_HOLD_EN]->ConnectY(2);
    x2 = m_parrBlock[MUX_EN_DIAG]->ConnectX(0);
    y2 = m_parrBlock[MUX_EN_DIAG]->ConnectY(0);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_HOLD_EN]->ConnectX(1);
    yDiag = m_parrBlock[MUX_HOLD_EN]->ConnectY(1);
    x1 = xDiag - GRID_STEP;
    y1 = yDiag;
    x2 = x1;
    y2 = y1 + GRID_STEP * 2;
    x3 = m_parrBlock[MUX_HOLD_EN]->ConnectX(2) + GRID_STEP;
    y3 = y2;
    x4 = x3;
    y4 = m_parrBlock[MUX_HOLD_EN]->ConnectY(2);
    pt = new wxPoint[5];
    pt[0] = wxPoint(xDiag, yDiag);
    pt[1] = wxPoint(x1, y1);
    pt[2] = wxPoint(x2, y2);
    pt[3] = wxPoint(x3, y3);
    pt[4] = wxPoint(x4, y4);
    m_parrWire[++iWr] = new CSCWire(5, pt);

    m_parrBlock[INTERSECT_23] = new CSCIntersection(x4, y4);

    xDiag = m_parrBlock[MUX_SEL_D]->ConnectX(2);
    yDiag = m_parrBlock[MUX_HOLD_EN]->ConnectY(0);
    m_parrBlock[MUX_SEL_EN] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_2,
                   CSCBlock::ORIGIN);

    xDiag = m_parrBlock[MUX_SEL_EN]->ConnectX(3);
    yDiag = m_parrBlock[MUX_SEL_EN]->ConnectY(3) - GRID_STEP;
    m_parrBlock[REG_SEL_EN] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_SEL_EN, "Sel-En", FALSE,
                      CSCBlkLabel::LBL_TOP, CSCBlock::BLK_CPU_REG_SEL, xDiag,
                      yDiag, CSCBlock::CONNECT_0, CSCBlock::ROTATE_270);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[MUX_SEL_EN]->ConnectY(3);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    x1 = m_parrBlock[MUX_SEL_EN]->ConnectX(2);
    y1 = m_parrBlock[MUX_SEL_EN]->ConnectY(2);
    x2 = m_parrBlock[MUX_HOLD_EN]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    x1 = m_parrBlock[MUX_SEL_EN]->ConnectX(1);
    y1 = m_parrBlock[MUX_SEL_EN]->ConnectY(1);
    x2 = x1 - GRID_STEP;
    y2 = y1;
    x3 = x2;
    y3 = LAST_POINT_IN_VIEW_Y;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[++iWr] = new CSCWire(3, pt);

    xDiag = m_parrBlock[COMP_Z_1]->ConnectX(2);
    yDiag = m_parrBlock[MUX_SEL_EN]->ConnectY(0);
    m_parrBlock[COMP_Z_2] = new CSCComparator(xDiag, yDiag,
                                              CSCBlock::CONNECT_2,
                                              CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_EN]->ConnectX(0);
    y2 = yDiag;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_SEL_EN]->ConnectX(0) - GRID_STEP * 2;
    yDiag = m_parrBlock[MUX_SEL_EN]->ConnectY(0);
    m_parrBlock[INTERSECT_24] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = xDiag;
    y2 = LAST_POINT_IN_VIEW_Y;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);
///////////////////////////////////////////////////////////////
    xDiag = m_parrBlock[PORT_DATA]->ConnectX(0);
    yDiag =
        m_parrBlock[COMP_Z_2]->ConnectY(0) - GRID_STEP * 2 -
        CSCBlock::Unit(CSCBlock::getFootLength());
    m_parrBlock[PORT_EN] =
        new CSCPortClr("EN", CSCBlkLabel::LBL_LEFT, xDiag, yDiag,
                       CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    x1 = m_parrBlock[COMP_Z_2]->ConnectX(0);    // from PORT_EN to COMP_Z_2
    y1 = m_parrBlock[COMP_Z_2]->ConnectY(0);
    x2 = x1 - GRID_STEP;
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[PORT_EN]->ConnectY(0);
    x4 = m_parrBlock[PORT_EN]->ConnectX(0);
    y4 = y3;
    pt = new wxPoint[4];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    pt[3] = wxPoint(x4, y4);
    m_parrWire[++iWr] = new CSCWire(4, pt);

    xDiag = m_parrBlock[PORT_EN]->ConnectX(0);
    yDiag =
        m_parrBlock[COMP_Z_2]->ConnectY(1) + GRID_STEP * 2 +
        CSCBlock::Unit(CSCBlock::getFootLength());;
    m_parrBlock[PORT_EN_] =
        new CSCPortClr("EN*", CSCBlkLabel::LBL_LEFT, xDiag, yDiag,
                       CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    x1 = m_parrBlock[COMP_Z_2]->ConnectX(1);    // from PORT_EN_ to COMP_Z_2
    y1 = m_parrBlock[COMP_Z_2]->ConnectY(1);
    x2 = x1 - GRID_STEP;
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[PORT_EN_]->ConnectY(0);
    x4 = m_parrBlock[PORT_EN_]->ConnectX(0);
    y4 = y3;
    pt = new wxPoint[4];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    pt[3] = wxPoint(x4, y4);
    m_parrWire[++iWr] = new CSCWire(4, pt);

    xDiag = m_parrBlock[PORT_EN]->ConnectX(0) + GRID_STEP * 3;
    yDiag = m_parrBlock[PORT_EN]->ConnectY(0) + GRID_STEP * 2;
    m_parrBlock[ON_CHIP_TERM_2] =
        new CSCOnChipTerm(xDiag, yDiag, CSCBlock::CONNECT_2);

    x1 = m_parrBlock[ON_CHIP_TERM_2]->ConnectX(2);      // from ON_CHIP_TERM_2 to intersect24
    y1 = m_parrBlock[ON_CHIP_TERM_2]->ConnectY(2);
    y2 = y1 - GRID_STEP * 2;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x1, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    m_parrBlock[INTERSECT_25] = new CSCIntersection(x1, y2);

    x1 = m_parrBlock[ON_CHIP_TERM_2]->ConnectX(1);      // from ON_CHIP_TERM_2 to intersect25
    y1 = m_parrBlock[ON_CHIP_TERM_2]->ConnectY(1);
    y2 = y1 + GRID_STEP * 2;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x1, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    m_parrBlock[INTERSECT_26] = new CSCIntersection(x1, y2);

    xDiag = m_parrBlock[ON_CHIP_TERM_2]->ConnectX(0);
    yDiag = m_parrBlock[ON_CHIP_TERM_2]->ConnectY(0);
    m_parrBlock[BUS_EZ] = new CSCCpuBusBlue(CSCDpin96PinElectronics::CB_EZ, "EZ<1:0>",
                                            "0x0",
                                            CSCBlkLabel::LBL_LEFT,
                                            xDiag,
                                            yDiag,
                                            CSCBlock::CONNECT_0,
                                            CSCBlock::ORIGIN);
/* xDiag = m_parrBlock[ON_CHIP_TERM_2]->ConnectX(0) - GRID_STEP;
   yDiag = m_parrBlock[ON_CHIP_TERM_2]->ConnectY(0);
   m_parrBlock[REG_EZ] = new CSCCpuReg( 0, "EZ<1:0>", FALSE,  
      CSCBlkLabel::LBL_LEFT,
      CSCBlock::BLK_CPU_REG_SEL,
      xDiag, yDiag,
      CSCBlock::CONNECT_0,
      CSCBlock::ORIGIN);

   x1 = xDiag; //from REG_EZ to ON_CHIP_TERM_2
   y1 = yDiag;
   x2 = x1 + GRID_STEP;
   pt = new wxPoint [2];
   pt[0] = wxPoint(x1,y1);
   pt[1] = wxPoint(x2,y1);
   m_parrWire[++iWr] = new CSCWire(2, pt);*/

    xDiag = m_parrBlock[BUS_EN_FD]->ConnectX(0);
    yDiag = m_parrBlock[MUX_SEL_SV_EN]->ConnectY(0);
    m_parrBlock[MUX_HOLD_SV] =
        new CSCMux(CSCSwitch::SWITCHED_OFF, xDiag, yDiag, CSCBlock::CONNECT_2,
                   CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[MUX_SEL_SV_EN]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_HOLD_SV]->ConnectX(1);
    yDiag = m_parrBlock[MUX_HOLD_SV]->ConnectY(1);
    x1 = xDiag - GRID_STEP;
    y1 = yDiag;
    x2 = x1;
    y2 = y1 + GRID_STEP * 2;
    x3 = m_parrBlock[MUX_HOLD_SV]->ConnectX(2) + GRID_STEP;
    y3 = y2;
    x4 = x3;
    y4 = m_parrBlock[MUX_HOLD_SV]->ConnectY(2);
    pt = new wxPoint[5];
    pt[0] = wxPoint(xDiag, yDiag);
    pt[1] = wxPoint(x1, y1);
    pt[2] = wxPoint(x2, y2);
    pt[3] = wxPoint(x3, y3);
    pt[4] = wxPoint(x4, y4);
    m_parrWire[++iWr] = new CSCWire(5, pt);

    m_parrBlock[INTERSECT_27] = new CSCIntersection(x4, y4);

    xDiag = m_parrBlock[MUX_HOLD_SV]->ConnectX(3);
    yDiag = m_parrBlock[MUX_HOLD_SV]->ConnectY(3) - GRID_STEP;
    m_parrBlock[REG_HOLD_SV] =
        new CSCCpuReg(CSCDpin96PinElectronics::CR_HOLD_SV, "Hold-SV", FALSE,
                      CSCBlkLabel::LBL_RIGHT_TOP, CSCBlock::BLK_CPU_REG_SEL,
                      xDiag, yDiag, CSCBlock::CONNECT_0,
                      CSCBlock::ROTATE_270);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[MUX_HOLD_SV]->ConnectY(3);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[PORT_DATA]->ConnectX(0);
    yDiag = m_parrBlock[MUX_HOLD_SV]->ConnectY(0);
    m_parrBlock[PORT_SV] = new CSCPortClr("SV",
                                          CSCBlkLabel::LBL_LEFT,
                                          xDiag, yDiag,
                                          CSCBlock::CONNECT_0,
                                          CSCBlock::ORIGIN);

    xDiag = m_parrBlock[COMP_Z_2]->ConnectX(0) - GRID_STEP / 2;
    yDiag = m_parrBlock[PORT_SV]->ConnectY(0);
    m_parrBlock[AMPF_SV] = new CSCAmplifier(xDiag, yDiag,
                                            CSCBlock::CONNECT_0,
                                            CSCBlock::ORIGIN, true);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[PORT_SV]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    x1 = m_parrBlock[AMPF_SV]->ConnectX(1);
    y1 = m_parrBlock[AMPF_SV]->ConnectY(1);
    x2 = m_parrBlock[MUX_HOLD_SV]->ConnectX(0);
    y2 = m_parrBlock[MUX_HOLD_SV]->ConnectY(0);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_D_DIAG]->ConnectX(1) - GRID_STEP;
    yDiag = m_parrBlock[MUX_HOLD_SV]->ConnectY(0);
    m_parrBlock[INTERSECT_28] = new CSCIntersection(xDiag, yDiag);

    x1 = m_parrBlock[MUX_EN_DIAG]->ConnectX(2) + GRID_STEP;
    y1 = yDiag + GRID_STEP * 2;
    m_parrBlock[AMPF_RING_TRIG] = new CSCAmplifier(x1, y1,
                                                   CSCBlock::CONNECT_1,
                                                   CSCBlock::ORIGIN, true);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[AMPF_RING_TRIG]->ConnectY(0);
    x3 = m_parrBlock[AMPF_RING_TRIG]->ConnectX(0);
    y3 = y2;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[++iWr] = new CSCWire(3, pt);

    x1 = m_parrBlock[AMPF_RING_TRIG]->ConnectX(1);
    y1 = m_parrBlock[AMPF_RING_TRIG]->ConnectY(1);
    x2 = m_parrBlock[REG_SEL_EN_FFEA]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[++iWr] = new CSCWire(2, pt);

    m_parrBlock[EXT_SIGNAL_RING_TRIG] =
        new CSCExternalSignal("Ring Trig", x2, y2, CSCBlock::CONNECT_0,
                              CSCBlock::ROTATE_180);

    x1 = m_parrBlock[MUX_SEL_EN_CD]->ConnectX(2) + GRID_STEP;
    y1 = m_parrBlock[MUX_SEL_EN_CD]->ConnectY(2);

    xDiag = x1;
    yDiag = m_parrBlock[REG_SEL_EN_CD]->ConnectY(0) - GRID_STEP;
    m_parrBlock[INVERTER_RT_SV_EN] = new CSCInverter(xDiag, yDiag,
                                                     CSCBlock::CONNECT_0,
                                                     CSCBlock::ROTATE_270);

    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(xDiag, m_parrBlock[INVERTER_RT_SV_EN]->ConnectY(0));
    m_parrWire[++iWr] = new CSCWire(2, pt);

    x1 = m_parrBlock[MUX_SEL_SV_EN]->ConnectX(1);
    y1 = m_parrBlock[MUX_SEL_SV_EN]->ConnectY(1);
    x2 = m_parrBlock[INVERTER_RT_SV_EN]->ConnectX(0);
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[INVERTER_RT_SV_EN]->ConnectY(1);
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[++iWr] = new CSCWire(3, pt);

    xDiag = m_parrBlock[MUX_SEL_SV_EN]->ConnectX(1) - GRID_STEP * 3;
    yDiag = m_parrBlock[MUX_SEL_SV_EN]->ConnectY(1) - GRID_STEP / 4;
    m_parrBlock[TEXT_RT_SV_EN] = new CSCTextBlock("RT-SV-En", xDiag, yDiag);

    x1 = m_parrBlock[MUX_SEL_EN]->ConnectX(0) - GRID_STEP * 2;
    y1 = m_parrBlock[INVERTER_RT_SV_EN]->ConnectY(1) + GRID_STEP;
    m_parrBlock[INTERSECT_29] = new CSCIntersection(x1, y1);

    x2 = m_parrBlock[MUX_D_XOR]->ConnectX(1);
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[MUX_SEL_EN_BP]->ConnectY(1);
    x4 = m_parrBlock[MUX_SEL_EN_BP]->ConnectX(1);
    y4 = y3;
    pt = new wxPoint[4];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    pt[3] = wxPoint(x4, y4);
    m_parrWire[++iWr] = new CSCWire(4, pt);

    xDiag = m_parrBlock[COMP_Z_1]->ConnectX(2) + GRID_STEP / 2;
    yDiag = m_parrBlock[COMP_Z_1]->ConnectY(2) - GRID_STEP / 4;
    m_parrBlock[TEXT_D] = new CSCTextBlock("D", xDiag, yDiag);

    yDiag = m_parrBlock[COMP_Z_2]->ConnectY(2) - GRID_STEP / 4;
    m_parrBlock[TEXT_E] = new CSCTextBlock("E", xDiag, yDiag);

    DataFromHw();
}

#else

void
CSCPateDriverDoc::CreateBlocks()
{
}

#endif

void
CSCPateDriverDoc::SetCpuRegBlkState(CSCCpuReg * pCR, bool bState)
{
    pCR->SetState(bState);

    switch (pCR->CircuitId()) {
     case CSCDpin96PinElectronics::CR_SEL_D:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateDriverDoc::MUX_SEL_D);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_HOLD_D:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateDriverDoc::MUX_HOLD_D);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_D_DIAG:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateDriverDoc::MUX_D_DIAG);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_SEL_D_FFEA:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateDriverDoc::MUX_SEL_D_FFEA);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_SEL_D_CFEA:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateDriverDoc::MUX_SEL_D_CFEA);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_SEL_D_FD:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateDriverDoc::MUX_SEL_D_FD);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_SEL_D_CD:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateDriverDoc::MUX_SEL_D_CD);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_SEL_EN_OR:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateDriverDoc::MUX_SEL_EN_OR);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_SEL_D_OR:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateDriverDoc::MUX_SEL_D_OR);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_SEL_D_BP:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateDriverDoc::MUX_SEL_D_BP);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_SEL_RT_D:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateDriverDoc::MUX_SEL_RT_D);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_SEL_RT_EN:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateDriverDoc::MUX_SEL_RT_EN);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_SEL_EN_BP:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateDriverDoc::MUX_SEL_EN_BP);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_SEL_SV_EN:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateDriverDoc::MUX_SEL_SV_EN);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_SEL_RT_SV:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateDriverDoc::MUX_SEL_RT_SV);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_D_XOR:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateDriverDoc::MUX_D_XOR);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_SEL_EN_CD:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateDriverDoc::MUX_SEL_EN_CD);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_SEL_EN_FD:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateDriverDoc::MUX_SEL_EN_FD);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_SEL_EN_CFEA:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateDriverDoc::MUX_SEL_EN_CFEA);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_SEL_EN_FFEA:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateDriverDoc::MUX_SEL_EN_FFEA);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_EN_DIAG:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateDriverDoc::MUX_EN_DIAG);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_HOLD_EN:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateDriverDoc::MUX_HOLD_EN);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_SEL_EN:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateDriverDoc::MUX_SEL_EN);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
     case CSCDpin96PinElectronics::CR_HOLD_SV:
         {
             CSCMux *pChild =
                 (CSCMux *) GetArrayBlock(CSCPateDriverDoc::MUX_HOLD_SV);
             pChild->
                 SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::
                          SWITCHED_OFF);
             break;
         }
    }
}

void
CSCPateDriverDoc::DataToHw()
{
    CSCBringupFrame *pMainFrame = GetMainFrame();
    int i;
    bool bCpuRegs[CSCDpin96PateDriver::DRV_CPU_REGISTERS];
    unsigned int uiDacs[CSCDpin96PateDriver::DRV_DACS];
    unsigned int uiBusData[CSCDpin96PateDriver::DRV_CPU_BUSES];

    for (i = DAC_DVH_DRV; i <= DAC_VTT_DRV; i++)
        uiDacs[i - DAC_DVH_DRV] =
            ((CSCDac *) (m_parrBlock[i]))->GetIntValue();

    for (i = REG_SEL_D_BP; i <= REG_CPU_SV; i++) {
        if (i == REG_HIZ_OVRD)
            continue;

        bCpuRegs[i - REG_SEL_D_BP] =
            ((bool) ((CSCCpuReg *) m_parrBlock[i])->GetState());
    }

    for (i = BUS_DZ; i <= BUS_EZ; i++)
        uiBusData[i - BUS_DZ] =
            ((CSCCpuBusBlue *) (m_parrBlock[i]))->GetIntValue();

    //CSCBuCommon::Str2Uint(uiData, ((CSCCpuBusBlue*)(m_parrBlock[i]))->GetBlockDataStr());

    pMainFrame->EnableDebug(false);
    ((CSCDpin96PateDriver *) GetDpin96Pate())->ToHW(uiDacs, bCpuRegs,
                                                    uiBusData);
    pMainFrame->EnableDebug(true);
}

void
CSCPateDriverDoc::DataFromHw()
{
    unsigned int uiDacDataArr[CSCDpin96PateDriver::DRV_DACS];
    memset(uiDacDataArr, 0, CSCDpin96PateDriver::DRV_DACS * sizeof(int));

    unsigned int uiBusData[CSCDpin96PateDriver::DRV_CPU_BUSES];
    memset(uiBusData, 0, CSCDpin96PateDriver::DRV_CPU_BUSES * sizeof(int));

    bool bCrData[CSCDpin96PateDriver::DRV_CPU_REGISTERS];

    memset(bCrData, 0, CSCDpin96PateDriver::DRV_CPU_REGISTERS * sizeof(bool));
    int i;

    CSCBringupFrame *pMainFrame = GetMainFrame();
    CSCPateDriverView *pPateDriverView = (CSCPateDriverView *) GetFirstView();
    wxClientDC dc(pPateDriverView->Drawing());

    dc.SetFont(pPateDriverView->GetFont());

    pMainFrame->EnableDebug(false);
    ((CSCDpin96PateDriver *) GetDpin96Pate())->FromHW(uiDacDataArr, bCrData,
                                                      uiBusData);
    pMainFrame->EnableDebug(true);


    for (i = DAC_DVH_DRV; i <= DAC_VTT_DRV; i++) {
        CSCDac *pDac = (CSCDac *) m_parrBlock[i];
        unsigned int uiVal = uiDacDataArr[i - DAC_DVH_DRV];

        pDac->SetIntValue(uiVal,
                          m_pPE->DacValToStr((CSCDpin96PinElectronics::EDac) pDac->CircuitId(), uiVal, GetMainFrame()->GetReadDataRadix()), 
						  &dc);
    }

    for (i = REG_SEL_D_BP; i <= REG_CPU_SV; i++) {
        if (i == REG_HIZ_OVRD)
            continue;

        SetCpuRegBlkState(((CSCCpuReg *) m_parrBlock[i]),
                          bCrData[i - REG_SEL_D_BP]);
    }

    CSCBuCommon::EDataRadix radix = pMainFrame->GetReadDataRadix();
    if (radix == CSCBuCommon::DATA_FLOAT)
        radix = CSCBuCommon::DATA_HEX;

    for (i = BUS_DZ; i <= BUS_EN_CFEA; i++) {
        CSCCpuBusBlue *pCpuBus = (CSCCpuBusBlue *) m_parrBlock[i];
        unsigned int uiVal = uiBusData[i - BUS_DZ];

        pCpuBus->SetIntValue(uiVal, CSCBuCommon::Uint2Str(uiVal, radix), &dc);
    }
    pPateDriverView->Drawing()->Refresh();
}
