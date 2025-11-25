// InstVIS16.cpp: implementation of the CSCInstVIS16 class.
//
//////////////////////////////////////////////////////////////////////

#include "InstVIS16.h"
#include <wx/log.h>

#if !defined(EMULATOR)

#include <iostream>

#include "VIS16Type.h"
#include <vector>

#include <CSCRM_ResMap.h>                    //    CSCRM_ResMap class
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class
#include <CSCRM_ServicesResMapInterfaceImpl.h> //   CSCRM_ServicesResMapIn
#include <map>                               //    STL map class
#include <CInstrumentManager.h>              //    CSCInstrumentManager cl
#include <set>
#include <map>
#include <string>

#define SITE 0
#define VIS16CHANNEL_COUNT 24

using namespace std;
using namespace vis16;
using namespace CSC::DMD;
using namespace csc;

#endif

//#define VISCHNL_DEBUG

//===============================================================================
//              CSCInstVIS16 
//===============================================================================
IMPLEMENT_DYNAMIC_CLASS(CSCInstVIS16, CSCInstrument)

int CSCInstVIS16::m_iInstVIS16s = 0;

CSCInstVIS16::CSCInstVIS16()
{
}

CSCInstVIS16::CSCInstVIS16(unsigned int uiBoaedIndex, int iSlot):
#ifdef EMULATOR
	CSCInstrument(uiBoaedIndex, iSlot),
	m_StMux(StMuxNone),
	m_bStMuxToCalBus(false),
	m_uiDMMToCalSBus(0)
#else
	CSCInstrument(uiBoaedIndex)
#endif
{
	++m_iInstVIS16s;
}

#if defined(DEVICE_DRIVER)

CSCInstVIS16::CSCInstVIS16(unsigned int uiBoaedIndex,
                           const CSCTHConfigMap::SlotConfigMap & slotConfigMap, int iBoardInd):
CSCInstrument(uiBoaedIndex, slotConfigMap),
m_iBoardInd(iBoardInd)
{
	++m_iInstVIS16s;
}
#endif //DEVICE_DRIVER

CSCInstVIS16::~CSCInstVIS16()
{
	--m_iInstVIS16s;
}

#if defined(DEVICE_DRIVER)

CSCVIS16Type* CSCInstVIS16::m_pVIS16Type = 0;

csc::SignalID CSCInstVIS16::channelToSignal(csc::UINT32 channel)
{
	assert(channel>=0 && channel<=32);

	static const csc::SignalID ch[] = { 
		(keInstrumentType_VIS16 << 24) | 0x00,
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
		(keInstrumentType_VIS16 << 24) | 0x20
	};

	return ch[channel] + m_iBoardInd * 100;
}


int CSCInstVIS16::getNumberOfVis16Instruments()
{
	int numOfVis16Inst = 0;
	
    CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
    CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
    for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
        CSCTHConfigMap::SlotConfigMap const &entry(itr->second);
        csc::teInstrumentType instType = entry.get_m_instrumentType ( );
		
        if ( instType == csc::keInstrumentType_VIS16 ) 
			numOfVis16Inst++;
    }
	
    return numOfVis16Inst;
}

