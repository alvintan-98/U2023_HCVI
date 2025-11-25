// VenusDoc.cpp: implementation of the CSCVenusDoc class.
//
//////////////////////////////////////////////////////////////////////

#ifdef BU_WXWIN_2_8
#include <wx/dcclient.h>
#endif

#include "VenusDoc.h"
#include "VenusView.h"
#include "DcElement.h"
#include <wx/gdicmn.h>
#include "Block.h"
#include "BringupFrame.h"


#ifndef EMULATOR
   #include <stdint.h>  //contains declaration for uint64_t
#endif

//===============================================================================
//              CSCPateDoc 
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCPateDoc, CSCDiagramDoc)

CSCPateDoc::CSCPateDoc()
{

}


CSCPateDoc::CSCPateDoc(CSCInstDpin96 * pInstDpin96, int iPin):
CSCDiagramDoc(pInstDpin96),
m_iPin(iPin),
m_pPate(NULL)
{
	m_pPE = pInstDpin96->getDpin96Pins()->GetPinElectronics(iPin, this);
}

CSCPateDoc::~CSCPateDoc()
{
	m_pPE->RemoveDoc(this);
    delete m_pPate;
}


int
CSCPateDoc::GetSelectedVoltageRange(int iCircuitId)
{
    return m_pPE->GetDacGroupVRange(iCircuitId);
}

bool
CSCPateDoc::SetDacLvl(CSCDac * pDac, double dVal, int iVoltageRange)
{
    CSCDpin96PinElectronics::EDac dacId = (CSCDpin96PinElectronics::EDac) pDac->CircuitId();

    GetMainFrame()->EnableDebug(false);
	m_pPE->SetDacLevel(this, dacId, dVal, (CSCDpin96PinElectronics::EVoltageRange) iVoltageRange);
    GetMainFrame()->EnableDebug(true);

    CSCDiagramView *pView = (CSCDiagramView *) GetFirstView();
    wxClientDC dc(pView->Drawing());

    dc.SetFont(pView->GetFont());

#ifdef EMULATOR
    unsigned int uiVal =
        (unsigned int) ((dVal + 0.5) /
                        (4.0 / CSCDpin96PinElectronics::sm_uiDacRawDataMax));
#else
    unsigned int uiVal =
        DocInstDpin96()->BuDpin96CardImpPtr()->
        convertVoltToHex(iVoltageRange, dVal);
#endif

    pDac->SetIntValue(uiVal, m_pPE->DacValToStr(dacId, uiVal, GetMainFrame()->GetReadDataRadix()), &dc);

    return true;
}

bool
CSCPateDoc::SetDacGroupRange(CSCDac * pDac, int iVoltageRange)
{
    CSCDpin96PinElectronics::EDac eDac = (CSCDpin96PinElectronics::EDac) pDac->CircuitId();
    CSCDpin96PinElectronics::EDacLevelGroup eLvlGrp = CSCDpin96PinElectronics::sm_DacLevelGroup[eDac];
    unsigned int uiValArr[3] = { 0 };

    GetMainFrame()->EnableDebug(false);

	m_pPE->WriteDacLvlGrpRangeIndex(this, eLvlGrp, iVoltageRange);

    GetMainFrame()->EnableDebug(true);

    CSCVenusView *pVenusView = (CSCVenusView *) GetFirstView();
    wxClientDC dc(pVenusView->Drawing());

    dc.SetFont(pVenusView->GetFont());


    for (int i = 0; i < 3; i++) {
        CSCDpin96PinElectronics::EDac dac = CSCDpin96PinElectronics::sm_LevelGroupDacs[eLvlGrp][i];

		if(dac!=CSCDpin96PinElectronics::DAC_NULL) {
			CSCDac *pDac = (CSCDac *) m_parrBlock[FirstDacBlkIndex() + (dac - m_pPate->FirstDac())];
			pDac->SetIntValue(pDac->GetIntValue(), 
							  m_pPE->DacValToStr((CSCDpin96PinElectronics::EDac) pDac->CircuitId(), 
												 uiValArr[i],
												  GetMainFrame()->GetReadDataRadix()), 
							  &dc);
		}
    }
    return true;
}


void
CSCPateDoc::SetCpuRegState(CSCCpuReg * pCR, bool bState)
{
    GetMainFrame()->EnableDebug(false);
    m_pPE->WriteCpuRegister(this, (CSCDpin96PinElectronics::ECpuRegister) pCR->CircuitId(),
                            bState);
    GetMainFrame()->EnableDebug(true);

    SetCpuRegBlkState(pCR, bState);
}


bool
CSCPateDoc::SetCpuBusVal(CSCCpuBusBlue * pBus, wxString str)
{
    unsigned int uiVal;

    if (!CSCBuCommon::Str2Uint(uiVal, str))
        return false;

    GetMainFrame()->EnableDebug(false);
    m_pPE->WriteCpuRegister(this, (CSCDpin96PinElectronics::ECpuRegister) (pBus->CircuitId()),
                       uiVal);
    GetMainFrame()->EnableDebug(true);

    CSCBuCommon::EDataRadix radix = GetMainFrame()->GetReadDataRadix();
    if (radix == CSCBuCommon::DATA_FLOAT)
        radix = CSCBuCommon::DATA_HEX;

    str = CSCBuCommon::Uint2Str(uiVal, radix);
    CSCDiagramView *pView = (CSCDiagramView *) GetFirstView();
    wxClientDC dc(pView->Drawing());

    dc.SetFont(pView->GetFont());

    pBus->SetIntValue(uiVal, str, &dc);
    return true;
}

bool
CSCPateDoc::CompareDocParams(wxString & strViewTitle,
                             CSCInstDpin96 * pInstDpin96, int iPin)
{
    return CSCDiagramDoc::CompareDocParams(strViewTitle, pInstDpin96) &&
        m_iPin == iPin;
}

void
CSCPateDoc::ShowDataByRadix()
{
    CSCDiagramView *pView = (CSCDiagramView *) GetFirstView();
    CSCBuCommon::EDataRadix radix = pView->getViewDataRadix();
    wxClientDC dc(pView->Drawing());

    dc.SetFont(pView->GetFont());

    unsigned int uiData;
    int i;
    int iFirstBlkIndex = FirstDacBlkIndex();
    int iFirstDac = GetDpin96Pate()->FirstDac();

    if (iFirstBlkIndex != -1) {
        for (i = iFirstBlkIndex; i <= LastDacBlkIndex(); i++) {
            uiData = ((CSCDac *) m_parrBlock[i])->GetIntValue();
            ((CSCDac *) m_parrBlock[i])->
                SetBlockDataStr(
					m_pPE->DacValToStr((CSCDpin96PinElectronics::EDac)(iFirstDac + (i - iFirstBlkIndex)), uiData, radix),
                                &dc);
        }
    }

    if (radix != CSCBuCommon::DATA_FLOAT && FirstBusBlkIndex() != -1) {
        for (i = FirstBusBlkIndex(); i <= LastBusBlkIndex(); i++) {
            uiData = ((CSCCpuBusBlue *) m_parrBlock[i])->GetIntValue();
            ((CSCCpuBusBlue *) m_parrBlock[i])->
                SetBlockDataStr(CSCBuCommon::Uint2Str(uiData, radix), &dc);
        }
    }
}

void 
CSCPateDoc::UpdateDacIntValue(unsigned int iPin, int eDac, unsigned int uiVal)
{
	if(eDac < m_pPate->FirstDac() || eDac - m_pPate->FirstDac() + FirstDacBlkIndex() > LastDacBlkIndex())
		return;

	CSCDac *pDac = (CSCDac *) m_parrBlock[FirstDacBlkIndex() + (eDac - m_pPate->FirstDac())];

    CSCVenusView *pVenusView = (CSCVenusView *) GetFirstView();
    wxClientDC dc(pVenusView->Drawing());

    dc.SetFont(pVenusView->GetFont());

	int iRad = pVenusView->getViewDataRadix();
	wxString str = m_pPE->DacValToStr((CSCDpin96PinElectronics::EDac) pDac->CircuitId(), uiVal, (CSCBuCommon::EDataRadix)iRad);

    pDac->SetIntValue(	uiVal, str.c_str(), &dc);
}

void 
CSCPateDoc::UpdateDacLvlGrpRangeIndex(unsigned int iPin, int eDacLvlGrp, int iRangeIndex)
{
	int eDac = CSCDpin96PinElectronics::sm_LevelGroupDacs[eDacLvlGrp][0];

	if(eDac < m_pPate->FirstDac() || eDac - m_pPate->FirstDac() + FirstDacBlkIndex() > LastDacBlkIndex())
		return;

    CSCVenusView *pVenusView = (CSCVenusView *) GetFirstView();
    wxClientDC dc(pVenusView->Drawing());

    dc.SetFont(pVenusView->GetFont());

    for (int i = 0; i < 3 && 
		  CSCDpin96PinElectronics::sm_LevelGroupDacs[eDacLvlGrp][i]!=CSCDpin96PinElectronics::DAC_NULL; i++) {
       CSCDac *pDc = (CSCDac *) m_parrBlock[FirstDacBlkIndex() + (eDac - m_pPate->FirstDac())];

	   pDc->SetIntValue(pDc->GetIntValue(), m_pPE->DacValToStr((CSCDpin96PinElectronics::EDac) pDc->CircuitId(), pDc->GetIntValue(), (CSCBuCommon::EDataRadix)pVenusView->getViewDataRadix()), &dc);
	   eDac++;
    }
}

