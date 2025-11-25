#include "CSCMultiWaveSuperType.h"
#include "CSCMultiWaveEightCard.h"
#include "CSCMultiWaveEightSupplyMonitor.h"
#include "CSCMultiWaveEightTempSensor.h"
#include "CSCMultiWaveEightDMM.h"
#include "CSCMultiWaveEightCAL.h"
#include "CSCMultiWaveDLog.h"
#include "CSCMultiWaveEightGenerator.h"
#include "CSCMultiWaveEightDigitizer.h"
#include "CSCMultiWaveEightEventRoute.h"

#include "UtilImpl.h"
#include <string>

#include <algorithm>
#include <sstream>

#include <stdarg.h>

using namespace CSC::DMD;
using namespace multiwave;
using namespace multiwave::extended;
using namespace multiwave::cal;
using namespace LTXC;

/**
******************************************************************************

@brief CSCMultiWaveEightSuperType

@param CSCRM_ResMapInterface *pRsMap

@return

*****************************************************************************/

CSCMultiWaveEightSuperType::CSCMultiWaveEightSuperType(CSCRM_ResMapInterface *pRsMap) : CSCInstrumentType(pRsMap)
{
	//cout << "CSCMultiWaveEightSuperType::CSCMultiWaveEightSuperType(...)" << endl;
	//cout.flush();
	
	MW_LOG << "CSCMultiWaveEightSuperType::CSCMultiWaveEightSuperType" << MW_LOG_END;

	m_multiWaveCardVector = new std::vector<CSCMultiWaveEightCard*>;
	
	m_resourceMap	= pRsMap;  
	m_siteCount 	= 0;
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightSuperType

@param 

@return

*****************************************************************************/

CSCMultiWaveEightSuperType::~CSCMultiWaveEightSuperType()
{
	//cout << "CSCMultiWaveEightSuperType::~CSCMultiWaveEightSuperType()" << endl;
	//cout.flush();
	
	MW_LOG << "CSCMultiWaveEightSuperType::~CSCMultiWaveEightSuperType" << MW_LOG_END;

	// delete cards

	for(multiWaveCardMapIt_t it = m_usedMultiwaveCards.begin();it != m_usedMultiwaveCards.end();++it)
	{
		delete it->second;
	}
	
	delete m_multiWaveCardVector;
}

/**
******************************************************************************

@brief initInstruments

@param 

@return

*****************************************************************************/

void CSCMultiWaveEightSuperType::initInstruments()
{
	MW_LOG << "CSCMultiWaveEightSuperType::initInstruments" << MW_LOG_END;

	// reset cards (hard)
	
	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->hardReset();
	}

	CSCUtilImpl::DMD_wait(1e-3);					// wait 1ms
}

/**
******************************************************************************

@brief loadInit

@param 

@return

*****************************************************************************/

void CSCMultiWaveEightSuperType::loadInit()
{
	MW_LOG << "CSCMultiWaveEightSuperType::loadInit" << MW_LOG_END;

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->loadInit();
	}
}

/**
******************************************************************************

@brief sot

@param 

@return

*****************************************************************************/

void CSCMultiWaveEightSuperType::sot()
{
	MW_LOG << "CSCMultiWaveEightSuperType::sot" << MW_LOG_END;

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->sot();
	}
}

/**
******************************************************************************

@brief eot

@param 

@return

*****************************************************************************/


void CSCMultiWaveEightSuperType::eot()
{
	MW_LOG << "CSCMultiWaveEightSuperType::eot" << MW_LOG_END;

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->eot();
	}
}

void CSCMultiWaveEightSuperType::eos()
{
	MW_LOG << "CSCMultiWaveEightSuperType::eos" << MW_LOG_END;

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->eos();
	}
}
/**
******************************************************************************

@brief generateTables

@param csc::UINT32 sigGroupCount, csc::UINT32 siteCount, csc::UINT32 channelCount,CSCRM_SigSiteMap* pSigSiteMapImpl

@return bool

*****************************************************************************/

bool CSCMultiWaveEightSuperType::generateTables(csc::UINT32 sigGroupCount, csc::UINT32 siteCount, csc::UINT32 channelCount,CSCRM_SigSiteMap* pSigSiteMapImpl)
{
	MW_LOG << "CSCMultiWaveEightSuperType::generateTables" << sigGroupCount << siteCount << channelCount << (void*)pSigSiteMapImpl <<  MW_LOG_END;

	if(pSigSiteMapImpl) 
	{
		pSigSiteMapImpl->generateSigMap(sigGroupCount,channelCount);	// generate signalmap
        pSigSiteMapImpl->generateSiteMap(siteCount,channelCount);		// gererate sitemap
		
		return true;
	}
	return false;
}

/**
******************************************************************************

@brief setTableInfo

@param csc::SignalID sigGroupID, csc::Site site, csc::Channel channel, CSCRM_SigSiteMap* pSigSiteMapImp, bool bGroup, CSC::DMD::CSCSignalType sigType

@return bool

*****************************************************************************/

