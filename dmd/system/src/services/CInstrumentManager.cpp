#include <memory>
#include <sstream>
#include <ctype.h>
#include <algorithm>
#include <iostream>
#include <set>

#include <vector>
#include <map>
#include "DPIN96Type.h"
#include "CSCFirmwareRevision.h"
#include <string>
#include "BpmSetupInterface.h"
#include "CSCMultiWaveType.h"
#include "CSCHDVIType.h"
#include "CSCRM_ResMap.h"  
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class
#include "CSCEnv.h"

#include "testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "testerbus/manager/ThreadInfo.h"
#include "XDB/DMD/derived/registers/DPIN96.h"

using namespace csc;                     
using namespace std;
using CSC::Services::Dibu::DIBUType;
using CSC::Services::BpmSetupInterface;
using namespace CSC::DMD;
using namespace CSC::Services;
using namespace LTXC::DMD_DPIN96::DMD::DPIN96_BI;

CSCInstrumentManager::CSCInstrumentManager()
{
    int i;

    // init the instrument type array.
    for( i=csc::keInstrumentType_First; i < csc::keInstrumentType_NumberOfInstruments; i++ ){
        m_arrInstType[i] = 0;
        m_pluginMap[i] = 0;
    }
    m_pRsMap = 0;
    m_uiPGMasterType = csc::keInstrumentType_Unknown;
    m_uiPatFileMinVer = 0;
    m_pPGMasterCardImp = 0;
    m_matchLoops.clear();
    m_matchCaptureMode = NEVER_CAPTURE;
    m_scanConfigMapLoaded = true;
    memset(m_arrBpmIfs, 0, sizeof(m_arrBpmIfs));
    m_savedComparatorStatusMap.clear();
    m_dcmCaptureSet = false;
    m_DPIN96ExtendedDSP = true;
}

CSCInstrumentManager::~CSCInstrumentManager()
{ 
    m_matchLoops.clear();
    m_savedComparatorStatusMap.clear();

    for (int i = keInstrumentType_First; i <= keInstrumentType_Last; ++i)
    {
        if (m_pluginMap[i])
            delete m_pluginMap[i];
    }
}


CSCInstrumentManager *CSCInstrumentManager::getIMInstance()
{
    static CSCInstrumentManager IMObject;
    return &IMObject;
}

void CSCInstrumentManager::registerPlugin(CSCInstrumentPlugin *plugin)
{
	csc::teInstrumentType typeId = plugin->getTypeId();
	m_pluginMap[typeId] = plugin;
}

void CSCInstrumentManager::initResourceMap(CSCRM_ServicesResMapInterface *pSrvRsMapInterface,
                                            std::vector<csc::UINT32>  &failSlotVec,
                                            std::vector<csc::UINT32> &failInstVec)
    
{
    m_pSrvRsMapInterface = pSrvRsMapInterface;
    m_pRsMap             = pSrvRsMapInterface->getResMapInterface();

    // init array
    clearInstrumentTypeArr();
    
    // device layer enumerates inst boards and instantiates device driver to each board
    CSCTHConfigMap *pTHConfig(CSCTHConfigMap::getInstance());
    if( pTHConfig == 0 ){
        CSCErrorServicesHardwareNoFoundException e("Not Found Device Driver" );
        e.setFormattedMessage(e.getFormat(),"Not Found Device Driver" );
        THROW_FORMAT(e); 
    }

    // retrieve InstrumentList from TesterBus (sim and real)
    // assuming TesterBusIf::probeBus() completed
    testHeadConfigValidation(failSlotVec, failInstVec);
    LTXC::Core::InstrumentInfo const * instInfo;
    
    // create object for each instrument type
    // and set inst type pointer in the Res Map    
    std::set<csc::teInstrumentType> jobInstrumentType;
    std::set<csc::teInstrumentType>::iterator jobTypeIter;
    m_pRsMap->getJobInstrumentTypes( jobInstrumentType );
    for( jobTypeIter =  jobInstrumentType.begin();
         jobTypeIter != jobInstrumentType.end();
         ++jobTypeIter ){

        switch( *jobTypeIter ){

        case csc::keInstrumentType_DPS16:
            if( !m_arrInstType[*jobTypeIter] ) {            
	      // create DPS16
	      CSCInstrumentType* pInstType = 0;
	      pInstType = new CSCDPS16Type(m_pRsMap);
	      m_pSrvRsMapInterface->setInstrumentTypePtr( *jobTypeIter, pInstType );
	      m_arrInstType[*jobTypeIter]  = pInstType;
            }
            break;

        case csc::keInstrumentType_DPin96:
            if( !m_arrInstType[*jobTypeIter] ) {                       
                  // create DPIN 96
	         CSCInstrumentType* pInstType = 0;
		 pInstType = new CSCDPIN96Type(m_pRsMap);
		 m_pSrvRsMapInterface->setInstrumentTypePtr( *jobTypeIter, pInstType );
		 m_arrInstType[*jobTypeIter] = pInstType;
              }
             break;

        case csc::keInstrumentType_VIS16:
               if( !m_arrInstType[*jobTypeIter] )
               {
		 // create VIS16
		 CSCInstrumentType* pInstType = 0;
		 pInstType = m_pluginMap[*jobTypeIter]->getTypeObject(m_pRsMap);
		 m_pSrvRsMapInterface->setInstrumentTypePtr( *jobTypeIter, pInstType );
		 m_arrInstType[*jobTypeIter] = pInstType;
               }
               break;

		case csc::keInstrumentType_MULTI_WAVE:
               if( !m_arrInstType[*jobTypeIter] )
               {
                  // create MULTI_WAVE
                  CSCInstrumentType* pInstType = 0;
		  pInstType = new CSCMultiWaveType(m_pRsMap);
		  m_pSrvRsMapInterface->setInstrumentTypePtr( *jobTypeIter, pInstType );
		  m_arrInstType[*jobTypeIter] = pInstType;
               }
               break;

        case csc::keInstrumentType_DIBU:
            if (!m_arrInstType[*jobTypeIter]) { // no InstType yet...
                // create DIBU
                CSCInstrumentType* pInstType = 0;
                pInstType = new DIBUType(m_pRsMap);
                m_pSrvRsMapInterface->setInstrumentTypePtr( *jobTypeIter, pInstType );
                m_arrInstType[*jobTypeIter]  = pInstType;
            }
            break;     

        case csc::keInstrumentType_HDVI:
            if( !m_arrInstType[*jobTypeIter] ) {                       
                // create HDVI 
                CSCInstrumentType* pInstType = 0;
                pInstType = new CSCHDVIType(m_pRsMap);
                m_pSrvRsMapInterface->setInstrumentTypePtr( *jobTypeIter, pInstType );
                m_arrInstType[*jobTypeIter] = pInstType;
            }
            break;

        case csc::keInstrumentType_THMB:
            break;

        default:
            CSCErrorServicesUnkownInstrumentType e("CSCInstrumentManager:: initResourceMap");
            e.setFormattedMessage(e.getFormat(),"unkownInstrumentType");
            THROW_FORMAT(e);       
            break;
        }		
    }
  
	// enumerate each resource
	// get each instrument driver to attach instrument service
	for(int i(0), numRs(m_pRsMap->getResourceCount()); i < numRs; ++i) {
        CSCRM_ResourceInfo *pRsInfo= m_pRsMap->getResourceInfo( (csc::UINT32)i ); 
        if (!pRsInfo) {
            break;
        }
        int slotNum    =  pRsInfo->getSlot();

        instInfo = pTHConfig->getSlotConfig(slotNum).get_m_instInfoPtr();
        if( instInfo == 0 ){
            char tempBuff[64];
            sprintf(tempBuff,"Device Driver not found Slot%d \n", slotNum);
            CSCErrorServicesHardwareNoFoundException e(tempBuff );
            e.setFormattedMessage(e.getFormat(), tempBuff);
            THROW_FORMAT(e)                       
        }
        pTHConfig->setSlotActive(slotNum, true);
        pRsInfo->setInstrumentInfo( instInfo );

		csc::teInstrumentType itype(pRsInfo->getInstrumentType());
		if (m_arrInstType[itype]) {
#ifdef IS_DEBUG
      std::cout << "CSCInstrumentManager::initResourceMap s"<<slotNum<<std::endl;
#endif
			m_arrInstType[itype]->enrollDriver(slotNum, instInfo);
    }
		else {
            CSCErrorServicesUnkownInstrumentType e;
            e.setFormattedMessage(e.getFormat(), " ");
            THROW_FORMAT(e);       
        }
    }

    // RT: caller needs to call loadResource seperately in order to
    // make unit test work also because generateTable needs to be
    // called after initResourceMap and then loadResource
    
    //loadResource();      
 
}

bool CSCInstrumentManager::isTesterAvailable()
{
    CSCTesterMode *testMode = CSCTesterMode::getInstance();

    if (testMode->getTesterMode() == csc::keOnline){
        return true;
    }
    else {
        return false;
    }
}


