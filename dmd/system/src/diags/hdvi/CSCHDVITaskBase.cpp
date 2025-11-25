//Linux Style EOL
/*******************************************************************************
 *             Copyright(C) 2007 Salland Engineering                           *
 *******************************************************************************/

/*
 *
 * FILE   CSCHDVITaskBase.cpp
 *
 *
 *
 * ABSTRACT
 *
 *     This file contains a base class for all HDVI diags and calls.
 *     It extends CTaskBase with some HDVI specific stuff.
 *
 *
 * REVISION HISTORY
 *-------------------------------------------------------------------------------
 * Apr 03, 2007 NA Colijn -  Created
 *-------------------------------------------------------------------------------
 * INCLUDES
 */

#include "CSCHDVITaskBase.h"
#include <CSCRM_ResMap.h>				// CSCRM_ResMap class
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class
#include <map>                               //    STL map class
#include <set>
#include <Util.h>
#include <CSCHP34401AMeter.h>
#include <cmath>
#include "PhxUtils.h"  //For PhxUtils class
#include "testerbus/manager/TesterBusIf.h"

using namespace CSCHDVI;
using namespace CSCHDVI::REGDEF;

#define HDVICHANNEL_COUNT    72				// Number of channels
#define SITE                 0	        		// The only site=0


//version stuff
#define __CSCHDVITASKBASEVERSION "$Rev: 877 $"

using namespace csc;
using namespace std;
using namespace CSC::DMD;

CSCHDVITaskBase::CSCHDVITaskBase(): m_inst(0), m_channel(0), m_firstChannel(0),
	m_lastChannel(HDVICHANNEL_COUNT - 1), m_slot(-1), m_signal(0), m_readSampleRam(false),
	m_vm34401A(0), m_vm3458A(0), m_DMM(0), m_boardsParallel(false), m_testerMode(csc::keOffline), m_DIBPresent(false),
	m_DIBUType(0), m_CSVDataSet(0)
{
	// m_dlog is created in the base class
}

CSCHDVITaskBase::~CSCHDVITaskBase()
{
	if(m_vm34401A > reinterpret_cast<void*>(0))
	{
		delete m_vm34401A;
	}
	m_vm3458A = 0;
	if(m_CSVDataSet != 0)
	{
		delete m_CSVDataSet;
	}
	// m_dlog is deleted in the base class
}

csc::SignalID CSCHDVITaskBase::channelToSignal(csc::UINT32 channel)
{
	csc::UINT32 grpFirst;
	grpFirst = IC_SG_User_StartGrp;
	if(channel < HDVI_NUMBEROFLOGICCHANNELS)
	{
		return (keInstrumentType_HDVI << 24) | (channel + grpFirst);
	}
	else
	{
		return (keInstrumentType_HDVI << 24) | (HDVI_NUMBEROFCHANNELS - 1 + grpFirst);
	}
}

/**************************************************************
 *
 *
 */
int CSCHDVITaskBase::getNumberOfHDVIInstruments ( )
{
	int numOfHDVIInst = 0;
	CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
	CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
	for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
		if (itr->second.get_m_instrumentType() == csc::keInstrumentType_HDVI)
			++numOfHDVIInst;
	}
	return numOfHDVIInst;
}

