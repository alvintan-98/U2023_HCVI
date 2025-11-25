//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CInstrumentCard.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2002 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	Feb, 20, 2003
//
// Author: Karen Shi
//
// Description: This is the base class for all Diamond's instrument
// card.
//             
// Revisions:
// 06/16/03 KS  Modified to support new interface of Services layer. This is the base class to hold all
//              Services APIs. Each child class represents different instrument type. Instrument 
//              specific implementation is at the child class.   
// 02/26/04 HC  CR24869 Clean up and section off the timing interfaces
//

#include "CInstrumentType.h"
using namespace std;
using namespace csc;
using namespace CSC::DMD;
using namespace LTXC;

//CSCInstrumentCard::CSCInstrumentCard( CSCInstrumentInfo &pInstrument )
//{
//	m_instInfo = new CSCInstrumentInfo(pInstrument);
//	m_impInstrument= 0;
//}

int CSCInstrumentType::getMaxScanChains()
{
 return 0;
}

int CSCInstrumentType::getMaxScanBusCount()
{
 return 0;
}

csc::VecMemAddr CSCInstrumentType::getVMemDepth(csc::UINT32 slotnum)
{
    return ((csc::VecMemAddr)0);
}
                           
bool CSCInstrumentType::enrollDriver(csc::UINT32 slotNum, Core::InstrumentInfo const * instInfo)
{
    return false;
}

csc::teInstrumentType CSCInstrumentType::getInstrumentTypeId ( )
{
    return keInstrumentType_Unknown;
}

bool CSCInstrumentType::getInstantiatedBrdList( std::vector<csc::UINT32> &brdLst )
{
    return false;
}
/*
bool CSCInstrumentType::loadScanMode(csc::UINT32 uiScanMode)
{
    return true;
}
*/
bool CSCInstrumentType::loadScanConfigMap(UINT32 slot, CSCRM_ScanChainMap *pScanChainMap, UINT32 uiScanMode, bool unload)
{
    return true;
}

bool CSCInstrumentType::loadResource(csc::UINT32 slotNum, CSCRM_SigSiteMap* pSigSiteMap)
{
	return false;
}	

bool 
CSCInstrumentType::updateHWPinGrp( csc::UINT32 slot,
                                   csc::UINT32 groupID,
                                   CSCRM_SigSiteMap *pSigSiteMap )
{
    return false;
}
	
CSCInstrumentType::~CSCInstrumentType()
{
    //clearSeqBuffers();
}

void CSCInstrumentType::initSource()
{
    throwNotSupportedMethod ( "initSource" );                  
}


bool CSCInstrumentType::isADCTestAvailable()
{
    return false;
}

bool CSCInstrumentType::isPinPMUTestAvailable()
{
    return false;
}

bool CSCInstrumentType::isFuncTestAvailable()
{
    return false;
}


bool CSCInstrumentType::isIddAvailable()
{
    return false;
}

bool CSCInstrumentType::isCaptureMemoryAvailable()
{
    return false;
}

bool CSCInstrumentType::isAPGAvailable()
{
  return false;
}

bool CSCInstrumentType::getFailStatus()
{
    return false;
}


bool CSCInstrumentType::getQualifySite( int &siteCount, csc::UINT32 *qualifiedSiteBits)
{
    return false;
}


bool CSCInstrumentType::setQualifySite( int siteCount, csc::UINT32 *qualifiedSiteBits)
{
    return false;
}

bool CSCInstrumentType::updateQualifySite( int siteCount, int wordOffset, int wordCount, csc::UINT32 *qualifiedSiteBits)
{
    return false;
}
/*
bool CSCInstrumentCard::setInstrumentInfo(const CSCInstrumentInfo& param_in)
{
	// TODO: Add your specialized code here.
	// NOTE: Requires a correct return value to compile.
	*m_instInfo = param_in;
	return true;

}
*/

/*
bool CSCInstrumentCard::getInstrumentInfo(CSCInstrumentInfo& param_in)
{
	// TODO: Add your specialized code here.
	// NOTE: Requires a correct return value to compile.
	param_in = *m_instInfo;
	return true;
}
*/

/*
//##ModelOldId=3D8F92F50143
CSCInstrumentCard *  CSCInstrumentCard::CreateInstrument(CSCInstrumentInfo &pInstrument)
{
	// TODO: Add your specialized code here.
	// NOTE: Requires a correct return value to compile.
	m_instInfo = new CSCInstrumentInfo(pInstrument);
	//CSCInstrumentCard();
	//GetImpInstrDriver_Base()->ImpCreate(pInstrument);
	return this;
}
*/

// constructor
CSCInstrumentType::CSCInstrumentType() : m_pRsMap(NULL)
{
}

CSCInstrumentType::CSCInstrumentType(CSCRM_ResMapInterface* pRsMap)
  : m_pRsMap(pRsMap)
{
}


// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
void CSCInstrumentType::setPE_IOMode(csc::SignalID sigID)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setPE_IOMode() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setPE_IOMode()");
    THROW_FORMAT(e);        
}


// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
void CSCInstrumentType::resetPE_IOMode(csc::SignalID sigID)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::resetPE_IOMode() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "resetPE_IOMode()");
    THROW_FORMAT(e);    
}


// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
// This api disable CDestination's pins     
void CSCInstrumentType::driverDisable(csc::SignalID sigID)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::driverDisable() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "driverDisable()");
    THROW_FORMAT(e);    
}
    

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
// This api enable CDestination's pins
void CSCInstrumentType::driverEnable(csc::SignalID sigID)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::driverEnable() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "driverEnable()");
    THROW_FORMAT(e);    
}
    

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
// VIH applied as static drive high / VIL applied as static drive low during pattern execution, 
// overriding the pattern data. One of ForceHi, ForceLo, ForcePattern
void CSCInstrumentType::setForceHi (csc::SignalID sigID)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setForceHi() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setForceHi()");
    THROW_FORMAT(e);    
}
 

void CSCInstrumentType::setForceLo (csc::SignalID sigID)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setForceLo() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setForceLo()");
    THROW_FORMAT(e);     
}


void CSCInstrumentType::setForceOff (csc::SignalID sigID)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setForceOff() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setForceOff()");
    THROW_FORMAT(e);     
}



// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
// Get force state. One of ForceHi, ForceLo, ForcePattern
void CSCInstrumentType::getForce (csc::SignalID sigID, enum CSCVForceMode &state)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getForce() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getForce()");
    THROW_FORMAT(e);    
}




// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
void CSCInstrumentType::setSeqStartAddress(VecMemAddr startAddr, CSCPT_SeqBuf* pBuf, 
        VecMemAddr uiScanPtr, UINT32 uiScanOffs, UINT32 uiPatFileVer, bool bChangeStartAddr)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setSeqStartAddress - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setSeqStartAddress()");
    THROW_FORMAT(e);      
}

void CSCInstrumentType::setSeqStartAddress(VecMemAddr startAddr, CSCPT_SeqBuf* pBuf, 
					   VecMemAddr uiScanPtr, UINT32 uiScanOffs, 
					   UINT32 uiPatFileVer, bool bChangeStartAddr,
					   csc::VecMemAddr uiCapStrAddr)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setSeqStartAddress - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setSeqStartAddress()");
    THROW_FORMAT(e);      
}

void CSCInstrumentType::flush_now_capture_store_cache( ) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::flush_now_capture_store_cache - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "flush_now_capture_store_cache()");
    THROW_FORMAT(e);    
}


void CSCInstrumentType::setCaptureStoreAddr( csc::VecMemAddr uiCapStorePtr ) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setCaptureStoreAddr - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setCaptureStoreAddr()");
    THROW_FORMAT(e);    
}

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
// This api gets the Pattern Failed status bit
void CSCInstrumentType::getSeqFailStatus(  bool& status)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getSeqFailStatus - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getSeqFailStatus()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::getTsetFset(csc::VecMemAddr starrAddr, csc::VecMemAddr endAddr,
                                   std::set<std::pair<csc::UINT32, csc::UINT32> >& setTsetFset)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getTsetFset - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getTsetFset()");
    THROW_FORMAT(e);
}

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
// This api start Pattern Generator
void CSCInstrumentType::startSequencer()
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::startSequencer - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "startSequencer()");
    THROW_FORMAT(e); 
}
    
void CSCInstrumentType::stopSequencer()
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::stopSequencer - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "stopSequencer()");
    THROW_FORMAT(e); 
}

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
// This api gets patterns running status
void CSCInstrumentType::getSeqRunStatus(bool &curr_status )
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getSeqRunStatus - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getSeqRunStatus()");
    THROW_FORMAT(e);         
}
void CSCInstrumentType::getMatchTimeOutStatus(CSC::DMD::CSCMatchStatus& status )
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getMatchTimeOutStatus - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getMatchTimeOutStatus()");
    THROW_FORMAT(e);         
} 
void CSCInstrumentType::setStopOnFail(bool bStop)

{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getSeqRunStatus - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getSeqRunStatus()");
    THROW_FORMAT(e);         
}

bool CSCInstrumentType::isStopOnFail()

{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getSeqRunStatus - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getSeqRunStatus()");
    THROW_FORMAT(e);         
    return false; // suppress compiler warning
}


// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
// This api gets patterns pause status
void CSCInstrumentType::getSeqPauseStatus( bool &curr_status )
    
{    
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getSeqPauseStatus - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getSeqPauseStatus()");
    THROW_FORMAT(e);         
}


// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation. 
void CSCInstrumentType::resume() 
{    
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::resume - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "resume()");
    THROW_FORMAT(e);         
}

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
void CSCInstrumentType::getFuncFailBrdList(std::vector<csc::UINT32> &param_in)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getFuncFailBrdList - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getFuncFailBrdList()");
    THROW_FORMAT(e); 
}

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
void CSCInstrumentType::getPPmuFailBrdList(std::vector<csc::UINT32> &param_in)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getPPmuFailBrdList - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getPPmuFailBrdList()");
    THROW_FORMAT(e);    
}



// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
void CSCInstrumentType::setFMemAddrPtr(csc::Slot slot, csc::FailMemAddr param_in)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setFMemAddrPtr - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setFMemAddrPtr()");
    THROW_FORMAT(e); 
}


// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//     
void CSCInstrumentType::getFMemAddrPtr(csc::Slot slot, csc::FailMemAddr & param_in )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getFMemAddrPtr - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getFMemAddrPtr()");
    THROW_FORMAT(e); 
}


// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
// This api gets the fail pin vector
void CSCInstrumentType::getFailPin(csc::Slot slot, csc::UINT32 &widthInByte,
                            csc::UINT08 *& pData, csc::UINT32 depth)
{
 
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getFailPin() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getFailPin()");
    THROW_FORMAT(e); 
}


// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
// This api gets the current failed
void CSCInstrumentType::getFailPin(csc::Slot slot, csc::UINT32 &widthInByte, 
                                   csc::UINT08 *& pData )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getFailPin() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getFailPin()");
    THROW_FORMAT(e); 
}

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
// This api gets the current failed
void CSCInstrumentType::getFailInfo(csc::Slot slot, 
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
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getFailINFO() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getFailInfo()");
    THROW_FORMAT(e); 
}

void CSCInstrumentType::getFailInfoFromDCM(csc::Slot slot, 
                                 csc::UINT32 depth, csc::UINT32 mc_num,
                                 bool *&failResult, CSCCompareState *&actual, 
                                 CSCCompareState *&expect, vector<csc::CycleCount> &cycleList, 
                                 csc::UINT32 &actualDepth,
                                 csc::UINT32 &chanStart,
                                 csc::UINT32 &chanEnd)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getFailInfoFromDCM() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getFailInfoFromDCM()");
    THROW_FORMAT(e); 
}

void CSCInstrumentType::getFailInfoFromDCM(csc::Slot slot, 
                                 csc::UINT32 depth, csc::UINT32 mc_num,
                                 bool *&failResult, CSCCompareState *&actual, 
                                 CSCCompareState *&expect, vector<csc::CycleCount> &cycleList, 
                                 vector<csc::VecMemAddr> &addList, csc::UINT32 &actualDepth,
                                 csc::UINT32 &chanStart,
                                 csc::UINT32 &chanEnd)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getFailInfoFromDCM() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getFailInfoFromDCM()");
    THROW_FORMAT(e); 
}

void CSCInstrumentType::getCapInfoFromDCM(csc::Slot slot, csc::UINT32 depth,
                                 map<int, VecMemAddr> &cycAddrMap,
                                 set<pair<UINT32, UINT32> > &tsetFset,
                                 map< VecMemAddr, csc::UINT32> &vmemPeriod
                                 )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getCycAddrInfoFromDCM() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getCycAddrInfoFromDCM()");
    THROW_FORMAT(e);
}

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
// This api gets the failed pin address vector
void CSCInstrumentType::getFailPinAdd(csc::Slot slot, 
                                      std::vector<csc::VecMemAddr>& param_in, 
                                      csc::UINT32 depth)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getFailPinAdd() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getFailPinAdd()");
    THROW_FORMAT(e);  
}


// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
// This api gets the failed pin address
void CSCInstrumentType::getFailPinAdd(csc::Slot slot, csc::VecMemAddr &failPinAddr ) 
{ 
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getFailPinAdd() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getFailPinAdd()");
    THROW_FORMAT(e);  
}


// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
// This api gets the failed cycle count vector
void CSCInstrumentType::getFailCycleCount(csc::Slot slot, std::vector<csc::CycleCount>& param_in, 
                                   csc::UINT32 depth )
{
 
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getFailCycleCount() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getFailCycleCount()");
    THROW_FORMAT(e);  
}


// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
// This api gets the current failed cycle count
void CSCInstrumentType::getFailCycleCount(csc::Slot slot, csc::CycleCount &cyclyCount )
                                          
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getFailCycleCount() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getFailCycleCount()");
    THROW_FORMAT(e);  
}
 


// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
// This api gets the number of fail counter
void CSCInstrumentType::getFailNumCounter(csc::Slot slot, csc::UINT32 &failNum )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getFailNumCounter() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getFailNumCounter()");
    THROW_FORMAT(e);     
}

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
// 
// This api set list of pin group data to SDC's LPG memory
bool CSCInstrumentType::setLPG( /*CSCSdcLPGChns &lpgChns */ )
{
    return false;
}

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//  
// This api gets list of pin group data from SDC's LPG memory
bool CSCInstrumentType::getLPG( /*const unsigned int grpNo, CSCSdcLPGChns &lpgChns*/ )
{
    return false;
}

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//  
bool CSCInstrumentType::getVRange (csc::SignalID sigID, double &range)
{
    return false;
}


// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
void CSCInstrumentType::getIRange (csc::SignalID sigID, double &range)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getIRange() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getIRange()");
    THROW_FORMAT(e);    
    
}


// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
// Need to check if HW will support this feature.
// Return collection of failing sites. 
bool CSCInstrumentType::getFailedSites (std::vector<unsigned int> &failSites)
{
    return false;
}


// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
void CSCInstrumentType::setPPmuForceMode (csc::SignalID sigID, const enum CSCForceMode Fmode)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setPPmuForceMode() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setPPmuForceMode()");
    THROW_FORMAT(e);    

}

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
void CSCInstrumentType::setPPmuForceModeMultiChannel (int brdIndex, int VPMaddress, const enum CSCForceMode Fmode)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setPPmuForceModeMultiChannel() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setPPmuForceModeMultiChannel()");
    THROW_FORMAT(e);

}


// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
void CSCInstrumentType::getPPmuForceMode (csc::SignalID sigID, enum CSCForceMode &Fmode)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getPPmuForceMode() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getPPmuForceMode()");
    THROW_FORMAT(e);    
    
}


// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
void CSCInstrumentType::enableVClamp (csc::SignalID sigID)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::enableVClamp() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "enableVClamp()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::dcLevelsEnableVClamp (csc::SignalID sigID)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::enableVClamp() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "enableVClamp()");
    THROW_FORMAT(e);    
}


// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
void CSCInstrumentType::disableVClamp (csc::SignalID sigID)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::disableVClamp() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "disableVClamp()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::dcLevelsDisableVClamp (csc::SignalID sigID)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::disableVClamp() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "disableVClamp()");
    THROW_FORMAT(e);    
}


// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
void CSCInstrumentType::enableComparator (csc::SignalID sigID)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::enableComparator() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "enableComparator()");
    THROW_FORMAT(e);    
}


// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
void CSCInstrumentType::disableComparator (csc::SignalID sigID)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::disableComparator() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "disableComparator()");
    THROW_FORMAT(e);    
}

// It always throws an error since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
void CSCInstrumentType::disableEdges (csc::SignalID sigID)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::disableEdges() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "disableEdges()");
    THROW_FORMAT(e);    
}

// It always throws an error since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
void CSCInstrumentType::enableEdges (csc::SignalID sigID)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::enableEdges() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "enableEdges()");
    THROW_FORMAT(e);    
}

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
CSCCmpStatus CSCInstrumentType::getComparatorStatus (csc::SignalID sigID){
    CSCErrorServicesInstrTypeNotSupportAPIException e("");
    e.setFormattedMessage(e.getFormat(), "getComparatorStatus()");
    THROW_FORMAT(e);    
  return CMP_DISABLE; // suppress compiler warning
}

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
void CSCInstrumentType::connectPPmu (csc::SignalID sigID)    
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::connectPPmu() - This API is not supported on specified instrument");
    e.setFormattedMessage(e.getFormat(), "connectPPmu()");
    THROW_FORMAT(e);    
    
}


// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
void CSCInstrumentType::disconnectPPmu (csc::SignalID sigID)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::disconnectPPmu() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "disconnectPPmu()");
    THROW_FORMAT(e);    
    
}
   

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
void CSCInstrumentType::connectPPmuByPattern (csc::SignalID sigID)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::connectPPmuByPattern() - This API is not supported on specified instrument");
    e.setFormattedMessage(e.getFormat(), "connectPPmuByPattern()");
    THROW_FORMAT(e);    
}

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
void CSCInstrumentType::turnOnPPmu (csc::SignalID sigID, bool clearTightLoop)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::turnOnPPmu() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "turnOnPPmu()");
    THROW_FORMAT(e);    
    
}


// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
void CSCInstrumentType::turnOffPPmu (csc::SignalID sigID, bool setTightLoop)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::turnOffPPmu() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "turnOffPPmu()");
    THROW_FORMAT(e);    
    
}


// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
void CSCInstrumentType::getPPmuFailStatus (csc::SignalID sigID, CSCControlFlags& failstatus)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getPPmuFailStatus() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getPPmuFailStatus()");
    THROW_FORMAT(e);    
    
}


// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.      
//
// Get collection of all fail singals of all sites
bool CSCInstrumentType::getFailSignals (csc::UINT32 siteNum, std::vector<csc::SignalID>&FailSignals )
{
    return false;
}

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.
// To set V High limit level. 
void CSCInstrumentType::setVIH(csc::SignalID sigID, const double range, const double vih) 
     
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setVIH() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setVIH()");
    THROW_FORMAT(e);    
    
}

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.
void CSCInstrumentType::getVIH (csc::SignalID sigID, double &vih)
     
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getVIH() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getVIH()");
    THROW_FORMAT(e);    
}


// To set V High limit level. 
// Need to check: if setDCLevels() will handle this ??? But still keep this one.
// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.
void CSCInstrumentType::setVIL(csc::SignalID sigID, const double range, const double vil)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setVIL() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setVIL()");
    THROW_FORMAT(e);    
}

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.
void CSCInstrumentType::getVIL (csc::SignalID sigID, double &vil)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getVIL() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getVIL()");
    THROW_FORMAT(e);    
}

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.
// To set V High limit level. 
void CSCInstrumentType::setVOH(csc::SignalID sigID, const double range, const double voh)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setVOH() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setVOH()");
    THROW_FORMAT(e);    
}

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.
void CSCInstrumentType::getVOH (csc::SignalID sigID, double &voh)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getVOH() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getVOH()");
    THROW_FORMAT(e);    
}

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.
// To set V High limit level. 
void CSCInstrumentType::setVOL(csc::SignalID sigID, const double range, const double vol)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setVOL() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setVOL()");
    THROW_FORMAT(e);    
}

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.
void CSCInstrumentType::getVOL (csc::SignalID sigID, double &vol)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getVOL() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getVOL()");
    THROW_FORMAT(e);    
}

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.
// To set V High limit level. 
void CSCInstrumentType::setVForce(csc::SignalID sigID, const double range, const double vForce)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setVForce() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setVForce()");
    THROW_FORMAT(e);    
}

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.
void CSCInstrumentType::getVForce (csc::SignalID sigID, double &vForce)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getVForce() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getVForce()");
    THROW_FORMAT(e);    
}

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.
// To set V High limit level. 
void CSCInstrumentType::setIForce(csc::SignalID sigID, const double range, const double iForce)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setIForce() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setIForce()");
    THROW_FORMAT(e);    
}

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.
void CSCInstrumentType::getIForce (csc::SignalID sigID, double &iForce)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getIForce() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getIForce()");
    THROW_FORMAT(e);    
}

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.
// To set V High limit level. 
void CSCInstrumentType::setVClampHi(csc::SignalID sigID, const double range, const double vClampHi)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setVClampHi() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setVClampHi()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::dcLevelsSetVClampHi(csc::SignalID sigID, const double range, const double vClampHi)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setVClampHi() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setVClampHi()");
    THROW_FORMAT(e);    
}


// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.
void CSCInstrumentType::getVClampHi (csc::SignalID sigID, double &vClampHi)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getVClampHi() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getVClampHi()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::dcLevelsGetVClampHi (csc::SignalID sigID, double &vClampHi)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getVClampHi() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getVClampHi()");
    THROW_FORMAT(e);    
}

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.
// To set V High limit level. 
void CSCInstrumentType::setVClampLo(csc::SignalID sigID, const double range, const double vClampLo)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setVClampLo() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setVClampLo()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::dcLevelsSetVClampLo(csc::SignalID sigID, const double range, const double vClampLo)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setVClampLo() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setVClampLo()");
    THROW_FORMAT(e);    
}

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.
void CSCInstrumentType::getVClampLo (csc::SignalID sigID, double &vClampLo)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getVClampLo() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getVClampLo()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::dcLevelsGetVClampLo (csc::SignalID sigID, double &vClampLo)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getVClampLo() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getVClampLo()");
    THROW_FORMAT(e);    
}

////////////////////////////////////////////////////////////////
// Gemini Timing
//
////////////////////////////////////////////////////////////////

void CSCInstrumentType::setFormatLogic(csc::SignalID sigID, int offset, fmtLgcMem& ram0, fmtLgcMem& ram1)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setFormatLogic() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getVClampLo()");
    THROW_FORMAT(e);    
}

		              
// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.									  
bool CSCInstrumentType::setDriveTime(csc::SignalID sigID, const int tsetNum, 
		                             const int edgeNum, const csc::TimingValue drTime)
{
    return false;
}
								  

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.
bool CSCInstrumentType::getDriveTime(csc::SignalID sigID, const int tsetNum, 
		                             const int edgeNum, csc::TimingValue &drTime)
{
    return false;
}


// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.
bool CSCInstrumentType::setCompareTime(csc::SignalID sigID, const int tsetNum, 
                                       const csc::TimingValue cmpTime)
{
    return false;
}


// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.
bool CSCInstrumentType::getCompareTime(csc::SignalID sigID, const int tsetNum, 
                                       csc::TimingValue &cmpTime)
{
    return false;
}


// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.
void CSCInstrumentType::setPeriod(const int tsetNum, const csc::PeriodValue period)
{
  CSCErrorServicesInstrTypeNotSupportAPIException e("");
  e.setFormattedMessage(e.getFormat(), "setPeriod(const int, const csc::PeriodValue)");
  THROW_FORMAT(e);
}


// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.
void CSCInstrumentType::getPeriod(const int tsetNum, csc::PeriodValue& period)
{
  CSCErrorServicesInstrTypeNotSupportAPIException e("");
  e.setFormattedMessage(e.getFormat(), "getPeriod(const int, const csc::PeriodValue&)");
  THROW_FORMAT(e);
}

////////////////////////////////////////////////////////////////
// DPIN96 Timing
//
////////////////////////////////////////////////////////////////
// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.
void CSCInstrumentType::setPeriod(const int tsetNum, const csc::UINT32 period)
{
  CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setPeriod() - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "setPeriod()");
  THROW_FORMAT(e);
}


// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.
void CSCInstrumentType::getPeriod(const int tsetNum, csc::UINT32& period)
{
  CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getPeriod() - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "getPeriod()");
  THROW_FORMAT(e);
}

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.
void CSCInstrumentType::loadPeriod(std::vector<csc::UINT32>& PeriodList)
{
  CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::loadPeriod() - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "loadPeriod()");
  THROW_FORMAT(e);
}

void CSCInstrumentType::setTiming(csc::SignalID sigID, 
                                  int offset, 
                                  int edgeNum, 
                                  const csc::UINT32 edgePlacement)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setTiming() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setTiming()");
    THROW_FORMAT(e); 
}


void CSCInstrumentType::setTiming_waveform(csc::SignalID sigID, 
                                  int offset, 
                                  int edgeNum, 
                                  const csc::UINT32 edgePlacement)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setTiming_waveform() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setTiming()");
    THROW_FORMAT(e); 
}


void CSCInstrumentType::getTiming(csc::SignalID sigID, 
                                  int offset, 
                                  int edgeNum, 
                                  csc::UINT32& edgePlacement)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getTiming() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getTiming()");
    THROW_FORMAT(e); 
}

void CSCInstrumentType::setFormat(csc::SignalID sigID,
                                  int offset,
                                  csc::UINT32 format){
  CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setFormat() - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "setFormat()");
  THROW_FORMAT(e); 
}


void CSCInstrumentType::getFormat(csc::SignalID sigID,
                                  int offset,
                                  csc::UINT32& format){
  CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getFormat() - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "getFormat()");
  THROW_FORMAT(e); 
}

void CSCInstrumentType::loadEdgePlacement(csc::SignalID sigID, 
                                          csc::UINT32 edge,
                                          std::vector<csc::UINT32>& EPList)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::loadEdgePlacement() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "loadEdgePlacement()");
    THROW_FORMAT(e); 
}

void CSCInstrumentType::loadFormat(csc::SignalID sigID, 
                                   std::vector<csc::UINT32>& FormatList)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::loadFormat() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "loadFormat()");
    THROW_FORMAT(e); 
}

void CSCInstrumentType::setPinFailMode(csc::SignalID sigID, csc::UINT32 mode) {
  CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setPinFailMode() - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "setPinFailMode()");
  THROW_FORMAT(e); 
}

void CSCInstrumentType::setActivePeriodRatio(const long double ratio) {
  CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setActivePeriodRatio() - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "setActivePeriodRatio()");
  THROW_FORMAT(e);
}

void CSCInstrumentType::getActivePeriodRatio(long double &ratio) {
  CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getActivePeriodRatio() - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "getActivePeriodRatio()");
  THROW_FORMAT(e);
}

void CSCInstrumentType::getActiveTimingPeriodLSB(double &lsb) {
  CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getActiveTimingPeriodLSB() - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "getActiveTimingPeriodLSB()");
  THROW_FORMAT(e);
}

void CSCInstrumentType::getActivePeriodExpLSB(double &exp_lsb) {
  CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getActivePeriodExpLSB() - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "getActivePeriodExpLSB()");
  THROW_FORMAT(e);
}

//end DPIN96 Timing stuff

void CSCInstrumentType::setResistiveLoad(csc::SignalID sigID, const double rLoad) {
  CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setResistiveLoad() - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "setResistiveLoad()");
  THROW_FORMAT(e); 
}

void CSCInstrumentType::setPPmuVHighLimit(csc::SignalID sigID, const double range, const double level)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setPPmuVHighLimit() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setPPmuVHighLimit()");
    THROW_FORMAT(e);    
    
}

void CSCInstrumentType::setPPmuVHighLimit(csc::SignalID sigID, const double range, const double level,
                                          csc::UINT32 siteNum )
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setPPmuVHighLimit_chan() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setPPmuVHighLimit()");
    THROW_FORMAT(e);    
    
}


void CSCInstrumentType::getPPmuVHighLimit (csc::SignalID sigID, double &limit)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getPPmuVHighLimit() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getPPmuVHighLimit()");
    THROW_FORMAT(e);    

}


void CSCInstrumentType::getPPmuVHighLimit (csc::SignalID sigID, double &limit, csc::UINT32 siteNum)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getPPmuVHighLimit() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getPPmuVHighLimit()");
    THROW_FORMAT(e);    



} 

void CSCInstrumentType::setPPmuVLowLimit (csc::SignalID sigID, const double range, const double level)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setPPmuVLowLimit() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setPPmuVLowLimit()");
    THROW_FORMAT(e);    
    
}

void CSCInstrumentType::setPPmuVLowLimit(csc::SignalID sigID, const double range, const double level,
                                         csc::UINT32 siteNum )
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setPPmuVLowLimit_chan() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setPPmuVLowLimit()");
    THROW_FORMAT(e);    
    
}


void CSCInstrumentType::getPPmuVLowLimit (csc::SignalID sigID, double &limit)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getPPmuVLowLimit() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getPPmuVLowLimit()");
    THROW_FORMAT(e);    
    
}


void CSCInstrumentType::getPPmuVLowLimit (csc::SignalID sigID, double &limit, csc::UINT32 siteNum)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getPPmuVLowLimit() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getPPmuVLowLimit()");
    THROW_FORMAT(e);    
 

} 
void CSCInstrumentType::setPPmuIHighLimit (csc::SignalID sigID, const double range, const double limit)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setPPmuIHighLimit() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setPPmuIHighLimit()");
    THROW_FORMAT(e);    
    
}

void CSCInstrumentType::getPPmuIHighLimit (csc::SignalID sigID, double &limit)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getPPmuIHighLimit() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getPPmuIHighLimit()");
    THROW_FORMAT(e);    
    
}

void CSCInstrumentType::setPPmuILowLimit (csc::SignalID sigID, const double range, const double limit)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setPPmuILowLimit() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setPPmuILowLimit()");
    THROW_FORMAT(e);    
    
}

void CSCInstrumentType::getPPmuILowLimit (csc::SignalID sigID, double &limit)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getPPmuILowLimit() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getPPmuILowLimit()");
    THROW_FORMAT(e);    
    
}

void CSCInstrumentType::setForcePattern (csc::SignalID sigID)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setForcePattern() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setForcePattern()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::setForceHold (csc::SignalID sigID)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setForceHold() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setForcePattern()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::getDriveVRange (csc::SignalID sigID, double &range)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getDriveVRange() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getDriveVRange()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::getCompareVRange (csc::SignalID sigID, double &range)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getCompareVRange() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getCompareVRange()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::dcLevelsGetForceClampVRange (csc::SignalID sigID, double &range)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getForceClampVRange() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getForceClampVRange()");
    THROW_FORMAT(e);    
}
void CSCInstrumentType::getForceClampVRange (csc::SignalID sigID, double &range)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getForceClampVRange() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getForceClampVRange()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::setApplyCalWithPpmuRangeChange( bool state, bool setToMidrange )
     
{
    
}

void CSCInstrumentType::getPPmuLimitVRange (csc::SignalID sigID, double &range)
     
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getPPmuLimitVRange() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getPPmuLimitVRange()");
    THROW_FORMAT(e);    
    
}

void CSCInstrumentType::getPinFailBits(csc::Slot slot,
                        csc::UINT32 &widthInByte, csc::UINT08 *& pData  )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getPinFailBits() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getPinFailBits()");
    THROW_FORMAT(e);       
}

void CSCInstrumentType::getCumPinFail(csc::Slot slot,
                        csc::UINT32 &widthInByte, csc::UINT08 *& pData  )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getCumPinFail() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getCumPinFail()");
    THROW_FORMAT(e);       
}

void CSCInstrumentType::setIClamp (csc::SignalID sigID, const double range, const double clamp)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setIClamp() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setIClamp()");
    THROW_FORMAT(e);        
}

void CSCInstrumentType::getIClamp (csc::SignalID sigID, double &clamp)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getIClamp() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getIClamp()");
    THROW_FORMAT(e);    
    
}

void CSCInstrumentType::getPPmuPassFailRawData(csc::Slot slotNum, csc::UINT32* arrRawData)
     
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getPPmuPassFailRawData() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getPPmuPassFailRawData()");
    THROW_FORMAT(e);    
    
}

csc::UINT32 CSCInstrumentType::getChannelCount()
     
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getChannelCount() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getChannelCount()");
    THROW_FORMAT(e);        
    return 0; // suppress compiler warning
}

void CSCInstrumentType::getBrdList(std::vector<csc::UINT32>& brdList)
     
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getBrdList() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getBrdList()");
    THROW_FORMAT(e);        
}


bool CSCInstrumentType::getFirstSiteChanBySig(csc::SignalID sigID,  
                                       int &brdIndex, 
                                       csc::Channel &chanNum)
{
  std::vector<csc::Site> *qualifiedSites;

  // get list of qualify site from RsMap.  
  qualifiedSites = m_pRsMap->getQualifiedSites();

  return _getFirstSiteChanBySig( qualifiedSites, sigID, brdIndex, chanNum);
}

bool CSCInstrumentType::getSpecifiedSiteChanBySig(
				       csc::UINT32 siteNum,
				       csc::SignalID sigID,  
                                       int &brdIndex, 
                                       csc::Channel &chanNum)
{
  std::vector<csc::Site> qualifiedSites;
  qualifiedSites.push_back( siteNum );

  return _getFirstSiteChanBySig( &qualifiedSites, sigID, brdIndex, chanNum);
}

bool CSCInstrumentType::_getFirstSiteChanBySig(
                                       std::vector<csc::Site> *qualifiedSites,
                                       csc::SignalID sigID,  
                                       int &brdIndex, 
                                       csc::Channel &chanNum)
{
    csc::ResID  resID = 0;
    CSCRM_ResourceInfo *pResInfo;
    std::vector<CSCRM_ResChannelPair*>* pPairList;
    /****
    std::vector<csc::Site> *qualifiedSites;
    ****/
    csc::Site siteNum;
    
    /****
    // get list of qualify site from RsMap.  
    qualifiedSites = m_pRsMap->getQualifiedSites();
    ****/

    // get the first qualified site
    if (qualifiedSites->empty()){        
        CSCErrorServicesInvalidResInfoException e("CInstrumentType::getFirstSiteChanBySig() - Can't get qualified sites.");
        e.setFormattedMessage(e.getFormat(), "getFirstSiteChanBySig()");
        THROW_FORMAT(e);        
    }


    vector<csc::Site>::const_iterator siteItor = qualifiedSites->begin ( );
    for ( ; siteItor != qualifiedSites->end ( ); ++siteItor ) {
	siteNum = *siteItor;
	// Get Resource and channel pair list.
	pPairList = m_pRsMap->getResChannel(sigID, siteNum);
	if( 0 != pPairList ) break;
    }

    if(!pPairList) {
	return false;
    }

    // Get resource id of first res/chan pair to get slot number.
    resID = (*pPairList)[0]->getResource();
    chanNum = (*pPairList)[0]->getChannel();
                           
    pResInfo = m_pRsMap->getResourceInfoByID(resID);
    if(!pResInfo) {
        return false;
    }

    brdIndex = pResInfo->getSlot(); // it's the absolute slot number
    return true;
}


/*
 * This routine gets the channels for a given signal id in a given site.
 */
void CSCInstrumentType::getAsigGroupChannelsForAsite ( csc::SignalID          sigGroupID,
						       int                    siteNum, 
						       SlotChannelList& siteChannels )
{
    ResourceMapUtil::getAsigGroupChannelsForAsite ( sigGroupID, siteNum, siteChannels );
}

/*
 * This routine gets all the channels in the active sites associated with a given signal id.
 */
void CSCInstrumentType::getChannelsOfSigGroupfromResMap ( csc::SignalID          sigGroupID,
							  SlotChannelsMap& slotChannelsMap )
{
    ResourceMapUtil::getChannelsOfSigGroupfromResMap(sigGroupID, slotChannelsMap);
}


void CSCInstrumentType::getMatchModeStatus(bool &status) 
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getMatchModeStatus() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getMatchModeStatus()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::disableMasterMask() 
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::disableMasterMask() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "disableMasterMask()");
    THROW_FORMAT(e);   

}

void CSCInstrumentType::getSeqCurrentAddress(csc::SeqMemAddr &currAddr  )
         
{
   CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getSeqCurrentAddress(() - This API is not supported on specified instrument.");
   e.setFormattedMessage(e.getFormat(), "getSeqCurrentAddress()");
   THROW_FORMAT(e);

}
 void CSCInstrumentType::setIRange (csc::SignalID sigID, const double range)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setIRange() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setIRange()");
    THROW_FORMAT(e);        
}

void CSCInstrumentType::setMeasFilter (csc::SignalID sigID, const double time)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setMeasFilter() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setMeasFilter()");
    THROW_FORMAT(e);        
}


void CSCInstrumentType::getMeasFilter (csc::SignalID sigID, double &time)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getMeasFilter() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getMeasFilter()");
    THROW_FORMAT(e);        
}

void CSCInstrumentType::setMeasParam (
       csc::SignalID,
       csc::UINT32 loc,
       double delay,
       double sampleInterval,
       csc::UINT32 numOfSamples)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setMeasParam() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setMeasParam()");
    THROW_FORMAT(e);        
}

void CSCInstrumentType::getMeasParam (
       csc::SignalID,
       csc::UINT32 loc,
       double &delay,
       double &sampleInterval,
       csc::UINT32 &numOfSamples)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getMeasParam() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getMeasParam()");
    THROW_FORMAT(e);        
}


void CSCInstrumentType::connectOutPut(csc::SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::turnOn() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "connectOutPut()");
    THROW_FORMAT(e);        
}

void CSCInstrumentType::disConnectOutPut(csc::SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::turnOff() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "disConnectOutPut()");
    THROW_FORMAT(e);        
}

void CSCInstrumentType::readADCDataViaRAM(
    csc::UINT32 slot,
    csc::UINT32 &numOfData,
    double *&data)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::readADCDataViaRAM() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "readADCDataViaRAM()");
    THROW_FORMAT(e);        

}

void CSCInstrumentType::startMeas(
    csc::SignalID sigID,
    csc::UINT32 locationIndex)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::startMeas() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "startMeas()");
    THROW_FORMAT(e);        

}

double CSCInstrumentType::getMeasData(
    csc::SignalID sigID,
    csc::Site siteNum)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::getMeasData() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getMeasData()");
    THROW_FORMAT(e);        
    return 0.0; // suppress compiler warning
}

csc::UINT32 CSCInstrumentType::getCurParamIndex(
    csc::SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::getCurParamIndex() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getCurParamIndex()");
    THROW_FORMAT(e);        
    return 0; // suppress compiler warning
}


void CSCInstrumentType::checkOverCurrentSrcLatch()
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::checkOverCurrentSrcLatch() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "checkOverCurrentSrcLatch()");
    THROW_FORMAT(e);        
}

void CSCInstrumentType::getOverCurrentSrcLatchViaReg(
    csc::UINT32 slot,
    csc::UINT32 &data)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getOverCurrentSrcLatchViaReg() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getOverCurrentSrcLatchViaReg()");
    THROW_FORMAT(e);        
}

bool CSCInstrumentType::getOverCurrentLatchStatus(
    csc::SignalID sigID,
    csc::Site siteNum)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getOverCurrentLatchStatus() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getOverCurrentLatchStatus()");
    THROW_FORMAT(e);        
    return false; // suppress compiler warning
}

CSCConnectStatus CSCInstrumentType::getOutPutConnectStatus (
    csc::SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getOutPutConnectStatus() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getDPSOn()");
    THROW_FORMAT(e);        
    return UNKNOWN_CONNECTSTATUS; // suppress compiler warning
}


void CSCInstrumentType::setMeasVRange (csc::SignalID sigID, double range)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setMeasVRange() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setMeasVRange()");
    THROW_FORMAT(e);        
}

double CSCInstrumentType::getMeasVRange (csc::SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getMeasVRange() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getMeasVRange()");
    THROW_FORMAT(e);        
    return 0.0; // suppress compiler warning
}



void CSCInstrumentType::setupADC (csc::SignalID sigID, csc::UINT32 nSamples, double fDelay, 
    					bool bAverage, double fConversionTime )
{

    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setupADC() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setupADC()");
    THROW_FORMAT(e);        

}

void CSCInstrumentType::setupADC ( int brdIndex, int nSiteCount, csc::UINT32 *setSiteBit, csc::UINT32 nSamples, 
					double fDelay, bool bAverage, double fConversionTime )
{

    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setupADC() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setupADC()");
    THROW_FORMAT(e);        

}

void CSCInstrumentType::setupADCMultiChannel ( int brdIndex, csc::UINT32 nSamples, double fDelay, bool bAverage, double fConversionTime )
{

    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setupADC() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setupADCMultiChannel()");
    THROW_FORMAT(e);        

}

csc::UINT32 CSCInstrumentType::getFIFOCount (csc::SignalID sigID )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getFIFOCount() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getFIFOCount()");
    THROW_FORMAT(e);        
    return 0; // suppress compiler warning
}

void CSCInstrumentType::clearMeasurements ( csc::SignalID sigID )
{

    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::clearMeasurements() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "clearMeasurements()");
    THROW_FORMAT(e);        

}

void CSCInstrumentType::connectADC (csc::UINT32 sigID) 
    
{

    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::connectADC() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "connectADC()");
    THROW_FORMAT(e);        

}

void CSCInstrumentType::connectMultipleADC (csc::UINT32 sigID) 
    
{

    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::connectMultipleADC() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "connectMultipleADC()");
    THROW_FORMAT(e);        

}

void CSCInstrumentType::connectMultipleADC (std::map<int, csc::Channel> &connectToAdcMap)
    
{

    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::connectMultipleADC() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "connectMultipleADC()");
    THROW_FORMAT(e);        

}

void CSCInstrumentType::connectADCMultiChannel (int nBoard, int VPMaddress)
    
{

    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::connectMultipleADC() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "connectMultipleADC()");
    THROW_FORMAT(e);        

}

void CSCInstrumentType::connectADCMultiChannel ( int nBoard, std::map<int, double*> &instanceValue, std::map<int, int> &instanceNchannel)
    
{

    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::connectMultipleADC() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "connectMultipleADC()");
    THROW_FORMAT(e);        

}