void CSCInstVIS16::loadDiagonalResMap()
{
    CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
    CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());

    csc::UINT32 site_count  = 1; //  assumption for unit test
    csc::UINT32 module_count= 4; 
    csc::UINT32 slot_count  = csc::KMAX_SLOT; //  Max of Slot 
                         
   int numOfVis16Inst = getNumberOfVis16Instruments ( );
    CSCRM_ServicesResMapInterfaceImpl* pResMap = CSCRM_ServicesResMapInterfaceImpl::getInterface();
    pResMap->init(numOfVis16Inst, site_count, module_count, slot_count);

    bool bVIS16SetFlag            = false;

    csc::UINT32 brdNum = 0;
    for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
        CSCTHConfigMap::SlotConfigMap const &entry(itr->second);
        csc::InstrumentTypeID instrumentType_ID = createInstrumentTypeID(entry.get_m_instrumentType(), 0);
        csc::UINT32 res_slot = entry.get_m_slot();

        if (csc::keInstrumentType_VIS16 == getInstrumentType(instrumentType_ID)) {
        
            csc::UINT32 resource_ID = (instrumentType_ID & 0xFFFF) << 16;
            csc::UINT32 temp32Buff  = (res_slot & 0xFF ) << 8;
            resource_ID = resource_ID | temp32Buff;
            temp32Buff  = brdNum  & 0xFF;
            resource_ID = resource_ID | brdNum;

            if( bVIS16SetFlag == false ){
                pResMap->getResMap()->addInstrumentType(getInstrumentType(instrumentType_ID), 4000, 0, VIS16CHANNEL_COUNT);
                bVIS16SetFlag = true;
            }
            //  add resource with ID=RESOURCE_ID, Type=INSTRUMENTTYPE_ID at (RES_MODILE, RES_SLOT) location
            pResMap->getResMap()->addResource(resource_ID, getInstrumentType(instrumentType_ID), res_slot);
            
     
            UINT32 uiChannel;
            UINT32 uiSignalID;
            // for the first board found signals start a 0, for the second one
            // they satart at 100.
            // board 0, channel 0 is (keInstrumentType_VIS16 << 16) | 0
            // board 0, channel 15 is (keInstrumentType_VIS16 << 16) | 15
            // board 1, channel 0 is (keInstrumentType_VIS16 << 16) | 100
            // board 1, channel 15 is (keInstrumentType_VIS16 << 16) | 115
            UINT32 uiSignalBase = brdNum * 100;
            cout << "Generating diagonal res map for board " << brdNum << "  slot " << res_slot << endl;
            brdNum++;
            
            for ( uiChannel = 0; uiChannel < 16; ++uiChannel)    {
               uiSignalID = (instrumentType_ID << 16) | (uiChannel + uiSignalBase);
               //pResMap->getResMap()->addSignal(uiSignalID, false, SITE, resource_ID, uiChannel);
               pResMap->getResMap()->addSignal(uiSignalID, SIGTYPE_INOUT, SITE, resource_ID, uiChannel); 
            }

            UINT32 uiSigPos = 16;

            for( uiChannel = 16;uiChannel < 24;++uiChannel) {
               uiSignalID = (instrumentType_ID << 16) | (uiSigPos + uiSignalBase);
               uiSigPos++;
               //pResMap->getResMap()->addSignal(uiSignalID, true, SITE, resource_ID, uiChannel);
               pResMap->getResMap()->addSignal(uiSignalID, SIGTYPE_INOUT, SITE, resource_ID, uiChannel); 
            }

            for( uiChannel = 0;uiChannel < 16;uiChannel+=2) {
               uiSignalID = (instrumentType_ID << 16) | (uiSigPos  + uiSignalBase);
               uiSigPos++;
               pResMap->getResMap()->addSignal(uiSignalID, SIGTYPE_INOUT, SITE, resource_ID, uiChannel); 
               pResMap->getResMap()->addSignal(uiSignalID, SIGTYPE_INOUT, SITE, resource_ID, uiChannel+1); 
               //pResMap->getResMap()->addSignal(uiSignalID, true, SITE, resource_ID, uiChannel);
               //pResMap->getResMap()->addSignal(uiSignalID, true, SITE, resource_ID, uiChannel+1);
            }

            //  add ALL signal group
            uiSignalID = (instrumentType_ID << 16) | (uiSigPos  + uiSignalBase);
            for ( uiChannel = 0; uiChannel < 16; ++uiChannel) {
               // pResMap->getResMap()->addSignal(uiSignalID, true, SITE, resource_ID, uiChannel);
               pResMap->getResMap()->addSignalGroup(uiSignalID, SITE, resource_ID, uiChannel); 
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

int CSCInstVIS16::CreateVIS16Type()
{
	int result = 0;
	
	try{
		loadDiagonalResMap();
		
		// Get VIS pointer and do something.
		CSCRM_ServicesResMapInterfaceImpl* pResMapIfImpl = CSCRM_ServicesResMapInterfaceImpl::getInterface();
		m_pVIS16Type = (CSCVIS16Type*)pResMapIfImpl->getInstrumentTypePtr( csc::keInstrumentType_VIS16 );
	}
	catch (CSCErrorException &e ){
		result = 3;
		cerr <<  e.getMessage().c_str();
		cerr <<  "CSCInstVIS16::CreateVIS16Type() Fail\n";
		exit(0);
	}
	catch (std::domain_error &ex) {
		//    output error description
		cerr << ex.what() << endl;
		cerr << "CSCInstVIS16::CreateVIS16Type() Fail" << endl;
		result = 2;
		exit(0);
	}
	
	return result;
}

#endif


	unsigned int getDMMToCalSBus();
	



//===============================================================================
//              CSCVisChnl 
//===============================================================================

const double CSCVisChnl::sm_dSupplies[] = {24.0, 32.0, 72.0};

const double CSCVisChnl::sm_dRanges[] = {2.0, 6.0, 20.0, 60.0};

const double CSCVisChnl::sm_dDiffVRange[] = {20e-3, 200e-3, 2.0, 10.0};

const double CSCVisChnl::sm_dMeasFilter[] = {-1.0, 0.0, 5e+3, 21e+3};

const double CSCVisChnl::sm_dIRanges[] = {300e-9, 3e-6, 300e-6, 3e-3, 30e-3, 100e-3, 300e-3};

const char* CSCVisChnl::sm_dVRangesStr[4] = 
	{"2 V", "6 V", "20 V", "60 V"};

const char* CSCVisChnl::sm_dIRangesStr[7] = 
	{"300 nA", "3 uA", "300 uA", "3 mA", "30 mA", "100 mA", "300 mA"};



CSCVisChnl::CSCVisChnl(CSCInstVIS16 *pInstVIS16, unsigned int uiChnl):
	m_pInstVIS16(pInstVIS16)
#if defined(EMULATOR)
	,
	m_PosSupp(S24),
	m_NegSupp(S24),
	m_vRange(V6),
	m_dVForce(0.0),
	m_eIRange(I300n),
	m_dIPosClamp(0.0),
	m_dINegClamp(0.0),
	m_OGateHigh(Off),
	m_OGateLow(Off),
	m_VGate(Off),
	m_IGate(Off),
	m_MGate(Off),
	m_SlewRate(Slow),
	m_SettlingTime(Slow),
	m_bLinkFS(false),
	m_bClampFS(false),
	m_eMeasMode(Voltage),
	m_eDiffVRange(DiffV20m),
	m_eMeasFilter(F_1Hz),
	m_Multiple(1),
	m_Periods(1),
	m_dDelay(0.0),
	m_dFequency(0.0),
	m_dVOH(0.0),
	m_dVOL(0.0),
	m_dIOH(0.0),
	m_dIOL(0.0)
#endif
{
#if !defined(EMULATOR)
	m_sigID = pInstVIS16->channelToSignal(uiChnl);
#endif
}

#if !defined(EMULATOR)
CSCVIS16Type * CSCVisChnl::VIS16TypePtr() 
{
	return m_pInstVIS16->VIS16TypePtr();
}
#endif


void CSCVisChnl::setPosSupply(ESupply supp)
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("setPosSupply()");
#endif

	assert(supp >= S24 && supp<= S72);
#if defined(EMULATOR)
	
	m_PosSupp = supp;

#else
	double vPosSupply = sm_dSupplies[supp];
	double vNegSupply = 0.0;

	DMD_TRY

	VIS16TypePtr()->getVNegSupplyRange(m_sigID, vNegSupply);

	VIS16TypePtr()->setSupplyRanges(m_sigID, vPosSupply, vNegSupply);

	DMD_CATCH

#endif
}

CSCVisChnl::ESupply CSCVisChnl::getPosSupply()
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("getPosSupply()");
#endif

#if defined(EMULATOR)
	return m_PosSupp;
#else
	double vSupply = 0.0;

	DMD_TRY

	VIS16TypePtr()->getVPosSupplyRange(m_sigID, vSupply);

	DMD_CATCH


	int i;
	for(i = 0; i < 3 && vSupply != sm_dSupplies[i]; i++);
	assert(i < 3);
	
	return (ESupply)i;
#endif

}