bool CSCMultiWaveEightSuperType::setTableInfo(csc::SignalID sigGroupID, csc::Site site, csc::Channel channel, CSCRM_SigSiteMap* pSigSiteMapImp, bool bGroup, CSC::DMD::CSCSignalType sigType)
{
	MW_LOG << "CSCMultiWaveEightSuperType::setTableInfo" << site << channel << (void*)pSigSiteMapImp << bGroup << (void*)sigType << MW_LOG_END;

	if (pSigSiteMapImp) 
	{
		pSigSiteMapImp->setSigMapBit(sigGroupID,channel);
		pSigSiteMapImp->setSiteMapBit(site,channel);
		return true;
	}
	
	return false;
}

/**
******************************************************************************

@brief enrollDriver

@param  csc::UINT32 slotNum, InstrumentInfo const* instInfo 

@return bool

*****************************************************************************/

bool CSCMultiWaveEightSuperType::enrollDriver(csc::UINT32 slotNum, Core::InstrumentInfo const * instInfo)
{
	// make card for this slot

	MW_LOG << "CSCMultiWaveEightSuperType::enrollDriver" << slotNum << (void*) instInfo <<  MW_LOG_END;
	
	CSCMultiWaveEightCard *card = new CSCMultiWaveEightCard(instInfo, slotNum,"MultiWave");	// generate new card
	
	m_usedMultiwaveCards[slotNum] = card; 
	m_multiWaveCardVector->push_back(card);
	return true;
}

/**
******************************************************************************

@brief loadResource

@param  csc::UINT32 slot, CSCRM_SigSiteMap* pSigSiteMap

@return bool

*****************************************************************************/

bool CSCMultiWaveEightSuperType::loadResource(csc::UINT32 slot, CSCRM_SigSiteMap* pSigSiteMap )
{        
	MW_LOG << "CSCMultiWaveEightSuperType::loadResource" << slot << (void*)pSigSiteMap << MW_LOG_END;

	bool uploadSuccess = false;
		
	multiWaveCardMapIt_t cardIt = m_usedMultiwaveCards.find(slot);
	
	if(cardIt != m_usedMultiwaveCards.end())
	{
		CSCMultiWaveEightCard *card = cardIt->second;
		
		char *sigMapArray;
		csc::UINT32 width,depth;

		pSigSiteMap->getSignalMap(sigMapArray,width,depth);  				// get SignalArray
		
		uploadSuccess = card->loadSignalMap(sigMapArray,width,depth);		// upload to card 
		
		if(uploadSuccess == true)	
		{
			char *siteMapArray;
			pSigSiteMap->getSiteMap(siteMapArray,width,depth );				// get SiteArray
			
			uploadSuccess =  card->loadSiteMap(siteMapArray,width,depth);	// upload to card
		}
	}
	
	return uploadSuccess;
}
   
/**
******************************************************************************

@brief updateHWPinGrp 

@param  csc::UINT32 slot, csc::UINT32 grpID, CSCRM_SigSiteMap* pSigSiteMap

@return bool

*****************************************************************************/

bool CSCMultiWaveEightSuperType::updateHWPinGrp( csc::UINT32 slot, 
                                                 csc::UINT32 grpID,
                                                 CSCRM_SigSiteMap* pSigSiteMap )
{        
	MW_LOG << "CSCMultiWaveEightSuperType::updateHWPinGrp" << slot << (void*)pSigSiteMap << MW_LOG_END;

	bool uploadSuccess = false;
		
	multiWaveCardMapIt_t cardIt = m_usedMultiwaveCards.find(slot);
	
	if(cardIt != m_usedMultiwaveCards.end())
	{
		CSCMultiWaveEightCard *card = cardIt->second;
		
		char *sigMapArray;
		csc::UINT32 width,depth;

		pSigSiteMap->getSignalMap(sigMapArray,width,depth);  				// get SignalArray
		
		uploadSuccess = card->updateHWPinGrp(sigMapArray,width,depth, grpID);		
	}
	
	return uploadSuccess;
}
 
/**
******************************************************************************

@brief getCardFormBoardIndex

@param csc::UINT32 boardIndex

@return CSCMultiWaveEightCard

*****************************************************************************/
 
CSCMultiWaveEightCard *CSCMultiWaveEightSuperType::getCardFormBoardIndex(csc::UINT32 boardIndex)
{
	MW_LOG << "CSCMultiWaveEightSuperType::getCardFormBoardIndex" << boardIndex << MW_LOG_END;

	if(m_findCardBoardCache.m_lastPosition == (int)boardIndex) // optimisation
	{	
		return m_findCardBoardCache.m_lastCard;
	}
	
	multiWaveCardMapIt_t it = m_usedMultiwaveCards.find(boardIndex);
	
	if(it == m_usedMultiwaveCards.end())
	{
		std::ostringstream message;

		message << "getCardFormBoardIndex: Wrong Boardindex!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());
		throw e;
	}
	
	CSCMultiWaveEightCard *card = it->second;
	
	m_findCardBoardCache.m_lastPosition 	= boardIndex;
	m_findCardBoardCache.m_lastCard	 	= card;
	
	return card;
}                     

