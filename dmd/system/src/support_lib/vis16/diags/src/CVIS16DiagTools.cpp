/*******************************************************************************
 *             Copyright(C) 2005-2018 Credence Systems Corporation             *
 *******************************************************************************/

/*
 * FILE   CVIS16DiagTools.cpp
 *
 * ABSTRACT
 *
 *     This file contains a base class for all VIS16 diags and calls.
 *     It extends CTaskBase with some VIS16 specific stuff.
 *
 * REVISION HISTORY
 *-------------------------------------------------------------------------------
 * Aug 16, 2005 Raimund Baltin       -  Created
 * Apr 23, 2018 Eric Lau             -  Updated for VI1x support
 *-------------------------------------------------------------------------------
 * INCLUDES
 */

#include <cmath>
#include <cfloat>
#include "CVIS16DiagTools.h"
#include "system/include/hpmeter/CSCHP34401AMeter.h"
#include <CSCRM_ResMap.h>                    //    CSCRM_ResMap class
#include <map>                               //    STL map class
#include <vector>                            //    STL vector class
#include <CSCRM_ServicesResMapInterfaceImpl.h> //   CSCRM_ServicesResMapIn
#include <CInstrumentManager.h>              //    CSCInstrumentManager cl
#include <set>
#include <errno.h>
#include <sys/types.h>
#include <sys/wait.h>
#include "UtilImpl.h"
#include <string>

#include "XDB/Phoenix/derived/registers/PHX_VI1.h"
#include "XDB/Phoenix/derived/registers/PHX_DADAPTER.h"
#include "PhxUtils.h"
#include "dev/PinSupport.h"

#include "TestIDRegistry.h"
//#include "DMDSetDcvDlog.h"
#include "DcvDlogControl.h"
#include "testerbus/manager/TesterBusIf.h"

#define DPIN128CHANNEL_COUNT    128     /* Number of channels=128  */
#define DPS16CHANNEL_COUNT       30     /* Number of logical channels = 30  */
#define DPIN96CHANNEL_COUNT      96     /* Number of chnnaels= 96  */
#define VIS16CHANNEL_COUNT       24     /* Number of logical channels = 24  */
#define SITE                    0       /* The only site=0 */

using namespace csc;
using namespace std;
using namespace vis16;
using namespace CSC::DMD;
using namespace DCV;
using namespace LTXC::PHX_DADAPTER::SEG1::CPID;

CSCVis16TaskBase::CSCVis16TaskBase(): m_inst(0), m_channel(0), m_slot(-1), m_signal(0), m_readSampleRam(false), m_vm(0),
   m_testerMode(csc::keOffline),m_breakLevel(0), m_noStoreCal(false), m_args(0), m_curTestID(0)
{
	int intParam = 0, intParam2=0;

	m_dLog = new DCV::GenericDlog();

	intParam=0;
	m_breakLevel = 0;
	// This parameter is used to break in the diag.
	//it is the diamond way to break in certain locations in the diags.
	if(DiagSupportLib::GetCharParameter("BREAK", intParam)){
		m_breakLevel = intParam;
	}
	intParam2=0;
	m_noStoreCal = false;

	//This parameter will force the calibration not to store, the test will only recheck the calibration.
	if(DiagSupportLib::GetCharParameter("NO_STORE_CAL", intParam2)){
		if (intParam2==0)
			m_noStoreCal = false;
		else
			m_noStoreCal = true;
	}
}

CSCVis16TaskBase::~CSCVis16TaskBase()
{
	delete m_dLog;
	delete m_vm;
	m_vm = 0;
}

csc::SignalID CSCVis16TaskBase::channelToSignal(csc::UINT32 channel)
{
   const csc::SignalID ch[] = { (keInstrumentType_VIS16 << 24) | 0x00,
                           (keInstrumentType_VIS16 << 24) | 0x01,
                           (keInstrumentType_VIS16 << 24) | 0x02,
                           (keInstrumentType_VIS16 << 24) | 0x03,
                           (keInstrumentType_VIS16 << 24) | 0x04,
                           (keInstrumentType_VIS16 << 24) | 0x05,
                           (keInstrumentType_VIS16 << 24) | 0x06,
                           (keInstrumentType_VIS16 << 24) | 0x07,
                           (keInstrumentType_VIS16 << 24) | 0x08,
                           (keInstrumentType_VIS16 << 24) | 0x09,
                           (keInstrumentType_VIS16 << 24) | 0x0a,
                           (keInstrumentType_VIS16 << 24) | 0x0b,
                           (keInstrumentType_VIS16 << 24) | 0x0c,
                           (keInstrumentType_VIS16 << 24) | 0x0d,
                           (keInstrumentType_VIS16 << 24) | 0x0e,
                           (keInstrumentType_VIS16 << 24) | 0x0f,
                           (keInstrumentType_VIS16 << 24) | 0x10,
                           (keInstrumentType_VIS16 << 24) | 0x11,
                           (keInstrumentType_VIS16 << 24) | 0x12,
                           (keInstrumentType_VIS16 << 24) | 0x13,
                           (keInstrumentType_VIS16 << 24) | 0x14,
                           (keInstrumentType_VIS16 << 24) | 0x15,
                           (keInstrumentType_VIS16 << 24) | 0x16,
                           (keInstrumentType_VIS16 << 24) | 0x17,
                           (keInstrumentType_VIS16 << 24) | 0x18,
                           (keInstrumentType_VIS16 << 24) | 0x19,
                           (keInstrumentType_VIS16 << 24) | 0x1a,
                           (keInstrumentType_VIS16 << 24) | 0x1b,
                           (keInstrumentType_VIS16 << 24) | 0x1c,
                           (keInstrumentType_VIS16 << 24) | 0x1d,
                           (keInstrumentType_VIS16 << 24) | 0x1e,
                           (keInstrumentType_VIS16 << 24) | 0x1f,
                           (keInstrumentType_VIS16 << 24) | 0x20,
                           (keInstrumentType_VIS16 << 24) | 0x21};
   if(channel < 33) {
      return ch[channel];
   } else {
      return ch[33];
   }
}

/**************************************************************
 *
 *
 */
int CSCVis16TaskBase::getNumberOfVis16Instruments ( )
{
  int numOfVis16Inst = 0;

  CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
  CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
  for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
    if (itr->second.get_m_instrumentType() == csc::keInstrumentType_VIS16)
      ++numOfVis16Inst;
  }
  return numOfVis16Inst;
}

bool CSCVis16TaskBase::isVi1x()
{
  using namespace LTXC;
  using namespace UTL;

  bool isVi1x = false;
  ostringstream buff;
  buff << "Slot" << slot() << "Pins";
  PinML viPinsBySlot(buff.str().c_str());
  if (!viPinsBySlot.Valid()) {
    cout << "viPinsBySlot NOT valid." << endl;
    return false;
  }

  Core::Resource vi1Rsrc("VI1");
  utl_IPinML iPins = UTL_GetInternalPinML(viPinsBySlot);
  Core::Resource slotRsrc(iPins.GetFilteredTesterBusResource());
  if (slotRsrc.hasIntersect(vi1Rsrc)) {
    isVi1x = true;
  }

  return isVi1x;
}

void CSCVis16TaskBase::log(const std::string& str, LogLevel l)
{
	//TODO: Remove ReportMsrmntResult after
   //int Ret = 0;

   m_dLog->DLogTestMessage( 1, str.c_str() );
   if (getLogLevel(l) != keDCLOG_ALL){
    //Ret = ReportMsrmntResult((getLogLevel(l) == keDCLOG_PASS) ? keTR_PASSED : keTR_FAILED);
	}
   newMsg();
}

void CSCVis16TaskBase::trace(const std::string& s, TraceLevel t)
{
   m_dLog->DLogTestMessage( 1, s.c_str() );
}

void CSCVis16TaskBase::traceFail( const char* message )
{
    if (isVi1x()) {
        m_dLog->DLogFailMessage( DiagSupportLib::GetSlotNumber(), m_channel+1, m_curTestID,
                                 m_currentTestName.c_str(), message );
    } else {
        m_dLog->DLogFailMessage( DiagSupportLib::GetSlotNumber(), m_channel, m_curTestID,
                                 m_currentTestName.c_str(), message );
    }
}

int CSCVis16TaskBase::getLogLevel(LogLevel l)
{
   int lOut = keDCLOG_NONE;
   if(l & LOG_PASS) {
      lOut |= keDCLOG_PASS;
   }
   if(l & LOG_FAIL) {
      lOut |= keDCLOG_FAIL;
   }
   if(l == LOG_ALL) {
         lOut = keDCLOG_ALL;
   }
   return lOut;
}

//******************************************************************************
// Enable tri-state on the trigger bus.
// The function will be used for DMD system only.
//******************************************************************************
void CSCVis16TaskBase::enableTrigTriState()
{
    CSCInstrumentManager* pIManager = CSCInstrumentManager::getIMInstance();
	pIManager->enableTrigTriState();
}

void CSCVis16TaskBase::disableTrigTriState()
{
    CSCInstrumentManager* pIManager = CSCInstrumentManager::getIMInstance();
	pIManager->disableTrigTriState();
}

