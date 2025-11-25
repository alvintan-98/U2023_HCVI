/******************************************************************************
 *
 *  Copyright: Credence-SZ GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       MultiWaveEightCard.h
\par        Project:
               Multiwave
\brief      ...
\author     Marten Wobst
\par        $Date: 2008-07-17 17:07:18 +0200 (Thu, 17 Jul 2008) $
\version    1.0
\par        $Revision: 3746 $
\par        $Source:   $
\par        $Header:   $
 

Detailed file description

******************************************************************************
*/

#ifndef MULTIWAVE_EIGHT_IMP_CARD_8_MUX_H
#define MULTIWAVE_EIGHT_IMP_CARD_8_MUX_H

// diamond

#include "CardImpBase.h"
#include "CSCEvent.h"

//std                                          

#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <cmath>

// GCC 4.4 throws deprecation error on hash_map and recommends to use
// unordered_map instead.
#include <tr1/unordered_map>


//mw

#include "CSCMultiWaveEightMemoryManager.h"
#include "CSCMultiWaveEightCardRegister.h"
#include "CSCMultiWaveCommonTypes.h"

#include "CSCMultiWaveEightPredefinedMemoryLogics.h"


// Wait time defs

#define PMU_REG_WRITE_WAIT   100e-6

// forward refs

class CSCMultiWaveEightCardPmu;
class CSCMultiWaveEightCardDDS;
class CSCMultiWaveEightCardMux;
class CSCMultiWaveEightCardClock;
class CSCMultiWaveEightCardSupplyMonitor;
class CSCMultiWaveEightTempSensor;
class CSCMultiWaveEightEeprom;
class CSCMultiWaveRegister;
class CSCMultiWaveCardParts;
class CSCMultiWaveEightCardDigitizer;
class CSCMultiWaveEightCardGenerator;
class CSCMultiWaveEightCardMemory;
class CSCMultiWaveEightCardDMM;
class CSCMultiWaveEightCardCAL;
class CSCMultiWaveEightCardAlarm;
class CSCMultiWaveCardPartsManager;
class CSCMultiWaveEightCardEventRoute;

class CSCMultiWaveEightCard: public CSCCardImpBase,  public multiwave::memorysimulation::abstractMemoryAccess<csc::UINT32>
{
	public:   
			CSCMultiWaveEightCard(LTXC::Core::InstrumentInfo const * instInfo, csc::UINT32 slot, std::string resName);
			~CSCMultiWaveEightCard();
			
			// standard functions
			
			void eot();
			void sot();
			void eos();
			
			bool hardReset();
			bool eotReset();
			void loadInit();
			
			bool loadSignalMap(char *&, csc::UINT32,csc::UINT32);
            bool updateHWPinGrp(char *&data, 
                                csc::UINT32 uiWidth,
                                csc::UINT32 uiDepth, 
                                csc::UINT32 grpID   );
			bool loadSiteMap(char *, csc::UINT32,csc::UINT32);
			bool setQualifySite(  int siteCount,  csc::UINT32 *qualifiedSiteBits);
			bool updateQualifySite(  int siteCount,  int wordOffset, int wordCount, csc::UINT32 *qualifiedSiteBits);
			
			// convert
			
			void getSlot(csc::UINT32 &slot);

			void writeReg(multiwave::mw_register_t reg,csc::UINT32 value,double time);
			void readReg(multiwave::mw_register_t reg,csc::UINT32 &value,double time);
			void readBlock(multiwave::mw_register_t reg,std::vector<csc::UINT32> &data,double time);
			void readBlock(multiwave::mw_register_t reg,csc::UINT32*,csc::UINT32 size,double time);
			void writeBlock(multiwave::mw_register_t regAddr, unsigned int*, unsigned int size, double time);

			void setActiveGroup(csc::SignalID sigGroupID);
			bool setActiveAdcGroup(csc::SignalID sigGroupID,CSCMultiWaveCardParts *part = NULL);
			bool setActiveDacGroup(csc::SignalID sigGroupID,CSCMultiWaveCardParts *part = NULL);
			
