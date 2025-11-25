// BPMLogicEventAndOrDoc.cpp: implementation of the CSCBPMLogicEventAndOrDoc class.
//
//////////////////////////////////////////////////////////////////////

#include "BPMLogicEventAndOrDoc.h"

#include "DcElement.h"
#include <wx/gdicmn.h>
#include "Block.h"
#include "BringupFrame.h"

#include "DiagramView.h"
#include "BPMLogicEventConfigDoc.h"

#define SLOTS			10
#define EVENTS			10 
#define THMB_SLOT_NUM	10  

#define GRID_STEP CONNECTION_STEP
#define START_X 1

IMPLEMENT_DYNAMIC_CLASS(CSCBPMLogicEventAndOrDoc, CSCDiagramDoc)

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCBPMLogicEventAndOrDoc::CSCBPMLogicEventAndOrDoc()
{
}

CSCBPMLogicEventAndOrDoc::~CSCBPMLogicEventAndOrDoc()
{
	ClearDiagram();
	
	if(m_pTableDoc)
		m_pTableDoc->setDiagDoc(NULL, m_iNum*2 + (m_bOr ? 0 : 1 ));
}

CSCBPMLogicEventAndOrDoc::CSCBPMLogicEventAndOrDoc(CSCInstDIBU *pInstDibu, CSCBPMLogicEventConfigDoc* pDoc, 
												   unsigned int uiModule, bool bOr, int iNum, int iThmbEvents):
CSCDiagramDoc(pInstDibu),
m_bOr(bOr),
m_iNum(iNum),
m_iThmbEvents(iThmbEvents),
m_pTableDoc(pDoc),
m_uiModule(uiModule)
{
}

#include <algorithm>
#include <functional>
using namespace std;

void
CSCBPMLogicEventAndOrDoc::Draw(wxDC * pDc)
{
	assert(pDc);
	CSCDcElement::SetDC((CSCDC *) pDc);
	int i;
	
	for (i = 0; i < BLOCK_15; i++) 
		m_parrBlock[i]->Draw();
	
	if(m_iThmbEvents)
	{
		//block 15 & switches
		for (i = BLOCK_15; i <= (BLOCK_15 + m_iThmbEvents); i++)
			m_parrBlock[i]->Draw();

		m_parrBlock[BLOCK_15_TEXT]->Draw();
		m_parrBlock[BLOCK_15_TEXT_THMB]->Draw();
		
		//texts
		for (i = BLOCK_15_TEXT_THMB + 15; i > (BLOCK_15_TEXT_THMB + 15 - m_iThmbEvents); i--)
			m_parrBlock[i]->Draw();
	}
	
	wxPen pen = pDc->GetPen();
	
	pen.SetColour(wxColour(*wxRED));
	pDc->SetPen(pen);
	
	for (i = WIRE_0_0; i < WIRE_15_0; i++)
      m_parrWire[i]->Draw();    
	
	if(m_iThmbEvents)
	{
		for (i = WIRE_15_14; i > (WIRE_15_14 - m_iThmbEvents); i--)
			m_parrWire[i]->Draw();
		
		for (i = WIRE_FROM_MAIN_TO_15; i >= (WIRE_FROM_MAIN_TO_15 - m_iThmbEvents); i--)
			m_parrWire[i]->Draw();
	}
	
	pen.SetColour(wxColour(*wxBLACK));
	pDc->SetPen(pen);
}

