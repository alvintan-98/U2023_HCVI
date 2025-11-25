#include "CSCSV_DigiCaptureManager.h"
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class
#include "CSCRM_ServicesResMapInterfaceImpl.h"
#include <set>

//#define DMD_DCM_TIME_MEASUREMENT
#ifdef DMD_DCM_TIME_MEASUREMENT
#include <sys/types.h>
#include <ctype.h>
#include <time.h>
#include <unistd.h>
#include <limits.h>
#include <string.h>
#include <stdlib.h>
#include <sys/time.h>
#include <stdio.h>
#endif

using namespace std;
using namespace csc;
using namespace CSC::DMD;

CSCSV_DigiCaptureManager * CSCSV_DigiCaptureManager::m_pInstance= 0;

CSCSV_DigiCaptureManager::CSCSV_DigiCaptureManager()
{
    m_pIM       = CSCInstrumentManager::getIMInstance();

}
/*
CSCSV_DigiCaptureManager::CSCSV_DigiCaptureManager(CSCSV_DigiCaptureManager & src )
{
    m_pInstance = src.m_pInstance;
    m_pIM       = src.m_pIM;
}
*/
CSCSV_DigiCaptureManager::~CSCSV_DigiCaptureManager()
{

}

CSCSV_DigiCaptureManager *CSCSV_DigiCaptureManager::getInstance()
{
    if (!m_pInstance ){
        m_pInstance = new CSCSV_DigiCaptureManager();
    }
    return m_pInstance;
}


void CSCSV_DigiCaptureManager::enableCaptureSegments(const vector<VecMemAddr> &startAddrList, 
                                                     const vector<VecMemAddr> &endAddrList )
{
  CSCInstrumentType **arrayOfInstType = 0, **instTypePtr =0;
  int numOfTypes;
  int instIndex;
  
  m_pIM->getArrayOfInstTypePtr(arrayOfInstType, numOfTypes);
  
  for (instIndex = 0, instTypePtr = arrayOfInstType;
       instIndex < numOfTypes; instIndex++, instTypePtr++ ) {
    
    // If an instrument type is not on system, skip it and continue to next  
    // one until the last instrument type.
    if ((*instTypePtr) == 0) {
      continue;
    }
    // Capture memory is available on DPIN96. NOT on DPS, DPIN128 boards
    if ((*instTypePtr)->isCaptureMemoryAvailable()) {
      (*instTypePtr)->enableCaptureSegments(startAddrList, endAddrList);  
    }
  }
}



void CSCSV_DigiCaptureManager::disableCaptureSegments(const vector<VecMemAddr> &startAddrList, 
						      const vector<VecMemAddr> &endAddrList,
                              const vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                              const vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycleList)
{
    CSCInstrumentType **arrayOfInstType = 0, **instTypePtr =0;
    int numOfTypes;
    int instIndex;

    m_pIM->getArrayOfInstTypePtr(arrayOfInstType, numOfTypes);

    for (instIndex = 0, instTypePtr = arrayOfInstType;
         instIndex < numOfTypes; instIndex++, instTypePtr++ ) {

        // If an instrument type is not on system, skip it and continue to next  
        // one until the last instrument type.
        if ((*instTypePtr) == 0) {
            continue;
        }
        // Capture memory is available on DPIN96 NOT on DPS, DPIN128 boards
        if ((*instTypePtr)->isCaptureMemoryAvailable()) {
            (*instTypePtr)->disableCaptureSegments( startAddrList, endAddrList, captureModeList, captureMatchCycleList);  
        }
    }
}


void CSCSV_DigiCaptureManager::disableCaptureSegments(const vector<VecMemAddr> &startAddrList, 
						      const vector<VecMemAddr> &endAddrList )
{
  //CSCInstrumentType *pInstrumentType = 0;
    //CSCInstrumentManager *instMgr = CSCInstrumentManager::getIMInstance();
    CSCInstrumentType **arrayOfInstType = 0, **instTypePtr =0;
    int numOfTypes;
    int instIndex;

    m_pIM->getArrayOfInstTypePtr(arrayOfInstType, numOfTypes);

    for (instIndex = 0, instTypePtr = arrayOfInstType;
         instIndex < numOfTypes; instIndex++, instTypePtr++ ) {

        // If an instrument type is not on system, skip it and continue to next  
        // one until the last instrument type.
        if ((*instTypePtr) == 0) {
            continue;
        }
        // Capture memory is available on DPIN96 NOT on DPS, DPIN128 boards
        if ((*instTypePtr)->isCaptureMemoryAvailable()) {
            (*instTypePtr)->disableCaptureSegments( startAddrList, endAddrList);  
        }
    }
}

