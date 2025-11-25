//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: DPS16Type.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
// Date: July 16, 2003
//
// Author: Karen Shi
//
// Description: This class is to represent DPS16 type instrument.
//             
// History:
//
// 07/16/03 KS: Created.
// 10/31/03 RT: Design DPS functions
//
//-------------------------------------------------------------------

#include <sstream>

#include "DPS16Type.h"
#include "CSCRM_SigSiteMapImpl.h"
#include "Util.h"
#include "CSCTracer.h"
#include <cmath>

#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "PhxUtils.h"
#include "Dps16StringCmds.h"

//#define DPSDEBUG_TIME
#ifdef DPSDEBUG_TIME
#include "cosmlib/numeric/EngValue.h"
#endif

using namespace CSC::DMD;
using namespace dps16;
using namespace CSC::Services::Dps16;
using namespace LTXC;

//#define DPSDEBUG 1
namespace {
  bool isMt = false;
  std::map<unsigned int, std::string> m_SeqCommandOpcodeMap;
}

//-----------------------------------------------------------------------------
//- Begin of multi-thread site update support. ------------------------------
#include "cosmlib/thread_support/FutureData.h"

namespace {
	int testMode = 0; // 0 = do normal, 1 = force serial, 2 = force threaded, 3 = orig.
	// Threadable site update.
	// contains a table based on cards (instrument instances)
	class DPS16ThreadableSiteUpdater : public CSCThreadableInstrumentItf { 
		int _siteCount;
		int _wordOffset;
		int _wordCount;
		csc::UINT32 *_qualifiedSiteBits;
		bool _isUpdate;

		//-------------------------------------------------------------------------
		// DPS16SiteUpdater for each instrument instance, each will run in a separate thread.
		class DPS16SiteUpdater : public Cosmos::FutureData { // REM this is a managed object.
		public:
			DPS16SiteUpdater(DPS16ThreadableSiteUpdater const &p, CSCDPS16CardImp &c): _parent(p), _card(c) {}

			//***********************************************************************
			// Code here is running in a thread and MUST BE THREAD_SAFE for everything called.
			void UserCode() { // Method called by FutureData when assigned an active thread.
				if (!_parent._isUpdate)
					_card.setQualifySite(_parent._siteCount, _parent._qualifiedSiteBits);
				else 
					_card.updateQualifySite(_parent._siteCount, _parent._wordOffset, _parent._wordCount, _parent._qualifiedSiteBits);
			}
			// End of threading code.
			//***********************************************************************
		private:
			DPS16ThreadableSiteUpdater const &_parent;
			CSCDPS16CardImp &_card;

			virtual ~DPS16SiteUpdater() {} // Only deleteable by base-class destroy method.

			// Disallow copies of any kind.
			DPS16SiteUpdater(DPS16SiteUpdater const &);
			DPS16SiteUpdater &operator=(DPS16SiteUpdater const &);
		};
		typedef Cosmos::ManagedObjectVector<DPS16SiteUpdater> ThreadTable;
		ThreadTable _tTbl;
		bool _threadActive;

	public:
		//-------------------------------------------------------------------------
		DPS16ThreadableSiteUpdater(): 
			_siteCount(0), _wordOffset(0), _wordCount(0), _qualifiedSiteBits(0), _isUpdate(false), _threadActive(false) {

			if (testMode)
				std::cout << "DPS16ThreadableSiteUpdater forced to:"
                  << ((testMode == 1) ? "Serial" : "Threaded")
                  << "mode :" << pthread_self() << std::endl;
		}

		~DPS16ThreadableSiteUpdater() {
			waitForDone(10);
		}

		void addCard(CSCDPS16CardImp *card) {
			if (card)
				_tTbl.push_back(new DPS16SiteUpdater(*this, *card));
		}

		bool setQualifySite(int siteCount, csc::UINT32 *qualifiedSiteBits) {
			waitForDone(10);	// Wait for prior page to finish loading.

			_siteCount = siteCount;
			_wordOffset = 0;
			_wordCount = 0;
			_qualifiedSiteBits = qualifiedSiteBits;
			_isUpdate = false;

			triggerStart();
			return true;
		}

		bool updateQualifySite(int siteCount, int wordOffset, int wordCount, csc::UINT32 *qualifiedSiteBits) {
			waitForDone(10);	// Wait for prior page to finish loading.

			_siteCount = siteCount;
			_wordOffset = wordOffset;
			_wordCount = wordCount;
			_qualifiedSiteBits = qualifiedSiteBits;
			_isUpdate = true;

			triggerStart();
			return true;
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
				for (ThreadTable::const_iterator itr(_tTbl.begin()), etr(_tTbl.end()); itr != etr; ++itr)
					(*itr)->waitForDone(timOut);

				_threadActive = false;
				// For each card see if there is an error and process it.
				//  An exception has precidence over a timeout.
				DPS16SiteUpdater *timeOutCard(0);
				DPS16SiteUpdater *exceptionCard(0);
				for (ThreadTable::const_iterator itr(_tTbl.begin()), etr(_tTbl.end()); itr != etr; ++itr) {
					if (!(*itr)->isDone()) {
						timeOutCard = *itr;
						(*itr)->kill(); // Timeout, kill thread to trigger shutdown.
					}
					else if ((*itr)->hasException())
						exceptionCard = (*itr); // Last card with exception is fine.
				}

				if (exceptionCard) { // Exceptions take precidence over timeouts.
					CSCErrorException exc("CSCDPS16Type::updateQualifySite() or CSCDPS16Type::setQualifySite() - exception detected.");
					exc.setFormattedMessage(exc.getFormat(), "CSCDPS16Type::updateQualifySite() or CSCDPS16Type::setQualifySite() - exception detected.");
					THROW_FORMAT(exc);
				}
				else if (timeOutCard) {
					CSCErrorException exc("CSCDPS16Type::updateQualifySite() or CSCDPS16Type::setQualifySite() - timeout detected.");
					exc.setFormattedMessage(exc.getFormat(), "CSCDPS16Type::updateQualifySite() or CSCDPS16Type::setQualifySite() - timeout detected.");
					THROW_FORMAT(exc);
				}
			}
		}

	private: // Disallow copies of any kind.
		DPS16ThreadableSiteUpdater(DPS16ThreadableSiteUpdater const &);
		DPS16ThreadableSiteUpdater &operator=(DPS16ThreadableSiteUpdater const &);
	};
}

//##ModelId=3F28460E0248
CSCDPS16Type::CSCDPS16Type()
{
    // default private constructor, protected from being called  
    init  ( );
}

CSCDPS16Type::CSCDPS16Type( CSCRM_ResMapInterface* pRsMap )
{
    m_pRsMap = pRsMap;

    init ( );

    for( size_t i = 0; i < m_iMaxTotalSlot ; i++ ){    
        m_pDPS16CardImpArrayPtr[i] = 0;
    }

}

void CSCDPS16Type::init ( ) 
{
	const CSCTHConfigMap::SlotConfigTable &slotConfigMaps(CSCTHConfigMap::getInstance()->getConfigTable());
	for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
		const CSCTHConfigMap::SlotConfigMap &entry(itr->second);
		if (entry.get_m_instrumentType() == m_instrumentType)
			m_dpsBusTbl.push_back(&entry.get_m_instInfoPtr()->getInstr().getBus().getRegisterBus("DmdBus"));
	}

    m_dpsCmdToSeqMemFlag = 0;
    m_dpsOperandModifier = 0;
    m_freeCmdHandle      = -1;

    initializeValidSeqCommands ( );

    loadOpCodeMap ( );

    // init the channel gang mode table
    initGangModeTable();
}


void CSCDPS16Type::initializeValidSeqCommands ( )
{
    if ( m_seqCmds.size ( ) == 0 ) {

	m_seqCmds[ Halt ]        = new SeqCmdModifier ( this, Halt, dpsSeqCmdModeHalt );


	m_seqCmds[ TrigSrc ]       = new SeqCmdWithUIntArg (this, &CSCDPS16Type::setTriggerSource,
							    ThisSeqCmdArgument );

	m_seqCmds[ Wait ]          = new SeqCmdWithDoubleArg( this, &CSCDPS16Type::wait, ThisSeqCmdArgument );

	m_seqCmds[ WaitTrigger ]   = new SeqCmdWithSigIdOnly( this, &CSCDPS16Type::waitForTrigger );
	m_seqCmds[ SendTrigger ]   = new SeqCmdWithSigIdOnly( this, &CSCDPS16Type::sendTrigger );
	m_seqCmds[ NoOp ]          = new SeqCmdWithSigIdOnly( this, &CSCDPS16Type::noOp );

	m_seqCmds[ TurnOn ]        = new SeqCmdWithSigIdOnly( this, &CSCDPS16Type::turnOn );
	m_seqCmds[ TurnOff ]       = new SeqCmdWithSigIdOnly( this, &CSCDPS16Type::turnOff );


	VFuncSigIdInt func         = reinterpret_cast<VFuncSigIdInt>(&CSCDPS16Type::setMeasSource);
	m_seqCmds[ MeasSrc ]       = new SeqCmdWithSigIdIntArg ( this, func, ThisSeqCmdArgument );

	m_seqCmds[ IddqM ]         = new SeqCmdWithSigIdIntArg( this, &CSCDPS16Type::setIddqMeasureCmd, 
								ThisSeqCmdArgument );

	m_seqCmds[ GoTo ]          = new SeqCmdWithSigIdIntArg( this, &CSCDPS16Type::setSeqInstructionPointer,
								ThisSeqCmdArgument );

	m_seqCmds[ NumOfSamples ]  = new SeqCmdWithSigIdIntIntArg( this, &CSCDPS16Type::setADCNumOfSamples, 
								   Loc, ThisSeqCmdArgument );

	m_seqCmds[ Measure]        = new SeqCmdWithSigIdIntIntArg( this, &CSCDPS16Type::setADCConversionCmd, 
								   Loc, AdcCtrl );


	//
	m_seqCmds[ AdcDelay ]      = new SeqCmdWithSigIdIntDoubleArg ( this, &CSCDPS16Type::setADCDelay,
							   Loc, ThisSeqCmdArgument );

	m_seqCmds[ SampleInterval] = new SeqCmdWithSigIdIntDoubleArg ( this, 
								       &CSCDPS16Type::setADCSampleInterval,
								       Loc, ThisSeqCmdArgument );

	m_seqCmds[ IRange ]        = new SeqCmdWithSigIdDoubleArg ( this, &CSCDPS16Type::setIRange,
								    ThisSeqCmdArgument );

	m_seqCmds[ VForce ]        = new SeqCmdWithSigIdDoubleDoubleArg( this, &CSCDPS16Type::setVForce, 
									 VRange, ThisSeqCmdArgument);

	m_seqCmds[ IClamp ]        = new SeqCmdWithSigIdDoubleDoubleArg( this, &CSCDPS16Type::setIClamp, 
									 ClampRange, ThisSeqCmdArgument);

	m_seqCmds[ AdcCtrl ]       = new SeqCmdArgument( this, AdcCtrl);
	m_seqCmds[ VRange ]        = new SeqCmdArgument( this, VRange);
	m_seqCmds[ ClampRange ]    = new SeqCmdArgument( this, ClampRange);
	m_seqCmds[ Loc ]           = new SeqCmdArgument( this, Loc);

    }
}