void
CSCBPMLogicEventAndOrDoc::CreateBlocks()
{
	CSCBlock::setBlockScale(1.0);
	m_parrBlock = new CSCBlock* [BLOCKS];
	m_parrWire = new CSCWire* [WIRES];
	
	wxPoint* pt;
	int i;
	wxString str;
	
	wxCoord xDiag = START_X;
	wxCoord yDiag = 30;
	
	for(i=0; i < 10; i++)
	{
		pt = new wxPoint[2];
		pt[0] = wxPoint(xDiag, yDiag + GRID_STEP*i);
		pt[1] = wxPoint(xDiag + GRID_STEP + GRID_STEP*i, yDiag + GRID_STEP*i);
		m_parrWire[WIRE_0_0 + i] = new CSCWire(2, pt);
		
		m_parrBlock[BLOCK_4_SW0 + i] = new CSCSwitch2((BLOCK_4_SW0 + i), CSCSwitchState::SWITCHED_OFF, 
			xDiag + GRID_STEP + GRID_STEP*i, yDiag + GRID_STEP*i,
			CSCBlock::CONNECT_0,
			CSCBlock::ORIGIN);
	}
	
	for(i=0; i < 10; i++)
	{
		str.Printf("E%d", i);
		m_parrBlock[BLOCK_4_TEXT0 + i] = new CSCTextBlock(
			str.c_str(), xDiag, yDiag + GRID_STEP*i + 1, CSCTextBlock::TXT_TOP_RIGHT, CSCBlock::ORIGIN);
	}
	
	xDiag = m_parrBlock[BLOCK_4_SW0 + i - 1]->ConnectX(1);
	yDiag = m_parrBlock[BLOCK_4_SW0 + i - 1]->ConnectY(1);
	
	m_parrBlock[BLOCK_4] = m_bOr ? (CSCBlock*)( new CSCOrXIn(xDiag, yDiag, CSCBlock::CONNECT_10, 
		CSCBlock::ORIGIN, 10) ) : (CSCBlock*)(new CSCAndXIn(xDiag, yDiag, CSCBlock::CONNECT_10, 
		CSCBlock::ORIGIN, 10) );
	
	str.Printf("S%d", 4);
	m_parrBlock[BLOCK_4 + 1] = new CSCTextBlock(
		str.c_str(), m_parrBlock[BLOCK_4]->ConnectX(1) + m_parrBlock[BLOCK_4]->Width()/2, m_parrBlock[BLOCK_4]->ConnectY(1) - GRID_STEP, CSCTextBlock::TXT_TOP_CENTER, CSCBlock::ORIGIN);
	
	for(i=0; i < 10; i++)
	{
		pt = new wxPoint[2];
		pt[0] = wxPoint(m_parrBlock[BLOCK_4]->ConnectX(i+1), m_parrBlock[BLOCK_4]->ConnectY(i+1));
		pt[1] = wxPoint(m_parrBlock[BLOCK_4_SW0 + i]->ConnectX(1), m_parrBlock[BLOCK_4]->ConnectY(i+1));
		m_parrWire[WIRE_0_10 + i] = new CSCWire(2, pt);
	}
	
	///////////////////////////////////////
	
	xDiag = m_parrBlock[BLOCK_4]->ConnectX(0) + GRID_STEP*2;
	yDiag = 30;
	
	for(i=0; i < 10; i++)
	{
		pt = new wxPoint[2];
		pt[0] = wxPoint(xDiag, yDiag + GRID_STEP*i);
		pt[1] = wxPoint(xDiag + GRID_STEP + GRID_STEP*i, yDiag + GRID_STEP*i);
		m_parrWire[WIRE_1_0 + i] = new CSCWire(2, pt);
		
		m_parrBlock[BLOCK_3_SW0 + i] = new CSCSwitch2((BLOCK_3_SW0 + i), CSCSwitchState::SWITCHED_OFF, 
			xDiag + GRID_STEP + GRID_STEP*i, yDiag + GRID_STEP*i,
			CSCBlock::CONNECT_0,
			CSCBlock::ORIGIN);
	}
	
	for(i=0; i < 10; i++)
	{
		str.Printf("E%d", i);
		m_parrBlock[BLOCK_3_TEXT0 + i] = new CSCTextBlock(
			str.c_str(), xDiag, yDiag + GRID_STEP*i + 1, CSCTextBlock::TXT_TOP_RIGHT, CSCBlock::ORIGIN);
	}
	
	xDiag = m_parrBlock[BLOCK_3_SW0 + i - 1]->ConnectX(1);
	yDiag = m_parrBlock[BLOCK_3_SW0 + i - 1]->ConnectY(1);
	
	m_parrBlock[BLOCK_3] = m_bOr ? (CSCBlock*)( new CSCOrXIn(xDiag, yDiag, CSCBlock::CONNECT_10, 
		CSCBlock::ORIGIN, 10) ) : (CSCBlock*)(new CSCAndXIn(xDiag, yDiag, CSCBlock::CONNECT_10, 
		CSCBlock::ORIGIN, 10) );
	
	str.Printf("S%d", 3);
	m_parrBlock[BLOCK_3 + 1] = new CSCTextBlock(
		str.c_str(), m_parrBlock[BLOCK_3]->ConnectX(1) + m_parrBlock[BLOCK_3]->Width()/2, m_parrBlock[BLOCK_3]->ConnectY(1) - GRID_STEP, CSCTextBlock::TXT_TOP_CENTER, CSCBlock::ORIGIN);
	
	for(i=0; i < 10; i++)
	{
		pt = new wxPoint[2];
		pt[0] = wxPoint(m_parrBlock[BLOCK_3]->ConnectX(i+1), m_parrBlock[BLOCK_3]->ConnectY(i+1));
		pt[1] = wxPoint(m_parrBlock[BLOCK_3_SW0 + i]->ConnectX(1), m_parrBlock[BLOCK_3]->ConnectY(i+1));
		m_parrWire[WIRE_1_10 + i] = new CSCWire(2, pt);
	}
	
	///////////////////////////////////////
	
	xDiag = m_parrBlock[BLOCK_3]->ConnectX(0) + GRID_STEP*2;
	yDiag = 30;
	
	for(i=0; i < 10; i++)
	{
		pt = new wxPoint[2];
		pt[0] = wxPoint(xDiag, yDiag + GRID_STEP*i);
		pt[1] = wxPoint(xDiag + GRID_STEP + GRID_STEP*i, yDiag + GRID_STEP*i);
		m_parrWire[WIRE_2_0 + i] = new CSCWire(2, pt);
		
		m_parrBlock[BLOCK_2_SW0 + i] = new CSCSwitch2((BLOCK_2_SW0 + i), CSCSwitchState::SWITCHED_OFF, 
			xDiag + GRID_STEP + GRID_STEP*i, yDiag + GRID_STEP*i,
			CSCBlock::CONNECT_0,
			CSCBlock::ORIGIN);
	}
	
	for(i=0; i < 10; i++)
	{
		str.Printf("E%d", i);
		m_parrBlock[BLOCK_2_TEXT0 + i] = new CSCTextBlock(
			str.c_str(), xDiag, yDiag + GRID_STEP*i + 1, CSCTextBlock::TXT_TOP_RIGHT, CSCBlock::ORIGIN);
	}
	
	xDiag = m_parrBlock[BLOCK_2_SW0 + i - 1]->ConnectX(1);
	yDiag = m_parrBlock[BLOCK_2_SW0 + i - 1]->ConnectY(1);
	
	m_parrBlock[BLOCK_2] = m_bOr ? (CSCBlock*)( new CSCOrXIn(xDiag, yDiag, CSCBlock::CONNECT_10, 
		CSCBlock::ORIGIN, 10) ) : (CSCBlock*)(new CSCAndXIn(xDiag, yDiag, CSCBlock::CONNECT_10, 
		CSCBlock::ORIGIN, 10) );
	
	str.Printf("S%d", 2);
	m_parrBlock[BLOCK_2 + 1] = new CSCTextBlock(
		str.c_str(), m_parrBlock[BLOCK_2]->ConnectX(1) + m_parrBlock[BLOCK_2]->Width()/2, m_parrBlock[BLOCK_3]->ConnectY(1) - GRID_STEP, CSCTextBlock::TXT_TOP_CENTER, CSCBlock::ORIGIN);
	
	for(i=0; i < 10; i++)
	{
		pt = new wxPoint[2];
		pt[0] = wxPoint(m_parrBlock[BLOCK_2]->ConnectX(i+1), m_parrBlock[BLOCK_2]->ConnectY(i+1));
		pt[1] = wxPoint(m_parrBlock[BLOCK_2_SW0 + i]->ConnectX(1), m_parrBlock[BLOCK_2]->ConnectY(i+1));
		m_parrWire[WIRE_2_10 + i] = new CSCWire(2, pt);
	}
	
	///////////////////////////////////////
	
	xDiag = m_parrBlock[BLOCK_2]->ConnectX(0) + GRID_STEP*2;
	yDiag = 30;
	
	for(i=0; i < 10; i++)
	{
		pt = new wxPoint[2];
		pt[0] = wxPoint(xDiag, yDiag + GRID_STEP*i);
		pt[1] = wxPoint(xDiag + GRID_STEP + GRID_STEP*i, yDiag + GRID_STEP*i);
		m_parrWire[WIRE_3_0 + i] = new CSCWire(2, pt);
		
		m_parrBlock[BLOCK_1_SW0 + i] = new CSCSwitch2((BLOCK_1_SW0 + i), CSCSwitchState::SWITCHED_OFF, 
			xDiag + GRID_STEP + GRID_STEP*i, yDiag + GRID_STEP*i,
			CSCBlock::CONNECT_0,
			CSCBlock::ORIGIN);
	}
	
	for(i=0; i < 10; i++)
	{
		str.Printf("E%d", i);
		m_parrBlock[BLOCK_1_TEXT0 + i] = new CSCTextBlock(
			str.c_str(), xDiag, yDiag + GRID_STEP*i + 1, CSCTextBlock::TXT_TOP_RIGHT, CSCBlock::ORIGIN);
	}
	
	xDiag = m_parrBlock[BLOCK_1_SW0 + i - 1]->ConnectX(1);
	yDiag = m_parrBlock[BLOCK_1_SW0 + i - 1]->ConnectY(1);
	
	m_parrBlock[BLOCK_1] = m_bOr ? (CSCBlock*)( new CSCOrXIn(xDiag, yDiag, CSCBlock::CONNECT_10, 
		CSCBlock::ORIGIN, 10) ) : (CSCBlock*)(new CSCAndXIn(xDiag, yDiag, CSCBlock::CONNECT_10, 
		CSCBlock::ORIGIN, 10) );
	
	str.Printf("S%d", 1);
	m_parrBlock[BLOCK_1 + 1] = new CSCTextBlock(
		str.c_str(), m_parrBlock[BLOCK_1]->ConnectX(1) + m_parrBlock[BLOCK_1]->Width()/2, m_parrBlock[BLOCK_1]->ConnectY(1) - GRID_STEP, CSCTextBlock::TXT_TOP_CENTER, CSCBlock::ORIGIN);
	
	for(i=0; i < 10; i++)
	{
		pt = new wxPoint[2];
		pt[0] = wxPoint(m_parrBlock[BLOCK_1]->ConnectX(i+1), m_parrBlock[BLOCK_1]->ConnectY(i+1));
		pt[1] = wxPoint(m_parrBlock[BLOCK_1_SW0 + i]->ConnectX(1), m_parrBlock[BLOCK_1]->ConnectY(i+1));
		m_parrWire[WIRE_3_10 + i] = new CSCWire(2, pt);
	}
	
	///////////////////////////////////////
	
	xDiag = m_parrBlock[BLOCK_1]->ConnectX(0) + GRID_STEP*2;
	yDiag = 30;
	
	for(i=0; i < 10; i++)
	{
		pt = new wxPoint[2];
		pt[0] = wxPoint(xDiag, yDiag + GRID_STEP*i);
		pt[1] = wxPoint(xDiag + GRID_STEP + GRID_STEP*i, yDiag + GRID_STEP*i);
		m_parrWire[WIRE_4_0 + i] = new CSCWire(2, pt);
		
		m_parrBlock[BLOCK_0_SW0 + i] = new CSCSwitch2((BLOCK_0_SW0 + i), CSCSwitchState::SWITCHED_OFF, 
			xDiag + GRID_STEP + GRID_STEP*i, yDiag + GRID_STEP*i,
			CSCBlock::CONNECT_0,
			CSCBlock::ORIGIN);
	}
	
	for(i=0; i < 10; i++)
	{
		str.Printf("E%d", i);
		m_parrBlock[BLOCK_0_TEXT0 + i] = new CSCTextBlock(
			str.c_str(), xDiag, yDiag + GRID_STEP*i + 1, CSCTextBlock::TXT_TOP_RIGHT, CSCBlock::ORIGIN);
	}
	
	xDiag = m_parrBlock[BLOCK_0_SW0 + i - 1]->ConnectX(1);
	yDiag = m_parrBlock[BLOCK_0_SW0 + i - 1]->ConnectY(1);
	
	m_parrBlock[BLOCK_0] = m_bOr ? (CSCBlock*)( new CSCOrXIn(xDiag, yDiag, CSCBlock::CONNECT_10, 
		CSCBlock::ORIGIN, 10) ) : (CSCBlock*)(new CSCAndXIn(xDiag, yDiag, CSCBlock::CONNECT_10, 
		CSCBlock::ORIGIN, 10) );
	
	str.Printf("S%d", 0);
	m_parrBlock[BLOCK_0 + 1] = new CSCTextBlock(
		str.c_str(), m_parrBlock[BLOCK_0]->ConnectX(1) + m_parrBlock[BLOCK_0]->Width()/2, m_parrBlock[BLOCK_0]->ConnectY(1) - GRID_STEP, CSCTextBlock::TXT_TOP_CENTER, CSCBlock::ORIGIN);
	
	for(i=0; i < 10; i++)
	{
		pt = new wxPoint[2];
		pt[0] = wxPoint(m_parrBlock[BLOCK_0]->ConnectX(i+1), m_parrBlock[BLOCK_0]->ConnectY(i+1));
		pt[1] = wxPoint(m_parrBlock[BLOCK_0_SW0 + i]->ConnectX(1), m_parrBlock[BLOCK_0]->ConnectY(i+1));
		m_parrWire[WIRE_4_10 + i] = new CSCWire(2, pt);
	}
	
	///////////////////////////////////////////////
	
	xDiag = m_parrBlock[BLOCK_0]->ConnectX(0) + GRID_STEP*3;
	yDiag = m_parrBlock[BLOCK_0]->ConnectY(10) + GRID_STEP*5;
	
	m_parrBlock[BLOCK_MAIN] = m_bOr ? (CSCBlock*)( new CSCOrXIn(xDiag, yDiag, CSCBlock::CONNECT_1, 
		CSCBlock::ORIGIN, m_iThmbEvents ? 11 : 10) ) : (CSCBlock*)(new CSCAndXIn(xDiag, yDiag, CSCBlock::CONNECT_1, 
		CSCBlock::ORIGIN, m_iThmbEvents ? 11 : 10) );
	
	pt = new wxPoint[2];
	pt[0] = wxPoint(m_parrBlock[BLOCK_MAIN]->ConnectX(0), m_parrBlock[BLOCK_MAIN]->ConnectY(0));
	pt[1] = wxPoint(m_parrBlock[BLOCK_MAIN]->ConnectX(0) + GRID_STEP*3, m_parrBlock[BLOCK_MAIN]->ConnectY(0));
	m_parrWire[WIRE_MAIN] = new CSCWire(2, pt);
	
	str.Printf("%s-%d", m_bOr ? "OR" : "AND", m_iNum);
	m_parrBlock[BLOCK_MAIN_TEXT] = new CSCTextBlock(
		str.c_str(), m_parrBlock[BLOCK_MAIN]->ConnectX(0), m_parrBlock[BLOCK_MAIN]->ConnectY(0), CSCTextBlock::TXT_TOP_RIGHT, CSCBlock::ORIGIN);
	
	for(i=0; i < 10; i++)
	{
		str.Printf("S%d", i);
		m_parrBlock[BLOCK_MAIN_TEXT_SW0 + i] = new CSCTextBlock(
			str.c_str(), m_parrBlock[BLOCK_MAIN]->ConnectX(1), m_parrBlock[BLOCK_MAIN]->ConnectY(i+1) - GRID_STEP/2, CSCTextBlock::TXT_LEFT_CENTER, CSCBlock::ORIGIN);
	}
	
	///////////////////////////////////////////////
	
	xDiag = START_X;
	yDiag = m_parrBlock[BLOCK_MAIN]->ConnectY(10) + GRID_STEP*5;
	
	for(i=0; i < 10; i++)
	{
		pt = new wxPoint[2];
		pt[0] = wxPoint(xDiag, yDiag + GRID_STEP*i);
		pt[1] = wxPoint(xDiag + GRID_STEP + GRID_STEP*i, yDiag + GRID_STEP*i);
		m_parrWire[WIRE_5_0 + i] = new CSCWire(2, pt);
		
		m_parrBlock[BLOCK_5_SW0 + i] = new CSCSwitch2((BLOCK_5_SW0 + i), CSCSwitchState::SWITCHED_OFF, 
			xDiag + GRID_STEP + GRID_STEP*i, yDiag + GRID_STEP*i,
			CSCBlock::CONNECT_0,
			CSCBlock::ORIGIN);
	}
	
	for(i=0; i < 10; i++)
	{
		str.Printf("E%d", i);
		m_parrBlock[BLOCK_5_TEXT0 + i] = new CSCTextBlock(
			str.c_str(), xDiag, yDiag + GRID_STEP*i + 1, CSCTextBlock::TXT_TOP_RIGHT, CSCBlock::ORIGIN);
	}
	
	xDiag = m_parrBlock[BLOCK_5_SW0 + i - 1]->ConnectX(1);
	yDiag = m_parrBlock[BLOCK_5_SW0 + i - 1]->ConnectY(1);
	
	m_parrBlock[BLOCK_5] = m_bOr ? (CSCBlock*)( new CSCOrXIn(xDiag, yDiag, CSCBlock::CONNECT_10, 
		CSCBlock::ORIGIN, 10) ) : (CSCBlock*)(new CSCAndXIn(xDiag, yDiag, CSCBlock::CONNECT_10, 
		CSCBlock::ORIGIN, 10) );
	
	str.Printf("S%d", 5);
	m_parrBlock[BLOCK_5 + 1] = new CSCTextBlock(
		str.c_str(), m_parrBlock[BLOCK_5]->ConnectX(1) + m_parrBlock[BLOCK_5]->Width()/2, m_parrBlock[BLOCK_5]->ConnectY(1) - GRID_STEP, CSCTextBlock::TXT_TOP_CENTER, CSCBlock::ORIGIN);
	
	for(i=0; i < 10; i++)
	{
		pt = new wxPoint[2];
		pt[0] = wxPoint(m_parrBlock[BLOCK_5]->ConnectX(i+1), m_parrBlock[BLOCK_5]->ConnectY(i+1));
		pt[1] = wxPoint(m_parrBlock[BLOCK_5_SW0 + i]->ConnectX(1), m_parrBlock[BLOCK_5]->ConnectY(i+1));
		m_parrWire[WIRE_5_10 + i] = new CSCWire(2, pt);
	}
	
	
	///////////////////////////////////////
	
	xDiag = m_parrBlock[BLOCK_5]->ConnectX(0) + GRID_STEP*2;
	yDiag = m_parrBlock[BLOCK_5]->ConnectY(1);
	
	for(i=0; i < 10; i++)
	{
		pt = new wxPoint[2];
		pt[0] = wxPoint(xDiag, yDiag + GRID_STEP*i);
		pt[1] = wxPoint(xDiag + GRID_STEP + GRID_STEP*i, yDiag + GRID_STEP*i);
		m_parrWire[WIRE_6_0 + i] = new CSCWire(2, pt);
		
		m_parrBlock[BLOCK_6_SW0 + i] = new CSCSwitch2((BLOCK_6_SW0 + i), CSCSwitchState::SWITCHED_OFF, 
			xDiag + GRID_STEP + GRID_STEP*i, yDiag + GRID_STEP*i,
			CSCBlock::CONNECT_0,
			CSCBlock::ORIGIN);
	}
	
	for(i=0; i < 10; i++)
	{
		str.Printf("E%d", i);
		m_parrBlock[BLOCK_6_TEXT0 + i] = new CSCTextBlock(
			str.c_str(), xDiag, yDiag + GRID_STEP*i + 1, CSCTextBlock::TXT_TOP_RIGHT, CSCBlock::ORIGIN);
	}
	
	xDiag = m_parrBlock[BLOCK_6_SW0 + i - 1]->ConnectX(1);
	yDiag = m_parrBlock[BLOCK_6_SW0 + i - 1]->ConnectY(1);
	
	m_parrBlock[BLOCK_6] = m_bOr ? (CSCBlock*)( new CSCOrXIn(xDiag, yDiag, CSCBlock::CONNECT_10, 
		CSCBlock::ORIGIN, 10) ) : (CSCBlock*)(new CSCAndXIn(xDiag, yDiag, CSCBlock::CONNECT_10, 
		CSCBlock::ORIGIN, 10) );
	
	str.Printf("S%d", 6);
	m_parrBlock[BLOCK_6 + 1] = new CSCTextBlock(
		str.c_str(), m_parrBlock[BLOCK_3]->ConnectX(1) + m_parrBlock[BLOCK_6]->Width()/2, m_parrBlock[BLOCK_6]->ConnectY(1) - GRID_STEP, CSCTextBlock::TXT_TOP_CENTER, CSCBlock::ORIGIN);
	
	for(i=0; i < 10; i++)
	{
		pt = new wxPoint[2];
		pt[0] = wxPoint(m_parrBlock[BLOCK_6]->ConnectX(i+1), m_parrBlock[BLOCK_6]->ConnectY(i+1));
		pt[1] = wxPoint(m_parrBlock[BLOCK_6_SW0 + i]->ConnectX(1), m_parrBlock[BLOCK_6]->ConnectY(i+1));
		m_parrWire[WIRE_6_10 + i] = new CSCWire(2, pt);
	}
	
	///////////////////////////////////////
	
	xDiag = m_parrBlock[BLOCK_6]->ConnectX(0) + GRID_STEP*2;
	yDiag = m_parrBlock[BLOCK_6]->ConnectY(1);
	
	for(i=0; i < 10; i++)
	{
		pt = new wxPoint[2];
		pt[0] = wxPoint(xDiag, yDiag + GRID_STEP*i);
		pt[1] = wxPoint(xDiag + GRID_STEP + GRID_STEP*i, yDiag + GRID_STEP*i);
		m_parrWire[WIRE_7_0 + i] = new CSCWire(2, pt);
		
		m_parrBlock[BLOCK_7_SW0 + i] = new CSCSwitch2((BLOCK_7_SW0 + i), CSCSwitchState::SWITCHED_OFF, 
			xDiag + GRID_STEP + GRID_STEP*i, yDiag + GRID_STEP*i,
			CSCBlock::CONNECT_0,
			CSCBlock::ORIGIN);
	}
	
	for(i=0; i < 10; i++)
	{
		str.Printf("E%d", i);
		m_parrBlock[BLOCK_7_TEXT0 + i] = new CSCTextBlock(
			str.c_str(), xDiag, yDiag + GRID_STEP*i + 1, CSCTextBlock::TXT_TOP_RIGHT, CSCBlock::ORIGIN);
	}
	
	xDiag = m_parrBlock[BLOCK_7_SW0 + i - 1]->ConnectX(1);
	yDiag = m_parrBlock[BLOCK_7_SW0 + i - 1]->ConnectY(1);
	
	m_parrBlock[BLOCK_7] = m_bOr ? (CSCBlock*)( new CSCOrXIn(xDiag, yDiag, CSCBlock::CONNECT_10, 
		CSCBlock::ORIGIN, 10) ) : (CSCBlock*)(new CSCAndXIn(xDiag, yDiag, CSCBlock::CONNECT_10, 
		CSCBlock::ORIGIN, 10) );
	
	str.Printf("S%d", 7);
	m_parrBlock[BLOCK_7 + 1] = new CSCTextBlock(
		str.c_str(), m_parrBlock[BLOCK_7]->ConnectX(1) + m_parrBlock[BLOCK_7]->Width()/2, m_parrBlock[BLOCK_7]->ConnectY(1) - GRID_STEP, CSCTextBlock::TXT_TOP_CENTER, CSCBlock::ORIGIN);
	
	for(i=0; i < 10; i++)
	{
		pt = new wxPoint[2];
		pt[0] = wxPoint(m_parrBlock[BLOCK_7]->ConnectX(i+1), m_parrBlock[BLOCK_7]->ConnectY(i+1));
		pt[1] = wxPoint(m_parrBlock[BLOCK_7_SW0 + i]->ConnectX(1), m_parrBlock[BLOCK_7]->ConnectY(i+1));
		m_parrWire[WIRE_7_10 + i] = new CSCWire(2, pt);
	}
	
	///////////////////////////////////////
	
	xDiag = m_parrBlock[BLOCK_7]->ConnectX(0) + GRID_STEP*2;
	yDiag = m_parrBlock[BLOCK_7]->ConnectY(1);
	
	for(i=0; i < 10; i++)
	{
		pt = new wxPoint[2];
		pt[0] = wxPoint(xDiag, yDiag + GRID_STEP*i);
		pt[1] = wxPoint(xDiag + GRID_STEP + GRID_STEP*i, yDiag + GRID_STEP*i);
		m_parrWire[WIRE_8_0 + i] = new CSCWire(2, pt);
		
		m_parrBlock[BLOCK_8_SW0 + i] = new CSCSwitch2((BLOCK_8_SW0 + i), CSCSwitchState::SWITCHED_OFF, 
			xDiag + GRID_STEP + GRID_STEP*i, yDiag + GRID_STEP*i,
			CSCBlock::CONNECT_0,
			CSCBlock::ORIGIN);
	}
	
	for(i=0; i < 10; i++)
	{
		str.Printf("E%d", i);
		m_parrBlock[BLOCK_8_TEXT0 + i] = new CSCTextBlock(
			str.c_str(), xDiag, yDiag + GRID_STEP*i + 1, CSCTextBlock::TXT_TOP_RIGHT, CSCBlock::ORIGIN);
	}
	
	xDiag = m_parrBlock[BLOCK_8_SW0 + i - 1]->ConnectX(1);
	yDiag = m_parrBlock[BLOCK_8_SW0 + i - 1]->ConnectY(1);
	
	m_parrBlock[BLOCK_8] = m_bOr ? (CSCBlock*)( new CSCOrXIn(xDiag, yDiag, CSCBlock::CONNECT_10, 
		CSCBlock::ORIGIN, 10) ) : (CSCBlock*)(new CSCAndXIn(xDiag, yDiag, CSCBlock::CONNECT_10, 
		CSCBlock::ORIGIN, 10) );
	
	str.Printf("S%d", 8);
	m_parrBlock[BLOCK_8 + 1] = new CSCTextBlock(
		str.c_str(), m_parrBlock[BLOCK_8]->ConnectX(1) + m_parrBlock[BLOCK_8]->Width()/2, m_parrBlock[BLOCK_8]->ConnectY(1) - GRID_STEP, CSCTextBlock::TXT_TOP_CENTER, CSCBlock::ORIGIN);
	
	for(i=0; i < 10; i++)
	{
		pt = new wxPoint[2];
		pt[0] = wxPoint(m_parrBlock[BLOCK_8]->ConnectX(i+1), m_parrBlock[BLOCK_8]->ConnectY(i+1));
		pt[1] = wxPoint(m_parrBlock[BLOCK_8_SW0 + i]->ConnectX(1), m_parrBlock[BLOCK_8]->ConnectY(i+1));
		m_parrWire[WIRE_8_10 + i] = new CSCWire(2, pt);
	}
	
	///////////////////////////////////////
	
	xDiag = m_parrBlock[BLOCK_8]->ConnectX(0) + GRID_STEP*2;
	yDiag = m_parrBlock[BLOCK_8]->ConnectY(1);
	
	for(i=0; i < 10; i++)
	{
		pt = new wxPoint[2];
		pt[0] = wxPoint(xDiag, yDiag + GRID_STEP*i);
		pt[1] = wxPoint(xDiag + GRID_STEP + GRID_STEP*i, yDiag + GRID_STEP*i);
		m_parrWire[WIRE_9_0 + i] = new CSCWire(2, pt);
		
		m_parrBlock[BLOCK_9_SW0 + i] = new CSCSwitch2((BLOCK_9_SW0 + i), CSCSwitchState::SWITCHED_OFF, 
			xDiag + GRID_STEP + GRID_STEP*i, yDiag + GRID_STEP*i,
			CSCBlock::CONNECT_0,
			CSCBlock::ORIGIN);
	}
	
	for(i=0; i < 10; i++)
	{
		str.Printf("E%d", i);
		m_parrBlock[BLOCK_9_TEXT0 + i] = new CSCTextBlock(
			str.c_str(), xDiag, yDiag + GRID_STEP*i + 1, CSCTextBlock::TXT_TOP_RIGHT, CSCBlock::ORIGIN);
	}
	
	xDiag = m_parrBlock[BLOCK_9_SW0 + i - 1]->ConnectX(1);
	yDiag = m_parrBlock[BLOCK_9_SW0 + i - 1]->ConnectY(1);
	
	m_parrBlock[BLOCK_9] = m_bOr ? (CSCBlock*)( new CSCOrXIn(xDiag, yDiag, CSCBlock::CONNECT_10, 
		CSCBlock::ORIGIN, 10) ) : (CSCBlock*)(new CSCAndXIn(xDiag, yDiag, CSCBlock::CONNECT_10, 
		CSCBlock::ORIGIN, 10) );
	
	str.Printf("S%d", 9);
	m_parrBlock[BLOCK_9 + 1] = new CSCTextBlock(
		str.c_str(), m_parrBlock[BLOCK_9]->ConnectX(1) + m_parrBlock[BLOCK_9]->Width()/2, m_parrBlock[BLOCK_9]->ConnectY(1) - GRID_STEP, CSCTextBlock::TXT_TOP_CENTER, CSCBlock::ORIGIN);
	
	for(i=0; i < 10; i++)
	{
		pt = new wxPoint[2];
		pt[0] = wxPoint(m_parrBlock[BLOCK_9]->ConnectX(i+1), m_parrBlock[BLOCK_9]->ConnectY(i+1));
		pt[1] = wxPoint(m_parrBlock[BLOCK_9_SW0 + i]->ConnectX(1), m_parrBlock[BLOCK_9]->ConnectY(i+1));
		m_parrWire[WIRE_9_10 + i] = new CSCWire(2, pt);
	}
	
	/////////////////////////////
	
	pt = new wxPoint[4];
	pt[0] = wxPoint(m_parrBlock[BLOCK_MAIN]->ConnectX(1), m_parrBlock[BLOCK_MAIN]->ConnectY(1));
	pt[1] = wxPoint(m_parrBlock[BLOCK_0]->ConnectX(0) + GRID_STEP, m_parrBlock[BLOCK_MAIN]->ConnectY(1));
	pt[2] = wxPoint(m_parrBlock[BLOCK_0]->ConnectX(0) + GRID_STEP, m_parrBlock[BLOCK_0]->ConnectY(0));
	pt[3] = wxPoint(m_parrBlock[BLOCK_0]->ConnectX(0), m_parrBlock[BLOCK_0]->ConnectY(0));
	m_parrWire[WIRE_FROM_BLOCK_0_TO_MAIN] = new CSCWire(4, pt);
	
	pt = new wxPoint[4];
	pt[0] = wxPoint(m_parrBlock[BLOCK_MAIN]->ConnectX(1), m_parrBlock[BLOCK_MAIN]->ConnectY(2));
	pt[1] = wxPoint(m_parrBlock[BLOCK_1]->ConnectX(0) + GRID_STEP, m_parrBlock[BLOCK_MAIN]->ConnectY(2));
	pt[2] = wxPoint(m_parrBlock[BLOCK_1]->ConnectX(0) + GRID_STEP, m_parrBlock[BLOCK_1]->ConnectY(0));
	pt[3] = wxPoint(m_parrBlock[BLOCK_1]->ConnectX(0), m_parrBlock[BLOCK_1]->ConnectY(0));
	m_parrWire[WIRE_FROM_BLOCK_1_TO_MAIN] = new CSCWire(4, pt);
	
	pt = new wxPoint[4];
	pt[0] = wxPoint(m_parrBlock[BLOCK_MAIN]->ConnectX(1), m_parrBlock[BLOCK_MAIN]->ConnectY(3));
	pt[1] = wxPoint(m_parrBlock[BLOCK_2]->ConnectX(0) + GRID_STEP, m_parrBlock[BLOCK_MAIN]->ConnectY(3));
	pt[2] = wxPoint(m_parrBlock[BLOCK_2]->ConnectX(0) + GRID_STEP, m_parrBlock[BLOCK_2]->ConnectY(0));
	pt[3] = wxPoint(m_parrBlock[BLOCK_2]->ConnectX(0), m_parrBlock[BLOCK_2]->ConnectY(0));
	m_parrWire[WIRE_FROM_BLOCK_2_TO_MAIN] = new CSCWire(4, pt);
	
	pt = new wxPoint[4];
	pt[0] = wxPoint(m_parrBlock[BLOCK_MAIN]->ConnectX(1), m_parrBlock[BLOCK_MAIN]->ConnectY(4));
	pt[1] = wxPoint(m_parrBlock[BLOCK_3]->ConnectX(0) + GRID_STEP, m_parrBlock[BLOCK_MAIN]->ConnectY(4));
	pt[2] = wxPoint(m_parrBlock[BLOCK_3]->ConnectX(0) + GRID_STEP, m_parrBlock[BLOCK_2]->ConnectY(0));
	pt[3] = wxPoint(m_parrBlock[BLOCK_3]->ConnectX(0), m_parrBlock[BLOCK_3]->ConnectY(0));
	m_parrWire[WIRE_FROM_BLOCK_3_TO_MAIN] = new CSCWire(4, pt);
	
	pt = new wxPoint[4];
	pt[0] = wxPoint(m_parrBlock[BLOCK_MAIN]->ConnectX(1), m_parrBlock[BLOCK_MAIN]->ConnectY(5));
	pt[1] = wxPoint(m_parrBlock[BLOCK_4]->ConnectX(0) + GRID_STEP, m_parrBlock[BLOCK_MAIN]->ConnectY(5));
	pt[2] = wxPoint(m_parrBlock[BLOCK_4]->ConnectX(0) + GRID_STEP, m_parrBlock[BLOCK_4]->ConnectY(0));
	pt[3] = wxPoint(m_parrBlock[BLOCK_4]->ConnectX(0), m_parrBlock[BLOCK_4]->ConnectY(0));
	m_parrWire[WIRE_FROM_BLOCK_4_TO_MAIN] = new CSCWire(4, pt);
	
	
	pt = new wxPoint[4];
	pt[0] = wxPoint(m_parrBlock[BLOCK_MAIN]->ConnectX(1), m_parrBlock[BLOCK_MAIN]->ConnectY(10));
	pt[1] = wxPoint(m_parrBlock[BLOCK_9]->ConnectX(0) + GRID_STEP, m_parrBlock[BLOCK_MAIN]->ConnectY(10));
	pt[2] = wxPoint(m_parrBlock[BLOCK_9]->ConnectX(0) + GRID_STEP, m_parrBlock[BLOCK_9]->ConnectY(0));
	pt[3] = wxPoint(m_parrBlock[BLOCK_9]->ConnectX(0), m_parrBlock[BLOCK_9]->ConnectY(0));
	m_parrWire[WIRE_FROM_BLOCK_5_TO_MAIN] = new CSCWire(4, pt);
	
	pt = new wxPoint[4];
	pt[0] = wxPoint(m_parrBlock[BLOCK_MAIN]->ConnectX(1), m_parrBlock[BLOCK_MAIN]->ConnectY(9));
	pt[1] = wxPoint(m_parrBlock[BLOCK_8]->ConnectX(0) + GRID_STEP, m_parrBlock[BLOCK_MAIN]->ConnectY(9));
	pt[2] = wxPoint(m_parrBlock[BLOCK_8]->ConnectX(0) + GRID_STEP, m_parrBlock[BLOCK_8]->ConnectY(0));
	pt[3] = wxPoint(m_parrBlock[BLOCK_8]->ConnectX(0), m_parrBlock[BLOCK_8]->ConnectY(0));
	m_parrWire[WIRE_FROM_BLOCK_6_TO_MAIN] = new CSCWire(4, pt);
	
	pt = new wxPoint[4];
	pt[0] = wxPoint(m_parrBlock[BLOCK_MAIN]->ConnectX(1), m_parrBlock[BLOCK_MAIN]->ConnectY(8));
	pt[1] = wxPoint(m_parrBlock[BLOCK_7]->ConnectX(0) + GRID_STEP, m_parrBlock[BLOCK_MAIN]->ConnectY(8));
	pt[2] = wxPoint(m_parrBlock[BLOCK_7]->ConnectX(0) + GRID_STEP, m_parrBlock[BLOCK_7]->ConnectY(0));
	pt[3] = wxPoint(m_parrBlock[BLOCK_7]->ConnectX(0), m_parrBlock[BLOCK_7]->ConnectY(0));
	m_parrWire[WIRE_FROM_BLOCK_7_TO_MAIN] = new CSCWire(4, pt);
	
	pt = new wxPoint[4];
	pt[0] = wxPoint(m_parrBlock[BLOCK_MAIN]->ConnectX(1), m_parrBlock[BLOCK_MAIN]->ConnectY(7));
	pt[1] = wxPoint(m_parrBlock[BLOCK_6]->ConnectX(0) + GRID_STEP, m_parrBlock[BLOCK_MAIN]->ConnectY(7));
	pt[2] = wxPoint(m_parrBlock[BLOCK_6]->ConnectX(0) + GRID_STEP, m_parrBlock[BLOCK_6]->ConnectY(0));
	pt[3] = wxPoint(m_parrBlock[BLOCK_6]->ConnectX(0), m_parrBlock[BLOCK_6]->ConnectY(0));
	m_parrWire[WIRE_FROM_BLOCK_8_TO_MAIN] = new CSCWire(4, pt);
	
	pt = new wxPoint[4];
	pt[0] = wxPoint(m_parrBlock[BLOCK_MAIN]->ConnectX(1), m_parrBlock[BLOCK_MAIN]->ConnectY(6));
	pt[1] = wxPoint(m_parrBlock[BLOCK_5]->ConnectX(0) + GRID_STEP, m_parrBlock[BLOCK_MAIN]->ConnectY(6));
	pt[2] = wxPoint(m_parrBlock[BLOCK_5]->ConnectX(0) + GRID_STEP, m_parrBlock[BLOCK_5]->ConnectY(0));
	pt[3] = wxPoint(m_parrBlock[BLOCK_5]->ConnectX(0), m_parrBlock[BLOCK_5]->ConnectY(0));
	m_parrWire[WIRE_FROM_BLOCK_9_TO_MAIN] = new CSCWire(4, pt);
	
	///////////////
	
	xDiag = m_parrBlock[BLOCK_9]->ConnectX(0);
	yDiag = m_parrBlock[BLOCK_9]->ConnectY(10) + GRID_STEP*13;
	
	m_parrBlock[BLOCK_15] = m_bOr ? (CSCBlock*)( new CSCOrXIn(xDiag, yDiag, CSCBlock::CONNECT_0, 
		CSCBlock::ORIGIN, m_iThmbEvents) ) : (CSCBlock*)(new CSCAndXIn(xDiag, yDiag, CSCBlock::CONNECT_0, 
		CSCBlock::ORIGIN,  m_iThmbEvents) );
	
	for(i=0; i < 15; i++)
	{
		xDiag = m_parrBlock[BLOCK_15]->ConnectX(1) - GRID_STEP*i - m_parrBlock[BLOCK_4_SW0]->Width();
		yDiag = m_parrBlock[BLOCK_15]->ConnectY(1) + GRID_STEP*(14 - i);
		m_parrBlock[BLOCK_15_SW0 + 14 - i/*+ i*/] = new CSCSwitch2((BLOCK_15_SW0 + 14 - i), CSCSwitchState::SWITCHED_OFF, 
			xDiag, yDiag,
			CSCBlock::CONNECT_0,
			CSCBlock::ORIGIN);
		
		pt = new wxPoint[2];
		pt[0] = wxPoint(m_parrBlock[BLOCK_15_SW0 + 14 - i]->ConnectX(1), m_parrBlock[BLOCK_15_SW0 + 14 - i]->ConnectY(1));
		pt[1] = wxPoint(m_parrBlock[BLOCK_15]->ConnectX(1), m_parrBlock[BLOCK_15]->ConnectY(1) + GRID_STEP*(14 - i));
		m_parrWire[WIRE_15_0 + i] = new CSCWire(2, pt);
	}
	
	xDiag = m_parrBlock[BLOCK_15_SW0]->ConnectX(0) - GRID_STEP*2;
	
	for(i=0; i < 15; i++)
	{
		yDiag = m_parrBlock[BLOCK_15_SW0 + 14 - i]->ConnectY(0);
		
		str.Printf("E%d", 14 - i);
		m_parrBlock[BLOCK_15_TEXT_0 + i] = new CSCTextBlock(
			str.c_str(), xDiag, yDiag + 1, CSCTextBlock::TXT_TOP_RIGHT, CSCBlock::ORIGIN);
		
		pt = new wxPoint[2];
		pt[0] = wxPoint(m_parrBlock[BLOCK_15_SW0 + 14 - i]->ConnectX(0), yDiag);
		pt[1] = wxPoint(xDiag, yDiag);
		m_parrWire[WIRE_15_15 + i] = new CSCWire(2, pt);
	}
	
	m_parrBlock[BLOCK_15_TEXT_THMB] = new CSCTextBlock(
		"THMB", m_parrBlock[BLOCK_15]->ConnectX(1) + m_parrBlock[BLOCK_15]->Width()/2, m_parrBlock[BLOCK_15]->ConnectY(1) - GRID_STEP, CSCTextBlock::TXT_TOP_CENTER, CSCBlock::ORIGIN);
	
	m_parrBlock[BLOCK_15_TEXT] = new CSCTextBlock(
		"THMB", m_parrBlock[BLOCK_15]->ConnectX(0), m_parrBlock[BLOCK_15]->ConnectY(0) + GRID_STEP/2, CSCTextBlock::TXT_BOTTOM_RIGHT, CSCBlock::ORIGIN);
	
	
	pt = new wxPoint[4];
	pt[0] = wxPoint(m_parrBlock[BLOCK_MAIN]->ConnectX(1), m_parrBlock[BLOCK_MAIN]->ConnectY(10) + GRID_STEP);
	pt[1] = wxPoint(m_parrBlock[BLOCK_15]->ConnectX(0) + GRID_STEP*2, m_parrBlock[BLOCK_MAIN]->ConnectY(10) + GRID_STEP);
	pt[2] = wxPoint(m_parrBlock[BLOCK_15]->ConnectX(0) + GRID_STEP*2, m_parrBlock[BLOCK_15]->ConnectY(0));
	pt[3] = wxPoint(m_parrBlock[BLOCK_15]->ConnectX(0), m_parrBlock[BLOCK_15]->ConnectY(0));
	m_parrWire[WIRE_FROM_MAIN_TO_15] = new CSCWire(4, pt);
	
	///////////////////
	
	InitBlocks();
	ForceDataFromHW();
}

