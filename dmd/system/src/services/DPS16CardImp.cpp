//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: DPS16CardImp.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	July 16, 2003
//
// Author: Karen Shi
//
// Description: This is the implementation class for DPS16 instrument.
//               Each Instnace represents one DPS16 board.
//
// Revision
//
// 07/07/03 KS Initial.
//
//-------------------------------------------------------------------

#include <unistd.h>
#include <sstream>
#include <algorithm>
#include <map>

#include "DPS16CardImp.h"
#include "CSCTracer.h"
#include "OutputImpl.h"
#include "CSCRM_ServicesResMapInterfaceImpl.h"
#include "UtilImpl.h"

#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo

//#define DPSDEBUG_TIME
#ifdef DPSDEBUG_TIME
#include "cosmlib/numeric/EngValue.h"
#endif

using namespace dps16;
using namespace CSC::DMD;
using namespace Dps16Cal;
using namespace LTXC;

//#define DPSDEBUG 1

namespace {
  csc::UINT32 BI_MAJOR_REV_SITE_OFFSET_SUPPORT = 2;// -> designRev major 2 is fpga introducing site offset support;
  bool regWriteWaitForSeq = true;
}

// The bit weight to calculate ADC raw data to be double
std::map<MeasSource,double> CSCDPS16CardImp::m_bitWeight;
    
// The bit offset to calculate ADC raw data to be double
std::map<dps16::MeasSource,double> CSCDPS16CardImp::m_bitOffset;

std::map<csc::Channel,csc::Channel> CSCDPS16CardImp::m_virtualChnlToControlingChnlMap;

std::map<csc::Channel,csc::SignalID> CSCDPS16CardImp::m_virtualChnlToInternalSigGroupIdMap;

std::map<csc::SignalID, VectorOfChannels*> CSCDPS16CardImp::m_InternalSigGroupIdToVirtualChnlsMap;

//##ModelId=3F15BF6E02AB
CSCDPS16CardImp::CSCDPS16CardImp() :
  CSCCardImpBase(),
  m_BIMajorRev(BI_MAJOR_REV_SITE_OFFSET_SUPPORT)
{
    m_uiInstrumentType = csc::keInstrumentType_DPS16;
    // the private construct, protected from being called
}

//##ModelId=3FBD6FA60138
CSCDPS16CardImp::CSCDPS16CardImp(Core::InstrumentInfo const *instInfo, csc::UINT32 slot, std::string resName) : 
  CSCCardImpBase(instInfo, slot, csc::keInstrumentType_DPS16, resName),
  m_BIMajorRev(BI_MAJOR_REV_SITE_OFFSET_SUPPORT)
{
    // setup the default template ID
    m_templateID = 0;

    m_startOfFreeSeqInstruction  = 0;

    m_dpsConnectState            = 0;

    m_pRsMap = CSCRM_ServicesResMapInterfaceImpl::getInterface()->getResMapInterface ( );

    csc::teOnlineMode thOnLineMode  = CSCTHConfigMap::getInstance()->get_THConfigMode();
     
    memset ( m_qualifiedSites, 0, sizeof( m_qualifiedSites ) );

    csc::UINT32 revBI;
    waitForSequencer();
    readReg(dps16::dpsRArrayRevReg, revBI, 0);
    if (thOnLineMode == csc::keOnline) // offline: BI major is default (2)
      m_BIMajorRev = revBI & 0xFF; // only store major
    //std::cout<<"// DPS16 FPGA BI version reg adr=0x"<<dps16::dpsRArrayRevReg<<", data=0x"<<std::hex<<revBI<<std::dec<<" ->SW BI major version="<<m_BIMajorRev<<std::endl;
    //m_BIMajorRev = (instInfo->getInstr().getModule("DPS16").getFpga("DPS16_BI").getDesignRev() & 0xFF0000) >> 16; //not working, no fpga found, why?
    //std::cout<<"\n// DPS16 FPGA BI major version="<<m_BIMajorRev<<std::endl;

    initializeSampleArray ( );

    setDefaultCal ( );

    setBitWeightAndOffsetOfAdc ( thOnLineMode );

    // load Cal data if on-line and not defined DMD_DPS_USEDEFCAL
    if( thOnLineMode == csc::keOnline && getenv("DMD_DPS_USEDEFCAL") == NULL){
	loadCalData();
    } else {
	CSCWarningDPSNoCalDataException e;
	CSCOutputImpl *msgStream = CSCOutputImpl::getInstance();
	msgStream->output(csc::Warning_T, e.getMessage().c_str(), m_uiSlot);
    }

    for ( int dps = 0 ; dps < dps16::numPhysicalDPS; ++dps ) {
	m_iRange[ dps ]     = IRange_NotSet;
	m_iddqIRange[ dps ] =  IRange_NotSet;
    }

    buildInternalSignalMaps ( );

    regWriteWaitForSeq = true;
    if ( getenv ( "DMD_DPS16_DONT_WAIT_SEQ" ) != 0 ) regWriteWaitForSeq = false;

}

//##ModelId=3F15C090036B
CSCDPS16CardImp::~CSCDPS16CardImp()
{
    clearSigIdToChannelsMap ( );
}

// CSC00036457
void CSCDPS16CardImp::clearVirtualChnlsMap()
{
    std::map<csc::SignalID, VectorOfChannels*>::iterator itor;

    for ( itor = m_InternalSigGroupIdToVirtualChnlsMap.begin ( );
			itor != m_InternalSigGroupIdToVirtualChnlsMap.end ( ); ++ itor ) {
	delete itor->second;
    }

	m_InternalSigGroupIdToVirtualChnlsMap.clear();
	m_virtualChnlToInternalSigGroupIdMap.clear();
	m_virtualChnlToControlingChnlMap.clear();
}

void CSCDPS16CardImp::initializeSampleArray ( )
{
    // initialize the number of sample array
    for (int i = 0; i < dps16::numOfADCParamSetup; i++) {
	m_numOfSampleArray[i] = dps16::defaultNumOfSamples;
	m_sampleIntervalArray[i] = dps16::defaultSampleInterval;
	m_ADCDelayArray[i] = dps16::defaultADCDelay;
    }
}

void CSCDPS16CardImp::setDefaultCal ( )
{
    for (int dps = 0; dps < dps16::numPhysicalDPS; ++dps) {
	m_VForceCalDacGain[ dps ] = 0x7f;
	m_VForceCalDacOffset[ dps ] = 0x7f;

	m_IClampDacGain[ dps ]   = m_defaultIClampGain;
	m_IClampDacOffset[ dps ] = dps16::m_defaultIClampOffset;

	for (int s = 0; s < dps16::maxSegment; s++) {
	    for (int j = 0; j < dps16::MeasSrcCalEnd+1; j++) {
		m_ADCgain[dps][j][s] = 1;
		m_ADCOffset[dps][j][s] = 0;
		m_ADCBoundary[dps][j][s] = dps16::boundaryMax2A;
	    }       
	}
    }
}

void CSCDPS16CardImp::setBitWeightAndOffsetOfAdc ( csc::teOnlineMode thOnLineMode )
{
    if ( m_bitWeight.size ( ) == 0 ) {

	// the bit weight of the adc is delta v / ( 2 ^ numberOfBits ) * 4
	// in our case delta v = ( 0.87 + 5.8 ).
	// NumberOfBits is the number of bits the adc has. in this case 16 bits.
	// the * 4 is because the dps fpga adds two bits of 0 at the end 
	// of the lsb of the adc value.
	double bitWeight = ( dps16::adcMaxVoltage - dps16::adcMinVoltage ) / ( 0xFFFF * 4 );

	m_bitWeight[dps16::V_MEAS_4V]      = bitWeight / 2 ;
	m_bitWeight[dps16::V_REF_4V]       = bitWeight / 2 ;
	m_bitWeight[dps16::V_MEAS_RCAL_4V] = bitWeight / 2 ;

	m_bitWeight[dps16::V_MEAS_8V]      = bitWeight     ;
	m_bitWeight[dps16::V_REF_8V]       = bitWeight     ;
	m_bitWeight[dps16::V_MEAS_RCAL_8V] = bitWeight     ;

	m_bitWeight[dps16::I_MEAS]         = bitWeight / 2 ;

	if( thOnLineMode == csc::keOnline ){
	    m_bitOffset[dps16::V_MEAS_4V]      = dps16::adcMinVoltage / 2 ;
	    m_bitOffset[dps16::V_REF_4V]       = dps16::adcMinVoltage / 2 ;
	    m_bitOffset[dps16::V_MEAS_RCAL_4V] = dps16::adcMinVoltage / 2 ;

	    m_bitOffset[dps16::V_MEAS_8V]      = dps16::adcMinVoltage     ;
	    m_bitOffset[dps16::V_REF_8V]       = dps16::adcMinVoltage     ;
	    m_bitOffset[dps16::V_MEAS_RCAL_8V] = dps16::adcMinVoltage     ;

	    m_bitOffset[dps16::I_MEAS]         = dps16::adcMinVoltage / 2 ;
	} else {
	    m_bitOffset[dps16::V_MEAS_4V]      = 0;
	    m_bitOffset[dps16::V_REF_4V]       = 0;
	    m_bitOffset[dps16::V_MEAS_RCAL_4V] = 0;

	    m_bitOffset[dps16::V_MEAS_8V]      = 0;
	    m_bitOffset[dps16::V_REF_8V]       = 0;
	    m_bitOffset[dps16::V_MEAS_RCAL_8V] = 0;

	    m_bitOffset[dps16::I_MEAS]         = 0;
	}
    }
}

void CSCDPS16CardImp::buildInternalSignalMaps ( ) 
{
    buildInternalSysGroupMap ( );

    buildVirtualChnlToCtrlingChnlMap ( );

    m_SigIdToChannelsMap = m_InternalSigGroupIdToVirtualChnlsMap;
}

/**************************************************************
 *
 * This routine builds a map that maps a virtual channel to 
 *    its controlling real dps channel number. 
 *
 * There are 30 virtual dps channels on the dps board. 
 *    Of these 16 are real dps. 14 are virtual channels.
 *    The 14 virtual channels are used for ganging.
 *    Ganging is ued to create higher current rated dps by 
 *    tying two or more dps together. The 4 amp mode gangs 
 *    2 dps together the 8 amp gangs 4 dps together and the 
 *    16 amp gangs 8 dps together.
 *
 * In the virtual ganged channels the dps with the lowest
 *     number is defined as the controlling dps channel.
 *
 * Channels are counted from 0 to 29.
 *
 * For examples :
 *
 * virtual chnl  dps ganged     current rating    ctrling chnl
 *    16          0,1               4                0
 *    17          2,3               4                2
 *    24          0,1,2,3           8                0
 *    25          4,5,6,7           8                4
 *    28          0,1,2,3,4,5,6,7   16               0
 * 
 */
void CSCDPS16CardImp::buildVirtualChnlToCtrlingChnlMap ( ) 
{
    if ( m_virtualChnlToControlingChnlMap.size ( ) != 0 ) return;

    for ( csc::Channel virtualChnl = 0; virtualChnl < 30; ++virtualChnl ) {
	csc::Channel ctrlingChnl;
        if ( virtualChnl < 16) {
            ctrlingChnl = virtualChnl;
        } else if ( virtualChnl < 24) {
            ctrlingChnl = (virtualChnl - 16) * 2;
        } else if ( virtualChnl < 28) {
            ctrlingChnl = (virtualChnl - 24) * 4;
        } else {
            ctrlingChnl = (virtualChnl - 28) * 8;
        }
	m_virtualChnlToControlingChnlMap [ virtualChnl ] = ctrlingChnl;
    }
}

/**************************************************************
 *
 * This routine builds two maps.
 *
 *   1) A map that maps a virtual channel to its internal Signal 
 *      id.
 *      For the purpose of this map the virtual channels are 
 *         defined  as the 30 dps virtual channnels and what 
 *         ever number of channels we need to create and address 
 *         a group of channels at the same time. For example 
 *         virtual channel allChnlsVirtualChannel is used to 
 *         address all channels.
 *
 *   2) A map that maps a signal id to a vector that holds the 
 *      virtual channles that are associated with that signal id.
 *
 *   The internal Signal Ids are created to make sure we can 
 *       address each dps sperately as well as a group. 
 *       The signal id is made up of two parts
 *          A) an index into the the dps group table
 *          B) the instrument type. 
 *
 * The group table is a memory in the dps.
 *   It is used to control the dps that the user wants to talk
 *   to. Each entry is 30 bits wide, one bit for each virtual dps. 
 *   A bit set to 1 in a table entry enables the corresponding dps
 *   when a message is sent to the dps. 
 *   When a message is sent to the dps the signal id is an index into 
 *   this table.
 */