//##ModelId=3FA0519E03AC
void CSCDPS16Type::initInstruments()
{
  // reset hardware and load default resource map
  for (std::vector<int>::const_iterator ctr(m_vecAllCardIndex.begin()), cEnd(m_vecAllCardIndex.end()); ctr != cEnd; ++ctr)
    m_pDPS16CardImpArrayPtr[*ctr]->init();

  disableArmedTriggering();
}

void CSCDPS16Type::waitForTrigger ( csc::SignalID sigID )
{
    unsigned int opcode     = dps16::dpsWaitForTriggerOpCode | m_dpsCmdToSeqMemFlag ;
    unsigned int operandLen = 1;

    csc::UINT32 operand     = dpsSeqCmdModeWaitForTrigger | m_dpsOperandModifier ;

    groupMessage(opcode, sigID, &operand , operandLen);
}

void CSCDPS16Type::sendTrigger ( csc::SignalID sigID )
{
    unsigned int opcode     = dps16::dpsSendTriggerOpcode | m_dpsCmdToSeqMemFlag ;
    unsigned int operandLen = 1;
    csc::UINT32 operand     = dpsSeqCmdModeSendTrigger | m_dpsOperandModifier ;

    groupMessage(opcode, sigID, &operand , operandLen);
}

void CSCDPS16Type::noOp ( csc::SignalID sigID )
{
    unsigned int opcode     = dps16::dpsNoOpOpcode | m_dpsCmdToSeqMemFlag ;
    unsigned int operandLen = 1;
    csc::UINT32 operand     = 0 | m_dpsOperandModifier ;

    groupMessage(opcode, sigID, &operand , operandLen);
}

//##ModelId=3FA93D810089
void CSCDPS16Type::sot() 
{
  for (std::vector<int>::const_iterator ctr(m_vecAllCardIndex.begin()), cEnd(m_vecAllCardIndex.end()); ctr != cEnd; ++ctr)
    m_pDPS16CardImpArrayPtr[*ctr]->sot();
}

// Need to define what has to be done on shut down
//##ModelId=3F15BAEF017C
void CSCDPS16Type::eot() 
{
  for (std::vector<int>::const_iterator ctr(m_vecAllCardIndex.begin()), cEnd(m_vecAllCardIndex.end()); ctr != cEnd; ++ctr)
    m_pDPS16CardImpArrayPtr[*ctr]->eot();
}

//##ModelId=4035690E02F9
void CSCDPS16Type::loadInit() 
{
  for (std::vector<int>::const_iterator ctr(m_vecAllCardIndex.begin()), cEnd(m_vecAllCardIndex.end()); ctr != cEnd; ++ctr)
    m_pDPS16CardImpArrayPtr[*ctr]->loadInit();
  isMt = !!getenv("DPS16_MT");
  if (isMt) {
    // initSiteUpdater
    DPS16ThreadableSiteUpdater *updater(new DPS16ThreadableSiteUpdater);
    for (std::vector<int>::const_iterator ctr(m_vecAllCardIndex.begin()), cEnd(m_vecAllCardIndex.end()); ctr != cEnd; ++ctr) {
      CSCDPS16CardImp *card(m_pDPS16CardImpArrayPtr[*ctr]);
      //card->loadInit();
      updater->addCard(card);
    }
    threadedSiteUpdaters.registerParent(updater);
  }
}


//##ModelId=3F15BAEF017D
CSCDPS16Type::~CSCDPS16Type()
{
    
    for( size_t i = 0; i < m_iMaxTotalSlot ; i++ ){
        if( m_pDPS16CardImpArrayPtr[i] ) {
             delete m_pDPS16CardImpArrayPtr[i];
        }
     }    
	CSCDPS16CardImp::clearVirtualChnlsMap();	// CSC00036457
	
    if (!m_vecAllCardIndex.empty()) {
        m_vecAllCardIndex.clear();
    }

    SeqCmdMap::iterator itor;    
    for (  itor = m_seqCmds.begin(); itor != m_seqCmds.end (); ++itor ) {
	Dps16SeqCmd* seqCmd = itor->second;
	delete seqCmd;
    }
}

//##ModelId=3F21BDF20310
bool CSCDPS16Type::loadResource(csc::UINT32 slot, CSCRM_SigSiteMap *pSigSiteMap)
{

    csc::UINT32 config = defaultDPSConfig;

    // load Signal Map
    char *pArrSigMap;
    csc::UINT32 width= 0;
    csc::UINT32 depth= 0;
    csc::UINT32 *data = 0;
    csc::UINT32 *pMap = 0;
    pSigSiteMap->getSignalMap(pArrSigMap, width, depth );

    int numOfSignals = depth;

    data = new csc::UINT32[numOfSignals];
    memset(data, 0, sizeof(csc::UINT32) * numOfSignals);
    pMap = reinterpret_cast<csc::UINT32*>(pArrSigMap);
    for (int i = 0; i<numOfSignals; i++) {
        *(data+i) = static_cast<csc::UINT32>(*(pMap+i));
        config = config | *(data+i);
#ifdef DPSDEBUG
        std::cout << std::dec << "group " << i << " : " << std::hex << *(data+i) << std::endl << std::dec;
#endif
    }
    setSigGrpTable(slot, numOfSignals, data);

    delete [] data;

    // load Site Map
    width= 0;
    depth= 0;
    char *pArrSiteMap;
    pSigSiteMap->getSiteMap(pArrSiteMap, width, depth );
    int numOfSites = depth;
    data = new csc::UINT32[numOfSites];
    memset(data, 0, sizeof(csc::UINT32) * numOfSites);
    pMap = reinterpret_cast<csc::UINT32*>(pArrSiteMap);
    for (int i = 0; i<numOfSites; i++) {
        *(data+i) = static_cast<csc::UINT32>(*(pMap+i));
#ifdef DPSDEBUG
        std::cout << std::dec << "site " << i << " : " << std::hex << *(data+i) << std::endl << std::dec;
#endif
    }
    setSiteTable(slot, numOfSites, data);

    delete [] data;
    
    // load DPS configuration
#ifdef DPSDEBUG
    std::cout << "configuration = " << std::hex << config << std::endl << std::dec;
#endif
    setConfiguration(slot, config);

    return true;
}

bool CSCDPS16Type::updateHWPinGrp(csc::UINT32 slot, csc::UINT32 grpID, CSCRM_SigSiteMap* pSigSiteMap)
{
    // load Signal Map
    char *pArrSigMap;
    csc::UINT32 width= 0;
    csc::UINT32 depth= 0;
    pSigSiteMap->getSignalMap(pArrSigMap, width, depth );

    csc::UINT32 *pMap = 0;
    pMap = reinterpret_cast<csc::UINT32*>(pArrSigMap);
    grpID = grpID & 0xffff;
  //  pdata = pMap + grpID * width;
    csc::UINT32 data = (*(pMap+grpID)) & 0xFFFFFF;
    if (m_pDPS16CardImpArrayPtr[slot]) {
        m_pDPS16CardImpArrayPtr[slot]->setSigGrpMap(grpID, 1, &data);
    }
    else {
        return false; 
    }

    return true;
}


//##ModelId=3F28460E0254
bool CSCDPS16Type::generateTables(csc::UINT32 sigGroupCount, csc::UINT32 siteCount, csc::UINT32 channelCount,
                   CSCRM_SigSiteMap* pSigSiteMap)
{
    if (pSigSiteMap)
    {
        pSigSiteMap->generateSigMap(sigGroupCount, channelCount);
        pSigSiteMap->generateSiteMap(siteCount, channelCount);
        return true;
    }
    return false;
}

 
//##ModelId=3F28460E0261
bool CSCDPS16Type::setTableInfo( csc::SignalID sigGroupID, csc::Site site, csc::Channel channel,
                               CSCRM_SigSiteMap* pSigSiteMap, bool bGroup, CSCSignalType sigType) 
{
    if (pSigSiteMap)
    {
        pSigSiteMap->setSigMapBit(sigGroupID, channel);
        pSigSiteMap->setSiteMapBit(site, channel);
        return true;
    }
    return false;
}

//##ModelId=3FAC389F009E
bool CSCDPS16Type::enrollDriver(csc::UINT32 slot, Core::InstrumentInfo const *instInfo)
{
    if (!m_pDPS16CardImpArrayPtr[slot]) {
	m_pDPS16CardImpArrayPtr[slot] = new CSCDPS16CardImp(instInfo, slot, "");
	m_vecAllCardIndex.push_back(slot);
    }

    return true;
}

bool CSCDPS16Type::isIddAvailable()
{
    return true;
}

bool CSCDPS16Type::setQualifySite(
    int siteCount,
    csc::UINT32 *qualifiedSiteBits)
{
#ifdef DPSDEBUG_TIME
Cosmos::CpuTickTime start;
#endif
  // set qualified site to all DPS16 boards
  if (!isMt || siteCount < 2) {
    for (std::vector<int>::const_iterator ctr(m_vecAllCardIndex.begin()), cEnd(m_vecAllCardIndex.end()); ctr != cEnd; ++ctr)
      m_pDPS16CardImpArrayPtr[*ctr]->setQualifySite(siteCount, qualifiedSiteBits);
  }
  else {
    for (ThreadTable::const_iterator ttr(threadedSiteUpdaters.begin()), tEnd(threadedSiteUpdaters.end()); ttr != tEnd; ++ttr)
      (*ttr)->setQualifySite(siteCount, qualifiedSiteBits);
    for (ThreadTable::const_iterator ttr(threadedSiteUpdaters.begin()), tEnd(threadedSiteUpdaters.end()); ttr != tEnd; ++ttr)
      (*ttr)->waitForDone(10); // Wait for threading updaters to finish with buffers before using the sites.
  }
#ifdef DPSDEBUG_TIME
Cosmos::CpuTickTime stop;
 std::cout<<"// CSCDPS16Type::setQualifySite(scnt="<<siteCount<<((!isMt || siteCount<2)?"->ST":"->MT")
          <<") duration: "<<Cosmos::SecondsValue(stop.time(start))<<std::endl;
#endif
  return true;
}