void CSCHDVITaskBase::loadDiagonalResMap(vector<int> slotVec, int gangedChannels)
{
	csc::teInstrumentType currentInstrumentType;
	csc::UINT32 site_count;
	csc::UINT32 module_count= 4;
	csc::UINT32 slot_count  = csc::KMAX_SLOT; //  Max of Slot

	int numOfHDVIInst = getNumberOfHDVIInstruments ( );

	if (m_boardsParallel)
	{
		site_count  = slotVec.size();
	}
	else
	{
		site_count  = 1;
	}

	CSCRM_ServicesResMapInterfaceImpl* pResMap = CSCRM_ServicesResMapInterfaceImpl::getInterface();
	pResMap->getResMap()->clear();
	pResMap->init( numOfHDVIInst, site_count, module_count, slot_count);

	bool bHDVISetFlag			= false;
	csc::UINT32 brdNum			= 0;

	CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
	CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
	for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
		CSCTHConfigMap::SlotConfigMap const &entry(itr->second);
		csc::UINT32 resource_ID = 0;
		csc::InstrumentTypeID instrumentType_ID = createInstrumentTypeID(entry.get_m_instrumentType(), 0);
		csc::UINT32 res_slot = entry.get_m_slot();

		csc::UINT32 temp32Buff 	= 0;
		UINT32 uiChannel       	= 0;
		UINT32 uiSignalID      	= 0;
		UINT32 uiSignalIDEven	= 0;
		UINT32 uiSignalIDOdd	= 0;
		resource_ID = (instrumentType_ID & 0xFFFF) << 16;

		currentInstrumentType = getInstrumentType( instrumentType_ID );

		if ( currentInstrumentType == csc::keInstrumentType_HDVI )
		{
			// translate slot, and board numbers to a resource ID using the following bits:
			// slot (8..125, and board (0..7)
			temp32Buff  = (res_slot & 0xFF ) << 8;
			resource_ID = resource_ID | temp32Buff;
			temp32Buff  = brdNum  & 0xFF;
			resource_ID = resource_ID | brdNum;

			brdNum += 1;

			if( bHDVISetFlag == false )
			{
				pResMap->getResMap()->addInstrumentType(getInstrumentType(instrumentType_ID), IC_SG_User_Num,IC_SG_User_StartGrp, HDVI_NUMBEROFLOGICCHANNELS);
				bHDVISetFlag = true;
			}
			//  add resource with ID=RESOURCE_ID, Type=INSTRUMENTTYPE_ID at (RES_MODILE, RES_SLOT) location
			pResMap->getResMap()->addResource(resource_ID, getInstrumentType(instrumentType_ID), res_slot);

			for (csc::UINT32 iSite=SITE; iSite<site_count; iSite++)  //Do site loop for assign channels
			{
				if(slotVec[iSite] == (int)res_slot)
				{
					//  create diagonal signal map
					csc::UINT32 grpFirst;
					grpFirst = IC_SG_User_StartGrp; //(mod * csc::KMAX_SLOT) + (slot * IC_SYS_DIAG_Num);

					for ( uiChannel = 0; uiChannel < HDVICHANNEL_COUNT; ++uiChannel)
					{
						 uiSignalID = (instrumentType_ID << 16) | (uiChannel + grpFirst);
						 pResMap->getResMap()->addSignal(uiSignalID, SIGTYPE_INOUT, iSite, resource_ID, uiChannel);
					}

					if(gangedChannels == 2)
					{
						for ( uiChannel = 72; uiChannel < 108; ++uiChannel)
						{
							 uiSignalID = (instrumentType_ID << 16) | (uiChannel + grpFirst);
							 pResMap->getResMap()->addSignal(uiSignalID, SIGTYPE_INOUT, iSite, resource_ID, uiChannel);
						}
					}

					if(gangedChannels == 4)
					{
						for ( uiChannel = 108; uiChannel < 126; ++uiChannel)
						{
							 uiSignalID = (instrumentType_ID << 16) | (uiChannel + grpFirst);
							 pResMap->getResMap()->addSignal(uiSignalID, SIGTYPE_INOUT, iSite, resource_ID, uiChannel);
						}
					}

					if(gangedChannels == 8)
					{
						for ( uiChannel = 126; uiChannel < 135; ++uiChannel)
						{
							 uiSignalID = (instrumentType_ID << 16) | (uiChannel + grpFirst);
							 pResMap->getResMap()->addSignal(uiSignalID, SIGTYPE_INOUT, iSite, resource_ID, uiChannel);
						}
					}

					// all/even/odd channels
					uiSignalID = (instrumentType_ID << 16) | SMC_HDVI_ALLCHANNELSGROUP;
					uiSignalIDEven = (instrumentType_ID << 16) | SMC_HDVI_EVENCHANNELSGROUP;
					uiSignalIDOdd = (instrumentType_ID << 16) | SMC_HDVI_ODDCHANNELSGROUP;
					for ( uiChannel = 0; uiChannel < HDVICHANNEL_COUNT; ++uiChannel)
					{
						pResMap->getResMap()->addSignal(uiSignalID, SIGTYPE_INOUT, iSite, resource_ID, uiChannel);
						if (0 == (uiChannel % 2))
						{
							pResMap->getResMap()->addSignal(uiSignalIDEven, SIGTYPE_INOUT, iSite, resource_ID, uiChannel);
						}
						else
						{
							pResMap->getResMap()->addSignal(uiSignalIDOdd, SIGTYPE_INOUT, iSite, resource_ID, uiChannel);
						}
					}
				}
			}
		}
	}

	//  instantiate instrument manager
	CSCInstrumentManager* pIManager = CSCInstrumentManager::getIMInstance();
	//  set qualified sites
	for (csc::UINT32 iSite=SITE; iSite<site_count; iSite++)
	{
		pResMap->getResMapInterface()->setQualifiedSite(iSite, true);
	}
	//  introduce Resource Map to Instrument Manager
	vector<UINT32> failSlotVec;
	vector<UINT32> failInstVec;
	pIManager->initResourceMap(pResMap, failSlotVec, failInstVec);
	//  generate signal/site map memory images
	pResMap->generateTables();
	pIManager->loadResource();

	// set qualified sites, only site 0 is qualified in case boards are not parallel
	UINT32 siteBits[32] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
	csc::UINT32 siteBitsTemp =0;
	/* There is one bit for each site. So if there are more than 31 sites active
	 * this results in the first siteBit entry is 0xFFFF.
	 * For the module 32 sites these bits should turned on independently. This
	 * will be done in the second loop.
	 */
	for (csc::UINT32 iFullSiteBits=0; iFullSiteBits<(site_count/32); iFullSiteBits++)
	{
		siteBits[iFullSiteBits] = 0xFFFF;
	}
	for (csc::UINT32 iSite=((site_count/32) * 32); iSite<site_count; iSite++)
	{
		siteBitsTemp <<= 1;
		siteBitsTemp |= 0x01;
	}
	siteBits[site_count/32]= siteBitsTemp;

	pIManager->setQualifySite(site_count, siteBits);
}