void CSCVisChnl::setNegSupply(ESupply supp)
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("setNegSupply()");
#endif

	assert(supp >= S24 && supp <= S72);

#if defined(EMULATOR)
	
	m_NegSupp = supp;

#else
	double vNegSupply = sm_dSupplies[supp];

	double vPosSupply = 0.0;
	
	DMD_TRY

	VIS16TypePtr()->getVPosSupplyRange(m_sigID, vPosSupply); 

	VIS16TypePtr()->setSupplyRanges(m_sigID, vPosSupply, vNegSupply);

	DMD_CATCH

#endif
}

CSCVisChnl::ESupply CSCVisChnl::getNegSupply()
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("getNegSupply()");
#endif

#if defined(EMULATOR)
	return m_NegSupp;
#else
	double vSupply = 0.0;

	DMD_TRY

	VIS16TypePtr()->getVNegSupplyRange(m_sigID, vSupply);

	DMD_CATCH


	int i;
	for(i = 0; i < 3 && -vSupply != sm_dSupplies[i]; i++);
	assert(i < 3);
	
	return (ESupply)i;
#endif

}


void CSCVisChnl::setVRange(EVRange range)
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("setVRange()");
#endif

#if defined(EMULATOR)
	m_vRange = range;
#else
	double vForce = 0.0;
	double vRange = sm_dRanges[range];

	DMD_TRY

	VIS16TypePtr()->getVForce (m_sigID, vForce);
	
	VIS16TypePtr()->setVForce(m_sigID, vRange, vForce);

	DMD_CATCH

