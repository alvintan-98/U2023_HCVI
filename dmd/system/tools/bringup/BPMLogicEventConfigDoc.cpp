// BPMLogicEventConfigDoc.cpp: implementation of the CSCBPMLogicEventConfigDoc class.
//
//////////////////////////////////////////////////////////////////////

// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif
#include "wx/txtstrm.h"

#if !wxUSE_DOC_VIEW_ARCHITECTURE
#error You must set wxUSE_DOC_VIEW_ARCHITECTURE to 1 in setup.h!
#endif

#include "BPMLogicEventConfigDoc.h"
#include "BPMLogicEventConfigView.h"
#include "BPMLogicEventAndOrDoc.h"
#include "BringupFrame.h"


IMPLEMENT_DYNAMIC_CLASS(CSCBPMLogicEventConfigDoc, CSCInteractDoc)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
wxColour
    CSCBPMLogicEventConfigDoc::m_clrData[3][2] = {
  //Foregraung            Backgraund
    {wxColour(31, 31, 31), wxColour(0xFF, 0xFF, 0xE7)}//default
    ,                           
    {wxColour(0, 175, 0), wxColour(0xFF, 0xFF, 0xE8)}// all changed 
        ,
    {wxColour(0, 175, 0), wxColour(255, 207, 207)}   // not all changed
};

CSCBPMLogicEventConfigDoc::CSCBPMLogicEventConfigDoc(CSCInstDIBU *pInstDIBU, unsigned int uiModule):
CSCInteractDoc(pInstDIBU), 
m_pInstDIBU(pInstDIBU),
m_uiModule(uiModule)
{
  //m_pInstDIBU->SetStateTHMB(false);//temporary: only for test
	SetDiagDocPtrs_NULL();
};

CSCBPMLogicEventConfigDoc::~CSCBPMLogicEventConfigDoc(void)
{
	for(int i = 0; i < DIBU_FUNCS_NUM; i++)
		if(m_pDiagDoc[i]) m_pDiagDoc[i]->setTableDoc(NULL);
}

//////////////////////////////////////////////////////////////////////

void
CSCBPMLogicEventConfigDoc::SetDiagDocPtrs_NULL()
{
	for(int i = 0; i < DIBU_FUNCS_NUM; i++)
		m_pDiagDoc[i] = NULL;
}

void
CSCBPMLogicEventConfigDoc::Init()
{
  
  m_pGrid = (CSCBPMLogicEventConfigGrid*)(((CSCBPMLogicEventConfigView*)GetFirstView())->GetGrid());  
  m_pTable = (CSCBPMLogicEventConfigGridTable* )(m_pGrid->GetTable());


  bool bTHMB = m_pInstDIBU->GetStateTHMB();
  m_iDibuEventsNum = DIBU_EVENTS_NUM + (bTHMB ? 0:-1);

	ForceDataFromHW();
}

void
CSCBPMLogicEventConfigDoc::HwToTable()
{ 
  GetMainFrame()->EnableDebug(false);

  unsigned int uiValue;
   for (unsigned int iFunc = 0; iFunc < DIBU_FUNCS_NUM; iFunc++) 
     for (unsigned int iEvent = 0; iEvent < m_iDibuEventsNum; iEvent++) {
	   m_pInstDIBU->GetLogicEventData(m_uiModule, uiValue, iFunc, iEvent);
       m_pTable->SetValueAsLong(iFunc, iEvent, uiValue);
   }
   GetMainFrame()->EnableDebug(true);

   for(int i = 0; i < DIBU_FUNCS_NUM; i++)
		if(m_pDiagDoc[i] && m_bHwToDiag) m_pDiagDoc[i]->ForceDataFromHW();

   m_pGrid->ForceRefresh();
}

void
CSCBPMLogicEventConfigDoc::TableToHw()
{
  GetMainFrame()->EnableDebug(false);

  unsigned int uiValue;
   for (unsigned int iFunc = 0; iFunc < DIBU_FUNCS_NUM; iFunc++) 
     for (unsigned int iEvent = 0; iEvent < m_iDibuEventsNum; iEvent++) {
      uiValue = m_pTable->GetValueAsLong(iFunc, iEvent);
	  m_pInstDIBU->SetLogicEventData(m_uiModule, uiValue, iFunc, iEvent);
    }    
  GetMainFrame()->EnableDebug(true);
}

void
CSCBPMLogicEventConfigDoc::setValue(unsigned int iFunc, unsigned int iEvent, unsigned int uiValue)
{
  m_pInstDIBU->SetLogicEventData(m_uiModule, uiValue, iFunc, iEvent);
    
  m_pGrid->SetCellTextColour(iFunc, iEvent, m_clrData[DATA_CHANGED][0] );
  m_pGrid->SetCellBackgroundColour(iFunc, iEvent, m_clrData[DATA_CHANGED][1]);  
  
  if(m_pDiagDoc[iFunc])
	  m_pDiagDoc[iFunc]->SetSwitchesState(iEvent, uiValue);
}

void
CSCBPMLogicEventConfigDoc::SetGridCellValue(unsigned int iFunc, unsigned int iSrc, unsigned int uiValue)
{
  m_pGrid->GetTable()->SetValueAsLong(iFunc, iSrc, uiValue);
  m_pGrid->SetCellTextColour(iFunc, iSrc, m_clrData[DATA_CHANGED][0] );
  m_pGrid->SetCellBackgroundColour(iFunc, iSrc, m_clrData[DATA_CHANGED][1]);        
    
  m_pGrid->ForceRefresh();
}


void 
CSCBPMLogicEventConfigDoc::ForceDataFromHW()
{
	m_bHwToDiag = false;
	HwToTable();
	m_bHwToDiag = true;
}