// this is for system init to initialize the instruments. It will set the m_arrInstType[]. 
void CSCInstrumentManager::initIM()
{
    // device layer enumerates Tester and instantiates device driver to each board
    CSCTHConfigMap *pTHConfig(CSCTHConfigMap::getInstance());
    if( pTHConfig == 0 ){
        CSCErrorServicesHardwareNoFoundException e("Not Found Device Driver" );
        THROW_FORMAT(e);
    }

    // return vector of actual tester config
    const CSCTHConfigMap::SlotConfigTable &slotConfigMaps(pTHConfig->getConfigTable());
    if( slotConfigMaps.empty()){
        CSCErrorServicesHardwareNoFoundException e("Test Head is empty" );
        THROW_FORMAT(e);
    }
    clearInstrumentTypeArr();

    for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
        const CSCTHConfigMap::SlotConfigMap &entry(itr->second);
        csc::teInstrumentType itype(entry.get_m_instrumentType());
        int slotNum = entry.get_m_slot();
#ifdef IS_DEBUG
        std::cout << "CSCInstrumentManager::initIM instrumentType= " << itype << ", slot= " << slotNum << std::endl;
#endif
        if (!m_arrInstType[itype]) {
            switch (itype) {
            case csc::keInstrumentType_DPS16:  m_arrInstType[itype] = new CSCDPS16Type(NULL);  break;
            case csc::keInstrumentType_DPin96: m_arrInstType[itype] = new CSCDPIN96Type(NULL); break;
            case csc::keInstrumentType_VIS16:  m_arrInstType[itype] = m_pluginMap[itype]->getTypeObject(NULL);  break;
            case csc::keInstrumentType_DIBU:   m_arrInstType[itype] = new DIBUType(NULL);      break;
            case csc::keInstrumentType_MULTI_WAVE: m_arrInstType[itype] = new CSCMultiWaveType(NULL); break;
            case csc::keInstrumentType_HDVI:   m_arrInstType[itype] = new CSCHDVIType(NULL);   break;
            default: break;
            }
        }

        if (m_arrInstType[itype]) {
          m_arrInstType[itype]->enrollDriver(slotNum, entry.get_m_instInfoPtr());
          if (itype == csc::keInstrumentType_DPin96 && 
              !(((CSCDPIN96Type*) m_arrInstType[itype])->checkFPGAVersionForExtendedDSP(slotNum))) {
            setDPIN96ExtendedDSPStatus(false);
          }
        }
    }

	std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
	if (!testerType.compare("DMD")) // call only on DMD tester
		setUpBackPlaneType();
}

void CSCInstrumentManager::setUpBackPlaneType ( )
{
    
    string dibuPresent = CSCEnv::getInstance()->getEnv("DibuPresent"); 
    if (dibuPresent == "no") {  // if DIBU is not present, skip the following setup
        std::string warng_str = "Warning:: DIBU and BPM will not be supported in current mode.\n";
        CSCOutputImpl *msg = CSCOutputImpl::getInstance();
        msg->output(csc::Warning_T,  warng_str.c_str());	          
        return;
    }  
    // If it is Star BPM then store this information in THConfig
    // SPR137877:  Unison does not support Star backplane -- Star-specific code deleted.
    // If THMB is present then store this information in THConfig
    if (CSC::Services::Dibu::DIBUType::isThmbPresent()) {
        CSCTHConfigMap::getInstance()->setThmbPresent(true);
    }
}



void CSCInstrumentManager::loadResource( int lastLoaded)
        
{

    bool status = true;
    int rsCount = 0;
    int i       = 0;
    
    rsCount = m_pRsMap->getResourceCount();  

    for( i=0; i < rsCount; ++i ) {
      
      // currently, it is in the ResourceMap code. It will be there later.
      CSCRM_ResourceInfo *pRsInfo= m_pRsMap->getResourceInfo( i ); 
      if (!pRsInfo) {
	break;
      }
      int slotNum    = pRsInfo->getSlot();
      
      teInstrumentType  insType     =  pRsInfo->getInstrumentType();
      CSCRM_SigSiteMap *pSigSiteMap =  pRsInfo->getTables();
      CSCRM_ScanChainMap *pScanChainMap =  pRsInfo->getScanChainTable();
      
      switch( insType ){
      case csc::keInstrumentType_DPS16:
      case csc::keInstrumentType_DPin96:
      case csc::keInstrumentType_VIS16:
      case csc::keInstrumentType_MULTI_WAVE: 
      case csc::keInstrumentType_DIBU:
      case csc::keInstrumentType_HDVI: {
		if (m_arrInstType[insType]) 
		{
			status = m_arrInstType[insType]->loadResource(slotNum, pSigSiteMap);
			if (status)
			{
			    status = loadScanConfigMap(true, pRsInfo->getID(), pScanChainMap, m_pRsMap->getScanMode());
                            if ( ( status ) && ( m_scanConfigMapLoaded ) ) {
                                m_arrInstType[insType]->setLastLoadedScanSetup( lastLoaded );
                            }
			}
			else if ( ! m_arrInstType[insType]->isResourceInActiveSegment( pRsInfo->getID() ) ) {
			    status = true;
			}
			    
		}
		break;
      }
	
      case csc::keInstrumentType_THMB:
		break;
      default:
	//CSCUnkownInstrumentType e;
	//e.setFormattedMessage(e.getFormat(), " ");
	//THROW_FORMAT(e);       
		break;
      }
      
      if( status == false ) {
	
	char tempBuff[128];
	sprintf(tempBuff,"Invalid Load Resource Map, Slot=%d  %s\n", slotNum, 
		csc::getInstrumentName(insType));
	CSCErrorServicesInvalidLoadResMapException eRes(tempBuff);
	eRes.setFormattedMessage(eRes.getFormat(), tempBuff);
	THROW_FORMAT(eRes);
      }
    } // for
    
    checkAndCreateMasterDibuInstrument ( );
}

void CSCInstrumentManager::updateResource( const map<ResID, std::set<SignalID> > &mapResSigID )
{
    map<ResID, set<SignalID> >::const_iterator  mapIter;
    for( mapIter =   mapResSigID.begin();
         mapIter !=  mapResSigID.end();
         ++mapIter ) {

        CSCRM_ResourceInfo *pRsInfo   = m_pRsMap->getResourceInfoByID( mapIter->first ); 
        CSCRM_SigSiteMap *pSigSiteMap = pRsInfo->getTables();

        InstrumentTypeID   insType = pRsInfo->getInstrumentType();
        UINT32                slot = pRsInfo->getSlot();

        const set<SignalID> &sigIds = mapIter->second;
        set<SignalID>::const_iterator pos;
        for ( pos = sigIds.begin(); pos != sigIds.end(); ++pos) {
            UINT32  grpID = getSignalGroup ( *pos );

            switch( insType ){
            case csc::keInstrumentType_DPS16:
            case csc::keInstrumentType_DPin96:
            case csc::keInstrumentType_VIS16:
            case csc::keInstrumentType_MULTI_WAVE: 
            case csc::keInstrumentType_DIBU:
            case csc::keInstrumentType_HDVI:
                if (m_arrInstType[insType]) {

					m_arrInstType[insType]->updateHWPinGrp(slot, grpID, pSigSiteMap);
                    // error handling ??
                }
                break;
            default:
                // unsupported instrument throw exception ??
                break; 
            }
        }
    }
}

void CSCInstrumentManager::detachedInstrumentManager()
        
{

    unsigned int i =0;
    csc::UINT32  rsCount         = 0;
    csc::UINT32  instTypeCount   = 0;
    if (m_pRsMap == 0) {
        return;
    }
    rsCount = m_pRsMap->getResourceCount();  
    // reset device pointer in ResMap
    for( i=0; i < rsCount; ++i ) {
         CSCRM_ResourceInfo *pRsInfo= m_pRsMap->getResourceInfo( (csc::UINT32)i ); 
         pRsInfo->setInstrumentInfo( 0 );
//         teInstrumentType  insType=  pRsInfo->getInstrumentType();
    }

    instTypeCount = m_pRsMap->getInstrumentTypeCount();
    // reset instrument type pointer in ResMap
    for( i=0; i < instTypeCount; ++i ) {
         CSCRM_InstrumentTypeInfo *pInsTypeInfo=m_pRsMap->getInstrumentTypeInfo( i ); 
         m_pSrvRsMapInterface->setInstrumentTypePtr( pInsTypeInfo->getType(), 0 );                                                    
    }
    clearInstrumentTypeArr();
}

void 
CSCInstrumentManager::getArrayOfInstTypePtr(CSCInstrumentType **&ppInstType, int &size)
{
    size       = csc::keInstrumentType_NumberOfInstruments;
    ppInstType = m_arrInstType;
}


CSCInstrumentType *
CSCInstrumentManager::getInstrumentTypePtr(csc::teInstrumentType instType )
{
    assert ( instType > keInstrumentType_Unknown && instType <= keInstrumentType_Last );
    return m_arrInstType[ instType ];
}


void CSCInstrumentManager::setQualifySite(int siteCount,  csc::UINT32 *qualifiedSiteBits)
        