bool CSCDPS16Type::updateQualifySite(
    int siteCount,
    int wordOffset,
    int wordCount,
    csc::UINT32 *qualifiedSiteBits)
{
#ifdef DPSDEBUG_TIME
Cosmos::CpuTickTime start;
#endif
  // update qualified site to all DPS16 boards
  if (!isMt || siteCount < 2) {
    for (std::vector<int>::const_iterator ctr(m_vecAllCardIndex.begin()), cEnd(m_vecAllCardIndex.end()); ctr != cEnd; ++ctr)
      m_pDPS16CardImpArrayPtr[*ctr]->updateQualifySite(siteCount, wordOffset, wordCount, qualifiedSiteBits);
  }
  else {
    for (ThreadTable::const_iterator ttr(threadedSiteUpdaters.begin()), tEnd(threadedSiteUpdaters.end()); ttr != tEnd; ++ttr)
      (*ttr)->updateQualifySite(siteCount, wordOffset, wordCount, qualifiedSiteBits);
    for (ThreadTable::const_iterator ttr(threadedSiteUpdaters.begin()), tEnd(threadedSiteUpdaters.end()); ttr != tEnd; ++ttr)
      (*ttr)->waitForDone(10); // Wait for threading updaters to finish with buffers before using the sites.
  }
#ifdef DPSDEBUG_TIME
Cosmos::CpuTickTime stop;
 std::cout<<"// CSCDPS16Type::updateQualifySite(scnt="<<siteCount<<((!isMt || siteCount<2)?"->ST":"->MT")
          <<", wo="<<wordOffset<<", wc="<<wordCount
          <<") duration: "<<Cosmos::SecondsValue(stop.time(start))<<std::endl;
#endif
  return true;
}

//##ModelId=3FAC38B00201
bool CSCDPS16Type::getQualifySite(int &siteCount,  csc::UINT32 *qualifiedSiteBits)
{
    return true;
}


//##ModelId=3FAC38A00063
void CSCDPS16Type::setConfiguration(csc::UINT32 slot, csc::UINT32 config)
{
  m_pDPS16CardImpArrayPtr[slot]->setConfiguration(config);
}



//##ModelId=3FBD6FA7003F
void CSCDPS16Type::setSigGrpTable(csc::UINT32 slot, unsigned int numOfGroups, csc::UINT32 *sigGroupTable)
{
  m_pDPS16CardImpArrayPtr[slot]->setSigGrpMap(0, numOfGroups, sigGroupTable);
}

//##ModelId=3FBD6FA7023E
void CSCDPS16Type::setSiteTable(csc::UINT32 slot, unsigned int numOfSites, csc::UINT32 *siteTable)
{
  m_pDPS16CardImpArrayPtr[slot]->setSiteMap(0, numOfSites, siteTable);
}

//##ModelId=3FAC38A101E1
void CSCDPS16Type::turnOn(csc::SignalID sigID )
{
    unsigned int opcode = dps16::dpsOnOpcode | m_dpsCmdToSeqMemFlag ;;
    unsigned int operandLen = 1;
    csc::UINT32 operand = dps16::dpsOnHex  | m_dpsOperandModifier ;

    groupMessage(opcode, sigID, &operand , operandLen);
}

//##ModelId=3FAC38A10368
void CSCDPS16Type::turnOff(csc::SignalID sigID )
{
    disConnectOutPut ( sigID );
}

void CSCDPS16Type::connectOutPut (csc::SignalID sigID )
{
    std::vector<int> brdIndexList;
    getBrdIndexListBySigId( sigID, brdIndexList);

    std::vector<int>::iterator itor;
    for ( itor = brdIndexList.begin(); itor != brdIndexList.end(); ++itor) {  
        m_pDPS16CardImpArrayPtr[*itor]->connectOutPut( sigID );
    }
}

void CSCDPS16Type::disConnectOutPut (csc::SignalID sigID )
{
    std::vector<int> brdIndexList;
    getBrdIndexListBySigId( sigID, brdIndexList);

    std::vector<int>::iterator itor;
    for ( itor = brdIndexList.begin(); itor != brdIndexList.end(); ++itor) {  
        m_pDPS16CardImpArrayPtr[*itor]->disConnectOutPut ( sigID );
    }
}


CSCConnectStatus CSCDPS16Type::getOutPutConnectStatus(csc::SignalID sigID)
{
    std::vector<int> brdIndexList;
    getBrdIndexListBySigId( sigID, brdIndexList);

    CSCConnectStatus eConnectStatus = DISCONNECT;

    std::vector<int>::iterator itor = brdIndexList.begin ( );
    for (  ; itor != brdIndexList.end(); ++itor) {  
	CSCConnectStatus oneConnectStatus = 
	    m_pDPS16CardImpArrayPtr[*itor]->getOutPutConnectStatus ( sigID );
	    
	if ( brdIndexList.begin ( ) == itor ) eConnectStatus = oneConnectStatus;
	else if ( oneConnectStatus != eConnectStatus ) {
	    eConnectStatus = UNKNOWN_CONNECTSTATUS;
	}
    }

    return eConnectStatus;
}


//##ModelId=3FAC38A20106
void CSCDPS16Type::setVForce(csc::SignalID sigID, double VRange, 
			     double VForce )
 
{
    double delta = DPS16_DATA_TOLERANCE;
    csc::UINT32 slot;
    std::vector<csc::UINT32>::iterator brdItr;
    std::vector<csc::UINT32> brdList;


    // validate the value not out of the range
    if ((VForce > (dps16::maxVForce + delta)) || (VForce < (dps16::minVForce - delta))) {
        CSCErrorServicesVOutOfRngException e("DPS16Type::setVForce() - out of range");
        //CSCVOutOfRangeException e;
        e.setFormattedMessage(e.getFormat(), VForce, dps16::minVForce, dps16::maxVForce);
        THROW_FORMAT(e);   
    }
    // validate the forcing range
    if ((VRange > (dps16::maxVForce + delta)) || (VRange < (dps16::maxVForce - delta))) {
        CSCErrorInvalidRangeException e("DPS16Type::setVForce()");
        e.setFormattedMessage(e.getFormat(), "forcing voltage for DPS16", "6V");
        THROW_FORMAT(e);   
    }

    getBrdListBySigID(sigID, brdList);
    for (brdItr = brdList.begin(); brdItr != brdList.end(); ++brdItr) {  
        m_pDPS16CardImpArrayPtr[*brdItr]->setVForce(sigID, VForce, m_dpsCmdToSeqMemFlag, m_dpsOperandModifier);
    }
}

int CSCDPS16Type::currentRangeIndex ( double currentRange )
{
    int rangeIndex = -1;

    double delta = DPS16_DATA_TOLERANCE;

    if ((currentRange < (dps16::IRange_200uA + delta)) && 
        (currentRange > (dps16::IRange_200uA - delta)))  {
        rangeIndex = 3;
    } else if ((currentRange < (dps16::IRange_2mA + delta)) && 
               (currentRange > (dps16::IRange_2mA - delta))) {
        rangeIndex = 2;
    } else if ((currentRange < (dps16::IRange_200mA + delta)) && 
               (currentRange > (dps16::IRange_200mA - delta))) {
        rangeIndex = 1;
    } else if ((currentRange < (dps16::IRange_2A + delta)) &&  
               (currentRange > (dps16::IRange_2A - delta))) {
        rangeIndex = 0;
    } else {
	rangeIndex = -1;
    }

    return rangeIndex;
}

dps16::IRangeHexCode CSCDPS16Type::iRangeCode ( double currentRange ,
						const std::string& callerMsg )
    
{
    dps16::IRangeHexCode iRange;

    switch ( currentRangeIndex ( currentRange ) ) {
    case 3: iRange = dps16::IRange_200uAHex; break;
    case 2: iRange = dps16::IRange_2mAHex;   break;
    case 1: iRange = dps16::IRange_200mAHex; break;
    case 0: iRange = dps16::IRange_2AHex;    break;
    default:
        CSCErrorInvalidDPS16IRangeException e(callerMsg);
        THROW_FORMAT(e);   
	break;
    }

    return iRange;
}

//##ModelId=3FAC38A20373
void CSCDPS16Type::setIRange( csc::SignalID sigID, double currentRange )
 
{
    const static std::string funcName ( "DPS16Type::setIRange()");

    dps16::IRangeHexCode iRangeHex = iRangeCode ( currentRange, funcName  );

    std::vector<int> brdIndexList;
    getBrdIndexListBySigId( sigID, brdIndexList);

    std::vector<int>::iterator itor;
    for ( itor = brdIndexList.begin(); itor != brdIndexList.end(); ++itor) {  
	m_pDPS16CardImpArrayPtr[*itor]->setIRange( sigID, iRangeHex, m_dpsCmdToSeqMemFlag , m_dpsOperandModifier );
    }
}

void CSCDPS16Type::setIddqIRange( csc::SignalID sigID, double currentRange )
 
{
    const static std::string funcName ( "DPS16Type::setIddqRange()");

    dps16::IRangeHexCode iRangeHex = iRangeCode ( currentRange, funcName  );

    std::vector<int> brdIndexList;
    getBrdIndexListBySigId( sigID, brdIndexList);

    std::vector<int>::iterator itor;
    for ( itor = brdIndexList.begin(); itor != brdIndexList.end(); ++itor) {  
	m_pDPS16CardImpArrayPtr[*itor]->setIddqIRange( sigID, iRangeHex, m_dpsCmdToSeqMemFlag , m_dpsOperandModifier );
    }
}

//##ModelId=3FAC38A301F8
void CSCDPS16Type::setIClamp(csc::SignalID sigID, double range, double ILimit)
 
{
    dps16::dpsGangMode gangMode;
    double delta = DPS16_DATA_TOLERANCE;

    if ((range > (maxILimit + delta)) || (range < (maxILimit - delta))) {
        CSCErrorInvalidRangeException e("DPS16Type::setIClamp() - out of range");
        e.setFormattedMessage(e.getFormat(), "current clamp for DPS16",
                              "2A");
        THROW_FORMAT(e);   
    }

    gangMode = DPSGangMode(sigID);

    double upperLimit = 1.0;
    int    numOfDps   = 1;
    std::string strUpperLimit;
    switch ( gangMode ) {
    case 1: upperLimit =  2.0; numOfDps = 1; strUpperLimit =  "2A"; break;
    case 2: upperLimit =  4.0; numOfDps = 2; strUpperLimit =  "4A"; break;
    case 4: upperLimit =  8.0; numOfDps = 4; strUpperLimit =  "8A"; break;
    case 8: upperLimit = 16.0; numOfDps = 8; strUpperLimit = "16A"; break;
    }
    
    if ((ILimit > (upperLimit + delta)) || (ILimit < (minILimit - delta))) {
        CSCErrorOutOfRangeInStrException e("DPS16Type::setILimit() - out of range");
        e.setFormattedMessage(e.getFormat(), "current clamp of DPS16",
                              "10mA", strUpperLimit.c_str());
        THROW_FORMAT(e);   
    }

    // the hdw works betwee 0 and 2 amps regardles of the number of dps that are
    // ganged together
    ILimit /= numOfDps;

    std::vector<int> brdIndexList;
    getBrdIndexListBySigId( sigID, brdIndexList);

    std::vector<int>::iterator itor;
    for ( itor = brdIndexList.begin(); itor != brdIndexList.end(); ++itor) {  
        m_pDPS16CardImpArrayPtr[*itor]->setIClamp( sigID, ILimit );
    }

}

//##ModelId=3FAC38A4009B
void CSCDPS16Type::setSlewRate(csc::SignalID sigID, int slewRate)
 