/**
******************************************************************************

@brief sigToBrdChan

@param csc::SignalID sigID, const std::string& caller, int &brd,csc::Channel& chan

@return

*****************************************************************************/

void CSCMultiWaveEightSuperType::sigToBrdChan(csc::SignalID signalId, const std::string& caller, int &boardIndex,csc::Channel& channel)
{
	MW_LOG << "CSCMultiWaveEightSuperType::sigToBrdChan" << signalId << caller.c_str() << MW_LOG_END;

	bool status;
	        
	// cache
	
	if(m_s2CCache.isInit() == true)
	{
		if(m_s2CCache.m_signalId == signalId)
		{
			if(bcmp(m_s2CCache.m_qualSites,m_qualSites,sizeof(csc::UINT32) * 8) == 0)
			{
				boardIndex  = m_s2CCache.m_boardIndex;
				channel     = m_s2CCache.m_channel;
				return;
			}
		}
	}
	else
	{
		m_s2CCache.init();
	}
	
	
	status = getFirstSiteChanBySig(signalId, boardIndex, channel);
	if (status == false) {
		std::string msg = "MultiWave:";
		msg += caller;
		CSCErrorServicesInvalidResInfoException e(msg);
		e.setFormattedMessage(e.getFormat());
		THROW_FORMAT(e);
	}
	
	boardIndex  = boardIndex;
	channel = channel;
	
	m_s2CCache.m_signalId   = signalId;
	m_s2CCache.m_boardIndex = boardIndex;
	m_s2CCache.m_channel	= channel;
	
	memcpy(m_s2CCache.m_qualSites, m_qualSites, sizeof(csc::UINT32) * 8);
}

/**
******************************************************************************

@brief setQualifySite

@param int siteCount,csc::UINT32 *qualifiedSiteBits

@return bool

*****************************************************************************/

bool CSCMultiWaveEightSuperType::setQualifySite(int siteCount,csc::UINT32 *qualifiedSiteBits)
{
	MW_LOG << "CSCMultiWaveEightSuperType::setQualifySite" << siteCount << (void*)qualifiedSiteBits << MW_LOG_END;

	std::memcpy(m_qualSites, qualifiedSiteBits, sizeof(csc::UINT32) * 8);
	
	m_siteCount = siteCount;
	
	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->setQualifySite(siteCount,qualifiedSiteBits);
	}

	return true;
}

bool CSCMultiWaveEightSuperType::updateQualifySite(int siteCount, int wordOffset, int wordCount, csc::UINT32 *qualifiedSiteBits)
{
	MW_LOG << "CSCMultiWaveEightSuperType::updateQualifySite" << siteCount << (void*)qualifiedSiteBits << MW_LOG_END;
	if (m_siteCount != (unsigned int)siteCount)
                return setQualifySite(siteCount, qualifiedSiteBits);

	std::memcpy(&m_qualSites[wordOffset], &qualifiedSiteBits[wordOffset], sizeof(csc::UINT32) * wordCount);
	
	
	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->updateQualifySite(siteCount,wordOffset, wordCount, qualifiedSiteBits);
	}

	return true;
}

bool CSCMultiWaveEightSuperType::getQualifySite( int &siteCount, csc::UINT32 *qualifiedSiteBits)
{
	siteCount = m_siteCount;
   std::memcpy(qualifiedSiteBits, m_qualSites, sizeof(csc::UINT32) * 8);
   return true;
}

/**
******************************************************************************

@brief getCardCount

@param

@return csc::UINT32

*****************************************************************************/

csc::UINT32 CSCMultiWaveEightSuperType::getCardCount()
{
	MW_LOG << "CSCMultiWaveEightSuperType::getCardCount" << MW_LOG_END;

	return m_usedMultiwaveCards.size();
}

/**
******************************************************************************

@brief getCards

@param

@return multiwave::multiWaveCards_t

*****************************************************************************/

multiwave::multiWaveCards_t CSCMultiWaveEightSuperType::getCards() 
{ 
	if( getCardCount() == 0)
	{
		return NULL;
	}
	else
	{
		return &(*m_multiWaveCardVector)[0]; 
	}
}

/**
******************************************************************************

@brief getSupplyMeas

@param csc::SignalID signalId,unsigned int sensor

@return double

*****************************************************************************/

