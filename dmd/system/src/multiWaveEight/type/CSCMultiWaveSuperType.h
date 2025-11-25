/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveSuperType.h
\par        Project:
               Multiwave
\brief      ...
\author     Marten Wobst
\par        $Date: 2007-11-21 10:05:49 +0100 (Wed, 21 Nov 2007) $
\version    1.0
\par        $Revision: 3158 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/ 

#ifndef CSC_MULTIWAVE_MULTIWAVE_8_SUPER_TYPE_H
#define CSC_MULTIWAVE_MULTIWAVE_8_SUPER_TYPE_H

// diamond   

#include "CInstrumentType.h"
#include <set>
#include <iostream>


// std 

#include <vector>
#include <map>
#include <algorithm> 
 
// mw

#include "CSCMultiWaveDMMTypes.h"
#include "CSCMultiWaveCALTypes.h"
#include "CSCMultiWaveRamp.h"
#include "CSCMultiWaveArbitrary.h"
#include "CSCMultiWaveCommonTypes.h"

// tester bus


// forward ref

//  class

class CSCMultiWaveTypeDDS;
class CSCMultiWaveTypeClock;
class CSCMultiWaveTypeEEPROM;
class CSCMultiWaveTypeMemory;
class CSCMultiWaveTypePmu;
class CSCMultiWaveTypeMux;
class CSCMultiWaveTypeAlarm;
class CSCMultiWaveEightCard;

namespace multiwave
{
	typedef	CSCMultiWaveEightCard	**multiWaveCards_t;
};

class CSCMultiWaveEightSuperType : public CSCInstrumentType
{
	public:

		CSCMultiWaveEightSuperType( CSCRM_ResMapInterface *pRsMap );
		~CSCMultiWaveEightSuperType();
		
		// have to implemented
		
		virtual void initInstruments();
		virtual void loadInit();
		
		virtual void sot();
		virtual void eot();
		virtual void eos();
		
		virtual bool generateTables(csc::UINT32 sigGroupCount, csc::UINT32 siteCount, csc::UINT32 channelCount,CSCRM_SigSiteMap* pSigSiteMapImpl);
		virtual bool setTableInfo(csc::SignalID sigGroupID, csc::Site site, csc::Channel channel, CSCRM_SigSiteMap* pSigSiteMapImp, bool bGroup, CSC::DMD::CSCSignalType sigType);

		virtual bool enrollDriver(csc::UINT32 slotNum, LTXC::Core::InstrumentInfo const * instInfo);

		virtual bool loadResource(csc::UINT32 slot, CSCRM_SigSiteMap* pSigSiteMap );
		virtual bool updateHWPinGrp(csc::UINT32 slot, csc::UINT32 grpID, CSCRM_SigSiteMap* pSigSiteMap);
		
		virtual bool setQualifySite(int siteCount,   csc::UINT32 *qualifiedSiteBits);
		virtual bool updateQualifySite(int siteCount,   int wordOffset, int wordCount, csc::UINT32 *qualifiedSiteBits);
		virtual bool getQualifySite( int &siteCount, csc::UINT32 *qualifiedSiteBits);

		//
		
		void enableDebugLog(bool enable);
		virtual void call(csc::SignalID sigID,const char*,va_list ap);
		
		void readReg(csc::UINT32 slotNum, csc::UINT32 address,csc::UINT32 &data, double time);
		void writeReg(csc::UINT32 slotNum, csc::UINT32 address,csc::UINT32 data, double time);
		void setEventDestination(csc::UINT32 slotNum, unsigned int channel,unsigned int line,CSC::DMD::CSCEventType sourceType);
		void eventClear(csc::UINT32 slotNum);

		
		csc::UINT32 getCardCount();
		void sigToBrdChan(csc::SignalID sigID, const std::string& caller, int &brd,csc::Channel& chan);
		CSCMultiWaveEightCard 		*getCardFormBoardIndex(csc::UINT32);
		
		multiwave::multiWaveCards_t getCards();
		
		// get card 
		
		double	getSupplyMeas(csc::SignalID signalId,unsigned int sensor);
		double	getSupplyStored(csc::SignalID signalId,unsigned int sensor);
		
		csc::UINT32	getBoardVersion(csc::SignalID signalId);					// signal version
		
		
		double getTemperature(csc::SignalID,CSC::DMD::CSCTemperatureSensor sensorId);
		
		
        CSCMultiWaveTypeDDS *dds() 				{ return m_dds; }
		CSCMultiWaveTypeClock *clock() 			{ return m_clock; }
		CSCMultiWaveTypeEEPROM *eeprom() 		{ return m_eeprom; }
		CSCMultiWaveTypeMemory *memory() 		{ return m_mem; }
		CSCMultiWaveTypePmu	*pmu()				{ return m_pmu; }
		CSCMultiWaveTypeMux *mux()				{ return m_mux; }
        CSCMultiWaveTypeAlarm  *alarm()			{ return m_alarm; }
				