void CSCSV_DigiCaptureManager::setCaptureStorePtr(csc::VecMemAddr vecAddr )
{
  CSCInstrumentType **arrayOfInstType = 0, **instTypePtr =0;
  int numOfTypes;
  int instIndex;
  
  m_pIM->getArrayOfInstTypePtr(arrayOfInstType, numOfTypes);
  
  for (instIndex = 0, instTypePtr = arrayOfInstType;
       instIndex < numOfTypes; instIndex++, instTypePtr++ ) {
    
    // If an instrument type is not on system, skip it and continue to next  
    // one until the last instrument type.
    if ((*instTypePtr) == 0) {
      continue;
    }
    // Capture memory is available on DPIN96. NOT on DPS, DPIN128 boards
    if ((*instTypePtr)->isCaptureMemoryAvailable()) {
      (*instTypePtr)->setCaptureStorePtr( vecAddr );  
    }
  }
}

csc::VecMemAddr CSCSV_DigiCaptureManager::getCaptureStorePtr()
{
  CSCInstrumentType **arrayOfInstType = 0, **instTypePtr =0;
  int numOfTypes;
  int instIndex;
  
  m_pIM->getArrayOfInstTypePtr(arrayOfInstType, numOfTypes);
  
  for (instIndex = 0, instTypePtr = arrayOfInstType;
       instIndex < numOfTypes; instIndex++, instTypePtr++ ) {
    
    // If an instrument type is not on system, skip it and continue to next  
    // one until the last instrument type.
    if ((*instTypePtr) == 0) {
      continue;
    }
    // Capture memory is available on DPIN96. NOT on DPS, DPIN128 boards
    if ((*instTypePtr)->isCaptureMemoryAvailable()) {
      return( (*instTypePtr)->getCaptureStorePtr());
    }
  }
  return 0;
}


csc::UINT32 CSCSV_DigiCaptureManager::getCaptureCycleCount()
{  
  return (m_pIM->getCaptureCycleCount());  
}






void CSCSV_DigiCaptureManager::getCaptureDataBySite( const csc::UINT32 siteNum, 
						     const csc::UINT32 startAddr, 
						     const csc::UINT32 size, 
                                                     csc::UINT32 *data,
                                                     const csc::SignalID signalID, 
						     const CSCDCMMode dcmMode
						     )
{
  getCaptureDataBySite( siteNum, 
			startAddr, 
			size, 
			data,
			signalID, 
			dcmMode,
			CSC::Services::DCM_FILTER_DATA_ONLY,
			CSC::Services::REC_SIZE_32BIT,
			0,
			0,
			0
			);
  return;
}

// Extended version to cover APG data readback
void CSCSV_DigiCaptureManager::getCaptureDataBySite( const csc::UINT32 siteNum, 
						     const csc::UINT32 startAddr, 
						     const csc::UINT32 size, 
                                                     csc::UINT32 *data,
                                                     const csc::SignalID signalID, 
						     const CSCDCMMode dcmMode,
						     const CSC::Services::DCMFilterMode filterMode,
						     const CSC::Services::DCMRecordSize recSize,
						     const csc::UINT32 scrambleBitCount_Row,
						     const csc::UINT32 scrambleBitCount_Column,
						     const csc::UINT32 scrambleBitCount_IO
						     )
{
    //START_FUNC_TIMER( 0 )
    CSCInstrumentType *pInstrumentType = 0;

    CSCRM_ServicesResMapInterface* pSerResMap = CSCRM_ServicesResMapInterfaceImpl::getInterface();
    pInstrumentType =pSerResMap->getInstrumentType(signalID);    
    if ( pInstrumentType ){
        pInstrumentType->getCaptureDataBySite(  siteNum, startAddr, 
                                                size,    data,
                                                signalID, dcmMode,
						filterMode, recSize,
						scrambleBitCount_Row,
						scrambleBitCount_Column,
						scrambleBitCount_IO
						);
    }
    //STOP_FUNC_TIMER("CSCSV_DigiCaptureManager::getCaptureDataBySite_pnter", 0)

}