void CSCDPS16CardImp::buildInternalSysGroupMap ( )
{
    // if the table is already created there is nothing to do
    if ( m_virtualChnlToInternalSigGroupIdMap.size ( )  != 0 ) return;
	
    csc::UINT32 sigID =  StartOfDpsInternalSysGroup | (csc::keInstrumentType_DPS16 << 24);

    for ( int virtualChnl = 0 ; virtualChnl < DpsSysInternalNumberOfSigGroups ; 
	  ++virtualChnl, ++sigID ) {

	// create the map from virtual channel to signal id
	m_virtualChnlToInternalSigGroupIdMap[ virtualChnl ] = sigID;
	
	// create the channels that are associated with the signal group.
	m_InternalSigGroupIdToVirtualChnlsMap[  sigID ] = new VectorOfChannels( );

	VectorOfChannels* pChnls = m_InternalSigGroupIdToVirtualChnlsMap[  sigID ];

	if ( allChnlsVirtualChannel == virtualChnl ) {
	    for ( int chnl = 0 ; chnl < 30; chnl ++ ) {
		pChnls->push_back ( chnl );
	    }
	} else {
	    pChnls->push_back ( virtualChnl );
	}
    }
}

/**************************************************************
 * This routine 
 *
 */
//##ModelId=4035690E00BE
void CSCDPS16CardImp::loadSysInitResource()
{
    loadInternalSysGroup ( );

    csc::UINT32 siteMap [ 1 ];
    siteMap [ 0 ] = allChnlsDPSGroupFlag;

    bool loadSysInternalSectionOk = true;
    setSiteMap( loadIntSiteNumber, 1, siteMap, loadSysInternalSectionOk );
}


/**************************************************************
 * This routine 
 *
 */
void CSCDPS16CardImp::loadInternalSysGroup ( )
{
    //
    // load sys init signal ID that maps to DPS 0 to 29
    //
    csc::UINT32 sigGroupTable[ dps16::DpsSysInternalNumberOfSigGroups ];

    std::map<csc::Channel,csc::SignalID>::iterator itor = 
	m_virtualChnlToInternalSigGroupIdMap.begin ( );

    for ( ; itor != m_virtualChnlToInternalSigGroupIdMap.end ( ); ++itor ) {

	int sigId = itor->second ;
	int groupTableIndex = ( sigId & 0x3FF ) - StartOfDpsInternalSysGroup;

	VectorOfChannels* pChnls = m_InternalSigGroupIdToVirtualChnlsMap[ sigId ];
	VectorOfChannels::iterator chnlItor = pChnls->begin ( );

	int groupMask = 0;
	for ( ; chnlItor != pChnls->end ( ); ++chnlItor ) {
	    groupMask |= 1 << *chnlItor;
	}

	sigGroupTable[ groupTableIndex ] = groupMask;
    }

    bool loadSysInternalSectionOk = true;
    setSigGrpMap( StartOfDpsInternalSysGroup, DpsSysInternalNumberOfSigGroups,
		  sigGroupTable, loadSysInternalSectionOk );

}

//##ModelId=4091A7BF038C
void CSCDPS16CardImp::loadHardwareCalDAC()
{
    for (int dpsNum = 0; dpsNum < dps16::numPhysicalDPS; ++dpsNum ) {
	writeCalDacTable( dpsNum, Vforce_Gain, m_VForceCalDacGain[ dpsNum ]);
	writeCalDacTable( dpsNum, Vforce_Offset, m_VForceCalDacOffset[ dpsNum ]);
	writeCalDacTable( dpsNum, Ilimit_Offset, m_IClampDacOffset[ dpsNum ] );
    }

    dumpCalDacTable();
    waitForSequencer();
}

//##ModelId=4035690E00DC
void CSCDPS16CardImp::loadCalData()
{
	Cosmos::MicroSecDelay::wait(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister().getTag(0).get());
    if ( loadCalDataFromEPROM() == CalStat_noCalDataInEprom ) {
	CSCWarningDPSNoCalDataException e;
	CSCOutputImpl *msgStream = CSCOutputImpl::getInstance();
	msgStream->output(csc::Warning_T, e.getMessage().c_str(), m_uiSlot);
    }
}

//##ModelId=4091A7BF036E
Dps16CalStatus CSCDPS16CardImp::loadCalDataFromEPROM()
{
    CSCDps16CalContainer calContainer(m_uiSlot);

    Dps16CalStatus calStatus = calContainer.readCal ( );

    for ( int dpsNum = 0; dpsNum < dps16::numPhysicalDPS; dpsNum++) {

	readVForceCal ( calContainer, dpsNum );

	readVMeasureCal ( calContainer, dpsNum );

	readCurrentMeasureCal ( calContainer, dpsNum );

	readCurrentClampCal ( calContainer, dpsNum );

    }

    return calStatus;
}

void CSCDPS16CardImp::readVForceCal ( const CSCDps16CalContainer& calContainer,
				      int dpsNum )
{
    // Vforce CalDac Gain and offset
    double vforceGain, vforceOffset;
    calContainer.getVforceCal ( dpsNum, vforceGain, vforceOffset );
    m_VForceCalDacGain[ dpsNum ] = (static_cast<csc::UINT08>(vforceGain)) & 0xFF;
    m_VForceCalDacOffset[ dpsNum ] = (static_cast<csc::UINT08>(vforceOffset)) & 0xFF;
}

void CSCDPS16CardImp::readCurrentClampCal ( const CSCDps16CalContainer& calContainer,
					    int dpsNum )
{
    double iclampGain;
    double iclampOffset;
    calContainer.getIClampCal ( dpsNum, iclampGain, iclampOffset );
    m_IClampDacGain[ dpsNum ] = iclampGain;
    m_IClampDacOffset[ dpsNum ] = (static_cast<csc::UINT08>(iclampOffset)) & 0xFF;
}


void CSCDPS16CardImp::readVMeasureCal ( const CSCDps16CalContainer& calContainer,
					int dpsNum )
{
    calContainer.getAdcCal ( dpsNum , 
			     m_ADCgain[ dpsNum ][dps16::V_MEAS_4V_CAL][0], 
			     m_ADCOffset[ dpsNum ][dps16::V_MEAS_4V_CAL][0],
			     m_ADCgain[ dpsNum ][dps16::V_MEAS_8V_CAL][0], 
			     m_ADCOffset[ dpsNum ][dps16::V_MEAS_8V_CAL][0] );


    m_ADCgain[ dpsNum ][dps16::V_REF_4V_CAL][0]       = m_ADCgain[ dpsNum ][dps16::V_MEAS_4V_CAL][0];
    m_ADCgain[ dpsNum ][dps16::V_MEAS_RCAL_4V_CAL][0] = m_ADCgain[ dpsNum ][dps16::V_MEAS_4V_CAL][0];

    m_ADCgain[ dpsNum ][dps16::V_REF_8V_CAL][0]       = m_ADCgain[ dpsNum ][dps16::V_MEAS_8V_CAL][0];
    m_ADCgain[ dpsNum ][dps16::V_MEAS_RCAL_8V_CAL][0] = m_ADCgain[ dpsNum ][dps16::V_MEAS_8V_CAL][0];


    m_ADCOffset[ dpsNum ][dps16::V_REF_4V_CAL][0]       = m_ADCOffset[ dpsNum ][dps16::V_MEAS_4V_CAL][0];
    m_ADCOffset[ dpsNum ][dps16::V_MEAS_RCAL_4V_CAL][0] = m_ADCOffset[ dpsNum ][dps16::V_MEAS_4V_CAL][0];

    m_ADCOffset[ dpsNum ][dps16::V_REF_8V_CAL][0]       = m_ADCOffset[ dpsNum ][dps16::V_MEAS_8V_CAL][0];
    m_ADCOffset[ dpsNum ][dps16::V_MEAS_RCAL_8V_CAL][0] = m_ADCOffset[ dpsNum ][dps16::V_MEAS_8V_CAL][0];
}

void CSCDPS16CardImp::readCurrentMeasureCal ( const CSCDps16CalContainer& calContainer,
					      int dpsNum )
{
    readCurrentMeasureCal ( calContainer, dpsNum, I_MEAS_2A_CAL,    dps16::numSegment_2A );
    readCurrentMeasureCal ( calContainer, dpsNum, I_MEAS_200mA_CAL, dps16::numSegment_200mA );
    readCurrentMeasureCal ( calContainer, dpsNum, I_MEAS_2mA_CAL,   dps16::numSegment_2mA );
    readCurrentMeasureCal ( calContainer, dpsNum, I_MEAS_200uA_CAL, dps16::numSegment_200uA );
}

void CSCDPS16CardImp::readCurrentMeasureCal ( const CSCDps16CalContainer& calContainer,
					      int dpsNum, MeasSourceCal measCalRange,
					      int numOfSegment)
{
    std::vector<double> iMeasGain, iMeasOffset, iMeasBoundary;
    calContainer.getAdpsImeasureSgmentCal ( dpsNum, measCalRange, iMeasGain, iMeasOffset, iMeasBoundary );

    for ( int s = 0; s < numOfSegment; s++ ) {
	m_ADCgain[dpsNum][ measCalRange ][s]     = iMeasGain[ s ];
	m_ADCOffset[dpsNum][ measCalRange ][s]   = iMeasOffset [ s ];
	m_ADCBoundary[dpsNum][ measCalRange ][s] = iMeasBoundary [ s ];
    }
}

//##ModelId=3FA0519E0329
void CSCDPS16CardImp::init()
{
    hardwareReset();

    csc::UINT32 uint32TableOfZero[ dps16::GROUP_TABLE_SIZE ];

    // clear the table
    memset ( uint32TableOfZero, 0, sizeof( uint32TableOfZero ) );

    // clear the group map table
    bool loadSysInternalSectionOk = true;
    setSigGrpMap( 0, dps16::GROUP_TABLE_SIZE, uint32TableOfZero, loadSysInternalSectionOk );

    // clear the site map
    setSiteMap( 0, SITE_TABLE_SIZE, uint32TableOfZero, loadSysInternalSectionOk );
	
    // clear the site map
    setQualifySite( QUALIFIED_SITES_MASK_TABLE_SIZE, uint32TableOfZero );
	
    loadHardwareCalDAC();

    // load system init resource map
    loadSysInitResource();

    //
    // set configuration to DPS0 to 15
    //
    setConfiguration(defaultDPSConfig);

    initCommon ( );
}

//##ModelId=4035690C03C8
void CSCDPS16CardImp::loadInit()
{
    initCommon ( );
}

void CSCDPS16CardImp::initCommon ( )
{    
    // make sure we can talk to all the dps
    int savedSiteMask = m_qualifiedSites[ loadIntSiteNumber / 32 ];
    m_qualifiedSites[ loadIntSiteNumber / 32 ] |= 1 << ( loadIntSiteNumber % 32 );
    setQualifySite( QUALIFIED_SITES_MASK_TABLE_SIZE, m_qualifiedSites );

    // defaultSetting
    disConnectOutPut( sysInitSigID ( ) );

    // makesure the iddq fet is in its normal state
    disConnectIddqFet ( sysInitSigID ( ) );

    setVForce( sysInitSigID ( ), defaultVForce);
    setIClamp( sysInitSigID ( ), defaultIClamp); 
    setIRange( sysInitSigID ( ), defaultIRange);
    setMeasFilter( sysInitSigID ( ), defaultFilter);
    setMeasSource( sysInitSigID ( ), I_MEAS);
    turnOn( sysInitSigID ( ) );

    for (int i = 0; i<dps16::numOfADCParamSetup; i++) {
	setMeasParam( sysInitSigID ( ), i, dps16::defaultADCDelay, 
		     dps16::defaultSampleInterval, dps16::defaultNumOfSamples );
    }

    setCalCtrl ( dps16::Normal_DPS );

    // restore the qualified site
    m_qualifiedSites[ loadIntSiteNumber / 32 ] = savedSiteMask;
    setQualifySite( QUALIFIED_SITES_MASK_TABLE_SIZE, m_qualifiedSites );
}


//##ModelId=3FA93D81004D
void CSCDPS16CardImp::sot()
{   
    setVForce( sysInitSigID ( ), defaultVForce);
    setIRange( sysInitSigID ( ), defaultIRange);
    setIClamp( sysInitSigID ( ), defaultIClamp); 
    disConnectOutPut( sysInitSigID ( ) );

}