{
    unsigned int opcode = dps16::dpsSetSlewRateOpcode;
    unsigned int operandLen = 1;
    csc::UINT32 operand = slewRate;

    if ( slewRate <= 0 || slewRate > SlewRateFullScaleHex) {
        CSCErrorOutOfRangeInStrException e("DPS16Type::setSlewRate() - out of range");
        e.setFormattedMessage(e.getFormat(), "slew rate for DPS16",
                              "0x1", "0x1FFF");
        THROW_FORMAT(e);   
    }

    groupMessage(opcode, sigID, &operand, operandLen);
}

void CSCDPS16Type::setMeasFilter(csc::SignalID sigID, double filter)
{
    unsigned int opcode = dps16::dpsFilterSelectOpcode;
    unsigned int operandLen = 1;
    csc::UINT32 operand;
    double delta = DPS16_DATA_TOLERANCE;

    //if (filter >= (NoFilterTime - delta) && filter <= (NoFilterTime + delta)) {
    //    operand = dps16::NoFilterHex;
    //} else
    if (filter >= (FastFilterTime - delta) && filter <= (FastFilterTime + delta)) {
        operand = dps16::FastFilterHex;
    } else if (filter >= (MedFilterTime - delta) && filter <= (MedFilterTime + delta)) {
        operand = dps16::MedFilterHex;
    } else if (filter >= (SlowFilterTime - delta) && filter <= (SlowFilterTime + delta)) {
        operand = dps16::SlowFilterHex;
    } else {
        CSCErrorInvalidDPS16FilterException e("DPS16Type::setMeasFilter() - invalid filter time const");
        //CSCErrorInvalidFilterException e;
        e.setFormattedMessage(e.getFormat(), "15uS", "80uS", "270uS" );
        THROW_FORMAT(e);   
    }

    groupMessage(opcode, sigID, &operand, operandLen);
}

//##ModelId=3FAC38A4033A
void CSCDPS16Type::setMeasSource(csc::SignalID sigID, dps16::MeasSource source )
{
    std::vector<int> brdIndexList;
    getBrdIndexListBySigId( sigID, brdIndexList);

    std::vector<int>::iterator itor;
    for ( itor = brdIndexList.begin(); itor != brdIndexList.end(); ++itor) {  
        m_pDPS16CardImpArrayPtr[*itor]->setMeasSource( sigID, source, m_dpsCmdToSeqMemFlag , m_dpsOperandModifier );
    }
}

//##ModelId=3FAC38A501E7
void CSCDPS16Type::setMeasParam(csc::SignalID sigID,
				csc::UINT32 locationIndex,
				double delay,
				double sampleInterval,
				csc::UINT32 numOfSamples)
{
    // validate locationIndex
    if (locationIndex > dps16::maxADCParamLoc) {
        CSCErrorOutOfRangeException e("DPS16Type::loadADCParam() - out of range");
        //CSCErrorOutOfRangeException e;
        e.setFormattedMessage(e.getFormat(), "ADC parameter setup for DPS16", 
                              dps16::minADCParamLoc, dps16::maxADCParamLoc);
        THROW_FORMAT(e);   
    }
    
    csc::UINT32 ADCCtrlBit = locationIndex & 0xf;
    csc::Slot slot;
    std::vector<csc::UINT32>::iterator brdItr;
    std::vector<csc::UINT32> brdList;

    CSCTRACER_TMRSTART( "  -getBrdListBySigID()" );
    getBrdListBySigID(sigID, brdList);
    CSCTRACER_TMREND( "  -getBrdListBySigID()", "" );
    // reset ADC pointer to DPS16 boards that associated with the signalID
    for (brdItr = brdList.begin(); brdItr != brdList.end(); ++brdItr) {  
        slot = *brdItr;
        // set up the parameter location first
        CSCTRACER_TMRSTART( "  -startADCConversion" );
        startADCConversion(slot, ADCCtrlBit);
        CSCTRACER_TMREND( "  -startADCConversion", "" );

        // load ADC delay
        CSCTRACER_TMRSTART( "  -setADCDelay()" );
        setADCDelayBySlot(slot, locationIndex, delay);
        CSCTRACER_TMREND( "  -setADCDelay()", "" );

        // load ADC sample interval
        CSCTRACER_TMRSTART( "  -setADCSampleInterval()" );
        setADCSampleIntervalBySlot(slot, locationIndex, sampleInterval);
        CSCTRACER_TMREND( "  -setADCSampleInterval()", "" );
    
	// load ADC number of samples
	CSCTRACER_TMRSTART( "  -setADCNumOfSamplesBySlot()" );
	setADCNumOfSamplesBySlot(slot, locationIndex, numOfSamples);
	CSCTRACER_TMREND( "  -setADCNumOfSamplesBySlot()", "" );
    }
}

//##ModelId=3FDE0D4903B8
void CSCDPS16Type::startMeas(csc::SignalID sigID, csc::UINT32 locationIndex)
{
    std::vector<csc::UINT32>::iterator brdItr;
    std::vector<csc::UINT32> brdList;

    if (locationIndex > dps16::maxADCParamLoc) {
        CSCErrorOutOfRangeException e("DPS16Type::measure() - out of range");
        //CSCErrorOutOfRangeException e;
        e.setFormattedMessage(e.getFormat(), "ADC parameter setup for DPS16", 
                              dps16::minADCParamLoc, dps16::maxADCParamLoc);
        THROW_FORMAT(e);   
    }

    // run in accumulated mode
    csc::UINT32 ADCCtrlBit = 0x410 | (locationIndex & 0xf);

    CSCTRACER_TMRSTART( "getBrdListBySigID()" );
    getBrdListBySigID(sigID, brdList);
    CSCTRACER_TMREND( "getBrdListBySigID()" , "");

    csc::Slot slot(*(brdList.begin()));
    m_pDPS16CardImpArrayPtr[slot]->waitADCDelay(locationIndex);

    // reset ADC pointer to DPS16 boards that associated with the signalID
    for (brdItr = brdList.begin(); brdItr != brdList.end(); ++brdItr) {  
        CSCTRACER_TMRSTART( "resetADCPointer()" );
        resetADCPointer(*brdItr);
        CSCTRACER_TMREND( "resetADCPointer()", "" );
        
        CSCTRACER_TMRSTART( "startADCConversion()" );
        startADCConversion(*brdItr, ADCCtrlBit);
        CSCTRACER_TMREND( "startADCConversion()", "" );

    }

    // wait until the measurement is complete
    CSCTRACER_TMRSTART( "waitForSequencer after startMeas" );
    m_pDPS16CardImpArrayPtr[slot]->waitForSequencer();
    CSCTRACER_TMREND( "waitForSequencer after startMeas", "" );

    for (brdItr = brdList.begin(); brdItr != brdList.end(); ++brdItr) {  
        // get measure I range for each dps elements
        // for later reading the ADC results, we only need to get once
        // everytime after the ADC conversion
        m_pDPS16CardImpArrayPtr[*brdItr]->getIRangeMode();
    }
}


//##ModelId=4077582401FC
double CSCDPS16Type::getMeasData(csc::SignalID sigID, csc::Site siteNum)
{
    csc::Slot slot;
    CSCRM_ResourceInfo *pResInfo;
    std::vector<CSCRM_ResChannelPair*>* pPairList;
    csc::Channel chan;
    std::vector<csc::Channel> phyChanList;
    double result;

    // The signalID is an elemental signal ID
    // Get the corresponding resources associated with specified signal ID and site
    CSCTRACER_TMRSTART( "  getResChannel()" );
    pPairList = m_pRsMap->getResChannel(sigID, siteNum);
    CSCTRACER_TMREND( "  getResChannel()", "" );
    
    if (pPairList && pPairList->size() > 0) {
        CSCTRACER_TMRSTART( "  getResourceInfoByID()" );
        pResInfo = m_pRsMap->getResourceInfoByID((*pPairList)[0]->getResource());
        CSCTRACER_TMREND( "  getResourceInfoByID()", "" );

        CSCTRACER_TMRSTART( "  getChannel, slot()" );
        chan = (*pPairList)[0]->getChannel();
        slot = pResInfo->getSlot();
        CSCTRACER_TMRSTART( "  getChannel, slot()" );

        CSCTRACER_TMRSTART( "  getPhysicalChan()" );
        getPhysicalChan(chan, phyChanList);
        CSCTRACER_TMREND( "  getPhysicalChan()" , "");

        CSCTRACER_TMRSTART( "  CardImp->getMeasData()" );
        result = m_pDPS16CardImpArrayPtr[slot]->getMeasData(phyChanList);
        CSCTRACER_TMREND( "  CardImp->getMeasData()" , "");
    } else {
        CSCErrorExecInvalidSiteNumException e("DPS16Type::getMeasData() - no (resource, channel) pair found");
        e.setFormattedMessage(e.getFormat(), siteNum);
        THROW_FORMAT(e);   
    }
                     
    return result;

}


//##ModelId=4077582500F9
csc::UINT32 CSCDPS16Type::getCurParamIndex(csc::SignalID sigID)
{
    std::vector<csc::UINT32> brdList;
    getBrdListBySigID(sigID, brdList);
    csc::Slot slot(*(brdList.begin()));
    return m_pDPS16CardImpArrayPtr[slot]->getCurParamIndex();
}

//##ModelId=3FAC38A600A8
void CSCDPS16Type::startADCConversion(csc::Slot slot, csc::UINT32 ADCCtrl)
{
    m_pDPS16CardImpArrayPtr[slot]->startADCConversion( ADCCtrl );

    // save the template ID
    m_pDPS16CardImpArrayPtr[slot]->selectADCTemplate(ADCCtrl & 0xf);

}

void CSCDPS16Type::setADCConversionCmd ( csc::SignalID sigID,
					 int loc,
					 int  ADCCtrl)
{
    std::vector<csc::UINT32> brdList;
    getBrdListBySigID(sigID, brdList);

    ADCCtrl = (ADCCtrl & ~0xf ) | ( loc & 0xf );
    for ( std::vector<csc::UINT32>::iterator itor = brdList.begin ( );
	  itor != brdList.end ( ); ++itor ) {
	  m_pDPS16CardImpArrayPtr[*itor]->startADCConversion( ADCCtrl, m_dpsCmdToSeqMemFlag , m_dpsOperandModifier );
    }
}

void CSCDPS16Type::setIddqMeasureCmd( csc::SignalID sigID,
				      int loc ) 
{
    std::vector<csc::UINT32> brdList;
    getBrdListBySigID(sigID, brdList);

    for ( std::vector<csc::UINT32>::iterator itor = brdList.begin ( );
	  itor != brdList.end ( ); ++itor ) {
	m_pDPS16CardImpArrayPtr[*itor]->setIddqMeasureCmd( loc, m_dpsCmdToSeqMemFlag , m_dpsOperandModifier );
    }
}

void CSCDPS16Type::setSeqInstructionPointer( csc::SignalID sigID,
					     int instructionNumber )
    
