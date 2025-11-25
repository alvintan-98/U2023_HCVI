//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: DPIN96Type.cpp $
//
//-------------------------------------------------------------------
//                              
// Copyright (C) 2003-2004 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	
// Author: Karen Shi
//
// Description: This is the DPIN96 Digital Test Card Interface class. 
// Middleware and diag component will call this class to access DPIN96
// hardware. 
//             
//
// 05/08/03 KS: Created.
// 01/18/04 GLS: Added format and timing methods
// 02/19/04 KS: Added DC/PinPMU/ADC functions.
// 03/24/04 RT: Added DPIN96 fail read back fucNtions
// 04/25/06 EN: Added Warning message if user is being used uncalibrated VRange
// 07/06/10 Frank Duy Nguyen: Added DPIN96 resistive load support for UnisonOnDiamon project
// 02/02/13 Asawaya: Added support for Slot to slot Calibration.

#include <bitset>
#include <numeric>
#include "testerbus/eventbus/EventFolder.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "DPIN96Type.h"
#include "CSCRM_ResMap.h"
#include "CSCDPIN96DRAMField.h"
#include "CSCWaveSchemeException.h"
#include "CSCHostInfo.h"
#include <math.h>
#include "UtilImpl.h"
#include "DPIN96FixtureCalLoader.h"

#include "DPIN96TempSensors.h"


//#define DMD_DCM_TIMER_MEASUREMENT
#ifdef DMD_DCM_TIMER_MEASUREMENT
#include "timer.h"
#endif

//#define TEST_BENCHMARK_EN

#ifdef TEST_BENCHMARK_EN
#include "CSCTracer.h"
#endif

#include <iostream>
#include <vector>
#include <stack>

using namespace std;
using namespace csc;
using namespace CSC::DMD;
using namespace LTXC;


namespace CSCDPIN96TypeUtil
{
    bool getIRangeFromRlv(const double rlv, double &irange)
    {
        bool ret = true;
        irange = 0.0;
        if (rlv <=          (81.25 + std::numeric_limits<double>::epsilon()))  irange = DPIN96_IRANGE_32MA;
        else if (rlv <=    (175.0 +  std::numeric_limits<double>::epsilon()))  irange = DPIN96_IRANGE_8MA;
        else if (rlv <=    (550.0 +  std::numeric_limits<double>::epsilon()))  irange = DPIN96_IRANGE_2MA;
        else if (rlv <=   (2000.0 +  std::numeric_limits<double>::epsilon()))  irange = DPIN96_IRANGE_512UA;
        else if (rlv <=   (7860.0 +  std::numeric_limits<double>::epsilon()))  irange = DPIN96_IRANGE_128UA;
        else if (rlv <=  (31300.0 +  std::numeric_limits<double>::epsilon()))  irange = DPIN96_IRANGE_32UA;
        else if (rlv <= (125050.0 +  std::numeric_limits<double>::epsilon()))  irange = DPIN96_IRANGE_8UA;
        else if (rlv <= (500050.0 +  std::numeric_limits<double>::epsilon()))  irange = DPIN96_IRANGE_2UA;
        else                       ret = false;
        return ret;
    }
}


CSCDPIN96Type::DPIN96ConcurrentCache::DPIN96ConcurrentCache()
{
    m_dADCDelay = 0.0;
    m_startAddr = 0;
    //Initilize the default History Ram setup
    m_stopCounter=63;
    m_storageMode=CAPTURE_TAGGED_AND_FAILS;
    m_chanNumConnectToADC = 0;
    m_brdIndexOnADCTest = 0;
    m_isConnectedToADC = false;
}

CSCDPIN96Type::DPIN96ConcurrentCache::~DPIN96ConcurrentCache()
{
    m_vecJTCNum.clear();
    m_vecJTCAddr.clear();
    m_connectToAdcMap.clear();
}


CSCDPIN96Type::DPIN96ConcurrentCache * CSCDPIN96Type::perSectionCache( void )
{
    int sectionNum = getActiveSection();
    sectionNum -= CSC::Services::CCTEST_SECTION_NONE;
    if ( sectionNum >= m_perSectionCache.size() ) {
      m_perSectionCache.resize( sectionNum + 1);
    }
    CSCDPIN96Type::DPIN96ConcurrentCache *return_cache_ptr = m_perSectionCache[ sectionNum ];
    if (return_cache_ptr == NULL) {
        return_cache_ptr = new CSCDPIN96Type::DPIN96ConcurrentCache;
        m_perSectionCache[ sectionNum ] = return_cache_ptr;
    }
    
    return return_cache_ptr;
}

bool CSCDPIN96Type::getBrdIndexFromQualifiedSites(int & brdIndex)
{
    brdIndex = -1;

    // get the concurrent test cache for current section
    DPIN96ConcurrentCache * psc = perSectionCache();
    if(!psc->m_stackOfUsedCardIndexMapKey.empty()) {
	// get the current map key, it has the current (digiSetupId, vSegId, siteNum) in it
	VecUsedCardIndexMapKey topMapKey = psc->m_stackOfUsedCardIndexMapKey.top();
	VecUsedCardIndexMap::const_iterator mapEntryIter = m_VecUsedCardIndexMap.find(topMapKey);
	if((mapEntryIter != m_VecUsedCardIndexMap.end()) && (m_pVecUsedCardIndex == &(mapEntryIter->second))) {
	    // topMapKey is pointing to a list of board that is actually being used now. It's trust worthy.
	    VecUsedCardIndexMapKey newMapKey = topMapKey;
	    newMapKey.setSite(-1);
	    if(!(newMapKey != topMapKey)) { // the site number before was also (-1), all sites were used
		// find the first qualified site
		vector<csc::Site> *qualifiedSites;
		csc::Site siteNum = 0;
		qualifiedSites = m_pRsMap->getQualifiedSites(); 
		if (qualifiedSites->size() == 0) {
		    CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getBoardIndexFromQualifiedSites() - Can't get qualified sites.");
		    e.setFormattedMessage(e.getFormat());
		    THROW_FORMAT(e);
		} else {
		    siteNum = (*qualifiedSites)[0];
		}

		newMapKey.setSite(siteNum);
		mapEntryIter = m_VecUsedCardIndexMap.find(newMapKey);
		if ( mapEntryIter != m_VecUsedCardIndexMap.end()) {
		    const std::vector<int> *pVecUsedCardIndex = &(mapEntryIter->second);
		    for (vector<int>::const_iterator itr = pVecUsedCardIndex->begin(); itr != pVecUsedCardIndex->end(); ++itr) {
			if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
			    brdIndex = *itr;
			    return true;
			}
		    }
		}
	    }
	}
    }

    // couldn't narrow down to a board related to an active site. Use any board in current concurrent test section
    for (vector<int>::const_iterator itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
	if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
	    brdIndex = *itr;
	    return true;
	}
    }

    return false;
}

// Note: private function to prevent caller use it
// constructor
CSCDPIN96Type::CSCDPIN96Type()
{
    m_uiSigMapSectionDepth =  0;
    m_uiSiteMapSectionDepth = 0;
    //m_bPrime = true;
    m_bOnline = (CSCTesterMode::getInstance()->getTesterMode() == keOnline);
    m_bTriggerSetupPatch = true; //(getenv("DMD_TRIGGER_PG") != 0);
    m_bTriggerSetupOnly  = true; //if True, perform all D96 trigger setup without issuing master trigger
                                 //allowing other instruments type driver can setup trigger properly before PHX
                                 //global driver issuing the master trigger.
    //m_bPrimed = false;
    m_bGonogoTestSlow = (getenv("DMD_GONOGOTEST_SLOW") != 0);
    m_siteRegSet = 0;
    m_trigCapFolderName = "UTLDigitalDefault";
    m_useLegacyScanDspBits = true;

#ifdef TEST_BENCHMARK_EN
	CSCTRACER_SETCLKRATE_EXT;
#endif
}

// constructor
CSCDPIN96Type::CSCDPIN96Type(CSCRM_ResMapInterface* pRsMap)
{
    m_uiSigMapSectionDepth = 0;
    m_uiSiteMapSectionDepth = 0;
    unsigned int i=0;
    m_pRsMap = pRsMap;

    for( i=0; i <m_iMaxTotalSlot ; i++ ){    
        m_pDPIN96CardImpArrayPtr[i] = 0;            
    }
    m_pVecUsedCardIndex = &m_vecAllCardIndex;

    //m_bPrime = true;
    m_bOnline = (CSCTesterMode::getInstance()->getTesterMode() == keOnline);
    m_bTriggerSetupPatch = true; //(getenv("DMD_TRIGGER_PG") != 0);
    m_bTriggerSetupOnly  = true; //if True, perform all D96 trigger setup without issuing master trigger
                                 //allowing other instruments type driver can setup trigger properly before PHX
                                 //global driver issuing the master trigger.
    //m_bPrimed = false;
    m_bGonogoTestSlow = (getenv("DMD_GONOGOTEST_SLOW") != 0);
    m_siteRegSet = 0;
    //m_uiCurURAMRec = 0;
    m_trigCapFolderName = "UTLDigitalDefault";
    m_useLegacyScanDspBits = true;
}

// destructor
CSCDPIN96Type::~CSCDPIN96Type()
{  
    if (m_siteRegSet)
    {
        delete[] m_siteRegSet;
    }
    // pointer will be clean by m_pDPIN96CardImpArrayPtr
    m_arrDPIN96MasterCard.clear();

    unsigned int i=0;
    for( i=0; i < m_iMaxTotalSlot ; i++ ){
        if( m_pDPIN96CardImpArrayPtr[i] ) {
            delete m_pDPIN96CardImpArrayPtr[i];
            m_pDPIN96CardImpArrayPtr[i] = 0;
        }
    }

    for( std::vector<DPIN96ConcurrentCache *>::iterator itr = m_perSectionCache.begin();
	 itr != m_perSectionCache.end(); itr++) {
	if(*itr) {
	    delete (*itr);
	}
    }
    m_perSectionCache.clear();
}
	
// assigment operator overloading
CSCDPIN96Type& CSCDPIN96Type::operator=(CSCDPIN96Type& rhs)
{
	if(  this == &rhs ){
		return *this;	
	}
	return rhs;
}


void CSCDPIN96Type::initInstruments()
{
    vector<int>::const_iterator index;
    UINT32  brdOffset = 0;
    UINT32  slot      = 0;
    bool    matchFlag = false;

    CSCMessageDriverInterface *pMsgDrvIf = CSCMessageDriverInterface::getInstance();
    CSCTHConfigMap::SlotConfigTable slotConfigMaps;
    pMsgDrvIf->getTestHeadConfig(slotConfigMaps);
    for( index = m_pVecUsedCardIndex->begin(), brdOffset = 0;
         index !=m_pVecUsedCardIndex->end();
         ++index ){
			slot = *index;
			if ( m_pDPIN96CardImpArrayPtr[slot] ) {   
				//m_pDPIN96CardImpArrayPtr[slot]->initPGFlags(); //Eric - command out since reimplement CR 84542
				m_pDPIN96CardImpArrayPtr[slot]->setLastScanLoaded(-1);
	
				for (CSCTHConfigMap::SlotConfigTable::iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
						if (slot == itr->second.get_m_slot()) {
							brdOffset = itr->second.get_m_sequence();
							matchFlag = true;
						}	
				}
		
				if( matchFlag == false ) {	  
					char tempBuff[128];
					sprintf(tempBuff, "slot %d ", (int)slot);
					string errString = tempBuff;
					CSCWarningServicesBrdOffsetNoMatch e(errString);	  
					CSCOutputImpl *msg = CSCOutputImpl::getInstance();
					msg->output(csc::Warning_T, e.getMessage().c_str());	  
				}
	
	
				if( m_pDPIN96CardImpArrayPtr[slot]->init(brdOffset) == false ){
					CSCFatalServicesDPIN96BoardInitException e("DPIN96Type::initInstruments() ");
					e.setFormattedMessage( e.getFormat(), m_pDPIN96CardImpArrayPtr[slot]->getSlot() );
					THROW_FORMAT(e);
				}
				if (m_bOnline){
					m_pDPIN96CardImpArrayPtr[slot]->initTriggers();
				}
				
			}
    } // end of board init

#ifdef DEBUG_MODE
    validate_initInstruments();
#endif
}

void CSCDPIN96Type::validate_initInstruments()
{

  validate_PE_VenusVersion();

}

void CSCDPIN96Type::sot() 
{
    vector<int>::const_iterator index;

    for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end();
     ++index ){

        if( m_pDPIN96CardImpArrayPtr[*index] ) {
            if( m_pDPIN96CardImpArrayPtr[*index]->sot() == false ){
                // CSCErrorHardwareFailureException e("DPIN96Type::sot() - Error on writing to hardware.");
                // e.setFormattedMessage(e.getFormat(), " writing to the board.");
                // THROW_FORMAT(e); 
            }
        }
    }
    //Initialize for 
    for( std::vector<DPIN96ConcurrentCache *>::iterator itr = m_perSectionCache.begin();
	 itr != m_perSectionCache.end(); itr++) {
	DPIN96ConcurrentCache * psc = *itr;
	if(psc) {
	    psc->m_stopCounter=63;
	    psc->m_storageMode=CAPTURE_TAGGED_AND_FAILS;



	}
    }
    m_armControl.clear();
    m_trigControl.clear();
    m_armValue.clear();
    m_trigValue.clear();
}
void CSCDPIN96Type::eot() 
{
    vector<int>::const_iterator index;

     for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end();
      ++index ){

         if( m_pDPIN96CardImpArrayPtr[*index] ) {
             if( m_pDPIN96CardImpArrayPtr[*index]->eot() == false ){
                 // CSCErrorHardwareFailureException e("DPIN96Type::eot() - Error on writing to hardware.");
                 // e.setFormattedMessage(e.getFormat(), " writing to the board.");
                 // THROW_FORMAT(e); 
             }
         }
     }
     for( std::vector<DPIN96ConcurrentCache *>::iterator itr = m_perSectionCache.begin();
	  itr != m_perSectionCache.end(); itr++) {
	 DPIN96ConcurrentCache * psc = *itr;
	 if(psc) {
	     while(!psc->m_stackOfUsedCardIndexMapKey.empty()) {
		 psc->m_stackOfUsedCardIndexMapKey.pop();
	     }
	 }
     }
     m_activeSectionStack.clear();
}

void CSCDPIN96Type::eos()
{
  vector<int>::const_iterator index;

  for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end();
       ++index ){    
    if( m_pDPIN96CardImpArrayPtr[*index] ) {
      m_pDPIN96CardImpArrayPtr[*index]->eos();
    }
  }
}

int CSCDPIN96Type::getMaxScanChains()
{
  vector<int>::const_iterator index;
  int maxChain = 1024;
  int chain = 1024;
  for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end(); ++index ){    
    if( m_pDPIN96CardImpArrayPtr[*index] ) {
      chain = m_pDPIN96CardImpArrayPtr[*index]->getMaxScanChains();
      if ( chain   < maxChain)
           maxChain = chain;
    }
  }
  return maxChain;
}

int CSCDPIN96Type::getMaxScanBusCount()
{
  vector<int>::const_iterator index;
  int maxBus = 16;
  int bus =16;
  for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end();
       ++index ){    
    if( m_pDPIN96CardImpArrayPtr[*index] ) {
      bus = m_pDPIN96CardImpArrayPtr[*index]->getMaxScanBusCount();
      if ( bus   < maxBus)
           maxBus = bus;
    }
  }
  return maxBus;
}

csc::VecMemAddr CSCDPIN96Type::getVMemDepth(csc::UINT32 slot)
{
    csc::VecMemAddr size=0;
    vector<int>::const_iterator index;
     for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index)
     {
         if(*index==slot)
         {
    
            if (m_pDPIN96CardImpArrayPtr[slot]) {
                size=m_pDPIN96CardImpArrayPtr[slot]->getVMemDepth();
            }
            break;
        }
     }
    return size;
}
void CSCDPIN96Type::loadInit()
{
    vector<int>::const_iterator index;
    for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end();
          ++index ){
        if( m_pDPIN96CardImpArrayPtr[*index] ) {
              m_pDPIN96CardImpArrayPtr[*index]->loadInit();
        }
    }
}

void CSCDPIN96Type::loadFixtureCal ( PerInstrumentTypeFixtureCalMap& perInstrumentTypeFixtureCalMap, bool measTDR )
{
    PerInstrumentTypeFixtureCalMap::iterator itor = perInstrumentTypeFixtureCalMap.begin ( );
    for ( ; itor != perInstrumentTypeFixtureCalMap.end ( ); ++itor ) {
	unsigned int slot = itor->first;
	if (m_pDPIN96CardImpArrayPtr[slot]) {
           m_pDPIN96CardImpArrayPtr[slot]->loadFixtureCal(*(itor->second), measTDR);
	}
    }
}

void CSCDPIN96Type::measurePathLengths(PerInstrumentTypeFixtureCalMap &perInstrTypeCals, double vih, double vil)
{
  // inspired from CSCFixtureCal::measurePathLengths()

  for (PerInstrumentTypeFixtureCalMap::iterator tItr(perInstrTypeCals.begin()), tEnd(perInstrTypeCals.end()); tItr != tEnd; ++tItr) {
    unsigned int slot(tItr->first);
    CSCDPIN96CardImp *const dpin96Card(m_pDPIN96CardImpArrayPtr[slot]);
    if (dpin96Card) {
      PerInstrumentFixtureCalMap *pathLengths(tItr->second);
      dpin96Card->measurePathLengths(*pathLengths, vih, vil);
    }
  }
}

void CSCDPIN96Type::unload()
{
  vector<int>::const_iterator index;
  
  for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end();
       ++index ){
    if( m_pDPIN96CardImpArrayPtr[*index] ) {
      if( m_pDPIN96CardImpArrayPtr[*index]->unload() == false ){
	CSCErrorHardwareFailureException e("DPIN96Type::unload() - Error on writing to hardware.");
	e.setFormattedMessage(e.getFormat(), " writing to the board.");
	THROW_FORMAT(e); 
      }
      else {
         m_pDPIN96CardImpArrayPtr[*index]->setLastScanLoaded(-1);
      }
    }
  }
}


bool CSCDPIN96Type::enrollDriver(
    UINT32 slotNum,
    Core::InstrumentInfo const * instInfo)
{
    m_pDPIN96CardImpArrayPtr[slotNum] = new CSCDPIN96CardImp(instInfo, slotNum, "");
    m_vecAllCardIndex.push_back(slotNum);
    return true;
}

bool CSCDPIN96Type::checkFPGAVersionForExtendedDSP(UINT32 slotNum)
{
    return m_pDPIN96CardImpArrayPtr[slotNum]->checkFPGAVersionForExtendedDSP();
}

bool CSCDPIN96Type::isADCTestAvailable()
{
  //cout << "DPIN96 : isADCTestAvailable" <<endl;
    return true;
}

bool CSCDPIN96Type::isPinPMUTestAvailable()
{
  //cout << "DPIN96 : isPinPMUTestAvailable"<< endl;
    return true;
}

bool CSCDPIN96Type::isFuncTestAvailable()
{
    return true;
}


bool CSCDPIN96Type::isIddAvailable()
{
    return false;
}

bool CSCDPIN96Type::isCaptureMemoryAvailable()
{
    return true;
}

bool CSCDPIN96Type::isAPGAvailable()
{
  return true;
}
/*
bool CSCDPIN96Type::loadScanMode(UINT32 uiScanMode)
{
    for (UINT32 i = 0; i < m_iMaxTotalSlot; i++)
    {
        if (m_pDPIN96CardImpArrayPtr[i])
        {
            if (!m_pDPIN96CardImpArrayPtr[i]->loadScanMode(uiScanMode))
            {
                return false;
            }
        }
    }
    return true;
}
*/
bool CSCDPIN96Type::loadScanConfigMap(UINT32 slot, CSCRM_ScanChainMap *pScanChainMap, UINT32 uiScanMode, bool unload)
{
    if (m_pDPIN96CardImpArrayPtr[slot])
    {
    UINT32* scanBuf = pScanChainMap->getScanBuf();
    UINT32 maxScanBusCount = m_pDPIN96CardImpArrayPtr[slot]->getMaxScanBusCount();
    if (pScanChainMap->getScanBusCount(0) > maxScanBusCount && unload == false)
            return false;
    UINT32 scanBufSize = (48 + maxScanBusCount) * 2;  //  (VMC_SCAN_ID + VMC_SCAN_CFG_BUS) * # of VMCs
    if (scanBuf == 0)
    {
        scanBuf = pScanChainMap->createScanBuf(scanBufSize);
        memset(scanBuf, 0, scanBufSize * sizeof(UINT32));

        UINT32 uiScanId;;
        bool bScanIn, bScanOut;
        for (Channel channel = 0; channel < 96; ++channel)
        {
            if (pScanChainMap->getChannelScanId(channel, uiScanId))
            {
                if (m_useLegacyScanDspBits)
                    uiScanId &= 0x3ff;          // if legacy programming, discard new routing bits set by ScanChainMap
                else
                    uiScanId &= 0x3f027;        // else discard legacy routing bits
                scanBuf[channel] = uiScanId;
            }
        }
        UINT32 scanChain;
        UINT32* scanBufPtr = scanBuf + 96;
        for (UINT32 uiVMC = 0; uiVMC < 2; ++uiVMC)
        {

            for (UINT32 uiScanBus = 0; uiScanBus < pScanChainMap->getScanBusCount(uiVMC); ++uiScanBus)
            {
                scanChain = pScanChainMap->getScanChain(uiVMC, uiScanBus);
                //TB
                if (maxScanBusCount > 8)
                {
                    scanChain &= 0x3FF;
                }
                else
                {
                    scanChain &= 0xFF;      //  use only first byte
                }
                scanChain |= 0x8000;    //  mark scan bus as enabled
                scanBufPtr[uiScanBus] = scanChain;
            }
            scanBufPtr += maxScanBusCount;
        }
    }
    
    if (m_pDPIN96CardImpArrayPtr[slot]->loadScanChainMap(scanBuf, scanBufSize, unload) &&
            m_pDPIN96CardImpArrayPtr[slot]->loadScanMode(uiScanMode))
        {
            return true;
        }
    }
    return false;
}

bool CSCDPIN96Type::loadResource(csc::UINT32 slot, CSCRM_SigSiteMap* pSigSiteMap)
{
   
    char *pArrSigMap;
    char *pArrSiteMap;
    csc::UINT32 width= 0;
    csc::UINT32 depth= 0;

    // load Signal Map
    pSigSiteMap->getSignalMap(pArrSigMap,width, depth );
  
    if( m_pDPIN96CardImpArrayPtr[slot] == 0 ){
        return false;
    }
    // mask to active segment
    bool active = false;
    vector<int>::const_iterator indx
    ;
    for( indx = m_pVecUsedCardIndex->begin(); indx !=m_pVecUsedCardIndex->end(); ++indx ){
        if (*indx == slot) {
	    active = true;
	    break;
	}
    }
    if ( ! active ) {
        return false;;
    }
    if( m_pDPIN96CardImpArrayPtr[slot]->loadSignalMap( pArrSigMap, width, depth)== false ){
        return false;
    }

    // load Site Map
    // Note: width and depth need to update !!!
    width= 0;
    depth= 0;

    // load site map
    pSigSiteMap->getSiteMap(pArrSiteMap, width, depth );    
    
    
    if( m_pDPIN96CardImpArrayPtr[slot]->loadSiteMap( pArrSiteMap, width, depth)== false ){
      return false;
    }

    //  load Job Wide Signal Map
    width= 0;
    depth= 0;
    // load Job  Wide Signal Map
    pSigSiteMap->getJobWideSignalMap(pArrSigMap, width, depth);
    if (m_pDPIN96CardImpArrayPtr[slot]->loadJobWideSignalMap(pArrSigMap, width, depth) == false)
    {
        return false;
    }

    //  load Channel Map
    width= 0;
    depth= 0;
    // load Channel Map
    pSigSiteMap->getChannelMap(pArrSigMap, width, depth);
    if (m_pDPIN96CardImpArrayPtr[slot]->loadChannelMap(pArrSigMap, width, depth) == false)
    {
        return false;
    }

    return true;
}	

bool CSCDPIN96Type::updateHWPinGrp(csc::UINT32 slot, csc::UINT32 grpID, CSCRM_SigSiteMap *pSigSiteMap)
{
   
    char *pArrSigMap;
    char *pArrSiteMap;
    csc::UINT32 width= 0;
    csc::UINT32 depth= 0;

    // load Signal Map
    pSigSiteMap->getSignalMap(pArrSigMap,width, depth );
  
    if( m_pDPIN96CardImpArrayPtr[slot] == 0 ){
        return false;
    }


    if( m_pDPIN96CardImpArrayPtr[slot]->updateHWPinGrp(pArrSigMap,
                                                        width, 
                                                        depth, 
                                                        grpID )== false ){                       
        return false;
    }
    // load Site Map
    // Note: width and depth need to update !!!
    width= 0;
    depth= 0;

    // load site map
    pSigSiteMap->getSiteMap(pArrSiteMap, width, depth );    
    
    
    if( m_pDPIN96CardImpArrayPtr[slot]->loadSiteMap( pArrSiteMap,
                                                      width, 
                                                      depth)== false ){
      return false;
    }

    //  load Job Wide Signal Map
    width= 0;
    depth= 0;
    // load Job  Wide Signal Map
    pSigSiteMap->getJobWideSignalMap(pArrSigMap, width, depth);
    if (m_pDPIN96CardImpArrayPtr[slot]->loadJobWideSignalMap(pArrSigMap,
                                                              width, 
                                                              depth) == false)
    {
        return false;
    }

    //  load Channel Map
    width= 0;
    depth= 0;
    // load Channel Map
    pSigSiteMap->getChannelMap(pArrSigMap, width, depth);
    if (m_pDPIN96CardImpArrayPtr[slot]->loadChannelMap(pArrSigMap,
                                                        width, 
                                                        depth) == false)
    {
        return false;
    }

    return true;
}	

bool CSCDPIN96Type::getInstantiatedBrdList( vector<csc::UINT32> &brdLst )
{
    vector<int>::const_iterator index;

    for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end();
        index++ ){
        brdLst.push_back(*index);
    }

    return true;
}

bool CSCDPIN96Type::getQualifySite( int &siteCount, UINT32 *qualifiedSiteBits)
{
    vector<int>::const_iterator index;

    for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end();
         ++index ){
        if( m_pDPIN96CardImpArrayPtr[*index]->getQualifySite( siteCount, 
                                                   qualifiedSiteBits) == false ){
            return false;
        }
    }
    return true;
}

bool CSCDPIN96Type::setQualifySite(  int siteCount,  csc::UINT32 *qualifiedSiteBits)
{
    vector<int>::const_iterator index;

    for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end();
         ++index ){
        if(m_pDPIN96CardImpArrayPtr[*index]->setQualifySite( siteCount,
                                                 qualifiedSiteBits ) == false ){
            return false;
        }
    }
    return true;
}

bool CSCDPIN96Type::updateQualifySite(  int siteCount, int wordOffset, int wordCount,  csc::UINT32 *qualifiedSiteBits)
{
    vector<int>::const_iterator index;

    for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end();
         ++index ){
        if(m_pDPIN96CardImpArrayPtr[*index]->updateQualifySite( siteCount, wordOffset, wordCount,
                                                 qualifiedSiteBits ) == false ){
            return false;
        }
    }
    return true;
}

#define JOBWIDE_SIGMAP_DEPTH    6 /*  6 stripes for ALL, EVEN, ODD, ... */
#define JOBWIDE_SIG_EVEN        0 /*  Index of EVEN stripe */
#define JOBWIDE_SIG_ODD         1 /*  Index of ODD stripe */
#define JOBWIDE_SIG_ALL         2 /*  Index of ALL stripe */
#define JOBWIDE_SIG_UTIL        3 /*  Index of UTIL stripe */
#define JOBWIDE_SIG_ALLWUTIL    4 /*  Index of ALL WITH UTIL stripe */
#define JOBWIDE_SIG_ALLWOSHARED 5 /*  Index of ALL WITHOUT SHARED stripe */


bool CSCDPIN96Type::generateTables(csc::UINT32 sigGroupCount, csc::UINT32 siteCount, csc::UINT32 channelCount,
                   CSCRM_SigSiteMap* pSigSiteMap)
{
    if (pSigSiteMap)
    {
        m_uiSigMapSectionDepth = sigGroupCount;
//        m_uiSiteMapSectionDepth = 512; //siteCount;
        m_uiSiteMapSectionDepth = 96;   //  for each channel
        //pSigSiteMap->generateSigMap(sigGroupCount * 4, 32);
        pSigSiteMap->generateSigMap(sigGroupCount, 4 * 32);
        pSigSiteMap->generateSiteReg(m_uiSiteMapSectionDepth, 4);
        //pSigSiteMap->generateJobWideSigMap(JOBWIDE_SIGMAP_DEPTH * 4, 32);
        pSigSiteMap->generateJobWideSigMap(JOBWIDE_SIGMAP_DEPTH, 4 * 32);
        // set utility channels right now for each or 4 RAMs
        //  for RAM0
        //for (UINT32 ram = 0; ram < 2; ++ram)
        //{
        //    pSigSiteMap->setJobWideSigMapBit((ram * 2 * JOBWIDE_SIGMAP_DEPTH) + JOBWIDE_SIG_UTIL, 24);
        //    pSigSiteMap->setJobWideSigMapBit((ram * 2 * JOBWIDE_SIGMAP_DEPTH) + JOBWIDE_SIG_UTIL, 25);
        //    pSigSiteMap->setJobWideSigMapBit((ram * 2 * JOBWIDE_SIGMAP_DEPTH) + JOBWIDE_SIG_ALLWUTIL, 24);
        //    pSigSiteMap->setJobWideSigMapBit((ram * 2 * JOBWIDE_SIGMAP_DEPTH) + JOBWIDE_SIG_ALLWUTIL, 25);
        //}
        pSigSiteMap->setJobWideSigMapBit( JOBWIDE_SIG_UTIL, (32 *1 ) + 24);
        pSigSiteMap->setJobWideSigMapBit( JOBWIDE_SIG_UTIL, (32 *1 ) + 25);
        pSigSiteMap->setJobWideSigMapBit( JOBWIDE_SIG_UTIL, (32 *3 ) + 24);
        pSigSiteMap->setJobWideSigMapBit( JOBWIDE_SIG_UTIL, (32 *3 ) + 25);
        pSigSiteMap->setJobWideSigMapBit( JOBWIDE_SIG_ALLWUTIL, (32 * 1 ) + 24);
        pSigSiteMap->setJobWideSigMapBit( JOBWIDE_SIG_ALLWUTIL, (32 * 1 ) + 25);
        pSigSiteMap->setJobWideSigMapBit( JOBWIDE_SIG_ALLWUTIL, (32 * 3 ) + 24);
        pSigSiteMap->setJobWideSigMapBit( JOBWIDE_SIG_ALLWUTIL, (32 * 3 ) + 25);

        pSigSiteMap->generateChannelReg(96, 4); //  4 byte records for 96 channels
        if (m_siteRegSet)
        {
            delete[] m_siteRegSet;
        }
        m_siteRegSet = new char[m_uiSiteMapSectionDepth];
        memset(m_siteRegSet, 0, m_uiSiteMapSectionDepth);
        return true;
    }
    return false;

}


bool CSCDPIN96Type::setTableInfo( csc::SignalID sigGroupID, csc::Site site, csc::Channel channel,
    CSCRM_SigSiteMap* pSigSiteMap, bool bGroup, CSCSignalType sigType)
{
    if (pSigSiteMap)
    {
        UINT32 uiSection = (channel / 24);
        UINT32 uiOffs = (channel % 24);
        //pSigSiteMap->setSigMapBit((uiSection * m_uiSigMapSectionDepth) + sigGroupID, uiOffs);
	pSigSiteMap->setSigMapBit( sigGroupID,  (uiSection << 5 ) + uiOffs);
        if (!bGroup)
        {
            // setup Job Wide Signal Map
            if (channel % 2)
            {
                //pSigSiteMap->setJobWideSigMapBit((uiSection * JOBWIDE_SIGMAP_DEPTH) + JOBWIDE_SIG_ODD, uiOffs);
		pSigSiteMap->setJobWideSigMapBit( JOBWIDE_SIG_ODD, (uiSection << 5 ) + uiOffs);
            }
            else
            {
                //pSigSiteMap->setJobWideSigMapBit((uiSection * JOBWIDE_SIGMAP_DEPTH) + JOBWIDE_SIG_EVEN, uiOffs);
		pSigSiteMap->setJobWideSigMapBit( JOBWIDE_SIG_EVEN, (uiSection << 5 ) + uiOffs);
            }
            //pSigSiteMap->setJobWideSigMapBit((uiSection * JOBWIDE_SIGMAP_DEPTH) + JOBWIDE_SIG_ALL, uiOffs);
            //pSigSiteMap->setJobWideSigMapBit((uiSection * JOBWIDE_SIGMAP_DEPTH) + JOBWIDE_SIG_ALLWUTIL, uiOffs);
            //pSigSiteMap->setJobWideSigMapBit((uiSection * JOBWIDE_SIGMAP_DEPTH) + JOBWIDE_SIG_ALLWOSHARED, uiOffs);
            pSigSiteMap->setJobWideSigMapBit( JOBWIDE_SIG_ALL,      (uiSection << 5 ) + uiOffs);
            pSigSiteMap->setJobWideSigMapBit( JOBWIDE_SIG_ALLWUTIL, (uiSection << 5 ) + uiOffs);
            pSigSiteMap->setJobWideSigMapBit( JOBWIDE_SIG_ALLWOSHARED, (uiSection << 5 ) + uiOffs);


            // setup site map
            UINT32 uiOrigSite = pSigSiteMap->getSiteRegVal(channel);
            //  if site register is not set already, set it to site number,
            if (m_siteRegSet[channel] == 0)
            {
                pSigSiteMap->setSiteRegVal(channel, site);
                m_siteRegSet[channel] = 1;
            }
			// if a chan is asked twice to be the same site because it shows up on two different pins,
			// then the channel behaves like a normal chan and site masking works
			else if ((UINT32)site != uiOrigSite) // only in the case where a chan is asked to be two different sites is the site independent bit set
            { //  the channel is shared and site independent
                //  channel is shared, set 9-th bit if not already set
                if ((uiOrigSite & 0x00000100) == 0)
                {
                    pSigSiteMap->setSiteRegVal(channel, site | 0x00000100);
                }
                // unset the bit if it is shared channel
                //pSigSiteMap->unsetJobWideSigMapBit((uiSection * JOBWIDE_SIGMAP_DEPTH) + JOBWIDE_SIG_ALLWOSHARED, uiOffs);
		pSigSiteMap->unsetJobWideSigMapBit(JOBWIDE_SIGMAP_DEPTH + JOBWIDE_SIG_ALLWOSHARED, (uiSection << 5) + uiOffs);
            }
            //  12 lower bits signal number and 13'th bit to denote that channel is used in job
            pSigSiteMap->setChannelRegVal(channel, (sigGroupID & 0xFFF) | 0x1000);
        }
/*
        pSigSiteMap->setSiteMapBit(
            (uiSection * m_uiSiteMapSectionDepth) + site, uiOffs);
        if (!bGroup && (sigType == SIGTYPE_OUT || sigType == SIGTYPE_INOUT))
        {
            pSigSiteMap->setSiteMapBit(
                (uiSection * m_uiSiteMapSectionDepth) + (site + 256), uiOffs);
        }
*/
        return true;
    }
    return false;
}

void CSCDPIN96Type::getFuncFailBrdList(std::vector<csc::UINT32> &param_in)
{
    csc::Slot    slot;
    
    param_in.clear();
    vector<int>::const_iterator iter;
    for( iter =  m_pVecUsedCardIndex->begin();
	 iter != m_pVecUsedCardIndex->end();
	 ++iter ) {
	if( m_pDPIN96CardImpArrayPtr[*iter] && (m_pDPIN96CardImpArrayPtr[*iter]->getFuncFailStatus() == true )) {
	    slot     = m_pDPIN96CardImpArrayPtr[*iter]->getSlot();
	    param_in.push_back(slot);
	}
    }
    
}

void CSCDPIN96Type::getPinFailBits(csc::Slot slot, csc::UINT32 &numByte, csc::UINT08 *&pData)
{
    m_pDPIN96CardImpArrayPtr[slot]->getPinFailBits(numByte, pData);
}

void CSCDPIN96Type::getCumPinFail(csc::Slot slot, csc::UINT32 &numByte, csc::UINT08 *&pData)
{
    m_pDPIN96CardImpArrayPtr[slot]->getCumPinFail(numByte, pData);
}

void CSCDPIN96Type::getFailNumCounter(csc::Slot slot, csc::UINT32 &failCount)
{
    //failCount = m_historyRAMDepth;
    m_pDPIN96CardImpArrayPtr[slot]->getFailNumCounter(failCount);
}

void CSCDPIN96Type::getFailCycleCount(csc::Slot slot, std::vector<csc::CycleCount> &cycleList, csc::UINT32 depth)
{
    m_pDPIN96CardImpArrayPtr[slot]->getFailCycleCount(cycleList, depth);
}

void CSCDPIN96Type::getFailPinAdd(csc::Slot slot,  std::vector<csc::VecMemAddr> &vMemAddr, csc::UINT32 depth)
{
    m_pDPIN96CardImpArrayPtr[slot]->getFailPinAdd(vMemAddr, depth);
}

void CSCDPIN96Type::getFailPin(csc::Slot slot, csc::UINT32 &numBytes, UINT08 *&data, csc::UINT32 depth)
{
    m_pDPIN96CardImpArrayPtr[slot]->getFailPin(numBytes, data, depth);
}

void CSCDPIN96Type::getFailInfo( csc::Slot slot,
                                 csc::UINT32 depth, csc::UINT32 &numOfChan,
                                 bool *&failResult, CSCCompareState *&actual, 
                                 CSCCompareState *&expect,
                                 std::vector<CSC::DMD::CSCCompareState> &actualPerEdge1,
                                 std::vector<CSC::DMD::CSCCompareState> &actualPerEdge2,
                                 std::vector<CSC::DMD::CSCCompareState> &actualPerEdge3,
                                 std::vector<CSC::DMD::CSCCompareState> &actualPerEdge4,
                                 std::vector<CSC::DMD::CSCCompareState> &expectPerEdge1,
                                 std::vector<CSC::DMD::CSCCompareState> &expectPerEdge2,
                                 std::vector<CSC::DMD::CSCCompareState> &expectPerEdge3,
                                 std::vector<CSC::DMD::CSCCompareState> &expectPerEdge4)
{
    m_pDPIN96CardImpArrayPtr[slot]->getFailInfo(depth, numOfChan, failResult, actual, expect,
                                                    actualPerEdge1, actualPerEdge2, actualPerEdge3, actualPerEdge4,
                                                    expectPerEdge1, expectPerEdge2, expectPerEdge3, expectPerEdge4);
}

void CSCDPIN96Type::getFailInfoFromDCM(csc::Slot slot,
                                 csc::UINT32 depth, csc::UINT32 mc_num,
                                 bool *&failResult, CSCCompareState *&actual, 
                                 CSCCompareState *&expect, vector<CycleCount> &cycleList, 
                                 csc::UINT32 &actualDepth,
                                 csc::UINT32 &chanStart,
                                 csc::UINT32 &chanEnd)
{
    m_pDPIN96CardImpArrayPtr[slot]->getFailInfoFromDCM(
        depth, mc_num, failResult, actual, expect, cycleList, actualDepth, chanStart, chanEnd);
}

void CSCDPIN96Type::getFailInfoFromDCM(csc::Slot slot,
                                 csc::UINT32 depth, csc::UINT32 mc_num,
                                 bool *&failResult, CSCCompareState *&actual, 
                                 CSCCompareState *&expect, vector<CycleCount> &cycleList, 
                                 vector<csc::VecMemAddr> &addrList, csc::UINT32 &actualDepth,
                                 csc::UINT32 &chanStart,
                                 csc::UINT32 &chanEnd)
{
    m_pDPIN96CardImpArrayPtr[slot]->getFailInfoFromDCM(
        depth, mc_num, failResult, actual, expect, cycleList, addrList, actualDepth, chanStart, chanEnd);
}

void CSCDPIN96Type::getCapInfoFromDCM(csc::Slot slot, csc::UINT32 depth,
                                 map<int, VecMemAddr> &cycAddrMap,
                                 set<pair<UINT32, UINT32> > &tsetFset,
                                 map< VecMemAddr, csc::UINT32 > &vmemPeriod
                                 )
{
    m_pDPIN96CardImpArrayPtr[slot]->getCapInfoFromDCM(
                                depth, cycAddrMap, tsetFset, vmemPeriod
                                 );

}


void CSCDPIN96Type::loadAPGDataGenInMuxes( CSCAPGDataGenInMuxGroupBase &apgInMuxGroupBase )
{
  vector<int>::const_iterator iter;
  for( iter =  m_pVecUsedCardIndex->begin();
       iter != m_pVecUsedCardIndex->end();
       ++iter ) {
    if( m_pDPIN96CardImpArrayPtr[*iter]) {
      m_pDPIN96CardImpArrayPtr[*iter]->loadAPGDataGenInMuxes( apgInMuxGroupBase );
    }
  }
}

void CSCDPIN96Type::loadAPGDataSetRAM( CSCAPGDataGenRamBlockBase &apgGenRamBlockBase )
{
  vector<int>::const_iterator iter;
  for( iter =  m_pVecUsedCardIndex->begin();
       iter != m_pVecUsedCardIndex->end();
       ++iter ) {
    if( m_pDPIN96CardImpArrayPtr[*iter]) {
      m_pDPIN96CardImpArrayPtr[*iter]->loadAPGDataSetRAM( apgGenRamBlockBase );
    }
  }
}

void CSCDPIN96Type::loadAPGScramTopoInMuxes(CSCAPGScramTopoInMuxGroupBase& scramTopoMuxes)
{
    vector<int>::const_iterator iter;
    for( iter =  m_pVecUsedCardIndex->begin();
         iter != m_pVecUsedCardIndex->end();
         ++iter ) {
      if( m_pDPIN96CardImpArrayPtr[*iter]) {
        m_pDPIN96CardImpArrayPtr[*iter]->loadAPGScramTopoInMuxes(scramTopoMuxes);
      }
    }

}
void CSCDPIN96Type::loadAPGScrambleRam(CSCAPGScrambleRamGroupBase& scramRam)
{

    vector<int>::const_iterator iter;
    for( iter =  m_pVecUsedCardIndex->begin();
         iter != m_pVecUsedCardIndex->end();
         ++iter ) {
      if( m_pDPIN96CardImpArrayPtr[*iter]) {
        m_pDPIN96CardImpArrayPtr[*iter]->loadAPGScrambleRam( scramRam );
      }
    }

}

void CSCDPIN96Type::loadAPGTopoRAM(CSCAPGTopoRamGroupBase& topoRam)
{
    vector<int>::const_iterator iter;
    for( iter =  m_pVecUsedCardIndex->begin();
         iter != m_pVecUsedCardIndex->end();
         ++iter ) {
      if( m_pDPIN96CardImpArrayPtr[*iter]) {
        m_pDPIN96CardImpArrayPtr[*iter]->loadAPGTopoRAM( topoRam );
      }
    }
}



void CSCDPIN96Type::loadHistControl(CSC::DMD::CSCCaptureMode mode,csc::UINT32 stopCounter,
                       std::vector< CSC::DMD::CSCHistArm>&arm_en,std::vector<unsigned long long>&arm_val,
                       std::vector< CSC::DMD::CSCHistTrig >&trig_en,std::vector<unsigned long long>&trig_val)
{
    DPIN96ConcurrentCache * psc = perSectionCache();
    psc->m_stopCounter=stopCounter;
    psc->m_storageMode=mode;
    m_armControl=arm_en;
    m_trigControl=trig_en;
    m_armValue=arm_val;
    m_trigValue=trig_val;
 
}
void CSCDPIN96Type::setSeqStartAddress(csc::VecMemAddr startAddr, CSCPT_SeqBuf* pBuf,
    csc::VecMemAddr uiScanPtr, csc::UINT32 uiScanOffs, UINT32 uiPatFileVer, bool bChangeStartAddr)
{
    DPIN96ConcurrentCache * psc = perSectionCache();
    if (pBuf)
    {
        CSCPT_SeqBufInstruction* pSeqInstr = pBuf->getRecAt(0);
        /*** this code is removed to make match loop to work on 1.5.0 BLD#11 (refer to CR99962
        if (uiPatFileVer < 2)
        {
            //  for backward compatibility with 1.3.0 we have to set Fail Counter A enable bit
            for (UINT32 uiRec = 0; uiRec < pBuf->getSize(); ++uiRec)
            {
                pSeqInstr->set(uiRec, CSCPT_SeqBufInstruction::sfFCAEnable, 1);
            }
        }
        *** CR99962 ***************************/
        if (pBuf->isMultiple())
        {
            CSCPT_OmniID omniId;
//??? version 
            InstrumentVersion version = 0;
            vector<int>::const_iterator index;
            for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index)
            {
                for (UINT32 uiOmni = 0; uiOmni < dpin96::OMNI_COUNT; ++uiOmni)
                {
                    omniId.setResID(getResIDByBrdIndex(*index, version));
                    omniId.setOmni(uiOmni);
                    CSCPT_OmniSeqRecPtr* pPtr = pSeqInstr->getPtr(&omniId);
                    m_pDPIN96CardImpArrayPtr[*index]->reloadUram(uiOmni, pPtr->getPtr(), 0, pPtr->getSize());
		}
		
		if (m_pDPIN96CardImpArrayPtr[*index]->setSeqStartAddress(psc->m_vecJTCNum, psc->m_vecJTCAddr, startAddr, 0, uiScanPtr, uiScanOffs) == false)
		  {
		    CSCErrorHardwareFailureException e("DPIN96Type::setSeqStartAddress() - Error on writing to hardware.");
		    e.setFormattedMessage(e.getFormat(), " writing to the board.");
		    THROW_FORMAT(e);
		  }
                
            }
        }
        else
        {
            CSCPT_OmniSeqRecPtr* pPtr = pSeqInstr->getPtr(0);
            vector<int>::const_iterator index;
            for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index)
            {
                m_pDPIN96CardImpArrayPtr[*index]->reloadUram(pPtr->getPtr(), 0, pPtr->getSize());
                if (m_pDPIN96CardImpArrayPtr[*index]->setSeqStartAddress(psc->m_vecJTCNum, psc->m_vecJTCAddr, startAddr, 0, uiScanPtr, uiScanOffs) == false)
                {
                    CSCErrorHardwareFailureException e("DPIN96Type::setSeqStartAddress() - Error on writing to hardware.");
                    e.setFormattedMessage(e.getFormat(), " writing to the board.");
                    THROW_FORMAT(e);
                }
            }
        }
        delete pSeqInstr;
    }
    else
    {
        vector<int>::const_iterator index;
        for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index)
        {
            if (m_pDPIN96CardImpArrayPtr[*index]->setSeqStartAddress(psc->m_vecJTCNum, psc->m_vecJTCAddr, startAddr, 0, uiScanPtr, uiScanOffs) == false)
            {
                CSCErrorHardwareFailureException e("DPIN96Type::setSeqStartAddress() - Error on writing to hardware.");
                e.setFormattedMessage(e.getFormat(), " writing to the board.");
                THROW_FORMAT(e);
            }
        }
    }
    if (bChangeStartAddr) {
        psc->m_startAddr = startAddr;
    }
}


void CSCDPIN96Type::setSeqStartAddress(csc::VecMemAddr startAddr, CSCPT_SeqBuf* pBuf,
				       csc::VecMemAddr uiScanPtr, csc::UINT32 uiScanOffs, 
				       UINT32 uiPatFileVer, bool bChangeStartAddr,
				       csc::VecMemAddr uiCapStrAddr)
{
    DPIN96ConcurrentCache * psc = perSectionCache();
    if (pBuf)
    {
        CSCPT_SeqBufInstruction* pSeqInstr = pBuf->getRecAt(0);
        /*** this code is removed to make match loop to work on 1.5.0 BLD#11 (refer to CR99962
        if (uiPatFileVer < 2)
        {
            //  for backward compatibility with 1.3.0 we have to set Fail Counter A enable bit
            for (UINT32 uiRec = 0; uiRec < pBuf->getSize(); ++uiRec)
            {
                pSeqInstr->set(uiRec, CSCPT_SeqBufInstruction::sfFCAEnable, 1);
            }
        }
        *** CR99962 ***************************/
        if (pBuf->isMultiple())
        {
            CSCPT_OmniID omniId;
//??? version 
            InstrumentVersion version = 0;
            vector<int>::const_iterator index;
            for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index)
            {
                for (UINT32 uiOmni = 0; uiOmni < dpin96::OMNI_COUNT; ++uiOmni)
                {
                    omniId.setResID(getResIDByBrdIndex(*index, version));
                    omniId.setOmni(uiOmni);
                    CSCPT_OmniSeqRecPtr* pPtr = pSeqInstr->getPtr(&omniId);
                    m_pDPIN96CardImpArrayPtr[*index]->reloadUram(uiOmni, pPtr->getPtr(), 0, pPtr->getSize());
		}
		
		if (m_pDPIN96CardImpArrayPtr[*index]->setSeqStartAddress_fast(psc->m_vecJTCNum, psc->m_vecJTCAddr, 
									 startAddr, 0, 
									 uiScanPtr, 
									 uiScanOffs,
									 uiCapStrAddr) == false)
		  {
		    CSCErrorHardwareFailureException e("DPIN96Type::setSeqStartAddress_fast() - Error on writing to hardware.");
		    e.setFormattedMessage(e.getFormat(), " writing to the board.");
		    THROW_FORMAT(e);
		  }
                
            }
        }
        else
        {
            CSCPT_OmniSeqRecPtr* pPtr = pSeqInstr->getPtr(0);
            vector<int>::const_iterator index;
            for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index)
            {
                m_pDPIN96CardImpArrayPtr[*index]->reloadUram(pPtr->getPtr(), 0, pPtr->getSize());
                if (m_pDPIN96CardImpArrayPtr[*index]->setSeqStartAddress_fast(psc->m_vecJTCNum, psc->m_vecJTCAddr, 
									 startAddr, 0, 
									 uiScanPtr, uiScanOffs,
									 uiCapStrAddr) == false)
                {
                    CSCErrorHardwareFailureException e("DPIN96Type::setSeqStartAddress_fast() - Error on writing to hardware.");
                    e.setFormattedMessage(e.getFormat(), " writing to the board.");
                    THROW_FORMAT(e);
                }
            }
        }
        delete pSeqInstr;
    }
    else
    {
        vector<int>::const_iterator index;
        for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index)
        {
            if (m_pDPIN96CardImpArrayPtr[*index]->setSeqStartAddress_fast(psc->m_vecJTCNum, 
								     psc->m_vecJTCAddr, 
								     startAddr, 
								     0, 
								     uiScanPtr, 
								     uiScanOffs,
								     uiCapStrAddr ) == false)
            {
                CSCErrorHardwareFailureException e("DPIN96Type::setSeqStartAddress_fast() - Error on writing to hardware.");
                e.setFormattedMessage(e.getFormat(), " writing to the board.");
                THROW_FORMAT(e);
            }
        }
    }
    if (bChangeStartAddr) {
        psc->m_startAddr = startAddr;
    }
}


void CSCDPIN96Type::flush_now_capture_store_cache(void)
{
  vector<int>::const_iterator index;
  for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index){
    m_pDPIN96CardImpArrayPtr[*index]->flush_now_capture_store_cache();
  }
}

void CSCDPIN96Type::setCaptureStoreAddr( csc::VecMemAddr uiCapStorePtr )
{
  vector<int>::const_iterator index;
  for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index){
    m_pDPIN96CardImpArrayPtr[*index]->setCaptureStoreAddr( uiCapStorePtr );
  }
}

void CSCDPIN96Type::setStopOnFail(bool bStop)

{
    vector<int>::const_iterator index;
    for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index)
    {
        m_pDPIN96CardImpArrayPtr[*index]->setStopOnFail(bStop);
    }
}

bool CSCDPIN96Type::isStopOnFail()
{  
    if (m_pVecUsedCardIndex->size() > 0)
    {
	int brdIndex = static_cast <int>( *m_pVecUsedCardIndex->begin());
        return m_pDPIN96CardImpArrayPtr[brdIndex]->isStopOnFail();
    }
    return 0;
}

void CSCDPIN96Type::getSeqFailStatus(  bool & status)
{

}

void CSCDPIN96Type::startSequencer()
{
    // Cosmos::CpuTickTime startTime;

    DPIN96ConcurrentCache * psc = perSectionCache();

    if(m_pVecUsedCardIndex->empty()){
	return;
    }

    vector<int>::const_iterator index;
    for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index)
    {
        // pipe shutdown
        //m_pDPIN96CardImpArrayPtr[*index]->prepareMCBeforePGBurst();

        //if (m_bPrime && !m_bPrimed)
        //{
            m_pDPIN96CardImpArrayPtr[*index]->prime(psc->m_startAddr);
        //}
        if (m_pDPIN96CardImpArrayPtr[*index]->isPGBusy())
        {
            THROW(CSCErrorSeqBusyException, 
                  "DPIN96Type::startSequencer() - Pattern Generator is busy.");
        }
#ifdef TEST_BENCHMARK_EN
	CSCTRACER_TMRSTART("clearHistoryRam()");
#endif
        //  clear history ram
	/* eliminate code for Unison because we don't use the History RAM
        if (m_pDPIN96CardImpArrayPtr[*index]->clearHistoryRam() == false)
        {
            CSCErrorHardwareFailureException e("DPIN96Type::clearHistoryRam() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);
        }
	*/
#ifdef TEST_BENCHMARK_EN
	CSCTRACER_TMREND("clearHistoryRam()", "");
#endif
        //  reset cycle counter and Fail Processor
        m_pDPIN96CardImpArrayPtr[*index]->prepareSequencer();
	
    }
    //m_bPrimed = false;
    
    CSCUtilImpl::DMD_wait(0.000008); // wait for 8us for IC_OMNI_URAM_INIT_CSR operation done
    
    // only check the status of the last board to improve performance
    vector<int>::const_reverse_iterator rindex = m_pVecUsedCardIndex->rbegin();    
    m_pDPIN96CardImpArrayPtr[*rindex]->waitIC_URAM_Init_busy();        

    for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index){
      m_pDPIN96CardImpArrayPtr[*index]->disableIC_URAM_Init();  
    }

    /* Trigger the period oscillator - trigger 1. */
    //fireTrigger(1);

    if (m_bTriggerSetupPatch)
    {
        /* Temporary patch - set register value to 4. 
           Added in order for PG reset to have enough delay between transition from 4 to 0.
           Will be removed after FPGA update*/
        for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index)
        {
            m_pDPIN96CardImpArrayPtr[*index]->preparePGreset();
        }
        /* Trigger the PG reset - trigger 2. */
        //fireTrigger(2);
        /* Do FP reset. */
        for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index)
        {
            m_pDPIN96CardImpArrayPtr[*index]->resetFP();
        }

		/*for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index)
        {
            m_pDPIN96CardImpArrayPtr[*index]->initPGFlags();
        }*/ // command out since reimplement - CR 84542

		
    }
    else
    {
        /* Do TG and FP reset. */
        for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index)
        {
            m_pDPIN96CardImpArrayPtr[*index]->resetPG_FP();
        }
    }

#ifdef TEST_BENCHMARK_EN
	CSCTRACER_TMRSTART("setupDatalog()");
#endif

    for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index)
    {
        if(psc->m_stopCounter==63&&psc->m_storageMode==CAPTURE_TAGGED_AND_FAILS
           && m_armControl.empty()&&m_trigControl.empty()){
            //setup Arm, Trigger and Stop Cycle Counter
            //cout<< "setupDatalog with standard setup "<< endl;
        if (m_pDPIN96CardImpArrayPtr[*index]->setupDatalog() == false)
        {
            CSCErrorHardwareFailureException e("DPIN96Type::setupDatalog() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);
        }
    }
        else {
            m_pDPIN96CardImpArrayPtr[*index]->setupArmTrigControl(psc->m_storageMode,psc->m_stopCounter,m_armControl,
                                                                   m_armValue,m_trigControl,m_trigValue);
        }

    }
#ifdef TEST_BENCHMARK_EN
	CSCTRACER_TMREND("setupDatalog()", "");
#endif


    /* Trigger the period oscillator - trigger 1. */
    //fireTrigger(1);

    // later may move before BI FIFO checking // Moved to here (CR# CSC00119672/CSC00119532)
    for(index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index){
        m_pDPIN96CardImpArrayPtr[*index]->prepareJTCRun(psc->m_startAddr, psc->m_vecJTCNum, psc->m_vecJTCAddr);
    }


    /* Wait until FIFO is empty */
    rindex = m_pVecUsedCardIndex->rbegin(); 
    int iRepeat;    
    iRepeat = 0;
    //  wait until FIFO is empty max for 4mksec * 256 = 1024mksec
    //  waiting 5mksec we need 205 loops. 205 * 5mksec = 1025mksec
	//  this math is meaningful only to cheking against BI fifo
    csc::UINT32 data = 0xFF;
    while ( data != 0 && iRepeat < 205) {
        m_pDPIN96CardImpArrayPtr[*rindex]->getSerialDiveceStatus ( data );
        // TBD: Since TesterBus register read returns 1 for data and causes the loops to reach 205,
        // just break out of the loop in simulator. There is no busy status in simulator.
        // Need to talk to Bill F. on why TesterBus return 1 for data in simulator.
        if ( 0 == data || Core::TesterBusIf().isSimMode()) break;
        //  wait 5mksec. This number better be derived from the expected maximum time for serdes to finish data transfer.
        CSCUtil::wait(0.000005);    
        ++iRepeat;  
    }

    if (iRepeat >= 205) {//  timed out       
      CSCErrorHardwareFailureException e("DPIN96Type::startSequencer() - IC serdes is busy.");
      e.setFormattedMessage(e.getFormat(), " IC serdes is busy.");
      THROW_FORMAT(e);
    }
    
    //vvvv// CR# CSC00119532 ... This code is left in here to show not to do this.
    // This takes too much amount of time, and really doesn't help.
    // The right fix is in fireTrigger() function.
    //for(index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index){
    //    m_pDPIN96CardImpArrayPtr[*index]->getBIInstBuffDepth();
	//cout << "#R# " << *index << endl;
    //}
    //^^^^// CR# CSC00119532

	fireTrigger(0);

    // double execTime(Cosmos::CpuTickTime().time(startTime));
    // std::cout << "DPIN96CardImp::startSequencer() - execTime: " << Cosmos::SecondsValue(execTime) << std::endl;
}

void CSCDPIN96Type::stopSequencer()
{
    vector<int>::const_iterator index;
    //  all boards should stop
    for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index)
    {
        ((CSCDPIN96CardImp*)m_pDPIN96CardImpArrayPtr[*index])->stopSequencer();
    }
}

using namespace LTXC;
namespace {
	const Cosmos::PooledString _psTestStart("TestStart");
	const Cosmos::PooledString _psMoonAlign("MoonAlign");
	const Cosmos::PooledString _psHeartBeat("HeartBeat");
	const Cosmos::PooledString _psTestResume("TestResume");
	const Cosmos::PooledString _psTestKill("TestKill");
}

void CSCDPIN96Type::setLegacyTriggerMode (const bool flag)
{
    m_bTriggerSetupOnly = !flag; // Legacy Trigger Mode is NOT setup only. Legacy Mode will issue the trigger
}

void CSCDPIN96Type::setTrigEvFolder (const char *fname)
{
    m_trigCapFolderName = fname;
}
void CSCDPIN96Type::fireTrigger(UINT32 uiTrigNo)
{
    if (m_bOnline)
    {
        vector<int>::const_iterator index;
        /* Connect trigger to the backplane. */
        for (vector<CSCDPIN96CardImp*>::iterator iter = m_arrDPIN96MasterCard.begin();
            iter != m_arrDPIN96MasterCard.end(); ++iter)
        {
            (*iter)->connectTrigger(uiTrigNo);
        }
        /* All DPIN96 boards: Arm trigger. */
        for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index)
        {
            ((CSCDPIN96CardImp*)m_pDPIN96CardImpArrayPtr[*index])->armTrigger(uiTrigNo);
        }

	UINT32 dummyData, timeout;
	//read once per dpin
#ifdef DEBUG_MODE
	UINT32 member = 0 ;
#endif
        for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index)
        {
		timeout = 0  ;
		do {
			((CSCDPIN96CardImp*)m_pDPIN96CardImpArrayPtr[*index])->readPageDPIN96Reg( dpin96::Page_IC_0, A_IC_SRDS_BSY, dummyData );
			timeout++ ;
		}
		while ( ( dummyData & 0x1 ) && ( timeout < 5 ) ) ; 
#if 0 /*DEBUG_MODE*/
		member++ ;
		if ( timeout > 4 ) cerr << __FILE__ << ":" << __LINE__ << " timed out reading A_IC_SRDS_BSY for dpin " 
			<< member << " before firing trigger" << endl ;
#endif
        }

        std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
        bool isPhxTester(!testerType.compare("PHX"));

		/* Trigger the PG burst. */
        if (m_bTriggerSetupOnly && isPhxTester) {
            // If we're not running diags and we're on the Phoenix, skip the trigger generation here
            // because it's done at the global driver level.  Just do the setup that preceeded this
            // because it's needed to prepare D96 instruments to receive a trigger.
            return;
        }
        else {
            Core::TesterBus::ThreadInfo &tInfo(Core::TesterBusIf().getThreadInfo());
            const Core::EventFolder *digEvents(tInfo.findEventFolder(m_trigCapFolderName));
            if (digEvents) {
                // The following code were obselete and moved to phx global driver to support testers without or with more than D96 digital boards
			Core::HWContext &hwc(tInfo.getHWContext()); // Generate the event.
		    hwc.usDelay().wait(); // Wait for prior writes. 
			if      (uiTrigNo == 0) digEvents->getMessage(_psTestStart).generateEvent(hwc);
			else if (uiTrigNo == 1) digEvents->getMessage(_psHeartBeat).generateEvent(hwc);
			else if (uiTrigNo == 3) digEvents->getMessage(_psTestResume).generateEvent(hwc);
			else                    digEvents->getMessage(_psTestKill).generateEvent(hwc);
		    hwc.usDelay().wait(); // Wait for bus write. 
		}
		else /* Master DPIN96 board: Fire trigger. */
			(*(m_arrDPIN96MasterCard.begin()))->fireTrigger(uiTrigNo);
        }

	 //block until arm clears for at least one board, assuming all got the trigger at the same time
	 // SPR 154868 -- with introduction of DPIN96 moon alignment, pattern
	 // start can take up to 10 usec longer then it did before.
	 // Therefore, an actual time-based delay (rather than just a loop
	 // count) is now used.
	timeout = 0  ;
	 do { 
		(*(m_arrDPIN96MasterCard.begin()))->readDPIN96RegLow( A_BI_TRG_ARM, dummyData );
		Cosmos::MicroSecDelay::wait(5);
		timeout++ ; 
	 } while ( ( dummyData & 0x40 ) && ( timeout < 5 ) ) ;  //bit d6 is 'or' of all arm bits

	 if ( timeout > 4 ) {
         CSCErrorHardwareFailureException e("DPIN96Type::fireTrigger() - Burst not executed due to lost start trigger.");
	     e.setFormattedMessage(e.getFormat(), "DPIN96Type::fireTrigger() - Burst not executed due to lost start trigger.");
	     THROW_FORMAT(e);
	 }
	/* Disconnet master board from trigger line */
        (*(m_arrDPIN96MasterCard.begin()))->disconnectTrigger();
    }
}



CSCCardImpBase* CSCDPIN96Type::getPGMasterBoard()
{
    if (m_arrDPIN96MasterCard.size() > 0)
    {
        return *(m_arrDPIN96MasterCard.begin());
    }
    return 0;
}

void CSCDPIN96Type::getSeqRunStatus(bool &curr_status)
{
    vector<int>::const_iterator index;
    //  all boards should stop
    for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index)
    {
        if (((CSCDPIN96CardImp*)m_pDPIN96CardImpArrayPtr[*index])->getSeqRunStatus(curr_status) == false)
        { 
            CSCErrorHardwareFailureException e("DPIN96Type::getSeqRunStatus() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);
        }
        //  if one of boards is still running, just quit
        if (curr_status)
        {
            break;
        }
    }
}

void CSCDPIN96Type::getMatchTimeOutStatus(CSC::DMD::CSCMatchStatus& status)
{
    vector<int>::const_iterator index;
    csc::UINT08 stop_cond;
    for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index)
    {
        if (((CSCDPIN96CardImp*)m_pDPIN96CardImpArrayPtr[*index])->getPgStopCond(stop_cond) == false)
        { 
            CSCErrorHardwareFailureException e("DPIN96Type::getMatchTimeOutStatus() - Error on reading from hardware.");
            e.setFormattedMessage(e.getFormat(), " read from the board.");
            THROW_FORMAT(e);
        }
        //cout << "PG_STOP_COND : "<<(csc::UINT32)stop_cond<<endl;
        if ((stop_cond>>5)&0x1)
        {
            status=NOMATCH;
            //cout << "PG_STOP_COND : NO MATCH"<<endl;
        }
        else
        {
            status=MATCH;
            //cout << "PG_STOP_COND : MATCH"<<endl;
        }

        //  if one of boards is in match timed out status, just quit
        if (status==NOMATCH) {
            break;
        }
    }
}

void CSCDPIN96Type::resume()
{
    Core::TesterBus::ThreadInfo &tInfo(Core::TesterBusIf().getThreadInfo());
	const Core::EventFolder *digEvents(tInfo.findEventFolder(m_trigCapFolderName));
	if (digEvents) {
			// Generate test Resume event.
		Core::HWContext &hwc(tInfo.getHWContext()); // Generate the event.
		digEvents->getMessage(_psTestResume).generateEvent(hwc);
		hwc.usDelay().wait(); // Wait for bus write. 
	} 
	else //fireTrigger(3); 
		(*(m_arrDPIN96MasterCard.begin()))->writePageDPIN96Reg(dpin96::Page_Omni_All,A_BI_TRG_BKPL,0x73);
}

void CSCDPIN96Type::getSeqPauseStatus( bool &curr_status )
{
	vector<int>::const_iterator index;
    
    for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index)
    {
        if (((CSCDPIN96CardImp*)m_pDPIN96CardImpArrayPtr[*index])->getSeqPauseStatus(curr_status) == false)
        { 
            CSCErrorHardwareFailureException e("DPIN96Type::getSeqPauseStatus() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);
        }
        //  if one of boards is still running, just quit
        if (curr_status)
        {
            break;
        }
    }

}

void CSCDPIN96Type::getTsetFset(csc::VecMemAddr starrAddr, csc::VecMemAddr endAddr,
				std::set<std::pair<csc::UINT32, csc::UINT32> >& setTsetFset)
{
    if (m_pVecUsedCardIndex->size() > 0)
    {
	int brdIndex = static_cast <int>( *m_pVecUsedCardIndex->begin());
        m_pDPIN96CardImpArrayPtr[brdIndex]->getTsetFset(starrAddr,endAddr,setTsetFset);
    }
}

void CSCDPIN96Type::getMatchModeStatus(bool &status) 
            
{


}

void CSCDPIN96Type::getSeqCurrentAddress(csc::SeqMemAddr &currAddr  )
            
{

}

//Timing functions begin

void CSCDPIN96Type::setPeriod(const int tsetNum, const csc::PeriodValue period)
{
  vector<int>::const_iterator index;
  
  for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end(); index++ ){
    if( m_pDPIN96CardImpArrayPtr[*index] ) {
      m_pDPIN96CardImpArrayPtr[*index]->setPeriodHiRes(tsetNum, period);
    }
  } 
    
}

void CSCDPIN96Type::getPeriod(const int tsetNum, csc::PeriodValue& period)
{
  vector<int>::const_iterator index;
  
  //always getting the period from the first board used in the system
  if(!m_pVecUsedCardIndex->empty()){
    index = m_pVecUsedCardIndex->begin();
    m_pDPIN96CardImpArrayPtr[*index]->getPeriodHiRes(tsetNum, period);
  }
}

void CSCDPIN96Type::setPeriod(const int tsetNum, const csc::UINT32 period)
{
  vector<int>::const_iterator index;
  
  for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end(); index++ ){
    if( m_pDPIN96CardImpArrayPtr[*index] ) {
      m_pDPIN96CardImpArrayPtr[*index]->setPeriod(tsetNum, period);
    }
  } 
}

void CSCDPIN96Type::getPeriod(const int tsetNum, csc::UINT32& period)
{
  vector<int>::const_iterator index;
  
  //always getting the period from the first board used in the system
  if(!m_pVecUsedCardIndex->empty()){
    index = m_pVecUsedCardIndex->begin();
    m_pDPIN96CardImpArrayPtr[*index]->getPeriod(tsetNum, period);
  }
}

void CSCDPIN96Type::setTiming(csc::SignalID sigID, int offset, int edgeNum, 
                              const csc::UINT32 edgePlacement){
  vector<csc::ResID> resIDList;  
  vector<csc::ResID>::const_iterator index;
  csc::UINT32 grpID = m_pRsMap->getGroupIDBySignal(sigID);
  int brdIndex = 0;
  bool status = true;
  // Get list of resources associated with specified signal ID for 
  // all sites.
  m_pRsMap->getResources(sigID, true, resIDList);
  
  for( index = resIDList.begin(); 
       index != resIDList.end(); 
       ++index ){
    status = getBrdIndexByResID(*index, brdIndex);
    
    if(status != true) {
      CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setTiming() - Can't get resource information by resource ID.");
      e.setFormattedMessage(e.getFormat());
      THROW_FORMAT(e);               
    }        
    if(m_pDPIN96CardImpArrayPtr[brdIndex] != 0){
      m_pDPIN96CardImpArrayPtr[brdIndex]->setTiming(grpID, 
                                                    offset, 
                                                    edgeNum, 
                                                    edgePlacement);
    }
  }
}

void CSCDPIN96Type::setTiming_waveform(csc::SignalID sigID, int offset, int edgeNum, 
                              const csc::UINT32 edgePlacement){
  vector<csc::ResID> resIDList;  
  vector<csc::ResID>::const_iterator index;
  csc::UINT32 grpID = m_pRsMap->getGroupIDBySignal(sigID);
  int brdIndex = 0;
  bool status = true;
  // Get list of resources associated with specified signal ID for 
  // all sites.
  m_pRsMap->getResources(sigID, true, resIDList);
  
  for( index = resIDList.begin(); 
       index != resIDList.end(); 
       ++index ){
    status = getBrdIndexByResID(*index, brdIndex);
    
    if(status != true) {
      CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setTiming() - Can't get resource information by resource ID.");
      e.setFormattedMessage(e.getFormat());
      THROW_FORMAT(e);               
    }        
    if(m_pDPIN96CardImpArrayPtr[brdIndex] != 0){
      m_pDPIN96CardImpArrayPtr[brdIndex]->setTiming_waveform(grpID, 
                                                    offset, 
                                                    edgeNum, 
                                                    edgePlacement);
    }
  }
}

void CSCDPIN96Type::getTiming(csc::SignalID sigID, 
                              int offset, 
                              int edgeNum, 
                              csc::UINT32& edgePlacement){
  
  csc::Channel chanNum = 0;
  //vector<csc::Site> *qualifiedSites;
  //csc::Site siteNum = 0;
  int brdIndex = 0;
  bool status = true;
  //double value = 0.0;
  
  //The passed in signal here is guaranteed to be an elemental signal 
  //by the implementation in the RTOM layer
  status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
  if(status != true) {
    CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getTiming() - Can't get resource information by site number and signal ID.");
    e.setFormattedMessage(e.getFormat());
    THROW_FORMAT(e);   
  }
  
  if(m_pDPIN96CardImpArrayPtr[brdIndex] != 0){
    m_pDPIN96CardImpArrayPtr[brdIndex]->getTiming(chanNum, 
                                                  (int) offset, 
                                                  (int) edgeNum, 
                                                  edgePlacement);
  }
  
}

void CSCDPIN96Type::setFormat(csc::SignalID sigID,
                              int offset,
                              csc::UINT32 format){
  
  vector<csc::ResID> resIDList;  
  vector<csc::ResID>::const_iterator index;
  csc::UINT32 grpID = m_pRsMap->getGroupIDBySignal(sigID);
  int brdIndex = 0;
  bool status = true;

  // Get list of resources associated with specified signal ID for 
  // all sites.
  m_pRsMap->getResources(sigID, false, resIDList);

  for( index = resIDList.begin(); 
       index != resIDList.end(); 
       ++index ){
    status = getBrdIndexByResID(*index, brdIndex);
    
    if(status != true) {
      CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setFormat() - Can't get resource information by resource ID.");
      e.setFormattedMessage(e.getFormat());
      THROW_FORMAT(e);               
    }        

    if( m_pDPIN96CardImpArrayPtr[brdIndex]  != 0) {
      m_pDPIN96CardImpArrayPtr[brdIndex]->setFormat(grpID, 
                                                    offset, 
                                                    format);
    }
  }
}


void CSCDPIN96Type::getFormat(csc::SignalID sigID, 
                              int offset, 
                              csc::UINT32& format){
  
  csc::Channel chanNum = 0;
  //vector<csc::Site> *qualifiedSites;
  //csc::Site siteNum = 0;
  int brdIndex = 0;
  bool status = true;
    //double value = 0.0;
  
  //The passed in signal here is guaranteed to be an elemental signal 
  //by the implementation in the RTOM layer
  status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
  if(status != true) {
    CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getFormat() - Can't get resource information by site number and signal ID.");
    e.setFormattedMessage(e.getFormat());
    THROW_FORMAT(e);   
  }
  
  if(m_pDPIN96CardImpArrayPtr[brdIndex] != 0){
    m_pDPIN96CardImpArrayPtr[brdIndex]->getFormat(chanNum, 
                                                  (int) offset, 
                                                  format);
  }
  
}

void CSCDPIN96Type::setFormatLogic(csc::SignalID sigID, int offset,
				    fmtLgcMem& ram0, fmtLgcMem& ram1){
  //  vector<csc::ResID> resIDList;  
  vector<csc::ResID>::const_iterator index;
  csc::UINT32 grpID = m_pRsMap->getGroupIDBySignal(sigID);
  int brdIndex = 0;
  bool status = true;

  // Get list of resources associated with specified signal ID for 
  // all sites.
  CSCRM_InstrumentTypeInfo* instrumentInfo = 
    m_pRsMap->getInstrumentTypeByType(csc::keInstrumentType_DPin96);
  
  if ( 0 == instrumentInfo ) return;
  
  vector<csc::ResID>& resIDList = *(instrumentInfo->getResourceIDs ( ));

  for( index = resIDList.begin(); 
       index != resIDList.end(); 
       ++index ){
    status = getBrdIndexByResID(*index, brdIndex);
    
    if(status != true) {
      CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setFormatLogic() - Can't get resource information by resource ID.");
      e.setFormattedMessage(e.getFormat());
      THROW_FORMAT(e);               
    }        

    if( m_pDPIN96CardImpArrayPtr[brdIndex]  != 0) {
      m_pDPIN96CardImpArrayPtr[brdIndex]->setFormatLogic(grpID, offset, ram0, ram1);
    }
  }

}

void CSCDPIN96Type::loadEdgePlacement(csc::SignalID sigID,
                                      csc::UINT32 edge,
                                      std::vector<csc::UINT32>& EPList){
    
  vector<csc::ResID> resIDList;  
  vector<csc::ResID>::const_iterator index;
  csc::UINT32 grpID = m_pRsMap->getGroupIDBySignal(sigID);
  int brdIndex = 0;
  bool status = true;

  // Get list of resources associated with specified signal ID for 
  // all sites.
  m_pRsMap->getResources(sigID, false, resIDList);
  
  for( index = resIDList.begin(); 
       index != resIDList.end(); 
       ++index ){
    status = getBrdIndexByResID(*index, brdIndex);
    if(status != true) {
      CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::loadEdgePlacement() - Can't get resource information by resource ID.");
      e.setFormattedMessage(e.getFormat());
      THROW_FORMAT(e);               
    }        

    if( m_pDPIN96CardImpArrayPtr[brdIndex] ) {
      m_pDPIN96CardImpArrayPtr[brdIndex]->loadEdgePlacement(grpID,
                                                            edge,
                                                            EPList);
      
    }
  }
}

void CSCDPIN96Type::loadFormat(csc::SignalID sigID, 
                               std::vector<csc::UINT32>& FormatList){
  
  vector<csc::ResID> resIDList;  
  vector<csc::ResID>::const_iterator index;
  csc::UINT32 grpID = m_pRsMap->getGroupIDBySignal(sigID);
  int brdIndex = 0;
  bool status = true;
  // Get list of resources associated with specified signal ID for 
  // all sites.
  m_pRsMap->getResources(sigID, false, resIDList);
  
  for( index = resIDList.begin(); 
       index != resIDList.end(); 
       ++index ){
    status = getBrdIndexByResID(*index, brdIndex);
    if(status != true) {
      CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::loadFormat() - Can't get resource information by resource ID.");
      e.setFormattedMessage(e.getFormat());
      THROW_FORMAT(e);               
    }        

    if( m_pDPIN96CardImpArrayPtr[brdIndex] ) {
      m_pDPIN96CardImpArrayPtr[brdIndex]->loadFormat(grpID, 
                                                     FormatList); 
    }
  }
}

//
void CSCDPIN96Type::loadPeriod(std::vector<csc::UINT32>& PeriodList){
  
  vector<int>::const_iterator index;
  
  for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end(); index++ ){
    if( m_pDPIN96CardImpArrayPtr[*index] ) {
      m_pDPIN96CardImpArrayPtr[*index]->loadPeriod(PeriodList);
    }
  }
}

void CSCDPIN96Type::setPinFailMode(csc::SignalID sigID, csc::UINT32 mode) {

  vector<csc::ResID> resIDList;  
  vector<csc::ResID>::const_iterator index;
  csc::UINT32 grpID = m_pRsMap->getGroupIDBySignal(sigID);
  int brdIndex = 0;
  bool status = true;

  // Get list of resources associated with specified signal ID for 
  // all sites.
  m_pRsMap->getResources(sigID, true, resIDList);

  for( index = resIDList.begin(); 
       index != resIDList.end(); 
       ++index ){
    status = getBrdIndexByResID(*index, brdIndex);
    
    if(status != true) {
      CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setPinFailMode() - Can't get resource information by resource ID.");
      e.setFormattedMessage(e.getFormat());
      THROW_FORMAT(e);               
    }        

    if( m_pDPIN96CardImpArrayPtr[brdIndex]  != 0) {
      m_pDPIN96CardImpArrayPtr[brdIndex]->setPinFailMode(grpID, mode);
    }
  }
}

void CSCDPIN96Type::setActivePeriodRatio(const long double ratio)
{
    vector<int>::iterator index;
    
    for( index = m_vecAllCardIndex.begin(); index != m_vecAllCardIndex.end(); ++index ) {
        m_pDPIN96CardImpArrayPtr[*index]->setActivePeriodRatio( ratio );
    }
}

void CSCDPIN96Type::getActivePeriodRatio(long double &ratio)
{
    ratio = 1.0; // default
    if (m_vecAllCardIndex.size() > 0) {
        // active period ratio is the same across all boards
        int brdIndex = static_cast <int>( *m_vecAllCardIndex.begin());
        m_pDPIN96CardImpArrayPtr[brdIndex]->getActivePeriodRatio( ratio );
    }
}

void CSCDPIN96Type::getActiveTimingPeriodLSB(double &lsb)
{
    lsb = RT_TG_TIM_LSB; // default
    if (m_vecAllCardIndex.size() > 0) {
        // active period lsb is the same across all boards
        int brdIndex = static_cast <int>( *m_vecAllCardIndex.begin());
        m_pDPIN96CardImpArrayPtr[brdIndex]->getActiveTimingPeriodLSB( lsb );
    }
}

void CSCDPIN96Type::getActivePeriodExpLSB(double &exp_lsb)
{
    exp_lsb = RT_TG_TIM_EXP_LSB; // default
    if (m_vecAllCardIndex.size() > 0) {
        // active period lsb is the same across all boards
        int brdIndex = static_cast <int>( *m_vecAllCardIndex.begin());
        m_pDPIN96CardImpArrayPtr[brdIndex]->getActivePeriodExpLSB( exp_lsb );
    }
}

//Timing functions end 
void CSCDPIN96Type::driverDisable(csc::SignalID sigID)
    
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
      //csc::Site siteNum = 0;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;

    //Get group ID of the signal       
    grpID = m_pRsMap->getGroupIDBySignal(sigID);

    // Get list of resources associated with specified signal ID for 
    // all of qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex); 
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::driverDisable() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);
        }        

        status = m_pDPIN96CardImpArrayPtr[brdIndex]->driverDisable(grpID);
        if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::driverDisable() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);
        }
    }

    resIDList.clear();
}
   

void CSCDPIN96Type::driverEnable(csc::SignalID sigID)
    
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
      //csc::Site siteNum = 0;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;

    //Get group ID of the signal       
    grpID = m_pRsMap->getGroupIDBySignal(sigID);

    // Get list of resources associated with specified signal ID for 
    // all of qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::driverEnable() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);
        }        

        status = m_pDPIN96CardImpArrayPtr[brdIndex]->driverEnable(grpID);
        if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::driverEnable() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);
        }
    }
  
}

void CSCDPIN96Type::setResistiveLoad(csc::SignalID sigID, const double rLoad) {
  // convert resistance to current range
  bool status = true;
  double irange;
  status = CSCDPIN96TypeUtil::getIRangeFromRlv(rLoad, irange);
  if (!status) {
    // throw error
    CSCErrorHardwareFailureException e("CSCDPIN96Type::setResistiveLoad() - Error on writing to hardware.");
    e.setFormattedMessage(e.getFormat(), " writing to the board.");
    THROW_FORMAT(e);
  }
  // program rload by means of current clamps
  setPPmuIHighLimit(sigID, irange, irange); // NOTE: limit is the same as range for now
}

void CSCDPIN96Type::getIRange (csc::SignalID sigID, double &range)
    
{   
    csc::Channel chanNum = 0;
    //vector<csc::Site> *qualifiedSites;
    //csc::Site siteNum = 0;
    int brdIndex = 0;
    bool status = true;
    double value = 0.0;

    // get list of qualify site from RsMap.  
    //qualifiedSites = m_pRsMap->getQualifiedSites();

    // For retrieving the data, the data for all the channels of specified signal id 
    // must be the same. So, use the channel on the first site.
    //siteNum = (*qualifiedSites)[0];
    
	// Use first site channel to read back data. Assume given signal is an elemental signal
    status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if(status != true) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getIRange() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }
  
    status = m_pDPIN96CardImpArrayPtr[brdIndex]->getIRange(chanNum, value);
    if(status != true) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getIRange() - Error on reading back data from the board.");
        e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
        THROW_FORMAT(e);    
    }
    range = value; 
}


void CSCDPIN96Type::setPPmuForceMode (csc::SignalID sigID, const CSCForceMode fMode)
    
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
      //vector<csc::Site> *qualifiedSites;
      //csc::Site siteNum = 0;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;

    //Get group ID of the signal       
    grpID = m_pRsMap->getGroupIDBySignal(sigID);

    // Get list of resources associated with specified signal ID for 
    // all of qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setPPmuForceMode() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);               
        }        

        status = m_pDPIN96CardImpArrayPtr[brdIndex]->setPPmuForceMode(grpID, fMode);
        if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::setPPmuForceMode() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);    
        }
    }
}

void CSCDPIN96Type::setPPmuForceModeMultiChannel (int brdIndex, int VPMaddress, const CSCForceMode fMode)   
{
  bool status = true;
  status = m_pDPIN96CardImpArrayPtr[brdIndex]->setPPmuForceModeMultiChannel(VPMaddress, fMode);
  if(status != true) {
	CSCErrorHardwareFailureException e("CSCDPIN96Type::setPPmuForceMode() - Error on writing to hardware.");
	e.setFormattedMessage(e.getFormat(), " writing to the board.");
	THROW_FORMAT(e);    
  }
}


void CSCDPIN96Type::getPPmuForceMode (csc::SignalID sigID, CSCForceMode& fMode)
    
{
    csc::Channel chanNum = 0;
    int brdIndex = 0;
    bool status = true;
    CSCForceMode mode;    

    // Use first site channel to read back data. Assume given signal is an elemental signal.    
    status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if(status != true) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getPPmuForceMode() - Can't get resource information by signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }
  
    status = m_pDPIN96CardImpArrayPtr[brdIndex]->getPPmuForceMode(chanNum, mode);
    if(status != true) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getPPmuForceMode() - Error on reading back data from the board.");
        e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
        THROW_FORMAT(e);    
    }
    
    fMode = mode; 

}


void CSCDPIN96Type::setPPmuVHighLimit (csc::SignalID sigID, const double range, const double level)
    
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
    //csc::Site siteNum = 0;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;
    pate::VRangeSelect rngEnum = pate::VRangeSelect_Unknown;
    double minValue = 0.0;
    double maxValue = 0.0;

    // Check valid voltage range. For DPIN96,  8.0v and 16v are supported.    
    status = validateVRange(range, rngEnum);
    if(status != true) {
        CSCErrorServicesInvalidVRngException e("CSCDPIN96Type::setPPmuVHighLimit() - Invalid voltage range.");
        e.setFormattedMessage(e.getFormat(), range);
        THROW_FORMAT(e);
    }
    
    // Check if voltage value is within valid range.
    status = validateVoltValue(level, rngEnum, minValue, maxValue);
    if(status != true) {
        CSCErrorServicesVOutOfRngException e("CSCDPIN96Type::setPPmuVHighLimit() - Value is out of defined voltage range.");
        e.setFormattedMessage(e.getFormat(), level, minValue, maxValue);
        THROW_FORMAT(e);
    }
    /*
    if(rngEnum == pate::VRangeSelect_VR1) {    
        if((level <= (pate::VRange_VR1_Min - pate::Data_Tolerence)) || 
           (level >= (pate::VRange_VR1_Max + pate::Data_Tolerence))) {
            CSCErrorServicesVOutOfRngException e("CSCDPIN96Type::setPPmuVHighLimit() - Value is out of defined voltage range from -1.0 v to 7.0 v.");
            e.setFormattedMessage(e.getFormat(), level, -1.0, 7.0);
            THROW_FORMAT(e);   
        }
    }
    // 16 v range from -2.0 to 14.0 volt. 
    if(rngEnum == pate::VRangeSelect_VR2) {    
        if((level <= (pate::VRange_VR2_Min - pate::Data_Tolerence)) || 
           (level >= (pate::VRange_VR2_Max + pate::Data_Tolerence))) {
            CSCErrorServicesVOutOfRngException e("CSCDPIN96Type::setPPmuVHighLimit() - Value is out of defined voltage range from -2.0 v to 14.0 v.");
            e.setFormattedMessage(e.getFormat(), level, -2.0, 14.0);
            THROW_FORMAT(e);   
        }
    }
    */

    //Get group ID of the signal       
    grpID = m_pRsMap->getGroupIDBySignal(sigID);

    // Get list of resources associated with specified signal ID for 
    // all of qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setPPmuVHighLimit() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);               
        }        

        status = m_pDPIN96CardImpArrayPtr[brdIndex]->setPPmuVHighLimit(grpID, range, level);
        if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::setPPmuVHighLimit() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);    
        }
    }

    resIDList.clear();

}

void CSCDPIN96Type::setPPmuVHighLimit (csc::SignalID sigID, 
                                       const double  range, 
                                       const double  level,
                                       csc::UINT32 siteNum )
{
    Channel chanNum  = 0;
    int     brdIndex = 0;
    if( !getSpecifiedSiteChanBySig(siteNum, sigID,  brdIndex, chanNum) ) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setPPmuVHighLimit() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }

    UINT32 grpID = (m_pDPIN96CardImpArrayPtr[brdIndex]->getVPM())->getIO_DiagMapOffset() + chanNum;
    if( !m_pDPIN96CardImpArrayPtr[brdIndex]->setPPmuVHighLimit(grpID, range, level) ) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::setPPmuVHighLimit() - Error on writing to hardware.");
        e.setFormattedMessage(e.getFormat(), " writing to the board.");
        THROW_FORMAT(e);    
    }

}


void CSCDPIN96Type::getPPmuVHighLimit (csc::SignalID sigID, double &limit)
    
{
    csc::Channel chanNum = 0;
    //vector<csc::Site> *qualifiedSites;
    //csc::Site siteNum = 0;
    int brdIndex = 0;
    bool status = true;
    double value = 0.0;
   
    // get list of qualify site from RsMap.  
    //qualifiedSites = m_pRsMap->getQualifiedSites();

    // For retrieving the data, the data for all the channels of specified signal id 
    // must be the same. So, use the first site number.
    //siteNum = (*qualifiedSites)[0];
    
	// Use first site channel to read back data. Assume given signal is an elemental signal.
    status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if(status != true) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getPPmuVHighLimit() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }
  
    status = m_pDPIN96CardImpArrayPtr[brdIndex]->getPPmuVHighLimit(chanNum, value);
    if(status != true) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getPPmuVHighLimit() - Error on reading back data from the board.");
        e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
        THROW_FORMAT(e);    
    }

    limit = value;    
}

void CSCDPIN96Type::getPPmuVHighLimit (csc::SignalID sigID, 
                                       double &limit,
                                       csc::UINT32 siteNum)
    
{
    double value = 0.0;
   
    Channel chanNum  = 0;
    int     brdIndex = 0;
    if( !getSpecifiedSiteChanBySig(siteNum, sigID,  brdIndex, chanNum) ) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setPPmuVHighLimit() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }

    if(! m_pDPIN96CardImpArrayPtr[brdIndex]->getPPmuVHighLimit( chanNum, value ) ) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getPPmuVHighLimit() - Error on reading back data from the board.");
        e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
        THROW_FORMAT(e);    
    }

    limit = value;    
}


void CSCDPIN96Type::setPPmuVLowLimit (csc::SignalID sigID, const double range, const double level)
        
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
      //csc::Site siteNum = 0;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;
    pate::VRangeSelect rngEnum = pate::VRangeSelect_Unknown;
    double minValue = 0.0;
    double maxValue = 0.0;

    // Check valid voltage range. For DPIN96,  8.0v and 16v are supported.    
    status = validateVRange(range, rngEnum);
    if(status != true) {
        CSCErrorServicesInvalidVRngException e("CSCDPIN96Type::setPPmuVLowLimit() - Invalid voltage range.");
        e.setFormattedMessage(e.getFormat(), range);
        THROW_FORMAT(e);
    }
    
    // Check if voltage value is within valid range.
    status = validateVoltValue(level, rngEnum, minValue, maxValue);
    if(status != true) {
        CSCErrorServicesVOutOfRngException e("CSCDPIN96Type::setPPmuVLowLimit() - Value is out of defined voltage range.");
        e.setFormattedMessage(e.getFormat(), level, minValue, maxValue);
        THROW_FORMAT(e);
    }

    //Get group ID of the signal       
    grpID = m_pRsMap->getGroupIDBySignal(sigID);

    // Get list of resources associated with specified signal ID for 
    // all of qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setPPmuVLowLimit() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);               
        }        

        status = m_pDPIN96CardImpArrayPtr[brdIndex]->setPPmuVLowLimit(grpID, range, level);
        if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::setPPmuVLowLimit() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);    
        }
    }

    resIDList.clear();
}

  
void CSCDPIN96Type::setPPmuVLowLimit (csc::SignalID sigID, 
                                      const double  range, 
                                      const double  level,
                                      csc::UINT32 siteNum)
{
    Channel chanNum  = 0;
    int     brdIndex = 0;
    if( !getSpecifiedSiteChanBySig(siteNum, sigID,  brdIndex, chanNum) ) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setPPmuVLowLimit() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }

    UINT32 grpID = (m_pDPIN96CardImpArrayPtr[brdIndex]->getVPM())->getIO_DiagMapOffset() + chanNum;
    if( !m_pDPIN96CardImpArrayPtr[brdIndex]->setPPmuVLowLimit(grpID, range, level) ) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::setPPmuVLowLimit() - Error on writing to hardware.");
        e.setFormattedMessage(e.getFormat(), " writing to the board.");
        THROW_FORMAT(e);    
    }

}

void CSCDPIN96Type::getPPmuVLowLimit (csc::SignalID sigID, double &limit)
    
{
    csc::Channel chanNum = 0;
    //vector<csc::Site> *qualifiedSites;
    //csc::Site siteNum = 0;
    int brdIndex = 0;
    bool status = true;
    double value = 0.0;
   
    // get list of qualify site from RsMap.  
    //qualifiedSites = m_pRsMap->getQualifiedSites();

    // For retrieving the data, the data for all the channels of specified signal id 
    // must be the same. So, use the first site number.
    //siteNum = (*qualifiedSites)[0];

	// Use first site channel to read back data. Assume given signal is an elemental signal.
    status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if(status != true) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getPPmuVLowLimit() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }
  
    status = m_pDPIN96CardImpArrayPtr[brdIndex]->getPPmuVLowLimit(chanNum, value);
    if(status != true) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getPPmuVLowLimit() - Error on reading back data from the board.");
        e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
        THROW_FORMAT(e);    
    }
    
    limit = value;	
}

void CSCDPIN96Type::getPPmuVLowLimit (csc::SignalID sigID, 
                                       double  &limit,
                                       csc::UINT32 siteNum )
{
    Channel chanNum  = 0;
    int     brdIndex = 0;
    if( !getSpecifiedSiteChanBySig(siteNum, sigID,  brdIndex, chanNum) ) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setPPmuVLowLimit() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }

    if( !m_pDPIN96CardImpArrayPtr[brdIndex]->getPPmuVLowLimit(chanNum, limit) ) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::setPPmuVLowLimit() - Error on writing to hardware.");
        e.setFormattedMessage(e.getFormat(), " writing to the board.");
        THROW_FORMAT(e);    
    }

}



void CSCDPIN96Type::setPPmuIHighLimit (csc::SignalID sigID, const double range, const double limit)
    
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
      //csc::Site siteNum = 0;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;

    // Check valid current ranges
    status = validateIRange(range);
    if(status != true) {
        CSCErrorServicesInvalidIRngException e("CSCDPIN96Type::setPPmuIHighLimit() - Invalid current range.");
        e.setFormattedMessage(e.getFormat(), range);
        THROW_FORMAT(e);             
    }

    // Check if current value is within valid range. 
    if((limit <= (-range - pate::Data_Tolerence)) || 
       (limit >= (range + pate::Data_Tolerence))) {
        CSCErrorServicesIOutOfRngException e("CSCDPIN96Type::setPPmuIHighLimit() - Current value is out of defined current range.");
        e.setFormattedMessage(e.getFormat(), limit, range);
        THROW_FORMAT(e);   
    }
        
    //Get group ID of the signal       
    grpID = m_pRsMap->getGroupIDBySignal(sigID);

    // Get list of resources associated with specified signal ID for 
    // all of qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setPPmuIHighLimit() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);               
        }        

        status = m_pDPIN96CardImpArrayPtr[brdIndex]->setPPmuIHighLimit(grpID, range, limit);
        if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::setPPmuIHighLimit() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);    
        }
    }

    resIDList.clear();

}


void CSCDPIN96Type::getPPmuIHighLimit (csc::SignalID sigID, double &limit)
    
{
    csc::Channel chanNum = 0;
    //vector<csc::Site> *qualifiedSites;
    //csc::Site siteNum = 0;
    int brdIndex = 0;
    bool status = true;
    double value = 0.0;
   
    // get list of qualify site from RsMap.  
    //qualifiedSites = m_pRsMap->getQualifiedSites();

    // For retrieving the data, the data for all the channels of specified signal id 
    // must be the same. So, use the first site number.
    //siteNum = (*qualifiedSites)[0];

	// Use first site channel to read back data. Assume given signal is an elemental signal.
    status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if(status != true) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getPPmuIHighLimit() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }
    
    status = m_pDPIN96CardImpArrayPtr[brdIndex]->getPPmuIHighLimit(chanNum, value);
    if(status != true) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getPPmuIHighLimit() - Error on reading back data from the board.");
        e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
        THROW_FORMAT(e);    
    }
    
    limit = value;
}


void CSCDPIN96Type::setPPmuILowLimit (csc::SignalID sigID, const double range, const double limit)
    
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
      //csc::Site siteNum = 0;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;

    // Check valid current ranges
    status = validateIRange(range);
    if(status != true) {
        CSCErrorServicesInvalidIRngException e("CSCDPIN96Type::setPPmuILowLimit() - Invalid current range.");
        e.setFormattedMessage(e.getFormat(), range);
        THROW_FORMAT(e);             
    }

    // Check if current value is within valid range. 
    if((limit <= (-range - pate::Data_Tolerence)) || 
       (limit >= (range + pate::Data_Tolerence))) {
        CSCErrorServicesIOutOfRngException e("CSCDPIN96Type::setPPmuILowLimit() - Current value is out of defined current range.");
        e.setFormattedMessage(e.getFormat(), limit, range);
        THROW_FORMAT(e);   
    }

    //Get group ID of the signal       
    grpID = m_pRsMap->getGroupIDBySignal(sigID);

    // Get list of resources associated with specified signal ID for 
    // all of qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setPPmuILowLimit() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);               
        }        

        status = m_pDPIN96CardImpArrayPtr[brdIndex]->setPPmuILowLimit(grpID, range, limit);
        if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::setPPmuILowLimit() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);    
        }
    }

    resIDList.clear();
}


void CSCDPIN96Type::getPPmuILowLimit (csc::SignalID sigID, double &limit)
    
{
    csc::Channel chanNum = 0;
    //vector<csc::Site> *qualifiedSites;
    //csc::Site siteNum = 0;
    int brdIndex = 0;
    bool status = true;
    double value = 0.0;
   
    // get list of qualify site from RsMap.  
    //qualifiedSites = m_pRsMap->getQualifiedSites();

    // For retrieving the data, the data for all the channels of specified signal id 
    // must be the same. So, use the first site number.
    //siteNum = (*qualifiedSites)[0];

	// Use first site channel to read back data. Assume given signal is an elemental signal.
    status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if(status != true) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getPPmuILowLimit() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }
  
    status = m_pDPIN96CardImpArrayPtr[brdIndex]->getPPmuILowLimit(chanNum, value);
    if(status != true) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getPPmuILowLimit() - Error on reading back data from the board.");
        e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
        THROW_FORMAT(e);    
    }
    
    limit = value;    
}


void CSCDPIN96Type::enableVClamp (csc::SignalID sigID)
    
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
    //csc::Site siteNum = 0;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;

    //Get group ID of the signal       
    grpID = m_pRsMap->getGroupIDBySignal(sigID);

    // Get list of resources associated with specified signal ID for 
    // all of qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::enableVClamp() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);
        }        

        status = m_pDPIN96CardImpArrayPtr[brdIndex]->enableVClamp(grpID);
        if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type:enableVClamp() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);
        }
    }

    resIDList.clear();

}


void CSCDPIN96Type::disableVClamp (csc::SignalID sigID)
    
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
      //csc::Site siteNum = 0;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;

    //Get group ID of the signal       
    grpID = m_pRsMap->getGroupIDBySignal(sigID);

    // Get list of resources associated with specified signal ID for 
    // all of qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::disableVClamp() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);
        }        

        status = m_pDPIN96CardImpArrayPtr[brdIndex]->disableVClamp(grpID);
        if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::disableVClamp() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);
        }

    }

    resIDList.clear();
	
}


// Need to do:
// need HW info on how to implement this!!!!!!!!!!!!!!!!
void CSCDPIN96Type::enableComparator (csc::SignalID sigID)
    {
  
  vector<csc::ResID> resIDList;
  vector<csc::ResID>::iterator pos;
  //csc::Site siteNum = 0;
  int brdIndex = 0;
  bool status = true;
  
  // Get list of resources associated with specified signal ID for 
  // all of qualified sites.
  m_pRsMap->getResources(sigID, true, resIDList);
  
  for(pos = resIDList.begin(); pos != resIDList.end(); ++pos){
    status = getBrdIndexByResID(*pos, brdIndex);
    if(!status) {
      CSCErrorServicesInvalidResInfoException e;
      THROW(CSCErrorServicesInvalidResInfoException, 
            "CSCDPIN96Type::enableComparator() - Can't get resource information by resource ID.");
    }        
    if (isBoardIndexActive(brdIndex)) {
      m_pDPIN96CardImpArrayPtr[brdIndex]->enableComparator(getSignalGroup(sigID));
    }
  }
}


// Need to do:
// need HW info on how to implement this!!!!!!!!!!!!!!!!
void CSCDPIN96Type::disableComparator (csc::SignalID sigID)
  {
  //csc::ResID  resID = 0;
  //vector<csc::Site> *qualifiedSites;
  //vector<csc::Channel>* pChannels;
  vector<csc::ResID> resIDList;
  vector<csc::ResID>::iterator pos;
  //csc::Site siteNum = 0;
  int brdIndex = 0;
  bool status = true;

  // Get list of resources associated with specified signal ID for 
  // all of qualified sites.
  m_pRsMap->getResources(sigID, true, resIDList);
  
  for(pos = resIDList.begin(); pos != resIDList.end(); ++pos){
    status = getBrdIndexByResID(*pos, brdIndex);
    if(!status) {
      CSCErrorServicesInvalidResInfoException e;
      THROW(CSCErrorServicesInvalidResInfoException, 
            "CSCDPIN96Type::disableComparator() - Can't get resource information by resource ID.");
    }        
    if (isBoardIndexActive(brdIndex)) {
      m_pDPIN96CardImpArrayPtr[brdIndex]->disableComparator(getSignalGroup(sigID));
    }
  }
}

void CSCDPIN96Type::disableEdges (csc::SignalID sigID)
  {
  vector<csc::ResID> resIDList;
  vector<csc::ResID>::iterator pos;
  int brdIndex = 0;
  bool status = true;

  // Get list of resources associated with specified signal ID for 
  // all of qualified sites.
  m_pRsMap->getResources(sigID, true, resIDList);
  
  for(pos = resIDList.begin(); pos != resIDList.end(); ++pos){
    status = getBrdIndexByResID(*pos, brdIndex);
    if(!status) {
      CSCErrorServicesInvalidResInfoException e;
      THROW(CSCErrorServicesInvalidResInfoException, 
            "CSCDPIN96Type::disableEdges() - Can't get resource information by resource ID.");
    }        
    m_pDPIN96CardImpArrayPtr[brdIndex]->disableEdges(getSignalGroup(sigID));
  }
}

void CSCDPIN96Type::enableEdges (csc::SignalID sigID)
  {
  vector<csc::ResID> resIDList;
  vector<csc::ResID>::iterator pos;
  int brdIndex = 0;
  bool status = true;

  // Get list of resources associated with specified signal ID for 
  // all of qualified sites.
  m_pRsMap->getResources(sigID, true, resIDList);
  
  for(pos = resIDList.begin(); pos != resIDList.end(); ++pos){
    status = getBrdIndexByResID(*pos, brdIndex);
    if(!status) {
      CSCErrorServicesInvalidResInfoException e;
      THROW(CSCErrorServicesInvalidResInfoException, 
            "CSCDPIN96Type::enableEdges() - Can't get resource information by resource ID.");
    }        
    m_pDPIN96CardImpArrayPtr[brdIndex]->enableEdges(getSignalGroup(sigID));
  }
}

CSCCmpStatus
CSCDPIN96Type::getComparatorStatus(csc::SignalID sigID){
  csc::UINT32 chanNum = 0;
  int brdIndex = 0;
  bool status = true;
  CSCCmpStatus result;

  status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
  if(status != true) {
    CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getComparatorStatus() - Can't get resource information by site number and signal ID.");
    e.setFormattedMessage(e.getFormat());
    THROW_FORMAT(e);   
  }
  result =  m_pDPIN96CardImpArrayPtr[brdIndex]->getComparatorStatus(chanNum);  
  return result;  
}

void CSCDPIN96Type::connectPPmu (csc::SignalID sigID)    
    
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
    //csc::Site siteNum = 0;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;

    //Get group ID of the signal       
    grpID = m_pRsMap->getGroupIDBySignal(sigID);

    // Get list of resources associated with specified signal ID for 
    // all of qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::connectPPmu() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);
        }

        status = m_pDPIN96CardImpArrayPtr[brdIndex]->connectPPmu(grpID);
        if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::connectPPmu() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);
        }
    }

    resIDList.clear();
}


void CSCDPIN96Type::disconnectPPmu (csc::SignalID sigID)
    
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
    //csc::Site siteNum = 0;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;

    //Get group ID of the signal       
    grpID = m_pRsMap->getGroupIDBySignal(sigID);

    // Get list of resources associated with specified signal ID for 
    // all of qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::disconnectPPmu() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);
        }

        status = m_pDPIN96CardImpArrayPtr[brdIndex]->disconnectPPmu(grpID);
        if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::disconnectPPmu() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);
        }
    }

    resIDList.clear();
}


void CSCDPIN96Type::connectPPmuByPattern (csc::SignalID sigID)
    
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
    //csc::Site siteNum = 0;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;

    //Get group ID of the signal       
    grpID = m_pRsMap->getGroupIDBySignal(sigID);

    // Get list of resources associated with specified signal ID for 
    // all of qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::connectPPmuByPattern() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);
        }

        status = m_pDPIN96CardImpArrayPtr[brdIndex]->connectPPmuByPattern(grpID);
        if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::connectPPmuByPattern() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);
        }
    }

    resIDList.clear();
}

void CSCDPIN96Type::connectPPmuCalBus (csc::SignalID sigID)   
{
  csc::Channel chanNum = 0;
  int         brdIndex = 0;
  bool status = true;
  vector<csc::Site> *pQualSite;
  vector<csc::Site>::iterator iter;
  csc::UINT32 grpID = 0;
  csc::UINT32 siteNum;
  
  //Get group ID of the signal       
  grpID = m_pRsMap->getGroupIDBySignal(sigID);
  
  pQualSite = m_pRsMap->getQualifiedSites();
  
  // this software API. No broadcast mode support from hardware
  for( iter  = pQualSite->begin();
       iter != pQualSite->end();
       ++iter ) {
    
    siteNum = *iter;
    if( getSpecifiedSiteChanBySig(siteNum, sigID,  brdIndex, chanNum) ) {
      
      status = m_pDPIN96CardImpArrayPtr[brdIndex]->setCalBusFS_ex(grpID, pate::ForceOnSenseOn);// Close En-Ext-Force and Close En-Ext-Sense
      m_pDPIN96CardImpArrayPtr[brdIndex]->setBPCalBusRelay(true); // Close Cal Bus Relay. BI_CAL_BUS_RLY
      m_pDPIN96CardImpArrayPtr[brdIndex]->writePageDPIN96Reg(dpin96::Page_IC_0, A_IC_PE_GRP_SEL, (0x1 <<(chanNum/24)) & 0xF ); // 1 of 4 Mux (0x1<24,0x2<48,0x4<72,0x8 def). IC_PE_GRP_SEL
      if(status != true) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::connectPPmuCalBus() - Error on writing to hardware.");
        e.setFormattedMessage(e.getFormat(), " writing to the board.");
        THROW_FORMAT(e);
      }
    }
  }
}

void CSCDPIN96Type::disconnectPPmuCalBus (csc::SignalID sigID)   
{
  csc::Channel chanNum = 0;
  int         brdIndex = 0;
  bool status = true;
  vector<csc::Site> *pQualSite;
  vector<csc::Site>::iterator iter;
  csc::UINT32 grpID = 0;
  csc::UINT32 siteNum;
  
  //Get group ID of the signal       
  grpID = m_pRsMap->getGroupIDBySignal(sigID);
  
  pQualSite = m_pRsMap->getQualifiedSites();
  
  // this software API. No broadcast mode support from hardware
  for( iter  = pQualSite->begin();
       iter != pQualSite->end();
       ++iter ) {
    
    siteNum = *iter;
    if( getSpecifiedSiteChanBySig(siteNum, sigID,  brdIndex, chanNum) ) {
      
      status = m_pDPIN96CardImpArrayPtr[brdIndex]->setCalBusFS_ex(grpID, pate::ForceOffSenseOff);//Force and sense Off 
      m_pDPIN96CardImpArrayPtr[brdIndex]->setBPCalBusRelay(false); // open Cal Bus Relay. BI_CAL_BUS_RLY
      m_pDPIN96CardImpArrayPtr[brdIndex]->writePageDPIN96Reg(dpin96::Page_IC_0, A_IC_PE_GRP_SEL, 0x0 ); // IC_PE_GRP_SEL
      if(status != true) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::disconnectPPmuCalBus() - Error on writing to hardware.");
        e.setFormattedMessage(e.getFormat(), " writing to the board.");
        THROW_FORMAT(e);
      }
    }
  }
}

void CSCDPIN96Type::turnOnPPmu (csc::SignalID sigID, bool clearTightLoop)
    
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
    //csc::Site siteNum = 0;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;

    //Get group ID of the signal       
    grpID = m_pRsMap->getGroupIDBySignal(sigID);

    // Get list of resources associated with specified signal ID for 
    // all of qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::turnOnPPmu() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);
        }

        status = m_pDPIN96CardImpArrayPtr[brdIndex]->turnOnPPmu(grpID, clearTightLoop);
        if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::turnOnPPmu() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);
        }
    }

    resIDList.clear();
}    


void CSCDPIN96Type::turnOffPPmu (csc::SignalID sigID, bool setTightLoop)
    
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
    //csc::Site siteNum = 0;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;

    //Get group ID of the signal       
    grpID = m_pRsMap->getGroupIDBySignal(sigID);

    // Get list of resources associated with specified signal ID for 
    // all of qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::turnOffPPmu() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);
        }

        status = m_pDPIN96CardImpArrayPtr[brdIndex]->turnOffPPmu(grpID, setTightLoop);
        if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::turnOffPPmu() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);
        }
    }

    resIDList.clear();
}    


// Assume given signal on this functoin could be a signal group. 
// This function checks status of group on all participate resources and all the qualified sites. 
// 6/8/04 Because of Planet ATE chip current version limitation, has to check each channel
// status at the time. If found any failed channel, stop check and return FAIL status,
// otherwise, return PASS.
// 9/17 CR45561: 
void CSCDPIN96Type::getPPmuFailStatus (csc::SignalID sigID, CSCControlFlags& failstatus)
    
{
    vector<csc::ResID> resIDList;       // hold res list
    //vector<csc::Channel> failChanList;  // hold fail channel lis of one board
    //csc::SignalID elementalSigID;
      //csc::Channel failChanNum;
    //csc::UINT32 grpID;
    //csc::ResID resID;
    //int brdIndex = 0;
    //unsigned int j;
    //bool status = true;
    vector<csc::Site> *qualifiedSites;
    //vector<csc::Channel>* pChannels;
    csc::Site siteNum = 0;
    //CSCControlFlags testStatus = OFF;
    
    failstatus = PASS; // init status to PASS

    // get list of qualify site from RsMap.  
    qualifiedSites = m_pRsMap->getQualifiedSites();
    if (qualifiedSites->size() == 0) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getPPmuFailStatus() - Can't get qualified sites.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);
    } else {
        siteNum = (*qualifiedSites)[0];
    }
    getPPmuFailStatusBySite(sigID, siteNum, failstatus);

#if 0 // The following codes are obsolete , 12/19/05      

    //Get group ID of the signal       
    grpID = m_pRsMap->getGroupIDBySignal(sigID);

    // Get list of resources associated with specified signal ID for 
    // all of qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);
   
    if(m_bGonogoTestSlow == true) {
        // For list of pins associated to give signal group, get individual pin pass/fail status.
        // If any pin fails, the signal group status is fail.
        for (j = 0; j < resIDList.size(); ++j) {
            resID = resIDList[j];
            brdIndex = 0;
            status = getBrdIndexByResID(resID, brdIndex);
            if(status != true) {
                CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getPPmuFailStatus() - Can't get resource information by resource ID.");
                e.setFormattedMessage(e.getFormat());
                THROW_FORMAT(e);
            }

            for (unsigned int i = 0; i < (*qualifiedSites).size(); i++) {
                // get qualified site number.
                siteNum = (*qualifiedSites)[i];

                // Get list of channels associated w/ this sigID on this site.
                pChannels = m_pRsMap->getChannels(resID, sigID, siteNum);

                // It will return NULL if siteNum doesn't associate w/ resID.
                if(pChannels)
                {
                    status = m_pDPIN96CardImpArrayPtr[brdIndex]->getPPmuChanListFailStatus(pChannels, testStatus);
                    if(status != true) {
                        CSCErrorHardwareFailureException e("CSCDPIN96Type::getPPmuFailStatus() - Error on reading back data from the board.");
                        e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
                        THROW_FORMAT(e);
                    }
                }  
                if(testStatus == FAIL) {
                    break;
                }
            }

            if(testStatus == FAIL){
                failstatus = FAIL;
                break;
            }
        }
    }
    else {   
        // Do quick signal group pass/fail status.   
        for (unsigned int i = 0; i < resIDList.size(); ++i) {
            resID = resIDList[i];
            brdIndex = 0;
            status = getBrdIndexByResID(resID, brdIndex);
            if(status != true) {
                CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getPPmuFailStatus() - Can't get resource information by resource ID.");
                e.setFormattedMessage(e.getFormat());
                THROW_FORMAT(e);
            } 

            status = m_pDPIN96CardImpArrayPtr[brdIndex]->getPPmuFailStatus(grpID, testStatus);
            if(status != true) {
                CSCErrorHardwareFailureException e("CSCDPIN96Type::getPPmuFailStatus() - Error on writing to hardware.");
                e.setFormattedMessage(e.getFormat(), " read from the board.");
                THROW_FORMAT(e);
            }

            if(testStatus == FAIL) {
                // found fail pin, stop search
                break;
            }
        }
    
	    failstatus = testStatus;
    }

    resIDList.clear();    	    

#endif
}


// To get fail signals on Pin PMU test, only check all channels on the first qualified  
// site associated to given signal ID.
void CSCDPIN96Type::getPPmuFailSignals (csc::SignalID sigID, vector<csc::SignalID>& failSignalList )
    
{
    vector<csc::ResID> resIDList;       // hold res list associated w/ given site
    vector<csc::Channel> failChanList;  // hold fail channel lis of one board
    vector<csc::SignalID>* sigIDList; // hold list of sig id associated w/ one given channel since one channel could be assigned to multiple sig groups
    csc::SignalID elementalSigID;
    csc::Channel failChanNum;
    csc::ResID resID;
    int brdIndex = 0;
    bool status = true;
    vector<csc::Site> *qualifiedSites;
    vector<csc::Channel>* pChannels;
    csc::Site siteNum = 0;

	if(!failSignalList.empty()) {
        failSignalList.clear();
	}
    
    // get list of qualify site from RsMap.  
    qualifiedSites = m_pRsMap->getQualifiedSites();

    // get list of resId associated w/ specified sig for all qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

	// Get first qualified site number. Only check status of each channels  
	// on the first qualified site.
    if (qualifiedSites->size() == 0) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getPPmuFailSignals() - Can't get qualified sites.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);
    } else {
        siteNum = (*qualifiedSites)[0];
    }
 
	for (unsigned int i = 0; i < resIDList.size(); ++i) {
        // search resource assoceated to the site.  
        resID = resIDList[i];

		// Get list of channels associated to given sigID on this site.
        pChannels = m_pRsMap->getChannels(resID, sigID, siteNum);

        // It will return NULL if siteNum doesn't associate w/ resID.
        if(pChannels) {
            brdIndex = 0;
            status = getBrdIndexByResID(resID, brdIndex);
            if(status != true) {
                CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getPPmuFailSignals() - Can't get resource information by resource ID");
                e.setFormattedMessage(e.getFormat());
                THROW_FORMAT(e);   
			}

		    status = m_pDPIN96CardImpArrayPtr[brdIndex]->getPPmuFailChanList(pChannels, failChanList);
            if(status != true) {
                CSCErrorHardwareFailureException e("CSCDPIN96Type::getPPmuFailSignals() - Error on reading back data from the board.");
                e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
                THROW_FORMAT(e);    
            }			
		} 

        if(!failChanList.empty()) {     
		    // get elemental signal ID of each failed channel number.
            for (unsigned int j = 0; j < failChanList.size(); ++j) {
                failChanNum = failChanList[j];

			    // Get list of signal IDs (including signal groups and elemental sig ID)
                // associated w/ given channel number. One channel could be assigned to multiple
                // sig groups but only one elemental signal ID associated w/ one channel.
                sigIDList = m_pRsMap->getSignals(resID, failChanNum, siteNum);
                        
                // It is set to 0 if association is not found. Ignore it. 
                if(sigIDList) {
                    // Always the first element of vector is elemental signal ID
                    elementalSigID = (*sigIDList)[0];

                    failSignalList.push_back(elementalSigID);
                }
            }
        }      

        if(!failChanList.empty()) {
            failChanList.clear();
        }
	
    }

    /*
	if(!failChanList.empty()) {     
		// get elemental signal ID of each failed channel number.
        for (int j = 0; j < failChanList.size(); ++j) {
            failChanNum = failChanList[j];

			// Get list of signal IDs (including signal groups and elemental sig ID)
            // associated w/ given channel number. One channel could be assigned to multiple
            // sig groups but only one elemental signal ID associated w/ one channel.
            sigIDList = m_pRsMap->getSignals(resID, failChanNum, siteNum);
                        
            // It is set to 0 if association is not found. Ignore it. 
            if(sigIDList) {
                // Always the first element of vector is elemental signal ID
                elementalSigID = (*sigIDList)[0];

                failSignalList.push_back(elementalSigID);
            }
        }      
	}
    */

    resIDList.clear();
 
	failChanList.clear();

}


void CSCDPIN96Type::getPPmuFailSites (csc::SignalID sigID, std::vector<csc::Site>& failSiteList )
    
{

    vector<csc::Site> *qualifiedSites;
    csc::Site siteNum = 0;
    int brdIndex = 0;
    bool status = true;
      //csc::UINT32 grpID = 0;
    vector<csc::ResID> resIDList;
    csc::ResID  resID = 0;
    vector<csc::Channel>* pChannels;
	CSCControlFlags testStatus = OFF;
    

    if(!failSiteList.empty()) {
	    failSiteList.clear();
	}

	// get list of qualify site from RsMap.  
    qualifiedSites = m_pRsMap->getQualifiedSites();

    // get list of resId associated w/ specified sig for all qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int i = 0; i < (*qualifiedSites).size(); i++) {
        // get qualified site number.
        siteNum = (*qualifiedSites)[i];

        for (unsigned int j = 0; j < resIDList.size(); ++j) {
            resID = resIDList[j];

            brdIndex = 0;
            status = getBrdIndexByResID(resID, brdIndex);
            if(status != true) {
                CSCErrorServicesInvalidResInfoException e("DPIN96Type::getPPmuFailSites() - Can't get resource information by resource ID");
                e.setFormattedMessage(e.getFormat());
                THROW_FORMAT(e);   
            }

            // Get list of channels associated w/ this sigID on this site on this brd.
            pChannels = m_pRsMap->getChannels(resID, sigID, siteNum);

            // It will return NULL if siteNum doesn't associate w/ resID.
			// Check status of channel list on each site of a resource.
            if(pChannels)
            {
                testStatus = OFF;
                status = m_pDPIN96CardImpArrayPtr[brdIndex]->getPPmuChanListFailStatus(pChannels, testStatus);
                if(status != true) {
                    CSCErrorHardwareFailureException e("DPIN96Type::getPPmuFailSites() - Error on reading back data from the board.");
                    e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
                    THROW_FORMAT(e);    
                }
            }  

            if(testStatus == FAIL) {
                // Any channel of one site is failed, that site fails. stop search on other brd
                failSiteList.push_back(siteNum);
                break;
            }
		}
    }
    
    resIDList.clear();
}


void CSCDPIN96Type::getPPmuFailStatusBySite (csc::SignalID sigID, 
											 csc::Site siteNum, 
											 CSCControlFlags& failStatus )
    
{

//vector<csc::Site> *qualifiedSites;
    int brdIndex = 0;
    bool status = true;
      //csc::UINT32 grpID = 0;
    vector<csc::ResID> resIDList;
    csc::ResID  resID = 0;
    vector<csc::Channel>* pChannels;
	CSCControlFlags testStatus = OFF;
    
    failStatus = PASS; // init status

	// Check if given site is a qualified site
    // if error on siQualifiedSite(), it will throw exception.
    // No need to catch here, but RTOM will catch and re-throw it.
    status = m_pRsMap->isQualifiedSite(siteNum);
    if(!status) {
        // error since it is not a qualified site
        CSCErrorNotAQualifiedSiteException e("CSCDPIN96Type::getPPmuFailStatusBySite() - Not a valid qualified site.");
        e.setFormattedMessage(e.getFormat(), siteNum);
        THROW_FORMAT(e); 
    }
    
    // get list of resId associated w/ specified sig for all qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);
   
    for (unsigned int j = 0; j < resIDList.size(); ++j) {
        resID = resIDList[j];

        // Get list of channels associated w/ this sigID on this site on the resource.
        pChannels = m_pRsMap->getChannels(resID, sigID, siteNum);

        // It will return NULL if siteNum doesn't associate w/ resID.
	    if(pChannels) {
            
			// found the resource assosiated to given site.
			brdIndex = 0;
            status = getBrdIndexByResID(resID, brdIndex);
            if(status != true) {
                CSCErrorServicesInvalidResInfoException e("DPIN96Type::getPPmuFailStatusBySite() - Can't get resource information by resource ID");
                e.setFormattedMessage(e.getFormat());
                THROW_FORMAT(e);   
			}

            testStatus = OFF;
            status = m_pDPIN96CardImpArrayPtr[brdIndex]->getPPmuChanListFailStatus(pChannels, testStatus);
            if(status != true) {
                CSCErrorHardwareFailureException e("DPIN96Type::getPPmuFailStatusBySite() - Error on reading back data from the board.");
                e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
                THROW_FORMAT(e);    
            }
		}

        if(testStatus == FAIL) {
            // the site is fail. Stop checking.
            failStatus = FAIL;
			break;
        }
    }
    
    resIDList.clear();
}


void CSCDPIN96Type::setVIH(csc::SignalID sigID, 
                            const double range, 
                            const double vih)
    
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
      //csc::Site siteNum = 0;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;
      //double minValue = 0.0;
      //double maxValue = 0.0;
      //pate::VRangeSelect rngEnum = pate::VRangeSelect_Unknown;

    /*
    // Check valid voltage range. For DPIN96,  8.0v and 16v are supported.    
    status = validateVRange(range, rngEnum);
    if(status != true) {
        CSCErrorServicesInvalidVRngException e("CSCDPIN96Type::setVIH() - Invalid voltage range.");
        e.setFormattedMessage(e.getFormat(), range);
        THROW_FORMAT(e);
    }
    
    // Check if voltage value is within valid range.
    status = validateVoltValue(vih, rngEnum, minValue, maxValue);
    if(status != true) {
        CSCErrorServicesVOutOfRngException e("CSCDPIN96Type::setVIH() - Value is out of defined voltage range.");
        e.setFormattedMessage(e.getFormat(), vih, minValue, maxValue);
        THROW_FORMAT(e);
    }
    */


    // Do validation check.
    // Check valid voltage range. For DPIN96 Driver/ Comparator, only 8.0 volt range available.
    if((range >= (pate::VRange_VR1_Val + pate::Data_Tolerence)) || 
       (range <= (pate::VRange_VR1_Val - pate::Data_Tolerence))) {

        CSCErrorServicesInvalidVRngException e("CSCDPIN96Type::setVIH() - Invalid voltage range.");
        e.setFormattedMessage(e.getFormat(), range);
        THROW_FORMAT(e);
    }

    // Check if voltage value is within valid range. 
    // DPIN96 is only supported from -1.0v to 6.0v.    
    if((vih <= (pate::VRange_VR1_Min - pate::Data_Tolerence)) || 
       (vih >= (pate::VRange_VR1_DRCMP_Max + pate::Data_Tolerence))) {
        CSCErrorServicesVOutOfRngException e("CSCDPIN96Type::setVIH() - Value is out of defined voltage range from -1.0 v to 6.0 v.");
        e.setFormattedMessage(e.getFormat(), vih, -1.0, 6.0);
        THROW_FORMAT(e);   
    }

    //Get group ID of the signal       
    grpID = m_pRsMap->getGroupIDBySignal(sigID);

    // Get list of resources associated with specified signal ID for 
    // all of qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setVIH() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);               
        }        

        status = m_pDPIN96CardImpArrayPtr[brdIndex]->setVIH(grpID, range, vih);
        if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::setVIH() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);    
        }
    }    
    resIDList.clear();
}



void CSCDPIN96Type::getVIH (csc::SignalID sigID, double &vih)
     
{
    csc::Channel chanNum = 0;
    //vector<csc::Site> *qualifiedSites;
    //csc::Site siteNum = 0;
    int brdIndex = 0;
    bool status = true;
    double value = 0.0;
   
    // get list of qualify site from RsMap.  
    //qualifiedSites = m_pRsMap->getQualifiedSites();

    // For retrieving the data, the data for all the channels of specified signal id 
    // must be the same. So, use the first site number.
    //siteNum = (*qualifiedSites)[0];

    status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if(status != true) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getVIH() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }
  
    status = m_pDPIN96CardImpArrayPtr[brdIndex]->getVIH(chanNum, value);
    if(status != true) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getVIH() - Error on reading back data from the board.");
        e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
        THROW_FORMAT(e);    
    }
    
    vih = value;
}


void CSCDPIN96Type::setVIL(csc::SignalID sigID, const double range, const double vil)
    
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
      //csc::Site siteNum = 0;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;
      //pate::VRangeSelect rngEnum = pate::VRangeSelect_Unknown;
      //double minValue = 0.0;
      //double maxValue = 0.0;

    /*
    // Check valid voltage range. For DPIN96,  8.0v and 16v are supported.    
    status = validateVRange(range, rngEnum);
    if(status != true) {
        CSCErrorServicesInvalidVRngException e("CSCDPIN96Type::setVIL() - Invalid voltage range.");
        e.setFormattedMessage(e.getFormat(), range);
        THROW_FORMAT(e);
    }
    
    // Check if voltage value is within valid range.
    status = validateVoltValue(vil, rngEnum, minValue, maxValue);
    if(status != true) {
        CSCErrorServicesVOutOfRngException e("CSCDPIN96Type::setVIL() - Value is out of defined voltage range.");
        e.setFormattedMessage(e.getFormat(), vil, minValue, maxValue);
        THROW_FORMAT(e);
    }
    */

    // Do validation check.
    // Check valid voltage range. For DPIN96, only 8.0 volt range is supported for PE dr/cmp.
    if((range >= (pate::VRange_VR1_Val + pate::Data_Tolerence)) || 
       (range <= (pate::VRange_VR1_Val - pate::Data_Tolerence))) {
        CSCErrorServicesInvalidVRngException e("CSCDPIN96Type::setVIL() - Invalid voltage range.");
        e.setFormattedMessage(e.getFormat(), range);
        THROW_FORMAT(e);        
    }

    // Check if voltage value is within valid range. DPIN96 only supports 8.0 v range
    // from -1.0v to +6.0v for driver/ comparator
    if((vil <= (pate::VRange_VR1_Min - pate::Data_Tolerence)) || 
       (vil >= (pate::VRange_VR1_DRCMP_Max + pate::Data_Tolerence))) {
        CSCErrorServicesVOutOfRngException e("CSCDPIN96Type::setVIL() - Value is out of defined voltage range.");
        e.setFormattedMessage(e.getFormat(), vil, -1.0, 6.0);
        THROW_FORMAT(e);      
    }


    //Get group ID of the signal       
    grpID = m_pRsMap->getGroupIDBySignal(sigID);

    // Get list of resources associated with specified signal ID for 
    // all of qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setVIL() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);               
        }        

        status = m_pDPIN96CardImpArrayPtr[brdIndex]->setVIL(grpID, range, vil);
        if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::setVIL() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);    
        }

    }
    resIDList.clear();
}


void CSCDPIN96Type::getVIL (csc::SignalID sigID, double &vil)
    
{
    csc::Channel chanNum = 0;
    //vector<csc::Site> *qualifiedSites;
    //csc::Site siteNum = 0;
    int brdIndex = 0;
    bool status = true;
    double value = 0.0;
   
    // get list of qualify site from RsMap.  
    //qualifiedSites = m_pRsMap->getQualifiedSites();

    // For retrieving the data, the data for all the channels of specified signal id 
    // must be the same. So, use the first site number.
    //siteNum = (*qualifiedSites)[0];

    status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if(status != true) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getVIL() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }
  
    status = m_pDPIN96CardImpArrayPtr[brdIndex]->getVIL(chanNum, value);
    if(status != true) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getVIL() - Error on reading back data from the board.");
        e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
        THROW_FORMAT(e);
    }
        
    vil = value;
    
}
 

void CSCDPIN96Type::setVOH(csc::SignalID sigID, const double range, const double voh)
    
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
      //csc::Site siteNum = 0;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;
      //pate::VRangeSelect rngEnum = pate::VRangeSelect_Unknown;
      //double minValue = 0.0;
      //double maxValue = 0.0;

    /*
    // Check valid voltage range. For DPIN96,  8.0v and 16v are supported.    
    status = validateVRange(range, rngEnum);
    if(status != true) {
        CSCErrorServicesInvalidVRngException e("CSCDPIN96Type::setVOH() - Invalid voltage range.");
        e.setFormattedMessage(e.getFormat(), range);
        THROW_FORMAT(e);
    }
    
    // Check if voltage value is within valid range.
    status = validateVoltValue(voh, rngEnum, minValue, maxValue);
    if(status != true) {
        CSCErrorServicesVOutOfRngException e("CSCDPIN96Type::setVOH() - Value is out of defined voltage range.");
        e.setFormattedMessage(e.getFormat(), voh, minValue, maxValue);
        THROW_FORMAT(e);
    }
    */

    // Do validation check.
    // Check valid voltage range. For DPIN96, only 8.0 volt range available.
    if((range >= (pate::VRange_VR1_Val + pate::Data_Tolerence)) || 
       (range <= (pate::VRange_VR1_Val - pate::Data_Tolerence))) {
        CSCErrorServicesInvalidVRngException e("CSCDPIN96Type::setVOH() - Invalid voltage range.");
        e.setFormattedMessage(e.getFormat(), range);
        THROW_FORMAT(e);
    }

    // Check if voltage value is within valid range. DPIN96 only supports 8.0 v range
    // range from -1.0v to +6.0v
    if((voh <= (pate::VRange_VR1_Min - pate::Data_Tolerence)) || 
       (voh >= (pate::VRange_VR1_DRCMP_Max + pate::Data_Tolerence))) {
        CSCErrorServicesVOutOfRngException e("CSCDPIN96Type::setVOH() - Value is out of defined voltage range.");
        e.setFormattedMessage(e.getFormat(), voh, -1.0, 6.0);
        THROW_FORMAT(e);   
   
    }

    //Get group ID of the signal       
    grpID = m_pRsMap->getGroupIDBySignal(sigID);

    // Get list of resources associated with specified signal ID for 
    // all of qualified sites. List of returned resources must be qualified site.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setVOH() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);               
        }
       
        status = m_pDPIN96CardImpArrayPtr[brdIndex]->setVOH(grpID, range, voh);
        if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::setVOH() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);    
        }
    }
    resIDList.clear();
}


void CSCDPIN96Type::getVOH (csc::SignalID sigID, double &voh)
    
{
    csc::Channel chanNum = 0;
    //vector<csc::Site> *qualifiedSites;
    //csc::Site siteNum = 0;
    int brdIndex = 0;
    bool status = true;
    double value = 0.0;
   
    // get list of qualify site from RsMap.  
    //qualifiedSites = m_pRsMap->getQualifiedSites();

    // For retrieving the data, the data for all the channels of specified signal id 
    // must be the same. So, use the first site number.
    //siteNum = (*qualifiedSites)[0];

    status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if(status != true) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getVOH() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);
    }
  
    status = m_pDPIN96CardImpArrayPtr[brdIndex]->getVOH(chanNum, value);
    if(status != true) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getVOH() - Error on reading back data from the board.");
        e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
        THROW_FORMAT(e);
    }

    voh = value;
    
}


void CSCDPIN96Type::setVOL(csc::SignalID sigID, const double range, const double vol)
    
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
      //csc::Site siteNum = 0;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;
      //pate::VRangeSelect rngEnum = pate::VRangeSelect_Unknown;
      //double minValue = 0.0;
      //double maxValue = 0.0;

    /*
    // Check valid voltage range. For DPIN96,  8.0v and 16v are supported.    
    status = validateVRange(range, rngEnum);
    if(status != true) {
        CSCErrorServicesInvalidVRngException e("CSCDPIN96Type::setVOL() - Invalid voltage range.");
        e.setFormattedMessage(e.getFormat(), range);
        THROW_FORMAT(e);
    }
    
    // Check if voltage value is within valid range.
    status = validateVoltValue(vol, rngEnum, minValue, maxValue);
    if(status != true) {
        CSCErrorServicesVOutOfRngException e("CSCDPIN96Type::setVOL() - Value is out of defined voltage range.");
        e.setFormattedMessage(e.getFormat(), vol, minValue, maxValue);
        THROW_FORMAT(e);
    }
    */

    // Do validation check.
    // Check valid voltage range. For DPIN96, only 8.0 volt range available.
    if((range >= (pate::VRange_VR1_Val + pate::Data_Tolerence)) || 
       (range <= (pate::VRange_VR1_Val - pate::Data_Tolerence))) {
        CSCErrorServicesInvalidVRngException e("CSCDPIN96Type::setVOL() - Invalid voltage range.");
        e.setFormattedMessage(e.getFormat(), range);
        THROW_FORMAT(e);
    }

    // Check if voltage value is within valid range. DPIN96 only supports 8.0 v range
    // which is from -1.0v to +6.0v
    if((vol <= (pate::VRange_VR1_Min - pate::Data_Tolerence)) || 
       (vol >= (pate::VRange_VR1_DRCMP_Max + pate::Data_Tolerence))) {
        CSCErrorServicesVOutOfRngException e("CSCDPIN96Type::setVOL() - Value is out of defined voltage range.");
        e.setFormattedMessage(e.getFormat(), vol, -1.0, 6.0);
        THROW_FORMAT(e);      
    }

    //Get group ID of the signal       
    grpID = m_pRsMap->getGroupIDBySignal(sigID);

    // Get list of resources associated with specified signal ID for 
    // all of qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setVOL() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);               
        
        }        

        status = m_pDPIN96CardImpArrayPtr[brdIndex]->setVOL(grpID, range, vol);
        if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::setVOL() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);    
        }
    }
    resIDList.clear();
}


void CSCDPIN96Type::getVOL (csc::SignalID sigID, double &vol)
    
{
    csc::Channel chanNum = 0;
    //vector<csc::Site> *qualifiedSites;
    //csc::Site siteNum = 0;
    int brdIndex = 0;
    bool status = true;
    double value = 0.0;
   
    // get list of qualify site from RsMap.  
    //qualifiedSites = m_pRsMap->getQualifiedSites();

    // For retrieving the data, the data for all the channels of specified signal id 
    // must be the same. So, use the first site number.
    //siteNum = (*qualifiedSites)[0];

    status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if(status != true) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getVOL() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);
    }
  
    status = m_pDPIN96CardImpArrayPtr[brdIndex]->getVOL(chanNum, value);
    if(status != true) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getVOL() - Error on reading back data from the board.");
        e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
        THROW_FORMAT(e);
    }

    vol = value;
}


void CSCDPIN96Type::setVForce(csc::SignalID sigID, const double range, const double vForce)
    
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
      //csc::Site siteNum = 0;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;
    pate::VRangeSelect rngEnum = pate::VRangeSelect_Unknown;
    double minValue = 0.0;
    double maxValue = 0.0;

    // Check valid voltage range. For DPIN96,  8.0v and 16v are supported.    
    status = validateVRange(range, rngEnum);
    if(status != true) {
        CSCErrorServicesInvalidVRngException e("CSCDPIN96Type::setVForce() - Invalid voltage range.");
        e.setFormattedMessage(e.getFormat(), range);
        THROW_FORMAT(e);
    }
    
    // Check if voltage value is within valid range.
    status = validateVoltValue(vForce, rngEnum, minValue, maxValue);
    if(status != true) {
        CSCErrorServicesVOutOfRngException e("CSCDPIN96Type::setVForce() - Value is out of defined voltage range.");
        e.setFormattedMessage(e.getFormat(), vForce, minValue, maxValue);
        THROW_FORMAT(e);
    }


    //Get group ID of the signal       
    grpID = m_pRsMap->getGroupIDBySignal(sigID);

    // Get list of resources associated with specified signal ID for 
    // all of qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setVForce() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);               
        }        

        status = m_pDPIN96CardImpArrayPtr[brdIndex]->setVForce(grpID, range, vForce);
        if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::setVForce() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);    
        }
    }

    resIDList.clear();
}


void CSCDPIN96Type::getVForce (csc::SignalID sigID, double &vForce)
    
{
    csc::Channel chanNum = 0;
    //vector<csc::Site> *qualifiedSites;
    //csc::Site siteNum = 0;
    int brdIndex = 0;
    bool status = true;
    double value = 0.0;
   
    // get list of qualify site from RsMap.  
    //qualifiedSites = m_pRsMap->getQualifiedSites();

    // For retrieving the data, the data for all the channels of specified signal id 
    // must be the same. So, use the first site number.
    //siteNum = (*qualifiedSites)[0];

    status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if(status != true) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getVForce() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);
    }
  
    status = m_pDPIN96CardImpArrayPtr[brdIndex]->getVForce(chanNum, value);
    if(status != true) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getVForce() - Error on reading back data from the board.");
        e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
        THROW_FORMAT(e);
    }
    
    vForce = value;
}


void CSCDPIN96Type::setIForce(csc::SignalID sigID, const double range, const double iForce)
{
    vector<csc::ResID> resIDList;
    int brdIndex = 0;
    bool status = true;

    // Check valid current ranges
    status = validateIRange(range);
    if(status != true) {
        CSCErrorServicesInvalidIRngException e("CSCDPIN96Type::setIForce() - Invalid current range.");
        e.setFormattedMessage(e.getFormat(), range);
        THROW_FORMAT(e);             
    }

    // Check if current value is within valid range. 
    if((iForce <= (-range - pate::Data_Tolerence)) || 
       (iForce >= (range + pate::Data_Tolerence))) {
        CSCErrorServicesIOutOfRngException e("CSCDPIN96Type::setIForce() - Current value is out of defined current range.");
        e.setFormattedMessage(e.getFormat(), iForce, range);
        THROW_FORMAT(e);   
    }

    // Get list of resources associated with specified signal ID for 
    // all of qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int j = 0; j < resIDList.size(); ++j) {
	csc::ResID resID = resIDList[j];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setIForce() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);
        }

	status = m_pDPIN96CardImpArrayPtr[brdIndex]->setPPmuIForce( sigID, resID, range, iForce);
	if(status != true) {
	    CSCErrorHardwareFailureException e("CSCDPIN96Type::setIForce() - Error on writing to hardware.");
	    e.setFormattedMessage(e.getFormat(), " writing to the board.");
	    THROW_FORMAT(e);
	}
    }

    resIDList.clear();
}


void CSCDPIN96Type::getIForce (csc::SignalID sigID, double &iForce)
    
{
    csc::Channel chanNum = 0;
    //vector<csc::Site> *qualifiedSites;
    //csc::Site siteNum = 0;
    int brdIndex = 0;
    bool status = true;
    double value = 0.0;
   
    // get list of qualify site from RsMap.  
    //qualifiedSites = m_pRsMap->getQualifiedSites();

    // For retrieving the data, the data for all the channels of specified signal id 
    // must be the same. So, use the first site number.
    //siteNum = (*qualifiedSites)[0];

    status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if(status != true) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getIForce() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);
    }
  
    status = m_pDPIN96CardImpArrayPtr[brdIndex]->getIForce(chanNum, value);
    if(status != true) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getIForce() - Error on reading back data from the board.");
        e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
        THROW_FORMAT(e);
    }
    
    iForce = value;
}


void CSCDPIN96Type::setVClampHi(csc::SignalID sigID, const double range, const double vClampHi)
    
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
      //csc::Site siteNum = 0;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;
    pate::VRangeSelect rngEnum = pate::VRangeSelect_Unknown;
    double minValue = 0.0;
    double maxValue = 0.0;

    // Check valid voltage range. For DPIN96,  8.0v and 16v are supported.    
    status = validateVRange(range, rngEnum);
    if(status != true) {
        CSCErrorServicesInvalidVRngException e("CSCDPIN96Type::setVClampHi() - Invalid voltage range.");
        e.setFormattedMessage(e.getFormat(), range);
        THROW_FORMAT(e);
    }
    
    // Check if voltage value is within valid range.
    status = validateVoltValue(vClampHi, rngEnum, minValue, maxValue);
    if(status != true) {
        CSCErrorServicesVOutOfRngException e("CSCDPIN96Type::setVClampHi() - Value is out of defined voltage range.");
        e.setFormattedMessage(e.getFormat(), vClampHi, minValue, maxValue);
        THROW_FORMAT(e);
    }

    //Get group ID of the signal       
    grpID = m_pRsMap->getGroupIDBySignal(sigID);

    // Get list of resources associated with specified signal ID for 
    // all of qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setVClampHi() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);               
        }        

        status = m_pDPIN96CardImpArrayPtr[brdIndex]->setVClampHi(grpID, range, vClampHi);
        if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::setVClampHi() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);    
        }
    }

    resIDList.clear();
}


void CSCDPIN96Type::getVClampHi (csc::SignalID sigID, double &vClampHi)
    
{
    csc::Channel chanNum = 0;
    //vector<csc::Site> *qualifiedSites;
    //csc::Site siteNum = 0;
    int brdIndex = 0;
    bool status = true;
    double value = 0.0;
   
    // get list of qualify site from RsMap.  
    //qualifiedSites = m_pRsMap->getQualifiedSites();

    // For retrieving the data, the data for all the channels of specified signal id 
    // must be the same. So, use the first site number.
    //siteNum = (*qualifiedSites)[0];

    status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if(status != true) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getVClampHi() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);
    }
  
    status = m_pDPIN96CardImpArrayPtr[brdIndex]->getVClampHi(chanNum, value);
    if(status != true) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getVClampHi() - Error on reading back data from the board.");
        e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
        THROW_FORMAT(e);
    }
    
    vClampHi = value;    

}


void CSCDPIN96Type::setVClampLo(csc::SignalID sigID, const double range, const double vClampLo)
    
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
      //csc::Site siteNum = 0;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;
    pate::VRangeSelect rngEnum = pate::VRangeSelect_Unknown;
    double minValue = 0.0;
    double maxValue = 0.0;

    // Check valid voltage range. For DPIN96,  8.0v and 16v are supported.    
    status = validateVRange(range, rngEnum);
    if(status != true) {
        CSCErrorServicesInvalidVRngException e("CSCDPIN96Type::setVClampLo() - Invalid voltage range.");
        e.setFormattedMessage(e.getFormat(), range);
        THROW_FORMAT(e);
    }
    
    // Check if voltage value is within valid range.
    status = validateVoltValue(vClampLo, rngEnum, minValue, maxValue);
    if(status != true) {
        CSCErrorServicesVOutOfRngException e("CSCDPIN96Type::setVClampLo() - Value is out of defined voltage range.");
        e.setFormattedMessage(e.getFormat(), vClampLo, minValue, maxValue);
        THROW_FORMAT(e);
    }

    //Get group ID of the signal       
    grpID = m_pRsMap->getGroupIDBySignal(sigID);

    // Get list of resources associated with specified signal ID for 
    // all of qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setVClampLo() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);               
        }        

        status = m_pDPIN96CardImpArrayPtr[brdIndex]->setVClampLo(grpID, range, vClampLo);
        if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::setVClampLo() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);    
        }
    }    

    resIDList.clear();
}


void CSCDPIN96Type::getVClampLo (csc::SignalID sigID, double &vClampLo)
    
{
    csc::Channel chanNum = 0;
    //vector<csc::Site> *qualifiedSites;
    //csc::Site siteNum = 0;
    int brdIndex = 0;
    bool status = true;
    double value = 0.0;
   
    // get list of qualify site from RsMap.  
    //qualifiedSites = m_pRsMap->getQualifiedSites();

    // For retrieving the data, the data for all the channels of specified signal id 
    // must be the same. So, use the first site number.
    //siteNum = (*qualifiedSites)[0];

    status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if(status != true) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getVClampLo() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);
    }
  
    status = m_pDPIN96CardImpArrayPtr[brdIndex]->getVClampLo(chanNum, value);
    if(status != true) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getVClampLo() - Error on reading back data from the board.");
        e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
        THROW_FORMAT(e);
    }
    
    vClampLo = value;        
}

void CSCDPIN96Type::setForceHi (csc::SignalID sigID)
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
      //csc::Site siteNum = 0;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;

    //Get group ID of the signal       
    grpID = m_pRsMap->getGroupIDBySignal(sigID);

    // Get list of resources associated with specified signal ID for 
    // all of qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setForceHi() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);
        }        
        status = m_pDPIN96CardImpArrayPtr[brdIndex]->setForceHi(grpID);
        if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::setForceHi() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);
        }
    }

    resIDList.clear();
}


void CSCDPIN96Type::setForceLo (csc::SignalID sigID)
    
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
      //csc::Site siteNum = 0;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;

    //Get group ID of the signal       
    grpID = m_pRsMap->getGroupIDBySignal(sigID);

    // Get list of resources associated with specified signal ID for 
    // all of qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setForceLo() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);
        }        

        status = m_pDPIN96CardImpArrayPtr[brdIndex]->setForceLo(grpID);
        if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::setForceLo() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);
        }

    }

    resIDList.clear();

}


void CSCDPIN96Type::setForceOff (csc::SignalID sigID)
    
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;

    //Get group ID of the signal       
    grpID = m_pRsMap->getGroupIDBySignal(sigID);

    // Get list of resources associated with specified signal ID for 
    // all of qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setForceOff() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);
        }        

        status = m_pDPIN96CardImpArrayPtr[brdIndex]->setForceOff(grpID);
        if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::setForceOff() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);
        }

    }

    resIDList.clear();

}


void CSCDPIN96Type::setForcePattern (csc::SignalID sigID)
    
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
      //csc::Site siteNum = 0;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;

    //Get group ID of the signal       
    grpID = m_pRsMap->getGroupIDBySignal(sigID);

    // Get list of resources associated with specified signal ID for 
    // all of qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setForcePattern() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);
        }        

        status = m_pDPIN96CardImpArrayPtr[brdIndex]->setForcePattern(grpID);
        if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::setForcePattern() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);
        }
    }

    resIDList.clear();
}

void CSCDPIN96Type::setForceHold (csc::SignalID sigID)
    
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;

    //Get group ID of the signal       
    grpID = m_pRsMap->getGroupIDBySignal(sigID);

    // Get list of resources associated with specified signal ID for 
    // all of qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setForceHold() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);
        }        

        status = m_pDPIN96CardImpArrayPtr[brdIndex]->setForceHold(grpID);
        if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::setForceHold() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);
        }
    }
    resIDList.clear();
}

void CSCDPIN96Type::getForce (csc::SignalID sigID, CSCVForceMode &state)
    
{    
    csc::Channel chanNum = 0;
    int brdIndex = 0;
    bool status = true;
    CSCVForceMode mode;    

    // Use first site channel to read back data. Assume given signal is an elemental signal.    
    status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if(status != true) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getForce() - Can't get resource information by signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }
  
    status = m_pDPIN96CardImpArrayPtr[brdIndex]->getForce(chanNum, mode);
    if(status != true) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getForce() - Error on reading back data from the board.");
        e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
        THROW_FORMAT(e);    
    }
    
    state = mode; 


/*
    // For this API, requires to check all individual channels participate w/ sigID. 
    // It will return 'Mixed' if different on these channels.

    // get list of qualify site from RsMap.  
    qualifiedSites = m_pRsMap->getQualifiedSites();

    // get list of resId associated w/ specified sig for all qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (int j = 0; j < resIDList.size(); ++j) {
        resID = resIDList[j];

        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getForce() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);
        }

        for (int i = 0; i < (*qualifiedSites).size(); i++) {
            // get qualified site number.
            siteNum = (*qualifiedSites)[i];

            // Get list of channels associated w/ this sigID on this site.
            pChannels = m_pRsMap->getChannels(resID, sigID, siteNum);

            // It will return NULL if siteNum doesn't associate w/ resID.
            if(pChannels)
            {
                status = m_pDPIN96CardImpArrayPtr[brdIndex]->getForce(pChannels, vState);
                if(status != true) {
                    CSCErrorHardwareFailureException e("CSCDPIN96Type::getForce() - Error on reading back data from the board.");
                    e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
                    THROW_FORMAT(e);
                }
            }  

            // returned if mode is 'Mixed'
            if(vState == FORCE_MIXED) {
                state = FORCE_MIXED;
                return;            
            }

            if(isFirst == true) {
                previousOne = vState;
                isFirst = false;
                continue;
            }

            // Check if force mode on pins of current board is the same as previous one.
            // If it is not, return 'MIXED'
            if(vState != previousOne) {
                state = FORCE_MIXED;
                return;            
            }
            previousOne = vState;
        }
    }
    state = vState;

    resIDList.clear();
*/

}



void CSCDPIN96Type::getDriveVRange (csc::SignalID sigID, double &range)
    
{ 
    csc::Channel chanNum = 0;
    //vector<csc::Site> *qualifiedSites;
    //csc::Site siteNum = 0;
    int brdIndex = 0;
    bool status = true;
    double value = 0.0;
   
    // get list of qualify site from RsMap.  
    //qualifiedSites = m_pRsMap->getQualifiedSites();

    // For retrieving the data, the data for all the channels of specified signal id 
    // must be the same. So, use the first site number.
    //siteNum = (*qualifiedSites)[0];

    status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if(status != true) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getDriveVRange() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);
    }
  
    status = m_pDPIN96CardImpArrayPtr[brdIndex]->getDriveVRange(chanNum, value);
    if(status != true) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getDriveVRange() - Error on reading back data from the board.");
        e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
        THROW_FORMAT(e);
    }    
    range = value; 
}


void CSCDPIN96Type::getCompareVRange (csc::SignalID sigID, double &range)
    
{ 
    csc::Channel chanNum = 0;
    //vector<csc::Site> *qualifiedSites;
    //csc::Site siteNum = 0;
    int brdIndex = 0;
    bool status = true;
    double value = 0.0;
   
    // get list of qualify site from RsMap.  
    //qualifiedSites = m_pRsMap->getQualifiedSites();

    // For retrieving the data, the data for all the channels of specified signal id 
    // must be the same. So, use the first site number.
    //siteNum = (*qualifiedSites)[0];

    status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if(status != true) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getCompareVRange() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);
    }
  
    status = m_pDPIN96CardImpArrayPtr[brdIndex]->getCompareVRange(chanNum, value);
    if(status != true) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getCompareVRange() - Error on reading back data from the board.");
        e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
        THROW_FORMAT(e);
    }    
    range = value; 
}


void CSCDPIN96Type::getForceClampVRange (csc::SignalID sigID, double &range)
    
{ 
    csc::Channel chanNum = 0;
    //vector<csc::Site> *qualifiedSites;
    //csc::Site siteNum = 0;
    int brdIndex = 0;
    bool status = true;
    double value = 0.0;
   
    // get list of qualify site from RsMap.  
    //qualifiedSites = m_pRsMap->getQualifiedSites();

    // For retrieving the data, the data for all the channels of specified signal id 
    // must be the same. So, use the first site number.
    //siteNum = (*qualifiedSites)[0];

    status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if(status != true) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getForceClampVRange() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);
    }
  
    status = m_pDPIN96CardImpArrayPtr[brdIndex]->getForceClampVRange(chanNum, value);
    if(status != true) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getForceClampVRange() - Error on reading back data from the board.");
        e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
        THROW_FORMAT(e);
    }    
    range = value; 
}


void CSCDPIN96Type::setApplyCalWithPpmuRangeChange( bool state, bool setToMidrange )
{
    vector<int>::const_iterator index;

    for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end();
     ++index ){
	m_pDPIN96CardImpArrayPtr[*index]->setApplyCalWithPpmuRangeChange ( state, setToMidrange );
    }
}

void CSCDPIN96Type::getPPmuLimitVRange (csc::SignalID sigID, double &range)
    
{ 
    csc::Channel chanNum = 0;
    //vector<csc::Site> *qualifiedSites;
    //csc::Site siteNum = 0;
    int brdIndex = 0;
    bool status = true;
    double value = 0.0;
   
    // get list of qualify site from RsMap.  
    //qualifiedSites = m_pRsMap->getQualifiedSites();

    // For retrieving the data, the data for all the channels of specified signal id 
    // must be the same. So, use the first site number.
    //siteNum = (*qualifiedSites)[0];

    status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if(status != true) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getPPmuLimitVRange() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }
  
    status = m_pDPIN96CardImpArrayPtr[brdIndex]->getPPmuLimitVRange(chanNum, value);
    if(status != true) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getPPmuLimitVRange() - Error on reading back data from the board.");
        e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
        THROW_FORMAT(e);
    }    
    
    range = value; 
}


bool CSCDPIN96Type::validateIRange(double rangeval) 
{
    // check valid range.
    // Current ranges: 2uA, 8uA, 32uA, 128uA, 512uA, 2mA, 8mA, 32mA 
	if(((pate::IRange_IR0_Val - pate::Data_Tolerence) <= rangeval ) && 
       (rangeval <= (pate::IRange_IR0_Val + pate::Data_Tolerence))) {
        // IR0 2.0uA range
        return true;
    }
	else if(((pate::IRange_IR1_Val - pate::Data_Tolerence) <= rangeval ) && 
            (rangeval <= (pate::IRange_IR1_Val + pate::Data_Tolerence))) {
        // IR1 8.0uA range
        return true;
    }
	else if(((pate::IRange_IR2_Val - pate::Data_Tolerence) <= rangeval ) && 
            (rangeval <= (pate::IRange_IR2_Val + pate::Data_Tolerence))) {
        // IR2 32.0uA range
        return true;
    }
	else if(((pate::IRange_IR3_Val - pate::Data_Tolerence) <= rangeval ) && 
            (rangeval <= (pate::IRange_IR3_Val + pate::Data_Tolerence))) {
        // IR3 128.0uA range
        return true;
    }
    else if(((pate::IRange_IR4_Val - pate::Data_Tolerence) <= rangeval ) && 
            (rangeval <= (pate::IRange_IR4_Val + pate::Data_Tolerence))) {
        // IR4 512.0uA range
        return true;
    }
    else if(((pate::IRange_IR5_Val - pate::Data_Tolerence) <= rangeval ) && 
            (rangeval <= (pate::IRange_IR5_Val + pate::Data_Tolerence))) {
        // IR5 2.0mA range
        return true;
    }
    else if(((pate::IRange_IR6_Val - pate::Data_Tolerence) <= rangeval ) && 
            (rangeval <= (pate::IRange_IR6_Val + pate::Data_Tolerence))) {
        // IR6 8.0mA range
        return true;
    }
    else if(((pate::IRange_IR7_Val - pate::Data_Tolerence) <= rangeval ) && 
            (rangeval <= (pate::IRange_IR7_Val + pate::Data_Tolerence))) {
        // IR7 32.0mA range
        return true;
    }
    else {
        // Invalid range
        return false;
    }

    //return false;
}

void CSCDPIN96Type::setupADC (csc::SignalID sigID, csc::UINT32 nSamples, double fDelay, 
    					bool bAverage, double fConversionTime )
{
    vector<csc::ResID> resIDList;
    vector<csc::ResID>::iterator resItr;
    vector<csc::Site> *qualifiedSites;
    vector<csc::Site>::iterator siteItr;
    int brdIndex = 0;    
    csc::UINT32 nDelay = (csc::UINT32)( fDelay / 1.0e-8 );
    csc::UINT32 nConversionTime = (csc::UINT32)( fConversionTime / 1.28e-6 ) + 0x7e;

    // if no qualified sites, do nothing 
    qualifiedSites = m_pRsMap->getQualifiedSites();
    if (qualifiedSites->size() == 0) {
        return;
    }

    // get list of resId associated w/ specified sig for all qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);
 
    for (resItr = resIDList.begin(); resItr != resIDList.end(); ++resItr) {
		// Get list of channels associated to given sigID on this site.
        for (siteItr = qualifiedSites->begin(); siteItr != qualifiedSites->end(); ++siteItr) {
            // It will return NULL if siteNum doesn't associate w/ resID.
            if( m_pRsMap->getChannels(*resItr, sigID, *siteItr) ) {
                brdIndex = 0;
                getBrdIndexByResID(*resItr, brdIndex);
                if( !m_pDPIN96CardImpArrayPtr[ brdIndex ]->setupADC( nSamples, nDelay, bAverage, nConversionTime ) ) {
                    CSCErrorHardwareFailureException e("CSCDPIN96Type::setupADC() - Error on writing to hardware.");
                    e.setFormattedMessage(e.getFormat(), " setup multiple ADC ");
                    THROW_FORMAT(e);            
                }          
            }
        }
    }
}

void CSCDPIN96Type::setupADC ( int brdIndex, int nSiteCount, csc::UINT32 *setSiteBit, csc::UINT32 nSamples, 
				double fDelay, bool bAverage, double fConversionTime )
{
    csc::UINT32 nDelay = (csc::UINT32)( fDelay / 1.0e-8 );
    csc::UINT32 nConversionTime = (csc::UINT32)( fConversionTime / 1.28e-6 ) + 0x7e;
    
    if( !m_pDPIN96CardImpArrayPtr[ brdIndex ]-> setQualifySite( nSiteCount, setSiteBit ) ) 
    {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::setQualifySite() - Error on writing to hardware.");
        e.setFormattedMessage(e.getFormat(), " set Qualify Site ");
        THROW_FORMAT(e);            
    }
    
    if( !m_pDPIN96CardImpArrayPtr[ brdIndex ]->setupADC( nSamples, nDelay, bAverage, nConversionTime ) ) 
    {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::setupADC() - Error on writing to hardware.");
        e.setFormattedMessage(e.getFormat(), " setup multiple ADC ");
        THROW_FORMAT(e);            
    }
}

void CSCDPIN96Type::setupADCMultiChannel ( int brdIndex, csc::UINT32 nSamples, double fDelay, bool bAverage, double fConversionTime )
{
    csc::UINT32 nDelay = (csc::UINT32)( fDelay / 1.0e-8 );
    csc::UINT32 nConversionTime = (csc::UINT32)( fConversionTime / 1.28e-6 ) + 0x7e;
    
	/*    if( !m_pDPIN96CardImpArrayPtr[ brdIndex ]-> setQualifySite( nSiteCount, setSiteBit ) ) 
    {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::setQualifySite() - Error on writing to hardware.");
        e.setFormattedMessage(e.getFormat(), " set Qualify Site ");
        THROW_FORMAT(e);            
    }
	*/   
    if( !m_pDPIN96CardImpArrayPtr[ brdIndex ]->setupADCMultiChannel( nSamples, nDelay, bAverage, nConversionTime ) ) 
    {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::setupADC() - Error on writing to hardware.");
        e.setFormattedMessage(e.getFormat(), " setup ADC Multi Channel");
        THROW_FORMAT(e);            
    }
}

void CSCDPIN96Type::clearMeasurements ( csc::SignalID sigID )
{
    vector<csc::ResID> resIDList;
    vector<csc::ResID>::iterator resItr;
    vector<csc::Site> *qualifiedSites;
    vector<csc::Site>::iterator siteItr;
    int brdIndex = 0;    

    // if no qualified sites, do nothing 
    qualifiedSites = m_pRsMap->getQualifiedSites();
    if (qualifiedSites->size() == 0) {
        return;
    }

    // get list of resId associated w/ specified sig for all qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);
 
    for (resItr = resIDList.begin(); resItr != resIDList.end(); ++resItr) {
		// Get list of channels associated to given sigID on this site.
        for (siteItr = qualifiedSites->begin(); siteItr != qualifiedSites->end(); ++siteItr) {
            // It will return NULL if siteNum doesn't associate w/ resID.
            if( m_pRsMap->getChannels(*resItr, sigID, *siteItr) ) {
                brdIndex = 0;
                getBrdIndexByResID(*resItr, brdIndex);
                if( !m_pDPIN96CardImpArrayPtr[ brdIndex ]->clearMeasurements() ) {
                    CSCErrorHardwareFailureException e("CSCDPIN96Type::clearMeasurements() - Error on writing to hardware.");
                    e.setFormattedMessage(e.getFormat(), " reset ADC and clear FIFO ");
                    THROW_FORMAT(e);            
                }          
            }
        }
    }
}

csc::UINT32 CSCDPIN96Type::getFIFOCount (csc::SignalID sigID )
{
    vector<csc::ResID> resIDList;
    vector<csc::ResID>::iterator resItr;
    vector<csc::Site> *qualifiedSites;
    vector<csc::Site>::iterator siteItr;
    int brdIndex = 0;    
    csc::UINT32 nSamples = 0;

    // if no qualified sites, do nothing 
    qualifiedSites = m_pRsMap->getQualifiedSites();
    if (qualifiedSites->size() == 0) {
        return 0;
    }

    // get list of resId associated w/ specified sig for all qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);
 
    for (resItr = resIDList.begin(); resItr != resIDList.end(); ++resItr) {
		// Get list of channels associated to given sigID on this site.
        for (siteItr = qualifiedSites->begin(); siteItr != qualifiedSites->end(); ++siteItr) {
            // It will return NULL if siteNum doesn't associate w/ resID.
            if( m_pRsMap->getChannels(*resItr, sigID, *siteItr) ) {
                brdIndex = 0;
                getBrdIndexByResID(*resItr, brdIndex);
                if( !m_pDPIN96CardImpArrayPtr[ brdIndex ]->getFIFOCount( nSamples ) ) {
                    CSCErrorHardwareFailureException e("CSCDPIN96Type::getFIFOCount() - Error on reading from hardware.");
                    e.setFormattedMessage(e.getFormat(), " get count of samples stored in the FIFO ");
                    THROW_FORMAT(e);
		    return 0;
                }
                else
                    return nSamples;
            }
        }
    }
    return 0;
}

// 1)By now, only the channel of first qualified site of first elemental signal
//   on given signal is connected to its board ADC resource.
// 2)If any channel was connected on ADC on previous call, disconnect it 
//   before the connections.
// 3)Assume signal passing to this function is an elemental signal. 
// 4)The channel on the first qualified site is connected to ADC.
// 5)Only one channel is allowed to connect ADC
// 6)The channel number connected to ADC and corresponding board index
//   are stored for function startADC() and getADCMeasResult() usage. 
void CSCDPIN96Type::connectADC (csc::UINT32 sigID)
    
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
    vector<csc::Site> *qualifiedSites;
    vector<csc::Channel> *pChannels;
    csc::Channel chanNum = 0;
    csc::Site siteNum = 0;
    int brdIndex = 0;    
      //csc::UINT32 grpID = 0;
    bool status = true;

    DPIN96ConcurrentCache * psc = perSectionCache();
    
    if(psc->m_isConnectedToADC == true) {
        // If any pin is connected to ADC on previous call, disconnected it.
        status = m_pDPIN96CardImpArrayPtr[psc->m_brdIndexOnADCTest]->disconnectADC(psc->m_chanNumConnectToADC);
        if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::connectADC() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);            
        }          
        psc->m_isConnectedToADC = false;
    }

    // get list of qualify site from RsMap.  
    qualifiedSites = m_pRsMap->getQualifiedSites();

    // get list of resId associated w/ specified sig for all qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

	// The channel on the first qualified site is connected to ADC. 
    if (qualifiedSites->size() == 0) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::connectADC() - Can't get qualified sites");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    } else {
        siteNum = (*qualifiedSites)[0];
    }
 
    // 2/4/05 KS: Need to check when test multi-site:
    // Currently, the condistion is that the signal pass through is an elemental signal (from RTOM) and user
    // force to only set one qualified site at one test. 
	for (unsigned int i = 0; i < resIDList.size(); ++i) {
        // search resource assoceated to the site.  
        resID = resIDList[0];

		// Get list of channels associated to given sigID on this site.
        pChannels = m_pRsMap->getChannels(resID, sigID, siteNum);

        // It will return NULL if siteNum doesn't associate w/ resID.
        if(pChannels) {
            brdIndex = 0;
            status = getBrdIndexByResID(resID, brdIndex);
            if(status != true) {
                CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::connectADC() - Can't get resource information by resource ID");
                e.setFormattedMessage(e.getFormat());
                THROW_FORMAT(e);   
			}

            chanNum = (*pChannels)[0];
            status = m_pDPIN96CardImpArrayPtr[brdIndex]->connectADC(chanNum);
            if(status != true) {
                CSCErrorHardwareFailureException e("CSCDPIN96Type::connectADC() - Error on writing to hardware.");
                e.setFormattedMessage(e.getFormat(), " writing to the board.");
                THROW_FORMAT(e);            
            }          
            psc->m_isConnectedToADC = true;
            psc->m_brdIndexOnADCTest = brdIndex;
            psc->m_chanNumConnectToADC = chanNum;
            psc->m_connectToAdcMap[brdIndex] = chanNum;
            break;  
        }
    }

    resIDList.clear();
}

// 1)By now, only the channel of first qualified site of first elemental signal
//   on given signal is connected to its board ADC resource.
//   before the connections.
// 3)Assume signal passing to this function is an elemental signal. 
// 5)Only one channel is allowed to connect ADC
void CSCDPIN96Type::disconnectADC (csc::UINT32 sigID)
    
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
    vector<csc::Site> *qualifiedSites;
    vector<csc::Channel> *pChannels;
    csc::Channel chanNum = 0;
    csc::Site siteNum = 0;
    int brdIndex = 0;    
      //csc::UINT32 grpID = 0;
    bool status = true;

    DPIN96ConcurrentCache * psc = perSectionCache();
    // get list of qualify site from RsMap.  
    qualifiedSites = m_pRsMap->getQualifiedSites();

    // get list of resId associated w/ specified sig for all qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

	// The channel on the first qualified site is disconnected from ADC. 
    if (qualifiedSites->size() == 0) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::disconnectADC() - Can't get qualified sites");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    } else {
        siteNum = (*qualifiedSites)[0];
    }
 
	for (unsigned int i = 0; i < resIDList.size(); ++i) {
        // search resource assoceated to the site.  
        resID = resIDList[0];

		// Get list of channels associated to given sigID on this site.
        pChannels = m_pRsMap->getChannels(resID, sigID, siteNum);

        // It will return NULL if siteNum doesn't associate w/ resID.
        if(pChannels) {
            brdIndex = 0;
            status = getBrdIndexByResID(resID, brdIndex);
            if(status != true) {
                CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::disconnectADC() - Can't get resource information by resource ID");
                e.setFormattedMessage(e.getFormat());
                THROW_FORMAT(e);   
			}

            chanNum = (*pChannels)[0];
            status = m_pDPIN96CardImpArrayPtr[brdIndex]->disconnectADC(chanNum);
            if(status != true) {
                CSCErrorHardwareFailureException e("CSCDPIN96Type::disconnectADC() - Error on writing to hardware.");
                e.setFormattedMessage(e.getFormat(), " writing to the board.");
                THROW_FORMAT(e);            
            } 

            psc->m_isConnectedToADC = false;
            if ( psc->m_connectToAdcMap.find(brdIndex) != psc->m_connectToAdcMap.end()) {
                psc->m_connectToAdcMap.erase(brdIndex);
            }
            break;  
        }
    }

    resIDList.clear();
}
   

// Dummy signal ID passing here since this function on
// CInstrumentType class requires parameter "signal ID" to handle
// DPIN96. It is not used on this function.            
void CSCDPIN96Type::startADCConversion()
    
{
    bool status = true;

    DPIN96ConcurrentCache * psc = perSectionCache();
    if(psc->m_isConnectedToADC == false) {
        // Error if no any channel is connected to ADC
        CSCErrorNoPinConnectADCException e("CSCDPIN96Type::startADCConversion() - No any signal being connected to ADC.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);
    }
            
    // KS: CR48002 - if user sets adc delay. then wait for settling before trigger ADC conversion.
    if(psc->m_dADCDelay > 0.0 ){
        CSCUtilImpl::DMD_wait(psc->m_dADCDelay);
    }

    status = m_pDPIN96CardImpArrayPtr[psc->m_brdIndexOnADCTest]->startADCConversion();
    if(status != true) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::startADCConversion() - Error on writing to hardware.");
        e.setFormattedMessage(e.getFormat(), " writing to the board.");
        THROW_FORMAT(e);            
    }          
}

    	
// No check if any channel is connected to ADC since user may just want to
// read data from ADC register.
void CSCDPIN96Type::getADCMeasResult(double &result)
    
{
    bool status = true;
    double measResult = 0.0;
    DPIN96ConcurrentCache * psc = perSectionCache();

    // CR48002: wait 10us HW fixed settling time before reading data.
    // The reason adding delay here instead of cardimp class is because that on 
    // multi-site (on multiple brds), it only need to add this delay before the 
    // first board to improve the speed.
    CSCUtilImpl::DMD_wait(0.000010); // 10 us sittling time.
    status = m_pDPIN96CardImpArrayPtr[psc->m_brdIndexOnADCTest]->getADCMeasResult(measResult);
    const double max = m_pDPIN96CardImpArrayPtr[psc->m_brdIndexOnADCTest]->getFeature()->getADCMeasMaxAllowance();
    if(status != true) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getADCMeasResult() - Error on writing to hardware.");
        e.setFormattedMessage(e.getFormat(), " read back the board.");
        THROW_FORMAT(e);            
    }          

    // CR46276: boundary check. Throw error exception if result is out of the range.
    if(measResult < dpin96::ADC_Meas_Min_Allowance || measResult > max) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getADCMeasResult() - Error on ADC read back. It is out of valid ADC range.");
        e.setFormattedMessage(e.getFormat(), " read back ADC measure result. The read back data is out of ADC range.");
        THROW_FORMAT(e);
    }

    result = measResult;

}

void CSCDPIN96Type::getADCMeasResult(std::vector< double > &result)
    
{
    bool status = true;
    DPIN96ConcurrentCache * psc = perSectionCache();

    // CR48002: wait 10us HW fixed settling time before reading data.
    // The reason adding delay here instead of cardimp class is because that on 
    // multi-site (on multiple brds), it only need to add this delay before the 
    // first board to improve the speed.
    CSCUtilImpl::DMD_wait(0.000010); // 10 us sittling time.
    status = m_pDPIN96CardImpArrayPtr[psc->m_brdIndexOnADCTest]->getADCMeasResult(result);
    const double max = m_pDPIN96CardImpArrayPtr[psc->m_brdIndexOnADCTest]->getFeature()->getADCMeasMaxAllowance();
    if(status != true) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getADCMeasResult() - Error on writing to hardware.");
        e.setFormattedMessage(e.getFormat(), " read back the board.");
        THROW_FORMAT(e);            
    }          

    int nSize = result.size();
    for( int n = 0; n < nSize; n++ )
	// CR46276: boundary check. Throw error exception if result is out of the range.
	if(result[n] < dpin96::ADC_Meas_Min_Allowance || result[n] > max) {
		CSCErrorHardwareFailureException e("CSCDPIN96Type::getADCMeasResult() - Error on ADC read back. It is out of valid ADC range.");
		e.setFormattedMessage(e.getFormat(), " read back ADC measure result. The read back data is out of ADC range.");
		THROW_FORMAT(e);
	}

}

// Get instrument board index by given resource id.
bool CSCDPIN96Type::getBrdIndexByResID(csc::ResID resID, int &brdIndex)
{
    brdIndex = ::getSlot(resID);
    return true;
}


// Check valid voltage range. Valid ranges are 8 v and 16v.
bool CSCDPIN96Type::validateVRange(double rangeval, pate::VRangeSelect &rngEnum) 
{
    
    if((rangeval >= (pate::VRange_VR1_Val - pate::Data_Tolerence)) && 
       (rangeval <= (pate::VRange_VR1_Val + pate::Data_Tolerence))) {
        rngEnum = pate::VRangeSelect_VR1;  // 8v range
        return true;
    }
    else if((rangeval >= (pate::VRange_VR2_Val - pate::Data_Tolerence)) && 
            (rangeval <= (pate::VRange_VR2_Val + pate::Data_Tolerence))) {
        rngEnum = pate::VRangeSelect_VR2;  // 16v range
 
       // Disable this warning, per Jim Atkinson 2007-01-12.
#if 0
		CSCWarningUnCalVRange e;
        e.setFormattedMessage(e.getFormat(), rangeval );
        CSCOutputImpl *msg = CSCOutputImpl::getInstance();
        msg->output(csc::Warning_T, e.getMessage().c_str());
#endif
        return true;
    }
	//CRCSC00083499 4V Voltage range should not support
  //  else if((rangeval >= (pate::VRange_VR0_Val - pate::Data_Tolerence)) && 
  //          (rangeval <= (pate::VRange_VR0_Val + pate::Data_Tolerence))) {
  //      rngEnum = pate::VRangeSelect_VR0;  // 4v range

		//CSCWarningUnCalVRange e;
  //      e.setFormattedMessage(e.getFormat(), rangeval );
  //      CSCOutputImpl *msg = CSCOutputImpl::getInstance();
  //      msg->output(csc::Warning_T, e.getMessage().c_str());

  //      return true;
  //  }
    else {
        rngEnum = pate::VRangeSelect_Unknown;
        return false;  // invalid voltage range
    }
    return false;  // error if reach this line
}


// Check if voltage value is within valid range.
// This function is only only PPMU 
bool CSCDPIN96Type::validateVoltValue(double voltage, 
                                   pate::VRangeSelect rngEnum,
                                   double &minValue,
                                   double &maxValue) 
{
     // 8 v range from -1.0 v to 7.0v
    if(rngEnum == pate::VRangeSelect_VR1) {    
         if((voltage >= (pate::VRange_VR1_Min - pate::Data_Tolerence)) && 
           (voltage <= (pate::VRange_VR1_Max + pate::Data_Tolerence))) {
            minValue = pate::VRange_VR1_Min;
            maxValue = pate::VRange_VR1_Max;
            return true;
        }
        else {
            minValue = pate::VRange_VR1_Min;
            maxValue = pate::VRange_VR1_Max;
            return false;
        }
    }
    // 16 v range from -2.0 to 12.0 volt for DPIN96. 
    else if(rngEnum == pate::VRangeSelect_VR2) {    
        if((voltage >= (pate::VRange_VR2_Min - pate::Data_Tolerence)) && 
           (voltage <= (pate::VRange_VR2_Max + pate::Data_Tolerence))) {
            minValue = pate::VRange_VR2_Min;
            maxValue = pate::VRange_VR2_Max;
            return true;   
        }
        else {
            minValue = pate::VRange_VR2_Min;
            maxValue = pate::VRange_VR2_Max;
            return false;
        }
    }
    // 4 v range from -0.5 to 3.5 volt. 
    else if(rngEnum == pate::VRangeSelect_VR0) {    
        if((voltage >= (pate::VRange_VR0_Min - pate::Data_Tolerence)) && 
           (voltage <= (pate::VRange_VR0_Max + pate::Data_Tolerence))) {
            minValue = pate::VRange_VR0_Min;
            maxValue = pate::VRange_VR0_Max;
            return true;   
        }
        else {
            minValue = pate::VRange_VR0_Min;
            maxValue = pate::VRange_VR0_Max;
            return false;
        }
    }
    else {   // Invalid range
        return false;
    }

    //return false;  // error if reach this line

}

bool CSCDPIN96Type::validate_PE_VenusVersion()
{
  vector<int>::const_iterator index;
  std::map<int, CSC::DMD::teVenusType>  mapVenus;

  unsigned int  channel  = 0;

  for( index = m_pVecUsedCardIndex->begin();
       index !=m_pVecUsedCardIndex->end();
       ++index ){
 
      VenusDieId dieId = m_pDPIN96CardImpArrayPtr[*index]->getVenusType(channel);

      mapVenus.insert( make_pair( *index, dieId.getType ( ) ) ) ;      
  }

  std::string errstr = "Inconsistency of PE chip version\n";

  CSC::DMD::teVenusType  result   = mapVenus.begin( )->second;
  bool flag = true;
  std::map<int, CSC::DMD::teVenusType>::const_iterator iter;
  for( iter = mapVenus.begin();
       iter != mapVenus.end();
       ++iter ){
      if( result != iter->second ) {
	  flag = false;
	  break;
      }
  }

  if( flag == false ) {

    char tempChar[64];

    unsigned int slot = *index;

    for( iter =  mapVenus.begin();
	 iter != mapVenus.end();
	 ++iter ) {
      slot = iter->first;
      sprintf( tempChar, "Slot %d \tDPIN96 \tPE Version %s\n",
	       slot, CSC::DMD::VenusDieId::venusTypeToStr( iter->second ) );
      errstr += tempChar;
    }
    CSCOutputImpl *msg = CSCOutputImpl::getInstance();
    msg->output(csc::Warning_T, errstr.c_str());	  
    
    return false;
  }
  return true;
}

void CSCDPIN96Type::setVIHH(csc::SignalID sigID, 
			    const double range, 
                            const double vihh)
    
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
      //csc::Site siteNum = 0;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;
      //pate::VRangeSelect rngEnum = pate::VRangeSelect_Unknown;
      //double minValue = 0.0;
      //double maxValue = 0.0;

    /*
    // Check valid voltage range. For DPIN96,  8.0v and 16v are supported.    
    status = validateVRange(range, rngEnum);
    if(status != true) {
        CSCErrorServicesInvalidVRngException e("CSCDPIN96Type::setVIHH() - Invalid voltage range.");
        e.setFormattedMessage(e.getFormat(), range);
        THROW_FORMAT(e);
    }
    
    // Check if voltage value is within valid range.
    status = validateVoltValue(vihh, rngEnum, minValue, maxValue);
    if(status != true) {
        CSCErrorServicesVOutOfRngException e("CSCDPIN96Type::setVIHH() - Value is out of defined voltage range.");
        e.setFormattedMessage(e.getFormat(), vihh, minValue, maxValue);
        THROW_FORMAT(e);
    }
    */

    // Do validation check.
    // Check valid voltage range. For DPIN96 Driver/ Comparator, only 8.0 volt range available.
    if((range >= (pate::VRange_VR1_Val + pate::Data_Tolerence)) || 
       (range <= (pate::VRange_VR1_Val - pate::Data_Tolerence))) {

        CSCErrorServicesInvalidVRngException e("CSCDPIN96Type::setVIHH() - Invalid voltage range.");
        e.setFormattedMessage(e.getFormat(), range);
        THROW_FORMAT(e);
    }

    // Check if voltage value is within valid range. 
    // DPIN96 is only supported from -1.0v to 6.0v.    
    if((vihh <= (pate::VRange_VR1_Min - pate::Data_Tolerence)) || 
       (vihh >= (pate::VRange_VR1_DRCMP_Max + pate::Data_Tolerence))) {
        CSCErrorServicesVOutOfRngException e("CSCDPIN96Type::setVIHH() - Value is out of defined voltage range from -1.0 v to 6.0 v.");
        e.setFormattedMessage(e.getFormat(), vihh, -1.0, 6.0);
        THROW_FORMAT(e);   
    }
    //Get group ID of the signal       
    grpID = m_pRsMap->getGroupIDBySignal(sigID);

    // Get list of resources associated with specified signal ID for 
    // all sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setVIHH() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);               
        }        

        status = m_pDPIN96CardImpArrayPtr[brdIndex]->setVIHH(grpID, range, vihh);
        if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::setVIHH() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);    
        }
    }    
    resIDList.clear();
}


void CSCDPIN96Type::getVIHH (csc::SignalID sigID, double &vihh)
     
{
    csc::Channel chanNum = 0;
    int brdIndex = 0;
    bool status = true;
    double value = 0.0;
   
    status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if(status != true) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getVIHH() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }
  
    status = m_pDPIN96CardImpArrayPtr[brdIndex]->getVIHH(chanNum, value);
    if(status != true) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getVIHH() - Error on reading back data from the board.");
        e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
        THROW_FORMAT(e);    
    }
    
    vihh = value;
}


void CSCDPIN96Type::setDriveModeVIHH(csc::SignalID sigID)
    
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
      //csc::Site siteNum = 0;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;

    //Get group ID of the signal       
    grpID = m_pRsMap->getGroupIDBySignal(sigID);

    // Get list of resources associated with specified signal ID for 
    // all of qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setDriveModeVIHH() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);
        }        

        status = m_pDPIN96CardImpArrayPtr[brdIndex]->setDriveModeVIHH(grpID);
        if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::setDriveModeVIHH() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);
        }
    }
  
	resIDList.clear();

}

void CSCDPIN96Type::getPathResistance (csc::SignalID sigID, double &dResistance,
                                       bool &bPathResistance )
     
{
    csc::Channel chanNum = 0;
    int brdIndex         = 0;
   
    //status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if(!getFirstSiteChanBySig( sigID, brdIndex, chanNum) ) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getPathResistance() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }
  
    m_pDPIN96CardImpArrayPtr[brdIndex]->getPathResistance(chanNum, dResistance, bPathResistance);

}

void CSCDPIN96Type::getPathResistance ( csc::SignalID sigID, 
                                        double &dResistance,
                                        bool   &bPathResistance,
                                        csc::UINT32 siteNum)
     
{
    csc::Channel chanNum = 0;
    int brdIndex = 0;
   
    //status = getSpecifiedSiteChanBySig(siteNum, sigID,  brdIndex, chanNum);
    if( !getSpecifiedSiteChanBySig(siteNum, sigID,  brdIndex, chanNum) ) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getPathResistance() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }
  
    m_pDPIN96CardImpArrayPtr[brdIndex]->getPathResistance(chanNum, dResistance, bPathResistance);

}

void CSCDPIN96Type::getPathResisMask( csc::SignalID sigID, bool &bApply )
{
    Channel chanNum = 0;
    int    brdIndex = 0;
  
    if(!getFirstSiteChanBySig( sigID, brdIndex, chanNum) ) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getPathResisMask() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }
  
    m_pDPIN96CardImpArrayPtr[brdIndex]->getPathResisMask(chanNum, bApply );
}


void CSCDPIN96Type::getPathResisMask( csc::SignalID sigID, bool &bApply, csc::UINT32 siteNum )
{
    Channel chanNum  = 0;
    int     brdIndex = 0;
 
 
    if( !getSpecifiedSiteChanBySig(siteNum, sigID,  brdIndex, chanNum) ) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getPathResisMask() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }
  
    m_pDPIN96CardImpArrayPtr[brdIndex]->getPathResisMask(chanNum, bApply );
}


void CSCDPIN96Type::setPathResisMask(csc::SignalID sigID, bool bApply  )
{
    csc::Channel chanNum = 0;
    int         brdIndex = 0;

 
    vector<csc::Site> *pQualSite;
    vector<csc::Site>::iterator iter;

    csc::UINT32 siteNum;

    pQualSite = m_pRsMap->getQualifiedSites();

    // this software API. No broadcast mode support from hardware
    for( iter  = pQualSite->begin();
         iter != pQualSite->end();
         ++iter ) {

        siteNum = *iter;
        if( getSpecifiedSiteChanBySig(siteNum, sigID,  brdIndex, chanNum) ) {
            m_pDPIN96CardImpArrayPtr[brdIndex]->setPathResisMask(chanNum, bApply );
        }
    }
}

void CSCDPIN96Type::setPathResisMask(csc::SignalID sigID, bool bApply,
                                     csc::UINT32 siteNum  )
{
    csc::Channel chanNum = 0;
    int         brdIndex = 0;

 
    if( !getSpecifiedSiteChanBySig(siteNum, sigID,  brdIndex, chanNum) ) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getPathResisMask() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }

    m_pDPIN96CardImpArrayPtr[brdIndex]->setPathResisMask(chanNum, bApply );

}


void CSCDPIN96Type::setDriveModeHiZ(csc::SignalID sigID)
    
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
      //csc::Site siteNum = 0;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;

    //Get group ID of the signal       
    grpID = m_pRsMap->getGroupIDBySignal(sigID);

    // Get list of resources associated with specified signal ID for 
    // all of qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setDriveModeHiZ() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);
        }        

        status = m_pDPIN96CardImpArrayPtr[brdIndex]->setDriveModeHiZ(grpID);
        if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::setDriveModeHiZ() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);
        }
    }

	resIDList.clear();
  
}


void CSCDPIN96Type::getDriveMode (csc::SignalID sigID, CSCDriveMode &drMode)
     
{
    csc::Channel chanNum = 0;
    int brdIndex = 0;
    bool status = true;
    CSCDriveMode mode;
   
    status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if(status != true) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getDriveMode() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }
  
    status = m_pDPIN96CardImpArrayPtr[brdIndex]->getDriveMode(chanNum, mode);
    if(status != true) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getDriveMode() - Error on reading back data from the board.");
        e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
        THROW_FORMAT(e);    
    }
    
    drMode = mode;
}


// To get fail signals on Pin PMU test, only check all channels on given qualified  
// site associated to given signal ID.
void CSCDPIN96Type::getPPmuFailSignalsBySite (csc::SignalID sigID, 
                                        csc::Site siteNum,
                                        vector<csc::SignalID>& failSignalList)
    
{
    vector<csc::ResID> resIDList;         // hold res list associated w/ given site
    vector<csc::Channel> failChanList;  // hold fail channel lis of one board
    vector<csc::SignalID>* sigIDList;    // hold list of sig id associated w/ one given channel since one channel could be assigned to multiple sig groups
    csc::SignalID elementalSigID;
    csc::Channel failChanNum;
    csc::ResID resID;
    int brdIndex = 0;
    bool status = true;
      //vector<csc::Site> *qualifiedSites;
    vector<csc::Channel>* pChannels;
    
	if(!failSignalList.empty()) {
        failSignalList.clear();
	}
    
    // Check if given site is a qualified site
    // if error on siQualifiedSite(), it will throw exception.
    // No need to catch here, but RTOM will catch and re-throw it.
    status = m_pRsMap->isQualifiedSite(siteNum);
    if(!status) {
        // error since it is not a qualified site
        CSCErrorNotAQualifiedSiteException e("CSCDPIN96Type::getPPmuFailSignalsBySite() - Not a valid qualified site.");
        e.setFormattedMessage(e.getFormat(), siteNum);
        THROW_FORMAT(e); 
    }

    // get list of resId associated w/ specified sig for all qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

	for (unsigned int i = 0; i < resIDList.size(); ++i) {
        // search resource assoceated to the site.  
        resID = resIDList[i];

		// Get list of channels associated to given sigID on this site.
        pChannels = m_pRsMap->getChannels(resID, sigID, siteNum);

        // It will return NULL if siteNum doesn't associate w/ resID.
        if(pChannels) {
            brdIndex = 0;
            status = getBrdIndexByResID(resID, brdIndex);
            if(status != true) {
                CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getPPmuFailSignalsBySite() - Can't get resource information by resource ID");
                e.setFormattedMessage(e.getFormat());
                THROW_FORMAT(e);   
			}

		    status = m_pDPIN96CardImpArrayPtr[brdIndex]->getPPmuFailChanList(pChannels, failChanList);
            if(status != true) {
                CSCErrorHardwareFailureException e("CSCDPIN96Type::getPPmuFailSignalsBySite() - Error on reading back data from the board.");
                e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
                THROW_FORMAT(e);    
            }
            
		    // Assume one site would not be across multiple instruments, no need to search 
			// next resource associated to the same site number.
			break;			
		}       
    }

	if(!failChanList.empty()) {     
		// get elemental signal ID of each failed channel number.
        for (unsigned int j = 0; j < failChanList.size(); ++j) {
            failChanNum = failChanList[j];

			// Get list of signal IDs (including signal groups and elemental sig ID)
            // associated w/ given channel number. One channel could be assigned to multiple
            // sig groups but only one elemental signal ID associated w/ one channel.
            sigIDList = m_pRsMap->getSignals(resID, failChanNum, siteNum);
                        
            // It is set to 0 if association is not found. Ignore it. 
            if(sigIDList) {
                // Always the first element of vector is elemental signal ID
                elementalSigID = (*sigIDList)[0];

                failSignalList.push_back(elementalSigID);
            }
        }      
	}

    resIDList.clear();
 
	failChanList.clear();

}

bool CSCDPIN96Type::setCaptureMode(const CSCCaptureMode mode){

    vector<int>::const_iterator index;

    for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end(); index++ ){
        if( m_pDPIN96CardImpArrayPtr[*index] ) {
            if( m_pDPIN96CardImpArrayPtr[*index]->setCaptureMode(mode) == false){   
	        return false;
            }
	}
    }
    return true;
}

bool CSCDPIN96Type::getCaptureMode(CSCCaptureMode &mode){

    vector<int>::const_iterator index;

    for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end(); index++ ){
        if( m_pDPIN96CardImpArrayPtr[*index] ) {
	    //
	    // get the capture mode from the first functional instrument
	    // under the assumption that all instruments are using the same
	    // capture mode
	    //
            if( m_pDPIN96CardImpArrayPtr[*index]->getCaptureMode(mode) == false){   
	        return false;
            }
	    return true;
	}
    }
											  return true;
} // getCaptureMode()

   
void CSCDPIN96Type::getDriverStatus (csc::SignalID sigID, CSCDriverStatus &drStatus) 
    
{

	csc::Channel chanNum = 0;
    int brdIndex = 0;
    bool status = true;
    CSCDriverStatus tmpStatus;
       
    status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if(status != true) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getDriverStatus() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }
  
    status = m_pDPIN96CardImpArrayPtr[brdIndex]->getDriverStatus(chanNum, tmpStatus);
    if(status != true) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getDriverStatus() - Error on reading back data from the board.");
        e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
        THROW_FORMAT(e);    
    }
    
    drStatus = tmpStatus;
}

void CSCDPIN96Type::getVClampStatus (csc::SignalID sigID, CSCVClampStatus &vcStatus) 
    
{

	csc::Channel chanNum = 0;
    int brdIndex = 0;
    bool status = true;
    CSCVClampStatus tmpStatus;
       
    status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if(status != true) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getVClampStatus() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }
  
    status = m_pDPIN96CardImpArrayPtr[brdIndex]->getVClampStatus(chanNum, tmpStatus);
    if(status != true) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getVClampStatus() - Error on reading back data from the board.");
        e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
        THROW_FORMAT(e);    
    }
    
    vcStatus = tmpStatus;
}

void CSCDPIN96Type::getPPmuStatus (csc::SignalID sigID, CSCPinPMUStatus& ppmuStatus) 
    
{

	csc::Channel chanNum = 0;
    int brdIndex = 0;
    bool status = true;
    CSCPinPMUStatus tmpStatus;
       
    status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if(status != true) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getPPmuStatus() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }
  
    status = m_pDPIN96CardImpArrayPtr[brdIndex]->getPPmuStatus(chanNum, tmpStatus);
    if(status != true) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getPPmuStatus() - Error on reading back data from the board.");
        e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
        THROW_FORMAT(e);    
    }
    
    ppmuStatus = tmpStatus;
}


void CSCDPIN96Type::getPPmuConnectStatus (csc::SignalID sigID, CSCConnectStatus &conStatus) 
    
{

	csc::Channel chanNum = 0;
    int brdIndex = 0;
    bool status = true;
    CSCConnectStatus tmpStatus;
       
    status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if(status != true) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getPPmuConnectStatus() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }
  
    status = m_pDPIN96CardImpArrayPtr[brdIndex]->getPPmuConnectStatus(chanNum, tmpStatus);
    if(status != true) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getPPmuConnectStatus() - Error on reading back data from the board.");
        e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
        THROW_FORMAT(e);    
    }
    conStatus = tmpStatus;
}


void CSCDPIN96Type::forceOverrideDriver(csc::SignalID sigID)
    
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
      //csc::Site siteNum = 0;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;

    //Get group ID of the signal       
    grpID = m_pRsMap->getGroupIDBySignal(sigID);

    // Get list of resources associated with specified signal ID for 
    // all of qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::forceOverrideDriver() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);
        }        

        status = m_pDPIN96CardImpArrayPtr[brdIndex]->forceOverrideDriver(grpID);
        if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::forceOverrideDriver() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " writing to the board.");
            THROW_FORMAT(e);
        }
    }
  
}

bool CSCDPIN96Type::chooseMaster() 
{
    if (m_vecAllCardIndex.empty() == false)
    {
        LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
        set<UINT32> setModules;
        vector<int>::const_iterator index;
        for (index = m_vecAllCardIndex.begin(); index !=m_vecAllCardIndex.end(); ++index )
        {
            if (m_pDPIN96CardImpArrayPtr[*index])
            {
                int module;
                translator.systemSlot2physicalCageSlot(*index, module);
                if (setModules.find(module) == setModules.end())
                {
                    m_arrDPIN96MasterCard.push_back(m_pDPIN96CardImpArrayPtr[*index]);
                    setModules.insert(module);
                }
            }
        }
        return true;    
    }    
    return false;    
}

void CSCDPIN96Type::convertRawVMeasToPPmuVMeas(
    csc::SignalID sigID, 
    const double rawVMeas, 
    const double range, 
    double& result)
    
{
    int brdIndex = 0;
    bool status = true;
    //pate::VRangeSelect rngEnum = pate::VRangeSelect_Unknown;
    double value = 0.0;
    csc::UINT32 chanNum;

    // Check valid voltage range. For DPIN96, 4v, 8v and 16v are supported.    
    // CR 159890 - no need to check range, because only 8v is calibrated, all the others used default
    //status = validateVRange(range, rngEnum);
    //if(status != true) {
    //    CSCErrorServicesInvalidVRngException e("CSCDPIN96Type::convertRawVMeasToPPmuVMeas() - Invalid voltage range.");
    //    e.setFormattedMessage(e.getFormat(), range);
    //    THROW_FORMAT(e);
    //}
    
    status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if(status != true) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::convertRawVMeasToPPmuVMeas() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);
    }

    m_pDPIN96CardImpArrayPtr[brdIndex]->convertRawVMeasToPPmuVMeas(chanNum, rawVMeas, range, value);
        
    // Valid voltage measurement result boundary check
    if(value < pate::PPmu_Meas_V_Min_Allowance) {
        value = pate::PPmu_Meas_V_Min_Allowance;
    }
    if(value > pate::PPmu_Meas_V_Max_Allowance) {
        value = pate::PPmu_Meas_V_Max_Allowance;
    }

    result = value;    
}


void CSCDPIN96Type::convertRawVMeasToPPmuVMeas(
    csc::SignalID sigID, 
    const double rawVMeas, 
    const double range,
    csc::UINT32 siteNum, 
    double& result)
    
{
    Channel chanNum  = 0;
    int     brdIndex = 0;
    double  value    = 0.0;

    if( !getSpecifiedSiteChanBySig(siteNum, sigID,  brdIndex, chanNum) ) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::convertRawMeasToPPmuVMeas() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }

    m_pDPIN96CardImpArrayPtr[brdIndex]->convertRawVMeasToPPmuVMeas(chanNum, rawVMeas, range, value);
        
    // Valid voltage measurement result boundary check
    if(value < pate::PPmu_Meas_V_Min_Allowance) {
        value = pate::PPmu_Meas_V_Min_Allowance;
    }
    if(value > pate::PPmu_Meas_V_Max_Allowance) {
        value = pate::PPmu_Meas_V_Max_Allowance;
    }

    result = value;    
}

 
void CSCDPIN96Type::convertRawVMeasToPPmuVMeas(
    int brdIndex,
    csc::Channel chanNum, 
    const double rawVMeas, 
    const double range, 
    double& result)
    
{
    double value = 0.0;

    // Check valid voltage range. For DPIN96, 4v, 8v and 16v are supported.    
    // CR 159890 - no need to check range, because only 8v is calibrated, all the others used default
    //status = validateVRange(range, rngEnum);
    //if(status != true) {
    //    CSCErrorServicesInvalidVRngException e("CSCDPIN96Type::convertRawVMeasToPPmuVMeas() - Invalid voltage range.");
    //    e.setFormattedMessage(e.getFormat(), range);
    //    THROW_FORMAT(e);
    //}
    
    m_pDPIN96CardImpArrayPtr[brdIndex]->convertRawVMeasToPPmuVMeas(chanNum, rawVMeas, range, value);
        
    // Valid voltage measurement result boundary check
    if(value < pate::PPmu_Meas_V_Min_Allowance) {
        value = pate::PPmu_Meas_V_Min_Allowance;
    }
    if(value > pate::PPmu_Meas_V_Max_Allowance) {
        value = pate::PPmu_Meas_V_Max_Allowance;
    }

    result = value;    
}


void CSCDPIN96Type::convertRawIMeasToPPmuIMeas(
    csc::SignalID sigID, 
    const double rawIMeas, 
    const double range, 
    const double forceVoltage,
    double& result)
    
{
    int brdIndex = 0;
    bool status = true;
      //pate::VRangeSelect rngEnum = pate::VRangeSelect_Unknown;
    double value = 0.0;
    csc::UINT32 chanNum;

    // Check valid current range.     
    status = validateIRange(range);
    if(status != true) {
        CSCErrorServicesInvalidVRngException e("CSCDPIN96Type::convertRawIMeasToPPmuIMeas() - Invalid current range.");
        e.setFormattedMessage(e.getFormat(), range);
        THROW_FORMAT(e);
    }
    
    status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if(status != true) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::convertRawIMeasToPPmuIMeas() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);
    }

    m_pDPIN96CardImpArrayPtr[brdIndex]->convertRawIMeasToPPmuIMeas(chanNum, rawIMeas, range, forceVoltage, value);
        
    // check valid range.
    // Current ranges: 2uA, 8uA, 32uA, 128uA, 512uA, 2mA, 8mA, 32mA 
	if(((pate::IRange_IR0_Val - pate::Data_Tolerence) <= range ) && 
       (range <= (pate::IRange_IR0_Val + pate::Data_Tolerence))) {
        // IR0 2.0uA range. Assigned to its min/max allowance if out of range accuracy.
        if(value < pate::IRange_IR0_Min_Allowance) {
            value = pate::IRange_IR0_Min_Allowance;
        }
        if(value > pate::IRange_IR0_Max_Allowance) {
            value = pate::IRange_IR0_Max_Allowance;
        }
    }
	else if(((pate::IRange_IR1_Val - pate::Data_Tolerence) <= range ) && 
            (range <= (pate::IRange_IR1_Val + pate::Data_Tolerence))) {
        // IR1 8.0uA range
        if(value < pate::IRange_IR1_Min_Allowance) {
            value = pate::IRange_IR1_Min_Allowance;
        }
        if(value > pate::IRange_IR1_Max_Allowance) {
            value = pate::IRange_IR1_Max_Allowance;
        }
    }
	else if(((pate::IRange_IR2_Val - pate::Data_Tolerence) <= range ) && 
            (range <= (pate::IRange_IR2_Val + pate::Data_Tolerence))) {
        // IR2 32.0uA range
        if(value < pate::IRange_IR2_Min_Allowance) {
            value = pate::IRange_IR2_Min_Allowance;
        }
        if(value > pate::IRange_IR2_Max_Allowance) {
            value = pate::IRange_IR2_Max_Allowance;
        }
    }
	else if(((pate::IRange_IR3_Val - pate::Data_Tolerence) <= range ) && 
            (range <= (pate::IRange_IR3_Val + pate::Data_Tolerence))) {
        // IR3 128.0uA range
        if(value < pate::IRange_IR3_Min_Allowance) {
            value = pate::IRange_IR3_Min_Allowance;
        }
        if(value > pate::IRange_IR3_Max_Allowance) {
            value = pate::IRange_IR3_Max_Allowance;
        }
    }
    else if(((pate::IRange_IR4_Val - pate::Data_Tolerence) <= range) && 
            (range <= (pate::IRange_IR4_Val + pate::Data_Tolerence))) {
        // IR4 512.0uA range
        if(value < pate::IRange_IR4_Min_Allowance) {
            value = pate::IRange_IR4_Min_Allowance;
        }
        if(value > pate::IRange_IR4_Max_Allowance) {
            value = pate::IRange_IR4_Max_Allowance;
        }
    }
    else if(((pate::IRange_IR5_Val - pate::Data_Tolerence) <= range ) && 
            (range <= (pate::IRange_IR5_Val + pate::Data_Tolerence))) {
        // IR5 2.0mA range
        if(value < pate::IRange_IR5_Min_Allowance) {
            value = pate::IRange_IR5_Min_Allowance;
        }
        if(value > pate::IRange_IR5_Max_Allowance) {
            value = pate::IRange_IR5_Max_Allowance;
        }
    }
    else if(((pate::IRange_IR6_Val - pate::Data_Tolerence) <= range ) && 
            (range <= (pate::IRange_IR6_Val + pate::Data_Tolerence))) {
        // IR6 8.0mA range
        if(value < pate::IRange_IR6_Min_Allowance) {
            value = pate::IRange_IR6_Min_Allowance;
        }
        if(value > pate::IRange_IR6_Max_Allowance) {
            value = pate::IRange_IR6_Max_Allowance;
        }
    }
    else {
        // IR7 32.0mA range
        if(value < pate::IRange_IR7_Min_Allowance) {
            value = pate::IRange_IR7_Min_Allowance;
        }
        if(value > pate::IRange_IR7_Max_Allowance) {
            value = pate::IRange_IR7_Max_Allowance;
        }
    }

    result = value;    
}

void CSCDPIN96Type::convertRawIMeasToPPmuIMeas(
    int brdIndex, 
    csc::Channel chanNum, 
    const double rawIMeas, 
    const double range, 
    const double forceVoltage,
    double& result)
    
{
    bool status = true;
      //pate::VRangeSelect rngEnum = pate::VRangeSelect_Unknown;
    double value = 0.0;

    // Check valid current range.     
    status = validateIRange(range);
    if(status != true) {
        CSCErrorServicesInvalidVRngException e("CSCDPIN96Type::convertRawIMeasToPPmuIMeas() - Invalid current range.");
        e.setFormattedMessage(e.getFormat(), range);
        THROW_FORMAT(e);
    }
    
    m_pDPIN96CardImpArrayPtr[brdIndex]->convertRawIMeasToPPmuIMeas(chanNum, rawIMeas, range, forceVoltage, value);
        
    // check valid range.
    // Current ranges: 2uA, 8uA, 32uA, 128uA, 512uA, 2mA, 8mA, 32mA 
	if(((pate::IRange_IR0_Val - pate::Data_Tolerence) <= range ) && 
       (range <= (pate::IRange_IR0_Val + pate::Data_Tolerence))) {
        // IR0 2.0uA range. Assigned to its min/max allowance if out of range accuracy.
        if(value < pate::IRange_IR0_Min_Allowance) {
            value = pate::IRange_IR0_Min_Allowance;
        }
        if(value > pate::IRange_IR0_Max_Allowance) {
            value = pate::IRange_IR0_Max_Allowance;
        }
    }
	else if(((pate::IRange_IR1_Val - pate::Data_Tolerence) <= range ) && 
            (range <= (pate::IRange_IR1_Val + pate::Data_Tolerence))) {
        // IR1 8.0uA range
        if(value < pate::IRange_IR1_Min_Allowance) {
            value = pate::IRange_IR1_Min_Allowance;
        }
        if(value > pate::IRange_IR1_Max_Allowance) {
            value = pate::IRange_IR1_Max_Allowance;
        }
    }
	else if(((pate::IRange_IR2_Val - pate::Data_Tolerence) <= range ) && 
            (range <= (pate::IRange_IR2_Val + pate::Data_Tolerence))) {
        // IR2 32.0uA range
        if(value < pate::IRange_IR2_Min_Allowance) {
            value = pate::IRange_IR2_Min_Allowance;
        }
        if(value > pate::IRange_IR2_Max_Allowance) {
            value = pate::IRange_IR2_Max_Allowance;
        }
    }
	else if(((pate::IRange_IR3_Val - pate::Data_Tolerence) <= range ) && 
            (range <= (pate::IRange_IR3_Val + pate::Data_Tolerence))) {
        // IR3 128.0uA range
        if(value < pate::IRange_IR3_Min_Allowance) {
            value = pate::IRange_IR3_Min_Allowance;
        }
        if(value > pate::IRange_IR3_Max_Allowance) {
            value = pate::IRange_IR3_Max_Allowance;
        }
    }
    else if(((pate::IRange_IR4_Val - pate::Data_Tolerence) <= range) && 
            (range <= (pate::IRange_IR4_Val + pate::Data_Tolerence))) {
        // IR4 512.0uA range
        if(value < pate::IRange_IR4_Min_Allowance) {
            value = pate::IRange_IR4_Min_Allowance;
        }
        if(value > pate::IRange_IR4_Max_Allowance) {
            value = pate::IRange_IR4_Max_Allowance;
        }
    }
    else if(((pate::IRange_IR5_Val - pate::Data_Tolerence) <= range ) && 
            (range <= (pate::IRange_IR5_Val + pate::Data_Tolerence))) {
        // IR5 2.0mA range
        if(value < pate::IRange_IR5_Min_Allowance) {
            value = pate::IRange_IR5_Min_Allowance;
        }
        if(value > pate::IRange_IR5_Max_Allowance) {
            value = pate::IRange_IR5_Max_Allowance;
        }
    }
    else if(((pate::IRange_IR6_Val - pate::Data_Tolerence) <= range ) && 
            (range <= (pate::IRange_IR6_Val + pate::Data_Tolerence))) {
        // IR6 8.0mA range
        if(value < pate::IRange_IR6_Min_Allowance) {
            value = pate::IRange_IR6_Min_Allowance;
        }
        if(value > pate::IRange_IR6_Max_Allowance) {
            value = pate::IRange_IR6_Max_Allowance;
        }
    }
    else {
        // IR7 32.0mA range
        if(value < pate::IRange_IR7_Min_Allowance) {
            value = pate::IRange_IR7_Min_Allowance;
        }
        if(value > pate::IRange_IR7_Max_Allowance) {
            value = pate::IRange_IR7_Max_Allowance;
        }
    }

    result = value;    
}

// Assume the signal passing through is the elemental signal.
// The channel on the first qualified site is used to get connection status.
void CSCDPIN96Type::getADCConnectStatus (csc::SignalID sigID, CSCConnectStatus &conStatus) 
    
{

	csc::Channel chanNum = 0;
    int brdIndex = 0;
    bool status = true;
    CSCConnectStatus tmpStatus;
       
    status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if(status != true) {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getADCConnectStatus() - Can't get resource information by site number and signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }
  
    status = m_pDPIN96CardImpArrayPtr[brdIndex]->getADCConnectStatus(chanNum, tmpStatus);
    if(status != true) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getADCConnectStatus() - Error on reading back data from the board.");
        e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
        THROW_FORMAT(e);    
    }
    conStatus = tmpStatus;
}

void CSCDPIN96Type::readVectorTimingAttr(const VecMemAddr addr, UINT32& ulFSet, UINT32& ulTSet)
{
    if (m_pVecUsedCardIndex->size() > 0)
    {
	int brdIndex = static_cast <int>( *m_pVecUsedCardIndex->begin());
        m_pDPIN96CardImpArrayPtr[brdIndex]->readVectorTimingAttr(addr, ulFSet, ulTSet);
    }
}

void CSCDPIN96Type::writeVectorTimingAttr(const VecMemAddr addr, UINT32* pFSet, UINT32* pTSet)
{
    vector<int>::const_iterator index;
    for (index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end(); ++index )
    {
        if (m_pDPIN96CardImpArrayPtr[*index])
        {
            m_pDPIN96CardImpArrayPtr[*index]->writeVectorTimingAttr(addr, pFSet, pTSet);
        }
    }
}

void CSCDPIN96Type::readVectorData(const VecMemAddr addr, 
    const vector<SignalID>& arrSigID, vector<csc::UINT32>& bits)
{
    if (CSCTesterMode::getInstance()->getTesterMode() == csc::keOnline)
    {
        CSCRM_ResMap* pResMap = CSCRM_ResMap::getInterface();
        vector<SignalID>::const_iterator iterSig;
        vector<CSCRM_ResChannelPair*>* pList;
        CSCRM_ResChannelPair* pPair;
        map<ResID, UINT32*> mapBoards;
        map<ResID, UINT32*>::iterator iterBoard;
        UINT32* pDRAMRec;
        UINT32 uiIndex;
        vector<Site>* sites = pResMap->getQualifiedSites();
        if (sites->size() > 0)
        {
            UINT32 uiValue;
            //UINT32 uiSigPerWord, uiMask;
            //CSCDPIN96DRAMField::getBitInfo(3, uiSigPerWord, uiMask);

            ResID uiResID;
            Channel uiChannel;
            Site site = (*sites)[0];
            UINT32 uiSigNo;
            //  create boards to buffer map and collect Resource/Channel pairs
            for (uiSigNo = 0, iterSig = arrSigID.begin(); iterSig != arrSigID.end(); ++uiSigNo, ++iterSig)
            {
                pList = pResMap->getResChannel(*iterSig, site);
                if (pList && pList->size() > 0)
                {
                    //  since it's elemental signals, only one entry is expected in the list
                    pPair = *pList->begin();
                    uiResID = pPair->getResource();
                    uiChannel = pPair->getChannel();
                    iterBoard = mapBoards.find(uiResID);
                    if (iterBoard == mapBoards.end())
                    {
                        uiIndex = getSlot(uiResID);
                        if (m_pDPIN96CardImpArrayPtr[uiIndex])
                        {
                            //  create buffer for both MCs
                            pDRAMRec = new UINT32[CSCDPIN96DRAMField::getLinkedRecSize() * 2];
                            mapBoards[uiResID] = pDRAMRec;
                            m_pDPIN96CardImpArrayPtr[uiIndex]->readVectorData(addr, pDRAMRec);
    /*
                            cout << "DRAM @ " << addr << "=" 
                                 << pDRAMRec[0] << " "
                                 << pDRAMRec[1] << " "
                                 << pDRAMRec[2] << " "
                                 << pDRAMRec[3] << " "
                                 << pDRAMRec[4] << " "
                                 << pDRAMRec[5] << "    "

                                 << pDRAMRec[6] << " "
                                 << pDRAMRec[7] << " "
                                 << pDRAMRec[8] << " "
                                 << pDRAMRec[9] << " "
                                 << pDRAMRec[10] << " "
                                 << pDRAMRec[11] << endl;
    */
                        }
                    }
                    else
                    {
                        pDRAMRec = iterBoard->second;
                    }
                    if (uiChannel >= 48)
                    {
                        pDRAMRec += CSCDPIN96DRAMField::getLinkedRecSize();
                        uiChannel -= 48;
                    }
                    uiValue = CSCDPIN96DRAMField::getBits(pDRAMRec, 3, uiChannel);
                    bits[uiSigNo] = uiValue;
                }
                else
                {
                    //  not from this instrument type
                }
            }
            //  free allocated buffers
            for (iterBoard = mapBoards.begin(); iterBoard != mapBoards.end(); ++iterBoard)
            {
                delete []iterBoard->second;
            }
        }
        else
        {
            //  ???
        }
    }
    else
    {
        //  in offline mode we return 101 for all signals (no drive, no compare)
        bits.reserve(arrSigID.size());
        for (unsigned int i = 0; i < arrSigID.size(); ++i)
        {
            bits.push_back(0x5);    //  0x5 == 101 in bin
        }
    }
}


/*
void CSCDPIN96Type::readScanVectorData(const csc::VecMemAddr addr,
  csc::UINT32 offset, csc::UINT32 length, csc::SignalID sigID,
  std::vector<csc::UINT32>& bits)
{
	UINT32 chainId = 0;
	if (CSCRM_ResMap::getInterface()->getScanChain(sigID, chainId) == false) {
		return;
	}
	// Mode: 0 := 1 / 1 := 2 / 2 := 4 / 3 := 8
	UINT32 mode = CSCRM_ResMap::getInterface()->getScanMode();
	UINT32 skip = mode == 0 ? 1 : mode == 1 ? 2 : mode == 2 ? 4 : 8;
	std::vector<Site>*sites = CSCRM_ResMap::getInterface()->getQualifiedSites();
	if (sites->size() > 0 && CSCTesterMode::getInstance()->getTesterMode() ==
	  csc::keOnline) {
		csc::VecMemAddr scanAddr = addr;
		Site site = sites->front();
		std::vector<CSCRM_ResChannelPair*>*resChannel =
		  CSCRM_ResMap::getInterface()->getResChannel(sigID, site);
		ResID resID = resChannel->front()->getResource();
		Channel channel = resChannel->front()->getChannel();
		UINT32 brdNum = getSlot(resID);
		UINT32 VMCNum = channel < 48 ? 0 : 1;
		UINT32 stripeNumber = 0;
		std::map<csc::UINT32, csc::UINT32> scanChains;
		CSCRM_ResMap::getInterface()->getAllScanSignals(scanChains);
		for (std::map<csc::UINT32, csc::UINT32>::const_iterator pos =
		  scanChains.begin(); pos->first != sigID; ++pos) {
			resChannel = CSCRM_ResMap::getInterface()->getResChannel(
			  pos->first, site);
			resID = resChannel->front()->getResource();
			UINT32 bNum = getSlot(resID);
			Channel chan = resChannel->front()->getChannel();
			UINT32 vNum = chan < 48 ? 0 : 1;
			if (bNum == brdNum && vNum == VMCNum) {
				++stripeNumber;
			}
		}
		UINT32 *data = new UINT32[CSCDPIN96DRAMField::getLinkedRecSize()];
		while (length > 0) {
			m_pDPIN96CardImpArrayPtr[brdNum]->readScanVectorData(
			  scanAddr + stripeNumber, channel, data);
			csc::UINT16 *data16 = reinterpret_cast<csc::UINT16*>(data);
			unsigned int wordNum = 0;
			// Skip over the scan ID;
			unsigned int bitNum = CSCDPIN96DRAMField::getScanIdBitCount();
			unsigned int scanBit = 0;
			unsigned int vectorNum = 0;
			unsigned int vector = 0;
			std::vector<csc::UINT32>scanBits;
			unsigned int numScan =
			  CSCDPIN96DRAMField::getNumScanVectorsPerAddress();
			while (vectorNum < numScan) {
				unsigned int bit = (*(data16 + wordNum) & 1 << bitNum) > 0
				  ? 1 : 0;
				if (++bitNum == 16) {
					if (++wordNum == CSCDPIN96DRAMField::getLinkedRecSize()) {
						// Second DRAM address.  Skip the scan ID;
						bitNum = CSCDPIN96DRAMField::getScanIdBitCount();
					} else {
						bitNum = 0;
					}
				}
				vector |= bit << scanBit;
				if (++scanBit == CSCDPIN96DRAMField::getScanVectorBitCount()) {
					scanBits.push_back(vector);
					scanBit = 0;
					vector = 0;
					++vectorNum;
				}
			}
			unsigned int i = offset;
			numScan -= offset;
			offset = 0;
			for ( ; numScan > 0 && length > 0; ++i, --numScan, --length) {
				bits.push_back(scanBits[i]);
			}
			scanAddr += skip;
		}
		delete [] data;
	} else {
		bits.push_back(0x5);
		bits.insert(bits.begin(), length - 1, 0x5);
	}
}

void CSCDPIN96Type::writeScanVectorData(const csc::VecMemAddr addr,
  csc::UINT32 offset, csc::SignalID sigID, const std::vector<csc::UINT32>&
  bits, bool bQualifiedSitesOnly)
{
	UINT32 chainId = 0;
	if (CSCRM_ResMap::getInterface()->getScanChain(sigID, chainId) == false) {
		return;
	}
	// Mode: 0 := 1 / 1 := 2 / 2 := 4 / 3 := 8
	UINT32 mode = CSCRM_ResMap::getInterface()->getScanMode();
	UINT32 skip = mode == 0 ? 1 : mode == 1 ? 2 : mode == 2 ? 4 : 8;
	std::vector<Site>sites;
	if (bQualifiedSitesOnly == true) {
		sites = *CSCRM_ResMap::getInterface()->getQualifiedSites();
	} else {
		for (Site site = 0; site < CSCRM_ResMap::getInterface()->getSiteCount();
		  ++site)  {
			sites.push_back(site);
		}
	}
	if (sites.size() > 0 && CSCTesterMode::getInstance()->getTesterMode() ==
	  csc::keOnline) {
		UINT32 *data = new UINT32[CSCDPIN96DRAMField::getLinkedRecSize()];
		for (std::vector<Site>::const_iterator sitePos = sites.begin();
		  sitePos != sites.end(); ++sitePos) {
			csc::VecMemAddr scanAddr = addr;
			std::vector<CSCRM_ResChannelPair*>*resChannel =
			  CSCRM_ResMap::getInterface()->getResChannel(sigID, *sitePos);
			ResID resID = resChannel->front()->getResource();
			Channel channel = resChannel->front()->getChannel();
			UINT32 brdNum = getSlot(resID);
			UINT32 VMCNum = channel < 48 ? 0 : 1;
			UINT32 stripeNumber = 0;
		    std::map<csc::UINT32, csc::UINT32> scanChains;
		    CSCRM_ResMap::getInterface()->getAllScanSignals(scanChains);
			for (std::map<csc::UINT32, csc::UINT32>::const_iterator chainPos =
			  scanChains.begin(); chainPos->first != sigID; ++chainPos) {
				resChannel = CSCRM_ResMap::getInterface()->getResChannel(
				  chainPos->first, *sitePos);
				resID = resChannel->front()->getResource();
				UINT32 bNum = getSlot(resID);
				UINT32 vNum = channel < 48 ? 0 : 1;
				if (bNum == brdNum && vNum == VMCNum) {
					++stripeNumber;
				}
			}
			unsigned int myOffset = offset;
			std::vector<csc::UINT32>::const_iterator bitsPos = bits.begin();
			while (bitsPos != bits.end()) {
				m_pDPIN96CardImpArrayPtr[brdNum]->readScanVectorData(
				  scanAddr + stripeNumber, channel, data);
				csc::UINT16 *data16 = reinterpret_cast<csc::UINT16*>(data);
				unsigned int wordNum = 0;
				// Skip over the scan ID;
				unsigned int bitNum = CSCDPIN96DRAMField::getScanIdBitCount();
				unsigned int scanBit = 0;
				unsigned int vectorNum = 0;
				csc::UINT32 scanBits = myOffset == 0 ? *bitsPos++ : 0;
				unsigned int numScan =
				  CSCDPIN96DRAMField::getNumScanVectorsPerAddress();
				while (vectorNum < numScan) {
					if (myOffset == 0) {
						if ((scanBits & (1 << scanBit)) == 0) {
							*(data16 + wordNum) &=
							  ~static_cast<csc::UINT16>(1 << bitNum);
						} else {
							*(data16 + wordNum) |=
							  static_cast<csc::UINT16>(1 << bitNum);
						}
					}
					if (++bitNum == 16) {
						if (++wordNum ==
						  CSCDPIN96DRAMField::getLinkedRecSize()) {
							// Second DRAM address.  Skip the scan ID;
							bitNum = CSCDPIN96DRAMField::getScanIdBitCount();
						} else {
							bitNum = 0;
						}
					}
					if (++scanBit ==
					  CSCDPIN96DRAMField::getScanVectorBitCount()) {
						if (myOffset > 0) {
							--myOffset;
						}
						if (myOffset == 0) {
							if (bitsPos == bits.end()) {
								break;
                                                                                             } else if (vectorNum + 1 != numScan) { 
								scanBits = *bitsPos++;
							}
						}
						scanBit = 0;
						++vectorNum;
					}
				}
				m_pDPIN96CardImpArrayPtr[brdNum]->writeScanVectorData(
				  scanAddr + stripeNumber, channel, data);
				scanAddr += skip;
			}
		}
		delete [] data;
	}
}
*/


void CSCDPIN96Type::readScanVectorData(const VecMemAddr addr,
  UINT32 offset, UINT32 length, SignalID sigID,
  vector<csc::UINT32>& bits)
{
    // check if signal is connected to any scan bus
    UINT32 chainId = 0;
    if (CSCRM_ResMap::getInterface()->getScanChain(sigID, chainId) == false)
    {
        return;
    }

    // Mode: 0 := 1 / 1 := 2 / 2 := 4 / 3 := 8
    UINT32 mode = CSCRM_ResMap::getInterface()->getScanMode();
    UINT32 skip = mode == 0 ? 1 : mode == 1 ? 2 : mode == 2 ? 4 : 8;

    vector<Site>* sites = CSCRM_ResMap::getInterface()->getQualifiedSites();
    if (sites->size() > 0 && CSCTesterMode::getInstance()->getTesterMode() == keOnline)
    {
        VecMemAddr scanAddr = addr;
        Site site = sites->front();
        vector<CSCRM_ResChannelPair*>* resChannel = CSCRM_ResMap::getInterface()->getResChannel(sigID, site);
        ResID resID = resChannel->front()->getResource();
        Channel channel = resChannel->front()->getChannel();

        UINT32 brdNum = getSlot(resID);
        UINT32 stripeNumber = 0;

        // this is done to figure out the stripeNumber
        /*
        UINT32 VMCNum = channel < 48 ? 0 : 1;
        map<UINT32, UINT32> scanChains;
        CSCRM_ResMap::getInterface()->getAllScanSignals(scanChains);
        for (map<UINT32, UINT32>::const_iterator pos = scanChains.begin(); pos->first != sigID; ++pos)
        {
            resChannel = CSCRM_ResMap::getInterface()->getResChannel(pos->first, site);
            resID = resChannel->front()->getResource();
            UINT32 bNum = getSlot(resID);
            Channel chan = resChannel->front()->getChannel();
            UINT32 vNum = chan < 48 ? 0 : 1;
            if (bNum == brdNum && vNum == VMCNum)
            {
                ++stripeNumber;
            }
        }
        //cout << "old stripeNumber=" << stripeNumber << endl;
        */
        bool bScanIn, bScanOut;
        CSCRM_ScanChainMap* pScanChainTbl = CSCRM_ResMap::getInterface()->getResourceInfoByID(resID)->getScanChainTable();
        pScanChainTbl->getChannelScanBus(channel, stripeNumber, bScanIn, bScanOut);
        csc::UINT32 mask = 0;

        //cout << "new stripeNumber=" << stripeNumber << endl;

        // if channel used as ScanIn, it uses only bit 0
        if (bScanIn)
        {
            mask |= SCANIN_MASK;
        }
        // if channel used as ScanOut, it uses only bits 1 & 2
        if (bScanOut)
        {
            mask |= SCANOUT_MASK;
        }

        UINT32 *data = new UINT32[CSCDPIN96DRAMField::getLinkedRecSize()];
        while (length > 0)
        {
            m_pDPIN96CardImpArrayPtr[brdNum]->readScanVectorData(scanAddr + stripeNumber, channel, data);
            csc::UINT16 *data16 = reinterpret_cast<csc::UINT16*>(data);
            unsigned int wordNum = 0;
            // Skip over the scan ID;
            unsigned int bitNum = CSCDPIN96DRAMField::getScanIdBitCount();
            unsigned int scanBit = 0;
            unsigned int vectorNum = 0;
            unsigned int vector = 0;
            std::vector<csc::UINT32> scanBits;
            unsigned int numScan = CSCDPIN96DRAMField::getNumScanVectorsPerAddress();
            while (vectorNum < numScan)
            {
                unsigned int bit = (*(data16 + wordNum) & 1 << bitNum) > 0 ? 1 : 0;
                if (++bitNum == 16)
                {
                    if (++wordNum == CSCDPIN96DRAMField::getLinkedRecSize())
                    {
                        // Second DRAM address.  Skip the scan ID;
                        bitNum = CSCDPIN96DRAMField::getScanIdBitCount();
                    }
                    else
                    {
                        bitNum = 0;
                    }
                }
                vector |= bit << scanBit;
                if (++scanBit == CSCDPIN96DRAMField::getScanVectorBitCount())
                {
                    scanBits.push_back(vector);
                    scanBit = 0;
                    vector = 0;
                    ++vectorNum;
                }
            }
            unsigned int i = offset;
            numScan -= offset;
            offset = 0;
            for ( ; numScan > 0 && length > 0; ++i, --numScan, --length)
            {
                bits.push_back(scanBits[i] & mask);
            }
            scanAddr += skip;
        }
        delete [] data;
    }
    else
    {
        if (length > 0)
        {
            bits.push_back(0x5);
            bits.insert(bits.begin(), length - 1, 0x5);
        }
    }
}

void CSCDPIN96Type::writeScanVectorData(const VecMemAddr addr,
  UINT32 offset, SignalID sigID, const vector<csc::UINT32>&
  bits, bool bQualifiedSitesOnly)
{
    // check if signal is connected to any scan bus
    UINT32 chainId = 0;
    if (CSCRM_ResMap::getInterface()->getScanChain(sigID, chainId) == false)
    {
        return;
    }
    // Mode: 0 := 1 / 1 := 2 / 2 := 4 / 3 := 8
    UINT32 mode = CSCRM_ResMap::getInterface()->getScanMode();
    UINT32 skip = mode == 0 ? 1 : mode == 1 ? 2 : mode == 2 ? 4 : 8;
    vector<Site>sites;
    if (bQualifiedSitesOnly == true)
    {
        sites = *CSCRM_ResMap::getInterface()->getQualifiedSites();
    }
    else
    {
        for (Site site = 0; site < CSCRM_ResMap::getInterface()->getSiteCount(); ++site)
        {
            sites.push_back(site);
        }
    }
    if (sites.size() > 0 && CSCTesterMode::getInstance()->getTesterMode() == keOnline)
    {
        UINT32 *data = new UINT32[CSCDPIN96DRAMField::getLinkedRecSize()];
        for (vector<Site>::const_iterator sitePos = sites.begin(); sitePos != sites.end(); ++sitePos)
        {
            VecMemAddr scanAddr = addr;
            vector<CSCRM_ResChannelPair*>* resChannel = CSCRM_ResMap::getInterface()->getResChannel(sigID, *sitePos);
            ResID resID = resChannel->front()->getResource();
            Channel channel = resChannel->front()->getChannel();
            UINT32 brdNum = getSlot(resID);
            UINT32 stripeNumber = 0;
            // this is done to figure out the stripeNumber
            /*
            UINT32 VMCNum = channel < 48 ? 0 : 1;
            map<UINT32, UINT32> scanChains;
            CSCRM_ResMap::getInterface()->getAllScanSignals(scanChains);
            for (map<UINT32, UINT32>::const_iterator chainPos = scanChains.begin(); chainPos->first != sigID; ++chainPos)
            {
                resChannel = CSCRM_ResMap::getInterface()->getResChannel(chainPos->first, *sitePos);
                resID = resChannel->front()->getResource();
                UINT32 bNum = getSlot(resID);
                UINT32 vNum = channel < 48 ? 0 : 1;
                if (bNum == brdNum && vNum == VMCNum)
                {
                    ++stripeNumber;
                }
            }
            */
            //cout << "old stripeNumber=" << stripeNumber << endl;

            bool bScanIn, bScanOut;
            CSCRM_ScanChainMap* pScanChainTbl = CSCRM_ResMap::getInterface()->getResourceInfoByID(resID)->getScanChainTable();
            pScanChainTbl->getChannelScanBus(channel, stripeNumber, bScanIn, bScanOut);

            //cout << "new stripeNumber=" << stripeNumber << endl;

            csc::UINT32 mask = 0;
            // if channel used as ScanIn, it uses only bit 0
            if (bScanIn)
            {
                mask |= SCANIN_MASK;
            }
            // if channel used as ScanOut, it uses only bits 1 & 2
            if (bScanOut)
            {
                mask |= SCANOUT_MASK;
            }

            unsigned int myOffset = offset;
            vector<csc::UINT32>::const_iterator bitsPos = bits.begin();
            while (bitsPos != bits.end())
            {
                m_pDPIN96CardImpArrayPtr[brdNum]->readScanVectorData(scanAddr + stripeNumber, channel, data);
                csc::UINT16 *data16 = reinterpret_cast<csc::UINT16*>(data);
                unsigned int wordNum = 0;
                // Skip over the scan ID;
                unsigned int bitNum = CSCDPIN96DRAMField::getScanIdBitCount();
                csc::UINT32 bitMask = 1;
                unsigned int scanBit = 0;
                unsigned int vectorNum = 0;
                csc::UINT32 scanBits = myOffset == 0 ? *bitsPos++ : 0;
                unsigned int numScan = CSCDPIN96DRAMField::getNumScanVectorsPerAddress();
                while (vectorNum < numScan)
                {
                    if (myOffset == 0)
                    {
//cout << "bitNum=" << bitNum << ", bitMask=" << bitMask << endl;
                        if (bitMask & mask)
                        {
//cout << "changing bitNum " << bitNum << endl;
                            if ((scanBits & (1 << scanBit)) == 0)
                            {
                                *(data16 + wordNum) &= ~static_cast<csc::UINT16>(1 << bitNum);
                            }
                            else
                            {
                                *(data16 + wordNum) |= static_cast<csc::UINT16>(1 << bitNum);
                            }
                        }
                    }
                    if (++bitNum == 16)
                    {
                        if (++wordNum == CSCDPIN96DRAMField::getLinkedRecSize())
                        {
                            // Second DRAM address.  Skip the scan ID;
                            bitNum = CSCDPIN96DRAMField::getScanIdBitCount();
                        }
                        else
                        {
                            bitNum = 0;
                        }
//                        bitMask = 1;
                    }
//                    else
//                    {
                        bitMask = (bitMask << 1) % 7;
//                    }
                    if (++scanBit == CSCDPIN96DRAMField::getScanVectorBitCount())
                    {
                        if (myOffset > 0)
                        {
                            --myOffset;
                        }
                        if (myOffset == 0)
                        {
                            if (bitsPos == bits.end())
                            {
                                break;                                      
                            }
                            else
                            if (vectorNum + 1 != numScan)
                            {
                                scanBits = *bitsPos++;
                            }
                        }
                        scanBit = 0;
                        ++vectorNum;
                    }
                }
                m_pDPIN96CardImpArrayPtr[brdNum]->writeScanVectorData(scanAddr + stripeNumber, channel, data);
                scanAddr += skip;
            }
        }
        delete [] data;
    }
}

void CSCDPIN96Type::dumpScanVectorData(const csc::VecMemAddr startAddr,
 csc::UINT32 numAddresses, csc::SignalID sigID)
{
	std::vector<Site>*sites = CSCRM_ResMap::getInterface()->getQualifiedSites();
	if (sites->size() > 0 && CSCTesterMode::getInstance()->getTesterMode() ==
	  csc::keOnline) {
		std::vector<CSCRM_ResChannelPair*>*resChannel =
		  CSCRM_ResMap::getInterface()->getResChannel(sigID, sites->front());
		ResID resID = resChannel->front()->getResource();
		Channel channel = resChannel->front()->getChannel();
		UINT32 brdIndex = getSlot(resID);
		UINT32 numData = CSCDPIN96DRAMField::getLinkedRecSize();
		UINT32 *data = new UINT32[numData];
		csc::VecMemAddr addr = startAddr;
		while (numAddresses > 0) {
			std::cout << "Address: " << addr << std::endl;
			m_pDPIN96CardImpArrayPtr[brdIndex]->readScanVectorData(
			  addr, channel, data);
			for (UINT32 i = 0; i < numData; ++i) {
				std::cout << std::hex << *(data + i) << std::dec << " ";
			}
			std::cout << std::endl;
			csc::UINT16 *data16 = reinterpret_cast<csc::UINT16*>(data);
			unsigned int id = *data16 & 0xF;
			std::cout << "Id = " << id << std::endl;
			for (UINT32 i = 0; i < numData; ++i) {
//				std::cout << std::hex << *(data16 + i) << std::dec << " ";
//				std::bitset<16>bits(*(data16 + i));
//				std::cout << bits << std::endl;
			}
			unsigned int wordNum = 0;
			// Skip over the scan ID;
			unsigned int bitNum = CSCDPIN96DRAMField::getScanIdBitCount();
			unsigned int scanBit = 0;
			unsigned int vectorNum = 0;
			unsigned int vector = 0;
			std::vector<csc::UINT32>scanBits;
			unsigned int numScan =
			  CSCDPIN96DRAMField::getNumScanVectorsPerAddress();
			while (vectorNum < numScan) {
				unsigned int bit = (*(data16 + wordNum) & 1 << bitNum) > 0
				  ? 1 : 0;
				if (++bitNum == 16) {
					if (++wordNum == CSCDPIN96DRAMField::getLinkedRecSize()) {
						// Second DRAM address.  Skip the scan ID;
						bitNum = CSCDPIN96DRAMField::getScanIdBitCount();
					} else {
						bitNum = 0;
					}
				}
				vector |= bit << scanBit;
				if (++scanBit == CSCDPIN96DRAMField::getScanVectorBitCount()) {
					std::cout << vector;
					scanBit = 0;
					vector = 0;
					++vectorNum;
				}
			}
			std::cout << std::endl << std::endl;
			++addr;
			--numAddresses;
		}
		delete [] data;
	}
}

void decodeScanBits(const UINT32 recData, const UINT32 cyclesToRead, vector<UINT32>& results)
{
    UINT32 value = recData;
    for (UINT32 cycle = 0; cycle < cyclesToRead; ++cycle)
    {
        results.push_back((value & 0x7));
        value >>= 3;
    }
}

void decodeHalfScanRec(const csc::UINT16* recData, vector<UINT32>& results)
{
    decodeScanBits((recData[0] >> 4) | (recData[1] << 12), 5, results);
    decodeScanBits((recData[1] >> 3) | (recData[2] << 13), 5, results);
    decodeScanBits((recData[2] >> 2) | (recData[3] << 14), 5, results);
    decodeScanBits((recData[3] >> 1), 5, results);
    decodeScanBits(recData[4], 5, results);
    decodeScanBits((recData[4] >> 15) | (recData[5] << 1), 5, results);
    decodeScanBits((recData[5] >> 14) | (recData[6] << 2), 5, results);
    decodeScanBits((recData[6] >> 13), 1, results);
}

void decodeScanRec(const csc::UINT32* recData, vector<UINT32>& results)
{
    decodeHalfScanRec((const csc::UINT16*)recData, results);
    decodeHalfScanRec((const csc::UINT16*)recData + CSCDPIN96DRAMField::getLinkedRecSize(), results);
}

void CSCDPIN96Type::readDSMVectorData(const csc::ResID resID, const csc::Channel channel, 
    const csc::VecMemAddr addr, const csc::UINT32 scanBus, const csc::UINT32 offset, const csc::UINT32 scanMode,
    const csc::CycleCount size, std::vector<csc::UINT32>& bits)
{
    vector<csc::UINT32> recBits;
    recBits.reserve(CSCDPIN96DRAMField::getNumScanVectorsPerAddress());
    bits.reserve(size);

    UINT32 brdNum = getSlot(resID);
    UINT32 data[CSCDPIN96DRAMField::getLinkedRecSize()];
    VecMemAddr scanAddr = addr + scanBus;
    UINT32 skip = (1 << scanMode);

    UINT32 readSize, cycToRead = size;
    UINT32 currOffs = offset;
    while (cycToRead > 0)
    {
        m_pDPIN96CardImpArrayPtr[brdNum]->readScanVectorData(scanAddr, channel, data);
        decodeScanRec(data, recBits);
        if (currOffs + cycToRead < CSCDPIN96DRAMField::getNumScanVectorsPerAddress())
        {
            readSize = cycToRead;
        }
        else
        {
            readSize = CSCDPIN96DRAMField::getNumScanVectorsPerAddress() - currOffs;
        }
        for (UINT32 bit = 0; bit < readSize; bit++)
        {
            bits.push_back(recBits[currOffs + bit]);
        }
        currOffs = 0;
        cycToRead -= readSize;
        scanAddr += skip;
        recBits.clear();
    }
}

void setScanRecCycle(const csc::UINT32 offset, const csc::UINT32 value, csc::UINT32* data)
{
    csc::UINT16* recData = (csc::UINT16*)data;
    csc::UINT32 bitOffs;
    if (offset < CSCDPIN96DRAMField::getNumScanVectorsPerAddress() / 2)
    {
        bitOffs = offset;
    }
    else
    {
        recData += CSCDPIN96DRAMField::getLinkedRecSize();
        bitOffs = offset - (CSCDPIN96DRAMField::getNumScanVectorsPerAddress() / 2);
    }
    csc::UINT32 wordNo = ((bitOffs * 3) + 4) / 16;
    csc::UINT32 wordOffs = ((bitOffs * 3) + 4) % 16;
    recData[wordNo] &= ~(0x7 << wordOffs);
    recData[wordNo] |= ((value & 0x7) << wordOffs);
    if (wordOffs == 14)
    {
        recData[wordNo + 1] &= 0xFFFE;
        recData[wordNo + 1] |= ((value & 0x7) >> 2);
    }
    else
    if (wordOffs == 15)
    {
        recData[wordNo + 1] &= 0xFFFC;
        recData[wordNo + 1] |= ((value & 0x7) >> 1);
    }
}

void CSCDPIN96Type::writeDSMVectorData(const csc::ResID resID, const csc::Channel channel, 
    const csc::VecMemAddr addr, const csc::UINT32 scanBus, const csc::UINT32 offset, const csc::UINT32 scanMode,
    const std::vector<csc::UINT32>& bits, bool writeScanID)
{
    UINT32 brdNum = getSlot(resID);
    UINT32 data[CSCDPIN96DRAMField::getLinkedRecSize()];
	
	//initalize data
	for(int i = 0 ; i < CSCDPIN96DRAMField::getLinkedRecSize() ; ++i)
		data[i] = 0;
	
    VecMemAddr scanAddr = addr + scanBus;
    UINT32 skip = (1 << scanMode);

    UINT32 writeSize, cycToWrite = bits.size();
    UINT32 currOffs = offset;
    vector<csc::UINT32>::const_iterator iter = bits.begin();
    while (cycToWrite > 0)
    {
        // Assuming that the caller wants to write all the vector data together with ScanID, when
        // writeScanID is set. Skiping the read will make the function run faster in that case.
        if(!writeScanID)
        {
            m_pDPIN96CardImpArrayPtr[brdNum]->readScanVectorData(scanAddr, channel, data);
        }
        if (currOffs + cycToWrite < CSCDPIN96DRAMField::getNumScanVectorsPerAddress())
        {
            writeSize = cycToWrite;
        }
        else
        {
            writeSize = CSCDPIN96DRAMField::getNumScanVectorsPerAddress() - currOffs;
        }
        for (UINT32 bit = 0; bit < writeSize; bit++)
        {
            setScanRecCycle(currOffs + bit, *iter, data);
            ++iter;
        }
        if(writeScanID)
        {
            csc::UINT16* recData = (csc::UINT16*)data;
            *recData &= 0xFFF0;
            *recData |= scanBus;
            recData += CSCDPIN96DRAMField::getLinkedRecSize();
            *recData &= 0xFFF0;
            *recData |= scanBus;
        }
        m_pDPIN96CardImpArrayPtr[brdNum]->writeScanVectorData(scanAddr, channel, data);
        currOffs = 0;
        cycToWrite -= writeSize;
        scanAddr += skip;
    }
}

void CSCDPIN96Type::initScanBusID(csc::SignalID sigID, const csc::VecMemAddr startAddr,csc::UINT32 numAddr, csc::UINT32 scanBusID)
{
    vector<csc::ResID> resIDList;  
    vector<csc::ResID>::const_iterator index;
    int brdIndex = 0;
    bool status = true;
    // Get list of resources associated with specified signal ID for 
    // all sites.
    m_pRsMap->getResources(sigID, true, resIDList);
  
    for( index = resIDList.begin(); 
	 index != resIDList.end(); 
	 ++index ){
	status = getBrdIndexByResID(*index, brdIndex);
    
	if(status != true) {
	    CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::initScanBusID() - Can't get resource information by resource ID.");
	    e.setFormattedMessage(e.getFormat());
	    THROW_FORMAT(e);               
	}        
	if(m_pDPIN96CardImpArrayPtr[brdIndex] != 0){
	    m_pDPIN96CardImpArrayPtr[brdIndex]->initScanBusID(startAddr, numAddr, scanBusID);
	}
    }
}

void CSCDPIN96Type::getDPIN96VMCInstruction(const csc::VecMemAddr addr,
					    enum CSC::DMD::DPIN96VMCOpCode& opCode, csc::UINT32& operand)
{
    if (m_pVecUsedCardIndex->size() > 0)
    {
	int brdIndex = static_cast <int>( *m_pVecUsedCardIndex->begin());
        m_pDPIN96CardImpArrayPtr[brdIndex]->getDPIN96VMCInstruction(addr,opCode, operand);;
    }
}

void CSCDPIN96Type::setDPIN96VMCInstruction(const csc::VecMemAddr addr,
					    enum CSC::DMD::DPIN96VMCOpCode opCode, 
					    csc::UINT32 operand, 
					    enum CSC::DMD::DPIN96VMCCond cond)
    
{
    for (std::vector<int>::const_iterator pos = m_pVecUsedCardIndex->begin();
	  pos != m_pVecUsedCardIndex->end(); ++pos) {
        if (m_pDPIN96CardImpArrayPtr[*pos] != 0) {
            m_pDPIN96CardImpArrayPtr[*pos]->setDPIN96VMCInstruction(addr, opCode, operand, cond);
        }
    }
}


bool CSCDPIN96Type::isBoardIndexActive(int brdIndex) const
{
    return (m_pDPIN96CardImpArrayPtr[brdIndex] && 
	    (find(m_pVecUsedCardIndex->begin(), m_pVecUsedCardIndex->end(), brdIndex) != m_pVecUsedCardIndex->end()));
}

void CSCDPIN96Type::writeVectorData(const VecMemAddr addr, const vector<SignalID>& arrSigID, 
    const vector<csc::UINT32>& bits, bool bQualifiedSitesOnly)
{
    CSCRM_ResMap* pResMap = CSCRM_ResMap::getInterface();
	DPIN96TypeVectorDataInfo vectorData( const_cast<CSCDPIN96Type*>(this), addr, arrSigID, bits );

    if (bQualifiedSitesOnly)
    {
        vector<Site>* sites = pResMap->getQualifiedSites();
        vector<Site>::iterator iterSite;
        for (iterSite = sites->begin(); iterSite != sites->end(); ++iterSite) 
        {
            vectorData.update(*iterSite);
        }
    }
    else
    {
        for (Site site = 0; site < pResMap->getSiteCount(); ++site) 
        {
            vectorData.update(site);
        }
    }
                       
	vectorData.write2HW();
}


void CSCDPIN96Type::setVmcLoadAddress( csc::SignalID sigID, unsigned int vmcStartAddress )
{
    vector<int> brdIndexList;

    getSlotIndexList ( "setAcCalNameEnumMap", sigID, brdIndexList );

    vector<int>::iterator brdIndexItor = brdIndexList.begin ( );

    for( ; brdIndexItor != brdIndexList.end( ); ++brdIndexItor ){

	int brdIndex = *brdIndexItor;
	if( m_pDPIN96CardImpArrayPtr[brdIndex] != 0 ) {
	    m_pDPIN96CardImpArrayPtr[brdIndex]->setVmcLoadAddress ( vmcStartAddress );
						
	}

    }
}


void CSCDPIN96Type::readLoopCount(const VecMemAddr addr, UINT32& uiLoopCount)
{
    if (m_pVecUsedCardIndex->size() > 0)
    {
	int brdIndex = static_cast <int>( *m_pVecUsedCardIndex->begin());
        m_pDPIN96CardImpArrayPtr[brdIndex]->readLoopCount(addr, uiLoopCount);
    }
}

void CSCDPIN96Type::writeLoopCount(const VecMemAddr addr, UINT32 uiLoopCount)
{
    vector<int>::const_iterator index;
    for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index)
    {
        if (m_pDPIN96CardImpArrayPtr[*index])
        {
            m_pDPIN96CardImpArrayPtr[*index]->writeLoopCount(addr, uiLoopCount);
        }
    }
}

bool CSCDPIN96Type::isLoopStart(const csc::VecMemAddr addr)
{
    bool loopStart = false;
    if (m_pVecUsedCardIndex->size() > 0)
    {
	int brdIndex = static_cast <int>( *m_pVecUsedCardIndex->begin());
        loopStart = m_pDPIN96CardImpArrayPtr[brdIndex]->isLoopStart(addr);
    }
    return loopStart;
}

bool CSCDPIN96Type::isLoopEnd(const csc::VecMemAddr addr)
{
    bool loopEnd = false;
    if (m_pVecUsedCardIndex->size() > 0)
    {
	int brdIndex = static_cast <int>( *m_pVecUsedCardIndex->begin());
        loopEnd = m_pDPIN96CardImpArrayPtr[brdIndex]->isLoopEnd(addr);
    }
    return loopEnd;
}

bool CSCDPIN96Type::isScan(const csc::VecMemAddr addr)
{
    bool scan = false;
    if (m_pVecUsedCardIndex->size() > 0)
    {
	int brdIndex = static_cast <int>( *m_pVecUsedCardIndex->begin());
        scan = m_pDPIN96CardImpArrayPtr[brdIndex]->isScan(addr);
    }
    return scan;
}

bool CSCDPIN96Type::isIdle(const csc::VecMemAddr addr)
{
    bool bIdle = false;
    if (m_pVecUsedCardIndex->size() > 0)
    {
	int brdIndex = static_cast <int>( *m_pVecUsedCardIndex->begin());
        bIdle = m_pDPIN96CardImpArrayPtr[brdIndex]->isIdle(addr);
    }
    return bIdle;
}

void CSCDPIN96Type::getICSBits(const VecMemAddr addr, UINT32& uiICS)
{
    if (m_pVecUsedCardIndex->size() > 0)
    {
	int brdIndex = static_cast <int>( *m_pVecUsedCardIndex->begin());
        m_pDPIN96CardImpArrayPtr[brdIndex]->getICSBits(addr, uiICS);
    }
}

void CSCDPIN96Type::setICSBits(const VecMemAddr addr, bool* pIBit, bool* pCBit, bool* pSBit)
{
    vector<int>::const_iterator index;
    for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index)
    {
        if (m_pDPIN96CardImpArrayPtr[*index])
        {
            m_pDPIN96CardImpArrayPtr[*index]->setICSBits(addr, pIBit, pCBit, pSBit);
        }
    }
}


void CSCDPIN96Type::enableCaptureSegments(const vector<VecMemAddr> &startAddrList, 
                                          const vector<VecMemAddr> &endAddrList,
                                          csc::SignalID &signalID, 
					  CSCDCMMode& dcmScrmableMode )
{
#if 0  
  std::vector<csc::ResID> resIDList;
  std::vector<csc::ResID>::const_iterator resID_iter;
  vector<csc::Channel>* pChannels;
  vector<csc::Channel>::reverse_iterator channelIter;
  m_pRsMap->getResources(signalID, true, resIDList);
  //UINT32 maxSiteNum =m_pRsMap->getSiteCount();
  
  int brdIndex = 0;
  int siteNum  = 0;
  for( resID_iter  = resIDList.begin();
       resID_iter != resIDList.end();
       ++resID_iter ){
    pChannels = m_pRsMap->getChannels(*resID_iter, signalID, siteNum);
    
    
    if( pChannels ) {
      
      std::vector<csc::ResID> vecResID;
      std::vector<csc::Channel> vecChannels;
      
      //construct dest resource ID List 
      //reverse iterator is needed, because the sequence of channel vector
      //is reversed order from our STIL compiler
      for( channelIter  =  pChannels->rbegin();
	   channelIter !=  pChannels->rend();
	   ++channelIter ) {
	vecResID.push_back( *resID_iter );
	vecChannels.push_back( *channelIter );
      }
      
      if (getBrdIndexByResID(*resID_iter, brdIndex) ){
	m_pDPIN96CardImpArrayPtr[brdIndex]->enableCaptureSegments( startAddrList, 
								   endAddrList,
								   signalID, 
								   dcmScrmableMode,
								   vecResID, 
								   (*pChannels) );
      }        
    }
    //siteNumn++;
  }
#endif
}

void CSCDPIN96Type::enableCaptureSegments(
    const vector<VecMemAddr> &startAddrList,
	const vector<VecMemAddr> &endAddrList,
	csc::SignalID &signalID,
    const vector<CSC::DMD::CSCCaptureMode> &captureModeList,
    const vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycleList)
{
  std::vector<csc::ResID> resIDList;
  std::vector<csc::ResID>::const_iterator resID_iter;
  m_pRsMap->getResources(signalID, true, resIDList);
  int  brdIndex = 0;

  for( resID_iter = resIDList.begin();
       resID_iter != resIDList.end();
       ++resID_iter ) {
    if (getBrdIndexByResID(*resID_iter, brdIndex) ){
      m_pDPIN96CardImpArrayPtr[brdIndex]->enableCaptureSegments(startAddrList,endAddrList, captureModeList, captureMatchCycleList);
    }
  }

}


void CSCDPIN96Type::enableCaptureSegments(
                                    const vector<VecMemAddr> &startAddrList,
                                    const vector<VecMemAddr> &endAddrList,
                                    const vector<ResID>      &resIDList,
                                    const vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                                    const vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycleList)
{
    std::vector<csc::ResID>::const_iterator resID_iter;
    int  brdIndex = 0;

    for( resID_iter = resIDList.begin();
         resID_iter != resIDList.end();
         ++resID_iter ) {
        if (getBrdIndexByResID(*resID_iter, brdIndex) ){
            m_pDPIN96CardImpArrayPtr[brdIndex]->enableCaptureSegments( startAddrList,
                                                                       endAddrList, 
                                                                       captureModeList, 
                                                                       captureMatchCycleList);
        }
    }
}



void CSCDPIN96Type::enableCaptureSegments(const vector<VecMemAddr> &startAddrList,
                                          const vector<VecMemAddr> &endAddrList,
                                          const vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                                          const vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycleList)
{  
  vector<int>::const_iterator index;
  for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index){
      if (m_pDPIN96CardImpArrayPtr[*index]) {
          m_pDPIN96CardImpArrayPtr[*index]->enableCaptureSegments(startAddrList,endAddrList, captureModeList, captureMatchCycleList);
      }
  }
}


void CSCDPIN96Type::enableCaptureSegments(const vector<VecMemAddr> &startAddrList,
					  const vector<VecMemAddr> &endAddrList ) 
{  
  vector<int>::const_iterator index;
  for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index){
      if (m_pDPIN96CardImpArrayPtr[*index])
	{
	  m_pDPIN96CardImpArrayPtr[*index]->enableCaptureSegments(startAddrList,endAddrList );
	}
    }
}

void CSCDPIN96Type::enableCaptureSegments(const vector<VecMemAddr> &addrList)
{
  vector<int>::const_iterator index;
  for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index){
      if (m_pDPIN96CardImpArrayPtr[*index])
        {
          m_pDPIN96CardImpArrayPtr[*index]->enableCaptureSegments(addrList);
        }
    }
}


void CSCDPIN96Type::disableCaptureSegments(
    const vector<VecMemAddr> &startAddrList, 
	const vector<VecMemAddr> &endAddrList,
	csc::SignalID &signalID,
    const vector<CSC::DMD::CSCCaptureMode> &captureModeList,
    const vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycleList)
{
  std::vector<csc::ResID> resIDList;
  std::vector<csc::ResID>::const_iterator resID_iter;
  m_pRsMap->getResources(signalID, true, resIDList);
  int  brdIndex = 0;

  for( resID_iter = resIDList.begin();
       resID_iter != resIDList.end();
       ++resID_iter ) {
    if (getBrdIndexByResID(*resID_iter, brdIndex) ){
      m_pDPIN96CardImpArrayPtr[brdIndex]->disableCaptureSegments(startAddrList,endAddrList, captureModeList, captureMatchCycleList);
    }
  }

}

void 
CSCDPIN96Type::disableCaptureSegments(const std::vector<csc::VecMemAddr> &startAddrList, 
                               const std::vector<csc::VecMemAddr> &endAddrList,
                               const std::vector<csc::ResID>      &resIDList,
                               const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                               const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycleList )
{
    std::vector<csc::ResID>::const_iterator resID_iter;
    int  brdIndex = 0;

    for( resID_iter = resIDList.begin();
         resID_iter != resIDList.end();
         ++resID_iter ) {
        if (getBrdIndexByResID(*resID_iter, brdIndex) ){
            m_pDPIN96CardImpArrayPtr[brdIndex]->disableCaptureSegments( startAddrList,
                                                                        endAddrList, 
                                                                        captureModeList, 
                                                                        captureMatchCycleList );
        }
    }
}


void CSCDPIN96Type::disableCaptureSegments(const vector<VecMemAddr> &startAddrList,
                                           const vector<VecMemAddr> &endAddrList,
                                           const vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                                           const vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycleList)
{  
  vector<int>::const_iterator index;
  for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index){
      if (m_pDPIN96CardImpArrayPtr[*index]) {
          m_pDPIN96CardImpArrayPtr[*index]->disableCaptureSegments(startAddrList,endAddrList, captureModeList, captureMatchCycleList);
      }
  }
}

void CSCDPIN96Type::disableCaptureSegments(const vector<VecMemAddr> &startAddrList, 
					                       const vector<VecMemAddr> &endAddrList)
{  
  vector<int>::const_iterator index;
  for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index){
         if (m_pDPIN96CardImpArrayPtr[*index])
         {
             m_pDPIN96CardImpArrayPtr[*index]->disableCaptureSegments(startAddrList,endAddrList );
         }
     }
}

void CSCDPIN96Type::disableCaptureSegments(const vector<VecMemAddr> &addrList)
{
    vector<int>::const_iterator index;
    for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index){
        if (m_pDPIN96CardImpArrayPtr[*index]) {
            m_pDPIN96CardImpArrayPtr[*index]->disableCaptureSegments(addrList);
         }
    }
}

void CSCDPIN96Type::setCaptureStorePtr(csc::VecMemAddr vecAddr )
{
  vector<int>::const_iterator index;
  for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index){
    if (m_pDPIN96CardImpArrayPtr[*index])
      {
	m_pDPIN96CardImpArrayPtr[*index]->setCaptureStorePtr( vecAddr );
      }
  }
}

csc::VecMemAddr CSCDPIN96Type::getCaptureStorePtr()
{
    if (m_pVecUsedCardIndex->size() > 0)
    {
	int brdIndex = static_cast <int>( *m_pVecUsedCardIndex->begin());
        return m_pDPIN96CardImpArrayPtr[brdIndex]->getCaptureStorePtr();
    }
    return (csc::VecMemAddr) 0;
}

csc::UINT32 CSCDPIN96Type::getCaptureCycleCount()
{
    if (m_pVecUsedCardIndex->size() > 0)
    {
	int brdIndex = static_cast <int>( *m_pVecUsedCardIndex->begin());
        return m_pDPIN96CardImpArrayPtr[brdIndex]->getCaptureCycleCount();
    }
    return 0;
}

csc::UINT32 CSCDPIN96Type::getCaptureCycleCount(csc::SignalID sigID)
{

    std::vector<csc::ResID> resIDList;
    std::vector<csc::ResID>::const_iterator resID_iter;
    m_pRsMap->getResources(sigID, true, resIDList);

    int brdIndex = 0;
    for( resID_iter  = resIDList.begin();
         resID_iter != resIDList.end();
         ++resID_iter ){
        if (getBrdIndexByResID(*resID_iter, brdIndex) ){
	    // This function doesn't pin point single VMC.
	    // Instead checks for both VMC0 and VMC1 and errors out when these number don't agree.
	    return (m_pDPIN96CardImpArrayPtr[brdIndex]->getCaptureCycleCount()); // Note that this function doesn't take sigID as parameter!!!
        }
    }
    return 0;
}

csc::UINT32 CSCDPIN96Type::getFailedCycleCount(csc::SignalID sigID)
{
    int brdIndex;
    csc::Channel chanNum;

    bool status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if (status == true) {
        if (m_pDPIN96CardImpArrayPtr[brdIndex]) {
	  return m_pDPIN96CardImpArrayPtr[brdIndex]->getFailedCycleCount(chanNum); // VMC_CAPTURE_COUNT_FC
        }
    }
    return 0;
}

csc::UINT32 CSCDPIN96Type::getCapturedCycleCount_DC(csc::SignalID sigID)
{
    int brdIndex;
    csc::Channel chanNum;

    bool status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if (status == true) {
        if (m_pDPIN96CardImpArrayPtr[brdIndex]) {
            return m_pDPIN96CardImpArrayPtr[brdIndex]->getCapturedCycleCount_DC(chanNum); // VMC_CAPTURE_COUNT_DC
        }
    }
    return 0;
}


csc::UINT32 CSCDPIN96Type::getCapturedCycleCount_TOTAL_BySite(const csc::UINT32 siteNum, csc::SignalID sigID)
{
    int brdIndex;
    csc::Channel chanNum;

    bool status = getSpecifiedSiteChanBySig(siteNum, sigID, brdIndex, chanNum);
    if (status == true) {
        if (m_pDPIN96CardImpArrayPtr[brdIndex]) {
            return m_pDPIN96CardImpArrayPtr[brdIndex]->getCapturedCycleCount_TOTAL(chanNum); // VMC_CAPTURE_COUNT
        }
    }
    return 0;
}


csc::UINT32 CSCDPIN96Type::getCapturedCycleCount_TOTAL(csc::SignalID sigID)
{
    int brdIndex;
    csc::Channel chanNum;

    bool status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if (status == true) {
        if (m_pDPIN96CardImpArrayPtr[brdIndex]) {
            return m_pDPIN96CardImpArrayPtr[brdIndex]->getCapturedCycleCount_TOTAL(chanNum); // VMC_CAPTURE_COUNT
        }
    }
    return 0;
}



void CSCDPIN96Type::getCaptureDataBySite( const csc::UINT32 siteNum, 
					  const csc::UINT32 startAddr, 
					  const csc::UINT32 vecCount, 
					  csc::UINT32 *data,
					  const csc::SignalID sigID, 
					  const CSCDCMMode dcmMode,
					  const CSC::Services::DCMFilterMode filterMode,
					  const CSC::Services::DCMRecordSize recSize,
					  const csc::UINT32 scrambleBitCount_Row,
					  const csc::UINT32 scrambleBitCount_Column,
					  const csc::UINT32 scrambleBitCount_IO
					  )
{
    //START_FUNC_TIMER(0)
    std::vector<csc::ResID> resIDList;
    std::vector<csc::ResID>::const_iterator resID_iter;
    vector<csc::Channel>* pChannels;
    vector<csc::Channel>::reverse_iterator channelIter;


    m_pRsMap->getResources(sigID, true, resIDList);


    int brdIndex = 0;
    for( resID_iter  = resIDList.begin();
         resID_iter != resIDList.end();
         ++resID_iter ){
        pChannels = m_pRsMap->getChannels(*resID_iter, sigID, siteNum);
        if (!pChannels)// this signal doesn't have any channel assigned to it for given resource/site 
            continue;

        std::vector<csc::ResID> vecResID;
        std::vector<csc::Channel> vecChannels;
        vecChannels.clear();

        //construct dest resource ID List for convCaptureBuf() fuction 
        //reverse iterator is needed, because the sequence of channel vector
        //is reversed order from our STIL compiler
        for( channelIter  =  pChannels->rbegin();
             channelIter !=  pChannels->rend();
             ++channelIter ) {
            vecResID.push_back( *resID_iter );
            vecChannels.push_back( *channelIter );
        }

        if (getBrdIndexByResID(*resID_iter, brdIndex) ){
            m_pDPIN96CardImpArrayPtr[brdIndex]->getCaptureDataBySite( startAddr, 
                                vecCount, data,
                                vecResID, (*pChannels),
			        dcmMode, filterMode, recSize,
				scrambleBitCount_Row,scrambleBitCount_Column, scrambleBitCount_IO
				);
        }        
    }
    //STOP_FUNC_TIMER("DPIN96Type::getCaptureDataBySite_pnter", 0)
}

// vecElemSigID is vector of elemental signal id
void CSCDPIN96Type::getFCMDataBySite( const csc::UINT32 siteNum,
				      vector<SignalID> &vecElementalSigID,
				      CSCDF_FailDataCol *&pFailDataCol )
{


  CSCRM_ResMap* pResMap = CSCRM_ResMap::getInterface();
  int brdIndex;
  
  vector<csc::ResID>   vecResID;
  
  vector<Site>* pSites = pResMap->getQualifiedSites();
  vector<Site>::iterator iter;
  iter = find( pSites->begin(), pSites->end(), siteNum );
  if( iter == pSites->end() ) {
    CSCErrorNotAQualifiedSiteException e("CSCDPIN96Type::getFCMDataBySite- invalid site number");
    e.setFormattedMessage(e.getFormat(), "getFCNDataBySite", siteNum);
    THROW_FORMAT(e);
  }
  

  if (pSites->size() > 0){
    
    vector<csc::ResID> resIDList;
    vector<csc::ResID>::const_iterator resID_iter;
    
    //vector<csc::Channel>* pChannels;
    //vector<csc::Channel>::reverse_iterator channelIter;
    
    //vector<csc::SignalID>::const_iterator sig_iter;

    // multi map between resource id to channel
    multimap<csc::ResID, csc::Channel> mapChannel;
    multimap<csc::ResID, csc::Channel>::iterator mapChannelIter;
    
    // multi map between reource id to elemental signal id
    multimap<csc::ResID, csc::SignalID> mapSigID;
    multimap<csc::ResID, csc::SignalID>::iterator mapSigIter;

    sortElementalSigIDByResource( vecElementalSigID,
				  siteNum,
				  vecResID,
				  mapSigID,
				  mapChannel );

    /*
    // The following loop tries to sort signal id by resource id
    // Given vector of elemental signal id
    // creat multimap of resource id to channel
    for( sig_iter = vecElementalSigID.begin();
         sig_iter != vecElementalSigID.end();
         ++sig_iter ) {

        m_pRsMap->getResources(*sig_iter, true, resIDList);
	
        csc::ResID tempResID;
        for( resID_iter  = resIDList.begin();
             resID_iter != resIDList.end();
             ++resID_iter ) {
	  
	  pChannels = m_pRsMap->getChannels(*resID_iter, *sig_iter, siteNum);
	  if( pChannels ) {
            
	    if( pChannels->size() > 1 ) {
	      char tempBuff[32];
	      CSCErrorWaveSchemeNonElementalSigName e ("CSCDPIN96Type::getFCMData- invalid non elemental sigID");
	      sprintf( tempBuff, "ID Num %x", *sig_iter );
	      e.setFormattedMessage(e.getFormat(), tempBuff);
	      THROW_FORMAT(e);
	    }
	    
	    vector<csc::Channel>::reverse_iterator channelIter;
	    for( channelIter  =  pChannels->rbegin();
		 channelIter !=  pChannels->rend();
		 ++channelIter ) {
	      mapChannel.insert(make_pair(*resID_iter, *channelIter ));	  
	      vector<ResID>::iterator pos = find( vecResID.begin(), vecResID.end(), *resID_iter ); 
	      if( pos == vecResID.end() ) {
		vecResID.push_back( *resID_iter );
	      }
	    }
	     
            mapSigID.insert(make_pair(*resID_iter, *sig_iter));
	  } // if pChannels	  
        } // for resID_iter
    } // for sig_iter  
    
    */
    
      
    for( resID_iter = vecResID.begin();
	 resID_iter != vecResID.end();
	 ++resID_iter ) {
      vector<csc::Channel> vecChannel;
      vector<ResID> vecCurrResID;
      vector<SignalID> vecCurrElementalSig;
      for( mapChannelIter  = mapChannel.lower_bound( *resID_iter );
	   mapChannelIter != mapChannel.upper_bound( *resID_iter );
	   ++mapChannelIter ) {
	vecChannel.push_back( mapChannelIter->second );
	vecCurrResID.push_back( mapChannelIter->first );	
      }
      
      for( mapSigIter =  mapSigID.lower_bound( *resID_iter );
	   mapSigIter != mapSigID.upper_bound( *resID_iter );
	   ++mapSigIter ) {
	vecCurrElementalSig.push_back( mapSigIter->second );
      }
      
      //define DEBUG_MULTI_WAVE

      
      if ( getBrdIndexByResID(*resID_iter, brdIndex) ){

	m_pDPIN96CardImpArrayPtr[brdIndex]->getFCMDataBySite( vecCurrElementalSig,
							      vecCurrResID, 
							      vecChannel,
							      pFailDataCol);
      }
      
      vecChannel.clear();
      vecCurrResID.clear();
      vecCurrElementalSig.clear();

    }

 
  } // if pSites
  else {
    CSCErrorServicesInvalidQualifySiteCnt e("DPIN96Type::getFCMDataBySite");
    e.setFormattedMessage( e.getFormat(), pSites->size()); 
    THROW_FORMAT(e); 
  }

}

void CSCDPIN96Type::sortElementalSigIDByResource(  std::vector<csc::SignalID>& vecElementalSigID,
						   csc::UINT32 siteNum,
						   std::vector<csc::ResID>& vecResID,
						   std::multimap<csc::ResID, csc::SignalID> &mapSigID,
						   std::multimap<csc::ResID, csc::Channel> &mapChannel )
{
  
  vector<csc::SignalID>::const_iterator sig_iter;
  vector<csc::ResID> resIDList;
  vector<csc::ResID>::const_iterator resID_iter;

  vector<csc::Channel>* pChannels;  
  // The following loop tries to sort signal id by resource id
  // Given vector of elemental signal id
  // creat multimap of resource id to channel
  for( sig_iter = vecElementalSigID.begin();
       sig_iter != vecElementalSigID.end();
       ++sig_iter ) {
    
    m_pRsMap->getResources(*sig_iter, true, resIDList);
    
    for( resID_iter  = resIDList.begin();
	 resID_iter != resIDList.end();
	 ++resID_iter ) {
      
      pChannels = m_pRsMap->getChannels(*resID_iter, *sig_iter, siteNum);
      if( pChannels ) {
	
	if( pChannels->size() > 1 ) {
	  char tempBuff[32];
	  CSCErrorWaveSchemeNonElementalSigName e ("CSCDPIN96Type:::sortElementalSigIDByResource- invalid non elemental sigID");
	  sprintf( tempBuff, "ID Num %x", (unsigned int) *sig_iter );
	  e.setFormattedMessage(e.getFormat(), tempBuff);
	  THROW_FORMAT(e);
	}
	
	vector<csc::Channel>::reverse_iterator channelIter;
	for( channelIter  =  pChannels->rbegin();
	     channelIter !=  pChannels->rend();
	     ++channelIter ) {
	  mapChannel.insert(make_pair(*resID_iter, *channelIter ));	  
	  vector<ResID>::iterator pos = find( vecResID.begin(), vecResID.end(), *resID_iter ); 
	  if( pos == vecResID.end() ) {
	    vecResID.push_back( *resID_iter );
	  }
	}
	
	mapSigID.insert(make_pair(*resID_iter, *sig_iter));
      } // if pChannels	  
    } // for resID_iter
  } // for sig_iter      
}

void CSCDPIN96Type::getCaptureData_96bit_BySite(  const csc::UINT32 siteNum ,
						  const csc::UINT32 startAddr,
						  const csc::UINT32 vecCount,
						  csc::SignalID signalID, 
						  csc::UINT32 *pData )
{
    std::vector<csc::ResID> resIDList;
    std::vector<csc::ResID>::const_iterator resID_iter;
    vector<csc::Channel>* pChannels;
    vector<csc::Channel>::reverse_iterator channelIter;
        
    m_pRsMap->getResources(signalID, true, resIDList);        
    int brdIndex = 0;
    csc::UINT32 dataSize =0;

    for( resID_iter  = resIDList.begin();
         resID_iter != resIDList.end();
         ++resID_iter ){
        pChannels = m_pRsMap->getChannels(*resID_iter, signalID, siteNum);
        if (!pChannels)
            continue;
	
        std::vector<csc::ResID> vecResID;
        std::vector<csc::Channel> vecChannels;
        vecChannels.clear();
	
	
        for( channelIter  =  pChannels->rbegin();
             channelIter !=  pChannels->rend();
             ++channelIter ) {
	  vecResID.push_back( *resID_iter );
	  vecChannels.push_back( *channelIter );
        }
	
        if (getBrdIndexByResID(*resID_iter, brdIndex) ){
	  m_pDPIN96CardImpArrayPtr[brdIndex]->getCaptureData_96bit_BySite( startAddr, 
									   vecCount, 
									   pData,
									   dataSize,
									   vecResID, 
									   *pChannels);
        }        
    }

}

void CSCDPIN96Type::getActualWaveSchemeBySite( const csc::UINT32 siteNum,
					       csc::VecMemAddr startAddr, 
					       csc::VecMemAddr vecCount, 
					       std::vector<csc::SignalID> &vecElementalSigID,
					       std::vector<double> &vecLevels,
					       double deltaTime,
					       csc::UINT32 nSample,
					       csc::CycleCount startCyc,
					       csc::CycleCount cycSize,
					       CSCWaveSchemePerSite *&pSchemePerSite
					       )
{

  CSCRM_ResMap* pResMap = CSCRM_ResMap::getInterface();
  int brdIndex;
  
  vector<csc::ResID>   vecResID;

  
  vector<Site>* pSites = pResMap->getQualifiedSites();
  vector<Site>::iterator iter;
  iter = find( pSites->begin(), pSites->end(), siteNum );
  if( iter == pSites->end() ) {
    CSCErrorNotAQualifiedSiteException e("CSCDPIN96Type::getActualWaveSchemeBySite- invalid site number");
    e.setFormattedMessage(e.getFormat(), "getActualWaveSchemeBySite", siteNum);
    THROW_FORMAT(e);
  }
  

  if (pSites->size() > 0){
    
    multimap<csc::ResID, csc::SignalID> mapSigID;
    multimap<csc::ResID, csc::SignalID>::iterator mapSigIter;
    multimap<csc::ResID, csc::Channel>  mapChannel;
    multimap<csc::ResID, csc::Channel>::iterator mapChannelIter;
    vector<csc::ResID> vecResID;
    vector<csc::ResID>::iterator resID_iter;
    sortElementalSigIDByResource(  vecElementalSigID,
				   siteNum,
				   vecResID,
				   mapSigID,
				   mapChannel );
    
    for( resID_iter = vecResID.begin();
	 resID_iter != vecResID.end();
	 ++resID_iter ) {
      vector<ResID>    vecCurrResID;
      vector<SignalID> vecCurrElementalSig;
      vector<csc::Channel> vecCurrChannel;
      for( mapChannelIter  = mapChannel.lower_bound( *resID_iter );
	   mapChannelIter != mapChannel.upper_bound( *resID_iter );
	   ++mapChannelIter ) {
	vecCurrChannel.push_back( mapChannelIter->second );
	vecCurrResID.push_back( mapChannelIter->first );	
      }
      
      for( mapSigIter =  mapSigID.lower_bound( *resID_iter );
	   mapSigIter != mapSigID.upper_bound( *resID_iter );
	   ++mapSigIter ) {
	vecCurrElementalSig.push_back( mapSigIter->second );
      }
                  
      if ( getBrdIndexByResID(*resID_iter, brdIndex) ){	
	m_pDPIN96CardImpArrayPtr[brdIndex]->getActualWaveSchemeBySite( siteNum,
								       startAddr, 
								       vecCount, 
								       vecCurrElementalSig,
								       vecCurrResID, 
								       vecCurrChannel,
								       vecLevels,
								       deltaTime,
								       nSample,
								       startCyc,
								       cycSize,
								       pSchemePerSite );
      }      
      vecCurrChannel.clear();
      vecCurrResID.clear();
      vecCurrElementalSig.clear();    
    } // for resID_iter


  } else {
      CSCErrorServicesInvalidQualifySiteCnt e("DPIN96Type:::getActualWaveSchemeBySite");
      e.setFormattedMessage( e.getFormat(), pSites->size()); 
      THROW_FORMAT(e); 
      
  }
  
  
}

void CSCDPIN96Type::getPeriodByVecMem( csc::CycleCount cycOffset, 
				       std::vector<csc::VecMemAddr> &vecCycMemAddr,
				       CSCWaveSchemePerSite *&pSchemePerSite )
{
  
  if( m_pVecUsedCardIndex->size() > 0 ) {
    // The period image is same accross the boards
    int brdIndex = static_cast <int>( *m_pVecUsedCardIndex->begin());
    m_pDPIN96CardImpArrayPtr[brdIndex]->getPeriodByVecMem( cycOffset, 
							   vecCycMemAddr, 
							   pSchemePerSite );
  
  }
}

void CSCDPIN96Type::setADCDelay (const double delay)
{
    DPIN96ConcurrentCache * psc = perSectionCache();
    psc->m_dADCDelay = delay;
}


void CSCDPIN96Type::getADCDelay (double& delay)
{
    DPIN96ConcurrentCache * psc = perSectionCache();
    delay = psc->m_dADCDelay;
}
/*
void CSCDPIN96Type::addSeqBuffer(const csc::ResID resID, const VecMemAddr startAddr, 
                                     char* pBuffer, UINT32 uiBufSize)
{
    int brdIndex;
    getBrdIndexByResID(resID, brdIndex);
    if (m_pDPIN96CardImpArrayPtr[brdIndex])
    {
        m_pDPIN96CardImpArrayPtr[brdIndex]->addSeqBuffer(startAddr, pBuffer, uiBufSize);
    }
}

void CSCDPIN96Type::getSeqBuffers(const csc::ResID resID, map<VecMemAddr, BufSizePair*>& mapBuffers)
{
    int brdIndex;
    getBrdIndexByResID(resID, brdIndex);
    if (m_pDPIN96CardImpArrayPtr[brdIndex])
    {
        m_pDPIN96CardImpArrayPtr[brdIndex]->getSeqBuffers(mapBuffers);
    }
}

void CSCDPIN96Type::modifySeqBuffer(const csc::ResID resID, const VecMemAddr startAddr, char* pBuffer, UINT32 uiBufSize)
{
    int brdIndex;
    getBrdIndexByResID(resID, brdIndex);
    if (m_pDPIN96CardImpArrayPtr[brdIndex])
    {
        m_pDPIN96CardImpArrayPtr[brdIndex]->modifySeqBuffer(startAddr, pBuffer, uiBufSize);
    }
}

void CSCDPIN96Type::clearSeqBuffers()
{
    vector<int>::const_iterator index;
    for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index )
    {
        if (m_pDPIN96CardImpArrayPtr[*index])
        {
            m_pDPIN96CardImpArrayPtr[*index]->clearSeqBuffers();
        }
    }
}
*/
void CSCDPIN96Type::readVectorDataBySite( const csc::UINT32 siteNum, const csc::UINT32 startAddr, 
                                          const csc::UINT32 vecCount, CSCCP_DrvDataCol *pDrvDataCol,
                                          csc::SignalID sigID )
{
    CSCRM_ResMap* pResMap = CSCRM_ResMap::getInterface();
    int brdIndex;

    vector<csc::ResID>   vecResID;
    vector<csc::Channel> vecChannel;

    vector<Site>* sites = pResMap->getQualifiedSites();
    if (sites->size() > 0){
    
        std::vector<csc::ResID> resIDList;
        std::vector<csc::ResID>::const_iterator resID_iter;

        vector<csc::Channel>* pChannels;
        vector<csc::Channel>::reverse_iterator channelIter;
	
        m_pRsMap->getResources(sigID, true, resIDList);
	pDrvDataCol->setSignalID( sigID );
        
        for( resID_iter  = resIDList.begin();
             resID_iter != resIDList.end();
             ++resID_iter ) {
                       
            pChannels = m_pRsMap->getChannels(*resID_iter, sigID, siteNum);


            for( channelIter  =  pChannels->rbegin();
                 channelIter !=  pChannels->rend();
                 ++channelIter ) {
                vecResID.push_back( *resID_iter );
                vecChannel.push_back( *channelIter );
            }

	    pDrvDataCol->setVecChannel( vecChannel );
            if ( getBrdIndexByResID(*resID_iter, brdIndex) ){
                m_pDPIN96CardImpArrayPtr[brdIndex]->readVectorData( startAddr, 
                                                                    vecCount, 
                                                                    pDrvDataCol,
                                                                    vecResID, 
                                                                    vecChannel );
            }                                        
        }
    }
    else
    {
         //  not from this instrument type
    }

}

// This method is for programmed waveform
void CSCDPIN96Type::getWaveSchemeBySite( const csc::UINT32 siteNum, 
                                         const csc::CycleCount startCyc,
                                         const csc::CycleCount cycCnt,
                                         const csc::VecMemAddr startVecAddr,
                                         const csc::VecMemAddr vecCnt,
                                         std::vector<csc::SignalID> &vecElementalSigID,
                                         CSCWaveSchemePerSite *&pSchemePerSite )
{
  CSCRM_ResMap* pResMap = CSCRM_ResMap::getInterface();
  int brdIndex;
  
  vector<csc::ResID>   vecResID;
  vector<csc::Channel> vecChannel;
  
  vector<Site>* pSites = pResMap->getQualifiedSites();
  vector<Site>::iterator iter;
  iter = find( pSites->begin(), pSites->end(), siteNum );
  if( iter == pSites->end() ) {
    CSCErrorNotAQualifiedSiteException e("CSCDPIN96Type::getWaveSchemeBySite- invalid site number");
    e.setFormattedMessage(e.getFormat(), "getWaveSchemeBySite", siteNum);
    THROW_FORMAT(e);
  }
  
  if (pSites->size() > 0){
    
    vector<csc::ResID> resIDList;
    vector<csc::ResID>::const_iterator resID_iter;
    
    vector<csc::Channel>* pChannels;
    
    vector<csc::SignalID>::const_iterator sig_iter;

    multimap<csc::ResID, csc::Channel> mapChannel;
    multimap<csc::ResID, csc::Channel>::iterator mapChannelIter;
    
    multimap<csc::ResID, csc::SignalID> mapSigID;
    multimap<csc::ResID, csc::SignalID>::iterator mapSigIter;

    for( sig_iter = vecElementalSigID.begin();
         sig_iter != vecElementalSigID.end();
         ++sig_iter ) {

        m_pRsMap->getResources(*sig_iter, true, resIDList);
	
        for( resID_iter  = resIDList.begin();
             resID_iter != resIDList.end();
             ++resID_iter ) {
	  
	  pChannels = m_pRsMap->getChannels(*resID_iter, *sig_iter, siteNum);
	  if( pChannels ) {
            
	    if( pChannels->size() > 1 ) {
	      char tempBuff[32];
	      CSCErrorWaveSchemeNonElementalSigName e ("CSCDPIN96Type::getWaveSchemeBySite- invalid non elemental sigID");
	      sprintf( tempBuff, "ID Num %x", (unsigned int) *sig_iter );
	      e.setFormattedMessage(e.getFormat(), tempBuff);
	      THROW_FORMAT(e);
	    }
	    
	    vector<csc::Channel>::reverse_iterator channelIter;
	    for( channelIter  =  pChannels->rbegin();
		 channelIter !=  pChannels->rend();
		 ++channelIter ) {
	      //vecChannel.push_back( *channelIter );
	      //vecResID.push_back( *resID_iter );

	      mapChannel.insert(make_pair(*resID_iter, *channelIter ));
	  
	      vector<csc::ResID>::iterator pos;
	      pos = find( vecResID.begin(), vecResID.end(), *resID_iter ); 
	      if( pos == vecResID.end() ) {
		vecResID.push_back( *resID_iter );
	      }
	    }
	     
            mapSigID.insert(make_pair(*resID_iter, *sig_iter));
	  } // if pChannels	  
        } // for resID_iter
    } // for sig_iter  
    

    for( resID_iter = vecResID.begin();
	 resID_iter != vecResID.end();
	 ++resID_iter ) {
      vector<ResID> vecCurrResID;
      vector<SignalID> vecCurrElementalSig;
      for( mapChannelIter  = mapChannel.lower_bound( *resID_iter );
	   mapChannelIter != mapChannel.upper_bound( *resID_iter );
	   ++mapChannelIter ) {
	vecChannel.push_back( mapChannelIter->second );
	vecCurrResID.push_back( mapChannelIter->first );	
      }

      for( mapSigIter =  mapSigID.lower_bound( *resID_iter );
	   mapSigIter != mapSigID.upper_bound( *resID_iter );
	   ++mapSigIter ) {
	vecCurrElementalSig.push_back( mapSigIter->second );
      }
      
//#define DEBUG_MULTI_WAVE
#ifdef  DEBUG_MULTI_WAVE

      vector<ResID>::const_iterator res_iiter = vecCurrResID.begin();
      cout << "*** resID= " << hex << showbase << *res_iiter << endl;
      vector<Channel>::const_iterator chan_iiter;
      for( chan_iiter=  vecChannel.begin();
	   chan_iiter!= vecChannel.end();
	   ++chan_iiter) {
	cout << "iiter channel= " << hex << showbase << *chan_iiter << endl;	
      }
      vector<SignalID>::const_iterator sigID_iiter;
      for( sigID_iiter=   vecCurrElementalSig.begin();
	   sigID_iiter!=  vecCurrElementalSig.end();
	   ++sigID_iiter) {
	cout << "iiter sigID= " << hex << showbase << *sigID_iiter << endl;	
      }            
#endif
      
    if ( getBrdIndexByResID(*resID_iter, brdIndex) ){
   //cout << "*** resID= " << hex << showbase << *resID_iter <<",brdIndex="<<brdIndex<< endl; 
	m_pDPIN96CardImpArrayPtr[brdIndex]->getWaveSchemeBySite( siteNum,
								 startCyc,
								 cycCnt,
								 startVecAddr,
								 vecCnt,
								 vecCurrElementalSig,
								 vecCurrResID,
								 vecChannel,
								 pSchemePerSite );
      }
      
      vecChannel.clear();
      vecCurrResID.clear();
      vecCurrElementalSig.clear();

    }

    // check for signle board
    /*
    vector<ResID>::const_iterator const_res_iter;
    ResID tempRsID;
    for( const_res_iter = vecResID.begin();
         const_res_iter != vecResID.end();
         ++const_res_iter ) {
      if( const_res_iter == vecResID.begin() ) {
          tempRsID = *const_res_iter;
      } else {
          if( tempRsID != *const_res_iter ) {
              cerr << "No a single board among of vector of elemental signal" << endl;
              return;
          }
      }

    }

    for( resID_iter  = resIDList.begin();
         resID_iter != resIDList.end();
         ++resID_iter ) {
            if ( getBrdIndexByResID(*resID_iter, brdIndex) ){
                m_pDPIN96CardImpArrayPtr[brdIndex]->getWaveSchemeBySite( siteNum,
                                                                         startCyc,
                                                                         cycCnt,
                                                                         startVecAddr,
                                                                         vecCnt,
                                                                         vecElementalSigID,
                                                                         vecResID,
                                                                         vecChannel,
                                                                         pSchemePerSite );
      }
    }
    */

  } // if pSites
  else {
    CSCErrorServicesInvalidQualifySiteCnt e("DPIN96Type::getWaveSchemeBySite");
    e.setFormattedMessage( e.getFormat(), pSites->size()); 
    THROW_FORMAT(e); 
  }

}

/* TMS functions */
void CSCDPIN96Type::tmsSignalClear(csc::SignalID sigID)
{
  int brdIndex;
  csc::ResID  resID = 0;
  vector<csc::ResID> resIDList;
  bool status;

  m_pRsMap->getResources(sigID, true, resIDList);

  for (unsigned int i = 0; i < resIDList.size(); ++i) {
      resID = resIDList[i];
      brdIndex = 0;
      status = getBrdIndexByResID(resID, brdIndex);
      if(status != true) {
          CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::tmsSignalClear() - Can't get resource information by resource ID.");
          e.setFormattedMessage(e.getFormat());
          THROW_FORMAT(e);
      } else {
          if (m_pDPIN96CardImpArrayPtr[brdIndex]) {
              m_pDPIN96CardImpArrayPtr[brdIndex]->tmsSignalClear();  
          }
      }
  }
} 

void CSCDPIN96Type::tmsSetStartSignal(csc::SignalID sigID, csc::SignalID startSigID)
{
  csc::Channel chanNum;
  int brdIndex1, brdIndex2;
  csc::ResID  resID = 0;
  vector<csc::ResID> resIDList;
  bool status;

  m_pRsMap->getResources(sigID, true, resIDList);
  for (unsigned int i = 0; i < resIDList.size(); ++i) {
      resID = resIDList[i];
      status = getBrdIndexByResID(resID, brdIndex1);
      if(status != true) {
          CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::tmsSetStartSignal() - Can't get resource information by resource ID.");
          e.setFormattedMessage(e.getFormat());
          THROW_FORMAT(e);
      }       
      else {
          bool status = getFirstSiteChanBySig(startSigID, brdIndex2, chanNum);
          if (status == true) {
              if (m_pDPIN96CardImpArrayPtr[brdIndex1]) {
                  m_pDPIN96CardImpArrayPtr[brdIndex1]->tmsSetStartSignal(chanNum);  
              }
          }  
      }
  }
} 

/* TMS functions */
csc::SignalID CSCDPIN96Type::tmsGetStartSignal(csc::SignalID sigID)
{
  csc::SignalID getSigID;
  int brdIndex;
  csc::Channel chanNum;

  bool status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
  if (status == true) {
      if (m_pDPIN96CardImpArrayPtr[brdIndex]) {
          getSigID = m_pDPIN96CardImpArrayPtr[brdIndex]->tmsGetStartSignal();  
      }
  }
  return getSigID;
} 

void CSCDPIN96Type::tmsSetStopSignal(csc::SignalID sigID, csc::SignalID stopSigID)
{
  csc::Channel chanNum;
  int brdIndex1, brdIndex2;
  csc::ResID  resID = 0;
  vector<csc::ResID> resIDList;
  bool status;

  m_pRsMap->getResources(sigID, true, resIDList);
  for (unsigned int i = 0; i < resIDList.size(); ++i) {
      resID = resIDList[i];
      status = getBrdIndexByResID(resID, brdIndex1);
      if(status != true) {
          CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::tmsSetStopSignal() - Can't get resource information by resource ID.");
          e.setFormattedMessage(e.getFormat());
          THROW_FORMAT(e);
      }       
      else {
          bool status = getFirstSiteChanBySig(stopSigID, brdIndex2, chanNum);
          if (status == true) {
              if (m_pDPIN96CardImpArrayPtr[brdIndex1]) {
                  m_pDPIN96CardImpArrayPtr[brdIndex1]->tmsSetStopSignal(chanNum);  
              }
          }
      }
  }
} 

csc::SignalID CSCDPIN96Type::tmsGetStopSignal(csc::SignalID sigID)
{
  csc::SignalID getSigID;
  int brdIndex;
  csc::Channel chanNum;

  bool status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
  if (status == true) {
      if (m_pDPIN96CardImpArrayPtr[brdIndex]) {
          getSigID = m_pDPIN96CardImpArrayPtr[brdIndex]->tmsGetStopSignal();  
      }
  }
  return getSigID;
} 


/* TMS functions */
void CSCDPIN96Type::tmsFcTrigger(csc::SignalID sigID)
{
  int brdIndex;
  csc::ResID  resID = 0;
  vector<csc::ResID> resIDList;
  bool status;

  m_pRsMap->getResources(sigID, true, resIDList);
  for (unsigned int i = 0; i < resIDList.size(); ++i) {
      resID = resIDList[i];
      status = getBrdIndexByResID(resID, brdIndex);
      if(status != true) {
          CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::tmsSetStopSignal() - Can't get resource information by resource ID.");
          e.setFormattedMessage(e.getFormat());
          THROW_FORMAT(e);
      } else {      
          if (m_pDPIN96CardImpArrayPtr[brdIndex]) {
              m_pDPIN96CardImpArrayPtr[brdIndex]->tmsFcTrigger();  
          } 
      }
  }
}
 
/* TMS functions */
csc::UINT32 CSCDPIN96Type::tmsFcGetStatus(csc::SignalID sigID)
{
  csc::Channel chanNum;
  int brdIndex;
  csc::UINT32 value;

  // only trigger the first resource
  bool status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
  if (status == true) {
      if (m_pDPIN96CardImpArrayPtr[brdIndex]) {
          value = m_pDPIN96CardImpArrayPtr[brdIndex]->tmsFcGetStatus();  
      }
  }
  return value;
}

/* TMS functions */
double CSCDPIN96Type::tmsFcGetMeasData(csc::SignalID sigID)
{
  csc::Channel chanNum;
  int brdIndex;
  double result = 0;

  // only trigger the first resource
  bool status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
  if (status == true) {
      if (m_pDPIN96CardImpArrayPtr[brdIndex]) {
          result = m_pDPIN96CardImpArrayPtr[brdIndex]->tmsFcGetMeasData();  
      }
  }
  return result;
}

/* TMS functions */
double CSCDPIN96Type::tmsFcGetMeasPeriod(csc::SignalID sigID)
{
  csc::Channel chanNum;
  int brdIndex;
  double result = 0;

  bool status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
  if (status == true) {
      if (m_pDPIN96CardImpArrayPtr[brdIndex]) {
          result = m_pDPIN96CardImpArrayPtr[brdIndex]->tmsFcGetMeasPeriod();  
      }
  }
  return result;
}

/* TMS functions */
void CSCDPIN96Type::tmsFcSetMeasPeriod(csc::SignalID sigID, const double period)
{
  int brdIndex;
  UINT32 value; 
  double delta = DPIN96_DATA_TOLERANCE;
  csc::ResID  resID = 0;
  vector<csc::ResID> resIDList;
  bool status;

  if ((period < (dpin96::TMS_FC_RANGE_MIN - delta)) || (period > (dpin96::TMS_FC_RANGE_MAX + delta))) {
      CSCErrorTMSNotValidFCPeriod e("CSCDPIN96Type::tmsFcSetMeasPeriod");
      string strPeriod;
      CSCUtil::dblToEng(period, "s", strPeriod);   
      e.setFormattedMessage( e.getFormat(), strPeriod.c_str() ); 
      THROW_FORMAT(e); 
  }
  UINT32 uiBase = 1000000000; // 1ns base
  double dPeriod = nearbyint(period * uiBase); 
  double dRes = nearbyint(dpin96::TMS_FC_RANGE_RESOLUTION * RtActivePeriod::Instance()->getActivePeriodRatio() * uiBase); 
/* checking resolution
  if ((uiPeriod % uiRes) != 0 ) {
      CSCErrorTMSNotValidFCPeriod e("CSCDPIN96Type::tmsFcSetMeasPeriod");
      string strPeriod;
      CSCUtil::dblToEng(period, "s", strPeriod);   
      e.setFormattedMessage( e.getFormat(), strPeriod.c_str() ); 
      THROW_FORMAT(e); 
  }
*/  
  value = static_cast<UINT32>(ceil(dPeriod / dRes));

  m_pRsMap->getResources(sigID, true, resIDList);
  for (unsigned int i = 0; i < resIDList.size(); ++i) {
      resID = resIDList[i];
      status = getBrdIndexByResID(resID, brdIndex);
      if(status != true) {
          CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::tmsSetStopSignal() - Can't get resource information by resource ID.");
          e.setFormattedMessage(e.getFormat());
          THROW_FORMAT(e);
      } else {      
          if (m_pDPIN96CardImpArrayPtr[brdIndex]) {
              m_pDPIN96CardImpArrayPtr[brdIndex]->tmsFcSetMeasPeriod(value);  
          }
      }
  }
}

/* TMS functions */
void CSCDPIN96Type::tmsIcTrigger(csc::SignalID sigID)
{
  int brdIndex;
  csc::ResID  resID = 0;
  vector<csc::ResID> resIDList;
  bool status;

  m_pRsMap->getResources(sigID, true, resIDList);
  for (unsigned int i = 0; i < resIDList.size(); ++i) {
      resID = resIDList[i];
      status = getBrdIndexByResID(resID, brdIndex);
      if(status != true) {
          CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::tmsSetStopSignal() - Can't get resource information by resource ID.");
          e.setFormattedMessage(e.getFormat());
          THROW_FORMAT(e);
      } else {      
          if (m_pDPIN96CardImpArrayPtr[brdIndex]) {
              m_pDPIN96CardImpArrayPtr[brdIndex]->tmsIcTrigger();  
          }
      }
  }
}
 
/* TMS functions */
csc::UINT32 CSCDPIN96Type::tmsIcGetStatus(csc::SignalID sigID)
{
  csc::Channel chanNum;
  int brdIndex;
  csc::UINT32 value;

  // only trigger the first resource
  bool status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
  if (status == true) {
      if (m_pDPIN96CardImpArrayPtr[brdIndex]) {
          value = m_pDPIN96CardImpArrayPtr[brdIndex]->tmsIcGetStatus();  
      }
  }
  return value;
}

/* TMS functions */
double CSCDPIN96Type::tmsIcGetMeasData(csc::SignalID sigID)
{
  csc::Channel chanNum;
  int brdIndex;
  double result = 0;

  // only trigger the first resource
  bool status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
  if (status == true) {
      if (m_pDPIN96CardImpArrayPtr[brdIndex]) {
          result = m_pDPIN96CardImpArrayPtr[brdIndex]->tmsIcGetMeasData();  
      }
  }
  return result;
}

void CSCDPIN96Type::tmsIcSetStartSlope(csc::SignalID sigID, CSC::DMD::CSCPolarity polarity)
{
  int brdIndex;
  csc::ResID  resID = 0;
  vector<csc::ResID> resIDList;
  bool status;

  m_pRsMap->getResources(sigID, true, resIDList);
  for (unsigned int i = 0; i < resIDList.size(); ++i) {
      resID = resIDList[i];
      status = getBrdIndexByResID(resID, brdIndex);
      if(status != true) {
          CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::tmsSetStopSignal() - Can't get resource information by resource ID.");
          e.setFormattedMessage(e.getFormat());
          THROW_FORMAT(e);
      } else {      
          if (m_pDPIN96CardImpArrayPtr[brdIndex]) {
              m_pDPIN96CardImpArrayPtr[brdIndex]->tmsIcSetStartSlope(polarity);  
          }
      }
  }
}

void CSCDPIN96Type::tmsIcSetStopSlope(csc::SignalID sigID, CSC::DMD::CSCPolarity polarity)
{
  int brdIndex;
  csc::ResID  resID = 0;
  vector<csc::ResID> resIDList;
  bool status;

  m_pRsMap->getResources(sigID, true, resIDList);
  for (unsigned int i = 0; i < resIDList.size(); ++i) {
      resID = resIDList[i];
      status = getBrdIndexByResID(resID, brdIndex);
      if(status != true) {
          CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::tmsSetStopSignal() - Can't get resource information by resource ID.");
          e.setFormattedMessage(e.getFormat());
          THROW_FORMAT(e);
      } else {      
          if (m_pDPIN96CardImpArrayPtr[brdIndex]) {
              m_pDPIN96CardImpArrayPtr[brdIndex]->tmsIcSetStopSlope(polarity);  
          }
      }
  }
}

CSC::DMD::CSCPolarity CSCDPIN96Type::tmsIcGetStartSlope(csc::SignalID sigID)
{
    csc::Channel chanNum;
    int brdIndex;
    CSC::DMD::CSCPolarity polarity = CSC::DMD::POSITIVE;

    bool status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if (status == true) {
        if (m_pDPIN96CardImpArrayPtr[brdIndex]) {
            polarity = m_pDPIN96CardImpArrayPtr[brdIndex]->tmsIcGetStartSlope();  
        }
    }
    return polarity;
}

CSC::DMD::CSCPolarity CSCDPIN96Type::tmsIcGetStopSlope(csc::SignalID sigID)
{
    csc::Channel chanNum;
    int brdIndex;
    CSC::DMD::CSCPolarity polarity = CSC::DMD::POSITIVE;

    bool status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    if (status == true) {
        if (m_pDPIN96CardImpArrayPtr[brdIndex]) {
            polarity = m_pDPIN96CardImpArrayPtr[brdIndex]->tmsIcGetStopSlope();  
        }
    }
    return polarity;

}


// APG  APIs

int CSCDPIN96Type::getAPGCounterGroupCounter(csc::UINT32 chan_num, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x )
{
    vector<int>::const_iterator iter;
    for( iter =  m_pVecUsedCardIndex->begin();
         iter != m_pVecUsedCardIndex->end();
         ++iter ) {
        if( m_pDPIN96CardImpArrayPtr[*iter]) {
            m_pDPIN96CardImpArrayPtr[*iter]->getAPGCounterGroupCounter( chan_num, cg,z, y, x);
        }
    }
    return 0;
}


int CSCDPIN96Type::setAPGCounterGroupCounter( CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x )
{
    vector<int>::const_iterator iter;
    for( iter =  m_pVecUsedCardIndex->begin();
         iter != m_pVecUsedCardIndex->end();
         ++iter ) {
        if( m_pDPIN96CardImpArrayPtr[*iter]) {
            m_pDPIN96CardImpArrayPtr[*iter]->setAPGCounterGroupCounter( cg, z, y, x);
        }
    }
    return 0;
}

int CSCDPIN96Type::getAPGCounterGroupIdx( csc::UINT32 chan_num,CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x )
{
    vector<int>::const_iterator iter;
    for( iter =  m_pVecUsedCardIndex->begin();
         iter != m_pVecUsedCardIndex->end();
         ++iter ) {
        if( m_pDPIN96CardImpArrayPtr[*iter]) {
            m_pDPIN96CardImpArrayPtr[*iter]->getAPGCounterGroupIdx(chan_num, cg, z, y, x);
        }
    }
    return 0;
}


int CSCDPIN96Type::setAPGCounterGroupIdx( CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x )
{
    vector<int>::const_iterator iter;
    for( iter =  m_pVecUsedCardIndex->begin();
         iter != m_pVecUsedCardIndex->end();
         ++iter ) {
        if( m_pDPIN96CardImpArrayPtr[*iter]) {
            m_pDPIN96CardImpArrayPtr[*iter]->setAPGCounterGroupIdx( cg, z, y, x);
        }
    }
    return 0;
}


int CSCDPIN96Type::getAPGCounterGroupMsk( csc::UINT32 chan_num,CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x )
{
    vector<int>::const_iterator iter;
    for( iter =  m_pVecUsedCardIndex->begin();
         iter != m_pVecUsedCardIndex->end();
         ++iter ) {
        if( m_pDPIN96CardImpArrayPtr[*iter]) {
            m_pDPIN96CardImpArrayPtr[*iter]->getAPGCounterGroupMsk(chan_num, cg, z, y, x);
        }
    }
    return 0;
}


int CSCDPIN96Type::setAPGCounterGroupMsk( CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x )
{
    vector<int>::const_iterator iter;
    for( iter =  m_pVecUsedCardIndex->begin();
         iter != m_pVecUsedCardIndex->end();
         ++iter ) {
        if( m_pDPIN96CardImpArrayPtr[*iter]) {
            m_pDPIN96CardImpArrayPtr[*iter]->setAPGCounterGroupMsk( cg, z, y, x);
        }
    }
    return 0;
}

int CSCDPIN96Type::getAPGCounterGroupCmp( csc::UINT32 chan_num, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32  &y, csc::UINT32 &x )
{
    vector<int>::const_iterator iter;
    for( iter =  m_pVecUsedCardIndex->begin();
         iter != m_pVecUsedCardIndex->end();
         ++iter ) {
        if( m_pDPIN96CardImpArrayPtr[*iter]) {
            m_pDPIN96CardImpArrayPtr[*iter]->getAPGCounterGroupCmp(chan_num,  cg, z, y, x);
        }
    }
    return 0;
}


int CSCDPIN96Type::setAPGCounterGroupCmp( CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x )
{
    vector<int>::const_iterator iter;
    for( iter =  m_pVecUsedCardIndex->begin();
         iter != m_pVecUsedCardIndex->end();
         ++iter ) {
        if( m_pDPIN96CardImpArrayPtr[*iter]) {
            m_pDPIN96CardImpArrayPtr[*iter]->setAPGCounterGroupCmp( cg, z, y, x);
        }
    }
    return 0;
}

int CSCDPIN96Type::getAPGCounterGroupPre(csc::UINT32 chan_num, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x )
{
    vector<int>::const_iterator iter;
    for( iter =  m_pVecUsedCardIndex->begin();
         iter != m_pVecUsedCardIndex->end();
         ++iter ) {
        if( m_pDPIN96CardImpArrayPtr[*iter]) {
            m_pDPIN96CardImpArrayPtr[*iter]->getAPGCounterGroupPre(chan_num, cg, z, y, x);
        }
    }


    return 0;
}


int CSCDPIN96Type::setAPGCounterGroupPre( CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x )
{
    vector<int>::const_iterator iter;
    for( iter =  m_pVecUsedCardIndex->begin();
         iter != m_pVecUsedCardIndex->end();
         ++iter ) {
        if( m_pDPIN96CardImpArrayPtr[*iter]) {
            m_pDPIN96CardImpArrayPtr[*iter]->setAPGCounterGroupPre( cg, z, y, x);
        }
    }
    return 0;
}
int CSCDPIN96Type::getAPGLoopCounter(csc::UINT32 chan_num, CSC::DMD::CSCAPGLoopCounter lc, csc::UINT32 &loopcnt )
{
    vector<int>::const_iterator iter;
    for( iter =  m_pVecUsedCardIndex->begin();
         iter != m_pVecUsedCardIndex->end();
         ++iter ) {
        if( m_pDPIN96CardImpArrayPtr[*iter]) {
            m_pDPIN96CardImpArrayPtr[*iter]->getAPGLoopCounter(chan_num,  lc, loopcnt);
        }
    }
    return 0;
}


int CSCDPIN96Type::setAPGLoopCounter (CSC::DMD::CSCAPGLoopCounter lc, csc::UINT32 loopcnt )
{
    vector<int>::const_iterator iter;
    STATUS status=OK;
    for( iter =  m_pVecUsedCardIndex->begin();
         iter != m_pVecUsedCardIndex->end();
         ++iter ) {
        if( m_pDPIN96CardImpArrayPtr[*iter]) {
           status |= m_pDPIN96CardImpArrayPtr[*iter]->setAPGLoopCounter( lc, loopcnt);
        }
    }
    return (int)status;
}

int CSCDPIN96Type::getAPGDgramOutWord(csc::UINT32 chan_num, CSC::DMD::CSCAPGDG dg, csc::UINT32 addr, unsigned long long &word )
{
    vector<int>::const_iterator iter;
    STATUS status=OK;
    for( iter =  m_pVecUsedCardIndex->begin();
         iter != m_pVecUsedCardIndex->end();
         ++iter ) {
        if( m_pDPIN96CardImpArrayPtr[*iter]) {
            status |= m_pDPIN96CardImpArrayPtr[*iter]->getAPGDgramOutWord(chan_num, dg, addr, word);
        }
    }
    return (int) status;
}


int CSCDPIN96Type::setAPGDgramOutWord( CSC::DMD::CSCAPGDG dg, csc::UINT32 addr, unsigned long long word )
{
    STATUS status=OK;
    vector<int>::const_iterator iter;
    for( iter =  m_pVecUsedCardIndex->begin();
         iter != m_pVecUsedCardIndex->end();
         ++iter ) {
        if( m_pDPIN96CardImpArrayPtr[*iter]) {
            status |= m_pDPIN96CardImpArrayPtr[*iter]->setAPGDgramOutWord(dg, addr, word);
        }
    }
    return (int) status;
}
int CSCDPIN96Type::getAPGDgramInWord(csc::UINT32 chan_num, CSC::DMD::CSCAPGDG dg, csc::UINT32 addr, unsigned long long &word )
{
    vector<int>::const_iterator iter;
    STATUS status=OK;
    for( iter =  m_pVecUsedCardIndex->begin();
         iter != m_pVecUsedCardIndex->end();
         ++iter ) {
        if( m_pDPIN96CardImpArrayPtr[*iter]) {
            status |= m_pDPIN96CardImpArrayPtr[*iter]->getAPGDgramInWord(chan_num, dg, addr, word);
        }
    }
    return (int) status;
}


int CSCDPIN96Type::setAPGDgramInWord( CSC::DMD::CSCAPGDG dg, csc::UINT32 addr, unsigned long long word )
{
    STATUS status=OK;
    vector<int>::const_iterator iter;
    for( iter =  m_pVecUsedCardIndex->begin();
         iter != m_pVecUsedCardIndex->end();
         ++iter ) {
        if( m_pDPIN96CardImpArrayPtr[*iter]) {
            status |= m_pDPIN96CardImpArrayPtr[*iter]->setAPGDgramInWord(dg, addr, word);
        }
    }
    return (int) status;
}

int CSCDPIN96Type::getUramLoadValField(csc::UINT32 chan_num, csc::UINT32 pc , CSC::DMD::CSCUramLoadField field, csc::UINT32 &loadval)
{
    STATUS status=OK;
    vector<int>::const_iterator iter;
    for( iter =  m_pVecUsedCardIndex->begin();
         iter != m_pVecUsedCardIndex->end();
         ++iter ) {
        if( m_pDPIN96CardImpArrayPtr[*iter]) {
            status |= m_pDPIN96CardImpArrayPtr[*iter]->getUramLoadValField( chan_num, pc, field, loadval);
        }
    }
    return (int ) status;
}


int CSCDPIN96Type::modifyUramLoadValField( csc::UINT32 pc , CSC::DMD::CSCUramLoadField field, csc::UINT32 loadval )
{
    STATUS status=OK;
    vector<int>::const_iterator iter;
    for( iter =  m_pVecUsedCardIndex->begin();
         iter != m_pVecUsedCardIndex->end();
         ++iter ) {
        if( m_pDPIN96CardImpArrayPtr[*iter]) {
           status |= m_pDPIN96CardImpArrayPtr[*iter]->modifyUramLoadValField( pc, field, loadval);
        }
    }
    return (int) status;
}


// end of APG APIs

void CSCDPIN96Type::loadAPGCounterGroups( CSCAPGCounterGroupBlockBase &apgCounterGrpBlk )
{
    vector<int>::const_iterator iter;
    for( iter =  m_pVecUsedCardIndex->begin();
         iter != m_pVecUsedCardIndex->end();
         ++iter ) {
        if( m_pDPIN96CardImpArrayPtr[*iter]) {
            m_pDPIN96CardImpArrayPtr[*iter]->loadAPGCounterGroups( apgCounterGrpBlk );
        }
    }
}

void CSCDPIN96Type::loadAPGMiscCounters(CSCAPGMiscCountersGroupBase& apgMiscCounter)
{
    vector<int>::const_iterator iter;
    for( iter =  m_pVecUsedCardIndex->begin();
         iter != m_pVecUsedCardIndex->end();
         ++iter ) {
        if( m_pDPIN96CardImpArrayPtr[*iter]) {
            m_pDPIN96CardImpArrayPtr[*iter]->loadAPGMiscCounters( apgMiscCounter );
        }
    }
}
void CSCDPIN96Type::loadAPGAddrOutputTGInputMux( csc::SignalID sigID, csc::UINT32 mux,
                                                 csc::UINT32 regValue )
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;

    grpID = m_pRsMap->getGroupIDBySignal(sigID);
    m_pRsMap->getResources(sigID, true, resIDList);
    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::loadAPGAddrOutputTGInputMux - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);               
        }        
        m_pDPIN96CardImpArrayPtr[brdIndex]->loadAPGAddrOutputTGInputMux( grpID, mux, regValue ); 
    }
}


void CSCDPIN96Type::loadAPGTopoOutputTGInputMux( csc::SignalID sigID, csc::UINT32 mux,
                                                 csc::UINT32 regValue )
{
    csc::ResID  resID = 0;
    vector<csc::ResID> resIDList;
    int brdIndex = 0;
    csc::UINT32 grpID = 0;
    bool status = true;

    grpID = m_pRsMap->getGroupIDBySignal(sigID);
    m_pRsMap->getResources(sigID, true, resIDList);
    for (unsigned int i = 0; i < resIDList.size(); ++i) {
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::loadAPGTopoOutputTGInputMux - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);               
        }        
        m_pDPIN96CardImpArrayPtr[brdIndex]->loadAPGTopoOutputTGInputMux( grpID, mux, regValue ); 
    }
}

//PG Communication RAM access functions
void
CSCDPIN96Type::clearCommRAM(csc::SignalID sigID){
  vector<csc::ResID> resIDList;       // hold res list
  int brdIndex = 0;
  csc::UINT32 i, j;
  bool status = true;
  vector<csc::ResID>::iterator pos;
  vector<csc::Site> *qualifiedSites;
  vector<csc::Channel>* pChannels;
  csc::Site siteNum = 0;
  // get list of qualify site from RsMap.  
  qualifiedSites = m_pRsMap->getQualifiedSites();
  if (qualifiedSites->size() == 0) {
    CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::clearCommRAM() - Can't get qualified sites.");
    e.setFormattedMessage(e.getFormat());
    THROW_FORMAT(e);
  }
  
  //First get the list of resources that this signal
  //is mapped to 
  m_pRsMap->getResources(sigID, true, resIDList);
  for(pos = resIDList.begin(); pos != resIDList.end(); ++pos){
    //get the brd# of the resource
    status = getBrdIndexByResID(*pos, brdIndex);
    if(status != true) {
      CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::clearCommRAM() - Can't get resource information by resource ID.");
      e.setFormattedMessage(e.getFormat());
      THROW_FORMAT(e);
    }
    
    for(i = 0; i < (*qualifiedSites).size(); i++) {
      // get qualified site number.
      siteNum = (*qualifiedSites)[i];
      
      // Get list of channels associated w/ this sigID on this site.
      pChannels = m_pRsMap->getChannels(*pos, sigID, siteNum);
      
      // It will return NULL if siteNum doesn't associate w/ resID.
      if(pChannels){
        for(j = 0; j < (*pChannels).size(); j++){
          if((*pChannels)[j] < dpin96::Num_Chans_On_Omni){
            status = m_pDPIN96CardImpArrayPtr[brdIndex]->clearCommRAM(OMNI0);
          }else{
            status = m_pDPIN96CardImpArrayPtr[brdIndex]->clearCommRAM(OMNI1);
          }
        }
        if(status != true) {
          CSCErrorHardwareFailureException e("CSCDPIN96Type::clearCommRAM() - Error on reading back data from the board.");
          e.setFormattedMessage(e.getFormat(), "RT function clearCommRAM() failed");
          THROW_FORMAT(e);
        }

      }
    }
  }
  
}

unsigned long long
CSCDPIN96Type::getCommRAMEntry(csc::SignalID sigID,
                               const csc::UINT32 address){
  vector<csc::ResID> resIDList;       // hold res list
  vector<csc::ResID>::iterator pos;
  bool status = true;
  vector<csc::Site> *qualifiedSites;
  vector<csc::Channel>* pChannels;
  csc::UINT32 j;
  csc::Site siteNum = 0;
  int brdIndex = 0;
  unsigned long long content;

  // get list of qualify site from RsMap.  
  qualifiedSites = m_pRsMap->getQualifiedSites();
  if (qualifiedSites->size() == 0) {
    CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getCommRAMEntry() - Can't get qualified sites.");
    e.setFormattedMessage(e.getFormat());
    THROW_FORMAT(e);
  } else {
    siteNum = (*qualifiedSites)[0];
  }
  
  // get list of resId associated w/ specified sig for all qualified sites.
  m_pRsMap->getResources(sigID, true, resIDList);
  for(pos = resIDList.begin(); pos != resIDList.end(); ++pos){
    // Get list of channels associated w/ this sigID on this site on the resource.
    pChannels = m_pRsMap->getChannels(*pos, sigID, siteNum);
    // It will return NULL if siteNum doesn't associate w/ resID.
    if(pChannels) {
      status = getBrdIndexByResID(*pos, brdIndex);
      if(status != true) {
        CSCErrorServicesInvalidResInfoException e("DPIN96Type::getCommRAMEntry() - Can't get resource information by resource ID");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
      }
      for(j = 0; j < (*pChannels).size(); j++){
        if((*pChannels)[j] < dpin96::Num_Chans_On_Omni){
          status = m_pDPIN96CardImpArrayPtr[brdIndex]->getCommRAMEntry(OMNI0, address, content);
        }else{
          status = m_pDPIN96CardImpArrayPtr[brdIndex]->getCommRAMEntry(OMNI1, address, content);
        }
      }
      if(status != true) {
        CSCErrorHardwareFailureException e("DPIN96Type::getCommRAMEntry() - Error on reading back data from the board.");
        e.setFormattedMessage(e.getFormat(), "RT function getCommRAMEntry() failed");
        THROW_FORMAT(e);    
      }      
    }
  }
  return content;
}

void
CSCDPIN96Type::clearCommRAM(csc::SignalID sigID,
                            const csc::UINT32 address){
  vector<csc::ResID> resIDList;       // hold res list
  int brdIndex = 0;
  csc::UINT32 i, j;
  bool status = true;
  vector<csc::ResID>::iterator pos;
  vector<csc::Site> *qualifiedSites;
  vector<csc::Channel>* pChannels;
  csc::Site siteNum = 0;
  // get list of qualify site from RsMap.  
  qualifiedSites = m_pRsMap->getQualifiedSites();
  if (qualifiedSites->size() == 0) {
    CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::clearCommRAM() - Can't get qualified sites.");
    e.setFormattedMessage(e.getFormat());
    THROW_FORMAT(e);
  }
  //First get the list of resources that this signal
  //is mapped to 
  m_pRsMap->getResources(sigID, true, resIDList);
  for(pos = resIDList.begin(); pos != resIDList.end(); ++pos){
    //get the brd# of the resource
    status = getBrdIndexByResID(*pos, brdIndex);
    if(status != true) {
      CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::clearCommRAM(address) - Can't get resource information by resource ID.");
      e.setFormattedMessage(e.getFormat());
      THROW_FORMAT(e);
    }
    
    for(i = 0; i < (*qualifiedSites).size(); i++) {
      // get qualified site number.
      siteNum = (*qualifiedSites)[i];
      
      // Get list of channels associated w/ this sigID on this site.
      pChannels = m_pRsMap->getChannels(*pos, sigID, siteNum);
      
      // It will return NULL if siteNum doesn't associate w/ resID.
      if(pChannels){
        for(j = 0; j < (*pChannels).size(); j++){
          if((*pChannels)[j] < dpin96::Num_Chans_On_Omni){
            status = m_pDPIN96CardImpArrayPtr[brdIndex]->clearCommRAM(OMNI0, address);
          }else{
            status = m_pDPIN96CardImpArrayPtr[brdIndex]->clearCommRAM(OMNI1, address);
          }
        }
        if(status != true) {
          CSCErrorHardwareFailureException e("CSCDPIN96Type::clearCommRAM(address) - Error on reading back data from the board.");
          e.setFormattedMessage(e.getFormat(), "RT function clearCommRAM(address) failed");
          THROW_FORMAT(e);
        }

      }
    }
  }

}


void CSCDPIN96Type::setJTC( std::vector<csc::UINT32>& vecJTC, std::vector<csc::VecMemAddr> &vecAddr )
{

       if( vecJTC.size() > dpin96::VMC_MAX_JTC_SIZE ) {
        // throw exception
        CSCErrorServiceDPIN96InvalidJTCSize e("CSCDPIN96Type::loadJTC");
        e.setFormattedMessage( e.getFormat(), vecJTC.size() );
         THROW_FORMAT(e);
     }

    DPIN96ConcurrentCache * psc = perSectionCache();
    psc->m_vecJTCNum.clear();
    psc->m_vecJTCAddr.clear();
    vector<UINT32>::iterator iter;
    for( iter = vecJTC.begin();
	 iter!= vecJTC.end();
	 ++iter ) {
      psc->m_vecJTCNum.push_back( *iter );
    }
    vector<VecMemAddr>::iterator addIter;
    for( addIter =  vecAddr.begin();	 addIter != vecAddr.end();
	 ++addIter ) {
      psc->m_vecJTCAddr.push_back( *addIter );
    }
    /* 
   vector<int>::const_iterator index;
    for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index){
                if (m_pDPIN96CardImpArrayPtr[*index]){
                           m_pDPIN96CardImpArrayPtr[*index]->loadJTC( vecJTC, vecAddr);
        }
    }
						     */
}

void CSCDPIN96Type::loadIdleBuf(char* pIdleBuf)
{
   vector<int>::const_iterator index;
    for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index){
                if (m_pDPIN96CardImpArrayPtr[*index]){
                           m_pDPIN96CardImpArrayPtr[*index]->loadIdleBuf((UINT32*) pIdleBuf);
        }
    }
}

csc::ResID CSCDPIN96Type::getResIDByBrdIndex(int brdIndex, InstrumentVersion version)
{
   csc::ResID resID = 0;
   ::setInstrumentIDInResID(resID, createInstrumentTypeID(csc::keInstrumentType_DPin96, version));
   ::setSlotInResID(resID, brdIndex);
   //printf("ID=0x%x\n", resID);
   return resID;
}

void CSCDPIN96Type::readTGHistRAM(const csc::SignalID sigID, const std::string& sigName,
                                  std::vector<std::string>& sigNameList, std::vector<csc::UINT32>& fCntAList,
                                  std::vector<csc::UINT32>& fCntBList, std::vector<csc::UINT32>& tgData)
{
   csc::Site siteNum = 0;
   vector<csc::ResID> resIDList;
   vector<csc::ResID>::iterator pos;
   vector<csc::Site> *qualifiedSites;
   vector<csc::Channel>* pChannels;

   int n, brdIndex = 0;
   bool status = true;
   csc::UINT32 i, j;
   csc::UINT32 vplist[2] = { 1, 0 };    // 1 channel
   csc::UINT32 data[S_PGHRAM];          // TGHRAM for 1 channel for S_PGHRAM locations
   csc::UINT32 failCount;               // fail count for 1 channel
   const csc::UINT32 startAddr = 0, endAddr = S_PGHRAM-1;

   // get list of qualify site from RsMap.  
   qualifiedSites = m_pRsMap->getQualifiedSites();
   if (qualifiedSites->size() == 0)
   {
      CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::readTGHistRAM() - Can't get qualified sites.");
      e.setFormattedMessage(e.getFormat());
      THROW_FORMAT(e);
   }

   //First get the list of resources that this signal is mapped to 
   m_pRsMap->getResources(sigID, true, resIDList);

   for (pos = resIDList.begin(); pos != resIDList.end(); ++pos)
   {
      status = getBrdIndexByResID(*pos, brdIndex); //get the brd# of the resource
      if (status != true)
      {
         CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::readTGHistRAM() - Can't get resource information by resource ID.");
         e.setFormattedMessage(e.getFormat());
         THROW_FORMAT(e);
      }

      for (i = 0; i < (*qualifiedSites).size(); i++)
      {
         // get qualified site number.
         siteNum = (*qualifiedSites)[i];

         // Get list of channels associated w/ this sigID on this site.
         // It will return NULL if siteNum doesn't associate w/ resID.
         pChannels = m_pRsMap->getChannels(*pos, sigID, siteNum);
         
         if (pChannels)
         {
            for (j = 0; j < pChannels->size(); j++)
            {
               vplist[1] = (*pChannels)[j];

               m_pDPIN96CardImpArrayPtr[brdIndex]->getTGHistRam(vplist, startAddr, endAddr, data);
               for (n = 0; n < S_TGHRAM; n++)
               {
                  tgData.push_back(data[n]);
               }

               sigNameList.push_back(sigName);
               m_pDPIN96CardImpArrayPtr[brdIndex]->getTGFcntA(vplist, &failCount);
               fCntAList.push_back(failCount);
               m_pDPIN96CardImpArrayPtr[brdIndex]->getTGFcntB(vplist, &failCount);
               fCntBList.push_back(failCount);
            }
        }
      } // for (i)
   } // for (pos)

} // readTGHistRAM


void CSCDPIN96Type::routeEvents(const Slot slot,
    const map<const CSCEvent, RouteID, CSCEvent>& mapEvents,
    const set<UINT32>& setEventLines, multimap<UINT32, const CSCEvent*>& mapConnections)
{
    m_pDPIN96CardImpArrayPtr[slot]->routeEvents(mapEvents, setEventLines, mapConnections);
}

void CSCDPIN96Type::clearRoutes(const Slot slot)
{
    m_pDPIN96CardImpArrayPtr[slot]->clearRoutes();
}


void CSCDPIN96Type::readTGHistRamBySite(csc::UINT32 siteNumber,const csc::SignalID sigID, const std::string& sigName,
                                  std::vector<std::string>& sigNameList, std::vector<csc::UINT32>& fCntAList,
                                  std::vector<csc::UINT32>& fCntBList, std::vector<csc::UINT32>& tgData)
{
   csc::Site siteNum =static_cast<csc::Site>(siteNumber);
   vector<csc::ResID> resIDList;
   vector<csc::ResID>::iterator pos;
   vector<csc::Site> *qualifiedSites;
   vector<csc::Channel>* pChannels;

   int n, brdIndex = 0;
   bool status = true;
   csc::UINT32 i, j;
   csc::UINT32 vplist[2] = { 1, 0 };    // 1 channel
   csc::UINT32 data[S_PGHRAM];          // TGHRAM for 1 channel for S_PGHRAM locations
   csc::UINT32 failCount;               // fail count for 1 channel
   const csc::UINT32 startAddr = 0, endAddr = S_PGHRAM-1;

   // get list of qualify site from RsMap.  
   qualifiedSites = m_pRsMap->getQualifiedSites();
   if (qualifiedSites->size() == 0)
   {
      CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::readTGHistRAM() - Can't get qualified sites.");
      e.setFormattedMessage(e.getFormat());
      THROW_FORMAT(e);
   }

   //First get the list of resources that this signal is mapped to 
   m_pRsMap->getResources(sigID, true, resIDList);

   for (pos = resIDList.begin(); pos != resIDList.end(); ++pos)
   {
      status = getBrdIndexByResID(*pos, brdIndex); //get the brd# of the resource
      if (status != true)
      {
         CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::readTGHistRAM() - Can't get resource information by resource ID.");
         e.setFormattedMessage(e.getFormat());
         THROW_FORMAT(e);
      }

      for (i = 0; i < (*qualifiedSites).size(); i++)
      {
         // get qualified site number.
         if(siteNum == (*qualifiedSites)[i])
         {

             // Get list of channels associated w/ this sigID on this site.
             // It will return NULL if siteNum doesn't associate w/ resID.
             pChannels = m_pRsMap->getChannels(*pos, sigID, siteNum);
         
             if (pChannels)
             {
                 for (j = 0; j < pChannels->size(); j++)
                 {
                     vplist[1] = (*pChannels)[j];

                     m_pDPIN96CardImpArrayPtr[brdIndex]->getTGHistRam(vplist, startAddr, endAddr, data);
                     for (n = 0; n < S_TGHRAM; n++)
                     {
                         tgData.push_back(data[n]);
                     }

                     sigNameList.push_back(sigName);
                     m_pDPIN96CardImpArrayPtr[brdIndex]->getTGFcntA(vplist, &failCount);
                     fCntAList.push_back(failCount);
                     m_pDPIN96CardImpArrayPtr[brdIndex]->getTGFcntB(vplist, &failCount);
                     fCntBList.push_back(failCount);
                 }
             }
         }//for siteNum == (*qualifiedSites)[i]
      } // for (i)
   } // for (pos)

} // readTGHistRAM


void CSCDPIN96Type::initFormatLogicRam()
{
   vector<int>::const_iterator index;
   for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index){
       if (m_pDPIN96CardImpArrayPtr[*index]){
           m_pDPIN96CardImpArrayPtr[*index]->initFormatLogicRam();
       }
   }
}

// CR 82196 
// 1) Currently the connectADC() can only connect one channel to ADC regardless how many DPIN96 boards
// on the system. It is not scaled for D10 or D40.
// 2) If the associated channels by the given signal are on the different DPIN96 boards,
// all of them get connected to the ADC of each DPIN96 board at the same time. However, if multiple channels
// are on the same DPIN96 board, only the first channel can be connected.
// 3)If any channel was connected on ADC on previous call, they remain connected
// 4)Assume signal passing to this function is an elemental signal. 
// 5)The channel number connected to ADC and corresponding board index are stored for function
//  startADC() and getADCMeasResult() usage. 
void CSCDPIN96Type::connectMultipleADC (csc::UINT32 sigID)
    
{
    vector<csc::ResID> resIDList;
    vector<csc::Site> *qualifiedSites;
    vector<csc::Site>::iterator siteItr;
    vector<csc::Channel> *pChannels;
    csc::Channel chanNum = 0;
    int brdIndex = 0;    
    map<int, csc::Channel>::iterator iter;
    bool status;
    vector<csc::ResID>::iterator resItr;

    // if no qualified sites, do nothing 
    qualifiedSites = m_pRsMap->getQualifiedSites();
    if (qualifiedSites->size() == 0) {
        return;
    }

    DPIN96ConcurrentCache * psc = perSectionCache();
    // get list of resId associated w/ specified sig for all qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);
 
    for (resItr = resIDList.begin(); resItr != resIDList.end(); ++resItr) {

		// Get list of channels associated to given sigID on this site.
        for (siteItr = qualifiedSites->begin(); siteItr != qualifiedSites->end(); ++siteItr) {
            pChannels = m_pRsMap->getChannels(*resItr, sigID, *siteItr);
            // It will return NULL if siteNum doesn't associate w/ resID.
            if(pChannels) {
                brdIndex = 0;
                getBrdIndexByResID(*resItr, brdIndex);
                chanNum = (*pChannels)[0];
                // if the channel is connected already, do nothing, otherwise disconnect the previous one and
                // then connect the new one
                if ( (iter = psc->m_connectToAdcMap.find(brdIndex)) != psc->m_connectToAdcMap.end()) {
                    if (iter->second != chanNum) {
                        status = m_pDPIN96CardImpArrayPtr[brdIndex]->disconnectADC(iter->second);
                    }
                }
                status = m_pDPIN96CardImpArrayPtr[brdIndex]->connectADC(chanNum);
                if(status != true) {
                    CSCErrorHardwareFailureException e("CSCDPIN96Type::connectMultipleADC() - Error on writing to hardware.");
                    e.setFormattedMessage(e.getFormat(), " connecting multiple ADC on different DPIN96");
                    THROW_FORMAT(e);            
                }          
                psc->m_connectToAdcMap[brdIndex] = chanNum;
            }
        }
    }
}

void CSCDPIN96Type::connectMultipleADC (std::map<int, csc::Channel> &connectToAdcMap)
{
    map<int, csc::Channel>::iterator iter;
    map<int, csc::Channel>::iterator iterShould;

    DPIN96ConcurrentCache * psc = perSectionCache();
    for( iterShould = connectToAdcMap.begin(); iterShould != connectToAdcMap.end(); ++iterShould)
    {
	if ( (iter = psc->m_connectToAdcMap.find(iterShould->first)) != psc->m_connectToAdcMap.end())
		if (iter->second != iterShould->second )
			m_pDPIN96CardImpArrayPtr[iterShould->first]->disconnectADC(iter->second);
        
	if( !m_pDPIN96CardImpArrayPtr[ iterShould->first ]->connectADCQuick( iterShould->second ) ) {
		CSCErrorHardwareFailureException e("CSCDPIN96Type::connectMultipleADC() - Error on writing to hardware.");
		e.setFormattedMessage(e.getFormat(), " connecting multiple ADC on different DPIN96");
		THROW_FORMAT(e);            
	}          
	psc->m_connectToAdcMap[ iterShould->first ] = iterShould->second;
    }
    CSCUtilImpl::DMD_wait(0.000010);
}

void CSCDPIN96Type::connectADCMultiChannel (int nBoard, int VPMAddress)
{        
  if( !m_pDPIN96CardImpArrayPtr[ nBoard ]->connectADCMultiChannel( VPMAddress ) ) {
	CSCErrorHardwareFailureException e("CSCDPIN96Type::connectMultipleADC() - Error on writing to hardware.");
	e.setFormattedMessage(e.getFormat(), " connect ADC Multi Channel");
	THROW_FORMAT(e);            
  }
}

void CSCDPIN96Type::connectADCMultiChannel ( int nBoard, std::map<int, double*> &instanceValue, std::map<int, int> &instanceNchannel)
{

}
/*
void CSCDPIN96Type::connectADCMultiChannel (std::map<int, csc::Channel> &connectToAdcMap)
{
    map<int, csc::Channel>::iterator iter;
    map<int, csc::Channel>::iterator iterShould;

    for( iterShould = connectToAdcMap.begin(); iterShould != connectToAdcMap.end(); ++iterShould)
    {
	if ( (iter = psc->m_connectToAdcMap.find(iterShould->first)) != psc->m_connectToAdcMap.end())
		if (iter->second != iterShould->second )
			m_pDPIN96CardImpArrayPtr[iterShould->first]->disconnectADC(iter->second);
        
	if( !m_pDPIN96CardImpArrayPtr[ iterShould->first ]->connectADCQuick( iterShould->second ) ) {
		CSCErrorHardwareFailureException e("CSCDPIN96Type::connectMultipleADC() - Error on writing to hardware.");
		e.setFormattedMessage(e.getFormat(), " connecting multiple ADC on different DPIN96");
		THROW_FORMAT(e);            
	}          
	psc->m_connectToAdcMap[ iterShould->first ] = iterShould->second;
    }
    CSCUtilImpl::DMD_wait(0.000010);
}
*/
void CSCDPIN96Type::disconnectMultipleADC (csc::UINT32 sigID)
    
{
    vector<csc::ResID> resIDList;
    vector<csc::Site> *qualifiedSites;
    vector<csc::Channel> *pChannels;
    csc::Channel chanNum = 0;
    int brdIndex = 0;    
    bool status = true;
    map<int, csc::Channel>::iterator iter;
    vector<csc::Site>::iterator siteItr;
    vector<csc::ResID>::iterator resItr;

    // get list of qualify site from RsMap.  
    qualifiedSites = m_pRsMap->getQualifiedSites();
    if (qualifiedSites->size() == 0) {
        return;
    }

    DPIN96ConcurrentCache * psc = perSectionCache();
    // get list of resId associated w/ specified sig for all qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (resItr = resIDList.begin(); resItr != resIDList.end(); ++resItr) {

        // Get list of channels associated to given sigID on this site.
        for (siteItr = qualifiedSites->begin(); siteItr != qualifiedSites->end(); ++siteItr) {
            // Get list of channels associated to given sigID on this site.
            pChannels = m_pRsMap->getChannels(*resItr, sigID, *siteItr);
            // It will return NULL if siteNum doesn't associate w/ resID.
            if(pChannels) {
                brdIndex = 0;
                getBrdIndexByResID(*resItr, brdIndex);
                chanNum = (*pChannels)[0];
                status = m_pDPIN96CardImpArrayPtr[brdIndex]->disconnectADC(chanNum);
                if(status != true) {
                    CSCErrorHardwareFailureException e("CSCDPIN96Type::disconnectMultipleADC() - Error on writing to hardware.");
                    e.setFormattedMessage(e.getFormat(), " disconnecting multiple ADC from different DPIN96.");
                    THROW_FORMAT(e);            
                } 
                // erase the entry from psc->m_connectToAdcMap once disconnected
                if ( (iter = psc->m_connectToAdcMap.find(brdIndex)) != psc->m_connectToAdcMap.end()) {
                    if (iter->second == chanNum) {
                        psc->m_connectToAdcMap.erase(iter);
                    }
    	   }
	}          
        }  
   }
}

void CSCDPIN96Type::disconnectMultipleADC (std::map<int, csc::Channel> &disconnectFromAdcMap)
    
{
    map<int, csc::Channel>::iterator iter;
    map<int, csc::Channel>::iterator iterShould;

    DPIN96ConcurrentCache * psc = perSectionCache();
    for( iterShould = disconnectFromAdcMap.begin(); iterShould != disconnectFromAdcMap.end(); ++iterShould)
    {
	if( !m_pDPIN96CardImpArrayPtr[ iterShould->first ]->disconnectADC( iterShould->second ) ) {
		CSCErrorHardwareFailureException e("CSCDPIN96Type::disconnectMultipleADC() - Error on writing to hardware.");
		e.setFormattedMessage(e.getFormat(), " disconnecting multiple ADC from different DPIN96.");
		THROW_FORMAT(e);            
	}          
	if ( (iter = psc->m_connectToAdcMap.find(iterShould->first)) != psc->m_connectToAdcMap.end())
		if (iter->second == iterShould->second )
			psc->m_connectToAdcMap.erase(iter);
    }

}

void CSCDPIN96Type::startADCConversion(csc::UINT32 sigID)
    
{
    vector<csc::ResID> resIDList;
    vector<csc::Site> *qualifiedSites;
    vector<csc::Channel> *pChannels;
    csc::Channel chanNum = 0;
    int brdIndex = 0;    
    bool status = true;
    map<int, csc::Channel>::iterator iter;
    vector<csc::Site>::iterator siteItr;
    vector<csc::ResID>::iterator resItr;

    // get list of qualify site from RsMap.  
    qualifiedSites = m_pRsMap->getQualifiedSites();
    if (qualifiedSites->size() == 0) {
        return;
    }

    DPIN96ConcurrentCache * psc = perSectionCache();
    if(psc->m_connectToAdcMap.size() == 0) {
        // Error if no any channel is connected to ADC
        CSCErrorNoPinConnectADCException e("CSCDPIN96Type::startADCConversion() - No any signal being connected to ADC.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);
    }
    // if user sets adc delay. then wait for settling before trigger ADC conversion.
    if(psc->m_dADCDelay > 0.0 ){
        CSCUtilImpl::DMD_wait(psc->m_dADCDelay);
    }

    // get list of resId associated w/ specified sig for all qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);

    for (resItr = resIDList.begin(); resItr != resIDList.end(); ++resItr) {
        // Get list of channels associated to given sigID on this site.
        for (siteItr = qualifiedSites->begin(); siteItr != qualifiedSites->end(); ++siteItr) {
            // Get list of channels associated to given sigID on this site.
            pChannels = m_pRsMap->getChannels(*resItr, sigID, *siteItr);
            // It will return NULL if siteNum doesn't associate w/ resID.
            if(pChannels) {
                brdIndex = 0;
                getBrdIndexByResID(*resItr, brdIndex);
                chanNum = (*pChannels)[0];
                // erase the entry from psc->m_connectToAdcMap once disconnected
                if ( (iter = psc->m_connectToAdcMap.find(brdIndex)) != psc->m_connectToAdcMap.end()) {
                    if (iter->second == chanNum) {
                        status = m_pDPIN96CardImpArrayPtr[brdIndex]->startADCConversion();
                        if(status != true) {
                            CSCErrorHardwareFailureException e("CSCDPIN96Type::startADCConversion() - Error on writing to hardware.");
                            e.setFormattedMessage(e.getFormat(), " starting ADC oncersion by signal ID.");
                            THROW_FORMAT(e);            
                        }          
                    }
                }
            }
        }
    }
}

void CSCDPIN96Type::startMultipleADCConversion (std::map<int, csc::Channel> &startAdcMap)
    
{
    map<int, csc::Channel>::iterator iter;
    map<int, csc::Channel>::iterator iterShould;

    DPIN96ConcurrentCache * psc = perSectionCache();
    if(psc->m_connectToAdcMap.size() == 0) {
        // Error if no any channel is connected to ADC
        CSCErrorNoPinConnectADCException e("CSCDPIN96Type::startADCConversion() - No any signal being connected to ADC.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);
    }
    
    // if user sets adc delay. then wait for settling before trigger ADC conversion.
    if(psc->m_dADCDelay > 0.0 )
        CSCUtilImpl::DMD_wait(psc->m_dADCDelay);
    
    for( iterShould = startAdcMap.begin(); iterShould != startAdcMap.end(); ++iterShould)
    {
	if( !m_pDPIN96CardImpArrayPtr[ iterShould->first ]->startADCConversion() ) {
		CSCErrorHardwareFailureException e("CSCDPIN96Type::startMultipleADCConversion() - Error on writing to hardware.");
		e.setFormattedMessage(e.getFormat(), " starting conversion on multiple ADC on different DPIN96");
		THROW_FORMAT(e);            
	}          
    }
}

void CSCDPIN96Type::startADCMultiChannel (int nBoard, int method) // there are two methods for performing this measurement
    
{    
    DPIN96ConcurrentCache * psc = perSectionCache();
  // if user sets adc delay. then wait for settling before trigger ADC conversion.
  if(psc->m_dADCDelay > 0.0 )
	CSCUtilImpl::DMD_wait(psc->m_dADCDelay);
  // still need to replace method startADCConversion()
  if( !m_pDPIN96CardImpArrayPtr[ nBoard ]->startADCMultiChannel( method ) ) {
	CSCErrorHardwareFailureException e("CSCDPIN96Type::startADCMultiChannelConversion() - Error on writing to hardware.");
	e.setFormattedMessage(e.getFormat(), " starting ADC conversion of multiple channels");
	THROW_FORMAT(e);            
  }           
}


void CSCDPIN96Type::getADCMeasResult(csc::UINT32 sigID, double &result)
{
    double measResult = 0.0;
    vector<csc::Site> *qualifiedSites;
    csc::Channel chanNum = 0;
    int brdIndex = 0;    
    bool status = true;

    // get list of qualify site from RsMap.  
    qualifiedSites = m_pRsMap->getQualifiedSites();
    if (qualifiedSites->size() == 0) {
        return;
    }

    // CR48002: wait 10us HW fixed settling time before reading data.
    // The reason adding delay here instead of cardimp class is because that on 
    // multi-site (on multiple brds), it only need to add this delay before the 
    // first board to improve the speed.
    CSCUtilImpl::DMD_wait(0.000010); // 10 us sittling time.
    status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    const double max = m_pDPIN96CardImpArrayPtr[brdIndex]->getFeature()->getADCMeasMaxAllowance();
    if (status) {

        status = m_pDPIN96CardImpArrayPtr[brdIndex]->getADCMeasResult(measResult);
	if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::getADCMeasResult() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " read back ADC measure result.");
            THROW_FORMAT(e);            
        }          
    }

    // boundary check. Throw error exception if result is out of the range.
    if(measResult < dpin96::ADC_Meas_Min_Allowance || measResult > max) {
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getADCMeasResult() - Error on ADC read back. It is out of valid ADC range.");
        e.setFormattedMessage(e.getFormat(), " read back ADC measure result. The read back data is out of ADC range.");
        THROW_FORMAT(e);
    }

    result = measResult;

}

void CSCDPIN96Type::getADCMeasResult(csc::UINT32 sigID, std::vector< double > &result)
{
    vector<csc::Site> *qualifiedSites;
    csc::Channel chanNum = 0;
    int brdIndex = 0;    
    bool status = true;

    // get list of qualify site from RsMap.  
    qualifiedSites = m_pRsMap->getQualifiedSites();
    if (qualifiedSites->size() == 0) {
        return;
    }

    // CR48002: wait 10us HW fixed settling time before reading data.
    // The reason adding delay here instead of cardimp class is because that on 
    // multi-site (on multiple brds), it only need to add this delay before the 
    // first board to improve the speed.
    CSCUtilImpl::DMD_wait(0.000010); // 10 us sittling time.
    status = getFirstSiteChanBySig(sigID, brdIndex, chanNum);
    const double max = m_pDPIN96CardImpArrayPtr[brdIndex]->getFeature()->getADCMeasMaxAllowance();
    if (status) {

        status = m_pDPIN96CardImpArrayPtr[brdIndex]->getADCMeasResult(result);
	if(status != true) {
            CSCErrorHardwareFailureException e("CSCDPIN96Type::getADCMeasResult() - Error on writing to hardware.");
            e.setFormattedMessage(e.getFormat(), " read back ADC measure result.");
            THROW_FORMAT(e);            
        }          
    }

    int nSize = result.size();
    for( int n = 0; n < nSize; n++ )
	// CR46276: boundary check. Throw error exception if result is out of the range.
	if(result[n] < dpin96::ADC_Meas_Min_Allowance || result[n] > max) {
		CSCErrorHardwareFailureException e("CSCDPIN96Type::getADCMeasResult() - Error on ADC read back. It is out of valid ADC range.");
		e.setFormattedMessage(e.getFormat(), " read back ADC measure result. The read back data is out of ADC range.");
		THROW_FORMAT(e);
	}

}

void CSCDPIN96Type::getMultipleADCMeasResult( std::map<int, double * > &aBoardVal )
{
    std::map<int, double * >::iterator iter;

    // CR48002: wait 10us HW fixed settling time before reading data.
    // The reason adding delay here instead of cardimp class is because that on 
    // multi-site (on multiple brds), it only need to add this delay before the 
    // first board to improve the speed.
    CSCUtilImpl::DMD_wait(0.000010); // 10 us sittling time.
    for( iter = aBoardVal.begin(); iter != aBoardVal.end(); iter ++)
    {
	const double max = m_pDPIN96CardImpArrayPtr[ iter->first ]->getFeature()->getADCMeasMaxAllowance();
	double & measResult = *(iter->second);
	if( !m_pDPIN96CardImpArrayPtr[ iter->first ]->getADCMeasResult( measResult ) ) {
		CSCErrorHardwareFailureException e("CSCDPIN96Type::getMultipleADCMeasResult() - Error on writing to hardware.");
		e.setFormattedMessage(e.getFormat(), " read back ADC measure result.");
		THROW_FORMAT(e);            
	}          
	
	// boundary check. Throw error exception if result is out of the range.
	if(measResult < dpin96::ADC_Meas_Min_Allowance || measResult > max) {
		CSCErrorHardwareFailureException e("CSCDPIN96Type::getMultipleADCMeasResult() - Error on ADC read back. It is out of valid ADC range.");
		e.setFormattedMessage(e.getFormat(), " read back ADC measure result. The read back data is out of ADC range.");
		THROW_FORMAT(e);
	}
    }
}

// This will get the measurements out of the FIFO
// don't really need the channel, but can be used for validation
void CSCDPIN96Type::getADCMeasMultiChannel( int board, std::map< int, double* > &instanceValue )
{
	if( !m_pDPIN96CardImpArrayPtr[ board ]->getADCMeasMultiChannel( instanceValue ) ) {
		CSCErrorHardwareFailureException e("CSCDPIN96Type::getADCMeasMultiChannel() - Error on writing to hardware.");
		e.setFormattedMessage(e.getFormat(), " read back ADC measure result for multiple channels.");
		THROW_FORMAT(e);            
	}          
}

void CSCDPIN96Type::getMultipleADCMeasResult( std::map<int, std::vector< double > * > &aBoardVal )
{
    std::map<int, std::vector< double > * >::iterator iter;
    int nSize;
    
    // CR48002: wait 10us HW fixed settling time before reading data.
    // The reason adding delay here instead of cardimp class is because that on 
    // multi-site (on multiple brds), it only need to add this delay before the 
    // first board to improve the speed.
    CSCUtilImpl::DMD_wait(0.000010); // 10 us sittling time.
    for( iter = aBoardVal.begin(); iter != aBoardVal.end(); iter ++)
    {
	const double max = m_pDPIN96CardImpArrayPtr[ iter->first ]->getFeature()->getADCMeasMaxAllowance();
	if( !m_pDPIN96CardImpArrayPtr[ iter->first ]->getADCMeasResult( *(iter->second ) ) ) {
		CSCErrorHardwareFailureException e("CSCDPIN96Type::getMultipleADCMeasResult() - Error on writing to hardware.");
		e.setFormattedMessage(e.getFormat(), " read back ADC measure result.");
		THROW_FORMAT(e);            
	}          
	
	nSize = iter->second->size();
	for( int n = 0; n < nSize; n++ )
	{
		double & measResult = (*(iter->second))[n];
		// boundary check. Throw error exception if result is out of the range.
		if(measResult < dpin96::ADC_Meas_Min_Allowance || measResult > max) {
			CSCErrorHardwareFailureException e("CSCDPIN96Type::getMultipleADCMeasResult() - Error on ADC read back. It is out of valid ADC range.");
			e.setFormattedMessage(e.getFormat(), " read back ADC measure result. The read back data is out of ADC range.");
			THROW_FORMAT(e);
		}
	}
    }
}

void CSCDPIN96Type::getConnectedADCSignals(std::set<csc::SignalID> &sigIDList)
{
    map<int, csc::Channel>::iterator iter;
    csc::InstrumentVersion version = 0;
    csc::ResID  resID;
    vector<csc::SignalID> signalList;
    vector<csc::Site> siteList;
    vector<csc::SignalID>::iterator sigIter;

    DPIN96ConcurrentCache * psc = perSectionCache();
    sigIDList.clear();
    for (iter = psc->m_connectToAdcMap.begin(); iter != psc->m_connectToAdcMap.end(); ++iter) {
        resID = getResIDByBrdIndex(iter->first, version);
        m_pRsMap->getSignalSite( resID, iter->second, signalList, siteList, true);
        for (sigIter = signalList.begin(); sigIter != signalList.end(); ++sigIter) {
            sigIDList.insert(*sigIter);
        }
    }   
}

bool CSCDPIN96Type::isDMACapable(const vector<ResID>& vecResID)
{
    if (m_bOnline)
    {
    int brdIndex;
    UINT32 major, minor, build;
    vector<ResID>::const_iterator iter = vecResID.begin();
    bool bDMACapable = true;
    while (iter != vecResID.end() && bDMACapable)
    {
        if (getInstrumentType(getInstrumentIDByResID(*iter)) ==  keInstrumentType_DPin96)
        {
            getBrdIndexByResID(*iter, brdIndex);
            if (m_pDPIN96CardImpArrayPtr[brdIndex])
            {
                m_pDPIN96CardImpArrayPtr[brdIndex]->getBI_FW_Rev(major, minor, build);
                //printf("BI version is %d.%d.%d\n", major, minor, build);
                // starting from 3.2.3 DPIN96 supports DMA loading
                if (major < 3 || (major == 3 && minor < 2) || (major == 3 && minor == 2 && build < 3))
                {
                    bDMACapable = false;
                }
            }
            else
            {
                bDMACapable = false;
            }
        }
        ++iter;
    }
    return bDMACapable;
    }
    return false;
}

void CSCDPIN96Type::setDCMCaptureStartAddress(unsigned long long address)
{
    vector<int>::const_iterator index;
    for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index){
        if (m_pDPIN96CardImpArrayPtr[*index]){
            m_pDPIN96CardImpArrayPtr[*index]->setDCMCaptureStartAddress(address);
        }
    }
}

void CSCDPIN96Type::unsetDCMCaptureStartAddress()
{
    vector<int>::const_iterator index;
    for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index){
        if (m_pDPIN96CardImpArrayPtr[*index]){
            m_pDPIN96CardImpArrayPtr[*index]->unsetDCMCaptureStartAddress();
        }
    }
}


csc::VecMemAddr CSCDPIN96Type::getValidScanAddress(csc::VecMemAddr uiAddr)
{
    csc::VecMemAddr retAddr = uiAddr;
    csc::VecMemAddr tmpAddr;
    vector<int>::const_iterator index;
    //check midex case when some boards are 32M and others are 16M
    for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index){
        if (m_pDPIN96CardImpArrayPtr[*index]){
            tmpAddr = m_pDPIN96CardImpArrayPtr[*index]->getValidScanAddress(uiAddr);
            if (tmpAddr > retAddr)
            {
                retAddr = tmpAddr;
            }   
        }
    }
    return retAddr;
}


void 
CSCDPIN96Type::getAllAcTgEdgeTypes( const csc::SignalID sigID,
				   vector<int>& allTgEdgeTypes )
{
    vector<int> brdIndexList;

    getSlotIndexList ( "setAcCalNameEnumMap", sigID, brdIndexList );

    vector<int>::iterator brdIndexItor = brdIndexList.begin ( );
    for( ; brdIndexItor != brdIndexList.end( ); ++brdIndexItor ){

	int brdIndex = *brdIndexItor;
	if( m_pDPIN96CardImpArrayPtr[brdIndex] != 0 ) {
	    m_pDPIN96CardImpArrayPtr[brdIndex]->getAllAcTgEdgeTypes ( allTgEdgeTypes );
						
	}

    }
}

void 
CSCDPIN96Type::setAcCalibratedState ( const csc::SignalID sigID,
				      bool  calibratedState )
{
    vector<int> brdIndexList;

    getSlotIndexList ( "setAcCalibratedState", sigID, brdIndexList );

    vector<int>::iterator brdIndexItor = brdIndexList.begin ( );
    for( ; brdIndexItor != brdIndexList.end( ); ++brdIndexItor ){

	int brdIndex = *brdIndexItor;
	if(m_pDPIN96CardImpArrayPtr[brdIndex] != 0){
	    m_pDPIN96CardImpArrayPtr[brdIndex]->setAcCalibratedState ( calibratedState );
	}
    }
}

void 
CSCDPIN96Type::getAcCalibratedState ( const csc::SignalID sigID,
				      bool& calibratedState )
{
    vector<int> brdIndexList;

    getSlotIndexList ( "getAcCalibratedState", sigID, brdIndexList );

    vector<int>::iterator brdIndexItor = brdIndexList.begin ( );
    for( ; brdIndexItor != brdIndexList.end( ); ++brdIndexItor ){

	int brdIndex = *brdIndexItor;
	if(m_pDPIN96CardImpArrayPtr[brdIndex] != 0){
	    m_pDPIN96CardImpArrayPtr[brdIndex]->getAcCalibratedState ( calibratedState );
	}
    }

}

//-------------------------------------------------------------------
//
void 
CSCDPIN96Type::setAcCalRevLevel ( const csc::SignalID sigID,
				  unsigned int        majorRev,
				  unsigned int        minorRev)
{
    vector<int> brdIndexList;

    getSlotIndexList ( "getAcCalibratedState", sigID, brdIndexList );

    vector<int>::iterator brdIndexItor = brdIndexList.begin ( );
    for( ; brdIndexItor != brdIndexList.end( ); ++brdIndexItor ){

	int brdIndex = *brdIndexItor;
	if(m_pDPIN96CardImpArrayPtr[brdIndex] != 0){
	    m_pDPIN96CardImpArrayPtr[brdIndex]->setAcCalRevLevel ( majorRev,
								   minorRev );
	}
    }

}


void 
CSCDPIN96Type::getAcCalRevLevel ( const csc::SignalID sigID,
				  unsigned int&       majorRev,
				  unsigned int&       minorRev )
{
    vector<int> brdIndexList;

    getSlotIndexList ( "getAcCalibrationDate", sigID, brdIndexList );

    vector<int>::iterator brdIndexItor = brdIndexList.begin ( );
    for( ; brdIndexItor != brdIndexList.end( ); ++brdIndexItor ){

	int brdIndex = *brdIndexItor;
	if(m_pDPIN96CardImpArrayPtr[brdIndex] != 0){
	    m_pDPIN96CardImpArrayPtr[brdIndex]->getAcCalRevLevel (  majorRev,
								   minorRev );
	}
    }

}
    
//-------------------------------------------------------------------
//
void 
CSCDPIN96Type::setAcCalibrationDate ( const csc::SignalID sigID,
				      const time_t& date )
{
    vector<int> brdIndexList;

    getSlotIndexList ( "setAcCalibrationDate", sigID, brdIndexList );

    vector<int>::iterator brdIndexItor = brdIndexList.begin ( );
    for( ; brdIndexItor != brdIndexList.end( ); ++brdIndexItor ){

	int brdIndex = *brdIndexItor;
	if(m_pDPIN96CardImpArrayPtr[brdIndex] != 0){
	    m_pDPIN96CardImpArrayPtr[brdIndex]->setAcCalibrationDate ( date );
	}
    }

}

void 
CSCDPIN96Type::getAcCalibrationDate ( const csc::SignalID sigID,
				      time_t& date )
{
    vector<int> brdIndexList;

    getSlotIndexList ( "getAcCalibrationDate", sigID, brdIndexList );

    vector<int>::iterator brdIndexItor = brdIndexList.begin ( );
    for( ; brdIndexItor != brdIndexList.end( ); ++brdIndexItor ){

	int brdIndex = *brdIndexItor;
	if(m_pDPIN96CardImpArrayPtr[brdIndex] != 0){
	    m_pDPIN96CardImpArrayPtr[brdIndex]->getAcCalibrationDate ( date );
	}
    }

}

//-------------------------------------------------------------------
//
void
CSCDPIN96Type::setAcCalVenusType ( const csc::SignalID sigID,
				   unsigned int        venusType )
{
    vector<int> brdIndexList;

    getSlotIndexList ( "setAcCalVenusType", sigID, brdIndexList );

    vector<int>::iterator brdIndexItor = brdIndexList.begin ( );
    for( ; brdIndexItor != brdIndexList.end( ); ++brdIndexItor ){

	int brdIndex = *brdIndexItor;
	if(m_pDPIN96CardImpArrayPtr[brdIndex] != 0){
	    m_pDPIN96CardImpArrayPtr[brdIndex]->setAcCalVenusType ( venusType );
	}
    }
}

//-------------------------------------------------------------------
//
void
CSCDPIN96Type::getAcCalVenusType ( const csc::SignalID sigID ,
				   unsigned int&       venusType )
{
    vector<int> brdIndexList;

    getSlotIndexList ( "getAcCalVenusType", sigID, brdIndexList );

    vector<int>::iterator brdIndexItor = brdIndexList.begin ( );
    for( ; brdIndexItor != brdIndexList.end( ); ++brdIndexItor ){

	int brdIndex = *brdIndexItor;
	if(m_pDPIN96CardImpArrayPtr[brdIndex] != 0){
	    m_pDPIN96CardImpArrayPtr[brdIndex]->getAcCalVenusType ( venusType );
	}
    }

}

//-------------------------------------------------------------------
//
void
CSCDPIN96Type::setAcCalTimeScale ( const csc::SignalID sigID,
				   double              timeScale )
{
    vector<int> brdIndexList;

    getSlotIndexList ( "setAcCalTimeScale", sigID, brdIndexList );

    vector<int>::iterator brdIndexItor = brdIndexList.begin ( );
    for( ; brdIndexItor != brdIndexList.end( ); ++brdIndexItor ){

	int brdIndex = *brdIndexItor;
	if(m_pDPIN96CardImpArrayPtr[brdIndex] != 0){
	    m_pDPIN96CardImpArrayPtr[brdIndex]->setAcCalTimeScale ( timeScale );
	}
    }

}

//-------------------------------------------------------------------
//
void
CSCDPIN96Type::getAcCalTimeScale ( const csc::SignalID sigID,
				   double&             timeScale )
{
    vector<int> brdIndexList;

    getSlotIndexList ( "getAcCalTimeScale", sigID, brdIndexList );

    vector<int>::iterator brdIndexItor = brdIndexList.begin ( );
    for( ; brdIndexItor != brdIndexList.end( ); ++brdIndexItor ){

	int brdIndex = *brdIndexItor;
	if(m_pDPIN96CardImpArrayPtr[brdIndex] != 0){
	    m_pDPIN96CardImpArrayPtr[brdIndex]->getAcCalTimeScale ( timeScale );
	}
    }

}
    
void 
CSCDPIN96Type::setAcCalibrationData ( const csc::SignalID sigID,
				      const std::string&                              edgeType,
				      const std::vector< std::vector<unsigned int> >& calValues)
{
    vector<int> brdIndexList;

    getSlotIndexList ( "setAcCalibrationData", sigID, brdIndexList );

    vector<int>::iterator brdIndexItor = brdIndexList.begin ( );
    for( ; brdIndexItor != brdIndexList.end( ); ++brdIndexItor ){

	int brdIndex = *brdIndexItor;
	if(m_pDPIN96CardImpArrayPtr[brdIndex] != 0){
	    m_pDPIN96CardImpArrayPtr[brdIndex]->setAcCalibrationData ( edgeType, calValues);
	}
    }

}

void 
CSCDPIN96Type::getAcCalibrationData ( const csc::SignalID sigID,
				      const std::string&                        edgeType,
				      std::vector< std::vector<unsigned int> >& calValues)
{
    vector<int> brdIndexList;

    getSlotIndexList ( "getAcCalibrationData", sigID, brdIndexList );

    vector<int>::iterator brdIndexItor = brdIndexList.begin ( );
    for( ; brdIndexItor != brdIndexList.end( ); ++brdIndexItor ){

	int brdIndex = *brdIndexItor;
	if(m_pDPIN96CardImpArrayPtr[brdIndex] != 0){
	    m_pDPIN96CardImpArrayPtr[brdIndex]->getAcCalibrationData (edgeType, calValues);
	}
    }

}

void 
CSCDPIN96Type::saveAcCalibrationData ( const csc::SignalID sigID )
{
    vector<int> brdIndexList;

    getSlotIndexList ( "saveAcCalibrationData", sigID, brdIndexList );

    vector<int>::iterator brdIndexItor = brdIndexList.begin ( );
    for( ; brdIndexItor != brdIndexList.end( ); ++brdIndexItor ){

	int brdIndex = *brdIndexItor;
	if(m_pDPIN96CardImpArrayPtr[brdIndex] != 0){
	    m_pDPIN96CardImpArrayPtr[brdIndex]->saveAcCalibrationData ( );
	}
    }

}

void
CSCDPIN96Type::setAcCalTypeLegacyCommonNode  ( const csc::SignalID sigID )
{
    vector<int> brdIndexList;

    getSlotIndexList ( "setAcCalTypeLegacyCommonNode ", sigID, brdIndexList );

    vector<int>::iterator brdIndexItor = brdIndexList.begin ( );
    for( ; brdIndexItor != brdIndexList.end( ); ++brdIndexItor ){

	int brdIndex = *brdIndexItor;
	if(m_pDPIN96CardImpArrayPtr[brdIndex] != 0){
	    m_pDPIN96CardImpArrayPtr[brdIndex]->setAcCalTypeLegacyCommonNode  ( );
	}
    }

}
    
/*
 * This routine returns the CSCDPIN96CardImp associated with the
 * the first signal in the signal group
 */
CSCDPIN96CardImp* 
CSCDPIN96Type::getDpin96CardImp(csc::SignalID sigID )
{

    vector<int>  brdIndexList;
    
    getSlotIndexList ( "getDpin96CardImp", sigID, brdIndexList );

    assert ( brdIndexList.size ( ) > 0 );

    int brdIndex = brdIndexList[ 0 ];

    assert ( m_pDPIN96CardImpArrayPtr[brdIndex] != 0 );

    return m_pDPIN96CardImpArrayPtr[brdIndex];
}

CSCDPIN96CardImp *CSCDPIN96Type::getDpin96CardImpBySlot(csc::UINT32 slot)
{
    return m_pDPIN96CardImpArrayPtr[slot];
}

void 
CSCDPIN96Type::getSlotIndexList ( const std::string&     funcName,
				  const csc::SignalID    sigID,
				  vector<int>&           brdIndexList )
{
    static std::string className ( "CSCDPIN96Type::" );

    brdIndexList.clear ( );

    vector<csc::ResID> resIDList;
    m_pRsMap->getResources(sigID, true, resIDList);

    vector<csc::ResID>::iterator resIdItor;
    for( resIdItor = resIDList.begin(); resIdItor != resIDList.end(); ++resIdItor ) {
	int brdIndex = 0;
	bool status = getBrdIndexByResID(*resIdItor, brdIndex);

	if(status != true) {
	    std::string msg = className + funcName + "Can't get resource information by resource ID.";
	    CSCErrorServicesInvalidResInfoException e( msg.c_str ( ) );
	    e.setFormattedMessage(e.getFormat());
	    THROW_FORMAT(e);

	}

	brdIndexList.push_back ( brdIndex );
    }
}


void CSCDPIN96Type::setStopCounter(
    const csc::UINT32 stopCounter)
{
    vector<int>::const_iterator index;
    // set to all boards, ignore the signalID
    for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end();
     ++index ){

        if( m_pDPIN96CardImpArrayPtr[*index] ) {
            m_pDPIN96CardImpArrayPtr[*index]->setStopCounter(stopCounter);
        }
    }
}

csc::UINT32 CSCDPIN96Type::getStopCounter()
{
    csc::UINT32 counter = 0;
    vector<int>::const_iterator index;
    // set to all boards, ignore the signalID
    for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end();
     ++index ){

        if( m_pDPIN96CardImpArrayPtr[*index] ) {
            counter = m_pDPIN96CardImpArrayPtr[*index]->getStopCounter();
            break;
        }
    }
    return counter;
}

void CSCDPIN96Type::enableStopCounter()
{
    vector<int>::const_iterator index;
    // set to all boards, ignore the signalID
    for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end();
     ++index ){

        if( m_pDPIN96CardImpArrayPtr[*index] ) {
            m_pDPIN96CardImpArrayPtr[*index]->enableStopCounter();
        }
    }
}

void CSCDPIN96Type::disableStopCounter()
{
    vector<int>::const_iterator index;
    // set to all boards, ignore the signalID
    for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end();
     ++index ){

        if( m_pDPIN96CardImpArrayPtr[*index] ) {
            m_pDPIN96CardImpArrayPtr[*index]->disableStopCounter();
        }
    }
}

CSC::DMD::CSCEnableStatus CSCDPIN96Type::getStopCounterStatus()
{
    CSC::DMD::CSCEnableStatus status = DISABLE;
    vector<int>::const_iterator index;
    for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end();
     ++index ){

        if( m_pDPIN96CardImpArrayPtr[*index] ) {
            status = m_pDPIN96CardImpArrayPtr[*index]->getStopCounterStatus();
            break;
        }
    }
    return status;
}

void CSCDPIN96Type::selectCaptureAttribute(
    const CSC::DMD::CSCDCMAttr attribute)
{
    selectCaptureAttribute(attribute, 3);
}
void CSCDPIN96Type::selectCaptureAttribute(
    const CSC::DMD::CSCDCMAttr attribute, int mc_num)
{
    vector<int>::const_iterator index;
    // set to all boards, ignore the signalID
    for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end();
     ++index ){

        if( m_pDPIN96CardImpArrayPtr[*index] ) {
            m_pDPIN96CardImpArrayPtr[*index]->selectCaptureAttribute(attribute, mc_num);
        }
    }
}

CSC::DMD::CSCDCMAttr CSCDPIN96Type::getCaptureAttribute()
{

    CSC::DMD::CSCDCMAttr attribute = DCM_ATTR_CYC;
    vector<int>::const_iterator index;
    // set to all boards, ignore the signalID
    for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end();
     ++index ){

        if( m_pDPIN96CardImpArrayPtr[*index] ) {
            attribute = m_pDPIN96CardImpArrayPtr[*index]->getCaptureAttribute();
            break;
        }
    }
    return attribute;
}

void CSCDPIN96Type::setArmControl(const CSC::DMD::CSCDCMArm armCtrl)
{
    vector<int>::const_iterator index;

    // set to all boards, ignore the signalID
    for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end();
     ++index ){

        if( m_pDPIN96CardImpArrayPtr[*index] ) {
            m_pDPIN96CardImpArrayPtr[*index]->setArmControl(armCtrl);
        }
    }
}

CSC::DMD::CSCDCMArm CSCDPIN96Type::getArmControl()
{
    CSC::DMD::CSCDCMArm armCtrl;
    vector<int>::const_iterator index;
    for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end();
     ++index ){
        if( m_pDPIN96CardImpArrayPtr[*index] ) {
            armCtrl = m_pDPIN96CardImpArrayPtr[*index]->getArmControl();
            break;
        }
    }
    return armCtrl;
}

void CSCDPIN96Type::setArmAddr(const unsigned long long vMemAddr)
{
    vector<int>::const_iterator index;

    // set to all boards, ignore the signalID
    for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end();
     ++index ){

        if( m_pDPIN96CardImpArrayPtr[*index] ) {
            m_pDPIN96CardImpArrayPtr[*index]->setArmAddr(vMemAddr);
        }
    }
}

void CSCDPIN96Type::getArmAddr(unsigned long long &vMemAddr)
{
    vector<int>::const_iterator index;
    for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end();
     ++index ){
        if( m_pDPIN96CardImpArrayPtr[*index] ) {
            m_pDPIN96CardImpArrayPtr[*index]->getArmAddr(vMemAddr);
            break;
        }
    }
}

void CSCDPIN96Type::setTrigCycle(const csc::UINT32 cycle)
{
    vector<int>::const_iterator index;

    // set to all boards, ignore the signalID
    for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end();
     ++index ){

        if( m_pDPIN96CardImpArrayPtr[*index] ) {
            m_pDPIN96CardImpArrayPtr[*index]->setTrigCycle(cycle);
        }
    }
}

csc::UINT32 CSCDPIN96Type::getTrigCycle()
{
    csc::UINT32 cycle;
    vector<int>::const_iterator index;
    for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end();
     ++index ){
        if( m_pDPIN96CardImpArrayPtr[*index] ) {
            cycle = m_pDPIN96CardImpArrayPtr[*index]->getTrigCycle();
            break;
        }
    }
    return cycle;
}

void CSCDPIN96Type::setTrigControl(const CSC::DMD::CSCDCMTrig trig)
{
    vector<int>::const_iterator index;

    // set to all boards, ignore the signalID
    for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end();
     ++index ){

        if( m_pDPIN96CardImpArrayPtr[*index] ) {
            m_pDPIN96CardImpArrayPtr[*index]->setTrigControl(trig);
        }
    }
}

CSC::DMD::CSCDCMTrig CSCDPIN96Type::getTrigControl()
{
    CSC::DMD::CSCDCMTrig trigCtrl;
    vector<int>::const_iterator index;
    for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end();
     ++index ){
        if( m_pDPIN96CardImpArrayPtr[*index] ) {
            trigCtrl = m_pDPIN96CardImpArrayPtr[*index]->getTrigControl();
            break;
        }
    }
    return trigCtrl;
}

void CSCDPIN96Type::resetArmTrig()
{
    vector<int>::const_iterator index;

    // set to all boards, ignore the signalID
    for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end();
     ++index ){

        if( m_pDPIN96CardImpArrayPtr[*index] ) {
            m_pDPIN96CardImpArrayPtr[*index]->resetArmTrig();
        }
    }
}

void CSCDPIN96Type::setDCMQualifyMode(const csc::UINT32 mode)
{
    vector<int>::const_iterator index;

    // set to all boards, ignore the signalID
    for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end();
     ++index ){

        if( m_pDPIN96CardImpArrayPtr[*index] ) {
            m_pDPIN96CardImpArrayPtr[*index]->setDCMQualifyMode(mode);
        }
    }
}

void CSCDPIN96Type::setDCMCaptureMatchAddress(unsigned long long address)
{
    vector<int>::const_iterator index;
    for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index){
        if (m_pDPIN96CardImpArrayPtr[*index]){
            m_pDPIN96CardImpArrayPtr[*index]->setCaptureRangeForMatchCycles(address, 1);
        }
    }
}

void CSCDPIN96Type::unsetDCMCaptureMatchAddress(unsigned long long address)
{
    vector<int>::const_iterator index;
    for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index){
        if (m_pDPIN96CardImpArrayPtr[*index]){
            m_pDPIN96CardImpArrayPtr[*index]->setCaptureRangeForMatchCycles(address, 0);
        }
    }
}

csc::UINT32 CSCDPIN96Type::getConcurrentCycleCount(SignalID sigID)
{
    csc::UINT32 result = 0;
    vector<Site>* sites = m_pRsMap->getQualifiedSites();
    if (sites->size() > 0)
    {
        vector<CSCRM_ResChannelPair*>* pList = m_pRsMap->getResChannel(sigID, *(sites->begin()));
        if (pList && pList->size() > 0)
        {
            CSCRM_ResChannelPair* pPair = *pList->begin();
            ResID resID = pPair->getResource();
            Channel channel = pPair->getChannel();
            UINT32 uiIndex = getSlot(resID);
            if (m_pDPIN96CardImpArrayPtr[uiIndex])
            {
                result = m_pDPIN96CardImpArrayPtr[uiIndex]->getConcurrentTagCounter(channel / 48);
            }
        }
        else
        {
            //  not from this instrument type
            CSCErrorServicesInstrTypeNotSupportAPIException e("CSCDPIN96Type::getConcurrentCycleCount() - This API is not supported on the specified instrument.");
            e.setFormattedMessage(e.getFormat(), "getConcurrentCycleCount()");
            THROW_FORMAT(e);    
        }
    }
    else
    {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getConcurrentCycleCount() - Can't get qualified sites.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);
    }
    return result;
}

csc::UINT32 CSCDPIN96Type::getOMNITagCounter(SignalID sigID)
{
    csc::UINT32 result = 0;
    vector<Site>* sites = m_pRsMap->getQualifiedSites();
    if (sites->size() > 0)
    {
        vector<CSCRM_ResChannelPair*>* pList = m_pRsMap->getResChannel(sigID, *(sites->begin()));
        if (pList && pList->size() > 0)
        {
            CSCRM_ResChannelPair* pPair = *pList->begin();
            ResID resID = pPair->getResource();
            Channel channel = pPair->getChannel();
            UINT32 uiIndex = getSlot(resID);
            if (m_pDPIN96CardImpArrayPtr[uiIndex])
            {
                result = m_pDPIN96CardImpArrayPtr[uiIndex]->getOMNITagCounter(channel / 48);
            }
        }
        else
        {
            //  not from this instrument type
            CSCErrorServicesInstrTypeNotSupportAPIException e("CSCDPIN96Type::getOMNITagCounter() - This API is not supported on the specified instrument.");
            e.setFormattedMessage(e.getFormat(), "getOMNITagCounter()");
            THROW_FORMAT(e);    
        }
    }
    else
    {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getOMNITagCounter() - Can't get qualified sites.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);
    }
    return result;
}

csc::UINT32 CSCDPIN96Type::getDiscrepantConcurrentCycle(SignalID sigID)
{
    csc::UINT32 result = 0;
    vector<Site>* sites = m_pRsMap->getQualifiedSites();
    if (sites->size() > 0)
    {
        vector<CSCRM_ResChannelPair*>* pList = m_pRsMap->getResChannel(sigID, *(sites->begin()));
        if (pList && pList->size() > 0)
        {
            CSCRM_ResChannelPair* pPair = *pList->begin();
            ResID resID = pPair->getResource();
            Channel channel = pPair->getChannel();
            UINT32 uiIndex = getSlot(resID);
            if (m_pDPIN96CardImpArrayPtr[uiIndex])
            {
                result = m_pDPIN96CardImpArrayPtr[uiIndex]->getDiscrepantConcurrentCycle(channel / 48);
            }
        }
        else
        {
            //  not from this instrument type
            CSCErrorServicesInstrTypeNotSupportAPIException e("CSCDPIN96Type::getDiscrepantConcurrentCycle() - This API is not supported on the specified instrument.");
            e.setFormattedMessage(e.getFormat(), "getDiscrepantConcurrentCycle()");
            THROW_FORMAT(e);    
        }
    }
    else
    {
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getDiscrepantConcurrentCycle() - Can't get qualified sites.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);
    }
    return result;
}

csc::UINT32 CSCDPIN96Type::getVMCTagCounter()
{
    if (m_pVecUsedCardIndex->size() > 0)
    {
	int brdIndex = static_cast <int>( *m_pVecUsedCardIndex->begin());
        return m_pDPIN96CardImpArrayPtr[brdIndex]->getVMCTagCounter(0);
    }
    return 0;
}

csc::UINT32 CSCDPIN96Type::getOMNITagCounter()
{
    if (m_pVecUsedCardIndex->size() > 0)
    {
	int brdIndex = static_cast <int>( *m_pVecUsedCardIndex->begin());
        return m_pDPIN96CardImpArrayPtr[brdIndex]->getOMNITagCounter(0);
    }
    return 0;
}

csc::UINT32 CSCDPIN96Type::getConcurrentCycleCount()
{
    if (m_pVecUsedCardIndex->size() > 0)
    {
	int brdIndex = static_cast <int>( *m_pVecUsedCardIndex->begin());
        return m_pDPIN96CardImpArrayPtr[brdIndex]->getConcurrentTagCounter(0);
    }
    return 0;
}

csc::UINT32 CSCDPIN96Type::getDiscrepantConcurrentCycle()
{
    if (m_pVecUsedCardIndex->size() > 0)
    {
	int brdIndex = static_cast <int>( *m_pVecUsedCardIndex->begin());
        return m_pDPIN96CardImpArrayPtr[brdIndex]->getDiscrepantConcurrentCycle(0);
    }
    return 0;
}

void CSCDPIN96Type::enableTagCounters(bool enableOmni, bool enableVmc, bool enableConcurrent)
{
    vector<int>::const_iterator index;
    for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index)
    {
        m_pDPIN96CardImpArrayPtr[*index]->enableTagCounters(enableOmni, enableVmc, enableConcurrent);
        if (enableVmc || enableConcurrent)
        {
            m_pDPIN96CardImpArrayPtr[*index]->setSTILTagFieldSize(TagSize_15bits);
        }
        else
        {
            m_pDPIN96CardImpArrayPtr[*index]->setSTILTagFieldSize(TagSize_16bits);
        }
    }
}

void CSCDPIN96Type::loadAPGCaptureConfig(std::vector<CSC::DMD::CSCAPGResourceID>& rows, 
                             std::vector<CSC::DMD::CSCAPGResourceID>& columns)
{
   vector<int>::const_iterator index;
    for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index)
    {
        m_pDPIN96CardImpArrayPtr[*index]->loadAPGCaptureConfig(rows, columns);
    }
}

bool CSCDPIN96Type::getCalDescription(csc::UINT32 slot, std::string& desc)
{
    vector<int>::const_iterator index;
	
	for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index)
    {
		if(*index==slot)
		{
			if (m_pDPIN96CardImpArrayPtr[slot]) 
			{
				desc = m_pDPIN96CardImpArrayPtr[slot]->getNvm()->getCalDescription();
			}

            return true;
		}
	}

    return false;
}

void CSCDPIN96Type::enableDeserializers(unsigned int wordSize, 
                                        bool endianMode, 
                                        csc::SignalID frameSignalID, 
                                        map<csc::ResID , unsigned int*> &mapDESSignal,
                                        map<csc::ResID , unsigned int*> &mapDESFrameSignal)
{
    int  brdIndex = 0;
    std::map<csc::ResID , unsigned int*>::iterator iter;


    for( iter = mapDESSignal.begin(); iter != mapDESSignal.end(); ++iter ){
        if (getBrdIndexByResID(iter->first, brdIndex) ){
            m_pDPIN96CardImpArrayPtr[brdIndex]->resetDeserializer();
        }
    }

    for( iter = mapDESSignal.begin(); iter != mapDESSignal.end(); ++iter ){
        if (getBrdIndexByResID(iter->first, brdIndex) ){
            m_pDPIN96CardImpArrayPtr[brdIndex]->configDeserializer(wordSize,
                                                                   endianMode, 
                                                                   iter->second);
        }
    }
    
    if(frameSignalID != 0){
        map<csc::ResID , unsigned int*>::iterator frame_iter;
        for( frame_iter  = mapDESFrameSignal.begin(); 
             frame_iter != mapDESFrameSignal.end(); 
              ++frame_iter ){

            if (getBrdIndexByResID(frame_iter->first, brdIndex) ){
                m_pDPIN96CardImpArrayPtr[brdIndex]->setupFrameSignal(frame_iter->second);
            }
        }
    }

    // this method has to be the last method to call after any setup
    /*
    for( iter = mapDESSignal.begin(); iter != mapDESSignal.end(); ++iter ){
        if (getBrdIndexByResID(iter->first, brdIndex) ){
            m_pDPIN96CardImpArrayPtr[brdIndex]->initDeserializer();
        }
    }
    */
}

void CSCDPIN96Type::disableDeserializers()
{
	vector<int>::const_iterator index;
    for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index)
        m_pDPIN96CardImpArrayPtr[*index]->disableDeserializers();
}

csc::UINT32 CSCDPIN96Type::getCaptureDESRecordCount(csc::ResID resID, csc::Channel channel, unsigned int DESNum, csc::UINT32& residualCount)
{
	int  brdIndex = 0;
    csc::UINT32 DESRecordCount = 0;
	if (getBrdIndexByResID(resID, brdIndex) )
		DESRecordCount = m_pDPIN96CardImpArrayPtr[brdIndex]->getCaptureDESRecordCount(channel, DESNum, residualCount);
	return DESRecordCount;
}

void CSCDPIN96Type::setOutputFilter_for_deserializers(csc::ResID resID, csc::Channel channel, csc::SignalID signalID, unsigned int DESNum)
{
/*
	int  brdIndex = 0;
	if (getBrdIndexByResID(resID, brdIndex) )
		m_pDPIN96CardImpArrayPtr[brdIndex]->setOutputFilter_for_deserializers(channel, DESNum);

*/
}

//
MaskedVectorData::MaskedVectorData()
{
    memset(static_cast<void*>(&DRAMRec[0]), 0, sizeof(DRAMRec));
    memset(static_cast<void*>(&DRAMRecMaskValues[0]), 0, sizeof(DRAMRecMaskValues));
}
DPIN96TypeVectorDataInfo::DPIN96TypeVectorDataInfo(
        CSCDPIN96Type* pType,
        const csc::UINT32 addr,
        const std::vector<csc::SignalID>& arrSigID, 
        const std::vector<csc::UINT32>& bits)
    : m_pType(pType),
    m_vmemAddr(addr), 
    m_arrSigID(arrSigID), 
    m_bits(bits)
{
}

DPIN96TypeVectorDataInfo::~DPIN96TypeVectorDataInfo()
{
}

//DPIN96TypeVectorDataInfo class routines
void DPIN96TypeVectorDataInfo::update( const csc::Site& site )
{
    CSCRM_ResMap* pResMap = CSCRM_ResMap::getInterface();
    UINT32 uiSigNo;
    std::vector<SignalID>::const_iterator iterSig;
    vector<CSCRM_ResChannelPair*>* pList;
    vector<csc::UINT32>::const_iterator iterBits;
    
    ResID uiResID;
    Channel uiChannel;
      
    //iterate on all signals and accumulate all changed DRAM info for the given site
    for (uiSigNo = 0, iterSig = m_arrSigID.begin(), iterBits = m_bits.begin();
         iterSig != m_arrSigID.end(), iterBits != m_bits.end(); 
         ++uiSigNo, ++iterSig, ++iterBits)
    {
        pList = pResMap->getResChannel(*iterSig, site);
        if (pList && pList->size() > 0)
        {            
            uiResID = (*pList->begin())->getResource(); 
            
             
            // since it's elemental signals, only one entry is expected in the list
            uiChannel = (*pList->begin())->getChannel();                       

            CSCDPIN96CardImp* pDPIN96 = m_pType->getDPIN96CardImpByRes(uiResID);
            if(0 != pDPIN96)
            {  
                /*//debuging
                std::cout << "SigNo=" << uiSigNo <<" ResId=" << uiResID << " Cahnnel=" << uiChannel << std::endl;
                */
              
                UINT32* pDRAMRec;
                UINT32* pDRAMRecMasks;
                       
                if( m_DPIN96CardDataMap.end() == m_DPIN96CardDataMap.find(pDPIN96) )
                {
                    //add a new DRAM info element to map
                    MaskedVectorData maskedVectorData;
                    m_DPIN96CardDataMap[pDPIN96] = maskedVectorData;
	                       
                    pDRAMRec = &m_DPIN96CardDataMap[pDPIN96].DRAMRec[0];
                    pDRAMRecMasks = &m_DPIN96CardDataMap[pDPIN96].DRAMRecMaskValues[0];
                    
                    CSCDPIN96DRAMField::setBits(
                        pDRAMRec, 
                        3, 
	                    uiChannel, 
	                    *iterBits,
                        pDRAMRecMasks);
                }
                else
                {
                    //update existing DRAM info
                    pDRAMRec = &m_DPIN96CardDataMap[pDPIN96].DRAMRec[0];
                    pDRAMRecMasks = &m_DPIN96CardDataMap[pDPIN96].DRAMRecMaskValues[0];
                    
                    CSCDPIN96DRAMField::setBits(
                        pDRAMRec, 
                        3, 
                        uiChannel, 
                        *iterBits,
                        pDRAMRecMasks);      
                }
            }              
        }
    }
}

void DPIN96TypeVectorDataInfo::write2HW()
{
    if( 0 == m_DPIN96CardDataMap.size() )
    {
        return;
    }
    
	std::map<CSCDPIN96CardImp*, MaskedVectorData >::const_iterator iterDPIN96;
    	
    for(   iterDPIN96 = m_DPIN96CardDataMap.begin();
           iterDPIN96 != m_DPIN96CardDataMap.end();
           ++iterDPIN96)
    {         
        //>>>prepare for writing at the m_vmemAddr
        iterDPIN96->first->writePageDPIN96Reg(
            dpin96::Page_MemCtrl_All, 
            A_VMC_VLC_CSR, 
            dpin96::VMC_AUTO_FETCH_N_FLUSH);

        iterDPIN96->first->writePageDPIN96Reg(
            dpin96::Page_MemCtrl_All, 
            A_VMC_VLD_PTR, 
            m_vmemAddr);
    }
    
    /*//for debugging
    std::cout << "Wait for moving A_VMC_VLD_PTR to vmemAddr=" << m_vmemAddr << std::endl;
    
    // For testing purpose only. Wait 10mksec.
    CSCUtil::wait(0.00001); 
    //<<<wait for data update
    std::cout << "Moved" << std::endl;
    */    
        
    //<<<          
    std::map<CSCDPIN96CardImp*, MaskedVectorData >::const_iterator lastIterDPIN96;             
    lastIterDPIN96 = --m_DPIN96CardDataMap.end();    
    
    //>>>wait for data update
    //wait after last board fetched the vector cache
    lastIterDPIN96->first->writeDPIN96RegLow(A_VMC_TEST_REG, 0);
    lastIterDPIN96->first->writeDPIN96RegLow(A_VMC_TEST_REG, 0);
     
	for(   iterDPIN96 = m_DPIN96CardDataMap.begin();
           iterDPIN96 != m_DPIN96CardDataMap.end();
           ++iterDPIN96)
	{
		map<csc::UINT32, MaskedWordInfo> vmc0Data;//regNum & regValue map
		map<csc::UINT32, MaskedWordInfo> vmc1Data;//regNum & regValue map
   
		//skip first 2 UINT32-words:R_VMC_VLC_DIRECT_ACCESS_0 and R_VMC_VLC_DIRECT_ACCESS_1
        csc::UINT32 wordIndex;
        csc::UINT32 directAccessRegKey;
        
        //process VMC0 data
        //collect data
        wordIndex = DRAM_WORD_INDEX_2;
        directAccessRegKey = A_VMC_VLC_DIRECT_ACCESS_2;        
		if( iterDPIN96->second.DRAMRecMaskValues[wordIndex] )
		{
            MaskedWordInfo maskedWordInfo(iterDPIN96->second.DRAMRecMaskValues[wordIndex], iterDPIN96->second.DRAMRec[wordIndex]);
			vmc0Data[directAccessRegKey] = maskedWordInfo;
        }
        
        wordIndex = DRAM_WORD_INDEX_3;
        directAccessRegKey = A_VMC_VLC_DIRECT_ACCESS_3; 
		if( iterDPIN96->second.DRAMRecMaskValues[wordIndex] )
        {
            MaskedWordInfo maskedWordInfo(iterDPIN96->second.DRAMRecMaskValues[wordIndex], iterDPIN96->second.DRAMRec[wordIndex]);
            vmc0Data[directAccessRegKey] = maskedWordInfo;
        }
        
        wordIndex = DRAM_WORD_INDEX_4;
        directAccessRegKey = A_VMC_VLC_DIRECT_ACCESS_4; 
        if( iterDPIN96->second.DRAMRecMaskValues[wordIndex] )
        {
            MaskedWordInfo maskedWordInfo(iterDPIN96->second.DRAMRecMaskValues[wordIndex], iterDPIN96->second.DRAMRec[wordIndex]);
            vmc0Data[directAccessRegKey] = maskedWordInfo;
        }
        
        wordIndex = DRAM_WORD_INDEX_5;
        directAccessRegKey = A_VMC_VLC_DIRECT_ACCESS_5; 
        if( iterDPIN96->second.DRAMRecMaskValues[wordIndex] )
        {
            MaskedWordInfo maskedWordInfo(iterDPIN96->second.DRAMRecMaskValues[wordIndex], iterDPIN96->second.DRAMRec[wordIndex]);
            vmc0Data[directAccessRegKey] = maskedWordInfo;
        }
        
        wordIndex = DRAM_WORD_INDEX_6;
        directAccessRegKey = A_VMC_VLC_DIRECT_ACCESS_6; 
		if( iterDPIN96->second.DRAMRecMaskValues[wordIndex] )
        {
            MaskedWordInfo maskedWordInfo(iterDPIN96->second.DRAMRecMaskValues[wordIndex], iterDPIN96->second.DRAMRec[wordIndex]);
            vmc0Data[directAccessRegKey] = maskedWordInfo;
        }
		
        //write data to HW
		iterDPIN96->first->writeMaskedVectorData(dpin96::Page_MemCtrl_0, vmc0Data);
		
        //process VMC1 data
        //collect data
        wordIndex = DRAM_REC_SIZE + DRAM_WORD_INDEX_2;
        directAccessRegKey = A_VMC_VLC_DIRECT_ACCESS_2; 
		if( iterDPIN96->second.DRAMRecMaskValues[wordIndex] )
        {
            MaskedWordInfo maskedWordInfo(iterDPIN96->second.DRAMRecMaskValues[wordIndex], iterDPIN96->second.DRAMRec[wordIndex]);
            vmc1Data[directAccessRegKey] = maskedWordInfo;
        }
        
        wordIndex = DRAM_REC_SIZE + DRAM_WORD_INDEX_3;
        directAccessRegKey = A_VMC_VLC_DIRECT_ACCESS_3; 
		if( iterDPIN96->second.DRAMRecMaskValues[wordIndex] )
        {
            MaskedWordInfo maskedWordInfo(iterDPIN96->second.DRAMRecMaskValues[wordIndex], iterDPIN96->second.DRAMRec[wordIndex]);
            vmc1Data[directAccessRegKey] = maskedWordInfo;
        }
        
        wordIndex = DRAM_REC_SIZE + DRAM_WORD_INDEX_4;
        directAccessRegKey = A_VMC_VLC_DIRECT_ACCESS_4; 
		if( iterDPIN96->second.DRAMRecMaskValues[wordIndex] )
        {
            MaskedWordInfo maskedWordInfo(iterDPIN96->second.DRAMRecMaskValues[wordIndex], iterDPIN96->second.DRAMRec[wordIndex]);
            vmc1Data[directAccessRegKey] = maskedWordInfo;
        }
        
        wordIndex = DRAM_REC_SIZE + DRAM_WORD_INDEX_5;
        directAccessRegKey = A_VMC_VLC_DIRECT_ACCESS_5;
        if( iterDPIN96->second.DRAMRecMaskValues[wordIndex] )
        {
            MaskedWordInfo maskedWordInfo(iterDPIN96->second.DRAMRecMaskValues[wordIndex], iterDPIN96->second.DRAMRec[wordIndex]);
            vmc1Data[directAccessRegKey] = maskedWordInfo;
        }
        
        wordIndex = DRAM_REC_SIZE + DRAM_WORD_INDEX_6;
        directAccessRegKey = A_VMC_VLC_DIRECT_ACCESS_6;
		if( iterDPIN96->second.DRAMRecMaskValues[wordIndex] )
        {
            MaskedWordInfo maskedWordInfo(iterDPIN96->second.DRAMRecMaskValues[wordIndex], iterDPIN96->second.DRAMRec[wordIndex]);
            vmc1Data[directAccessRegKey] = maskedWordInfo;
        }
	
        //write data to HW
		iterDPIN96->first->writeMaskedVectorData(dpin96::Page_MemCtrl_1, vmc1Data);
	}  
}

bool
CSCDPIN96Type::isMixedAcCalTimingTypes(const csc::SignalID sigID)
{
    vector<int> brdIndexList;
    bool legacy_cal = true;
    bool new_cal = true;

    getSlotIndexList ( "isMixedAcCalTimingTypes", sigID, brdIndexList );
    vector<int>::iterator brdIndexItor = brdIndexList.begin ( );
    for( ; brdIndexItor != brdIndexList.end( ); ++brdIndexItor ){
	int brdIndex = *brdIndexItor;
	if(m_pDPIN96CardImpArrayPtr[brdIndex] != 0)
	    {
		if (m_pDPIN96CardImpArrayPtr[brdIndex]->getNvm()->isAcCalTypeLegacyCommonNode ( ))
		    legacy_cal = legacy_cal && true;
		else
		    legacy_cal = legacy_cal && false;
		if (m_pDPIN96CardImpArrayPtr[brdIndex]->getNvm()->isAcCalTypeOneTimeFactory ( ))
		    new_cal = new_cal && true;
		else
		    new_cal = new_cal && false;
	    }
    }
    if ((legacy_cal) || (new_cal)){
	return (true);
    }
    else{
#ifdef DEBUG_MODE
	std::string errstr = "Tester Has DPIN96 Boards With New and Legacy AC Calibration Values \n";
	CSCOutputImpl *msg = CSCOutputImpl::getInstance();
	msg->output(csc::Warning_T, errstr.c_str());  
#endif
	return (false);
    }
}
void CSCDPIN96Type::enableDeserializerMode()
{
	vector<int>::const_iterator index;
    for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index)
        m_pDPIN96CardImpArrayPtr[*index]->enableDeserializerMode();

}

// DES function
void CSCDPIN96Type::getDESCaptureDataBySite( const csc::UINT32 siteNum, 
					  const csc::UINT32 startAddr, 
					  const csc::UINT32 vecCount, 
					  csc::UINT32 *pData,
					  const csc::SignalID sigID, 
					  const CSCDCMMode dcmMode,
					  const CSC::Services::DCMFilterMode filterMode,
					  const CSC::Services::DCMRecordSize recSize,
					  const csc::ResID resID, 
					  std::vector<csc::Channel> &vecChannel, 
					  std::vector<csc::UINT32> &vecDESNum
					  )
{
   
    int brdIndex = 0;

    if (getBrdIndexByResID(resID, brdIndex) ){
        m_pDPIN96CardImpArrayPtr[brdIndex]->getDESCaptureDataBySite( startAddr, 
                                                        vecCount, 
                                                        pData,
                                                        vecChannel,
                                                        dcmMode, 
                                                        filterMode, 
                                                        recSize,
                                                        vecDESNum
                                                        );
    }        
}

namespace {
	const std::string _nullStr;
}
const std::string&
CSCDPIN96Type::getAcCalSerialNum ( const csc::SignalID sigID )
{
    vector<int> brdIndexList;
    getSlotIndexList ( "getAcCalSerialNum", sigID, brdIndexList );
    vector<int>::iterator brdIndexItor = brdIndexList.begin ( );
    for( ; brdIndexItor != brdIndexList.end( ); ++brdIndexItor ){
		int brdIndex = *brdIndexItor;
		if(m_pDPIN96CardImpArrayPtr[brdIndex] != 0)
			return m_pDPIN96CardImpArrayPtr[brdIndex]->getFeature()->getSerialNumber();
    }
	return _nullStr;
}

void CSCDPIN96Type::setDriveState(csc::SignalID sigID, CSC::DMD::CSCPinDriveState state)
{
	csc::ResID  resID = 0;
	vector<csc::ResID> resIDList;
	int brdIndex = 0;
	bool status = true;

    m_pRsMap->getResources(sigID, true, resIDList);
    for (unsigned int i = 0; i < resIDList.size(); ++i) 
	{
        resID = resIDList[i];
        brdIndex = 0;
        status = getBrdIndexByResID(resID, brdIndex);
        if(status != true) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setDriveState() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);
        }        
		std::vector<csc::Site> *qualifiedSites;
		qualifiedSites = m_pRsMap->getQualifiedSites();
		if (qualifiedSites->empty())
		{        
			CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::setDriveState() - Can't get qualified sites.");
			e.setFormattedMessage(e.getFormat());
			THROW_FORMAT(e);        
		}

		vector<csc::Channel>* channels; 
		vector<csc::Site>::const_iterator siteItr;

		for (siteItr = qualifiedSites->begin(); siteItr != qualifiedSites->end(); ++siteItr ) 
		{
			channels  =  m_pRsMap->getChannels(resID, sigID, *siteItr);
			if(channels)
			{
			    for(unsigned i = 0; i < channels->size(); i++)
			    {
				csc::Channel chanNum = (*channels)[i];
#if 0
				cout << "channel = " << chanNum << "; boardIndex = " << brdIndex << "; SignalID = " << std::hex << sigID << "; Site " << *siteItr <<endl;
#endif
				
				status = m_pDPIN96CardImpArrayPtr[brdIndex]->setDriveState(chanNum, state);
				if(status != true) 
				{
				    CSCErrorHardwareFailureException e("CSCDPIN96Type::setDriveState() - Error on writing to hardware.");
				    e.setFormattedMessage(e.getFormat(), " writing to the board.");
				    THROW_FORMAT(e);
				}
			    }
			}
		}
    }

    resIDList.clear();
}


void CSCDPIN96Type::getDriveState(csc::SignalID sigID, CSC::DMD::CSCPinDriveState &state, bool isDrvOnMode)
{
    csc::Channel chanNum = 0;
    int brdIndex = 0;

    // Use first site channel to read back data. Assume given signal is an elemental signal.    
    if(!getFirstSiteChanBySig(sigID, brdIndex, chanNum))
	{
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getDriveState() - Can't get resource information by signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }

#if 0 
	cout << "channel = " << chanNum << "; boardIndex = " << brdIndex << "; SignalID = " << std::hex << sigID <<endl;
#endif

	if(!m_pDPIN96CardImpArrayPtr[brdIndex]->getDriveState(chanNum, state, isDrvOnMode)) 
	{
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getDriveState() - Error on reading back data from the board.");
        e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
        THROW_FORMAT(e);    
    }
}


void CSCDPIN96Type::getCompareState(csc::SignalID sigID, CSC::DMD::CSCPinCompareState &state)
{
    csc::Channel chanNum = 0;
    int brdIndex = 0;

    // Use first site channel to read back data. Assume given signal is an elemental signal.    
    if(!getFirstSiteChanBySig(sigID, brdIndex, chanNum))
	{
        CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::getCompareState() - Can't get resource information by signal ID.");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }
#if 0 
	cout << "channel = " << chanNum << "; boardIndex = " << brdIndex << "; SignalID = " << std::hex << sigID <<endl;
#endif

    if(!m_pDPIN96CardImpArrayPtr[brdIndex]->getCompareState(chanNum, state)) 
	{
        CSCErrorHardwareFailureException e("CSCDPIN96Type::getCompareState() - Error on reading back data from the board.");
        e.setFormattedMessage(e.getFormat(), " reading back data from the board.");
        THROW_FORMAT(e);    
    }
}

void CSCDPIN96Type::setIgnoreFailCount(csc::UINT32 ignoreCount)
{
    vector<int>::const_iterator itr;

    // set to all boards
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            m_pDPIN96CardImpArrayPtr[*itr]->setIgnoreFailCount(ignoreCount);
        }
    }
}

csc::UINT32 CSCDPIN96Type::getIgnoreFailCount()
{
    vector<int>::const_iterator itr;

    // return value from first board found
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            return m_pDPIN96CardImpArrayPtr[*itr]->getIgnoreFailCount();
        }
    }
    return 0;
}

void CSCDPIN96Type::setIgnoreFailCountEnable(bool flag)
{
    vector<int>::const_iterator itr;

    // set to all boards
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            m_pDPIN96CardImpArrayPtr[*itr]->setIgnoreFailCountEnable(flag);
        }
    }
}

bool CSCDPIN96Type::getIgnoreFailCountEnable()
{
    vector<int>::const_iterator itr;

    // return value from first board found
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            return m_pDPIN96CardImpArrayPtr[*itr]->getIgnoreFailCountEnable();
        }
    }
    return false;
}

void CSCDPIN96Type::setTriggerOnCount(csc::UINT32 trigCount)
{
    vector<int>::const_iterator itr;

    // set to all boards
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            m_pDPIN96CardImpArrayPtr[*itr]->setTriggerOnCount(trigCount);
        }
    }
}

csc::UINT32 CSCDPIN96Type::getTriggerOnCount()
{
    vector<int>::const_iterator itr;

    // return value from first board found
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            return m_pDPIN96CardImpArrayPtr[*itr]->getTriggerOnCount();
        }
    }
    return 0;
}

void CSCDPIN96Type::setTriggerOnCountEnable(bool flag)
{
    vector<int>::const_iterator itr;

    // set to all boards
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            m_pDPIN96CardImpArrayPtr[*itr]->setTriggerOnCountEnable(flag);
        }
    }
}

bool CSCDPIN96Type::getTriggerOnCountEnable()
{
    vector<int>::const_iterator itr;

    // return value from first board found
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            return m_pDPIN96CardImpArrayPtr[*itr]->getTriggerOnCountEnable();
        }
    }
    return false;
}

void CSCDPIN96Type::setMaxFailModeEnable(bool flag)
{
    vector<int>::const_iterator itr;

    // set to all boards
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            m_pDPIN96CardImpArrayPtr[*itr]->setMaxFailModeEnable(flag);
        }
    }
}

bool CSCDPIN96Type::getMaxFailModeEnable()
{
    vector<int>::const_iterator itr;

    // return value from first board found
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            return m_pDPIN96CardImpArrayPtr[*itr]->getMaxFailModeEnable();
        }
    }
    return false;
}

bool CSCDPIN96Type::isFirmwareValidForMaxFailModeEnable()
{
    vector<int>::const_iterator itr;

    // return value from first board found
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            return m_pDPIN96CardImpArrayPtr[*itr]->isFirmwareValidForMaxFailModeEnable();
        }
    }
    return false;
}


void CSCDPIN96Type::connectPatternTrigger(csc::UINT32 brdIndex, csc::UINT32 vmcNum, csc::UINT32 eventLine, bool isPGMaster)
{
    if (brdIndex < m_iMaxTotalSlot)
        m_pDPIN96CardImpArrayPtr[brdIndex]->connectPatternTrigger(vmcNum, eventLine, isPGMaster);
}

void CSCDPIN96Type::disconnectPatternTrigger(csc::UINT32 brdIndex, csc::UINT32 vmcNum, csc::UINT32 eventLine)
{
    if (brdIndex < m_iMaxTotalSlot)
        m_pDPIN96CardImpArrayPtr[brdIndex]->disconnectPatternTrigger(vmcNum, eventLine);
}

void CSCDPIN96Type::setStopOnFailEnable(bool flag)
{
    vector<int>::const_iterator itr;

    // set to all boards
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            m_pDPIN96CardImpArrayPtr[*itr]->setStopOnFailEnable(flag);
        }
    }
}

bool CSCDPIN96Type::getStopOnFailEnable()
{
    vector<int>::const_iterator itr;

    // return value from first board found
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            return m_pDPIN96CardImpArrayPtr[*itr]->getStopOnFailEnable();
        }
    }
    return false;
}

void CSCDPIN96Type::setFccRegisterEnable(bool flag)
{
    vector<int>::const_iterator itr;

    // set to all boards
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            m_pDPIN96CardImpArrayPtr[*itr]->setFccRegisterEnable(flag);
        }
    }
}

bool CSCDPIN96Type::getFccRegisterEnable()
{
    vector<int>::const_iterator itr;

    // return value from first board found
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            return m_pDPIN96CardImpArrayPtr[*itr]->getFccRegisterEnable();
        }
    }
    return false;
}

void CSCDPIN96Type::setIgnoreFailToggleEnable(bool flag)
{
    vector<int>::const_iterator itr;

    // set to all boards
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            m_pDPIN96CardImpArrayPtr[*itr]->setIgnoreFailToggleEnable(flag);
        }
    }
}

bool CSCDPIN96Type::getIgnoreFailToggleEnable()
{
    vector<int>::const_iterator itr;

    // return value from first board found
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            return m_pDPIN96CardImpArrayPtr[*itr]->getIgnoreFailToggleEnable();
        }
    }
    return false;
}

void CSCDPIN96Type::setMatchCycleCountDisable(bool flag)
{
    vector<int>::const_iterator itr;

    // set to all boards
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            m_pDPIN96CardImpArrayPtr[*itr]->setMatchCycleCountDisable(flag);
        }
    }
}

bool CSCDPIN96Type::getMatchCycleCountDisable()
{
    vector<int>::const_iterator itr;

    // return value from first board found
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            return m_pDPIN96CardImpArrayPtr[*itr]->getMatchCycleCountDisable();
        }
    }
    return false;
}

csc::UINT32 CSCDPIN96Type::getSeqCurrIptr()
{
    vector<int>::const_iterator itr;

    // return value from first board found
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            return m_pDPIN96CardImpArrayPtr[*itr]->getSeqCurrIptr();
        }
    }
    return 0;
}

csc::UINT32 CSCDPIN96Type::getPinFailCounter(csc::Site site, csc::SignalID sigID)
{
    int brdIndex;
    csc::Channel chanNum;

    if (getSpecifiedSiteChanBySig(site, sigID, brdIndex, chanNum)) {
        if (m_pDPIN96CardImpArrayPtr[brdIndex]) {
            return m_pDPIN96CardImpArrayPtr[brdIndex]->getPinFailCounter(chanNum);
        }
    }
    return 0;
}

void CSCDPIN96Type::setTimingStoredStateTsetBitmap(const std::vector<csc::UINT32> & timesets)
{
    vector<int>::const_iterator itr;

    // set to all boards
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            m_pDPIN96CardImpArrayPtr[*itr]->setTimingStoredStateTsetBitmap(timesets);
        }
    }
}

bool CSCDPIN96Type::getTimingStoredStateTsetBitmap(std::vector<csc::UINT32> & timesets)
{
    vector<int>::const_iterator itr;

    // return value from first board found
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            m_pDPIN96CardImpArrayPtr[*itr]->getTimingStoredStateTsetBitmap(timesets);
            return true;
        }
    }
    return false;
}

void CSCDPIN96Type::setTimingStoredStateFsetBitmap(const std::vector<csc::UINT32> & formatSets)
{
    vector<int>::const_iterator itr;

    // set to all boards
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            m_pDPIN96CardImpArrayPtr[*itr]->setTimingStoredStateFsetBitmap(formatSets);
        }
    }
}

bool CSCDPIN96Type::getTimingStoredStateFsetBitmap(std::vector<csc::UINT32> & formatSets)
{
    vector<int>::const_iterator itr;

    // return value from first board found
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            m_pDPIN96CardImpArrayPtr[*itr]->getTimingStoredStateFsetBitmap(formatSets);
            return true;
        }
    }
    return false;
}

void CSCDPIN96Type::saveTimingStoredState(csc::VecMemAddr captStartAddr, csc::UINT32 vmcNum)
{
    vector<int>::const_iterator itr;

    // set to all boards
    // improve performance by setting all the boards in parallel
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            m_pDPIN96CardImpArrayPtr[*itr]->startSaveTimingStoredState(captStartAddr, vmcNum);
        }
    }

    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            m_pDPIN96CardImpArrayPtr[*itr]->endSaveTimingStoredState(captStartAddr, vmcNum);
        }
    }
}

void CSCDPIN96Type::restoreTimingStoredState(csc::VecMemAddr captStartAddr, csc::UINT32 vmcNum)
{
    vector<int>::const_iterator itr;

    // set to all boards
    // improve performance by setting all the boards in parallel
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            m_pDPIN96CardImpArrayPtr[*itr]->startRestoreTimingStoredState(captStartAddr, vmcNum);
        }
    }

    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            m_pDPIN96CardImpArrayPtr[*itr]->endRestoreTimingStoredState(captStartAddr, vmcNum);
        }
    }
}

bool CSCDPIN96Type::getNumTimingStoredStateRecordsTransferred(int & records, int & headers)
{
    vector<int>::const_iterator itr;

    // return value from first board found
    // TODO: should return a vector of values, one for each board
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            m_pDPIN96CardImpArrayPtr[*itr]->getNumTimingStoredStateRecordsTransferred(records, headers);
            return true;
        }
    }
    return false;
}

bool CSCDPIN96Type::getSequencerFlagBySite(csc::Site site, unsigned int flagNum)
{
    int brdIndex;
    std::vector<int>::const_iterator itr;

    // get list of one resource per site
    std::vector<csc::ResID> resources;
    m_pRsMap->getResourcesBySite(site, resources);

    // find a site card that belongs to the active set and return the sequencer flag for the first one found
    for (unsigned int i = 0; i < resources.size(); i++) {
        getBrdIndexByResID(resources[i], brdIndex);
        for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
            int activeCardIdx = *itr;
            if (brdIndex == activeCardIdx) {
                if (m_pDPIN96CardImpArrayPtr[*itr]) {
            return m_pDPIN96CardImpArrayPtr[*itr]->getSequencerFlag(flagNum);
    }
            }
        }
    }

    // return false if no site cards in the active card set
    return false;
}

void CSCDPIN96Type::setSequencerFlag(unsigned int flagNum, bool value)
{
    vector<int>::const_iterator itr;

    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if (m_pDPIN96CardImpArrayPtr[*itr])
            m_pDPIN96CardImpArrayPtr[*itr]->setSequencerFlag(flagNum, value);
    }
}

void CSCDPIN96Type::setSequencerFlagBySite(csc::Site site, unsigned int flagNum, bool value)
{
    int brdIndex;
    std::vector<int>::const_iterator itr;

    // get list of one resource per site
    std::vector<csc::ResID> resources;
    m_pRsMap->getResourcesBySite(site, resources);

    // set the sequencer flag on all site cards that belong to the active set
    for (unsigned int i = 0; i < resources.size(); i++) {
        getBrdIndexByResID(resources[i], brdIndex);
        for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
            int activeCardIdx = *itr;
            if (brdIndex == activeCardIdx) {
                if (m_pDPIN96CardImpArrayPtr[*itr]) {
                    m_pDPIN96CardImpArrayPtr[*itr]->setSequencerFlag(flagNum, value);
                    break;
                }
            }
        }
    }
}

// returns true if one or more per-pin fail counters are non-zero for a qualified site
bool CSCDPIN96Type::getFailStatusBySite(csc::SignalID sigID, csc::Site site)
{
    if (!m_pRsMap->isQualifiedSite(site))
        return false;

    // get the ordered set of pin channels (resourceId / channelNum pairs) for a given site in a signal group
    std::vector<CSCRM_ResChannelPair*> *resChannels = m_pRsMap->getResChannel(sigID, site);

    // walk the pin channels and get the per-pin fail counts
    std::vector<CSCRM_ResChannelPair*>::iterator pairItr;
    for (pairItr = resChannels->begin(); pairItr != resChannels->end(); pairItr++) {

        // get board index and board-relative channel number for the pin channel
        int brdIndex;
        ResID resourceId = (*pairItr)->getResource();
        getBrdIndexByResID(resourceId, brdIndex);
        UINT32 channel = (*pairItr)->getChannel();
        if (isBoardIndexActive(brdIndex)) {

            if (m_pDPIN96CardImpArrayPtr[brdIndex]) {

                // On the 32M board the VMC has separate pin fail counters that do not count fails filtered
                // by IgnoreCount or during a MatchVector.  Those fails will be seen by the Omni counters, even
                // on a 32M board.  getPinFailCounter() reads the VMC fail counters but returns zero for
                // pins which are have been registered as ignore pins.  Ignored pins are typically those
                // which are DSP capture pins which will generate fails as a byproduct of performing the
                // capture, but are not considered a functional DUT fail.
                UINT32 pinFailCnt = m_pDPIN96CardImpArrayPtr[brdIndex]->getPinFailCounter(channel);
                if (pinFailCnt != 0) {
                    return true;        // at least one non-zero fail count found
                }
            }
        }
    }
    return false;
}

bool CSCDPIN96Type::getMatchTimeOutStatusBySite(csc::Site site)
{
    int brdIndex;
    csc::UINT08 stop_cond;
    std::vector<int>::const_iterator itr;

    if (!m_pRsMap->isQualifiedSite(site))
        return false;

    // get list of one resource per site
    std::vector<csc::ResID> resources;
    m_pRsMap->getResourcesBySite(site, resources);

    // find a site card that belongs to the active set and return the match status for the first one found
    for (unsigned int i = 0; i < resources.size(); i++) {
        getBrdIndexByResID(resources[i], brdIndex);
        for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
            int activeCardIdx = *itr;
            if (brdIndex == activeCardIdx) {
                if (m_pDPIN96CardImpArrayPtr[*itr]) {

            if (((CSCDPIN96CardImp*)m_pDPIN96CardImpArrayPtr[*itr])->getPgStopCond(stop_cond) == false)
            { 
                CSCErrorHardwareFailureException e("DPIN96Type::getMatchTimeOutStatusBySite() - Error on reading from hardware.");
                e.setFormattedMessage(e.getFormat(), " read from the board.");
                THROW_FORMAT(e);
            }

            if (stop_cond & 0x20) {
                return true;            // match vector timeout occurred
            }
        }
    }
        }
    }

    // return false if no site cards in the active card set
    return false;
}

bool CSCDPIN96Type::getFuncFailStatus()
{
    vector<int>::const_iterator itr;

    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            if (m_pDPIN96CardImpArrayPtr[*itr]->getFuncFailStatus() == true) {
                return true;
            }
        }
    }
    return false;
}

void CSCDPIN96Type::getPinFailCntBySite(csc::SignalID sigID, csc::Site site, std::vector<csc::UINT32> & failCounts)
{
    int brdIndex;
    csc::UINT32 pinFailCnt;              // room for one channel only

    // if siteNumber is not a qualified site, return immediately with an empty failCount list
    failCounts.clear();
    if (!m_pRsMap->isQualifiedSite(site))
        return;

    // get the ordered set of pin channels (resourceId / channelNum pairs) for a given site in a signal group
    std::vector<CSCRM_ResChannelPair*> *resChannels = m_pRsMap->getResChannel(sigID, site);

    // walk the pin channels and get the per-pin fail counts
    std::vector<CSCRM_ResChannelPair*>::iterator pairItr;
    for (pairItr = resChannels->begin(); pairItr != resChannels->end(); pairItr++) {

        // get board index and board-relative channel number for the pin channel
        ResID resourceId = (*pairItr)->getResource();
        getBrdIndexByResID(resourceId, brdIndex);
        UINT32 channel = (*pairItr)->getChannel();

        // if board is a DPIN96, return the per-pin fail count, otherwise return no fails for this pin
        pinFailCnt = 0;
        if (m_pDPIN96CardImpArrayPtr[brdIndex]) {
            pinFailCnt = m_pDPIN96CardImpArrayPtr[brdIndex]->getPinFailCounter(channel);
        }
        failCounts.push_back(pinFailCnt);
    }
}


csc::UINT32 CSCDPIN96Type::getOmniCycleCount()
{
    if (m_pVecUsedCardIndex->size() > 0)
    {
	int brdIndex = static_cast <int>( *m_pVecUsedCardIndex->begin());
        return m_pDPIN96CardImpArrayPtr[brdIndex]->getCycleCounter(); // Omni Cycle Counter
    }
    return 0;
}

csc::UINT32 CSCDPIN96Type::getTotalCycleCount()
{
    // return the VMC cycle count if a 32M board is used, otherwise return the Omni cycle count
    csc::UINT32 cycleCount = 0;
    const unsigned int VM_32M = 32*1024*1024;

    int brdIndex = 0;
    if(getBrdIndexFromQualifiedSites(brdIndex)) {
	if (m_pDPIN96CardImpArrayPtr[brdIndex]->getVMemDepth() >= VM_32M) {
	    cycleCount = m_pDPIN96CardImpArrayPtr[brdIndex]->getTestCycleCounter();  // VMC Cycle Counter
	}
	else {
	    cycleCount = m_pDPIN96CardImpArrayPtr[brdIndex]->getCycleCounter();  // Omni Cycle Counter
	}
    }

    return cycleCount;
}

csc::UINT32 CSCDPIN96Type::getInhibitCycleCount()
{
    csc::UINT32 cycleCount = 0;

    int brdIndex = 0;
    if(getBrdIndexFromQualifiedSites(brdIndex)) {
        cycleCount = m_pDPIN96CardImpArrayPtr[brdIndex]->getInhibitCycleCounter();  // VMC Inhibit Cycle Counter
    }

    return cycleCount;
}

void CSCDPIN96Type::addToPinFailCountFilter(csc::SignalID sigID)
{
    // get list of qualified sites
    vector<csc::Site> *siteList = m_pRsMap->getQualifiedSites();
    if (!siteList)
        return;

    // walk the resources (boards) containing all channels in sigID for all qualified sites
    // and add those channels to the filter
    vector<csc::ResID> resIDList;  
    m_pRsMap->getResources(sigID, true, resIDList);
    int nRes = resIDList.size();
    for (int resIdx = 0; resIdx < nRes; resIdx++) {
        csc::ResID resID = resIDList[resIdx];

        // get board index for the resource
        int brdIndex;
        if (!getBrdIndexByResID(resID, brdIndex)) {
            CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::addToPinFailCountFilter() - Can't get resource information by resource ID.");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);               
        }        

        int nSites = siteList->size();
        for (int siteIdx = 0; siteIdx < nSites; siteIdx++) {

            // get the list of individual channels for a given resource (board), site, and sigID
            vector<csc::Channel> *channelList = m_pRsMap->getChannels(resID, sigID, (*siteList)[siteIdx]);
            if (channelList) {

                int nChans = channelList->size();
                for (int chanIdx = 0; chanIdx < nChans; chanIdx++) {
                    if (m_pDPIN96CardImpArrayPtr[brdIndex] != 0) {
                        m_pDPIN96CardImpArrayPtr[brdIndex]->addToPinFailCountFilter((*channelList)[chanIdx]);
                    }
                }
            }
        }
    }
}

void CSCDPIN96Type::clearPinFailCountFilter()
{
    vector<int>::const_iterator itr;
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            m_pDPIN96CardImpArrayPtr[*itr]->clearPinFailCountFilter();
        }
    }
}

void CSCDPIN96Type::validateFPGAVersions()
{
    vector<int>::const_iterator itr;
    char msg[5000];
    msg[0] = '\0';

    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            m_pDPIN96CardImpArrayPtr[*itr]->validateFPGAVersions(msg);
        }
    }

    if (msg[0] != '\0') {
        CSCErrorException e(msg);
        THROW_FORMAT(e);
    }
}

//-----------------------------------------------------------------------------
//- Begin of multi-thread patternLoad  support. ------------------------------
#include "cosmlib/thread_support/FutureData.h"
using namespace LTXC;

namespace {
	int testMode = 0; // 0 = do normal, 1 = force serial, 2 = force threaded, 3 = orig.
	// Threadable loader for DPIN pattern data.
	// contains a table based on cards (instrument instances)
	class DPinThreadableLoader : public CSCThreadableInstrumentItf { 
		csc::UINT32* _dataBuf;
		csc::UINT32  _dataSize;
		csc::UINT32  _startAddr;
		bool         _isScan;

		//-------------------------------------------------------------------------
		// DPinLoader for each instrument instance, each will run in a separate thread.
		class DPinLoader : public Cosmos::FutureData { // REM this is a managed object.
			const DPinThreadableLoader &_parent;
			CSCDPIN96CardImp &_dpin;

			virtual ~DPinLoader() { // Only deleteable by base-class destroy method.
			}
		public:
			DPinLoader(const DPinThreadableLoader &p, CSCDPIN96CardImp &d): 
				_parent(p), _dpin(d) { 
			}
			CSCDPIN96CardImp &cardInfo() const { return _dpin; }
			//***********************************************************************
			// Code here is running in a thread and MUST BE THREAD_SAFE for everything called.
			void UserCode() { // Method called by FutureData when assigned an active thread.
				if (_parent._isScan)
					_dpin.loadUODScanVectors(_parent._dataBuf, _parent._startAddr, _parent._dataSize);
				else 
					_dpin.loadUODVectors(_parent._dataBuf, _parent._startAddr, _parent._dataSize);
			}
			// End of threading code.
			//***********************************************************************
		private:		  // Disallow copies of any kind.
			DPinLoader(const DPinLoader&);
			DPinLoader &operator=(const DPinLoader&);
		};
		typedef Cosmos::ManagedObjectVector<DPinLoader> ThreadTable;
		ThreadTable _tTbl;
		bool _threadActive;

	public:
		//-------------------------------------------------------------------------
		DPinThreadableLoader(): 
			_dataBuf(0), _dataSize(0), _startAddr(0), _isScan(0), _threadActive(0) {

			if (testMode)
				std::cout << "DPinThreadedLoader forced to:"
						  << ((testMode == 1) ? "Serial" : "Threaded")
						  << "mode :" << pthread_self() << std::endl;

		}

		~DPinThreadableLoader() {
			waitForDone(10);
		}

		void addCard(CSCDPIN96CardImp *dpin) {
			if (dpin)
				_tTbl.push_back(new DPinLoader(*this, *dpin));
		}

		void loadUODVectors(csc::UINT32* pvsBuf, csc::UINT32 startAddr, csc::UINT32 pvsSize)
		{
			waitForDone(10);	// Wait for prior page to finish loading.

			_dataBuf   = pvsBuf;
			_dataSize  = pvsSize;
			_startAddr = startAddr;
			_isScan    = false;

			triggerStart();
		}

		void loadUODScanVectors(csc::UINT32* svsBuf, csc::UINT32 startAddr, csc::UINT32 svsSize)
		{
			waitForDone(10);	// Wait for prior page to finish loading.

			_dataBuf   = svsBuf;
			_dataSize  = svsSize;
			_startAddr = startAddr;
			_isScan    = true;

			triggerStart();
		}

		void triggerStart() {
			bool forceSerial(testMode == 1);
			if (testMode == 2) forceSerial = false;

			if (forceSerial) { // Execute in-line with current process.
				for(ThreadTable::const_iterator itr(_tTbl.begin()), etr(_tTbl.end()); itr != etr; ++itr)
					(*itr)->UserCode();
			}
			else if (!_tTbl.empty()) { // For threading, assure we have a thread for each item.
				Cosmos::FutureData::ThreadPool::Reserve(_tTbl.size());
				_threadActive = true;

				// For each card (threadable item) trigger execution.
				for(ThreadTable::const_iterator itr(_tTbl.begin()), etr(_tTbl.end()); itr != etr; ++itr) {
					(*itr)->reinitialize();
					(*itr)->triggerExecution();
				}
			}
		}

		void waitForDone(double tout) {
			if (_threadActive) {
				// For each card wait for done.
				Cosmos::MicroSecDelay timOut((unsigned int)(tout / 1e-6));
				for(ThreadTable::const_iterator itr(_tTbl.begin()), etr(_tTbl.end()); itr != etr; ++itr)
					(*itr)->waitForDone(timOut);

				_threadActive = false;
				// For each threaded action wait for done, indefinitely just like serial actions.
				DPinLoader *exceptionCard(0); // For each card see if there is an error and process it.
				Cosmos::MicroSecDelay tmpDly; // TmpDly for call usage.
				for(bool done(false); !done; ) {
					tmpDly = 100000;
					done = true; // Default to done.
					for(ThreadTable::const_iterator itr(_tTbl.begin()), etr(_tTbl.end()); itr != etr; ++itr)
						if (!(*itr)->waitForDone(tmpDly))
							done = false;
						else if ((*itr)->hasException())
							exceptionCard = (*itr); // Last card with exception is fine.
				}

				if (exceptionCard) { // Exceptions take precidence over timeouts.
					std::stringstream detail;
					detail << "Board: "<<exceptionCard->cardInfo().getInstrInfo().getIndexName()
						   << " "<<exceptionCard->cardInfo().getInstrInfo().getName()
						   << ": "<<(_isScan?"Scan":"Vec")<<" BufferSize="<<_dataSize<<" ";
					Cosmos::BaseException *exc(exceptionCard->getBaseException());
					if (exc) {
						exc->setSummary("CSCDPIN96Type::loadUODVector() - Dma exception detected.");
						exc->prependDetail(detail.str(), false);
						exc->reThrow();
					}
					if (!exceptionCard->getStdExceptionString().empty()) {
						detail<<"= "<<exceptionCard->getStdExceptionString();
						COSMOS_THROW(Cosmos::RuntimeError,
									 "CSCDPIN96Type::loadUODVector() - Dma std::exception detected.", detail.str());
					}
					COSMOS_THROW(Cosmos::RuntimeError,
								 "CSCDPIN96Type::loadUODVector() - Unknown exception detected.", detail.str());
				}
			}
		}

	private: // Disallow copies of any kind.
		DPinThreadableLoader(const DPinThreadableLoader&);
		DPinThreadableLoader &operator=(const DPinThreadableLoader&);
	};
}

void CSCDPIN96Type::initUODVecLoader(CSCInstrumentType::ThreadTable &ttbl)
{
    DPinThreadableLoader *ldr(new DPinThreadableLoader);
    vector<int>::const_iterator itr;
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr)
        if ( m_pDPIN96CardImpArrayPtr[*itr] )
            ldr->addCard(m_pDPIN96CardImpArrayPtr[*itr]);

    ttbl.registerParent(ldr);
}

void CSCDPIN96Type::loadUODVectors(csc::UINT32* pvsBuf, csc::UINT32 startAddr, csc::UINT32 pvsSize)
{
    vector<int>::const_iterator itr;
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr)
        if ( m_pDPIN96CardImpArrayPtr[*itr] )
			m_pDPIN96CardImpArrayPtr[*itr]->loadUODVectors(pvsBuf, startAddr, pvsSize);
}

void CSCDPIN96Type::loadUODScanVectors(csc::UINT32* svsBuf, csc::UINT32 startAddr, csc::UINT32 svsSize)
{
    vector<int>::const_iterator itr;
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr)
        if ( m_pDPIN96CardImpArrayPtr[*itr] )
			m_pDPIN96CardImpArrayPtr[*itr]->loadUODScanVectors(svsBuf, startAddr, svsSize);
}

void CSCDPIN96Type::enableIgnoreFailRegion(csc::VecMemAddr startAddr, csc::VecMemAddr stopAddr)
{
    vector<int>::const_iterator itr;

    // enable to all boards
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            m_pDPIN96CardImpArrayPtr[*itr]->enableIgnoreFailRegion(startAddr, stopAddr);
        }
    }
}

void CSCDPIN96Type::disableIgnoreFailRegion(csc::VecMemAddr startAddr, csc::VecMemAddr stopAddr)
{
    vector<int>::const_iterator itr;

    // disable to all boards
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            m_pDPIN96CardImpArrayPtr[*itr]->disableIgnoreFailRegion(startAddr, stopAddr);
        }
    }
}

void CSCDPIN96Type::connectSyncEvent(SignalID sigID, Site site, CSCEventType eventType, int syncLine)
{
    if (!m_pRsMap->isQualifiedSite(site)) {
        CSCErrorNotAQualifiedSiteException e("CSCDPIN96Type::connectSyncEvent() - Not a valid qualified site.");
        e.setFormattedMessage(e.getFormat(), site);
        THROW_FORMAT(e); 
    }

    // get the ordered set of pin channels (resourceId / channelNum pairs) for a given site in a signal group
    std::vector<CSCRM_ResChannelPair*> *resChannels = m_pRsMap->getResChannel(sigID, site);
    if (resChannels == 0 || resChannels->empty())
        return;

    if (resChannels->size() != 1) {
        CSCErrorException e("CSCDPIN96Type::connectSyncEvent() - only one signal allowed in signal group.");
        e.setFormattedMessage(e.getFormat(), "CSCDPIN96Type::connectSyncEvent() - only one signal allowed in signal group.");
        THROW_FORMAT(e);
    }

    // get board index and board-relative channel number for the pin channel
    CSCRM_ResChannelPair* pair = (*resChannels)[0];
    if (pair == 0)
        return;
    UINT32 channel = pair->getChannel();
    ResID resId = pair->getResource();
    int brdIndex;
    getBrdIndexByResID(resId, brdIndex);

    if (m_pDPIN96CardImpArrayPtr[brdIndex])
        m_pDPIN96CardImpArrayPtr[brdIndex]->connectSyncEvent(channel, eventType, syncLine);
}

void CSCDPIN96Type::disconnectSyncEvent(SignalID sigID, Site site, CSCEventType eventType, int syncLine)
{
    if (!m_pRsMap->isQualifiedSite(site)) {
        CSCErrorNotAQualifiedSiteException e("CSCDPIN96Type::disconnectSyncEvent() - Not a valid qualified site.");
        e.setFormattedMessage(e.getFormat(), site);
        THROW_FORMAT(e); 
    }

    // get the ordered set of pin channels (resourceId / channelNum pairs) for a given site in a signal group
    std::vector<CSCRM_ResChannelPair*> *resChannels = m_pRsMap->getResChannel(sigID, site);
    if (resChannels == 0 || resChannels->empty())
        return;

    if (resChannels->size() != 1) {
        CSCErrorException e("CSCDPIN96Type::disconnectSyncEvent() - only one signal allowed in signal group.");
        e.setFormattedMessage(e.getFormat(), "CSCDPIN96Type::disconnectSyncEvent() - only one signal allowed in signal group.");
        THROW_FORMAT(e);
    }

    // get board index and board-relative channel number for the pin channel
    CSCRM_ResChannelPair* pair = (*resChannels)[0];
    if (pair == 0)
        return;
    UINT32 channel = pair->getChannel();
    ResID resId = pair->getResource();
    int brdIndex;
    getBrdIndexByResID(resId, brdIndex);

    if (m_pDPIN96CardImpArrayPtr[brdIndex])
        m_pDPIN96CardImpArrayPtr[brdIndex]->disconnectSyncEvent(channel, eventType, syncLine);
}

void CSCDPIN96Type::disconnectAllSyncEvents()
{
    vector<int>::const_iterator itr;

    // disconnect all sync events on all DPIN96 boards
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            m_pDPIN96CardImpArrayPtr[*itr]->disconnectAllSyncEvents();
        }
    }
}

void CSCDPIN96Type::configDigitalSetup(int digiSetupId, csc::UINT32 vSegId, csc::UINT32 siteNum, csc::SignalID sigId)
{
    VecUsedCardIndexMapKey mapKey(digiSetupId, vSegId, siteNum);

    // remove the old map entry, with this key, if there is one
    if ( m_VecUsedCardIndexMap.find(mapKey) != m_VecUsedCardIndexMap.end())
    {
        m_VecUsedCardIndexMap.erase(mapKey);
    }

    // build the new vector of used cards
    vector<int> cardIndexVec;

    vector<csc::ResID> resIDList;
    vector<csc::ResID>::const_iterator index;
    int brdIndex = 0;
    bool status = true;

    if(getInstrumentType(getInstrumentIDBySigID(sigId)) == keInstrumentType_DPin96) {
        // Get list of resources associated with specified signal ID for all sites.
        m_pRsMap->getResources(sigId, false, resIDList);
  
        for( index = resIDList.begin(); 
             index != resIDList.end(); 
             ++index ){
            status = getBrdIndexByResID(*index, brdIndex);
    
            if(status != true) {
                CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::configDigitalSetup() - Can't get resource information by resource ID.");
                e.setFormattedMessage(e.getFormat());
                THROW_FORMAT(e);               
            }

            // don't add this card if no chnnels from this siteNum is on it
            if(siteNum != (csc::UINT32)(-1)) {
                vector<csc::Channel>* pChannels;
                pChannels = m_pRsMap->getChannels(*index, sigId, siteNum);
                if(!pChannels) continue;
            }

            cardIndexVec.push_back(brdIndex);
        }
    }

    // keep the vector of card idex sorted so that it is easier to find out of two vectors overlap later
    sort(cardIndexVec.begin(), cardIndexVec.end());
    m_VecUsedCardIndexMap[mapKey] = cardIndexVec;
}

void CSCDPIN96Type::setDigitalSetup(int section, int digiSetupId, csc::UINT32 vSegId, csc::UINT32 siteNum)
{  
    /*
    cout << "setDigitalSetup(section = " << section << ", int digiSetupId = " << digiSetupId 
	 << ", csc::UINT32 vSegId = " << vSegId
	 << ", csc::UINT32 siteNum = " << siteNum 
	 << ")" << endl;
    */
    setActiveSection(section);
   
    VecUsedCardIndexMapKey mapKey(digiSetupId, vSegId, siteNum);

    // resolve m_pVecUsedCardIndex
    m_pVecUsedCardIndex = NULL;
    if(digiSetupId >= 0) { 
	VecUsedCardIndexMap::const_iterator iter = m_VecUsedCardIndexMap.find(mapKey);
	if(iter != m_VecUsedCardIndexMap.end()) {
	    m_pVecUsedCardIndex = &(iter->second);
	}
    }

    if(!m_pVecUsedCardIndex) {
	m_pVecUsedCardIndex = &m_vecAllCardIndex;
    }

    // remember the mapKey for the current active section
    DPIN96ConcurrentCache * psc = perSectionCache();
    psc->m_stackOfUsedCardIndexMapKey.push(mapKey);

    //printConCurrentTestCache();
}

void CSCDPIN96Type::enableDigitalSetup(int section, int digiSetupId, csc::UINT32 vSegId, csc::UINT32 siteNum)
{
    /*
    cout << "enableDigitalSetup(section = " << section << ", int digiSetupId = " << digiSetupId 
	 << ", csc::UINT32 vSegId = " << vSegId
	 << ", csc::UINT32 siteNum = " << siteNum 
	 << ")" << endl;
    */

    setActiveSection(section);

    // make sure that the setup to be enabled was the last digital setup that had been set
    DPIN96ConcurrentCache * psc = perSectionCache();
    VecUsedCardIndexMapKey mapKey(digiSetupId, vSegId, siteNum);

    //     if(psc->m_stackOfUsedCardIndexMapKey.empty()) {
    // 	CSCErrorInvalidParam e("CSCDPIN96Type::enableDigitalSetup() - stack is empty, there is no currently active digital setup in this section");
    // 	e.setFormattedMessage(e.getFormat(), "");
    // 	THROW_FORMAT(e);
    //     }
    //     else if(mapKey != psc->m_stackOfUsedCardIndexMapKey.top()) {
    // 	CSCErrorInvalidParam e("CSCDPIN96Type::enabledDigitalSetup() - setup to be enabled doesn't match the currently active digital setup");
    // 	e.setFormattedMessage(e.getFormat(), "");
    // 	THROW_FORMAT(e);
    //     }
    

    // We used to make sure that the setup to be enabled(input parameters) matches the currently active setup.
    // But we encountered a case where DPIN96 object was deleted and a new one is created, thus the old stack of
    // of digital setups got removed, we decided that we are not going to flag an error, just keep going.

    // resolve m_pVecUsedCardIndex
    m_pVecUsedCardIndex = NULL;
    if(digiSetupId >= 0) { 
	VecUsedCardIndexMap::const_iterator iter = m_VecUsedCardIndexMap.find(mapKey);
	if(iter != m_VecUsedCardIndexMap.end()) {
	    m_pVecUsedCardIndex = &(iter->second);
	}
    }

    if(!m_pVecUsedCardIndex) {
	m_pVecUsedCardIndex = &m_vecAllCardIndex;
    }

    //printConCurrentTestCache();
}

void CSCDPIN96Type::releaseDigitalSetup(int section, int digiSetupId, csc::UINT32 vSegId, csc::UINT32 siteNum)
{ 
    /*
    cout << "releaseDigitalSetup(section = " << section << ", int digiSetupId = " << digiSetupId 
	 << ", csc::UINT32 vSegId = " << vSegId
	 << ", csc::UINT32 siteNum = " << siteNum 
	 << ")" << endl;
    */
    setActiveSection(section);

    DPIN96ConcurrentCache * psc = perSectionCache();

    //
    // release this digital setup first
    //
    VecUsedCardIndexMapKey mapKey(digiSetupId, vSegId, siteNum);

    //  if(psc->m_stackOfUsedCardIndexMapKey.empty()) {
    // 	CSCErrorInvalidParam e("CSCDPIN96Type::releaseDigitalSetup() - stack is empty, there is no currently active digital setup in this section");
    // 	e.setFormattedMessage(e.getFormat(), "");
    // 	THROW_FORMAT(e);
    //     }
    //     else if(mapKey != psc->m_stackOfUsedCardIndexMapKey.top()) {
    // 	CSCErrorInvalidParam e("CSCDPIN96Type::releaseDigitalSetup() - setup to be released doesn't match the currently active digital setup");
    // 	e.setFormattedMessage(e.getFormat(), "");
    // 	THROW_FORMAT(e);
    //     }
    //     else {
    // 	psc->m_stackOfUsedCardIndexMapKey.pop();
    //     }

    // We used to make sure that the setup to be released(input parameters) matches the currently active setup.
    // But we encountered a case where DPIN96 object was deleted and a new one is created, thus the old stack of
    // of digital setups got removed, we decided that we are not going to flag an error, just keep going.
    if((!psc->m_stackOfUsedCardIndexMapKey.empty()) && !(mapKey != psc->m_stackOfUsedCardIndexMapKey.top())) {
        psc->m_stackOfUsedCardIndexMapKey.pop();
    }

    //
    // leaving this cuncurrent test section
    //
    releaseActiveSection(section);

    // get the new per section cache in the new section
    psc = perSectionCache();
    //
    // make sure that m_pVecUsedCardIndex points to something 
    //
    m_pVecUsedCardIndex = NULL;
    if(!psc->m_stackOfUsedCardIndexMapKey.empty()){
	mapKey = psc->m_stackOfUsedCardIndexMapKey.top();
	VecUsedCardIndexMap::const_iterator iter = m_VecUsedCardIndexMap.find(mapKey);
	if(iter != m_VecUsedCardIndexMap.end()) {
	    m_pVecUsedCardIndex = &(iter->second);
	}
    }
    
    if(!m_pVecUsedCardIndex) {
	m_pVecUsedCardIndex = &m_vecAllCardIndex;
    }

    //printConCurrentTestCache();
}

bool CSCDPIN96Type::isThereResourceConflictInDigitalSetup(int digiSetupId, 
							  csc::UINT32 vSegId_1, 
							  csc::UINT32 siteNum_1,
							  csc::SignalID sigId_1,
							  csc::UINT32 vSegId_2, 
							  csc::UINT32 siteNum_2,
							  csc::SignalID sigId_2,
							  std::vector<int> & vec_intersect)
{
    VecUsedCardIndexMapKey mapKey_1(digiSetupId, vSegId_1, siteNum_1);
    VecUsedCardIndexMapKey mapKey_2(digiSetupId, vSegId_2, siteNum_2);

    VecUsedCardIndexMap::const_iterator iter_1 = m_VecUsedCardIndexMap.find(mapKey_1);
    VecUsedCardIndexMap::const_iterator iter_2 = m_VecUsedCardIndexMap.find(mapKey_2);

    // see if the two vectors of used cards overlap
    if ( iter_1 != m_VecUsedCardIndexMap.end() && iter_2 != m_VecUsedCardIndexMap.end())
    {
	const std::vector<int> *vec_1 = &(iter_1->second);
	const std::vector<int> *vec_2 = &(iter_2->second);
	vec_intersect.clear();
	set_intersection(vec_1->begin(), vec_1->end(),
			 vec_2->begin(), vec_2->end(), 
			 inserter(vec_intersect, vec_intersect.begin()));
	return(vec_intersect.size() != 0);
    }
    return true;
}

bool CSCDPIN96Type::isThereResourceConflictBetweenDigitalSetups(int digiSetupId_1, 
								csc::SignalID sigId_1,
								int digiSetupId_2, 
								csc::SignalID sigId_2,
								std::vector<int> & vec_intersect)
{
    VecUsedCardIndexMapKey mapKey_1(digiSetupId_1, 0, -1);
    VecUsedCardIndexMapKey mapKey_2(digiSetupId_2, 0, -1);

    VecUsedCardIndexMap::const_iterator iter_1 = m_VecUsedCardIndexMap.find(mapKey_1);
    VecUsedCardIndexMap::const_iterator iter_2 = m_VecUsedCardIndexMap.find(mapKey_2);

    // see if the two vectors of used cards overlap
    if ( iter_1 != m_VecUsedCardIndexMap.end() && iter_2 != m_VecUsedCardIndexMap.end())
    {
	const std::vector<int> *vec_1 = &(iter_1->second);
	const std::vector<int> *vec_2 = &(iter_2->second);
	vec_intersect.clear();
	set_intersection(vec_1->begin(), vec_1->end(),
			 vec_2->begin(), vec_2->end(), 
			 inserter(vec_intersect, vec_intersect.begin()));
	return(vec_intersect.size() != 0);
    }
    return true;
}


// push to the stack
void CSCDPIN96Type::setActiveSection(int section) 
{
    releaseActiveSection(section);
    m_activeSectionStack.push_front(section);
}

// get from top of the stack
int CSCDPIN96Type::getActiveSection() 
{
    if(!m_activeSectionStack.empty()) {
	return (*m_activeSectionStack.begin());
    }
    return CSC::Services::CCTEST_SECTION_NONE;
}

// pop the element on the stack that matches the section number, LIFO
bool CSCDPIN96Type::releaseActiveSection(int section) 
{
    for(std::list<int>::iterator itr =  m_activeSectionStack.begin(); itr !=  m_activeSectionStack.end(); itr++) {
	if((*itr) == section) {
	    m_activeSectionStack.erase(itr);
            return true;
	}
    }
    return false;
}

bool CSCDPIN96Type::isResourceInActiveSegment( const csc::ResID resId )
{
    int brdIndex;
    int status = getBrdIndexByResID(resId, brdIndex);
    vector<int>::const_iterator index;

    if(status != true) {
      CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::isResourceInActiveSegment() - Can't get resource information by resource ID.");
      e.setFormattedMessage(e.getFormat());
      THROW_FORMAT(e);               
    }        
    for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end(); ++index ){
       if ( *index == brdIndex ) {
          return true;
       }
    }
    return false; 
}

bool CSCDPIN96Type::hasScanOnThisSegmentChanged( const int scanSetup, std::set<int> & lastLoaded )
{
    vector<int>::const_iterator index;
    bool hasChanged = false;

    for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end(); ++index ) {
	if ( m_pDPIN96CardImpArrayPtr[*index] ) {   
	    int oldSetup = m_pDPIN96CardImpArrayPtr[*index]->getLastScanLoaded();
	    if ( oldSetup != scanSetup ) {
		lastLoaded.insert(oldSetup);
                hasChanged = true;
    	    }
        }
    }
    return hasChanged;
}

void CSCDPIN96Type::setLastLoadedScanSetup( int lastLoaded )
{
    vector<int>::const_iterator index;

    for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end(); ++index ) {
	if ( m_pDPIN96CardImpArrayPtr[*index] ) { 
            m_pDPIN96CardImpArrayPtr[*index]->setLastScanLoaded( lastLoaded );
        }
    }
}

// NOT used by MT
void CSCDPIN96Type::getBurstResult(const csc::SignalID sigID, LTXC::Cosmos::BitMask &failSites)
{
    vector<int>::const_iterator itr;

    // set to all boards
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            m_pDPIN96CardImpArrayPtr[*itr]->getBurstResult(sigID, failSites);
        }
    }
}

void CSCDPIN96Type::dumpVMC_CGEN()
{
    vector<int>::const_iterator itr;

    // debug print out of VMC CGEN register contents
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr) {
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
            m_pDPIN96CardImpArrayPtr[*itr]->dumpVMC_CGEN();
        }
    }
}
//-----------------------------------------------------------------------------
//- Beginning of multi-thread BurstResult readback support. -------------------
using namespace LTXC;

namespace {
	int readerTestMode = 0; // 0 = do normal, 1 = force serial, 2 = force threaded, 3 = orig.
	// Threadable loader for DPIN pattern data.
	// contains a table based on cards (instrument instances)
	class DPinThreadableReader : public CSCThreadableInstrumentItf { 
                csc::SignalID _sigID;
                std::vector< LTXC::Cosmos::BitMask > _failSites;
                   int _taskId;
                
		//-------------------------------------------------------------------------
		// DPinReader for each instrument instance, each will run in a separate thread.
		class DPinReader : public Cosmos::FutureData { // REM this is a managed object.
			DPinThreadableReader &_parent;
			CSCDPIN96CardImp &_dpin;
                        int _threadIdx;
			virtual ~DPinReader() { // Only deleteable by base-class destroy method.
			}
		public:
			DPinReader(DPinThreadableReader &p, CSCDPIN96CardImp &d, int threadIdx): 
				_parent(p), _dpin(d), _threadIdx(threadIdx)  { 
			}
			CSCDPIN96CardImp &cardInfo() const { return _dpin; }

			//***********************************************************************
			// Code here is running in a thread and MUST BE THREAD_SAFE for everything called.
			void UserCode() { // Method called by FutureData when assigned an active thread.
				if (_parent._taskId == 0 && _parent._threadCount >= _threadIdx) {
                                    _dpin.getBurstResult( _parent._sigID,  (_parent._failSites)[_threadIdx] );
                                }

			}
			// End of threading code.
			//***********************************************************************
		private:		  // Disallow copies of any kind.
			DPinReader(const DPinReader&);
			DPinReader &operator=(const DPinReader&);
		};
		typedef Cosmos::ManagedObjectVector<DPinReader> ThreadTable;
		ThreadTable _tTbl;
		bool _threadActive;
                int _threadCount;

	public:
		//-------------------------------------------------------------------------
		DPinThreadableReader(): 
                        _taskId(0), _threadActive(0), _threadCount(0), _sigID(0), _failSites() {
			if (readerTestMode)
				std::cout << "DPinThreadedReader forced to:"
						  << ((readerTestMode == 1) ? "Serial" : "Threaded")
						  << "mode :" << pthread_self() << std::endl;

		}

		~DPinThreadableReader() {
			waitForDone(10);
		}

		void addCard(CSCDPIN96CardImp *dpin) {
			if (dpin) {
				_tTbl.push_back(new DPinReader(*this, *dpin, _threadCount));
                                _threadCount++;                           
                        }
		}

                void getBurstResultMT(csc::SignalID sigID, LTXC::Cosmos::BitMask &failSites)
                {
                    waitForDone(10);	// Wait for prior task to finish (if any)

                    _sigID = sigID;
                    _failSites.clear();
                    _failSites.resize(_threadCount); 
                    _taskId = 0;
                    triggerStart();     // start the task

                    waitForDone(10);	// Wait for task to finish.

		    for (int i = 0; i < _threadCount; i++) {
		        failSites += _failSites[i];
		    }
                }

		void triggerStart() {
			bool forceSerial(readerTestMode == 1);
			if (readerTestMode == 2) forceSerial = false;

			if (forceSerial) { // Execute in-line with current process.
				for(ThreadTable::const_iterator itr(_tTbl.begin()), etr(_tTbl.end()); itr != etr; ++itr)
					(*itr)->UserCode();
			}
			else if (!_tTbl.empty()) { // For threading, assure we have a thread for each item.
				Cosmos::FutureData::ThreadPool::Reserve(_tTbl.size());
				_threadActive = true;

				// For each card (threadable item) trigger execution.
				for(ThreadTable::const_iterator itr(_tTbl.begin()), etr(_tTbl.end()); itr != etr; ++itr) {
					(*itr)->reinitialize();
					(*itr)->triggerExecution();
				}
			}
		}

		void waitForDone(double tout) {
			if (_threadActive) {
				// For each card wait for done.
				Cosmos::MicroSecDelay timOut((unsigned int)(tout / 1e-6));
				for(ThreadTable::const_iterator itr(_tTbl.begin()), etr(_tTbl.end()); itr != etr; ++itr)
					(*itr)->waitForDone(timOut);

				_threadActive = false;
				// For each card see if there is an error and process it.
				//  An exception has precidence over a timeout.
				DPinReader *timeOutCard(0);
				DPinReader *exceptionCard(0);
				for(ThreadTable::const_iterator itr(_tTbl.begin()), etr(_tTbl.end()); itr != etr; ++itr) {
					if (!(*itr)->isDone()) {
						timeOutCard = *itr;
                                                std::cout << "Timeout!!!" << std::endl;
						(*itr)->kill(); // Timeout, kill thread to trigger shutdown.
					}
					else if ((*itr)->hasException())
						exceptionCard = (*itr); // Last card with exception is fine.
				}

                                std::string funcName;
                                if (_taskId == 0)
                                        funcName = "CSCDPIN96Type::getBurstResultMT()";
                                
				if (exceptionCard) { // Exceptions take precidence over timeouts.
					std::stringstream detail;
					detail << "Board: " << exceptionCard->cardInfo().getInstrInfo().getIndexName()
					       << " " << exceptionCard->cardInfo().getInstrInfo().getName()
					       << ": TaskId: " << _taskId << " ";
					Cosmos::BaseException *exc(exceptionCard->getBaseException());
                                        
					if (exc) {
						exc->setSummary((funcName + " - Dma exception detected."));
						exc->prependDetail(detail.str(), false);
						exc->reThrow();
					}
					if (!exceptionCard->getStdExceptionString().empty()) {
						detail << "= " << exceptionCard->getStdExceptionString();
						COSMOS_THROW(Cosmos::RuntimeError,
									 (funcName +" - Dma std::exception detected."), detail.str());
					}
					COSMOS_THROW(Cosmos::RuntimeError,
								 (funcName + " - Unknown exception detected."), detail.str());
				}
				else if (timeOutCard) {
					std::stringstream detail;
					detail << "Board: " << timeOutCard->cardInfo().getInstrInfo().getIndexName()
					       << " " << timeOutCard->cardInfo().getInstrInfo().getName()
					       << ": TaskId: " << _taskId << " ";

					COSMOS_THROW(Cosmos::RuntimeError,
								 (funcName + " - timeout detected."), detail.str());
				}
			}
		}

	private: // Disallow copies of any kind.
		DPinThreadableReader(const DPinThreadableReader&);
		DPinThreadableReader &operator=(const DPinThreadableReader&);
	};
}

void CSCDPIN96Type::initBurstResultReaderMT(const csc::SignalID sigID, CSCInstrumentType::ThreadTable &ttbl)
{
    DPinThreadableReader *rdr(new DPinThreadableReader);
    vector<int>::const_iterator itr;
    for (itr = m_pVecUsedCardIndex->begin(); itr != m_pVecUsedCardIndex->end(); ++itr)
        if ( m_pDPIN96CardImpArrayPtr[*itr] ) {
			rdr->addCard(m_pDPIN96CardImpArrayPtr[*itr]);
        }
    ttbl.registerParent(rdr);
}

void CSCDPIN96Type::getBurstResultMT(const csc::SignalID sigID, LTXC::Cosmos::BitMask &failSites)
{
}

//-----------------------------------------------------------------------------
//- End of multi-thread BurstResult readback support. -------------------

//-----------------------------------------------------------------------------
// The following function are for Timing Cal slot 2 slot.
//-----------------------------------------------------------------------------

void  CSCDPIN96Type::diagS2SSetOmniPatternStartCmdStack ( ) // loop on all Dpins
{
  unsigned int  omniPatterStartTriggerNumber(0x0);
  unsigned int trigCmdAddrsRegAddrs   = A_BI_TRG_ADD + (omniPatterStartTriggerNumber * 0x20 * 4);
  unsigned int trigCmdDataRegAddrs   = A_BI_TRG_DAT + (omniPatterStartTriggerNumber * 0x20 * 4);
  unsigned int OmniTrigAdrs = A_SYS_PG_START;
  
  // then send the start pattern to the omni
  vector<int>::const_iterator index;
  
  for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end(); ++index ) {
    if ( m_pDPIN96CardImpArrayPtr[*index] ) { 
			// Set up the BI trigger instructions in the same way that system
			// software does, so that slot cal pattern start will align with user
			// pattern start.  SPR 155376
			m_pDPIN96CardImpArrayPtr[*index]->initTriggers();
      
    }
  }
}

void  CSCDPIN96Type::diagS2SSetOmniPatternStopCmdStack ( ) // loop on all Dpins
{
  unsigned int omniPatterStopTriggerNumber(0x2);
  unsigned int trigCmdAddrsRegAddrs   = A_BI_TRG_ADD + (omniPatterStopTriggerNumber * 0x20 * 4);
  unsigned int trigCmdDataRegAddrs   = A_BI_TRG_DAT + (omniPatterStopTriggerNumber* 0x20 * 4);
  unsigned int OmniTrigAdrs = A_SYS_PG_STOP;
  
  // then send the start pattern to the omni
  vector<int>::const_iterator index;
  
  for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end(); ++index ) {
    if ( m_pDPIN96CardImpArrayPtr[*index] ) { 
      m_pDPIN96CardImpArrayPtr[*index]->writePageDPIN96Reg( 0, trigCmdAddrsRegAddrs, 
                                                            (OmniTrigAdrs >> 2 ) | (dpin96::Page_Omni_All << 22) | 0x40000000 );
      m_pDPIN96CardImpArrayPtr[*index]->writePageDPIN96Reg( 0, trigCmdDataRegAddrs, 0x1 ); 
      
    }
  }
}

void CSCDPIN96Type::diagS2SInit(csc::SignalID sigID) // per system
{
  csc::ResID  resID = 0;
  vector<csc::ResID> resIDList;
  int brdIndex = 0;
  bool status = true;
  
  
  LTXC::Core::InstrumentInfo const * instInfo;
  
  // device layer enumerates inst boards and instantiates device driver to each board
  CSCTHConfigMap *pTHConfig(CSCTHConfigMap::getInstance());
  if( pTHConfig == 0 ){
    CSCErrorServicesHardwareNoFoundException e("Not Found Device Driver" );
    e.setFormattedMessage(e.getFormat(),"Not Found Device Driver" );
    THROW_FORMAT(e); 
  }

  // Get list of resources associated with specified signal ID for 
  // all of qualified sites.
  m_pRsMap->getResources(sigID, true, resIDList);
 
  //initInstruments();

  for (unsigned int i = 0; i < resIDList.size(); ++i) {
    resID = resIDList[i];
    brdIndex = 0;
    status = getBrdIndexByResID(resID, brdIndex);
    if(status != true) {
      CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::diagS2SInit() - Can't get resource information by resource ID.");
      e.setFormattedMessage(e.getFormat());
      THROW_FORMAT(e);
    }        
    int slotNum = m_pDPIN96CardImpArrayPtr[brdIndex]->getSlot();
    //cout <<"CSCDPIN96Type::diagS2SInit brdIndex = "<<brdIndex <<" Slot = "<<slotNum<<endl;

    CSCRM_ResourceInfo *pRsInfo= m_pRsMap->getResourceInfoAtLoc(slotNum);
    
    if (!pRsInfo) {
      break;
    }
    slotNum    =  pRsInfo->getSlot();
    CSCRM_SigSiteMap *pSigSiteMap = pRsInfo->getTables();


    // This will delete the cal file for the specified slot. 
    // The files are located in:  /opt/ltx_nic/calfiles/CalSetDPIN96_Mx_Sxx_SN1131111.dat. and CalSetDPIN96_Mir_Mx_Sxx_SN1131111.dat
    // This will force the cal files to be regenrated (when the cal gets read again) from the eeprom and stay in sync with eeprom. 
    // If a board was calibrated in a different system and braught over to a system were an old cal file is existed, then this will 
    // guarantee that the old cal file will be deleted and the cal from the eeprom will be used. 
    m_pDPIN96CardImpArrayPtr[brdIndex]->getNvm()->removeCalFile(); 

    ////////////////////////////////////////
    /////    loadCalValues();   //////
    ////////////////////////////////////////

    instInfo = pTHConfig->getSlotConfig(slotNum).get_m_instInfoPtr();
    if( instInfo == 0 ){
      char tempBuff[64];
      sprintf(tempBuff,"Device Driver not found Slot%d \n", slotNum);
      CSCErrorServicesHardwareNoFoundException e(tempBuff );
      e.setFormattedMessage(e.getFormat(), tempBuff);
      THROW_FORMAT(e);                     
    }
    
    DPIN96FixtureCalLoader fixtureCalLoader( instInfo);
    VenusDieId dieId = m_pDPIN96CardImpArrayPtr[brdIndex]->getVenusType(0);
    fixtureCalLoader.initUtilChannelsCalRam ( dieId );
    fixtureCalLoader.initUtilChannelsVernierCalRam ( );
    if(!Core::TesterBusIf().isSimMode()) // the code below will generate warning messages in sim. No need to execute this in SIM
      m_pDPIN96CardImpArrayPtr[brdIndex]->loadAcCal(CSCDpin96CompCalTerm2);

  }
  diagS2SSetOmniPatternStartCmdStack ( );
  diagS2SSetOmniPatternStopCmdStack ( );

  // tell the dpin96 to choose who is going to start and stop the pattern
  // this has to be done before routing is done
  chooseMaster ( );
  sot();
  
  // this has to be done after sot is called
  setForcePattern( sigID );//setVenusToPatternDriveMode ( SigAllChannel );
  resIDList.clear();
}

// setup reference slot get start and stop points.
void CSCDPIN96Type::diagS2SSetupForTest(csc::SignalID sigID, bool isCalMode) // per cage
{
  m_perCageSigID = sigID; //save the sigId per cage
  csc::ResID  resID = 0;
  vector<csc::ResID> resIDList;
  int brdIndex = 0;
  bool status = true;
  
  //Get group ID of the signal       
  
  // Get list of resources associated with specified signal ID for 
  // all of qualified sites.
  m_pRsMap->getResources(sigID, true, resIDList);
  for (unsigned int i = 0; i < resIDList.size(); ++i) {
    
    resID = resIDList[i];
    brdIndex = 0;
    status = getBrdIndexByResID(resID, brdIndex);
    if(status != true) {
      CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::diagS2SSetupForTest() - Can't get resource information by resource ID.");
      e.setFormattedMessage(e.getFormat());
      THROW_FORMAT(e);
    }        
    int slotNum    = m_pDPIN96CardImpArrayPtr[brdIndex]->getSlot();
    // cout <<"CSCDPIN96Type::diagS2SSetupForTest brdIndex = "<<brdIndex <<" Slot = "<<slotNum<<endl;
    
    
    
    m_pDPIN96CardImpArrayPtr[brdIndex]->enableComparator(getSignalGroup(sigID));
    // in cal mode, Disable interslot correction so it doesn't interfere with slot cal
    // in verify mode load the S2S Cal corrections
    if (isCalMode)
      m_pDPIN96CardImpArrayPtr[brdIndex]->disableInterslotCorrection();     
    else 
      m_pDPIN96CardImpArrayPtr[brdIndex]->enableInterslotCorrection();
    
    // repeat_step:
    if(!Core::TesterBusIf().isSimMode()) // the code below will generate warning messages in sim. No need to execute this in SIM
      m_pDPIN96CardImpArrayPtr[brdIndex]->loadAcCal();
  }
  
  /////////////////////////////////////
  // levels
  ///////////////////////////////////////
  double vih = 2.4;
  double vil = 0.4;
  double range = 8.0;
  double voh, vol;
  voh = vol = (vih + vil) / 2.0 ;
  
  // Set levels for pin channels 
  setVIL(sigID, range, vil);
  setVIH(sigID, range, vih);
  setVOL(sigID, range, vol);
  setVOH(sigID, range, voh);
  ///////////////////////////////////////    
}

//return false if the cal is invalid. 
bool CSCDPIN96Type::diagS2SCheckCal(csc::SignalID sigID) //per slot
{
  csc::ResID  resID = 0;
  vector<csc::ResID> resIDList;
  int brdIndex = 0;
  VernierCalStruct vernierData;
  DeskewDriveStruct deskewData;
  bool isCalOK=true;
  bool status = true;

  //Get group ID of the signal       
 
  // Get list of resources associated with specified signal ID for 
  // all of qualified sites.
  m_pRsMap->getResources(sigID, true, resIDList);
  for (unsigned int i = 0; i < resIDList.size(); ++i) {

    resID = resIDList[i];
    brdIndex = 0;
    status = getBrdIndexByResID(resID, brdIndex);
    if(status != true) {
      CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::diagS2SCheckCal() - Can't get resource information by resource ID.");
      e.setFormattedMessage(e.getFormat());
      THROW_FORMAT(e);
    }        
    int slotNum    = m_pDPIN96CardImpArrayPtr[brdIndex]->getSlot();
    //cout <<"CSCDPIN96Type::diagS2SCheckCal brdIndex = "<<brdIndex <<" Slot = "<<slotNum<<endl;
    
    
    m_pDPIN96CardImpArrayPtr[brdIndex]->getNvm()->getVernPicoNanoCalData(vernierData);
    m_pDPIN96CardImpArrayPtr[brdIndex]->getNvm()->getDeskewDriveCalData(deskewData);

    bool vbad = !vernierData.isTimeValid();
    bool tbad = !deskewData.drvhs.isTimeValid();
    if(vbad|tbad)
      isCalOK=false;


    if (vbad)
      cout <<"S"<<slotNum<< "  WARNING: Vernier cal timestamp in eeprom is invalid"<<endl;
    if (tbad)
      cout <<"S"<<slotNum<< "  WARNING: Deskew cal timestamp in eeprom is invalid"<<endl;
    if (!vbad && !tbad && vernierData.getTimeDate() > deskewData.drvhs.getTimeDate()){
      isCalOK=false;
      cout <<"S"<<slotNum<< " WARNING: Vernier cal timestamp in eeprom is later than deskew cal timestamp"<<endl;
    }
    if ( m_pDPIN96CardImpArrayPtr[brdIndex]->getNvm()->isAcCalTypeLegacyCommonNode ( ) ){
      isCalOK=false;
      cout <<"S"<<slotNum<< " WARNING: has Legacy Timing -"<<endl;
    }

  }
  return isCalOK;

}


void CSCDPIN96Type::diagS2SSetFset(csc::SignalID sigID, 
				   unsigned int offset,
				   unsigned int fset0,
				   unsigned int fset1,
				   unsigned int fset2,
				   unsigned int fset3)
{
  unsigned int allTgsFormat = ( fset3 << 24 ) |
    ( fset2 << 16 ) | ( fset1 << 8 )| fset0 ;
  setFormat(sigID, offset , allTgsFormat); //per cage
  
}
void CSCDPIN96Type::diagS2SSetTset( csc::SignalID sigID,
				    unsigned int offset,  // AKA timeset number
				    unsigned int t0TimeInPecoSecond,
				    unsigned int t1TimeInPecoSecond,
				    unsigned int t2TimeInPecoSecond,
				    unsigned int t3TimeInPecoSecond )
{

    setTiming(sigID, offset, 0, t0TimeInPecoSecond );
    setTiming(sigID, offset, 1, t1TimeInPecoSecond );
    setTiming(sigID, offset, 2, t2TimeInPecoSecond );
    setTiming(sigID, offset, 3, t3TimeInPecoSecond );
}

void CSCDPIN96Type::diagS2SSetFsetByGrpID(csc::UINT32 grpID, CSCDPIN96CardImp &utImp, 
                                   unsigned int offset,
                                   unsigned int fset0,
                                   unsigned int fset1,
                                   unsigned int fset2,
                                   unsigned int fset3)
{
  unsigned int allTgsFormat = ( fset3 << 24 ) |
    ( fset2 << 16 ) | ( fset1 << 8 )| fset0 ;

  utImp.setFormat(grpID, offset, allTgsFormat); 
}

void CSCDPIN96Type::diagS2SSetTsetByGrpID(csc::UINT32 grpID, CSCDPIN96CardImp &utImp, 
                                          unsigned int offset,
                                          unsigned int t0TimeInPecoSecond,
                                          unsigned int t1TimeInPecoSecond,
                                          unsigned int t2TimeInPecoSecond,
                                          unsigned int t3TimeInPecoSecond)
{

  utImp.setTiming(grpID, offset, 0, t0TimeInPecoSecond);
  utImp.setTiming(grpID, offset, 1, t1TimeInPecoSecond);
  utImp.setTiming(grpID, offset, 2, t2TimeInPecoSecond);
  utImp.setTiming(grpID, offset, 3, t3TimeInPecoSecond);
  
}

void CSCDPIN96Type::diagS2SSetOMNIforParallelStarts(CSCDPIN96CardImp &utImp, csc::SignalID sigID, csc::UINT32 period)
{
  //setPeriod(0, period);
  
  diagS2SSetFset(m_perCageSigID, 0, RT_FMT_DH, RT_FMT_DL, 0x40/*DIS_EDGE*/, 0x40/*DIS_EDGE*/); // TODO: check if this "m_perCageSigID" is really needed
  
  ////////////////////////////////////////////////////////////////////////
  //setTsetAll(period / 4, period / 2);
  ////////////////////////////////////////////////////////////////////////
  unsigned int offset=0;
  unsigned int t0= period/2;
  unsigned int t1= period;
  unsigned int t2=0;
  unsigned int t3=0;
  diagS2SSetTset(m_perCageSigID,offset,t0,t1,t2,t3);
  
	// Do NOT set up Omni URAM:  the slot cal pattern now runs from main vector
	// memory, for compatibility with event-based pattern start, and the URAM
	// instructions are now loaded from DMD_PatternExec.cpp.
  
  ////////////////////////////////////////////////////////////////////////
  //setUtilityTsetFsetTpt(ts, fs, refImp);
  ////////////////////////////////////////////////////////////////////////
  
  unsigned int  fs [] = {RT_FMT_DH, RT_FMT_DL, 0x40/*DIS_EDGE*/, 0x40/*DIS_EDGE*/},
    ts [] = {period /2 , period, 0, 0};   
    if(!Core::TesterBusIf().isSimMode()) // the codes below throws an exception in sim. because the FW rev read has conflicts. 
      unsigned int  uCh =  utImp.connectUtilityChnlToTestPoint(CSCDPIN96CardImp::Util_Ch0, CSCDPIN96CardImp::TestPt0);
    utImp.disableMultiSite();
    csc::UINT32 brdOffset = utImp.getUiBrdOffset();
    csc::UINT32 uiUtilDiagSigMap_0 = dpin96::IC_VPM_SYS_Util_Start +(brdOffset * (dpin96::IC_VPM_SYS_Util_NUM/32));
    diagS2SSetFsetByGrpID(uiUtilDiagSigMap_0,utImp, 0, fs[0], fs[1], fs[2], fs[3]);// SigUtil_0
    diagS2SSetTsetByGrpID(uiUtilDiagSigMap_0,utImp, offset,ts[0],ts[1],ts[2],ts[3]); // SigUtil_0,
    utImp.enableMultiSite();
}

// just return the start, stop, width and the Best Find.
void CSCDPIN96Type::diagS2SSetupAndGetStartStopPt(csc::SignalID sigID, double& startPt, double& stopPt,  int& width, double& bestFind) // per slot
{
  startPt = 60.0e-9;
  stopPt = 220.0e-9;
  width = 100000;
  bestFind = 23e-9;
}

  // setup reference slot get start and stop points.
void CSCDPIN96Type::diagS2SSetupAndGetStartStopPt_Ref(csc::SignalID sigID, double& startPt, double& stopPt, int& width, double& bestFind) // per slot
{

 csc::ResID  resID = 0;
  vector<csc::ResID> resIDList;
  int brdIndex = 0;
  bool status = true;
  bestFind = 23e-9;

  //Get group ID of the signal     
  

  // Get list of resources associated with specified signal ID for 
  // all of qualified sites.
  m_pRsMap->getResources(sigID, true, resIDList);
  for (unsigned int i = 0; i < resIDList.size(); ++i) {

    resID = resIDList[i];
    brdIndex = 0;
    status = getBrdIndexByResID(resID, brdIndex);
    if(status != true) {
      CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::diagS2SSetupAndGetStartStopPt_Ref() - Can't get resource information by resource ID.");
      e.setFormattedMessage(e.getFormat());
      THROW_FORMAT(e);
    }        
    int slotNum    = m_pDPIN96CardImpArrayPtr[brdIndex]->getSlot();
    csc::UINT32 periodInPs=20000;
    diagS2SSetOMNIforParallelStarts(*m_pDPIN96CardImpArrayPtr[brdIndex], sigID, periodInPs);

    DeskewDriveStruct drv;
    double found, cals = 0;
    const double
        bestSum = 25e-9 + bestFind,
        approxSpread = 7e-9;
    const int testId = 2000;   

   OneTimingEdgeTypeAcCalValues
          &dh = m_pDPIN96CardImpArrayPtr[brdIndex]->getNvm()->getDeskewDriveHCalData(drv).drvhs.getDrvH().calValues,
          &dl = m_pDPIN96CardImpArrayPtr[brdIndex]->getNvm()->getDeskewDriveLCalData(drv).drvls.getDrvL().calValues;

      for (int j = 0; j < NUM_CH_D96; ++j)
      {
          cals += std::accumulate(dh[j], &dh[j][NUM_TIMING_EDGES], 0);
          cals += std::accumulate(dl[j], &dl[j][NUM_TIMING_EDGES], 0);
      }
        cals *= 1e-12 / (2 * NUM_CH_D96 * NUM_TIMING_EDGES);

        startPt = bestSum - cals - approxSpread;
        stopPt = bestSum - cals + approxSpread;
        width = 10000;     
  }
}

void CSCDPIN96Type::diagS2SSetupFinal_ref(csc::SignalID sigID) // per slot
{

  csc::ResID  resID = 0;
  vector<csc::ResID> resIDList;
  int brdIndex = 0;
  bool status = true;
  
  //Get group ID of the signal     
  
  // Get list of resources associated with specified signal ID for 
  // all of qualified sites.
  m_pRsMap->getResources(sigID, true, resIDList);
  for (unsigned int i = 0; i < resIDList.size(); ++i) {
    
    resID = resIDList[i];
    brdIndex = 0;
    status = getBrdIndexByResID(resID, brdIndex);
    if(status != true) {
      CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::diagS2SSetupFinal_ref() - Can't get resource information by resource ID.");
      e.setFormattedMessage(e.getFormat());
      THROW_FORMAT(e);
    }        
    int slotNum    = m_pDPIN96CardImpArrayPtr[brdIndex]->getSlot();
    // cout <<"CSCDPIN96Type::diagS2SSetupFinal_ref() brdIndex = "<<brdIndex <<" Slot = "<<slotNum<<endl;

    csc::UINT32 periodInPs=200000;
    if( m_pDPIN96CardImpArrayPtr[brdIndex]  != 0) {
      diagS2SSetOMNIforParallelStarts(*m_pDPIN96CardImpArrayPtr[brdIndex], sigID, periodInPs);
    }
  }

}

void CSCDPIN96Type::diagS2SSetEdgeStartTime(csc::SignalID sigID, unsigned int offset, unsigned int width)
{
  diagS2SSetTset(sigID,0, offset, offset + width, 0, 0); // The old codes calls for all slots. I don't think it is needed.
}

void CSCDPIN96Type::diagS2SConnectToTrigger(UINT32 uiTrigNo)
{
   if(!Core::TesterBusIf().isSimMode()) // Only execute this in none SIM mode.
    {
      vector<int>::const_iterator index;
      /* Connect trigger to the backplane. */

      /* All DPIN96 boards: Arm trigger. */
      for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index)
        {
          ((CSCDPIN96CardImp*)m_pDPIN96CardImpArrayPtr[*index])->armTrigger(uiTrigNo);
        }
      
      UINT32 dummyData, timeout/*, member*/;
      //read once per dpin
      //member = 0 ;
      for (index = m_pVecUsedCardIndex->begin(); index != m_pVecUsedCardIndex->end(); ++index)
        {
          timeout = 0  ;
          do {
            ((CSCDPIN96CardImp*)m_pDPIN96CardImpArrayPtr[*index])->readPageDPIN96Reg( dpin96::Page_IC_0, A_IC_SRDS_BSY, dummyData );
            timeout++ ;
          }
          while ( ( dummyData & 0x1 ) && ( timeout < 5 ) ) ;
        }
    }
}

void CSCDPIN96Type::diagS2SDisconnectFromTrigger()
{
	UINT32 dummyData, timeout, member ;
  
  if(!Core::TesterBusIf().isSimMode()) // Only execute this in none SIM mode.
    {
      //block until arm clears for at least one board, assuming all got the trigger at the same time
			// TODO:  Characterize the minimum delay required for stable operation.
			// 12000 works today, but I don't know how much margin there is.
      unsigned const MAX_TIMEOUT = 12000;
      timeout = 0  ;
      do { 
        (*(m_arrDPIN96MasterCard.begin()))->readDPIN96RegLow( A_BI_TRG_ARM, dummyData );
        timeout++ ; 
        // SPR 152776:  A long timeout is needed here, because pattern start
        // is now synchronized to the moon counter, and the system moon period
        // can be up to 10 microseconds.
      } while ( ( dummyData & 0x40 ) && ( timeout < MAX_TIMEOUT ) ) ;  //bit d6 is 'or' of all arm bits
      
      if ( timeout > (MAX_TIMEOUT-1) ) {
        CSCErrorHardwareFailureException e("DPIN96Type::diagS2SDisconnectFromTrigger() - Burst not executed due to lost start trigger.");
        e.setFormattedMessage(e.getFormat(), "DPIN96Type::diagS2SDisconnectFromTrigger() - Burst not executed due to lost start trigger.");
        THROW_FORMAT(e);
      }
    }
}

void CSCDPIN96Type::diagS2SSetupForPatternStart(csc::SignalID sigID, unsigned int startAddress) // per cage
{  
  vector<int>::const_iterator index;
  
  for( index = m_pVecUsedCardIndex->begin(); index !=m_pVecUsedCardIndex->end(); index++ ){
    if( m_pDPIN96CardImpArrayPtr[*index] ) {
      CSCKalosRT* klosRT  = m_pDPIN96CardImpArrayPtr[*index]->getKalosRT( );
      klosRT->setInstrumentInfo ( klosRT->getInstrumentInfo ( ) );
      klosRT->w_rt_pg_precondition_for_pat_burst(OMNI, startAddress, 
                                               RT_RST_PG | RT_RST_FP);
    }
  } 
  const unsigned int c_omniPatterStartTriggerNumber = 0;
  diagS2SConnectToTrigger( c_omniPatterStartTriggerNumber );
}

void CSCDPIN96Type::diagS2SPostPatternStart() // per cage
{
  diagS2SDisconnectFromTrigger();
}

void CSCDPIN96Type::diagS2SSetupForPatternStop() 
{
  const unsigned int c_omniPatterStopTriggerNumber  = 2;
  diagS2SConnectToTrigger( c_omniPatterStopTriggerNumber );
}

void CSCDPIN96Type::diagS2SPostPatternStop() 
{
  diagS2SDisconnectFromTrigger();
}

// Save the calibration value for this slot. Also get the temperature and save that as well.
void CSCDPIN96Type::diagS2SSaveCal(csc::SignalID sigID, float val, float calTemperatures[]) // per slot
{
  csc::ResID  resID = 0;
  vector<csc::ResID> resIDList;
  int brdIndex = 0;
  VernierCalStruct vernierData;
  DeskewDriveStruct deskewData;
  bool status = true;
  double temperature;
  char hostName[20];

  // Get system host name
  string host = CSCHostInfo::getHostName();
  strncpy(hostName, host.c_str(), 20);
  if(host.length() >= 20) {
    hostName[19] = '\0';
  }

  //Get group ID of the signal       
 
  // Get list of resources associated with specified signal ID for 
  // all of qualified sites.
  m_pRsMap->getResources(sigID, true, resIDList);
  for (unsigned int i = 0; i < resIDList.size(); ++i) {

    resID = resIDList[i];
    brdIndex = 0;
    status = getBrdIndexByResID(resID, brdIndex);
    if(status != true) {
      CSCErrorServicesInvalidResInfoException e("CSCDPIN96Type::diagS2SsaveCal() - Can't get resource information by resource ID.");
      e.setFormattedMessage(e.getFormat());
      THROW_FORMAT(e);
    }        
    int slotNum    = m_pDPIN96CardImpArrayPtr[brdIndex]->getSlot();
    // cout <<"CSCDPIN96Type::diagS2SsaveCal brdIndex = "<<brdIndex <<" Slot = "<<slotNum<<endl;

    Slot2SlotCalStruct slotCalEepromData;
    m_pDPIN96CardImpArrayPtr[brdIndex]->getNvm()->initSlot2SlotCalData(slotCalEepromData);
    //float calTemperatures[4];
       // Record  on-board temperature sensors
      // do not overwrite sensor 0, eeprom location is actually used by vernier tempe. correction and content is really
      // Venus temp sensor for channels 6/7 OC 11/11/08
      calTemperatures[0] = slotCalEepromData.getTemp()[0];
      int numAvgs = 10;
      for (int sensor = 1 ; sensor < 4 ; sensor++) { //start from second sensor, see above comment
        CSC::Services::DPIN96::DPIN96TempSensors(m_pDPIN96CardImpArrayPtr[brdIndex]).readPCBSensor(sensor, numAvgs, temperature);
        calTemperatures[sensor] = temperature;
        // sprintf(buf, "Temperature sensor%1d = %2.2f ", sensor, temperature);
        //cout <<buf<<endl;
      }

      time_t calTime;
      time(&calTime);

   (m_pDPIN96CardImpArrayPtr[brdIndex]->getNvm())->setInterSlotCal(val);
   (m_pDPIN96CardImpArrayPtr[brdIndex]->getNvm())->setInterSlotCalValidState(true);

   slotCalEepromData.setVersion(2);
   slotCalEepromData.setTimeDate(calTime);
   slotCalEepromData.setTimeValid(true);
   slotCalEepromData.setSystemID(hostName);
   slotCalEepromData.setCalSlot(slotNum);
   slotCalEepromData.setSlot2SlotCalValue(val);
   slotCalEepromData.setSlot2SlotFlag(true);
   slotCalEepromData.setTemp(calTemperatures);

   if(Core::TesterBusIf().isSimMode()) //  No need to execute this in SIM
     continue;
      
   m_pDPIN96CardImpArrayPtr[brdIndex]->getNvm()->setSlot2SlotCalData(slotCalEepromData); // xfer from local struct to nvm's struct
   //if ( acCalTypeLegacy == true ) dpin96Card->getNvm()->setAcCalTypeLegacyCommonNode() ;
   m_pDPIN96CardImpArrayPtr[brdIndex]->getNvm()->saveAcCalibrationData(); // write cal data to nvm
   
  }
}

void CSCDPIN96Type::diagS2SCleanUp(csc::SignalID sigID)
{
  // Don't have anything yet to cleanup. 
}

//-----------------------------------------------------------------------------
// end of Timing Cal slot 2 slot.
//-----------------------------------------------------------------------------