void CSCHDVITaskBase::loadResourceMap(int nrGangedChannels)
{
	char errmsg[80];
	vector<int> slotVec;
	csc::UINT32 siteBitsTemp =0;

	CSCInstrumentManager *pIManager = 0;
	pIManager = CSCInstrumentManager::getIMInstance();
	pIManager->eot();
	pIManager->initCleanup();
	if (m_boardsParallel)
	{
		for (unsigned int i=0; i<m_SlotVec.size(); i++)
		{
			slotVec.push_back(m_SlotVec[i]); // Copy slot vector
		}
	}
	else
	{
		slotVec.push_back(slot());
	}
	switch(nrGangedChannels)
	{
		case 0:
			loadDiagonalResMap(slotVec, 0);
			break;
		case 2:
			loadDiagonalResMap(slotVec, 2);
			break;
		case 4:
			loadDiagonalResMap(slotVec, 4);
			break;
		case 8:
			loadDiagonalResMap(slotVec, 8);
			break;
		default:
			sprintf(errmsg, "Illegal ganing number specified while loading a ganged resource map: %d", nrGangedChannels);
			m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), errmsg);
	}
	//pIManager->initInstruments();
	pIManager->loadInit();
	pIManager->sot();
	CSCInstrumentType *pInstrumentType = 0;
	m_inst = 0;
	CSCRM_ServicesResMapInterfaceImpl* pResMapIfImpl = CSCRM_ServicesResMapInterfaceImpl::getInterface();
	//CSCRM_ResMapInterface *pRsMap      = pResMapIfImpl->getResMapInterface();

	pInstrumentType = pResMapIfImpl->getInstrumentTypePtr( csc::keInstrumentType_HDVI );
	m_inst = (CSCHDVIType *)pInstrumentType;

	// loadinit clearws the sites, so enable site 1 again.
	csc::UINT32 site_count  = 1;
	UINT32 siteBits[32] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
	if (m_boardsParallel)
	{
		site_count = m_SlotVec.size();
		for (csc::UINT32 iFullSiteBits=0; iFullSiteBits<(site_count/32); iFullSiteBits++)
		{
			siteBits[iFullSiteBits] = 0xFFFF;
		}
		for (csc::UINT32 iSite=((site_count/32) * 32); iSite<site_count; iSite++)
		{
			siteBitsTemp <<= 1;
			siteBitsTemp |= 0x01;
		}
		siteBits[site_count/32]= siteBitsTemp;
	}
	else
	{
		siteBits[0] = 0x1;
	}
	pIManager->setQualifySite(site_count, siteBits);
}