void
CSCBPMLogicEventAndOrDoc::InitBlocks()
{
}

void
CSCBPMLogicEventAndOrDoc::DataFromHw()
{
    GetMainFrame()->EnableDebug(false);

    for(int s=0; s < SLOTS; s++)
    {
        unsigned int uiValue;
		DocInstDIBU()->GetLogicEventData(m_uiModule, uiValue,  m_iNum*2 + (m_bOr ? 0 : 1 ), s);

        for(int e=0; e < EVENTS; e++)
        {
            ((CSCSwitch2*)m_parrBlock[BLOCK_0_SW0+e+s*BLOCK_1_SW0])->SetState(!!(uiValue & (1 << e)));
        }

    }

    if(m_iThmbEvents)
    {
        unsigned int uiValue;
		DocInstDIBU()->GetLogicEventData(m_uiModule, uiValue,  m_iNum*2 + (m_bOr ? 0 : 1 ), THMB_SLOT_NUM);
    
        for(int e=0; e < m_iThmbEvents; e++)
        {
            ((CSCSwitch2*)m_parrBlock[BLOCK_15_SW0+e])->SetState(!!(uiValue & (1 << e)));
        }
    }
	
	if(m_pTableDoc && m_bHwToTable) 
		m_pTableDoc->ForceDataFromHW();

    GetMainFrame()->EnableDebug(true);


	((CSCDiagramView*)GetFirstView())->Refresh();
}