void CSCSV_DigiCaptureManager::clear()
{
    // do not delete instrument manager
    m_pIM       = 0;

    if( m_pInstance ){    
        delete m_pInstance;
    }
    m_pInstance = 0;

}


void CSCSV_DigiCaptureManager::getActualWaveSchemeBySite( const csc::UINT32 siteNum,
							  csc::VecMemAddr startAddr, 
							  csc::VecMemAddr vecCount, 
							  std::vector<csc::SignalID> &vecElementalSigID,
							  std::vector<double> &vecLevels,
							  double deltaTime,
							  csc::UINT32 nSample,
							  csc::CycleCount startCyc,
							  csc::CycleCount cycSize,
							  CSCWaveSchemePerSite *&pSchemePerSite )
{
  CSCInstrumentType *pInstrumentType = 0;
  
  CSCRM_ServicesResMapInterface* pSerResMap = CSCRM_ServicesResMapInterfaceImpl::getInterface();
  std::vector<csc::SignalID>::iterator iter;
  iter = vecElementalSigID.begin();
  pInstrumentType =pSerResMap->getInstrumentType(*iter);      
  if ( pInstrumentType ){
    pInstrumentType->getActualWaveSchemeBySite( siteNum,
						startAddr, 
						vecCount, 
						vecElementalSigID,
						vecLevels,
						deltaTime,
						nSample,
						startCyc,
						cycSize,
						pSchemePerSite );

  }

}


csc::UINT32 CSCSV_DigiCaptureManager::getCaptureDESRecordCount(csc::ResID resID, csc::Channel channel, csc::SignalID signalID,
																	unsigned int DESNum, csc::UINT32& residualCount)
{
	  csc::UINT32 DESRescordCount = 0;

	  CSCInstrumentType *pInstrumentType = 0;

      CSCRM_ServicesResMapInterface* pSerResMap = CSCRM_ServicesResMapInterfaceImpl::getInterface();
      pInstrumentType =pSerResMap->getInstrumentType(signalID);    
      if ( pInstrumentType ){
          DESRescordCount = pInstrumentType->getCaptureDESRecordCount(resID, channel, DESNum, residualCount);
      }
	  return DESRescordCount;
}

void CSCSV_DigiCaptureManager::enableDeserializers( unsigned int wordSize, 
                                                    bool endianMode, 
                                                    SignalID frameSignalID, 
                                                    map<ResID, unsigned int*> &mapDESSignal,
													map<ResID, unsigned int*> &mapDESFrameSignal)
{
	CSCInstrumentType **arrayOfInstType = 0, **instTypePtr =0;
	int numOfTypes;
	int instIndex;
  
	m_pIM->getArrayOfInstTypePtr(arrayOfInstType, numOfTypes);
  
	for (instIndex = 0, instTypePtr = arrayOfInstType; instIndex < numOfTypes; instIndex++, instTypePtr++ ) {
    
		// If an instrument type is not on system, skip it and continue to next  
		// one until the last instrument type.
		if ((*instTypePtr) == 0) {
			continue;
		}
		// Capture memory is available on DPIN96. NOT on DPS, DPIN128 boards
		if ((*instTypePtr)->isCaptureMemoryAvailable()) {
			(*instTypePtr)->enableDeserializers( wordSize, 
                                                 endianMode, 
                                                 frameSignalID, 
                                                 mapDESSignal, 
                                                 mapDESFrameSignal);  
		}
	}
}

void CSCSV_DigiCaptureManager::disableDeserializers()
{
	CSCInstrumentType **arrayOfInstType = 0, **instTypePtr =0;
	int numOfTypes;
	int instIndex;
  
	m_pIM->getArrayOfInstTypePtr(arrayOfInstType, numOfTypes);
  
	for (instIndex = 0, instTypePtr = arrayOfInstType; instIndex < numOfTypes; instIndex++, instTypePtr++ ) {
    
		// If an instrument type is not on system, skip it and continue to next  
		// one until the last instrument type.
		if ((*instTypePtr) == 0) {
			continue;
		}
		// Capture memory is available on DPIN96. NOT on DPS, DPIN128 boards
		if ((*instTypePtr)->isCaptureMemoryAvailable()) {
			(*instTypePtr)->disableDeserializers();  
		}
	}
}