void CSCVis16TaskBase::loadDiagonalResMap(int slot)
{
    csc::teInstrumentType currentInstrumentType;
    csc::UINT32 site_count  = 1; //  assumption for unit test
    csc::UINT32 module_count= 4;
    csc::UINT32 slot_count  = KMAX_SLOT; //  Max of Slot

    int numOfVis16Inst = getNumberOfVis16Instruments ( );

    CSCRM_ServicesResMapInterfaceImpl* pResMap = CSCRM_ServicesResMapInterfaceImpl::getInterface();
    pResMap->init( numOfVis16Inst, site_count, module_count, slot_count);

    bool bVIS16SetFlag            = false;

    csc::UINT32 brdNum            =0;
    CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
    CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
    for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
        CSCTHConfigMap::SlotConfigMap const &entry(itr->second);
        csc::UINT32 resource_ID = 0;
        csc::InstrumentTypeID instrumentType_ID = createInstrumentTypeID(entry.get_m_instrumentType(), 0);
        csc::UINT32 res_slot = entry.get_m_slot();

        csc::UINT32 temp32Buff = 0;
        UINT32 uiChannel       = 0;
        UINT32 uiSignalID      = 0;
        UINT32 uiSigPos        = 0;
        resource_ID = (instrumentType_ID & 0xFFFF) << 16;

        currentInstrumentType = getInstrumentType( instrumentType_ID );

	if ( currentInstrumentType == csc::keInstrumentType_VIS16 ) {

            // translate slot, and board numbers to a resource ID using the following bits:
            // slot (8..15), and board (0..7)
	    temp32Buff  = (res_slot & 0xFF ) << 8;
	    resource_ID = resource_ID | temp32Buff;
	    temp32Buff  = brdNum  & 0xFF;
	    resource_ID = resource_ID | brdNum;

	    ++brdNum;

            if( bVIS16SetFlag == false ){
                  pResMap->getResMap()->addInstrumentType(getInstrumentType(instrumentType_ID), 256 ,0, VIS16CHANNEL_COUNT);
                  bVIS16SetFlag = true;
            }
            //  add resource with ID=RESOURCE_ID, Type=INSTRUMENTTYPE_ID at (RES_MODILE, RES_SLOT) location
            pResMap->getResMap()->addResource(resource_ID, getInstrumentType(instrumentType_ID), res_slot);

            if (slot == -1 || slot == (int)res_slot) {
               //  create diagonal signal map

               // DPS only allow to use the first 16 channel count
               for ( uiChannel = 0; uiChannel < 16; ++uiChannel)
               {
                     uiSignalID = (instrumentType_ID << 16) | uiChannel;
                     //pResMap->getResMap()->addSignal(uiSignalID, false, SITE, resource_ID, uiChannel);
                     pResMap->getResMap()->addSignal(uiSignalID, SIGTYPE_INOUT, SITE, resource_ID, uiChannel);
               }

               uiSigPos = 16;

               for( uiChannel = 16;uiChannel < 24;++uiChannel)
               {
                  uiSignalID = (instrumentType_ID << 16) | uiSigPos++;
                  //pResMap->getResMap()->addSignal(uiSignalID, true, SITE, resource_ID, uiChannel);
                  pResMap->getResMap()->addSignal(uiSignalID, SIGTYPE_INOUT, SITE, resource_ID, uiChannel);
               }

               for( uiChannel = 0;uiChannel < 16;uiChannel+=2)
               {
                  uiSignalID = (instrumentType_ID << 16) | uiSigPos++;
                  pResMap->getResMap()->addSignal(uiSignalID, SIGTYPE_INOUT, SITE, resource_ID, uiChannel);
                  pResMap->getResMap()->addSignal(uiSignalID, SIGTYPE_INOUT, SITE, resource_ID, uiChannel+1);
                  //pResMap->getResMap()->addSignal(uiSignalID, true, SITE, resource_ID, uiChannel);
                  //pResMap->getResMap()->addSignal(uiSignalID, true, SITE, resource_ID, uiChannel+1);
               }

               //  add ALL signal group
               uiSignalID = (instrumentType_ID << 16) | uiSigPos;
               for ( uiChannel = 0; uiChannel < 16; ++uiChannel)
               {
                  pResMap->getResMap()->addSignal(uiSignalID, SIGTYPE_INOUT, SITE, resource_ID, uiChannel);
                  //pResMap->getResMap()->addSignalGroup(uiSignalID, SITE, resource_ID, uiChannel);
               }
                uiSigPos++;
                uiSignalID = (instrumentType_ID << 16) | uiSigPos;
                std::vector<int> chList;
                //if(channel() == allChannels()) {
                //   chList = allChannelsList();
                //}	else {
                   chList = channels();
                //}
                std::vector<int>::const_iterator ch;
                for ( ch = chList.begin(); ch != chList.end(); ++ch)
                {
                   pResMap->getResMap()->addSignal(uiSignalID, SIGTYPE_INOUT, SITE, resource_ID, *ch);
				 //m_dLog->DLogTestMessage(1,"sigID=%u channel=%d",uiSignalID,*ch);
                }

	    }
	}
    }

    //  instantiate instrument manager
    CSCInstrumentManager* pIManager = CSCInstrumentManager::getIMInstance();
    //  set qualified sites
    pResMap->getResMapInterface()->setQualifiedSite(SITE, true);
    //  introduce Resource Map to Instrument Manager
    vector<UINT32> failSlotVec;
    vector<UINT32> failInstVec;
    pIManager->initResourceMap(pResMap, failSlotVec, failInstVec);
    //  generate signal/site map memory images
    pResMap->generateTables();
    pIManager->loadResource();

    // set qualified sites, only site 0 is qualified
    UINT32 siteBits[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    siteBits[0] = 0x1;

    pIManager->setQualifySite(site_count, siteBits);
}

CSCHP34401AMeter* CSCVis16TaskBase::vm()
{
   if((m_vm == 0) && (m_testerMode == csc::keOnline)) {
      m_vm = new CSCHP34401AMeter();
#if 0
      cout << ">>> CSCVis16TaskBase::vm() : created new CSCHP34401AMeter obj 0x"
        << hex << m_vm << endl;
#endif
      char strRst[100] = "Unable to read Voltmeter ID!";
      int imax = 100;
      m_vm->getMeterID(strRst,imax);
      trace(strRst, TRACE_ALL);
      m_vm->dmdInit();
   }
   return m_vm;
}

void CSCVis16TaskBase::setPass()
{
	m_result = true;

	// SPR 159125 - Dlog a pass for all channels and pseudo-channels, to clear
	// out any stale failures in the PDB.  This is okay to do for VIS16, because
	// at the user level (SMC+), the operator cannot select a subset of channels
	// on a board.  So, any proper VIS16 chk / cal / vrf run will test all
	// channels.
	const std::vector<int> chans = allChannelsList();
	std::vector<int>::const_iterator ch;
	for (ch = chans.begin(); ch != chans.end(); ++ch) {
		m_dlog->DLogPassMessage(slot(), *ch, 0, "", "");
	}
	// And, don't forget the pseudo-channels 32 and 33.  See CVIS16DiagTools.h,
	// and look at the definitions of allChannels() and selectedChannels().
	m_dlog->DLogPassMessage(slot(), allChannels(), 0, "", "");
	m_dlog->DLogPassMessage(slot(), selectedChannels(), 0, "", "");
}

void CSCVis16TaskBase::UpdateCharParams()
{
   int intParam = 0;

   //if(GetIntParameter("General Parameters/VIS16_DIAGS/READ_SAMPLE_RAM", &intParam))
   m_readSampleRam = 0;
   if(DiagSupportLib::GetTaskParameter("General Parameters/VIS16_DIAGS/READ_SAMPLE_RAM", intParam,0))
   {
       m_readSampleRam = intParam;
   }
   intParam=0;
   m_breakLevel = 0;
   //if(GetIntParameter("General Parameters/VIS16_DIAGS/BREAK", &intParam))
   if(DiagSupportLib::GetTaskParameter("General Parameters/VIS16_DIAGS/BREAK", intParam,0))
   {
       m_breakLevel = intParam;
   }

   intParam=0;
   m_noStoreCal = false;
   //if(GetIntParameter("General Parameters/VIS16_DIAGS/NO_STORE_CAL", &intParam))
   if(DiagSupportLib::GetTaskParameter("General Parameters/VIS16_DIAGS/NO_STORE_CAL", intParam,0))
   {
       m_noStoreCal = intParam;
   }
}

