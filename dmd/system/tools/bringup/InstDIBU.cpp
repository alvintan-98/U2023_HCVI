// InstDIBU.cpp: implementation of the CSCInstDIBU class.
//
//////////////////////////////////////////////////////////////////////

#include "InstDIBU.h"

#ifdef DEVICE_DRIVER
#include "UtilImpl.h"
#include <string>
#endif //DEVICE_DRIVER

using namespace LTXC;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

#define IC_REFCLK_CSR 0x1c0070

IMPLEMENT_DYNAMIC_CLASS(CSCInstDIBU, CSCInstrument)

int CSCInstDIBU::m_iInstDibus = 0;

CSCInstDIBU::CSCInstDIBU()
{
    m_bStarBP = true;
    m_bTHMB = true;
    m_bDualBucket = false;
    m_iThmbEvents = eNumberOfThmbEvents;
	m_iCurrTarg = 0;
}

CSCInstDIBU::CSCInstDIBU(unsigned int uiBoardIndex, int iSlot):
#ifdef EMULATOR
CSCInstrument(uiBoardIndex, iSlot)
#else
CSCInstrument(uiBoardIndex)
#endif
{
	++m_iInstDibus;
	
#ifdef EMULATOR
	memset(m_uiLogicEventData,0x0, sizeof(m_uiLogicEventData));
	memset(m_TargInstEvents,0x0, sizeof(m_TargInstEvents));
#endif//EMULATOR
	
	m_bStarBP = true;
	m_bTHMB = true;
	m_bDualBucket = false;
	m_iThmbEvents = eNumberOfThmbEvents;
	m_iCurrTarg = 0;
}

#if defined(DEVICE_DRIVER)

CSCInstDIBU::CSCInstDIBU(unsigned int uiBoaedIndex,
						 const CSCTHConfigMap::SlotConfigMap & slotConfigMap):
CSCInstrument(uiBoaedIndex, slotConfigMap)
{
	++m_iInstDibus;
	m_pBpmSetGet  = new  CSC::Diag::Dibu::CSCBpmDiagSetGet(getSlot());
    m_bStarBP = m_pBpmSetGet->isBackPlaneStarBackPlane();
    m_bTHMB = m_bStarBP ? m_pBpmSetGet->isThmbPresent() : false; 

#if 0
    m_bDualBucket = m_bTHMB ? (m_pBpmSetGet->isDualBucketSystem()) : false;
#else
    // if isDualBucketSystem() is not defiend in CSCBpmDiagSetGet.
    m_bDualBucket =false;
#endif


    m_iThmbEvents = m_bTHMB ? (m_bDualBucket  ? 4 : eNumberOfThmbEvents) : 0;

	m_iCurrTarg = 0;

#if defined(DEVICE_DRIVER)//AA.
	for(int i = 0; i<4; ++i) {
		m_pDibuCardImp[i] = NULL;
	}
#endif
}
#endif //DEVICE_DRIVER

CSCInstDIBU::~CSCInstDIBU()
{
	--m_iInstDibus;

#if defined(DEVICE_DRIVER)
	for(int i = 0; i<4; ++i) {
		if(m_pDibuCardImp[i] != NULL) {
			delete m_pDibuCardImp[i];
		}
	}
#endif //DEVICE_DRIVER
}

#if defined(DEVICE_DRIVER)
CSC::Services::Dibu::DIBUCardImp*
CSCInstDIBU::getDibuCardImp (int iModule)//AA.
{
	if( NULL != m_pDibuCardImp[iModule]) {
		return m_pDibuCardImp[iModule];
	}

	LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
	int DibuSlot(translator.physicalCageSlot2systemSlot(iModule, 9));

	CSC::Services::Dibu::DIBUCardImp* diubCardImp = 0;

	CSCTHConfigMap  *config = CSCTHConfigMap::getInstance();
	try {
		const CSCTHConfigMap::SlotConfigMap& entry(config->getConfigMapBySlot(DibuSlot));
		if ( csc::keInstrumentType_DIBU == entry.get_m_instrumentType() ) {
                        Core::InstrumentInfo const * instInfo(entry.get_m_instInfoPtr ( ));
			if ( instInfo ) 
				diubCardImp = new CSC::Services::Dibu::DIBUCardImp(instInfo, DibuSlot, "");
		}
	} catch ( ... ) {
	}

	m_pDibuCardImp[iModule] = diubCardImp;

	return diubCardImp;
}
#endif