//##ModelId=3F15C0D802B6
void CSCDPS16CardImp::eot()
{

    setVForce(sysInitSigID ( ), defaultVForce);
    //setIRange(sysInitSigID ( ), defaultIRange);
    //setIClamp(sysInitSigID ( ), defaultIClamp); 

    disConnectOutPut ( sysInitSigID ( ) );

}

//##ModelId=3FAC3A5F0011
void CSCDPS16CardImp::hardwareReset()
{
    regWriteWaitForSeq = false;

    // Reset U82 FPGA
    // write D0 to reset hardware
    // write D1 to reset memory write control logic
    // write D6 to reset the ADC to memory write pointer
    writeReg(dpsResetAndStatus, 0x43, -1);

    // Reset U112 FPGA
    // writeReg( 0x1B8, 0x1, -1);
    writeReg(dpsWCmdWriteSerializer + (dpsCmdSerializerAddrOffset * dpsWRMiscControlReg),
	     0x1, -1);

    // wait until the reset is done
    Cosmos::MicroSecDelay::wait(100);

    if ( getenv ( "DMD_DPS16_DONT_WAIT_SEQ" ) != 0 ) regWriteWaitForSeq = false;

}


void CSCDPS16CardImp::cleanConfiguration ( csc::UINT32& config,
					   int startChannel,
					   int endChannel,
					   unsigned int mask,
					   int shift )
{
    for ( int channel = startChannel; channel <= endChannel; channel++ ) {
	if ( config & ( 1 << channel ) ) {
	    config &= ~mask;
	}
	mask = 
	    ( (mask & 0x0000FFFF) << shift ) | 
	    ( (mask & 0x00FF0000) << ( shift / 2 ) ) |
	    ( (mask & 0x0F000000) << ( shift / 4 ) ) |
	    ( (mask & 0x30000000) << ( shift / 8 ) );
    }
}

void CSCDPS16CardImp::cleanConfiguration ( csc::UINT32&  config )
{
    // if 16 Amp is turned on. Turn off all channels associated
    // with the 16 amp channel that are 8Amp, 4Amp and 2Amp
    cleanConfiguration ( config, 28, 29, 0x030F00FF, 8 );

    // if 8 Amp is turned on. Turn off all channels associated
    // with the 8 amp channel that are 4Amp and 2Amp
    cleanConfiguration ( config, 24, 27, 0x0003000F, 4 );

    // if 4 Amp is turned on. Turn off all channels associated
    // with the 4 amp channel that are 2Amp
    cleanConfiguration ( config, 16, 23, 0x00000003, 2 );
}

void CSCDPS16CardImp::connectIddqFet ( csc::UINT32 signalGrp,
				       bool setIrange )
{
    unsigned int opcode = dpsWrConfigOpcode;
    unsigned int group = 0x0; // N/A for this message
    csc::UINT32 operand;
    unsigned int operandLen = 1;

    csc::UINT32 config ;
    getConfiguration ( config );


    operand = config | 0xC0000000;

    sendMessage(opcode, group, &operand, operandLen);

    if ( setIrange ) setIRange( signalGrp, defaultIRange);
}

void CSCDPS16CardImp::disConnectIddqFet ( csc::UINT32 signalGrp,
					  bool setIrange )
{
    unsigned int opcode = dpsWrConfigOpcode;
    unsigned int group = 0x0; // N/A for this message
    csc::UINT32 operand;
    unsigned int operandLen = 1;

    csc::UINT32 config ;
    getConfiguration ( config );


    operand = config | 0x80000000;

    sendMessage(opcode, group, &operand, operandLen);

    if ( setIrange ) {
	setIRange( signalGrp, defaultIRange);
	normalIddqFet ( signalGrp, setIrange );
    }
}

void CSCDPS16CardImp::normalIddqFet ( csc::UINT32 signalGrp ,
				      bool setIrange )
{
    unsigned int opcode = dpsWrConfigOpcode;
    unsigned int group = 0x0; // N/A for this message
    csc::UINT32 operand;
    unsigned int operandLen = 1;

    csc::UINT32 config ;
    getConfiguration ( config );


    operand = config & ~0xC0000000;

    sendMessage(opcode, group, &operand, operandLen);

    if ( setIrange ) setIRange( signalGrp, defaultIRange);
}

void CSCDPS16CardImp::displayOnChannels (  )
{
    csc::UINT32 config ;
    getConfiguration ( config );

    std::cout << "config  is " << std::hex << "0x" << config << std::dec
              << "\nThe following channels are turned on " << std::endl;
    for ( int i = 0 ; i <= 29; i++ ) {
	if ( config & ( 1 << i ) ) std::cout << " " << i;
    }

    std::cout << std::endl << std::endl;
}


//##ModelId=4035690C03DC
void CSCDPS16CardImp::setConfiguration(csc::UINT32 config)
{
    unsigned int opcode = dpsWrConfigOpcode;
    unsigned int group = 0x0; // N/A for this message
    csc::UINT32 operand;
    unsigned int operandLen = 1;

    cleanConfiguration ( config );
    operand = config;

    sendMessage(opcode, group, &operand, operandLen);

    if ( getenv("DMD_DISPLAYCONFIG" ) ) {
	displayOnChannels (  );
    }

}


void CSCDPS16CardImp::setSigGrpMap( csc::UINT32       signalGrp,
				    int          numOfGroups,
				    csc::UINT32*      sigGroupTable,
				    bool         loadSysInternalSectionOk )
{

    // make sure we write only within the signal group memory.
    csc::UINT32 lastGroupToWrite = loadSysInternalSectionOk 
	? dps16::GROUP_TABLE_SIZE : StartOfDpsInternalSysGroup;

    if ( signalGrp + numOfGroups >  lastGroupToWrite ) {
	numOfGroups = lastGroupToWrite - signalGrp;
    }

    writeStaticMemoryViaMsging ( dpsSigGrpMemMsgAddr,
				 signalGrp, numOfGroups,
				 sigGroupTable );
}


//##ModelId=4035690D008A
void CSCDPS16CardImp::setSiteMap( csc::UINT32   siteNum,
				  int      numOfSites,
				  csc::UINT32*  siteTable,
				  bool     loadSysInternalSectionOk)
{
    // make sure we write only within the site map memory.
    csc::UINT32 lastSiteTableToWrite = loadSysInternalSectionOk 
	? dps16::SITE_TABLE_SIZE : StartOfDpsInternalSiteMap;

    // make sure we write only within the site map memory.
    if ( siteNum + numOfSites > lastSiteTableToWrite ) {
	numOfSites = lastSiteTableToWrite - siteNum;
    }

    writeStaticMemoryViaMsging ( dpsSiteMemMsgAddr,
				 siteNum, numOfSites,
				 siteTable );
}

//##ModelId=4035690D00EF
void CSCDPS16CardImp::setQualifySite( int          siteCount,
				      csc::UINT32 *qualifiedSiteBits)
{
#ifdef DPSDEBUG_TIME
Cosmos::CpuTickTime start;
#endif
    waitForSequencer();
#ifdef DPSDEBUG_TIME
Cosmos::CpuTickTime timeSeq1;
#endif
    unsigned int opcode     = dpsSetSiteOpcode;
    unsigned int group      = 0x0; // N/A for this message
    csc::UINT32 wordCount((siteCount >> 5) + 1);
    if (siteCount <= 0 || wordCount > dps16::QUALIFIED_SITES_MASK_TABLE_SIZE)
      wordCount = dps16::QUALIFIED_SITES_MASK_TABLE_SIZE;
    csc::UINT32 *operand    = &m_qualifiedSites[ 0 ];

	if (m_qualifiedSites != qualifiedSiteBits)
    	std::memcpy(m_qualifiedSites, qualifiedSiteBits, wordCount * sizeof(csc::UINT32));

#ifdef DPSDEBUG_TIME
Cosmos::CpuTickTime timeLoop;
#endif
    sendMessage(opcode, group, operand, wordCount);
#ifdef DPSDEBUG_TIME
Cosmos::CpuTickTime timeMsg;
#endif

    clearSigIdToChannelsMap ( );
#ifdef DPSDEBUG_TIME
Cosmos::CpuTickTime timeClr;
#endif
    waitForSequencer();
#ifdef DPSDEBUG_TIME
Cosmos::CpuTickTime stop;
 std::cout<<"// setQualifySite(scnt="<<siteCount<<"->wcnt="<<wordCount
          <<") duration: "<<Cosmos::SecondsValue(stop.time(start))
         <<" = waitSeq1("<<Cosmos::SecondsValue(timeSeq1.time(start))
         <<")+loop("<<Cosmos::SecondsValue(timeLoop.time(timeSeq1))
         <<")+sendMsg("<<Cosmos::SecondsValue(timeMsg.time(timeLoop))
         <<")+clrSig("<<Cosmos::SecondsValue(timeClr.time(timeMsg))
         <<")+waitSeq2("<<Cosmos::SecondsValue(stop.time(timeClr))
         <<")"<<std::endl;
#endif
}

void CSCDPS16CardImp::updateQualifySite( int          siteCount,
                                      int          wordOffset,
                                      int          wordCount,
				      csc::UINT32 *qualifiedSiteBits)
{
#ifdef DPSDEBUG_TIME
Cosmos::CpuTickTime start;
Cosmos::CpuTickTime timeCheck;
#endif
 if (memcmp(&qualifiedSiteBits[wordOffset], &m_qualifiedSites[wordOffset], wordCount * sizeof(csc::UINT32)) != 0) {
#ifdef DPSDEBUG_TIME
   timeCheck.tag();
#endif
   if (m_BIMajorRev < BI_MAJOR_REV_SITE_OFFSET_SUPPORT)
     setQualifySite(siteCount, qualifiedSiteBits);
   else {
#ifdef DPSDEBUG_TIME
     Cosmos::CpuTickTime start;
#endif
     waitForSequencer();
#ifdef DPSDEBUG_TIME
     Cosmos::CpuTickTime timeSeq1;
#endif
     unsigned int opcode     = dpsSetSiteOpcode;
     unsigned int group      = 0x0; // N/A for this message
     csc::UINT32 *operand    = &m_qualifiedSites[wordOffset];
     // assuming caller performed all proper validation/checks. Not done here for performance reason
     std::memcpy(operand, &qualifiedSiteBits[wordOffset], wordCount * sizeof(csc::UINT32));

#ifdef DPSDEBUG_TIME
     Cosmos::CpuTickTime timeLoop;
#endif
     sendMessage(opcode, group, operand, wordCount);
#ifdef DPSDEBUG_TIME
     Cosmos::CpuTickTime timeMsg;
#endif

     clearSigIdToChannelsMap ( );
#ifdef DPSDEBUG_TIME
     Cosmos::CpuTickTime timeClr;
#endif
     waitForSequencer();
#ifdef DPSDEBUG_TIME
     Cosmos::CpuTickTime stop;
     std::cout<<"// updateSetQualifySite() duration: "<<Cosmos::SecondsValue(stop.time(start))
              <<" = waitSeq1("<<Cosmos::SecondsValue(timeSeq1.time(start))
              <<")+loop("<<Cosmos::SecondsValue(timeLoop.time(timeSeq1))
              <<")+sendMsg("<<Cosmos::SecondsValue(timeMsg.time(timeLoop))
              <<")+clrSig("<<Cosmos::SecondsValue(timeClr.time(timeMsg))
              <<")+waitSeq2("<<Cosmos::SecondsValue(stop.time(timeClr))
              <<")"<<std::endl;
#endif
   }
 }
#ifdef DPSDEBUG_TIME
Cosmos::CpuTickTime stop;
 std::cout<<"// updateQualifySite(scnt="<<siteCount<<",woff="<<wordOffset<<",wcnt="<<wordCount
          <<std::hex<<",qs["<<wordOffset<<"]=0x"<<m_qualifiedSites[wordOffset]<<std::dec
         <<") duration: "<<Cosmos::SecondsValue(stop.time(start))
         <<" = check("<<Cosmos::SecondsValue(timeCheck.time(start))
         <<")+setqs("<<Cosmos::SecondsValue(stop.time(timeCheck))<<")"<<std::endl;
#endif
}

//##ModelId=4035690D0121
void CSCDPS16CardImp::turnOn(csc::SignalID sigID,
			     unsigned int dpsCmdToSeqMemFlag,
			     unsigned int dpsSeqOperandModifier )
{
    unsigned int opcode = dps16::dpsOnOpcode | dpsCmdToSeqMemFlag ;
    unsigned int operandLen = 1;
    csc::UINT32 operand = dps16::dpsOnHex | dpsSeqOperandModifier ;

    sendMessage(opcode, sigID, &operand, operandLen);
}