{
    std::vector<csc::UINT32> brdList;
    getBrdListBySigID(sigID, brdList);

    for ( std::vector<csc::UINT32>::iterator itor = brdList.begin ( );
	  itor != brdList.end ( ); ++itor ) {
	m_pDPS16CardImpArrayPtr[*itor]->setSeqInstructionPointer( instructionNumber,
							   m_dpsCmdToSeqMemFlag , m_dpsOperandModifier );
    }
}

//##ModelId=3FDE0D4E001C
void CSCDPS16Type::setADCDelayBySlot(csc::Slot slot, int locationIndex, double delay)
    
{
    double delta = DPS16_DATA_TOLERANCE;
    
    // validate delay 
    if (delay < (minADCDelay - delta)|| delay > (maxADCDelay + delta)) {
        CSCErrorOutOfRangeInStrException e("DPS16Type::setADCDelay() - out of range");
        e.setFormattedMessage(e.getFormat(), "delay for DPS16",  
                              "10uS", "100mS");
        THROW_FORMAT(e);   
    } 

    m_pDPS16CardImpArrayPtr[slot]->setADCDelay(delay, m_dpsCmdToSeqMemFlag , m_dpsOperandModifier);

    m_pDPS16CardImpArrayPtr[slot]->saveADCDelay(locationIndex, delay);
}

void CSCDPS16Type::setADCDelay(csc::SignalID sigID,
			       int locationIndex,
			       double delay )
    
{
    std::vector<csc::UINT32> brdList;
    getBrdListBySigID(sigID, brdList);

    std::vector<csc::UINT32>::iterator brdItr;
    for (brdItr = brdList.begin(); brdItr != brdList.end(); ++brdItr) {  
        setADCDelayBySlot(*brdItr, locationIndex, delay);
    }
}


//##ModelId=3FDE0D4E01FC
void CSCDPS16Type::setADCNumOfSamplesBySlot(csc::Slot slot, int locationIndex, unsigned int numOfSamples)
    
{
    // validate number of samples
    if (numOfSamples > maxNumOfSamples) {
        CSCErrorOutOfRangeException e("DPS16Type::setADCNumOfSamplesBySlot() - out of range");
        //CSCErrorOutOfRangeException e;
        e.setFormattedMessage(e.getFormat(), "number of samples for DPS16", 
                              dps16::minNumOfSamples, dps16::maxNumOfSamples);
        THROW_FORMAT(e);   
    }

    m_pDPS16CardImpArrayPtr[slot]->setADCNumOfSamples(numOfSamples, m_dpsCmdToSeqMemFlag , m_dpsOperandModifier);

    m_pDPS16CardImpArrayPtr[slot]->saveNumOfSamples(locationIndex, numOfSamples);
}

void CSCDPS16Type::setADCNumOfSamples(csc::SignalID sigID,
				      int locationIndex,
                                      int numOfSamples )
   
{
    std::vector<csc::UINT32> brdList;
    getBrdListBySigID(sigID, brdList);

    std::vector<csc::UINT32>::iterator brdItr;
    for (brdItr = brdList.begin(); brdItr != brdList.end(); ++brdItr) {  
        setADCNumOfSamplesBySlot(*brdItr, locationIndex, numOfSamples);
    }
}

//##ModelId=3FDE0D4E03DD
void CSCDPS16Type::setADCSampleIntervalBySlot(csc::Slot slot, int locationIndex, double sampleInterval)
   
{
    std::string unit = "S";
    //csc::UINT32 tmpSI;
    double delta = DPS16_DATA_TOLERANCE;
    
    // validate sample interval
    if (sampleInterval < (minADCSampleInterval - delta) || sampleInterval > (maxADCSampleInterval + delta)) {
        CSCErrorOutOfRangeInStrException e("DPS16Type::setADCSampleInterval() - out of range");
        e.setFormattedMessage(e.getFormat(), "sample interval for DPS16", "10uS", "100uS");
        THROW_FORMAT(e);   
    } else {
        //tmpSI = static_cast<csc::UINT32>(round(sampleInterval * intADCSampleInterval));
/* dont check resolution
        if ((tmpSI % intADCSampleIntervalRes) != 0) {
            CSCErrorInvalidResolutionException e("DPS16Type::setADCSampleInterval() - invalid resolution");
            //CSCErrorInvalidResolutionException e;
            e.setFormattedMessage(e.getFormat(), "sample interval resolution for DPS16", "10uS");
            THROW_FORMAT(e);   
        }
*/        
    }

    m_pDPS16CardImpArrayPtr[slot]->setADCSampleInterval(sampleInterval, m_dpsCmdToSeqMemFlag, m_dpsOperandModifier);

    m_pDPS16CardImpArrayPtr[slot]->saveSampleInterval(locationIndex, sampleInterval);
}

void CSCDPS16Type::setADCSampleInterval(csc::SignalID sigID,
					int locationIndex,
                                        double sampleInterval )
   
{
    std::vector<csc::UINT32> brdList;
    getBrdListBySigID(sigID, brdList);

    std::vector<csc::UINT32>::iterator brdItr;
    for (brdItr = brdList.begin(); brdItr != brdList.end(); ++brdItr) {  
        setADCSampleIntervalBySlot(*brdItr, locationIndex, sampleInterval);
    }
}

//##ModelId=3FAC38A6026B
void CSCDPS16Type::checkOverCurrentSrcLatch()
{
    unsigned int opcode = dps16::dpsSrcLatchOpcode;
    unsigned int operandLen = 1;
    csc::SignalID signalID = m_instrumentType << 24 | 0; // Not used for this message
    csc::UINT32 operand = 0;  // Not used for this message

    groupMessage(opcode, signalID, &operand, operandLen);
}

//##ModelId=3FAC38A60347
void CSCDPS16Type::setTriggerSource(csc::UINT32 triggerSource)
{
    unsigned int opcode = dps16::dpsSelTrigSourceOpcode | m_dpsCmdToSeqMemFlag ;
    unsigned int operandLen = 1;
    csc::SignalID signalID = m_instrumentType << 24 | 0; // Not used for this message

    // the trgger source is encoded in bits 3 2 1 and 0.
    // bit 4 has to be turned on to enable writting bits 0 1 2 and 3
    csc::UINT32 operand = (triggerSource & 0xF) | (0x1 << 4);  
    operand |= m_dpsOperandModifier ;

    groupMessage(opcode, signalID, &operand, operandLen);
}

void CSCDPS16Type::setArmSource(csc::UINT32 armSource)
{
    unsigned int opcode = dps16::dpsSelTrigSourceOpcode;
    unsigned int operandLen = 1;
    csc::SignalID signalID = m_instrumentType << 24 | 0; // Not used for this message

    // the arm source is encoded in bits 11 10 9 and 8.
    // bit 12 has to be turned on to enable writting bits 0 1 2 and 3
    csc::UINT32 operand = ((armSource & 0xF) << 8 ) | (0x1 << 12);  

    groupMessage(opcode, signalID, &operand, operandLen);
    std::cout << " setArmSource " << std::hex << operand << std::dec << std::endl;
}

void CSCDPS16Type::enableArmedTriggering ( )
{
    unsigned int opcode = dps16::dpsSelTrigSourceOpcode;
    unsigned int operandLen = 1;
    csc::SignalID signalID = m_instrumentType << 24 | 0; // Not used for this message

    // the enable armed triggering is encoded in bits 15 and 14
    // bit 15 = 0 and bit 14 = 1 selects armed triggering 
    csc::UINT32 operand = ( 0x1 << 14 );

    groupMessage(opcode, signalID, &operand, operandLen);
}

void CSCDPS16Type::disableArmedTriggering ( )
{
    unsigned int opcode = dps16::dpsSelTrigSourceOpcode;
    unsigned int operandLen = 1;
    csc::SignalID signalID = m_instrumentType << 24 | 0; // Not used for this message

    // the enable armed triggering is encoded in bits 15 and 14
    // bit 15 = 1 and bit 14 = 0 selects armed triggering 
    csc::UINT32 operand = ( 0x2 << 14 );

    groupMessage(opcode, signalID, &operand, operandLen);
}

//##ModelId=3FAC38A70136
void CSCDPS16Type::setTriggerOutput(csc::UINT32 triggerOutput)
{
    unsigned int opcode = dps16::dpsSelTrigOutputOpcode;
    unsigned int operandLen = 1;
    csc::SignalID signalID = m_instrumentType << 24 | 0; // Not used for this message

    // the trgger output is encoded in bits 0 1 and 2.
    // bit 3 has to be turned on to enable writting bits 0 1 and 2
    csc::UINT32 operand = (triggerOutput & 0x7 ) | (0x1 << 3);

    groupMessage(opcode, signalID, &operand, operandLen);

    std::cout << "Set trigger output 0x" << std::hex << operand << std::dec << std::endl;
}

//##ModelId=3FAC38A7030C
void CSCDPS16Type::wait(double time )
{
    unsigned int opcode = dps16::dpsWaitOpcode | m_dpsCmdToSeqMemFlag ;
    unsigned int operandLen = 1;
    csc::SignalID signalID = m_instrumentType << 24 | 0; // Not used for this message
    std::string strMin, strMax;
    std::string unit = "S";

    if ((time < minWaitTime) || (time > maxWaitTime)) {
        CSCUtil::dblToEng(dps16::minWaitTime, unit, strMin);
        CSCUtil::dblToEng(dps16::maxWaitTime, unit, strMax);
        CSCErrorOutOfRangeInStrException e("DPS16Type::wait() - out of range");
        e.setFormattedMessage(e.getFormat(), "wait time for DPS16 Messaging", "1uS", "65mS");
        THROW_FORMAT(e);   
    }

    csc::UINT32 operand = static_cast<csc::UINT32>(time * intWaitTime_us);
    operand |= m_dpsOperandModifier ;

#ifdef DPSDEBUG
    std::cout << std::hex << "wait time hex = " << operand << std::dec << std::endl;
#endif

    groupMessage(opcode, signalID, &operand, operandLen);
}
   
//##ModelId=3FAC38A8010F
void CSCDPS16Type::resetCalDac(csc::UINT32 slot)
{
    unsigned int opcode = dps16::dpsMiscOpcode;
    unsigned int operandLen = 1;
    csc::SignalID group = 0; // Not used for this message

    // enable bit 0 to reset all Cal DACs
    csc::UINT32 operand = 0x1;  
    sendMessage(slot, opcode, group, &operand, operandLen);
}
   
//##ModelId=3FAC38A801EB
void CSCDPS16Type::turnOnCalRelay(csc::UINT32 slot)
{
    unsigned int opcode = dps16::dpsMiscOpcode;
    unsigned int operandLen = 1;
    csc::SignalID group = 0; // Not used for this message

    // enable bit 2 to connect to the backplane cal bus
    csc::UINT32 operand = 0x4;  

    sendMessage(slot,opcode, group, &operand, operandLen);

    PhxUtils::controlPhoenixAdapterRelays(slot, true /*close relays*/);
    PhxUtils::controlDVMRelays(slot, true /*close relays*/);
}