void 
CSCInstDIBU::SetLogicEventData(unsigned int uiModule, unsigned int uiValue,  int iLogicFunc, int iInpEvent)
{
#if defined(EMULATOR)
	m_uiLogicEventData[uiModule][iLogicFunc][iInpEvent] = uiValue;
#else
    if ( (iLogicFunc & 1) != 0 ) {
        m_pBpmSetGet->setAlogicalEnventsAndSources ( uiModule, iLogicFunc >> 1, iInpEvent, uiValue );
    } else {
        m_pBpmSetGet->setAlogicalEnventsOrSources ( uiModule, iLogicFunc >> 1, iInpEvent, uiValue );
    }
#endif
}

void 
CSCInstDIBU::GetLogicEventData(unsigned int uiModule, unsigned int& uiValue,  int iLogicFunc, int iInpEvent)
{
#if defined(EMULATOR)
	uiValue = m_uiLogicEventData[uiModule][iLogicFunc][iInpEvent];
#else
    if ( (iLogicFunc & 1) != 0 ) {
        m_pBpmSetGet->getAlogicalEnventsAndSources ( uiModule, iLogicFunc >> 1, iInpEvent, uiValue );
    } else {
        m_pBpmSetGet->getAlogicalEnventsOrSources ( uiModule, iLogicFunc >> 1, iInpEvent, uiValue );
    }
#endif
}

unsigned int
CSCInstDIBU::SetLogicEventBit(unsigned int uiModule, bool bValue,  int iLogicFunc, int iSlot, int iEvent)
{
    unsigned int uiValue;

    GetLogicEventData(uiModule, uiValue, iLogicFunc, iSlot);
	uiValue = (uiValue & (~(1 << iEvent))) | (bValue ? (1 << iEvent) :  0);
    SetLogicEventData(uiModule, uiValue,  iLogicFunc, iSlot);
	return uiValue;
}

void CSCInstDIBU::setOneEventsRouting( unsigned int           targetEvent,
                                       unsigned int           sourceInst,
                                       unsigned int           sourceEvent )
{
#if defined(EMULATOR)

	m_TargInstEvents[m_uiCurrModule][m_iCurrTarg][targetEvent].srcInst = sourceInst;
    m_TargInstEvents[m_uiCurrModule][m_iCurrTarg][targetEvent].srcEvnt = sourceEvent;

#else//EMULATOR

    m_pBpmSetGet->setOneEventsRouting(m_uiCurrModule, m_iCurrTarg, targetEvent, sourceInst, sourceEvent);

#endif//EMULATOR
}

void CSCInstDIBU::getOneEventsRouting(unsigned int           targetEvent,
                                      unsigned int&          sourceInst,
                                      unsigned int&          sourceEvent )
{
#if defined(EMULATOR)

    sourceInst = m_TargInstEvents[m_uiCurrModule][m_iCurrTarg][targetEvent].srcInst;
    sourceEvent= m_TargInstEvents[m_uiCurrModule][m_iCurrTarg][targetEvent].srcEvnt;

#else//EMULATOR

    m_pBpmSetGet->getOneEventsRouting(m_uiCurrModule, m_iCurrTarg, targetEvent, sourceInst, sourceEvent);

#endif//EMULATOR    
}

void CSCInstDIBU::getModules ( std::vector<unsigned int>& modules )
{
#if defined(EMULATOR)
	for(unsigned int i = 0; i < BPM_TARGET_MODULES; i++)
		modules.push_back(i);
#else
	modules.clear(); 
	if (CSCTHConfigMap::getInstance()->get_m_configMapSize() > 0)
		modules.push_back(0);
#endif//EMULATOR
}