void CSCDPS16CardImp::connectOutPut( csc::SignalID sigID )
{
    csc::UINT32 address;

    std::vector<csc::Channel> channels;
    getPhyChanOfSigIdGroup( sigID, channels );

    std::vector<csc::Channel>::const_iterator itor = channels.begin ( );
    for ( ; itor != channels.end ( ) ; ++itor ) {
	m_dpsConnectState |= 1 << *itor;
    }

    // dpsWROverCurrentSinkLatch
    address = dpsWCmdWriteSerializer + 
	(dpsCmdSerializerAddrOffset * 7);

    // make sure we do not have any messaging being processed
    waitForSequencer();

    writeReg(address, m_dpsConnectState, 0);
}

void CSCDPS16CardImp::disConnectOutPut( csc::SignalID sigID )
{
    csc::UINT32 address;

    std::vector<csc::Channel> channels;
    getPhyChanOfSigIdGroup( sigID, channels );

    std::vector<csc::Channel>::const_iterator itor = channels.begin ( );
    for ( ; itor != channels.end ( ) ; ++itor ) {
	m_dpsConnectState &= ~(1 << *itor);
    }

    address = dpsWCmdWriteSerializer + 
	(dpsCmdSerializerAddrOffset * 7);

    // make sure we do not have any messaging being processed
    waitForSequencer();

    writeReg(address, m_dpsConnectState, 0);
}

CSCConnectStatus CSCDPS16CardImp::getOutPutConnectStatus( csc::SignalID sigID  )
{
    std::vector<csc::Channel> channels;
    getPhyChanOfSigIdGroup( sigID, channels );

    CSCConnectStatus eConnectStatus = DISCONNECT;

    std::vector<csc::Channel>::const_iterator itor = channels.begin ( );

    for ( ; itor != channels.end ( ) ; ++itor ) {

	CSCConnectStatus oneConnectStatus = 
	    (m_dpsConnectState & (1 << *itor) ) != 0 
	    ? CONNECT : DISCONNECT ;

	if ( channels.begin ( ) == itor ) eConnectStatus = oneConnectStatus;
	else if ( oneConnectStatus != eConnectStatus ) {
	    eConnectStatus = UNKNOWN_CONNECTSTATUS;
	}
    }

    return eConnectStatus;
}

//##ModelId=4035690D0199
void CSCDPS16CardImp::setVForce(csc::SignalID sigID, double VForce,
				unsigned int dpsCmdToSeqMemFlag,
				unsigned int dpsSeqOperandModifier )
{
    unsigned int opcode = dpsSetVoltageOpcode | dpsCmdToSeqMemFlag ;
    unsigned int operandLen = 1;
    csc::UINT32 operand;

    // the + 0.1 is to make sure that we can go above dps16::maxVForce
    // this is needed when we are calibrating the current measurement.
    // the + 0.1 is to make sure that we can go above dps16::maxVForce
    // this is needed when we are calibrating the current measurement.
    static double dpsFullScale = dps16::maxVForce + 0.1;
    static double voltsPerBit  = dpsFullScale / dps16::VFullScaleHex;

    // round up
    VForce += (voltsPerBit/2);
    operand = static_cast<csc::UINT32>((VForce / dpsFullScale) 
				  * static_cast<double>(dps16::VFullScaleHex));

    operand |= dpsSeqOperandModifier ;

    sendMessage(opcode, sigID, &operand, operandLen);
}

//##ModelId=4035690D01FD
void CSCDPS16CardImp::setIRange(csc::SignalID sigID, dps16::IRangeHexCode IRange,
				unsigned int dpsCmdToSeqMemFlag,
				unsigned int dpsSeqOperandModifier )
{
    unsigned int opcode = dpsIRangeOpcode | dpsCmdToSeqMemFlag ;
    unsigned int operandLen = 1;
    csc::UINT32 operand = IRange | dpsSeqOperandModifier ;

    std::vector<csc::Channel> channels;
    getPhyChanOfSigIdGroup( sigID, channels );
    std::vector<csc::Channel>::const_iterator itor;
    // (CR 162585) - if IRange is 2A and previous setting is 2A, do not change the range again to avoid hot switching
    bool change = true; 
    if (IRange == IRange_2AHex) {
        change = false; 
        for (  itor = channels.begin ( ); itor != channels.end ( ); ++itor ) {
            if (m_iRange[*itor] != IRange_2AHex) {
                change = true;
            }
        }
    }
    if (!change) {
        return;
    }

    sendMessage(opcode, sigID, &operand, operandLen);

    // now save the measure source for each channel
    //std::vector<csc::Channel> channels;
    //getPhyChanOfSigIdGroup( sigID, channels );

    //std::vector<csc::Channel>::const_iterator itor;
    for (  itor = channels.begin ( ); itor != channels.end ( ); ++itor ) {
	m_iRange[ *itor ] =  IRange;
    }

}

void CSCDPS16CardImp::setIddqIRange(csc::SignalID sigID, dps16::IRangeHexCode IRange,
				    unsigned int dpsCmdToSeqMemFlag,
				    unsigned int dpsSeqOperandModifier )
{
    unsigned int opcode = dpsIddqIRangeOpcode;
    unsigned int operandLen = 1;
    csc::UINT32 operand = IRange;

    sendMessage(opcode, sigID, &operand, operandLen);

    // now save the measure source for each channel
    std::vector<csc::Channel> channels;
    getPhyChanOfSigIdGroup( sigID, channels );

    std::vector<csc::Channel>::const_iterator itor;
    for (  itor = channels.begin ( ); itor != channels.end ( ); ++itor ) {
	m_iddqIRange[ *itor ] =  IRange;
    }

}

//##ModelId=4035690D0261
void CSCDPS16CardImp::setIClamp(csc::SignalID sigID, 
				double        ILimit,
				unsigned int  dpsCmdToSeqMemFlag,
				unsigned int  dpsSeqOperandModifier )
{
    unsigned int opcode = dpsSetILimitOpcode | dpsCmdToSeqMemFlag ;
    unsigned int operandLen = 1;
    csc::UINT32 operand;

    static const double clampPerBit     =  dps16::maxILimitDacVoltage / dps16::IFullScaleHex;
    static const double halfClampPerBit = clampPerBit / 2;

    std::vector<csc::Channel> ctrlingChnls;
    std::vector<csc::SignalID> signalIDs;

    getControllingChnlsAndSigIdsOfSigIDGroup( sigID, ctrlingChnls, signalIDs );

    std::vector<csc::SignalID>::iterator sigIdItor = signalIDs.begin( );
    std::vector<csc::Channel>::const_iterator ctrlingChnlItor = ctrlingChnls.begin ( );

    for ( ; ctrlingChnlItor != ctrlingChnls.end ( ); ++ctrlingChnlItor, ++sigIdItor ) {
	
	double scaledILimit  =  ILimit * (dps16::maxILimitDacVoltage / dps16::IClampRange );
    
	// apply the clamp gain calibration
	scaledILimit *= m_IClampDacGain[ *ctrlingChnlItor ];

	operand = static_cast<csc::UINT32>( ( scaledILimit + halfClampPerBit ) / clampPerBit );

	operand |= dpsSeqOperandModifier ;

#ifdef DPSDEBUG
	std::cout << "Current clamp for dpsNum " << *ctrlingChnlItor << " "
	     << showbase << std::hex << operand << std::dec << noshowbase << std::endl;
#endif
	waitForSequencer();
	sendMessage(opcode, *sigIdItor, &operand, operandLen);
	waitForSequencer();
    }
}

//##ModelId=4035690D02C5
void CSCDPS16CardImp::setMeasFilter(csc::SignalID sigID, MeasFilterHexCode filter)
{
    unsigned int opcode = dps16::dpsFilterSelectOpcode;
    unsigned int operandLen = 1;
    csc::UINT32 operand = filter;
   
    sendMessage(opcode, sigID, &operand, operandLen);
}

//##ModelId=4035690D0329
void CSCDPS16CardImp::setMeasSource(csc::SignalID sigID, dps16::MeasSource source,
				    unsigned int dpsCmdToSeqMemFlag,
				    unsigned int dpsSeqOperandModifier )
{
    unsigned int opcode = dps16::dpsMeasureSourceOpcode | dpsCmdToSeqMemFlag ;
    unsigned int operandLen = 1;
    csc::UINT32 operand;
    dps16::MeasSource userSource = source;

    if ( source == V_MEAS_RCAL_4V ) {
	setMeasSource ( sigID, V_MEAS_4V, dpsCmdToSeqMemFlag );
	userSource = V_MEAS_RCAL_4V;
    } else if ( source == V_MEAS_RCAL_8V ) {
	setMeasSource ( sigID, V_MEAS_8V, dpsCmdToSeqMemFlag );
	source = V_MEAS_RCAL_4V;
	userSource = V_MEAS_RCAL_8V;
    }

    operand = static_cast<csc::UINT32>(source) | dpsSeqOperandModifier ;

    sendMessage(opcode, sigID, &operand, operandLen);

    // now save the measure source for each channel
    std::vector<csc::Channel> channels;
    getPhyChanOfSigIdGroup( sigID, channels );

    std::vector<csc::Channel>::const_iterator itor;
    for (  itor = channels.begin ( ); itor != channels.end ( ); ++itor ) {
	m_measureSource[ *itor ] =  userSource;
    }
}

//##ModelId=4035690D038E
void CSCDPS16CardImp::setMeasParam(
				   csc::SignalID sigID,
				   csc::UINT32 locationIndex,
				   double delay,
				   double sampleInterval,
				   csc::UINT32 numOfSamples)
{
    
    csc::UINT32 ADCCtrlBit = locationIndex & 0xf;
        
    // set up the parameter location first
    startADCConversion(ADCCtrlBit);

    // load ADC delay
    setADCDelay(delay);

    // load ADC sample interval
    setADCSampleInterval(sampleInterval);
    
    // load ADC number of samples
    setADCNumOfSamples(numOfSamples);
    
    // set number of samples in each DPS16CardImp
    // for later ADC read back purpose
    saveNumOfSamples(locationIndex, numOfSamples);
}

//##ModelId=4035690E0082
void CSCDPS16CardImp::startADCConversion(
					 csc::UINT32 ADCCtrl, 
					 unsigned int dpsCmdToSeqMemFlag,
					 unsigned int dpsSeqOperandModifier )
{
    unsigned int opcode = dps16::dpsADCConvertOpcode | dpsCmdToSeqMemFlag ;
    unsigned int operandLen = 1;
    csc::UINT32 operand = ADCCtrl | dpsSeqOperandModifier ;
    csc::SignalID sigID = 0; // Not used for this message

    sendMessage(opcode, sigID, &operand, operandLen);

    selectADCTemplate(ADCCtrl & 0xf);

    m_ImeasureIsIddq = false;
}

void CSCDPS16CardImp::setIddqMeasureCmd( int loc,
					 unsigned int dpsCmdToSeqMemFlag,
					 unsigned int dpsSeqOperandModifier )
    
{
    unsigned int opcode = dps16::dpsIddqConvertOpcode | dpsCmdToSeqMemFlag ;

    unsigned int operandLen = 1;
    csc::UINT32 operand = loc  | dpsSeqOperandModifier ;
    csc::SignalID sigID = 0; // Not used for this message

    sendMessage(opcode, sigID, &operand, operandLen);

    m_ImeasureIsIddq = true;
}



//##ModelId=4035690E0104
void CSCDPS16CardImp::setADCDelay(double delay,
				  unsigned int dpsCmdToSeqMemFlag,
				  unsigned int dpsSeqOperandModifier )
{
    unsigned int opcode = dps16::dpsSetADCDelayOpcode | dpsCmdToSeqMemFlag ;
    unsigned int operandLen = 1;
    csc::UINT32 operand;

    csc::SignalID sigID = 0; // Not used for this message
    
    // make double delay to be int and then divide by resolution in int
    // LSB is 10us
    operand = static_cast<csc::UINT32>(((delay * intADCDelay) + intHalfADCDelayRes )
				  / intADCDelayRes );

    operand |= dpsSeqOperandModifier ;

    if ( operand < 1 ) operand = 1;

#ifdef DPSDEBUG
    std::cout << std::hex << "ADC delay hex= " << operand << std::dec << std::endl;
#endif

    sendMessage(opcode, sigID, &operand, operandLen);
}