void CSCInstrumentType::disconnectADC (csc::UINT32 sigID) 
    
{

    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::disconnectADC() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "disconnectADC()");
    THROW_FORMAT(e);        

}

void CSCInstrumentType::disconnectMultipleADC (csc::UINT32 sigID) 
    
{

    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::disconnectMultipleADC() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "disconnectMultipleADC()");
    THROW_FORMAT(e);        

}

void CSCInstrumentType::disconnectMultipleADC (std::map<int, csc::Channel> &disconnectFromAdcMap)
    
{

    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::disconnectMultipleADC() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "disconnectMultipleADC()");
    THROW_FORMAT(e);        

}

void CSCInstrumentType::startADCConversion(csc::UINT32 sigID) 
    
{

    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::startADCConversion() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "startADCConversion()");
    THROW_FORMAT(e);        

}

void CSCInstrumentType::startADCConversion() 
    
{

    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::startADCConversion() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "startADCConversion()");
    THROW_FORMAT(e);        

}

void CSCInstrumentType::startMultipleADCConversion( std::map<int, csc::Channel> &startAdcMap ) 
{

    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::startMultipleADCConversion() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "startMultipleADCConversion()");
    THROW_FORMAT(e);        
}

void CSCInstrumentType::startADCMultiChannel(int nBoard, int method)
{

    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::startMultipleADCConversion() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "startMultipleADCConversion()");
    THROW_FORMAT(e);        
}

void CSCInstrumentType::getADCMeasResult(csc::UINT32 sigID, double &result) 
    
{

    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getADCMeasResult() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getADCMeasResult()");
    THROW_FORMAT(e);        
}

void CSCInstrumentType::getADCMeasResult(double &result) 
    
{

    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getADCMeasResult() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getADCMeasResult()");
    THROW_FORMAT(e);        
}

void CSCInstrumentType::getADCMeasResult(csc::UINT32 sigID, std::vector< double > &result)
    
{

    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getADCMeasResult() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getADCMeasResult()");
    THROW_FORMAT(e);        
}

void CSCInstrumentType::getADCMeasResult( std::vector< double > &result)
    
{

    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getADCMeasResult() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getADCMeasResult()");
    THROW_FORMAT(e);        
}

void CSCInstrumentType::getMultipleADCMeasResult( std::map<int, double * > &aBoardVal )
{

    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getMultipleADCMeasResult() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getMultipleADCMeasResult()");
    THROW_FORMAT(e);        
}

void CSCInstrumentType::getMultipleADCMeasResult( std::map<int, std::vector< double > * > &aBoardVal )
{

    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getMultipleADCMeasResult() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getMultipleADCMeasResult()");
    THROW_FORMAT(e);        
}

void CSCInstrumentType::getADCMeasMultiChannel( int board, std::map< int, double* > &instanceValue )
{

    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getADCMeasMultiChannel() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getADCMeasMultiChannel()");
    THROW_FORMAT(e);        
}

void CSCInstrumentType::getConnectedADCSignals(set<csc::SignalID>  &sigIDList) 
    
{

    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getConnectedADCSignals() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getConnectedADCSignals()");
    THROW_FORMAT(e);        
}


// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.
bool CSCInstrumentType::setTriggerCondition(const CSCCaptureTrigCond condition, const csc::UINT32 value)
{
    return false;
}

// It always return 'False' since the implementation is in the child class. If somehow caller 
// gets into here, it means that board type instrument doesn't support this operation.
bool CSCInstrumentType::setCaptureMode(const CSCCaptureMode mode)
{
    return false;
}

bool CSCInstrumentType::getCaptureMode(CSCCaptureMode &mode)
{
    return false;
}

void CSCInstrumentType::getPPmuFailSignals(csc::SignalID sigID, std::vector<csc::SignalID>& failSignalList)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getPPmuFailSignals() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getPPmuFailSignals()");
    THROW_FORMAT(e);    
    
}


void CSCInstrumentType::getPPmuFailSites (csc::SignalID sigID, std::vector<csc::Site>& failSiteList )
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getPPmuFailSites() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getPPmuFailSites()");
    THROW_FORMAT(e);    
    
}


void CSCInstrumentType::getPPmuFailStatusBySite (csc::SignalID sigID, csc::Site siteNum, CSCControlFlags& failStatus )
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getPPmuFailStatusBySite() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getPPmuFailStatusBySite()");
    THROW_FORMAT(e);    
    
}


void CSCInstrumentType::setVIHH(csc::SignalID sigID, const double range, const double vihh) 
     
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setVIHH() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setVIHH()");
    THROW_FORMAT(e);    
    
}


void CSCInstrumentType::getVIHH(csc::UINT32 sigID, double &vihh) 
     
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getVIHH() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getVIHH()");
    THROW_FORMAT(e);    
    
}


void CSCInstrumentType::setDriveModeVIHH(csc::UINT32 sigID) 
     
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setDriveModeVIHH() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setDriveModeVIHH()");
    THROW_FORMAT(e);    
    
}


void CSCInstrumentType::getPathResistance (csc::SignalID sigID, double &resistance,
                                           bool &bApply)
     
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getPathResistance() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getPathResistance()");
    THROW_FORMAT(e);    
 
}

void CSCInstrumentType::getPathResistance (
                                            csc::SignalID sigID, 
                                            double &resistance,
                                            bool   &bApply, 
                                            csc::UINT32 siteNum)
     
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getPathResistance() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getPathResistance()");
    THROW_FORMAT(e);    
 
}

void CSCInstrumentType::getPathResisMask( csc::SignalID sigID,
                                           bool &bApply )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getPathResisMask() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getPathResisMask()");
    THROW_FORMAT(e);    

}

void CSCInstrumentType::getPathResisMask( csc::SignalID sigID,
                                          bool &bApply,
                                          csc::UINT32 siteNum )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getPathResisMask() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getPathResisMask()");
    THROW_FORMAT(e);    

}


void CSCInstrumentType::setPathResisMask( csc::SignalID sigID,
                                           bool bApply )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setPathResisMask() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setPathResisMask()");
    THROW_FORMAT(e);    

}

void CSCInstrumentType::setPathResisMask( csc::SignalID sigID, 
                                          bool bApply,  
                                          csc::UINT32 siteNum )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setPathResisMask() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setPathResisMask()");
    THROW_FORMAT(e);    

}

void CSCInstrumentType::setDriveModeHiZ(csc::UINT32 sigID) 
     
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setDriveModeHiZ() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setDriveModeHiZ()");
    THROW_FORMAT(e);    
    
}


void CSCInstrumentType::getDriveMode(csc::UINT32 sigID, CSCDriveMode &drMode) 
     
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getDriveMode() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getDriveMode()");
    THROW_FORMAT(e);    
    
}

void CSCInstrumentType::getPPmuFailSignalsBySite (csc::SignalID sigID, 
                                                 csc::Site siteNum, 
                                                 std::vector<csc::SignalID>& failSignalList ) 
     
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getPPmuFailStatusBySite() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getPPmuFailStatusBySite()");
    THROW_FORMAT(e);    
    
}

void CSCInstrumentType::getDriverStatus (csc::SignalID sigID, CSCDriverStatus &drStatus) 
     
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getDriverStatus() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getDriverStatus()");
    THROW_FORMAT(e);    
    
}


void CSCInstrumentType::getVClampStatus (csc::SignalID sigID, CSCVClampStatus &vcStatus) 
     
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getVClampStatus() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getVClampStatus()");
    THROW_FORMAT(e);    
    
}

void CSCInstrumentType::dcLevelsGetVClampStatus (csc::SignalID sigID, CSCVClampStatus &vcStatus) 
     
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getVClampStatus() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getVClampStatus()");
    THROW_FORMAT(e);    
    
}


void CSCInstrumentType::getPPmuStatus (csc::SignalID sigID, CSCPinPMUStatus& ppmuStatus) 
     
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getPPmuStatus() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getPPmuStatus()");
    THROW_FORMAT(e);        
}


void CSCInstrumentType::getPPmuConnectStatus (csc::SignalID sigID, CSCConnectStatus &conStatus) 
     
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getPPmuConnectStatus() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getPPmuConnectStatus()");
    THROW_FORMAT(e);        
}

void CSCInstrumentType::connectPPmuCalBus (csc::SignalID sigID)   
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::connectPPmuCalBus() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "connectPPmuCalBus()");
    THROW_FORMAT(e);        
}

void CSCInstrumentType::disconnectPPmuCalBus (csc::SignalID sigID)   
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::disconnectPPmuCalBus() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "disconnectPPmuCalBus()");
    THROW_FORMAT(e);        
}

/*
void CSCInstrumentType::addSeqBuffer(const csc::ResID resID, const VecMemAddr startAddr, 
                                     char* pBuffer, UINT32 uiBufSize)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::addSeqBuffer() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "addSeqBuffer()");
    THROW_FORMAT(e);        
}

void CSCInstrumentType::getSeqBuffers(const csc::ResID resID, map<VecMemAddr, BufSizePair*>& mapBuffers)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getSeqBuffers() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getSeqBuffers()");
    THROW_FORMAT(e);        
}

void CSCInstrumentType::modifySeqBuffer(const csc::ResID resID, const VecMemAddr startAddr, char* pBuffer, UINT32 uiBufSize)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::modifySeqBuffer() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "modifySeqBuffer()");
    THROW_FORMAT(e);        
}

void CSCInstrumentType::clearSeqBuffers()
{
}
*/

void CSCInstrumentType::forceOverrideDriver(csc::SignalID sigID)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::forceOverrideDriver() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "forceOverrideDriver()");
    THROW_FORMAT(e);    
}

// followings are for VIS16 funcitons
void CSCInstrumentType::trigger(csc::SignalID sigGroupID, unsigned int mask) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::trigger() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "trigger()");
    THROW_FORMAT(e);        
}

void CSCInstrumentType::resetTriggerMonitor(SignalID sigGroupID, CSCEventType trigType)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::resetTriggerMonitor() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "resetTriggerMonitor()");
    THROW_FORMAT(e);        
}

bool CSCInstrumentType::isTriggered(SignalID sigGroupID, CSCEventType trigType)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::isTriggered() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "isTriggered()");
    THROW_FORMAT(e);        
    return false; // suppress compiler warning
}

void CSCInstrumentType::getMeasuredValue(csc::SignalID sigID, csc::Site site, double &value) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getMeasuredValue() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getMeasuredValue()");
    THROW_FORMAT(e);        
}

void CSCInstrumentType::getSampledValues(csc::SignalID sigID, csc::Site site, csc::UINT32 offset, csc::UINT32 count, std::vector<double> &values) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getSampledValues() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getSampledValues()");
    THROW_FORMAT(e);        
}


void CSCInstrumentType::getIClampRange (csc::SignalID sigID, double &range)
    
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getIClampRange() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getIClampRange()");
    THROW_FORMAT(e);    
    
}

void CSCInstrumentType::getINegClamp (csc::SignalID sigID, double &clamp) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getINegClamp() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getINegClamp()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::getIPosClamp (csc::SignalID sigID, double &clamp) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getIPosClamp() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getIPosClamp()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::setSupplyRanges(csc::SignalID sigGroupID, double vPosSupply, double vNegSupply) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setSupplyRanges() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setPowerAmpRange()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::getVPosSupplyRange(csc::SignalID sigID, double &vSupply) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getVPosSupplyRange() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getPowerAmpRange()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::gateOn(csc::SignalID sigID) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::gateOn() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "gateOn()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::gateOff(csc::SignalID sigID) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::gateOff() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "gateOff()");
    THROW_FORMAT(e);                                  
}


void CSCInstrumentType::setVGate(csc::SignalID sigGroupID,vis16::CSCVIS16GateState vGate) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setVGate() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setVGate()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::setIGate(csc::SignalID sigGroupID, vis16::CSCVIS16GateState iGate) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setIGate() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setIGate()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::getVGate (csc::SignalID sigID, vis16::CSCVIS16GateState &vGate) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getVGate() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getVGate()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::getIGate (csc::SignalID sigID, vis16::CSCVIS16GateState &vGate) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getIGate() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getIGate()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::setOGateHigh(csc::SignalID sigGroupID, vis16::CSCVIS16GateState state) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setOGateHigh() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setOGateHigh()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::setOGateLow(csc::SignalID sigGroupID, vis16::CSCVIS16GateState state) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setOGateLow() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setOGateLow()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::getOGateHigh(csc::SignalID sigID, vis16::CSCVIS16GateState &state) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getOGateHigh() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getOGateHigh()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::getOGateLow(csc::SignalID sigID, vis16::CSCVIS16GateState &state) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getOGateLow() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getOGateLow()");
    THROW_FORMAT(e);                                  
}


void CSCInstrumentType::stopTimers(csc::SignalID sigGroupID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::stopTimers() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "stopTimers()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::setVGateTimer(csc::SignalID sigGroupID,  double delay, double duration, vis16::CSCVIS16TriggerSource trg) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setVGateTimer() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setVGateTimer()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::setIGateTimer(csc::SignalID sigGroupID,  double delay, double duration, vis16::CSCVIS16TriggerSource trg) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setIGateTimer() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setIGateTimer()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::setOGateHighTimer(csc::SignalID sigGroupID,  double delay, double duration, vis16::CSCVIS16TriggerSource trg) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setOGateHighTimer() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setOGateHighTimer()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::setOGateLowTimer(csc::SignalID sigGroupID,  double delay, double duration, vis16::CSCVIS16TriggerSource trg) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setOGateLowTimer() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setOGateLowTimer()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::getVGateTimer(csc::SignalID sigID,  double &delay, double &duration, vis16::CSCVIS16TriggerSource &trg) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getVGateTimer() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getVGateTimer()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::getIGateTimer(csc::SignalID sigID,  double &delay, double &duration, vis16::CSCVIS16TriggerSource &trg) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getIGateTimer() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getIGateTimer()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::getOGateHighTimer(csc::SignalID sigID,  double &delay, double &duration, vis16::CSCVIS16TriggerSource &trg) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getOGateHighTimer() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getOGateHighTimer()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::getOGateLowTimer(csc::SignalID sigID,  double &delay, double &duration, vis16::CSCVIS16TriggerSource &trg) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getOGateLowTimer() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getOGateLowTimer()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::linkFS(csc::SignalID sigGroupID) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::linkFS() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "linkFS()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::unlinkFS(csc::SignalID sigGroupID) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::unlinkFS() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "unlinkFS()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::getLinkFS(csc::SignalID sigID, bool &link) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getLinkFS() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getLinkFS()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::setClampFS (csc::SignalID sigGroupID, bool sw) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setClampFS() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setClampFS()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::getClampFS (csc::SignalID sigID, bool &sw) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getClampFS() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getClampFS()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::setMeasMode(csc::SignalID sigGroupID, CSCMeasMode source) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setMeasMode() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setMeasMode()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::getMeasMode(csc::SignalID sigID, CSCMeasMode &source) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getMeasMode() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getMeasMode()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::setDiffVMRange(csc::SignalID sigGroupID, double range) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setDiffVMRange() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setDiffVMRange()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::getDiffVMRange(csc::SignalID sigID, double &range) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getDiffVMRange() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getDiffVMRange()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::setMeasSampleCount(csc::SignalID sigGroupID, csc::UINT32 sampleCount, CSCSampleMode sampleMode) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setMeasSampleCount() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setMeasSampleCount()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::getMultiple(csc::SignalID sigID, csc::UINT32 &sampleCount) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getMultiple() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getMultiple()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::getSampleDataCount(csc::SignalID sigID, csc::Site site, csc::UINT32& count)
{
  throwNotSupportedMethod("getSampleDataCount");
}

void CSCInstrumentType::setPeriods(csc::SignalID sigGroupID, csc::UINT32 periodCount) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setPeriods() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setPeriods()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::getPeriods(csc::SignalID sigID, csc::UINT32 &periodCount) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getPeriods() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getPeriods()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::setSampleFrequency(csc::SignalID sigGroupID, double frequency) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setSampleFrequency() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setSampleFrequency()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::getSampleFrequency(csc::SignalID sigGroupID, double &frequency) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getSampleFrequency() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getSampleFrequency()");
    THROW_FORMAT(e);                                  
}


void CSCInstrumentType::setDelay(csc::SignalID sigGroupID, double delay) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setDelay() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setDelay()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::getDelay(csc::SignalID sigID, double &delay) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getDelay() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getDelay()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::setVoltageSlewRate(csc::SignalID sigGroupID, const CSCSlewRateSetting slewRate) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setVoltageSlewRate() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setVoltageSlewRateMode()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::getVoltageSlewRate(csc::SignalID sigGroupID, CSCSlewRateSetting &slewRate) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getVoltageSlewRate() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getVoltageSlewRate()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::setCompensation(csc::SignalID sigGroupID, CSCCompensationSetting compensation) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setCompensation() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setCompensation()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::getCompensation(csc::SignalID sigGroupID, CSCCompensationSetting &compensation) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getCompensation() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getCompensation()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::connect(csc::SignalID sigGroupID) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::connect() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "connect()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::disconnect(csc::SignalID sigGroupID) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::disconnect() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "disconnect()");
    THROW_FORMAT(e);                                  
}

CSCConnectStatus CSCInstrumentType::getConnectStatus(csc::SignalID sigGroupID, CSCVISConns) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getConnectStatus(() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getConnectStatus(()");
    THROW_FORMAT(e);                                  
    return UNKNOWN_CONNECTSTATUS; // suppress compiler warning
}

void CSCInstrumentType::open(csc::SignalID sigGroupID, const CSCVISConns connection) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::open() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "open()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::close(csc::SignalID sigGroupID, const CSCVISConns connection) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::close() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "close()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::setIClamp(csc::SignalID sigGroupID, const double range, const double posIClamp, const double negIClamp) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setIClamp() - This API is not supported on specified instrument.");
    // The API name is setCurrentBipolar
    e.setFormattedMessage(e.getFormat(), "setCurrentBipolar()");
    THROW_FORMAT(e);                                  
}

double  CSCInstrumentType::setIClampNoWait(csc::SignalID sigGroupID, const double range, const double posIClamp, const double negIClamp) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setIClampNoWait() - This API is not supported on specified instrument.");
    // The API name is setCurrentBipolar
    e.setFormattedMessage(e.getFormat(), "setCurrentBipolar()");
    THROW_FORMAT(e); 
    return 0;                                 
}

void CSCInstrumentType::resetAlarms(csc::SignalID sigGroupID) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::resetAlarms() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "resetAlarms()");
    THROW_FORMAT(e);                                  
}

csc::UINT32 CSCInstrumentType::getAlarmStatus(csc::SignalID sigGroupID) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getAlarmStatus() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getAlarmStatus()");
    THROW_FORMAT(e);                                  
    return 0; // suppress compiler warning
}

void CSCInstrumentType::setDCLevelsDelay(const double delayTime)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setDCLevelsDelay() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setDCLevelsDelay()");
    THROW_FORMAT(e);

}

void CSCInstrumentType::getDCLevelsDelay(double& delayTime)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getDCLevelsDelay() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getDCLevelsDelay()");
    THROW_FORMAT(e);

}

void CSCInstrumentType::setPPmuDelay(const double delayTime)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setPPmuDelay() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setPPmuDelay()");
    THROW_FORMAT(e);

}

void CSCInstrumentType::getPPmuDelay(double& delayTime)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getPPmuDelay() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getPPmuDelay()");
    THROW_FORMAT(e);

}

bool CSCInstrumentType::chooseMaster() 
{
    return false;           
}

CSCCardImpBase* CSCInstrumentType::getPGMasterBoard()
{
    return 0;
}

void CSCInstrumentType::convertRawIMeasToPPmuIMeas(SignalID sigID, const double rawVMeas, const double range, const double forceVoltage, double& result) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::convertRawIMeasToPPmuIMeas() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "convertRawIMeasToPPmuIMeas()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::convertRawIMeasToPPmuIMeas(int brdIndex, csc::Channel chanNum, const double rawVMeas, const double range, const double forceVoltage, double& result) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::convertRawIMeasToPPmuIMeas() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "convertRawIMeasToPPmuIMeas()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::convertRawVMeasToPPmuVMeas(SignalID sigID, const double rawVMeas, const double range, double& result) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::convertRawVMeasToPPmuVMeas() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "convertRawVMeasToPPmuVMeas()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::convertRawVMeasToPPmuVMeas(SignalID sigID, const double rawVMeas, const double range, csc::UINT32 siteNum, double& result) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::convertRawVMeasToPPmuVMeas() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "convertRawVMeasToPPmuVMeas()");
    THROW_FORMAT(e);                                  
}

void CSCInstrumentType::convertRawVMeasToPPmuVMeas( int brdIndex, csc::Channel chanNum, const double rawVMeas, const double range, double& result) 
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::convertRawVMeasToPPmuVMeas() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "convertRawVMeasToPPmuVMeas()");
    THROW_FORMAT(e);                                  
}


void CSCInstrumentType::getADCConnectStatus (SignalID sigID, CSCConnectStatus &conStatus) 
     
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getADCConnectStatus() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getADCConnectStatus()");
    THROW_FORMAT(e);        
}

void CSCInstrumentType::readVectorTimingAttr(const VecMemAddr addr, UINT32& ulFSet, UINT32& ulTSet)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::readVectorTimingAttr() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "readVectorTimingAttr()");
    THROW_FORMAT(e);
}