CSCHP34401AMeter* CSCHDVITaskBase::vm_HP34401A()
{
	if((m_vm34401A == 0) && (m_testerMode == csc::keOnline))
	{
		m_vm34401A = new CSCHP34401AMeter();
		char strRst[100] = "Unable to read Voltmeter ID!";
		int imax = 100;
		m_vm34401A->getMeterID(strRst,imax);
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), strRst);
		m_vm34401A->dmdInit();
	}
	return m_vm34401A;
}

bool CSCHDVITaskBase::isVMAvailable(voltMeter meter)
{
	switch(meter)
	{
		case HP34401A:
			vm_HP34401A();
			if(m_vm34401A != 0)
			{
				char mid[32];
				m_vm34401A->getMeterID(mid, 32);
				if(strcmp(mid, "HP34401A") == 0)
				{
					return true;
				}
				else if(strcmp(mid, "HP34461A") == 0)
				{
					return true;
				}
				else
				{
					return false;
				}
			}
			break;
		case Agilent3458A:
			vm_AGILENT3458A();
			if(m_vm3458A != 0)
			{
				return m_vm3458A->isDMMAvailable();
			}
			break;
		case None:
		default:
			break;
	}
	return false;
}


CSCDMMInterface* CSCHDVITaskBase::vm_AGILENT3458A()
{
	m_DMMService = CSCDMMService::getInstance();
	if((m_vm3458A == 0) && (m_testerMode == csc::keOnline))
	{
		m_vm3458A = m_DMMService->getDMM("HP3458A");
		if(m_vm3458A != NULL)
		{
			m_vm3458A->dmdInit();
		}
	}
	return m_vm3458A;
}

CSCDMMInterface* CSCHDVITaskBase::getDMM()
{
	m_DMMService = CSCDMMService::getInstance();
	if((m_DMM == 0) && (m_testerMode == csc::keOnline))
	{
		m_DMM = m_DMMService->getDMM();
		if(m_DMM != NULL)
		{
			m_DMM->dmdInit();
		}
	}
	return m_DMM;
}