//##ModelId=4035690E0154
void CSCDPS16CardImp::setADCNumOfSamples(unsigned int numOfSamples,
					 unsigned int dpsCmdToSeqMemFlag,
					 unsigned int dpsSeqOperandModifier )
{
    unsigned int opcode = dps16::dpsSetADCCountOpcode | dpsCmdToSeqMemFlag ;
    unsigned int operandLen = 1;
    csc::UINT32 operand;
    csc::SignalID sigID = 0; // Not used for this message
    
    operand = static_cast<csc::UINT32>(numOfSamples) | dpsSeqOperandModifier ;

#ifdef DPSDEBUG
    std::cout << std::hex << "ADC num of samples hex = " << operand << std::dec << std::endl;
#endif

    sendMessage(opcode, sigID, &operand, operandLen);
}

//##ModelId=4035690E019A
void CSCDPS16CardImp::setADCSampleInterval(double sampleInterval,
					   unsigned int dpsCmdToSeqMemFlag,
					   unsigned int dpsSeqOperandModifier )
{
    unsigned int opcode = dps16::dpsSetADCRateOpcode | dpsCmdToSeqMemFlag ;
    unsigned int operandLen = 1;
    csc::UINT32 operand;
    csc::SignalID sigID = 0; // Not used for this message
    
    // make double sample interval to be int and then
    // divide by resolution in int
    // LSB is 10us
    operand = static_cast<csc::UINT32>(((sampleInterval * intADCSampleInterval)  + intHalfADCSampleIntervalRes )
				  / intADCSampleIntervalRes);

    operand |= dpsSeqOperandModifier ;

#ifdef DPSDEBUG
    std::cout << std::hex << "ADC sample interval hex = " << operand << std::dec << std::endl;
#endif

    sendMessage(opcode, sigID, &operand, operandLen);
}


void CSCDPS16CardImp::waitUntilMsgFifoClear ( )
{
    // wait until the fifo is clear
    for (   int i = 0 ; i < 100; i++ ) {
	Cosmos::MicroSecDelay::wait(1000);
	csc::UINT32 fifoStat;
	readReg ( dps16::dpsRMessageCountReg, fifoStat, -1 );
	if ( (fifoStat & 0x3FF) == 0  ) break;
    }
}

void CSCDPS16CardImp::writeStaticMemoryViaMsging( csc::UINT32  memorySectionStartAddress,
						  csc::UINT32  startOffset,
						  int          numOfData,
						  csc::UINT32* data)
{
    static const int MAX_MEMORY_TO_WRITE_AT_ONE_TIME = 256;

    unsigned int opcode = dpsWriteStaticMemOpcode;
    unsigned int group = 0x0; // N/A for this message

    csc::UINT32 operand [ MAX_MEMORY_TO_WRITE_AT_ONE_TIME + 1];

    for ( csc::UINT32 offset = startOffset; numOfData > 0 ; 
	  offset += MAX_MEMORY_TO_WRITE_AT_ONE_TIME, 
	      data += MAX_MEMORY_TO_WRITE_AT_ONE_TIME,
	      numOfData -= MAX_MEMORY_TO_WRITE_AT_ONE_TIME ) {
	
	int numOfDataToWrite = ( numOfData > MAX_MEMORY_TO_WRITE_AT_ONE_TIME  
				 ? MAX_MEMORY_TO_WRITE_AT_ONE_TIME : numOfData );

	// first operand is the signal group table memory start address
	operand[ 0 ]  = memorySectionStartAddress + (offset * 2);

	memcpy(operand+1, data, sizeof(csc::UINT32)*numOfDataToWrite);

	unsigned int operandLen = numOfDataToWrite + 1;

	waitForSequencer();

	sendMessage(opcode, group, operand, operandLen);

	waitForSequencer();
    }

}

//##ModelId=3FAC3A5F004E
void CSCDPS16CardImp::readReg(
			      csc::UINT32 address,
			      csc::UINT32 &data,
			      int time)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );
    data = reg.read(address);

    // if time is 0, no wait
    if (time > 0) {
	CSCUtilImpl::DMD_wait(time*1.0e-6);   
    } else if (time < 0){
	CSCUtilImpl::DMD_wait(defaultDelay*1.0e-6);   
    }
}


//##ModelId=3FAC3A5F022E
void CSCDPS16CardImp::writeReg(
			       csc::UINT32 address,
			       csc::UINT32 data,
			       int time)
{

    // make sure we do not have any messaging being processed
    if ( regWriteWaitForSeq ) waitForSequencer();

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );
    reg.write(address, data);

    // if time is 0, no wait
    if (time < 0) {
	CSCUtilImpl::DMD_wait(defaultDelay * 1.0e-6);   
    } else if (time < 0){
	CSCUtilImpl::DMD_wait(time*1.0e-6);   
    }


    // make sure we are done processing the write
    if ( regWriteWaitForSeq ) waitForSequencer();
}

//##ModelId=3FAC3A60004F
void CSCDPS16CardImp::resetADCPointer()
{
    csc::UINT32 address = dpsWRResetStatusReg;
    // bit 6 to reset the ADC to memory write pointer
    csc::UINT32 data = 0x40;
    //csc::UINT32 status;

    waitForSequencer();
    writeReg(address, data, 1);
}


//##ModelId=3FAC3A61019B
void CSCDPS16CardImp::getConfiguration(
				       csc::UINT32 &config )
{
    csc::UINT32 address = dpsWRCurConfigReg;
    
    // wait until sequencer is not busy  
    waitForSequencer();

    // 30 bit configuration
    readReg(address, config, -1);
    config = config & 0x3fffffff;

}



double CSCDPS16CardImp::scaleRawAdcValue ( int dpsNum, double rawData ,
					   int numOfSamplesPerRawValue )
{
    dps16::MeasSource mSrc = m_measureSource[ dpsNum];

    double value = ( rawData / numOfSamplesPerRawValue ) * m_bitWeight[ mSrc ]
	+ m_bitOffset[ mSrc ];

    if ( m_measureSource[ dpsNum ] == dps16::I_MEAS ) {

	// If we are measuring current, we need to calculate the 
	// current value from the measured voltage.
	// V = IGR where G is the gain.
	// therefore I = V /GR
	// I = V / (adcCurrrentInputGain * R) 

	dps16::IRangeHexCode currentRange = m_ImeasureIsIddq 
	    ? m_iddqIRange [ dpsNum ]
	    : m_iRange [ dpsNum ];
	switch ( currentRange ) {
	case dps16::IRange_2AHex:
	    value = value / ( dps16::adcCurrrentInputGain * dps16::currentSenseResistor_2A ); 
	    break;
	case dps16::IRange_200mAHex:
	    value = value / ( dps16::adcCurrrentInputGain * dps16::currentSenseResistor_200mA ); 
	    break;
	case IRange_2mAHex:
	    value = value / ( dps16::adcCurrrentInputGain * dps16::currentSenseResistor_2mA ); 
	    break;
	case IRange_200uAHex:
	    value = value / ( dps16::adcCurrrentInputGain * dps16::currentSenseResistor_200uA ); 
	    break;
	default:
		break;
	}

    }

    return value;
}

void CSCDPS16CardImp::readADCDataViaRAM_NOSoftCaled( std::vector<double>& data,
						     unsigned int dpssToRead )
{
    // The data will be allocated here but free by caller
    csc::UINT32 address = dpsWRStaticMemADC;
    csc::UINT32 len = 0;
    csc::UINT32 rawData;

    // read the first word for record length 
    // one word is 16 bit data
    readRAM(address, rawData, -1);
    len = rawData & 0xffff;

    if (rawData == 0xffff) { // hardware failure
	CSCErrorDPS16HardwareFailureException 
	    e( "DPS16CardImp::readADCDataViaRam() - ADC read back Error ");
	char* msg =  (char *) " ADC read back error";
	e.setFormattedMessage(e.getFormat(), m_uiSlot, msg);
	THROW_FORMAT(e); 
    }
    
    if ( m_numOfSampleArray[m_templateID] == 0 ) {
	// if get this error, that means that either the number of sample
	// is not setup correctly, or the template ID read back from the
	// hardware is not correct, can not find the corresponding number
	// of samples
	CSCErrorDPS16HardwareFailureException 
	    e(  "DPS16CardImp::readADCDataViaRAM(),"
		" wrong template ID or number of sample not set ");
	char* msg =  (char *) " Calling DPS16CardImp::readADCDataViaRAM(),"
	    " the number of sample is 0" ;
	e.setFormattedMessage(e.getFormat(), m_uiSlot, msg);
	THROW_FORMAT(e);   
    }

    // get mearsure I range for each DPS elements
    getIRangeMode();

    address = dpsWRStaticMemADC + dpsMemAddrInc;

    int numOfData = 0;

    data.clear ( );
    data.insert(data.end( ), dps16::numPhysicalDPS, -2 );

    if (0 != len ) { // for offline purpose

	numOfData = (len - 2) / 2;
	
	// if numOfData is greater than maxNumOfSamples, 
	// it is something wrong in
	// the sequencer state, Normally, it should not happen

	if ( numOfData > static_cast<int>(dps16::maxNumOfSamples * dps16::numPhysicalDPS)) {
	    CSCErrorDPS16HardwareFailureException 
		e( "DPS16CardImp::readADCDataViaRAM()");
	    char*  msg = (char *) " ADC read back failed";
	    e.setFormattedMessage( e.getFormat(), m_uiSlot, msg);
	    THROW_FORMAT(e);   
	}                                                     

	int numOfSamplesPerRawValue = numOfData > dps16::numPhysicalDPS ? 1 
	    : m_numOfSampleArray[ m_templateID ];

	data.reserve ( numOfData );
	double value;
	for ( int  i = 0; i < numOfData; ++i ) {

	    address += dpsMemAddrInc * 2;  

	    int dpsNum = i % dps16::numPhysicalDPS;
	    if ( (dpssToRead & ( 1 << dpsNum )) != 0  ) {
		readRAM(address, rawData, -1);
		value = scaleRawAdcValue ( dpsNum, rawData, 
					   numOfSamplesPerRawValue );
	    } else {
		value = -2;
	    }

	    data[ dpsNum ] =  value;
	}
    }
}

void CSCDPS16CardImp::readADCDataViaRAM_NOSoftCaled( std::vector<double>& data )
{
    readADCDataViaRAM_NOSoftCaled( data, 0xFFFF );
}

void CSCDPS16CardImp::readADCDataViaRAM ( std::vector<double>& caledData,
					  std::vector<double>* unCaledData, 
					  unsigned int dpssToRead )
{
     readADCDataViaRAM_NOSoftCaled( caledData, dpssToRead );

     if ( unCaledData ) *unCaledData = caledData;

     for ( size_t dataIndex = 0 ; dataIndex < caledData.size ( );  ++dataIndex ) {
	int dpsNum = dataIndex % 16;
	applayCalibration ( dpsNum, caledData[ dataIndex ] );
    }
}

//##ModelId=3FAC3A610000
void CSCDPS16CardImp::readADCDataViaRAM (std::vector<double>& data )
{
    std::vector<double>* nullVector = nullptr;
    readADCDataViaRAM( data, nullVector, 0xFFFF );
}