void CSCInstrumentType::writeVectorTimingAttr(const VecMemAddr addr, UINT32* pFSet, UINT32* pTSet)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::writeVectorTimingAttr() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "writeVectorTimingAttr()");
    THROW_FORMAT(e);
}

void CSCInstrumentType::readLoopCount(const VecMemAddr addr, UINT32& uiLoopCount)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::readLoopCount() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "readLoopCount()");
    THROW_FORMAT(e);
}

void CSCInstrumentType::writeLoopCount(const VecMemAddr addr, UINT32 uiLoopCount)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::writeLoopCount() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "writeLoopCount()");
    THROW_FORMAT(e);
}

bool CSCInstrumentType::isLoopStart(const csc::VecMemAddr addr)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::isLoopStart() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "isLoopStart()");
    THROW_FORMAT(e);
    return false; // suppress compiler warning
}

bool CSCInstrumentType::isLoopEnd(const csc::VecMemAddr addr)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::isLoopEnd() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "isLoopEnd()");
    THROW_FORMAT(e);
    return false; // suppress compiler warning
}

bool CSCInstrumentType::isScan(const csc::VecMemAddr addr)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::isScan() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "isScan()");
    THROW_FORMAT(e);
    return false; // suppress compiler warning
}

bool CSCInstrumentType::isIdle(const csc::VecMemAddr addr)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::isIdle() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "isIdle()");
    THROW_FORMAT(e);
    return false; // suppress compiler warning
}

void CSCInstrumentType::getICSBits(const VecMemAddr addr, UINT32& uiICS)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getICSBits() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getICSBits()");
    THROW_FORMAT(e);
}

void CSCInstrumentType::setICSBits(const VecMemAddr addr, bool* pIBit, bool* pCBit, bool* pSBit)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setICSBits() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setICSBits()");
    THROW_FORMAT(e);
}

void CSCInstrumentType::readVectorData(const VecMemAddr addr, 
    const vector<SignalID>& arrSigID, vector<csc::UINT32>& bits)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::readVectorData() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "readVectorData()");
    THROW_FORMAT(e);
}

void CSCInstrumentType::readScanVectorData(const csc::VecMemAddr addr,
  csc::UINT32 offset, csc::UINT32 length, csc::SignalID sigID,
  std::vector<csc::UINT32>& bits)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::readScanVectorData() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "readScanVectorData()");
    THROW_FORMAT(e);
}

void CSCInstrumentType::writeScanVectorData(const csc::VecMemAddr addr,
  csc::UINT32 offset, csc::SignalID sigID, const std::vector<csc::UINT32>&
  bits, bool bQualifiedSitesOnly)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::writeScanVectorData() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "writeScanVectorData()");
    THROW_FORMAT(e);
}

void CSCInstrumentType::dumpScanVectorData(const csc::VecMemAddr startAddr, 
  csc::UINT32 numAddresses, csc::SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::dumpScanVectorData() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "readScanVectorData()");
    THROW_FORMAT(e);
}

void CSCInstrumentType::readDSMVectorData(const csc::ResID resID, const csc::Channel channel, 
    const csc::VecMemAddr addr, const csc::UINT32 scanBus, const csc::UINT32 offset, const csc::UINT32 scanMode,
    const csc::CycleCount size, std::vector<csc::UINT32>& bits)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::readDSMVectorData() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "readDSMVectorData()");
    THROW_FORMAT(e);
}

void CSCInstrumentType::writeDSMVectorData(const csc::ResID resID, const csc::Channel channel, 
    const csc::VecMemAddr addr, const csc::UINT32 scanBus, const csc::UINT32 offset, const csc::UINT32 scanMode,
    const std::vector<csc::UINT32>& bits, bool writeScanID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::writeDSMVectorData() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "writeDSMVectorData()");
    THROW_FORMAT(e);
}

void CSCInstrumentType::initScanBusID(csc::SignalID sigID, const csc::VecMemAddr startAddr, csc::UINT32 numAddr, csc::UINT32 scanBusID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::initScanBusID() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "initScanBusID()");
    THROW_FORMAT(e);
}

void CSCInstrumentType::getDPIN96VMCInstruction(const csc::VecMemAddr addr,
  enum CSC::DMD::DPIN96VMCOpCode& opCode, csc::UINT32& operand)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getDPIN96VMCInstruction() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getDPIN96VMCInstruction()");
    THROW_FORMAT(e);
}

void CSCInstrumentType::setDPIN96VMCInstruction(const csc::VecMemAddr addr,
						enum CSC::DMD::DPIN96VMCOpCode opCode, 
						csc::UINT32 operand, 
						enum CSC::DMD::DPIN96VMCCond cond)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setDPIN96VMCInstruction() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setDPIN96VMCInstruction()");
    THROW_FORMAT(e);
}

void CSCInstrumentType::readVectorDataBySite( const csc::UINT32 siteNum,
  const csc::UINT32 startAddr, const csc::UINT32 size,
  CSCCP_DrvDataCol *pDrvData, csc::SignalID sigID )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::readVectorDataBySite() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "readVectorDataBySite()");
    THROW_FORMAT(e);
}

void CSCInstrumentType::getWaveSchemeBySite( const csc::UINT32 siteNum, 
					     const csc::CycleCount startCyc,
					     const csc::CycleCount cycCnt,
					     const csc::VecMemAddr startVecAddr,
					     const csc::VecMemAddr vecCnt,
					     std::vector<csc::SignalID> &vecSigID, 
					     CSCWaveSchemePerSite *&pSchemePerSite )
{
  CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getWaveSchemeBySite - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "getWaveSchemeBySite");
  THROW_FORMAT(e);
}

void CSCInstrumentType::writeVectorData(const VecMemAddr addr, const vector<SignalID>& arrSigID, 
    const vector<csc::UINT32>& bits, bool bQualifiedSitesOnly)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::writeVectorData() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "writeVectorData()");
    THROW_FORMAT(e);
}


void CSCInstrumentType::enableCaptureSegments(const vector<VecMemAddr> &startAddrList, 
                                              const vector<VecMemAddr> &endAddrList,
                                              csc::SignalID &signalID, CSCDCMMode & dcmScrmableMode)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::enableCaptureSegments() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "enableCaptureSegments()");
    THROW_FORMAT(e);

}

void CSCInstrumentType::enableCaptureSegments(const vector<VecMemAddr> &startAddrList, 
                                              const vector<VecMemAddr> &endAddrList,
                                              csc::SignalID &signalID,
                                              const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                                              const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycleList )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::enableCaptureSegments() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "enableCaptureSegments()");
    THROW_FORMAT(e);
}

void CSCInstrumentType::enableCaptureSegments(const vector<VecMemAddr> &startAddrList, 
                                              const vector<VecMemAddr> &endAddrList,
                                              const vector<csc::ResID> &resIDList,
                                              const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                                              const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycleList )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::enableCaptureSegments() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "enableCaptureSegments()");
    THROW_FORMAT(e);
}

void CSCInstrumentType::enableCaptureSegments(const vector<VecMemAddr> &startAddrList, 
                                              const vector<VecMemAddr> &endAddrList,
                                              const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                                              const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycleList )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::enableCaptureSegments() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "enableCaptureSegments()");
    THROW_FORMAT(e);
}

void CSCInstrumentType::enableCaptureSegments(const vector<VecMemAddr> &startAddrList, 
                                              const vector<VecMemAddr> &endAddrList)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::enableCaptureSegments() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "enableCaptureSegments()");
    THROW_FORMAT(e);

}

void CSCInstrumentType::enableCaptureSegments(const vector<VecMemAddr> &addrList)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::enableCaptureSegments() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "enableCaptureSegments()");
    THROW_FORMAT(e);
}


void CSCInstrumentType::disableCaptureSegments(const vector<VecMemAddr> &startAddrList, 
                                               const vector<VecMemAddr> &endAddrList,
                                               csc::SignalID &signalID,
                                               const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                                               const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycleList )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::disableCaptureSegments() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "disableCaptureSegments()");
    THROW_FORMAT(e);
}


void CSCInstrumentType::disableCaptureSegments(const std::vector<csc::VecMemAddr> &startAddrList, 
                                               const std::vector<csc::VecMemAddr> &endAddrList,
                                               const std::vector<csc::ResID> &resIDList,
                                               const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                                               const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycleList )
{

    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::disableCaptureSegments() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "disableCaptureSegments()");
    THROW_FORMAT(e);
}

void CSCInstrumentType::disableCaptureSegments(const vector<VecMemAddr> &startAddrList, 
                                               const vector<VecMemAddr> &endAddrList,
                                               const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                                               const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycleList )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::disableCaptureSegments() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "disableCaptureSegments()");
    THROW_FORMAT(e);
}

void CSCInstrumentType::disableCaptureSegments(const vector<VecMemAddr> &startAddrList, 
					       const vector<VecMemAddr> &endAddrList)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::disableCaptureSegments() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "disableCaptureSegments()");
    THROW_FORMAT(e);
}

void CSCInstrumentType::disableCaptureSegments(const vector<VecMemAddr> &addrList)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::disableCaptureSegments() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "disableCaptureSegments()");
    THROW_FORMAT(e);
}


void CSCInstrumentType::setCaptureStorePtr(csc::VecMemAddr vecAddr )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setCaptureStorePtr() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "disableCaptureSegments()");
    THROW_FORMAT(e);
}

csc::VecMemAddr CSCInstrumentType::getCaptureStorePtr()
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getCaptureStorePtr() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "disableCaptureSegments()");
    THROW_FORMAT(e);
    return 0; // suppress compiler warning
}

csc::UINT32 CSCInstrumentType::getOmniCycleCount()
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getOmniCycleCount() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getOmniCycleCount()");
    THROW_FORMAT(e);
    return 0; // suppress compiler warning
}

csc::UINT32 CSCInstrumentType::getCaptureCycleCount()
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getCaptureCycleCount() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getCaptureCycleCount()");
    THROW_FORMAT(e);
    return 0; // suppress compiler warning
}

csc::UINT32 CSCInstrumentType::getCaptureCycleCount(csc::SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getCaptureCycleCount() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getCaptureCycleCount()");
    THROW_FORMAT(e);
    return 0; // suppress compiler warning
}

csc::UINT32 CSCInstrumentType::getFailedCycleCount(csc::SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getFailedCycleCount() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getFailedCycleCount()");
    THROW_FORMAT(e);
    return 0; // suppress compiler warning
}

csc::UINT32 CSCInstrumentType::getCapturedCycleCount_DC(csc::SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getCapturedCycleCount_DC() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getCapturedCycleCount_DC()");
    THROW_FORMAT(e);
    return 0; // suppress compiler warning
}

csc::UINT32 CSCInstrumentType::getCapturedCycleCount_TOTAL(csc::SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getCapturedCycleCount_TOTAL() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getCapturedCycleCount_TOTAL()");
    THROW_FORMAT(e);
    return 0; // suppress compiler warning
}

csc::UINT32 CSCInstrumentType::getCapturedCycleCount_TOTAL_BySite(const csc::UINT32 siteNum, csc::SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getCapturedCycleCount_TOTAL_BySite() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getCapturedCycleCount_TOTAL_BySite()");
    THROW_FORMAT(e);
    return 0; // suppress compiler warning
}

void CSCInstrumentType::getCaptureData( csc::UINT32 startAddress, csc::UINT32 size, 
                                        std::vector<std::vector<unsigned long long> > &data, 
                                        csc::SignalID sigID )
{

    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getCaptureData - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getCaptureData");
    THROW_FORMAT(e);
}

void CSCInstrumentType::getCaptureDataBySite( const csc::UINT32 siteNum, 
                                              const csc::UINT32 startAddr, 
                                              const csc::UINT32 size, 
                                              std::vector<unsigned long long> &data,
                                              csc::SignalID sigID, CSCDCMMode dcmMode )
{

    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getCaptureDataBySite - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getCaptureDataBySite");
    THROW_FORMAT(e);
}


void CSCInstrumentType::getCaptureDataBySite( const csc::UINT32 siteNum, 
                                              const csc::UINT32 startAddr, 
                                              const csc::UINT32 size, 
                                              csc::UINT32 *pData,
                                              csc::SignalID sigID, CSCDCMMode dcmMode )
{

    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getCaptureDataBySite - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getCaptureDataBySite");
    THROW_FORMAT(e);
}


void CSCInstrumentType::getCaptureDataBySite( const csc::UINT32 siteNum, 
                                              const csc::UINT32 startAddr, 
                                              const csc::UINT32 size, 
                                              csc::UINT32 *pData,
                                              csc::SignalID sigID, CSCDCMMode dcmMode,
					      const CSC::Services::DCMFilterMode filterMode,
					      const CSC::Services::DCMRecordSize recSize,
					      const csc::UINT32 scrambleBitCount_Row,
					      const csc::UINT32 scrambleBitCount_Column,
					      const csc::UINT32 scrambleBitCount_IO
					      )
{

    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getCaptureDataBySite - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getCaptureDataBySite");
    THROW_FORMAT(e);
}

void CSCInstrumentType::getDESCaptureDataBySite( const csc::UINT32 siteNum,
			      const csc::UINT32 startAddr, 
                  const csc::UINT32 size,
			      csc::UINT32 *pData,
			      const csc::SignalID sigID,
			      const CSC::DMD::CSCDCMMode dcmMode,
			      const CSC::Services::DCMFilterMode filterMode,
			      const CSC::Services::DCMRecordSize recSize,
				  const csc::ResID resID, 
				  std::vector<csc::Channel> &vecChannel, 
				  std::vector<csc::UINT32> &vecDESNum
			      )
{
	CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getDESCaptureDataBySite - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getCaptureDataBySite");
    THROW_FORMAT(e);
}


void CSCInstrumentType::getFCMDataBySite( const csc::UINT32 siteNum,
					  std::vector<csc::SignalID> &vecSigID,
					  CSCDF_FailDataCol *&pFailDataCol )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getFCMDataBySite - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getCaptureDataBySite");
    THROW_FORMAT(e);
}

void CSCInstrumentType::getCaptureData_96bit_BySite(  const csc::UINT32 siteNum ,
						      const csc::UINT32 startAddr,
						      const csc::UINT32 vecCount,
						      csc::SignalID signalID, 
						      csc::UINT32 *pData )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getCaptureData_96bit_BySite - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getCaptureData_96bit_BySite");
    THROW_FORMAT(e);
}

void CSCInstrumentType::getActualWaveSchemeBySite( const csc::UINT32 siteNum,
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
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getActualWaveSchemeBySite - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getActualWaveSchemeBySite");
    THROW_FORMAT(e);

}
void CSCInstrumentType::getPeriodByVecMem( csc::CycleCount cycOffset, 
					   std::vector<csc::VecMemAddr> &vecCycMemAddr,
					   CSCWaveSchemePerSite *&pSchemePerSite )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getPeriodByVecMem - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getPeriodByVecMem");
    THROW_FORMAT(e);
}

void CSCInstrumentType::setADCDelay (const double delay)
{

    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setADCDelay() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setADCDelay()");
    THROW_FORMAT(e);    

}


void CSCInstrumentType::getADCDelay (double& delay)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getADCDelay() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getADCDelay()");
    THROW_FORMAT(e);    
}

// The followings are for DIBU 
CSCConnectStatus CSCInstrumentType::getConnectStatus (SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getConnectStatus() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getConnectStatus()");
    THROW_FORMAT(e);    
    return UNKNOWN_CONNECTSTATUS; // suppress compiler warning
}

void CSCInstrumentType::turnOnSupply(SignalID sigID, CSCSupplyMode supplyMode)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::turnOnSupply() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "turnOnSupply()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::turnOffSupply(SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::turnOffSupply() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "turnOffSupply()");
    THROW_FORMAT(e);    
}

CSCSupplyStatus CSCInstrumentType::getSupplyStatus (SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getSupplyStatus() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getSupplyStatus()");
    THROW_FORMAT(e);    
    return SUPPLY_OFF; // suppress compiler warning
}

void CSCInstrumentType::turnOnCBits(SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::turnOnCBits() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "turnOnCBits()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::turnOffCBits(SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::turnOffCBits() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "turnOffCBits()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::setCBits(SignalID sigID, unsigned long long cBitValue)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setCBits() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setCBits()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::setCBits(SignalID sigID, const std::vector<unsigned long long>& cBitVAlue)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setCBits() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setCBits()");
    THROW_FORMAT(e);    
}

unsigned long long CSCInstrumentType::getCBits(SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getCBits() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getCBits()");
    THROW_FORMAT(e);    
    return 0; // suppress compiler warning
}

unsigned long long CSCInstrumentType::getCBits(SignalID sigID, std::vector<unsigned long long>& cBitValue)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getCBits() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getCBits()");
    THROW_FORMAT(e);    
    return 0; // suppress compiler warning
}

unsigned long long CSCInstrumentType::readCBits(SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::retCBits() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "retCBits()");
    THROW_FORMAT(e);    
    return 0; // suppress compiler warning
}

unsigned long long CSCInstrumentType::readCBits(SignalID sigID, std::vector<unsigned long long>& cBitValue)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::readCBits() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "readCBits()");
    THROW_FORMAT(e);    
    return 0; // suppress compiler warning
}

CSCDIBStatus CSCInstrumentType::getDIBStatus(SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getDIBStatus() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getDIBStatus()");
    THROW_FORMAT(e);    
    return DIB_ABSENT; // suppress compiler warning
}

CSCDIBUChannelType CSCInstrumentType::getResourceTypeOfSignal(SignalID sigID, csc::Site siteNum)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getResourceTypeOfSignal() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getResourceTypeOfSignal()");
    THROW_FORMAT(e);    
    return DIBU_RES_UNKNOWN; // suppress compiler warning
}

bool CSCInstrumentType::isBpmAccessable ( unsigned int module )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::isBpmAccessable() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getDIBStatus()");
    THROW_FORMAT(e);    
    return false;
}

bool CSCInstrumentType::setBpmInstrumentFailMask ( unsigned int module,
						   unsigned int slot,
						   bool         instrumentMaskState )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setBpmInstrumentFailMask() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getDIBStatus()");
    THROW_FORMAT(e);    
    return false;
}

bool CSCInstrumentType::setBpmInstrumentFailMask ( unsigned int                     module,
						   const std::vector<unsigned int>& vSlot,
						   bool            instrumentFailMaskState )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setBpmInstrumentFailMask() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getDIBStatus()");
    THROW_FORMAT(e);    
    return false;
}

bool CSCInstrumentType::getBpmInstrumentFailMask ( unsigned int module,
					unsigned int slot,
					bool&        instrumentFailMaskState )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getBpmInstrumentFailMask() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getDIBStatus()");
    THROW_FORMAT(e);    
    return false;
}

bool CSCInstrumentType::setInterModuleTriggerMask ( unsigned int module,
						    bool         allowInterModuleTrigger )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setInterModuleTriggerMask() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getDIBStatus()");
    THROW_FORMAT(e);    
    return false;
}

bool CSCInstrumentType::setBpmInstrumentFailGroup ( unsigned int module,
						    unsigned int slot, 
						    int          failGroupNumber )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setBpmInstrumentFailGroup() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getDIBStatus()");
    THROW_FORMAT(e);    
    return false;
}

bool CSCInstrumentType::setBpmInstrumentFailGroup ( unsigned int                     module,
						    const std::vector<unsigned int>& vSlot,
						    int                     failGroupNumber )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getDIBStatus() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getDIBStatus()");
    THROW_FORMAT(e);    
    return false;
}

bool CSCInstrumentType::getBpmInstrumentFailGroup ( unsigned int module,
					 unsigned int slot, 
					 int&         failGroupNumber )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getBpmInstrumentFailGroup() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getDIBStatus()");
    THROW_FORMAT(e);    
    return false;
}

bool CSCInstrumentType::getBpmVersionInfo ( unsigned int  module,
				 unsigned int& versionInfo )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getBpmVersionInfo() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getDIBStatus()");
    THROW_FORMAT(e);    
    return false;
}

bool CSCInstrumentType::setBpmGlobalFailTestMask ( unsigned int module,
					bool         failTestMask )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setBpmGlovalFailTestMask() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getDIBStatus()");
    THROW_FORMAT(e);    
    return false;
}

bool CSCInstrumentType::isDibuPresent(unsigned int slot)
{
  CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::isDibuPresent() - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "getDIBStatus()");
  THROW_FORMAT(e);    
  return false;
}

void CSCInstrumentType::validate_initInstruments()
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::validate_initInstruments() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "validate_initInstruments()");
    THROW_FORMAT(e);    
}

// The followings are for TMS suppport
void CSCInstrumentType::tmsSignalClear(csc::SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::tmsSignalClear() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "tmsSignalClear()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::tmsSetStartSignal(csc::SignalID sigID, csc::SignalID startSigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::tmsSetStartSignal() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "tmsSetStartSignal()");
    THROW_FORMAT(e);    
}

csc::SignalID CSCInstrumentType::tmsGetStartSignal(csc::SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::tmsGetStartSignal() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "tmsGetStartSignal()");
    THROW_FORMAT(e);    
    return 0; // suppress compiler warning
}