int CSCHDVITaskBase::runTask()
{
	char timestamp[64];
	char filename[64];
	time_t rawtime;
	struct tm * timeinfo;

	std::vector<int> vSlot;
	DiagSupportLib::GetTargetLocation(vSlot);
	
	m_board = 0;
	
	if (m_boardsParallel)
	{
		m_dlog->DLogTestMessage(1, "\nStarting the test with parallel boards:\n");
	}
	else
	{
		m_dlog->DLogTestMessage(1, "\nStarting the test not parallel!!!\n");
	}

	if((vSlot.size() < 1))
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
		m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
		setAbort();
		return keTR_ABORTED;
	}

	LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
	bool lastTest = false;
	unsigned int i = 0; // loop counter through all boards
	while (!lastTest)
	{
		m_SlotVec.clear();
		if (m_boardsParallel)
		{
			m_boardCount = vSlot.size();
			for (unsigned int i=0; i<vSlot.size(); i++)
			{
				m_SlotVec.push_back(vSlot[i]); // Copy slot vector
			}
		}
		else
		{
			m_boardCount = 1;
			m_board = 0;
			m_SlotVec.push_back(vSlot[i]); // Copy one entry
		}

		//set base class slot numbers
		m_slot = m_SlotVec[m_board];

		//Set up slot number to be used by the datalogger
		DiagSupportLib::SetSlotNumber(m_SlotVec[m_board]);
		CSCInstrumentManager *pIManager = 0;

		try
		{
			if (PhxUtils::isPhoenixSystem())
			{
				//__FIX_ME__  We need some  method of determining if an adapter board
				//is installed on a Phoenix system
				m_DIBPresent = false;
			}
			else
			{
				//This code block looks for the presense of a use loadboard.  There
				//are several HDVI cal and verify tests that will not run if a loadboad
				//is present.

				// check this code om multiple a multiple bucket system (like a D40)
				// double this befor mapping anything else!
				int module;
				translator.systemSlot2physicalCageSlot(m_slot, module);
				int slotDibu(translator.physicalCageSlot2systemSlot(module, 9));
				CSC::Diag::CSCDiagSigGroup *m_cscSigGroup = new CSC::Diag::CSCDiagSigGroup(slotDibu, keInstrumentType_DIBU);
				CSCInstrumentType *InstrumentType = CSCRM_ServicesResMapInterfaceImpl::getInterface()->getInstrumentTypePtr(keInstrumentType_DIBU);
				CSC::Services::Dibu::DIBUType *m_DIBUType= (CSC::Services::Dibu::DIBUType *) InstrumentType;

				csc::UINT32 signalId = m_cscSigGroup->signalIdFor(160, slotDibu);
				CSCDIBStatus dib_stat = m_DIBUType->getDIBStatus(signalId);
				if(dib_stat == DIB_PRESENT)
				{
					m_DIBPresent = true;
				}
				else
				{
					m_DIBPresent = false;
				}

				delete m_cscSigGroup;
			}

			pIManager = CSCInstrumentManager::getIMInstance();

			CSCHDVITaskBase::loadDiagonalResMap(m_SlotVec, 0); // dont load ganged channels by default
			pIManager->initInstruments();
			pIManager->loadInit();
			pIManager->sot();

			m_testerMode = (CSCTesterMode::getInstance())->getTesterMode();

			CSCInstrumentType *pInstrumentType = 0;
			m_inst = 0;
			CSCRM_ServicesResMapInterfaceImpl* pResMapIfImpl = CSCRM_ServicesResMapInterfaceImpl::getInterface();

			pInstrumentType = pResMapIfImpl->getInstrumentTypePtr( csc::keInstrumentType_HDVI );
			m_inst = (CSCHDVIType *)pInstrumentType;

			if (!m_inst)
			{
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "No matching board available!!");
				setAbort();
				return keTR_ABORTED;
			}
			if(!initSlot(m_SlotVec[m_board]))
			{
				msg("No matching board found at slot ")
						<< m_SlotVec[m_board] << " !!" << std::endl;
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), msg().str().c_str());
				setAbort();
				return keTR_ABORTED;
			}
			csc::UINT32 boardrev = inst()->get_ICRevision(slot()) >> 28;
			if(boardrev > HDVI_BOARD_REV_F)
			{
				msg("Unknown Board Hardware Revision: ") << boardrev << " !!" << std::endl << "Aborting." << std::endl;
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), msg().str().c_str());
				setAbort();
				return keTR_ABORTED;
			}
			m_HARDWARE_ID = (hardwareID)boardrev;

			m_dlog->DLogTestMessage(1, msg().str().c_str());

			m_channel =0 ;// GetNumberOfSelectedChannels() ? GetFirstSelectedChannelID() : 0;
			m_signal = channelToSignal(m_channel);

			inst()->disableVISSelectProtection(m_signal);