int CSCVis16TaskBase::runTask()
{
   //int res = 0;
   int iSlot;
		char attr_upper[256];
		char attr_upper1[256] = "";
   std::vector<int> vSlot;
///////////////////////////////////////////////////////////////////
const char* attr = DiagSupportLib::GetAttributes();  //get attribute value

  int size =0;
	while (attr[size]!='\0')
		size++;
	strncpy(attr_upper,attr,size);
	for( int i =0; i < size; i++)
	{
	  attr_upper1[i] = toupper(attr_upper[i]); // convert attribute to upper case
	}

  const static char* util="UTILITY";

  if(strstr (attr_upper1,util)) // check it attribute contains "UTILITY" word
	{
			int res2 = DiagSupportLib::GetCharParameter("CAL_DATA_DUMP_SLOT",m_slot);

  		if (res2) // if the slot is valid
			{
				vSlot.push_back(m_slot);
			}
			else
			{
				vSlot.push_back(1);  // push arbitrary slot #
			}

		//	vSlot.push_back(10) ;  // push an arbitrary slot value
	}
  else
   DiagSupportLib::GetTargetLocation(vSlot);
   if((vSlot.size() < 1))
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check"); // See diagRegistry.hxx
       m_dLog->DLogFailMessage( TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dLog->useRegistry(localRegistry);
   initTestName();
   m_dLog->DLogTestTitle( getTestName().c_str() );

   std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());

	for(unsigned int i=0; i<vSlot.size(); i++)
    {
		iSlot   = vSlot[i];
		DiagSupportLib::SetSlotNumber(iSlot);

		m_slot = iSlot;

   //int intParam = 0;
   //if(GetIntParameter("General Parameters/VIS16_DIAGS/CHANNEL", &intParam))
   //{
   //    m_channel = intParam;
  // }
  //int firstChanParam = 0, lastChanParam=15;
  /*if(DiagSupportLib::GetTaskParameter("General Parameters/VIS16_DIAGS/FIRST_CHANNEL", firstChanParam,0))
  {
  }
  if(DiagSupportLib::GetTaskParameter("General Parameters/VIS16_DIAGS/LAST_CHANNEL", lastChanParam,15))
  {
  }*/
   //  int id = -1;

		m_channels.clear();
   //int id = GetFirstSelectedChannelID();
   //Temporary Adding all channels to channels list
     //m_dLog->DLogTestMessage(1,"Processing channels list");
	 /*m_channels = channels();
	 std::vector<int>::const_iterator ch;
	 if(m_channels.size() < 1){
		 m_channels = allChannelsList();
		 m_dLog->DLogTestMessage(1,"All channels selected");
	 }else{
		 for(ch = m_channels.begin(); ch != m_channels.end(); ch++){
		 	m_dLog->DLogTestMessage(1,"Channel : %d selected",*ch);
		 }
	 }*/

   //while((id != -1) && (id < 16)) {
	  //m_dLog->DLogTestMessage(1,"Processing Channel : %d", id);
      //m_channels.push_back(id);
      //id = GetNextSelectedChannelID(id);
   //}

		if(m_channels.size() == 0) {
			setChannel(allChannels());
			m_channels = allChannelsList();
		} else {
			setChannel(33); // this channel contains all the channels from the channels list
		}

   //m_gbl = GetGuardBandLow()/100.0;
   //m_gbh = GetGuardBandHigh()/100.0;

		m_gbl = 1.0;
		m_gbh = 1.0;

   //msg("CHANNEL=") << intParam << endl;
   //trace(msg(), TRACE_ALL);
   //msg("FIRST_CHANNEL=") << m_firstChannel << "   LAST_CHANNEL=" << m_lastChannel << endl;
   //trace(msg(), TRACE_ALL);

   //msg("READ_SAMPLE_RAM=") << m_readSampleRam << endl;
   //trace(msg(), TRACE_ALL);
   //msg("BREAK=") << m_breakLevel << endl;

   //msg("GuardBandHigh=") << GetGuardBandHigh() << endl;
   //trace(msg(), TRACE_ALL);
   //msg("GuardBandLow=") << GetGuardBandLow() << endl;
   //trace(msg(), TRACE_ALL);

		CSCInstrumentManager *pIManager = 0;

		try{
			pIManager = CSCInstrumentManager::getIMInstance();
			loadDiagonalResMap(iSlot);
			pIManager->initInstruments();

			m_testerMode = (CSCTesterMode::getInstance())->getTesterMode();
			pIManager->loadInit();
			pIManager->sot();
			CSCInstrumentType *pInstrumentType = 0;
			m_inst = 0;
			CSCRM_ServicesResMapInterfaceImpl* pResMapIfImpl = CSCRM_ServicesResMapInterfaceImpl::getInterface();
			//CSCRM_ResMapInterface *pRsMap      = pResMapIfImpl->getResMapInterface();

			pInstrumentType = pResMapIfImpl->getInstrumentTypePtr( csc::keInstrumentType_VIS16 );
			m_inst = (CSCVIS16Type *)pInstrumentType;

			if (!m_inst) {
				traceFail("No matching board available!!\n");
				return keTR_ABORTED;
			}
			if(!initSlot(iSlot)) {
				msg("No matching board found at slot ") << iSlot << " !!" << std::endl;
				traceFail(msg().str().c_str());
				return keTR_ABORTED;
			}
			m_signal = channelToSignal(m_channel);
			setPass();

			try{

				// Enable 60V power
    			if (testerType == "PHX")
				{
					PhxUtils::PhxWriteReg(INST_CSR, iSlot, 1, 0x03);
					wait(1);  // This waiting period is required, do not delete it.
				}
				else
				{
					// This section is used to check whether the VIS_Cover_Close loadboard is installed.
					// The loadboard is required to enable VIS16 to provide high voltage.
					// Since the BI_ALARM readings are not stable, we use majority win approach,
					int counter = 0;
					for (int n = 0; n < 10; n++)
					{
						UINT32 data = 0;

     					inst()-> readReg(slot(), 0x80, data,  0.0);			// Read BI_ALARM
						if (data & 0x02)		// Loadboad missing
						{
							counter++;
						}
					}

					if (counter > 5)
					{
						GenericDlog::DLogAbortTaskMessage(slot(), 0, 0, "Cover_Close loadboard is not installed.", "");
						// return keTR_ABORTED;
						throw keTR_ABORTED;
					}
				}

				test();
			} catch (AbortTestException &e){

				msg("Aborting measurement: ") << e.measurement() << "  test=" << e.testName();
				msg() << "..." << endl;
				traceFail(msg().str().c_str());
				pIManager->eot();

				if(m_vm != 0){
					delete m_vm;
					m_vm = 0;
#if 0
    cout << ">>> catch AbortTestException  : deleting m_vm " << endl;
#endif
				}

				// Disable 60V power
    			if (testerType == "PHX")
				{
					PhxUtils::PhxWriteReg(INST_CSR, iSlot, 1, 0x02);
				}
				pIManager->initCleanup();
				return keTR_ABORTED;
			}
			pIManager->eot();
			if(m_vm != 0){
				delete m_vm;
				m_vm = 0;
#if 0
    cout << ">>> normal eot  : deleting m_vm " << endl;
#endif
			}
			pIManager->initCleanup();
		}
		catch (CSCErrorException &e ){
			msg("Error:\n") << e.getMessage() << "\nMessage:" << "\nInstrument Fail in " 
                      << __FILE__ << " at line " << __LINE__ << "\n";
			msg() << "..." << endl;
            traceFail(msg().str().c_str());

			if(m_vm != 0){
				delete m_vm;
				m_vm = 0;
#if 0
    cout << ">>> catch CSCErrorException : deleting m_vm " << endl;
#endif
			}

            if(pIManager) {
               pIManager->eot();
               pIManager->initCleanup();
            }
			throw;
		}
		catch (std::domain_error &ex) {
			//    output error description
			msg("") << ex.what() << endl;
			msg() << "Instrument Fail in " << __FILE__ << " at line " << __LINE__ << "\n";
			traceFail(msg().str().c_str());

			if(m_vm != 0){
				delete m_vm;
				m_vm = 0;
#if 0
    cout << ">>> catch domain_error : deleting m_vm " << endl;
#endif
			}

			if(pIManager)
				pIManager->initCleanup();
			m_inst = 0;
			throw;
		}

		m_inst = 0;
	}

   if (testerType == "PHX")
   {
		PhxUtils::PhxWriteReg(INST_CSR, iSlot, 1, 0x02);
   }

   if(result() == false)
   {
      return keDCLOG_FAIL;
   }
   else
   {
      return keDCLOG_PASS;
   }
}

const std::vector<int> CSCVis16TaskBase::allChannelsList()
{
   static std::vector<int> ch;
   if(ch.size() == 0) {
      for(int i = 0;i < 16;i++) {
        ch.push_back(i);
      }
   }
   return ch;
}

bool CSCVis16TaskBase::initSlot(int slot)
{
    bool found = false;

    CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
    CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
    for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
        CSCTHConfigMap::SlotConfigMap const &entry(itr->second);
        csc::InstrumentTypeID instrumentType_ID = createInstrumentTypeID(entry.get_m_instrumentType(), 0);
        if (getInstrumentType(instrumentType_ID) == csc::keInstrumentType_VIS16){
			//m_dLog->DLogTestMessage(1,"Found matching board at slot %u  !!", entry.get_m_slot());
            if (slot == -1 || slot == (int)entry.get_m_slot()) {
               m_slot = entry.get_m_slot();
               found = true;
               break;
            }
        }
    }
    return found;
}

