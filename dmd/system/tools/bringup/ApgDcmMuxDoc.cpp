// ApgDcmMuxDoc.cpp: implementation of the CSCApgDcmMuxDoc class.
//
//////////////////////////////////////////////////////////////////////

#include "Grid.h"
#include <list>
#include "wx/defs.h"

using namespace std;
using namespace ngrid;

#include "ApgDcmMuxDoc.h"
#include "BringupApp.h"
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"
#include "ApgDcmMux.h"

#define BIT4 0x10
#define BIT5 0x20
#define SCRAM_DATA_SRC_MASK 0x1F



IMPLEMENT_DYNAMIC_CLASS(CSCApgDcmMuxDoc, CSCInteractDoc)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
CSCApgDcmMuxDoc::CSCApgDcmMuxDoc(CSCInstDpin96 * pInstDpin96):
CSCInteractDoc(pInstDpin96)
{
	m_iPG_ECR_ADD_MX = RegInd::sm_PG_ECR_ADD_MX;
	m_iIC_DCM_TRANSFER_CSR0 = RegInd::sm_IC_DCM_TRANSFER_CSR0;
	m_iIC_DCM_SCRAM_PSB_ENABLE = RegInd::sm_IC_DCM_SCRAM_PSB_ENABLE;
	m_iIC_DCM_SCRAM_PSB_ENABLE2 = RegInd::sm_IC_DCM_SCRAM_PSB_ENABLE2;
	m_iIC_DCM_SCRAM_REMAP_VALUE = RegInd::sm_IC_DCM_SCRAM_REMAP_VALUE;
	m_iIC_DCM_SCRAM_REMAP_VALUE2 = RegInd::sm_IC_DCM_SCRAM_REMAP_VALUE2;
	m_iIC_DCM_SCRAM_CSR1 = RegInd::sm_IC_DCM_SCRAM_CSR1;
}

CSCApgDcmMuxDoc::~CSCApgDcmMuxDoc()
{
	delete m_pCounterGroupToDcm0;
	delete m_pCounterGroupToDcm1;
	delete m_pDataToDatabus;
	delete m_pContextToDatabus;
}


void
CSCApgDcmMuxDoc::Init()
{
    CSCBringupFrame *pFrame = wxGetApp().GetFrame();
    CSCApgDcmMuxView *pView = (CSCApgDcmMuxView *) GetFirstView();
	m_iIcSectInd = DocInstDpin96()->FindSectInd("IC0");

	m_pCounterGroupToDcm0 = new CSCCounterGroupToDcm(DocInstDpin96(), m_iPG_ECR_ADD_MX, 
										 DocInstDpin96()->FindSectInd("OMNI0"));

	m_pCounterGroupToDcm1 = new CSCCounterGroupToDcm(DocInstDpin96(), m_iPG_ECR_ADD_MX, 
										 DocInstDpin96()->FindSectInd("OMNI1"));

	m_pDataToDatabus = new CSCDcmMux(DocInstDpin96(), 
									 m_iIC_DCM_SCRAM_PSB_ENABLE, 
									 m_iIC_DCM_SCRAM_REMAP_VALUE); 

	m_pContextToDatabus = new CSCDcmMux(DocInstDpin96(), 
										m_iIC_DCM_SCRAM_PSB_ENABLE2, 
										m_iIC_DCM_SCRAM_REMAP_VALUE2); 



    pFrame->EnableDebug(false);
    m_pCounterGroupToDcm0->InitMemGrid(pView->getGrdPgEcrAddMx0());
    m_pCounterGroupToDcm1->InitMemGrid(pView->getGrdPgEcrAddMx1());

	pView->setchbBypassScramble0(getBypassScramble0());
	pView->setchbBypassScramble1(getBypassScramble1());
	pView->setScramDataSrc(getScramDataSrc());

    m_pDataToDatabus->InitMemGrid(pView->getGrdDataToDatabus());
    m_pContextToDatabus->InitMemGrid(pView->getGrdContextToDatabus());

    pFrame->EnableDebug(true);

	pView->getGrdDataToDatabus()->Enable(!getBypassScramble0());
	pView->getGrdContextToDatabus()->Enable(!getBypassScramble1());

	pView->getGrdPgEcrAddMx0()->ForceRefresh();
    pView->getGrdPgEcrAddMx1()->ForceRefresh();
	pView->getGrdDataToDatabus()->ForceRefresh();
    pView->getGrdContextToDatabus()->ForceRefresh();
}
void
CSCApgDcmMuxDoc::HwToTable()
{
	CSCApgDcmMuxView *pView = (CSCApgDcmMuxView *) GetFirstView();

	pView->setchbBypassScramble0(getBypassScramble0());
	pView->setchbBypassScramble1(getBypassScramble1());
	pView->setScramDataSrc(getScramDataSrc());


    m_pCounterGroupToDcm0->HwToTable();
    m_pCounterGroupToDcm1->HwToTable();
    m_pDataToDatabus->HwToTable();
    m_pContextToDatabus->HwToTable();

	pView->getGrdDataToDatabus()->Enable(!getBypassScramble0());
	pView->getGrdContextToDatabus()->Enable(!getBypassScramble1());

    pView->getGrdPgEcrAddMx0()->ForceRefresh();
    pView->getGrdPgEcrAddMx1()->ForceRefresh();
    pView->getGrdDataToDatabus()->ForceRefresh();
    pView->getGrdContextToDatabus()->ForceRefresh();
}