void CSCInstDIBU::setOneEventsDelay( unsigned int uiEvent, unsigned int uiDelayCount )
{
#if defined(EMULATOR)
	m_TargInstEvents[m_uiCurrModule][m_iCurrTarg][uiEvent].DelayCount = uiDelayCount;
#else
	m_pBpmSetGet->setOneEventsDelay( m_uiCurrModule, m_iCurrTarg, uiEvent, uiDelayCount );
#endif//EMULATOR
}

void CSCInstDIBU::getOneEventsDelay( unsigned int uiEvent, unsigned int& uiDelayCount )
{
#if defined(EMULATOR)
	uiDelayCount = m_TargInstEvents[m_uiCurrModule][m_iCurrTarg][uiEvent].DelayCount;
#else
	m_pBpmSetGet->getOneEventsDelay( m_uiCurrModule, m_iCurrTarg, uiEvent, uiDelayCount );
#endif//EMULATOR
}

void CSCInstDIBU::setSyncModeOfAnEventGoingToAnInstruemnt( unsigned int uiEvent, bool  bSynch )
{
#if defined(EMULATOR)
	m_TargInstEvents[m_uiCurrModule][m_iCurrTarg][uiEvent].Synch = bSynch;
#else
	m_pBpmSetGet->setSyncModeOfAnEventGoingToAnInstruemnt( m_uiCurrModule, m_iCurrTarg, uiEvent, bSynch );
#endif//EMULATOR
}

void CSCInstDIBU::getSyncModeOfAnEventGoingToAnInstruemnt( unsigned int uiEvent, bool& bSynch )
{
#if defined(EMULATOR)
	bSynch = m_TargInstEvents[m_uiCurrModule][m_iCurrTarg][uiEvent].Synch;
#else
	m_pBpmSetGet->getSyncModeOfAnEventGoingToAnInstruemnt( m_uiCurrModule, m_iCurrTarg, uiEvent, bSynch );
#endif//EMULATOR
}

bool
CSCInstDIBU::get10MHzClkPwEnState()
{
	unsigned int uiData = 0;
   unsigned int uiPrev;
	ReadL(IC_REFCLK_CSR, uiData, uiPrev);

	return !!(uiData & 0x8);
}

void 
CSCInstDIBU::set10MHzClkPwEnState(bool bState)
{
	unsigned int uiWrData = (bState ? 0x18 : 0x10);
	WriteL(IC_REFCLK_CSR, uiWrData);

#ifdef DEVICE_DRIVER
	CSCUtilImpl::DMD_wait(1.0e-6);
#endif //DEVICE_DRIVER
}

bool
CSCInstDIBU::get400MHzClkPwEnState()
{
	unsigned int uiData = 0;
   unsigned int uiPrev;
	ReadL(IC_REFCLK_CSR, uiData, uiPrev);

	return !!(uiData & 0x1);
}

void
CSCInstDIBU::set400MHzClkPwEnState(bool bState)
{
	unsigned int uiWrData = (bState ? 0x3 : 0x2);
	WriteL(IC_REFCLK_CSR, uiWrData);

#ifdef DEVICE_DRIVER
	CSCUtilImpl::DMD_wait(1.0e-6);
#endif //DEVICE_DRIVER
}

//===============================================================================
//              CSCInstOdd 
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCInstOdd, CSCInstrument)

int CSCInstOdd::m_iInstOdds = 0;

CSCInstOdd::CSCInstOdd()
{
}

CSCInstOdd::CSCInstOdd(unsigned int uiBoardIndex, int iSlot):
#ifdef EMULATOR
CSCInstrument(uiBoardIndex, iSlot)
#else
CSCInstrument(uiBoardIndex)
#endif
{
	++m_iInstOdds;
}

#if defined(DEVICE_DRIVER)

CSCInstOdd::CSCInstOdd( const CSCTHConfigMap::SlotConfigMap & slotConfigMap, 
						unsigned int unit):
CSCInstrument(~0U, slotConfigMap),
m_unit(unit)
{
	++m_iInstOdds;
}
#endif //DEVICE_DRIVER

CSCInstOdd::~CSCInstOdd()
{
	--m_iInstOdds;
}