{

    if( siteCount <= 0 ){
        CSCErrorServicesInvalidQualifySiteCnt e("CSCInstrumentManager::setQualifySite  siteCount is invalid");
        e.setFormattedMessage(e.getFormat(), siteCount);
        THROW_FORMAT(e);    
    }

    int i=0;
    for( i= keInstrumentType_First; i <= keInstrumentType_Last; ++i ){
         if( m_arrInstType[i] ){
             if( m_arrInstType[i]->setQualifySite(siteCount,qualifiedSiteBits) == false ){
                CSCErrorHardwareFailureException e("CSCInstrumentManager::setQualifySite ");
                e.setFormattedMessage(e.getFormat(), " ");
                THROW_FORMAT(e); 
             }
         }
     }

    csc::UINT32 uiBuff           = 0x00;
    csc::UINT32 uiTargetBuff     = 0x00;
    const csc::UINT32 uiBuffMask = 0x01;
    const csc::UINT32 length32Bit= 32 ;


    for( i=0; i < siteCount; i++ ){
#ifdef IS_DEBUG
        csc::Site uiSite = (csc::Site) i;
#endif
        if( i % length32Bit == 0 ) {        
            UINT32  offset = i / length32Bit;
            uiBuff         =  qualifiedSiteBits[offset];
        }
        uiTargetBuff = uiBuff& uiBuffMask;
        
        if( uiTargetBuff ){
#ifdef IS_DEBUG
            cout << "uiSite= " << uiSite << " value= " << "true" << endl;
#endif
            m_pRsMap->setQualifiedSite(i, true );

        }else {
#ifdef IS_DEBUG
            cout << "uiSite= " << uiSite << " value= " << "false" << endl;
#endif
            m_pRsMap->setQualifiedSite(i, false );
        }
        uiBuff = uiBuff >> 1;


    }

    /*debug purpose */
#ifdef IS_DEBUG
    std::vector<csc::Site> *pSiteVec= m_pRsMap->getQualifiedSites();
    std::vector<csc::Site>::iterator siteIter;
    for(siteIter = pSiteVec->begin();
        siteIter != pSiteVec->end();
        ++siteIter ){
        cout << "site= " << (*siteIter) <<  endl;
    }
#endif
}

void CSCInstrumentManager::updateQualifySite(CSCInstrumentType *instr, int siteCount, int wordOffset, int wordCount,  csc::UINT32 *qualifiedSiteBits)
{
    if (siteCount <= 0) {
        CSCErrorServicesInvalidQualifySiteCnt e("CSCInstrumentManager::updateQualifySite  siteCount is invalid");
        e.setFormattedMessage(e.getFormat(), siteCount);
        THROW_FORMAT(e);    
    }
    if ((wordOffset < 0) || (wordOffset >= (KMAXSYSTEMSITES / 32))) {
        CSCErrorServicesInvalidQualifySiteCnt e("CSCInstrumentManager::updateQualifySite  wordOffset is invalid");
        e.setFormattedMessage(e.getFormat(), wordOffset);
        THROW_FORMAT(e);    
    }
    if ((wordCount <= 0) || (wordCount > (KMAXSYSTEMSITES / 32))) {
        CSCErrorServicesInvalidQualifySiteCnt e("CSCInstrumentManager::updateQualifySite  wordCount is invalid");
        e.setFormattedMessage(e.getFormat(), wordCount);
        THROW_FORMAT(e);    
    }

// cout << "updateQualifySite(" << siteCount << ", " << wordOffset << ", " << wordCount << ", [" << qualifiedSiteBits[0] << ", " << qualifiedSiteBits[1] << "])" << endl;
    int ii=0;
    if (instr != NULL) {
        if (instr->updateQualifySite(siteCount,wordOffset,wordCount,qualifiedSiteBits) == false ) {
                    CSCErrorHardwareFailureException e("CSCInstrumentManager::updateQualifySite ");
                    e.setFormattedMessage(e.getFormat(), " ");
                    THROW_FORMAT(e); 
        }
    }
    else {
        for( ii= keInstrumentType_First; ii <= keInstrumentType_Last; ++ii ){
             if( m_arrInstType[ii] ){
                 if( m_arrInstType[ii]->updateQualifySite(siteCount,wordOffset,wordCount,qualifiedSiteBits) == false ) {
                    CSCErrorHardwareFailureException e("CSCInstrumentManager::updateQualifySite ");
                    e.setFormattedMessage(e.getFormat(), " ");
                    THROW_FORMAT(e); 
                 }
             }
         }
     }

    const csc::UINT32 length32Bit= 32 ;

    int end = wordOffset + wordCount;

    for (ii = wordOffset; ii < end; ii++ ) {
       int start = ii * length32Bit;
       for (int sb = 0; sb < length32Bit; sb++) {
           int site = start + sb;
           if (site < siteCount)
               m_pRsMap -> setQualifiedSite(site, (qualifiedSiteBits[ii] & (1 << sb)) ? true : false);
       }
    }
}

void CSCInstrumentManager::startSequencer()
     
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ){
        m_arrInstType[csc::keInstrumentType_DPin96]->startSequencer();
    }
}

void CSCInstrumentManager::stopSequencer()
     
{
    if (m_arrInstType[csc::keInstrumentType_DPin96])
    {
        m_arrInstType[csc::keInstrumentType_DPin96]->stopSequencer();
    }   
}

void CSCInstrumentManager::getSeqRunStatus(bool &runStatus)
    
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ){
        m_arrInstType[csc::keInstrumentType_DPin96]->getSeqRunStatus(runStatus);
    }   
    //  this should be replaced with getMasterType()->getSeqRunStatus(runStatus);
}


void CSCInstrumentManager::resume()

{
	if(  m_arrInstType[csc::keInstrumentType_DPin96] ){
        m_arrInstType[csc::keInstrumentType_DPin96]->resume();
    }  

}


void CSCInstrumentManager::setSeqStartAddress( csc::VecMemAddr startAddr, 
					       CSCPT_SeqBuf* pBuf, 
					       csc::VecMemAddr uiScanPtr, 
					       csc::UINT32 uiScanOffs, 
					       bool bChangeStartAddr,
					       std::vector<csc::UINT32>& vecJTC, 
					       std::vector<csc::VecMemAddr> &vecAddr,
					       csc::VecMemAddr uiCapStorePtr )
{
  int i = 0;
  for (i = keInstrumentType_First; i <= keInstrumentType_Last; ++i)
    {
      if ( m_arrInstType[i] && m_arrInstType[i]->isFuncTestAvailable()){
	// these two functions are atomic operations
	m_arrInstType[i]->setJTC(vecJTC, vecAddr);
	m_arrInstType[i]->setSeqStartAddress(startAddr, 
					     pBuf, 
					     uiScanPtr, 
					     uiScanOffs, 
					     m_uiPatFileMinVer, 
					     bChangeStartAddr,
					     uiCapStorePtr );
      }      
    }
}


void CSCInstrumentManager::flush_now_capture_store_cache()
{
  if (m_arrInstType[csc::keInstrumentType_DPin96]){
    m_arrInstType[csc::keInstrumentType_DPin96]->flush_now_capture_store_cache();    
    }
}


void CSCInstrumentManager::initInstruments()
{
	// Register simulator handled by the associated TesterBus registerBus object
	//   in /vobs/idrivers/config/system/dmd_system or phx_systemAdapterD

    for(int i= keInstrumentType_First; i <= keInstrumentType_Last; ++i) {
        if (m_arrInstType[i]) {
            m_arrInstType[i]->initInstruments();
        }
    }
    /*if( isTesterAvailable()== false ){
        cout << "system operating in offline mode " << endl;
    } else {
        cout << "system operating in online mode " << endl;
    }*/

    setBoardInfoToTHConfig();

}

void CSCInstrumentManager::sot()
{
    int i;

    for( i= keInstrumentType_First; i <= keInstrumentType_Last; ++i ){
        if (m_arrInstType[i]) {
            m_arrInstType[i]->sot();
        }
    }
}

void CSCInstrumentManager::eot()
{
    int i;
    for( i= keInstrumentType_First; i <= keInstrumentType_Last; ++i ){
        if (m_arrInstType[i]) {
            m_arrInstType[i]->eot();
        }
    }
}


void CSCInstrumentManager::unload()
{
    int i;

    stopSequencer();  // CR 68682 - force the sequencer to stop no matter it is running or not
    std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if (!testerType.compare("DMD")) // call only on DMD tester
      unsetBPM();

    for( i= keInstrumentType_First; i <= keInstrumentType_Last; ++i ){
        if (m_arrInstType[i]) {
            m_arrInstType[i]->unload();
        }
    }
	if(m_pPGMasterCardImp)
    {
		((CSCDPIN96CardImp*) m_pPGMasterCardImp)->writePageDPIN96Reg(dpin96::Page_Omni_All,A_BI_TRG_BKPL,0x200);
		((CSCDPIN96CardImp*) m_pPGMasterCardImp)->writePageDPIN96Reg(dpin96::Page_Omni_All,A_BI_TRG_BKPL,0x220);
    }
	m_pPGMasterCardImp = 0;

}

//*********************************************************************************************************
// Disable the tri-state on all the trigger lines. The first DPIN96 on the system will be the host of the
// trigger bus.
// This rotine is called only when the caller is running under DMD system with the bus backplane.
//*********************************************************************************************************
void CSCInstrumentManager::disableTrigTriState()
{
	LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
	LTXC::Core::Register &reg(hwc.getRegister());

	// Find the first DPIN96 on the tester
	LTXC::Core::Resource firstDpin("DD1096[0]");
	if (!firstDpin.empty())
	{
		reg.setResource(firstDpin);

		reg.write(BI_PAGE, dpin96::Page_Omni_All);
		// Disable tri-state trigger lines and deselect all trigger lines.
		reg.write(A_BI_TRG_BKPL, 0xFF800200);
	}
}