void 
CSCPateDoc::UpdateCpuRegValue(CSCDpin96PinElectronics *pPe, int eCpuReg, unsigned int uiVal)
{
	CSCVenusView *pVenusView = (CSCVenusView *) GetFirstView();
	wxClientDC dc(pVenusView->Drawing());

	dc.SetFont(pVenusView->GetFont());

	int i = FirstBusBlkIndex();
	if(i >= 0)
	{
		for (; i <= LastBusBlkIndex(); i++) 
		{
			CSCCpuBusBlue* pCpuBus = (CSCCpuBusBlue *) m_parrBlock[i];
	
			if(eCpuReg == pCpuBus->CircuitId()) 
			{
				CSCBuCommon::EDataRadix radix = pVenusView->getViewDataRadix();
				if (radix == CSCBuCommon::DATA_FLOAT)
					radix = CSCBuCommon::DATA_HEX;

				pCpuBus->SetIntValue(uiVal, CSCBuCommon::Uint2Str(uiVal,radix), &dc);
				return;
			}
		}
	}

	i = FirstRegBlkIndex();
	if(i >= 0)
	{
		for (; i <= LastRegBlkIndex(); i++) 
		{
			CSCCpuReg* pCpuReg = (CSCCpuReg *) m_parrBlock[i];
	
			if(eCpuReg == pCpuReg->CircuitId()) 
			{
				SetCpuRegBlkState(pCpuReg, !!uiVal);
				return;
			}
		}
	}
}


void 
CSCPateDoc::setCpuRegister(CSCDpin96PinElectronics::ECpuRegister eCpuRegister, unsigned int uiData)
{
	m_pPE->setCpuRegister(eCpuRegister,uiData);
}


//===============================================================================
//              CSCVenusDoc 
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCVenusDoc, CSCPateDoc)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
    CSCVenusDoc::CSCVenusDoc()
{
}

CSCVenusDoc::CSCVenusDoc(CSCInstDpin96 * pInstDpin96, int iPin):
CSCPateDoc(pInstDpin96, iPin)
{
    m_pPate = new CSCVenus(pInstDpin96, m_iPin, m_pPE, this);
}

CSCVenusDoc::~CSCVenusDoc()
{
    ClearDiagram();
}

#include <algorithm>
#include <functional>
using namespace std;

void
CSCVenusDoc::Draw(wxDC * pDc)   //SB
{
    assert(pDc);
    CSCDcElement::SetDC((CSCDC *) pDc);

#ifndef BLOCK_TEST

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

#else
//BLOCK_TEST
/*
   pDc->SetBackgroundMode(wxSOLID );
   //wxLogDebug("BackgroundMode = %s", pDc->GetBackgroundMode()==wxSOLID? "wxSOLID" : "wxTRANSPARENT") ;

   pDc->SetTextForeground(*wxRED);
   pDc->SetTextBackground(*wxGREEN);
*/

    int i;

    for (i = 0; i < BlockCount(); i++) {
        m_parrBlock[i]->Draw();
    }
#endif
}

#if 0                           //SB
void
CSCVenusDoc::Draw(wxDC * pDc)
{
    assert(pDc);
    CSCDcElement::SetDC((CSCDC *) pDc);

#if 0
    wxCoord x = 0;
    wxCoord y = 0;
    wxCoord width = 40;
    wxCoord height = 20;
    double start = 0;
    double end = 90;

#ifdef __WXGTK__
    width--;
    height--;
#endif

// pDc->DrawEllipticArc(x, y, width, height, start, end);
    pDc->DrawLine(10, 10, 20, 20);
    return;
#if 0
    wxPen pn = wxPen(*wxBLACK_PEN);

    pn.SetCap(wxCAP_ROUND);
    pDc->SetPen(pn);
    pDc->DrawLine(10, 11, 13, 11);
    pDc->DrawLine(11, 10, 11, 13);

    pn.SetCap(wxCAP_PROJECTING);
    pDc->SetPen(pn);
    pDc->DrawLine(10, 21, 13, 21);
    pDc->DrawLine(11, 20, 11, 23);

    pn.SetCap(wxCAP_BUTT);
    pDc->SetPen(pn);
    pDc->DrawLine(10, 31, 13, 31);
    pDc->DrawLine(11, 30, 11, 33);

    return;

    LineDirTest(pDc);
    return;

// pDc->DrawLine(100, 200, 300, 200);
// pDc->DrawLine(200, 100, 200, 300);

    wxCoord x = 200 - 40;
    wxCoord y = 200 - 20;
    wxCoord width = 80;
    wxCoord height = 41;

    double start = -90;
    double end = 90;

// wxPen pn = wxPen(*wxRED, 1, wxSOLID);
    pn.SetCap(wxCAP_PROJECTING);        //wxCAP_BUTT

    pDc->SetPen(pn);


    pDc->DrawEllipticArc(0, 10, width, height, start, end);

// wxNullPen.SetColour(pDc->GetBackground().GetColour());
// wxNullPen.SetColour(*wxRED);
// pDc->SetBrush(wxNullBrush);


// pDc->DrawLine(40, 0, 40, 50);

// pDc->DrawRectangle(40, 0, 2, 50);
/*
   wxPoint *pnts = new wxPoint[4];
   pnts[0] = wxPoint(38,0);
   pnts[1] = wxPoint(40,0);
   pnts[2] = wxPoint(40,50);
   pnts[3] = wxPoint(38,50);

// pDc->DrawRectangle(40, 0, 2, 50);
   pDc->DrawPolygon(4,pnts,0,0, wxWINDING_RULE);
*/

    wxCoord x1 = 200 - 10;
    wxCoord y1 = 200 - 20;
    wxCoord width1 = 20;
    wxCoord height1 = 40;

    wxCoord d = 10;

// pDc->DrawEllipticArc(x1, y1, width1, height1, start, end);

    return;



// pDc->DrawRotatedText("ABC", 100, 100, 90);
// pDc->DrawText("ABC", 100, 100);
// pDc->DrawLine(17, 10, 28, 10);
// return;
#endif
#endif
    //wxPen pen = pDc->GetPen();
    //wxLogDebug("Cap style : %s\n", pen.GetCap() == wxCAP_ROUND ? "wxCAP_ROUND" : (pen.GetCap() == wxCAP_PROJECTING ? "wxCAP_PROJECTING" : "wxCAP_BUTT"));
    //wxLogDebug("Join style : %s\n", pen.GetJoin() == wxJOIN_BEVEL ? "wxJOIN_BEVEL" : (pen.GetJoin() == wxJOIN_ROUND ? "wxJOIN_ROUND" : "wxJOIN_MITER"));

    int i;

    for (i = 0; i < BlockCount(); i++) {
        m_parrBlock[i]->Draw();
    }


// CSCBlock** pEnd = &m_parrBlock[0] + BlockCount();
// for_each( &m_parrBlock[0],  pEnd, mem_fun(&CSCBlock::Draw));

#ifndef BLOCK_TEST
    wxPen pen = pDc->GetPen();

    pen.SetColour(wxColour(0xDD, 0x9, 0x7));
    pDc->SetPen(pen);

    for (i = 0; i < WireCount(); i++)
        m_parrWire[i]->Draw();
#endif
}
#endif //SB


