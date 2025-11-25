// VIS16MeasDoc.cpp: implementation of the CSCVIS16MeasDoc class.
//
//////////////////////////////////////////////////////////////////////

#include "VIS16MeasView.h"
#include "InstVIS16.h"
#include "BringupFrame.h"

//#include "BringupApp.h"
//#include "UramBraView.h"
//using namespace std;

IMPLEMENT_DYNAMIC_CLASS(CSCVIS16MeasDoc, CSCInteractDoc)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
CSCVIS16MeasDoc::CSCVIS16MeasDoc(CSCInstVIS16 *pInstVIS16, int iPin):
	m_pInstVIS16(pInstVIS16),
	m_iPin(iPin)
{
	m_pVisChnl = new CSCVisChnl(m_pInstVIS16, iPin);
};   

CSCVIS16MeasDoc::~CSCVIS16MeasDoc()
{
  	delete m_pVisChnl;
}


bool
CSCVIS16MeasDoc::CompareParams(CSCInstVIS16 *pInstVIS16, int iPin)
{
    return  m_pInstVIS16 == pInstVIS16 && m_iPin == iPin;
}


void 
CSCVIS16MeasDoc::DataFromHw()
{
	double dValue;
    GetMainFrame()->EnableDebug(false);
	
    CSCVIS16MeasView *pView = (CSCVIS16MeasView *) GetFirstView();
	
	pView->m_pCmbMeasMode->SetSelection(m_pVisChnl->getMeasMode());
	pView->m_pCmbDiffVMRange->SetSelection(m_pVisChnl->getDiffVMRange());
	pView->m_pCmbMeasFilter->SetSelection(m_pVisChnl->getMeasFilter());
	
	unsigned int uiValue = m_pVisChnl->getMultiple();
	pView->m_pSpnMultiple->SetValue(uiValue);
	pView->m_pSpnMultiple->SetEnteredValue(uiValue);
	
	uiValue = m_pVisChnl->getPeriods();
	pView->m_pSpnPeriods->SetValue(uiValue);
	pView->m_pSpnPeriods->SetEnteredValue(uiValue);
	
	dValue = m_pVisChnl->getDelay();
	wxString strValue = CSCBuCommon::DoubleToStr(dValue,6,true) + "S";
	pView->m_pTxtMeasDelay->SetValue(strValue);
	pView->m_pTxtMeasDelay->SetEnteredValue(strValue);
	
	dValue = m_pVisChnl->getSampleFrequency();
	strValue = CSCBuCommon::DoubleToStr(dValue,6,true) + "Hz";
	pView->m_pTxtSampleFreq->SetValue(strValue);
	pView->m_pTxtSampleFreq->SetEnteredValue(strValue);
	
    GetMainFrame()->EnableDebug(true);
}

void 
CSCVIS16MeasDoc::DataToHw()
{
	double dTime;
	double dFreq;
	double dUnit;

    CSCVIS16MeasView *pView = (CSCVIS16MeasView *) GetFirstView();

    GetMainFrame()->EnableDebug(false);

	m_pVisChnl->setMeasMode((CSCVisChnl::EMeasMode)pView->m_pCmbMeasMode->GetSelection());
	m_pVisChnl->setDiffVMRange((CSCVisChnl::EDiffVRange)pView->m_pCmbDiffVMRange->GetSelection());
	m_pVisChnl->setMeasFilter((CSCVisChnl::EMeasFilter)pView->m_pCmbMeasFilter->GetSelection());
	m_pVisChnl->setPeriods(pView->m_pSpnPeriods->GetValue());
	m_pVisChnl->setMultiple(pView->m_pSpnMultiple->GetValue());

	pView->StrToTime(pView->m_pTxtMeasDelay->GetValue().c_str(), dTime, dUnit);
	m_pVisChnl->setDelay(dTime * dUnit);

	pView->StrToFrequency(pView->m_pTxtSampleFreq->GetValue().c_str(), dFreq, dUnit);
	m_pVisChnl->setSampleFrequency(dFreq * dUnit);
	
    GetMainFrame()->EnableDebug(true);
}