//*********************************************************************************************************
// Enable the tri-state on all the trigger lines. None of the instaument will be the host of the
// trigger bus.
// This rotine is called only when the caller is running under DMD system with the bus backplane.
//*********************************************************************************************************
void CSCInstrumentManager::enableTrigTriState()
{
	LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
	LTXC::Core::Register &reg(hwc.getRegister());

	// Find the first DPIN96 on the tester
	LTXC::Core::Resource firstDpin("DD1096[0]");
	if (!firstDpin.empty())
	{
		reg.setResource(firstDpin);

		reg.write(BI_PAGE, dpin96::Page_Omni_All);
		// All trigger lines will be tri-state and deselect all trigger lines.
  		reg.write(A_BI_TRG_BKPL, 0x00800200);
	}
}

void CSCInstrumentManager::loadInit()
{
    int i;

    for( i= keInstrumentType_First; i <= keInstrumentType_Last; ++i ){
        if (m_arrInstType[i]) {
            m_arrInstType[i]->loadInit();
        }
    }
    choosePGMaster();
    //setup to ignore the disconnect triggers  
	if ((m_pPGMasterCardImp) && (!CSCTHConfigMap::getInstance()->isStarBPM())) // for bus BPM only
    {
        /*
		((CSCDPIN96CardImp*) m_pPGMasterCardImp)->writePageDPIN96Reg(dpin96::Page_Omni_All,A_BI_TRG_BKPL,0x200);
		((CSCDPIN96CardImp*) m_pPGMasterCardImp)->writePageDPIN96Reg(dpin96::Page_Omni_All,A_BI_TRG_BKPL,0x220);
        */

        // Drive all trigger backplane lines with the master board.  When the user connects an instrument to the trigger
        // lines, the master board will be set to tri-state on that line in order to avoid bus contention.  When the
        // user disconnects an instrument from a trigger line, the master board will again be set to drive that line.
        // It is important that all lines be driven by some instrument at all times to avoid noise on the trigger lines.
        ((CSCDPIN96CardImp*) m_pPGMasterCardImp)->writePageDPIN96Reg(dpin96::Page_Omni_All,A_BI_TRG_BKPL,0x20);
        ((CSCDPIN96CardImp*) m_pPGMasterCardImp)->writePageDPIN96Reg(dpin96::Page_Omni_All,A_BI_TRG_BKPL,0xff800200);
    }

    // BPM back plane Mezzanine setup
    // This function must be called after load resouce.
    // sbaghdas For new BPM we setup BPM config inside CSCEventManager to setup THMB at the same time
	//This changed is made in 1.5.1 before back to 1.5.0
    if (getBPMInterface(0) == 0)
    {
        setupBPM( );
	}

    setMatchCaptureMode(CSC::DMD::NEVER_CAPTURE);

}


void CSCInstrumentManager::initCleanup()
{
    clearInstrumentTypeArr();
}

void CSCInstrumentManager::clearInstrumentTypeArr()
{
    for (int i = keInstrumentType_First; i <= keInstrumentType_Last; ++i)
    {
        if (m_arrInstType[i])
        {
            if (m_pluginMap[i])
                m_pluginMap[i]->release();
            delete m_arrInstType[i];
            m_arrInstType[i] = 0;
        }
    }
    m_pPGMasterCardImp = 0;
    memset(m_arrBpmIfs, 0, sizeof(m_arrBpmIfs));
}


void CSCInstrumentManager::setCaptureMode(const CSCCaptureMode mode)
    
{
    int i=0;
    for( i= keInstrumentType_First; i <= keInstrumentType_Last; ++i ){
        if(  m_arrInstType[i] && m_arrInstType[i]->isFuncTestAvailable() ){
            if( m_arrInstType[i]->setCaptureMode(mode) == false ){
                CSCErrorHardwareFailureException e;
                e.setFormattedMessage(e.getFormat(),"setting capture mode" );
                THROW_FORMAT(e); 
	    }
        }
    }
} // setCaptureMode()

//
void CSCInstrumentManager::getCaptureMode(CSCCaptureMode &mode)
    
{
    int i=0;
    for( i= keInstrumentType_First; i <= keInstrumentType_Last; ++i ){
        if(  m_arrInstType[i] && m_arrInstType[i]->isFuncTestAvailable() ){
	    //
	    //  return the capture mode for the first functional 
	    //  instrument under the assumption that they are all
	    //  using the same capture mode
	    //
            if( m_arrInstType[i]->getCaptureMode(mode) == false ){
                CSCErrorHardwareFailureException e;
                e.setFormattedMessage(e.getFormat(),"accessing capture mode" );
                THROW_FORMAT(e); 
	    }
	    return;
        }
    }
} // setCaptureMode()

/*void CSCInstrumentManager::addSeqBuffer(const teInstrumentType type, const csc::ResID resID, const csc::VecMemAddr startAddr, char* pBuffer, UINT32 uiBufSize)

{
    if (m_arrInstType[type])
    {
        m_arrInstType[type]->addSeqBuffer(resID, startAddr, pBuffer, uiBufSize);
    }
}

void CSCInstrumentManager::modifySeqBuffer(const ResID resID, const VecMemAddr startAddr, char* pBuffer, UINT32 uiBufSize)

{
    int i=0;
    for(i= keInstrumentType_First; i <= keInstrumentType_Last; ++i )
    {
        if (m_arrInstType[i])
        {
            m_arrInstType[i]->modifySeqBuffer(resID, startAddr, pBuffer, uiBufSize);
        }
    }
}

void CSCInstrumentManager::clearSeqBuffer()
{
    int i=0;
    for(i= keInstrumentType_First; i <= keInstrumentType_Last; ++i )
    {
        if (m_arrInstType[i])
        {
            m_arrInstType[i]->clearSeqBuffers();
        }
    }
}
*/

void CSCInstrumentManager::choosePGMaster()
{
    // need to move out later
    m_uiPGMasterType   = 0;
    
    int i=0;
    for( i= keInstrumentType_Last; i >= keInstrumentType_First; i-- ){
        if (m_arrInstType[i])
        {
            if( m_arrInstType[i]->isFuncTestAvailable() ) {
                if( m_arrInstType[i]->chooseMaster() == true ){
                    m_uiPGMasterType = i;
                    // get the pointer of the card imp
                    m_pPGMasterCardImp = m_arrInstType[i]->getPGMasterBoard();
                }
            }
        }
    }           
}


csc::UINT32 CSCInstrumentManager::getPGMasterSlot()
{
    if( m_pPGMasterCardImp ){
         return (m_pPGMasterCardImp->getSlot());
    }
    return 0;
}


void CSCInstrumentManager::writeLoopCount(const VecMemAddr addr, UINT32 uiLoopCount)
{
    for (int i = keInstrumentType_First; i <= keInstrumentType_Last; ++i)
    {
        if (m_arrInstType[i] && m_arrInstType[i]->isFuncTestAvailable())
        {
            m_arrInstType[i]->writeLoopCount(addr, uiLoopCount);
        }
    }
}


void CSCInstrumentManager::writeDSMVectorData(const csc::ResID resID, const csc::Channel channel, 
    const csc::VecMemAddr addr, const csc::UINT32 scanBus, const csc::UINT32 offset, const csc::UINT32 scanMode,
    const std::vector<csc::UINT32>& bits, bool writeScanID)
{
	teInstrumentType type = getInstrumentType(getInstrumentIDByResID(resID));
	m_arrInstType[type]->writeDSMVectorData(resID, channel, addr, scanBus, offset, scanMode, bits, writeScanID);
}

void CSCInstrumentManager::initScanBusID(csc::SignalID sigID, const csc::VecMemAddr startAddr, csc::UINT32 numAddr, csc::UINT32 scanBusID)
{
    teInstrumentType type = getInstrumentType(getInstrumentIDBySigID(sigID));
    m_arrInstType[type]->initScanBusID(sigID,startAddr, numAddr, scanBusID); 
}

void CSCInstrumentManager::getDPIN96VMCInstruction(const VecMemAddr addr,
  enum DPIN96VMCOpCode& opCode, csc::UINT32& operand)
{
    if (m_arrInstType[csc::keInstrumentType_DPin96] != 0) {
		m_arrInstType[csc::keInstrumentType_DPin96]->getDPIN96VMCInstruction(
		  addr, opCode, operand);
    }   
}

void CSCInstrumentManager::setDPIN96VMCInstruction(const VecMemAddr addr,
						   enum DPIN96VMCOpCode opCode, csc::UINT32 operand, 
						   enum DPIN96VMCCond cond)
{
    if (m_arrInstType[csc::keInstrumentType_DPin96] != 0) {
	m_arrInstType[csc::keInstrumentType_DPin96]->setDPIN96VMCInstruction(addr, opCode, operand, cond);
    }   
}


void CSCInstrumentManager::setBoardInfoToTHConfig()
{ 
    CSCFirmwareRevision::getInstance()->setFwRevToTHConfig();
    CSCTHConfigMap::getInstance(); // Trigger creation, incase not already created.
}

csc::UINT32 CSCInstrumentManager::getCaptureCycleCount()
{

  UINT32 res =0;
  if (m_arrInstType[csc::keInstrumentType_DPin96] != 0) {
    res = m_arrInstType[csc::keInstrumentType_DPin96]->getCaptureCycleCount();    
  }
  return ((csc::UINT32) res);
}