#ifndef BLOCK_TEST
void
CSCVenusDoc::CreateBlocks()
{
    CSCBlock::setBlockScale(2.0);

    wxCoord GRID_STEP = CSCBlock::Unit(CONNECTION_STEP);

    wxCoord FIRST_X_BLK = GRID_STEP * 10;
    wxCoord FIRST_Y_BLK = GRID_STEP * 7;
    wxCoord LAST_POINT_IN_VIEW_X = GRID_STEP * 50;

    m_parrBlock = new CSCBlock *[BLOCKS];
    m_parrWire = new CSCWire *[WIRES];

    wxCoord xDiag;
    wxCoord yDiag;
    wxCoord x1, y1, x2, y2, x3, y3, x4, y4;
    wxPoint *pt;

    xDiag = FIRST_X_BLK;
    yDiag = FIRST_Y_BLK;
    m_parrBlock[PORT_DATA] = new CSCPortClr("DATA",
                                            CSCBlkLabel::LBL_LEFT,
                                            xDiag, yDiag,
                                            CSCBlock::CONNECT_0,
                                            CSCBlock::ORIGIN);

    xDiag = m_parrBlock[PORT_DATA]->ConnectX(0) + GRID_STEP;
    yDiag = m_parrBlock[PORT_DATA]->ConnectY(0);
    m_parrBlock[BUS_WIDTH_DATA] = new CSCBusWidth("2",
                                                  CSCBlkLabel::LBL_BOTTOM,
                                                  xDiag, yDiag,
                                                  CSCBlock::CONNECT_0,
                                                  CSCBlock::ORIGIN);

    x1 = m_parrBlock[PORT_DATA]->ConnectX(0);
    y1 = m_parrBlock[PORT_DATA]->ConnectY(0);
    x2 = m_parrBlock[BUS_WIDTH_DATA]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_PORT_DATA_TO_BUS_WIDTH_DATA] = new CSCWire(2, pt);

    xDiag = m_parrBlock[BUS_WIDTH_DATA]->ConnectX(1) + GRID_STEP * 2;
    yDiag = m_parrBlock[BUS_WIDTH_DATA]->ConnectY(1);
    m_parrBlock[DELAY_DATA] = new CSCDelay(xDiag, yDiag,
                                           CSCBlock::CONNECT_0,
                                           CSCBlock::ORIGIN);

    x1 = m_parrBlock[BUS_WIDTH_DATA]->ConnectX(1);
    y1 = m_parrBlock[BUS_WIDTH_DATA]->ConnectY(1);
    x2 = m_parrBlock[DELAY_DATA]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_BUS_WIDTH_DATA_TO_DELAY_DATA] = new CSCWire(2, pt);

    xDiag = m_parrBlock[DELAY_DATA]->ConnectX(1) + GRID_STEP * 8;
    yDiag = m_parrBlock[DELAY_DATA]->ConnectY(1) + GRID_STEP;
    m_parrBlock[DRIVER] = new CSCDriverVn(xDiag, yDiag,
                                          CSCBlock::CONNECT_0,
                                          CSCBlock::ORIGIN);

    x1 = m_parrBlock[DELAY_DATA]->ConnectX(1);
    y1 = m_parrBlock[DELAY_DATA]->ConnectY(1);
    x2 = x1 + GRID_STEP * 7;
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[DRIVER]->ConnectY(0);
    x4 = m_parrBlock[DRIVER]->ConnectX(0);
    y4 = y3;
    pt = new wxPoint[4];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    pt[3] = wxPoint(x4, y4);
    m_parrWire[WIRE_FROM_DELAY_DATA_TO_DRIVER] = new CSCWire(4, pt);

    xDiag = m_parrBlock[DRIVER]->ConnectX(5) - GRID_STEP * 2;
    yDiag = m_parrBlock[DRIVER]->ConnectY(5) - GRID_STEP * 3;
    m_parrBlock[DAC_DVL] = new CSCDacClr(CSCDpin96PinElectronics::DAC_DVL, "DVL", "0",
                                         CSCBlkLabel::LBL_LEFT,
                                         xDiag, yDiag,
                                         CSCBlock::CONNECT_0,
                                         CSCBlock::ORIGIN);

    x1 = m_parrBlock[DRIVER]->ConnectX(5);
    y1 = m_parrBlock[DRIVER]->ConnectY(5);
    x2 = x1;
    y2 = m_parrBlock[DAC_DVL]->ConnectY(0);
    x3 = m_parrBlock[DAC_DVL]->ConnectX(0);
    y3 = y2;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_DRIVER_TO_DAC_DVL] = new CSCWire(3, pt);

    xDiag = m_parrBlock[DAC_DVL]->ConnectX(0);
    yDiag = m_parrBlock[DRIVER]->ConnectY(4) - GRID_STEP * 6;
    m_parrBlock[DAC_DVH] = new CSCDacClr(CSCDpin96PinElectronics::DAC_DVH, "DVH", "0",
                                         CSCBlkLabel::LBL_LEFT,
                                         xDiag, yDiag,
                                         CSCBlock::CONNECT_0,
                                         CSCBlock::ORIGIN);

    x1 = m_parrBlock[DRIVER]->ConnectX(4);
    y1 = m_parrBlock[DRIVER]->ConnectY(4);
    x2 = x1;
    y2 = m_parrBlock[DAC_DVH]->ConnectY(0);
    x3 = m_parrBlock[DAC_DVH]->ConnectX(0);
    y3 = y2;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_DRIVER_TO_DAC_DVH] = new CSCWire(3, pt);

    xDiag = m_parrBlock[DAC_DVL]->ConnectX(0);
    yDiag = m_parrBlock[DRIVER]->ConnectY(2) + GRID_STEP * 3;
    m_parrBlock[DAC_VTT] = new CSCDacClr(CSCDpin96PinElectronics::DAC_VTT, "VTT", "0",
                                         CSCBlkLabel::LBL_LEFT,
                                         xDiag, yDiag,
                                         CSCBlock::CONNECT_0,
                                         CSCBlock::ORIGIN);

    x1 = m_parrBlock[DRIVER]->ConnectX(2);
    y1 = m_parrBlock[DRIVER]->ConnectY(2);
    x2 = x1;
    y2 = m_parrBlock[DAC_VTT]->ConnectY(0);
    x3 = m_parrBlock[DAC_VTT]->ConnectX(0);
    y3 = y2;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_DRIVER_TO_DAC_VTT] = new CSCWire(3, pt);

    xDiag = m_parrBlock[DELAY_DATA]->ConnectX(0);
    yDiag = m_parrBlock[DRIVER]->ConnectY(1) + GRID_STEP;
    m_parrBlock[DELAY_EN] = new CSCDelay(xDiag, yDiag,
                                         CSCBlock::CONNECT_0,
                                         CSCBlock::ORIGIN);

    x1 = m_parrBlock[DELAY_EN]->ConnectX(1);
    y1 = m_parrBlock[DELAY_EN]->ConnectY(1);
    x2 = x1 + GRID_STEP * 7;
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[DRIVER]->ConnectY(1);
    x4 = m_parrBlock[DRIVER]->ConnectX(1);
    y4 = y3;
    pt = new wxPoint[4];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    pt[3] = wxPoint(x4, y4);
    m_parrWire[WIRE_FROM_DRIVER_TO_DELAY_EN] = new CSCWire(4, pt);

    xDiag = m_parrBlock[BUS_WIDTH_DATA]->ConnectX(1);
    yDiag = m_parrBlock[DELAY_EN]->ConnectY(1);
    m_parrBlock[BUS_WIDTH_EN] = new CSCBusWidth("2",
                                                CSCBlkLabel::LBL_BOTTOM,
                                                xDiag, yDiag,
                                                CSCBlock::CONNECT_1,
                                                CSCBlock::ORIGIN);

    x1 = m_parrBlock[BUS_WIDTH_EN]->ConnectX(1);
    y1 = m_parrBlock[BUS_WIDTH_EN]->ConnectY(1);
    x2 = m_parrBlock[DELAY_EN]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_BUS_WIDTH_EN_TO_DELAY_EN] = new CSCWire(2, pt);

    xDiag = m_parrBlock[PORT_DATA]->ConnectX(0);
    yDiag = m_parrBlock[BUS_WIDTH_EN]->ConnectY(0);
    m_parrBlock[PORT_EN] = new CSCPortClr("EN",
                                          CSCBlkLabel::LBL_LEFT,
                                          xDiag, yDiag,
                                          CSCBlock::CONNECT_0,
                                          CSCBlock::ORIGIN);

    x1 = m_parrBlock[BUS_WIDTH_EN]->ConnectX(0);
    y1 = m_parrBlock[BUS_WIDTH_EN]->ConnectY(0);
    x2 = m_parrBlock[PORT_EN]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_BUS_WIDTH_EN_TO_PORT_EN] = new CSCWire(2, pt);

    xDiag = m_parrBlock[DRIVER]->ConnectX(3) + GRID_STEP * 2;
    yDiag = m_parrBlock[DRIVER]->ConnectY(3);
    m_parrBlock[PORT_DOUT] = new CSCPortClr("DOUT",
                                            CSCBlkLabel::LBL_RIGHT,
                                            xDiag, yDiag,
                                            CSCBlock::CONNECT_0,
                                            CSCBlock::FLIP_H);

    x1 = m_parrBlock[DRIVER]->ConnectX(3);
    y1 = m_parrBlock[DRIVER]->ConnectY(3);
    x2 = m_parrBlock[PORT_DOUT]->ConnectX(0);
    y2 = m_parrBlock[PORT_DOUT]->ConnectY(0);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_DRIVER_TO_PORT_DOUT] = new CSCWire(2, pt);

    xDiag = m_parrBlock[DRIVER]->ConnectX(3) + GRID_STEP;
    yDiag = m_parrBlock[DRIVER]->ConnectY(3);
    m_parrBlock[INTERSECT_DOUT] = new CSCIntersection(xDiag, yDiag);

    xDiag = m_parrBlock[DRIVER]->ConnectX(3) + GRID_STEP;
    yDiag = m_parrBlock[DAC_VTT]->ConnectY(0) + GRID_STEP;
    m_parrBlock[INTERSECT_SENSE] = new CSCIntersection(xDiag, yDiag);

    xDiag = m_parrBlock[DRIVER]->ConnectX(2);
    yDiag = m_parrBlock[DAC_VTT]->ConnectY(0) + GRID_STEP * 4;
    m_parrBlock[COMP_CVB] = new CSCComparator(xDiag, yDiag,
                                              CSCBlock::CONNECT_0,
                                              CSCBlock::ROTATE_180);

    xDiag = m_parrBlock[PORT_DOUT]->ConnectX(0);
    yDiag = m_parrBlock[COMP_CVB]->ConnectY(1);
    m_parrBlock[DAC_CVB] = new CSCDacClr(CSCDpin96PinElectronics::DAC_CVB, "CVB", "0",
                                         CSCBlkLabel::LBL_RIGHT,
                                         xDiag, yDiag,
                                         CSCBlock::CONNECT_0,
                                         CSCBlock::FLIP_H);

    x1 = m_parrBlock[COMP_CVB]->ConnectX(1);
    y1 = m_parrBlock[COMP_CVB]->ConnectY(1);
    x2 = m_parrBlock[DAC_CVB]->ConnectX(0);
    y2 = m_parrBlock[DAC_CVB]->ConnectY(0);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_COMP_CVB_TO_DAC_CVB] = new CSCWire(2, pt);

    xDiag = m_parrBlock[DRIVER]->ConnectX(3) + GRID_STEP;
    yDiag = m_parrBlock[COMP_CVB]->ConnectY(0);
    m_parrBlock[INTERSECT_CVB] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[COMP_CVB]->ConnectX(0);
    y2 = m_parrBlock[COMP_CVB]->ConnectY(0);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_COMP_CVB_TO_INTERSECT_CVB] = new CSCWire(2, pt);

    xDiag = m_parrBlock[COMP_CVB]->ConnectX(2) - GRID_STEP * 3;
    yDiag = m_parrBlock[COMP_CVB]->ConnectY(2);
    m_parrBlock[MUX_COMP_B] = new CSCMultiplexer(xDiag, yDiag,
                                                 CSCBlock::CONNECT_0,
                                                 CSCBlock::FLIP_H);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[COMP_CVB]->ConnectX(2);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_COMP_CVB_TO_MUX_COMP_B] = new CSCWire(2, pt);

    xDiag = m_parrBlock[PORT_DATA]->ConnectX(0);
    yDiag = m_parrBlock[MUX_COMP_B]->ConnectY(2);
    m_parrBlock[PORT_COMP_B] = new CSCPortClr("COMP_B", CSCBlkLabel::LBL_LEFT,
                                              xDiag, yDiag,
                                              CSCBlock::CONNECT_0,
                                              CSCBlock::ORIGIN);

    xDiag = m_parrBlock[PORT_COMP_B]->ConnectX(0) + GRID_STEP;
    yDiag = m_parrBlock[PORT_COMP_B]->ConnectY(0);
    m_parrBlock[BUS_WIDTH_COMP_B] =
        new CSCBusWidth("2", CSCBlkLabel::LBL_BOTTOM, xDiag, yDiag,
                        CSCBlock::CONNECT_1, CSCBlock::FLIP_H);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[PORT_COMP_B]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_PORT_COMP_B_TO_BUS_WIDTH_COMP_B] =
        new CSCWire(2, pt);

    xDiag = m_parrBlock[BUS_WIDTH_COMP_B]->ConnectX(0) + GRID_STEP;
    yDiag = m_parrBlock[BUS_WIDTH_COMP_B]->ConnectY(0);
    m_parrBlock[DELAY_COMP_B] = new CSCDelay(xDiag, yDiag,
                                             CSCBlock::CONNECT_1,
                                             CSCBlock::FLIP_H);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[BUS_WIDTH_COMP_B]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_BUS_WIDTH_COMP_B_TO_DELAY_COMP_B] =
        new CSCWire(2, pt);

    x1 = m_parrBlock[MUX_COMP_B]->ConnectX(2);
    y1 = m_parrBlock[MUX_COMP_B]->ConnectY(2);
    x2 = m_parrBlock[DELAY_COMP_B]->ConnectX(0);
    y2 = m_parrBlock[DELAY_COMP_B]->ConnectY(0);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_COMP_B_TO_DELAY_COMP_B] = new CSCWire(2, pt);