//##ModelId=4077582301C9
double CSCDPS16CardImp::getMeasData( std::vector<csc::Channel>& phyChanList )
{
    std::vector<csc::Channel>::iterator chanItr, chanEnd;
    double result = 0, value;
    // the startAddress is for the ADC result of the first DPS element
    csc::UINT32 startAddress = dpsWRStaticMemADC + (dpsMemAddrInc * 3);
    csc::UINT32 address, rawData;
    int dpsNum;
                                
    chanEnd = phyChanList.end();

    for (chanItr = phyChanList.begin(); chanItr != chanEnd; ++chanItr) {

	dpsNum = *chanItr;
	address = startAddress + ((*chanItr) * dpsMemAddrInc * 2);
	CSCTRACER_TMRSTART( "    readRAM()" );
	readRAM(address, rawData, 0);
	CSCTRACER_TMREND( "    readRAM()" , "");
	// convert to float
	if (m_numOfSampleArray[m_templateID] == 0) {
	    // if get this error, that means that either the number of sample
	    // is not setup correctly, or the template ID read back from the
	    // hardware is not correct, can not find the corresponding number
	    // of samples
	    CSCErrorDPS16HardwareFailureException e( "DPS16CardImp::getMeasData(),"
						" wrong template ID or number of sample not set ");
	    char* msg = (char *)  " DPS16CardImp::getMeasData(): The number of samples is not set";
	    e.setFormattedMessage(e.getFormat(), m_uiSlot, msg);
	    THROW_FORMAT(e);   
	} else {
	    CSCTRACER_TMRSTART( "    calculate" );
	    // runing accumulated mode

	    value = scaleRawAdcValue ( dpsNum, rawData, m_numOfSampleArray[m_templateID] );

	    applayCalibration( dpsNum, value );

	    if ( m_measureSource[ dpsNum ] != dps16::I_MEAS ) {
		result = value;
		break;
	    } else {
		result = result + value;

		// boundary check
		switch ( m_iRange[ dpsNum ] ) {
		case IRange_2AHex:
		    if (value > upperLimit_2A && value < upperBound_2A) {
			value = upperLimit_2A;
		    } else if (value < lowerLimit_2A && value > lowerBound_2A) {
			value = lowerLimit_2A;
		    } else if (value > upperBound_2A || value < lowerBound_2A) {
			std::cout << "THE measured value is " << value << std::endl;
			CSCErrorDPS16HardwareFailureException e( "DPS16CardImp::getMeasData(),"
							    " ADC read back error or Cal constants are incorrect ");
			char* msg = (char *)  "read back from ADC, Cal constants are incorrect at 2A range";
			e.setFormattedMessage(e.getFormat(), m_uiSlot, msg);
			THROW_FORMAT(e);   
		    }
		    break;
		case IRange_200mAHex:
		    if (value > upperLimit_200mA && value < upperBound_200mA) {
			value = upperLimit_200mA;
		    } else if (value < lowerLimit_200mA && value > lowerBound_200mA) {
			value = lowerLimit_200mA;
		    } else if (value > upperBound_200mA || value < lowerBound_200mA) {
			CSCErrorDPS16HardwareFailureException e("DPS16CardImp::getMeasData(),"
							   " ADC read back error or Cal constants are incorrect ");
			char* msg =  (char *) " Read back from ADC, Cal constants are incorrect at 200mA range";
			e.setFormattedMessage(e.getFormat(), m_uiSlot, msg);
			THROW_FORMAT(e);   
		    }
		    break;
		case IRange_2mAHex:
		    if (value > upperLimit_2mA && value < upperBound_2mA) {
			value = upperLimit_2mA;
		    } else if (value < lowerLimit_2mA && value > lowerBound_2mA) {
			value = lowerLimit_2mA;
		    } else if (value > upperBound_2mA || value < lowerBound_2mA) {
			CSCErrorDPS16HardwareFailureException e( "DPS16CardImp::getMeasData(),"
							    " ADC read back error or Cal constants are incorrect ");
			char* msg =  (char *) " Read back from ADC, Cal constants are incorrect at 2mA range";
			e.setFormattedMessage(e.getFormat(), m_uiSlot, msg);
			THROW_FORMAT(e);
		    }
		    break;
		case IRange_200uAHex:
		    if (value > upperLimit_200uA && value < upperBound_200uA) {
			value = upperLimit_200uA;
		    } else if (value < lowerLimit_200uA && value > lowerBound_200uA) {
			value = lowerLimit_200uA;
		    } else if (value > upperBound_200uA || value < lowerBound_200uA) {
			CSCErrorDPS16HardwareFailureException e( "DPS16CardImp::getMeasData(),"
							    " ADC read back error or Cal constants are incorrect ");
			char* msg =  (char *) " Read back from ADC, Cal constants are incorrect at 200uA range";
			e.setFormattedMessage(e.getFormat(), m_uiSlot, msg);
			THROW_FORMAT(e);   
		    }
		    break;
		default:
			break;
		} 

	    } 

	} 

	CSCTRACER_TMREND( "    calculate" , "");
    } 

    return result;
}

dps16::MeasSourceCal CSCDPS16CardImp::toMeasCalIindex ( dps16::MeasSource measureSource,
							dps16::IRangeHexCode iRange )
{
    switch ( measureSource ) {
    case V_MEAS_8V      : return V_MEAS_8V_CAL;
    case V_MEAS_4V      : return V_MEAS_4V_CAL;
    case V_REF_8V       : return V_REF_8V_CAL;
    case V_REF_4V       : return V_REF_4V_CAL;
    case V_MEAS_RCAL_4V : return V_MEAS_RCAL_4V_CAL;
    case V_MEAS_RCAL_8V : return V_MEAS_RCAL_8V_CAL;
    case I_MEAS :
	switch ( iRange ) {
        case IRange_2AHex    : return I_MEAS_2A_CAL;
        case IRange_200mAHex : return I_MEAS_200mA_CAL;
        case IRange_2mAHex   : return I_MEAS_2mA_CAL;
        case IRange_200uAHex : return I_MEAS_200uA_CAL;
	default:
            CSCErrorDPS16HardwareFailureException e( "DPS16CardImp::toMeasCalIindex()");
	    char* msg =  (char *) " Got unknown current range from the hardware";
            e.setFormattedMessage(e.getFormat(), m_uiSlot, msg);
            THROW_FORMAT(e);   
	}
    default:
	CSCErrorDPS16HardwareFailureException e( "DPS16CardImp::toMeasCalIindex()");
	char* msg =  (char *) " Got unknown measure source from the hardware";
	e.setFormattedMessage(e.getFormat(), m_uiSlot, msg );
	THROW_FORMAT(e);   
    }
}

void CSCDPS16CardImp::applayCalibration( int dpsNum, double &value )
{
    static bool mapSet = false;
    static std::map<dps16::MeasSourceCal,double> limitMap;


    dps16::IRangeHexCode currentRange = m_ImeasureIsIddq ? m_iddqIRange [ dpsNum ]
	: m_iRange [ dpsNum ];

    dps16::MeasSourceCal mCalIndex = toMeasCalIindex ( m_measureSource[ dpsNum ] ,
						       currentRange );

    // If measure current, needs to calculate the current value
    // based on the differnt range 
    // I = V / 50 / R where the times 50 is the amplfier
    switch (mCalIndex) {
    case V_MEAS_RCAL_4V_CAL:
    case V_MEAS_4V_CAL:
    case V_REF_4V_CAL:
    case V_MEAS_RCAL_8V_CAL:
    case V_MEAS_8V_CAL:
    case V_REF_8V_CAL:
        value = m_ADCgain[dpsNum][mCalIndex][0] * value +  m_ADCOffset[dpsNum][mCalIndex][0];
        break;

    case I_MEAS_2A_CAL: 
    case I_MEAS_200mA_CAL:
    case I_MEAS_2mA_CAL:
    case I_MEAS_200uA_CAL:
	if ( !mapSet ) {
	    limitMap [ I_MEAS_2A_CAL ]    = boundaryMax2A;
	    limitMap [ I_MEAS_200mA_CAL ] = boundaryMax200mA;
	    limitMap [ I_MEAS_2mA_CAL ]   = boundaryMax2A  ;
	    limitMap [ I_MEAS_200uA_CAL ] = boundaryMax200uA;
	    mapSet = true;
	}

	double limit = limitMap [ mCalIndex ];
	int region = 0;
	for ( region  = 0; region < dps16::maxSegment; ++region ) {
	    if ( value <=  limit ||  limit >= m_ADCBoundary[dpsNum][mCalIndex][region]  ) {
		break;
	    }
	}

	// now we have only one segment. We still have the segment code in case we need it
	//	if ( 0 != region ) std::cout << " value " << value << " region " << region << " limit " << limit << std::endl;
	region = 0;
	value = m_ADCgain[dpsNum][mCalIndex][region] * (value) +   m_ADCOffset[dpsNum][mCalIndex][region] ;
	
	break;
    }

}


//##ModelId=407758230223
csc::UINT32 CSCDPS16CardImp::getCurParamIndex()
{
    return m_templateID;
}


//##ModelId=4091A7BF0219
bool CSCDPS16CardImp::getOverCurrentSrcLatchStatus(csc::Channel dpsNum)
{
    csc::UINT32 data=0;
    csc::UINT32 dpsMask[dps16::numPhysicalDPS] = {
        0x0001, 0x0002, 0x0004, 0x0008,
        0x0010, 0x0020, 0x0040, 0x0080,
        0x0100, 0x0200, 0x0400, 0x0800,
        0x1000, 0x2000, 0x4000, 0x8000
    };

    getOverCurrentSrcLatchViaReg(data);
    
    return (data & dpsMask[dpsNum]);
}

//##ModelId=3FB283460297
void CSCDPS16CardImp::getOverCurrentSrcLatchViaReg(
						   csc::UINT32& srcLatch)
{
    csc::UINT32 address, dpsReaCmdAdrs, data = 0;
    
    // wait until sequencer is not busy  
    waitForSequencer();
    // trigger the Command Serializer to read the Alarm Register
    dpsReaCmdAdrs = dpsWCmdReadSerializer + 
    (dpsCmdSerializerAddrOffset * dpsWROverCurrentSourceLatch);

    writeReg (dpsReaCmdAdrs, 0, 0);

    // wait until sequencer is not busy  
    waitForSequencer();
    // read from Command Serializer result 
    address = dpsRCmdReadResultSerializer + 
	(dpsCmdSerializerAddrOffset * dpsWROverCurrentSourceLatch);

    readReg(address, data, 0);
    // the lower 16 bits, each bit true indicates the corresponding DPS
    // source current
    srcLatch = data & 0xffff; 

}


void CSCDPS16CardImp::readRegViaCmdSerializer ( int chanNum,
						int itemToRead,
						csc::UINT32 &data)
{
    int waitTime = 1; // 1 us


    // write to Command Serializer sequencer address 0x1D to select the DPS 
    // and function
    csc::UINT32 address = dpsWCmdWriteSerializer + 
	(dpsCmdSerializerAddrOffset * dpsWRDPSVISelectRegister);

    csc::UINT32 cmd = (chanNum & 0xf) | itemToRead; 

    // wait until sequencer is not busy
    waitForSequencer();
    writeReg(address, cmd, waitTime); 

    // trigger the Command Serializer to read 
    csc::UINT32 dpsReaCmdAdrs = dps16::dpsWCmdReadSerializer + 
	(dpsWVRegisterDac * dpsCmdSerializerAddrOffset) ;

    // wait until sequencer is not busy
    waitForSequencer();
    writeReg ( dpsReaCmdAdrs, 0, waitTime  );

    csc::UINT32 dpsReadAdrs = dps16::dpsRCmdReadResultSerializer + 
	(dpsWVRegisterDac * dpsCmdSerializerAddrOffset) ;

    waitForSequencer();
    readReg ( dpsReadAdrs, data, waitTime );
}

//##ModelId=3FB588E30168
void CSCDPS16CardImp::getVForce (
				 csc::UINT32 chanNum,
				 double &vForce)
{
    csc::UINT32 data;

    readRegViaCmdSerializer ( chanNum, 0x0, data );

    data = data & VFullScaleHex;

    static double dpsFullScale = dps16::maxVForce + 0.1;
    static double voltsPerBit = (dpsFullScale / dps16::VFullScaleHex );

    vForce = static_cast<double>(data);
    vForce  = vForce * voltsPerBit;

}
   

//##ModelId=3FB588E3030C
void CSCDPS16CardImp::getIClamp ( csc::UINT32 chanNum,
				  double&      iClamp ) 
{
    csc::UINT32 iClampHex;

    readRegViaCmdSerializer ( chanNum, 0x100, iClampHex );

    iClampHex &= IFullScaleHex;

    static const double clampPerBit =  dps16::maxILimitDacVoltage / dps16::IFullScaleHex;

    double scaledILimit = static_cast<double>(iClampHex) * clampPerBit;
    scaledILimit = scaledILimit / m_IClampDacGain[ chanNum ];

    iClamp = scaledILimit * ( dps16::IClampRange / dps16::maxILimitDacVoltage );

    // round up to the nearest mili amp
    iClamp *= 1000;
    int intiClamp = static_cast<int>( iClamp );
    iClamp = (intiClamp + (( iClamp  - intiClamp) > 0.5 ));
    iClamp /= 1000;
}