			csc::UINT32 calculateChannelMask(csc::SignalID signalGroupId);

			// sublclasses
			
			CSCMultiWaveRegister	*getRegister() { return m_register; }
			
			CSCMultiWaveEightCardPmu 			*pmu() 				{ return m_pmu; }
			CSCMultiWaveEightCardDDS 			*dds() 				{ return m_dds; }
			CSCMultiWaveEightCardMux 			*mux() 				{ return m_mux; }
			CSCMultiWaveEightCardClock 			*clock()			{ return m_clock; }
			CSCMultiWaveEightCardSupplyMonitor 	*supplyMonitor()	{ return m_supplyMonitor; }
			CSCMultiWaveEightTempSensor 		*tempSensor()		{ return m_tempSensor;}
			CSCMultiWaveEightEeprom 			*eeprom() 			{ return m_eeprom;}
			CSCMultiWaveEightCardDigitizer		*acp() 				{ return m_acp; }
			CSCMultiWaveEightCardGenerator		*awg() 				{ return m_awg; }
			CSCMultiWaveEightCardMemory			*memory() 			{ return m_mem; }
			CSCMultiWaveEightCardDMM			*dmm() 				{ return m_dmm; }
			CSCMultiWaveEightCardCAL			*cal() 				{ return m_cal; }
			CSCMultiWaveEightCardAlarm			*alarm()			{ return m_alarm; }
			
			CSCMultiWaveMemoryManager						*getMemoryManager(unsigned int p);
			
			// only for debug
			
			CSCMultiWaveEightCardEventRoute *eventRoute()
			{
				return m_event;
			}
			
			// channel functions
			
			csc::UINT32 getChannelAddress(unsigned int i);
			csc::UINT32 getChannelUnit();
			
			csc::UINT32 getChannelAddressBy8Channel(csc::UINT32 channel8);
			bool isChannelAdc(csc::UINT32 channel8);
			bool isChannelDac(csc::UINT32 channel8);	
			
			// event 
			
			virtual void routeEvents	(		
											const std::map<const CSCEvent, csc::RouteID, CSCEvent>& mapEvents, 
											const std::set<csc::UINT32>& setEventLines, std::multimap<csc::UINT32, const CSCEvent*>& mapConnections
											
										);
			virtual void clearRoutes();

  void connectSyncEvent(csc::Channel channel, CSC::DMD::CSCEventType eventType, int syncLine);
  void disconnectSyncEvent(csc::Channel channel, CSC::DMD::CSCEventType eventType, int syncLine);
  void disconnectAllSyncEvents();

			// info
			
			csc::UINT32 getBoardVersion();
					
			multiwave::interfaceInformations_t getInterfaceInformations(bool floatSite = false);

			const char *getMemoryAccessClassName() { return "CSCMultiWaveEightCard"; }

			// parts
			
			multiwave::memorysimulation::CSCMultiWaveCardPredefinedLogics *getLogic();
			CSCMultiWaveCardPartsManager *getCardPartsManager() ;

			// tools
			
			void wait(double time);
			
			// reinit 
			bool isOnline();
			
			// block
			
			void enableBlockTransfer(bool enable =true);
			bool isBlockTransferEnabled();
			
			// block user
			
			void enableBlockTransferUser(bool enable = true);
			bool isBlockTransferEnabledUser();
			
			//
			bool ignoreMixedChannels();
			void setIgnoreMixedChannels(bool imc);

	protected:

			// const values
			
			static const unsigned int mc_MultiwaveMaxSignals 		= 4096;
			static const unsigned int mc_MultiwaveMaxSiteData		= 256;
			static const unsigned int mc_MultiWaveMaxSignalWidth	= 1;
			static const unsigned int mc_MultiWaveMaxSiteWidth		= 1;
			
			static const csc::UINT32	mc_realChannelCount 		= 4;
			static const csc::UINT32	mc_virtualChannelCount 		= 8;
			
			double mc_writeDefaultDelay;

			// protected methodes
	