// Extended version to cover Deserialize data readback
void CSCSV_DigiCaptureManager::getDESCaptureDataBySite( const csc::UINT32 siteNum,  
                                                        const csc::UINT32 startAddr, 
                                                        const csc::UINT32 size, 
                                                        csc::UINT32 *pData,
                                                        const csc::SignalID sigID, 
                                                        const CSC::DMD::CSCDCMMode dcmMode,
                                                        const CSC::Services::DCMFilterMode filterMode,
                                                        const CSC::Services::DCMRecordSize recSize,
                                                        map<ResID, UINT32>& mapResID2DesNum, 
                                                        map<ResID, UINT32>& mapResID2Channel )
{
    CSCInstrumentType *pInstrumentType = 0;

    CSCRM_ServicesResMapInterface* pSerResMap = CSCRM_ServicesResMapInterfaceImpl::getInterface();
    pInstrumentType =pSerResMap->getInstrumentType(sigID);    
    vector<UINT32> vecDESNum;
    map<ResID, UINT32>::const_iterator mapIter;

    UINT32 ii;
    ResID  resID;
    for( mapIter =   mapResID2DesNum.begin(), ii =0;
         mapIter !=  mapResID2DesNum.end();
         ++mapIter, ii++ ) {
        if( ii == 0 ) {
            resID = mapIter->first;
        }
        else {
            if( resID != mapIter->first ) {

                // throw exception
                cerr << "CSCSV_DigiCaptureManager::getDESCaptureDataBySite Error multiple resource";
                cerr << endl;
            }
        }
        vecDESNum.push_back( mapIter->second );
    }


    vector<Channel> vecChannel;
    for( mapIter =   mapResID2Channel.begin(), ii =0;
         mapIter !=  mapResID2Channel.end();
         ++mapIter, ii++ ) {
        if( ii == 0 ) {
            resID = mapIter->first;
        }
        else {
            if( resID != mapIter->first ) {
                cerr << "CSCSV_DigiCaptureManager::getDESCaptureDataBySite Error multiple resource";
                cerr << endl;
 
            }
        }
        vecChannel.push_back( mapIter->second ); 
    }

    /*
   UINT32 channel;
    if( mapResID2Channel.size() != 0 ){
        mapIter = mapResID2Channel.begin(); 
        channel = mapIter->second; 
        resID   = mapIter->first;
    }
    */
    if ( pInstrumentType ){
        pInstrumentType->getDESCaptureDataBySite(  siteNum, 
                                                   startAddr, 
                                                   size,    
                                                   pData,
                                                   sigID, 
                                                   dcmMode,
                                                   filterMode, 
                                                   recSize,
                                                   resID,
                                                   vecChannel,
                                                   vecDESNum
					                             );
    }
 }

// Extended version to cover Deserialize data readback - Multi-Thread version
void CSCSV_DigiCaptureManager::getDESCaptureDataBySiteMT( const csc::UINT32 siteNum,  
                                                        const csc::UINT32 startAddr, 
                                                        const csc::UINT32 size, 
                                                        csc::UINT32 *pData,
                                                        const csc::SignalID sigID, 
                                                        const CSC::DMD::CSCDCMMode dcmMode,
                                                        const CSC::Services::DCMFilterMode filterMode,
                                                        const CSC::Services::DCMRecordSize recSize,
                                                        ResID resID,
                                                        UINT32 desNum, 
                                                        UINT32 ch )
{
    //std::cout << "CSCSV_DigiCaptureManager::getDESCaptureDataBySiteMT()" << std::endl;

    CSCInstrumentType *pInstrumentType = 0;
    CSCRM_ServicesResMapInterface* pSerResMap = CSCRM_ServicesResMapInterfaceImpl::getInterface();
    pInstrumentType =pSerResMap->getInstrumentType(sigID);    

    vector<UINT32> vecDESNum;
    vecDESNum.push_back(desNum);

    vector<Channel> vecChannel;
    vecChannel.push_back(ch);

    if ( pInstrumentType ){
        pInstrumentType->getDESCaptureDataBySite(  siteNum, 
                                                   startAddr, 
                                                   size,    
                                                   pData,
                                                   sigID, 
                                                   dcmMode,
                                                   filterMode, 
                                                   recSize,
                                                   resID,
                                                   vecChannel,
                                                   vecDESNum
					                             );
    }
 }