void CSCInstrumentType::tmsSetStopSignal(csc::SignalID sigID, csc::SignalID startSigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::tmsSetStopSignal() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "tmsSetStopSignal()");
    THROW_FORMAT(e);    
}

csc::SignalID CSCInstrumentType::tmsGetStopSignal(csc::SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::tmsGetStopSignal() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "tmsGetStopSignal()");
    THROW_FORMAT(e);    
    return 0; // suppress compiler warning
}


void CSCInstrumentType::tmsFcTrigger(csc::SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::tmsFcTrigger() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "tmsFcTrigger()");
    THROW_FORMAT(e);    
}

csc::UINT32 CSCInstrumentType::tmsFcGetStatus(csc::SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::tmsFcGetStatus() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "tmsFcGetStatus()");
    THROW_FORMAT(e);    
    return 0; // suppress compiler warning
}

double CSCInstrumentType::tmsFcGetMeasData(csc::SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::tmsFcGetMeasData() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "tmsFcGetMeasData()");
    THROW_FORMAT(e);    
    return 0.0; // suppress compiler warning
}

void CSCInstrumentType::tmsFcSetMeasPeriod(csc::SignalID sigID, const double period)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::tmsFcSetMeasPeriod() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "tmsFcSetMeasPeriod()");
    THROW_FORMAT(e);    
}

double CSCInstrumentType::tmsFcGetMeasPeriod(csc::SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::tmsFcGetMeasPeriod() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "tmsFcGetMeasPeriod()");
    THROW_FORMAT(e);    
    return 0.0; // suppress compiler warning
}

void CSCInstrumentType::tmsIcTrigger(csc::SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::tmsIcTrigger() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "tmsFcTrigger()");
    THROW_FORMAT(e);    
}

csc::UINT32 CSCInstrumentType::tmsIcGetStatus(csc::SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::tmsIcGetStatus() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "tmsFcGetStatus()");
    THROW_FORMAT(e);    
    return 0; // suppress compiler warning
}

double CSCInstrumentType::tmsIcGetMeasData(csc::SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::tmsIcGetMeasData() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "tmsFcGetMeasData()");
    THROW_FORMAT(e);    
    return 0.0; // suppress compiler warning
}

void CSCInstrumentType::tmsIcSetStartSlope(csc::SignalID sigID, CSC::DMD::CSCPolarity polarity)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::tmsIcSetStartSlope() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "tmsIcSetStartSlope()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::tmsIcSetStopSlope(csc::SignalID sigID, CSC::DMD::CSCPolarity ploarity)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::tmsIcSetStopSlope() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "tmsIcSetStopSlope()");
    THROW_FORMAT(e);    
}

CSC::DMD::CSCPolarity CSCInstrumentType::tmsIcGetStartSlope(csc::SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::tmsIcGetStartSlope() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "tmsIcGetStartSlope()");
    THROW_FORMAT(e);    
    return POSITIVE; // suppress compiler warning
}

CSC::DMD::CSCPolarity CSCInstrumentType::tmsIcGetStopSlope(csc::SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::tmsIcGetStopSlope() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "tmsIcGetStopSlope()");
    THROW_FORMAT(e);    
    return POSITIVE; // suppress compiler warning
}

// APG - APIs 
int CSCInstrumentType::modifyUramLoadValField( csc::UINT32 pc,  CSC::DMD::CSCUramLoadField n, csc::UINT32 loadval )
{
 CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::modifyUramLoadValField - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "modifyUramLoadValField()");
  THROW_FORMAT(e);  
  return 0; // suppress compiler warning
}

int CSCInstrumentType::getUramLoadValField( csc::UINT32 chan_num,csc::UINT32 pc,  CSC::DMD::CSCUramLoadField n, csc::UINT32 & loadval )
{
CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::getUramLoadValField - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "getUramLoadValField()");
  THROW_FORMAT(e);  
  return 0; // suppress compiler warning
}
int CSCInstrumentType::getAPGDgramOutWord( csc::UINT32 chan_num,CSC::DMD::CSCAPGDG dg,  csc::UINT32 addr, unsigned long long &word )
{
 CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::getAPGDgramOutWord - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "getAPGDgramOutWord()");
  THROW_FORMAT(e);  
  return 0; // suppress compiler warning
}

int CSCInstrumentType::setAPGDgramOutWord( CSC::DMD::CSCAPGDG lc, csc::UINT32 addr,  unsigned long long word )
{
 CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::setAPGDgramOutWord - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "setAPGDgramOutWord()");
  THROW_FORMAT(e);  
  return 0; // suppress compiler warning
}

int CSCInstrumentType::getAPGDgramInWord( csc::UINT32 chan_num,CSC::DMD::CSCAPGDG dg,  csc::UINT32 addr, unsigned long long &word )
{
 CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::getAPGDgramInWord - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "getAPGDgramInWord()");
  THROW_FORMAT(e);  
  return 0; // suppress compiler warning
}

int CSCInstrumentType::setAPGDgramInWord( CSC::DMD::CSCAPGDG lc, csc::UINT32 addr,  unsigned long long word )
{
 CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::setAPGDgramInWord - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "setAPGDgramInWord()");
  THROW_FORMAT(e);  
  return 0; // suppress compiler warning
}

int CSCInstrumentType::getAPGLoopCounter(csc::UINT32 chan_num, CSC::DMD::CSCAPGLoopCounter lc,  csc::UINT32 &loopcnd )
{
 CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::getAPGLoopCounter - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "getAPGLoopCounter()");
  THROW_FORMAT(e);  
  return 0; // suppress compiler warning
}

int CSCInstrumentType::setAPGLoopCounter( CSC::DMD::CSCAPGLoopCounter lc,  csc::UINT32 loopcnd )
{
 CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::setAPGLoopCounter- This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "setAPGLoopCounter()");
  THROW_FORMAT(e);  
  return 0; // suppress compiler warning
}

int CSCInstrumentType::getAPGCounterGroupCounter(csc::UINT32 chan_num, CSC::DMD::CSCAPGCounterGroup cg,  csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x )
{
 CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::getAPGCounterGroupCounter - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "getAPGCounterGroupCounter()");
  THROW_FORMAT(e);  
  return 0; // suppress compiler warning
}

int CSCInstrumentType::setAPGCounterGroupCounter( CSC::DMD::CSCAPGCounterGroup cg,  csc::UINT32 z, csc::UINT32 y, csc::UINT32 x )
{
 CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::setAPGCounterGroupCounter - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "setAPGCounterGroupCounter()");
  THROW_FORMAT(e);  
  return 0; // suppress compiler warning
}

int CSCInstrumentType::getAPGCounterGroupIdx(csc::UINT32 chan_num, CSC::DMD::CSCAPGCounterGroup cg,  csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x )
{
 CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::getAPGCounterGroupIdx - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "getAPGCounterGroupIdx()");
  THROW_FORMAT(e);  
  return 0; // suppress compiler warning
}
int CSCInstrumentType::setAPGCounterGroupIdx( CSC::DMD::CSCAPGCounterGroup cg,  csc::UINT32 z, csc::UINT32 y, csc::UINT32 x )
{
 CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::setAPGCounterGroupIdx - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "setAPGCounterGroupIdx()");
  THROW_FORMAT(e);  
  return 0; // suppress compiler warning
}

int CSCInstrumentType::getAPGCounterGroupCmp(csc::UINT32 chan_num, CSC::DMD::CSCAPGCounterGroup cg,  csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x )
{
 CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::getAPGCounterGroupCmp - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "getAPGCounterGroupCmp()");
  THROW_FORMAT(e);  
  return 0; // suppress compiler warning
}
int CSCInstrumentType::setAPGCounterGroupCmp( CSC::DMD::CSCAPGCounterGroup cg,  csc::UINT32 z, csc::UINT32 y, csc::UINT32 x )
{
 CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::setAPGCounterGroupCmp - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "setAPGCounterGroupCmp()");
  THROW_FORMAT(e);  
  return 0; // suppress compiler warning
}
int CSCInstrumentType::getAPGCounterGroupMsk(csc::UINT32 chan_num, CSC::DMD::CSCAPGCounterGroup cg,  csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x )
{
 CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::getAPGCounterGroupMsk - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "getAPGCounterGroupPre()");
  THROW_FORMAT(e);  
  return 0; // suppress compiler warning
}
int CSCInstrumentType::setAPGCounterGroupMsk( CSC::DMD::CSCAPGCounterGroup cg,  csc::UINT32 z, csc::UINT32 y, csc::UINT32 x )
{
  CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::setAPGCounterGroupMsk - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "setAPGCounterGroupMsk()");
  THROW_FORMAT(e);  
  return 0; // suppress compiler warning
}
int CSCInstrumentType::getAPGCounterGroupPre(csc::UINT32 chan_num, CSC::DMD::CSCAPGCounterGroup cg,  csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x )
{
   CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::setAPGCounterGroupPre - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "setAPGCounterGroupPre()");
  THROW_FORMAT(e);  
  return 0; // suppress compiler warning
}
int CSCInstrumentType::setAPGCounterGroupPre( CSC::DMD::CSCAPGCounterGroup cg,  csc::UINT32 z, csc::UINT32 y, csc::UINT32 x )
{
   CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::setAPGCounterGroupPre - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "setAPGCounterGroupPre()");
  THROW_FORMAT(e);  
  return 0; // suppress compiler warning
}


// end of APG APIs

void CSCInstrumentType::loadAPGCounterGroups( CSCAPGCounterGroupBlockBase &apgCounterGrpBlk )
{
  CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::loadAPGCounterGrops - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "loadAPGCounterGrops()");
  THROW_FORMAT(e);    
}


void CSCInstrumentType::loadAPGMiscCounters( CSCAPGMiscCountersGroupBase &miscCounter )
{
  CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::loadAPGMiscCounters - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "loadAPGMiscCounters");
  THROW_FORMAT(e);
}

void CSCInstrumentType::loadAPGAddrOutputTGInputMux( csc::SignalID sigID, csc::UINT32 mux,
                                             csc::UINT32 regValue )
{
  CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::loadAPGAddrOutputTGInputMux - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "loadAPGAddrOutputTGInputMux()");
  THROW_FORMAT(e); 
}


void CSCInstrumentType::loadAPGTopoOutputTGInputMux( csc::SignalID sigID, csc::UINT32 mux,
                                             csc::UINT32 regValue )
{
  CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::loadAPGTopoOutputTGInputMux - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "loadAPGTopoOutputTGInputMux()");
  THROW_FORMAT(e); 
}

void CSCInstrumentType::loadAPGDataGenInMuxes( CSCAPGDataGenInMuxGroupBase &apgInMuxGroupBase )
{
  CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::loadAPGDataGenInMuxes - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "loadAPGTopoOutputTGInputMux()");
  THROW_FORMAT(e); 
}

void CSCInstrumentType::loadAPGDataSetRAM( CSCAPGDataGenRamBlockBase &apgGenRamBlockBase )
{
  CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::loadAPGDataSetRAM - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "loadAPGDataSetRAM()");
  THROW_FORMAT(e); 
}


void CSCInstrumentType::loadAPGScramTopoInMuxes(CSCAPGScramTopoInMuxGroupBase& scramTopoMuxes)
{
  CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::loadAPGScramTopoInMuxes - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "loadAPGScramTopoInMuxes()");
  THROW_FORMAT(e); 
}


void CSCInstrumentType::loadAPGScrambleRam(CSCAPGScrambleRamGroupBase& scramRam)
{
  CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::loadAPGScrambleRam - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "loadAPGScrambleRam()");
  THROW_FORMAT(e); 
}


void CSCInstrumentType::loadAPGTopoRAM(CSCAPGTopoRamGroupBase& topoRam)
{
  CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::loadAPGTopoRAM - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "loadAPGTopoRAM()");
  THROW_FORMAT(e); 
}


void CSCInstrumentType::loadHistControl(CSC::DMD::CSCCaptureMode mode,csc::UINT32 stopCounter,
                       std::vector< CSC::DMD::CSCHistArm>&arm_en,std::vector<unsigned long long>&arm_val,
                       std::vector< CSC::DMD::CSCHistTrig >&trig_en,std::vector<unsigned long long>&trig_val)
{
  CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::loadHistControl - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "loadAPGTopoRAM()");
  THROW_FORMAT(e); 
}
void CSCInstrumentType::clearCommRAM(csc::SignalID sigID)
{
  CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::clearCommRAM - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "clearCommRAM()");
  THROW_FORMAT(e); 
}

unsigned long long
CSCInstrumentType::getCommRAMEntry(csc::SignalID sigID,
                                   const csc::UINT32 address){ 
  CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::getCommRAMEntry - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "getCommRAMEntry()");
  THROW_FORMAT(e); 
  return 0; // suppress compiler warning
}

void CSCInstrumentType::clearCommRAM(csc::SignalID sigID,
                                     const csc::UINT32 address)
{
  CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::clearCommRAM by address - This API is not supported on specified instrument.");
  e.setFormattedMessage(e.getFormat(), "clearCommRAM()");
  THROW_FORMAT(e); 
}

void CSCInstrumentType::readTGHistRAM(const csc::SignalID sigID, const std::string& sigName,
                                      std::vector<std::string>& sigNameList, std::vector<csc::UINT32>& fCntAList,
                                      std::vector<csc::UINT32>& fCntBList, std::vector<csc::UINT32>& tgData)
{
   CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::readTGHistRAM - This API is not supported on specified instrument.");
   e.setFormattedMessage(e.getFormat(), "readTGHistRAM()");
   THROW_FORMAT(e);   
}

void CSCInstrumentType::readTGHistRamBySite(csc::UINT32 siteNum, const csc::SignalID sigID, const std::string& sigName,
                                      std::vector<std::string>& sigNameList, std::vector<csc::UINT32>& fCntAList,
                                      std::vector<csc::UINT32>& fCntBList, std::vector<csc::UINT32>& tgData)
{
   CSCErrorServicesInstrTypeNotSupportAPIException e("CSCInstrumentType::readTGHistRamBySite - This API is not supported on specified instrument.");
   e.setFormattedMessage(e.getFormat(), "readTGHistRAM()");
   THROW_FORMAT(e);   
}

void CSCInstrumentType::setJTC( std::vector< csc::UINT32 > &vecJTC, std::vector<csc::VecMemAddr> &vecAddr )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setJTC - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setJTC()");    THROW_FORMAT(e);
}

void CSCInstrumentType::loadIdleBuf(char* pIdleBuf)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::loadIdleBuf - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "loadIdleBuf()");    THROW_FORMAT(e);
}

void CSCInstrumentType::routeEvents(const csc::Slot slot, 
    const map<const CSCEvent, RouteID, CSCEvent>& mapEvents,
    const set<UINT32>& setEventLines, multimap<UINT32, const CSCEvent*>& mapConnections)
{
    throwNotSupportedMethod ( "routeEvents" );
}

// SPI control
void CSCInstrumentType::setSPITransferLength(SignalID sigGroupID, Site site, const csc::UINT32 length)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setSPITransferLength() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setSPITransferLength()");
    THROW_FORMAT(e);    
}

csc::UINT32 CSCInstrumentType::getSPITransferLength(SignalID sigGroupID, Site site)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getSPITransferLength() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getSPITransferLength()");
    THROW_FORMAT(e);    
    return 0; // suppress compiler warning
}

void CSCInstrumentType::setSPIClockRate(SignalID sigGroupID, Site site, const double frequency)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setSPIClockRate() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setSPIClockRate()");
    THROW_FORMAT(e);    
}

double CSCInstrumentType::getSPIClockRate(SignalID sigGroupID, Site site)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getSPIClockRate() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getSPIClockRate()");
    THROW_FORMAT(e);    
    return 0.0; // suppress compiler warning
}

void CSCInstrumentType::setSPITransferOrder(SignalID sigGroupID, Site site, const CSCSPITransferOrder transferOrder)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setSPITransferOrder() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setSPITransferOrder()");
    THROW_FORMAT(e);    
}

CSCSPITransferOrder CSCInstrumentType::getSPITransferOrder(SignalID sigGroupID, Site site)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getSPITransferOrder() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getSPITransferOrder()");
    THROW_FORMAT(e);    
  return XFERORDER_MSB_FIRST; // suppress compiler warning
}

void CSCInstrumentType::writeSPI(SignalID sigGroupID, Site site, const csc::UINT32 data)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::writeSPI() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "writeSPI()");
    THROW_FORMAT(e);    
}

csc::UINT32 CSCInstrumentType::readSPI(SignalID sigGroupID, Site site)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::readSPI() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "readSPI()");
    THROW_FORMAT(e);    
    return 0; // suppress compiler warning
}

void CSCInstrumentType::enableSPI(SignalID sigGroupID, Site site, bool enable)
{
    if (enable)
    {
        CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::enableSPI() - This API is not supported on specified instrument.");
        e.setFormattedMessage(e.getFormat(), "enableSPI()");
        THROW_FORMAT(e);    
    }
    else
    {
        CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::disableSPI() - This API is not supported on specified instrument.");
        e.setFormattedMessage(e.getFormat(), "disableSPI()");
        THROW_FORMAT(e);    
    }
}

bool CSCInstrumentType::isSPIEnabled(SignalID sigGroupID, Site site)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::isSPIEnabled() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "isSPIEnabled()");
    THROW_FORMAT(e);    
    return 0; // suppress compiler warning
}

void CSCInstrumentType::setSPITimeout(SignalID sigGroupID, Site site, const double frequency)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setSPITimeout() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setSPITimeout()");
    THROW_FORMAT(e);    
}

double CSCInstrumentType::getSPITimeout(SignalID sigGroupID, Site site)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getSPITimeout() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getSPITimeout()");
    THROW_FORMAT(e);    
    return 0.0; // suppress compiler warning
}

bool CSCInstrumentType::routeLocalEvents(const Slot slot, 
        const CSCEvent& src, const vector<CSCEvent>& listDest)
{
    //  by default instrument does not support local routing
    return false;
}

void CSCInstrumentType::clearRoutes(const csc::Slot slot)
{
    throwNotSupportedMethod ( "clearRoutes" );
}

void CSCInstrumentType::generateTrigger(SignalID sigGroupID, CSCEventType trigType)
{
    throwNotSupportedMethod ( "generateTrigger" );
}

void 
CSCInstrumentType::setIOL ( csc::SignalID sigID,   double sourceCurrent, double range )
{
    throwNotSupportedMethod ( "setIOL" );
}

double 
CSCInstrumentType::getIOL ( csc::SignalID sigID )
{
    throwNotSupportedMethod ( "getIOL" );
	return 0.0; // suppress compiler warning
}

void 
CSCInstrumentType::setIOH ( csc::SignalID sigID,
			    double        sourceCurrent,
			    double        range )
{
    throwNotSupportedMethod ( "setIOH" );
}

double 
CSCInstrumentType::getIOH ( csc::SignalID sigID )
{
    throwNotSupportedMethod ( "getIOH" );
	return 0.0; // suppress compiler warning
}


double 
CSCInstrumentType::getLoadIRange ( csc::SignalID sigID )
{
    throwNotSupportedMethod ( "getLoadIRange" );
	return 0.0; // suppress compiler warning
}


void 
CSCInstrumentType::setLoadVref0 ( csc::SignalID sigId,
				  double        voltage, 
				  double        range )
{
    throwNotSupportedMethod ( "setLoadVref0" );
}

double 
CSCInstrumentType::getLoadVref0 ( csc::SignalID sigId )
{
    throwNotSupportedMethod ( "getLoadVref0" );
	return 0.0; // suppress compiler warning
}


void 
CSCInstrumentType::setLoadVref1 ( csc::SignalID sigId,
				  double        voltage,
				  double        range )
{
    throwNotSupportedMethod ( "setLoadVref1" );
}

double 
CSCInstrumentType::getLoadVref1 ( csc::SignalID sigId )
{
    throwNotSupportedMethod ( "getLoadVref1" );
	return 0.0; // suppress compiler warning
}


double 
CSCInstrumentType::getLoadVRange ( csc::SignalID sigId )
{
    throwNotSupportedMethod ( "getLoadVRange" );
	return 0.0; // suppress compiler warning
}


void
CSCInstrumentType::setForceLoadVRef0 ( csc::SignalID sigId )
{
    throwNotSupportedMethod ( "setForceLoadVRef0" );
}

void
CSCInstrumentType::setForceLoadVRef1 ( csc::SignalID sigId )
{
    throwNotSupportedMethod ( "setForceLoadVRef1" );
}


unsigned int
CSCInstrumentType::getLoadVrefSelectStatus  ( csc::SignalID sigId )
{
    throwNotSupportedMethod ( "getLoadVrefSelectStatus" );
	return 0;
}


void 
CSCInstrumentType::setMeasMode ( csc::SignalID           sigId,
				 CSC::DMD::CSCMeasMode   measureMode,
				 double                  range )
{
    throwNotSupportedMethod ( "setMeasMode" );
}
				      
void
CSCInstrumentType::getMeasMode ( csc::SignalID           sigId, 
			      CSC::DMD::CSCMeasMode&  measureMode,
			      double&                 range )
{
    throwNotSupportedMethod ( "getMeasMode" );
}

void
CSCInstrumentType::setVLimitHi ( csc::SignalID    sigId,
				 double           hiLimit,
				 double           vrange )
{
    throwNotSupportedMethod ( "setVLimitHi" );
}