void CSCInstrumentManager::testHeadConfigValidation(std::vector<csc::UINT32> &failSlotVec, std::vector<csc::UINT32> &failInstVec)
{
  failSlotVec.clear();
  failInstVec.clear();

  if( m_pRsMap == 0 ) {
    CSCErrorServicesInvalidLoadResMapException eRes("CSCInstrumentManager::setupBPM()");
    eRes.setFormattedMessage(eRes.getFormat(), " ");
    THROW_FORMAT(eRes);
  }  
  
  CSCMessageDriverInterface *pMsgDrvIf = CSCMessageDriverInterface::getInstance();
  if (!pMsgDrvIf) {
    CSCErrorServicesHardwareNoFoundException e("Not Found Device Driver" );
    e.setFormattedMessage(e.getFormat(),"Not Found Device Driver" );
    THROW_FORMAT(e); 
  }
  
  CSCTHConfigMap::SlotConfigTable slotConfigMaps;
  // return vector of actual tester config
  pMsgDrvIf->getTestHeadConfig(slotConfigMaps);
  
  if (slotConfigMaps.empty()) {
    CSCErrorServicesHardwareNoFoundException e("Test Head is empty" );
    e.setFormattedMessage(e.getFormat(),"Test Head is empty" );
    THROW_FORMAT(e);       
  }

  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  const unsigned int I2CSlotByModule = 9;
  int module;
  UINT32 numDIBU   = 0;   // num of DIBU in THConfig
  for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
    // reset active flag in THConfig Map software structure
    CSCTHConfigMap::getInstance()->setSlotActive(itr->second.get_m_slot(), false);
    if (itr->second.get_m_instrumentType() == csc::keInstrumentType_DIBU && translator.systemSlot2physicalCageSlot(itr->second.get_m_slot(), module) == I2CSlotByModule) {
      ++numDIBU;
    }
  }
  
  
  // now validation between user setup and actual hardware
  // if the validation is fail,CSCHardwareNoFoundException 
  // will be thrown
  UINT32 j = 0;
  UINT32 resCnt = m_pRsMap->getResourceCount();
  for( j= 0; j < resCnt; j++) {
    CSCRM_ResourceInfo *pRsInfo    = m_pRsMap->getResourceInfo( j );
    if (!pRsInfo) {
      break;
    }
    csc::UINT32 rSlotNum           = pRsInfo->getSlot();
    csc::teInstrumentType rInsType = pRsInfo->getInstrumentType();
    bool matchFlag                 = false;
    
    CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.find(rSlotNum));
    if (itr != slotConfigMaps.end() && itr->second.get_m_instrumentType() == rInsType) {
      // indicates the instrument is used in user resource map
      CSCTHConfigMap::getInstance()->setSlotActive(rSlotNum, true);
      matchFlag = true;
    }
    if( matchFlag == false ){
      failSlotVec.push_back( rSlotNum );
      failInstVec.push_back( rInsType );
    }
  }

  // generate fail information
  if (!failSlotVec.empty() || !failInstVec.empty()) {
    char smBuff[80];
    char tempBuff[2048];
    
    std::vector<csc::UINT32>::iterator slotIter;
    std::vector<csc::UINT32>::iterator insTypeIter;
    
    tempBuff[0] = '\0';
    
    //insTypeIter = failInstVec.begin();
    for (slotIter = failSlotVec.begin(), insTypeIter = failInstVec.begin(); slotIter != failSlotVec.end(); ++slotIter, ++insTypeIter) {
	sprintf( smBuff, "%s Slot %d invalid resource \n ",
	  getInstrumentName(static_cast<teInstrumentType>(*insTypeIter)), (int)(*slotIter));
	strcat( tempBuff, smBuff );
	
    }
    CSCErrorServicesHardwareNoFoundException e(tempBuff );
    e.setFormattedMessage(e.getFormat(), tempBuff);
    THROW_FORMAT(e);       
  }

  
  // DIBU config validation
  if( numDIBU == 0 ) {
    UINT32 rsCount = m_pRsMap->getResourceCount();
    UINT32 i;
    bool bInvalDPIN96Slot = false;
    for( i=0; i < rsCount; ++i ) {
      CSCRM_ResourceInfo *pRsInfo= m_pRsMap->getResourceInfo( (csc::UINT32)i ); 
      if (!pRsInfo) {
	break;
      }
      int slotNum = pRsInfo->getSlot();
      if( pRsInfo->getInstrumentType() == csc::keInstrumentType_DPin96) {
	if((slotNum > 2) || ( slotNum < 0 ) ) {
	  bInvalDPIN96Slot = true;
	}
      }	       
    } 
    if( bInvalDPIN96Slot ) {
      std::string warng_str = "A DIBU board is required in slot 9 for running current job.\n";
      CSCWarningDIBUNotSlot9 e( warng_str );
      CSCOutputImpl *msg = CSCOutputImpl::getInstance();
      msg->output(csc::Warning_T,  e.getMessage().c_str());	          
    }
  } // if
}

// Note this function can be called after loadResource
void CSCInstrumentManager::setupBPM( )
{
  if( m_pRsMap == 0 ) {
    CSCErrorServicesInvalidLoadResMapException eRes("CSCInstrumentManager::setupBPM()");
    eRes.setFormattedMessage(eRes.getFormat(), " ");
    THROW_FORMAT(eRes);    
  }
  
  if( 0 == m_arrInstType[csc::keInstrumentType_DIBU] )  // if DIBU in not in the system no need to setup
      return;
  
  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  int masterModule = ~0;
  unsigned int masterSlot   = ~0;
      
  if (m_arrInstType[csc::keInstrumentType_DPin96]) {
      CSCCardImpBase* cardImp = m_arrInstType[keInstrumentType_DPin96]->getPGMasterBoard ( );
      masterSlot  =  cardImp->getSlot ( );
      translator.systemSlot2physicalCageSlot(masterSlot, masterModule);

      if( (masterModule >= 3) ||
          ( false == m_arrInstType[csc::keInstrumentType_DIBU]->isBpmAccessable( masterModule )  ) ) {
        /*
        std::string warng_str = "DIBU slot 9 resource is not programed in current job\n";
        CSCOutputImpl *msg = CSCOutputImpl::getInstance();
        msg->output(csc::Warning_T, warng_str.c_str());          
        */
          return;
      }
  } 
  
  BpmSetupInterface* bpmSetUpInterface = 
      BpmSetupInterface::getInstance ( m_pRsMap,
				       m_arrInstType[csc::keInstrumentType_DIBU] );

  bool fstatus = bpmSetUpInterface->setupForTestRuns ( masterModule, masterSlot );

  if( false == fstatus ) {
      CSCOutputImpl *msg = CSCOutputImpl::getInstance();
      msg->output(csc::Warning_T,  " CSCInstrumentManager::setupBPM encountered an error \n");
  }
}

// this function expect to be called during unload job
void CSCInstrumentManager::unsetBPM()
{
  if( m_pRsMap == 0 ) {
    CSCErrorServicesInvalidLoadResMapException eRes("CSCInstrumentManager::unsetupBPM()");
    eRes.setFormattedMessage(eRes.getFormat(), " ");
    THROW_FORMAT(eRes);    
  }
  
  if( 0 == m_arrInstType[csc::keInstrumentType_DIBU] )  // if DIBU in not in the system no need to unsetup
      return;

  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  int masterModule = ~0;
  unsigned int masterSlot   = ~0;
  if (m_arrInstType[csc::keInstrumentType_DPin96]) {
      CSCCardImpBase* cardImp = m_arrInstType[keInstrumentType_DPin96]->getPGMasterBoard ( );
      masterSlot  =  cardImp->getSlot ( );
      translator.systemSlot2physicalCageSlot(masterSlot, masterModule);
      if( ( masterModule >= 3 ) ||
          ( false == m_arrInstType[csc::keInstrumentType_DIBU]->isBpmAccessable( masterModule ) ) ) {
          return;
      }      
  }

  checkAndCreateMasterDibuInstrument ( );

  BpmSetupInterface* bpmSetUpInterface = 
      BpmSetupInterface::getInstance ( m_pRsMap,
				       m_arrInstType[csc::keInstrumentType_DIBU] );
  
  bool fstatus = bpmSetUpInterface->testingIsDone ( );


  if( false == fstatus ) {
      CSCOutputImpl *msg = CSCOutputImpl::getInstance();
      msg->output(csc::Warning_T,  " CSCInstrumentManager::unsetBPM encountered an error \n");
  }
}

bool CSCInstrumentManager::checkAndCreateMasterDibuInstrument ( )
{
  CSCTHConfigMap *pTHConfig(CSCTHConfigMap::getInstance());
  if (!pTHConfig) {
    CSCErrorServicesHardwareNoFoundException e("Not Found Device Driver");
    THROW_FORMAT(e);
  }

  // If DIBU board slot 9 is NOT in job, but exist in TestHead Config 
  // Instantiate here
  const int MasterI2CSlotByModule = 9;
  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());

  // return vector of actual tester config
  const CSCTHConfigMap::SlotConfigTable &slotConfigMaps(pTHConfig->getConfigTable());
  for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
    const CSCTHConfigMap::SlotConfigMap &entry(itr->second);
    int slot(entry.get_m_slot()), module;
    if (entry.get_m_instrumentType() == keInstrumentType_DIBU && translator.systemSlot2physicalCageSlot(slot, module) == MasterI2CSlotByModule) {
      if (m_arrInstType[keInstrumentType_DIBU] &&
          m_arrInstType[keInstrumentType_DIBU]->isDibuPresent(slot)) {
        // Do nothing.
        // end of for loop
        continue;
      }

      if (!m_arrInstType[keInstrumentType_DIBU]) { // Not DIBU type instantiate
        m_arrInstType[keInstrumentType_DIBU]  = new DIBUType(m_pRsMap);
      }

			if (!m_arrInstType[keInstrumentType_DIBU]->isDibuPresent(slot)) {
				m_arrInstType[keInstrumentType_DIBU]->enrollDriver(slot, entry.get_m_instInfoPtr());
				pTHConfig->setSlotActive(slot, true);
			}
		}
  }
  return true;
}