////
    xDiag = m_parrBlock[DRIVER]->ConnectX(2);
    yDiag = m_parrBlock[COMP_CVB]->ConnectY(0) + GRID_STEP * 3;
    m_parrBlock[COMP_CVA] = new CSCComparator(xDiag, yDiag,
                                              CSCBlock::CONNECT_0,
                                              CSCBlock::FLIP_H);

    xDiag = m_parrBlock[PORT_DOUT]->ConnectX(0);
    yDiag = m_parrBlock[COMP_CVA]->ConnectY(1);
    m_parrBlock[DAC_CVA] = new CSCDacClr(CSCDpin96PinElectronics::DAC_CVA, "CVA", "0",
                                         CSCBlkLabel::LBL_RIGHT,
                                         xDiag, yDiag,
                                         CSCBlock::CONNECT_0,
                                         CSCBlock::FLIP_H);

    x1 = m_parrBlock[COMP_CVA]->ConnectX(1);
    y1 = m_parrBlock[COMP_CVA]->ConnectY(1);
    x2 = m_parrBlock[DAC_CVA]->ConnectX(0);
    y2 = m_parrBlock[DAC_CVA]->ConnectY(0);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_COMP_CVA_TO_DAC_CVA] = new CSCWire(2, pt);

    xDiag = m_parrBlock[DRIVER]->ConnectX(3) + GRID_STEP;
    yDiag = m_parrBlock[COMP_CVA]->ConnectY(0);
    m_parrBlock[INTERSECT_CVA] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[COMP_CVA]->ConnectX(0);
    y2 = m_parrBlock[COMP_CVA]->ConnectY(0);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_COMP_CVA_TO_INTERSECT_CVA] = new CSCWire(2, pt);

/////////////////////////////////////////////////////////////

    xDiag = m_parrBlock[MUX_COMP_B]->ConnectX(0);
    yDiag = m_parrBlock[COMP_CVA]->ConnectY(2);
    m_parrBlock[MUX_COMP_A] = new CSCMultiplexer(xDiag, yDiag,
                                                 CSCBlock::CONNECT_0,
                                                 CSCBlock::FLIP_H);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[COMP_CVA]->ConnectX(2);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_COMP_CVA_TO_MUX_COMP_A] = new CSCWire(2, pt);

    xDiag = m_parrBlock[PORT_DATA]->ConnectX(0);
    yDiag = m_parrBlock[MUX_COMP_A]->ConnectY(2);
    m_parrBlock[PORT_COMP_A] = new CSCPortClr("COMP_A", CSCBlkLabel::LBL_LEFT,
                                              xDiag, yDiag,
                                              CSCBlock::CONNECT_0,
                                              CSCBlock::ORIGIN);

    xDiag = m_parrBlock[PORT_COMP_A]->ConnectX(0) + GRID_STEP;
    yDiag = m_parrBlock[PORT_COMP_A]->ConnectY(0);
    m_parrBlock[BUS_WIDTH_COMP_A] =
        new CSCBusWidth("2", CSCBlkLabel::LBL_BOTTOM, xDiag, yDiag,
                        CSCBlock::CONNECT_1, CSCBlock::FLIP_H);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[PORT_COMP_A]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_PORT_COMP_A_TO_BUS_WIDTH_COMP_A] =
        new CSCWire(2, pt);

    xDiag = m_parrBlock[BUS_WIDTH_COMP_A]->ConnectX(0) + GRID_STEP;
    yDiag = m_parrBlock[BUS_WIDTH_COMP_A]->ConnectY(0);
    m_parrBlock[DELAY_COMP_A] = new CSCDelay(xDiag, yDiag,
                                             CSCBlock::CONNECT_1,
                                             CSCBlock::FLIP_H);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[BUS_WIDTH_COMP_A]->ConnectX(0);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_BUS_WIDTH_COMP_A_TO_DELAY_COMP_A] =
        new CSCWire(2, pt);

    x1 = m_parrBlock[MUX_COMP_A]->ConnectX(2);
    y1 = m_parrBlock[MUX_COMP_A]->ConnectY(2);
    x2 = m_parrBlock[DELAY_COMP_A]->ConnectX(0);
    y2 = m_parrBlock[DELAY_COMP_A]->ConnectY(0);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_COMP_A_TO_DELAY_COMP_A] = new CSCWire(2, pt);

    xDiag = m_parrBlock[DAC_CVA]->ConnectX(0) - GRID_STEP;
    yDiag = m_parrBlock[DAC_CVA]->ConnectY(0) + GRID_STEP * 2;
    m_parrBlock[SWITCH_SV] =
        new CSCVenusSwitch(CSCDpin96PinElectronics::CR_CPU_SV, const_cast<char *> ("SV"), const_cast<char *> ("?"),
                           CSCSwitchState::SWITCHED_UNKNOWN,
                           CSCBlkLabel::LBL_LEFT, xDiag, yDiag,
                           CSCBlock::CONNECT_1, CSCBlock::ROTATE_90);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[PORT_DOUT]->ConnectY(0);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_INTERSECT_DOUT_TO_SWITCH_SV] = new CSCWire(2, pt);