double
CSCInstrumentType::getVLimitHi ( csc::SignalID    sigId )
{
    throwNotSupportedMethod ( "getVLimitHi" );
	return 0.0; // suppress compiler warning
}


void
CSCInstrumentType::setVLimitLo ( csc::SignalID    sigId,
				double           hiLimit,
				double           vrange )
{
    throwNotSupportedMethod ( "setVLimitLo" );
}

double
CSCInstrumentType::getVLimitLo ( csc::SignalID    sigId )
{
    throwNotSupportedMethod ( "getVLimitLo" );
	return 0.0; // suppress compiler warning
}
				      

void
CSCInstrumentType::setILimitHi ( csc::SignalID    sigId,
				double           hiLimit,
				double           vrange )
{
    throwNotSupportedMethod ( "setILimitHi" );
}

double
CSCInstrumentType::getILimitHi ( csc::SignalID    sigId )
{
    throwNotSupportedMethod ( "getILimitHi" );
	return 0.0; // suppress compiler warning
}

void
CSCInstrumentType::setILimitLo ( csc::SignalID    sigId,
				double           hiLimit,
				double           vrange )
{
    throwNotSupportedMethod ( "setILimitLo" );
}

double
CSCInstrumentType::getILimitLo ( csc::SignalID    sigId )
{
    throwNotSupportedMethod ( "getILimitLo" );
	return 0.0; // suppress compiler warning
}

void
CSCInstrumentType::setStaticExpectDataMask ( csc::SignalID             sigId,
					     CSC::DMD::CSCCompareState compareState)
{
    throwNotSupportedMethod ( "setStaticExpectDataMask" );
}

CSC::DMD::CSCCompareState
CSCInstrumentType::getStaticExpectDataMask ( csc::SignalID sigId )
{
    throwNotSupportedMethod ( "getStaticExpectDataMask" );
	return CSC::DMD::CMPSTATE_UNKNOWN;
}

void 
CSCInstrumentType::arm ( )
{
    throwNotSupportedMethod ( "arm" );
}

void 
CSCInstrumentType::disArm ( )
{
    throwNotSupportedMethod ( "disarm" );
}

void
CSCInstrumentType::setNumberOfVectorsToCollect ( unsigned int samplesPerVector )
{
    throwNotSupportedMethod ( "setNumberOfVectorsToCollect" );
}

unsigned int 
CSCInstrumentType::getNumberOfVectorsToCollect ( )
{
    throwNotSupportedMethod ( "getNumberOfVectorsToCollect" );
	return 0;
}

void
CSCInstrumentType::setNumberOfSamplesPerVector ( unsigned int samplesPerVector )
{
    throwNotSupportedMethod ( "setNumberOfSamplesPerVector" );
}

unsigned int 
CSCInstrumentType::getNumberOfSamplesPerVector ( )
{
    throwNotSupportedMethod ( "getNumberOfSamplesPerVector" );
	return 0;
}

void 
CSCInstrumentType::setCompareMode(CSCLDICompMode compareMode)
{
    throwNotSupportedMethod ( "setCompareMode" );
}

CSCLDICompMode 
CSCInstrumentType::getCompareMode()
{
    throwNotSupportedMethod ( "getCompareMode" );
	return CSC::DMD::LDI_DYNAMIC;
}

void
CSCInstrumentType::setFailMask ( csc::SignalID sigId )
{
    throwNotSupportedMethod ( "setFailMask" );
}

void
CSCInstrumentType::clearFailMask ( csc::SignalID sigId )
{
    throwNotSupportedMethod ( "clearFailMask" );
}

bool
CSCInstrumentType::getFailMask ( csc::SignalID sigId )
{
    throwNotSupportedMethod ( "getFailMask" );
	return false;
}

void 
CSCInstrumentType::getCapturedData ( csc::SignalID              sigId,
				     int                        siteNumber,
				     csc::UINT32              startRecord,
				     csc::UINT32              recordCount,
				     bool                       signalMajorOrder,
				     csc::UINT32*             capturedData,
				     CSC::DMD::CSCControlFlags* failstatus )
{
    throwNotSupportedMethod ( "getCapturedData" );
}

void 
CSCInstrumentType::throwNotSupportedMethod ( const std::string& funcName )
{
    string msg = "CInstrumentType::" + funcName + 
	" - This API is not supported on the specified instrument.";

    CSCErrorServicesInstrTypeNotSupportAPIException e( msg );
						  
    string func = funcName + "()";
    e.setFormattedMessage(e.getFormat(), func.c_str( ) );

    THROW_FORMAT(e);    
}



// VIS advanced features
void CSCInstrumentType::getMeasData(csc::SignalID sigID, csc::Site site, csc::UINT32 offset, csc::UINT32 count, std::vector<double> &values)
{
  throwNotSupportedMethod("getMeasData");
}



void CSCInstrumentType::getMeasCount(csc::SignalID sigID, csc::Site site, csc::UINT32& count)
{
  throwNotSupportedMethod("getMeasCount");
}

void CSCInstrumentType::setMeasTriggerLine(csc::SignalID sigGroupID, vis16::CSCVIS16TriggerLine trigger) 
{
  throwNotSupportedMethod("setMeasTriggerLine");
}

void CSCInstrumentType::getMeasTriggerLine(csc::UINT32 channel, vis16::CSCVIS16TriggerLine &trigger) 
{
  throwNotSupportedMethod("getMeasTriggerLine");
}

void CSCInstrumentType::resetDigitizer(csc::SignalID sigGroupID) 
{
  throwNotSupportedMethod("resetDigitizer");
}

void CSCInstrumentType::setContinuousMeasMode(csc::SignalID sigGroupID, bool enable)
{
  throwNotSupportedMethod("setContinuousMeasMode");
}

void CSCInstrumentType::getContinuousMeasMode(csc::SignalID sigID, bool& enabled)
{
  throwNotSupportedMethod("getContinuousMeasMode");
}

void CSCInstrumentType::setExtMeasTrigger(csc::SignalID sigGroupID, vis16::CSCVIS16TriggerSource source)
{
  throwNotSupportedMethod("setExtMeasTrigger");
}

void CSCInstrumentType::getExtMeasTrigger(csc::SignalID sigID, vis16::CSCVIS16TriggerSource &source)
{
  throwNotSupportedMethod("getExtMeasTrigger");
}
   
void CSCInstrumentType::setGenerator(csc::SignalID sigGroupID, vis16::CSCVIS16GateState state)
{
  throwNotSupportedMethod("setGenerator");
}

void CSCInstrumentType::getGenerator(csc::SignalID sigID, vis16::CSCVIS16GateState &state)
{
  throwNotSupportedMethod("getGenerator");
}

void CSCInstrumentType::setGeneratorTrigger(csc::SignalID sigGroupID, vis16::CSCVIS16TriggerLine trigger)
{
  throwNotSupportedMethod("setGeneratorTrigger");
}

void CSCInstrumentType::getGeneratorTrigger(csc::SignalID sigID, vis16::CSCVIS16TriggerLine &trigger)
{
  throwNotSupportedMethod("getGeneratorTrigger");
}

void CSCInstrumentType::setGeneratorTimer(csc::SignalID sigGroupID,  double delay, double duration, vis16::CSCVIS16TriggerSource source)
{
  throwNotSupportedMethod("setGeneratorTimer");
}

void CSCInstrumentType::getGeneratorTimer(csc::SignalID sigID,  double &delay, double &duration, vis16::CSCVIS16TriggerSource &source)
{
  throwNotSupportedMethod("getGeneratorTimer");
}

void CSCInstrumentType::setGeneratorWaveform(csc::SignalID sigGroupID, const std::string& wfName)
{
  throwNotSupportedMethod("setGeneratorWaveform");
}

void CSCInstrumentType::getGeneratorWaveform(csc::SignalID sigID, std::string& wfName)
{
  throwNotSupportedMethod("getGeneratorWaveform");
}

void CSCInstrumentType::setGeneratorStepTrigger(csc::SignalID sigGroupID, vis16::CSCVIS16TriggerLine trigger)
{
  throwNotSupportedMethod("setGeneratorStepTrigger");
}

void CSCInstrumentType::getGeneratorStepTrigger(csc::SignalID sigID, vis16::CSCVIS16TriggerLine& trigger)
{
  throwNotSupportedMethod("getGeneratorStepTrigger");
}

void CSCInstrumentType::visSetGenModulationMode(csc::SignalID sigID, CSC::DMD::CSCModulationMode mode)
{
  throwNotSupportedMethod("visSetGenModulationMode");
}
void CSCInstrumentType::visGetGenModulationMode(csc::SignalID sigID, 
                                                csc::Site     site,
                                                CSC::DMD::CSCModulationMode &mode)
{
  throwNotSupportedMethod("visGetGenModulationMode");
}


void CSCInstrumentType::visSetGeneratorMode(csc::SignalID sigGroupID, vis16::CSCVIS16Waveforms waveform, bool extStep, bool extDir, bool forward)
{
  throwNotSupportedMethod("visSetGeneratorMode");
}

void CSCInstrumentType::visGetGeneratorStepMode( csc::SignalID sigGroupID, 
                                                 csc::Site     site,
                                                 bool& useStepMode)
{
  throwNotSupportedMethod("visGetGeneratorStepMode");
}

void CSCInstrumentType::visGetGenDirectionForward(csc::SignalID sigID, 
                                                  csc::Site     site,
                                                  bool& useForward)
{
  throwNotSupportedMethod("visGetDirectionForward");
}

void CSCInstrumentType::visSetGenFrequency(csc::SignalID sigID, csc::UINT32 frequ)
{
  throwNotSupportedMethod("visSetGenFrequency");
}

void CSCInstrumentType::visGetGenFrequency(csc::SignalID sigID, 
                                           csc::Site     site,
                                           csc::UINT32 &frequ)
{
  throwNotSupportedMethod("visGetGenFrequency");
}

void CSCInstrumentType::visSetGenIncrement(csc::SignalID sigID, csc::UINT32 increment)
{
  throwNotSupportedMethod("visSetGenIncrement");
}

void CSCInstrumentType::visGetGenIncrement(csc::SignalID sigID, 
                                           csc::Site     site,
                                           csc::UINT32 &increment)
{
  throwNotSupportedMethod("visGetIncrement");
}
void CSCInstrumentType::visSetGenStartValue(csc::SignalID sigID, csc::UINT32 value)
{
  throwNotSupportedMethod("visSetGenStartValue");
}

void CSCInstrumentType::visGetGenStartValue(csc::SignalID sigID, 
                                            csc::Site     site,
                                            csc::UINT32 &value)
{
  throwNotSupportedMethod("visGetGenStartValue");
}

void CSCInstrumentType::visSetGenStopValue(csc::SignalID sigID, csc::UINT32 value)
{
  throwNotSupportedMethod("visSetGenStopValue");
}

void CSCInstrumentType::visGetGenStopValue(csc::SignalID sigID, 
                                           csc::Site     site,
                                           csc::UINT32 &value)
{
  throwNotSupportedMethod("visGetGenStopValue");
}

void CSCInstrumentType::visSetGenInitialValue(csc::SignalID sigGroupID, csc::UINT32 phase)
{
  throwNotSupportedMethod("visSetGenInitialValue");
}

void CSCInstrumentType::visGetGenInitialValue(csc::SignalID sigID, 
                                              csc::Site     site,
                                              csc::UINT32 &phase)
{
  throwNotSupportedMethod("visGetGenInitialValue");
}

void CSCInstrumentType::visSetGenAmplitude(csc::SignalID sigGroupID, 
                                           csc::UINT32 amplitude)
{
  throwNotSupportedMethod("visSetGenAmplitude");
}

void CSCInstrumentType::visGetGenAmplitude(csc::SignalID sigID, 
                                           csc::Site     site,
                                           csc::UINT32 &amplitude)
{
  throwNotSupportedMethod("visGetGenAmplitude");
}

void CSCInstrumentType::visSetGenLoopCount(csc::SignalID sigID, csc::UINT32 count)
{
  throwNotSupportedMethod("visSetGenLoopCount");
}

void CSCInstrumentType::visGetGenLoopCount(csc::SignalID sigID, 
                                           csc::Site     site,
                                           csc::UINT32 &count)
{
  throwNotSupportedMethod("visGetGenLoopCount");
}

void CSCInstrumentType::visLoadWaveform(csc::SignalID sigGroupID, csc::UINT32 offset, 
                                        CSC::DMD::CSCModulationMode modulationMode,
                                        std::vector<double>& waveDoubData)
{
  throwNotSupportedMethod("visLoadWaveform");
}

bool CSCInstrumentType::downloadWaveform(csc::SignalID sigGroupID, const std::string& wave)
{
  throwNotSupportedMethod("downloadWaveform");
  return false; // suppress compiler warning
}

//bool CSCInstrumentType::downloadNormalisedWaveform(csc::SignalID sigGroupID, csc::UINT32 offset, const std::string& wave)
//{
//  throwNotSupportedMethod("downloadNormalisedWaveform");
//  return false; // suppress compiler warning
//}

CSC::DMD::CSCCompareState CSCInstrumentType::getVComp(csc::SignalID sigID, csc::Site site)
{
  throwNotSupportedMethod("getVComp");
  return CMPSTATE_UNKNOWN; // suppress compiler warning
}

CSC::DMD::CSCCompareState CSCInstrumentType::getIComp(csc::SignalID sigID, csc::Site site)
{
  throwNotSupportedMethod("getIComp");
  return CMPSTATE_UNKNOWN; // suppress compiler warning
}
   
   // Memory Configuration
void CSCInstrumentType::setMemoryConfiguration(csc::SignalID sigGroupID, csc::UINT32 waveMemory, csc::UINT32 measureMemory, csc::UINT32 sampleMemory, csc::UINT32 tmuMemory)
{
  throwNotSupportedMethod("setMemoryConfiguration");
}

void CSCInstrumentType::getMemoryConfiguration(csc::SignalID sigID, csc::UINT32 &waveMemory, csc::UINT32 &measureMemory, csc::UINT32 &sampleMemory, csc::UINT32 &tmuMemory)
{
  throwNotSupportedMethod("getMemoryConfiguration");
}
                               
   // Kelvin Test Functions
void CSCInstrumentType::doKelvinTest(csc::SignalID sigGroupID)
{
  throwNotSupportedMethod("doKelvinTest");
}

void CSCInstrumentType::getKelvin(csc::SignalID sigID, csc::Site site, CSC::DMD::CSCKelvinResult& res)
{
  throwNotSupportedMethod("getKelvin");
}

   // Additional TMS stuff
void CSCInstrumentType::tmsSetStartLine(csc::SignalID sigID, vis16::CSCVIS16TriggerLine line)
{
  throwNotSupportedMethod("tmsSetStartLine");
}

vis16::CSCVIS16TriggerLine CSCInstrumentType::tmsGetStartLine(csc::SignalID sigID)
{
  throwNotSupportedMethod("tmsGetStartLine");
  return vis16::TrgNone; // suppress compiler warning
}

void CSCInstrumentType::tmsSetStopLine(csc::SignalID sigID, vis16::CSCVIS16TriggerLine line)
{
  throwNotSupportedMethod("tmsSetStopLine");
}

vis16::CSCVIS16TriggerLine CSCInstrumentType::tmsGetStopLine(csc::SignalID sigID)
{
  throwNotSupportedMethod("tmsGetStopLine");
  return vis16::TrgNone; // suppress compiler warning
}

void CSCInstrumentType::tmsIcSetArm(csc::SignalID sigGroupID, vis16::CSCVIS16GateState state)
{
  throwNotSupportedMethod("tmsIcSetArm");
}

void CSCInstrumentType::tmsIcGetArm(csc::SignalID sigID, vis16::CSCVIS16GateState &state)
{
  throwNotSupportedMethod("tmsIcGetArm");
}

void CSCInstrumentType::tmsIcSetArmTrigger(csc::SignalID sigGroupID, vis16::CSCVIS16TriggerLine trigger)
{
  throwNotSupportedMethod("tmsIcSetArmTrigger");
}

void CSCInstrumentType::tmsIcGetArmTrigger(csc::SignalID sigID, vis16::CSCVIS16TriggerLine &trigger)
{
  throwNotSupportedMethod("tmsIcGetArmTrigger");
}

void CSCInstrumentType::tmsIcSetArmTimer(csc::SignalID sigGroupID,  double delay, double duration, vis16::CSCVIS16TriggerSource source)
{
  throwNotSupportedMethod("tmsIcSetArmTimer");
}

void CSCInstrumentType::tmsIcGetArmTimer(csc::SignalID sigGroupID,  double& delay, double& duration, vis16::CSCVIS16TriggerSource& source)
{
  throwNotSupportedMethod("tmsIcGetArmTimer");
}

void CSCInstrumentType::setMGate(csc::SignalID sigGroupID, vis16::CSCVIS16GateState state) 
{
  throwNotSupportedMethod("setMGate");
}

void CSCInstrumentType::getMGate(csc::SignalID sigID, vis16::CSCVIS16GateState &state) 
{
  throwNotSupportedMethod("getMGate");
}

void CSCInstrumentType::setMGateTrigger(csc::SignalID sigGroupID, vis16::CSCVIS16TriggerLine trigger)
{
  throwNotSupportedMethod("setMGateTrigger");
}

void CSCInstrumentType::getMGateTrigger(csc::SignalID sigID, vis16::CSCVIS16TriggerLine &trigger)
{
  throwNotSupportedMethod("getMGateTrigger");
}

void CSCInstrumentType::setMGateTimer(csc::SignalID sigGroupID,  double delay, double duration, vis16::CSCVIS16TriggerSource source)
{
  throwNotSupportedMethod("setMGateTimer");
}

void CSCInstrumentType::getMGateTimer(csc::SignalID sigID,  double &delay, double &duration, vis16::CSCVIS16TriggerSource &source)
{
  throwNotSupportedMethod("getMGateTimer");
}

void CSCInstrumentType::initFormatLogicRam()
{
  throwNotSupportedMethod("initFormatLogicRam");
}

void CSCInstrumentType::setDCMCaptureStartAddress(unsigned long long address)
{
    throwNotSupportedMethod ( "setDCMCaptureStartAddress" );
}

void CSCInstrumentType::unsetDCMCaptureStartAddress()
{
    throwNotSupportedMethod ( "unsetDCMCaptureStartAddress" );
}

csc::VecMemAddr CSCInstrumentType::getValidScanAddress(csc::VecMemAddr uiAddr)
{
    throwNotSupportedMethod("getLegalScanAddress");
    return uiAddr;
}
void 
CSCInstrumentType::getAllAcTgEdgeTypes ( const csc::SignalID  sigID,
					 vector< int>&        allTgEdgeTypes )
{
    throwNotSupportedMethod ( "getAllAcTgEdgeTypes" );
}

void 
CSCInstrumentType::setAcCalibratedState ( const csc::SignalID  sigID,
					  bool                 calibratedState )
{
    throwNotSupportedMethod ( "setAcCalibratedState" );
}

void 
CSCInstrumentType::getAcCalibratedState ( const csc::SignalID  sigID,
					  bool&                calibratedState )
{
    throwNotSupportedMethod ( "getAcCalibratedState" );
}

void
CSCInstrumentType::setAcCalRevLevel ( const csc::SignalID sigID,
				      unsigned int        majorRev,
				      unsigned int        minorRev)
{
    throwNotSupportedMethod ( "setAcCalRevLevel" );
}

void
CSCInstrumentType::getAcCalRevLevel ( const csc::SignalID sigID,
				      unsigned int&        majorRev,
				      unsigned int&        minorRev)
{
    throwNotSupportedMethod ( "getAcCalRevLevel" );
}
    
void 
CSCInstrumentType::setAcCalibrationDate ( const csc::SignalID sigID,
					  const time_t&       date )
{
    throwNotSupportedMethod ( "setAcCalibrationDate" );
}

void 
CSCInstrumentType::getAcCalibrationDate ( const csc::SignalID sigID,
					  time_t&             date )
{
    throwNotSupportedMethod ( "getAcCalibrationDate" );
}
//-------------------------------------------------------------------
//
void
CSCInstrumentType::setAcCalVenusType ( const csc::SignalID sigID,
				       unsigned int venusType )
{
    throwNotSupportedMethod ( "setAcCalVenusType" );
}

//-------------------------------------------------------------------
//
void
CSCInstrumentType::getAcCalVenusType ( const csc::SignalID sigID,
				       unsigned int& venusType )
{
    throwNotSupportedMethod ( "getAcCalVenusType" );
}

//-------------------------------------------------------------------
//
void
CSCInstrumentType::setAcCalTimeScale ( const csc::SignalID sigID,
				       double              timeScale )
{
    throwNotSupportedMethod ( "setAcCalTimeScale" );
}

//-------------------------------------------------------------------
//
void
CSCInstrumentType::getAcCalTimeScale ( const csc::SignalID sigID,
				       double&             timeScale )
{
    throwNotSupportedMethod ( "getAcCalTimeScale" );
}

    
void 
CSCInstrumentType::setAcCalibrationData ( const csc::SignalID                            sigID,
					  const std::string&                              edgeType,
					  const std::vector< std::vector<unsigned int> >& calValues)
{
    throwNotSupportedMethod ( "setAcCalibrationData" );
}