			void disableChannelMask(bool disableAdc = true,bool disableDac = true);
			bool isAdcChannelMaskDisabled();
			bool isDacChannelMaskDisabled();
			
			// board datas
	
			csc::UINT32			m_siteMask;
			csc::UINT32			m_siteCount;
			csc::UINT32			m_signalId;
			csc::UINT32			m_slot;
			csc::UINT32			m_channelMask;
			csc::UINT32			m_hardwareMask;
			csc::UINT32			m_channelMaskStore;
			std::string			m_resourceName;
			csc::UINT32 		m_qualSites[8];
			csc::UINT32			m_boardVersion;
			bool				m_disableChannelMaskAdc;
			bool				m_disableChannelMaskDac;
			
			// tables
			
			csc::UINT32			m_groupTable[mc_MultiwaveMaxSignals];
			csc::UINT32			m_siteTable[mc_MultiwaveMaxSiteData];
			csc::UINT32			m_channelBases[mc_realChannelCount];	
			csc::UINT32			m_channelUnit;
			
			// global registers not changable via versions
			
			typedef struct 
			{
				multiwave::mw_register_t BOARD_VERSION;
				multiwave::mw_register_t CHANNEL_MASK;
	
				multiwave::mw_register_t TEMP_SENSOR1;
				multiwave::mw_register_t TEMP_SENSOR2;
				multiwave::mw_register_t TEMP_SENSOR3;
				multiwave::mw_register_t TEMP_SENSOR4;
				
				multiwave::mw_register_t INFORMATION;
				multiwave::mw_register_t INFORMATION_CH0;
	
			} cardRegister_t;
			
			cardRegister_t	m_cardRegister;
			
			// sub pats
			
			
			LTXC::Core::InstrumentInfo const	*m_pInstInfo;
			CSCMultiWaveRegister				*m_register;
			CSCMultiWaveCardPartsManager		*m_cardPartsManager;
			
			multiwave::memorysimulation::CSCMultiWaveCardPredefinedLogics	*m_predefinedLogics;

	private:
	
			// private methodes
			
			void setBoardVersion(csc::UINT32);
			void initCardParts();
			void releaseCardParts();

			void externalEnvironmentCheck(bool preinit,bool printEnvironment = false);
	
			void read(unsigned int adr,csc::UINT32 &value);
			void write(unsigned int adr,const csc::UINT32 &value);
			
			std::string bitString(csc::UINT32 value);
			// parts pointer
			
			CSCMultiWaveEightCardPmu			*m_pmu;
			CSCMultiWaveEightCardDDS			*m_dds;
			CSCMultiWaveEightCardMux			*m_mux;
			CSCMultiWaveEightCardClock			*m_clock;
			CSCMultiWaveEightCardSupplyMonitor	*m_supplyMonitor;
			CSCMultiWaveEightTempSensor			*m_tempSensor;
			CSCMultiWaveEightEeprom				*m_eeprom;
			CSCMultiWaveEightCardDigitizer		*m_acp;
			CSCMultiWaveEightCardGenerator		*m_awg;
			CSCMultiWaveEightCardMemory			*m_mem;
			CSCMultiWaveEightCardDMM			*m_dmm;
			CSCMultiWaveEightCardCAL			*m_cal;
			CSCMultiWaveEightCardAlarm			*m_alarm;
			CSCMultiWaveEightCardEventRoute		*m_event;
			
			// memory managers
			
			CSCMultiWaveMemoryManager			m_memoryManagers[mc_virtualChannelCount];
			
			// private values
			
			bool m_isOnline;
			bool m_blockTransferEnabled;
			bool m_blockTransferEnabledUser;
			bool m_ignoreMixedChannels;
			
			// offline memory 
			typedef std::tr1::unordered_map<csc::UINT32,csc::UINT32>	offlineBoardMemory_t;


			typedef offlineBoardMemory_t::iterator					offlineBoardMemoryIt_t;
			
			typedef std::map<unsigned int,offlineBoardMemory_t>	globalOfflineBoardMemory_t;
			
			static globalOfflineBoardMemory_t *m_globalOfflineBoardMemory;
};

#endif