void CSCVis16TaskBase::wait(double waitTime)			// wait in s
{
	CSCUtilImpl::DMD_wait(waitTime);
}

void CSCVis16TaskBase::waitms(double waitTime)
{
	double wait;

// 	waitTime = waitTime * 1000;
//     	usleep(waitTime);

 	wait = (double)waitTime / 1000.0;
	CSCUtilImpl::DMD_wait(wait);
 }

// ************************************************************
// wait specified delay, trigger measurement  and measure with ADC
//
// ************************************************************

double CSCVis16TaskBase::triggerAndMeasure(csc::SignalID sig,
						double delay, double waitUntilMeasureReady)
{
	double delayms = (delay * 1000);			// convert to ms
	double waitUntilms = (waitUntilMeasureReady * 1000);
	double measVoltage=0.0;
	inst()->resetDigitizer(sig); // Clear trigger latch
       	waitms(delayms);
	inst()->trigger(sig, 0xFFF);
	waitms(waitUntilms);
	double timeoutSec = 1.0;
	bool measurementCompleted = true;
	inst()->getMeasuredValue(sig,0,timeoutSec, measVoltage, measurementCompleted);
	if(measurementCompleted == false) {
		traceFail("CSCVis16TaskBase::triggerAndMeasure: getMeasuredValue timed out\n");
		return DBL_MAX;
	}

	if (isReadSampleRam())				// read sample RAM
		readAndDisplayRam(sig );

	return measVoltage;
}

// ************************************************************
// read samplecount and RAM and display RAM
// ************************************************************

void CSCVis16TaskBase::readAndDisplayRam(csc::SignalID sig )
{
	csc::UINT32 count=0;
   	vector<double> samples ;

//	pInstType->getSampleCount(sig,count);
	inst()->getMultiple(sig,count);

	if (count > 0) {
		double timeoutS(0.01);
		bool measureCompleted(false);
		inst()->getSampledValues(sig, 0, 0, count, timeoutS, samples, measureCompleted);

	  	msg(". //   RAM content ") <<  endl;
      trace(msg().str().c_str(), TRACE_ALL);

		for ( int l = 0; l < (int)samples.size(); l++)
			msg(". //   Address:  ") << l <<  "    Value:  " << samples[l]  <<  endl ;
         trace(msg().str().c_str(), TRACE_ALL);
		}
}

// ************************************************************
// switch vi on, wait specified delay and measure with ADC
// then switch vi off and wait same time
// ************************************************************

double CSCVis16TaskBase::VIonMeasureAndOff(const char* message,  int stoplevel,  csc::SignalID sig,
						double delay, double waitUntilMeasureReady)
{
	double delayms = (delay * 1000);			// convert to ms
	double waitUntilms = (waitUntilMeasureReady * 1000);
	double measVoltage=0.0;
   	inst()->setVIGates(sig, On, On);
	inst()->resetDigitizer(sig); // Clear trigger latch
      	waitms(delayms);

	inst()->trigger(sig, 0xFF);
	waitms(waitUntilms);
	double timeoutSec = 1.0;
	bool measurementCompleted = true;
	inst()->getMeasuredValue(sig,0,timeoutSec, measVoltage, measurementCompleted);
	if(measurementCompleted == false) {
		traceFail("CSCVis16TaskBase::VIonMeasureAndOff: getMeasuredValue timed out\n");
		return 0;
	}
	ostringstream measSS;
	measSS << measVoltage;
	breakpoint(measSS.str() + message, stoplevel);
	inst()->setVIGates(sig, Off, Off);
   	waitms(delayms);
	if (isReadSampleRam())				// read sample RAM
		readAndDisplayRam(sig );

	return measVoltage;
}

// ************************************************************
// make breakpoint for debuging,  print message and wait for any keyboard input
// ************************************************************

void CSCVis16TaskBase::breakpoint(const string& message,  int stopLevel)
{
   if(m_breakLevel >= stopLevel) { // check if "BREAK_LEVEL" Char param is set to breakpoint threshold. 
     int chan = channel();
     if (isVi1x()) {
       ++chan; // VI1X datalogging is '1' based
     }
     
     DCV::DcvDlogControl::SetStdfEnable(false); // turns off STDF logging
     m_dLog->DLog(00000, "breakpoint ", 0, 0, 0, U_V, message, slot(), chan);
     DCV::DcvDlogControl::SetStdfEnable(true); // turns on STDF logging
   }
}