// To get the number of cycles per burst from a DPIN board
csc::UINT32 CSCInstrumentManager::getOmniCycleCount()
{
    csc::UINT32 count = 0;
    if (m_arrInstType[csc::keInstrumentType_DPin96] != 0) {
      count = m_arrInstType[csc::keInstrumentType_DPin96]->getOmniCycleCount();
    }
    return count;
}



csc::UINT32 CSCInstrumentManager::getTotalCycleCount()
{
    csc::UINT32 count = 0;
    if (m_arrInstType[csc::keInstrumentType_DPin96]) {
        count = ((CSCDPIN96Type*) m_arrInstType[csc::keInstrumentType_DPin96])->getTotalCycleCount();
    }   
    return count;
}

csc::UINT32 CSCInstrumentManager::getInhibitCycleCount()
{
	csc::UINT32 count = 0;
	if (m_arrInstType[csc::keInstrumentType_DPin96]) {
		count = ((CSCDPIN96Type*)
		m_arrInstType[csc::keInstrumentType_DPin96])->getInhibitCycleCount();
	}
	return count;
}


BPMSpiInterfaceImp* CSCInstrumentManager::getBPMInterface(csc::UINT32 chassis)
{
    if (chassis < KMAX_CHASSIS)
    {
        if (m_arrBpmIfs[chassis])
        {
            // if interfaced was cached, return it
            return m_arrBpmIfs[chassis];
        }    
        if (m_arrInstType[csc::keInstrumentType_DIBU])
        {
            LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
            UINT32 slot = translator.physicalCageSlot2systemSlot(chassis, 9);
            DIBUType* pDIBUType = static_cast<DIBUType*>(m_arrInstType[csc::keInstrumentType_DIBU]);
            if (pDIBUType->isDibuPresent(slot))
            {
                CSC::Services::Dibu::DIBUCardImp *pDIBUCard = pDIBUType->getDibuCardImpBySlot(slot);
                if (pDIBUCard)
                {
                    //  if THMB present, we use DIBU in chassis 0, in D10x2 THMB is not present, so each chassis uses its own DIBU
                    int slotDibuMod0(translator.physicalCageSlot2systemSlot(0, 9));
                    if (!chassis && pDIBUType->isDibuPresent(slotDibuMod0)) {
                        CSC::Services::Dibu::DIBUCardImp *pDIBUCardMod0 = pDIBUType->getDibuCardImpBySlot(slotDibuMod0);
                        if (pDIBUCardMod0)
                            if (pDIBUCardMod0->isThmbPresent())
                                chassis = 0;
                    }

                    BPMInterface* pBPMInterface = pDIBUCard->getBpmInterface();
                    if (pBPMInterface && pBPMInterface->getBpmType() == ebpmVer2)
                    {
                        m_arrBpmIfs[chassis] = static_cast<BPMSpiInterfaceImp*>(pBPMInterface);
                        return static_cast<BPMSpiInterfaceImp*>(pBPMInterface);
                    }
                }
            }
        }
    }
    return 0;
}


void CSCInstrumentManager::getConfig(eBpmType& bpmType, UINT32& moduleCount, bool& bTHMBPresent)
{
    if (m_arrInstType[csc::keInstrumentType_DIBU])
    {
        DIBUType* pDIBUType = static_cast<DIBUType*>(m_arrInstType[csc::keInstrumentType_DIBU]);
        LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
        moduleCount = 0;
        bpmType = ebpmVer2;
        for (UINT32 chassis = 0; chassis <= KMAX_CHASSIS; ++chassis) // no need to check last chassis (THMB)
        {
            UINT32 slot = translator.physicalCageSlot2systemSlot(chassis, 9);
            if (pDIBUType->isDibuPresent(slot))
            {
                CSC::Services::Dibu::DIBUCardImp* pDIBUCard = pDIBUType->getDibuCardImpBySlot(slot);
                if (pDIBUCard)
                {
                    ++moduleCount;
                    BPMInterface* pBPMInterface = pDIBUCard->getBpmInterface();
                    if (!pBPMInterface || pBPMInterface->getBpmType() != ebpmVer2)
                    {
                        bpmType = ebpmVer1;
                    }
                }
                else
                {
                    break;
                }
            }
            else
            {
                break;
            }
        }
        if (moduleCount == 0)
        {
            moduleCount = 1;
            bpmType = ebpmVer1;
        }
    }
    else
    {
        bpmType = ebpmVer1;
        moduleCount = 1;
    }
    bTHMBPresent = false;   //  for now
}


void CSCInstrumentManager::setDCMCaptureStartAddress(unsigned long long address)
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ){
        m_arrInstType[csc::keInstrumentType_DPin96]->setDCMCaptureStartAddress(address);
        m_dcmCaptureSet = true;
    } 
}

void CSCInstrumentManager::unsetDCMCaptureStartAddress()
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ){
        m_arrInstType[csc::keInstrumentType_DPin96]->unsetDCMCaptureStartAddress();
        m_dcmCaptureSet = false;
  } 
}

VecMemSize CSCInstrumentManager::getVMemDepth(teInstrumentType instType, UINT32 slot)
{
    if (m_arrInstType[instType])
    {
        return m_arrInstType[instType]->getVMemDepth(slot);
    }
    else
    {
        return 0;
    }
}


void CSCInstrumentManager::setStopCounter(const csc::UINT32 stopCounter)
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ){
        m_arrInstType[csc::keInstrumentType_DPin96]->setStopCounter(stopCounter);
  } 
}

csc::UINT32 CSCInstrumentManager::getStopCounter()
{
    csc::UINT32 counter;
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ){
        counter = m_arrInstType[csc::keInstrumentType_DPin96]->getStopCounter();
    }
    return counter;
}

void CSCInstrumentManager::enableStopCounter()
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ){
        m_arrInstType[csc::keInstrumentType_DPin96]->enableStopCounter();
    }
}

void CSCInstrumentManager::disableStopCounter()
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ){
        m_arrInstType[csc::keInstrumentType_DPin96]->disableStopCounter();
    }
}

CSC::DMD::CSCEnableStatus CSCInstrumentManager::getStopCounterStatus()
{
    CSC::DMD::CSCEnableStatus status = DISABLE;
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ){
        status = m_arrInstType[csc::keInstrumentType_DPin96]->getStopCounterStatus();
    }
    return status;
}

void CSCInstrumentManager::selectCaptureAttribute(const CSC::DMD::CSCDCMAttr attribute, int mc_num)
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ){
        m_arrInstType[csc::keInstrumentType_DPin96]->selectCaptureAttribute(attribute, mc_num);
    }
}


CSC::DMD::CSCDCMAttr CSCInstrumentManager::getCaptureAttribute()
{

    CSC::DMD::CSCDCMAttr attribute = DCM_ATTR_CYC;
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ){
        attribute = m_arrInstType[csc::keInstrumentType_DPin96]->getCaptureAttribute();
    }
    return attribute;
}

void CSCInstrumentManager::setArmControl(const CSC::DMD::CSCDCMArm armCtrl)
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ){
        m_arrInstType[csc::keInstrumentType_DPin96]->setArmControl(armCtrl);
    }
}

CSC::DMD::CSCDCMArm CSCInstrumentManager::getArmControl()
{
    CSC::DMD::CSCDCMArm armCtrl;
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ){
        armCtrl = m_arrInstType[csc::keInstrumentType_DPin96]->getArmControl();
    }
    return armCtrl;
}

void CSCInstrumentManager::setArmAddr(const unsigned long long vMemAddr)
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ){
        m_arrInstType[csc::keInstrumentType_DPin96]->setArmAddr(vMemAddr);
    }
}

void CSCInstrumentManager::getArmAddr(unsigned long long &vMemAddr)
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ){
        m_arrInstType[csc::keInstrumentType_DPin96]->getArmAddr(vMemAddr);
    }
}

void CSCInstrumentManager::setTrigCycle(const csc::UINT32 cycle)
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ){
        m_arrInstType[csc::keInstrumentType_DPin96]->setTrigCycle(cycle);
    }
}

csc::UINT32 CSCInstrumentManager::getTrigCycle()
{
    csc::UINT32 cycle;
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ){
        cycle = m_arrInstType[csc::keInstrumentType_DPin96]->getTrigCycle();
    }
    return cycle;
}

void CSCInstrumentManager::setTrigControl(const CSC::DMD::CSCDCMTrig trig)
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ){
        m_arrInstType[csc::keInstrumentType_DPin96]->setTrigControl(trig);
    }
}