//SPR 134299 - This command is not available in the Unison environment
//and this system call is causing messages to be displayed in the datalog
//output which are confusing.  The cal/check/verify programs work fine
//without this.
//			char dmmbuf[255];
//			sprintf(dmmbuf,"ThmbConnectDmm %d", iModule);
//			system(dmmbuf);

			m_ResultHeaderShown = false;

			setPass();

			// init the pointers to the DMM interfaces
			m_vm34401A = 0;
			m_vm3458A = 0;
			m_DMM = 0;

			test();

			pIManager->eot();

			if(m_vm34401A > reinterpret_cast<void*>(0))
			{
				delete m_vm34401A;
			}
			m_vm34401A = 0;

			m_vm3458A = 0;
			m_DMM = 0;

			m_CSVDataSet = 0;

			pIManager->initCleanup();
		}
		catch (CSCErrorException &e )
		{
			m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Error:");
			m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), e.getMessage().c_str());
			m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Message:");
			m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "HDVI Fail");
			if(m_vm34401A > reinterpret_cast<void*>(0))
			{
				delete m_vm34401A;
			}
			m_vm34401A = 0;
			if(m_CSVDataSet != 0)
			{
				delete m_CSVDataSet;
			}
			m_CSVDataSet = 0;
			m_vm3458A = 0;
			m_DMM = 0;
			if(pIManager)
			{
			   pIManager->eot();
			   pIManager->initCleanup();
			}
			setAbort();
			return keTR_ABORTED;
		}
		catch (std::domain_error &ex)
		{
			//    output error description
			msg("") << ex.what() << endl;
			msg() << "HDVI Fail";
			m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), msg().str().c_str());
			if(m_vm34401A > reinterpret_cast<void*>(0))
			{
				delete m_vm34401A;
			}
			m_vm34401A = 0;
			m_vm3458A = 0;
			m_DMM = 0;
			if(m_CSVDataSet != 0)
			{
				delete m_CSVDataSet;
			}
			m_CSVDataSet = 0;
			if(pIManager)
			{
				pIManager->initCleanup();
			}
			m_inst = 0;
			setAbort();
			return keTR_ABORTED;
		}

		m_inst = 0;

// SPR128100 should we remove the commented block ?????
		//if(result() == keTR_FAILED)
		//{
		//  return keDCLOG_FAIL;
		//}

		//if(result() == keTR_PASSED)
		//{
		//  return keDCLOG_PASS;
		//}

		//determine if loop test should be repeated
		if (!m_boardsParallel)
		{
			// not parallel, so repeat for next board
			i++;
			if (i >= vSlot.size())
			{
				lastTest = true;
			}
		}
		else
		{
			// parallel, so do not repeat
			lastTest = true;
		}
	} //slot loop

	int hdviStatus = result();
	return hdviStatus;
}  //runTask

bool CSCHDVITaskBase::initSlot(int s)
{
	bool found = false;

	CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
	CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
	for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
		CSCTHConfigMap::SlotConfigMap const &entry(itr->second);
		csc::InstrumentTypeID instrumentType_ID = createInstrumentTypeID(entry.get_m_instrumentType(), 0);
		if (getInstrumentType(instrumentType_ID) == csc::keInstrumentType_HDVI)
		{
			if (s == -1 || s == (int)entry.get_m_slot())
			{
				m_slot = entry.get_m_slot();
				found = true;
				break;
			}
		}
	}
	return found;
}

void CSCHDVITaskBase::wait(double waitTime)			// wait in s
{
	CSCUtil::wait(waitTime);
}


//			keCMD_REPEAT_MEASUREMENT - keep making that measurement until return value is changed.
//			keCMD_STOP  -  put the hardware in safe state and return with keTR_ABORTED;
//			keCMD_CONTINUE - proceed with next measurement;

int CSCHDVITaskBase::ReportMsrmntResult(teTaskResult result)
{
	if(result == keTR_FAILED)
	{
		setFail();
	}
	return CTaskBase::ReportMsrmntResult(result);
}

void CSCHDVITaskBase::dispResultHeaderDbl()
{
	msg("<Slot>,<Chan>,  <Test Nr>,     <Expected>,    <Limit low>,       <Result>,   <Limit high>,\t<PASS||FAIL>,\t<Comments>");
	m_dlog->DLogTestMessage(1, msg().str().c_str());
}

int CSCHDVITaskBase::ReportMsrmntResultOSI( int testINumber,
											const std::string&	testName,
											STI_UNITS			unit,
											double				lowlimit,
											double				actualData,
											double				highlimit,
											std::string			szComment)
{
	teTaskResult cResult   = keTR_PASSED;
	bool result = m_dlog->DLog(testINumber, testName.c_str(),
								   actualData, lowlimit, highlimit, unit,
								   szComment,
								   DiagSupportLib::GetSlotNumber(),
								   channel());
	if (result)
	{
		cResult = keTR_PASSED;
	}
	else
	{
		cResult = keTR_FAILED;
	}

	m_iAction = ReportMsrmntResult(cResult);
	return cResult;
}