/////////////////////...................///////////////////////////
    xDiag = m_parrBlock[DELAY_COMP_A]->ConnectX(0);
    yDiag = m_parrBlock[SWITCH_SV]->ConnectY(0) + GRID_STEP * 2;
    m_parrBlock[PMU_MODULE] = new CSCPmuModule(CSCBlkLabel::LBL_BOTTOM,
                                               xDiag, yDiag,
                                               CSCBlock::CONNECT_4,
                                               CSCBlock::ORIGIN);

    xDiag = m_parrBlock[PMU_MODULE]->ConnectX(0) - GRID_STEP * 4;
    yDiag = m_parrBlock[PMU_MODULE]->ConnectY(0) - GRID_STEP * 3;
    m_parrBlock[DAC_V_FI] =
        new CSCDacClr(CSCDpin96PinElectronics::DAC_V_FI, "V-FI", "-0.500000",
                      CSCBlkLabel::LBL_LEFT, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1 + GRID_STEP * 3;
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[PMU_MODULE]->ConnectY(0);
    x4 = m_parrBlock[PMU_MODULE]->ConnectX(0);
    y4 = y3;
    pt = new wxPoint[4];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    pt[3] = wxPoint(x4, y4);
    m_parrWire[WIRE_FROM_PMU_MODULE_TO_DAC_V_FI] = new CSCWire(4, pt);

    xDiag = m_parrBlock[DAC_V_FI]->ConnectX(0);
    yDiag = m_parrBlock[PMU_MODULE]->ConnectY(1) - GRID_STEP;
    m_parrBlock[DAC_V_FV] =
        new CSCDacClr(CSCDpin96PinElectronics::DAC_V_FV, "V-FV", "-0.500000",
                      CSCBlkLabel::LBL_LEFT, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1 + GRID_STEP * 2;
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[PMU_MODULE]->ConnectY(1);
    x4 = m_parrBlock[PMU_MODULE]->ConnectX(1);
    y4 = y3;
    pt = new wxPoint[4];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    pt[3] = wxPoint(x4, y4);
    m_parrWire[WIRE_FROM_PMU_MODULE_TO_DAC_V_FV] = new CSCWire(4, pt);

    xDiag = m_parrBlock[DAC_V_FI]->ConnectX(0);
    yDiag = m_parrBlock[PMU_MODULE]->ConnectY(2) + GRID_STEP;
    m_parrBlock[DAC_CL_HI] =
        new CSCDacClr(CSCDpin96PinElectronics::DAC_V_CL_HI, "V-Cl-Hi", "-0.500000",
                      CSCBlkLabel::LBL_LEFT, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1 + GRID_STEP * 2;
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[PMU_MODULE]->ConnectY(2);
    x4 = m_parrBlock[PMU_MODULE]->ConnectX(2);
    y4 = y3;
    pt = new wxPoint[4];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    pt[3] = wxPoint(x4, y4);
    m_parrWire[WIRE_FROM_PMU_MODULE_TO_DAC_CL_HI] = new CSCWire(4, pt);

    xDiag = m_parrBlock[DAC_V_FI]->ConnectX(0);
    yDiag = m_parrBlock[PMU_MODULE]->ConnectY(3) + GRID_STEP * 3;
    m_parrBlock[DAC_CL_LO] =
        new CSCDacClr(CSCDpin96PinElectronics::DAC_V_CL_LO, "V-Cl-Lo", "-0.500000",
                      CSCBlkLabel::LBL_LEFT, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1 + GRID_STEP * 3;
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[PMU_MODULE]->ConnectY(3);
    x4 = m_parrBlock[PMU_MODULE]->ConnectX(3);
    y4 = y3;
    pt = new wxPoint[4];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    pt[3] = wxPoint(x4, y4);
    m_parrWire[WIRE_FROM_PMU_MODULE_TO_DAC_CL_LO] = new CSCWire(4, pt);
/////////////////////////////////////////////////////////////////////////////

    xDiag = m_parrBlock[SWITCH_SV]->ConnectX(0);
    yDiag = m_parrBlock[PMU_MODULE]->ConnectY(4);
    m_parrBlock[INTERSECT_SWITCH] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[SWITCH_SV]->ConnectY(0);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_SWITCH_SV_TO_INTERSECT_SWITCH] = new CSCWire(2, pt);

    xDiag = m_parrBlock[PMU_MODULE]->ConnectX(4);
    yDiag = m_parrBlock[PMU_MODULE]->ConnectY(4);
    m_parrBlock[TEXT_F_S] =
        new CSCTextBlock("F/S", xDiag, yDiag, CSCTextBlock::TXT_TOP_RIGHT);

    xDiag = m_parrBlock[PMU_MODULE]->ConnectX(5);
    yDiag = m_parrBlock[PMU_MODULE]->ConnectY(5);
    m_parrBlock[TEXT_V_MU] =
        new CSCTextBlock("V-MU", xDiag, yDiag, CSCTextBlock::TXT_TOP_RIGHT);

    xDiag = m_parrBlock[COMP_CVA]->ConnectX(0);
    yDiag = m_parrBlock[PMU_MODULE]->ConnectY(5) + GRID_STEP * 3;
    m_parrBlock[COMP_CVA_PPMU] = new CSCComparator(xDiag, yDiag,
                                                   CSCBlock::CONNECT_0,
                                                   CSCBlock::ROTATE_180);

    x1 = m_parrBlock[MUX_COMP_A]->ConnectX(1);
    y1 = m_parrBlock[MUX_COMP_A]->ConnectY(1);
    x2 = x1 + GRID_STEP * 2;
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[COMP_CVA_PPMU]->ConnectY(2);
    x4 = m_parrBlock[COMP_CVA_PPMU]->ConnectX(2);
    y4 = y3;
    pt = new wxPoint[4];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    pt[3] = wxPoint(x4, y4);
    m_parrWire[WIRE_FROM_MUX_COMP_A_TO_COMP_CVA_PPMU] = new CSCWire(4, pt);


    xDiag = m_parrBlock[PORT_DOUT]->ConnectX(0);
    yDiag = m_parrBlock[COMP_CVA_PPMU]->ConnectY(1);
    m_parrBlock[DAC_CVA_PPMU] =
        new CSCDacClr(CSCDpin96PinElectronics::DAC_CVA_PPMU, "CVA-PPMU", "0",
                      CSCBlkLabel::LBL_RIGHT, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::FLIP_H);

    x1 = m_parrBlock[COMP_CVA_PPMU]->ConnectX(1);
    y1 = m_parrBlock[COMP_CVA_PPMU]->ConnectY(1);
    x2 = m_parrBlock[DAC_CVA_PPMU]->ConnectX(0);
    y2 = m_parrBlock[DAC_CVA_PPMU]->ConnectY(0);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_COMP_CVA_PPMU_TO_DAC_CVA_PPMU] = new CSCWire(2, pt);

    xDiag = m_parrBlock[DRIVER]->ConnectX(3) + GRID_STEP;
    yDiag = m_parrBlock[COMP_CVA_PPMU]->ConnectY(0);
    m_parrBlock[INTERSECT_CVA_PPMU] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[COMP_CVA_PPMU]->ConnectX(0);
    y2 = m_parrBlock[COMP_CVA_PPMU]->ConnectY(0);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_COMP_CVA_PPMU_TO_INTERSECT_CVA_PPMU] =
        new CSCWire(2, pt);

    xDiag = m_parrBlock[COMP_CVA_PPMU]->ConnectX(0);
    yDiag = m_parrBlock[COMP_CVA_PPMU]->ConnectY(0) + GRID_STEP * 2;
    m_parrBlock[COMP_CVB_PPMU] = new CSCComparator(xDiag, yDiag,
                                                   CSCBlock::CONNECT_0,
                                                   CSCBlock::FLIP_H);



    x1 = m_parrBlock[MUX_COMP_B]->ConnectX(1);
    y1 = m_parrBlock[MUX_COMP_B]->ConnectY(1);
    x2 = x1 + GRID_STEP;
    y2 = y1;
    x3 = x2;
    y3 = m_parrBlock[COMP_CVB_PPMU]->ConnectY(2);
    x4 = m_parrBlock[COMP_CVB_PPMU]->ConnectX(2);
    y4 = y3;
    pt = new wxPoint[4];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    pt[3] = wxPoint(x4, y4);
    m_parrWire[WIRE_FROM_MUX_COMP_B_TO_COMP_CVA_PPMU] = new CSCWire(4, pt);


    xDiag = m_parrBlock[PORT_DOUT]->ConnectX(0);
    yDiag = m_parrBlock[COMP_CVB_PPMU]->ConnectY(1);
    m_parrBlock[DAC_CVB_PPMU] =
        new CSCDacClr(CSCDpin96PinElectronics::DAC_CVB_PPMU, "CVB-PPMU", "0",
                      CSCBlkLabel::LBL_RIGHT, xDiag, yDiag,
                      CSCBlock::CONNECT_0, CSCBlock::FLIP_H);

    x1 = m_parrBlock[COMP_CVB_PPMU]->ConnectX(1);
    y1 = m_parrBlock[COMP_CVB_PPMU]->ConnectY(1);
    x2 = m_parrBlock[DAC_CVB_PPMU]->ConnectX(0);
    y2 = m_parrBlock[DAC_CVB_PPMU]->ConnectY(0);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_COMP_CVB_PPMU_TO_DAC_CVB_PPMU] = new CSCWire(2, pt);

    xDiag = m_parrBlock[DRIVER]->ConnectX(3) + GRID_STEP;
    yDiag = m_parrBlock[PMU_MODULE]->ConnectY(5);
    m_parrBlock[INTERSECT_V_MU] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[COMP_CVB_PPMU]->ConnectY(0);
    x3 = m_parrBlock[COMP_CVB_PPMU]->ConnectX(0);
    y3 = y2;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_COMP_CVB_PPMU_TO_INTERSECT_V_MU] =
        new CSCWire(3, pt);

    xDiag = m_parrBlock[DRIVER]->ConnectX(3) + GRID_STEP * 5;
    yDiag = m_parrBlock[PMU_MODULE]->ConnectY(4);
    m_parrBlock[SWITCH_FORCE] =
        new CSCSwitch(CSCDpin96PinElectronics::CR_EN_EXT_FORCE, "Force",
                      CSCSwitch::SWITCHED_OFF, CSCBlkLabel::LBL_TOP, xDiag,
                      yDiag, CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[PMU_MODULE]->ConnectX(4);
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_PMU_MODULE_TO_SWITCH_FORCE] = new CSCWire(2, pt);

    xDiag = m_parrBlock[DRIVER]->ConnectX(3) + GRID_STEP * 5;
    yDiag = m_parrBlock[DAC_VTT]->ConnectY(0) + GRID_STEP;
    m_parrBlock[SWITCH_SENSE] =
        new CSCSwitch(CSCDpin96PinElectronics::CR_EN_EXT_SENSE, "Sense",
                      CSCSwitch::SWITCHED_OFF, CSCBlkLabel::LBL_TOP, xDiag,
                      yDiag, CSCBlock::CONNECT_0, CSCBlock::ORIGIN);

    x1 = xDiag;
    y1 = yDiag;
    x2 = m_parrBlock[DRIVER]->ConnectX(3) + GRID_STEP;
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_INTERSECT_SENSE_TO_SWITCH_SENSE] =
        new CSCWire(2, pt);

    xDiag = m_parrBlock[SWITCH_FORCE]->ConnectX(1) + GRID_STEP * 4;
    yDiag = m_parrBlock[SWITCH_FORCE]->ConnectY(1);
    m_parrBlock[INTERSECT_EXT_FORCE] = new CSCIntersection(xDiag, yDiag);

    xDiag = m_parrBlock[SWITCH_FORCE]->ConnectX(1) + GRID_STEP * 4;
    yDiag = m_parrBlock[DRIVER]->ConnectY(4) - GRID_STEP;
    m_parrBlock[PORT_EXT_FORCE] = new CSCPortClr("EXT_FORCE",
                                                 CSCBlkLabel::LBL_LEFT_TOP,
                                                 xDiag, yDiag,
                                                 CSCBlock::CONNECT_0,
                                                 CSCBlock::ROTATE_270);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[SWITCH_FORCE]->ConnectY(1);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_INTERSECT_FORCE_TO_PORT_EXT_FORCE] =
        new CSCWire(2, pt);

    xDiag = m_parrBlock[PORT_EXT_FORCE]->ConnectX(0) + GRID_STEP * 2;
    yDiag = m_parrBlock[COMP_CVA]->ConnectY(0) + GRID_STEP * 3;
    m_parrBlock[MUX_MONITOR] = new CSCMultiplexer(xDiag, yDiag,
                                                  CSCBlock::CONNECT_0,
                                                  CSCBlock::ROTATE_90);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[PMU_MODULE]->ConnectY(5);
    x3 = m_parrBlock[PMU_MODULE]->ConnectX(5);
    y3 = y2;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_PMU_MODULE_TO_MUX_MONITOR] = new CSCWire(3, pt);

    x1 = m_parrBlock[MUX_MONITOR]->ConnectX(1);
    y1 = m_parrBlock[MUX_MONITOR]->ConnectY(1);
    x2 = x1;
    y2 = m_parrBlock[PMU_MODULE]->ConnectY(5);
    x3 = LAST_POINT_IN_VIEW_X;
    y3 = y2;
    pt = new wxPoint[3];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    pt[2] = wxPoint(x3, y3);
    m_parrWire[WIRE_FROM_MUX_MONITOR_TO_END_BY_X] = new CSCWire(3, pt);

    x1 = m_parrBlock[SWITCH_FORCE]->ConnectX(1);
    y1 = m_parrBlock[SWITCH_FORCE]->ConnectY(1);
    x2 = LAST_POINT_IN_VIEW_X;
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_SWITCH_FORCE_TO_END_BY_X] = new CSCWire(2, pt);

    x1 = m_parrBlock[SWITCH_SENSE]->ConnectX(1);
    y1 = m_parrBlock[SWITCH_SENSE]->ConnectY(1);
    x2 = LAST_POINT_IN_VIEW_X;
    y2 = y1;
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_SWITCH_SENSE_TO_END_BY_X] = new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_MONITOR]->ConnectX(1) + GRID_STEP * 2;
    yDiag = m_parrBlock[PORT_EXT_FORCE]->ConnectY(0);
    m_parrBlock[PORT_EXT_SENSE] = new CSCPortClr("EXT_SENSE",
                                                 CSCBlkLabel::LBL_RIGHT_TOP,
                                                 xDiag, yDiag,
                                                 CSCBlock::CONNECT_0,
                                                 CSCBlock::ROTATE_270);

    xDiag = m_parrBlock[PORT_EXT_SENSE]->ConnectX(0);
    yDiag = m_parrBlock[SWITCH_SENSE]->ConnectY(0);
    m_parrBlock[INTERSECT_EXT_SENSE] = new CSCIntersection(xDiag, yDiag);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[PORT_EXT_SENSE]->ConnectY(0);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_INTERSECT_EXT_SENSE_TO_PORT_SENSE] =
        new CSCWire(2, pt);

    xDiag = m_parrBlock[MUX_MONITOR]->ConnectX(2);
    yDiag = m_parrBlock[PORT_EXT_FORCE]->ConnectY(0) - GRID_STEP * 2;
    m_parrBlock[PORT_MONITOR] = new CSCPortClr("MONITOR",
                                               CSCBlkLabel::LBL_TOP,
                                               xDiag, yDiag,
                                               CSCBlock::CONNECT_0,
                                               CSCBlock::ROTATE_270);

    x1 = xDiag;
    y1 = yDiag;
    x2 = x1;
    y2 = m_parrBlock[MUX_MONITOR]->ConnectY(2);
    pt = new wxPoint[2];
    pt[0] = wxPoint(x1, y1);
    pt[1] = wxPoint(x2, y2);
    m_parrWire[WIRE_FROM_MUX_MONITOR_TO_PORT_MONITOR] = new CSCWire(2, pt);


    //////////////////////////////////////////////////////// 

    m_ptLeftTop.x = FIRST_X_BLK;
    m_ptLeftTop.y = FIRST_Y_BLK;

    m_szDiag.x = LAST_POINT_IN_VIEW_X - m_ptLeftTop.x;
    m_szDiag.y =
        m_parrBlock[DAC_CVB_PPMU]->BlockY() +
        m_parrBlock[DAC_CVB_PPMU]->Height() - m_ptLeftTop.y;

    DataFromHw();
}