//##ModelId=3FB588E400A1
void CSCDPS16CardImp::getIRange ( csc::UINT32  virtualChnl,
				  double&      iRange )
{
    csc::UINT32 chanNum = m_virtualChnlToControlingChnlMap [ virtualChnl ];

    dps16::IRangeHexCode IRangeHex;
    if ( ( getenv("DPS_STATE_FROM_HDW" ) == 0 ) && 
	 m_iRange[ chanNum ] != IRange_NotSet ) {
	IRangeHex = m_iRange[ chanNum ];
    } else {

	csc::UINT32 config ;
	getConfiguration ( config );
	while ( ( config & ( 1 << chanNum ) ) == 0 && chanNum < 28) {
	    chanNum = ( chanNum / 2 ) + 16;
	}

	// The hardware does not work when we are
	// in multisite. When that gets fixed we can 
	// take this out of the default state
	csc::UINT32 address = dpsRShadowReg;
	csc::UINT32 data;
    

	// write b0-4 to select DPS
	data = chanNum & 0x1f;
	// wait until sequencer is not busy
	waitForSequencer();
	writeReg(address, data, -1);

	// read the data
	waitForSequencer();
	readReg(address, data, -1);

	// bit 20 to 23 is current range
	IRangeHex = static_cast<dps16::IRangeHexCode>((data >> 20) & 0xf);
    }

    switch ( IRangeHex ) {
    case dps16::IRange_200uAHex: iRange = 200e-6; break;
    case dps16::IRange_2mAHex:   iRange = 2e-3;   break;
    case dps16::IRange_200mAHex: iRange = 200e-3; break;
    case dps16::IRange_2AHex:    iRange = 2;      break;
    default : 
	iRange = -100;
    }

}
   
//##ModelId=3FB588E40227
void CSCDPS16CardImp::getMeasSource (
				     csc::UINT32 chanNum,
				     csc::UINT32 &measSrc )
{
    csc::UINT32 address = dpsRShadowReg;
    csc::UINT32 data;

    // wait until sequencer is not busy
    waitForSequencer();
    
    // write b0-4 to select DPS
    data = chanNum & 0x1f;
    writeReg(address, data, -1);
    
    // read the data
    readReg(address, data, -1);

    // bit 16 to 19 is measure source
    measSrc = (data >> 16) & 0xf;
}


//##ModelId=3FB588E403AE
void CSCDPS16CardImp::getMeasFilter (
				     csc::UINT32 chanNum,
				     csc::UINT32 &measFilter)
{
    csc::UINT32 address = dpsRShadowReg;
    csc::UINT32 data;
    
    // wait until sequencer is not busy
    waitForSequencer();
    
    // write b0-4 to select DPS
    data = chanNum & 0x1f;
    writeReg(address, data, -1);
    
    // read the data
    readReg(address, data, -1);

    // bit 12 to 15 is measure filter
    measFilter = (data >> 12) & 0xf;

}

//##ModelId=3FB588E50160
void CSCDPS16CardImp::getMeasParam (csc::UINT32 location,
				    csc::UINT32 &delay,
				    csc::UINT32 &sampleInterval,
				    csc::UINT32 &numOfSamples)
{
    csc::UINT32 address, data;
    // wait until sequencer is not busy
    waitForSequencer();

    // write to Command Serializer ADC Ctrl Register to select the location
    address = dpsWCmdWriteSerializer + 
	(dpsCmdSerializerAddrOffset * dpsWRADCCtrlRegister);
    data = location & 0xf;

    writeReg(address, data, 1);  // delay 1 us
    //writeReg(0x1D0, data , 1);

    // trigger the Command Serializer to read ADC Delay Register
    address = dpsWCmdReadSerializer + 
	(dpsCmdSerializerAddrOffset * dpsWRADCDelayRegister);
    data = 0; // do'nt care

    writeReg(address, data, 1); // delay 1 us
    //writeReg(0x240, data, 1);

    // read from Command Serializer result of for ADC Delay
    address = dpsRCmdReadResultSerializer + 
	(dpsCmdSerializerAddrOffset * dpsWRADCDelayRegister);

    readReg(address, data, 0);
    //readReg(0x340, data, 1);
    delay = data & 0xffff; // only 16 bits valid

    // trigger the Command Serializer to read ADC Rate Register
    address = dpsWCmdReadSerializer + 
	(dpsCmdSerializerAddrOffset * dpsWRADCRateRegister);
    data = 0; // do'nt care

    writeReg(address, data, 1); // delay 1 us
    //writeReg(0x248, data, 1);

    // read from Command Serializer result of for ADC Rate
    address = dpsRCmdReadResultSerializer + 
	(dpsCmdSerializerAddrOffset * dpsWRADCRateRegister);

    readReg(address, data, 0);
    //readReg(0x348, data, 1);
    sampleInterval = data & 0xf;  // only 4 bits valid

    // trigger the Command Serializer to read ADC Count Register
    address = dpsWCmdReadSerializer + 
	(dpsCmdSerializerAddrOffset * dpsWRADCCountRegister);
    data = 0; // do'nt care

    writeReg(address, data, 1); // delay 1 us
    //writeReg(0x250, data, 1);

    // read from Command Serializer result of for ADC Count
    address = dpsRCmdReadResultSerializer + 
	(dpsCmdSerializerAddrOffset * dpsWRADCCountRegister);

    readReg(address, data, 0);
    //readReg(0x350,data , 1);
    numOfSamples = data & 0xffff;  // only 16 bits valid

}


//##ModelId=3FDE0D4702C5
void CSCDPS16CardImp::readRAM(
			      csc::UINT32 address,
			      csc::UINT32 &data,
			      int time)
{
    // Each memory location only store 16 bit information
    // The first location stores the lower 16 bits, and the next
    // consecutive loaction store the higher 16 bits.
    // We need to read twice in order to get 32 bit information
    
    CSCTRACER_TMRSTART( "    deviceIoControl(read)" );

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );
    data = reg.read(address) & 0xffff;

    CSCTRACER_TMREND( "    deviceIoControl(read)" , "");
    
    CSCUtilImpl::DMD_wait(defaultDelay*1.0e-6);
    CSCTRACER_TMRSTART( "    deviceIoControl(read)" );

    data |= (reg.read(address + dpsMemAddrInc) & 0xffff) << 16;

    CSCTRACER_TMREND( "    deviceIoControl(read)" , "");

    CSCUtilImpl::DMD_wait(defaultDelay*1.0e-6);
}


//##ModelId=3FDE0D480045
void CSCDPS16CardImp::saveNumOfSamples(
				       csc::UINT32 locationIndex,
				       csc::UINT32 numOfSamples)
{
    m_numOfSampleArray[locationIndex] = numOfSamples;
}


//##ModelId=407758230241
void CSCDPS16CardImp::saveSampleInterval(
					 csc::UINT32 locationIndex,
					 double sampleInterval)
{
    m_sampleIntervalArray[locationIndex] = sampleInterval;
}

//##ModelId=4077582302C3
void CSCDPS16CardImp::saveADCDelay(
				   csc::UINT32 locationIndex,
				   double ADCDelay)
{
    m_ADCDelayArray[locationIndex] = ADCDelay;
}

//##ModelId=4011976102A1
void CSCDPS16CardImp::selectADCTemplate(csc::UINT32 templateID)
{
    m_templateID = templateID;
}

//##ModelId=4011976102F1
void CSCDPS16CardImp::waitForSequencer()
{
	// CWLEE: Original code
    // int maxLoops = 100000;

    // CWLEE: Allow to wait 1 sec.
    int maxLoops = 500000; // 2uS delay in the loop * 500000 is 1S
    int l = 0;
    csc::UINT32 address, data;

    address = dpsRSequencerReadBackReg;
    data = 1;
    while (data && (l++ < maxLoops)) {
        readReg(address, data, 0);
        if (data)
	     Cosmos::MicroSecDelay::wait(2); // CWLEE:Additional code to reduce CPU speed effect.
    }
    if ( (l > maxLoops) && (data != 0)) {
        CSCErrorDPS16HardwareFailureException e( "CSCDPS16CardImp::waitForSequencer() - " );
        std::ostringstream stm;
        stm<<" Giving up waiting for the sequencer not to be busy. dpsRSequencerReadBackReg=0x"<<std::hex<<data<<std::dec<<std::endl;
        getInstrInfo().getInstr().displayConfig(Core::TesterBusIf().getThreadInfo().getHWContext(), stm);
        e.setFormattedMessage(e.getFormat(), m_uiSlot, stm.str().c_str());
        THROW_FORMAT(e); 
    }
}


void CSCDPS16CardImp::setSeqWritePointer ( int address )
{
    unsigned int opcode = dps16::dpsCmdSeqWrPterOpcode;
    unsigned int operandLen = 1;
    csc::UINT32 operand = address;
    csc::SignalID sigID = 0; // Not used for this message

    sendMessage(opcode, sigID, &operand, operandLen);
}

void CSCDPS16CardImp::setSeqReadPointer ( int address,
					  unsigned int dpsCmdToSeqMemFlag,
					  unsigned int dpsSeqOperandModifier )
{
    unsigned int opcode = dps16::dpsCmdSeqReadPterOpcode | dpsCmdToSeqMemFlag ;
    unsigned int operandLen = 1;
    csc::UINT32 operand = address | dpsSeqOperandModifier ;
    csc::SignalID sigID = 0; // Not used for this message

    sendMessage(opcode, sigID, &operand, operandLen);
}

void CSCDPS16CardImp::setSeqInstructionPointer ( int instructionNumber,
						 unsigned int dpsCmdToSeqMemFlag,
						 unsigned int dpsSeqOperandModifier )
{
    int address = offsetOfSeqInst ( instructionNumber );
    setSeqReadPointer ( address, dpsCmdToSeqMemFlag, dpsSeqOperandModifier );
}

void CSCDPS16CardImp::issueRunSeqCmd (  )
{
    unsigned int opcode = dpsRunCmdSeqOpcode;
    unsigned int operandLen = 1;
    csc::UINT32 operand = 0;
    csc::SignalID sigID = 0; // Not used for this message

    sendMessage(opcode, sigID, &operand, operandLen);
}

bool firstTime = true;
void CSCDPS16CardImp::startOfLoadSeqCommand ( int cmdHandle )
    
{
    m_seqCommandMap[ cmdHandle ] = m_startOfFreeSeqInstruction;

    int startAdrs = offsetOfSeqInst ( m_seqCommandMap[ cmdHandle ] );
    setSeqWritePointer ( startAdrs );
}

void CSCDPS16CardImp::endOfLoadSeqCommand ( int cmdHandle,
					    int numberOfCommands )
    
{
    m_startOfFreeSeqInstruction += numberOfCommands;
    m_seqCommandMap[ -1 ]        = m_startOfFreeSeqInstruction;
}

void CSCDPS16CardImp::execSeqCommand ( int cmdHandle )
    
{
    if ( m_seqCommandMap.find ( cmdHandle ) == m_seqCommandMap.end ( ) ) {
        CSCErrorDPS16UndefinedCmdHandleException e( "DPS16CardImp::execSeqCommand() -"
						    " undefined command handle");
        e.setFormattedMessage( e.getFormat(), m_uiSlot, cmdHandle);
        THROW_FORMAT(e);   
    }

    int startAdrs = offsetOfSeqInst ( m_seqCommandMap[ cmdHandle ] );
    setSeqReadPointer ( startAdrs );

    issueRunSeqCmd ( );
}


void CSCDPS16CardImp::getSeqCommandMem ( int cmdHandle,
					 std::vector<csc::UINT32>& addressVec,
					 std::vector<csc::UINT32>& opcodeVec,
					 std::vector<csc::UINT32>& argumentVec )
{
    if ( m_seqCommandMap.find ( cmdHandle ) == m_seqCommandMap.end ( ) ) {
        CSCErrorDPS16UndefinedCmdHandleException e( "DPS16CardImp::execSeqCommand() -"
						    " undefined command handle");
        e.setFormattedMessage(e.getFormat(), m_uiSlot, cmdHandle);
        THROW_FORMAT(e);   
    }

    int startInst            = m_seqCommandMap[ cmdHandle ];
    int nextStartInstruction = m_seqCommandMap[ -1 ];
    if ( m_seqCommandMap.find ( cmdHandle + 1 ) != m_seqCommandMap.end ( ) ) {
	nextStartInstruction = m_seqCommandMap[ cmdHandle + 1 ];
    }

    getSeqCommandMem ( startInst, nextStartInstruction - startInst,
		       addressVec, opcodeVec, argumentVec );
}

void CSCDPS16CardImp::getSeqCommandMem ( int startInst, int numOfInstructions,
					 std::vector<csc::UINT32>& addressVec,
					 std::vector<csc::UINT32>& opcodeVec,
					 std::vector<csc::UINT32>& argumentVec )
{


    int lastInstruction = startInst + numOfInstructions;
    for ( int instructionNum = startInst ; 
	  instructionNum < lastInstruction; ++instructionNum ) {

	csc::UINT32 address = addressOfSeqInst ( instructionNum );
	addressVec.push_back ( address );

	csc::UINT32 data;
	readRAM( address, data, -1);
	opcodeVec.push_back ( data );

	readRAM( nextSeqMemAdrs ( address ), data, -1);
	argumentVec.push_back ( data );
    }
}