CSC::DMD::CSCDCMTrig CSCInstrumentManager::getTrigControl()
{
    CSC::DMD::CSCDCMTrig trigCtrl;
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ){
        trigCtrl = m_arrInstType[csc::keInstrumentType_DPin96]->getTrigControl();
    }
    return trigCtrl;
}

void CSCInstrumentManager::resetArmTrig()
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ){
        m_arrInstType[csc::keInstrumentType_DPin96]->resetArmTrig();
    }
}

void CSCInstrumentManager::setDCMQualifyMode(const csc::UINT32 mode)
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ){
        m_arrInstType[csc::keInstrumentType_DPin96]->setDCMQualifyMode(mode);
    }
}

void CSCInstrumentManager::saveMatchLoops(map<csc::VecMemAddr, csc::UINT32> &matchLoops)
{
    m_matchLoops = matchLoops;
}

void CSCInstrumentManager::getMatchLoops(map<csc::VecMemAddr, csc::UINT32> &matchLoops)
{
    matchLoops = m_matchLoops;
}

void CSCInstrumentManager::setMatchCaptureMode(CSCMatchCaptureMode value)
{
    m_matchCaptureMode = value;
}

CSCMatchCaptureMode CSCInstrumentManager::getMatchCaptureMode()
{
    return m_matchCaptureMode;
}


bool CSCInstrumentManager::loadScanConfigMap(bool scanConfigMap, const ResID resID, CSCRM_ScanChainMap *pScanChainMap, UINT32 uiScanMode, bool unload)
{
    if (pScanChainMap->isEmpty())
    {
//        m_scanConfigMapLoaded = scanConfigMap;
        m_scanConfigMapLoaded = false;
        return true;
    }
    CSCRM_ResourceInfo *resInfo = m_pRsMap->getResourceInfoByID(resID);
    teInstrumentType instrType = resInfo->getInstrumentType();

    if ( ! m_arrInstType[instrType]->isResourceInActiveSegment( resID ) ) {
        return true;
    }
    if (instrType == keInstrumentType_DPin96)
    {
        int slotNum = resInfo->getSlot();
        if (!m_arrInstType[instrType]->loadScanConfigMap(slotNum, pScanChainMap, uiScanMode, unload))
        {
            char buf[256];
            sprintf(buf, "Scan chain map load failed, Slot=%d", slotNum);
            CSCErrorServicesInvalidLoadResMapException e(buf);
            e.setFormattedMessage(e.getFormat(), buf);
            THROW_FORMAT(e);
        }
        if ( unload ) {
            m_arrInstType[instrType]->setLastLoadedScanSetup( -1 );
        }
        m_scanConfigMapLoaded = scanConfigMap;
        return true;
    }
    return false;
}


void CSCInstrumentManager::reloadScanConfigMap(bool unload)
{
    int resCount = m_pRsMap->getResourceCount();
    for (int i=0; i < resCount; ++i)
    {
        CSCRM_ResourceInfo *resInfo = m_pRsMap->getResourceInfo(i);
        if (resInfo)
        {
            teInstrumentType instrType = resInfo->getInstrumentType();
            CSCRM_ScanChainMap *pScanChainMap =  resInfo->getScanChainTable();
            if (instrType == csc::keInstrumentType_DPin96 && m_arrInstType[instrType])
            {
                if (!loadScanConfigMap(true, resInfo->getID(), pScanChainMap, m_pRsMap->getScanMode(), unload))
                {
                    char tempBuff[128];
                    sprintf(tempBuff,"Invalid Load Resource Map, Slot=%d  %s\n", 
                        (int)resInfo->getSlot(), csc::getInstrumentName(instrType));
                    CSCErrorServicesInvalidLoadResMapException eRes(tempBuff);
                    eRes.setFormattedMessage(eRes.getFormat(), tempBuff);
                    THROW_FORMAT(eRes);
                }
            }
        }
  } 
}



void CSCInstrumentManager::setIgnoreFailCount(csc::UINT32 ignoreCount)
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ) {
        m_arrInstType[csc::keInstrumentType_DPin96]->setIgnoreFailCount(ignoreCount);
    }
}


void CSCInstrumentManager::setIgnoreFailCountEnable(bool flag)
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ) {
        m_arrInstType[csc::keInstrumentType_DPin96]->setIgnoreFailCountEnable(flag);
    }
}


void CSCInstrumentManager::setTriggerOnCountEnable(bool flag)
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ) {
        m_arrInstType[csc::keInstrumentType_DPin96]->setTriggerOnCountEnable(flag);
    }
}


void CSCInstrumentManager::setMaxFailModeEnable(bool flag)
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ) {
        ((CSCDPIN96Type *)m_arrInstType[csc::keInstrumentType_DPin96])->setMaxFailModeEnable(flag);
    }
}


bool CSCInstrumentManager::getMaxFailModeEnable()
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ) {
        return ((CSCDPIN96Type *)m_arrInstType[csc::keInstrumentType_DPin96])->getMaxFailModeEnable();
    }
    return false;
}

bool CSCInstrumentManager::isFirmwareValidForMaxFailModeEnable()
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ) {
        return ((CSCDPIN96Type *)m_arrInstType[csc::keInstrumentType_DPin96])->isFirmwareValidForMaxFailModeEnable();
    }
    return false;
}

void CSCInstrumentManager::connectPatternTrigger(csc::UINT32 brdIndex, csc::UINT32 vmcNum, csc::UINT32 eventLine, bool isPGMaster)
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ) {
        m_arrInstType[csc::keInstrumentType_DPin96]->connectPatternTrigger(brdIndex, vmcNum, eventLine, isPGMaster);
    }
}

void CSCInstrumentManager::disconnectPatternTrigger(csc::UINT32 brdIndex, csc::UINT32 vmcNum, csc::UINT32 eventLine)
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ) {
        m_arrInstType[csc::keInstrumentType_DPin96]->disconnectPatternTrigger(brdIndex, vmcNum, eventLine);
    }
}

void CSCInstrumentManager::setStopOnFailEnable(bool flag)
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ) {
        m_arrInstType[csc::keInstrumentType_DPin96]->setStopOnFailEnable(flag);
    }
}


void CSCInstrumentManager::setFccRegisterEnable(bool flag)
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ) {
        m_arrInstType[csc::keInstrumentType_DPin96]->setFccRegisterEnable(flag);
    }
}


csc::UINT32 CSCInstrumentManager::getSeqCurrIptr()
{
    csc::UINT32 value = 0;
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ) {
        value = m_arrInstType[csc::keInstrumentType_DPin96]->getSeqCurrIptr();
    }
    return value;
}

csc::UINT32 CSCInstrumentManager::getPinFailCounter(csc::Site site, csc::SignalID sigID)
{
    csc::UINT32 value = 0;
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ) {
        value = m_arrInstType[csc::keInstrumentType_DPin96]->getPinFailCounter(site, sigID);
    }
    return value;
}

void CSCInstrumentManager::setTimingStoredStateTsetBitmap(const std::vector<csc::UINT32> & timesets)
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ) {
        m_arrInstType[csc::keInstrumentType_DPin96]->setTimingStoredStateTsetBitmap(timesets);
    }
}

bool CSCInstrumentManager::getTimingStoredStateTsetBitmap(std::vector<csc::UINT32> & timesets)
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ) {
        m_arrInstType[csc::keInstrumentType_DPin96]->getTimingStoredStateTsetBitmap(timesets);
        return true;
    }
    return false;
}

void CSCInstrumentManager::setTimingStoredStateFsetBitmap(const std::vector<csc::UINT32> & formatSets)
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ) {
        m_arrInstType[csc::keInstrumentType_DPin96]->setTimingStoredStateFsetBitmap(formatSets);
    }
}

bool CSCInstrumentManager::getTimingStoredStateFsetBitmap(std::vector<csc::UINT32> & formatSets)
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ) {
        m_arrInstType[csc::keInstrumentType_DPin96]->getTimingStoredStateFsetBitmap(formatSets);
        return true;
    }
    return false;
}

void CSCInstrumentManager::saveTimingStoredState(csc::VecMemAddr captStartAddr, csc::UINT32 vmcNum)
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ) {
        m_arrInstType[csc::keInstrumentType_DPin96]->saveTimingStoredState(captStartAddr, vmcNum);
    }
}

void CSCInstrumentManager::restoreTimingStoredState(csc::VecMemAddr captStartAddr, csc::UINT32 vmcNum)
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ) {
        m_arrInstType[csc::keInstrumentType_DPin96]->restoreTimingStoredState(captStartAddr, vmcNum);
    }
}

bool CSCInstrumentManager::getNumTimingStoredStateRecordsTransferred(int & records, int & headers)
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ) {
        m_arrInstType[csc::keInstrumentType_DPin96]->getNumTimingStoredStateRecordsTransferred(records, headers);
        return true;
    }
    return false;
}

bool CSCInstrumentManager::getSequencerFlagBySite(csc::Site site, unsigned int flagNum)
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ) {
        return m_arrInstType[csc::keInstrumentType_DPin96]->getSequencerFlagBySite(site, flagNum);
    }
    return false;
}

void CSCInstrumentManager::setSequencerFlag(unsigned int flagNum, bool value)
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ) {
        m_arrInstType[csc::keInstrumentType_DPin96]->setSequencerFlag(flagNum, value);
    }
}