//##ModelId=3FAC38A802D2
void CSCDPS16Type::turnOffCalRelay(csc::UINT32 slot)
{
    unsigned int opcode = dps16::dpsMiscOpcode;
    unsigned int operandLen = 1;
    csc::SignalID group = 0; // Not used for this message

    // enable bit 3 to disconnect the backplane cal bus
    csc::UINT32 operand = 0x8;  

    sendMessage(slot, opcode, group, &operand, operandLen);

    PhxUtils::controlPhoenixAdapterRelays(slot, false /*open relays*/);
    PhxUtils::controlDVMRelays(slot, false /*close relays*/);
}

//##ModelId=3FAC38A803B8
void CSCDPS16Type::writeCalDacTable(csc::UINT32 slot,
				     csc::UINT32 dpsNum,
				     dps16::CalDacType dacType,
				     csc::UINT08 CalData)
{
    m_pDPS16CardImpArrayPtr[slot]->writeCalDacTable(dpsNum, dacType, CalData);
}

//##ModelId=3FAC38AA0003
void CSCDPS16Type::dumpCalDacTable(csc::UINT32 slot)
{
    m_pDPS16CardImpArrayPtr[slot]->dumpCalDacTable();
}




//##ModelId=3FAC38AA00F4
void CSCDPS16Type::setCalCtrl(csc::UINT32 slot, dps16::CalCtrlFunc ctrlFunc)
{
    unsigned int opcode = dps16::dpsCalControlOpcode;
    unsigned int operandLen = 1;
    csc::SignalID group = 0; // Not used for this message

    csc::UINT32 operand = static_cast<csc::UINT32>(ctrlFunc);  

    sendMessage(slot, opcode, group, &operand, operandLen);
}
   
//##ModelId=3FAC38AA0311
void CSCDPS16Type::setHCCalBus(csc::UINT32 slot, csc::UINT16 dpsBits)
{
    unsigned int opcode = dps16::dpsCalHiCurrentOpcode;
    unsigned int operandLen = 1;
    csc::SignalID group = 0; // Not used for this message

    csc::UINT32 operand = static_cast<csc::UINT32>(dpsBits);  

    sendMessage(slot, opcode, group, &operand, operandLen);
}
   
//##ModelId=3FAC38AB0163
void CSCDPS16Type::setLCCalBus(csc::UINT32 slot, csc::UINT16 dpsBits)
{
    unsigned int opcode = dps16::dpsCalLoCurrentOpcode;
    unsigned int operandLen = 1;
    csc::SignalID group = 0; // Not used for this message

    csc::UINT32 operand = static_cast<csc::UINT32>(dpsBits);

    sendMessage(slot, opcode, group, &operand, operandLen);
}

//##ModelId=3FAC38AB039E
void CSCDPS16Type::readReg(csc::UINT32 slot,
			    csc::UINT32 address,
			    csc::UINT32 &data,
			    double time)
{
    if (m_pDPS16CardImpArrayPtr[slot]) {
        // Pass in -1 to use default delay after read
        m_pDPS16CardImpArrayPtr[slot]->readReg(address, data , -1);
    }
}

//##ModelId=3FAC38AD02ED
void CSCDPS16Type::writeReg(csc::UINT32 slot,
			    csc::UINT32 address,
			    csc::UINT32 data,
			    double time)
{
    if (m_pDPS16CardImpArrayPtr[slot]) {
        // Pass in -1 to use default delay after write
        m_pDPS16CardImpArrayPtr[slot]->writeReg(address, data , -1);
    }
}

//##ModelId=3FAC38AF0259
void CSCDPS16Type::resetADCPointer(csc::UINT32 slot)
{
    if (m_pDPS16CardImpArrayPtr[slot]) {
        // Pass in -1 to use default delay after write
        m_pDPS16CardImpArrayPtr[slot]->resetADCPointer();
    }
}
   
//##ModelId=3FB58BD0014E
void CSCDPS16Type::getVForce (csc::SignalID sigID, double &vForce)
    
{
    int brdIdx;
    csc::Channel chanNum;
    bool status;
    
    status = getFirstSiteChanBySig(sigID, brdIdx, chanNum);
    if (status == false) {
        CSCErrorServicesInvalidResInfoException e("DPS16Type::getVForce()");
        //CSCInvalidResInfoException e;
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }
    // The Vforce DAC only has 16 physical DPS elements
    chanNum = getPhysicalMasterChan(chanNum); 
    
    m_pDPS16CardImpArrayPtr[brdIdx]->getVForce(chanNum, vForce);

}
   

//##ModelId=3FB58BD10073
void CSCDPS16Type::getIClamp (csc::SignalID sigID, double &iClamp)
    
{
    int brdIdx;
    csc::Channel chanNum;
    bool status;
    
    status = getFirstSiteChanBySig(sigID, brdIdx, chanNum);
    if (status == false) {
        CSCErrorServicesInvalidResInfoException e("DPS16Type::getIClamp()");
        //CSCInvalidResInfoException e;
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }
    
    // The ILimit DAC only has 16 physical DPS elements
    chanNum = getPhysicalMasterChan(chanNum); 

    m_pDPS16CardImpArrayPtr[brdIdx]->getIClamp(chanNum, iClamp);

}


//##ModelId=3FB58BD10380
void CSCDPS16Type::getIRange (csc::SignalID sigID, double &iRange)
    
{
    int brdIdx;
    csc::Channel chanNum;
    bool status;

    status = getFirstSiteChanBySig(sigID, brdIdx, chanNum);
    if (status == false) {
        CSCErrorServicesInvalidResInfoException e("DPS16Type::getIRange()");
        //CSCInvalidResInfoException e;
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }

    m_pDPS16CardImpArrayPtr[brdIdx]->getIRange(chanNum, iRange);
}

//##ModelId=3FB58BD202AF
void CSCDPS16Type::getMeasSource (csc::SignalID sigID, dps16::MeasSource &measSrc)
{
    int brdIdx;
    csc::Channel chanNum;
    bool status;
    csc::UINT32 msrSrc;

    status = getFirstSiteChanBySig(sigID, brdIdx, chanNum);
    if (status == false) {
        CSCErrorServicesInvalidResInfoException e("DPS16Type::getIRange()");
        //CSCInvalidResInfoException e;
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }
    m_pDPS16CardImpArrayPtr[brdIdx]->getMeasSource(chanNum, msrSrc);
    measSrc = static_cast<dps16::MeasSource>( msrSrc );
}

//##ModelId=3FB58BD301DE
void CSCDPS16Type::getMeasFilter (csc::SignalID sigID, double &measFilter)
{
    int brdIdx;
    csc::Channel chanNum;
    bool status;
    csc::UINT32 hex;

    status = getFirstSiteChanBySig(sigID, brdIdx, chanNum);
    if (status == false) {
        CSCErrorServicesInvalidResInfoException e("DPS16Type::getIRange()");
        //CSCInvalidResInfoException e;
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }
    m_pDPS16CardImpArrayPtr[brdIdx]->getMeasFilter(chanNum, hex);
    
    switch (hex) {
    case NoFilterHex:
        measFilter = NoFilterTime;
        break;
    case FastFilterHex:
        measFilter = dps16::FastFilterTime;
        break;
    case MedFilterHex:
        measFilter = dps16::MedFilterTime;
        break;
    case SlowFilterHex:
        measFilter = dps16::SlowFilterTime;
        break;
    default:
        CSCErrorHardwareFailureException e("DPS16Type::getMeasFilter()");
        //CSCErrorHardwareFailureException e;
        e.setFormattedMessage(e.getFormat(), "calling getMeasFilter()" );
        THROW_FORMAT(e);   
    }
}

//##ModelId=3FB58BD40118
void CSCDPS16Type::getMeasParam (
				 csc::SignalID sigID,
				 csc::UINT32 location,
				 double &delay,
				 double &sampleInterval,
				 csc::UINT32 &numOfSamples)
{
    int brdIdx;
    csc::Channel chanNum;
    bool status;
    csc::UINT32 delayHex;
    csc::UINT32 sampleRateHex;
    
    status = getFirstSiteChanBySig(sigID, brdIdx, chanNum);
    if (status == false) {
        CSCErrorServicesInvalidResInfoException e("DPS16Type::getMeasParam()");
        //CSCInvalidResInfoException e;
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }
    m_pDPS16CardImpArrayPtr[brdIdx]->getMeasParam(location, delayHex, sampleRateHex, 
                                                  numOfSamples);

#if defined DPSDEBUG
    std::cout << "get ADC delay hex = " << std::hex << delayHex << std::dec << std::endl;
    std::cout << "get ADC rate hex = " << std::hex << sampleRateHex << std::dec << std::endl;
#endif

    delay = (static_cast<double>(delayHex * intADCDelayRes)) / intADCDelay;

    sampleInterval = (static_cast<double> (sampleRateHex * intADCSampleIntervalRes)) / intADCSampleInterval;

}


//##ModelId=3FB58E60000B
void CSCDPS16Type::readADCDataViaRAM(csc::UINT32 slot, std::vector<double>& data)
{
    // The caller needs to free the data
    if (m_pDPS16CardImpArrayPtr[slot]) {
        m_pDPS16CardImpArrayPtr[slot]->readADCDataViaRAM(data);
    }
}


void CSCDPS16Type::loadHardwareCalDAC(csc::UINT32 slot)
{
    // The caller needs to free the data
    if (m_pDPS16CardImpArrayPtr[slot]) {
        m_pDPS16CardImpArrayPtr[slot]->loadHardwareCalDAC();
    }
}


void CSCDPS16Type::waitForSequencer(csc::UINT32 slot)
{
    // The caller needs to free the data
    if (m_pDPS16CardImpArrayPtr[slot]) {
        m_pDPS16CardImpArrayPtr[slot]->waitForSequencer();
    }
}

void CSCDPS16Type::extractSequencerCmdModifiers ( const dps16::SeqCommands& seqCommands,
						 size_t& cmdIndex,
						 unsigned int& operandModifier )
{
    for ( ; cmdIndex < (seqCommands.size ( ) - 1); ++cmdIndex ) {
	const std::string& cmdName = seqCommands.key( cmdIndex + 1);

	SeqCmdMap::iterator cmdItor = m_seqCmds.find ( cmdName );
	if ( cmdItor == m_seqCmds.end ( ) )  break;

	Dps16SeqCmd& dps16Cmd = *(cmdItor->second);
	if ( dps16Cmd.isCmdCommmandModifier ( ) == false ) break;

	unsigned int modfier = dps16Cmd.modifierValue ( );
	operandModifier |= modfier;
    }

    operandModifier &= dpsSeqOperandModeMask;
}


void CSCDPS16Type::intDefaultSeqCmdArguments ( std::map<std::string,
					      double>& cmdArgMap )
{
    // bit 10 = 1 accumulate mode , 
    // bit 8 = 1 bus mastering,, bit 9 = 1 no bus mastering,
    // bit 5 = 0 wait for adc to complete
    // bit 4 = 1 start adc conversion
    int adcCtrl = 0x410; 
    cmdArgMap[AdcCtrl]      = adcCtrl;
    cmdArgMap[Loc]          = 0;
    cmdArgMap[ VRange ]     = 6.0;
    cmdArgMap[ ClampRange ] = 2.0;
}