void 
CSCInstrumentType::getAcCalibrationData ( const csc::SignalID                      sigID,
					  const std::string&                        edgeType,
					  std::vector< std::vector<unsigned int> >& calValues)
{
    throwNotSupportedMethod ( "getAcCalibrationData" );
}

void 
CSCInstrumentType::saveAcCalibrationData ( const csc::SignalID sigID)
{
    throwNotSupportedMethod ( "saveAcCalibrationData" );
}

void
CSCInstrumentType::setAcCalTypeLegacyCommonNode  ( const csc::SignalID sigID )
{
    throwNotSupportedMethod ( "setAcCalTypeLegacyCommonNode " );
}

bool
CSCInstrumentType::isMixedAcCalTimingTypes ( const csc::SignalID sigID )
{
    throwNotSupportedMethod ( "setAcCalTypeLegacyCommonNode " );
    return false;
}

const std::string&
CSCInstrumentType::getAcCalSerialNum ( const csc::SignalID sigID )
{
    m_dummyString = "";
    throwNotSupportedMethod ( "getAcCalSerialNum " );
    return m_dummyString;
}
 
void CSCInstrumentType::setStopCounter(const csc::UINT32 stopCounter)
{
    throwNotSupportedMethod ( "setStopCounter" );
}

csc::UINT32 CSCInstrumentType::getStopCounter()
{
    throwNotSupportedMethod ( "getStopCounter" );
    return 0;
}

void CSCInstrumentType::enableStopCounter()
{
    throwNotSupportedMethod ( "enableStopCounter" );
}

void CSCInstrumentType::disableStopCounter()
{
    throwNotSupportedMethod ( "disableStopCounter" );
}

CSC::DMD::CSCEnableStatus CSCInstrumentType::getStopCounterStatus()
{
    throwNotSupportedMethod ( "getStopCounterStatus" );
    return CSC::DMD::DISABLE;
}

void CSCInstrumentType::selectCaptureAttribute(const CSC::DMD::CSCDCMAttr attribute)
{
        selectCaptureAttribute(attribute, 3);
}
void CSCInstrumentType::selectCaptureAttribute(const CSC::DMD::CSCDCMAttr attribute, int mc_num)
{
    throwNotSupportedMethod ( "selectCaptureAttribute" );
}

CSC::DMD::CSCDCMAttr CSCInstrumentType::getCaptureAttribute()
{
    throwNotSupportedMethod ( "getCaptureAttribute" );
    return CSC::DMD::DCM_ATTR_CYC;
}


void CSCInstrumentType::setArmControl(const CSC::DMD::CSCDCMArm)
{
    throwNotSupportedMethod ( "setArmControl" );
}

CSC::DMD::CSCDCMArm CSCInstrumentType::getArmControl()
{
    throwNotSupportedMethod ( "getArmControl" );
    return DCM_ARM_DISABLE;
}

void CSCInstrumentType::setArmAddr(const unsigned long long vMemAddr)
{
    throwNotSupportedMethod ( "setArmAddr" );
}

void CSCInstrumentType::getArmAddr(unsigned long long &vMemAddr)
{
    throwNotSupportedMethod ( "getArmAddr" );
}

void CSCInstrumentType::setTrigCycle(const csc::UINT32 cycle)
{
    throwNotSupportedMethod ( "setTrigCycle" );
}

csc::UINT32 CSCInstrumentType::getTrigCycle()
{
    throwNotSupportedMethod ( "getTrigCycle" );
    return 0;
}

void CSCInstrumentType::setTrigControl(const CSC::DMD::CSCDCMTrig trig)  
{
    throwNotSupportedMethod ( "setTrigControl" );
}

CSC::DMD::CSCDCMTrig CSCInstrumentType::getTrigControl()
{
    throwNotSupportedMethod ( "getTrigControl" );
    return DCM_TRIG_DISABLE;
}

void CSCInstrumentType::resetArmTrig()
{
    throwNotSupportedMethod ( "resetArmTrig" );
}

void CSCInstrumentType::setDCMQualifyMode(const csc::UINT32 mode)
{
    throwNotSupportedMethod ( "setDCMQualifyMode" );
}

void CSCInstrumentType::setDCMCaptureMatchAddress(unsigned long long address)
{
    throwNotSupportedMethod ( "setDCMCaptureMatchAddress" );
}

void CSCInstrumentType::unsetDCMCaptureMatchAddress(unsigned long long address)
{
    throwNotSupportedMethod ( "unsetDCMCaptureMatchAddress" );
}

// HDVI
void 
CSCInstrumentType::enableAlarm(
                CSC::DMD::CSCHDVIAlarmCond toBeEnabled)
{
    throwNotSupportedMethod ( "enableAlarm" );
}

void 
CSCInstrumentType::disableAlarm(
                CSC::DMD::CSCHDVIAlarmCond toBeDisabled)
{
    throwNotSupportedMethod ( "disableAlarm" );
}

void 
CSCInstrumentType::getAlarmEnableStatus(
                CSC::DMD::CSCHDVIAlarmCond& status)
{
    throwNotSupportedMethod ( "getAlarmEnableStatus" );
}

void 
CSCInstrumentType::getRealtimeAlarm(
                bool& alarm)
{
    throwNotSupportedMethod ( "getRealtimeAlarm" );
}

void 
CSCInstrumentType::getLatchedAlarm(
                bool& alarm)
{
    throwNotSupportedMethod ( "getLatchedAlarm" );
}

void
CSCInstrumentType::resetAlarm()
{
    throwNotSupportedMethod ( "resetAlarm" );
}

void
CSCInstrumentType::resetAlarms()
{
    throwNotSupportedMethod ( "resetAlarm" );
}

void 
CSCInstrumentType::resetAlarm(
                CSC::DMD::CSCHDVIAlarmCond toBeReset)
{
    throwNotSupportedMethod ( "resetAlarm" );
}

//HDVI Signal
void
CSCInstrumentType::readReg(
                const csc::Slot slot, 
                const csc::UINT32 address,
                csc::UINT32& data)
{
    throwNotSupportedMethod ( "readReg" );
}

void 
CSCInstrumentType::writeReg(
                const csc::Slot slot, 
                const csc::UINT32 address, 
                const csc::UINT32 data)
{
    throwNotSupportedMethod ( "writeReg" );
}

void 
CSCInstrumentType::acquire(
                const csc::SignalID sigID)
{
    throwNotSupportedMethod ( "acquire" );
}

void 
CSCInstrumentType::select(
                const csc::SignalID sigID)
{
    throwNotSupportedMethod ( "select" );
}

void 
CSCInstrumentType::setGroupMode(
                const csc::UINT32 sigID, 
                CSC::DMD::CSCHDVIMode mode)
{
    throwNotSupportedMethod ( "setGroupMode" );
}

void 
CSCInstrumentType::getGroupMode(
                const csc::UINT32 sigID, 
                CSC::DMD::CSCHDVIMode& mode)
{
    throwNotSupportedMethod ( "getGroupMode" );
}

void 
CSCInstrumentType::close(
                const csc::SignalID sigID, 
                CSC::DMD::CSCHDVIVISConns connection)
{
    throwNotSupportedMethod ( "close" );
}

void 
CSCInstrumentType::open(
                const csc::SignalID sigID, 
                CSC::DMD::CSCHDVIVISConns connection)
{
    throwNotSupportedMethod ( "open" );
}

void 
CSCInstrumentType::getConnectedStatus(
                const csc::SignalID sigID,
                CSC::DMD::CSCHDVIVISConns& status)
{
    throwNotSupportedMethod ( "getConnectedStatus" );
}

void 
CSCInstrumentType::turnOn(
                    const csc::SignalID sigID)
{
    throwNotSupportedMethod ( "getConnectedStatus" );
}

void 
CSCInstrumentType::turnOff(
                    const csc::SignalID sigID)
{
    throwNotSupportedMethod ( "getConnectedStatus" );
}

void 
CSCInstrumentType::getOnOffStatus(
                    const csc::SignalID sigID,
                    CSC::DMD::CSCHDVIOnOffStatus& status)
{
    throwNotSupportedMethod ( "getOnOffStatus" );
}

void 
CSCInstrumentType::getGangFlag(
                    const csc::SignalID sigID,
                    bool & flag)
{
    throwNotSupportedMethod ( "getGangFlag" );
}

void 
CSCInstrumentType::setGangFlag(
                    const csc::SignalID sigID,
                    bool flag)
{
    throwNotSupportedMethod ( "setGangFlag" );
}

void CSCInstrumentType::getDynamicGangingEnable(csc::SignalID sigID, bool & flag)
{
    throwNotSupportedMethod ( "getDynamicGangingEnable" );
}

void CSCInstrumentType::setDynamicGangingEnable(csc::SignalID sigID, bool flag)
{
    throwNotSupportedMethod ( "setDynamicGangingEnable" );
}

//HDVI Shared functions between VIS and PAS. Signal->select determines the behaviour of these functions
void 
CSCInstrumentType::setLoopMode(
                const csc::SignalID sigID, 
                const bool loopEnable)
{
    throwNotSupportedMethod ( "setLoopMode" );
}

void 
CSCInstrumentType::getLoopMode(
                const csc::SignalID sigID,
                bool& mode)
{
    throwNotSupportedMethod ( "getLoopMode" );
}

void
CSCInstrumentType::getAvailableVRanges(
                const csc::SignalID sigID,
                std::vector<double>& vranges)
{
    throwNotSupportedMethod ( "getAvailableVRanges" );
}

void
CSCInstrumentType::getForceVRange(
                const csc::SignalID sigID,
                double& vrange)
{
    throwNotSupportedMethod ( "getForceVRange" );
}

void
CSCInstrumentType::setRunParameters(
                    const csc::SignalID sigID,
                    const string& waveformName)
{
    throwNotSupportedMethod ( "setRunParameters" );
}

void 
CSCInstrumentType::setStartAddress(
                const csc::SignalID sigID, 
                const csc::UINT32 startAddress)
{
    throwNotSupportedMethod ( "setStartAddress" );
}

void 
CSCInstrumentType::getStartAddress(
                const csc::SignalID sigID,
                csc::UINT32& address)
{
    throwNotSupportedMethod ( "getStartAddress" );
}

void 
CSCInstrumentType::setStopAddress(
                const csc::SignalID sigID, 
                const csc::UINT32 stopAddress)
{
    throwNotSupportedMethod ( "setStopAddress" );
}

void 
CSCInstrumentType::getStopAddress(
                const csc::SignalID sigID, 
                csc::UINT32& address)
{
    throwNotSupportedMethod ( "getStopAddress" );
}


void 
CSCInstrumentType::isBusy(
                const csc::SignalID sigID, 
                bool& isBusy)
{
    throwNotSupportedMethod ( "isBusy" );
}

void 
CSCInstrumentType::loadWaveform(
                const csc::SignalID sigID, 
                const std::string& waveformName, 
                const std::vector<double>& samples)
{
    throwNotSupportedMethod ( "loadWaveform" );
}

void 
CSCInstrumentType::loadWaveform(
                const csc::SignalID sigID, 
                const std::string& waveformName, 
                const CSC::DMD::CSCForceMode mode, 
                const double & forceRange, 
                const double & waveformRange,
                const std::vector<double>& samples)
{
    throwNotSupportedMethod ( "loadWaveform" );
}

void 
CSCInstrumentType::unloadWaveform(
                const csc::SignalID sigID, 
                const std::string& waveformName)
{
    throwNotSupportedMethod ( "unloadWaveform" );
}

void 
CSCInstrumentType::unloadAllWaveforms(
                const csc::SignalID sigID)
{
    throwNotSupportedMethod ( "unloadAllWaveforms" );
}

void
CSCInstrumentType::getLoadedWaveforms(
                const csc::SignalID sigID, 
                std::vector<std::string>& waveformNames, 
                std::vector<csc::UINT32>& addresses, 
                std::vector<csc::UINT32>& sizes)
{
    throwNotSupportedMethod ( "getLoadedWaveforms" );
}

void
CSCInstrumentType::trigger(
                    const csc::SignalID sigID,
                    const CSCHDVIRunDirection runDirection)
{
    throwNotSupportedMethod ( "trigger" );
}
void
CSCInstrumentType::trigger(
                    const csc::SignalID sigID)
{
    throwNotSupportedMethod ( "trigger" );
}

//HDVI VIS
void
CSCInstrumentType::selectVISMode(
                const csc::SignalID sigID,
                const CSC::DMD::CSCHDVIVISMode mode)
{
    throwNotSupportedMethod ( "selectVISMode" );
}

void
CSCInstrumentType::getSelectedVISMode(
                const csc::SignalID sigID,
                CSC::DMD::CSCHDVIVISMode& mode)
{
    throwNotSupportedMethod ( "getSelectedVISMode" );
}

void 
CSCInstrumentType::setForceMode(
                const csc::SignalID sigID, 
                const CSC::DMD::CSCForceMode mode)
{
    throwNotSupportedMethod ( "setForceMode" );
}

void 
CSCInstrumentType::setForceMode(
                const csc::SignalID sigID, 
                const CSC::DMD::CSCForceMode mode, 
                const std::vector<std::string>& gangSlaveSignals)
{
    throwNotSupportedMethod ( "setForceMode" );
}

void 
CSCInstrumentType::getForceMode(
                const csc::SignalID sigID,
                CSC::DMD::CSCForceMode& mode)
{
    throwNotSupportedMethod ( "getForceMode" );
}

void 
CSCInstrumentType::getGangedSignals(
                const csc::SignalID sigID, 
                std::vector<std::string>&)
{
    throwNotSupportedMethod ( "getGangedSignals" );
}

void  
CSCInstrumentType::connectDiffMeasPair(
                const csc::SignalID sigID, 
                const csc::SignalID pairedSigID)
{
    throwNotSupportedMethod ( "connectDiffMeasPair" );
}

void  
CSCInstrumentType::disconnectDiffMeasPair(
                const csc::SignalID sigID)
{
    throwNotSupportedMethod ( "disconnectDiffMeasPair" );
}

void 
CSCInstrumentType::getDiffMeasPair(
                const csc::SignalID sigID,
                csc::SignalID& pairedSigID )
{
    throwNotSupportedMethod ( "getDiffMeasPair" );
}

void
CSCInstrumentType::getAvailableIRanges(
                const csc::SignalID sigID,
                std::vector<double>& iranges)
{
    throwNotSupportedMethod ( "getAvailableIRanges" );
}

void 
CSCInstrumentType::setIClampSrc(
                const csc::SignalID sigID, 
                const double current, 
                const double range)
{
    throwNotSupportedMethod ( "setIClampSrc" );
}

void 
CSCInstrumentType::setIClampSink(
                const csc::SignalID sigID, 
                const double current, 
                const double range)
{
    throwNotSupportedMethod ( "setIClampSink" );
}

void
CSCInstrumentType::getIClampSrc(
                const csc::SignalID sigID,
                double& value)
{
    throwNotSupportedMethod ( "getIClampSrc" );
}

void
CSCInstrumentType::getIClampSink(
                const csc::SignalID sigID,
                double& value)
{
    throwNotSupportedMethod ( "getIClampSink" );
}

void
CSCInstrumentType::enableIClamp(
                const csc::SignalID sigID)
{
    throwNotSupportedMethod ( "enableIClamp" );
}

void
CSCInstrumentType::disableIClamp(
                const csc::SignalID sigID)
{
    throwNotSupportedMethod ( "disableIClamp" );
}
    
void
CSCInstrumentType::getIClampStatus(
                const csc::SignalID sigID,
                CSC::DMD::CSCIClampStatus& status)
{
    throwNotSupportedMethod ( "getIClampStatus" );
}

void 
CSCInstrumentType::enableAlarm(
                const csc::SignalID sigID, 
                CSC::DMD::CSCHDVIAlarmCond toBeEnabled)
{
    throwNotSupportedMethod ( "enableAlarm" );
}

void 
CSCInstrumentType::disableAlarm(
                const csc::SignalID sigID, 
                CSC::DMD::CSCHDVIAlarmCond toBeDisabled)
{
    throwNotSupportedMethod ( "disableAlarm" );
}

void
CSCInstrumentType::getAlarmEnableStatus(
                const csc::SignalID sigID,
                CSC::DMD::CSCHDVIAlarmCond& alarmCond)
{
    throwNotSupportedMethod ( "getAlarmEnableStatus" );
}

void
CSCInstrumentType::getRealtimeAlarmStatus(
                const csc::SignalID sigID,
                CSC::DMD::CSCHDVIAlarmCond& alarmCond)
{
    throwNotSupportedMethod ( "getRealtimeAlarmStatus" );
}

void
CSCInstrumentType::getLatchedAlarmStatus(
                const csc::SignalID sigID,
                CSC::DMD::CSCHDVIAlarmCond& alarmCond)
{
    throwNotSupportedMethod ( "getLatchedAlarmStatus" );
}

void 
CSCInstrumentType::resetAlarm(
                const csc::SignalID sigID, 
                CSC::DMD::CSCHDVIAlarmCond toBeReset)
{
    throwNotSupportedMethod ( "resetAlarm" );
}

void 
CSCInstrumentType::setAlarmLimit(
                const csc::SignalID sigID, 
                CSC::DMD::CSCHDVIAlarmCond alarmType, 
                const double limitValue)
{
    throwNotSupportedMethod ( "setAlarmLimit" );
}
                
void
CSCInstrumentType::getAlarmLimit(
                const csc::SignalID sigID, 
                CSC::DMD::CSCHDVIAlarmCond alarmType,
                double& limit)
{
    throwNotSupportedMethod ( "getAlarmLimit" );
}

void 
CSCInstrumentType::measure(
                 const csc::SignalID sigID,
                 double& measuredValue)
{
    throwNotSupportedMethod ( "measure" );                  
}

void 
CSCInstrumentType::startMeasure(
                 const csc::SignalID sigID)
{
    throwNotSupportedMethod ( "startMeasure" );                  
}

void 
CSCInstrumentType::startMeasure(
                 const csc::SignalID sigID,
                 unsigned int uCpuTrigDelay)
{
    throwNotSupportedMethod ( "startMeasure" );                  
}

void 
CSCInstrumentType::readMeasure(
                 const csc::SignalID sigID,
                 double& measuredValue)
{
    throwNotSupportedMethod ( "readMeasure" );                  
}

void 
CSCInstrumentType::clearMeasureMemory(
                 const csc::SignalID sigID)
{
    throwNotSupportedMethod ( "clearMeasureMemory" );                  
}
    
void
CSCInstrumentType::getCapturedSampleCount(
                const csc::SignalID sigID,
                csc::UINT32& count)
{
    throwNotSupportedMethod ( "getCapturedSampleCount" );
}

void 
CSCInstrumentType::setSampleAverageCount(
                    const csc::SignalID sigID, 
                    const csc::UINT32 numberOfSamples)
{
    throwNotSupportedMethod ( "setSampleAverageCount" );                    
}

void 
CSCInstrumentType::getSampleAverageCount(
                    const csc::SignalID sigID, 
                    csc::UINT32& numberOfSamples)
{
    throwNotSupportedMethod ( "getSampleAverageCount" );
}
    
void 
CSCInstrumentType::getCapturedDataBySite(
                const csc::SignalID sigID, 
                const csc::UINT32 siteNum, 
                std::vector<double>& measuredvalues)
{
    throwNotSupportedMethod ( "getCapturedDataBySite" );
}

void 
CSCInstrumentType::setAccuracyMode(
                const csc::SignalID sigID,    
                const CSC::DMD::CSCHDVIAccuracyMode mode)
{
    throwNotSupportedMethod ( "setAccuracyMode" );
}

void 
CSCInstrumentType::getAccuracyMode(
                const csc::SignalID sigID,    
                CSC::DMD::CSCHDVIAccuracyMode& mode)
{
    throwNotSupportedMethod ( "getAccuracyMode" );
}

//HDVI PAS
void 
CSCInstrumentType::selectPASMode(
                const csc::SignalID sigID, 
                CSC::DMD::CSCHDVIPASMode mode)
{
    throwNotSupportedMethod ( "selectPASMode" );
}

void 
CSCInstrumentType::getSelectedPASMode(
                const csc::SignalID sigID, 
                CSC::DMD::CSCHDVIPASMode& mode)
{
    throwNotSupportedMethod ( "getSelectedPASMode" );
}
void 
CSCInstrumentType::setRunMode(
                const csc::SignalID sigID, 
                CSC::DMD::CSCHDVIRunMode runMode)
{
    throwNotSupportedMethod ( "setRunMode" );
}

void
CSCInstrumentType::getRunMode(
                const csc::SignalID sigID,
                CSC::DMD::CSCHDVIRunMode& mode)
{
    throwNotSupportedMethod ( "getRunMode" );
}

void 
CSCInstrumentType::setClockFrequency(
                const csc::SignalID sigID, 
                const double clockFrequency)
{
    throwNotSupportedMethod ( "setClockFrequency" );
}

void
CSCInstrumentType::getClockFrequency(
                const csc::SignalID sigID,
                double& frequency)
{
    throwNotSupportedMethod ( "getClockFrequency" );
}