void
CSCApgDcmMuxDoc::TableToHw()
{
	CSCApgDcmMuxView *pView = (CSCApgDcmMuxView *) GetFirstView();

	setBypassScramble0(pView->getchbBypassScramble0());
	setBypassScramble1(pView->getchbBypassScramble1());
	setScramDataSrc(pView->getScramDataSrc());

    m_pCounterGroupToDcm0->TableToHw();
    m_pCounterGroupToDcm1->TableToHw();
    m_pDataToDatabus->TableToHw();
    m_pContextToDatabus->TableToHw();
}


void CSCApgDcmMuxDoc::setBypassScramble0( bool bData)
{
	unsigned int uiWrData=0;

	DocInstDpin96()->BrdRead(uiWrData, m_iIcSectInd, m_iIC_DCM_TRANSFER_CSR0,0);

	uiWrData &= ~BIT4;

	if( bData ) 
		uiWrData |= BIT4;

	DocInstDpin96()->BrdWrite(uiWrData, m_iIcSectInd, m_iIC_DCM_TRANSFER_CSR0);
}

bool CSCApgDcmMuxDoc::getBypassScramble0()
{
	unsigned int uiRdData=0;

	DocInstDpin96()->BrdRead(uiRdData, m_iIcSectInd, m_iIC_DCM_TRANSFER_CSR0,0);

	return uiRdData & BIT4;
}

void CSCApgDcmMuxDoc::setBypassScramble1( bool bData)
{
	unsigned int uiWrData=0;

	DocInstDpin96()->BrdRead(uiWrData, m_iIcSectInd, m_iIC_DCM_TRANSFER_CSR0,0);

	uiWrData &= ~BIT5;

	if( bData ) 
		uiWrData |= BIT5;

	DocInstDpin96()->BrdWrite(uiWrData, m_iIcSectInd, m_iIC_DCM_TRANSFER_CSR0);
}

bool CSCApgDcmMuxDoc::getBypassScramble1()
{
	unsigned int uiRdData=0;

	DocInstDpin96()->BrdRead(uiRdData, m_iIcSectInd, m_iIC_DCM_TRANSFER_CSR0,0);

	return uiRdData & BIT5;
}

void CSCApgDcmMuxDoc::setScramDataSrc( unsigned int uiSrc)
{
	unsigned int uiWrData=0;

	DocInstDpin96()->BrdRead(uiWrData, m_iIcSectInd, m_iIC_DCM_SCRAM_CSR1,0);
	if(uiSrc==SCRAM_DATA_MC0 || uiSrc==SCRAM_DATA_MC1)
	{
		uiWrData &= ~SCRAM_DATA_SRC_MASK;
	
		uiWrData |= uiSrc;
		DocInstDpin96()->BrdWrite(uiWrData, m_iIcSectInd, m_iIC_DCM_SCRAM_CSR1);
	}
}

unsigned int CSCApgDcmMuxDoc::getScramDataSrc()
{
	unsigned int uiRdData=0;

	DocInstDpin96()->BrdRead(uiRdData, m_iIcSectInd, m_iIC_DCM_SCRAM_CSR1,0);

	return uiRdData & SCRAM_DATA_SRC_MASK;
}