double	CSCMultiWaveEightSuperType::getSupplyMeas(csc::SignalID signalId,unsigned int sensor)
{
	MW_LOG << "CSCMultiWaveEightSuperType::getSupplyMeas" << signalId << sensor << MW_LOG_END;

	int			 	boardIndex;
	csc::Channel	channel;
	 
	sigToBrdChan(signalId, "getSupplyMeas()", boardIndex, channel);
	CSCMultiWaveEightCard *card = getCardFormBoardIndex(boardIndex);
	
    return card->supplyMonitor()->getSupplyMeas(signalId,sensor);
}

/**
******************************************************************************

@brief getSupplyStored

@param csc::SignalID signalId,unsigned int sensor

@return double

*****************************************************************************/

double	CSCMultiWaveEightSuperType::getSupplyStored(csc::SignalID signalId,unsigned int sensor)
{
	MW_LOG << "CSCMultiWaveEightSuperType::getSupplyStored" << signalId << sensor << MW_LOG_END;

	int			 	boardIndex;
	csc::Channel	channel;
	 
	sigToBrdChan(signalId, "getSupplyStored()", boardIndex, channel);
	CSCMultiWaveEightCard *card = getCardFormBoardIndex(boardIndex);
	
    return card->supplyMonitor()->getSupplyStored(signalId,sensor);
}

/**
******************************************************************************

@brief getBoardVersion

@param csc::SignalID signalId

@return csc::UINT32

*****************************************************************************/

csc::UINT32	CSCMultiWaveEightSuperType::getBoardVersion(csc::SignalID signalId)
{
	MW_LOG << "CSCMultiWaveEightSuperType::getBoardVersion(" << signalId << ");" << MW_LOG_END;

	int			 	boardIndex;
	csc::Channel	channel;
	 
	sigToBrdChan(signalId, "getBoardVersion()", boardIndex, channel);
	CSCMultiWaveEightCard *card = getCardFormBoardIndex(boardIndex);
	
    return card->getBoardVersion();
}

/**
******************************************************************************

@brief getTemperature

@param csc::SignalID signalId,unsigned int sensorId

@return double

*****************************************************************************/