#endif
}

CSCVisChnl::EVRange CSCVisChnl::getVRange()
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("getVRange()");
#endif

#if defined(EMULATOR)
	return m_vRange;
#else
	double vRange = 0.0;

	DMD_TRY

	VIS16TypePtr()->getVRange(m_sigID, vRange);

	DMD_CATCH

    int i;
	for ( i = 0; i < 4 && sm_dRanges[i] != vRange; i++ );

	return (EVRange)i; 
#endif
}

void CSCVisChnl::setVForce(double vForce)
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("setVForce()");
#endif

#if defined(EMULATOR)
	m_dVForce = vForce;
#else
	double vRange = 0;

	DMD_TRY

	VIS16TypePtr()->getVRange(m_sigID, vRange);
	
	VIS16TypePtr()->setVForce(m_sigID, vRange, vForce);

	DMD_CATCH
#endif
}

double CSCVisChnl::getVForce()
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("getVForce()");
#endif

#if defined(EMULATOR)
	return m_dVForce;
#else
	double vForce = 0.0;
	
	DMD_TRY

	VIS16TypePtr()->getVForce (m_sigID, vForce);

	DMD_CATCH

	return vForce;

#endif
}

void CSCVisChnl::setIClampRange(EIRange eRange)
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("setIClampRange()");
#endif

#if defined(EMULATOR)
	m_eIRange = eRange;
#else
	double posClamp = 0.0;
	double negClamp = 0.0;
	
	DMD_TRY

	VIS16TypePtr()->getIPosClamp(m_sigID, posClamp);
	
	VIS16TypePtr()->getINegClamp(m_sigID, negClamp);

	VIS16TypePtr()->setIClamp(m_sigID, sm_dIRanges[eRange], posClamp, negClamp);
	
	DMD_CATCH

#endif
	
}

CSCVisChnl::EIRange CSCVisChnl::getIClampRange()
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("getIClampRange()");
#endif

#if defined(EMULATOR)
	return m_eIRange;
#else
	double iRange = 0.0;

	DMD_TRY

	VIS16TypePtr()->getIClampRange (m_sigID, iRange);

	DMD_CATCH
    
	int i;
	for ( i = 0; i < 7 && sm_dIRanges[i] != iRange; i++ );

	return (EIRange)i; 

#endif
}

void CSCVisChnl::setIPosClamp(double clamp)
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("setIPosClamp()");
#endif

#if defined(EMULATOR)
	m_dIPosClamp = clamp;
#else
	double iRange = 0.0;
	double negClamp = 0.0;
	
	DMD_TRY

	VIS16TypePtr()->getIClampRange (m_sigID, iRange);
	
	VIS16TypePtr()->getINegClamp(m_sigID, negClamp);

	VIS16TypePtr()->setIClamp(m_sigID, iRange, clamp, negClamp);
	
	DMD_CATCH

#endif
}

double CSCVisChnl::getIPosClamp()
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("getIPosClamp()");
#endif

#if defined(EMULATOR)
	return m_dIPosClamp;
#else
	double clamp;

	DMD_TRY

	VIS16TypePtr()->getIPosClamp(m_sigID, clamp);

	DMD_CATCH

	return clamp;
#endif
}

void CSCVisChnl::setINegClamp(double clamp)
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("setINegClamp()");
#endif

#if defined(EMULATOR)
	m_dINegClamp = clamp;