void
CSCBPMLogicEventAndOrDoc::DataToHw()
{
    GetMainFrame()->EnableDebug(false);

    for(int s=0; s < SLOTS; s++)
    {
        unsigned int uiValue=0;

        for(int e=0; e < EVENTS; e++)
        {
            uiValue |= ((((CSCSwitch2*)m_parrBlock[BLOCK_0_SW0+e+s*BLOCK_1_SW0])->GetState()) << e) ;
        }
		DocInstDIBU()->SetLogicEventData(m_uiModule, uiValue,  m_iNum*2 + (m_bOr ? 0 : 1 ), s);
    }

    if(m_iThmbEvents)
    {
        unsigned int uiValue(0);
    
        for(int e=0; e < m_iThmbEvents; e++)
        {
            uiValue |= ((((CSCSwitch2*)m_parrBlock[BLOCK_15_SW0+e])->GetState()) << e) ;
        }

		DocInstDIBU()->SetLogicEventData(m_uiModule, uiValue,  m_iNum*2 + (m_bOr ? 0 : 1 ), THMB_SLOT_NUM);
    }
    GetMainFrame()->EnableDebug(true);
}

bool
CSCBPMLogicEventAndOrDoc::CompareDocParams(wxString & strViewTitle,
                             CSCInstDIBU * pInstDibu)
{
    return CSCDiagramDoc::CompareDocParams(strViewTitle, pInstDibu);
}