csc::UINT32 CSCInstrumentType::getConcurrentCycleCount(SignalID sigID)
{
    throwNotSupportedMethod ( "getConcurrentCycleCount" );
    return 0;
}
void
CSCInstrumentType::setBaselineCalibration(
                    const csc::SignalID sigID,
                    signed int interval)
{
    throwNotSupportedMethod("setBaselineCalibration");

}
csc::UINT32 CSCInstrumentType::getOMNITagCounter(SignalID sigID)
{
    throwNotSupportedMethod ( "getOMNITagCounter" );
    return 0;
}

csc::UINT32 CSCInstrumentType::getDiscrepantConcurrentCycle(SignalID sigID)
{
    throwNotSupportedMethod ( "getDiscrepantConcurrentCycle" );
    return 0;
}

csc::UINT32 CSCInstrumentType::getVMCTagCounter()
{
    throwNotSupportedMethod ( "getVMCTagCounter" );
    return 0;
}

csc::UINT32 CSCInstrumentType::getOMNITagCounter()
{
    throwNotSupportedMethod ( "getOMNITagCounter" );
    return 0;
}

csc::UINT32 CSCInstrumentType::getConcurrentCycleCount()
{
    throwNotSupportedMethod ( "getConcurrentCycleCount" );
    return 0;
}

csc::UINT32 CSCInstrumentType::getDiscrepantConcurrentCycle()
{
    throwNotSupportedMethod ( "getDiscrepantConcurrentCycle" );
    return 0;
}

void CSCInstrumentType::enableTagCounters(bool enableOmni, bool enableVmc, bool enableConcurrent)
{
    throwNotSupportedMethod ( "enableTagCounters" );
}

void CSCInstrumentType::loadAPGCaptureConfig(std::vector<CSC::DMD::CSCAPGResourceID>& rows, 
                             std::vector<CSC::DMD::CSCAPGResourceID>& columns)
{
    throwNotSupportedMethod ( "loadAPGCaptureConfig" );
}
void
CSCInstrumentType::getBaselineCalibration(
                    const csc::SignalID sigID,
                    signed int& interval)
{
    throwNotSupportedMethod("getBaselinecalibration");
}

void CSCInstrumentType::enableDeserializers(unsigned int wordSize, bool endianMode, csc::SignalID frameSignalID, 
																	std::map<csc::ResID , unsigned int*> &mapDESSignal,
																	std::map<csc::ResID , unsigned int*> &mapDESFrameSignal)
{
	throwNotSupportedMethod ( "enableDeserializers" );
}

void CSCInstrumentType::disableDeserializers()
{
	throwNotSupportedMethod ( "disableDeserializers" );
}

csc::UINT32 CSCInstrumentType::getCaptureDESRecordCount(csc::ResID resID, csc::Channel channel, unsigned int DESNum, csc::UINT32& residualCount)
{
	throwNotSupportedMethod ( "getCaptureDESRecordCount" );
	return 0;
}

void CSCInstrumentType::setOutputFilter_for_deserializers(csc::ResID resID, csc::Channel channel, csc::SignalID signalID, unsigned int DESNum)
{
	throwNotSupportedMethod ( "setOutputFilter_for_deserializers" );
}

void CSCInstrumentType::enableDeserializerMode()
{
	throwNotSupportedMethod ( "enableDeserializerMode" );
}

bool CSCInstrumentType::getCalDescription(csc::UINT32 slot, std::string& desc)
{
	return false;
}

// DPIN96 pin states
void CSCInstrumentType::setDriveState(csc::SignalID sigID, CSC::DMD::CSCPinDriveState state)
{
	cout << "CSCInstrumentType::setDriveState(csc::SignalID sigID, CSC::DMD::CSCPinDriveState &state)" << endl;
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setDriveState() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setDriveState() ");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::getDriveState(csc::SignalID sigID, CSC::DMD::CSCPinDriveState& state, bool isDrvOnMode)
{
	cout << "CSCInstrumentType::getDriveState(csc::SignalID sigID, CSC::DMD::CSCPinDriveState &state, bool isDriveOnMode)" << endl;
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getDriveState() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getDriveState()");
    THROW_FORMAT(e);    
}



void CSCInstrumentType::getCompareState(csc::SignalID sigID, CSC::DMD::CSCPinCompareState &state)
{
	cout << "CSCInstrumentType::getCompareState(csc::SignalID sigID, CSC::DMD::CSCPinCompareState &state)" << endl;
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getCompareState() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getCompareState()");
    THROW_FORMAT(e);    
}

//
// Interfaces for DPIN96 enhancements for Unison on Diamond
//

void CSCInstrumentType::setIgnoreFailCount(csc::UINT32 ignoreCount)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setIgnoreFailCount() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setIgnoreFailCount()");
    THROW_FORMAT(e);    
}

csc::UINT32 CSCInstrumentType::getIgnoreFailCount()
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getIgnoreFailCount() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getIgnoreFailCount()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::setIgnoreFailCountEnable(bool flag)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setIgnoreFailCountEnable() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setIgnoreFailCountEnable()");
    THROW_FORMAT(e);    
}

bool CSCInstrumentType::getIgnoreFailCountEnable()
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getIgnoreFailCountEnable() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getIgnoreFailCountEnable()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::setTriggerOnCount(csc::UINT32 trigCount)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setTriggerOnCount() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setTriggerOnCount()");
    THROW_FORMAT(e);    
}

csc::UINT32 CSCInstrumentType::getTriggerOnCount()
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getTriggerOnCount() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getTriggerOnCount()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::setTriggerOnCountEnable(bool flag)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setTriggerOnCountEnable() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setTriggerOnCountEnable()");
    THROW_FORMAT(e);    
}

bool CSCInstrumentType::getTriggerOnCountEnable()
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getTriggerOnCountEnable() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getTriggerOnCountEnable()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::connectPatternTrigger(csc::UINT32 brdIdx, csc::UINT32 vmcNum, csc::UINT32 eventLine, bool isPGMaster)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::connectPatternTrigger() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "connectPatternTrigger()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::disconnectPatternTrigger(csc::UINT32 brdIdx, csc::UINT32 vmcNum, csc::UINT32 eventLine)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::disconnectPatternTrigger() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "disconnectPatternTrigger()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::setStopOnFailEnable(bool flag)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setStopOnFailEnable() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setStopOnFailEnable()");
    THROW_FORMAT(e);    
}

bool CSCInstrumentType::getStopOnFailEnable()
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getStopOnFailEnable() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getStopOnFailEnable()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::setFccRegisterEnable(bool flag)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setFccRegisterEnable() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setFccRegisterEnable()");
    THROW_FORMAT(e);    
}

bool CSCInstrumentType::getFccRegisterEnable()
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getFccRegisterEnable() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getFccRegisterEnable()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::setIgnoreFailToggleEnable(bool flag)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setIgnoreFailToggleEnable() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setIgnoreFailToggleEnable()");
    THROW_FORMAT(e);    
}

bool CSCInstrumentType::getIgnoreFailToggleEnable()
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getIgnoreFailToggleEnable() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getIgnoreFailToggleEnable()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::setMatchCycleCountDisable(bool flag)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setMatchCycleCountDisable() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setMatchCycleCountDisable()");
    THROW_FORMAT(e);    
}

bool CSCInstrumentType::getMatchCycleCountDisable()
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getMatchCycleCountDisable() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getMatchCycleCountDisable()");
    THROW_FORMAT(e);    
}

csc::UINT32 CSCInstrumentType::getSeqCurrIptr()
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getSeqCurrIptr() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getSeqCurrIptr()");
    THROW_FORMAT(e);    
}

csc::UINT32 CSCInstrumentType::getPinFailCounter(csc::Site site, csc::SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getPinFailCounter() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getPinFailCounter()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::setTimingStoredStateTsetBitmap(const std::vector<csc::UINT32> & timesets)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setTimingStoredStateTsetBitmap() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setTimingStoredStateTsetBitmap()");
    THROW_FORMAT(e);    
}

bool CSCInstrumentType::getTimingStoredStateTsetBitmap(std::vector<csc::UINT32> & timesets)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getTimingStoredStateTsetBitmap() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getTimingStoredStateTsetBitmap()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::setTimingStoredStateFsetBitmap(const std::vector<csc::UINT32> & formatSets)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setTimingStoredStateFsetBitmap() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setTimingStoredStateFsetBitmap()");
    THROW_FORMAT(e);    
}

bool CSCInstrumentType::getTimingStoredStateFsetBitmap(std::vector<csc::UINT32> & formatSets)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::GetTimingStoredStateFsetBitmap() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getTimingStoredStateFsetBitmap()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::saveTimingStoredState(csc::VecMemAddr captStartAddr, csc::UINT32 vmcNum)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::saveTimingStoredState() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "saveTimingStoredState()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::restoreTimingStoredState(csc::VecMemAddr captStartAddr, csc::UINT32 vmcNum)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::restoreTimingStoredState() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "restoreTimingStoredState()");
    THROW_FORMAT(e);    
}

bool CSCInstrumentType::getNumTimingStoredStateRecordsTransferred(int & records, int & headers)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getNumTimingStoredStateRecordsTransferred() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getNumTimingStoredStateRecordsTransferred()");
    THROW_FORMAT(e);    
}

bool CSCInstrumentType::getSequencerFlagBySite(csc::Site site, unsigned int flagNum)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getSequencerFlagBySite() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getSequencerFlagBySite()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::setSequencerFlag(unsigned int flagNum, bool value)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setSequencerFlag() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setSequencerFlag()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::setSequencerFlagBySite(csc::Site site, unsigned int flagNum, bool value)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setSequencerFlagBySite() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setSequencerFlagBySite()");
    THROW_FORMAT(e);    
}

bool CSCInstrumentType::getFailStatusBySite(csc::SignalID sigId, csc::Site site)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getFailStatusBySite() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getFailStatusBySite()");
    THROW_FORMAT(e);    
}

bool CSCInstrumentType::getMatchTimeOutStatusBySite(csc::Site site)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getMatchTimeOutStatusBySite() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getMatchTimeOutStatusBySite()");
    THROW_FORMAT(e);    
}

bool CSCInstrumentType::getFuncFailStatus()
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getFuncFailStatus() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getFuncFailStatus()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::getPinFailCntBySite(csc::SignalID sigID, csc::Site site, std::vector<csc::UINT32> & failCounts)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getPinFailCntBySite() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getPinFailCntBySite()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::addToPinFailCountFilter(csc::SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::addToPinFailCountFilter() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "addToPinFailCountFilter()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::clearPinFailCountFilter()
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::clearPinFailCountFilter() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "clearPinFailCountFilter()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::initUODVecLoader(CSCInstrumentType::ThreadTable &ttbl)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::initUODVecLoader() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "initUODVecLoader()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::loadUODVectors(csc::UINT32* pvsBuf, csc::UINT32 startAddr, csc::UINT32 pvsSize)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::loadUODVectors() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "loadUODVectors()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::loadUODScanVectors(csc::UINT32* svsBuf, csc::UINT32 startAddr, csc::UINT32 svsSize)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::loadUODScanVectors() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "loadUODScanVectors()");
    THROW_FORMAT(e);    
}

// used by MT
void CSCInstrumentType::initBurstResultReaderMT(const csc::SignalID sigID, CSCInstrumentType::ThreadTable &ttbl)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::initBurstResultReaderMT() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "initBurstResultReaderMT()");
    THROW_FORMAT(e);    
}

// used by MT
void CSCInstrumentType::getBurstResultMT(const csc::SignalID sigID, LTXC::Cosmos::BitMask & failSites)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getBurstResultMT() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getBurstResultMT()");
    THROW_FORMAT(e);    
}

// NOT used by MT
void CSCInstrumentType::getBurstResult(const csc::SignalID sigID, LTXC::Cosmos::BitMask & failSites)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::getBurstResult() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "getBurstResult()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::enableIgnoreFailRegion(csc::VecMemAddr startAddr, csc::VecMemAddr stopAddr)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::enableIgnoreFailRegion() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "enableIgnoreFailRegion()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::disableIgnoreFailRegion(csc::VecMemAddr startAddr, csc::VecMemAddr stopAddr)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::disableIgnoreFailRegion() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "disableIgnoreFailRegion()");
    THROW_FORMAT(e);    
}
 

void CSCInstrumentType::connectSyncEvent(SignalID sigID, Site site, CSCEventType eventType, int syncLine)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::connectSyncEvent() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "connectSyncEvent()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::disconnectSyncEvent(SignalID sigID, Site site, CSCEventType eventType, int syncLine)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::disconnectSyncEvent() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "disconnectSyncEvent()");
    THROW_FORMAT(e);    
}

void CSCInstrumentType::disconnectAllSyncEvents()
{
    // Deliberately empty.  Those instruments that support Sync Events must override the default behavior.
}

void CSCInstrumentType::configDigitalSetup(int digiSetupId, csc::UINT32 vSegId, csc::UINT32 siteNum, csc::SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::configDigitalSetup() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "configDigitalSetup()");
    THROW_FORMAT(e); 
}

void CSCInstrumentType::setDigitalSetup(int section, int digiSetupId, csc::UINT32 vSegId, csc::UINT32 siteNum)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setDigitalSetup() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "setDigitalSetup()");
    THROW_FORMAT(e); 
}

void CSCInstrumentType::enableDigitalSetup(int section, int digiSetupId, csc::UINT32 vSegId, csc::UINT32 siteNum)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::enableDigitalSetup() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "enableDigitalSetup()");
    THROW_FORMAT(e); 
}

void CSCInstrumentType::releaseDigitalSetup(int section, int digiSetupId, csc::UINT32 vSegId, csc::UINT32 siteNum)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::releaseDigitalSetup() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "releaseDigitalSetup()");
    THROW_FORMAT(e); 
}

bool CSCInstrumentType::isThereResourceConflictInDigitalSetup(int digiSetupId, 
							      csc::UINT32 vSegId_1, 
							      csc::UINT32 siteNum_1,
							      csc::SignalID sigID_1,
							      csc::UINT32 vSegId_2, 
							      csc::UINT32 siteNum_2,
							      csc::SignalID sigID_2,
							      std::vector<int> & vec_intersect)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::isThereResourceConflictInDigitalSetu() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "isThereResourceConflictInDigitalSetu()");
    THROW_FORMAT(e); 
}

bool CSCInstrumentType::isThereResourceConflictBetweenDigitalSetups(int digiSetupId_1, 
								    csc::SignalID sigID_1,
								    int digiSetupId_2, 
								    csc::SignalID sigID_2,
								    std::vector<int> & vec_intersect)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::isThereResourceConflictBetweenDigitalSetups() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "isThereResourceConflictBetweenDigitalSetups()");
    THROW_FORMAT(e); 
}

bool CSCInstrumentType::isResourceInActiveSegment( const csc::ResID resId )
{
    return true;
}

void CSCInstrumentType::setLastLoadedScanSetup( int lastLoaded )
{
}

bool CSCInstrumentType::CSCInstrumentType::getResetAtEOT()
{
    return true;
}

bool CSCInstrumentType::CSCInstrumentType::setResetAtEOT(bool flag)
{
    return true;
}

void CSCInstrumentType::dumpVMC_CGEN()
{ 
}
//-----------------------------------------------------------------------------
// General purpose threadtable for DMD instruments.
CSCInstrumentType::ThreadTable::ThreadTable()
{
}

CSCInstrumentType::ThreadTable::~ThreadTable()
{
	for(ThreadITypeTable::iterator itr(_threadedParents.begin()); itr != _threadedParents.end(); ++itr)
		delete (*itr); // Must delete each of the threadable access objects to assure actions stop.
}

void CSCInstrumentType::ThreadTable::registerParent(CSCThreadableInstrumentItf *typDriver)
{
	if (!typDriver) return;
	for(ThreadITypeTable::iterator itr(_threadedParents.begin()); itr != _threadedParents.end(); ++itr)
		if (typDriver == (*itr)) 
			return; 			// already in the table.
	_threadedParents.push_back(typDriver);
}

//-----------------------------------------------------------------------------
CSCThreadableInstrumentItf::CSCThreadableInstrumentItf() 
{
}

CSCThreadableInstrumentItf::~CSCThreadableInstrumentItf() 
{
}

void CSCThreadableInstrumentItf::waitForDone(double timeout)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CSCThreadableInstrumentItf::waitForDone() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "waitForDone()");
    THROW_FORMAT(e);        
}

bool CSCThreadableInstrumentItf::generateTables(csc::UINT32, csc::UINT32, csc::UINT32, CSCRM_SigSiteMap*)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CSCThreadableInstrumentItf::generateTables() - Illegal call on threadedAccess interface.");
    e.setFormattedMessage(e.getFormat(), "ThreadedAccess::generateTable()");
    THROW_FORMAT(e);        
}

bool CSCThreadableInstrumentItf::setTableInfo(csc::SignalID, csc::Site, csc::Channel, CSCRM_SigSiteMap*, bool, CSC::DMD::CSCSignalType)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CSCThreadableInstrumentItf::setTableInfo() - Illegal call on threadedAccess interface.");
    e.setFormattedMessage(e.getFormat(), "ThreadedAccess::setTableInfo()");
    THROW_FORMAT(e);        
}

void CSCThreadableInstrumentItf::initInstruments()
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CSCThreadableInstrumentItf::initInstruments() - Illegal call on threadedAccess interface.");
    e.setFormattedMessage(e.getFormat(), "ThreadedAccess::initInstruments()");
    THROW_FORMAT(e);        
}

void CSCThreadableInstrumentItf::sot()
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CSCThreadableInstrumentItf::sot() - Illegal call on threadedAccess interface.");
    e.setFormattedMessage(e.getFormat(), "ThreadedAccess::sot()");
    THROW_FORMAT(e);        
}

void CSCThreadableInstrumentItf::eot()
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CSCThreadableInstrumentItf::eot() - Illegal call on threadedAccess interface.");
    e.setFormattedMessage(e.getFormat(), "ThreadedAccess::eot()");
    THROW_FORMAT(e);        
}

void CSCThreadableInstrumentItf::loadInit()
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CSCThreadableInstrumentItf::loadInit() - Illegal call on threadedAccess interface.");
    e.setFormattedMessage(e.getFormat(), "ThreadedAccess::loadInit()");
    THROW_FORMAT(e);        
}

void CSCInstrumentType::diagS2SInit( csc::SignalID sigID )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::diagS2SInit() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "diagS2SInit()");
    THROW_FORMAT(e); 
}

void CSCInstrumentType::diagS2SSetupForTest( csc::SignalID sigID, bool isCalMode )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::diagS2SSetupForTest() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "diagS2SSetupForTest()");
    THROW_FORMAT(e); 
}

void CSCInstrumentType::diagS2SLoadPattern( csc::SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::diagS2SLoadPattern() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "diagS2SLoadPattern()");
    THROW_FORMAT(e); 
}

bool CSCInstrumentType::diagS2SCheckCal( csc::SignalID sigID )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::diagS2SCheckCal() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "diagS2SCheckCal()");
    THROW_FORMAT(e); 
}

void CSCInstrumentType::diagS2SSetupAndGetStartStopPt_Ref(csc::SignalID sigID, double& startPt, double& stopPt,  int& width,  double& bestFind) // per slot
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::diagS2SSetupAndGetStartStopPt_Ref() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "diagS2SSetupAndGetStartStopPt_Ref()");
    THROW_FORMAT(e); 
}

void CSCInstrumentType::diagS2SSetupAndGetStartStopPt(csc::SignalID sigID, double& startPt, double& stopPt,  int& width,  double& bestFind) // per slot
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::diagS2SSetupAndGetStartStopPt() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "diagS2SSetupAndGetStartStopPt()");
    THROW_FORMAT(e); 
}

void CSCInstrumentType::diagS2SSetupFinal_ref(csc::SignalID sigID)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::diagS2SSetupFinal_ref() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "diagS2SSetupFinal_ref()");
    THROW_FORMAT(e); 
}

void CSCInstrumentType::diagS2SSetEdgeStartTime(csc::SignalID sigID, unsigned int offset, unsigned int width)
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::diagS2SSetEdgeStartTime() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "diagS2SSetEdgeStartTime()");
    THROW_FORMAT(e); 
}

void CSCInstrumentType::diagS2SSetupForPatternStart(csc::SignalID sigID, unsigned int startAddress) // per cage
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::diagS2SSetupForPatternStart() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "diagS2SSetupForPatternStart()");
    THROW_FORMAT(e); 
}

void CSCInstrumentType::diagS2SPostPatternStart() // per cage
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::diagS2SPostPatternStart() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "diagS2SPostPatternStart()");
    THROW_FORMAT(e); 
}

void CSCInstrumentType::diagS2SSetupForPatternStop() // per cage
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::diagS2SSetupForPatternStop() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "diagS2SSetupForPatternStop()");
    THROW_FORMAT(e); 
}
void CSCInstrumentType::diagS2SPostPatternStop() // per cage
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::diagS2SPostPatternStop() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "diagS2SPostPatternStop()");
    THROW_FORMAT(e); 
}

void CSCInstrumentType::diagS2SSaveCal(csc::SignalID sigID, float val, float calTemperatures[])// per slot
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::diagS2SSaveCal() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "diagS2SSaveCal()");
    THROW_FORMAT(e); 
}

void CSCInstrumentType::diagS2SCleanUp( csc::SignalID sigID )
{
    CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::diagS2SCleanUp() - This API is not supported on specified instrument.");
    e.setFormattedMessage(e.getFormat(), "diagS2SCleanUp()");
    THROW_FORMAT(e);        
}