#else

void
CSCVenusDoc::CreateBlocks()
{
    CSCBlock::setBlockScale(1.0);
    wxCoord GRID_STEP = CSCBlock::Unit(CONNECTION_STEP);

    wxCoord FIRST_X_BLK = GRID_STEP * 10;
    wxCoord FIRST_Y_BLK = GRID_STEP * 12;
    wxCoord LAST_POINT_IN_VIEW_X = GRID_STEP * 50;

    m_parrBlock = new CSCBlock *[BLOCKS];
#if 1
    m_parrBlock[0] = new CSCExternalSignal("Ring Trig", CSCBlock::ORIGIN);
    m_parrBlock[1] = new CSCExternalSignal("Ring Trig", CSCBlock::ROTATE_90);
    m_parrBlock[2] = new CSCExternalSignal("Ring Trig", CSCBlock::ROTATE_180);
    m_parrBlock[3] = new CSCExternalSignal("Ring Trig", CSCBlock::ROTATE_270);
    m_parrBlock[4] = new CSCExternalSignal("Ring Trig", CSCBlock::REFLECTION);
    m_parrBlock[5] = new CSCExternalSignal("Ring Trig", CSCBlock::RFLCT_R90);
    m_parrBlock[6] = new CSCExternalSignal("Ring Trig", CSCBlock::RFLCT_R180);
    m_parrBlock[7] = new CSCExternalSignal("Ring Trig", CSCBlock::RFLCT_R270);


#else
/* 
ORIGIN);
ORIGIN);
ORIGIN);
ORIGIN);
ORIGIN);
ORIGIN);
ORIGIN);
ORIGIN);

   m_parrBlock[0] = new CSCComparatorTest( CSCBlock::ORIGIN);
   m_parrBlock[1] = new CSCComparatorTest( CSCBlock::ROTATE_90);
   m_parrBlock[2] = new CSCComparatorTest( CSCBlock::ROTATE_180); 
   m_parrBlock[3] = new CSCComparatorTest( CSCBlock::ROTATE_270);
   m_parrBlock[4] = new CSCComparatorTest( CSCBlock::REFLECTION);
   m_parrBlock[5] = new CSCComparatorTest( CSCBlock::RFLCT_R90);
   m_parrBlock[6] = new CSCComparatorTest( CSCBlock::RFLCT_R180);
   m_parrBlock[7] = new CSCComparatorTest( CSCBlock::RFLCT_R270);

   m_parrBlock[0] = new CSCBlcTest( CSCBlock::ORIGIN);
   m_parrBlock[1] = new CSCBlcTest( CSCBlock::ROTATE_90);
   m_parrBlock[2] = new CSCBlcTest( CSCBlock::ROTATE_180); 
   m_parrBlock[3] = new CSCBlcTest( CSCBlock::ROTATE_270);
   m_parrBlock[4] = new CSCBlcTest( CSCBlock::REFLECTION);
   m_parrBlock[5] = new CSCBlcTest( CSCBlock::RFLCT_R90);
   m_parrBlock[6] = new CSCBlcTest( CSCBlock::RFLCT_R180);
   m_parrBlock[7] = new CSCBlcTest( CSCBlock::RFLCT_R270);

   m_parrBlock[0] = new CSCMux( CSCSwitchState::SWITCHED_UNKNOWN,  CSCBlock::ORIGIN);
   m_parrBlock[1] = new CSCMux( CSCSwitchState::SWITCHED_UNKNOWN,  CSCBlock::ROTATE_90);
   m_parrBlock[2] = new CSCMux( CSCSwitchState::SWITCHED_UNKNOWN,  CSCBlock::ROTATE_180); 
   m_parrBlock[3] = new CSCMux( CSCSwitchState::SWITCHED_UNKNOWN,  CSCBlock::ROTATE_270);
   m_parrBlock[4] = new CSCMux( CSCSwitchState::SWITCHED_UNKNOWN,  CSCBlock::REFLECTION);
   m_parrBlock[5] = new CSCMux( CSCSwitchState::SWITCHED_UNKNOWN,  CSCBlock::RFLCT_R90);
   m_parrBlock[6] = new CSCMux( CSCSwitchState::SWITCHED_UNKNOWN,  CSCBlock::RFLCT_R180);
   m_parrBlock[7] = new CSCMux( CSCSwitchState::SWITCHED_UNKNOWN,  CSCBlock::RFLCT_R270);

   m_parrBlock[0] = new CSCMultiplexer( CSCBlock::ORIGIN);
   m_parrBlock[1] = new CSCMultiplexer( CSCBlock::ROTATE_90);
   m_parrBlock[2] = new CSCMultiplexer( CSCBlock::ROTATE_180); 
   m_parrBlock[3] = new CSCMultiplexer( CSCBlock::ROTATE_270);
   m_parrBlock[4] = new CSCMultiplexer( CSCBlock::REFLECTION);
   m_parrBlock[5] = new CSCMultiplexer( CSCBlock::RFLCT_R90);
   m_parrBlock[6] = new CSCMultiplexer( CSCBlock::RFLCT_R180);
   m_parrBlock[7] = new CSCMultiplexer( CSCBlock::RFLCT_R270);

   m_parrBlock[0] = new CSCDacClr(0, "ABC", "0", CSCBlkLabel::LBL_TOP, CSCBlock::ORIGIN);
   m_parrBlock[1] = new CSCDacClr(1, "ABC", "0", CSCBlkLabel::LBL_TOP, CSCBlock::ROTATE_90);
   m_parrBlock[2] = new CSCDacClr(2, "ABC", "0", CSCBlkLabel::LBL_TOP, CSCBlock::ROTATE_180); 
   m_parrBlock[3] = new CSCDacClr(3, "ABC", "0", CSCBlkLabel::LBL_TOP, CSCBlock::ROTATE_270);
   m_parrBlock[4] = new CSCDacClr(4, "ABC", "0", CSCBlkLabel::LBL_TOP, CSCBlock::REFLECTION);
   m_parrBlock[5] = new CSCDacClr(5, "ABC", "0", CSCBlkLabel::LBL_TOP, CSCBlock::RFLCT_R90);
   m_parrBlock[6] = new CSCDacClr(6, "ABC", "0", CSCBlkLabel::LBL_TOP, CSCBlock::RFLCT_R180);
   m_parrBlock[7] = new CSCDacClr(7, "ABC", "0", CSCBlkLabel::LBL_TOP, CSCBlock::RFLCT_R270);

   m_parrBlock[0] = new CSCPort( "ABC", CSCBlkLabel::LBL_RIGHT, CSCBlock::ORIGIN);
   m_parrBlock[1] = new CSCPort( "ABC", CSCBlkLabel::LBL_RIGHT, CSCBlock::ROTATE_90);
   m_parrBlock[2] = new CSCPort( "ABC", CSCBlkLabel::LBL_RIGHT, CSCBlock::ROTATE_180); 
   m_parrBlock[3] = new CSCPort( "ABC", CSCBlkLabel::LBL_RIGHT, CSCBlock::ROTATE_270);
   m_parrBlock[4] = new CSCPort( "ABC", CSCBlkLabel::LBL_RIGHT, CSCBlock::REFLECTION);
   m_parrBlock[5] = new CSCPort( "ABC", CSCBlkLabel::LBL_RIGHT, CSCBlock::RFLCT_R90);
   m_parrBlock[6] = new CSCPort( "ABC", CSCBlkLabel::LBL_RIGHT, CSCBlock::RFLCT_R180);
   m_parrBlock[7] = new CSCPort( "ABC", CSCBlkLabel::LBL_RIGHT, CSCBlock::RFLCT_R270);



   m_parrBlock[0] = new CSCGroupRelay( 7, 3 );
   m_parrBlock[1] = new CSCGroupRelay( 7, 3 );
   m_parrBlock[2] = new CSCGroupRelay( 7, 3 );
   m_parrBlock[3] = new CSCGroupRelay( 7, 3 );
   m_parrBlock[4] = new CSCGroupRelay( 7, 3 );
   m_parrBlock[5] = new CSCGroupRelay( 7, 3 );
   m_parrBlock[6] = new CSCGroupRelay( 7, 3 );
   m_parrBlock[7] = new CSCGroupRelay( 7, 3 );

   m_parrBlock[0] = new CSCSwitchVn( 0, "0", CSCSwitchVn::SWITCHED_OFF, CSCLabeledBlock::LBL_RIGHT, CSCBlock::ORIGIN);
   m_parrBlock[1] = new CSCSwitchVn( 1, "1", CSCSwitchVn::SWITCHED_OFF, CSCLabeledBlock::LBL_RIGHT, CSCBlock::ROTATE_90);
   m_parrBlock[2] = new CSCSwitchVn( 2, "2", CSCSwitchVn::SWITCHED_OFF, CSCLabeledBlock::LBL_RIGHT, CSCBlock::ROTATE_180); 
   m_parrBlock[3] = new CSCSwitchVn( 3, "3", CSCSwitchVn::SWITCHED_OFF, CSCLabeledBlock::LBL_RIGHT, CSCBlock::ROTATE_270);
   m_parrBlock[4] = new CSCSwitchVn( 4, "4", CSCSwitchVn::SWITCHED_OFF, CSCLabeledBlock::LBL_RIGHT, CSCBlock::REFLECTION);
   m_parrBlock[5] = new CSCSwitchVn( 5, "5", CSCSwitchVn::SWITCHED_OFF, CSCLabeledBlock::LBL_RIGHT, CSCBlock::RFLCT_R90);
   m_parrBlock[6] = new CSCSwitchVn( 6, "6", CSCSwitchVn::SWITCHED_OFF, CSCLabeledBlock::LBL_RIGHT, CSCBlock::RFLCT_R180);
   m_parrBlock[7] = new CSCSwitchVn( 7, "7", CSCSwitchVn::SWITCHED_OFF, CSCLabeledBlock::LBL_RIGHT, CSCBlock::RFLCT_R270);


   m_parrBlock[0] = new CSCSwitch( 0, "0", CSCSwitch::SWITCHED_OFF, CSCLabeledBlock::LBL_RIGHT, CSCBlock::ORIGIN);
   m_parrBlock[1] = new CSCSwitch( 1, "1", CSCSwitch::SWITCHED_OFF, CSCLabeledBlock::LBL_RIGHT, CSCBlock::ROTATE_90);
   m_parrBlock[2] = new CSCSwitch( 2, "2", CSCSwitch::SWITCHED_OFF, CSCLabeledBlock::LBL_RIGHT, CSCBlock::ROTATE_180); 
   m_parrBlock[3] = new CSCSwitch( 3, "3", CSCSwitch::SWITCHED_OFF, CSCLabeledBlock::LBL_RIGHT, CSCBlock::ROTATE_270);
   m_parrBlock[4] = new CSCSwitch( 4, "4", CSCSwitch::SWITCHED_OFF, CSCLabeledBlock::LBL_RIGHT, CSCBlock::REFLECTION);
   m_parrBlock[5] = new CSCSwitch( 5, "5", CSCSwitch::SWITCHED_OFF, CSCLabeledBlock::LBL_RIGHT, CSCBlock::RFLCT_R90);
   m_parrBlock[6] = new CSCSwitch( 6, "6", CSCSwitch::SWITCHED_OFF, CSCLabeledBlock::LBL_RIGHT, CSCBlock::RFLCT_R180);
   m_parrBlock[7] = new CSCSwitch( 7, "7", CSCSwitch::SWITCHED_OFF, CSCLabeledBlock::LBL_RIGHT, CSCBlock::RFLCT_R270);

   m_parrBlock[0] = new CSCDriver( CSCBlock::ORIGIN);
   m_parrBlock[1] = new CSCDriver( CSCBlock::ROTATE_90);
   m_parrBlock[2] = new CSCDriver( CSCBlock::ROTATE_180); 
   m_parrBlock[3] = new CSCDriver( CSCBlock::ROTATE_270);
   m_parrBlock[4] = new CSCDriver( CSCBlock::REFLECTION);
   m_parrBlock[5] = new CSCDriver( CSCBlock::RFLCT_R90);
   m_parrBlock[6] = new CSCDriver( CSCBlock::RFLCT_R180);
   m_parrBlock[7] = new CSCDriver( CSCBlock::RFLCT_R270);

   m_parrBlock[0] = new CSCXor( CSCBlock::ORIGIN);
   m_parrBlock[1] = new CSCXor( CSCBlock::ROTATE_90);
   m_parrBlock[2] = new CSCXor( CSCBlock::ROTATE_180); 
   m_parrBlock[3] = new CSCXor( CSCBlock::ROTATE_270);
   m_parrBlock[4] = new CSCXor( CSCBlock::REFLECTION);
   m_parrBlock[5] = new CSCXor( CSCBlock::RFLCT_R90);
   m_parrBlock[6] = new CSCXor( CSCBlock::RFLCT_R180);
   m_parrBlock[7] = new CSCXor( CSCBlock::RFLCT_R270);

   m_parrBlock[0] = new CSCOr( CSCBlock::ORIGIN);
   m_parrBlock[1] = new CSCOr( CSCBlock::ROTATE_90);
   m_parrBlock[2] = new CSCOr( CSCBlock::ROTATE_180); 
   m_parrBlock[3] = new CSCOr( CSCBlock::ROTATE_270);
   m_parrBlock[4] = new CSCOr( CSCBlock::REFLECTION);
   m_parrBlock[5] = new CSCOr( CSCBlock::RFLCT_R90);
   m_parrBlock[6] = new CSCOr( CSCBlock::RFLCT_R180);
   m_parrBlock[7] = new CSCOr( CSCBlock::RFLCT_R270);

   m_parrBlock[0] = new CSCAnd2Inv1I( CSCBlock::ORIGIN);
   m_parrBlock[1] = new CSCAnd2Inv1I( CSCBlock::ROTATE_90);
   m_parrBlock[2] = new CSCAnd2Inv1I( CSCBlock::ROTATE_180); 
   m_parrBlock[3] = new CSCAnd2Inv1I( CSCBlock::ROTATE_270);
   m_parrBlock[4] = new CSCAnd2Inv1I( CSCBlock::REFLECTION);
   m_parrBlock[5] = new CSCAnd2Inv1I( CSCBlock::RFLCT_R90);
   m_parrBlock[6] = new CSCAnd2Inv1I( CSCBlock::RFLCT_R180);
   m_parrBlock[7] = new CSCAnd2Inv1I( CSCBlock::RFLCT_R270);

   m_parrBlock[0] = new CSCInverter( CSCBlock::ORIGIN);
   m_parrBlock[1] = new CSCInverter( CSCBlock::ROTATE_90);
   m_parrBlock[2] = new CSCInverter( CSCBlock::ROTATE_180); 
   m_parrBlock[3] = new CSCInverter( CSCBlock::ROTATE_270);
   m_parrBlock[4] = new CSCInverter( CSCBlock::REFLECTION);
   m_parrBlock[5] = new CSCInverter( CSCBlock::RFLCT_R90);
   m_parrBlock[6] = new CSCInverter( CSCBlock::RFLCT_R180);
   m_parrBlock[7] = new CSCInverter( CSCBlock::RFLCT_R270);

   m_parrBlock[0] = new CSCOr3In( CSCBlock::ORIGIN);
   m_parrBlock[1] = new CSCOr3In( CSCBlock::ROTATE_90);
   m_parrBlock[2] = new CSCOr3In( CSCBlock::ROTATE_180); 
   m_parrBlock[3] = new CSCOr3In( CSCBlock::ROTATE_270);
   m_parrBlock[4] = new CSCOr3In( CSCBlock::REFLECTION);
   m_parrBlock[5] = new CSCOr3In( CSCBlock::RFLCT_R90);
   m_parrBlock[6] = new CSCOr3In( CSCBlock::RFLCT_R180);
   m_parrBlock[7] = new CSCOr3In( CSCBlock::RFLCT_R270);


   m_parrBlock[0] = new CSCOr3In( CSCBlock::ORIGIN);
   m_parrBlock[1] = new CSCOr3In( CSCBlock::ROTATE_90);
   m_parrBlock[2] = new CSCOr3In( CSCBlock::ROTATE_180); 
   m_parrBlock[3] = new CSCOr3In( CSCBlock::ROTATE_270);
   m_parrBlock[4] = new CSCOr3In( CSCBlock::REFLECTION);
   m_parrBlock[5] = new CSCOr3In( CSCBlock::RFLCT_R90);
   m_parrBlock[6] = new CSCOr3In( CSCBlock::RFLCT_R180);
   m_parrBlock[7] = new CSCOr3In( CSCBlock::RFLCT_R270);

   m_parrBlock[0] = new CSCBusWidth( "0", CSCBlkLabel::LBL_RIGHT, CSCBlock::ORIGIN);
   m_parrBlock[1] = new CSCBusWidth( "1", CSCBlkLabel::LBL_RIGHT, CSCBlock::ROTATE_90);
   m_parrBlock[2] = new CSCBusWidth( "2", CSCBlkLabel::LBL_RIGHT, CSCBlock::ROTATE_180); 
   m_parrBlock[3] = new CSCBusWidth( "3", CSCBlkLabel::LBL_RIGHT, CSCBlock::ROTATE_270);
   m_parrBlock[4] = new CSCBusWidth( "4", CSCBlkLabel::LBL_RIGHT, CSCBlock::REFLECTION);
   m_parrBlock[5] = new CSCBusWidth( "5", CSCBlkLabel::LBL_RIGHT, CSCBlock::RFLCT_R90);
   m_parrBlock[6] = new CSCBusWidth( "6", CSCBlkLabel::LBL_RIGHT, CSCBlock::RFLCT_R180);
   m_parrBlock[7] = new CSCBusWidth( "7", CSCBlkLabel::LBL_RIGHT, CSCBlock::RFLCT_R270);

   m_parrBlock[0] = new CSCDriverVn( CSCBlock::ORIGIN);
   m_parrBlock[1] = new CSCDriverVn( CSCBlock::ROTATE_90);
   m_parrBlock[2] = new CSCDriverVn( CSCBlock::ROTATE_180); 
   m_parrBlock[3] = new CSCDriverVn( CSCBlock::ROTATE_270);
   m_parrBlock[4] = new CSCDriverVn( CSCBlock::REFLECTION);
   m_parrBlock[5] = new CSCDriverVn( CSCBlock::RFLCT_R90);
   m_parrBlock[6] = new CSCDriverVn( CSCBlock::RFLCT_R180);
   m_parrBlock[7] = new CSCDriverVn( CSCBlock::RFLCT_R270);

   m_parrBlock[0] = new CSCDelay( CSCBlock::ORIGIN);
   m_parrBlock[1] = new CSCDelay( CSCBlock::ROTATE_90);
   m_parrBlock[2] = new CSCDelay( CSCBlock::ROTATE_180); 
   m_parrBlock[3] = new CSCDelay( CSCBlock::ROTATE_270);
   m_parrBlock[4] = new CSCDelay( CSCBlock::REFLECTION);
   m_parrBlock[5] = new CSCDelay( CSCBlock::RFLCT_R90);
   m_parrBlock[6] = new CSCDelay( CSCBlock::RFLCT_R180);
   m_parrBlock[7] = new CSCDelay( CSCBlock::RFLCT_R270);
   

   m_parrBlock[0] = new CSCPmuModule( CSCBlock::ORIGIN);
   m_parrBlock[1] = new CSCPmuModule( CSCBlock::ROTATE_90);
   m_parrBlock[2] = new CSCPmuModule( CSCBlock::ROTATE_180); 
   m_parrBlock[3] = new CSCPmuModule( CSCBlock::ROTATE_270);
   m_parrBlock[4] = new CSCPmuModule( CSCBlock::REFLECTION);
   m_parrBlock[5] = new CSCPmuModule( CSCBlock::RFLCT_R90);
   m_parrBlock[6] = new CSCPmuModule( CSCBlock::RFLCT_R180);
   m_parrBlock[7] = new CSCPmuModule( CSCBlock::RFLCT_R270);

   m_parrBlock[0] = new CSCPortClr( "ABC", CSCLabeledBlock::LBL_RIGHT, CSCBlock::ORIGIN);
   m_parrBlock[1] = new CSCPortClr( "ABC", CSCLabeledBlock::LBL_RIGHT, CSCBlock::ROTATE_90);
   m_parrBlock[2] = new CSCPortClr( "ABC", CSCLabeledBlock::LBL_RIGHT, CSCBlock::ROTATE_180); 
   m_parrBlock[3] = new CSCPortClr( "ABC", CSCLabeledBlock::LBL_RIGHT, CSCBlock::ROTATE_270);
   m_parrBlock[4] = new CSCPortClr( "ABC", CSCLabeledBlock::LBL_RIGHT, CSCBlock::REFLECTION);
   m_parrBlock[5] = new CSCPortClr( "ABC", CSCLabeledBlock::LBL_RIGHT, CSCBlock::RFLCT_R90);
   m_parrBlock[6] = new CSCPortClr( "ABC", CSCLabeledBlock::LBL_RIGHT, CSCBlock::RFLCT_R180);
   m_parrBlock[7] = new CSCPortClr( "ABC", CSCLabeledBlock::LBL_RIGHT, CSCBlock::RFLCT_R270);

*/
#endif

    wxCoord xD, yD;

#if 1
#define DLG_X 50                //0
#define DLG_Y DLG_X

#define OFFSET 100
#define SIZE 100                //70
    xD = DLG_X;
    yD = DLG_Y;

// m_parrBlock[0]->Place(xD, yD);//, CSCBlock::BASE_XY
// int a = m_parrBlock[0]->BlockX();


    m_parrBlock[2]->Place(xD, yD, CSCBlock::BASE_XY);

    xD += SIZE;
    m_parrBlock[1]->Place(xD, yD, CSCBlock::BASE_XY);

    xD = DLG_X;
    yD += SIZE;
    m_parrBlock[3]->Place(xD, yD, CSCBlock::BASE_XY);

    xD += SIZE;
    m_parrBlock[0]->Place(xD, yD, CSCBlock::BASE_XY);
// m_parrBlock[0]->Place(0, 0, CSCBlock::BASE_XY);

// m_parrBlock[4]->Place(xD, yD + 30, CSCBlock::BASE_XY);

    xD = DLG_X + 2 * SIZE;
    yD = DLG_Y;
    m_parrBlock[2 + 4]->Place(xD, yD, CSCBlock::BASE_XY);

    xD += SIZE;
    m_parrBlock[1 + 4]->Place(xD, yD, CSCBlock::BASE_XY);

    xD = DLG_X + 2 * SIZE;
    yD += SIZE;
    m_parrBlock[3 + 4]->Place(xD, yD, CSCBlock::BASE_XY);

    xD += SIZE;
    m_parrBlock[0 + 4]->Place(xD, yD, CSCBlock::BASE_XY);

#else
#define DLG_X 0
#define DLG_Y DLG_X

    xD = DLG_X;
    yD = DLG_Y;

    m_parrBlock[0]->Place(xD, yD, CSCBlock::BASE_XY);
    m_parrBlock[1]->Place(xD, yD, CSCBlock::BASE_XY);
// xD +=20;
// yD +=20;
    m_parrBlock[2]->Place(xD, yD, CSCBlock::BASE_XY);
    m_parrBlock[3]->Place(xD, yD, CSCBlock::BASE_XY);
// xD +=20;
// yD +=20;
    m_parrBlock[4]->Place(xD, yD, CSCBlock::BASE_XY);
    m_parrBlock[5]->Place(xD, yD, CSCBlock::BASE_XY);
// xD +=20;
// yD +=20;
    m_parrBlock[6]->Place(xD, yD, CSCBlock::BASE_XY);
    m_parrBlock[7]->Place(xD, yD, CSCBlock::BASE_XY);

#endif

    return;
}
#endif