////////////////////////////////////////////////////////////////////////////////
//
// Description: This will display the result for measurements, limits come from paramenter  and make pass/fail decision
//
// Arguments:
//    INPUT:
//		int channel,		-- channelnr show CHxxx; write blanks if chnr < 0
//		std::string testName,	-- name of teststep
//              int    &testNameflag	-- show testname only if 0; set flat to 1
//		std::string resultName,
//		std::string unit,	-- unit of displayed result
//		int	digits		-- nur of dipsplayed;-1=hex;
//		UINT32 actualValue,	-- real measured value
//		UINT32 vLoLimit,		-- limit vor compare
//		UINT32 vHiLimit,		-- limit vor compare
//		int    &hdrflag,		- flag to keep track if header has already
//		int calVal)		-- not used yet
//    OUTPUT:
//
// Return Value:  SUCCESS or FAIL status
//
////////////////////////////////////////////////////////////////////////////////
#if 0 // SPR 129926
int CSCVis16TaskBase::displayRegData( 		int channel,
							const std::string& testName,
                                        		int    &testNameflag,
							const std::string& resultName,
                                       			const std::string& unit,
							int	digits,
                                        		csc::UINT32 actualValue,
							csc::UINT32 vLoLimit,
							csc::UINT32 vHiLimit,
                                        		int    &hdrflag,
                                        		int calVal)
{
   newMsg();

//   int cResult = keDiagErrorCode_Success;
   int	cresultFail 	= 0;
   bool  showHex = false;
   stringstream sout;

  if (digits < 0) {
	showHex=true;
	digits = abs(digits);
   }

   //need to determinr pass/fail........failing bit etc
   if ( actualValue > vHiLimit ||  actualValue < vLoLimit ){
      cresultFail = 1;
      setFail();
   }

   if( 1 ){
      if(hdrflag == 0){
         //print header only once
         printDCMeasureHdr();
         hdrflag = 1;//set the flag so header is not printed again
      }

      msg() <<slot()<<" ";

      msg().setf(ios::fixed);
      msg().unsetf(ios::right);//default to right justified
      msg().setf(ios::left);//set to left justified
      if (testNameflag==0) {
	msg() <<setw(15)<<setfill(' ' )<<testName;
//	sout.write(testName,15);
      	testNameflag=1;		//show only once
	}
	else msg() <<setw(15)<<setfill(' ' ) << " ";
      if (channel<0) msg() <<setw(6)<<setfill(' ') << " ";
      	else msg() <<" CH"<<setw(3)<<setfill(' ')<<channel;

      msg() <<"|"<<setw(30)<<setfill(' ' )<<resultName;
      msg() .unsetf(ios::left);//reset left justified

      msg() .setf(ios::right);//default to right justified

      if (showHex==true) {	// show hex
	    msg()  <<hex;
      	    msg() <<"|"<<setw(12-digits)<<setfill(' ')<<"0x";
	    	msg() <<setw(digits)<<setfill('0')<<actualValue;
      	    msg() <<"|"<<setw(10-digits)<<setfill(' ')<<"0x";
	    	msg() <<setw(digits)<<setfill('0')<<vLoLimit;
      	    msg() <<"|"<<setw(10-digits)<<setfill(' ')<<"0x";
	    	msg() <<setw(digits)<<setfill('0')<<vHiLimit;
	    msg() <<dec<<setfill(' ');
	}
	else {				// show normal presition
	    msg() <<"|"<< setw(12)<<setprecision(digits)<<actualValue;
	    msg() <<"|"<< setw(10)<<setprecision(digits)<<vLoLimit;
	    msg() <<"|"<< setw(10)<<setprecision(digits)<<vHiLimit;
	}

      msg() .unsetf(ios::right);//default to right justified
//      sout.unsetf(ios::fixed);

      msg().setf(ios::left);//set to left justified
      msg() <<"| "<< setw(4)<<unit;
      msg().unsetf(ios::left);//reset left justified

      if (cresultFail==0) {
         msg() <<"|  PASS ";
      }
      else {
         msg() <<"| *FAIL* ";
      }
	msg() <<endl;

      log(msg(), (cresultFail==0)?LOG_PASS:LOG_FAIL);
   }
  return (cresultFail == 0);
}
#else
int CSCVis16TaskBase::displayRegData( int channel, const std::string& resultName, STI_UNITS unit,
                                      csc::UINT32 actualValue, csc::UINT32 vLoLimit, csc::UINT32 vHiLimit, int testId )
{
    m_curTestID = testId;

    string regName;
    //formatRegName( regName, m_slot, channel );

    bool pass = m_dLog->DLog( m_curTestID, regName.c_str(), actualValue,
                              vLoLimit, vHiLimit, unit, resultName.c_str(), DiagSupportLib::GetSlotNumber(), channel );

    if( !pass )
      setFail();

    return pass;
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
// Description: This will display the result for measurements, calculate the limits and make pass/fail decision
//		calculate symetric limits regarding fsr or measvalue+offset
//
// Arguments:
//    INPUT:
//		int channel,		-- channelnr show CHxxx; write blanks if chnr < 0
//		std::string testName,	-- name of teststep
//              int    &testNameflag	-- flat to show testName  ==0 -> show teststep header and set to 1
//		std::string resultName,
//		std::string unit,	-- unit of displayed result
//		int	digits		-- nur of dipsplayed digits
//		double expectValue,	-- expected value for limit calculation
//		double actualValue,	-- real measured value
//		double highGB,		-- 100% is normal; higher values extend the specification
//		double lowGB,		-- 100% is normal; hihter values extend the specification
//		double offsetError,	-- offset error limit for calucation (if useFSRError=0)
//		double rngError,	-- range error limit in % if not fsr calculation (if useFSRError=0)
//		int useFsrError,	-- 0=measvalue relative limits;  1=fsr relative limits
//		double fsrError,	-- fsr in %
//		double fsRange		-- fsr
//		int    &hdrflag,	-- flag to keep track if header has already ==0 -> show teststep header and set to 1
//		int calVal)		-- not used yet
//    OUTPUT:
//
// Return Value:  SUCCESS or FAIL status
//		if unity test:  0=pass   else fail
//
////////////////////////////////////////////////////////////////////////////////
#if 0 // SPR 129926
int CSCVis16TaskBase::displayDcData( 		int channel,
							const std::string& testName,
                                        		int    &testNameflag,
							const std::string& resultName,
                                       			const std::string& unit,
							int	digits,
                                        		double expectValue,
                                        		double actualValue,
                                        		double offsetAdj,
                                        		double rngError,
							int useFsrError,
							double fsrError,
							double fsRange,
                                        		int    &hdrflag,
                                        		int calVal)
{
//   int cResult = keDiagErrorCode_Success;
   int	cresultFail   = 0;
   double difference  = 0;
   double   vHiLimit  = 0;
   double   vLoLimit  = 0;
   double noCalError  = 1; //1=no additional error

   fsRange = fabs(fsRange);
   newMsg();

//   if(!calVal){//no cal values
//      noCalError = NO_CALIBRATION_ERROR_MULTIPLIER; //more error room WITHOUT cal values
//   }
   //use noCalError multiplier x offset error??

   if (useFsrError==1)		// limit calculation over FSR error
   	{
   //                          ======== hardware % gain error  *  ==== guardband adjust ==========
   vHiLimit = ((expectValue) +  (fabs(fsRange*fsrError/100)		* (gbh())));
   vLoLimit = ((expectValue) -  (fabs(fsRange*fsrError/100)		* (gbh())));
	}
   	else			// limit calculation over measError and offset  !!! tbd not coded
	{
	   //                          ======== hardware % gain error + offset adjust ===========    =========== guardband adjust ==========
   vHiLimit = ((expectValue) + ((fabs (expectValue * rngError/100) + fabs(noCalError * offsetAdj)) * (gbh())));
   vLoLimit = ((expectValue) - ((fabs (expectValue * rngError/100) + fabs(noCalError * offsetAdj)) * (gbl())));
	}

   difference = actualValue - expectValue;
   //need to determinr pass/fail........failing bit etc
   if ( actualValue > vHiLimit+1e-15 ||  actualValue < vLoLimit-1e-15 ){
      cresultFail = 1;
      setFail();
   }

   if( 1 ){
      if(hdrflag == 0){
         //print header only once
         printDCMeasureHdr();
         hdrflag = 1;//set the flag so header is not printed again
      }

      msg() <<slot()<<" ";

      msg().setf(ios::fixed);
      msg().unsetf(ios::right);	//default to right justified
      msg().setf(ios::left);	//set to left justified
   if (testNameflag==0) {
	msg() <<setw(15)<<setfill(' ' )<<testName;
      	testNameflag=1;		//show only once
	}
	else msg() <<setw(15)<<setfill(' ' ) << " ";
      if (channel<0) msg()<<setw(6)<<setfill(' ') << " ";
      	else msg() <<" CH"<<setw(3)<<setfill(' ' )<<channel;

      msg() <<"|"<<setw(30)<<setfill(' ' )<<resultName;
      msg().unsetf(ios::left);//reset left justified

      msg().setf(ios::right);//default to right justified
      msg() <<"|"<< setw(12)<<setprecision(digits)<< normToUnit (unit, actualValue);
      msg() <<"|"<< setw(10)<<setprecision(digits)<< normToUnit (unit, vLoLimit);
      msg() <<"|"<< setw(10)<<setprecision(digits)<< normToUnit (unit, vHiLimit);
      msg() .unsetf(ios::right);//default to right justified
//      sout.unsetf(ios::fixed);

      msg() .setf(ios::left);//set to left justified
      msg() <<"| "<< setw(4)<<unit;
      msg() .unsetf(ios::left);//reset left justified

// only in diagmode
      if (cresultFail==0) {
         msg() <<"|  PASS ";
      }
      else {
         msg() <<"| *FAIL*";
      }
      msg()  << " " << graphRes(actualValue, vLoLimit, vHiLimit);
     	msg() <<endl;
   log(msg(), (cresultFail==0)?LOG_PASS:LOG_FAIL);
   }
  return (cresultFail == 0);
}
#else
int CSCVis16TaskBase::displayDcData( int channel,
                                     const std::string& resultName,
                                     STI_UNITS unit,
                                     double expectValue,
                                     double actualValue,
                                     double offsetAdj,
                                     double rngError,
                                     int useFsrError,
                                     double fsrError,
                                     double fsRange,
                                     int testId )
{
    m_curTestID = testId;

    double   vHiLimit  = 0.0;
    double   vLoLimit  = 0.0;
    double noCalError  = 1.0; //1=no additional error

    fsRange = fabs(fsRange);
    newMsg();

    if (useFsrError==1) // limit calculation over FSR error
    {
        //                          ======== hardware % gain error  *  ==== guardband adjust ==========
        vHiLimit = ((expectValue) +  (fabs(fsRange*fsrError/100)		* (gbh())));
        vLoLimit = ((expectValue) -  (fabs(fsRange*fsrError/100)		* (gbh())));
    }
    else    // limit calculation over measError and offset  !!! tbd not coded
    {
        //                          ======== hardware % gain error + offset adjust ===========    =========== guardband adjust ==========
        vHiLimit = ((expectValue) + ((fabs (expectValue * rngError/100) + fabs(noCalError * offsetAdj)) * (gbh())));
        vLoLimit = ((expectValue) - ((fabs (expectValue * rngError/100) + fabs(noCalError * offsetAdj)) * (gbl())));
    }

    return displayDcDataAbslimit(channel, resultName, unit, actualValue, vLoLimit, vHiLimit, testId);
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
// Description: This will display the result for measurements,
// 		same output format as displazDcDate, only with absolute limits as parameter
//		unsymetric limits are possible
//
// Arguments:
//    INPUT:
//		int channel,		-- channelnr show CHxxx; write blanks if chnr < 0
//		std::string testName,	-- name of teststep
//              int    &testNameflag	-- flat to show testName  ==0 -> show teststep header and set to 1
//		std::string resultName,
//		std::string unit,	-- unit of displayed result
//		int	digits		-- nur of dipsplayed digits
//		double expectValue,	-- expected value for limit calculation
//		double actualValue,	-- real measured value
//		double highGB,		-- 100% is normal; higher values extend the specification
//		double lowGB,		-- 100% is normal; hihter values extend the specification
//		double offsetError,	-- offset error limit for calucation (if useFSRError=0)
//		double rngError,	-- range error limit in % if not fsr calculation (if useFSRError=0)
//		int useFsrError,	-- 0=measvalue relative limits;  1=fsr relative limits
//		double fsrError,	-- fsr in %
//		double fsRange		-- fsr
//		int    &hdrflag,	-- flag to keep track if header has already ==0 -> show teststep header and set to 1
//		int calVal)		-- not used yet
//    OUTPUT:
//
// Return Value:  SUCCESS or FAIL status
//		if unity test:  0=pass   else fail
//
////////////////////////////////////////////////////////////////////////////////
#if 0 // SPR 129926
int CSCVis16TaskBase::displayDcDataAbslimit( 	int channel,
					const std::string& testName,
					int   &testNameflag,
					const std::string& resultName,
					const std::string& unit,
					int	digits,
					double actualValue,
					double vLoLimit,
					double vHiLimit,
					int    &hdrflag,
					int calVal)
{
//   int cResult = keDiagErrorCode_Success;
   int	cresultFail   = 0;
   stringstream sout;

//   if(!calVal){//no cal values
//      noCalError = NO_CALIBRATION_ERROR_MULTIPLIER; //more error room WITHOUT cal values
//   }
   //use noCalError multiplier x offset error??

   newMsg();
   if ( actualValue > vHiLimit+1e-15 ||  actualValue < vLoLimit-1e-15 ){
       cresultFail = 1;
      setFail();
   }

   if( 1 ){
      if(hdrflag == 0){
         //print header only once
         printDCMeasureHdr();
         hdrflag = 1;//set the flag so header is not printed again
      }

      msg() <<slot()<<" ";

      msg().setf(ios::fixed);
      msg().unsetf(ios::right);	//default to right justified
      msg().setf(ios::left);	//set to left justified
      if (testNameflag==0) {
	msg() <<setw(15)<<setfill(' ' )<<testName;
      	testNameflag=1;		//show only once
	}
	else msg() <<setw(15)<<setfill(' ' ) << " ";
      if (channel<0) msg() <<setw(6)<<setfill(' ') << " ";
      	else msg() <<" CH"<<setw(3)<<setfill(' ' )<<channel;

      msg() <<"|"<<setw(30)<<setfill(' ' )<<resultName;
      msg().unsetf(ios::left);//reset left justified

      msg().setf(ios::right);//default to right justified
      msg() <<"|"<< setw(12)<<setprecision(digits)<< normToUnit (unit, actualValue);
      msg() <<"|"<< setw(10)<<setprecision(digits)<< normToUnit (unit, vLoLimit);
      msg() <<"|"<< setw(10)<<setprecision(digits)<< normToUnit (unit, vHiLimit);

      msg().unsetf(ios::right);//default to right justified
//      sout.unsetf(ios::fixed);

      msg().setf(ios::left);//set to left justified
      msg() <<"| "<< setw(4)<<unit;
      msg().unsetf(ios::left);//reset left justified

// only in diagmode
      if (cresultFail==0) {
         msg() <<"|  PASS ";
      }
      else {
         msg() <<"| *FAIL*";
      }
      msg() << " " << graphRes(actualValue, vLoLimit, vHiLimit);
     	msg() <<endl;
      log(msg(), (cresultFail==0)?LOG_PASS:LOG_FAIL);
  }
  return (cresultFail == 0);
}
#else
int CSCVis16TaskBase::displayDcDataAbslimit(int channel, const std::string& resultName, STI_UNITS units,
                                            double actualValue, double vLoLimit, double vHiLimit, int testId)
{
    m_curTestID = testId;

    newMsg();

    msg() << resultName;

    //msg() << " " << graphRes(actualValue, vLoLimit, vHiLimit);

    return checkAndDisp( actualValue, vLoLimit, vHiLimit, msg().str().c_str(), channel, units );
}
#endif

bool CSCVis16TaskBase::checkAndDisp(double value, double lowLim, double highLim,  const char* str, int channel, STI_UNITS units )
{
    string regName("");
    //formatRegName(regName, m_slot, channel);

    if (isVi1x()) {
        channel = channel+1;
    }

    bool pass = m_dLog->DLog( m_curTestID, regName.c_str(), value,
                            lowLim, highLim, units, str, DiagSupportLib::GetSlotNumber(), channel);

    if( !pass )
      setFail();

    return pass;
}

bool CSCVis16TaskBase::checkAndDispResultTemp(double value, double lowLim, double highLim, const string& str, int testId)
{
#if 0 // SPR 129926
  //double voltage = 0;
  bool	 pass = true;

  if ((value > highLim) || (value < lowLim))
  {
  	  pass = false;
     setFail();
  }

  if (pass == true)
  {
	  msg("Pass   // Degree C: ") << value <<  "     Lowlim: " << lowLim << "     Highlim: " << highLim <<  "   "+str << endl;
     log(msg(), LOG_PASS);
  }
  else
  {
	  msg("Fail   // Degree C: ") << value <<  "     Lowlim: " << lowLim << "     Highlim: " << highLim <<   "   "+str << endl;
    log(msg(), LOG_FAIL);
  }
  return pass;
#else
    m_curTestID = testId;

    return checkAndDisp( value, lowLim, highLim, str.c_str(), m_channel, U_deg_C );
#endif
 }

bool CSCVis16TaskBase::checkAndDispInt(int readStatus, int lowLim, int highLim, const char* str, int testId )
{
	string regName;
    //formatRegName(regName, _slot, m_channel);

	bool pass = m_dLog->DLog( testId, regName.c_str(), readStatus,
                                  lowLim, highLim, U_INT, str, DiagSupportLib::GetSlotNumber(), m_channel);

    if( !pass )
		setFail();

    return pass;
}

#if 0  // SPR 129926
bool CSCVis16TaskBase::checkAndDispCalError(const string& str1, double value, const string& unit, double fsRange,
						double lowLim, double highLim, const string& str2, const string& str3)
{
  //double voltage = 0;
  bool	 pass = true;
  double fsrError =0;

   if ((value > highLim) || (value < lowLim))
   {
  	   pass = false;
      setFail();
   }

   if  (fsRange != 0)   {            // show with   fsError
     	 fsrError = value / (fsRange) * 100;
 	if (pass == true)
	{
      msg("Pass   //  ")  <<  str1 <<  value <<  unit <<  "  (" <<  fsrError <<  "% FSR)   LL: " << lowLim  << unit << "     UL: " << highLim <<  unit+"   "+str2+str3 << endl;
	   log(msg(), LOG_PASS);
   }
   else
   {
		msg("Fail   //  ")  <<  str1 <<  value <<  unit <<  "  (" <<  fsrError <<  "% FSR)   LL: " << lowLim  << unit << "     UL: " << highLim <<  unit+"   "+str2+str3 << endl;
	   log(msg(), LOG_FAIL);
   }
   }
	else  {
 	if (pass == true)
   {
		msg("Pass   //  ")  <<  str1 <<  value <<  unit <<  "                                          LL: " << lowLim  << unit << "     UL: " << highLim <<  unit+"   "+str2+str3 << endl;
      log(msg(), LOG_PASS);
   }
	else
   {
		msg("Fail   //  ")  <<  str1 <<  value <<  unit <<  "                                          LL: " << lowLim  << unit << "     UL: " << highLim <<  unit+"   "+str2+str3 << endl;
      log(msg(), LOG_FAIL);
	}
	}
	return pass;
}
#else
bool CSCVis16TaskBase::checkAndDispCalError( const std::string& str1, double value, STI_UNITS units, double fsRange,
                                             double lowLim, double highLim,
                                             const string& str2, const string& str3, int testId )
{
    m_curTestID = testId;

    double fsrError = 0.0;
    newMsg();
    msg() << str1 << " ";

    if( fsRange != 0.0 )
    {            // show with   fsError
        fsrError = value / (fsRange) * 100;
        //msg() << "  (" <<  fsrError <<  "% FSR) ";
    }

    msg() << str2 << " " <<  str3 ;

    return checkAndDisp( value, lowLim, highLim, msg().str().c_str(), m_channel, units );
}
#endif

void CSCVis16TaskBase::setPowerAmpVolt(csc::UINT32 slot, int channel)
{
    //long data_off  = 0x0;
    signed int data_on = 0x000A;
    double wait = 500e-6;

 switch(channel) {
      case 0:
         inst()-> writeReg(slot, 0x180090,   data_on,  wait);
         break;
      case 1:
      inst()-> writeReg(slot, 0x188090,   data_on,  wait);
          break;
      case 2:
      inst()-> writeReg(slot, 0x190090,   data_on,  wait);
          break;
      case 3:
      inst()-> writeReg(slot, 0x198090,   data_on,  wait);
          break;
      case 4:
      inst()-> writeReg(slot, 0x1A0090,   data_on,  wait);
          break;
      case 5:
      inst()-> writeReg(slot, 0x1A8090,   data_on,  wait);
          break;
      case 6:
      inst()-> writeReg(slot, 0x1B0090,   data_on,  wait);
          break;
      case 7:
       inst()-> writeReg(slot, 0x1B8090,   data_on,  wait);
          break;
      case 8:
       inst()-> writeReg(slot, 0x1C0090,   data_on,  wait);
          break;
      case 9:
      inst()-> writeReg(slot, 0x1C8090,   data_on,  wait);
          break;
      case 10:
      inst()-> writeReg(slot, 0x1D0090,   data_on,  wait);
          break;
      case 11:
       inst()-> writeReg(slot, 0x1D8090,   data_on,  wait);
          break;
      case 12:
      inst()-> writeReg(slot, 0x1E0090,   data_on,  wait);
          break;
      case 13:
      inst()-> writeReg(slot, 0x1E8090,   data_on,  wait);
          break;
      case 14:
       inst()-> writeReg(slot, 0x1F0090,   data_on,  wait);
          break;
      case 15:
    	     inst()-> writeReg(slot, 0x1F8090,   data_on,  wait);
          break;

      default: ;
   }
}

// ************************************************************
//  trigger DMM,  wait and read value return   // with new routine
//
// read data from the meter
// return < 0 --> error occur
// return > 0 --> number of characters read
// ************************************************************

double CSCVis16TaskBase::vis16measDMM(double measTime)
{
   double result=0.0;

   if(vm() != 0)
   {
      result = vm()->measRes();
   }
   return (result);
}

// ************************************************************
//  setDMMVoltMode  with range and accuraccy
//
// vRange = expected voltage for select range - ca. 20% overhead available
// mode    = accurracy		digit,   	periods,   autozero
//		0 = standard		6,5		10		on
// 		1 = high 		    6,5		100		on
//		2 = fast		    6,5		    1		on
//		3 = veryfast		 6,5		10		off
// ************************************************************

void CSCVis16TaskBase::setDMMVoltMode(double vRange, signed int mode, signed int sample, double &measTime)
{
	signed int value = 0;
	//double res = 0.0;
	//double dummyD = 0.0;
	//long dummyL =0;
	double vRng = fabs(vRange);
	//int returnValue = 0;

   // bail out if voltmeter is not available
   if(vm() == 0)
   {
      return;
   }
   // This sets the meter impedance to "auto-on".  For voltage measurements
   // with the 34401A meter on the 100mV, 1V, and 10V ranges, the DMM inputs
   // will be set to 10 GOhm.  For all other measurements, the 10 Mohm inputs
   // will be used.
   vm()->setInputImpedance(10.0E+9);
	vm()->setTrigDel(0.0);				// no delay after trigger

	vm()->setVoltRng(vRng);

   	switch(mode)
   	{
	case 0:	// standard
		value = vm()->setNPLC(Volt, 10);
		measTime = 0.2;
		break;
	case 1:		// high presision
//		value = pInstType->setNPLC(Volt, 100);
		measTime = 2.0;
		break;
	case 2:		// fast   5,5 digits 1 period
		value = vm()->setNPLC(Volt, 1);
		measTime = 0.02;
		break;
	case 3:		// very fast
		value = vm()->setNPLC(Volt, 0.2);
		measTime = 0.002;
		break;

	 default:  //incorrect;
	 	break;
	}
#if false
	 vm()->getVoltRes(dummyD);
	 m_dLog->DLogTestMessage( 1, "VoltageResolution=  %f",dummyD);
	 vm()->getNPLC(Volt, dummyD);
	 m_dLog->DLogTestMessage( 1, "NPLC=  %f",dummyD);
	 vm()->getVoltRng(dummyD);
	 m_dLog->DLogTestMessage( 1, "VoltRange=  %f",dummyD);
	 vm()->getTrigDel(dummyD);
	 m_dLog->DLogTestMessage( 1, "Triggerdelay=  %f",dummyD);

#endif

	return;
}

// ************************************************************
//  setDMMPath
//
// mode	  0 = all off
//		2 = 2 wire voltage mode
//		4 = 4 wire mode for resitance measurement
// busDMM  0 = do not connect to BUS connected DMM
//			1 == connect also to BUS connected DMM
// guardOn = 1  default connect with guard
//		 	other future
// ************************************************************

void CSCVis16TaskBase::setDMMPath(signed int mode, signed int busDMM, signed int guardOn)
{
	//double dd =0;

	if (mode==0)			// open DMM lines
	{
						// setDMMToCalSBus(slot, hiF, hiS, hiGuard, loF, loS, loGuard)
		inst()->setDMMToCalSBus(m_slot, Off, Off, Off, Off, Off, Off);
						// setDMMCalSToCalBus(slot, hiSTS, hiFTS, hiFTF, loSTS, loFTS, loFTF)
		inst()->setDMMCalSToCalBus(m_slot, Off, Off, Off, Off, Off, Off);
	}
	else
	{
		//  connect CALS bus to internal CAL_BUS  - always with guard connection
	     switch(mode)
	    {
	    case 2:		// 2-wire measurement on calbus sense path for basic voltage measurement
			inst()->setDMMCalSToCalBus(m_slot, Off, On, Off, Off, On, Off);
			 break;
	    case 4:		// 4-wire measurement basic resitance measurement
			inst()->setDMMCalSToCalBus(m_slot, On, Off, On, On, Off, On);
				  break;
	    default:
			  break;
	    }

	  if  (busDMM==1)  	// connect  busDMM to internal bus
	  {
	     switch(mode)
	    {
	    case 2:		// 2-wire measurement on calbus sense path for basic voltage measurement
	  		  inst()->setDMMToCalSBus(m_slot, On, Off, On, On, Off, On);
			  break;
	    case 4:		// 4-wire measurement basic resitance measurement
	  		  inst()->setDMMToCalSBus(m_slot, On, On, On, On, On, On);
			  break;
	    default:
			  break;
	    }
	}
	}   // else
}  // setDMMPath

 // convert a double value (offset )in a  two complement register value
csc::UINT32 CSCVis16TaskBase::convert2twoComp_15bit(double value)
{
    signed int	      longData;
    UINT32	 data;

    longData = static_cast<signed int>(value+0.5);
    longData = longData &  0x0FFFF;
    data = static_cast<UINT32>(longData);

//   data = static_cast<UINT32>(value+0.5);
 //   data = data & 0x07FF;   11bit
 // data = data & 0xFFFF;
   return data;
}

// convert a double value (gain )in a  two complement register value
csc::UINT32 CSCVis16TaskBase::convert2twoComp_12bit(double value)
{
   signed int	      longData;
   UINT32 data;

   longData = static_cast<signed int>(value+0.5);
   longData = longData &  0x0FFFF;
//    longData = longData &  0x0FFF;   // for test  !!!!!

   data = static_cast<UINT32>(longData);

//   data = static_cast<UINT32>(value+0.5);
//   data = data & 0x0FFF;
   return data;
}

bool CSCVis16TaskBase::loopMsmnt(bool passed)
{
   int res = ReportMsrmntResult(passed?keTR_PASSED:keTR_FAILED);
   if((res == keCMD_STOP)
      || (res == keCMD_MAX_FAIL)) {
      throw AbortTestException(GetName());
   } else if(res == keCMD_REPEAT_MEASUREMENT) {
      return true;
   } else {
      return false;
   }
}

signed int CSCVis16TaskBase::getVersion()
{
     UINT32  readData = 0;
     inst()-> readReg(slot(),  0x000030,   readData,  0.0);
     readData = ((readData >> 8) & 0xFF );		// version  bit 8..15

     return readData;
}

double CSCVis16TaskBase::getResistorValue(	CSCVIS16StCalLoad resist    )
{
	CSCVIS16EepromData calRegister;
	double resistor, readValue;

	switch(resist)
   	{
	case St10R  :
			calRegister = CalR1;
			resistor = 10.0;
			break;
	case St100R  :
			calRegister = CalR2;
			resistor = 100.0;
			break;
	case St1K  :
			calRegister = CalR3;
			resistor = 1000.0;
			break;
	case St10K  :
			calRegister = CalR4;
			resistor = 10000.0;
			break;
	case St1M  :
			calRegister = CalR6;
			resistor = 1000000.0;
			break;
	case St10M  :
			calRegister = CalR7;
			resistor = 10000000.0;
			break;
	default:  // open or incorrect;
			calRegister = CalR1;
			resistor = 1e100;
			break;
	}
	inst()->getResistorCalValue(slot(),  calRegister, readValue);

     return readValue;
}

void CSCVis16TaskBase::gateOffVMode(csc::SignalID sig )
{
  	inst()->setVIGates(sig, Off, DNC);
	CSCUtilImpl::DMD_wait(500e-6);
   	inst()->setVIGates(sig, Off, Off);
}

// binary search of real comparator switch level
// if vDelta is 0; set to about -+ 100mV comparator swing as start points
bool CSCVis16TaskBase::checkVCompBinarySearch(csc::SignalID sigID, 		// binary search of switching point
				signed int VNr, 			// number of Comp 1=V1,   2=V2
				double forceRange, 		// force and meas range  2V,6V, 20V, 60V
				double forceValue, 		// forced voltage = expected comparator switch voltage
				signed int nReadings,			// number of reading per voltage
				signed int nrOfIntegrations,		// number of komplete circle integrations - not supported until now
				signed int hystereOn,			// measue hystere 0=off,  1=from low to high,  2=from high to low
				signed int &readCompSwiched,		// read status whether comparator switched, 1= swiched ok
				double &voltageAtEnd,
				const std::string& message 		// meassage for breakpoint
				)
{
     UINT32  readData = 0;
     signed int 	sumReadDataV1,  sumReadDataV2, sumReadDataI1,  sumReadDataI2, vSteps;
     double   compV1, compV2, compI1, compI2, compOutput, vDelta;
     double	waitTime;
     bool	found = false;
     double  stopDelta, vComp, vCompHystLow, vCompHystHigh, vCompHyst;
    double breakLimit = 0.5;
    double	vRange = 0.0;
    double	voltage = 0.0;
     									//  check arround 50mV below and higher of the expected voltage;
     vDelta = forceRange / 10;
     vComp = forceValue - (vDelta/4);	// startvoltage at comparator
     vCompHystLow = vComp;		// to ensure comparator is high before
     vCompHystHigh = forceValue + (vDelta/4);   // to ensure comparator is low before

     stopDelta = forceRange / 65535;
     waitTime = 0.5e-3;
     readCompSwiched = -1;
     vSteps = 0;

     					// force meas current of voltage
     if (VNr<=2)    inst()->setVForce(sigID, forceRange, forceValue);
     else {
	inst()->setIClamp(sigID, forceRange, fabs(forceValue), -1*fabs(forceValue));
	inst()->getVRange(sigID, vRange);
	inst()->getVForce(sigID, voltage);
	if (forceValue < 0)	inst()->setVForce(sigID, vRange, -1*fabs(voltage));
		else  		inst()->setVForce(sigID, vRange, fabs(voltage));
	}
     inst()->setVIGates(sigID, On, On);

     CSCUtilImpl::DMD_wait(20*waitTime);

     while ((vSteps<16) && (vDelta >= stopDelta))
      	{
	   vSteps = vSteps+1;
								// select and force hysterese return voltage to vComp
	   if (hystereOn==1)  vCompHyst = vCompHystLow;
	   if (hystereOn==2)  vCompHyst = vCompHystHigh;
	   if (hystereOn!=0) { 		// reset comparator to a define state before
		switch(VNr) {
		case 1:		inst()->setVLimitHi(sigID, vCompHyst, forceRange);	   break;	// VOH = V1_COMP
		case 2:		inst()->setVLimitLo(sigID, vCompHyst, forceRange);	   break;	  // VOL = V2_COMP
		case 3:		inst()->setILimitHi(sigID, vCompHyst, forceRange);	   break;	  // IOH = I1_COMP
		case 4:		inst()->setILimitLo(sigID, vCompHyst, forceRange);	   break;	  // IOL = I2_COMP
		default:   	;	break;
		}
		CSCUtilImpl::DMD_wait(waitTime);
		}
								// force vComp to selected comparator
	   switch(VNr) {
	   case 1:		inst()->setVLimitHi(sigID, vComp, forceRange);	   break;	// VOH = V1_COMP
	   case 2:		inst()->setVLimitLo(sigID, vComp, forceRange);	   break;	  // VOL = V2_COMP
	   case 3:		inst()->setILimitHi(sigID, vComp, forceRange);	   break;	  // IOH = I1_COMP
	   case 4:		inst()->setILimitLo(sigID, vComp, forceRange);	   break;	  // IOL = I2_COMP
	   default:   	;	break;
	   }
	   CSCUtilImpl::DMD_wait(waitTime);

	   breakpoint(message, 5);				// break on each step

	   sumReadDataV1=0;
	   sumReadDataV2=0;
	   sumReadDataI1=0;
	   sumReadDataI2=0;

	   for ( int i = 0; i < nReadings ; i++ )  {					// get Comparator output
	   	inst()-> getCompState(sigID, 0, readData);
		//inst()-> readReg(slot(), 0x180098, readData, 0);
     		sumReadDataV1	= sumReadDataV1 +  ((readData >> 0) & 0x1 );
     		sumReadDataV2	= sumReadDataV2 +  ((readData >> 1) & 0x1 );
    		sumReadDataI1	= sumReadDataI1 +  ((readData >> 2) & 0x1 );
    		sumReadDataI2	= sumReadDataI2 +  ((readData >> 3) & 0x1 );
		}
	   compV1 = sumReadDataV1 /  nReadings;
	   compV2 = sumReadDataV2 /  nReadings;
	   compI1 = sumReadDataI1 /  nReadings;
	   compI2 = sumReadDataI2 /  nReadings;

	switch(VNr) {
	case 1:		compOutput = compV1;	   break;
	case 2:		compOutput = compV2;	   break;
	case 3:		compOutput = compI1;	   break;
	case 4:		compOutput = compI2;	   break;
	default:   	compOutput = -1;	break;
	}

	voltageAtEnd = vComp;			// return voltage from last measurement
	vDelta = vDelta / 2;

	if   (compOutput >= breakLimit) {	// vcomp lower than vMeas
	   	vComp = vComp+vDelta;
	        if (vSteps==1)  readCompSwiched = 0;
		}
	else	{						// vcomp higher than vMeas
	   	vComp = vComp-vDelta;
	        if ((vSteps==2)  && (readCompSwiched==0))
			readCompSwiched = 1;			// show that comparator works in the first 2 limits
		}

	}  // while not step to smallest vDelta

//	m_dLog->DLogTestMessage( 1, "vcompOutput:  %f",compOutput);

	return found;
}

void CSCVis16TaskBase::display(const vector<double>& data, const std::string& caption,
                   const std::string& x, const std::string& y,
                   bool logX, bool logY)
{
   pid_t id;
   //int count;
   int fildes[2];

   pipe(fildes);

   if ((id = fork()) == 0) {
   /* we are in the child */
      dup2(fildes[0], 0); /* put read end of pipe into stdin index */
      close(fildes[1]); /* close "write" end of pipe */
      if(execv("/usr/bin/graph", setupGraph("X", caption, x, y, logX, logY,
                                            true, 0.0, 1.0))) {
		m_dLog->DLogTestMessage( 1, "CSCVis16TaskBase::display: Unable to execute graph tool.");
         exit(1);
      }
   } else {
      if(id < 0) {
		m_dLog->DLogTestMessage( 1, "CSCVis16TaskBase::display: Unable to create graph process");
         char errorBuf[256];
         strerror_r(errno, errorBuf, sizeof(errorBuf));
         m_dLog->DLogTestMessage( 1, errorBuf);
         return;
      }
      /* we are in the parent */
      /* close "read" end of pipe */
      close(fildes[0]);
      /* send some data to sort */
      stringstream dataStream;
      for(unsigned int i = 0;i < data.size();++i) {
         dataStream << data[i] << endl;
      }
	 //m_dLog->DLogTestMessage( 1, "Graph Data:");
	 //m_dLog->DLogTestMessage( 1, dataStream.str().c_str);
      write(fildes[1], dataStream.str().c_str(), dataStream.str().size() );
      /* close write end to tell sort we are done */
      close(fildes[1]);
      id = waitpid(-1, NULL, 0); /* wait for child */
   }
   return;
}

void CSCVis16TaskBase::display(DspWaveform *dspWave)  // only rect with double data
{
	if(!dspWave)
	{
		m_dLog->DLogTestMessage( 1, "CSCVis16TaskBase::display: Error, get NULL Pointer as Wave!");
		 return;
	}

	if(dspWave->getType() != DspWaveform::wftRRect)
	{
		m_dLog->DLogTestMessage( 1, "CSCVis16TaskBase::display: Error, only wftRRect supported");
		 return;
	}

	signed int dspLength  		= dspWave->getElementCount();	// element count
	double *dspData 		= dspWave->getDoubleDataPtr();	// double data

	std::string dspName 	= dspWave->getName();			// name
	std::string xUnitName	= dspWave->getXUnits();			// x unit name
	std::string yUnitName	= dspWave->getYUnits();			// y unit name

	if(dspLength && dspData)
	{
		vector<double> plotterData;									// data
		plotterData.resize(dspLength);						        // resize
		memcpy(&plotterData[0],dspData,sizeof(double) * dspLength);	// copy

		display(plotterData,  dspName.c_str()?dspName.c_str():"NO NAME" , xUnitName.c_str()?xUnitName.c_str():"x" , yUnitName.c_str()?yUnitName.c_str():"y");	// display
	}
	else
	{
		m_dLog->DLogTestMessage( 1, "CSCVis16TaskBase::display: Error, no Data and/or Zero-Length Wave!");
	}
}

char* const*  CSCVis16TaskBase::setupGraph(const std::string& device,
                        const std::string& caption,
                        const std::string& x,
                        const std::string& y,
                        bool logX, bool logY,
                        bool autoIncrement,
                        double start,
                        double increment )
{
   static vector<string> args;
   args.clear();
   args.push_back("graph");
   args.push_back("-T");
   if(device.size() > 0) {
      args.push_back(device);
   } else {
      args.push_back("X");
   }
   if(caption.size() > 0) {
      args.push_back("-L");
      args.push_back(caption);
   }
   if(x.size() > 0) {
      args.push_back("-X");
      args.push_back(x);
   }
   if(x.size() > 0) {
      args.push_back("-Y");
      args.push_back(y);
   }
   if(logX) {
      args.push_back("-l");
      args.push_back("x");
   }
   if(logY) {
      args.push_back("-l");
      args.push_back("y");
   }
   if(autoIncrement) {
      args.push_back("-a");
      stringstream tmpStr;
      tmpStr << increment;
      args.push_back(tmpStr.str());
      tmpStr.str("");
      tmpStr << start;
		args.push_back(tmpStr.str());
   }
   delete [] m_args;
   m_args = new char*[args.size()+1];
   for(unsigned int i = 0;i < args.size();++i) {
      m_args[i] = const_cast<char*>(args[i].c_str());
   }
   m_args[args.size()] = 0;
   return m_args;
}

// The function will check the data integrity and load it into hardware.
// If the cal data integrity is damaged, the message calls out.
void CSCVis16TaskBase::loadChkCalValues(csc::UINT32 slot, csc::UINT32 mask)
{
   if (!inst()->loadCalValues(slot, mask))
   {
   		m_dLog->DLogTestMessage( 1, "The checksum of cal data does not match, test results may not be trustable.");
   }
}