int CSCDPS16Type::loadTheSeqCmdMemory ( csc::SignalID sigID,
					const dps16::SeqCommands& seqCommands )
{
    std::map<std::string, double> cmdArgumentsMap;

    // set up default parameters 
    intDefaultSeqCmdArguments ( cmdArgumentsMap );

    m_dpsCmdToSeqMemFlag = dps16::dpsCmdToSeqMem;

    int numberOfCommands = 0;


    for ( size_t cmdIndex = 0 ; cmdIndex < seqCommands.size ( ); ++cmdIndex ) {

	const std::string& cmdName = seqCommands.key( cmdIndex );
	double argument            = seqCommands.value( cmdIndex );

	SeqCmdMap::iterator cmdItor = m_seqCmds.find ( cmdName );

	if ( cmdItor == m_seqCmds.end ( ) ) {
	    std::ostringstream strStream;
	    strStream << "CSCDPS16Type::loadSeqCommand() - " << std::endl
		      << std::setw(4) << cmdName 
		      << " : is not a valid seq command " << std::endl; 
	    CSCException e(strStream.str ( ));
	    THROW_FORMAT(e);   
	}
	
	Dps16SeqCmd* dps16Cmd = cmdItor->second;

	if ( dps16Cmd->isCmdCommandArgument (  ) ) {
	    cmdArgumentsMap[ cmdName ] = argument;
	    continue;
	} else if ( dps16Cmd->isCmdCommmandModifier ( ) ) {
	    cmdItor = m_seqCmds.find ( NoOp );
	    dps16Cmd = cmdItor->second;
	    argument = 1e-6;
	    cmdIndex--;
	}

	// now see if there are any command modifiers like halt
	m_dpsOperandModifier = 0x0;
	extractSequencerCmdModifiers ( seqCommands, cmdIndex, m_dpsOperandModifier );

	cmdArgumentsMap[ ThisSeqCmdArgument ] = argument;
	(*dps16Cmd)( sigID, cmdArgumentsMap );

	numberOfCommands++;
    }

    m_dpsCmdToSeqMemFlag = 0x0;
    m_dpsOperandModifier = 0x0;

    return numberOfCommands;
}

void CSCDPS16Type::startLoadingSeqCmdMemory ( csc::SignalID sigID )
{
   std::vector<int> brdIndexList;
    getBrdIndexListBySigId( sigID, brdIndexList);

    std::vector<int>::iterator itor;
    for ( itor = brdIndexList.begin(); itor != brdIndexList.end(); ++itor) {  
        m_pDPS16CardImpArrayPtr[*itor]->startOfLoadSeqCommand ( m_freeCmdHandle + 1 );
    }
}

void CSCDPS16Type::finishLoadingSeqCmdMemory ( csc::SignalID sigID,
					      int numberOfCommands )
{
   std::vector<int> brdIndexList;
    getBrdIndexListBySigId( sigID, brdIndexList);

    std::vector<int>::iterator itor;
    for ( itor = brdIndexList.begin(); itor != brdIndexList.end(); ++itor) {  
        m_pDPS16CardImpArrayPtr[*itor]->endOfLoadSeqCommand ( m_freeCmdHandle + 1,
							      numberOfCommands );
    }
}


int CSCDPS16Type::loadSeqCommand ( csc::SignalID sigID,
				   const dps16::SeqCommands& seqCommands )
{
    try {
	// inform all the dps card drivers that we are starting to load
	// the se`quencer memory
	startLoadingSeqCmdMemory ( sigID );

	int numberOfCommands = loadTheSeqCmdMemory ( sigID, seqCommands );

	// inform all the dps card drivers that we are done loading
	// the sequencer memory
	finishLoadingSeqCmdMemory ( sigID, numberOfCommands );
    } catch ( CSCException& e ) {
	m_dpsCmdToSeqMemFlag = 0x0;
	m_dpsOperandModifier = 0x0;
	throw ( e );
    }

    m_dpsCmdToSeqMemFlag = 0x0;
    m_dpsOperandModifier = 0x0;

    return ++m_freeCmdHandle;
}

void CSCDPS16Type::getSeqCommandMem ( csc::SignalID sigID,
				      int cmdHandle,
				      std::vector<csc::UINT32>& addressVec,
				      std::vector<csc::UINT32>& opcodeVec,
				      std::vector<csc::UINT32>& argumentVec )
    
{
    int brdIdx;
    csc::Channel chanNum;
    bool status = getFirstSiteChanBySig(sigID, brdIdx, chanNum);

    if (status == false) {
        CSCErrorServicesInvalidResInfoException e("DPS16Type::getSeqCommandMem()");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }

    m_pDPS16CardImpArrayPtr[brdIdx]->getSeqCommandMem( cmdHandle,
						       addressVec, opcodeVec,
						       argumentVec);
}


void CSCDPS16Type::cmdOpcodeToNimonic ( const std::vector<csc::UINT32>& opcodeVec,
					std::vector<std::string>& strOpcodeVec )

{
    std::vector<csc::UINT32>::const_iterator itor = opcodeVec.begin ( );
    for ( ; itor != opcodeVec.end ( ); ++itor ) {
	unsigned int opcode = *itor & 0x7F;
	std::map<unsigned int, std::string>::iterator mapItor;
	if ( (mapItor = m_SeqCommandOpcodeMap.find ( opcode )) != m_SeqCommandOpcodeMap.end ( ) ) {
	    strOpcodeVec.push_back ( mapItor->second );
	} else {
	    strOpcodeVec.push_back ( "UnKnown ****" );
	}
    }
}

void CSCDPS16Type::execSeqCommand ( csc::SignalID sigID,
				    int cmdHandle )
    
{
    if ( cmdHandle < 0 || cmdHandle > m_freeCmdHandle ) {
        CSCErrorDPS16UndefinedCmdHandleException e("DPS16CardImp::execSeqCommand() - undefined command handle");
        e.setFormattedMessage(e.getFormat(), cmdHandle);
        THROW_FORMAT(e);   
    }

    std::vector<int> brdIndexList;
    getBrdIndexListBySigId( sigID, brdIndexList);

    std::vector<int>::iterator itor;
    for ( itor = brdIndexList.begin(); itor != brdIndexList.end(); ++itor) {  
        m_pDPS16CardImpArrayPtr[*itor]->execSeqCommand( cmdHandle );
    }
}


//##ModelId=4091A7C0013F
bool CSCDPS16Type::getOverCurrentLatchStatus(csc::SignalID sigID, csc::Site siteNum)
{
    csc::Slot slot;
    CSCRM_ResourceInfo *pResInfo;
    std::vector<CSCRM_ResChannelPair*>* pPairList;
    csc::Channel chan;
    std::vector<csc::Channel> phyChanList;

    // The signalID is an elemental signal ID
    // Get the corresponding resources associated with specified signal ID and site
    pPairList = m_pRsMap->getResChannel(sigID, siteNum);
    
    pResInfo = m_pRsMap->getResourceInfoByID((*pPairList)[0]->getResource());
    
    chan = (*pPairList)[0]->getChannel();
    slot = pResInfo->getSlot();

    csc::Channel masterChan = getPhysicalMasterChan(chan);

    bool result = m_pDPS16CardImpArrayPtr[slot]->getOverCurrentSrcLatchStatus(masterChan);

    return result;

}

//##ModelId=3FB58E650243
void CSCDPS16Type::getOverCurrentSrcLatchViaReg(csc::UINT32 slot, csc::UINT32 &data)
{
    m_pDPS16CardImpArrayPtr[slot]->getOverCurrentSrcLatchViaReg(data);
}


//##ModelId=3FDE0D4D031D
dps16::dpsGangMode CSCDPS16Type::DPSGangMode(csc::SignalID sigID)
{

    std::vector<CSCRM_ResChannelPair*>* pPairList;
    csc::Channel chanNum = 0;
    
    // It is to get the first channel number of the first
    // qualified site by given a signalID
    std::vector<csc::Site> *qualifiedSites;
    csc::Site siteNum;

    // get list of qualify site from RsMap.  
    qualifiedSites = m_pRsMap->getQualifiedSites();

    // get the first qualified site
    if (qualifiedSites->size() == 0) {
        CSCErrorServicesInvalidResInfoException e("DPS16Type::DPSGangMode()");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    } else {
        siteNum = (*qualifiedSites)[0];
    }

    // Get Resource and channel pair list.
    pPairList = m_pRsMap->getResChannel(sigID, siteNum);
    if (pPairList) {
        // Get first channel of the pair, because all channels
        // should be the same mode
        chanNum = ((*pPairList)[0]->getChannel());
    }

    return m_gangModeTable[chanNum];
}


//##ModelId=3FB2C4ED0127
void CSCDPS16Type::getBrdList( std::vector<csc::UINT32> &brdLst )
    
{
    csc::Slot    slot    = 0;

    std::vector<int>::iterator index;
    if (!brdLst.empty()) {
        brdLst.clear();
    }
    for( index = m_vecAllCardIndex.begin(); index !=m_vecAllCardIndex.end();
	 ++index ){
        slot = *index;
        brdLst.push_back(slot);
    }
}

CSCDPS16CardImp* CSCDPS16Type::getDps16CardImp(csc::SignalID sigID )
    
{
    int brdIdx;
    csc::Channel chanNum;
    bool status = getFirstSiteChanBySig(sigID, brdIdx, chanNum);

    if (status == false) {
        CSCErrorServicesInvalidResInfoException e("DPS16Type::getDps16CarImp()");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }

    return m_pDPS16CardImpArrayPtr[brdIdx];
}


void CSCDPS16Type::getBrdIndexListBySigId( csc::SignalID sigID, 
					   std::vector<int>& brdIndexList )
{
    csc::Slot slot;

    std::vector<csc::UINT32>::iterator brdItr;
    std::vector<csc::UINT32> brdList;
    
    getBrdListBySigID( sigID, brdList );

    for ( brdItr = brdList.begin(); brdItr != brdList.end() ; ++brdItr ) {  
	brdIndexList.push_back(*brdItr);
    }
}


//##ModelId=3FDE0D5003A4
void CSCDPS16Type::getBrdListBySigID (csc::SignalID sigID,
				      std::vector<csc::UINT32> &brdLst )
{
    csc::Slot    slot    = 0;
    std::vector<csc::ResID> resIDList;
    std::vector<csc::ResID>::iterator resNum;
    CSCRM_ResourceInfo *pResInfo;

    if (!brdLst.empty()) {
        brdLst.clear();
    }
    // Get list of resources associated with specified signal ID for 
    // all of qualified sites.
    m_pRsMap->getResources(sigID, true, resIDList);
    for(resNum = resIDList.begin(); resNum != resIDList.end(); ++resNum){
        pResInfo = m_pRsMap->getResourceInfoByID(*resNum);
        slot = pResInfo->getSlot();
        brdLst.push_back(slot);
    }

    if (!resIDList.empty()) {
        resIDList.clear();
    }

}