void
CSCVenusDoc::SetSwitchState(CSCSwitch * pSwitch, bool bState)
{
    GetMainFrame()->EnableDebug(false);
    setCpuRegister((CSCDpin96PinElectronics::ECpuRegister) pSwitch->
                               CircuitId(), bState);
    GetMainFrame()->EnableDebug(true);

    pSwitch->
        SetState(bState ? CSCSwitch::SWITCHED_ON : CSCSwitch::SWITCHED_OFF);
}


void
CSCVenusDoc::DataFromHw()
{
    unsigned int uiDacArr[CSCVenus::VENUS_DACS];
    bool bCpuRegs[CSCVenus::VENUS_CPU_REGISTERS];

    memset(uiDacArr, 0, CSCVenus::VENUS_DACS * sizeof(int));
    memset(bCpuRegs, 0, CSCVenus::VENUS_CPU_REGISTERS * sizeof(bool));

    GetMainFrame()->EnableDebug(false);
    GetVenus()->FromHW(uiDacArr, bCpuRegs);
    GetMainFrame()->EnableDebug(true);

    CSCVenusView *pVenusView = (CSCVenusView *) GetFirstView();
    wxClientDC dc(pVenusView->Drawing());

    dc.SetFont(pVenusView->GetFont());

    for (int i = DAC_DVH; i <= DAC_V_FI; i++) {
		UpdateDacIntValue(m_iPin, i - DAC_DVH, uiDacArr[i - DAC_DVH]);
    }

    ((CSCSwitch *) m_parrBlock[SWITCH_FORCE])->
        SetState(bCpuRegs[0] ? CSCSwitchState::SWITCHED_ON : CSCSwitchState::
                 SWITCHED_OFF);
    ((CSCSwitch *) m_parrBlock[SWITCH_SENSE])->
        SetState(bCpuRegs[1] ? CSCSwitchState::SWITCHED_ON : CSCSwitchState::
                 SWITCHED_OFF);
    ((CSCVenusSwitch *) m_parrBlock[SWITCH_SV])->
        SetState(((int) bCpuRegs[3] << 1) | (int) bCpuRegs[2]);

    pVenusView->Drawing()->Refresh();
}

void
CSCVenusDoc::DataToHw()
{
    unsigned int uiDacArr[CSCVenus::VENUS_DACS];
    bool bCpuRegs[CSCVenus::VENUS_CPU_REGISTERS];


    for (int i = DAC_DVH; i <= DAC_CVB_PPMU; i++)
        uiDacArr[i - DAC_DVH] = ((CSCDac *) m_parrBlock[i])->GetIntValue();

    bCpuRegs[0] = !!((CSCSwitch *) m_parrBlock[SWITCH_FORCE])->GetState();
    bCpuRegs[1] = !!((CSCSwitch *) m_parrBlock[SWITCH_SENSE])->GetState();

#ifdef INTERACTIVE_SV_SWITCH
    bCpuRegs[2] = !!(((CSCVenusSwitch *) m_parrBlock[SWITCH_SV])->GetState() & 1);
#endif

    GetMainFrame()->EnableDebug(false);
    GetVenus()->ToHW(uiDacArr, bCpuRegs);
    GetMainFrame()->EnableDebug(true);
}