#else
	double iRange = 0.0;
	double posClamp = 0.0;
	
	DMD_TRY

	VIS16TypePtr()->getIClampRange (m_sigID, iRange);
	
	VIS16TypePtr()->getIPosClamp(m_sigID, posClamp);

	VIS16TypePtr()->setIClamp(m_sigID, iRange, posClamp, clamp);
	
	DMD_CATCH

#endif
}


double CSCVisChnl::getINegClamp()
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("getINegClamp()");
#endif

#if defined(EMULATOR)
	return m_dINegClamp;
#else
	double clamp;

	DMD_TRY

	VIS16TypePtr()->getINegClamp(m_sigID, clamp);

	DMD_CATCH

	return clamp;
#endif
}

void CSCVisChnl::setOGateHigh(EGateState state)
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("setOGateHigh()");
#endif

#if defined(EMULATOR)
	m_OGateHigh = state;
#else
	DMD_TRY

	VIS16TypePtr()->setOGateHigh(m_sigID, (vis16::CSCVIS16GateState) (state + 1));

	DMD_CATCH
#endif
}

CSCVisChnl::EGateState CSCVisChnl::getOGateHigh()
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("getOGateHigh()");
#endif

#if defined(EMULATOR)
	return m_OGateHigh;
#else
	enum vis16::CSCVIS16GateState state;

	DMD_TRY

	VIS16TypePtr()->getOGateHigh(m_sigID, state);

	DMD_CATCH

	return (EGateState)(state - 1);
#endif
}


void CSCVisChnl::setOGateLow(EGateState state)
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("setOGateLow()");
#endif

#if defined(EMULATOR)
	m_OGateLow = state;
#else
	DMD_TRY

	VIS16TypePtr()->setOGateLow(m_sigID, (vis16::CSCVIS16GateState) (state + 1));

	DMD_CATCH
#endif
}

CSCVisChnl::EGateState CSCVisChnl::getOGateLow()
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("getOGateLow()");
#endif

#if defined(EMULATOR)
	return m_OGateLow;
#else
	enum vis16::CSCVIS16GateState state;

	DMD_TRY

	VIS16TypePtr()->getOGateLow(m_sigID, state);

	DMD_CATCH

	return (EGateState)(state - 1);
#endif
}


void CSCVisChnl::setVGate(EGateState state)
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("setVGate()");
#endif

#if defined(EMULATOR)
	m_VGate = state;
#else
	DMD_TRY

	VIS16TypePtr()->setVIGates(m_sigID, (vis16::CSCVIS16GateState) (state + 1), vis16::DNC);

	DMD_CATCH
#endif
}

CSCVisChnl::EGateState CSCVisChnl::getVGate()
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("getVGate()");
#endif

#if defined(EMULATOR)
	return m_VGate;
#else
	enum vis16::CSCVIS16GateState state;

	DMD_TRY

	VIS16TypePtr()->getVGate(m_sigID, state);

	DMD_CATCH

	return (EGateState)(state - 1);
#endif
}

void CSCVisChnl::setIGate(EGateState state)
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("setIGate()");
#endif

#if defined(EMULATOR)
	m_IGate = state;
#else
	DMD_TRY

	VIS16TypePtr()->setVIGates(m_sigID, vis16::DNC, (vis16::CSCVIS16GateState) (state + 1));

	DMD_CATCH
#endif
}

CSCVisChnl::EGateState CSCVisChnl::getIGate()
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("getIGate()");
#endif

#if defined(EMULATOR)
	return m_IGate;
#else
	enum vis16::CSCVIS16GateState state;

	DMD_TRY

	VIS16TypePtr()->getIGate(m_sigID, state);

	DMD_CATCH

	return (EGateState)(state - 1);
#endif
}

void CSCVisChnl::setMGate(EGateState state)
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("setMGate()");
#endif

#if defined(EMULATOR)
	m_MGate = state;
#else
	DMD_TRY

	VIS16TypePtr()->setMGate(m_sigID, (vis16::CSCVIS16GateState) (state + 1));

	DMD_CATCH
#endif
}

CSCVisChnl::EGateState CSCVisChnl::getMGate()
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("getMGate()");
#endif

#if defined(EMULATOR)
	return m_MGate;
#else
	enum vis16::CSCVIS16GateState state;

	DMD_TRY

	VIS16TypePtr()->getMGate(m_sigID, state);

	DMD_CATCH

	return (EGateState)(state - 1);
#endif
}