		// event 
		
		virtual void routeEvents(const csc::Slot slotNum, const std::map<const CSCEvent, csc::RouteID, CSCEvent>& mapEvents,const std::set<csc::UINT32>& setEventLines, std::multimap<csc::UINT32, const CSCEvent*>& mapConnections);
		virtual void clearRoutes(const csc::Slot slot);

  virtual void connectSyncEvent(csc::SignalID signalId, csc::Site site, CSC::DMD::CSCEventType eventType, int syncLine);
  virtual void disconnectSyncEvent(csc::SignalID signalId, csc::Site site, CSC::DMD::CSCEventType eventType, int syncLine);
  virtual void disconnectAllSyncEvents();

		//
		
		void connectDMM		(csc::UINT32 slotNum, multiwave::dmm::connection_t  dmmConnection);
		void connectCALRes	(csc::UINT32 slotNum, multiwave::cal::restype_t  calResistor);
		void connectCALSense(csc::UINT32 slotNum, multiwave::cal::sense_t );
		
		// calResistor EEPROM
		void writeCALResDataToEeprom(csc::UINT32 signalId,multiwave::cal::restype_t calResistor,const double &value);

		// trigger for awg and acp (obsolete)
		
		/*void setTriggerMode(csc::SignalID signalId	, const CSC::DMD::CSCTriggerMode	&);
		void connectTriggerEvent(csc::SignalID signalId	, const CSC::DMD::CSCEventType	&,	const CSC::DMD::CSCTriggerSource &, const CSC::DMD::CSCTriggerCondition &condition = CSC::DMD::TC_NOTHING);
		*/
		
		// trigger for awg and acp
		
		void selectStartInput(csc::SignalID signalId,const CSC::DMD::CSCTriggerQualification &);
		void selectStepTrigger(csc::SignalID signalId,const CSC::DMD::CSCTriggerQualification &);

		// Given a slot number as input, return the CSCMultiWaveEightCard instance
		// that controls that slot.  Warning:  if slot number is invalid, the
		// pointer returned will be null.
		CSCMultiWaveEightCard* getCardImpBySlot(unsigned int slot);

	protected:
	
		//
		
		CSCMultiWaveTypeDDS 	*m_dds;
		CSCMultiWaveTypeClock	*m_clock; 
		CSCMultiWaveTypeEEPROM	*m_eeprom;
		CSCMultiWaveTypeMemory 	*m_mem;
		CSCMultiWaveTypePmu		*m_pmu;
		CSCMultiWaveTypeMux		*m_mux;
        CSCMultiWaveTypeAlarm           *m_alarm;
	
		//

		CSCRM_ResMapInterface	*m_resourceMap;
		csc::UINT32				m_siteCount;
		csc::UINT32 			m_qualSites[8];
	
		// card map / vector
		
		typedef std::map<csc::UINT32,CSCMultiWaveEightCard*>	multiWaveCardMap_t;
		typedef multiWaveCardMap_t::iterator					multiWaveCardMapIt_t;
		
		multiWaveCardMap_t					m_usedMultiwaveCards;
		
	private:
	
		std::vector<CSCMultiWaveEightCard*>	*m_multiWaveCardVector;
		
		//
		
		class s2CCache
		{
			public:		s2CCache()
						{
							for(unsigned int i=0;i<8;i++)
								m_qualSites[i]=0;
								
							m_boardIndex = 0;
							m_channel	 = 0;
							m_init		 = false;
						}
						
						bool isInit()
						{
							return m_init;
						}
						
						void init()
						{
							m_init = true;
						}
						
						bool		m_init;
						
						csc::UINT32 m_signalId;
						csc::UINT32 m_qualSites[8];
						csc::UINT32 m_boardIndex;
						csc::UINT32 m_channel; 
		};
		
		s2CCache m_s2CCache;
		
		// findCard
		
		class positionCache
		{
			public:		positionCache() 
						{
							m_lastPosition = -1;
							m_lastCard   = NULL;
						}
			
						int 					m_lastPosition;
						CSCMultiWaveEightCard  *m_lastCard;
		};
		
		CSCMultiWaveEightCard *findCard(int slotNum);
		
		positionCache	m_findCardCache;
		positionCache	m_findCardBoardCache;
};

#endif