int CSCHDVITaskBase::ReportMsrmntResult(	csc::UINT32 testnr,
											csc::UINT32 subtestnr,
											double expected,
											double lowlimit,
											double result,
											double highlimit,
											std::string szComment,
											std::string szUnit,
											ScaleFactors nScaleFactor)
{
	teTaskResult passfail;
	char resbuf[1000];

	if(!m_ResultHeaderShown)
	{
		dispResultHeaderDbl();
		m_ResultHeaderShown = true;
	}

	newMsg();
	sprintf(resbuf, "%6d,%6d,%4u%.7u,%17.9f,%17.9f,%17.9f,%17.9f,\t  ",
		slot(), channel(), testnr, subtestnr, expected, lowlimit, result, highlimit);
	msg() << resbuf;

	if((result >= lowlimit) && (result <= highlimit))
	{
		passfail = keTR_PASSED;
		msg() << "<<<PASS>>>,\t";
	}
	else
	{
		passfail = keTR_FAILED;
		msg() << "<<<FAIL>>>,\t";
		// force a setFail
		setFail();
	}

	msg() << szComment;

	int ret = ReportMsrmntResult(passfail);


	m_dlog->DLogTestMessage(1, msg().str().c_str());

	return ret;
}


double CSCHDVITaskBase::readResitorValueFormFlash(calLoadOptions Resistor)
{
	csc::UINT32 ulTableFactor;
	double dblResistorValue=0.0;
	csc::UINT32 hexValue_0;
	csc::UINT32 hexValue_1;

	switch(Resistor)
	{
		case CALLOAD_62k_Ohm:
			ulTableFactor = 0x100;
			break;
		case CALLOAD_7k5_Ohm:
			ulTableFactor = 0x108;
			break;
		case CALLOAD_1k_Ohm:
			ulTableFactor = 0x110;
			break;
		case CALLOAD_120_Ohm:
			ulTableFactor = 0x118;
			break;
		case CALLOAD_6E8_Ohm:
			ulTableFactor = 0x120;
			break;
		case CALLOAD_4_Ohm:
			ulTableFactor = 0x128;
			break;
		case CALLOAD_880_Ohm:
			ulTableFactor = 0x130;
			break;
		case CALLOAD_107_Ohm:
			ulTableFactor = 0x138;
			break;
		case CALLOAD_2E5_Ohm:
			ulTableFactor = 0x140;
			break;
/*		case CALLOAD_10_Ohm_E:
			ulTableFactor = 0x148;
			break;
		case CALLOAD_10_Ohm_F:
			ulTableFactor = 0x150;
			break;
		case CALLOAD_10_Ohm_G:
			ulTableFactor = 0x158;
			break;
		case CALLOAD_10_Ohm_H:
			ulTableFactor = 0x160;
			break;
*/
		default:
			m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Illegal Resistor option");
			return 1e9;
	}

	hexValue_0 = ReadFlashFactor(1, 0, ulTableFactor);
	hexValue_1 = ReadFlashFactor(1, 0, ulTableFactor+0x4);
	dblResistorValue = hexValue_0 + (((double)hexValue_1) / 65535);
	return dblResistorValue;
}


csc::UINT32 CSCHDVITaskBase::ReadFlashFactor(int iBlock, int iChannel, csc::UINT32 ulHexCalPos)
{
	csc::UINT32 ulBaseAddr,ulReadValue;
	int iTimeout;

	if((iBlock<0)||(iBlock>1))
	{
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "HDVI Flash Write Error: Wrong memory block.");
		return (csc::UINT32)1e6;
	}
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 100);
	// select right block in flash
	inst()->writeReg(slot(), CSCHDVI::REGDEF::CSCHDVI_IC_MemoryBankSelect, (unsigned int)iBlock);

	iTimeout = 5000;
	inst()->readReg(slot(), 0x800014, ulReadValue);
	while(((ulReadValue & 0x1) != 0x0)&&(iTimeout>0))
	{
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 5); // wait 5ms
		iTimeout--;
		inst()->readReg(slot(), 0x800014, ulReadValue);
	}

	if((iChannel<0)||(iChannel>127)) // 127 is the physical end of the memory block, so not the mas number of channel is used here..
	{
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "HDVI Flash Read Error: Wrong channel number.");
		return (csc::UINT32)1e6;
	}

	// calculate right memory position
	ulBaseAddr = 0xA00000 |(iChannel<<10) | ulHexCalPos;	// create address of flash memory position

	inst()->readReg(slot(), ulBaseAddr, ulReadValue);
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 100);

	return ulReadValue;	// done.
}