bool CSCInstrumentManager::getFailStatusBySite(csc::SignalID sigId, csc::Site site)
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ) {
        return m_arrInstType[csc::keInstrumentType_DPin96]->getFailStatusBySite(sigId, site);
    }
    return false;
}

bool CSCInstrumentManager::getMatchTimeOutStatusBySite(csc::Site site)
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ) {
        return m_arrInstType[csc::keInstrumentType_DPin96]->getMatchTimeOutStatusBySite(site);
    }
    return false;
}


void CSCInstrumentManager::getPinFailCntBySite(csc::SignalID sigID, csc::Site site, std::vector<csc::UINT32> & failCounts)
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ) {
        m_arrInstType[csc::keInstrumentType_DPin96]->getPinFailCntBySite(sigID, site, failCounts);
    }
}

void CSCInstrumentManager::addToPinFailCountFilter(csc::SignalID sigID)
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ) {
        m_arrInstType[csc::keInstrumentType_DPin96]->addToPinFailCountFilter(sigID);
    }
}

void CSCInstrumentManager::clearPinFailCountFilter()
{
    if(  m_arrInstType[csc::keInstrumentType_DPin96] ) {
        m_arrInstType[csc::keInstrumentType_DPin96]->clearPinFailCountFilter();
    }
}

void CSCInstrumentManager::validateDPIN96FPGAVersions()
{
    if (m_arrInstType[csc::keInstrumentType_DPin96]) {
	((CSCDPIN96Type*) m_arrInstType[csc::keInstrumentType_DPin96])->validateFPGAVersions();
    }   
}


void CSCInstrumentManager::setMasterBoardTriggerLinesDriven(csc::UINT32 trigMask, bool state)
{
    // set/clear the master digital board to drive trigger lines, but only on Bus BPM
    if (m_pPGMasterCardImp && !CSCTHConfigMap::getInstance()->isStarBPM()) {
        UINT32 data = 0;
        ((CSCDPIN96CardImp*) m_pPGMasterCardImp)->readPageDPIN96Reg(dpin96::Page_Omni_All,A_BI_TRG_BKPL,data);

        trigMask <<= 24;
        if (state == true)
            data = (data & 0xff000000) | trigMask | 0x00800000;
        else
            data = ((data & 0xff000000) & (~trigMask)) | 0x00800000;
        ((CSCDPIN96CardImp*) m_pPGMasterCardImp)->writePageDPIN96Reg(dpin96::Page_Omni_All,A_BI_TRG_BKPL, data);
    }
}


void CSCInstrumentManager::getMatchLoopsVmem(map<csc::VecMemAddr, csc::UINT32>
&matchLoops)
{
    matchLoops = m_matchLoopsVmem;
}

void CSCInstrumentManager::configDigitalSetup(int digiSetupId, csc::UINT32 vSegId, csc::UINT32 siteNum, csc::SignalID sigID)
{
    csc::teInstrumentType instrType = keInstrumentType_DPin96; // always call configDigitalSetup() regardless of sigID
    if (m_arrInstType[instrType]) {
	m_arrInstType[instrType]->configDigitalSetup(digiSetupId, vSegId, siteNum, sigID);
    }
}

void CSCInstrumentManager::setDigitalSetup(int section, int digiSetupId, csc::UINT32 vSegId, csc::UINT32 siteNum)
{
    csc::teInstrumentType instrType = keInstrumentType_DPin96;
    if (m_arrInstType[instrType]) {
	m_arrInstType[instrType]->setDigitalSetup(section, digiSetupId, vSegId, siteNum);
    }
}

void CSCInstrumentManager::enableDigitalSetup(int section, int digiSetupId, csc::UINT32 vSegId, csc::UINT32 siteNum)
{
    csc::teInstrumentType instrType = keInstrumentType_DPin96;
    if (m_arrInstType[instrType]) {
	m_arrInstType[instrType]->enableDigitalSetup(section, digiSetupId, vSegId, siteNum);
    }
}

void CSCInstrumentManager::releaseDigitalSetup(int section, int digiSetupId, csc::UINT32 vSegId, csc::UINT32 siteNum)
{
    csc::teInstrumentType instrType = keInstrumentType_DPin96;
    if (m_arrInstType[instrType]) {
	m_arrInstType[instrType]->releaseDigitalSetup(section, digiSetupId, vSegId, siteNum);
    }
}

bool CSCInstrumentManager::isThereResourceConflictInDigitalSetup(int digiSetupId, 
								 csc::UINT32 vSegId_1, 
								 csc::UINT32 siteNum_1,
								 csc::SignalID sigId_1,
								 csc::UINT32 vSegId_2, 
								 csc::UINT32 siteNum_2,
								 csc::SignalID sigId_2,
								 std::vector<int> & vec_intersect)
{
    csc::teInstrumentType instrType = getInstrumentType(getInstrumentIDBySigID(sigId_1));

    if(getInstrumentType(getInstrumentIDBySigID(sigId_2)) != instrType) {
	return false;
    }

    if (m_arrInstType[instrType]) {
	return m_arrInstType[instrType]->isThereResourceConflictInDigitalSetup(digiSetupId, 
									       vSegId_1, 
									       siteNum_1, 
									       sigId_1, 
									       vSegId_2, 
									       siteNum_2, 
									       sigId_2,
									       vec_intersect);
    }
    return true;
}

bool CSCInstrumentManager::isThereResourceConflictBetweenDigitalSetups(int digiSetupId_1, 
								       csc::SignalID sigId_1,
								       csc::UINT32 digiSetupId_2, 
								       csc::SignalID sigId_2,
								       std::vector<int> & vec_intersect)
{
    csc::teInstrumentType instrType = getInstrumentType(getInstrumentIDBySigID(sigId_1));

    if(instrType == keInstrumentType_Unknown || getInstrumentType(getInstrumentIDBySigID(sigId_2)) != instrType) {
	return false;
    }

    if (m_arrInstType[instrType]) {
	return m_arrInstType[instrType]->isThereResourceConflictBetweenDigitalSetups(digiSetupId_1, 
										     sigId_1, 
										     digiSetupId_2, 
										     sigId_2,
										     vec_intersect);
					
    }
    return true;
}


void  CSCInstrumentManager::clearScanConfig(void)
{
    CSCRM_ResMap * pResMap = CSCRM_ResMap::getInterface();
    pResMap->setScanMode(0);
    pResMap->clearScanCount();
    pResMap->getScanChains()->clear();
    pResMap->getScanOutChains()->clear();

    //  clear scan chain map for all the entries in m_arrResources table
    UINT32 uiCount = pResMap->getResourceCount();
    if (uiCount)
    {
        CSCRM_ResourceInfoImpl* pResourceInfo = 0;
        while (uiCount)
        {
            pResourceInfo = pResMap->getResourceInfoEx(uiCount - 1);
            teInstrumentType instType = pResourceInfo->getInstrumentType();
	    CSCInstrumentType * pinstType = m_arrInstType[instType] ;
	    csc::ResID resId = pResourceInfo->getID();
	    if ( ( pinstType ) && ( pinstType->isResourceInActiveSegment( resId ) ) ) {
	        pResourceInfo->getScanChainTable()->clear();
	    }
            --uiCount;
        }
    }
}

bool CSCInstrumentManager::hasScanOnThisSegmentChanged( const int scanSetup, std::set<int> & lastLoaded)
{

    if (m_arrInstType[keInstrumentType_DPin96]) {
        return ( (CSCDPIN96Type *) m_arrInstType[keInstrumentType_DPin96])->hasScanOnThisSegmentChanged( scanSetup, lastLoaded);
    }
    return true;
}

void CSCInstrumentManager::setLastLoadedScanSetup( const int lastSetup )
{
    if (m_arrInstType[keInstrumentType_DPin96]) {
        ( (CSCDPIN96Type *) m_arrInstType[keInstrumentType_DPin96])->setLastLoadedScanSetup(lastSetup );
    }
}

void CSCInstrumentManager::setDPIN96ExtendedDSPStatus( const bool status )
{
    m_DPIN96ExtendedDSP = status;
}

bool CSCInstrumentManager::getDPIN96ExtendedDSPStatus( )
{
    return m_DPIN96ExtendedDSP;
}


void CSCInstrumentManager::setUseLegacyScanDspBits(bool flag)
{
    if (m_arrInstType[keInstrumentType_DPin96]) {
        ( (CSCDPIN96Type *) m_arrInstType[keInstrumentType_DPin96])->setUseLegacyScanDspBits(flag);
    }
}

void CSCInstrumentManager::dumpVMC_CGEN()
{
    if (m_arrInstType[keInstrumentType_DPin96]) {
        ( (CSCDPIN96Type *) m_arrInstType[keInstrumentType_DPin96])->dumpVMC_CGEN();
    }
}

void CSCInstrumentManager::selectVISMemoryMode(const csc::SignalID sigID, bool isForceCurrent, bool isGang)
{
    if (m_arrInstType[keInstrumentType_HDVI]) {
        ( (CSCHDVIType *) m_arrInstType[keInstrumentType_HDVI])->selectVISMemoryMode(sigID, isForceCurrent, isGang);
    }
}

void CSCInstrumentManager::connectDutGnd(const csc::SignalID sigID, bool isConnect)
{
    if (m_arrInstType[keInstrumentType_HDVI]) {
        ( (CSCHDVIType *) m_arrInstType[keInstrumentType_HDVI])->connectDutGnd(sigID, isConnect);
    }
}