void CSCVisChnl::setSlewRate(ETiming rate)
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("setSlewRate()");
#endif

#if defined(EMULATOR)
	m_SlewRate = rate;
#else
	DMD_TRY

	VIS16TypePtr()->setSlewRate(m_sigID, (vis16::CSCVIS16Timing)(rate + 1));

	DMD_CATCH
#endif
}

CSCVisChnl::ETiming CSCVisChnl::getSlewRate()
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("getSlewRate()");
#endif

#if defined(EMULATOR)
	return m_SlewRate;
#else
	CSCVIS16Timing rate;

	DMD_TRY

	VIS16TypePtr()->getSlewRate(m_sigID, rate);

	DMD_CATCH

	return (ETiming)(rate - 1);
#endif
}

void CSCVisChnl::setSettlingTime(ETiming rate)
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("setSettlingTime()");
#endif

#if defined(EMULATOR)
	m_SettlingTime = rate;
#else
	DMD_TRY

	VIS16TypePtr()->setSettlingTime(m_sigID, (vis16::CSCVIS16Timing)(rate));

	DMD_CATCH
#endif
}

CSCVisChnl::ETiming CSCVisChnl::getSettlingTime()
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("getSettlingTime()");
#endif

#if defined(EMULATOR)
	return m_SettlingTime;
#else
	CSCVIS16Timing rate;

	DMD_TRY

	VIS16TypePtr()->getSettlingTime(m_sigID, rate);

	DMD_CATCH

	return (ETiming)rate;
#endif
}

void CSCVisChnl::setLinkFS(bool bLinkFS)
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("setLinkFS()");
#endif

#if defined(EMULATOR)
	m_bLinkFS = bLinkFS;
#else
	DMD_TRY

	bLinkFS ? 
	VIS16TypePtr()->linkFS(m_sigID) : 
	VIS16TypePtr()->unlinkFS(m_sigID);

	DMD_CATCH
#endif
}

bool CSCVisChnl::getLinkFS()
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("getLinkFS()");
#endif

#if defined(EMULATOR)
	return m_bLinkFS;
#else
	bool bLinkFS = false;
	
	DMD_TRY

	VIS16TypePtr()->getLinkFS(m_sigID, bLinkFS);

	DMD_CATCH

	return bLinkFS;
#endif
}
void CSCVisChnl::setClampFS(bool bClampFS)
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("setClampFS()");
#endif

#if defined(EMULATOR)
	m_bClampFS = bClampFS;
#else
	DMD_TRY

	VIS16TypePtr()->setClampFS(m_sigID, bClampFS);

	DMD_CATCH
#endif
}

bool CSCVisChnl::getClampFS()
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("getClampFS()");
#endif

#if defined(EMULATOR)
	return m_bClampFS;
#else
	bool bClampFS = false;
	
	DMD_TRY

	VIS16TypePtr()->getClampFS(m_sigID, bClampFS);

	DMD_CATCH

	return bClampFS;
#endif
}

//////////////////////////////////////////////////////////////////////

void CSCVisChnl::setMeasMode(EMeasMode source)
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("setMeasMode()");
#endif

#if defined(EMULATOR)
	m_eMeasMode = source;
#else
	DMD_TRY

	VIS16TypePtr()->setMeasMode(m_sigID, (vis16::CSCVIS16MeasMode) source);

	DMD_CATCH
#endif
}

CSCVisChnl::EMeasMode CSCVisChnl::getMeasMode()
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("getMeasMode()");
#endif

#if defined(EMULATOR)
	return m_eMeasMode;
#else
	vis16::CSCVIS16MeasMode source;

	DMD_TRY

	VIS16TypePtr()->getMeasMode(m_sigID, source);

	DMD_CATCH

	return (EMeasMode)source;
#endif
}
void CSCVisChnl::setDiffVMRange(EDiffVRange range)
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("setDiffVMRange()");
#endif

#if defined(EMULATOR)
	m_eDiffVRange = range;
#else
	DMD_TRY

	VIS16TypePtr()->setDiffVMRange(m_sigID, sm_dDiffVRange[range]);

	DMD_CATCH
#endif
}

CSCVisChnl::EDiffVRange CSCVisChnl::getDiffVMRange()
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("getDiffVMRange()");
#endif

#if defined(EMULATOR)
	return m_eDiffVRange;