double CSCMultiWaveEightSuperType::getTemperature(csc::SignalID signalId,CSC::DMD::CSCTemperatureSensor sensorId)
{
	MW_LOG << "CSCMultiWaveEightSuperType::getTemperature" << signalId << sensorId << MW_LOG_END;

	// check
	
	static rtyped_class<CSCTemperatureSensor> checkArgs[] = 
	{
		rtyped_class<CSCTemperatureSensor>(TEMPERATURE_SENSOR_1,"TEMPERATURE_SENSOR_1"),
		rtyped_class<CSCTemperatureSensor>(TEMPERATURE_SENSOR_2,"TEMPERATURE_SENSOR_2"),
		rtyped_class<CSCTemperatureSensor>(TEMPERATURE_SENSOR_3,"TEMPERATURE_SENSOR_3"),
		rtyped_class<CSCTemperatureSensor>(TEMPERATURE_SENSOR_4,"TEMPERATURE_SENSOR_4"),
		rtyped_class<CSCTemperatureSensor>()
	};
	
	if(checkEnumerations<CSCTemperatureSensor>(checkArgs,sensorId) == false)
	{
		std::ostringstream message;

		message << "getTemperature: Wrong Temperaturesensor, valid values are ( " << getEnumerationNames(checkArgs) << ")";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	//
	
	int			 	boardIndex;
	csc::Channel	channel;
	 
	sigToBrdChan(signalId, "getTemperature()", boardIndex, channel);
	CSCMultiWaveEightCard *card = getCardFormBoardIndex(boardIndex);
	
    return card->tempSensor()->getTemperature(signalId,sensorId);
}

/**
******************************************************************************

@brief readReg

@param csc::UINT32 slotNum, csc::UINT32 address,csc::UINT32 &data, double time

@return

*****************************************************************************/

void CSCMultiWaveEightSuperType::readReg(csc::UINT32 slotNum, csc::UINT32 address,csc::UINT32 &data, double time)
{
	CSCMultiWaveEightCard *card = findCard(slotNum);
	if(card)
	{
		static mw_register_t multiWaveRegister = "generated by CSCMultiWaveEightSuperType::readReg";      // name it
		
		multiWaveRegister = address;	// set address
		
		card->readReg(multiWaveRegister, data , time);
    }
	
	MW_LOG << "CSCMultiWaveEightSuperType::readReg" << slotNum << address << data << time <<  MW_LOG_END;
}

/**
\brief
read block of datas
\par Synopsis: readBlock(csc::UINT32 slotNum, csc::UINT32 address,std::vector<unsigned int> &data,double timePerRead)
\param[in] slotNum  
\arg slotNum
\param[in] address  
\arg address
\param[in] data  
\arg data to read (have to resized to get correct length)
\param[in] time  
\arg time to wait after trransfer
 */
/**
******************************************************************************

@brief writeReg

@param csc::UINT32 slotNum, csc::UINT32 address,csc::UINT32 data, double time

@return

*****************************************************************************/

void CSCMultiWaveEightSuperType::writeReg(csc::UINT32 slotNum, csc::UINT32 address,csc::UINT32 data, double time)
{	
	MW_LOG << "CSCMultiWaveEightSuperType::writeReg" << slotNum << address << data << time <<  MW_LOG_END;

	CSCMultiWaveEightCard *card = findCard(slotNum);
	if(card)
	{
		static mw_register_t multiWaveRegister = "generated by CSCMultiWaveEightSuperType::writeReg";      // name it
		
		multiWaveRegister = address;	// set address
		
		card->writeReg(address, data , time);
	}
}

/**
******************************************************************************

@brief connectDMM

@param csc::UINT32 slotNum, multiwave::dmm::connection_t  dmmConnection

@return

*****************************************************************************/

void CSCMultiWaveEightSuperType::connectDMM(csc::UINT32 slotNum, multiwave::dmm::connection_t  dmmConnection)
{
	MW_LOG << "CSCMultiWaveEightSuperType::connectDMM" << slotNum << (unsigned int)dmmConnection  <<  MW_LOG_END;

	CSCMultiWaveEightCard *card = findCard(slotNum);
	if(card)
	{
		card->dmm()->connect(dmmConnection);
	}
}

/**
******************************************************************************

@brief connectCALRes

@param csc::UINT32 slotNum, multiwave::cal::restype_t  calResistor

@return

*****************************************************************************/

void CSCMultiWaveEightSuperType::connectCALRes(csc::UINT32 slotNum, multiwave::cal::restype_t  calResistor)
{
	MW_LOG << "CSCMultiWaveEightSuperType::connectCALRes" << slotNum << (unsigned int)calResistor  <<  MW_LOG_END;

	CSCMultiWaveEightCard *card = findCard(slotNum);
	if(card)
	{
		card->cal()->connectRes(calResistor);
	}
}

/**
******************************************************************************

@brief connectCALSense

@param csc::UINT32 slotNum, multiwave::cal::sense_t sense

@return

*****************************************************************************/

void CSCMultiWaveEightSuperType::connectCALSense(csc::UINT32 slotNum, multiwave::cal::sense_t sense)
{ 
	MW_LOG << "CSCMultiWaveEightSuperType::connectCALSense" << slotNum << (unsigned int)sense  <<  MW_LOG_END;

	CSCMultiWaveEightCard *card = findCard(slotNum);
	if(card)
	{
		card->cal()->connectSense(sense);
	}
}

/**
 * routeEvents
 *
 * @param slotNum			slot 
  * @param setEventLines	eventlines
 * @param mapConnections	mapConnections 
 *
 */

void CSCMultiWaveEightSuperType::routeEvents(const csc::Slot slotNum, const std::map<const CSCEvent, csc::RouteID, CSCEvent>& mapEvents,const std::set<csc::UINT32>& setEventLines, std::multimap<csc::UINT32, const CSCEvent*>& mapConnections)
{
	MW_LOG << "CSCMultiWaveEightSuperType::routeEvents" << (int)slotNum <<  MW_LOG_END;

	CSCMultiWaveEightCard *card = findCard(slotNum);
	if(card)
	{
		card->routeEvents(mapEvents, setEventLines, mapConnections);
	}
}

/**
 * clearRoutes
 *
 * @param slotNum			slot 
 *
 */

void CSCMultiWaveEightSuperType::clearRoutes(const csc::Slot slotNum)
{
	MW_LOG << "CSCMultiWaveEightSuperType::clearRoutes" << (int)slotNum <<  MW_LOG_END;

	CSCMultiWaveEightCard *card = findCard(slotNum);
	if(card)
	{
		card->clearRoutes();
	}
}

void CSCMultiWaveEightSuperType::connectSyncEvent(csc::SignalID signalId, csc::Site site, CSC::DMD::CSCEventType eventType, int syncLine)
{
  MW_LOG << "CSCMultiWaveEightSuperType::connectSyncEvent " << (int)signalId << " " << (int)site << " " << (int)syncLine <<  MW_LOG_END;

  if (!m_resourceMap->isQualifiedSite(site)) {
    CSCErrorNotAQualifiedSiteException exc("CSCMultiWaveEightSuperType::connectSyncEvent() - Not a valid qualified site.");
    exc.setFormattedMessage(exc.getFormat(), site);
    THROW_FORMAT(exc);
  }

  int boardIndex;
  csc::Channel channel;
  sigToBrdChan(signalId, "connectSyncEvent()", boardIndex, channel);
  CSCMultiWaveEightCard *card = getCardFormBoardIndex(boardIndex);
  card->connectSyncEvent(channel, eventType, syncLine);
}

void CSCMultiWaveEightSuperType::disconnectSyncEvent(csc::SignalID signalId, csc::Site site, CSC::DMD::CSCEventType eventType, int syncLine)
{
  MW_LOG << "CSCMultiWaveEightSuperType::disconnectSyncEvent " << (int)signalId << " " << (int)site << " " << (int)syncLine <<  MW_LOG_END;

  if (!m_resourceMap->isQualifiedSite(site)) {
    CSCErrorNotAQualifiedSiteException exc("CSCMultiWaveEightSuperType::disconnectSyncEvent() - Not a valid qualified site.");
    exc.setFormattedMessage(exc.getFormat(), site);
    THROW_FORMAT(exc); 
  }

  int boardIndex;
  csc::Channel channel;
  sigToBrdChan(signalId, "disconnectSyncEvent()", boardIndex, channel);
  CSCMultiWaveEightCard *card = getCardFormBoardIndex(boardIndex);
  card->disconnectSyncEvent(channel, eventType, syncLine);
}

void CSCMultiWaveEightSuperType::disconnectAllSyncEvents()
{
  MW_LOG << "CSCMultiWaveEightSuperType::disconnectAllSyncEvents" <<  MW_LOG_END;

  multiWaveCards_t cards(getCards());
  for (csc::UINT32 idx(0), len(getCardCount()); idx < len; ++idx)
    cards[idx]->disconnectAllSyncEvents();
}

/**
 * find card by slot
 *
 * @param slotNum			slotNum 
 *
 * @return card or null if not found
 *
 */

inline CSCMultiWaveEightCard *CSCMultiWaveEightSuperType::findCard(int slotNum)
{
	CSCMultiWaveEightCard *card = NULL;
	if(m_findCardCache.m_lastPosition == slotNum) // optimisation
	{	
		return m_findCardCache.m_lastCard;
	}
	
	multiWaveCardMapIt_t it = m_usedMultiwaveCards.find(slotNum);
	if(it != m_usedMultiwaveCards.end())
	{
		card = it->second;
	}
	
	m_findCardCache.m_lastPosition 	= slotNum;
	m_findCardCache.m_lastCard	 	= card;
	
	if(card == NULL)
	{
		std::ostringstream message;

		message << "findCard: Error! No MULTI_WAVE instrument found at slot = " << slotNum << "\n";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}

	return card;
}

/**
 * setAwgTriggerMode
 *
 * @param signalId	signalId
 * @param mode		mode
 *
 */

void CSCMultiWaveEightSuperType::selectStartInput(csc::SignalID signalId,const CSC::DMD::CSCTriggerQualification &qual)
{
	MW_LOG << "CSCMultiWaveEightSuperType::selectStartInput" << signalId << (signed int)qual <<  MW_LOG_END;
	
	// check
	
	static rtyped_class<CSCTriggerQualification> checkArgs[] = 
	{
		rtyped_class<CSCTriggerQualification>(TQ_SOFTWARE,"TQ_SOFTWARE"),
		rtyped_class<CSCTriggerQualification>(TQ_GATE_LB,"TQ_GATE_LB"),
		rtyped_class<CSCTriggerQualification>(TQ_GATE_BP,"TQ_GATE_BP"),
		rtyped_class<CSCTriggerQualification>(TQ_GATE_INVERTED_LB,"TQ_GATE_INVERTED_LB"),
		rtyped_class<CSCTriggerQualification>(TQ_GATE_INVERTED_BP,"TQ_GATE_INVERTED_BP"),
		rtyped_class<CSCTriggerQualification>(TQ_RISING_EDGE_LB,"TQ_RISING_EDGE_LB"),
		rtyped_class<CSCTriggerQualification>(TQ_RISING_EDGE_BP,"TQ_RISING_EDGE_BP"),
		rtyped_class<CSCTriggerQualification>(TQ_FALLING_EDGE_LB,"TQ_FALLING_EDGE_LB"),
		rtyped_class<CSCTriggerQualification>(TQ_FALLING_EDGE_BP,"TQ_FALLING_EDGE_BP"),
		rtyped_class<CSCTriggerQualification>(TQ_ANY_EDGE_LB,"TQ_ANY_EDGE_LB"),
		rtyped_class<CSCTriggerQualification>(TQ_ANY_EDGE_BP,"TQ_ANY_EDGE_BP"),
		rtyped_class<CSCTriggerQualification>()
	};
	
	if(checkEnumerations<CSCTriggerQualification>(checkArgs,qual) == false)
	{
		std::ostringstream message;
		message << "selectStartInput: Wrong Triggermode ( " << getEnumerationNames(checkArgs) << ")";
		
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	// 
	
	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
	    // send to both awg / adc (for board polymorphic)
		
		cards[i]->awg()->selectStartInput(signalId,qual);
		cards[i]->acp()->selectStartInput(signalId,qual);
	}
}

void CSCMultiWaveEightSuperType::selectStepTrigger(csc::SignalID signalId,const CSC::DMD::CSCTriggerQualification &qual)
{
	MW_LOG << "CSCMultiWaveEightSuperType::selectStepTrigger" << signalId << (signed int)qual <<  MW_LOG_END;
	
	// check
	
	static rtyped_class<CSCTriggerQualification> checkArgs[] = 
	{
		rtyped_class<CSCTriggerQualification>(TQ_SOFTWARE,"TQ_SOFTWARE"),
		rtyped_class<CSCTriggerQualification>(TQ_RISING_EDGE_LB,"TQ_RISING_EDGE_LB"),
		rtyped_class<CSCTriggerQualification>(TQ_RISING_EDGE_BP,"TQ_RISING_EDGE_BP"),
		rtyped_class<CSCTriggerQualification>(TQ_FALLING_EDGE_LB,"TQ_FALLING_EDGE_LB"),
		rtyped_class<CSCTriggerQualification>(TQ_FALLING_EDGE_BP,"TQ_FALLING_EDGE_BP"),
		rtyped_class<CSCTriggerQualification>(TQ_ANY_EDGE_LB,"TQ_ANY_EDGE_LB"),
		rtyped_class<CSCTriggerQualification>(TQ_ANY_EDGE_BP,"TQ_ANY_EDGE_BP"),
		rtyped_class<CSCTriggerQualification>(TQ_DISABLE,"TQ_DISABLE"),
		rtyped_class<CSCTriggerQualification>()
	};
	
	if(checkEnumerations<CSCTriggerQualification>(checkArgs,qual) == false)
	{
		std::ostringstream message;
		message << "selectStepTrigger: Wrong Triggermode ( " << getEnumerationNames(checkArgs) << ")";
		
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	// 
	
	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
	    // send to both awg / adc (for board polymorphic)
		
		cards[i]->awg()->selectStepTrigger(signalId,qual);
		cards[i]->acp()->selectStepTrigger(signalId,qual);
	}
}

// See comments in header file.
CSCMultiWaveEightCard*
CSCMultiWaveEightSuperType::getCardImpBySlot(unsigned int slot)
{
	multiWaveCardMapIt_t itr;

	itr = m_usedMultiwaveCards.find(slot);
	if (itr == m_usedMultiwaveCards.end())
		return 0;

	return (*itr).second;
}

void CSCMultiWaveEightSuperType::writeCALResDataToEeprom(csc::UINT32 signalId,multiwave::cal::restype_t calResistor,const double &value)
{
	MW_LOG << "CSCMultiWaveEightSuperType::writeCALResDataToEeprom" <<  MW_LOG_END;

	multiWaveCards_t	cards		= getCards();
	csc::UINT32		    cardCount	= getCardCount();
	
	double prec;
	
	switch( calResistor )
	{	
		case R0R:     prec =  16384.0;	break;
		case R200R:   prec =  16384.0;	break;
		case R500R:   prec =  16384.0;	break; 
		case R5k:     prec =  16384.0;	break;	
		case R50k:    prec =  16384.0;	break;	
		case R500k:   prec =  8192.0;	break;
		case R1M:     prec =  4096.0;	break;
		case R10M:    prec =  256.0;	break;

		default:
					std::ostringstream message;
		
					message << "writeCALResDataToEeprom: Error, get invalid resistor!";
			
					CSCErrorMultiWaveException e(message.str());
					e.setFormattedMessage(e.getFormat(), message.str().c_str());
		
					throw e;
	}
	
	csc::UINT32 iValue = (csc::UINT32) (value * prec);
	
	for(csc::UINT32 i = 0;i < cardCount;i++)
	{
		cards[i]->cal()->writeCalResistorDataToEeprom(signalId,calResistor,iValue);
	}
}
void CSCMultiWaveEightSuperType::setEventDestination(csc::UINT32 slotNum, unsigned int channel,unsigned int line,CSC::DMD::CSCEventType destType)
{
	MW_LOG << "CSCMultiWaveEightSuperType::setEventDestination" <<  MW_LOG_END;
	
	CSCMultiWaveEightCard *card = findCard(slotNum);
	if(card)
	{
		card->eventRoute()->setDestination(channel, line , destType);
	}
}

void CSCMultiWaveEightSuperType::eventClear(csc::UINT32 slotNum)
{
	MW_LOG << "CSCMultiWaveEightSuperType::eventClear" <<  MW_LOG_END;
	CSCMultiWaveEightCard *card = findCard(slotNum);
	if(card)
	{
		card->eventRoute()->clear();
	}
}

/**
 * enable Debug Log
 *
 * @param enable true is enable
 *
 */

void CSCMultiWaveEightSuperType::enableDebugLog(bool enable)
{
	multiwave::extended::CSCMWDLogManager *m = multiwave::extended::CSCMWDLogManager::getInstance();
	
	if(enable == true)
	{
		m->permit();
	}
	else
	{
		m->forbid();
	}
}

void CSCMultiWaveEightSuperType::call(csc::SignalID signalId,const char *inFormat,va_list ap)
{    
	// string: "OPCODE VV" dDfF
 
	if( inFormat )
	{
		std::string opcode 	= inFormat;
		std::string	format	= inFormat;

		vector< char > parameter;
		
		
		string::size_type epos = opcode.find(" ");
		
		if( epos )
		{
			opcode.resize( epos );
			
			// check params
			
			for(unsigned int i = epos; i < format.length(); i++)
			{
				char parameterCode = format[i];
				
				switch( parameterCode )
				{
					case 'b':
					case 'B':
					case 'd':
					case 'D':
					case 'f':
					case 'F': 	parameter.push_back( parameterCode );
								break;
								
					case ' ':
					case '\t':	break;
					
					default: 	cerr << "CSCMultiWaveEightSuperType::call: Error get Invalid Parameter '" << parameterCode << "'" << endl;
								return;								
				}
			}

			if( opcode == "getTemperature" )
			{
				unsigned int sensorId = 0;
				double		  *temperatureReturn = NULL;
				
				for(unsigned int i = 0; i < parameter.size(); i++)
				{
					char paramerCode = parameter[i];
					
					if( paramerCode == 'd')
					{
						sensorId = va_arg(ap, unsigned int);
					}					
					else if( paramerCode == 'F')
					{
						temperatureReturn = va_arg(ap,double *);
					}
					else
					{
						cerr << "CSCMultiWaveEightSuperType::call: Error get Invalid Parameter for getTemperature!" << endl;
						return;
					}
				}
				
				if( temperatureReturn )
				{
					*temperatureReturn = getTemperature(signalId,(CSC::DMD::CSCTemperatureSensor) sensorId);
				}
			}
			else if( opcode == "getBoardVersion" )
			{
				unsigned int *boardVersionReturn = NULL;
				
				for(unsigned int i = 0; i < parameter.size(); i++)
				{
					char paramerCode = parameter[i];
					
					if( paramerCode == 'D')
					{
						boardVersionReturn = va_arg(ap,unsigned int *);
					}
					else
					{
						cerr << "CSCMultiWaveEightSuperType::call: Error get Invalid Parameter for getBoardVersion!" << endl;
						return;
					}
				}
				
				if( boardVersionReturn )
				{
					*boardVersionReturn = getBoardVersion(signalId);
				}
			}
			else if( opcode == "enableDebugLog" )
			{
				bool enable = false;
				
				for(unsigned int i = 0; i < parameter.size(); i++)
				{
					char paramerCode = parameter[i];
					
					if( paramerCode == 'b')
					{
						enable = (bool) va_arg(ap,int);	// vargs han no bool so int is used and cast to bool
					}
					else
					{
						cerr << "CSCMultiWaveEightSuperType::call: Error get Invalid Parameter for enableDebugLog!" << endl;
						return;
					}
				}
				
				
				enableDebugLog(enable);
				
			}
			else if( opcode == "setLineDriver" )
			{
				unsigned int line = 0;
				bool enable = false;
				
				for(unsigned int i = 0; i < parameter.size(); i++)
				{
					char paramerCode = parameter[i];
					
					if( paramerCode == 'b')
					{
						enable = (bool) va_arg(ap,int);	// vargs han no bool so int is used and cast to bool
					}
					else if( paramerCode == 'd')
					{
						line = va_arg(ap, unsigned int);
					}	
					else
					{
						cerr << "CSCMultiWaveEightSuperType::call: Error get Invalid Parameter for setLineDriver!" << endl;
						return;
					}
				}
				
				multiWaveCards_t	cards		= getCards();
				csc::UINT32		    cardCount	= getCardCount();
				
				for(csc::UINT32 i = 0;i < cardCount;i++)
				{
					cards[i]->eventRoute()->setLineDriver(signalId,line,enable);
				}
				
			}
			else if( opcode == "enableLineDriver" )
			{
				unsigned int line = 0;
				bool enable = false;
				
				for(unsigned int i = 0; i < parameter.size(); i++)
				{
					char paramerCode = parameter[i];
					
					if( paramerCode == 'b')
					{
						enable = (bool) va_arg(ap,int);	// vargs han no bool so int is used and cast to bool
					}
					else if( paramerCode == 'd')
					{
						line = va_arg(ap, unsigned int);
					}	
					else
					{
						cerr << "CSCMultiWaveEightSuperType::call: Error get Invalid Parameter for enableLineDriver!" << endl;
						return;
					}
				}
				
				multiWaveCards_t	cards		= getCards();
				csc::UINT32		    cardCount	= getCardCount();
				
				for(csc::UINT32 i = 0;i < cardCount;i++)
				{
					cards[i]->eventRoute()->enableLineDriver(signalId,line,enable);
				}
				
			}
			else
			{
				cerr << "CSCMultiWaveEightSuperType::call: Error get Invalid Opcode '" << opcode << "'" << endl;
			}
		}
	}
}