//##ModelId=40775823020F
void CSCDPS16CardImp::getIRangeMode( )
{
    getIRangeMode ( m_iRangeMode );
}

void CSCDPS16CardImp::getIRangeMode( dps16::MeasSourceCal iRangeMode[ dps16::numPhysicalDPS ] )
{

    csc::UINT32 iRange[numPhysicalDPS];
    csc::UINT32 iRangeCodeMask[numPhysicalDPS] = {
        0x00000003, 0x0000000C, 0x00000030, 0x000000C0,
        0x00000300, 0x00000C00, 0x00003000, 0x0000C000,
        0x00030000, 0x000C0000, 0x00300000, 0x00C00000,
        0x03000000, 0x0C000000, 0x30000000, 0xC0000000
    };
    csc::UINT32 iRangeCode;
    // read the second and third word for current range
    // bit 0 and 1 represent DPS0's I range and so on 
    csc::UINT32 address = dpsWRStaticMemADC + dpsMemAddrInc; 
    readRAM(address, iRangeCode, -1);

    //std::cout << "\ngetIrange mode = " << std::hex << iRangeCode;

    // if measure mode is measuring current, we need to get
    // the corresponding current range for each physical DPS element
    for (int i = 0; i < numPhysicalDPS; i++) {
	iRange[i] = (iRangeCode & iRangeCodeMask[i]) >> (i * 2);
	//	cout << setw(4) << iRange[ i ] ;
	if (iRange[i] == IRange_2AHex) {
	    iRangeMode[i] = I_MEAS_2A_CAL;
	} else if (iRange[i] == IRange_200mAHex) {
	    iRangeMode[i] = I_MEAS_200mA_CAL;
	} else if (iRange[i] == IRange_2mAHex) {
	    iRangeMode[i] = I_MEAS_2mA_CAL;
	} else if (iRange[i] == IRange_200uAHex) {
	    iRangeMode[i] = I_MEAS_200uA_CAL;
	}
    }

    //std::cout << std::dec << std::endl << std::endl;
}


//##ModelId=40775823033B
void CSCDPS16CardImp::waitADCDelay(csc::UINT32 loc)
{   
    CSCUtilImpl::DMD_wait(m_ADCDelayArray[loc]);
}


void CSCDPS16CardImp::writeCalDacTable ( csc::UINT32       dpsNum,
					 dps16::CalDacType dacType,
					 double            CalData )
{
    switch ( dacType ) {
    case Ilimit_Gain  : m_IClampDacGain [ dpsNum ] = CalData; break;
    default:
	break;
    }
}

//##ModelId=4091A7BF027E
void CSCDPS16CardImp::writeCalDacTable ( csc::UINT32       dpsNum,
					 dps16::CalDacType dacType,
					 csc::UINT08       CalData )
{
    unsigned int opcode = dps16::dpsCalDACTableWriteOpcode;
    unsigned int operandLen = 1;
    csc::SignalID signalID = 0; // Not used for this message

    // Refer to Calibration DAC Table Write Register
    // bit 0 to 7 - Dac value (CalData)
    // bit 8 to 11 - dpsNum
    // bit 12 to 14 - CalDacType
    csc::UINT32 operand = ((dacType & 0x7) << 12) |
	((dpsNum & 0xf) << 8) | (CalData & 0xff); 

#ifdef DPSDEBUG
    if ( 0 && Vforce_Gain == dacType )
	std::cout << "(" <<  dpsNum << "," << dacType << ")=" 
	     << std::hex << showbase << operand 
	     << " " << (int)CalData <<  std::dec << noshowbase << " " << (int)CalData << std::endl; 
#endif

    switch ( dacType ) {
    case Ilimit_Gain  : m_IClampDacGain [ dpsNum ] = static_cast<double>(CalData); break;
    case Ilimit_Offset: m_IClampDacOffset [ dpsNum ] = CalData;
    default:
		sendMessage(opcode, signalID, &operand, operandLen);
    }

}


//##ModelId=4091A7BF033C
void CSCDPS16CardImp::dumpCalDacTable()
{
    unsigned int opcode = dps16::dpsMiscOpcode;
    unsigned int operandLen = 1;
    csc::SignalID signalID = 0; // Not used for this message

    // Enable Misc Control Register bit 4 to dump the Cal DAC
    // table from memory to the DACs
    csc::UINT32 operand = 0x10;  

    sendMessage(opcode, signalID, &operand, operandLen);
}


void CSCDPS16CardImp::setCalCtrl( dps16::CalCtrlFunc ctrlFunc )
{
    unsigned int opcode = dps16::dpsCalControlOpcode;
    unsigned int operandLen = 1;
    csc::SignalID signalID = 0; // Not used for this message

    csc::UINT32 operand = static_cast<csc::UINT32>( ctrlFunc );  

    sendMessage(opcode, signalID, &operand, operandLen);
}


void CSCDPS16CardImp::getPhyChanOfSigIdGroup( csc::SignalID sigID,
					      std::vector<csc::Channel> &phyChnls)
{
    const VectorOfChannels& logicalChansVector = getLogicalChannelsFromSigIdGroup( sigID );

    phyChnls.clear();
    VectorOfChannels::const_iterator virtualChnlItor = logicalChansVector.begin ( );
    for ( ; virtualChnlItor != logicalChansVector.end(); ++virtualChnlItor) {
	int logicalChannel = *virtualChnlItor;
        if ( logicalChannel < 16 ) {
            phyChnls.push_back( logicalChannel );
        } else if ( logicalChannel < 24) {
            phyChnls.push_back( (logicalChannel - 16) * 2 + 0);
            phyChnls.push_back( (logicalChannel - 16) * 2 + 1);
        } else if ( logicalChannel < 28) {
            phyChnls.push_back( (logicalChannel - 24) * 4 + 0);
            phyChnls.push_back( (logicalChannel - 24) * 4 + 1);
            phyChnls.push_back( (logicalChannel - 24) * 4 + 2);
            phyChnls.push_back( (logicalChannel - 24) * 4 + 3);
        } else {
            phyChnls.push_back( (logicalChannel - 28) * 8 + 0);
            phyChnls.push_back( (logicalChannel - 28) * 8 + 1);
            phyChnls.push_back( (logicalChannel - 28) * 8 + 2);
            phyChnls.push_back( (logicalChannel - 28) * 8 + 3);
            phyChnls.push_back( (logicalChannel - 28) * 8 + 4);
            phyChnls.push_back( (logicalChannel - 28) * 8 + 5);
            phyChnls.push_back( (logicalChannel - 28) * 8 + 6);
            phyChnls.push_back( (logicalChannel - 28) * 8 + 7);
        }

    }

    std::sort ( phyChnls.begin ( ), phyChnls.end ( ) );
    VectorOfChannels::iterator itor  = std::unique ( phyChnls.begin ( ), phyChnls.end ( ) );
    phyChnls.erase ( itor, phyChnls.end ( ) );
}

void CSCDPS16CardImp::getControllingChnlsAndSigIdsOfSigIDGroup( csc::SignalID sigID,
								VectorOfChannels& ctrlingChnls,
								std::vector<csc::SignalID>& signalIDs )
{
    const VectorOfChannels& logicalChansVector = getLogicalChannelsFromSigIdGroup( sigID );

    getLogicalChannelsForInternalSigGroupId  ( logicalChansVector, signalIDs );

    ctrlingChnls.clear();
    VectorOfChannels::const_iterator virtualChnlItor = logicalChansVector.begin ( );
    for ( ; virtualChnlItor != logicalChansVector.end(); ++virtualChnlItor ) {
	int virtualChnl = *virtualChnlItor;
	ctrlingChnls.push_back(  m_virtualChnlToControlingChnlMap[ virtualChnl ] );
    }

}


/**************************************************************
 * This routine clears the cached association of the signal
 * id to logical channels
 */
void CSCDPS16CardImp::clearSigIdToChannelsMap (  )
{
    std::map<csc::SignalID, VectorOfChannels*>::iterator itor = 
	m_SigIdToChannelsMap.begin ( );

    for ( ; itor != m_SigIdToChannelsMap.end ( ); ++ itor ) {

	if ( m_InternalSigGroupIdToVirtualChnlsMap.find ( itor->first ) 
	     != m_InternalSigGroupIdToVirtualChnlsMap.end ( ) ) continue;

	delete itor->second;
    }

    m_SigIdToChannelsMap.clear ( );

    // add the internal signal group 
    m_SigIdToChannelsMap = m_InternalSigGroupIdToVirtualChnlsMap;
}

/**************************************************************
 * This routine given a signal id returns a vector of the 
 * logical dps channels ( 0 - 30 ) associated with the
 * signal group. It maintains a cache of the signals 
 * associated with the cignal group 
 */
const VectorOfChannels& 
CSCDPS16CardImp::getLogicalChannelsFromSigIdGroup ( csc::SignalID sigID )
{

    if ( m_SigIdToChannelsMap.find ( sigID ) == m_SigIdToChannelsMap.end ( ) ) {
	VectorOfChannels* pVecOfChnls  =  new VectorOfChannels ( );
	m_SigIdToChannelsMap [ sigID ] = pVecOfChnls;
	getLogicalChannelsFromSigIdGroup ( sigID, *pVecOfChnls );
    }
    
    return *( m_SigIdToChannelsMap[ sigID ] );
}

/**************************************************************
 * This routine given a signal id returns a vector of the 
 * logical dps channels ( 0 - 30 ) associated with the
 * signal group. 
 */
const VectorOfChannels& 
CSCDPS16CardImp::getLogicalChannelsFromSigIdGroup( csc::SignalID sigID,
						   std::vector<csc::Channel> &logicalChans )
{
    logicalChans.clear();

    CSCRM_ResourceInfo *res = m_pRsMap->getResourceInfoAtLoc(m_uiSlot);
    csc::ResID resID = res->getID();

    const std::vector<csc::Site>& qualifiedSites = *(m_pRsMap->getQualifiedSites());

    std::vector<csc::Site>::const_iterator siteItr = qualifiedSites.begin ( );
    for (; siteItr != qualifiedSites.end(); ++siteItr ) {

	const std::vector<csc::Channel>* pChannels = m_pRsMap->getChannels(resID, sigID, *siteItr);
	if ( 0 == pChannels  ) continue;

	std::vector<csc::Channel>::const_iterator chnlItor = pChannels->begin ( );
        for ( ; chnlItor != pChannels->end(); ++chnlItor) {
            logicalChans.push_back( *chnlItor );
        }
    }

    return logicalChans;
}

/**************************************************************
 * This routine given a vector of logical dps channels
 *  ie one or more dps virtual channels 0 to 29
 * Returns the internal signal ids associated with the virtual
 * channels.
 *
 */
void 
CSCDPS16CardImp::getLogicalChannelsForInternalSigGroupId ( const VectorOfChannels& virtualChnlsVector,
						    std::vector<csc::SignalID>&  signalIDs )
{
    std::vector<csc::Channel>::const_iterator itor = virtualChnlsVector.begin ( );
    for ( ; itor != virtualChnlsVector.end ( ); ++itor ) {
	if ( m_virtualChnlToInternalSigGroupIdMap.find ( *itor ) != m_virtualChnlToInternalSigGroupIdMap.end ( ) ) {
	    signalIDs.push_back ( m_virtualChnlToInternalSigGroupIdMap[ *itor ] );
	    if ( 0 ) {
		std::cout << "Channel " << std::setw(4) << *itor 
		     << std::setw(10) << std::hex << m_virtualChnlToInternalSigGroupIdMap[*itor] << std::dec 
		     << " " << (m_virtualChnlToInternalSigGroupIdMap[ *itor ] & 0xFFFFF) << std::endl;
	    }
	}
    }

}

//**************************************************************
void CSCDPS16CardImp::sendMessage(int opcode, int group, const csc::UINT32 *operand, csc::UINT32 numData)
{
   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
   Core::Register &reg(hwc.getRegister());

   csc::UINT addr = 0x2000; // DPS message interface address.
   csc::UINT16 msgLength = 2 + numData;

   csc::UINT32 msgCommand((msgLength << 16) | (opcode & 0xff));
   //writeData |= (((m_notifyOnCompletion & 1) << 9) | ((m_CRC_check & 1) << 8));
   csc::UINT32 signalID   = (m_instrumentType << 24) | group;

   reg.setRegisterBus( m_dmdBus );
   reg.write(addr, msgCommand);
   reg.write(addr, signalID);
   for(csc::UINT32 cnt = 0; cnt < numData; cnt++) {
	   csc::UINT32 writeData = operand[cnt];
	   reg.write(addr, writeData);
   }
}