std::string CSCHDVITaskBase::getBuildDate()
{
	return __DATE__;
}

std::string CSCHDVITaskBase::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 CSCHDVITaskBase::getVersion()
{
	std::string strrev = __CSCHDVITASKBASEVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

int CSCHDVITaskBase::getTestID(int subtest_n)
{
	int tid;
	tid = subtest_n;//test_n * 100000 + subtest_n;
	return tid;
}

///This funciton is to calculate a test ID to match the DMD test IDs in SMC
int CSCHDVITaskBase::getTestID(int test_n, int subtest_n)
{
	int tid = (test_n  * 10000000) + subtest_n;
	return tid;
}

//This function select a board as active board for addressing and logging
void CSCHDVITaskBase::setBoardActive(int board)
{
	if (m_boardsParallel)
	{
		m_board = board;
		m_slot = m_SlotVec[m_board];
		DiagSupportLib::SetSlotNumber(m_SlotVec[m_board]);
	}
}

/**
  *	Check and wait until hdvi is available.
  *
  *
  *
  *	\return	bool when TRUE there is a timeout error
  */
bool CSCHDVITaskBase::waitForHdviReady(void)
{
	int iTimeoutCounter;
	bool blBusyFlag;

	iTimeoutCounter=1000;
	inst()->isBusy(sig(),blBusyFlag);
	while(blBusyFlag&&(iTimeoutCounter>0))
	{
		iTimeoutCounter--;
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);
		inst()->isBusy(sig(),blBusyFlag);
	}

	if(iTimeoutCounter==0)
	{
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "HDVI Timeout!");
		return true;
	}
	else
	{
		return false;
	}
}

void CSCHDVITaskBase::readTemperature(double & vaVbTemp)
{
  inst()->writeReg(slot(), CSCHDVI_VIS_MonitorFeedback, 0x0403 | 0x0804);

  inst()->writeReg(slot(), CSCHDVI_VIS_MeasurementUnit, 0x0600 | 0x2000); //set diagnostic to va
  PhxUtils::DmdBus_waitMicroSecDly(slot(), 1000);
  double va(0.0);
  inst()->measure(sig(), va);

  inst()->writeReg(slot(), CSCHDVI_VIS_MeasurementUnit, 0x0700 | 0x2000); //set diagnostic to vb
  PhxUtils::DmdBus_waitMicroSecDly(slot(), 1000);
  double vb(0.0);
  inst()->measure(sig(), vb);

  // put mon-ref back
  inst()->writeReg(slot(), CSCHDVI_VIS_MonitorFeedback, 0x0000 | 0x0800);

  vaVbTemp = ((int)((va - vb) * 1637 - 221));
}

bool CSCHDVITaskBase::readTemperature(
  double loLimit,
  double hiLimit,
  int dlogId,
  std::string const & dlogMsg)
{
  bool status(true);
  int channel;
  FOR_EACH_SEL_CH(channel) {
    bool chanpass = true;
    setChannel(channel);
    inst()->select(sig());

    CSC::DMD::CSCForceMode origFmode;
    inst()->getForceMode(sig(), origFmode);
    inst()->setForceMode(sig(), VFVM);

    double vaVbTemp(0.0);
    readTemperature(vaVbTemp);
    if (LTXC::Core::TesterBusIf().isSimMode())
      vaVbTemp = 0.0;

    inst()->setForceMode(sig(), origFmode);

    teTaskResult teResult = (teTaskResult)ReportMsrmntResultOSI(
      dlogId + channel,
      getCurrentTaskName(),
      U_deg_C,
      loLimit,
      vaVbTemp,
      hiLimit,
      dlogMsg.c_str());

    if(teResult == keTR_FAILED)
      status = false;
  }
  return status;
}