#else
	double range = 0.0;

	DMD_TRY

	VIS16TypePtr()->getDiffVMRange(m_sigID, range);

	DMD_CATCH

    int i;
	for ( i = 0; i < 4 && sm_dDiffVRange[i] != range; i++ );

	return (EDiffVRange) i;
#endif
}

void CSCVisChnl::setMeasFilter(EMeasFilter eMeasFilter)
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("setMeasFilter()");
#endif

#if defined(EMULATOR)
	m_eMeasFilter = eMeasFilter;
#else
	DMD_TRY

	VIS16TypePtr()->setMeasFilter(m_sigID, sm_dMeasFilter[eMeasFilter]); 

	DMD_CATCH
#endif
}

CSCVisChnl::EMeasFilter CSCVisChnl::getMeasFilter()
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("getMeasFilter()");
#endif

#if defined(EMULATOR)
	return m_eMeasFilter;
#else
	
	double filter = 0.0;

	DMD_TRY

	VIS16TypePtr()->getMeasFilter(m_sigID, filter);

	DMD_CATCH

	int i;
	for ( i = 0; i < 4 && sm_dMeasFilter[i] != filter; i++ );

	return (EMeasFilter) i; 
	
#endif
}

void CSCVisChnl::setMultiple(csc::UINT32 sampleCount)
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("setMultiple()");
#endif

#if defined(EMULATOR)
	m_Multiple = sampleCount;
#else
	DMD_TRY

	VIS16TypePtr()->setMultiple(m_sigID, sampleCount);

	DMD_CATCH
#endif
}

csc::UINT32 CSCVisChnl::getMultiple()
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("getMultiple()");
#endif

#if defined(EMULATOR)
	return m_Multiple;
#else
	csc::UINT32 sampleCount = 0;

	DMD_TRY

	VIS16TypePtr()->getMultiple(m_sigID, sampleCount); 

	DMD_CATCH

	return sampleCount;
#endif
}

void CSCVisChnl::setPeriods(csc::UINT32 periodCount)
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("setPeriods()");
#endif

#if defined(EMULATOR)
	m_Periods = periodCount;
#else

	DMD_TRY

	VIS16TypePtr()->setPeriods(m_sigID, periodCount); 

	DMD_CATCH
#endif
}

csc::UINT32 CSCVisChnl::getPeriods()
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("getPeriods()");
#endif

#if defined(EMULATOR)
	return m_Periods;
#else
	csc::UINT32 periodCount = 0;

	DMD_TRY

	VIS16TypePtr()->getPeriods(m_sigID, periodCount); 

	DMD_CATCH

	return periodCount; 
#endif
}

void CSCVisChnl::setDelay(double delay)
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("setDelay()");
#endif

#if defined(EMULATOR)
	m_dDelay = delay;
#else
	
	DMD_TRY
	
	VIS16TypePtr()->setDelay(m_sigID, delay);
	
	DMD_CATCH
#endif
}

double CSCVisChnl::getDelay()
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("getDelay()");
#endif

#if defined(EMULATOR)
	return m_dDelay;
#else
	double delay = 0.0;

	DMD_TRY

	VIS16TypePtr()->getDelay(m_sigID, delay);

	DMD_CATCH

	return delay;
#endif
}

void CSCVisChnl::setSampleFrequency(double frequency)
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("setSampleFrequency()");
#endif

#if defined(EMULATOR)
	m_dFequency = frequency;
#else
	DMD_TRY

	VIS16TypePtr()->setSampleFrequency(m_sigID, frequency);

	DMD_CATCH
#endif
}

double CSCVisChnl::getSampleFrequency()
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("getSampleFrequency()");
#endif

#if defined(EMULATOR)
	return m_dFequency;
#else
	double frequency = 0.0;
	DMD_TRY
	VIS16TypePtr()->getSampleFrequency(m_sigID, frequency);
	DMD_CATCH
	
	return frequency;
#endif
}

double CSCVisChnl::Measure()
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("Measure()");
#endif

	double dMeas = 0.0;

#if !defined(EMULATOR)
	DMD_TRY

	// 1.
	VIS16TypePtr()->setExtMeasTrigger(m_sigID, T_Soft);
	
	// 2.
	VIS16TypePtr()->trigger(m_sigID, 0xFF);

	// 3.
	// site -> ???
	double timeoutS(0.01);
	bool measureCompleted(false);
	VIS16TypePtr()->getMeasuredValue( m_sigID, 0, timeoutS, dMeas, measureCompleted);
	cerr << "CSCVisChnl::Measure() getMeasuredValue() timed out" << endl;

	DMD_CATCH