//##ModelId=3FDE0D4F01E0
void CSCDPS16Type::initGangModeTable()
{
    int i;
    // channel 0 to 15 is single mode
    for (i=0; i<=15; i++) {
        m_gangModeTable[i] = dps16::singleMode;
    }
    for (i=16; i<=23; i++) {
        m_gangModeTable[i] = dps16::dualMode;
    }
    for (i=24; i<=27; i++) {
        m_gangModeTable[i] = dps16::quadMode;
    }
    for (i=28; i<=29; i++) {
        m_gangModeTable[i] = dps16::octalMode;
    }
}


//##ModelId=3FDE0D4D01B5
void CSCDPS16Type::getPhysicalChan(
    csc::Channel chanNum, std::vector<csc::Channel>& chanList)
{
   if (!chanList.empty()) {
       chanList.clear();
   }
   if (chanNum < 16) {
       chanList.push_back(chanNum);
   } else if (chanNum < 24) {
       chanList.push_back((chanNum - 16) * 2);
       chanList.push_back((chanNum - 16) * 2 + 1);
   } else if (chanNum < 28) {
       chanList.push_back((chanNum - 24) * 4);
       chanList.push_back((chanNum - 24) * 4 + 1);
       chanList.push_back((chanNum - 24) * 4 + 2);
       chanList.push_back((chanNum - 24) * 4 + 3);
   } else {
       chanList.push_back((chanNum - 28) * 8);
       chanList.push_back((chanNum - 28) * 8 + 1);
       chanList.push_back((chanNum - 28) * 8 + 2);
       chanList.push_back((chanNum - 28) * 8 + 3);
       chanList.push_back((chanNum - 28) * 8 + 4);
       chanList.push_back((chanNum - 28) * 8 + 5);
       chanList.push_back((chanNum - 28) * 8 + 6);
       chanList.push_back((chanNum - 28) * 8 + 7);
   }
}

//##ModelId=4035690E0353
csc::Channel CSCDPS16Type::getPhysicalMasterChan(
    csc::Channel chanNum)
{
   if (chanNum < 16) {
       return chanNum;
   } else if (chanNum < 24) {
       return ((chanNum - 16) * 2);
   } else if (chanNum < 28) {
       return ((chanNum - 24) * 4);
   } else {
       return ((chanNum - 28) * 8);
   }
}

//##ModelId=411BF25F0009
bool CSCDPS16Type::chooseMaster() 
{
    return false;
}

void CSCDPS16Type::loadOpCodeMap ( )
{
    if ( m_SeqCommandOpcodeMap.size ( ) == 0 ) {
	m_SeqCommandOpcodeMap[ dpsOnOpcode ] = "On" ;
	m_SeqCommandOpcodeMap[ dpsIRangeOpcode ] = "IRange" ;
	m_SeqCommandOpcodeMap[ dpsFilterSelectOpcode ] = "FilterSelect" ;
	m_SeqCommandOpcodeMap[ dpsMeasureSourceOpcode ] = "MeasureSource" ;
	m_SeqCommandOpcodeMap[ dpsSetVoltageOpcode ] = "SetVoltage" ;
	m_SeqCommandOpcodeMap[ dpsSetILimitOpcode ] = "SetILimit" ;
	m_SeqCommandOpcodeMap[ dpsSetADCDelayOpcode ] = "SetADCDelay" ;
	m_SeqCommandOpcodeMap[ dpsSetADCRateOpcode ] = "SetADCRate" ;
	m_SeqCommandOpcodeMap[ dpsSetADCCountOpcode ] = "SetADCCount" ;
	m_SeqCommandOpcodeMap[ dpsSelTrigSourceOpcode ] = "SelTrigSource" ;
	m_SeqCommandOpcodeMap[ dpsSelTrigOutputOpcode ] = "SelTrigOutput" ;
	m_SeqCommandOpcodeMap[ dpsCmdSeqWrPterOpcode ] = "CmdSeqWrPter" ;
	m_SeqCommandOpcodeMap[ dpsCmdSeqReadPterOpcode ] = "CmdSeqReadPter" ;
	m_SeqCommandOpcodeMap[ dpsWrConfigOpcode ] = "WrConfig" ;
	m_SeqCommandOpcodeMap[ dpsWaitOpcode ] = "Wait" ;
	m_SeqCommandOpcodeMap[ dpsCalControlOpcode ] = "CalControl" ;
	m_SeqCommandOpcodeMap[ dpsCalDACTableWriteOpcode ] = "CalDACTableWrite" ;
	m_SeqCommandOpcodeMap[ dpsCalHiCurrentOpcode ] = "CalHiCurrent" ;
	m_SeqCommandOpcodeMap[ dpsCalLoCurrentOpcode ] = "CalLoCurrent" ;
	m_SeqCommandOpcodeMap[ dpsMiscOpcode ] = "Misc" ;
	m_SeqCommandOpcodeMap[ dpsADCConvertOpcode ] = "ADCConvert" ;
	m_SeqCommandOpcodeMap[ dpsRunCmdSeqOpcode ] = "RunCmdSeq" ;
	m_SeqCommandOpcodeMap[ dpsSrcFlagOpcode ] = "SrcFlag" ;
	m_SeqCommandOpcodeMap[ dpsSinkFlagOpcode ] = "SinkFlag" ;
	m_SeqCommandOpcodeMap[ dpsSrcAndSinkFlagOpcode ] = "SrcAndSinkFlag" ;
	m_SeqCommandOpcodeMap[ dpsSrcLatchOpcode ] = "SrcLatch" ;
	m_SeqCommandOpcodeMap[ dpsSinkLatchOpcode ] = "SinkLatch" ;
	m_SeqCommandOpcodeMap[ dpsSrcAndSinkLatchOpcode ] = "SrcAndSinkLatch" ;
	m_SeqCommandOpcodeMap[ dpsSetSlewRateOpcode ] = "SetSlewRate" ;
	m_SeqCommandOpcodeMap[ dpsIddqIRangeOpcode ] = "IddqIRange" ;
	m_SeqCommandOpcodeMap[ dpsIddqConvertOpcode ] = "IddqConvert" ;
	m_SeqCommandOpcodeMap[ dpsWaitForTriggerOpCode ] = "WaitForTrigger";
	m_SeqCommandOpcodeMap[ dpsSendTriggerOpcode ] = "SendTrigger";
	m_SeqCommandOpcodeMap[ dpsNoOpOpcode ]  = "NoOp";
	m_SeqCommandOpcodeMap[ dpsSetSiteOpcode ] = "SetSite" ;
	m_SeqCommandOpcodeMap[ dpsWriteStaticMemOpcode ] = "WriteStaticMem";
	m_SeqCommandOpcodeMap[ dpsWriteEEMemOpcode ] = "WriteEEMem";
	m_SeqCommandOpcodeMap[ dpsSetTempDetectors ] = "dpsSetTempDetectors";

    }
}



void CSCDPS16Type::setMeasMode(csc::SignalID sigID, CSCMeasMode mode) 
{
    switch (mode) {
    case MEAS_CURRENT:
        setMeasSource(sigID, I_MEAS);
        break;
    case MEAS_VOLTAGE:
        setMeasSource(sigID, V_MEAS_8V);
        break;
    default:
        CSCErrorInvalidDPS16MeasModeException e("DPS16Type::setMeasMode() - invalid measure mode");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);                   
    }                                      
}

// This func is to support user API which only returns either
// MEAS_VOLTAGE or MEAS_CURRENT
// For Diags/Cal, it should use getMeasSource() instead
// getMeasSource() is not exposed to the user APIs
void CSCDPS16Type::getMeasMode(csc::SignalID sigID, CSCMeasMode &mode) 
{
    dps16::MeasSource measSrc;
    getMeasSource(sigID, measSrc);
    if (measSrc == I_MEAS) {
        mode = MEAS_CURRENT;
    } else {
        mode = MEAS_VOLTAGE;
    }
}

void CSCDPS16Type::setMeasVRange(csc::SignalID sigID, double range)
{
   double delta = DPS16_DATA_TOLERANCE;

   if ((range < (dps16::measVRange_8V + delta)) && 
       (range > (dps16::measVRange_8V - delta)))  {
       setMeasSource(sigID, V_MEAS_8V);
   } else if ((range < (dps16::measVRange_4V + delta)) && 
            (range > (dps16::measVRange_4V - delta)))  {
       setMeasSource(sigID, V_MEAS_4V);
   } else {
       CSCErrorInvalidRangeException e("DPS16Type::setMeasVRange() - out of range");
       e.setFormattedMessage(e.getFormat(), "measure voltage range for DPS16",
                             "8V or 4V");
       THROW_FORMAT(e);   
   }                                      
}


// This func is to support user API which only returns either 8V or 4V range
// The default is 8V
// For Diags/Cal, it should use getMeasSource() instead
double CSCDPS16Type::getMeasVRange(csc::SignalID sigID)
{
    dps16::MeasSource measSrc;
    getMeasSource(sigID, measSrc);
    if (measSrc == V_MEAS_4V) {
        return 4.0;
    } else {
        return 8.0;
    }               
}

//##################################################################################

void CSCDPS16Type::sendMessage(int slot, int opcode, int group, const csc::UINT32 *operand, csc::UINT32 numData)
{
   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
   Core::Register &reg(hwc.getRegister());

   Core::InstrumentInfo const *instInfo(CSCTHConfigMap::getInstance()->getSlotConfig(slot).get_m_instInfoPtr());
   Core::RegisterBus &dmdBus(instInfo->getInstr().getBus().getRegisterBus("DmdBus"));

   csc::UINT   addr = 0x2000; // DPS message interface address.
   csc::UINT16 msgLength = 2 + numData;

   csc::UINT32 msgCommand = (msgLength << 16) | (opcode & 0xff);
   // msgCommand |= (((notifyOnCompletion & 1) << 9) | ((CRC & 1) << 8));
   csc::UINT32 signalID   = (m_instrumentType << 24) | group;

   reg.setRegisterBus( dmdBus );
   reg.write(addr, msgCommand);
   reg.write(addr, signalID);
   for(csc::UINT32 cnt = 0; cnt < numData; cnt++) {
	   csc::UINT32 writeData = operand[cnt];
	   reg.write(addr, writeData);
   }
}

void CSCDPS16Type::groupMessage(int opcode, int signalID, const csc::UINT32 *operand, csc::UINT32 numData)
{
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	csc::UINT   addr = 0x2000; // DPS message interface address.
	csc::UINT16 msgLength = 2 + numData;

	csc::UINT32 msgCommand = (msgLength << 16) | (opcode & 0xff);
	// msgCommand |= (((notifyOnCompletion & 1) << 9) | ((CRC & 1) << 8));

    for(int i(0); i < m_dpsBusTbl.size(); ++i) {
		Core::RegisterBus &dmdBus(*m_dpsBusTbl[i]);

		reg.setRegisterBus( dmdBus );
		reg.write(addr, msgCommand);
		reg.write(addr, signalID);
		for(csc::UINT32 cnt = 0; cnt < numData; cnt++) {
			csc::UINT32 writeData = operand[cnt];
            reg.write(addr, writeData);
		}
	}
}