void
CSCBPMLogicEventAndOrDoc::SetSwitchState(CSCSwitch2 * pSwitch, bool bState)
{
    int iSlot;
    int iEvent;
    int CircuitId = pSwitch->CircuitId();
	unsigned int uiValue;

    if(CircuitId < BLOCK_15_SW0)
    {
        iSlot = CircuitId / BLOCK_1_SW0;
        iEvent = CircuitId % BLOCK_1_SW0;
    }
    else
    {
        iSlot = THMB_SLOT_NUM;
        iEvent = CircuitId - BLOCK_15_SW0;
    }

    GetMainFrame()->EnableDebug(false);

	uiValue = DocInstDIBU()->SetLogicEventBit(m_uiModule, bState,  m_iNum*2 + (m_bOr ? 0 : 1 ), iSlot, iEvent);

	pSwitch->SetState(bState);

	if(m_pTableDoc)
	    m_pTableDoc->SetGridCellValue(m_iNum*2 + (m_bOr ? 0 : 1 ), iSlot, uiValue);

    GetMainFrame()->EnableDebug(true);
}

void
CSCBPMLogicEventAndOrDoc::SetSwitchesState(int iSrc, unsigned int uiValue)
{
	if(iSrc < SLOTS)
	{
		for(int i=0; i < EVENTS; i++)
		{
			((CSCSwitch2*)m_parrBlock[BLOCK_0_SW0 + i + iSrc * BLOCK_1_SW0])->SetState(!!(uiValue & (1 << i)));
		}
	}
	else
	{
		for(int i=0; i < m_iThmbEvents; i++)
		{
			((CSCSwitch2*)m_parrBlock[BLOCK_15_SW0+i])->SetState(!!(uiValue & (1 << i)));
		}
	}
	((CSCDiagramView *) GetFirstView())->Refresh();
}




void 
CSCBPMLogicEventAndOrDoc::ForceDataFromHW()
{
	m_bHwToTable = false;
	DataFromHw();
	m_bHwToTable = true;
}