#endif

	return dMeas;
}
/////////////////////////////////////////////////////////

void CSCVisChnl::setVOH(wxString strRange, double voh)
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("setVOH()");
#endif

#if defined(EMULATOR)
	m_dVOH = voh;
#else
	DMD_TRY

	int i;
	for(i=0; i < 4  && strRange!=sm_dVRangesStr[i]; i++);

	VIS16TypePtr()->setVLimitHi(m_sigID, voh, sm_dRanges[i]);

	DMD_CATCH
#endif
}

double CSCVisChnl::getVOH()
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("getVOH()");
#endif

#if defined(EMULATOR)
	return m_dVOH;
#else
	double voh = 0.0;

	DMD_TRY

	voh = VIS16TypePtr()->getVLimitHi(m_sigID);
	
	DMD_CATCH
	
	return voh;
#endif
}

void CSCVisChnl::setVOL(wxString strRange, double vol)
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("setVOL()");
#endif

#if defined(EMULATOR)
	m_dVOL = vol;
#else

	int i;
	for(i=0; i < 4  && strRange!=sm_dVRangesStr[i]; i++);

	DMD_TRY

	VIS16TypePtr()->setVLimitLo(m_sigID, vol, sm_dRanges[i]);

	DMD_CATCH
#endif
}

double CSCVisChnl::getVOL()
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("getVOL()");
#endif

#if defined(EMULATOR)
	return m_dVOL;
#else
	double vol = 0.0;

	DMD_TRY

	vol = VIS16TypePtr()->getVLimitLo(m_sigID);
	
	DMD_CATCH
	
	return vol;
#endif
}

void CSCVisChnl::setIOH(wxString strRange, double ioh)
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("setIOH()");
#endif

#if defined(EMULATOR)
	m_dIOH = ioh;
#else
	int i;
	for(i=0; i < 4  && strRange!=sm_dIRangesStr[i]; i++);

	DMD_TRY

	VIS16TypePtr()->setILimitHi(m_sigID, ioh, sm_dIRanges[i]);

	DMD_CATCH
#endif
}

double CSCVisChnl::getIOH()
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("getIOH()");
#endif

#if defined(EMULATOR)
	return m_dIOH;
#else
	double ioh = 0.0;

	DMD_TRY

	ioh = VIS16TypePtr()->getILimitHi(m_sigID);
	
	DMD_CATCH
	
	return ioh;
#endif
}

void CSCVisChnl::setIOL(wxString strRange, double iol)
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("setIOL()");
#endif

#if defined(EMULATOR)
	m_dIOL = iol;
#else
	int i;
	for(i=0; i < 4  && strRange!=sm_dIRangesStr[i]; i++);

	DMD_TRY

	VIS16TypePtr()->setILimitLo(m_sigID, iol, sm_dIRanges[i]);

	DMD_CATCH
#endif
}

double CSCVisChnl::getIOL()
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("getIOL()");
#endif

#if defined(EMULATOR)
	return m_dIOL;
#else
	double iol = 0.0;

	DMD_TRY

	iol = VIS16TypePtr()->getILimitLo(m_sigID);
	
	DMD_CATCH
	
	return iol;
#endif
}

unsigned int CSCVisChnl::getCompState()
{
#ifdef VISCHNL_DEBUG
	wxLogDebug("getCompState()");
#endif

#if defined(EMULATOR)
	return 0xA;
#else
	csc::UINT32 compStateMask = 0;
	
	DMD_TRY

	CSC::DMD::CSCCompareState vCmp, iCmp;
		
	vCmp = VIS16TypePtr()->getVComp(m_sigID, 0);
	iCmp = VIS16TypePtr()->getIComp(m_sigID, 0);
	
	if(vCmp == CMPSTATE_H) {
	   compStateMask += 3;
	} else if(vCmp == CMPSTATE_Z) {
	   compStateMask += 2;
	}
   if(iCmp == CMPSTATE_H) {
	   compStateMask += 12;
	} else if(iCmp == CMPSTATE_Z) {
	   compStateMask += 8;
	}
	DMD_CATCH
	
	return compStateMask;
#endif

}

