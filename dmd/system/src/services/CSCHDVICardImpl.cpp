//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: HDVICardImpl.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2007 Salland Engineering
//
// Version: 1.08
//
// Revision: $Rev: 996 $
//-------------------------------------------------------------------

#include "CSCHDVICardImpl.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <CSCRM_ResMap.h>
#include "idTranslations.h"
#include "CInstrumentType.h"
#include "PhxUtils.h"          // spr 133469 - for Phoenix adapter card registers
#include "CSCTesterMode.h"


// reuse some RTOM exceptions for smc task error reporting.

#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo


//version stuff
#define __CSCHDVICARDVERSION "$Rev: 996 $"

// defines for hardware specific features
#define SUPPORTS_DIFF_MEAS  (m_HARDWARE_ID >= HDVI_BOARD_REV_3)
#define SUPPORTS_PAS_BYPASS (m_HARDWARE_ID >= HDVI_BOARD_REV_3)
#define HWREV_3_OR_NEWER    (m_HARDWARE_ID >= HDVI_BOARD_REV_3)
#define HWREV_4_OR_NEWER    (m_HARDWARE_ID >= HDVI_BOARD_REV_4)
#define HWREV_5_OR_NEWER    (m_HARDWARE_ID >= HDVI_BOARD_REV_5)
#define HWREV_6_OR_NEWER    (m_HARDWARE_ID >= HDVI_BOARD_REV_6)
#define HWREV_7_OR_NEWER    (m_HARDWARE_ID >= HDVI_BOARD_REV_7)
#define HWREV_8_OR_NEWER    (m_HARDWARE_ID >= HDVI_BOARD_REV_8)
#define HWREV_9_OR_NEWER    (m_HARDWARE_ID >= HDVI_BOARD_REV_9)
#define HWREV_A_OR_NEWER    (m_HARDWARE_ID >= HDVI_BOARD_REV_A)
#define HWREV_B_OR_NEWER    (m_HARDWARE_ID >= HDVI_BOARD_REV_B)
#define HWREV_C_OR_NEWER    (m_HARDWARE_ID >= HDVI_BOARD_REV_C)
#define HWREV_D_OR_NEWER    (m_HARDWARE_ID >= HDVI_BOARD_REV_D)
#define HWREV_E_OR_NEWER    (m_HARDWARE_ID >= HDVI_BOARD_REV_E)
#define HWREV_F_OR_NEWER    (m_HARDWARE_ID >= HDVI_BOARD_REV_F)


#define CHANNEL_VISSTATE m_ChannelInfo[*itChan].m_StoredVISState
#define CHANNEL_PASSTATE m_ChannelInfo[*itChan].m_StoredPASState

#define CHECK_FOR_GANGSHARE(grpID) \
	if(m_GroupInfo[grpID].m_HasSharedGangChannels == true) \
	{ \
		cout << grpID << " : " << __LINE__ << endl; \
		CSCErrorHDVI_GangChannelShare e(""); \
        e.setFormattedMessage(e.getFormat()); \
        THROW_FORMAT(e); \
	}

using namespace std;
using namespace csc;
using namespace CSCHDVI;
using namespace CSCHDVI::REGDEF;
using namespace LTXC;
using LTXC::Cosmos::MicroSecDelay;

//#define HDVI_DBG_RSRC
#ifdef HDVI_DBG_RSRC
namespace {
  void dumpRsrcMem(char const *func, int slot, int grpID,int grpprt0,int grpprt1,int grpprt2,int grpprt3) {
    std::cout << func<<": slot"<<slot<<std::hex<<" grpID=0x"<<(grpID)
              << " M64_32_0=0x" << (grpprt3>>10)
              << "_" << (((grpprt3&0x3FF)<<22)|(grpprt2<<4)|(grpprt1>>14))
              << "_" << (((grpprt1&0x3FFF)<<18)|grpprt0)
              << std::dec<<std::endl;
  }
}
#define dumpRsrc(func, grpID) { \
    std::cout << func<<": slot"<<getSlot()<<std::hex<<" grpID=0x"<<(grpID) \
              << " R64_32_0=0x" << readReg(CSCHDVI_IC_GROUP_VISSelect64_RO) \
              << "_" << readReg(CSCHDVI_IC_GROUP_VISSelect32_RO) \
              << "_" << readReg(CSCHDVI_IC_GROUP_VISSelect0_RO) \
              << std::dec<<std::endl; \
}
#endif

CSCHDVICardImpl::CSCHDVICardImpl(
  Core::InstrumentInfo const * instInfo,
  UINT32 slot,
  teInstrumentType instrumentType,
  string &resName) :
  CSCCardImpBase(instInfo, slot, instrumentType, resName),
  m_CurrentSelection(0)
{
    m_TesterOnline = false;
    m_DoHardwareRead = false;
    m_OverridePowerConsumption = false;

    m_StoredSelection = 0xFFFFFFFF;
    m_ActiveSiteChanged = false;	// Used to check if the active site changed (issue 0010637)

    m_BIRevision = 0;
    m_ICRevision = 0;
    m_ICBuildDate = 0;
    m_HARDWARE_ID = (hardwareID)0;

    m_disableVISSelectProtection = false;
    
    m_resID  = ResourceMapUtil::getResourceId(m_uiInstrumentType, m_uiSlot);

    // -> init Group info
    for(csc::UINT32 i = 0; i <= CSCHDVI::IC_SG_GRP_MAX; ++i)
    {
        m_GroupInfo[i].m_UsesOddChans = false;
        m_GroupInfo[i].m_UsesEvenChans = false;
        for (csc::UINT32 cdx(0); cdx < 4; ++cdx)
            m_GroupInfo[i].m_groupchan[cdx] = 0;
        m_GroupInfo[i].m_GangingAdmin.clear();
        m_GroupInfo[i].m_GangingMasterGroup = 0;
        m_GroupInfo[i].m_BaselineCalInterval = static_cast<csc::UINT32>(-1);
        m_GroupInfo[i].m_BaselineCalTimestamp = 0;
        m_GroupInfo[i].m_IsGanged = false;
        m_GroupInfo[i].m_IsDynamicGangingEnable = true;
        m_GroupInfo[i].m_HasSharedGangChannels = false;
    }

    // -> init Group info
    for(csc::UINT32 i = 0; i <= CSCHDVI::HDVI_NUMBEROFCHANNELS; ++i)
    {
        // give the shadows an illegal default value
        m_ChannelInfo[i].m_RegAdminVIS.m_ulVoltageClamps     = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulMeasurementUnit   = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulIRange            = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulForceVoltage      = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulMonitorFeedback   = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulMode              = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulForceSense        = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulSlewRate          = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulKelvinClampsAlarm = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulTemperatureAlarm  = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulAlarmControl      = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulRTDACRange        = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulRTDACControl      = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulDACForce0Value    = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulDACForce1Value    = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulIClampSource      = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulIClampSink        = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulVClampHigh        = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulVClampLow         = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulStartMeasurement  = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulMeasurementConfig = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulTempAlarmControl  = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulTestCommand       = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulRelays            = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulWaveBufferStart   = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulWaveBufferStop    = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulEventControl      = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulMeasBufControl    = 0xDEADBABE;
	    m_ChannelInfo[i].m_RegAdminVIS.m_ulDACCorrection     = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulLimitVHi          = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulLimitVLo          = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulLimitIHi          = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulLimitILo          = 0xDEADBABE;
        m_ChannelInfo[i].m_RegAdminVIS.m_ulVISSelect         = 0xDEADBABE;
		m_ChannelInfo[i].m_RegAdminVIS.m_ulDiffPair          = 0xDEADBABE;

		m_ChannelInfo[i].m_WaveformMemManager = NULL;

		m_ChannelInfo[i].m_MeasureData.m_data = NULL;
		m_ChannelInfo[i].m_MeasureData.m_numSamples = 0;
    }

    m_PASWaveformMemManager[0] = NULL;
    m_PASWaveformMemManager[1] = NULL;

    m_isConnectStateDbg = !!getenv("HDVI_CONNECT_STATE_DBG");
    m_isSotCalledFirstTime = true;
}

CSCHDVICardImpl::~CSCHDVICardImpl()
{
    for(csc::UINT32 i = 0; i <= CSCHDVI::HDVI_NUMBEROFCHANNELS; ++i)
    {
        delete m_ChannelInfo[i].m_WaveformMemManager;
    }
    if(m_PASWaveformMemManager[0] != NULL)
        delete m_PASWaveformMemManager[0];
    if(m_PASWaveformMemManager[1] != NULL)
        delete m_PASWaveformMemManager[1];
}

void CSCHDVICardImpl::printConnectState(std::string msg)
{
  vector<csc::UINT32>::iterator itChan;
  for(itChan = m_ActiveChannels.begin(); itChan != m_ActiveChannels.end(); ++itChan) {
    csc::UINT32 con, gmode, fvcontrol;
    bool connected;
    getAdminRegChannel(*itChan, CSCHDVI_VIS_Mode, con);
    getAdminRegChannel(*itChan, CSCHDVI_VIS_RTDACControl, gmode);
    getAdminRegChannel(*itChan, CSCHDVI_VIS_ForceVoltage, fvcontrol);
    CSC::DMD::CSCHDVIMode groupmode = ((gmode & 0x0300) == 0x0100) ? CSC::DMD::HDVI_VIS : CSC::DMD::HDVI_PAS;
    bool gang_slave((0x1 == (fvcontrol & 0x7)));
    if(CSC::DMD::HDVI_PAS == groupmode)
      connected = ((con & 0x4000) == 0x4000);			
    else
      connected = ((con & 0x40) == 0x40);
    std::cout << msg
      << ", chan=" << (*itChan)
      << ", gang_slave=" << gang_slave
      << ", connected=" << connected
      << std::endl;
  }
}

bool CSCHDVICardImpl::reset(const csc::UINT32 grpID, CSCHDVI::resetOptions rot)
{
#ifdef HDVI_DBG_RSRC
std::cout <<">CSCHDVICardImpl::reset"<<std::endl;
#endif
    select(grpID);

	CSC::DMD::CSCForceMode fmode;
	getForceMode(grpID, fmode);
	// power consumption will go down to 0 for selected channels since we always reset the connections.
        if((fmode == CSC::DMD::VFIM) || (fmode == CSC::DMD::VFVM))
        {
		updatePowerConsumption(POWER_FV, POWER_FV, 0);
	}
	else
	{
		updatePowerConsumption(POWER_FI, POWER_FV, 0);
    }

//    if(rot & RESET_CONNECTIONS)
    {
        if(!resetConnections(grpID))
        {
            CSCErrorHDVI_ResetFailed e("");
            e.setFormattedMessage(e.getFormat(), "RESET_CONNECTIONS");
            THROW_FORMAT(e);
        }
    }

//    if(rot & RESET_SETTINGS)
    {
        if(!resetSettings(grpID))
        {
            CSCErrorHDVI_ResetFailed e("");
            e.setFormattedMessage(e.getFormat(), "RESET_SETTINGS");
            THROW_FORMAT(e);
        }
    }

    
    updateGangingConfig(grpID);
    
    // wait till the board is done resetting
    checkBusy(grpID); 
    
#ifdef HDVI_DBG_RSRC
std::cout <<"<CSCHDVICardImpl::reset"<<std::endl;
#endif
    return true;
}

bool CSCHDVICardImpl::resetSettings(const csc::UINT32 grpID)
{
#ifdef HDVI_DBG_RSRC
std::cout<<">CSCHDVICardImpl::resetSettings"<<std::endl;
#endif
    std::vector<csc::UINT32>::iterator itChan;

    select(grpID);

	if(m_ActiveChannels.size() == 0)
        return true;           // no need to reset a group without channels
		
    checkBusy(BUSY_ALL);

    csc::UINT32 ulVoltageClamps     = 0x0002 | 0x0008;
    csc::UINT32 ulMeasurementUnit   = 0x0002 | 0x20A4;
    csc::UINT32 ulIRange            = 0x0005 | 0x0008;
    csc::UINT32 ulForceVoltage      = 0x0003 | 0x0848;
    csc::UINT32 ulMonitorFeedback   = 0x0501 | 0x0A54;
    csc::UINT32 ulMode              = 0x1504 | 0xAA2A;
    csc::UINT32 ulForceSense        = 0x0030 | 0xA522;
    csc::UINT32 ulSlewRate          = 0x03D0 | 0x0424;
    csc::UINT32 ulKelvinClampsAlarm = 0x046F | 0x2A90; // latch the kelvin alarm to prevent high speed toggling of the output!
    csc::UINT32 ulTemperatureAlarm  = 0x0000 | 0x0A50;
    csc::UINT32 ulAlarmControl      = 0x0000 | 0x0008; // enable global KELVIN Alarm (temp disable...)
    csc::UINT32 ulRTDACRange        = 0x0002 | 0x0008;
    csc::UINT32 ulRTDACControl      = 0x0100 | 0x54A0;
    csc::UINT32 ulDACForce0Value    = VIS_double2hexV(0, VIS_VRANGE_7V);
    csc::UINT32 ulDACForce1Value    = VIS_double2hexI(0, VIS_IRANGE_256mA);
    csc::UINT32 ulIClampSource      = (csc::UINT32)(((DEFAULT_USR_ICLAMP_VALUE_SRC / VIS_IRANGE_1024mA) * 65535) + 0.5);
    csc::UINT32 ulIClampSink        = (csc::UINT32)(((DEFAULT_USR_ICLAMP_VALUE_SINK / VIS_IRANGE_1024mA) * 65535) + 0.5);
    csc::UINT32 ulVClampHigh        = VIS_double2hexV(DEFAULT_USR_VCLAMP_VALUE_HI, VIS_VRANGE_7V);
    csc::UINT32 ulVClampLow         = VIS_double2hexV(DEFAULT_USR_VCLAMP_VALUE_LO, VIS_VRANGE_7V);
    csc::UINT32 ulStartMeasurement  = 0x0000;
    csc::UINT32 ulMeasurementConfig = 0x1023 | 0x4508;
    csc::UINT32 ulTestCommand       = 0x0000; 
    csc::UINT32 ulTempAlarmControl  = 0x0280 | 0x102A; 	// set all options off
    csc::UINT32 ulWaveBufferStart   = 0x0000;
    csc::UINT32 ulWaveBufferStop    = 0x0000;
    csc::UINT32 ulEventControl      = 0x0E0D | 0x9010;
    csc::UINT32 ulMeasBufControl    = 0x000F | 0x0010;
    csc::UINT32 ulLimitVHi          = VIS_double2hexV(VIS_VRANGE_7V, VIS_VRANGE_7V);
    csc::UINT32 ulLimitVLo          = VIS_double2hexV(-VIS_VRANGE_7V, VIS_VRANGE_7V);
    csc::UINT32 ulLimitIHi          = VIS_double2hexI(VIS_IRANGE_256mA, VIS_IRANGE_256mA);
    csc::UINT32 ulLimitILo          = VIS_double2hexI(-VIS_IRANGE_256mA, VIS_IRANGE_256mA);
    csc::UINT32 ulVISSelect         = CSC::DMD::HDVI_VIS_REGISTER;
	csc::UINT32 ulDiffPair		  = 0x0000FFFF;

	for(itChan = m_ActiveChannels.begin(); itChan != m_ActiveChannels.end(); ++itChan)
    {
        if(m_ChannelInfo[*itChan].m_MeasureData.m_data != NULL)
            free (m_ChannelInfo[*itChan].m_MeasureData.m_data);

	m_ChannelInfo[*itChan].m_MeasureData.m_data         = NULL;
        m_ChannelInfo[*itChan].m_MeasureData.m_numSamples   = 0;

		m_ChannelInfo[*itChan].m_VISEvents                  = ulEventControl;
		m_ChannelInfo[*itChan].m_VISMeasEvents              = ulMeasBufControl;

		// init stored VIS State
		CHANNEL_VISSTATE.m_ulVoltageClamps       = ulVoltageClamps;
        CHANNEL_VISSTATE.m_ulMeasurementUnit     = ulMeasurementUnit;
        CHANNEL_VISSTATE.m_ulIRange              = ulIRange;
        CHANNEL_VISSTATE.m_ulForceVoltage        = ulForceVoltage;
        CHANNEL_VISSTATE.m_ulMonitorFeedback     = ulMonitorFeedback;
        CHANNEL_VISSTATE.m_ulMode                = ulMode;
        CHANNEL_VISSTATE.m_ulForceSense          = ulForceSense;
        CHANNEL_VISSTATE.m_ulSlewRate            = ulSlewRate;
        CHANNEL_VISSTATE.m_ulKelvinClampsAlarm   = 0x0; // dont use
        CHANNEL_VISSTATE.m_ulTemperatureAlarm    = 0x0; // dont use
        CHANNEL_VISSTATE.m_ulAlarmControl        = 0x0; // dont use
        CHANNEL_VISSTATE.m_ulRTDACRange          = ulRTDACRange;
        CHANNEL_VISSTATE.m_ulRTDACControl        = ulRTDACControl;
        CHANNEL_VISSTATE.m_ulDACForce0Value      = ulDACForce0Value;
        CHANNEL_VISSTATE.m_ulDACForce1Value      = ulDACForce1Value;
        CHANNEL_VISSTATE.m_ulIClampSource        = ulIClampSource;
        CHANNEL_VISSTATE.m_ulIClampSink          = ulIClampSink;
        CHANNEL_VISSTATE.m_ulVClampHigh          = ulVClampHigh;
        CHANNEL_VISSTATE.m_ulVClampLow           = ulVClampLow;
        CHANNEL_VISSTATE.m_ulStartMeasurement    = ulStartMeasurement;
        CHANNEL_VISSTATE.m_ulMeasurementConfig   = ulMeasurementConfig;
        CHANNEL_VISSTATE.m_ulTempAlarmControl    = ulTempAlarmControl; 
        CHANNEL_VISSTATE.m_ulTestCommand         = ulTestCommand;
        CHANNEL_VISSTATE.m_ulRelays              = 0x0; // dont use
        CHANNEL_VISSTATE.m_ulWaveBufferStart     = 0x0; // dont use
        CHANNEL_VISSTATE.m_ulWaveBufferStop      = 0x0; // dont use
        CHANNEL_VISSTATE.m_ulEventControl        = ulEventControl;
        CHANNEL_VISSTATE.m_ulMeasBufControl      = ulMeasBufControl;
        CHANNEL_VISSTATE.m_ulDACCorrection       = 0x0; // default to low accuracy
        CHANNEL_VISSTATE.m_ulLimitVHi            = ulLimitVHi;
        CHANNEL_VISSTATE.m_ulLimitVLo            = ulLimitVLo;
        CHANNEL_VISSTATE.m_ulLimitIHi            = ulLimitIHi;
        CHANNEL_VISSTATE.m_ulLimitILo            = ulLimitILo;
        CHANNEL_VISSTATE.m_ulVISSelect           = ulVISSelect;
		CHANNEL_VISSTATE.m_ulDiffPair            = ulDiffPair;
		
        // init stored PAS State
        CHANNEL_PASSTATE.m_ulVoltageClamps       = ulVoltageClamps;
        CHANNEL_PASSTATE.m_ulMeasurementUnit     = 0x0005;
        CHANNEL_PASSTATE.m_ulIRange              = 0x000B;
        CHANNEL_PASSTATE.m_ulForceVoltage        = 0x000C;
        CHANNEL_PASSTATE.m_ulMonitorFeedback     = (ulMonitorFeedback & 0xFC7F) | 0x200;
        CHANNEL_PASSTATE.m_ulMode                = 0x0002;
        CHANNEL_PASSTATE.m_ulForceSense          = 0x0028;
        CHANNEL_PASSTATE.m_ulSlewRate            = (ulSlewRate & 0xFFCF) | 0x20;
        CHANNEL_PASSTATE.m_ulKelvinClampsAlarm   = 0x0; // dont use
        CHANNEL_PASSTATE.m_ulTemperatureAlarm    = 0x0; // dont use
        CHANNEL_PASSTATE.m_ulAlarmControl        = 0x0; // dont use
        CHANNEL_PASSTATE.m_ulRTDACRange          = 0x000C;
        CHANNEL_PASSTATE.m_ulRTDACControl        = 0x0600;
        CHANNEL_PASSTATE.m_ulDACForce0Value      = 0x0; // dont use
        CHANNEL_PASSTATE.m_ulDACForce1Value      = 0x0; // dont use
        CHANNEL_PASSTATE.m_ulIClampSource        = ulIClampSource;
        CHANNEL_PASSTATE.m_ulIClampSink          = ulIClampSink;
        CHANNEL_PASSTATE.m_ulVClampHigh          = ulVClampHigh;
        CHANNEL_PASSTATE.m_ulVClampLow           = ulVClampLow;
        CHANNEL_PASSTATE.m_ulStartMeasurement    = ulStartMeasurement;
		CHANNEL_PASSTATE.m_ulMeasurementConfig   = ulMeasurementConfig;
        CHANNEL_PASSTATE.m_ulTempAlarmControl    = ulTempAlarmControl | 0x03; // PAS Temperature correction enabled and WE.;
        CHANNEL_PASSTATE.m_ulTestCommand         = ulTestCommand;
        CHANNEL_PASSTATE.m_ulRelays              = 0x0; // dont use
        CHANNEL_PASSTATE.m_ulWaveBufferStart     = 0x0; // dont use
        CHANNEL_PASSTATE.m_ulWaveBufferStop      = 0x0; // dont use
        CHANNEL_PASSTATE.m_ulEventControl        = ulEventControl;
        CHANNEL_PASSTATE.m_ulMeasBufControl      = ulMeasBufControl;
		CHANNEL_PASSTATE.m_ulDACCorrection       = 0x0;
        CHANNEL_PASSTATE.m_ulLimitVHi            = 0x0; // dont use
        CHANNEL_PASSTATE.m_ulLimitVLo            = 0x0; // dont use
        CHANNEL_PASSTATE.m_ulLimitIHi            = 0x0; // dont use
        CHANNEL_PASSTATE.m_ulLimitILo            = 0x0; // dont use
        CHANNEL_PASSTATE.m_ulVISSelect           = 0x0; // dont use
		CHANNEL_PASSTATE.m_ulDiffPair            = ulDiffPair;
    }

    if(m_GroupInfo[m_CurrentSelection].m_UsesEvenChans)
    {
    	// Clearing is moved to LoadInit()  Issue 0010575
//        if(m_PASWaveformMemManager[0] != 0)
//            delete m_PASWaveformMemManager[0];
//        m_PASWaveformMemManager[0] = new wfmemManagement(CSCHDVI::PAS_WAVEFORM_SIZE);   //EVEN
        m_PASSettings[0].m_TriggerEvent     = 0x08;
        m_PASSettings[0].m_ulPASTriggerMux  = 0x0009;
        m_PASSettings[0].m_PASRunMode       = CSC::DMD::HDVI_SELF_CLOCKED;
    }

    if(m_GroupInfo[m_CurrentSelection].m_UsesOddChans)
    {
    	// Clearing is moved to LoadInit()  Issue 0010575
//        if(m_PASWaveformMemManager[1] != 0)
//            delete m_PASWaveformMemManager[1];
//        m_PASWaveformMemManager[1] = new wfmemManagement(CSCHDVI::PAS_WAVEFORM_SIZE);   //ODD
        m_PASSettings[1].m_TriggerEvent     = 0x09;
        m_PASSettings[1].m_ulPASTriggerMux  = 0x000A;
        m_PASSettings[1].m_PASRunMode       = CSC::DMD::HDVI_SELF_CLOCKED;
    }
    
    // first disable the DACCorrection!
    writeReg(CSCHDVI_VIS_DACCorrection, 0x0);
	
	// 20091029 Set DGS to ground during reset
	//VISWrite(CSCHDVI_VIS_ForceSence             , 0xC000          , 0xFFFF);
        
    //--All registers to a default state
    // registers with a shadow
    VISWrite(CSCHDVI_VIS_VoltageClamps          , ulVoltageClamps       , 0xFFFF);
    VISWrite(CSCHDVI_VIS_MeasurementUnit        , ulMeasurementUnit     , 0xFFFF);
    VISWrite(CSCHDVI_VIS_CMRRAdjust             , ulIRange              , 0xFFFF);
    VISWrite(CSCHDVI_VIS_ForceVoltage           , ulForceVoltage        , 0xFFFF);
    VISWrite(CSCHDVI_VIS_MonitorFeedback        , ulMonitorFeedback     , 0xFFFF);
    VISWrite(CSCHDVI_VIS_Mode                   , ulMode                , 0xFFFF);

    //VISWrite(CSCHDVI_VIS_ForceSence             , ulForceSense          , 0x3FFF); //  dont clear the DGS yet
    VISWrite(CSCHDVI_VIS_ForceSence             , ulForceSense          , 0xFFFF); //  dont clear the DGS yet
    VISWrite(CSCHDVI_VIS_SlewRateOptions        , ulSlewRate            , 0xFFFF);
    VISWrite(CSCHDVI_VIS_KelvinClampAlarms      , ulKelvinClampsAlarm   , 0xFFFF);
    VISWrite(CSCHDVI_VIS_TemperatureAlarm       , ulTemperatureAlarm    , 0xFFFF);
    VISWrite(CSCHDVI_VIS_AlarmControl           , ulAlarmControl        , 0xFFFF);
    VISWrite(CSCHDVI_VIS_RTDACRangeSel          , ulRTDACRange          , 0xFFFF);
    VISWrite(CSCHDVI_VIS_RTDACControl           , ulRTDACControl        , 0xFFFF);
    // set the value after the wf buffer is initialized!
    // we dont know whats in the buffer
    //VISWrite(CSCHDVI_VIS_RTDACForce0Value       , ulDACForce0Value      , 0xFFFF);
    //VISWrite(CSCHDVI_VIS_RTDACForce1Value       , ulDACForce1Value      , 0xFFFF);
    VISWrite(CSCHDVI_VIS_ICLSource              , ulIClampSource        , 0xFFFF);
    VISWrite(CSCHDVI_VIS_ICLSink                , ulIClampSink          , 0xFFFF);
	//VISWrite(CSCHDVI_VIS_ICLSource              , 0                     , 0xFFFF);
    //VISWrite(CSCHDVI_VIS_ICLSink                , 0                     , 0xFFFF);
    VISWrite(CSCHDVI_VIS_VCLSource              , ulVClampHigh          , 0xFFFF);
    VISWrite(CSCHDVI_VIS_VCLSink                , ulVClampLow           , 0xFFFF);
    VISWrite(CSCHDVI_VIS_StartMeasurement       , ulStartMeasurement    , 0xFFFF);
    VISWrite(CSCHDVI_VIS_Measurement_Config     , ulMeasurementConfig   , 0xFFFF);
    VISWrite(CSCHDVI_Temp_Alarm_Control         , ulTempAlarmControl    , 0xFFFF);

    //--Reset all alarms
    VISWrite(CSCHDVI_VIS_AlarmControl           , 0x0150 | 0x02A0   , 0xFFFF);    //dont touch the alarm settings (last nible)
    VISWrite(CSCHDVI_VIS_AlarmControl           , 0x0000 | 0x02A0   , 0xFFFF);    

    VISWrite(CSCHDVI_VIS_TestCommand            , ulTestCommand        | 0x0040 , 0xFFFF); // clear the alarms only once
    VISWrite(CSCHDVI_VIS_WaveBufStart           , ulWaveBufferStart    , 0xFFFF);
    VISWrite(CSCHDVI_VIS_WaveBufEnd             , ulWaveBufferStop     , 0xFFFF);
    VISWrite(CSCHDVI_VIS_Events                 , ulEventControl       , 0xFFFF);
    VISWrite(CSCHDVI_VIS_MeasBufControl         , ulMeasBufControl     , 0xFFFF);

    // registers without a shadow
    VISWrite(CSCHDVI_VIS_ADDERStartAddr         , 0x0000            , 0xFFFF);
    VISWrite(CSCHDVI_VIS_ADDERIncAddr           , 0x0000            , 0xFFFF);
    VISWrite(CSCHDVI_VIS_VMid                   , 0x0000 | 0x0010   , 0xFFFF);
    VISWrite(CSCHDVI_VIS_MeasBufPointer         , 0x0000            , 0xFFFF);
    VISWrite(CSCHDVI_VIS_WaveBufPointer         , 0x0000            , 0xFFFF);

    VISWrite(CSCHDVI_VIS_RTDACForce0Value       , ulDACForce0Value      , 0xFFFF);
    VISWrite(CSCHDVI_VIS_RTDACForce1Value       , ulDACForce1Value      , 0xFFFF);
    
    // set the default limits
    VISWrite(CSCHDVI_SW_LIMITVHI                , ulLimitVHi        , 0xFFFF);
    VISWrite(CSCHDVI_SW_LIMITVLO                , ulLimitVLo        , 0xFFFF);
    VISWrite(CSCHDVI_SW_LIMITIHI                , ulLimitIHi        , 0xFFFF);
    VISWrite(CSCHDVI_SW_LIMITILO                , ulLimitILo        , 0xFFFF);
    VISWrite(CSCHDVI_SW_VISSELECT               , ulVISSelect       , 0xFFFF);
	VISWrite(CSCHDVI_SW_DIFFPAIR                , ulDiffPair        , 0xFFFF);

    // defauld PAS Mode
    //selectPASMode(m_CurrentSelection, CSC::DMD::HDVI_PAS_REGISTER); // dont use function
	writeReg(CSCHDVI_PAS_MMODE, 0x0);
    m_PASMode = CSC::DMD::HDVI_PAS_REGISTER;

    PASWrite(CSCHDVI_PAS_LoopMode               , 0x0000            );
    PASWrite(CSCHDVI_PAS_StartAddress           , 0x0000            );
    PASWrite(CSCHDVI_PAS_EndAddress             , 0x0000            );
    PASWrite(CSCHDVI_PAS_AddressCounter         , 0x0000            );
    PASWrite(CSCHDVI_PAS_Range                  , 0x0001            );
    PASWrite(CSCHDVI_PAS_DAC                    , PAS_double2hexV(0,6));
    PASWrite(CSCHDVI_PAS_ReTriggerMode          , 0x0000            );
    PASWrite(CSCHDVI_PAS_TriggerClockSelect     , 0x0009            ); //PAS  || trig : SW, clock : T2
    
    PASWrite(CSCHDVI_PAS_SampleClockDevider     , 0x01F4            );
    
    VISWrite(CSCHDVI_PAS_TriggerMux             , m_PASSettings[0].m_ulPASTriggerMux, 0xFFFF); //FPGA || T1: CTO_trig, T2: int clock
    VISWrite(CSCHDVI_PAS_TriggerMux | CSCHDVI_PAS_CHANNEL_B_OFFSET
                                                , m_PASSettings[1].m_ulPASTriggerMux, 0xFFFF); //FPGA || T1: CTO_trig, T2: int clock
    
    VISWrite(CSCHDVI_PAS_StartStopMode, 0x0, 0xFFFF);
    VISWrite(CSCHDVI_PAS_StartStopMode | CSCHDVI_PAS_CHANNEL_B_OFFSET, 0x0, 0xFFFF);

    // enable the DACCorrection again
    // Fix SPR146528 - Change the HDVI default accuracy mode from high to low
    //VISWrite(CSCHDVI_VIS_DACCorrection          , 0x1 | (VIS_DACCR_AVG_COUNTER << 4) , 0xFFFF);
	
	// 20091029 restore the DGS
	//VISWrite(CSCHDVI_VIS_ForceSence             , ulForceSense          , 0xC000);

    checkBusy(BUSY_ALL);
   
#ifdef HDVI_DBG_RSRC
std::cout<<"<CSCHDVICardImpl::resetSettings"<<std::endl;
#endif
    return true;
}

bool CSCHDVICardImpl::resetConnections(const csc::UINT32 grpID)
{
#ifdef HDVI_DBG_RSRC
std::cout <<">CSCHDVICardImpl::resetConnections"<<std::endl;
#endif
    select(grpID);
    checkBusy(BUSY_ALL);
	
    if(m_ActiveChannels.size() == 0)
        return true;           // no need to reset a group without channels

    VISWrite(CSCHDVI_VIS_Mode                   , 0x8080 , 0xC0C0);
    VISWrite(CSCHDVI_IC_CALRelays               , 0x0000 , 0xFFFF);
    VISWrite(CSCHDVI_IC_CALLoad                 , 0x0000 , 0xFFFF);
    VISWrite(CSCHDVI_VIS_Relays                 , 0x000A , 0xFFFF); // added WE bits
    VISWrite(CSCHDVI_IC_GangRelays              , 0x0000 , 0xFFFF);

    checkBusy(BUSY_ALL);
    
#ifdef HDVI_DBG_RSRC
std::cout <<"<CSCHDVICardImpl::resetConnections"<<std::endl;
#endif
    return true;
}

void CSCHDVICardImpl::init()
{
    // only readback from the hardware if we are working online and its forced.
    m_TesterOnline = CSCTesterMode::getInstance()->isTesterOnLine();
    if(m_TesterOnline && HDVI_FORCE_HARDWARE_READBACK && 
    	getenv("HDVI_HW_READBACK") != NULL)
        m_DoHardwareRead = true;
    else
        m_DoHardwareRead = false;

    GET_CPU_MHZ(cpuFreq);
    TimerMode = TIMER_ON;
}

void CSCHDVICardImpl::loadInit()
{
#ifdef HDVI_DBG_RSRC
std::cout <<">CSCHDVICardImpl::loadInit"<<std::endl;
#endif
    m_TesterOnline = CSCTesterMode::getInstance()->isTesterOnLine();
    if(m_TesterOnline && HDVI_FORCE_HARDWARE_READBACK && 
    	getenv("HDVI_HW_READBACK") != NULL)
        m_DoHardwareRead = true;
    else
        m_DoHardwareRead = false;

    //cout << "HDVI tester mode status: " << ((m_TesterOnline == true) ? "Online" : "Offline") << endl;

    checkBusy(BUSY_ALL);
    
    writeReg(CSCHDVI_BI_Page                , 0x0000);
    writeReg(CSCHDVI_IC_GROUP_VISSelect0    , 0x0);
    writeReg(CSCHDVI_IC_GROUP_VISSelect32   , 0x0);
    writeReg(CSCHDVI_IC_GROUP_VISSelect64   , 0x0);
    // -> Load cal values from flash. TODO: is this the best place to double this?
    writeReg(CSCHDVI_IC_MemoryBankSelect    , 0x0800);
    while(m_TesterOnline && ((readReg(CSCHDVI_IC_ICStatus2) & 0x0004) > 0))
        MicroSecDelay::wait(100);

    checkBusy(BUSY_ALL);
    
    if(m_TesterOnline)
    {
        // get the hardware revision of the board
        m_BIRevision = readReg(CSCHDVI_BI_FPGARevision);
        m_ICRevision = readReg(CSCHDVI_IC_FPGARevision);
        m_ICBuildDate = readReg(CSCHDVI_IC_FPGABuildDate);
	
        csc::UINT32 boardrev = m_ICRevision >> 28;
		if(boardrev > HDVI_BOARD_REV_F)
		{
                char msg[32];
                CSCErrorHDVI_Internal e("");
                sprintf(msg, "Unknown board revision: %d!",boardrev);
                e.setFormattedMessage(e.getFormat(), msg);
                THROW_FORMAT(e);
        }
		m_HARDWARE_ID = (hardwareID)boardrev;
        //cout << "HDVI Board Revision: " << m_HARDWARE_ID << endl;
        //cout.flush();
    }
    else
        m_HARDWARE_ID = HDVI_BOARD_OFFLINE;
    
    // -> Load system predefined signal map
    loadSysSignalMap();

    checkBusy(BUSY_ALL);

    // -> Select all the channels on the board
    selectBrdGrp(IC_SG_SYS_BRD_ALL);
    // set PAS interval on once (which means never at this point);
    //VISWrite(CSCHDVI_SW_PASBASELINE_INTERVAL, (csc::UINT32) -1, 0xFFFFFFFF);

    // load static DAC cal values
    if(m_TesterOnline)
    {
        checkBusy(BUSY_ALL);
        // load DAC cal values
        writeReg(CSCHDVI_VIS_TestCommand, 0x0008);
        checkBusy(BUSY_ALL);
        // load the PAS Cal values out of the eeprom
        writeReg(CSCHDVI_PAS_I2C_PageAddress, 0x1);
        checkBusy(BUSY_ALL);
	    // clear DACCal Tables
    	writeReg(CSCHDVI_VIS_TestCommand, 0x1000);
    }

    // -> Select no channels
    selectBrdGrp(IC_SG_SYS_BRD_NONE);

    m_PowerConsumption = 0;

    for(csc::UINT32 grpID = 0; grpID < CSCHDVI::IC_SG_GRP_MAX + 1; ++grpID)
    {
		// initialize Basline Calibration values
		m_GroupInfo[grpID].m_BaselineCalInterval = (csc::UINT32)-1;
		m_GroupInfo[grpID].m_BaselineCalTimestamp = 0;
		//m_GroupInfo[grpID].m_HasSharedGangChannels = false; // dont set to false, load signal map is already done.
		
        resetSettings(grpID);
        resetConnections(grpID);
    }
    
    // Clear all waveforms (issue 0010575)
    
    // reset the VIS waveforms
    for(csc::UINT32 i = 0; i < CSCHDVI::HDVI_NUMBEROFCHANNELS; ++i)
    {
        if(m_ChannelInfo[i].m_WaveformMemManager != NULL)
			delete m_ChannelInfo[i].m_WaveformMemManager;
		m_ChannelInfo[i].m_WaveformMemManager   = new wfmemManagement(CSCHDVI::VIS_WAVEFORM_SIZE);
    }

    // reset the PAS waveforms
    if(m_PASWaveformMemManager[0] != NULL)
        delete m_PASWaveformMemManager[0];
    m_PASWaveformMemManager[0] = new wfmemManagement(CSCHDVI::PAS_WAVEFORM_SIZE);   // EVEN

    if(m_PASWaveformMemManager[1] != NULL)
        delete m_PASWaveformMemManager[1];
    m_PASWaveformMemManager[1] = new wfmemManagement(CSCHDVI::PAS_WAVEFORM_SIZE);   // ODD

    // Do not waste on clearing it here since init is only called once at the very beginning. It's already empty.
    // m_modesByLoadedWfName.clear();

	// Moved to the end of loadInit. This is needed so the GDT can be used without running a program
    clearQualifySite();
#ifdef HDVI_DBG_RSRC
std::cout <<"<CSCHDVICardImpl::loadInit"<<std::endl;
#endif
}

void CSCHDVICardImpl::initSource()
{
#ifdef HDVI_DBG_RSRC
std::cout <<">CSCHDVICardImpl::initSource"<<std::endl;
#endif
    selectBrdGrp(IC_SG_SYS_BRD_ALL);
    // Initialize the source to VIS after the Adapterboard Resolve
    VISWrite(CSCHDVI_VIS_RTDACControl, 0x0100 | 0x54A0, 0xFFFF);
    resetSettings(m_CurrentSelection);
#ifdef HDVI_DBG_RSRC
std::cout <<"<CSCHDVICardImpl::initSource"<<std::endl;
#endif
}

bool CSCHDVICardImpl::loadSysSignalMap()
{
#ifdef HDVI_DBG_RSRC
std::cout <<">CSCHDVICardImpl::loadSysSignalMap"<<std::endl;
#endif
    if( setSysDiagMap() == false ){
        return false;
    }

    if( setSysDefMap() == false ) {
        return false;
    }

    if( setBrdDefMap() == false ) {
        return false;
    }

    return true;
#ifdef HDVI_DBG_RSRC
std::cout <<"<CSCHDVICardImpl::loadSysSignalMap"<<std::endl;
#endif
}

bool CSCHDVICardImpl::setSysDiagMap()
{
    UINT32 grpprt0, grpprt1, grpprt2, grpprt3;
    
    //Write all single selections to the Memory
    writeReg( CSCHDVI_IC_MemoryBankSelect , 0x0080 );
        
    csc::UINT32 grpNum(IC_SG_SYS_CH_DEF_Start);
    for(csc::UINT32 i = 0; i < IC_SG_SYS_CH_DEF_Num; ++i)
    {
        grpprt0 = grpprt1 = grpprt2 = grpprt3 = 0;
        
        if(i < 18)          grpprt0 = 1 << i;
        else if(i < 36)     grpprt1 = 1 << (i - 18);
        else if(i < 54)     grpprt2 = 1 << (i - 36);
        else                grpprt3 = 1 << (i - 54);
        
        writeReg(CSCHDVI_IC_GROUP_Data + 0x10 * grpNum + 0x0 , grpprt0);
        writeReg(CSCHDVI_IC_GROUP_Data + 0x10 * grpNum + 0x4 , grpprt1);
        writeReg(CSCHDVI_IC_GROUP_Data + 0x10 * grpNum + 0x8 , grpprt2);
        writeReg(CSCHDVI_IC_GROUP_Data + 0x10 * grpNum + 0xC , grpprt3);
        
        m_GroupInfo[grpNum].m_groupchan[0] = grpprt0;
        m_GroupInfo[grpNum].m_groupchan[1] = grpprt1;
        m_GroupInfo[grpNum].m_groupchan[2] = grpprt2;
        m_GroupInfo[grpNum].m_groupchan[3] = grpprt3;
        
        if (i % 2)
            m_GroupInfo[grpNum].m_UsesOddChans = true;
        else
            m_GroupInfo[grpNum].m_UsesEvenChans = true;

#ifdef HDVI_DBG_RSRC
dumpRsrcMem("setSysDiagMap",getSlot(),grpNum,grpprt0,grpprt1,grpprt2,grpprt3);
#endif
        ++grpNum;
    }
    return true;
}

bool CSCHDVICardImpl::setSysDefMap()
{
    csc::UINT32 data[IC_SG_SYS_Num][4] = { 
      {0x0003FFFF, 0x0003FFFF, 0x0003FFFF, 0x0003FFFF}, // SYS_ALL
      {0x00000000, 0x00000000, 0x00000000, 0x00000000}, // SYS_NONE
      {0x0002AAAA, 0x0002AAAA, 0x0002AAAA, 0x0002AAAA}, // SYS_ODD
      {0x00015555, 0x00015555, 0x00015555, 0x00015555}, // SYS_EVEN
    };

    //Write all single selections to the Memory
    writeReg( CSCHDVI_IC_MemoryBankSelect , 0x080 );
    
    csc::UINT grpNum = IC_SG_SYS_DEF_SIG_Start;
    for(csc::UINT32 i = 0; i < IC_SG_SYS_Num; ++i)
    {
        writeReg(CSCHDVI_IC_GROUP_Data + 0x10 * grpNum + 0x0 , data[i][0]);
        writeReg(CSCHDVI_IC_GROUP_Data + 0x10 * grpNum + 0x4 , data[i][1]);
        writeReg(CSCHDVI_IC_GROUP_Data + 0x10 * grpNum + 0x8 , data[i][2]);
        writeReg(CSCHDVI_IC_GROUP_Data + 0x10 * grpNum + 0xC , data[i][3]);
        
        m_GroupInfo[grpNum].m_groupchan[0] = data[i][0];
        m_GroupInfo[grpNum].m_groupchan[1] = data[i][1];
        m_GroupInfo[grpNum].m_groupchan[2] = data[i][2];
        m_GroupInfo[grpNum].m_groupchan[3] = data[i][3];
        
#ifdef HDVI_DBG_RSRC
dumpRsrcMem("setSysDefMap",getSlot(),grpNum,data[i][0],data[i][1],data[i][2],data[i][3]);
#endif
        ++grpNum;
    }

    m_GroupInfo[IC_SG_SYS_ALL].m_UsesOddChans = true;
    m_GroupInfo[IC_SG_SYS_ALL].m_UsesEvenChans = true;
    m_GroupInfo[IC_SG_SYS_ODD].m_UsesOddChans = true;
    m_GroupInfo[IC_SG_SYS_EVEN].m_UsesEvenChans = true;

    return true;
}

bool CSCHDVICardImpl::setBrdDefMap()
{
    csc::UINT32 data[IC_SG_SYS_BRD_DEF_Num][4] = { 
      {0x0003FFFF, 0x0003FFFF, 0x0003FFFF, 0x0003FFFF}, // BRD_ALL
      {0x00000000, 0x00000000, 0x00000000, 0x00000000}, // BRD_NONE
      {0x0002AAAA, 0x0002AAAA, 0x0002AAAA, 0x0002AAAA}, // BRD_ODD
      {0x00015555, 0x00015555, 0x00015555, 0x00015555}, // BRD_EVEN
    };

    //Write all single selections to the Memory
    writeReg( CSCHDVI_IC_MemoryBankSelect , 0x080 );

    csc::UINT grpNum(IC_SG_SYS_BRD_DEF_Start);
    for(csc::UINT32 i = 0; i < IC_SG_SYS_BRD_DEF_Num; ++i)
    {
        writeReg(CSCHDVI_IC_GROUP_Data + 0x10 * grpNum + 0x0 , data[i][0]);
        writeReg(CSCHDVI_IC_GROUP_Data + 0x10 * grpNum + 0x4 , data[i][1]);
        writeReg(CSCHDVI_IC_GROUP_Data + 0x10 * grpNum + 0x8 , data[i][2]);
        writeReg(CSCHDVI_IC_GROUP_Data + 0x10 * grpNum + 0xC , data[i][3]);
        
        m_GroupInfo[grpNum].m_groupchan[0] = data[i][0];
        m_GroupInfo[grpNum].m_groupchan[1] = data[i][1];
        m_GroupInfo[grpNum].m_groupchan[2] = data[i][2];
        m_GroupInfo[grpNum].m_groupchan[3] = data[i][3];
    
#ifdef HDVI_DBG_RSRC
dumpRsrcMem("setBrdDefMap",getSlot(),grpNum,data[i][0],data[i][1],data[i][2],data[i][3]);
#endif
        ++grpNum;
    }   
        
    m_GroupInfo[IC_SG_SYS_BRD_ALL].m_UsesOddChans = true;
    m_GroupInfo[IC_SG_SYS_BRD_ALL].m_UsesEvenChans = true;
    m_GroupInfo[IC_SG_SYS_BRD_ODD].m_UsesOddChans = true;
    m_GroupInfo[+ IC_SG_SYS_BRD_EVEN].m_UsesEvenChans = true;

    return true;
}

bool CSCHDVICardImpl::loadSignalMap(char *&arrSigMap, UINT32 uiSigMapWidth,
				    UINT32 uiSigMapDepth)
{
    char msg[1024];
    if(arrSigMap)
    {
        char *pData = (char*) arrSigMap;

        // the width is 135 byes wide (17 = 135/8+1)
        if( uiSigMapWidth != 17 )
        {
            CSCErrorHDVI_Internal e("");
            sprintf(msg, "While loading the SignalMap: Signal map has an incorrect width. Expected: %d, Found: %u", 17, uiSigMapWidth);
            e.setFormattedMessage(e.getFormat(), msg);
            THROW_FORMAT(e);
        }

        UINT32 grpprt0, grpprt1, grpprt2, grpprt3;
        UINT32 gngprt0 = 0, gngprt1 = 0, gngprt2 = 0, gngprt3 = 0;
        UINT32 gangedchans = 0, gangmaster;
        UINT32 indexNum= 0;
        const UINT32 baseaddr = CSCHDVI_IC_GROUP_Data + (0x10 * IC_SG_User_StartGrp);
        UINT32 baseaddr_gangmasters;

		// arrays for checking if channels are shared between single and merged groups
		UINT32 singlechans[HDVI_NUMBEROFCHANNELS];
		UINT32 mergedchans[HDVI_NUMBEROFCHANNELS];
		memset(&singlechans, -1, sizeof(singlechans));
		memset(&mergedchans, -1, sizeof(mergedchans));
		// reset the gang share administration, only the user groups is needed
		for(csc::UINT32 grpID = IC_SG_User_StartGrp; grpID <= IC_SG_User_EndGrp; ++grpID)
		{
			m_GroupInfo[grpID].m_HasSharedGangChannels = false;
			// reset gangmaster group number also to ensure no old data exists
			m_GroupInfo[grpID].m_GangingMasterGroup = 0;
		}

		m_FreeGangGroups.clear();
		for(int i = 0; i < IC_SG_SYS_GANG_Num; ++i)
		{
			m_FreeGangGroups.insert(IC_SG_SYS_GANG_Start + i);
		}
                //std::cout << "loadSignalMap: m_FreeGangGroupSize = " << m_FreeGangGroups.size() << std::endl;
		
        checkBusy(BUSY_ALL);
        
        //Write all single selections to the Memory
        writeReg( CSCHDVI_IC_MemoryBankSelect , 0x080 );

        for( indexNum = 0; indexNum < uiSigMapDepth; indexNum++ )
        {
			gangedchans = 0;
            gngprt0 = gngprt1 = gngprt2 = gngprt3 = 0;
            
            //assamble 4 * 18 bit values out of the first 9 byte values
            grpprt0  = (*pData) & 0xFF;             pData++;
            grpprt0 |= ((*pData) & 0xFF) << 8;      pData++;
            grpprt0 |= ((*pData) & 0x03) << 16;

			for(int j = 0; j < 18; j++){
				if((grpprt0 & (1 << j)) > 0)
				{
					singlechans[j] = indexNum;
				}
			}

            grpprt1  = ((*pData) & 0xFC) >> 2;      pData++;
            grpprt1 |= ((*pData) & 0xFF) << 6;      pData++;
            grpprt1 |= ((*pData) & 0x0F) << 14;
			
			for(int j = 0; j < 18; j++){
				if((grpprt1 & (1 << j)) > 0)
				{
					singlechans[j + 18] = indexNum;
				}
			}

            grpprt2  = ((*pData) & 0xF0) >> 4;      pData++;
            grpprt2 |= ((*pData) & 0xFF) << 4;      pData++;
            grpprt2 |= ((*pData) & 0x3F) << 12;

			for(int j = 0; j < 18; j++){
				if((grpprt2 & (1 << j)) > 0)
				{
					singlechans[j + 36] = indexNum;
				}
			}

            grpprt3  = ((*pData) & 0xC0) >> 6;      pData++;
            grpprt3 |= ((*pData) & 0xFF) << 2;      pData++;
            grpprt3 |= ((*pData) & 0xFF) << 10;     pData++;

   			for(int j = 0; j < 18; j++){
				if((grpprt3 & (1 << j)) > 0)
				{
					singlechans[j + 54] = indexNum;
				}
			}

            // logical channels, bytes 9..16
            for(csc::UINT32 i = 9; i < 17; ++i)
            {
                for(csc::UINT32 bit = 0; bit < 8; ++bit)
                {
                    if(((*pData) & (1 << bit)) > 0)
                    {
//                        gangedchans = 0;
                        // ganged channel found
                        if((i * 8 + bit) < 108)         // gang 2
                             { gangedchans = 2; gangmaster = (i * 8 + bit - 72 ) * 2;}
                        else if((i * 8 + bit) < 126)    // gang 4
                             { gangedchans = 4; gangmaster = (i * 8 + bit - 108) * 4;}
                        else if((i * 8 + bit) < 135)    // gang 8
                             { gangedchans = 8; gangmaster = (i * 8 + bit - 126) * 8;}
                        else 
                        {
                            CSCErrorHDVI_Internal e("");
                            sprintf(msg, "While loading the SignalMap: Signal map has an illegal channel for ganging: %u", (i * 8 + bit));
                            e.setFormattedMessage(e.getFormat(), msg);
                            THROW_FORMAT(e);
                        }
                        
                        //printf("Ganged channel found for channel: %d to master %d, #%d\n", i * 8 + bit, gangmaster, gangedchans);
                        
                        // set gang masters and slaves for the user group
                        // set the gag masters only for the gang master group
                        if(gangmaster < 18) 
                        {
                            gngprt0 |= (1 <<  gangmaster);
                            for(csc::UINT g = gangmaster; g < (gangmaster + gangedchans); ++g)
                            {
                                if(g < 18)
                                    grpprt0 |= (1 <<  g);
                                else
                                    grpprt1 |= (1 <<  (g - 18));
								
								mergedchans[g] = indexNum;
							}
                        }
                        else if(gangmaster < 36)
                        {
                            gngprt1 |= (1 <<  (gangmaster - 18));
                            for(csc::UINT g = gangmaster; g < (gangmaster + gangedchans); ++g)
                            {
                                if(g < 36)
                                    grpprt1 |= (1 <<  (g - 18));
                                else
                                    grpprt2 |= (1 <<  (g - 36));
								
								mergedchans[g] = indexNum;
                            }
                        }
                        else if(gangmaster < 54)
                        {
                            gngprt2 |= (1 <<  (gangmaster - 36));
                            for(csc::UINT g = gangmaster; g < (gangmaster + gangedchans); ++g)
                            {
                                if(g < 54)
                                    grpprt2 |= (1 <<  (g - 36));
                                else
                                    grpprt3 |= (1 <<  (g - 54));
									
								mergedchans[g] = indexNum;
                            }
                        }
                        else
                        {
                            gngprt3 |= (1 <<  (gangmaster - 54));
                            for(csc::UINT g = gangmaster; g < (gangmaster + gangedchans); ++g)
                            {
                                if(g > 71) 
                                {
                                    CSCErrorChannelOutOfRangeException e("");
                                    e.setFormattedMessage(e.getFormat(), 0, g, 0, 71);
                                    THROW_FORMAT(e);        
                                }
                                grpprt3 |= (1 <<  (g - 54));
								
								mergedchans[g] = indexNum;
                            }
                        }
                        
                        m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_GangingAdmin.insert(make_pair(gangmaster, gangedchans));
                    }
                }
                pData++;
            }
/*			
			cout << indexNum << " : " ;
			cout << hex << grpprt3 << dec << " : ";
			cout << hex << grpprt2 << dec << " : ";
			cout << hex << grpprt1 << dec << " : ";
			cout << hex << grpprt0 << dec << endl;
*/			
			checkBusy(BUSY_ALL);
            
            // Write values to the hardware
            writeReg(baseaddr + 0x10 * indexNum + 0x0 , grpprt0);
            writeReg(baseaddr + 0x10 * indexNum + 0x4 , grpprt1);
            writeReg(baseaddr + 0x10 * indexNum + 0x8 , grpprt2);
            writeReg(baseaddr + 0x10 * indexNum + 0xC , grpprt3);
            
            checkBusy(BUSY_ALL);
            
            // Update grpInfo with VIS selections
            m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_groupchan[0] = grpprt0;
            m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_groupchan[1] = grpprt1;
            m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_groupchan[2] = grpprt2;
            m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_groupchan[3] = grpprt3;
            
            // Update grpInfo with PAS selections
            if( (grpprt0 & 0x2AAAA) > 0 || (grpprt1 & 0x2AAAA) > 0 ||
                (grpprt2 & 0x2AAAA) > 0 || (grpprt3 & 0x2AAAA) > 0 ||
                gangedchans > 0)
            {
                m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_UsesOddChans = true;
            }
            if( (grpprt0 & 0x15555) > 0 || (grpprt1 & 0x15555) > 0 ||
                (grpprt2 & 0x15555) > 0 || (grpprt3 & 0x15555) > 0 ||
                gangedchans > 0)
            {
                m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_UsesEvenChans = true;
            }
			
			for(unsigned int i = 0; i < HDVI_NUMBEROFCHANNELS; ++i)
			{
				// channel is used in both single and merged mode
				if((singlechans[i] != (UINT32)-1) && (mergedchans[i] != (UINT32)-1))
				{
					//cout << dec << i << " > " << (int)singlechans[i] << " : " << (int)mergedchans[i] << endl;
					m_GroupInfo[IC_SG_User_StartGrp + singlechans[i]].m_HasSharedGangChannels = true;
				}
			}

            
            //set ganging group if ganging is used
            if(gangedchans > 0)
            {
                const int gangGrpID(IC_SG_User_StartGrp + indexNum);

                //check if there are ganging groups left and we have an unallocated group
                if((!runOutResource()) && (0 == m_GroupInfo[gangGrpID].m_GangingMasterGroup))
                {
                    // get some number from the end of the set                 
                    std::set<csc::UINT32>::iterator nfgrp_it = --m_FreeGangGroups.end();
                    m_GroupInfo[gangGrpID].m_GangingMasterGroup = *nfgrp_it;
                    m_FreeGangGroups.erase(nfgrp_it);
                    //std::cout << "loadSignalMap: m_FreeGangGroupsSize = " << m_FreeGangGroups.size() << std::endl;
                }
                else
                {
                    // did we ran out of space?
                    if(runOutResource())
                    {
                        CSCErrorHDVI_Internal e("");
                        e.setFormattedMessage(e.getFormat(), "While loading the SignalMap: No more signal groups available for the ganging configuration");
                        THROW_FORMAT(e); 
                    }
            
                    // was there an existing group number? check it
                    if((IC_SG_SYS_GANG_Start > m_GroupInfo[gangGrpID].m_GangingMasterGroup) ||
                        (IC_SG_SYS_GANG_End < m_GroupInfo[gangGrpID].m_GangingMasterGroup))
                    {
                        CSCErrorHDVI_Internal e("");
                        sprintf(msg, "While loading the SignalMap: Unexpected existing gang group ID: %u", m_GroupInfo[gangGrpID].m_GangingMasterGroup);
                        e.setFormattedMessage(e.getFormat(), msg);
                        THROW_FORMAT(e); 
                    }
                    // other cases, just re-use the group
                }

                //printf("gngprts: %.4X\t%.4X\t%.4X\t%.4X\n", gngprt0, gngprt1, gngprt2, gngprt3);     
                
                checkBusy(BUSY_ALL);
                
                // Write values to the hardware
                baseaddr_gangmasters = CSCHDVI_IC_GROUP_Data + (0x10 * m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_GangingMasterGroup);
                writeReg(baseaddr_gangmasters + 0x0 , gngprt0);
                writeReg(baseaddr_gangmasters + 0x4 , gngprt1);
                writeReg(baseaddr_gangmasters + 0x8 , gngprt2);
                writeReg(baseaddr_gangmasters + 0xC , gngprt3);
                
                checkBusy(BUSY_ALL);

                // Update grpInfo with VIS selections
                m_GroupInfo[m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_GangingMasterGroup].m_groupchan[0] = gngprt0;
                m_GroupInfo[m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_GangingMasterGroup].m_groupchan[1] = gngprt1;
                m_GroupInfo[m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_GangingMasterGroup].m_groupchan[2] = gngprt2;
                m_GroupInfo[m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_GangingMasterGroup].m_groupchan[3] = gngprt3;
                
                // Update grpInfo with PAS selections
                if( (gngprt0 & 0x2AAAA) > 0 || (gngprt1 & 0x2AAAA) > 0 ||
                    (gngprt2 & 0x2AAAA) > 0 || (gngprt3 & 0x2AAAA) > 0 )
                {
                    m_GroupInfo[m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_GangingMasterGroup].m_UsesOddChans = true;
                }
                if( (gngprt0 & 0x15555) > 0 || (gngprt1 & 0x15555) > 0 ||
                    (gngprt2 & 0x15555) > 0 || (gngprt3 & 0x15555) > 0 )
                {
                    m_GroupInfo[m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_GangingMasterGroup].m_UsesEvenChans = true;
                }
            }
            checkBusy(BUSY_ALL);
#ifdef HDVI_DBG_RSRC
dumpRsrcMem("loadSignalMap",getSlot(),IC_SG_User_StartGrp + indexNum,gngprt0,gngprt1,gngprt2,gngprt3);
#endif
        }
		
        return true;
    }
    
    CSCErrorHDVI_Internal e("");
    e.setFormattedMessage(e.getFormat(), "While loading the SignalMap: Signal map == NULL");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::updateHWPinGrp(char   *&arrSigMap, 
                                     UINT32 uiSigMapWidth,
                                     UINT32 uiSigMapDepth,
                                     UINT32 uiGrpID          )
{
    char msg[1024];
    if(arrSigMap)
    {
        char *pData = (char*) arrSigMap;
        uiGrpID     = uiGrpID & 0xfff;

        // the width is 135 byes wide (17 = 135/8+1)
        if( uiSigMapWidth != 17 )
        {
            CSCErrorHDVI_Internal e("");
            sprintf(msg, "While loading the SignalMap: Signal map has an incorrect width. Expected: %d, Found: %d", 17, uiSigMapWidth);
            e.setFormattedMessage(e.getFormat(), msg);
            THROW_FORMAT(e);
        }

        if( uiSigMapDepth < uiGrpID ) {
            CSCErrorHDVI_Internal e("");
            sprintf(msg, "While loading the SignalMap: Signal map has an incorrect depth. Expected: %d, usage: %d", uiSigMapDepth, uiGrpID);
            e.setFormattedMessage(e.getFormat(), msg);
            THROW_FORMAT(e);
 
        }
        UINT32 grpprt0, grpprt1, grpprt2, grpprt3;
        UINT32 gngprt0 = 0, gngprt1 = 0, gngprt2 = 0, gngprt3 = 0;
        UINT32 gangedchans = 0, gangmaster;
        UINT32 indexNum= uiGrpID; 
        // clear the ganging info for a re-used pin group.
        m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_GangingAdmin.clear();
        const UINT32 baseaddr = CSCHDVI_IC_GROUP_Data + (0x10 * IC_SG_User_StartGrp);
        UINT32 baseaddr_gangmasters;

        checkBusy(BUSY_ALL);
        
        //Write all single selections to the Memory
        writeReg( CSCHDVI_IC_MemoryBankSelect , 0x080 );

        pData = pData + ( uiSigMapWidth * indexNum );
        //for( indexNum = 0; indexNum < uiSigMapDepth; indexNum++ )
        //{
            gangedchans = 0;
            gngprt0 = gngprt1 = gngprt2 = gngprt3 = 0;
            
            //assamble 4 * 18 bit values out of the first 9 byte values
            grpprt0  = (*pData) & 0xFF;             pData++;
            grpprt0 |= ((*pData) & 0xFF) << 8;      pData++;
            grpprt0 |= ((*pData) & 0x03) << 16;

            grpprt1  = ((*pData) & 0xFC) >> 2;      pData++;
            grpprt1 |= ((*pData) & 0xFF) << 6;      pData++;
            grpprt1 |= ((*pData) & 0x0F) << 14;

            grpprt2  = ((*pData) & 0xF0) >> 4;      pData++;
            grpprt2 |= ((*pData) & 0xFF) << 4;      pData++;
            grpprt2 |= ((*pData) & 0x3F) << 12;

            grpprt3  = ((*pData) & 0xC0) >> 6;      pData++;
            grpprt3 |= ((*pData) & 0xFF) << 2;      pData++;
            grpprt3 |= ((*pData) & 0xFF) << 10;     pData++;
            
            // logical channels, bytes 9..16
            for(csc::UINT32 i = 9; i < 17; ++i)
            {
                for(csc::UINT32 bit = 0; bit < 8; ++bit)
                {
                    if(((*pData) & (1 << bit)) > 0)
                    {
//                        gangedchans = 0;
                        // ganged channel found
                        if((i * 8 + bit) < 108)         // gang 2
                             { gangedchans = 2; gangmaster = (i * 8 + bit - 72 ) * 2;}
                        else if((i * 8 + bit) < 126)    // gang 4
                             { gangedchans = 4; gangmaster = (i * 8 + bit - 108) * 4;}
                        else if((i * 8 + bit) < 135)    // gang 8
                             { gangedchans = 8; gangmaster = (i * 8 + bit - 126) * 8;}
                        else 
                        {
                            CSCErrorHDVI_Internal e("");
                            sprintf(msg, "While loading the SignalMap: Signal map has an illegal channel for ganging: %d", (i * 8 + bit));
                            e.setFormattedMessage(e.getFormat(), msg);
                            THROW_FORMAT(e);
                        }
                        
                        //printf("Ganged channel found for channel: %d to master %d, #%d\n", i * 8 + bit, gangmaster, gangedchans);
                        
                        // set gang masters and slaves for the user group
                        // set the gag masters only for the gang master group
                        if(gangmaster < 18) 
                        {
                            gngprt0 |= (1 <<  gangmaster);
                            for(csc::UINT g = gangmaster; g < (gangmaster + gangedchans); ++g)
                            {
                                if(g < 18)
                                    grpprt0 |= (1 <<  g);
                                else
                                    grpprt1 |= (1 <<  (g - 18));
                            }
                        }
                        else if(gangmaster < 36)
                        {
                            gngprt1 |= (1 <<  (gangmaster - 18));
                            for(csc::UINT g = gangmaster; g < (gangmaster + gangedchans); ++g)
                            {
                                if(g < 36)
                                    grpprt1 |= (1 <<  (g - 18));
                                else
                                    grpprt2 |= (1 <<  (g - 36));
                            }
                        }
                        else if(gangmaster < 54)
                        {
                            gngprt2 |= (1 <<  (gangmaster - 36));
                            for(csc::UINT g = gangmaster; g < (gangmaster + gangedchans); ++g)
                            {
                                if(g < 54)
                                    grpprt2 |= (1 <<  (g - 36));
                                else
                                    grpprt3 |= (1 <<  (g - 54));
                            }
                        }
                        else
                        {
                            gngprt3 |= (1 <<  (gangmaster - 54));
                            for(csc::UINT g = gangmaster; g < (gangmaster + gangedchans); ++g)
                            {
                                if(g > 71) 
                                {
                                    CSCErrorChannelOutOfRangeException e("");
                                    e.setFormattedMessage(e.getFormat(), 0, g, 0, 71);
                                    THROW_FORMAT(e);        
                                }
                                grpprt3 |= (1 <<  (g - 54));
                            }
                        }
                        
                        m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_GangingAdmin.insert(make_pair(gangmaster, gangedchans));
                    }
                }  // for bit
                pData++;
            } // for i
            
            checkBusy(BUSY_ALL);
            
            // Write values to the hardware
            writeReg(baseaddr + 0x10 * indexNum + 0x0 , grpprt0);
            writeReg(baseaddr + 0x10 * indexNum + 0x4 , grpprt1);
            writeReg(baseaddr + 0x10 * indexNum + 0x8 , grpprt2);
            writeReg(baseaddr + 0x10 * indexNum + 0xC , grpprt3);
            
            checkBusy(BUSY_ALL);
            
            // Update grpInfo with VIS selections
            m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_groupchan[0] = grpprt0;
            m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_groupchan[1] = grpprt1;
            m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_groupchan[2] = grpprt2;
            m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_groupchan[3] = grpprt3;
            
            // Update grpInfo with PAS selections
            if( (grpprt0 & 0x2AAAA) > 0 || (grpprt1 & 0x2AAAA) > 0 ||
                (grpprt2 & 0x2AAAA) > 0 || (grpprt3 & 0x2AAAA) > 0 ||
                gangedchans > 0)
            {
                m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_UsesOddChans = true;
            }
            if( (grpprt0 & 0x15555) > 0 || (grpprt1 & 0x15555) > 0 ||
                (grpprt2 & 0x15555) > 0 || (grpprt3 & 0x15555) > 0 ||
                gangedchans > 0)
            {
                m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_UsesEvenChans = true;
            }
            
            //set ganging group if ganging is used
            if(gangedchans > 0)
            {
                const int gangGrpID(IC_SG_User_StartGrp + indexNum);
                
                //check if there are ganging groups left and we have an unallocated group
                if((!runOutResource()) && (0 == m_GroupInfo[gangGrpID].m_GangingMasterGroup))
                {
                    // get some number from the end of the set                 
                    std::set<csc::UINT32>::iterator nfgrp_it = --m_FreeGangGroups.end();
                    m_GroupInfo[gangGrpID].m_GangingMasterGroup = *nfgrp_it;
                    m_FreeGangGroups.erase(nfgrp_it);
                    //std::cout << "updateHWPinGrp: get new gang group, m_FreeGangGroupsSize = " << m_FreeGangGroups.size()
                    //  << ", m_GroupInfo[gangGrpID].m_GangingMasterGroup = " << m_GroupInfo[gangGrpID].m_GangingMasterGroup << std::endl;
                }
                else
                {
                  // did we ran out of space?
                  if(runOutResource())
                  {
                    CSCErrorHDVI_Internal e("");
                    e.setFormattedMessage(e.getFormat(), "While loading the SignalMap: No more signal groups available for the ganging configuration");
                    THROW_FORMAT(e); 
                  }
            
                  // was there an existing group number? check it
                  if((IC_SG_SYS_GANG_Start > m_GroupInfo[gangGrpID].m_GangingMasterGroup) ||
                      (IC_SG_SYS_GANG_End < m_GroupInfo[gangGrpID].m_GangingMasterGroup))
                  {
                      CSCErrorHDVI_Internal e("");
                      sprintf(msg, "While loading the SignalMap: Unexpected existing gang group ID: %d", m_GroupInfo[gangGrpID].m_GangingMasterGroup);
                      e.setFormattedMessage(e.getFormat(), msg);
                      THROW_FORMAT(e); 
                  }
                  //std::cout << "updateHWPinGrp: reuse gang group, m_GroupInfo[gangGrpID].m_GangingMasterGroup = " << m_GroupInfo[gangGrpID].m_GangingMasterGroup << std::endl;

                  // other cases, just re-use the group
                }

		// added for SPR146368				
		m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_IsGanged = true;
		m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_IsDynamicGangingEnable = true;
#if 0
                // keep this code for debugging the dynamic ganging envable
                std::cout << "updateHWPinGrp: m_GroupInfo[" << (IC_SG_User_StartGrp + indexNum)
                  << "].m_IsDynamicGangingEnable=" << m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_IsDynamicGangingEnable
                  <<  std::endl;
#endif

                //printf("gngprts: %.4X\t%.4X\t%.4X\t%.4X\n", gngprt0, gngprt1, gngprt2, gngprt3);     
                
                checkBusy(BUSY_ALL);
                
                // Write values to the hardware
                baseaddr_gangmasters = CSCHDVI_IC_GROUP_Data + (0x10 * m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_GangingMasterGroup);
                writeReg(baseaddr_gangmasters + 0x0 , gngprt0);
                writeReg(baseaddr_gangmasters + 0x4 , gngprt1);
                writeReg(baseaddr_gangmasters + 0x8 , gngprt2);
                writeReg(baseaddr_gangmasters + 0xC , gngprt3);
                
                checkBusy(BUSY_ALL);

                // Update grpInfo with VIS selections
                m_GroupInfo[m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_GangingMasterGroup].m_groupchan[0] = gngprt0;
                m_GroupInfo[m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_GangingMasterGroup].m_groupchan[1] = gngprt1;
                m_GroupInfo[m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_GangingMasterGroup].m_groupchan[2] = gngprt2;
                m_GroupInfo[m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_GangingMasterGroup].m_groupchan[3] = gngprt3;
                
                // Update grpInfo with PAS selections
                if( (gngprt0 & 0x2AAAA) > 0 || (gngprt1 & 0x2AAAA) > 0 ||
                    (gngprt2 & 0x2AAAA) > 0 || (gngprt3 & 0x2AAAA) > 0 )
                {
                    m_GroupInfo[m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_GangingMasterGroup].m_UsesOddChans = true;
                }
                if( (gngprt0 & 0x15555) > 0 || (gngprt1 & 0x15555) > 0 ||
                    (gngprt2 & 0x15555) > 0 || (gngprt3 & 0x15555) > 0 )
                {
                    m_GroupInfo[m_GroupInfo[IC_SG_User_StartGrp + indexNum].m_GangingMasterGroup].m_UsesEvenChans = true;
                }
            }
            checkBusy(BUSY_ALL);
	    //}
#ifdef HDVI_DBG_RSRC
dumpRsrcMem("updateHWPinGrp",getSlot(),IC_SG_User_StartGrp + indexNum,gngprt0,gngprt1,gngprt2,gngprt3);
#endif
        // SPR 191036, The grpID (m_CurrentSelection) may be coming down with new active channels assignment,
        // in order for select() to operate correctly, we need to invalidate the m_CurrentSelection.
        m_CurrentSelection = (m_CurrentSelection != 0) ? 0 : 1;

        return true;
    }
    
    CSCErrorHDVI_Internal e("");
    e.setFormattedMessage(e.getFormat(), "While loading the SignalMap: Signal map == NULL");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::runOutResource()
{
    return (0 == m_FreeGangGroups.size());
}

bool CSCHDVICardImpl::releaseGroupID(const csc::UINT32 grpID)
{
    if((IC_SG_User_StartGrp > grpID) || (IC_SG_User_EndGrp < grpID))
    {
        char msg[1024];
        CSCErrorHDVI_Internal e("");
        sprintf(msg, "While releasing a Signal Group: Illegal group number: %d", grpID);
        e.setFormattedMessage(e.getFormat(), msg);
        THROW_FORMAT(e);
    }
    
    if(0 == m_GroupInfo[grpID].m_GangingMasterGroup)
    {
        // return false when there is nothing to release
        return false;
    }
    
    // check uif the number is an actual valid number
    // this to make sure the free set does not get contaminated
    if((IC_SG_SYS_GANG_Start > m_GroupInfo[grpID].m_GangingMasterGroup) || 
        (IC_SG_SYS_GANG_End < m_GroupInfo[grpID].m_GangingMasterGroup))
    {
        char msg[1024];
        CSCErrorHDVI_Internal e("");
        sprintf(msg, "While releasing a internal Signal Group: Illegal gang master group number: %d", m_GroupInfo[grpID].m_GangingMasterGroup);
        e.setFormattedMessage(e.getFormat(), msg);
        THROW_FORMAT(e);
    }

    // add the number to the free set
    m_FreeGangGroups.insert(m_GroupInfo[grpID].m_GangingMasterGroup);
    // clear the gang master allocation
    m_GroupInfo[grpID].m_GangingMasterGroup = 0;
    
    // released an allocation, return true
    return true;
}

bool CSCHDVICardImpl::hasGangGroupAllocation(const csc::UINT32 grpID)
{
    if((IC_SG_User_StartGrp > grpID) || (IC_SG_User_EndGrp < grpID))
    {
        char msg[1024];
        CSCErrorHDVI_Internal e("");
        sprintf(msg, "While checking GangGroup allocation: Illegal group number: %d", grpID);
        e.setFormattedMessage(e.getFormat(), msg);
        THROW_FORMAT(e);
    }
    
    return !(0 == m_GroupInfo[grpID].m_GangingMasterGroup);
}

bool CSCHDVICardImpl::loadSiteMap(char *&arrSiteMap, UINT32 uiSiteMapWidth,
				    UINT32 uiSiteMapDepth)
{
    char msg[1024];
    
    // store the reg values until the end of the function and use a burstwrite
    csc::UINT32 siteRegValues[HDVI_NUMBEROFCHANNELS];
    memset(&siteRegValues, 0x0, sizeof(siteRegValues));
    
    if(arrSiteMap)
    {
        UINT32 *pData = (UINT32*) arrSiteMap;
        if( uiSiteMapWidth != 4 ){
            CSCErrorHDVI_Internal e("");
            sprintf(msg, "While loading the SiteMap: Site map has an incorrect width. Expected: %d, Found: %u", 4, uiSiteMapWidth);
            e.setFormattedMessage(e.getFormat(), msg);
            THROW_FORMAT(e);
        }
        
        UINT32 indexNum= 0;
        
        for( indexNum = 0; indexNum < uiSiteMapDepth; ++indexNum )
        {
            if(indexNum < HDVI_NUMBEROFCHANNELS)
            {
                // if the channel is shared over sites, put it at site number 1023
                // if a channel is part of site 1023, it will be active on any site selected
                if((*pData) & HDVI_NUMBEROFSITES) // 1024 or 0x400 sites
                {
                    siteRegValues[indexNum] = HDVI_ANYSITE;
                }
                else
                {
                    siteRegValues[indexNum] = (*pData) & HDVI_ANYSITE;
                }
            }
            else
            {
                csc::UINT32 realchannel, ganged;
                if(((*pData) & HDVI_ANYSITE) != HDVI_ANYSITE) // if a site is set ganging is used, ganged channels cannot be "any site"
                {
                    //cout << "Ganged channel: " << dec << indexNum << " -> " << hex << (*pData) << endl;

                    if(indexNum < 108)       { realchannel = (indexNum - 72 ) * 2; ganged = 2; }
                    else if(indexNum < 126)  { realchannel = (indexNum - 108) * 4; ganged = 4; }
                    else if(indexNum < 135)  { realchannel = (indexNum - 126) * 8; ganged = 8; }
                    else
                    {
                        CSCErrorHDVI_Internal e("");
                        sprintf(msg, "While loading the SiteMap: Unknown ganged channel number: %u", indexNum);
                        e.setFormattedMessage(e.getFormat(), msg);
                        THROW_FORMAT(e);  
                    }
                    
                    for(csc::UINT i = 0; i < ganged; ++i)
                    {
				// if the channel is shared over sites, put it at site number 1023
		                // if a channel is part of site 1023, it will be active on any site selected
		                if((*pData) & HDVI_NUMBEROFSITES) // 1024 or 0x400 sites
		                {
		                    siteRegValues[realchannel + i] = HDVI_ANYSITE;
		                }
		                else
		                {
		                    siteRegValues[realchannel + i] = (*pData) & HDVI_ANYSITE;
		                }
                    }
                }
            }
            pData++; 
        }
        
        burstWrite(CSCHDVI_IC_GROUP_SiteIDs, HDVI_NUMBEROFCHANNELS, siteRegValues);

		// Moved to the end of loadInit. This is needed so the GDT can be used without running a program
        //clearQualifySite();
        
        checkBusy(BUSY_ALL);
        
        return true;
    }
    
    CSCErrorHDVI_Internal e("");
    e.setFormattedMessage(e.getFormat(), "While loading the SiteMap: Site map == NULL");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::initGangingConfig()
{
    //return true;

    for(csc::UINT32 grpID = IC_SG_User_StartGrp; grpID <= IC_SG_User_EndGrp; ++grpID)
    {
        if(m_GroupInfo[grpID].m_GangingAdmin.size() == 0) //no ganging in this group
            continue;
        
        updateGangingConfig(grpID);
    }

    return true;
}

bool CSCHDVICardImpl::updateGangingConfig(csc::UINT32 grpID)
{
#ifdef HDVI_DBG_RSRC
std::cout <<">CSCHDVICardImpl::updateGangingConfig"<<std::endl;
#endif
    std::vector<csc::UINT32> grpChans;
    std::map<csc::UINT,csc::UINT>::iterator itergang;
    std::vector<csc::UINT32>::iterator iterchans;
    csc::UINT32 gangmaster, nrchans;
    csc::UINT32 gang8rel, congang, selgang;
    CSC::DMD::CSCForceMode mode;
    CSC::DMD::CSCHDVIOnOffStatus onoff;
    select(grpID);

    checkBusy(BUSY_ALL);
    
    gang8rel = VISRead(CSCHDVI_IC_GangRelays);  
    
    storeSelection();
    
    grpChans = m_GroupInfo[grpID].getChannels();
    getForceMode(grpID, mode);
    getOnOffStatus(m_CurrentSelection, onoff);
    
    for(iterchans = grpChans.begin(); iterchans != grpChans.end(); ++iterchans)
    {
        itergang = m_GroupInfo[grpID].m_GangingAdmin.find(*iterchans);
        if(itergang == m_GroupInfo[grpID].m_GangingAdmin.end()) // not a ganged channel
            continue;

	m_GroupInfo[grpID].m_IsGanged = true;

	// added for SPR146368
	gangmaster = itergang->first;
	nrchans = itergang->second;
			
        if((mode == CSC::DMD::VFIM) || (mode == CSC::DMD::VFVM))
        {
            switch(nrchans)
            {
                case 2: 
                    congang = 0x0080; 
                    selgang = 0x0001;
                    break;
                case 4:
                    congang = 0x0100;    
                    selgang = 0x0011;
                    break;
                case 8: 
                    congang = 0x0100;    
                    selgang = 0x0011;
					gang8rel |=   1 << (gangmaster / 8); // fix mantis #0010811 
                    break;
            }
        
            // set master configuration
            selectChannel(gangmaster);
//----------writeReg(Register---------------------------,-Value--|-WEbits-);
            VISWrite(CSCHDVI_VIS_ForceVoltage           , congang| 0x0840 , 0x0FF0);  // force selgang to 0 for the master

            // set slave configurations
            for(csc::UINT32 slave = gangmaster + 1; slave < (gangmaster + nrchans); ++slave)
            {
                selectChannel(slave);
//--------------writeReg(Register-----------------------,-Value--|-WEbits-);
                VISWrite(CSCHDVI_VIS_ForceVoltage       , selgang| 0x0048 , 0x007F); // select the ganging input and select ganging as force input
                VISWrite(CSCHDVI_VIS_Mode               , 0x0001 | 0x0002 , 0x0003); // Set in FI mode
                VISWrite(CSCHDVI_VIS_DACCorrection      , 0x0             , 0xFFFF); // disable DAC correction

				// disable event configuration (inc only, dec is not used anymore)
				m_ChannelInfo[slave].m_VISEvents        |= 0xF;
				VISWrite(CSCHDVI_VIS_Events             , m_ChannelInfo[slave].m_VISEvents | 0x10, 0xFFFF); 

                if(onoff == CSC::DMD::HDVI_OFF)
                {
                    // if not turned on, set VClamp level to 0V
                    // write directly to the hardware!
                    writeReg(CSCHDVI_VIS_VCLSource, VIS_double2hexV(0, VIS_VRANGE_7V));
                    writeReg(CSCHDVI_VIS_VCLSink, VIS_double2hexV(0, VIS_VRANGE_7V));
					// same for the IClamp!
					//writeReg(CSCHDVI_VIS_ICLSource, 0x0000);
			        //writeReg(CSCHDVI_VIS_ICLSink, 0x0000);
                }
                // enable the VClamps, disable IClamp
                VISWrite(CSCHDVI_VIS_KelvinClampAlarms, 0x0B00, 0xFFFF);

            }
        }
        else //IF mode
        {
            // just force out the IF
//----------writeReg(Register---------------------------,-Value--|-WEbits-);
            selgang = 0x0003;
            VISWrite(CSCHDVI_VIS_ForceVoltage           , selgang| 0x0048 , 0x007F);
            VISWrite(CSCHDVI_VIS_DACCorrection          , 0x0             , 0xFFFF); // disable DAC correction
			
			// added for SPR146368
			// set slave configurations
            for(csc::UINT32 slave = gangmaster + 1; slave < (gangmaster + nrchans); ++slave)
            {
                selectChannel(slave);
				
				// restore event configuration
				m_ChannelInfo[slave].m_VISEvents        = m_ChannelInfo[gangmaster].m_VISEvents;
				VISWrite(CSCHDVI_VIS_Events             , m_ChannelInfo[slave].m_VISEvents | 0x10, 0xFFFF); 

				// restore vclamp config
				if(onoff == CSC::DMD::HDVI_ON)
                {
					csc::UINT32 hex;
					getAdminReg(grpID,CSCHDVI_VIS_VCLSource,hex);
					VISWrite(CSCHDVI_VIS_VCLSource, hex, 0xFFFF);
					getAdminReg(grpID,CSCHDVI_VIS_VCLSink,hex);
					VISWrite(CSCHDVI_VIS_VCLSink, hex, 0xFFFF);
				}
				
				// enable the VClamps, disable IClamp
                VISWrite(CSCHDVI_VIS_KelvinClampAlarms, 0x0B00, 0xFFFF);
            }
        }
        checkBusy(BUSY_ALL);
    }
    
    restoreSelection();

    // update the ganging relays
    VISWrite(CSCHDVI_IC_GangRelays, gang8rel , 0xFFFF);  
    
#ifdef HDVI_DBG_RSRC
std::cout <<"<CSCHDVICardImpl::updateGangingConfig"<<std::endl;
#endif
    return true;
}

bool CSCHDVICardImpl::changeGanging(csc::UINT32 grpID, bool enableGanging)
{
#ifdef HDVI_DBG_RSRC
std::cout <<">CSCHDVICardImpl::changeGanging"<<std::endl;
#endif
	std::vector<csc::UINT32> grpChans;
    std::map<csc::UINT,csc::UINT>::iterator itergang;
    std::vector<csc::UINT32>::iterator iterchans;
    csc::UINT32 gangmaster, nrchans;
	CSC::DMD::CSCForceMode mode;
	CSC::DMD::CSCHDVIOnOffStatus onoff;
	
	select(grpID);
    checkBusy(BUSY_ALL);
    storeSelection();
    
    grpChans = m_GroupInfo[grpID].getChannels();
    getForceMode(grpID, mode);
	getOnOffStatus(grpID, onoff);
	
	for(iterchans = grpChans.begin(); iterchans != grpChans.end(); ++iterchans)
	{
		itergang = m_GroupInfo[grpID].m_GangingAdmin.find(*iterchans);
		if(itergang == m_GroupInfo[grpID].m_GangingAdmin.end()) // not a ganged channel
			continue;
			
		if((mode == CSC::DMD::VFIM) || (mode == CSC::DMD::VFVM))
		{
			// ganged channel found
			gangmaster = itergang->first;
			nrchans = itergang->second;
			
			// set slave configurations
			for(csc::UINT32 slave = gangmaster + 1; slave < (gangmaster + nrchans); ++slave)
			{
				
				selectChannel(slave);
				if(true == enableGanging)
				{
					csc::UINT32 selgang;
					switch(nrchans)
					{
						case 2: 
							selgang = 0x0001;
							break;
						case 4:
							selgang = 0x0011;
							break;
						case 8: 
							selgang = 0x0011;
							break;
					}
					
					VISWrite(CSCHDVI_VIS_Mode, 0xF, 0xF); // FI mode, not local sense
					VISWrite(CSCHDVI_VIS_ForceVoltage, selgang| 0x0048 , 0x007F); // select the ganging input and select ganging as force input
					
					// only turn on if the master is on
					if(onoff == CSC::DMD::HDVI_ON)
					{
						double src, sink;
						getIClampSrc(m_CurrentSelection,src);
						getIClampSink(m_CurrentSelection,sink);
						updatePowerConsumption(POWER_FV, POWER_FV, fmax(src, sink), true, false);
						
						VISWrite(CSCHDVI_VIS_Mode, 0x80C0, 0xC0C0); // turn on
					}
				}
				else
				{
					updatePowerConsumption(POWER_FV, POWER_FV, 0, false, true);
				
					VISWrite(CSCHDVI_VIS_Mode, 0x8080, 0xC0C0); // turn off
					VISWrite(CSCHDVI_VIS_ForceVoltage, 0x8, 0xF); // Sel-Force rt-dac
					VISWrite(CSCHDVI_VIS_Mode, 0xA, 0xF); // FV mode, local sense
				}
			}
			
			m_GroupInfo[grpID].m_IsGanged = enableGanging;
						
		}
	}
	
	restoreSelection();
	
#ifdef HDVI_DBG_RSRC
std::cout <<"<CSCHDVICardImpl::changeGanging"<<std::endl;
#endif
	return true;
}

bool CSCHDVICardImpl::loadJobWideSignalMap(char *&arrJobSigMap, UINT32 uiWidth,
					    UINT32 uiDepth)
{
    char msg[1024];
    
    if(arrJobSigMap)
    {
        char *pData = (char*) arrJobSigMap;

        // the width is 72->135 byes wide
        if( uiWidth != 17 ){
            CSCErrorHDVI_Internal e("");
            sprintf(msg, "While loading the JobWideSignalMap: Signal map has an incorrect width. Expected: %d, Found: %u", 17, uiWidth);
            e.setFormattedMessage(e.getFormat(), msg);
            THROW_FORMAT(e);
        }

        UINT32 grpprt0, grpprt1, grpprt2, grpprt3;
        UINT32 indexNum= 0, baseaddr;
        baseaddr = CSCHDVI_IC_GROUP_Data + 0x10 * IC_SG_JOB_DEF_SIG_Start;

        //Write all single selections to the Memory
        writeReg( CSCHDVI_IC_MemoryBankSelect , 0x080 );

        for( indexNum = 0; indexNum < uiDepth; indexNum++ )
        {
            //assamble 4 * 18 bit values out of the 9 byte values
            grpprt0  = (*pData) & 0xFF;             pData++;
            grpprt0 |= ((*pData) & 0xFF) << 8;      pData++;
            grpprt0 |= ((*pData) & 0x03) << 16;

            grpprt1  = ((*pData) & 0xFC) >> 2;      pData++;
            grpprt1 |= ((*pData) & 0xFF) << 6;      pData++;
            grpprt1 |= ((*pData) & 0x0F) << 14;

            grpprt2  = ((*pData) & 0xF0) >> 4;      pData++;
            grpprt2 |= ((*pData) & 0xFF) << 4;      pData++;
            grpprt2 |= ((*pData) & 0x3F) << 12;

            grpprt3  = ((*pData) & 0xC0) >> 6;      pData++;
            grpprt3 |= ((*pData) & 0xFF) << 2;      pData++;
            grpprt3 |= ((*pData) & 0xFF) << 10;     pData++;
            
            writeReg(baseaddr + 0x10 * indexNum + 0x0 , grpprt0);
            writeReg(baseaddr + 0x10 * indexNum + 0x4 , grpprt1);
            writeReg(baseaddr + 0x10 * indexNum + 0x8 , grpprt2);
            writeReg(baseaddr + 0x10 * indexNum + 0xC , grpprt3);

            checkBusy(BUSY_ALL);

            // Update grpInfo with VIS selections
            m_GroupInfo[IC_SG_JOB_DEF_SIG_Start + indexNum].m_groupchan[0] = grpprt0;
            m_GroupInfo[IC_SG_JOB_DEF_SIG_Start + indexNum].m_groupchan[1] = grpprt1;
            m_GroupInfo[IC_SG_JOB_DEF_SIG_Start + indexNum].m_groupchan[2] = grpprt2;
            m_GroupInfo[IC_SG_JOB_DEF_SIG_Start + indexNum].m_groupchan[3] = grpprt3;
            
            // Update grpInfo with PAS selections
            if( (grpprt0 & 0x2AAAA) > 0 || (grpprt1 & 0x2AAAA) > 0 ||
                (grpprt2 & 0x2AAAA) > 0 || (grpprt3 & 0x2AAAA) > 0)
            {
                m_GroupInfo[IC_SG_JOB_DEF_SIG_Start + indexNum].m_UsesOddChans = true;
            }
            if( (grpprt0 & 0x15555) > 0 || (grpprt1 & 0x15555) > 0 ||
                (grpprt2 & 0x15555) > 0 || (grpprt3 & 0x15555) > 0)
            {
                m_GroupInfo[IC_SG_JOB_DEF_SIG_Start + indexNum].m_UsesEvenChans = true;
            }
            
            // TODO: skip the ganged channels for now (part 10 to 17)
            pData += 8;
#ifdef HDVI_DBG_RSRC
dumpRsrcMem("loadJobWideSignalMap",getSlot(),IC_SG_JOB_DEF_SIG_Start + indexNum,grpprt0,grpprt1,grpprt2,grpprt3);
#endif
        }
        return true;
    }
    
    checkBusy(BUSY_ALL);
    
    CSCErrorHDVI_Internal e("");
    e.setFormattedMessage(e.getFormat(), "While loading the JobWideSignalMap: Signal map == NULL");
    THROW_FORMAT(e);
}
  
bool CSCHDVICardImpl::getQualifySite( int &siteCount, csc::UINT32 *qualifiedSiteBits)
{
    UINT32 *ptr = qualifiedSiteBits; 
    siteCount = HDVI_NUMBEROFSITES; // 1024 = 32 registers * 32 sites
    for (int i = 0; i < 32; i++) {
        // site registers cannot be read back, use shadow admin instead
        *ptr = m_siteBitsShadow[i];
        ptr++;
    }
    return true;
}

bool CSCHDVICardImpl::setQualifySite(  int siteCount,  csc::UINT32 *qualifiedSiteBits)
{
    int bitsPerReg = 32;
    UINT32 *ptr = qualifiedSiteBits; 
    int numRegs = (siteCount % bitsPerReg) ? (siteCount / bitsPerReg) + 1 : (siteCount / bitsPerReg);
    
    m_siteCountShadow = siteCount;
    
    for (int i = 0; i<numRegs; i++) {
        writeReg(CSCHDVI_IC_GROUP_ActiveSites + 0x4 * i , *ptr);
        m_siteBitsShadow[i] = *ptr;
        ptr++;  
    }
    m_ActiveSiteChanged = true;
    return true;
}

bool CSCHDVICardImpl::updateQualifySite(  int siteCount, int wordOffset, int wordCount,  csc::UINT32 *qualifiedSiteBits)
{
    if (m_siteCountShadow != siteCount)
        return setQualifySite(siteCount, qualifiedSiteBits);		// make sure to do the full initialization once

    int end = wordOffset + wordCount;
    for (int ii = wordOffset; ii < end; ii++) {
        writeReg(CSCHDVI_IC_GROUP_ActiveSites + 0x4 * ii , qualifiedSiteBits[ii]);
        m_siteBitsShadow[ii] = qualifiedSiteBits[ii];
    }
    m_ActiveSiteChanged = true;
    return true;
}

void CSCHDVICardImpl::clearQualifySite()
{
    for (int i = 0; i < 32; i++) 
    {
        writeReg(CSCHDVI_IC_GROUP_ActiveSites + 0x4 * i , 0x0);
		m_siteBitsShadow[i] = 0x0;
    }
    m_ActiveSiteChanged = true;
}

void CSCHDVICardImpl::updateActiveChannels()
{
    m_ActiveChannels = getActiveChannels2(m_CurrentSelection);
}

std::vector<csc::UINT32> CSCHDVICardImpl::getActiveChannels2(csc::UINT32 grpID)
{
    VectorOfChannels tempchans;
    VectorOfChannels::iterator itChan;
	VectorOfChannels::iterator itChanFound;
    std::vector<csc::UINT32> activechans;
    
    if ( m_resID != 0 )
    {
        ResourceMapUtil::getChannelsOfGroupOnAnInstrument(grpID, m_resID, tempchans);

        // need to filter it out since this vector contains ganged channels instead of unique channels
        for(itChan = tempchans.begin(); itChan != tempchans.end(); ++itChan)
        {
            if (*itChan < HDVI_NUMBEROFCHANNELS)
            {
				// check if the channel is already added
				bool found = false;
				for(itChanFound = activechans.begin(); (!found) && (itChanFound != activechans.end()); ++itChanFound)
				{
					if(*itChanFound == *itChan)
					{
						found = true;
					}
				}
				if(!found)
				{
				    activechans.push_back(*itChan);
				}
            }
            else
            {   // ganged channel number
                csc::UINT32 basechan;
                if(*itChan < 108)
                {
                    basechan = (*itChan - 72) * 2;
					// check if the channel is already added
					bool found = false;
					for(itChanFound = activechans.begin(); (!found) && (itChanFound != activechans.end()); ++itChanFound)
					{
						if(*itChanFound == basechan)
						{
							found = true;
						}
					}
					if(!found)
					{
						for(int i = 0; i < 2; ++i)
						{
							activechans.push_back(basechan + i);
						}
					}
                }
                else if (*itChan < 126)
                {
                    basechan = (*itChan - 108) * 4;
					// check if the channel is already added
					bool found = false;
					for(itChanFound = activechans.begin(); (!found) && (itChanFound != activechans.end()); ++itChanFound)
					{
						if(*itChanFound == basechan)
						{
							found = true;
						}
					}
					if(!found)
					{
						for(int i = 0; i < 4; ++i)
						{
							activechans.push_back(basechan + i);
						}
					}
                }
                else if (*itChan < 135)
                {
                    basechan = (*itChan - 126) * 8;
					bool found = false;
					for(itChanFound = activechans.begin(); (!found) && (itChanFound != activechans.end()); ++itChanFound)
					{
						if(*itChanFound == basechan)
						{
							found = true;
						}
					}
					if(!found)
					{
                        for(int i = 0; i < 8; ++i)
                        {
                            activechans.push_back(basechan + i);
                        }
					}
                }
                else
                {
                    char msg[1024];
                    CSCErrorHDVI_Internal e("");
                    sprintf(msg, "While updating the active channels: Unknown ganged channel number: %d", *itChan);
                    e.setFormattedMessage(e.getFormat(), msg);
                    THROW_FORMAT(e);
                }
            }
        }
    }
	
	//we didnt recieve channels from DMD, lets try to get them from the hardware
    if (activechans.size() == 0)
    {
		if(m_TesterOnline)
		{ // get them from the hardware
	        csc::UINT32 active_chans_00, active_chans_32, active_chans_64;
	            
	        storeSelection();
	        select(grpID);
	    
	        active_chans_00 = readReg(CSCHDVI_IC_GROUP_VISSelect0_RO);
	        if(active_chans_00 > 0)
	        {
	            for(int i = 0; i < 32; ++i)
	                if(active_chans_00 & (1 << i))
	                    activechans.push_back(i);
	        }
	        
	        active_chans_32 = readReg(CSCHDVI_IC_GROUP_VISSelect32_RO);
	        if(active_chans_32 > 0)
	        {
	            for(int i = 0; i < 32; ++i)
	                if(active_chans_32 & (1 << i))
	                    activechans.push_back(i + 32);
	        }
	        
	        active_chans_64 = readReg(CSCHDVI_IC_GROUP_VISSelect64_RO);
	        if(active_chans_64 > 0)
	        {
	            for(int i = 0; i < 8; ++i)
	                if(active_chans_64 & (1 << i))
	                    activechans.push_back(i + 64);
	        }
	        
	        restoreSelection();
		}
		else
		{ // get them from the administration
			csc::UINT32 active_chans_0, active_chans_1, active_chans_2,active_chans_3;
	            
	    
	        active_chans_0 = m_GroupInfo[grpID].m_groupchan[0];
			active_chans_1 = m_GroupInfo[grpID].m_groupchan[1];
			active_chans_2 = m_GroupInfo[grpID].m_groupchan[2];
			active_chans_3 = m_GroupInfo[grpID].m_groupchan[3];
			
	        if(active_chans_0 > 0)
	        {
	            for(int i = 0; i < 18; ++i)
	                if(active_chans_0 & (1 << i))
	                    activechans.push_back(i);
	        }
	        
	        if(active_chans_1 > 0)
	        {
	            for(int i = 0; i < 18; ++i)
	                if(active_chans_1 & (1 << i))
	                    activechans.push_back(i + 18);
	        }
	        
	        if(active_chans_2 > 0)
	        {
	            for(int i = 0; i < 18; ++i)
	                if(active_chans_2 & (1 << i))
	                    activechans.push_back(i + 36);
	        }
			
			if(active_chans_3 > 0)
	        {
	            for(int i = 0; i < 18; ++i)
	                if(active_chans_3 & (1 << i))
	                    activechans.push_back(i + 54);
	        }
		} 
    }
	
    return activechans;
}


csc::UINT32 CSCHDVICardImpl::getChannelForSite(csc::UINT32 siteNum)
{
    SlotChannelList siteChannels;
    ResourceMapUtil::getAsigGroupChannelsForAsite( 
                        createSignalID((m_uiInstrumentType << 8), m_CurrentSelection), 
                        siteNum, 
                        siteChannels);
                        
    if(siteChannels.size() > 0)
    {
        return siteChannels[0].channelNum();
    }
    
    return HDVI_NUMBEROFCHANNELS;
}

void CSCHDVICardImpl::sot(bool resetAtEotStatus)
{
#ifdef HDVI_DBG_RSRC
std::cout <<">CSCHDVICardImpl::sot"<<std::endl;
#endif
//START_FUNC_TIMER(0)
    // get kelvin alarm
    csc::UINT32 kelvinAlarm;
    csc::UINT32 allSiteBits[32];
	csc::UINT32 backupSiteBits[32];
    
    selectBrdGrp(IC_SG_SYS_BRD_ALL);

    if (m_isConnectStateDbg)
        printConnectState("sot: begin");

    if ( ! resetAtEotStatus && ! m_isSotCalledFirstTime)
        return;
    m_isSotCalledFirstTime = false;

    // Enable all sites for reset     (issue 0010802: CSCHDVICardImpl::readReg() Error When Using Two HDVIs in the TestProgram (CSC00165519) )
    for (int i = 0; i < 32; i++) 
	{
        backupSiteBits[i] = m_siteBitsShadow[i];
	}
		
	for (int i = 0; i < 32; i++) 
        allSiteBits[i] = 0xFFFFFFFF;
    setQualifySite(HDVI_NUMBEROFSITES, allSiteBits);

    kelvinAlarm = VISRead(CSCHDVI_VIS_AlarmStatus);
    kelvinAlarm &= 0x0008;

    m_PowerConsumption = 0;
	
	selectBrdGrp(IC_SG_SYS_BRD_ALL);
	resetSettings(m_CurrentSelection);
    resetConnections(m_CurrentSelection);

    initGangingConfig();

    if(kelvinAlarm > 0)
    {
        selectBrdGrp(IC_SG_SYS_BRD_ALL);
        // clear DACCal Tables
    	writeReg(CSCHDVI_VIS_TestCommand, 0x1000);
    }
    if (m_isConnectStateDbg)
        printConnectState("sot: end");

    selectBrdGrp(IC_SG_SYS_BRD_NONE);

    // enable events
    //writeReg(0x00D4, 0x00FF);   // ------> BI_BP_EVENT_CTRL  (Pass-thru Events 1 thru 8)
	// disable all events by default
	writeReg(0x00D4, 0x0000);   // ------> BI_BP_EVENT_CTRL  (Pass-thru Events 1 thru 8)

	// TBD - need to remove after FPGA support read/mask register on BI_BP_EVENT_CTRL
	m_biBpEventCtrlReg = 0x0000;

	// set event config as input only
    writeReg(0x0148, 0x0200); // ------> Enable all 8 Event-Lines to the IC

	// check if BaseLine cal needs to be done
	time_t rawtime;
	time(&rawtime);
	for(csc::UINT32 grpID = 0; grpID < CSCHDVI::IC_SG_GRP_MAX + 1; ++grpID)
    {
	    signed int interval = m_GroupInfo[grpID].m_BaselineCalInterval;
        signed int timestamp = m_GroupInfo[grpID].m_BaselineCalTimestamp;

		if(interval >= 0)
		{
            if(timestamp + interval <= rawtime)
			{
    			cout << endl << endl << "Doing baseline cal for group " << grpID << endl;
				cout << timestamp << " " << interval << " " << rawtime << endl;
	    		cout.flush();
                DoBaselineCalibration(grpID);
			}
		}
    }

    // restore enabled sites	
    setQualifySite(HDVI_NUMBEROFSITES, backupSiteBits);
    
	selectBrdGrp(IC_SG_SYS_BRD_NONE);
	
//STOP_FUNC_TIMER("CardImpl:SOT", 0)	
#ifdef HDVI_DBG_RSRC
std::cout <<"<CSCHDVICardImpl::sot"<<std::endl;
#endif
}

void CSCHDVICardImpl::eot(bool resetAtEotStatus)
{
#ifdef HDVI_DBG_RSRC
std::cout <<">CSCHDVICardImpl::eot"<< std::endl;
#endif
//START_FUNC_TIMER(0)
    m_PowerConsumption = 0;
    
    selectBrdGrp(IC_SG_SYS_BRD_ALL);
    if (m_isConnectStateDbg)
        printConnectState("eot: begin");

    if ( ! resetAtEotStatus)
      return;

    resetSettings(m_CurrentSelection);
    resetConnections(m_CurrentSelection);

	//clearQualifySite();
    clearRoutes();

    if (m_isConnectStateDbg)
      printConnectState("eot: end");

//STOP_FUNC_TIMER("CardImpl:EOT", 0)		
#ifdef HDVI_DBG_RSRC
std::cout <<"<CSCHDVICardImpl::eot"<<std::endl;
#endif
}

double CSCHDVICardImpl::VIS_hex2doubleV(csc::UINT32 hexval, double range)
{
    if(range == VIS_VRANGE_1V8)
        return (((double)hexval) / 65535) * 4.0 + 0.125 - 2.0;
    else if(range == VIS_VRANGE_3V6)
        return (((double)hexval) / 65535) * 8.0 + 0.25 - 4.0;
    else
        return (((double)hexval) / 65535) * 16.0 + 0.5 - 8.0;
}

csc::UINT32 CSCHDVICardImpl::VIS_double2hexV(double realval, double range)
{
    if(range == VIS_VRANGE_1V8)
        return (csc::UINT32)(((realval -0.125 + 2.0) * 65535 / 4.0) + 0.5);
    else if(range == VIS_VRANGE_3V6)
        return (csc::UINT32)(((realval -0.25 + 4.0) * 65535 / 8.0) + 0.5);
    else
        return (csc::UINT32)(((realval -0.5 + 8.0) * 65535 / 16.0) + 0.5);
}

double CSCHDVICardImpl::VIS_hex2doubleI(csc::UINT32 hexval, double range)
{
    if(range >= VIS_IRANGE_256mA)
        return ((((double)hexval) / 65535) * 2 * 0.512 - 0.512);
    else
        return ((((double)hexval) / 65535) * 2 * range - range);
}

csc::UINT32 CSCHDVICardImpl::VIS_double2hexI(double realval, double range)
{
    if(range >= VIS_IRANGE_256mA)
        return (csc::UINT32)(((realval + 0.512) * 65535 / (2 * 0.512)) + 0.5); 
    else
        return (csc::UINT32)(((realval + range) * 65535 / (2 * range)) + 0.5);
}

double CSCHDVICardImpl::ADC_hex2double(csc::UINT32 hexval, csc::UINT32 multiplier)
{
    signed int reshex = hexval;// >> 2;      
    // create a signed long
    reshex = (reshex & 0x20000) ? 0xFFFC0000 | reshex : reshex & 0x0003FFFF;
    double res = ((double)reshex) * (((ADC_REFERENCE * 8)/65535.0) / 4.0) / multiplier;
    return res;
}

double CSCHDVICardImpl::PAS_hex2doubleV(csc::UINT32 hexval, double range)
{
    if(range == 3.0)
        return (hexval * (3.01 / 65535)) - 0.01;
    else
        return (hexval * (6.02 / 65535)) - 0.02;
}

csc::UINT32 CSCHDVICardImpl::PAS_double2hexV(double realval, double range)
{
    double resolution;
    double dblHexVal;
    csc::UINT32 hexval;
    if(range == 3.0)
    {
        resolution = 3.01 / 65535;
        dblHexVal = (realval + 0.01) / resolution;
        hexval = (csc::UINT32)(dblHexVal + 0.5);
    }
    else
    {
        resolution = 6.02 / 65535;
        dblHexVal = (realval + 0.02) / resolution;
        hexval = (csc::UINT32)(dblHexVal + 0.5);
    }
    return hexval;
}

bool CSCHDVICardImpl::select(const csc::UINT32 grpID)
{
    if((grpID != m_CurrentSelection) || m_ActiveSiteChanged)	// check if active changed (issue 0010637)
    {
        m_ActiveSiteChanged = false;
        writeReg(CSCHDVI_IC_GROUP_Select, grpID);
        m_CurrentSelection = grpID;
        updateActiveChannels();
#ifdef HDVI_DBG_RSRC
dumpRsrc("select", grpID);
#endif
    }
    return true;
}

void CSCHDVICardImpl::selectBrdGrp(const csc::UINT32 grpNum)
{
    if((grpNum != m_CurrentSelection))
    {
        writeReg(CSCHDVI_IC_GROUP_Select, grpNum);
        m_CurrentSelection = grpNum;
        updateActiveChannels();
#ifdef HDVI_DBG_RSRC
dumpRsrc("selectBrdGrp", grpNum);
#endif
    }
}

void CSCHDVICardImpl::selectChannel(const csc::UINT32 channel)
{
    if(channel >= HDVI_NUMBEROFCHANNELS)
        return;
    
    csc::UINT grpID = IC_SG_SYS_CH_DEF_Start + channel;

    if((grpID != m_CurrentSelection))
    {
        writeReg(CSCHDVI_IC_GROUP_Select, grpID);
        m_CurrentSelection = grpID;
		// doesnt work offline!
        //updateActiveChannels();
		// since we know what we selected, just update it
        m_ActiveChannels.clear();
		m_ActiveChannels.push_back(channel);
#ifdef HDVI_DBG_RSRC
dumpRsrc("selectChannel", grpID);
#endif
    }
}

bool CSCHDVICardImpl::enableAlarm(CSC::DMD::CSCHDVIAlarmCond toBeEnabled)
{
    storeSelection();
    selectBrdGrp(IC_SG_SYS_BRD_ALL);
    if(toBeEnabled & CSC::DMD::HDVI_KELVIN)
        VISWrite(CSCHDVI_VIS_KelvinClampAlarms           , 0x0020 | 0x0080, 0x00E0);  // enable CPU-Kel_En, leave Sel-Global-Kel to select Real time alarm
    else
    {
        CSCErrorHDVI_AlarmEnable e("");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);
    }
    restoreSelection();
    return true;
}

bool CSCHDVICardImpl::disableAlarm(CSC::DMD::CSCHDVIAlarmCond toBeDisabled)
{
    storeSelection();
    selectBrdGrp(IC_SG_SYS_BRD_ALL);
    if(toBeDisabled & CSC::DMD::HDVI_KELVIN)
        VISWrite(CSCHDVI_VIS_KelvinClampAlarms           , 0x0000 | 0x0080 , 0x00E0);  // disable CPU-Kel_En
    else
    {
        CSCErrorHDVI_AlarmDisable e("");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);
    }         
    restoreSelection();                                
    return true;
}

bool CSCHDVICardImpl::getAlarmEnableStatus(CSC::DMD::CSCHDVIAlarmCond& alarmCond)
{
    csc::UINT32 alarmResult = 0;
    csc::UINT32 alarms[HDVI_NUMBEROFCHANNELS];
    
    storeSelection();
    selectBrdGrp(IC_SG_SYS_BRD_ALL);
    
    checkBusy(m_CurrentSelection);
    for(csc::UINT32 i = 0; i < HDVI_NUMBEROFCHANNELS; ++i)
    {
        selectChannel(i);
        alarms[i] = VISRead(CSCHDVI_VIS_KelvinClampAlarms);
        //printf("Enabled Alarm: %.8lX for channel %ld\n", alarms[i], i);
        //OT Alarm always on!
        alarmResult |= CSC::DMD::HDVI_TEMPERATURE;    
        // update kelvin alarm
        alarmResult |= ((alarms[i] & 0x0020) ? CSC::DMD::HDVI_KELVIN  : CSC::DMD::HDVI_NONE);
        // update VClamps alarm
        alarmResult |= ((alarms[i] & 0x0100) ? CSC::DMD::HDVI_VOLTAGE : CSC::DMD::HDVI_NONE);
        // update IClamps alarm
        alarmResult |= ((alarms[i] & 0x0400) ? CSC::DMD::HDVI_CURRENT : CSC::DMD::HDVI_NONE);
    }
    
    restoreSelection();
    alarmCond = (CSC::DMD::CSCHDVIAlarmCond)alarmResult;
    return true;
}

bool CSCHDVICardImpl::getRealtimeAlarm(bool& alarm)
{
    csc::UINT32 alarms[HDVI_NUMBEROFCHANNELS];
    alarm = true;

    storeSelection();
    
    selectBrdGrp(IC_SG_SYS_BRD_ALL);
    
    VISWrite(CSCHDVI_VIS_TestCommand, 0x4800, 0xFFFF);
    
    for(csc::UINT32 i = 0; i < HDVI_NUMBEROFCHANNELS; ++i)
    {
        selectChannel(i);
        alarms[i] = VISRead(CSCHDVI_VIS_AlarmControl);
        //if (alarms[i] & 0x7800) //check if any alarm is set
        if (alarms[i] & 0x3000) //check if any alarm is set (ignore kelvin and vclamp for now)
        {
            //printf("Realtime Alarm: %.8lX for channel %ld\n", alarms[i], i);
            restoreSelection();
            return true;
        }
    }
    restoreSelection();
    
    alarm = false;
    return true;  
}

bool CSCHDVICardImpl::getLatchedAlarm(bool& alarm)
{
    alarm = false;
    csc::UINT32 hexval = readReg(CSCHDVI_IC_ICStatus2);  
    if((hexval & 0x20 ) == 0x20)
    {
        alarm = true;
    }
        
    return true;  
}

bool CSCHDVICardImpl::resetAlarms()
{
    // select all channels
    storeSelection();
    selectBrdGrp(IC_SG_SYS_BRD_ALL);
    
    // reset latched alarms
    VISWrite(CSCHDVI_VIS_TestCommand, 0x0040 , 0xFFFF);
    
    // wait till the firmware is done resetting and rechecking the alarms
    
    
    restoreSelection();
    
    return true;
}

bool CSCHDVICardImpl::enableAlarm(const csc::UINT32 grpID, CSC::DMD::CSCHDVIAlarmCond toBeEnabled)
{
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
    if(isVISChannel(grpID))
    {
        if(toBeEnabled & CSC::DMD::HDVI_KELVIN)
        {
            VISWrite(CSCHDVI_VIS_KelvinClampAlarms           , 0x0020 | 0x0080, 0x00E0);  // enable CPU-Kel_En, leave Sel-Global-Kel to select Real time alarm
        }
        else
        {
            CSCErrorHDVI_AlarmEnable e("");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);  
        }
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::disableAlarm(const csc::UINT32 grpID, CSC::DMD::CSCHDVIAlarmCond toBeDisabled)
{
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
    if(isVISChannel(grpID))
    {
        if(toBeDisabled & CSC::DMD::HDVI_KELVIN)
        {
            VISWrite(CSCHDVI_VIS_KelvinClampAlarms           , 0x0000 | 0x0080, 0x00E0);  // disable CPU-Kel_En
        }
        else
        {
            CSCErrorHDVI_AlarmDisable e("");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);
        }   
        return true;
    }

    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getAlarmEnableStatus(const csc::UINT32 grpID, CSC::DMD::CSCHDVIAlarmCond& alarmCond)
{
    select(grpID);
    csc::UINT32 hexval, alarms;
    alarms = CSC::DMD::HDVI_NONE;
    if(isVISChannel(grpID))
    {
        hexval = VISRead(CSCHDVI_VIS_KelvinClampAlarms);
            
        alarms = alarms | ((hexval & 0x0020) ? CSC::DMD::HDVI_KELVIN : CSC::DMD::HDVI_NONE);
        // update IClamps alarm
        alarms = alarms | ((hexval & 0x0400) ? CSC::DMD::HDVI_CURRENT : CSC::DMD::HDVI_NONE);
        // update VClamps alarm
        alarms = alarms | ((hexval & 0x0100) ? CSC::DMD::HDVI_VOLTAGE : CSC::DMD::HDVI_NONE);
        // update OT alarm
        alarms = alarms | CSC::DMD::HDVI_TEMPERATURE; //always on!
        
        alarmCond = (CSC::DMD::CSCHDVIAlarmCond)alarms;
        return true;    
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getRealtimeAlarmStatus(const csc::UINT32 grpID, CSC::DMD::CSCHDVIAlarmCond& alarmCond)
{
    select(grpID);
    csc::UINT32 hexval, alarms;
    alarms = CSC::DMD::HDVI_NONE;
    if(isVISChannel(grpID))
    {
        alarmCond = CSC::DMD::HDVI_NONE;
        
        VISWrite(CSCHDVI_VIS_TestCommand, 0x4800, 0xFFFF);
        hexval = VISRead(CSCHDVI_VIS_AlarmControl);
        //if(hexval & 0x4000)     alarms |= CSC::DMD::HDVI_KELVIN;
        if(hexval & 0x2000)     alarms |= CSC::DMD::HDVI_TEMPERATURE;
        if(hexval & 0x1000)     alarms |= CSC::DMD::HDVI_CURRENT;
        //if(hexval & 0x0800)     alarms |= CSC::DMD::HDVI_VOLTAGE;

        alarmCond = (CSC::DMD::CSCHDVIAlarmCond)alarms;

        return true;    
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getLatchedAlarmStatus(const csc::UINT32 grpID, CSC::DMD::CSCHDVIAlarmCond& alarmCond)
{
    select(grpID);
    csc::UINT32 hexval, alarms;
    alarms = CSC::DMD::HDVI_NONE;
    if(isVISChannel(grpID))
    {
        hexval = VISRead(CSCHDVI_VIS_AlarmStatus);
        //if(hexval & 0x0008)     alarms |= CSC::DMD::HDVI_KELVIN;
        if(hexval & 0x0014)     alarms |= CSC::DMD::HDVI_TEMPERATURE;
        if(hexval & 0x0002)     alarms |= CSC::DMD::HDVI_CURRENT;
        //if(hexval & 0x0001)     alarms |= CSC::DMD::HDVI_VOLTAGE;
        
        alarmCond = (CSC::DMD::CSCHDVIAlarmCond)alarms;
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::resetAlarm(const csc::UINT32 grpID, CSC::DMD::CSCHDVIAlarmCond toBeReset)
{
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
    if(isVISChannel(grpID))
    {
        // reset latched alarms
        VISWrite(CSCHDVI_VIS_TestCommand, 0x0040 , 0xFFFF);

        // wait till the firmware is done resetting and rechecking the alarms
        checkBusy(grpID);
        return true;    
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::setAlarmLimit(const csc::UINT32 grpID, CSC::DMD::CSCHDVIAlarmCond alarmType, const double limitValue)
{
    csc::UINT32 hexval;
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
    if(isVISChannel(grpID))
    {
        if(alarmType & CSC::DMD::HDVI_TEMPERATURE)
        {
            if((limitValue < 100) || (limitValue > 156))
            {
                CSCErrorHDVI_InvalidAlarmLimitTemperature e("");
                e.setFormattedMessage(e.getFormat(), limitValue, 100, 156);
                THROW_FORMAT(e);
            }
            
            hexval = (csc::UINT32)(((limitValue - 100) + 2) / 4);
            VISWrite(CSCHDVI_VIS_TemperatureAlarm, hexval | 0x0010, 0x001F);
            return true;    
        }
        if(alarmType & CSC::DMD::HDVI_KELVIN)
        {
            double kelval = abs(limitValue);
            if((kelval < 0.150) || (kelval > 2.400))
            {
                CSCErrorHDVI_InvalidAlarmLimitKelvin e("");
                e.setFormattedMessage(e.getFormat(), limitValue, 0.150, 2.400);
                THROW_FORMAT(e);
            }
            
            hexval = (csc::UINT32)((kelval + 0.075) / 0.150) - 1;
            VISWrite(CSCHDVI_VIS_KelvinClampAlarms, hexval | 0x0010, 0x001F);
            return true;    
        }
        
        CSCErrorHDVI_InvalidAlarmType e("");
        e.setFormattedMessage(e.getFormat(), alarmType);
        THROW_FORMAT(e);
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getAlarmLimit(const csc::UINT32 grpID, CSC::DMD::CSCHDVIAlarmCond alarmType, double& limit)
{
    csc::UINT32 hexval;
    select(grpID);
    if(isVISChannel(grpID))
    {
        if(alarmType & CSC::DMD::HDVI_TEMPERATURE)
        {
            hexval = VISRead(CSCHDVI_VIS_TemperatureAlarm) & 0x000F;
            limit = (hexval * 4) + 100;
            return true;    
        }
        if(alarmType & CSC::DMD::HDVI_KELVIN)
        {
            hexval = VISRead(CSCHDVI_VIS_KelvinClampAlarms) & 0x000F;
            limit = ((hexval + 1 ) * 0.150);
            return true;    
        }
        
        CSCErrorHDVI_InvalidAlarmType e("");
        e.setFormattedMessage(e.getFormat(), alarmType);
        THROW_FORMAT(e);
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::setGroupMode(const csc::UINT32 grpID, CSC::DMD::CSCHDVIMode mode)
{
#ifdef HDVI_DBG_RSRC
std::cout <<">CSCHDVICardImpl::setGroupMode"<<std::endl;
#endif
    std::vector<csc::UINT32>::iterator itChan;
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
    checkBusy(BUSY_ALL);

    std::vector<csc::UINT32> grpChans = getActiveChannels2(grpID);

    if(mode == CSC::DMD::HDVI_PAS)
    {
        for(itChan = grpChans.begin(); itChan != grpChans.end(); ++itChan)
        {
            selectChannel(*itChan);
            checkBusy(BUSY_ALL);

            // only change modes when they are different
            CSC::DMD::CSCHDVIMode oldmode;
            getGroupMode(m_CurrentSelection, oldmode);
            if(oldmode == mode)
                continue;

            CSC::DMD::CSCHDVIOnOffStatus onoff;
            getOnOffStatus(m_CurrentSelection, onoff);

            if(onoff == CSC::DMD::HDVI_ON)
            {
                CSCErrorHDVI_GroupModeOff e("");
                e.setFormattedMessage(e.getFormat());
                THROW_FORMAT(e);
            }

            // save the VIS settings (include WE bits!)
            CHANNEL_VISSTATE.m_ulVoltageClamps       = VISRead(CSCHDVI_VIS_VoltageClamps)    | 0x0008;
            CHANNEL_VISSTATE.m_ulMeasurementUnit     = VISRead(CSCHDVI_VIS_MeasurementUnit)  | 0x00A4;
            CHANNEL_VISSTATE.m_ulIRange              = VISRead(CSCHDVI_VIS_CMRRAdjust)       | 0x0008;
            CHANNEL_VISSTATE.m_ulForceVoltage        = VISRead(CSCHDVI_VIS_ForceVoltage)     | 0x0008;
            CHANNEL_VISSTATE.m_ulMonitorFeedback     = VISRead(CSCHDVI_VIS_MonitorFeedback)  | 0x0A54;
            CHANNEL_VISSTATE.m_ulMode                = VISRead(CSCHDVI_VIS_Mode)             | 0xAA2A;
            CHANNEL_VISSTATE.m_ulForceSense          = VISRead(CSCHDVI_VIS_ForceSence)       | 0xA522;
            CHANNEL_VISSTATE.m_ulSlewRate            = VISRead(CSCHDVI_VIS_SlewRateOptions)  | 0x0424;
            CHANNEL_VISSTATE.m_ulRTDACRange          = VISRead(CSCHDVI_VIS_RTDACRangeSel)    | 0x0008;
            CHANNEL_VISSTATE.m_ulRTDACControl        = VISRead(CSCHDVI_VIS_RTDACControl)     | 0x54A0;
            CHANNEL_VISSTATE.m_ulDACForce0Value      = VISRead(CSCHDVI_VIS_RTDACForce0Value);
            CHANNEL_VISSTATE.m_ulDACForce1Value      = VISRead(CSCHDVI_VIS_RTDACForce1Value);
            CHANNEL_VISSTATE.m_ulIClampSource        = VISRead(CSCHDVI_VIS_ICLSource);
            CHANNEL_VISSTATE.m_ulIClampSink          = VISRead(CSCHDVI_VIS_ICLSink);
            CHANNEL_VISSTATE.m_ulVClampHigh          = VISRead(CSCHDVI_VIS_VCLSource);
            CHANNEL_VISSTATE.m_ulVClampLow           = VISRead(CSCHDVI_VIS_VCLSink);
            CHANNEL_VISSTATE.m_ulStartMeasurement    = VISRead(CSCHDVI_VIS_StartMeasurement);
            CHANNEL_VISSTATE.m_ulTestCommand         = VISRead(CSCHDVI_VIS_TestCommand);
			CHANNEL_VISSTATE.m_ulMeasurementConfig   = VISRead(CSCHDVI_VIS_Measurement_Config) | 0x4508;
            CHANNEL_VISSTATE.m_ulTempAlarmControl    = VISRead(CSCHDVI_Temp_Alarm_Control)   | 0x102A;
            CHANNEL_VISSTATE.m_ulEventControl        = VISRead(CSCHDVI_VIS_Events)           | 0x9010;
            CHANNEL_VISSTATE.m_ulMeasBufControl      = VISRead(CSCHDVI_VIS_MeasBufControl)   | 0x0010;
            CHANNEL_VISSTATE.m_ulDACCorrection       = VISRead(CSCHDVI_VIS_DACCorrection);
            CHANNEL_VISSTATE.m_ulLimitVHi            = VISRead(CSCHDVI_SW_LIMITVHI);
            CHANNEL_VISSTATE.m_ulLimitVLo            = VISRead(CSCHDVI_SW_LIMITVLO);
            CHANNEL_VISSTATE.m_ulLimitIHi            = VISRead(CSCHDVI_SW_LIMITIHI);
            CHANNEL_VISSTATE.m_ulLimitILo            = VISRead(CSCHDVI_SW_LIMITILO);
            CHANNEL_VISSTATE.m_ulVISSelect           = VISRead(CSCHDVI_SW_VISSELECT);
            checkBusy(BUSY_ALL);
            // set the PAS Settings
            VISWrite(CSCHDVI_VIS_DACCorrection      , 0x0, 0xFFFF);
            VISWrite(CSCHDVI_VIS_VoltageClamps      ,CHANNEL_PASSTATE.m_ulVoltageClamps     ,0xFFFF);
            VISWrite(CSCHDVI_VIS_MeasurementUnit    ,CHANNEL_PASSTATE.m_ulMeasurementUnit   ,0xFFFF);
            VISWrite(CSCHDVI_VIS_CMRRAdjust         ,CHANNEL_PASSTATE.m_ulIRange            ,0xFFFF);
            VISWrite(CSCHDVI_VIS_ForceVoltage       ,CHANNEL_PASSTATE.m_ulForceVoltage      ,0xFFFF);
            VISWrite(CSCHDVI_VIS_MonitorFeedback    ,CHANNEL_PASSTATE.m_ulMonitorFeedback   ,0xFFFF);
            VISWrite(CSCHDVI_VIS_Mode               ,CHANNEL_PASSTATE.m_ulMode              ,0xFFFF);
            VISWrite(CSCHDVI_VIS_ForceSence         ,CHANNEL_PASSTATE.m_ulForceSense        ,0xFFFF);
            VISWrite(CSCHDVI_VIS_SlewRateOptions    ,CHANNEL_PASSTATE.m_ulSlewRate          ,0xFFFF);
            VISWrite(CSCHDVI_VIS_RTDACRangeSel      ,CHANNEL_PASSTATE.m_ulRTDACRange        ,0xFFFF);
            VISWrite(CSCHDVI_VIS_RTDACControl       ,CHANNEL_PASSTATE.m_ulRTDACControl      ,0xFFFF);
            VISWrite(CSCHDVI_VIS_ICLSource          ,CHANNEL_PASSTATE.m_ulIClampSource      ,0xFFFF);
            VISWrite(CSCHDVI_VIS_ICLSink            ,CHANNEL_PASSTATE.m_ulIClampSink        ,0xFFFF);
            VISWrite(CSCHDVI_VIS_VCLSource          ,CHANNEL_PASSTATE.m_ulVClampHigh        ,0xFFFF);
            VISWrite(CSCHDVI_VIS_VCLSink            ,CHANNEL_PASSTATE.m_ulVClampLow         ,0xFFFF);
//            VISWrite(CSCHDVI_VIS_StartMeasurement   ,CHANNEL_PASSTATE.m_ulStartMeasurement  ,0xFFFF);    // no need to write, because single-shot
//            VISWrite(CSCHDVI_VIS_TestCommand        ,CHANNEL_PASSTATE.m_ulTestCommand       ,0xFFFF);    // bits only
            VISWrite(CSCHDVI_Temp_Alarm_Control     ,CHANNEL_PASSTATE.m_ulTempAlarmControl  ,0xFFFF);
        }
        select(grpID);
        checkBusy(BUSY_ALL);
    }
    else
    {
        for(itChan = grpChans.begin(); itChan != grpChans.end(); ++itChan)
        {
            selectChannel(*itChan);
            checkBusy(BUSY_ALL);

            // only change modes when they are different
            CSC::DMD::CSCHDVIMode oldmode;
            getGroupMode(m_CurrentSelection, oldmode);
            if(oldmode == mode)
                continue;

            CSC::DMD::CSCHDVIOnOffStatus onoff;
            getOnOffStatus(m_CurrentSelection, onoff);

            if(onoff == CSC::DMD::HDVI_ON)
            {
                CSCErrorHDVI_GroupModeOff e("");
                e.setFormattedMessage(e.getFormat());
                THROW_FORMAT(e);
            }
            
            VISWrite(CSCHDVI_VIS_DACCorrection      , 0x0, 0xFFFF);

            // save the PAS Settings (include WE bits!)
            CHANNEL_PASSTATE.m_ulVoltageClamps      = VISRead(CSCHDVI_VIS_VoltageClamps)    | 0x0008;
            CHANNEL_PASSTATE.m_ulMeasurementUnit    = VISRead(CSCHDVI_VIS_MeasurementUnit)  | 0x00A4;
            CHANNEL_PASSTATE.m_ulIRange             = VISRead(CSCHDVI_VIS_CMRRAdjust)       | 0x0008;
            CHANNEL_PASSTATE.m_ulForceVoltage       = VISRead(CSCHDVI_VIS_ForceVoltage)     | 0x0008;
            CHANNEL_PASSTATE.m_ulMonitorFeedback    = VISRead(CSCHDVI_VIS_MonitorFeedback)  | 0x0A54;
            CHANNEL_PASSTATE.m_ulMode               = VISRead(CSCHDVI_VIS_Mode)             | 0xAA2A;
            CHANNEL_PASSTATE.m_ulForceSense         = VISRead(CSCHDVI_VIS_ForceSence)       | 0xA522;
            CHANNEL_PASSTATE.m_ulSlewRate           = VISRead(CSCHDVI_VIS_SlewRateOptions)  | 0x0424;
            CHANNEL_PASSTATE.m_ulRTDACRange         = VISRead(CSCHDVI_VIS_RTDACRangeSel)    | 0x0008;
            CHANNEL_PASSTATE.m_ulRTDACControl       = VISRead(CSCHDVI_VIS_RTDACControl)     | 0x54A0;
            CHANNEL_PASSTATE.m_ulIClampSource       = VISRead(CSCHDVI_VIS_ICLSource);
            CHANNEL_PASSTATE.m_ulIClampSink         = VISRead(CSCHDVI_VIS_ICLSink);
            CHANNEL_PASSTATE.m_ulVClampHigh         = VISRead(CSCHDVI_VIS_VCLSource);
            CHANNEL_PASSTATE.m_ulVClampLow          = VISRead(CSCHDVI_VIS_VCLSink);
            CHANNEL_PASSTATE.m_ulStartMeasurement   = VISRead(CSCHDVI_VIS_StartMeasurement);
            CHANNEL_PASSTATE.m_ulTestCommand        = VISRead(CSCHDVI_VIS_TestCommand);
            CHANNEL_PASSTATE.m_ulTempAlarmControl   = VISRead(CSCHDVI_Temp_Alarm_Control)   | 0x102A;
			CHANNEL_PASSTATE.m_ulMeasurementConfig  = VISRead(CSCHDVI_VIS_Measurement_Config) | 0x4508;
            checkBusy(BUSY_ALL);
            // set the VIS settings
            VISWrite(CSCHDVI_VIS_VoltageClamps      ,CHANNEL_VISSTATE.m_ulVoltageClamps     ,0xFFFF);
            VISWrite(CSCHDVI_VIS_MeasurementUnit    ,CHANNEL_VISSTATE.m_ulMeasurementUnit   ,0xFFFF);
            VISWrite(CSCHDVI_VIS_CMRRAdjust         ,CHANNEL_VISSTATE.m_ulIRange            ,0xFFFF);
            VISWrite(CSCHDVI_VIS_ForceVoltage       ,CHANNEL_VISSTATE.m_ulForceVoltage      ,0xFFFF);
            VISWrite(CSCHDVI_VIS_MonitorFeedback    ,CHANNEL_VISSTATE.m_ulMonitorFeedback   ,0xFFFF);
            VISWrite(CSCHDVI_VIS_Mode               ,CHANNEL_VISSTATE.m_ulMode              ,0xFFFF);
            VISWrite(CSCHDVI_VIS_ForceSence         ,CHANNEL_VISSTATE.m_ulForceSense        ,0xFFFF);
            VISWrite(CSCHDVI_VIS_SlewRateOptions    ,CHANNEL_VISSTATE.m_ulSlewRate          ,0xFFFF);
            VISWrite(CSCHDVI_VIS_RTDACRangeSel      ,CHANNEL_VISSTATE.m_ulRTDACRange        ,0xFFFF);
            VISWrite(CSCHDVI_VIS_RTDACControl       ,CHANNEL_VISSTATE.m_ulRTDACControl      ,0xFFFF);
            VISWrite(CSCHDVI_VIS_RTDACForce0Value   ,CHANNEL_VISSTATE.m_ulDACForce0Value    ,0xFFFF);
            VISWrite(CSCHDVI_VIS_RTDACForce1Value   ,CHANNEL_VISSTATE.m_ulDACForce1Value    ,0xFFFF);
            VISWrite(CSCHDVI_VIS_ICLSource          ,CHANNEL_VISSTATE.m_ulIClampSource      ,0xFFFF);
            VISWrite(CSCHDVI_VIS_ICLSink            ,CHANNEL_VISSTATE.m_ulIClampSink        ,0xFFFF);
			//VISWrite(CSCHDVI_VIS_ICLSource          ,0                                      ,0xFFFF);
            //VISWrite(CSCHDVI_VIS_ICLSink            ,0                                      ,0xFFFF);
            VISWrite(CSCHDVI_VIS_VCLSource          ,CHANNEL_VISSTATE.m_ulVClampHigh        ,0xFFFF);
            VISWrite(CSCHDVI_VIS_VCLSink            ,CHANNEL_VISSTATE.m_ulVClampLow         ,0xFFFF);
//            VISWrite(CSCHDVI_VIS_StartMeasurement   ,CHANNEL_VISSTATE.m_ulStartMeasurement  ,0xFFFF);  // no need to write, because single-shot
//            VISWrite(CSCHDVI_VIS_TestCommand        ,CHANNEL_VISSTATE.m_ulTestCommand       ,0xFFFF);  // bits only
            VISWrite(CSCHDVI_VIS_Measurement_Config ,CHANNEL_VISSTATE.m_ulMeasurementConfig ,0xFFFF);
			VISWrite(CSCHDVI_Temp_Alarm_Control     ,CHANNEL_VISSTATE.m_ulTempAlarmControl  ,0xFFFF);
            VISWrite(CSCHDVI_VIS_Events             ,CHANNEL_VISSTATE.m_ulEventControl      ,0xFFFF);
            VISWrite(CSCHDVI_VIS_MeasBufControl     ,CHANNEL_VISSTATE.m_ulMeasBufControl    ,0xFFFF);
            VISWrite(CSCHDVI_SW_LIMITVHI            ,CHANNEL_VISSTATE.m_ulLimitVHi          ,0xFFFF);
            VISWrite(CSCHDVI_SW_LIMITVLO            ,CHANNEL_VISSTATE.m_ulLimitVLo          ,0xFFFF);
            VISWrite(CSCHDVI_SW_LIMITIHI            ,CHANNEL_VISSTATE.m_ulLimitIHi          ,0xFFFF);
            VISWrite(CSCHDVI_SW_LIMITILO            ,CHANNEL_VISSTATE.m_ulLimitILo          ,0xFFFF);
            VISWrite(CSCHDVI_SW_VISSELECT           ,CHANNEL_VISSTATE.m_ulVISSelect         ,0xFFFF);

            // if the force mode is VF and DAC correction was on, set the DACCorrection on again
            if(((CHANNEL_VISSTATE.m_ulMode & 0x1) == 0x0) && ((CHANNEL_VISSTATE.m_ulDACCorrection & 0x1) == 0x1))
            {
                VISWrite(CSCHDVI_VIS_DACCorrection, 0x1 | (VIS_DACCR_AVG_COUNTER << 4), 0xFFFF);
            }
        }
        select(grpID);
        checkBusy(BUSY_ALL);
    }
#ifdef HDVI_DBG_RSRC
std::cout <<"<CSCHDVICardImpl::setGroupMode"<<std::endl;
#endif
    return true;
}

bool CSCHDVICardImpl::getGroupMode(const csc::UINT32 grpID, CSC::DMD::CSCHDVIMode& mode)
{
    select(grpID);
    checkBusy(grpID);
    
    csc::UINT32 hex;
    hex = VISRead(CSCHDVI_VIS_RTDACControl);
    if((hex & 0x0300) == 0x0100)
            mode = CSC::DMD::HDVI_VIS;
    else
            mode = CSC::DMD::HDVI_PAS;

    return true;
}

bool CSCHDVICardImpl::close(const csc::UINT32 grpID, CSC::DMD::CSCHDVIVISConns connection)
{
    csc::UINT32 regval;
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
    checkBusy(grpID);
//    regval = VISRead(CSCHDVI_VIS_Relays) & 0x3;
    regval = 0; // no need to read anymore, because of WE bits
    
    if((connection & CSC::DMD::VIS_FORCE_LOOP) > 0)
	{
        regval |= 0x3;
	}
    if((connection & CSC::DMD::VIS_SENSE) > 0)
	{
        regval |= 0xC;
		//VISWrite(CSCHDVI_VIS_ForceSence, 0x8000, 0xC000); // connect DGS
	}
    VISWrite(CSCHDVI_VIS_Relays, regval, regval);
    return true;
}

bool CSCHDVICardImpl::open(const csc::UINT32 grpID, CSC::DMD::CSCHDVIVISConns connection)
{
    csc::UINT32 regval, mask;
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
    checkBusy(grpID);
//    regval = VISRead(CSCHDVI_VIS_Relays) & 0x3;
    regval = 0; // no need to read anymore, because of WE bits
	mask = 0;
    
    if((connection & CSC::DMD::VIS_FORCE_LOOP) > 0)
	{
        regval |= 0x2;
		mask = 0x3;
	}
    if((connection & CSC::DMD::VIS_SENSE) > 0)
	{
        regval |= 0x8;
		mask = 0xC;
		//VISWrite(CSCHDVI_VIS_ForceSence, 0xC000, 0xC000); // disconnect DGS
    }
    
    VISWrite(CSCHDVI_VIS_Relays, regval, mask);
    return true;
}

bool CSCHDVICardImpl::getConnectedStatus(const csc::UINT32 grpID,CSC::DMD::CSCHDVIVISConns& status)
{
    csc::UINT32 regval;
    select(grpID);
    status = CSC::DMD::VIS_CONNS_NONE;
    checkBusy(grpID);
    regval = VISRead(CSCHDVI_VIS_Relays) & 0x5; // bit location changed because of WE bits

    if((regval & 0x1))
        status = (CSC::DMD::CSCHDVIVISConns)(status | CSC::DMD::VIS_FORCE_LOOP);
    if((regval & 0x4))
        status = (CSC::DMD::CSCHDVIVISConns)(status | CSC::DMD::VIS_SENSE);
    return true;
}

bool CSCHDVICardImpl::connectDutGnd(const csc::UINT32 grpID, bool isConnect)
{
    select(grpID);
    CHECK_FOR_GANGSHARE(grpID);
    checkBusy(grpID);
    if (isConnect) { 
        VISWrite(CSCHDVI_VIS_ForceSence, 0xC000, 0xC000); // Connect DUT-GND                       
    } else {
        VISWrite(CSCHDVI_VIS_ForceSence, 0x0000, 0x4000); // Disconnect DUT-GND                       
    }

    return true;
}

void CSCHDVICardImpl::PASWrite(const csc::UINT32 address, const csc::UINT32 data)
{
    if(address <= 0x04)
    {
        writeReg(address, data);
        return;
    }

    if(m_GroupInfo[m_CurrentSelection].m_UsesEvenChans)
    {
        writeReg(address, data);
    }
    
    if(m_GroupInfo[m_CurrentSelection].m_UsesOddChans)
    {
        writeReg(address | CSCHDVI_PAS_CHANNEL_B_OFFSET, data);
    }
}

csc::UINT32 CSCHDVICardImpl::PASRead(const csc::UINT32 address)
{
    if(address <= 0x04)
        return readReg(address);

    if(m_GroupInfo[m_CurrentSelection].m_UsesEvenChans)
        return readReg(address);
    
    if(m_GroupInfo[m_CurrentSelection].m_UsesOddChans)
        return readReg(address | CSCHDVI_PAS_CHANNEL_B_OFFSET);

    // should never come here
    CSCErrorHardwareFailureException e("CSCHDVICardImpl::PASRead() - No signal selected?");
    e.setFormattedMessage(e.getFormat(), " reading from the PAS");
    THROW_FORMAT(e);
    return 0;
}
 
void CSCHDVICardImpl::checkBusy(busyFlags flags)
{
    csc::UINT32 status, mask, cntr;
    bool busy;
    
    if(!m_TesterOnline)
        return;
    
    mask = flags;
    cntr = 0;
    
    // stay busy if the FIFO Half Full status is true. ie. force BUSY_FIFO
    mask |= BUSY_FIFO;

    busy = true;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    while(busy) {
		reg.setRegisterBus( m_dmdBus );
        if(cntr > cpuFreq * 1000000) {
            std::cout <<std::hex<< status <<" BI[08]="<<reg.read(0x8)<<std::dec 
					  <<" TIMEOUT:: "<<m_instInfo.getIndexName()<<" ";
            m_instInfo.getInstr().getModule("HDVI").isAlive(hwc, &std::cout);
            reg.setRegisterBus( m_dmdBus ); // IsAlive changes bus reference.
            std::cout <<std::endl<<std::hex
					  <<"Flags: "<<flags 
					  <<std::dec<<std::endl;
            std::cout.flush();
            CSCErrorHardwareFailureException e("CSCHDVICardImpl::checkBusy() - timeout waiting for the hardware");
            e.setFormattedMessage(e.getFormat(), "waiting for the hardware, timeout");
            THROW_FORMAT(e);  
        }
        status = reg.read(CSCHDVI::REGDEF::CSCHDVI_IC_ICStatus2);

        if ((status & mask) == 0)
                busy = false;

            // check for the checksum signature
        if ((status & 0x5A0000) == 0) {
			std::cout << std::hex << status <<" BI[08]="<<reg.read(0x8)<<std::dec 
					  <<"SIG_ERR:: "<<m_instInfo.getIndexName()<<" ";
				m_instInfo.getInstr().getModule("HDVI").isAlive(hwc, &std::cout);
				reg.setRegisterBus( m_dmdBus ); // IsAlive changes bus reference.
				std::cout <<std::endl<<std::hex
						  <<"Flags: "<<flags
						  <<" BI[00]="<<reg.read(0x0)
						  <<" BI[04]="<<reg.read(0x4)
						  <<" BI[08]="<<reg.read(0x8)
						  <<" IC[00]="<<reg.read(0x800000)
						  <<" IC[04]="<<reg.read(0x800004)
						  <<" IC[10]="<<reg.read(0x800010)
						  <<" IC[14]="<<reg.read(0x800014)
						  <<" BI[08]="<<reg.read(0x8)<<" "<<reg.read(0x8)<<" "<<reg.read(0x8)
						  <<std::dec<<std::endl;
                std::cout.flush();
                CSCErrorHardwareFailureException e("CSCHDVICardImpl::checkBusy() - Read is corrupted, signature is missing");
                e.setFormattedMessage(e.getFormat(), "waiting for the hardware => Read is corrupted, signature is missing");
                THROW_FORMAT(e);     
            }
            // check if there are unhandled reads
        if((status & 0x100) != 0) {
			std::cout << std::hex << status <<" BI[08]="<<reg.read(0x8)<<std::dec 
					  <<" READERR:: "<<m_instInfo.getIndexName()<<" ";
                m_instInfo.getInstr().getModule("HDVI").isAlive(hwc, &std::cout);
                reg.setRegisterBus( m_dmdBus ); // IsAlive changes bus reference.
                std::cout <<std::endl<<std::hex
						  <<"Flags: "<<flags
						  <<std::dec<<std::endl;
                std::cout.flush();
                CSCErrorHardwareFailureException e("CSCHDVICardImpl::checkBusy() - Read is corrupted, unread values in the buffer");
                e.setFormattedMessage(e.getFormat(), "waiting for the hardware => Read is corrupted, unread values in the buffer");
                THROW_FORMAT(e);     
            }   
            // check for a FIFO overflow
        if((status & 0x40) != 0) {
			std::cout << std::hex << status <<" BI[08]="<<reg.read(0x8)<<std::dec 
					  <<" FIFOERR:: "<<m_instInfo.getIndexName()<<" ";
                m_instInfo.getInstr().getModule("HDVI").isAlive(hwc, &std::cout);
                reg.setRegisterBus( m_dmdBus ); // IsAlive changes bus reference.
                std::cout <<std::endl<<std::hex
						  <<"Flags: "<<flags
						  <<std::dec<<std::endl;
                std::cout.flush();
                // double a dummy read on the other status register to clear this flag
                readReg(CSCHDVI::REGDEF::CSCHDVI_IC_ICStatus);
                CSCErrorHardwareFailureException e("CSCHDVICardImpl::checkBusy() - FIFO overflow, aborting");
                e.setFormattedMessage(e.getFormat(), "waiting for the hardware => FIFO overflow, aborting");
                THROW_FORMAT(e);     
            }   

            if(busy)
                uwait(1);
            ++cntr;
        }
}

/*
 * This routine reads a register and returns the value 
 * in the argument data.
 */
UINT32 CSCHDVICardImpl::readReg(const UINT32 address)
{
    if(address > HDVI_ADDRESS_SPACE) {
        CSCErrorHardwareFailureException e("CSCHDVICardImpl::readReg() - Address exceeding address space");
        e.setFormattedMessage(e.getFormat(), "reading from the hardware");
        THROW_FORMAT(e);         
    }  

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );
    UINT32 data = reg.read(address);
    if (data == 0xBAD1FFFF) {
        data = reg.read(address);
        if (data == 0xBAD1FFFF) {
                CSCErrorHardwareFailureException e("");
                char buffer[512];
                sprintf(buffer, "%s. Slot: %d","CSCHDVICardImpl::readReg() - Failed to read from the hardware. data == 0xBAD1FFFF", getSlot());
                e.setFormattedMessage(e.getFormat(), buffer);
                THROW_FORMAT(e);
            }
        }
    return data;
}

void CSCHDVICardImpl::burstRead(const UINT32 address, csc::UINT32 nElements, csc::UINT32 *pData)
{
    if(address > HDVI_ADDRESS_SPACE)
    {
        CSCErrorHardwareFailureException e("CSCHDVICardImpl::burstRead() - Address exceeding address space");
        e.setFormattedMessage(e.getFormat(), "reading from the hardware");
        THROW_FORMAT(e);         
    }  
    
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );
    Cosmos::ArrayOfInt data((int*) pData, nElements, false);
    //START_FUNC_TIMER(0);
    //reg.dmaRead(address, data);
    for(int i(0); i < data.size(); ++i)
        data[i] = reg.read(address + i*4);
        //STOP_FUNC_TIMER("burstRead - deviceIoControl", 0);
    }

/*
 * This routine writes the given data to the given register.
 */
void CSCHDVICardImpl::writeReg(const UINT32 address, const UINT32 data)
{
    if(address > HDVI_ADDRESS_SPACE) {
        CSCErrorHardwareFailureException e("CSCHDVICardImpl::writeReg() - Address exceeding address space");
        e.setFormattedMessage(e.getFormat(), "writing to the hardware");
        THROW_FORMAT(e);         
    }     

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );
    reg.write(address, data);

}

void CSCHDVICardImpl::burstWrite(const UINT32 address, csc::UINT32 nElements, csc::UINT32 *pData)
{
    if(address > HDVI_ADDRESS_SPACE)
    {
        CSCErrorHardwareFailureException e("CSCHDVICardImpl::burstWrite() - Address exceeding address space");
        e.setFormattedMessage(e.getFormat(), "writing to the hardware");
        THROW_FORMAT(e);
    }  
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );
    
    // we can write faster then the FPGA can process.
    // MAX_BURST is the optimal value to get the fastest throughput in the FPGA
    // The FIFO in the firmware is 512 DWords.
    const csc::UINT32 MAX_BURST = 255;
    csc::UINT32  offset(0);
    csc::UINT32  bwDataSize((nElements > MAX_BURST) ? MAX_BURST : nElements);
    do {
            //START_FUNC_TIMER(0);
            checkBusy(BUSY_ALL);
            //STOP_FUNC_TIMER("burstWrite - checkBusy", 0);

            //uwait(64);

            //START_FUNC_TIMER(1);

        Cosmos::ArrayOfInt data((int*) &pData[offset], bwDataSize, false);
        //reg.dmaWrite(address, data);
        for(int dataIdx(0), addrIdx(offset); dataIdx < data.size(); ++dataIdx, ++addrIdx)
            reg.write(address + addrIdx*4, data[dataIdx]);
        offset += bwDataSize;
        bwDataSize = ((nElements - offset) > MAX_BURST) ? MAX_BURST : (nElements - offset);
            //STOP_FUNC_TIMER("burstWrite - write data", 1);
        } 
        while(offset != nElements);
        
        checkBusy(BUSY_ALL);
}

bool CSCHDVICardImpl::isBusy(const csc::UINT32 grpID, bool &isBusy)
{
    csc::UINT32 status;
    select(grpID);
    
    if(!m_TesterOnline)
    {
        isBusy = false;
        return true;
    }
    
    if(isVISChannel(grpID))
    {
        status = readReg(CSCHDVI_IC_ICStatus2);
        isBusy = ((status & 0x9F) > 0) ? true: false;
        return true;
    } 
    else if(isPASChannel(grpID))
    {
        status = readReg(CSCHDVI_IC_ICStatus2);
        isBusy = ((status & 0x9F) > 0) ? true: false;
        return true;
    }
    else
    {
        status = readReg(CSCHDVI_IC_ICStatus2);
        isBusy = ((status & 0x9F) > 0) ? true: false;
        return true;
    }
}

bool CSCHDVICardImpl::setForceMode(const csc::UINT32 grpID, const CSC::DMD::CSCForceMode mode)
{
//    csc::UINT32 hexval;
    CSC::DMD::CSCForceMode old_mode;
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
    double irange;
    double vrange = VIS_VRANGE_7V;

    if(isVISChannel(grpID))
    {
        if((!m_disableVISSelectProtection) && (VISRead(CSCHDVI_SW_VISSELECT) == CSC::DMD::HDVI_VIS_MEMORY))
        {
            CSCErrorHDVI_VISSelect e("");
            e.setFormattedMessage(e.getFormat(), "HDVI_VIS_MEMORY");
            THROW_FORMAT(e);
        }

        // find out the force and measure mode
        csc::UINT32 fmode;
        csc::UINT32 mmode;
        switch(mode)
        {
        case CSC::DMD::IFVM:
            fmode = 1;
            mmode = 0;
            break;
        case CSC::DMD::VFIM:
            fmode = 0;
            mmode = 1;
            break;
        case CSC::DMD::IFIM:
            fmode = 1;
            mmode = 1;
            break;
        case CSC::DMD::VFVM:
            fmode = 0;
            mmode = 0;
            break;
        default:
            CSCErrorHardwareFailureException e("CSCHDVICardImpl::setForceMode() - Unsupported mode");
            e.setFormattedMessage(e.getFormat(), "setting Force mode.");
            THROW_FORMAT(e);
        }
        
        getForceMode(grpID, old_mode);
        switch(old_mode)                     // check the previous force mode
        {
            case CSC::DMD::IFVM:
            case CSC::DMD::VFVM:
                if(mmode != 0)                                      // measure mode changed
                    VISWrite(CSCHDVI_VIS_MeasBufPointer, 0x0, 0xFFFF);      // mode changed, reset measure pointer
                break;
            case CSC::DMD::VFIM:
            case CSC::DMD::IFIM:    
                if(mmode != 1)                                      // measure mode changed
                    VISWrite(CSCHDVI_VIS_MeasBufPointer, 0x0, 0xFFFF);      // mode changed, reset measure pointer
                break;
            default:
                VISWrite(CSCHDVI_VIS_MeasBufPointer, 0x0, 0xFFFF);          // unknown mode??, reset measure pointer anyway
                break;
        }
        
        // set force to 0 and Update power consumption!
        CSC::DMD::CSCHDVIOnOffStatus onoff;
        getOnOffStatus(grpID, onoff);
        switch(old_mode)                     // check the previous force mode
        {
            case CSC::DMD::VFIM:
            case CSC::DMD::VFVM:
            {
                getFVRange(grpID, vrange);
                CSC::DMD::CSCHDVIAccuracyMode accMode = CSC::DMD::HDVI_ACCURACY_HIGH;
                getAccuracyMode(grpID, accMode);  // save previous mode
                if(fmode != 0)
                {
                    double iforce;
                    getIForce(grpID, iforce, false);
					updatePowerConsumption(POWER_FV, POWER_FI, iforce);
                }
				// set output to 0V, but only if switching to different mode (0010187/1)
				if(fmode != 0)
				{
					// set to low before setting 0V
					setAccuracyMode(grpID, CSC::DMD::HDVI_ACCURACY_LOW);
					setVForce(grpID, vrange, 0);
					setAccuracyMode(grpID, accMode);  // restore previous mode
				}
                break;
            }
            case CSC::DMD::IFVM:
                getMVRange(grpID, vrange);
            case CSC::DMD::IFIM:
				// set output to 0A, but only if switching to different mode (0010187/1)
				if(fmode != 1)
				{
					getIRange(grpID, irange);
					setIForce(grpID, irange, 0);

                    double src, sink;
                    getIClampSrc(grpID, src);
                    getIClampSink(grpID, sink);
					updatePowerConsumption(POWER_FI, POWER_FV, fmax(src,sink));
				}
                break;
            default:
                break;
        }
        
        // update the force mode, if the group contains ganged signals and the force mode is VF
		
        // Uncommented Fix for #0010951 No need to handle ganged and unganged differently here
        if((m_GroupInfo[grpID].m_GangingAdmin.size() != 0) && (fmode == 0))
        {
            select(m_GroupInfo[grpID].m_GangingMasterGroup);       // select only the masters
            VISWrite(CSCHDVI_VIS_Mode, 0x2 | fmode | 0xC , 0x000F);			// Set force mode, include localsense bit
            VISWrite(CSCHDVI_VIS_KelvinClampAlarms, 0x0E00, 0x0F00);		// disable VClamps, enable IClamps
            select(grpID);													// restore original group selection
        }
        else
		{
            VISWrite(CSCHDVI_VIS_Mode, 0x2 | fmode | 0xC, 0x000F);                // Set force mode, include localsense bit
            
            // if not ganged and in VF mode
            if(fmode == 0)
            {
                VISWrite(CSCHDVI_VIS_KelvinClampAlarms, 0x0E00, 0x0F00);// disable VClamps, enable IClamps
            }
        }

        updateGangingConfig(grpID);
        
        VISWrite(CSCHDVI_VIS_MonitorFeedback, 0x4 | mmode, 0x0007);         // Set measure mode

        if(fmode == 1)                                              // Force Current
        {
            VISWrite(CSCHDVI_VIS_RTDACRangeSel, 0x0004 | 0x0008, 0x000F);   // set VIR Range
            getIRange(grpID, irange);
            //setIRange(grpID, irange);

			// If mode changed, program to 0A (0010187/1)
			if((old_mode == CSC::DMD::VFVM) || (old_mode == CSC::DMD::VFIM))                    // check the previous force mode
			{
				setIForce(grpID, irange, 0);
				
				// added for SPR146368
				// if SW events are used, make sure FI anf FV event config are different
				std::vector<csc::UINT32>::iterator iterchans;
				std::vector<csc::UINT32> grpChans = m_GroupInfo[grpID].getChannels();
				for(iterchans = grpChans.begin(); iterchans != grpChans.end(); ++iterchans)
				{
					if((m_ChannelInfo[*iterchans].m_VISEvents & 0xF) > 0xA)
					{
						selectChannel(*iterchans);
						m_ChannelInfo[*iterchans].m_VISEvents &= 0xFFF0;
						m_ChannelInfo[*iterchans].m_VISEvents |= 0x000B;
						VISWrite(CSCHDVI_VIS_Events,         m_ChannelInfo[*iterchans].m_VISEvents     | 0x0010, 0xFFFF);
						checkBusy(BUSY_ALL);
					}
				}
				select(grpID);
			}
            VISWrite(CSCHDVI_VIS_KelvinClampAlarms, 0x0B00, 0x0F00);        // disable IClamps, enable VClamps
            // disable DACCorrection, DACCorrection not supported in IF mode
            // This also changes the accuracy mode to HDVI_ACCURACY_LOW
            VISWrite(CSCHDVI_VIS_DACCorrection, 0x0, 0xFFFF);

            // set vclamp levels
            if(onoff == CSC::DMD::HDVI_ON)
            {
                csc::UINT32 hex;
                getAdminReg(grpID,CSCHDVI_VIS_VCLSource,hex);
                VISWrite(CSCHDVI_VIS_VCLSource, hex, 0xFFFF);
                getAdminReg(grpID,CSCHDVI_VIS_VCLSink,hex);
                VISWrite(CSCHDVI_VIS_VCLSink, hex, 0xFFFF);
            }
            else
            {
                writeReg(CSCHDVI_VIS_VCLSource, VIS_double2hexV(0, VIS_VRANGE_7V));
                writeReg(CSCHDVI_VIS_VCLSink, VIS_double2hexV(0, VIS_VRANGE_7V));
            }
        }
        else                                                        // Force Voltage
        {
			// If mode changed, program to 0V (0010187/1)
			if((old_mode == CSC::DMD::IFVM) || (old_mode == CSC::DMD::IFIM))                    // check the previous force mode
	       	{
				// set to low before setting 0V
				CSC::DMD::CSCHDVIAccuracyMode accMode = CSC::DMD::HDVI_ACCURACY_HIGH;
				getAccuracyMode(grpID, accMode);   // save previous mode
				setAccuracyMode(grpID, CSC::DMD::HDVI_ACCURACY_LOW);
				//setFVRange(grpID, vrange);
				setVForce(grpID, vrange, 0);
				// Set DACCorrection
				setAccuracyMode(grpID, accMode);   // restore previous mode
				
				// restore the VClamps
				//csc::UINT32 hex;
                //getAdminReg(grpID,CSCHDVI_VIS_VCLSource,hex);
                //VISWrite(CSCHDVI_VIS_VCLSource, hex, 0xFFFF);
                //getAdminReg(grpID,CSCHDVI_VIS_VCLSink,hex);
                //VISWrite(CSCHDVI_VIS_VCLSink, hex, 0xFFFF);
				
				// added for SPR146368
				// if SW events are used, make sure FI anf FV event config are different
				std::vector<csc::UINT32>::iterator iterchans;
				std::vector<csc::UINT32> grpChans = m_GroupInfo[grpID].getChannels();
				for(iterchans = grpChans.begin(); iterchans != grpChans.end(); ++iterchans)
				{
					if((m_ChannelInfo[*iterchans].m_VISEvents & 0xF) > 0xA)
					{
						selectChannel(*iterchans);
						m_ChannelInfo[*iterchans].m_VISEvents &= 0xFFF0;
						m_ChannelInfo[*iterchans].m_VISEvents |= 0x000D;
						VISWrite(CSCHDVI_VIS_Events,         m_ChannelInfo[*iterchans].m_VISEvents     | 0x0010, 0xFFFF);
						checkBusy(BUSY_ALL);
					}
				}
				select(grpID);
			}
        }

        if(mmode == 1)                                              // Measure Current
        {
            //VISWrite(CSCHDVI_VIS_Measurement_Config, 0x8 | 0x03 , 0xFFFF);      // set multiplier to 8
			VISWrite(CSCHDVI_VIS_Measurement_Config, 0x8 | 0x03 , 0x000F);      // set multiplier to 8
            VISWrite(CSCHDVI_VIS_MonitorFeedback, 0x0C00, 0x0C00);          // select gnd as mon_ref
        }
        else                                                        // Measure Voltage
        {
            setMVRange(grpID, vrange);
            VISWrite(CSCHDVI_VIS_MonitorFeedback, 0x0800, 0x0C00);          // select dut_gnd as mon_ref
        }
            
                         // write the test control again

        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getForceMode(const csc::UINT32 grpID, CSC::DMD::CSCForceMode &rmode)
{
    csc::UINT32 fmode;
    csc::UINT32 mmode;
    select(grpID);
	
    if(isVISChannel(grpID))
    {
        checkBusy(grpID);
        fmode = VISRead(CSCHDVI_VIS_Mode) & 0x1;
        mmode = VISRead(CSCHDVI_VIS_MonitorFeedback) & 0x3;

        if(fmode)
            if(mmode == 1) 
                rmode = CSC::DMD::IFIM;
            else   
                rmode = CSC::DMD::IFVM;
        else
            if(mmode == 1) 
                rmode = CSC::DMD::VFIM;
            else      
                rmode = CSC::DMD::VFVM;
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::setIForce(const csc::UINT32 grpID, const double range, const double value )
{
    double irange = abs(range);
    csc::UINT32 hexval;
	CSC::DMD::CSCHDVIOnOffStatus onoff;
    double oldVal;
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);

    std::map<csc::UINT,csc::UINT>::iterator itergang;
    csc::UINT nrGangedChans;

    if(isVISChannel(grpID))
    {
        if((!m_disableVISSelectProtection) && (VISRead(CSCHDVI_SW_VISSELECT) == CSC::DMD::HDVI_VIS_MEMORY))
        {
            CSCErrorHDVI_VISSelect e("");
            e.setFormattedMessage(e.getFormat(), "HDVI_VIS_MEMORY");
            THROW_FORMAT(e);
        }

        // SPR148927
        // temporary override the power consumption error
        // when irange switching from forceI this can give a false error
        m_OverridePowerConsumption = true;
        setIRange(grpID, irange);
        m_OverridePowerConsumption = false;
        
        getIRange(grpID, irange);

        if(m_GroupInfo[grpID].m_GangingAdmin.size() > 0)
        {
            // assume all ganged channels in this group have the same number of ganged channels!
            itergang = m_GroupInfo[grpID].m_GangingAdmin.begin();
            nrGangedChans = itergang->second;

            if(abs(value) > (irange * nrGangedChans))
            {
                CSCErrorServicesIOutOfRngException e("");
                e.setFormattedMessage(e.getFormat(), value, irange * nrGangedChans);
                THROW_FORMAT(e);
            }

#if 0
            // keep this code for debugging the dynamic ganging envable
            std::cout << "setIForce: m_GroupInfo[" << (grpID)
              << "].m_IsDynamicGangingEnable=" << m_GroupInfo[grpID].m_IsDynamicGangingEnable
              <<  std::endl;
#endif

            if (m_GroupInfo[grpID].m_IsDynamicGangingEnable) {
                // do we need to ungang?
                if( irange <= VIS_IRANGE_1mA)
                {
                    changeGanging(grpID, false);
                }
                else
                {
                    changeGanging(grpID, true);
                }
            }

            hexval = VIS_double2hexI((value / nrGangedChans), irange);
        }
        else
        {
            hexval = VIS_double2hexI(value, irange);

            if(abs(value) > irange)
            {
                CSCErrorServicesIOutOfRngException e("");
                e.setFormattedMessage(e.getFormat(), value, irange);
                THROW_FORMAT(e);
            }
        }

		updatePowerConsumption(POWER_FI, POWER_FI, VIS_hex2doubleI(hexval, irange));

        VISWrite(CSCHDVI_VIS_RTDACForce1Value, hexval, 0xFFFF);
        checkBusy(grpID);

        return true;
    }

    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getIForce(const csc::UINT32 grpID, double &rvalue, bool adjustForGang)
{
    double irange;
	std::map<csc::UINT,csc::UINT>::iterator itergang;
    csc::UINT nrGangedChans;

    select(grpID);
    checkBusy(grpID);
    
    if(isVISChannel(grpID))
    {
        getIRange(grpID, irange);

        rvalue = VIS_hex2doubleI(VISRead(CSCHDVI_VIS_RTDACForce1Value), irange);
        
        //if we are ganged, multiply the set IForce with the number of ganged channels
        // but only if it's needed (issue 0010733)
        if(adjustForGang && (m_GroupInfo[grpID].m_GangingAdmin.size() > 0))
        {
            itergang = m_GroupInfo[grpID].m_GangingAdmin.begin();
            nrGangedChans = itergang->second;
            rvalue *= nrGangedChans;
        }
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}


bool CSCHDVICardImpl::setIRange(const csc::UINT32 grpID, double range)
{
    double irange = abs(range);
    csc::UINT32 rangebits = 0;
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);

    if(isVISChannel(grpID))
    {
        CSC::DMD::CSCForceMode fmode;
        getForceMode(grpID, fmode);

        if(!m_disableVISSelectProtection)
        {
            switch(int(irange * 1e6))
            {
                case 15: //VIS_IRANGE_15uA
                    rangebits = 0;
                    irange = VIS_IRANGE_15uA;
                    break;
                case 125: //VIS_IRANGE_125uA
                    rangebits = 1;
                    irange = VIS_IRANGE_125uA;
                    break;
                case 1000: //VIS_IRANGE_1mA
                    rangebits = 2;
                    irange = VIS_IRANGE_1mA;
                    break;
                case 8000: //VIS_IRANGE_8mA
                    rangebits = 3;
                    irange = VIS_IRANGE_8mA;
                    break;
                case 128000: //VIS_IRANGE_128mA
                    rangebits = 4;
                    irange = VIS_IRANGE_128mA;
                    break;
                case 256000: //VIS_IRANGE_256mA
                    rangebits = 5;
                    irange = VIS_IRANGE_256mA;
                    break;
                default:
                    CSCErrorServicesInvalidIRngException e("");
                    e.setFormattedMessage(e.getFormat(), range);
                    THROW_FORMAT(e);
            }

            if((irange <= VIS_IRANGE_1mA) && (fmode == CSC::DMD::IFIM))
            {
                CSCErrorHDVI_IllegalIRngException e("");
                e.setFormattedMessage(e.getFormat(), range, "IFIM");
                THROW_FORMAT(e);
            }
        }
        else
        {
            if(irange <= VIS_IRANGE_15uA)
            { rangebits = 0 ; irange = VIS_IRANGE_15uA; }
            else if(irange <= VIS_IRANGE_125uA)
            { rangebits = 1; irange = VIS_IRANGE_125uA; }
            else if(irange <= VIS_IRANGE_1mA)
            { rangebits = 2; irange = VIS_IRANGE_1mA; }
            else if(irange <= VIS_IRANGE_8mA)
            { rangebits = 3; irange = VIS_IRANGE_8mA; }
            else if(irange <= VIS_IRANGE_128mA)
            { rangebits = 4; irange = VIS_IRANGE_128mA; }
            else if(irange <= VIS_IRANGE_256mA)
            { rangebits = 5; irange = VIS_IRANGE_256mA; }
            else
            {
                CSCErrorServicesInvalidIRngException e("");
                e.setFormattedMessage(e.getFormat(), range);
                THROW_FORMAT(e);
            }
        }

		if((fmode == CSC::DMD::IFIM) || (fmode == CSC::DMD::IFVM))
		{
			updatePowerConsumption(POWER_FI_RANGE, POWER_FI_RANGE, irange);	
		}

        // double this only when switching to FI mode
        //VISWrite(CSCHDVI_VIS_RTDACRangeSel, 0x0004 | 0x0008, 0x000F);   // set VIR Range
        VISWrite(CSCHDVI_VIS_CMRRAdjust, 0x8 | rangebits, 0x000F);
        
        checkBusy(BUSY_VIS);
        
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getIRange(const csc::UINT32 grpID, double &rrange)
{
    csc::UINT32 regval;
    select(grpID);
    checkBusy(grpID);
    
    if(isVISChannel(grpID))
    {
        regval = VISRead(CSCHDVI_VIS_CMRRAdjust) & 0x7;
            
        switch(regval)
        {
            case 0:
                rrange = VIS_IRANGE_15uA;
                break;
            case 1:
                rrange = VIS_IRANGE_125uA;
                break;
            case 2:
                rrange = VIS_IRANGE_1mA;
                break;
            case 3:
                rrange = VIS_IRANGE_8mA;
                break;
            case 4:
                rrange = VIS_IRANGE_128mA;
                break;
            case 5:
            default:
                rrange = VIS_IRANGE_256mA;
                break;
        }
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::acquire(const csc::UINT32 grpID)
{
    std::map<csc::UINT,csc::UINT>::iterator itergang;
    csc::UINT32 numSlaves = 0, gangmaster;
    
    csc::UINT membank = 0;
    
    select(grpID);
    checkBusy(grpID);
    
    if(isVISChannel(grpID))
    {
        csc::UINT32* data;

        // test warning
//        {
//          CSCErrorHDVI_acquire_InvalidSampleSize e("");
//            e.setFormattedMessage(e.getFormat(), 1029, VIS_CAPTURE_SIZE);
//	        CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//	        msg->output(csc::Warning_T, e.getMessage().c_str());
//		}        	
        
        if(!m_TesterOnline)
            return true;

        //the info we need to determine the size of the burst read
        csc::UINT32 numChans = m_ActiveChannels.size();
        csc::UINT32 numSamples = VISRead(CSCHDVI_VIS_MeasBufPointer);
        csc::UINT32 multiplier = VISRead(CSCHDVI_VIS_Measurement_Config) & 0x7;
        
        //if(numSamples > VIS_CAPTURE_SIZE)
        if((numSamples & 0x8000) > 0) {
			// if an overflow occured, but the nr of samples is 0
			numSamples &= 0xFFF;
			if((numSamples & 0xC00) == 0)
				numSamples |= 0x0800;
			
            CSCErrorHDVI_acquire_InvalidSampleSize e("");
            e.setFormattedMessage(e.getFormat(), numSamples, VIS_CAPTURE_SIZE);
//            THROW_FORMAT(e);
	        //CSCOutputImpl *msg = CSCOutputImpl::getInstance();
	        //msg->output(csc::Warning_T, e.getMessage().c_str());
			cout << e.getMessage().c_str() << endl;
        }
		
		numSamples &= 0xFFF;
                
        numSamples = (numSamples > VIS_CAPTURE_SIZE) ? VIS_CAPTURE_SIZE : numSamples;
		csc::UINT32 bufferSize = numSamples * sizeof(csc::UINT32);
        if(numChans < 1) {
            CSCErrorHDVI_NoActiveChannels e("");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);
        }

        if(numSamples < 1) {
            CSCErrorHDVI_acquire_NoSamples e("");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);
        }

        //create some space to put the result values in...
        data = (csc::UINT32*)malloc(bufferSize);
        
        CSC::DMD::CSCForceMode fmode;
        double range, result;
        bool isMeasureV(false);

        getForceMode(grpID, fmode);
        if((fmode == CSC::DMD::VFVM) || (fmode == CSC::DMD::IFVM))
        {
            getMVRange(grpID, range);
            isMeasureV = true;
        }
        else
            getIRange(grpID, range);

        //unpack, convert and store the values...
        // assume the firmware returns the values in numeric order of the channels
        for(csc::UINT32 i = 0; i < numChans; ++i)
        {
            // assume both master and slave in activeChannels
            itergang = m_GroupInfo[grpID].m_GangingAdmin.find(m_ActiveChannels[i]);
            if(itergang != m_GroupInfo[grpID].m_GangingAdmin.end())            // channel is ganged
            {
                gangmaster = itergang->first;
                numSlaves = itergang->second; // Add all ganged channels (Issue 0010636)
            }            

            if(m_ChannelInfo[m_ActiveChannels[i]].m_MeasureData.m_data != 0) {
                free (m_ChannelInfo[m_ActiveChannels[i]].m_MeasureData.m_data);
                m_ChannelInfo[m_ActiveChannels[i]].m_MeasureData.m_data = NULL;
                m_ChannelInfo[m_ActiveChannels[i]].m_MeasureData.m_numSamples  = 0;
            }

            if (m_GroupInfo[grpID].m_IsGanged && isMeasureV && itergang == m_GroupInfo[grpID].m_GangingAdmin.end()) //skip if slave pin                            
            {
                    continue;
            }

            m_ChannelInfo[m_ActiveChannels[i]].m_MeasureData.m_data        = (double*)malloc(numSamples * sizeof(double));
            m_ChannelInfo[m_ActiveChannels[i]].m_MeasureData.m_numSamples  = numSamples;
            m_ChannelInfo[m_ActiveChannels[i]].m_MeasureData.m_mode        = fmode;
            m_ChannelInfo[m_ActiveChannels[i]].m_MeasureData.m_range       = range;

            // check the memory bank. channel 64 and up have bank 0x283
            if(m_ActiveChannels[i] >= 64)
            {
                if(membank != 0x0083)
                {
                    membank = 0x0083;
                    writeReg( CSCHDVI_IC_MemoryBankSelect , membank );        
                }
            }
            else
            {
                if(membank != 0x0082)
                {
                    membank = 0x0082;
                    writeReg( CSCHDVI_IC_MemoryBankSelect , membank );        
                }
            }
            
            checkBusy(grpID);
            //get the values 
            if(m_ActiveChannels[i] >= 64)
                burstRead(CSCHDVI_IC_GROUP_Data | ((m_ActiveChannels[i] - 64) << 12), numSamples , data); 
            else
                burstRead(CSCHDVI_IC_GROUP_Data | (m_ActiveChannels[i] << 12), numSamples , data); 

            for(csc::UINT32 j = 0; j < numSamples; ++j)
            {
                if((fmode == CSC::DMD::VFVM) || (fmode == CSC::DMD::IFVM))
                {
                    result = ADC_hex2double(data[j], 1 << multiplier);
                    if(!HWREV_3_OR_NEWER)
                        if(m_ActiveChannels[i]%2 == 0)
                            result *= -1;
                }
                else
                {
                    result = ADC_hex2double(data[j], 1 << multiplier);
                    if(range < VIS_IRANGE_256mA)
                        result *= range;
                    else
                        result *= 0.512;
                    
                    if(!HWREV_3_OR_NEWER)
                        if(m_ActiveChannels[i]%2 == 0)
                            result *= -1;
                }
                //put the converted value in m_MeasureData for the channel in activeChans[i] at sample j
                // always store the result for the channel, even if it is a ganging slave. for verification purposes
                m_ChannelInfo[m_ActiveChannels[i]].m_MeasureData.m_data[j] = result;
				
#if 0           // use for debug gang balance of measurement between master and slave(s)
                std::cout << std::dec << "acquire(): numSlaves = " << numSlaves
                  << ", m_GroupInfo[" << grpID << "].m_IsGanged = " << m_GroupInfo[grpID].m_IsGanged
                  << ", m_ActiveChannels[" << i << "] = " << m_ActiveChannels[i]
                  << ", gangmaster = " << gangmaster
                  << ", fmode = " << fmode
                  << ", result = " << result
                  << std::endl;
#endif
                // if numSlaves > 0 then this channel is a slave and add the result at the master if in IM mode
                // mantis #0011701 : added "&& (m_GroupInfo[grpID].m_IsGanged)" to support ganged measurements in low IRanges

#if 0 // use for debugging
                std::cout << std::dec << "acquire(): numSlaves = " << numSlaves
                  << ", m_GroupInfo[" << grpID << "].m_IsGanged = " << m_GroupInfo[grpID].m_IsGanged
                  << ", m_ActiveChannels[" << i << "] = " << m_ActiveChannels[i]
                  << ", gangmaster = " << gangmaster
                  << ", fmode = " << fmode
                  << ", result = " << result
                  << ", range = " << range
                  << std::endl;
#endif
                if((numSlaves > 0) && (m_GroupInfo[grpID].m_IsGanged) && (m_ActiveChannels[i] != gangmaster) && ((fmode == CSC::DMD::VFIM) || (fmode == CSC::DMD::IFIM)))
                    m_ChannelInfo[gangmaster].m_MeasureData.m_data[j] += result;
            }
            
            if(numSlaves > 0)
                --numSlaves;
        }
        
        //data is acquired, make room for new data
        VISWrite(CSCHDVI_VIS_MeasBufPointer, 0x0, 0xFFFF);

        free (data);
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::measure(const csc::UINT32 grpID, double& measuredValue)
{
    CSC::DMD::CSCForceMode fmode;
    csc::UINT32 avgcount;
    double range;
    if(isVISChannel(grpID))
    {
        getForceMode(grpID, fmode);
        //getSampleAverageCount(grpID,avgcount);
//        avgcount = VISRead( CSCHDVI_VIS_StartMeasurement ) & 0x00F0;
        avgcount = VISRead( CSCHDVI_VIS_Measurement_Config ) & 0x00F0;
        avgcount >>= 4;
        if((fmode == CSC::DMD::VFVM) || (fmode == CSC::DMD::IFVM))
        {
            doVM(grpID, avgcount, measuredValue);
            return true;
        }

        if((fmode == CSC::DMD::VFIM) || (fmode == CSC::DMD::IFIM))
        {
            getIRange(grpID, range);
            doIM(grpID, avgcount, range, measuredValue);
            return true;
        }
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::startMeasure(const csc::UINT32 grpID)
{
    CSC::DMD::CSCForceMode fmode;
    csc::UINT32 avgcount;
    if(isVISChannel(grpID))
    {
        getForceMode(grpID, fmode);
        //getSampleAverageCount(grpID,avgcount);
        avgcount = VISRead( CSCHDVI_VIS_Measurement_Config ) & 0x00F0;
        avgcount >>= 4;
        if((fmode == CSC::DMD::VFVM) || (fmode == CSC::DMD::IFVM))
            startVM(grpID, avgcount);
        else if ((fmode == CSC::DMD::VFIM) || (fmode == CSC::DMD::IFIM))
            startIM(grpID, avgcount);
        // flush out the register writes to hardware
        readReg(CSCHDVI_IC_ICStatus2);
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::startMeasure(const csc::UINT32 grpID, unsigned int uCpuTrigDelay)
{
    CSC::DMD::CSCForceMode fmode;
    csc::UINT32 avgcount;
    
    if(isVISChannel(grpID))
    {
        getForceMode(grpID, fmode);
        avgcount = VISRead( CSCHDVI_VIS_Measurement_Config ) & 0x00F0;
        avgcount >>= 4;
        int const expectCaptureCount(VISRead(CSCHDVI_VIS_MeasBufPointer) + 1);
        int captureCount(0);
        for (int idx(0); idx < 10 && captureCount < expectCaptureCount; ++idx) { // up to 10 tries before giving up
            if((fmode == CSC::DMD::VFVM) || (fmode == CSC::DMD::IFVM))
                startVM(grpID, avgcount);
            else if ((fmode == CSC::DMD::VFIM) || (fmode == CSC::DMD::IFIM))
                startIM(grpID, avgcount);
            // flush out the register writes to hardware
            readReg(CSCHDVI_IC_ICStatus2);
            PhxUtils::DmdBus_waitMilliSecDly(m_uiSlot, uCpuTrigDelay * 1e-3); // convert to milli second
            captureCount = VISRead(CSCHDVI_VIS_MeasBufPointer);
        }
        return (captureCount == expectCaptureCount);
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::readMeasure(const csc::UINT32 grpID, double& measuredValue)
{
    CSC::DMD::CSCForceMode fmode;
    csc::UINT32 avgcount;
    double range;
    if(isVISChannel(grpID))
    {
        getForceMode(grpID, fmode);
        //getSampleAverageCount(grpID,avgcount);
        avgcount = VISRead( CSCHDVI_VIS_StartMeasurement ) & 0x00F0;
        avgcount >>= 4;
        if((fmode == CSC::DMD::VFVM) || (fmode == CSC::DMD::IFVM))
        {
            readVM(grpID, avgcount, measuredValue);
            return true;
        }

        if((fmode == CSC::DMD::VFIM) || (fmode == CSC::DMD::IFIM))
        {
            getIRange(grpID, range);
            readIM(grpID, avgcount, range, measuredValue);
            return true;
        }
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::clearMeasureMemory(const csc::UINT32 grpID)
{
    select(grpID);
    checkBusy(grpID);
    
    if(isVISChannel(grpID))
    {
        if(!m_TesterOnline)
            return true;

        VISWrite(CSCHDVI_VIS_MeasBufPointer, 0x0, 0xFFFF);

        // flush out the register writes to hardware
        readReg(CSCHDVI_IC_ICStatus2);

        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getCapturedSampleCount(const csc::UINT32 grpID, csc::UINT32& count)
{
    select(grpID);
    checkBusy(grpID);
    
    if(isVISChannel(grpID))
    {
        if(!m_TesterOnline)
        {
            count = 0;
            return true;
        }
        
        count = VISRead(CSCHDVI_VIS_MeasBufPointer);
        count = (count > 1024) ?  1024 : count;
        return true;
    }

    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::setSampleAverageCount(const csc::UINT32 grpID, const csc::UINT32 numberOfSamples)
{
    csc::UINT32 avgcnt;
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
    
    if(isVISChannel(grpID))
    {
        if(numberOfSamples > MAX_AVG_COUNT)
        {
            CSCErrorHDVI_InvalidAverageSampleCount e("");
            e.setFormattedMessage(e.getFormat(), numberOfSamples, MAX_AVG_COUNT);
            THROW_FORMAT(e);
        }

        avgcnt = (csc::UINT32)((log((double)numberOfSamples) / log(2.0)) + 0.5);
//        VISWrite( CSCHDVI_VIS_StartMeasurement, avgcnt << 4, 0xFFFF);
        VISWrite( CSCHDVI_VIS_Measurement_Config, (avgcnt << 4) | 0x0100, 0x01F0);  // Add WE bit
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getSampleAverageCount(const csc::UINT32 grpID, csc::UINT32& numberOfSamples)
{
    csc::UINT32 avgcnt;
    select(grpID);
    
    if(isVISChannel(grpID))
    {
//        avgcnt = VISRead( CSCHDVI_VIS_StartMeasurement ) & 0x00F0;
        avgcnt = VISRead( CSCHDVI_VIS_Measurement_Config ) & 0x00F0;
        avgcnt >>= 4;
        numberOfSamples = 1 << avgcnt;
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getCapturedDataBySite(const csc::UINT32 grpID, const csc::UINT32 siteNum, std::vector<double>& measuredvalues)
{
    select(grpID);

    if(isVISChannel(grpID))
    {
        measuredvalues.clear();
        
        if(!m_TesterOnline)
            return true;
        
        if(siteNum >= HDVI_NUMBEROFSITES)
        {
            CSCErrorSiteOutOfRangeException e("");
            e.setFormattedMessage(e.getFormat(), siteNum, 0 , HDVI_NUMBEROFSITES);
            THROW_FORMAT(e);
        }
        
        csc::UINT32 chanNr = getChannelForSite(siteNum);
		//it could be a ganged channel, if so convert it to a physical channel
	if(chanNr >= HDVI_NUMBEROFCHANNELS) {
			if(chanNr < 108)
            {
				chanNr = (chanNr - 72) * 2;
			}
			else if(chanNr < 126)
            {
				chanNr = (chanNr - 108) * 4;
			}
			else if(chanNr < 135)
            {
				chanNr = (chanNr - 126) * 8;
			}
		}
        
        if(chanNr >= HDVI_NUMBEROFCHANNELS)
        {
            CSCErrorChannelOutOfRangeException e("");
            e.setFormattedMessage(e.getFormat(), siteNum, chanNr, 0 , HDVI_NUMBEROFCHANNELS - 1);
            THROW_FORMAT(e);
        }
        
        if(!m_TesterOnline)
            return true;
        
        if(m_ChannelInfo[chanNr].m_MeasureData.m_data == NULL)
        {
            CSCErrorHDVI_NoDataAvailableForSite e("");
            e.setFormattedMessage(e.getFormat(), siteNum);
            THROW_FORMAT(e);
        }

        for(csc::UINT32 j = 0; j < m_ChannelInfo[chanNr].m_MeasureData.m_numSamples; ++j)
            measuredvalues.push_back(m_ChannelInfo[chanNr].m_MeasureData.m_data[j]);
        
        return true;

    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::setCompensation(const csc::UINT32 grpID, CSC::DMD::CSCCompensationSetting compensation)
{
    csc::UINT32 hexCapAB;
    signed int longcomp = (signed int)compensation;
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
    
    if(isVISChannel(grpID))
    {
        if(longcomp < HDVIComp_CapA)
        {
            switch(compensation)
            {
                // do not include WE bit
                case CSC::DMD::COMP_VERY_SLOW:
                    hexCapAB        = 0x0018;
                    break;
                case CSC::DMD::COMP_SLOW:
                    hexCapAB        = 0x0058;
                    break;
                case CSC::DMD::COMP_NORMAL:
                case CSC::DMD::COMP_FAST:
                    hexCapAB        = 0x0000;
                    break;
                case CSC::DMD::COMP_VERY_FAST:
                    hexCapAB        = 0x0040;
                    break;
                default:
                    CSCErrorHDVI_InvalidCompensationOption e("");
                    e.setFormattedMessage(e.getFormat(), compensation);
                    THROW_FORMAT(e);
            }
        }
        else
        {
            // illegal values, throw error
            if((longcomp & (~0xF8)) != 0x0000)
            {
                CSCErrorHDVI_InvalidCompensationOption e("");
                e.setFormattedMessage(e.getFormat(), longcomp);
                THROW_FORMAT(e);
            }
            
            hexCapAB = longcomp;
        }
        
        VISWrite(CSCHDVI_VIS_MeasurementUnit        , hexCapAB | 0x00A0 , 0x00F8); 
        
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getCompensation(const csc::UINT32 grpID, CSC::DMD::CSCCompensationSetting &compensation)
{
    csc::UINT32 hexval;
    select(grpID);
    checkBusy(grpID);
    
    if(isVISChannel(grpID))
    {
        hexval = VISRead(CSCHDVI_VIS_MeasurementUnit) & 0x0058; 
            
        switch(hexval)
        {
            case 0x0018:
                compensation = CSC::DMD::COMP_VERY_SLOW;
                break;
            case 0x0058:
                compensation = CSC::DMD::COMP_SLOW;
                break;
            case 0x0000:
                compensation = CSC::DMD::COMP_NORMAL;
                break;
            case 0x0040:
                compensation = CSC::DMD::COMP_VERY_FAST;
                break;
            default:
                compensation = (CSC::DMD::CSCCompensationSetting)hexval;
        }
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::setVoltageSlewRate(const csc::UINT32 grpID, CSC::DMD::CSCSlewRateSetting voltageSlewRate)
{
    csc::UINT32 hexSR;
    signed int longslew = (signed int)voltageSlewRate;
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
    
    if(isVISChannel(grpID))
    {
        if(longslew < HDVISlew_Cint)
        {
            switch(voltageSlewRate)
            {
                case CSC::DMD::SLEW_SLOW:
                    hexSR           = 0x0010;
                    break;
                case CSC::DMD::SLEW_NORMAL:
                    hexSR           = 0x03D0;
                    break;
                case CSC::DMD::SLEW_FAST:
                    hexSR           = 0x03C0;
                    break;
                default:
                    CSCErrorHDVI_InvalidSlewRateOption e("");
                    e.setFormattedMessage(e.getFormat(), voltageSlewRate);
                    THROW_FORMAT(e);
            }
        }
        else
        {
            if((longslew & (~0x07F8)) != 0x0000)
            {
                CSCErrorHDVI_InvalidSlewRateOption e("");
                e.setFormattedMessage(e.getFormat(), longslew);
                THROW_FORMAT(e);
            }
        }
        
        VISWrite(CSCHDVI_VIS_SlewRateOptions    , hexSR    | 0x0420 , 0x07F8); // write SR and Cint, Cext
        
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getVoltageSlewRate(const csc::UINT32 grpID, CSC::DMD::CSCSlewRateSetting& voltageSlewRate)
{
    csc::UINT32 hexval;
    select(grpID);
    checkBusy(grpID);
    
    if(isVISChannel(grpID))
    {
        hexval = VISRead(CSCHDVI_VIS_SlewRateOptions) & 0x03D8; 
            
        switch(hexval)
        {
            case 0x0010:
                voltageSlewRate = CSC::DMD::SLEW_SLOW;
                break;
            case 0x03D0:
                voltageSlewRate = CSC::DMD::SLEW_NORMAL;
                break;
            case 0x03C0:
                voltageSlewRate = CSC::DMD::SLEW_FAST;
                break;
            default:
                voltageSlewRate = (CSC::DMD::CSCSlewRateSetting)hexval;
        }
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}
    
bool CSCHDVICardImpl::setVLimitHi(const csc::UINT32 grpID, double hiLimit, double vrange)
{
    CSCErrorHDVI_IllegalSignalMode e("");
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
	double range = fabs(vrange);
	double FVval;
    if(isVISChannel(grpID))
    {
        if((!m_disableVISSelectProtection) && (VISRead(CSCHDVI_SW_VISSELECT) == CSC::DMD::HDVI_VIS_MEMORY))
        {
            CSCErrorHDVI_VISSelect e("");
            e.setFormattedMessage(e.getFormat(), "HDVI_VIS_MEMORY");
            THROW_FORMAT(e);
        }
        
        CSC::DMD::CSCForceMode fmode;
        getForceMode(grpID, fmode);

        switch(fmode)
        {
            case CSC::DMD::IFVM:
                setMVRange(grpID, range);
        	    VISWrite(CSCHDVI_SW_LIMITVHI, VIS_double2hexV(hiLimit, range), 0xFFFF);
                break;
            case CSC::DMD::VFIM:
                getVForce(grpID, FVval);
        		if(fabs(FVval) > range)
        		{
        		    CSCErrorHDVI_VLimitOutOfRng e("");
                    e.setFormattedMessage(e.getFormat(), FVval, range);
                    THROW_FORMAT(e);
                }
                else
                {
                    setFVRange(grpID, range, true);		// Change range via zero (0010187/2)
            	    VISWrite(CSCHDVI_SW_LIMITVHI, VIS_double2hexV(hiLimit, range), 0xFFFF);
                }
                break;
            case CSC::DMD::IFIM:
                e.setFormattedMessage(e.getFormat(), "VF or VM");
                THROW_FORMAT(e);
                break;
            case CSC::DMD::VFVM:
                getVForce(grpID, FVval);
        		if(fabs(FVval) > range)
        		{
        		    CSCErrorHDVI_VLimitOutOfRng e("");
                    e.setFormattedMessage(e.getFormat(), FVval, range);
                    THROW_FORMAT(e);
                }
                else
                {
                    setFVRange(grpID, range, true);		// Change range via zero (0010187/2)
                    setMVRange(grpID, range);
            	    VISWrite(CSCHDVI_SW_LIMITVHI, VIS_double2hexV(hiLimit, range), 0xFFFF);
                }
                break;
            default:
                break;
        }

        return true;
    }
    
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getVLimitHi(const csc::UINT32 grpID, double& limit)
{
    double vrange;
    select(grpID);
    checkBusy(grpID);
    CSCErrorHDVI_IllegalSignalMode e("");
    
    if(isVISChannel(grpID))
    {
        CSC::DMD::CSCForceMode fmode;
        getForceMode(grpID, fmode);

        switch(fmode)
        {
            case CSC::DMD::IFVM:
                getMVRange(grpID, vrange);
                break;
            case CSC::DMD::VFIM:
                getFVRange(grpID, vrange);
                break;
            case CSC::DMD::IFIM:
                e.setFormattedMessage(e.getFormat(), "VF or VM");
                THROW_FORMAT(e);
                break;
            case CSC::DMD::VFVM:
                getFVRange(grpID, vrange);
                break;
            default:
                break;
        }
        limit = VIS_hex2doubleV(VISRead(CSCHDVI_SW_LIMITVHI), vrange);
        return true;
    }
    
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::setVLimitLo(const csc::UINT32 grpID, double loLimit, double vrange)
{
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
	double range = fabs(vrange);
	double FVval;
	
    CSCErrorHDVI_IllegalSignalMode e("");
    
    if(isVISChannel(grpID))
    {
        if((!m_disableVISSelectProtection) && (VISRead(CSCHDVI_SW_VISSELECT) == CSC::DMD::HDVI_VIS_MEMORY))
        {
            CSCErrorHDVI_VISSelect e("");
            e.setFormattedMessage(e.getFormat(), "HDVI_VIS_MEMORY");
            THROW_FORMAT(e);
        }

        CSC::DMD::CSCForceMode fmode;
        getForceMode(grpID, fmode);

        switch(fmode)
        {
            case CSC::DMD::IFVM:
                setMVRange(grpID, range);
        		VISWrite(CSCHDVI_SW_LIMITVLO, VIS_double2hexV(loLimit, range), 0xFFFF);
                break;
            case CSC::DMD::VFIM:
                getVForce(grpID, FVval);
        		if(fabs(FVval) > range)
        		{
        		    CSCErrorHDVI_VLimitOutOfRng e("");
                    e.setFormattedMessage(e.getFormat(), FVval, range);
                    THROW_FORMAT(e);
                }
                else
                {
                    setFVRange(grpID, range, true);		// Change range via zero (0010187/2)
            		VISWrite(CSCHDVI_SW_LIMITVLO, VIS_double2hexV(loLimit, range), 0xFFFF);
           		}
                break;
            case CSC::DMD::IFIM:
                e.setFormattedMessage(e.getFormat(), "VF or VM");
                THROW_FORMAT(e);
                break;
            case CSC::DMD::VFVM:
                getVForce(grpID, FVval);
        		if(fabs(FVval) > range)
        		{
        		    CSCErrorHDVI_VLimitOutOfRng e("");
                    e.setFormattedMessage(e.getFormat(), FVval, range);
                    THROW_FORMAT(e);
                }
                else
                {
                    setFVRange(grpID, range, true);		// Change range via zero (0010187/2)
                    setMVRange(grpID, range);
            		VISWrite(CSCHDVI_SW_LIMITVLO, VIS_double2hexV(loLimit, range), 0xFFFF);
           		}
                break;
            default:
                break;
        }
       
        return true;
    }
    
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getVLimitLo(const csc::UINT32 grpID, double& limit)
{
    double vrange;
    select(grpID);
    checkBusy(grpID);
    CSCErrorHDVI_IllegalSignalMode e("");
    
    if(isVISChannel(grpID))
    {
        CSC::DMD::CSCForceMode fmode;
        getForceMode(grpID, fmode);

        switch(fmode)
        {
            case CSC::DMD::IFVM:
                getMVRange(grpID, vrange);
                break;
            case CSC::DMD::VFIM:
                getFVRange(grpID, vrange);
                break;
            case CSC::DMD::IFIM:
                e.setFormattedMessage(e.getFormat(), "VF or VM");
                THROW_FORMAT(e);
                break;
            case CSC::DMD::VFVM:
                getFVRange(grpID, vrange);
                break;
            default:
                break;
        }
        limit = VIS_hex2doubleV(VISRead(CSCHDVI_SW_LIMITVLO), vrange);
        return true;
    }

    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::setILimitHi(const csc::UINT32 grpID, double hiLimit, double irange)
{
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
	double range = fabs(irange);
    if(isVISChannel(grpID))
    {
        if((!m_disableVISSelectProtection) && (VISRead(CSCHDVI_SW_VISSELECT) == CSC::DMD::HDVI_VIS_MEMORY))
        {
            CSCErrorHDVI_VISSelect e("");
            e.setFormattedMessage(e.getFormat(), "HDVI_VIS_MEMORY");
            THROW_FORMAT(e);
        }

        double iforce;
        getIForce(grpID, iforce);
        setIForce(grpID, range, iforce);

        //setIRange(grpID, range);

		if(fabs(hiLimit) > range)
		{
		    CSCErrorServicesIOutOfRngException e("");
            e.setFormattedMessage(e.getFormat(), hiLimit, -range, range);
            THROW_FORMAT(e);
		}

        VISWrite(CSCHDVI_SW_LIMITIHI, VIS_double2hexI(hiLimit, range), 0xFFFF);
        return true;
    }

    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getILimitHi(const csc::UINT32 grpID, double& limit)
{
    double irange;
    select(grpID);
    checkBusy(grpID);
    
    if(isVISChannel(grpID))
    {
        getIRange(grpID, irange);
        limit = VIS_hex2doubleI(VISRead(CSCHDVI_SW_LIMITIHI), irange);
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::setILimitLo(const csc::UINT32 grpID, double loLimit, double irange)
{
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
	double range = fabs(irange);
    if(isVISChannel(grpID))
    {
        if((!m_disableVISSelectProtection) && (VISRead(CSCHDVI_SW_VISSELECT) == CSC::DMD::HDVI_VIS_MEMORY))
        {
            CSCErrorHDVI_VISSelect e("");
            e.setFormattedMessage(e.getFormat(), "HDVI_VIS_MEMORY");
            THROW_FORMAT(e);
        }

        double iforce;
        getIForce(grpID, iforce);
        setIForce(grpID, range, iforce);

        //setIRange(grpID, range);

		if(fabs(loLimit) > range)
		{
		    CSCErrorServicesIOutOfRngException e("");
            e.setFormattedMessage(e.getFormat(), loLimit, -range, range);
            THROW_FORMAT(e);
		}

        VISWrite(CSCHDVI_SW_LIMITILO, VIS_double2hexI(loLimit, range), 0xFFFF);
        return true;
    }

    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getILimitLo(const csc::UINT32 grpID, double& limit)
{
    double irange;
    select(grpID);
    checkBusy(grpID);
    
    if(isVISChannel(grpID))
    {
        getIRange(grpID, irange);
        limit = VIS_hex2doubleI(VISRead(CSCHDVI_SW_LIMITILO), irange);
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::setVForce(const csc::UINT32 grpID, const double range, const double value )
{
    csc::UINT32 hexval;
    double vrange;
    CSCErrorHDVI_IllegalSignalMode e("");
    
    select(grpID);
    CHECK_FOR_GANGSHARE(grpID);

    if(isVISChannel(grpID))
    {
        
        if((!m_disableVISSelectProtection) && (VISRead(CSCHDVI_SW_VISSELECT) == CSC::DMD::HDVI_VIS_MEMORY))
        {
            CSCErrorHDVI_VISSelect e("");
            e.setFormattedMessage(e.getFormat(), "HDVI_VIS_MEMORY");
            THROW_FORMAT(e);
        }
        
        CSC::DMD::CSCForceMode fmode;
        getForceMode(grpID, fmode);

        switch(fmode)
        {
            case CSC::DMD::IFVM:
            case CSC::DMD::IFIM:
                e.setFormattedMessage(e.getFormat(), "VF");
                THROW_FORMAT(e);
            default:
                break;
        }

        setFVRange(grpID, range, false);
        getFVRange(grpID, vrange);

        if(abs(value) > vrange)
        {
            CSCErrorServicesVOutOfRngException e("");
            e.setFormattedMessage(e.getFormat(), value, -vrange, vrange);
            THROW_FORMAT(e);
        }
        hexval = VIS_double2hexV(value, vrange);
        VISWrite(CSCHDVI_VIS_RTDACForce0Value, hexval, 0xFFFF);
    }
    
    if(isPASChannel(grpID))
    {
        if(m_PASMode == CSC::DMD::HDVI_PAS_MEMORY)
        {
            CSCErrorHDVI_PASSelect e("");
            e.setFormattedMessage(e.getFormat(), "HDVI_PAS_MEMORY");
            THROW_FORMAT(e);
        }

        setFVRange(grpID, range, false);
        getFVRange(grpID, vrange);
        
		double vmin = 0;
		if(vrange == PAS_VRANGE_6V)
			vmin = PAS_VRANGE_6V_MIN;
		else
			vmin = PAS_VRANGE_3V_MIN;
		
        if((value > vrange) || (value < vmin))
        {
            CSCErrorServicesVOutOfRngException e("");
            e.setFormattedMessage(e.getFormat(), value, vmin, vrange);
            THROW_FORMAT(e);
        }

        PASWrite(CSCHDVI_PAS_DAC, PAS_double2hexV(value, vrange));
    }
    checkBusy(grpID);
    return true;
}

bool CSCHDVICardImpl::getVForce(const csc::UINT32 grpID, double &rvalue)
{
    double vrange;
    CSCErrorHDVI_IllegalSignalMode e("");
    
    select(grpID);
    checkBusy(grpID);
        
    if(isVISChannel(grpID))
    {
        CSC::DMD::CSCForceMode fmode;
        getForceMode(grpID, fmode);

        switch(fmode)
        {
            case CSC::DMD::IFVM:
            case CSC::DMD::IFIM:
                e.setFormattedMessage(e.getFormat(), "VF");
                THROW_FORMAT(e);
            default:
                break;
        }

        getFVRange(grpID, vrange);
        rvalue = VIS_hex2doubleV(VISRead(CSCHDVI_VIS_RTDACForce0Value), vrange);
            
        return true;
    }
    
    if(isPASChannel(grpID))
    {
        getFVRange(grpID, vrange);
    	checkBusy(BUSY_PAS);
        rvalue = PAS_hex2doubleV(PASRead(CSCHDVI_PAS_DAC), vrange);
        return true;
    }
    
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS or HDVI_PAS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::setFVRange(const csc::UINT32 grpID, double range, bool switchViaZero)
{
    csc::UINT32 hexval;
    double vrange = abs(range);
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
    csc::UINT32 rangebits = 0;
    double trange;
    double tvalue;
    
    if(isVISChannel(grpID))
    {
        CSC::DMD::CSCForceMode fmode;
        getForceMode(grpID, fmode);

        if(!m_disableVISSelectProtection)
        {
            switch(int(vrange * 10))
            {
                case 18: //VIS_VRANGE_1V8
                    rangebits = 0;
                    vrange = VIS_VRANGE_1V8;
                    break;
                case 36: //VIS_VRANGE_3V6
                    rangebits = 1;
                    vrange = VIS_VRANGE_3V6;
                    break;
                case 70: //VIS_VRANGE_7V
                    rangebits = 2;
                    vrange = VIS_VRANGE_7V;
                    break;
                default:
                    CSCErrorServicesInvalidVRngException e("");
                    e.setFormattedMessage(e.getFormat(), range);
                    THROW_FORMAT(e);
            }
			/*
            if((vrange == VIS_VRANGE_1V8) && (fmode == CSC::DMD::VFVM))
            {
                CSCErrorHDVI_IllegalVRngException e("");
                e.setFormattedMessage(e.getFormat(), range, "VFVM");
                THROW_FORMAT(e);
            }
			*/
        }
        else
        {
            if(vrange <= VIS_VRANGE_1V8)
            { rangebits = 0; vrange = VIS_VRANGE_1V8; }
            else if(vrange <= VIS_VRANGE_3V6)
            { rangebits = 1; vrange = VIS_VRANGE_3V6; }
            else if(vrange <= VIS_VRANGE_7V)
            { rangebits = 2; vrange = VIS_VRANGE_7V; }
            else
            {
                CSCErrorHDVI_IllegalVRngException e("");
                e.setFormattedMessage(e.getFormat(), range, "VFVM");
                THROW_FORMAT(e);
            }
        }

        // if we are measureing voltage, set the correct ADC multiplier
        if((fmode == CSC::DMD::VFVM) || (fmode == CSC::DMD::IFVM))
        {
            if(vrange == VIS_VRANGE_1V8)
            {
                hexval =  2;   
            }
            else if(vrange == VIS_VRANGE_3V6)
            {
                hexval =  1;   
            }
            else
            {
                hexval = 0;
            }
            VISWrite(CSCHDVI_VIS_Measurement_Config, hexval | 0x8, 0x000F);
        }

        // In some cases the output is already forcing a value.
        // Simply changing the range will cause the output to be scaled to the new range.
        // This behaviour is unwanted (issue 0010187/2). 
        // If switchViaZero is true, do the following:
        // - going from old high range to new low range, set the new range first and then reforce
        // - going from old low range to new high range, set calculated force (vforce*oldRange/newRange) and then set new range
        if(((fmode == CSC::DMD::VFVM) || (fmode == CSC::DMD::VFIM)) && switchViaZero)
        {
            // Get currently forced voltage
            getFVRange(grpID, trange);
            getVForce(grpID, tvalue);                        
	        
            // Check new voltage is within range        
            if(abs(tvalue) > vrange)
            {
                CSCErrorServicesVOutOfRngException e("");
                e.setFormattedMessage(e.getFormat(), tvalue, -vrange, vrange);
                THROW_FORMAT(e);
            }
			
            // Force to zero volt
            CSC::DMD::CSCHDVIAccuracyMode accMode = CSC::DMD::HDVI_ACCURACY_HIGH;
            getAccuracyMode(grpID, accMode);  // save previous mode
            // set to low before setting 0V
            setAccuracyMode(grpID, CSC::DMD::HDVI_ACCURACY_LOW);

            if (trange >= vrange) { // trange is an old range, vrange is a new range
                // from high range to low range, set the new range first and then reforce
                setVForce(grpID, vrange, tvalue);
            } else {
                // from low range to high range, set the calculated force (vforce*oldRange/newRange) and then the new range
                setVForce(grpID, trange, tvalue * trange / vrange);
                VISWrite(CSCHDVI_VIS_RTDACRangeSel, 0x8 | rangebits, 0x000F);
            }

            // Set DACCorrection
            setAccuracyMode(grpID, accMode);  // restore previous mode
        }
        else
        {	        
            VISWrite(CSCHDVI_VIS_RTDACRangeSel, 0x8 | rangebits, 0x000F);
        }
        
        return true;
    }
    
    if(isPASChannel(grpID))
    {
        if(vrange > PAS_VRANGE_6V)
        {
            CSCErrorServicesInvalidVRngException e("");
            e.setFormattedMessage(e.getFormat(), range);
            THROW_FORMAT(e);
        }
        
        if(vrange <= PAS_VRANGE_3V)
            { rangebits = 0; vrange = PAS_VRANGE_3V; }
        else
            { rangebits = 1; vrange = PAS_VRANGE_6V; }

        if(m_PASMode == CSC::DMD::HDVI_PAS_MEMORY)
        {
            CSCErrorHDVI_PASSelect e("");
            e.setFormattedMessage(e.getFormat(), "HDVI_PAS_MEMORY");
            THROW_FORMAT(e);
        }
        
        PASWrite(CSCHDVI_PAS_Range, rangebits);

        // needed to force the firmware to load the cal tables.
        // 04-02-2008 NC : uncomment cause (Jupiter) PAS cal wasnt loaded
        VISWrite(CSCHDVI_VIS_ForceVoltage, 0x000C, 0x000F); 
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS or HDVI_PAS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getVRange(const csc::UINT32 grpID, double &rvalue)
{
    CSCErrorHDVI_IllegalSignalMode e("");
	
    if(isVISChannel(grpID))
    {
        CSC::DMD::CSCForceMode fmode;
        getForceMode(grpID, fmode);
        switch(fmode)
        {
            case CSC::DMD::IFVM:
                getMVRange(grpID, rvalue);
                break;
            case CSC::DMD::VFIM:
                getFVRange(grpID, rvalue);
                break;
            case CSC::DMD::IFIM:
                e.setFormattedMessage(e.getFormat(), "VF");
                THROW_FORMAT(e);
                break;
            case CSC::DMD::VFVM:
                getFVRange(grpID, rvalue);
                break;
            default:
                break;
        }
        return true;
    }
    
    if(isPASChannel(grpID))
    {
        getFVRange(grpID, rvalue);
        return true;
    }
        
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS or HDVI_PAS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getFVRange(const csc::UINT32 grpID, double &rvalue)
{
    csc::UINT32 regval;
    select(grpID);
    checkBusy(grpID);
    
    CSCErrorHDVI_Internal ie("");
    CSCErrorServicesHardwareIOException e("");
    
    if(isVISChannel(grpID))
    {
        regval = VISRead(CSCHDVI_VIS_RTDACRangeSel) & 0x7;

        switch(regval)
        { 
            case 0:
                rvalue = VIS_VRANGE_1V8;
                break;
            case 1:
                rvalue = VIS_VRANGE_3V6;
                break;
            case 2:
                rvalue = VIS_VRANGE_7V;
                break;
            case 4:
                ie.setFormattedMessage(ie.getFormat(), "FVRange is set to VIR Range! This range is only used in FI mode!");
                THROW_FORMAT(ie);
            default:
                e.setFormattedMessage(e.getFormat(), "Unknown voltage range VIS");
                THROW_FORMAT(e);
        }
        return true;
    }
    
    if(isPASChannel(grpID))
    {
        checkBusy(BUSY_PAS);
        csc::UINT32 regval = PASRead(CSCHDVI_PAS_Range);
        switch(regval)
        { 
            case 0:
                rvalue = PAS_VRANGE_3V;
                break;
            case 1:
                rvalue = PAS_VRANGE_6V;
                break;
            default:
                e.setFormattedMessage(e.getFormat(), "Unknown voltage range PAS");
                THROW_FORMAT(e);
        }
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode se("");
    se.setFormattedMessage(se.getFormat(), "HDVI_VIS or HDVI_PAS");
    THROW_FORMAT(se);
}

bool CSCHDVICardImpl::setMVRange(const csc::UINT32 grpID, double range)
{
//    csc::UINT32 hexval;
    double vrange = abs(range);
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
    csc::UINT32 rangebits = 0;
    
    if(!m_disableVISSelectProtection)
    {
        switch(int(vrange * 10))
        {
            case 18: //VIS_VRANGE_1V8
                rangebits = 2;
                vrange = VIS_VRANGE_1V8;
                break;
            case 36: //VIS_VRANGE_3V6
                rangebits = 1;
                vrange = VIS_VRANGE_3V6;
                break;
            case 70: //VIS_VRANGE_7V
                rangebits = 0;
                vrange = VIS_VRANGE_7V;
                break;
            default:
                CSCErrorServicesInvalidVRngException e("");
                e.setFormattedMessage(e.getFormat(), range);
                THROW_FORMAT(e);
        }
    }
    else
    {
        if(vrange <= VIS_VRANGE_1V8)
        { rangebits = 2; vrange = VIS_VRANGE_1V8; }
        else if(vrange <= VIS_VRANGE_3V6)
        { rangebits = 1; vrange = VIS_VRANGE_3V6; }
        else if(vrange <= VIS_VRANGE_7V)
        { rangebits = 0; vrange = VIS_VRANGE_7V; }
        else
        {
            CSCErrorHDVI_IllegalVRngException e("");
            e.setFormattedMessage(e.getFormat(), range, "VM");
            THROW_FORMAT(e);
        }
    }

    VISWrite(CSCHDVI_VIS_Measurement_Config, rangebits | 0x8, 0x000F);

    return true;
}

bool CSCHDVICardImpl::getMVRange(const csc::UINT32 grpID, double &rvalue)
{
    csc::UINT32 regval;
    select(grpID);
    checkBusy(grpID);
    
    CSCErrorHDVI_Internal ie("");
    CSCErrorServicesHardwareIOException e("");
    
    regval = VISRead(CSCHDVI_VIS_Measurement_Config) & 0x7;

    switch(regval)
    { 
        case 0:
            rvalue = VIS_VRANGE_7V;
            break;
        case 1:
            rvalue = VIS_VRANGE_3V6;
            break;
        case 2:
            rvalue = VIS_VRANGE_1V8;
            break;
        case 3:
            ie.setFormattedMessage(ie.getFormat(), "MVRange is set to VIR Range! This range is only used in MI mode!");
            THROW_FORMAT(ie);
        default:
            e.setFormattedMessage(e.getFormat(), "Unknown voltage range VIS");
            THROW_FORMAT(e);
    }
    return true;
}

bool CSCHDVICardImpl::setOnOffStatus(const csc::UINT32 grpID, CSC::DMD::CSCHDVIOnOffStatus onoff)
{
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
	
    //csc::UINT32  nr_chans;
	CSC::DMD::CSCHDVIOnOffStatus oldStatus;
	CSC::DMD::CSCForceMode mode;
    double current;

    getOnOffStatus(grpID, oldStatus);
    //nr_chans = m_ActiveChannels.size();
    
    if(isVISChannel(grpID))
    {
        getForceMode(grpID, mode);
	    if(onoff == CSC::DMD::HDVI_ON)
        {
            if(oldStatus != CSC::DMD::HDVI_ON)
            {
			    //writeReg(CSCHDVI_VIS_ICLSource, 0x0000);
			    //writeReg(CSCHDVI_VIS_ICLSink, 0x0000);

                if((mode == CSC::DMD::VFVM) || (mode == CSC::DMD::VFIM))
                {
                    double src, sink;
                    getIClampSrc(grpID,src);
                    getIClampSink(grpID,sink);
					updatePowerConsumption(POWER_FV, POWER_FV, fmax(src, sink), true, false);
                }
                else
                {
                    getIForce(grpID, current, false);
                    updatePowerConsumption(POWER_FI, POWER_FI, current, true, false);
                    csc::UINT32 hex;
                    getAdminReg(grpID,CSCHDVI_VIS_VCLSource,hex);
                    VISWrite(CSCHDVI_VIS_VCLSource, hex, 0xFFFF);
                    getAdminReg(grpID,CSCHDVI_VIS_VCLSink,hex);
                    VISWrite(CSCHDVI_VIS_VCLSink, hex, 0xFFFF);
                }
            }

			// if the channel is unganged cause a low IRange is selected, only connect the master and leave the slaves
			if((m_GroupInfo[grpID].m_GangingAdmin.size() > 0) && (false == m_GroupInfo[grpID].m_IsGanged))
			{
				storeSelection();
				select(m_GroupInfo[grpID].m_GangingMasterGroup);       // select only the masters
				VISWrite(CSCHDVI_VIS_Mode, 0x80C0, 0xC0C0);
				restoreSelection();
			}
			else
			{
				VISWrite(CSCHDVI_VIS_Mode, 0x80C0, 0xC0C0);
			}

			//usleep(200);

            // check if we have VClamps to adjust for ganged channels in VF mode
            if(m_GroupInfo[grpID].m_GangingAdmin.size() > 0)
            {
                if((oldStatus != CSC::DMD::HDVI_ON) && ((mode == CSC::DMD::VFVM) || (mode == CSC::DMD::VFIM)))
                {
                    storeSelection();

                    std::map<csc::UINT,csc::UINT>::iterator itergang;
                    std::vector<csc::UINT32>::iterator iterchans;
                    std::vector<csc::UINT32> grpChans = m_GroupInfo[grpID].getChannels();

                    for(iterchans = grpChans.begin(); iterchans != grpChans.end(); ++iterchans)
                    {
                        itergang = m_GroupInfo[grpID].m_GangingAdmin.find(*iterchans);
                        if(itergang == m_GroupInfo[grpID].m_GangingAdmin.end()) // not a ganged channel
                            continue;
                        
                        csc::UINT32 gangmaster = itergang->first;
                        csc::UINT32 nrchans = itergang->second;

			checkBusy(BUSY_ALL);

                        // set slave configurations
                        for(csc::UINT32 slave = gangmaster + 1; slave < (gangmaster + nrchans); ++slave)
                        {
                            selectChannel(slave);

                            // set clamps
                            VISWrite(CSCHDVI_VIS_VCLSource, m_ChannelInfo[*iterchans].m_RegAdminVIS.m_ulVClampHigh, 0xFFFF);
                            VISWrite(CSCHDVI_VIS_VCLSink, m_ChannelInfo[*iterchans].m_RegAdminVIS.m_ulVClampLow, 0xFFFF);
                        }
                    }
                    restoreSelection();
                }
            }
			//usleep(300);
			//checkBusy(BUSY_VIS);
			//writeReg(CSCHDVI_VIS_ICLSource, 0xFFFF);
			//writeReg(CSCHDVI_VIS_ICLSink, 0xFFFF);
        }
	    else
        {
			double irange;
			getIRange(grpID, irange);
			bool const needToSubtractPowerForSlave((m_GroupInfo[grpID].m_GangingAdmin.size() > 0) && irange <= VIS_IRANGE_1mA && oldStatus == CSC::DMD::HDVI_ON);
			if((mode == CSC::DMD::VFVM) || (mode == CSC::DMD::VFIM))
			{
				updatePowerConsumption(POWER_FV, POWER_FV, 0, false, true, needToSubtractPowerForSlave);
			}
			else
			{
				updatePowerConsumption(POWER_FI, POWER_FI, 0, false, true, needToSubtractPowerForSlave);

				writeReg(CSCHDVI_VIS_VCLSource, VIS_double2hexV(0, VIS_VRANGE_7V));
				writeReg(CSCHDVI_VIS_VCLSink, VIS_double2hexV(0, VIS_VRANGE_7V));
            }

			//writeReg(CSCHDVI_VIS_ICLSource, 0x0000);
			//writeReg(CSCHDVI_VIS_ICLSink, 0x0000);

            VISWrite(CSCHDVI_VIS_Mode, 0x8080, 0xC0C0);
            
            // check if we have VClamps to adjust
            if(m_GroupInfo[grpID].m_GangingAdmin.size() > 0)
            {
                if((oldStatus == CSC::DMD::HDVI_ON) && ((mode == CSC::DMD::VFVM) || (mode == CSC::DMD::VFIM)))
                {
                    storeSelection();

                    std::map<csc::UINT,csc::UINT>::iterator itergang;
                    std::vector<csc::UINT32>::iterator iterchans;
                    std::vector<csc::UINT32> grpChans = m_GroupInfo[grpID].getChannels();

                    for(iterchans = grpChans.begin(); iterchans != grpChans.end(); ++iterchans)
                    {
                        itergang = m_GroupInfo[grpID].m_GangingAdmin.find(*iterchans);
                        if(itergang == m_GroupInfo[grpID].m_GangingAdmin.end()) // not a ganged channel
                            continue;

                        csc::UINT32 gangmaster = itergang->first;
                        csc::UINT32 nrchans = itergang->second;

                        // set slave configurations
                        for(csc::UINT32 slave = gangmaster + 1; slave < (gangmaster + nrchans); ++slave)
                        {
                            selectChannel(slave);
                            // set clamps
                            writeReg(CSCHDVI_VIS_VCLSource, VIS_double2hexV(0, VIS_VRANGE_7V));
                            writeReg(CSCHDVI_VIS_VCLSink, VIS_double2hexV(0, VIS_VRANGE_7V));
                        }          
                    }      
                    restoreSelection();
                }
            }
        }
        checkBusy(grpID);
        return true;
    }

    if(isPASChannel(grpID))
    {
        if(SUPPORTS_PAS_BYPASS)
        {
            if(onoff == CSC::DMD::HDVI_ON)
            {
                updatePowerConsumption(POWER_PAS, POWER_PAS, PAS_POWER_CONSUMPTION, true, false);
                
                VISWrite(CSCHDVI_VIS_ForceSence     , 0x000C, 0x000C); // connect FA-FB
                VISWrite(CSCHDVI_VIS_Mode           , 0xC000, 0xC000); // switch bypass on
                VISWrite(CSCHDVI_VIS_MeasurementUnit, 0x0006, 0x0007); // set PAS sense to sense.
                VISWrite(CSCHDVI_VIS_ForceSence     , 0x0008, 0x000C); // and disconnect FA-FB.
                VISWrite(CSCHDVI_VIS_MonitorFeedback, 0x0804, 0x0C07); // Set monitor to MV and use bufDG
                VISWrite(CSCHDVI_VIS_MeasurementUnit, 0x00C0, 0x00C0); // switch in Cmin
            }
            else
            {
				updatePowerConsumption(POWER_PAS, POWER_PAS, 0, false, true);
                
                VISWrite(CSCHDVI_VIS_MeasurementUnit, 0x0005, 0x0007); // set PAS sense to forceB.
                VISWrite(CSCHDVI_VIS_Mode,            0x8080, 0xC0C0); // switch bypass off
            }
        }
        else
        {
            if(onoff == CSC::DMD::HDVI_ON)
            {
                updatePowerConsumption(POWER_PAS, POWER_PAS, PAS_POWER_CONSUMPTION, true, false);

                VISWrite(CSCHDVI_VIS_Mode, 0x80C0, 0xC0C0);
            }
            else
            {
                updatePowerConsumption(POWER_PAS, POWER_PAS, 0, false, true);

                VISWrite(CSCHDVI_VIS_Mode, 0x8080, 0xC0C0);
            }
        }
        checkBusy(grpID);
        return true;
    }

    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS or HDVI_PAS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getOnOffStatus(const csc::UINT32 grpID, CSC::DMD::CSCHDVIOnOffStatus &ronoff)
{
    csc::UINT32 regval;
    select(grpID);
    checkBusy(grpID);
    
    regval = VISRead(CSCHDVI_VIS_Mode);
    
    if(isVISChannel(grpID))
    {
	if ((regval & 0x40) == 0x40)
            ronoff = CSC::DMD::HDVI_ON;
	else
            ronoff = CSC::DMD::HDVI_OFF;
	return true;
    }
    
    if(isPASChannel(grpID))
    {
        if(SUPPORTS_PAS_BYPASS)
        {
            if ((regval & 0x4000) == 0x4000)
                ronoff = CSC::DMD::HDVI_ON;
            else
                ronoff = CSC::DMD::HDVI_OFF;
        }
        else
        {
            if ((regval & 0x40) == 0x40)
                ronoff = CSC::DMD::HDVI_ON;
            else
                ronoff = CSC::DMD::HDVI_OFF;
        }
	return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS or HDVI_PAS");
    THROW_FORMAT(e);
}

// Only call this function when pin is in a gang mode
bool CSCHDVICardImpl::getGangFlag(const csc::SignalID grpID, bool & flag)
{
    if(isVISChannel(grpID)) {
        // update the IsGanged flag in case the GroupInfo has not been updated for this grpID
        flag = m_GroupInfo[grpID].m_IsGanged;
        return true;
    }

    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

// Only call this function when pin is in a gang mode
bool CSCHDVICardImpl::setGangFlag(const csc::SignalID grpID, bool flag)
{
    if(isVISChannel(grpID)) {
        // update the IsGanged flag in case the GroupInfo has not been updated for this grpID
        m_GroupInfo[grpID].m_IsGanged = flag;
        return true;
    }

    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

// Only call this function when pin is in a gang mode
bool CSCHDVICardImpl::getDynamicGangingEnable(const csc::SignalID grpID, bool & flag)
{
    // return the IsDynamicGangingEnable flag for this grpID
    flag = m_GroupInfo[grpID].m_IsDynamicGangingEnable;
    return true;
}

// Only call this function when pin is in a gang mode
bool CSCHDVICardImpl::setDynamicGangingEnable(const csc::SignalID grpID, bool flag)
{
    // update the IsDynamicGangingEnable flag for this grpID
    m_GroupInfo[grpID].m_IsDynamicGangingEnable = flag;
#if 0
    // keep this code for debugging the dynamic ganging envable
    std::cout << "setDynamicGangingEnable: m_GroupInfo[" << (grpID)
        << "].m_IsDynamicGangingEnable=" << m_GroupInfo[grpID].m_IsDynamicGangingEnable
        <<  std::endl;
#endif
    return true;
}

bool CSCHDVICardImpl::doVM(const csc::UINT32 grpID, csc::UINT32 avgcnt, double &rvalue)
{	
    bool restore_sel = false;    
	CHECK_FOR_GANGSHARE(grpID);
    
    if(!m_TesterOnline)
    {
        rvalue = 0;
        return true;
    }
   
    signed int lval,hval, rval;
   
	if(m_GroupInfo[grpID].m_GangingAdmin.size() != 0)
	{
		// Select the gang master group
		select(m_GroupInfo[grpID].m_GangingMasterGroup);
        checkBusy(BUSY_VIS);
		
		VISWrite(CSCHDVI_VIS_Measurement_Config, 0x100 | (avgcnt << 4), 0x01F0);
		VISWrite(CSCHDVI_VIS_StartMeasurement, 0x1, 0x0);
		
		restore_sel = true;
	}
	else
	{
	    select(grpID);
	    checkBusy(BUSY_VIS);
	    
		VISWrite(CSCHDVI_VIS_Measurement_Config, 0x100 | (avgcnt << 4), 0x01F0);
		VISWrite(CSCHDVI_VIS_StartMeasurement, 0x1, 0x0);
	}
	
    uwait(5 * (1 << avgcnt));
    checkBusy(BUSY_VIS);

    lval = VISRead(CSCHDVI_VIS_MeasuredValueLow);
    
    checkBusy(BUSY_VIS);
    
    hval = VISRead(CSCHDVI_VIS_MeasuredValueHigh);

    rval = (lval | (hval << 16)) >> 2;      // create 18 bits first
    
    hval = VISRead(CSCHDVI_VIS_Measurement_Config) & 0x7;
    
    rvalue = ADC_hex2double(rval, 1 << hval);
    
    if(!HWREV_3_OR_NEWER)
    {
        if((m_ActiveChannels.size() > 0) && ((m_ActiveChannels[0]%2) == 0))
            rvalue *= -1;
    }
    
    if(restore_sel)
    {
        // restore the full signal group
        select(grpID);
    }
        
    return true;
}

bool CSCHDVICardImpl::doIM(const csc::UINT32 grpID, csc::UINT32 avgcnt, double irange, double &rvalue)
{
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
    
    if(!m_TesterOnline)
    {
        rvalue = 0;
        return true;
    }
    
    signed int lval,hval, rval;
    csc::UINT32 gangmaster, nrchans;
    std::map<csc::UINT,csc::UINT>::iterator itergang;
    double tmpval;
    csc::UINT32 multiplier;

    checkBusy(BUSY_VIS);
    
    multiplier = 1 << (VISRead(CSCHDVI_VIS_Measurement_Config) & 0x7);

    VISWrite(CSCHDVI_VIS_Measurement_Config, 0x100 | (avgcnt << 4), 0x01F0);
    VISWrite(CSCHDVI_VIS_StartMeasurement, 0x1, 0x0);

    uwait(5 * (1 << avgcnt));
    checkBusy(BUSY_VIS);

    if(m_ActiveChannels.size() == 0)
    {
        CSCErrorHDVI_NoActiveChannels e("");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);
    }    
	
    itergang = m_GroupInfo[grpID].m_GangingAdmin.find(m_ActiveChannels[0]);
    if(itergang != m_GroupInfo[grpID].m_GangingAdmin.end())                    // first channel is a ganged channel
    {
        storeSelection();
        
        gangmaster = itergang->first;
        nrchans = itergang->second;

        selectChannel(gangmaster);
        checkBusy(BUSY_VIS);
		
	    lval = readReg(CSCHDVI_VIS_MeasuredValueLow);
        hval = readReg(CSCHDVI_VIS_MeasuredValueHigh);     
        rval = (lval | (hval << 16)) >> 2; // create 18 bits first

        rvalue = ADC_hex2double(rval, multiplier);

        if(!HWREV_3_OR_NEWER)
            if(gangmaster%2 == 0)
                rvalue *= -1;
        
        //cout << "MI gang master: " << rvalue << "V" << endl;
        
		if(true == m_GroupInfo[grpID].m_IsGanged)
		{
			for(csc::UINT32 slave = gangmaster + 1; slave < (gangmaster + nrchans); ++slave)
			{
				selectChannel(slave);
				checkBusy(BUSY_VIS);
				
				lval = readReg(CSCHDVI_VIS_MeasuredValueLow);
				hval = readReg(CSCHDVI_VIS_MeasuredValueHigh);     
				rval = (lval | (hval << 16)) >> 2; // create 18 bits first
				tmpval = ADC_hex2double(rval, multiplier);
				
				if(!HWREV_3_OR_NEWER)
					if(slave%2 == 0)
						tmpval *= -1;

				rvalue += tmpval;
				//cout << "MI gang slave: " << tmpval << "V -> Sum: " << rvalue << "V" << endl;    
			}
		}
        
        restoreSelection();
        cout.flush();
    }
    else
    {
        checkBusy(BUSY_VIS);
        lval = readReg(CSCHDVI_VIS_MeasuredValueLow);
        hval = readReg(CSCHDVI_VIS_MeasuredValueHigh);  
        
        rval = (lval | (hval << 16)) >> 2; // create 18 bits first
        rvalue = ADC_hex2double(rval, multiplier);
        
        if(!HWREV_3_OR_NEWER)
            if((m_ActiveChannels.size() > 0) && ((m_ActiveChannels[0]%2) == 0))
                rvalue *= -1;
    }
    if(irange >= VIS_IRANGE_256mA)
        rvalue *= 0.512;
    else
        rvalue *= irange;
    
    return true;
}

bool CSCHDVICardImpl::startVM(const csc::UINT32 grpID, csc::UINT32 avgcnt)
{
    CHECK_FOR_GANGSHARE(grpID);
    
    if(!m_TesterOnline)
    {
        return true;
    }

    if(m_GroupInfo[grpID].m_GangingAdmin.size() != 0)
    {
        // Select the gang master group
        select(m_GroupInfo[grpID].m_GangingMasterGroup);
        checkBusy(BUSY_VIS);

        VISWrite(CSCHDVI_VIS_Measurement_Config, 0x100 | (avgcnt << 4), 0x01F0);
        VISWrite(CSCHDVI_VIS_StartMeasurement, 0x1, 0x0);

        // restore the full signal group
        select(grpID);
    }
    else
    {
        select(grpID);
        checkBusy(BUSY_VIS);
        VISWrite(CSCHDVI_VIS_Measurement_Config, 0x100 | (avgcnt << 4), 0x01F0);
        VISWrite(CSCHDVI_VIS_StartMeasurement, 0x1, 0x0);
    }
    
    return true;
}

bool CSCHDVICardImpl::readVM(const csc::UINT32 grpID, csc::UINT32 avgcnt, double &rvalue)
{	
    select(grpID);
    
    if(!m_TesterOnline)
    {
        rvalue = 0;
        return true;
    }
   
    signed int lval,hval, rval;

    checkBusy(BUSY_VIS);
    
    uwait(5 * (1 << avgcnt));
    checkBusy(BUSY_VIS);

    lval = VISRead(CSCHDVI_VIS_MeasuredValueLow);
    
    checkBusy(BUSY_VIS);
    
    hval = VISRead(CSCHDVI_VIS_MeasuredValueHigh);

    rval = (lval | (hval << 16)) >> 2;      // create 18 bits first
    
    hval = VISRead(CSCHDVI_VIS_Measurement_Config) & 0x7;
    
    rvalue = ADC_hex2double(rval, 1 << hval);
    
    if(!HWREV_3_OR_NEWER)
    {
        if((m_ActiveChannels.size() > 0) && ((m_ActiveChannels[0]%2) == 0))
            rvalue *= -1;
    }
    
    return true;
}

bool CSCHDVICardImpl::startIM(const csc::UINT32 grpID, csc::UINT32 avgcnt)
{	
    select(grpID);
    CHECK_FOR_GANGSHARE(grpID);
    
    if(!m_TesterOnline)
    {
        return true;
    }
    checkBusy(BUSY_VIS);
    VISWrite(CSCHDVI_VIS_Measurement_Config, 0x100 | (avgcnt << 4), 0x01F0);
    VISWrite(CSCHDVI_VIS_StartMeasurement, 0x1, 0x0);
    return true;
}

bool CSCHDVICardImpl::readIM(const csc::UINT32 grpID, csc::UINT32 avgcnt, double irange, double &rvalue)
{
    select(grpID);
    
    if(!m_TesterOnline)
    {
        rvalue = 0;
        return true;
    }
    
    signed int lval,hval, rval;
    csc::UINT32 gangmaster, nrchans;
    std::map<csc::UINT,csc::UINT>::iterator itergang;
    double tmpval;
    csc::UINT32 multiplier;

    checkBusy(BUSY_VIS);
    
    multiplier = 1 << (VISRead(CSCHDVI_VIS_Measurement_Config) & 0x7);

    uwait(5 * (1 << avgcnt));
    checkBusy(BUSY_VIS);

    if(m_ActiveChannels.size() == 0)
    {
        CSCErrorHDVI_NoActiveChannels e("");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);
    }    
    
    itergang = m_GroupInfo[grpID].m_GangingAdmin.find(m_ActiveChannels[0]);
    if(itergang != m_GroupInfo[grpID].m_GangingAdmin.end())                    // first channel is a ganged channel
    {
        storeSelection();
        
        gangmaster = itergang->first;
        nrchans = itergang->second;

        selectChannel(gangmaster);
        checkBusy(BUSY_VIS);

        lval = readReg(CSCHDVI_VIS_MeasuredValueLow);
        hval = readReg(CSCHDVI_VIS_MeasuredValueHigh);     
        rval = (lval | (hval << 16)) >> 2; // create 18 bits first

        rvalue = ADC_hex2double(rval, multiplier);

        if(!HWREV_3_OR_NEWER)
            if(gangmaster%2 == 0)
                rvalue *= -1;
        
        //cout << "MI gang master: " << rvalue << "V" << endl;
        
        if(true == m_GroupInfo[grpID].m_IsGanged)
        {
            for(csc::UINT32 slave = gangmaster + 1; slave < (gangmaster + nrchans); ++slave)
            {
                selectChannel(slave);
                checkBusy(BUSY_VIS);
				
                lval = readReg(CSCHDVI_VIS_MeasuredValueLow);
                hval = readReg(CSCHDVI_VIS_MeasuredValueHigh);     
                rval = (lval | (hval << 16)) >> 2; // create 18 bits first
                tmpval = ADC_hex2double(rval, multiplier);

                if(!HWREV_3_OR_NEWER)
                    if(slave%2 == 0)
                        tmpval *= -1;

                rvalue += tmpval;
                //cout << "MI gang slave: " << tmpval << "V -> Sum: " << rvalue << "V" << endl;    
            }
        }
        
        restoreSelection();
        //cout.flush();
    }
    else
    {
	checkBusy(BUSY_VIS);
        lval = readReg(CSCHDVI_VIS_MeasuredValueLow);
        hval = readReg(CSCHDVI_VIS_MeasuredValueHigh);  

        rval = (lval | (hval << 16)) >> 2; // create 18 bits first
        rvalue = ADC_hex2double(rval, multiplier);
        
        if(!HWREV_3_OR_NEWER)
            if((m_ActiveChannels.size() > 0) && ((m_ActiveChannels[0]%2) == 0))
                rvalue *= -1;
    }
    
    if(irange >= VIS_IRANGE_256mA)
        rvalue *= 0.512;
    else
        rvalue *= irange;
    
    return true;
}

bool CSCHDVICardImpl::getRawADC(const csc::UINT32 grpID, csc::UINT32 multiplier, bool useCalbus, bool differential, csc::UINT32 avgcnt, double &rvalue)
{
    select(grpID);
    signed int lval,hval, rval;
    
/* Old style  */   
/*    csc::UINT32 hexval = VISRead(CSCHDVI_VIS_TestCommand);     //read test control
    csc::UINT32 oldtc  = hexval & 0xFFFF;   // save test command

    hexval &= (~0x7);       // mask out 2 lowest bits
    hexval &= 0xFFFF;
    
    multiplier = (multiplier > 0x3) ? 0x3 : multiplier;
    hexval |=  multiplier;
    
    hexval &= ~(0x0030);
    
    if(!useCalbus && !differential)
    {
        hexval |= 0x0010;
    }
    
    if(differential)
    {
        hexval |= 0x0020;
    }
    
    VISWrite(CSCHDVI_VIS_TestCommand, hexval, 0xFFFF);             // write the test control again with the new multiplier  

    checkBusy(BUSY_VIS);
    
//    VISWrite(CSCHDVI_VIS_StartMeasurement, 0x1 | (avgcnt << 4), 0xFFFF);
    VISWrite(CSCHDVI_VIS_StartMeasurement, 0x1, 0xFFFF);
    
    checkBusy(BUSY_VIS);
    
    VISWrite(CSCHDVI_VIS_TestCommand, oldtc, 0xFFFF); //put the test command back
*/

/* New style  */   
    csc::UINT32 hexval = VISRead(CSCHDVI_VIS_Measurement_Config);
    csc::UINT32 oldmult  = hexval; // & 0x3007;   // save multiplier and connection mode

    hexval = 0;
    
    multiplier = (multiplier > 0x3) ? 0x3 : multiplier;
    hexval |= multiplier;
    hexval |= 0x8;  // WE multiplier
    
    if(!useCalbus && !differential)
    {
        hexval |= 0x1000;
    }
    
    if(differential)
    {
        hexval |= 0x2000;
    }
    hexval |= 0x4000;   // WE Connection mode

	// add the average count
	hexval |= (avgcnt << 4);
	hexval |= 0x0100;
    
    VISWrite(CSCHDVI_VIS_Measurement_Config, hexval, 0xFFFF);             // write the test control again with the new multiplier  

    checkBusy(BUSY_VIS);
    
    // Some ADC's on some HDVI boards are slow to trigger measurements and
    // fail intermittently in many loops. We don't want to have a constant wait
    // to slow down the fast ADC's. This fix is optimized for fast ADC's but 
    // also works for slow ADC's
    int const expectCaptureCount(VISRead(CSCHDVI_VIS_MeasBufPointer) + 1);
    int captureCount(0);
    for (int idx(0); idx < 10 && captureCount < expectCaptureCount; ++idx) { // up to 10 tries before giving up
      VISWrite(CSCHDVI_VIS_StartMeasurement, 0x1, 0x0); // start measurement
      checkBusy(BUSY_VIS);
      // wait 0 usec for the first loop since most of measurements don't need a delay.
      // the delay increases in the next loop based on the idx
      // max channels per ADC = 8
      // base delay = 55 usec
      // delay per sample = 6 usec
      MicroSecDelay::wait(idx * (55 + 6 * avgcnt)); // single channel
      captureCount = VISRead(CSCHDVI_VIS_MeasBufPointer);
    }
    if (captureCount <= 0) {
      CSCErrorHardwareFailureException e("CSCHDVICardImpl::getRawADC()");
      e.setFormattedMessage(e.getFormat(), "trigger measurement and capture count is less than 1");
      THROW_FORMAT(e);
    } 
    
    VISWrite(CSCHDVI_VIS_Measurement_Config, oldmult | 0x4508, 0xFFFF);               // restore old multiplier and connection mode
/**/

    lval = readReg(CSCHDVI_VIS_MeasuredValueLow);
    hval = readReg(CSCHDVI_VIS_MeasuredValueHigh);    

    rval = (lval | (hval << 16)) >> 2;      // create 18 bits first
    rvalue = ADC_hex2double(rval, (1 << multiplier));
    
    if(!HWREV_3_OR_NEWER)
    {
        if((m_ActiveChannels.size() > 0) && ((m_ActiveChannels[0]%2) == 0))
            rvalue *= -1;
    }
    
    return true;
}

bool CSCHDVICardImpl::connectDiffMeasPair(const csc::UINT32 grpID, const csc::UINT32 pairedGrpID)
{
    CHECK_FOR_GANGSHARE(grpID);

    std::vector<csc::UINT32> grpA = getActiveChannels2(grpID);
    std::vector<csc::UINT32> grpB = getActiveChannels2(pairedGrpID);

    csc::UINT32 theOtherChannel;

    if(grpA.size() != grpB.size())
    {
        std::stringstream errchans{};
        for (auto &itm : grpA) errchans << itm << " ";
        errchans << "and";
        for (auto &itm : grpB) errchans << " " << itm;

        CSCErrorHDVI_DiffConnect_InvalidNrChannels e("");
        e.setFormattedMessage(e.getFormat(), errchans.str().c_str());
        THROW_FORMAT(e);
    }

    // search for each channel in grpA the diff channel in grpB
    for (auto &itmA : grpA)
    {
        theOtherChannel = (itmA % 2 == 0) ? (itmA + 1) : (itmA - 1);

        if (std::find(grpB.begin(), grpB.end(), theOtherChannel) == grpB.end())
        {
            std::stringstream errchans{};
            for (auto &itm : grpA) errchans << itm << " ";
            errchans << "and";
            for (auto &itm : grpB) errchans << " " << itm;

            CSCErrorHDVI_DiffConnect_IllegalChannels e("");
            e.setFormattedMessage(e.getFormat(), errchans.str().c_str());
            THROW_FORMAT(e);
        }
    }

    // if we arrive here, all pairs have been found
    // update the both groups
    select(pairedGrpID);
    CSC::DMD::CSCHDVIMode mode;
	getGroupMode(pairedGrpID, mode);
	if(mode != CSC::DMD::HDVI_VIS)
	{
        CSCErrorHDVI_DiffConnect_IllegalChannels e("");
        e.setFormattedMessage(e.getFormat(), " -> Paired up signal is not in VIS mode, use select to set the paired up signal in HDVI_VIS mode");
        THROW_FORMAT(e);
	}
    VISWrite(CSCHDVI_VIS_Measurement_Config, 0x6000, 0x7000);
	VISWrite(CSCHDVI_SW_DIFFPAIR, grpID, 0xFFFF);

	select(grpID);
    VISWrite(CSCHDVI_VIS_Measurement_Config, 0x6000, 0x7000);
	VISWrite(CSCHDVI_SW_DIFFPAIR, pairedGrpID, 0xFFFF);

    return true;
}

bool CSCHDVICardImpl::disconnectDiffMeasPair(const csc::UINT32 grpID)
{
	select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
	
	// differential administration fix
	csc::UINT32 pairedGrpID = VISRead(CSCHDVI_SW_DIFFPAIR);
	
    if((pairedGrpID != 0xFFFF) && (pairedGrpID >=0) && (pairedGrpID <= IC_SG_GRP_MAX))
    {
		VISWrite(CSCHDVI_VIS_Measurement_Config, 0x5000, 0x7000);
		VISWrite(CSCHDVI_SW_DIFFPAIR, 0xFFFF, 0xFFFF);

        select(pairedGrpID);
        VISWrite(CSCHDVI_VIS_Measurement_Config, 0x5000, 0x7000);
		VISWrite(CSCHDVI_SW_DIFFPAIR, 0xFFFF, 0xFFFF);
    }
	
    return true;
}

bool CSCHDVICardImpl::getDiffMeasPair(const csc::UINT32 grpID, csc::UINT32& pairedGrpID)
{
	select(grpID);
	pairedGrpID = VISRead(CSCHDVI_SW_DIFFPAIR);
    if(pairedGrpID == 0xFFFF)
        pairedGrpID = 0xFFFFFFFF;
    return true;
}

bool CSCHDVICardImpl::getAvailableIRanges(const csc::UINT32 grpID, std::vector<double>& availableIRanges)
{
    availableIRanges.clear();
    if(isVISChannel(grpID))
    {
        availableIRanges.push_back(VIS_IRANGE_15uA);
        availableIRanges.push_back(VIS_IRANGE_125uA);
        availableIRanges.push_back(VIS_IRANGE_1mA);
        availableIRanges.push_back(VIS_IRANGE_8mA);
        availableIRanges.push_back(VIS_IRANGE_128mA);
        availableIRanges.push_back(VIS_IRANGE_256mA);
        return true;
    }

    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getAvailableVRanges(const csc::UINT32 grpID, std::vector<double>& availableVRanges)
{
    availableVRanges.clear();
    if(isVISChannel(grpID))
    {
        availableVRanges.push_back(VIS_VRANGE_1V8);
        availableVRanges.push_back(VIS_VRANGE_3V6);
        availableVRanges.push_back(VIS_VRANGE_7V);
        return true;
    }
    if(isPASChannel(grpID))
    {
        availableVRanges.push_back(PAS_VRANGE_3V);
        availableVRanges.push_back(PAS_VRANGE_6V);
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS or HDVI_PAS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::setVClampRange(const csc::UINT32 grpID, const double range)
{
    double vrange = abs(range);
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
    csc::UINT32 rangebits = 0;
    
    if(isVISChannel(grpID))
    {
        if(vrange > VIS_VRANGE_7V)
        {
            CSCErrorServicesInvalidVRngException e("");
            e.setFormattedMessage(e.getFormat(), range);
            THROW_FORMAT(e);
        }
        
        if(vrange <= VIS_VRANGE_3V6)
            { rangebits = 1; vrange = VIS_VRANGE_3V6; }
        else
            { rangebits = 2; vrange = VIS_VRANGE_7V; }

        VISWrite(CSCHDVI_VIS_VoltageClamps, 0x8 | rangebits, 0x000F);
        
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getVClampRange(const csc::UINT32 grpID, double& range)
{
    csc::UINT32 regval;
    select(grpID);
    checkBusy(grpID);
    
    if(isVISChannel(grpID))
    {
        regval = VISRead(CSCHDVI_VIS_VoltageClamps) & 0x7;
        
        switch(regval)
        { 
            case 1:
                range = VIS_VRANGE_3V6;
                break;
            case 2:
                range = VIS_VRANGE_7V;
                break;
            default:
                CSCErrorServicesHardwareIOException e("");
                e.setFormattedMessage(e.getFormat(), "Unknown voltage range");
                THROW_FORMAT(e);
        }
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::setVClampHi(const csc::UINT32 grpID, const double voltage, const double range)
{
    double vrange = abs(range);
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
    if(isVISChannel(grpID))
    {
        setVClampRange(grpID, vrange);
        getVClampRange(grpID, vrange);
      
        if(voltage > vrange)
        {
            CSCErrorServicesVOutOfRngException e("");
            e.setFormattedMessage(e.getFormat(), voltage, -vrange, vrange);
            THROW_FORMAT(e);
        }
        
        VISWrite(CSCHDVI_VIS_VCLSource, VIS_double2hexV(voltage, vrange), 0xFFFF);
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::setVClampLo(const csc::UINT32 grpID, const double voltage, const double range)
{
    double vrange = abs(range);
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
    if(isVISChannel(grpID))
    {
        setVClampRange(grpID, vrange);
        getVClampRange(grpID, vrange);
        
        if(voltage > vrange)
        {
            CSCErrorServicesVOutOfRngException e("");
            e.setFormattedMessage(e.getFormat(), voltage, -vrange, vrange);
            THROW_FORMAT(e);
        }
        
        VISWrite(CSCHDVI_VIS_VCLSink, VIS_double2hexV(voltage, vrange), 0xFFFF);
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getVClampHi(const csc::UINT32 grpID, double& value)
{
    csc::UINT32 hexval;
    double vrange;
    select(grpID);
    checkBusy(grpID);
    if(isVISChannel(grpID))
    {
        getVClampRange(grpID, vrange);
        
        hexval = VISRead(CSCHDVI_VIS_VCLSource);
            
        value = VIS_hex2doubleV(hexval, vrange);
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getVClampLo(const csc::UINT32 grpID, double& value)
{
    csc::UINT32 hexval;
    double vrange;
    select(grpID);
    checkBusy(grpID);
    if(isVISChannel(grpID))
    {
        getVClampRange(grpID, vrange);
        
        hexval = VISRead(CSCHDVI_VIS_VCLSink);
            
        value = VIS_hex2doubleV(hexval, vrange);
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::setIClampSrc(const csc::UINT32 grpID, const double current, const double range)
{
    double irange = abs(range);
    csc::UINT32 newValHex;
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
    if(isVISChannel(grpID))
    {
        if(range > VIS_IRANGE_1024mA)
        {
            CSCErrorServicesInvalidIRngException e("");
            e.setFormattedMessage(e.getFormat(), range);
            THROW_FORMAT(e);
        }
        
        if((current < 0) || (current > DEFAULT_SYS_ICLAMP_VALUE_SRC))
        {
            CSCErrorServicesIOutOfRngException e("");
            e.setFormattedMessage(e.getFormat(), DEFAULT_SYS_ICLAMP_VALUE_SRC);
            THROW_FORMAT(e);
        }
        
        irange = VIS_IRANGE_1024mA;
        newValHex = (csc::UINT32)(((current / irange) * 65535) + 0.5);
        
        CSC::DMD::CSCForceMode mode;
		getForceMode(grpID, mode);

		if((mode == CSC::DMD::VFVM) || (mode == CSC::DMD::VFIM))
    	{
			double src, sink;
	        getIClampSink(grpID,sink);
        src = (((double)newValHex) / 65535) * VIS_IRANGE_1024mA;
			updatePowerConsumption(POWER_FV, POWER_FV, fmax(src,sink));
		}
       
        VISWrite(CSCHDVI_VIS_ICLSource, newValHex, 0xFFFF);

        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::setIClampSink(const csc::UINT32 grpID, const double current, const double range)
{
    double irange = abs(range);
    csc::UINT32 newValHex;
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
    if(isVISChannel(grpID))
    {
        if(range > VIS_IRANGE_1024mA)
        {
            CSCErrorServicesInvalidIRngException e("");
            e.setFormattedMessage(e.getFormat(), range);
            THROW_FORMAT(e);
        }
        
        if((current < 0) || (current > DEFAULT_SYS_ICLAMP_VALUE_SINK))
        {
            CSCErrorServicesIOutOfRngException e("");
            e.setFormattedMessage(e.getFormat(), current, DEFAULT_SYS_ICLAMP_VALUE_SINK);
            THROW_FORMAT(e);
        }
        
        irange = VIS_IRANGE_1024mA;
        newValHex = (csc::UINT32)(((current / irange) * 65535) + 0.5);
        
		CSC::DMD::CSCForceMode mode;
		getForceMode(grpID, mode);

		if((mode == CSC::DMD::VFVM) || (mode == CSC::DMD::VFIM))
    	{
			double src, sink;
	        getIClampSrc(grpID,src);
        sink = (((double)newValHex) / 65535) * VIS_IRANGE_1024mA;
			updatePowerConsumption(POWER_FV, POWER_FV, fmax(src,sink));
		}
        
        VISWrite(CSCHDVI_VIS_ICLSink, newValHex, 0xFFFF);
        
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getIClampSrc(const csc::UINT32 grpID, double& value)
{
    csc::UINT32 hexval;
    select(grpID);
    checkBusy(grpID);
    if(isVISChannel(grpID))
    {
        hexval = VISRead(CSCHDVI_VIS_ICLSource);
        value = (((double)hexval) / 65535) * VIS_IRANGE_1024mA;
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getIClampSink(const csc::UINT32 grpID, double& value)
{
    csc::UINT32 hexval;
    select(grpID);
    checkBusy(grpID);
    if(isVISChannel(grpID))
    {
        hexval = VISRead(CSCHDVI_VIS_ICLSink);
        value = (((double)hexval) / 65535) * VIS_IRANGE_1024mA;
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::setLoopMode(const csc::UINT32 grpID, const bool loopEnable)
{
    std::vector<csc::UINT32>::iterator itChan;
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
    if(isVISChannel(grpID))
    {
        if((!m_disableVISSelectProtection) && (VISRead(CSCHDVI_SW_VISSELECT) == CSC::DMD::HDVI_VIS_MEMORY))
        {
            CSCErrorHDVI_VISSelect e("");
            e.setFormattedMessage(e.getFormat(), "HDVI_VIS_MEMORY");
            THROW_FORMAT(e);
        }

        csc::UINT32 eventctrl = 0;
        if(loopEnable == true)
		{
            eventctrl = 0x4000;
            for(itChan = m_ActiveChannels.begin(); itChan != m_ActiveChannels.end(); ++itChan)
            {
			    m_ChannelInfo[*itChan].m_VISEvents |= 0x4000;
			}
		}
        else
		{
			for(itChan = m_ActiveChannels.begin(); itChan != m_ActiveChannels.end(); ++itChan)
            {
			    m_ChannelInfo[*itChan].m_VISEvents &= ~0x4000;
			}
		}

        VISWrite(CSCHDVI_VIS_Events, eventctrl | 0x8000, 0xC000);
        checkBusy(BUSY_ALL);
        
        return true;
    }

    if(isPASChannel(grpID))
    {
        if(m_PASMode == CSC::DMD::HDVI_PAS_MEMORY)
        {
            CSCErrorHDVI_PASSelect e("");
            e.setFormattedMessage(e.getFormat(), "HDVI_PAS_MEMORY");
            THROW_FORMAT(e);
        }
        
        if(loopEnable == true)
            PASWrite(CSCHDVI_PAS_LoopMode, 0x1);
        else
            PASWrite(CSCHDVI_PAS_LoopMode, 0x0);
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS or HDVI_PAS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getLoopMode(const csc::UINT32 grpID, bool& mode)
{
    csc::UINT32 hexval;
    select(grpID);
    checkBusy(grpID);
    if(isVISChannel(grpID))
    {
        hexval = VISRead(CSCHDVI_VIS_Events);
            
        mode = ((hexval & 0x4000) > 0) ? true : false;
        return true;   
    }
    
    if(isPASChannel(grpID))
    {
        csc::UINT32 regval = PASRead(CSCHDVI_PAS_LoopMode) & 0x1;
        if(regval == 1)
            mode = true;
        else
            mode = false;
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS or HDVI_PAS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::loadWaveform(
    const csc::UINT32 grpID,
    const std::string& waveformName,
                    const std::vector<double>& samples)
{
    CSC::DMD::CSCForceMode fmode;
    double range;
	std::vector<csc::UINT32>::iterator itChan;

	signed int gangtogo;
	signed int gangnr;

	select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
	csc::UINT32 wfSize = samples.size();

    if(isVISChannel(grpID))
    {
        m_modesByLoadedWfName[waveformName] = CSC::DMD::HDVI_VIS;
        
        if((!m_disableVISSelectProtection) && (VISRead(CSCHDVI_SW_VISSELECT) == CSC::DMD::HDVI_VIS_MEMORY))
        {
            CSCErrorHDVI_VISSelect e("");
            e.setFormattedMessage(e.getFormat(), "HDVI_VIS_MEMORY");
            THROW_FORMAT(e);
        }

        if(wfSize > VIS_WAVEFORM_SIZE)
        {
            CSCErrorHDVI_InvalidWaveformSize e("");
            e.setFormattedMessage(e.getFormat(), wfSize, VIS_WAVEFORM_SIZE);
            THROW_FORMAT(e);
        }
		getForceMode(grpID, fmode);
		if((fmode == CSC::DMD::VFVM) || (fmode == CSC::DMD::VFIM))
		{
			getFVRange(grpID, range);
		}
		else
		{
			getIRange(grpID, range);
		}

		//check values in the waveform
		for(csc::UINT32 j = 0; j < samples.size(); ++j)
		{
                    if(fabs(samples[j]) > range)
                    {
                        CSCErrorHDVI_InvalidWFSampleOutOfRng e("");
                        e.setFormattedMessage(e.getFormat(), j, samples[j], range);
                        THROW_FORMAT(e);
                    }
		}

		gangtogo = 0;
		gangnr = 1;

        for(itChan = m_ActiveChannels.begin(); itChan != m_ActiveChannels.end(); ++itChan)
        {
            wfmemManagement::wfMemBlock* addedBlock;
            addedBlock = m_ChannelInfo[*itChan].m_WaveformMemManager->findBlock(waveformName);
            if(addedBlock != NULL)
            {
                CSCErrorHDVI_WaveformExists e("");
                e.setFormattedMessage(e.getFormat(), waveformName.c_str());
                THROW_FORMAT(e);
            }

            addedBlock = m_ChannelInfo[*itChan].m_WaveformMemManager->addBlock(wfSize, waveformName);

			if((fmode != CSC::DMD::VFIM) && (fmode != CSC::DMD::VFVM) && (0 == gangtogo))
			{
				std::map<csc::UINT,csc::UINT>::iterator itergang = m_GroupInfo[grpID].m_GangingAdmin.find(*itChan);
				if(itergang != m_GroupInfo[grpID].m_GangingAdmin.end()) // a ganged channel
				{	// we can maintain a counter with howmany channels following the 
					// current channel are ganged since channel numbers are in sequence
					// gangnr contains the nr of ganged channels
					// gangtogo is how many channels from the current channels are ganged, decremented with each channel done
					gangnr = gangtogo = itergang->second;
				}
				else
				{
					gangnr = 1;
				}
			}
			
            if(addedBlock != NULL)
            {
		        csc::UINT32 startAddr = addedBlock->m_startAddr;
                csc::UINT32 data[wfSize];
                csc::UINT32 baseAddr;

				//checkBusy(BUSY_ALL);

                if((*itChan) > 63)
                {
                    writeReg(CSCHDVI_IC_MemoryBankSelect, 0x0083);
                    baseAddr = CSCHDVI_IC_GROUP_Data + (1 << 17) | (((*itChan) & 0x7) << 14) + (startAddr * 0x4);
                }
                else
                {
                    writeReg(CSCHDVI_IC_MemoryBankSelect, 0x0084 + ((*itChan)/16));
                    baseAddr = CSCHDVI_IC_GROUP_Data | (((*itChan) & 0xF) << 14) + (startAddr * 0x4);
                }

                // convert double to hexvalues. store it in a array
                for(csc::UINT32 j = 0; j < wfSize; ++j)
                {
                    if((fmode == CSC::DMD::VFVM) || (fmode == CSC::DMD::VFIM))
					{
                        data[j] = VIS_double2hexV(samples[j], range);
					}
                    else
					{
						data[j] = VIS_double2hexI(samples[j] / gangnr, range);
					}
                }
                //checkBusy(BUSY_ALL);
                burstWrite(baseAddr, samples.size(), &data[0]);
            }
            else
            {
                CSCErrorHDVI_WaveformMemoryExausted e("");
                e.setFormattedMessage(e.getFormat(), waveformName.c_str());
                THROW_FORMAT(e);
            }
			
			if(gangtogo > 0)
			{
				--gangtogo;
            }
            checkBusy(BUSY_ALL);
        }
        return true;
    }
    
    if(isPASChannel(grpID))
    {
        m_modesByLoadedWfName[waveformName] = CSC::DMD::HDVI_PAS;
        if(m_PASMode == CSC::DMD::HDVI_PAS_MEMORY)
        {
            CSCErrorHDVI_PASSelect e("");
            e.setFormattedMessage(e.getFormat(), "HDVI_PAS_MEMORY");
            THROW_FORMAT(e);
        }

        if(wfSize > PAS_WAVEFORM_SIZE)
        {
            CSCErrorHDVI_InvalidWaveformSize e("");
            e.setFormattedMessage(e.getFormat(), wfSize, PAS_WAVEFORM_SIZE);
            THROW_FORMAT(e);
        }
        
        csc::UINT32 startAddr = 0;
        wfmemManagement::wfMemBlock* addedBlock = NULL;

        //if need to load on both PAS instruments, make sure the data starts at the same address
        if(m_GroupInfo[grpID].m_UsesEvenChans && m_GroupInfo[grpID].m_UsesOddChans)
        {
            csc::UINT08 index = 0;
            wfmemManagement::wfMemBlock* tmp[2];
            tmp[0] = NULL;
            tmp[1] = NULL;

            // check if either one already contains a waveform with the same name
            addedBlock = m_PASWaveformMemManager[0]->findBlock(waveformName);
			if(addedBlock != NULL)
			{
			    CSCErrorHDVI_WaveformExists e("");
				e.setFormattedMessage(e.getFormat(), waveformName.c_str());
                THROW_FORMAT(e);
			}
            addedBlock = m_PASWaveformMemManager[1]->findBlock(waveformName);
			if(addedBlock != NULL)
			{
			    CSCErrorHDVI_WaveformExists e("");
				e.setFormattedMessage(e.getFormat(), waveformName.c_str());
                THROW_FORMAT(e);
			}
			addedBlock = NULL;

            // add a waveform for one pas and check if its at the same place
            // for the other pas. since the location on other pas always has
            // the address <= to the just added one remove the location in 
            // the other pas if not equal. continue switching until either a 
            // location is found where the waveform fits in both PAS 
            // memories or the end of either PAS memory is reached.
            while(addedBlock == NULL)
            {
                tmp[index] = m_PASWaveformMemManager[index]->addBlock(startAddr, wfSize, waveformName);

                //no space left
                if(tmp[index] == NULL || tmp[index]->m_next == NULL)    
                {
                    CSCErrorHDVI_WaveformMemoryExausted e("");
                    e.setFormattedMessage(e.getFormat(), waveformName.c_str());
                    THROW_FORMAT(e);
                }

                // if the other PAS already has a location 
                // only is false for the first loop
                if(tmp[(index + 1) % 2] != NULL)
                {
                    if(tmp[index]->m_startAddr == tmp[(index + 1) % 2]->m_startAddr)
                    {
                        // if the start address are equel a location is found 
                        // and we can stop searching
                        addedBlock = tmp[index];
                    }
                    else
                    {
                        // Locations dont match. Delete the location of the 
                        // other PAs since that location will always 
                        // be < than this location
                        m_PASWaveformMemManager[(index + 1) % 2]->removeBlock(tmp[(index + 1) % 2]);
                    }
                }
                // store the addres for the next loop so the location for the
                // other PAS starts searching for the same location.
                startAddr = tmp[index]->m_startAddr;
                // search the other pas on the next loop with the
                // location of this PAS
                index = (index + 1) % 2;
            }
        }
        else
        {
            if(m_GroupInfo[grpID].m_UsesEvenChans)
            {
            	// fixed typo (0010635)
                addedBlock = m_PASWaveformMemManager[0]->findBlock(waveformName);
                if(addedBlock != NULL)
                {
                    CSCErrorHDVI_WaveformExists e("");
                    e.setFormattedMessage(e.getFormat(), waveformName.c_str());
                    THROW_FORMAT(e);
                }
                addedBlock = m_PASWaveformMemManager[0]->addBlock(wfSize, waveformName);
            }

            if(m_GroupInfo[grpID].m_UsesOddChans)
            {
                addedBlock = m_PASWaveformMemManager[1]->findBlock(waveformName);
                if(addedBlock != NULL)
                {
                    CSCErrorHDVI_WaveformExists e("");
                    e.setFormattedMessage(e.getFormat(), waveformName.c_str());
                    THROW_FORMAT(e);
                }
                addedBlock = m_PASWaveformMemManager[1]->addBlock(wfSize, waveformName);
            }
        }

        if(addedBlock != NULL)
        {
            getFVRange(grpID, range);
            startAddr = addedBlock->m_startAddr;

            //check values in the waveform
			double vmin = 0;
			if(range == PAS_VRANGE_6V)
				vmin = PAS_VRANGE_6V_MIN;
			else
				vmin = PAS_VRANGE_3V_MIN;
				
            for(csc::UINT32 j = 0; j < wfSize; ++j)
            {
                if((samples[j] < vmin) || (samples[j] > range))
                {
                    CSCErrorHDVI_InvalidWFSampleOutOfRng e("");
                    e.setFormattedMessage(e.getFormat(), j, samples[j], range);
                    THROW_FORMAT(e);                            
                }
            }

            PASWrite(CSCHDVI_PAS_StartAddress, startAddr);

            csc::UINT32 valhex;
            for(csc::UINT32 i = 0; i < wfSize; ++i)
            {
                // prevent a fifo overrun
                if((i % 255) == 0)
                    checkBusy(BUSY_FIFO);

                valhex = PAS_double2hexV(samples[i], range);
                PASWrite(CSCHDVI_PAS_ModuleMemory, valhex);
            }
            return true;
        }
        CSCErrorHDVI_WaveformMemoryExausted e("");
        e.setFormattedMessage(e.getFormat(), waveformName.c_str());
        THROW_FORMAT(e);
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS or HDVI_PAS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::loadWaveform(
    const csc::UINT32 grpID,
    const std::string& waveformName,
    const CSC::DMD::CSCForceMode mode,
    const double & forceRange,
    const double & waveformRange,
    const std::vector<double>& samples)
{
	std::vector<csc::UINT32>::iterator itChan;

	signed int gangtogo;
	signed int gangnr;

	select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
	csc::UINT32 wfSize = samples.size();

    if(isVISChannel(grpID))
    {
        m_modesByLoadedWfName[waveformName] = CSC::DMD::HDVI_VIS;
        if((!m_disableVISSelectProtection) && (VISRead(CSCHDVI_SW_VISSELECT) == CSC::DMD::HDVI_VIS_MEMORY))
        {
            CSCErrorHDVI_VISSelect e("");
            e.setFormattedMessage(e.getFormat(), "HDVI_VIS_MEMORY");
            THROW_FORMAT(e);
        }

        if(wfSize > VIS_WAVEFORM_SIZE)
        {
            CSCErrorHDVI_InvalidWaveformSize e("");
            e.setFormattedMessage(e.getFormat(), wfSize, VIS_WAVEFORM_SIZE);
            THROW_FORMAT(e);
        }

        // set the waveform range before loading waveform
        if (mode == CSC::DMD::VFVM || mode == CSC::DMD::VFIM)
		{
          setFVRange(grpID, waveformRange, false);
		}
        else
		{
          setIRange(grpID, waveformRange);
		}

		gangtogo = 0;
		gangnr = 1;

        for(itChan = m_ActiveChannels.begin(); itChan != m_ActiveChannels.end(); ++itChan)
        {
            wfmemManagement::wfMemBlock* addedBlock;
            addedBlock = m_ChannelInfo[*itChan].m_WaveformMemManager->findBlock(waveformName);
            if(addedBlock != NULL)
            {
                // restore back the force range
                if (mode == CSC::DMD::VFVM || mode == CSC::DMD::VFIM)
                  setFVRange(grpID, forceRange, false);
                else
                  setIRange(grpID, forceRange);
                CSCErrorHDVI_WaveformExists e("");
                e.setFormattedMessage(e.getFormat(), waveformName.c_str());
                THROW_FORMAT(e);
            }

            addedBlock = m_ChannelInfo[*itChan].m_WaveformMemManager->addBlock(wfSize, waveformName);

			if((mode != CSC::DMD::VFIM) && (mode != CSC::DMD::VFVM) && (0 == gangtogo))
			{
				std::map<csc::UINT,csc::UINT>::iterator itergang = m_GroupInfo[grpID].m_GangingAdmin.find(*itChan);
				if(itergang != m_GroupInfo[grpID].m_GangingAdmin.end()) // a ganged channel
				{	// we can maintain a counter with howmany channels following the 
					// current channel are ganged since channel numbers are in sequence
					// gangnr contains the nr of ganged channels
					// gangtogo is how many channels from the current channels are ganged, decremented with each channel done
					gangnr = gangtogo = itergang->second;
				}
				else
				{
					gangnr = 1;
				}
			}

            if(addedBlock != NULL)
            {
		        csc::UINT32 startAddr = addedBlock->m_startAddr;
                csc::UINT32 data[wfSize];
                csc::UINT32 baseAddr;

				//checkBusy(BUSY_ALL);

                if((*itChan) > 63)
                {
                    writeReg(CSCHDVI_IC_MemoryBankSelect, 0x0083);
                    baseAddr = CSCHDVI_IC_GROUP_Data + (1 << 17) | (((*itChan) & 0x7) << 14) + (startAddr * 0x4);
                }
                else
                {
                    writeReg(CSCHDVI_IC_MemoryBankSelect, 0x0084 + ((*itChan)/16));
                    baseAddr = CSCHDVI_IC_GROUP_Data | (((*itChan) & 0xF) << 14) + (startAddr * 0x4);
                }

                // convert double to hexvalues. store it in a array
                for(csc::UINT32 j = 0; j < wfSize; ++j)
                {
                    if((mode == CSC::DMD::VFVM) || (mode == CSC::DMD::VFIM))
                        data[j] = VIS_double2hexV(samples[j], waveformRange);
                    else
                        data[j] = VIS_double2hexI(samples[j] / gangnr, waveformRange);
                }
                //checkBusy(BUSY_ALL);
                burstWrite(baseAddr, samples.size(), &data[0]);
            }
            else
            {
                // restore back the force range
                if (mode == CSC::DMD::VFVM || mode == CSC::DMD::VFIM)
                  setFVRange(grpID, forceRange, false);
                else
                  setIRange(grpID, forceRange);
                CSCErrorHDVI_WaveformMemoryExausted e("");
                e.setFormattedMessage(e.getFormat(), waveformName.c_str());
                THROW_FORMAT(e);
            }
			
			if(gangtogo > 0)
			{
				--gangtogo;
			}
			
            checkBusy(BUSY_ALL);
        }
        // restore back the force range
        if (mode == CSC::DMD::VFVM || mode == CSC::DMD::VFIM)
          setFVRange(grpID, forceRange, false);
        else
          setIRange(grpID, forceRange);

        return true;
    }
    
    if(isPASChannel(grpID))
    {
        m_modesByLoadedWfName[waveformName] = CSC::DMD::HDVI_PAS;
        if(m_PASMode == CSC::DMD::HDVI_PAS_MEMORY)
        {
            CSCErrorHDVI_PASSelect e("");
            e.setFormattedMessage(e.getFormat(), "HDVI_PAS_MEMORY");
            THROW_FORMAT(e);
        }

        if(wfSize > PAS_WAVEFORM_SIZE)
        {
            CSCErrorHDVI_InvalidWaveformSize e("");
            e.setFormattedMessage(e.getFormat(), wfSize, PAS_WAVEFORM_SIZE);
            THROW_FORMAT(e);
        }

        // set waveform range before loading waveform
        setFVRange(grpID, waveformRange, false);
        
        csc::UINT32 startAddr = 0;
        wfmemManagement::wfMemBlock* addedBlock = NULL;

        //if need to load on both PAS instruments, make sure the data starts at the same address
        if(m_GroupInfo[grpID].m_UsesEvenChans && m_GroupInfo[grpID].m_UsesOddChans)
        {
            csc::UINT08 index = 0;
            wfmemManagement::wfMemBlock* tmp[2];
            tmp[0] = NULL;
            tmp[1] = NULL;

            // check if either one already contains a waveform with the same name
            addedBlock = m_PASWaveformMemManager[0]->findBlock(waveformName);
			if(addedBlock != NULL)
			{
                            // restore back the force range
                            setFVRange(grpID, forceRange, false);
			    CSCErrorHDVI_WaveformExists e("");
				e.setFormattedMessage(e.getFormat(), waveformName.c_str());
                THROW_FORMAT(e);
			}
            addedBlock = m_PASWaveformMemManager[1]->findBlock(waveformName);
			if(addedBlock != NULL)
			{
                            // restore back the force range
                            setFVRange(grpID, forceRange, false);
			    CSCErrorHDVI_WaveformExists e("");
				e.setFormattedMessage(e.getFormat(), waveformName.c_str());
                THROW_FORMAT(e);
			}
			addedBlock = NULL;

            // add a waveform for one pas and check if its at the same place
            // for the other pas. since the location on other pas always has
            // the address <= to the just added one remove the location in 
            // the other pas if not equal. continue switching until either a 
            // location is found where the waveform fits in both PAS 
            // memories or the end of either PAS memory is reached.
            while(addedBlock == NULL)
            {
                tmp[index] = m_PASWaveformMemManager[index]->addBlock(startAddr, wfSize, waveformName);

                //no space left
                if(tmp[index] == NULL || tmp[index]->m_next == NULL)    
                {
                    // restore back the force range
                    setFVRange(grpID, forceRange, false);
                    CSCErrorHDVI_WaveformMemoryExausted e("");
                    e.setFormattedMessage(e.getFormat(), waveformName.c_str());
                    THROW_FORMAT(e);
                }

                // if the other PAS already has a location 
                // only is false for the first loop
                if(tmp[(index + 1) % 2] != NULL)
                {
                    if(tmp[index]->m_startAddr == tmp[(index + 1) % 2]->m_startAddr)
                    {
                        // if the start address are equel a location is found 
                        // and we can stop searching
                        addedBlock = tmp[index];
                    }
                    else
                    {
                        // Locations dont match. Delete the location of the 
                        // other PAs since that location will always 
                        // be < than this location
                        m_PASWaveformMemManager[(index + 1) % 2]->removeBlock(tmp[(index + 1) % 2]);
                    }
                }
                // store the addres for the next loop so the location for the
                // other PAS starts searching for the same location.
                startAddr = tmp[index]->m_startAddr;
                // search the other pas on the next loop with the
                // location of this PAS
                index = (index + 1) % 2;
            }
        }
        else
        {
            if(m_GroupInfo[grpID].m_UsesEvenChans)
            {
                addedBlock = m_PASWaveformMemManager[0]->findBlock(waveformName);
                if(addedBlock != NULL)
                {
                    // restore back the force range
                    setFVRange(grpID, forceRange, false);
                    CSCErrorHDVI_WaveformExists e("");
                    e.setFormattedMessage(e.getFormat(), waveformName.c_str());
                    THROW_FORMAT(e);
                }
                addedBlock = m_PASWaveformMemManager[0]->addBlock(wfSize, waveformName);
            }

            if(m_GroupInfo[grpID].m_UsesOddChans)
            {
                addedBlock = m_PASWaveformMemManager[1]->findBlock(waveformName);
                if(addedBlock != NULL)
                {
                    // restore back the force range
                    setFVRange(grpID, forceRange, false);
                    CSCErrorHDVI_WaveformExists e("");
                    e.setFormattedMessage(e.getFormat(), waveformName.c_str());
                    THROW_FORMAT(e);
                }
                addedBlock = m_PASWaveformMemManager[1]->addBlock(wfSize, waveformName);
            }
        }

        if(addedBlock != NULL)
        {
            startAddr = addedBlock->m_startAddr;

            PASWrite(CSCHDVI_PAS_StartAddress, startAddr);

            csc::UINT32 valhex;
            for(csc::UINT32 i = 0; i < wfSize; ++i)
            {
                // prevent a fifo overrun
                if((i % 255) == 0)
                    checkBusy(BUSY_FIFO);

                valhex = PAS_double2hexV(samples[i], waveformRange);
                PASWrite(CSCHDVI_PAS_ModuleMemory, valhex);
            }

            // restore back the force range
            setFVRange(grpID, forceRange, false);

            return true;
        }
        // restore back the force range
        setFVRange(grpID, forceRange, false);
        CSCErrorHDVI_WaveformMemoryExausted e("");
        e.setFormattedMessage(e.getFormat(), waveformName.c_str());
        THROW_FORMAT(e);
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS or HDVI_PAS");
    THROW_FORMAT(e);
}
 
bool CSCHDVICardImpl::unloadWaveform(const csc::UINT32 grpID, const std::string waveformName)
{
    std::vector<csc::UINT32>::iterator itChan;
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
    if(isVISChannel(grpID))
    {
        if((!m_disableVISSelectProtection) && (VISRead(CSCHDVI_SW_VISSELECT) == CSC::DMD::HDVI_VIS_MEMORY))
        {
            CSCErrorHDVI_VISSelect e("");
            e.setFormattedMessage(e.getFormat(), "HDVI_VIS_MEMORY");
            THROW_FORMAT(e);
        }
    }
    
    if(isPASChannel(grpID))
    {
        if(m_PASMode == CSC::DMD::HDVI_PAS_MEMORY)
        {
            CSCErrorHDVI_PASSelect e("");
            e.setFormattedMessage(e.getFormat(), "HDVI_PAS_MEMORY");
            THROW_FORMAT(e);
        }
    }

    //delete the waveform blocks
    auto iteF = m_modesByLoadedWfName.find(waveformName);
    if (iteF != m_modesByLoadedWfName.end()) { 
      switch (iteF->second) {
      case CSC::DMD::HDVI_VIS:
          for(itChan = m_ActiveChannels.begin(); itChan != m_ActiveChannels.end(); ++itChan)
          {
              m_ChannelInfo[*itChan].m_WaveformMemManager->removeBlock(waveformName);
          } 
          return true;
          break;
      case CSC::DMD::HDVI_PAS:
          if(grpID <= IC_SG_GRP_MAX)
          {
              //if the group uses both PAS channels, unload everything
              if(m_GroupInfo[grpID].m_UsesEvenChans)
              {
                   m_PASWaveformMemManager[0]->removeBlock(waveformName);
              }
      
              if(m_GroupInfo[grpID].m_UsesOddChans)
              {
                   m_PASWaveformMemManager[1]->removeBlock(waveformName);
              }
              return true;
          }
          break;
      default:
          break;
      }
      CSCErrorHDVI_IllegalSignalMode e("");
      e.setFormattedMessage(e.getFormat(), "HDVI_VIS or HDVI_PAS");
      THROW_FORMAT(e);
    }
    else
      return true;
}

bool CSCHDVICardImpl::unloadAllWaveforms(const csc::UINT32 grpID)
{
    std::vector<csc::UINT32>::iterator itChan;
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
    if(isVISChannel(grpID))
    {
        if((!m_disableVISSelectProtection) && (VISRead(CSCHDVI_SW_VISSELECT) == CSC::DMD::HDVI_VIS_MEMORY))
        {
            CSCErrorHDVI_VISSelect e("");
            e.setFormattedMessage(e.getFormat(), "HDVI_VIS_MEMORY");
            THROW_FORMAT(e);
        }

        for(itChan = m_ActiveChannels.begin(); itChan != m_ActiveChannels.end(); ++itChan)
        {
            delete m_ChannelInfo[*itChan].m_WaveformMemManager;
            m_ChannelInfo[*itChan].m_WaveformMemManager = new wfmemManagement(CSCHDVI::VIS_WAVEFORM_SIZE);
        }
        return true;
    }
    
    if(isPASChannel(grpID))
    {
        if(m_PASMode == CSC::DMD::HDVI_PAS_MEMORY)
        {
            CSCErrorHDVI_PASSelect e("");
            e.setFormattedMessage(e.getFormat(), "HDVI_PAS_MEMORY");
            THROW_FORMAT(e);
        }

		//if the group uses both PAS channels, unload everything
		if(m_GroupInfo[grpID].m_UsesEvenChans)
		{
			delete m_PASWaveformMemManager[0];
			m_PASWaveformMemManager[0] = new wfmemManagement(CSCHDVI::PAS_WAVEFORM_SIZE);
		}

		if(m_GroupInfo[grpID].m_UsesOddChans)
		{
			delete m_PASWaveformMemManager[1];
			m_PASWaveformMemManager[1] = new wfmemManagement(CSCHDVI::PAS_WAVEFORM_SIZE);
		}
		return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS or HDVI_PAS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getLoadedWaveforms(const csc::UINT32 grpID, std::vector<std::string>& waveformNames, 
                    std::vector<csc::UINT32>& addresses, std::vector<csc::UINT32>& sizes)
{
    csc::UINT32 channel;
    select(grpID);
    
    waveformNames.clear();
    addresses.clear();
    sizes.clear();

    if(isVISChannel(grpID))
    {
        if(m_ActiveChannels.size() > 0)
		{
		    channel = m_ActiveChannels[0];
            m_ChannelInfo[channel].m_WaveformMemManager->getLoadedBlocks(waveformNames, addresses, sizes);
            return true;
		}
    }

    if(isPASChannel(grpID))
    {
	    //if the group uses both PAS channels, all waveforms will be added
		if(m_GroupInfo[grpID].m_UsesEvenChans)
		{
			m_PASWaveformMemManager[0]->getLoadedBlocks(waveformNames, addresses, sizes);
		}

		if(m_GroupInfo[grpID].m_UsesOddChans)
		{
			m_PASWaveformMemManager[1]->getLoadedBlocks(waveformNames, addresses, sizes);
		}
		return true;
    }

    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS or HDVI_PAS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::trigger(const csc::UINT32 grpID, const CSC::DMD::CSCHDVIRunDirection runDirection)
{
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
    std::vector<csc::UINT32>::iterator chaniter;
    csc::UINT32 steptrig;
    signed int mask;
    
    if(isVISChannel(grpID))
    {
        if((!m_disableVISSelectProtection) && (VISRead(CSCHDVI_SW_VISSELECT) == CSC::DMD::HDVI_VIS_REGISTER))
        {
            CSCErrorHDVI_VISSelect e("");
            e.setFormattedMessage(e.getFormat(), "HDVI_VIS_REGISTER");
            THROW_FORMAT(e);
        }

        if(m_ActiveChannels.size() == 0)
        {
            CSCErrorHDVI_NoActiveChannels e("");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);
        }
        
        if(runDirection == CSC::DMD::INCREMENT)
		{
            mask = 0x000F;
		}
        else
		{
            mask = 0x0F00;
		}
        
        chaniter = m_ActiveChannels.begin();
        steptrig = m_ChannelInfo[*chaniter].m_VISEvents & mask;

        for(++chaniter; chaniter != m_ActiveChannels.end(); ++chaniter)
        {
			if(mask != (m_ChannelInfo[*chaniter].m_VISEvents & mask)) // 0xF is no event and is always allowed
			{
            if((m_ChannelInfo[*chaniter].m_VISEvents & mask) != steptrig)
            {
                CSCErrorHDVI_InvalidTriggerEvents e("");
                e.setFormattedMessage(e.getFormat());
                THROW_FORMAT(e);
            }
        }
        }

        // trigger the event for this group
        if(runDirection == CSC::DMD::INCREMENT)
		{
            VISWrite(CSCHDVI_VIS_EventStatus, steptrig, 0xFFFF);
		}
        else
		{
            VISWrite(CSCHDVI_VIS_EventStatus, steptrig >> 8, 0xFFFF);
		}

        checkBusy(BUSY_FIFO);
        
        return true;
    }

    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::trigger(const csc::UINT32 grpID)
{
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);

    if(isPASChannel(grpID))
    {
        if(m_PASMode == CSC::DMD::HDVI_PAS_REGISTER)
        {
            CSCErrorHDVI_PASSelect e("");
            e.setFormattedMessage(e.getFormat(), "HDVI_PAS_REGISTER");
            THROW_FORMAT(e);
        }

		checkBusy(BUSY_PAS);
        if(m_GroupInfo[grpID].m_UsesEvenChans)
        {
            VISWrite(CSCHDVI_VIS_EventStatus, m_PASSettings[0].m_TriggerEvent, 0xFFFF);
        }

        if(m_GroupInfo[grpID].m_UsesOddChans)
        {
            VISWrite(CSCHDVI_VIS_EventStatus, m_PASSettings[1].m_TriggerEvent, 0xFFFF);
        }
		checkBusy(BUSY_PAS);
        return true;
    }

    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_PAS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::setRunParameters(const csc::UINT32 grpID, const std::string& waveformName)
{
	CHECK_FOR_GANGSHARE(grpID);
    csc::UINT32 channel;
    csc::UINT32 ulStartAddr = 0;
    csc::UINT32 ulStopAddr = 0;
    wfmemManagement::wfMemBlock* waveBlock = NULL;
    if(isVISChannel(grpID))
    {
	    if(m_ActiveChannels.size() > 0)
		{
			channel = m_ActiveChannels[0];
			waveBlock = m_ChannelInfo[channel].m_WaveformMemManager->findBlock(waveformName);
			if(waveBlock != NULL)
			{
				ulStartAddr = waveBlock->m_startAddr;
				ulStopAddr = waveBlock->m_startAddr + waveBlock->m_size - 1;
				setStopAddress(grpID, ulStopAddr);
				setStartAddress(grpID, ulStartAddr);
				return true;
			}
			CSCErrorHDVI_NoSuchWaveform e("");
            e.setFormattedMessage(e.getFormat(), waveformName.c_str());
            THROW_FORMAT(e);
		}
        return false;
    }

    if(isPASChannel(grpID))
    {
        if(m_GroupInfo[grpID].m_UsesEvenChans)
        {
            waveBlock = m_PASWaveformMemManager[0]->findBlock(waveformName);
            if(waveBlock != NULL)
            {
                ulStartAddr = waveBlock->m_startAddr;
                ulStopAddr = waveBlock->m_startAddr + waveBlock->m_size - 1;
                setStopAddress(grpID, ulStopAddr);
                setStartAddress(grpID, ulStartAddr);
                return true;
            }
        }

        if(m_GroupInfo[grpID].m_UsesOddChans)
        {
            waveBlock = m_PASWaveformMemManager[1]->findBlock(waveformName);
            if(waveBlock != NULL)
            {
                ulStartAddr = waveBlock->m_startAddr;
                ulStopAddr = waveBlock->m_startAddr + waveBlock->m_size - 1;
                setStopAddress(grpID, ulStopAddr);
                setStartAddress(grpID, ulStartAddr);
                return true;
            }
        }

        CSCErrorHDVI_NoSuchWaveform e("");
        e.setFormattedMessage(e.getFormat(), waveformName.c_str());
        THROW_FORMAT(e);
    }

    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS or HDVI_PAS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::setStartAddress(const csc::UINT32 grpID, const csc::UINT32 startAddress)
{
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
    if(isVISChannel(grpID))
    {
        if(startAddress > VIS_WAVEFORM_SIZE)
        {
            CSCErrorHDVI_InvalidStartAddress e("");
            e.setFormattedMessage(e.getFormat(), startAddress, VIS_WAVEFORM_SIZE);
            THROW_FORMAT(e);
        }

        VISWrite(CSCHDVI_VIS_WaveBufStart, startAddress, 0xFFFF);
        return true;
    }
    
    if(isPASChannel(grpID))
    {
        if(startAddress > PAS_WAVEFORM_SIZE)
        {
            CSCErrorHDVI_InvalidStartAddress e("");
            e.setFormattedMessage(e.getFormat(), startAddress, PAS_WAVEFORM_SIZE);
            THROW_FORMAT(e);
        }

        if(m_PASMode == CSC::DMD::HDVI_PAS_MEMORY)
        {
            CSCErrorHDVI_PASSelect e("");
            e.setFormattedMessage(e.getFormat(), "HDVI_PAS_MEMORY");
            THROW_FORMAT(e);
        }
        
        PASWrite(CSCHDVI_PAS_StartAddress, startAddress);
        PASWrite(CSCHDVI_PAS_ResetAddressCounter, 0x1);
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS or HDVI_PAS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getStartAddress(const csc::UINT32 grpID, csc::UINT32& address)
{
    select(grpID);
    checkBusy(grpID);
    if(isVISChannel(grpID))
    {
        address = VISRead(CSCHDVI_VIS_WaveBufStart);
        return true;
    }

    if(isPASChannel(grpID))
    {
        address = PASRead(CSCHDVI_PAS_StartAddress);
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS or HDVI_PAS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::setStopAddress(const csc::UINT32 grpID, const csc::UINT32 stopAddress)
{
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
    if(isVISChannel(grpID))
    {
        if(stopAddress > VIS_WAVEFORM_SIZE)
        {
            CSCErrorHDVI_InvalidStopAddress e("");
            e.setFormattedMessage(e.getFormat(), stopAddress, VIS_WAVEFORM_SIZE);
            THROW_FORMAT(e);
        }
        
        VISWrite(CSCHDVI_VIS_WaveBufEnd, stopAddress, 0xFFFF);
        return true;
    }
    
    if(isPASChannel(grpID))
    {
        if(stopAddress > PAS_WAVEFORM_SIZE)
        {
            CSCErrorHDVI_InvalidStopAddress e("");
            e.setFormattedMessage(e.getFormat(), stopAddress, PAS_WAVEFORM_SIZE);
            THROW_FORMAT(e);
        }

        if(m_PASMode == CSC::DMD::HDVI_PAS_MEMORY)
        {
            CSCErrorHDVI_PASSelect e("");
            e.setFormattedMessage(e.getFormat(), "HDVI_PAS_MEMORY");
            THROW_FORMAT(e);
        }
        
        PASWrite(CSCHDVI_PAS_EndAddress, stopAddress);
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS or HDVI_PAS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getStopAddress(const csc::UINT32 grpID, csc::UINT32& address)
{
    select(grpID);
    checkBusy(grpID);
    if(isVISChannel(grpID))
    {
        address = VISRead(CSCHDVI_VIS_WaveBufEnd);
        
        return true;
    }
    
    if(isPASChannel(grpID))
    {
        address = PASRead(CSCHDVI_PAS_EndAddress);
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS or HDVI_PAS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::selectVISMode(const csc::UINT32 grpID, const CSC::DMD::CSCHDVIVISMode mode)
{
    std::vector<csc::UINT32>::iterator itChan;
    std::vector<csc::UINT32> grpChans;
    select(grpID);
    CHECK_FOR_GANGSHARE(grpID);

    if(isVISChannel(grpID))
    {
	    switch(mode)
		{
		case CSC::DMD::HDVI_VIS_MEMORY:
			VISWrite(CSCHDVI_SW_VISSELECT, CSC::DMD::HDVI_VIS_MEMORY, 0xFFFF);
            checkBusy(BUSY_ALL);
			grpChans = getActiveChannels2(grpID);
            for(itChan = grpChans.begin(); itChan != grpChans.end(); ++itChan)
            {
			    selectChannel(*itChan);
    			VISWrite(CSCHDVI_VIS_Events,         m_ChannelInfo[*itChan].m_VISEvents     | 0x9010, 0xFFFF);
    			VISWrite(CSCHDVI_VIS_MeasBufControl, m_ChannelInfo[*itChan].m_VISMeasEvents | 0x0010, 0xFFFF);
			}
			select(grpID);
			break;
		case CSC::DMD::HDVI_VIS_REGISTER:
			VISWrite(CSCHDVI_SW_VISSELECT, CSC::DMD::HDVI_VIS_REGISTER, 0xFFFF);
			break;
		default:
			CSCErrorHDVI_InvalidVISSelect e("");
			e.setFormattedMessage(e.getFormat());
			THROW_FORMAT(e);
		}
		checkBusy(BUSY_ALL);
        return true;
    }

    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::selectVISMemoryMode(
    const csc::UINT32 grpID,
    bool isForceCurrent,
    bool isGang)
{
    std::vector<csc::UINT32>::iterator itChan;
    std::vector<csc::UINT32> grpChans;
    select(grpID);
    CHECK_FOR_GANGSHARE(grpID);

    if(isVISChannel(grpID))
    {
        VISWrite(CSCHDVI_SW_VISSELECT, CSC::DMD::HDVI_VIS_MEMORY, 0xFFFF);
        checkBusy(BUSY_ALL);
        if (isForceCurrent && isGang)
        { 
            std::map<csc::UINT,csc::UINT>::iterator iterGang;
            grpChans = m_GroupInfo[grpID].getChannels();
            for(itChan = grpChans.begin(); itChan != grpChans.end(); ++itChan)
            {
                iterGang = m_GroupInfo[grpID].m_GangingAdmin.find(*itChan);
                if(iterGang != m_GroupInfo[grpID].m_GangingAdmin.end()) {
                    csc::UINT32 gangMaster(iterGang->first);
                    csc::UINT32 nrChans(iterGang->second);
                    const csc::UINT32 totalChans(gangMaster + nrChans);
                    const chan_Info &channelInfo(m_ChannelInfo[*itChan]);
                    for(csc::UINT32 chanNum(gangMaster); chanNum < totalChans; ++chanNum) {
                        selectChannel(chanNum);
                        VISWrite(CSCHDVI_VIS_Events,         channelInfo.m_VISEvents     | 0x9010, 0xFFFF);
                        VISWrite(CSCHDVI_VIS_MeasBufControl, channelInfo.m_VISMeasEvents | 0x0010, 0xFFFF);
	            }
                }
            }
        } else {
            grpChans = getActiveChannels2(grpID);
            for(itChan = grpChans.begin(); itChan != grpChans.end(); ++itChan)
            {
                selectChannel(*itChan);
                VISWrite(CSCHDVI_VIS_Events,         m_ChannelInfo[*itChan].m_VISEvents     | 0x9010, 0xFFFF);
                VISWrite(CSCHDVI_VIS_MeasBufControl, m_ChannelInfo[*itChan].m_VISMeasEvents | 0x0010, 0xFFFF);
            }
        }
        select(grpID);
        checkBusy(BUSY_ALL);
        return true;
    }

    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getSelectedVISMode(const csc::UINT32 grpID, CSC::DMD::CSCHDVIVISMode& mode)
{
    select(grpID);
    if(isVISChannel(grpID))
    {
        mode = (CSC::DMD::CSCHDVIVISMode)VISRead(CSCHDVI_SW_VISSELECT);
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_VIS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::selectPASMode(const csc::UINT32 grpID, CSC::DMD::CSCHDVIPASMode mode)
{
    select(grpID);
    CHECK_FOR_GANGSHARE(grpID);

    switch(mode)
    {
        case CSC::DMD::HDVI_PAS_MEMORY:
            writeReg(CSCHDVI_PAS_MMODE, 0x1);
            m_PASMode = mode;
            break;
        case CSC::DMD::HDVI_PAS_REGISTER:
            writeReg(CSCHDVI_PAS_MMODE, 0x0);
            m_PASMode = mode;
            break;
        default:
            CSCErrorHDVI_InvalidPASSelect e("");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);
    }
    checkBusy(BUSY_PAS);
    return true;
}

bool CSCHDVICardImpl::getSelectedPASMode(const csc::UINT32 grpID, CSC::DMD::CSCHDVIPASMode& mode)
{
    select(grpID);
    if(m_DoHardwareRead)
    {
        if(readReg(CSCHDVI_PAS_MMODE) == 1)
            mode = CSC::DMD::HDVI_PAS_MEMORY;
        else
            mode = CSC::DMD::HDVI_PAS_REGISTER;
        m_PASMode = mode;
    }
    else
        mode = m_PASMode;
    
    return true;
}

bool CSCHDVICardImpl::setAccuracyMode(const csc::UINT32 grpID, CSC::DMD::CSCHDVIAccuracyMode mode)
{
    CSC::DMD::CSCForceMode fmode;
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
    
    if(isVISChannel(grpID))
    {
        getForceMode(grpID, fmode);
        if((fmode == CSC::DMD::IFVM) || (fmode == CSC::DMD::IFIM))
        {
            CSCErrorHDVI_IllegalAccuracyModeIF e("");
            e.setFormattedMessage(e.getFormat());
            THROW_FORMAT(e);
        }
        
        if((m_GroupInfo[grpID].m_GangingAdmin.size() != 0))
        {
            select(m_GroupInfo[grpID].m_GangingMasterGroup);       // select only the masters
        }
        
        switch(mode)
        {
            case CSC::DMD::HDVI_ACCURACY_HIGH:
                VISWrite(CSCHDVI_VIS_DACCorrection, 0x1 | (VIS_DACCR_AVG_COUNTER << 4), 0xFFFF);
                break;
            case CSC::DMD::HDVI_ACCURACY_LOW:
                VISWrite(CSCHDVI_VIS_DACCorrection, 0x0 , 0xFFFF);
                break;
            default:
                CSCErrorHDVI_InvalidAccuracyMode e("");
                e.setFormattedMessage(e.getFormat());
                THROW_FORMAT(e);
        }
        checkBusy(BUSY_VIS);
        select(grpID);
    }
    checkBusy(BUSY_VIS);
    return true;
}

bool CSCHDVICardImpl::getAccuracyMode(const csc::UINT32 grpID, CSC::DMD::CSCHDVIAccuracyMode& mode)
{
    select(grpID);
    
    if(VISRead(CSCHDVI_VIS_DACCorrection) & 0x1 == 1)
        mode = CSC::DMD::HDVI_ACCURACY_HIGH;
    else
        mode = CSC::DMD::HDVI_ACCURACY_LOW;
    
    return true;
}
    
bool CSCHDVICardImpl::setRunMode(const csc::UINT32 grpID, CSC::DMD::CSCHDVIRunMode runMode)
{
    csc::UINT32 hexval = 0;
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
    if(isPASChannel(grpID))
    {
        if(m_PASMode == CSC::DMD::HDVI_PAS_MEMORY)
        {
            CSCErrorHDVI_PASSelect e("");
            e.setFormattedMessage(e.getFormat(), "HDVI_PAS_MEMORY");
            THROW_FORMAT(e);
        }

        if(m_GroupInfo[grpID].m_UsesEvenChans)
        {
            switch(runMode)
            {
                case CSC::DMD::HDVI_SELF_CLOCKED:
                case CSC::DMD::HDVI_START_STOP:
                    hexval = m_PASSettings[0].m_TriggerEvent + 1;
                    break;
                case CSC::DMD::HDVI_SINGLE_STEP:
                    hexval = (m_PASSettings[0].m_TriggerEvent + 1) | ((m_PASSettings[0].m_TriggerEvent + 1) << 4);
                    break;
                default:
                    CSCErrorHDVI_InvalidRUNMode e("");
                    e.setFormattedMessage(e.getFormat());
                    THROW_FORMAT(e);
            }
            m_PASSettings[0].m_PASRunMode = runMode;
            m_PASSettings[0].m_ulPASTriggerMux = hexval;
            VISWrite(CSCHDVI_PAS_TriggerMux, hexval, 0xFFFF);
            
            if(runMode == CSC::DMD::HDVI_START_STOP)
                writeReg(CSCHDVI_PAS_StartStopMode, 0x1);
            else
                writeReg(CSCHDVI_PAS_StartStopMode, 0x0);            
        }
        
        if(m_GroupInfo[grpID].m_UsesOddChans)
        {
            switch(runMode)
            {
                case CSC::DMD::HDVI_SELF_CLOCKED:
                case CSC::DMD::HDVI_START_STOP:
                    hexval = m_PASSettings[1].m_TriggerEvent + 1;
                    break;
                case CSC::DMD::HDVI_SINGLE_STEP:
                    hexval = (m_PASSettings[1].m_TriggerEvent + 1) | ((m_PASSettings[1].m_TriggerEvent + 1) << 4);
                    break;
                default:
                    CSCErrorHDVI_InvalidRUNMode e("");
                    e.setFormattedMessage(e.getFormat());
                    THROW_FORMAT(e);
            }
            m_PASSettings[1].m_PASRunMode = runMode;
            m_PASSettings[1].m_ulPASTriggerMux = hexval;
            VISWrite(CSCHDVI_PAS_TriggerMux | CSCHDVI_PAS_CHANNEL_B_OFFSET, hexval, 0xFFFF);
            
            if(runMode == CSC::DMD::HDVI_START_STOP)
                writeReg(CSCHDVI_PAS_StartStopMode | CSCHDVI_PAS_CHANNEL_B_OFFSET, 0x1);
            else
                writeReg(CSCHDVI_PAS_StartStopMode | CSCHDVI_PAS_CHANNEL_B_OFFSET, 0x0);
        }
        return true;
    }

    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_PAS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getRunMode(const csc::UINT32 grpID, CSC::DMD::CSCHDVIRunMode& mode)
{
    select(grpID);
    if(isPASChannel(grpID))
    {
        if(m_GroupInfo[grpID].m_UsesEvenChans)
            mode = m_PASSettings[0].m_PASRunMode;
        else
            mode = m_PASSettings[1].m_PASRunMode;
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_PAS");
    THROW_FORMAT(e);
}    

bool CSCHDVICardImpl::setClockFrequency(const csc::UINT32 grpID, const double clockFrequency)
{
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
    if(isPASChannel(grpID))
    {
        if((clockFrequency > PAS_MAX_FREQUENCY) || (clockFrequency < PAS_MIN_FREQUENCY))
        {
            CSCErrorHDVI_InvalidClockFrequency e("");
            e.setFormattedMessage(e.getFormat(), clockFrequency, PAS_MIN_FREQUENCY, PAS_MAX_FREQUENCY);
            THROW_FORMAT(e);
        }
        csc::UINT32 hexval = (csc::UINT32)((PAS_SAMPLECLOCK_BASE / clockFrequency) + (PAS_SAMPLECLOCK_RESOLUTION/2)) ;
        PASWrite(CSCHDVI_PAS_SampleClockDevider, hexval);
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_PAS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getClockFrequency(const csc::UINT32 grpID, double& frequency)
{
    select(grpID);
    checkBusy(grpID);
    if(isPASChannel(grpID))
    {
        csc::UINT32 hexval = PASRead(CSCHDVI_PAS_SampleClockDevider);
        frequency = PAS_SAMPLECLOCK_BASE / hexval;
        return true;
    }
    
    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_PAS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::setBaselineCalibration(const csc::UINT32 grpID, signed int interval)
{
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
    checkBusy(grpID);

    if(isPASChannel(grpID))
    {
	    //cout << "Setting baseline calibration for group " << grpID << " (Interval: " << interval << ")" << endl;
        cout.flush();

    	//START_FUNC_TIMER(0);
        DoBaselineCalibration(grpID);
		//STOP_FUNC_TIMER("DoBaselineCalibration", 0);

        // update baseline calibration property
		m_GroupInfo[grpID].m_BaselineCalInterval = (csc::UINT32) interval;
        return true;
    }

    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_PAS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::getBaselineCalibration(const csc::UINT32 grpID, signed int& interval)
{
    select(grpID);
    checkBusy(grpID);

    if(isPASChannel(grpID))
    {
        // get the interval property
        interval = (signed int)m_GroupInfo[grpID].m_BaselineCalInterval;
        return true;
    }

    CSCErrorHDVI_IllegalSignalMode e("");
    e.setFormattedMessage(e.getFormat(), "HDVI_PAS");
    THROW_FORMAT(e);
}

bool CSCHDVICardImpl::DoBaselineCalibration(const csc::UINT32 grpID)
{
    time_t rawtime;
    select(grpID);
	CHECK_FOR_GANGSHARE(grpID);
    setGroupMode(grpID, CSC::DMD::HDVI_PAS);

    storeSelection();
    vector<csc::UINT32> activechans = m_ActiveChannels;
    vector<csc::UINT32>::iterator itChan;

    for(itChan = activechans.begin(); itChan != activechans.end(); ++itChan)
    {
        selectChannel(*itChan);

        vector<double> FvRanges;
        getAvailableVRanges(grpID, FvRanges);

        for(unsigned int range = 0; range < FvRanges.size(); ++range)
        {
            double FvRange = FvRanges[range];
            double dblForceValue;
            double dblFvExpected;
            //csc::UINT32 ulHexActualTemperature;
            //csc::UINT32 ulCalTemperature = 0x0;
            csc::UINT32 ulCalOffset; //,ulCalGain;
            //double dblCalGain, dblCorrectedGain;
            csc::UINT32 ulCorrectedOffset,ulCorrectedGain;
            //double dblTempCorrectionFactor = 0.0; // for the gain
            double dblAdcOffsetError,jupiterOffsetError=0;
            
            //ulCalGain = readReg(CSCHDVI_VIS_ExtDacGain); // read initial Gain

           // printf("\nChannel: %ld range: %f\n", *itChan, FvRange);

            // first read the error of the ADC -> will be used later.
            dblAdcOffsetError = getAdcPasValue(*itChan, range, 0.0);
           // printf("ADC offset error %g\n",dblAdcOffsetError);

            // now get the pas
            //ulCalTemperature = 0; //getJupiterPasCalTemperature(*itchans,0); // read stored temperature during calibration

            // djs: additional configuration for REVE:
            writeReg(CSCHDVI_VIS_SlewRateOptions, 0x20); // disable Cext in slew rate
            writeReg(CSCHDVI_VIS_ForceVoltage, 0xC); // Set Sel-Force to Vext
            writeReg(CSCHDVI_VIS_MonitorFeedback, 0x200); // Set SEL_FB to 0 (local sense for main opamp)
            writeReg(CSCHDVI_VIS_MeasurementUnit, 0x5); // set pas sense to forceB
            // do specific connections to use Calbus:
            writeReg(CSCHDVI_VIS_ForceSence, 0xC740); // set pas sense to forceB
            // configuration done. Wait 10ms until stable
            setVForce(grpID, FvRange,0.0);
            //writeReg(CSCHDVI_VIS_ExtDacGain, ulCalGain);
            //waitms(500); // wait 0.5Sec
            checkBusy(BUSY_ALL);

            ulCalOffset = readReg(CSCHDVI_VIS_RTDACForce1Value); // read initial offset (is FI level in rtdac)
            //ulCalGain = readReg(CSCHDVI_VIS_ExtDacGain); // read initial Gain
            //ulCalGain = ulCalGain & 0xFF;
            //dblCalGain = (double)(ulCalGain & 0x7F);
            //if((ulCalGain & 0x80)==0x80)
            //    dblCalGain = -dblCalGain;

            dblForceValue = 0;     
            setVForce(grpID, FvRange,dblForceValue);
            getVForce(grpID, dblFvExpected);                        

            //writeReg(CSCHDVI_VIS_ExtDacGain, ulCalGain);
            
            // gate on
            //inst()->turnOn(sig());
            writeReg(CSCHDVI_VIS_ForceSence,0xC);    // connect FA-FB
            writeReg(CSCHDVI_VIS_Mode,0xC000); // switch bypass on
            writeReg(CSCHDVI_VIS_MeasurementUnit,0x7);    // set PAS sense to ext sense.
            writeReg(CSCHDVI_VIS_ForceSence,0x8);    // and disconnect FA-FB.
            writeReg(CSCHDVI_VIS_MonitorFeedback, 0x804); // Set monitor to MV and use bufDG
            writeReg(CSCHDVI_VIS_MeasurementUnit,0xC0);  // switch in Cmin
            // now the PAS is connected to the calbus

            // measure temperature and correct the offset for it.
            //ulHexActualTemperature = readReg(CSCHDVI_VIS_LM_Temperature);
            //ulCalTemperature = ulHexActualTemperature;
            // and write correction factor
/*
			dblCorrectedGain = dblCalGain + dblTempCorrectionFactor*((int)ulCalTemperature-(int)ulHexActualTemperature);
            if (dblCorrectedGain > 127) dblCorrectedGain = 127;
            if (dblCorrectedGain < -127) dblCorrectedGain = -127;
            // create hex gain val
            if(dblCorrectedGain < 0)
                ulCorrectedGain = (csc::UINT32)( ((int)(fabs(dblCorrectedGain)) & 0x7F) | 0x180);
            else
                ulCorrectedGain = (csc::UINT32)( ((int)(dblCorrectedGain) & 0x7F) | 0x100);
*/

            //printf("Jupiter Gain corrected from 0x%lx => 0x%lx (%g -> %g) Tnow: 0x%lx, Tcal: 0x%lx  \n",ulCalGain,ulCorrectedGain,dblCalGain,dblCorrectedGain,ulHexActualTemperature,ulCalTemperature);

            // well, we now have a forced voltage. We now want to know what the baseline error is, so we do a adc measurement on the calbus.
            //jupiterOffsetError = getJupiterOffsetError(iChannel,FvRange,dblFvExpected);

            double dblAdcMeasJupiterPasError=0.0,dblAdcCorrect;

            for(int t=1;t<=1000;t++)
            {
                // measure with ADC in multiplier 8, on calbus, 2^7 samples.
                getRawADC(grpID, 3, true, false, 0x7, dblAdcCorrect);
                dblAdcMeasJupiterPasError += dblAdcCorrect;
            }
            dblAdcMeasJupiterPasError = dblAdcMeasJupiterPasError / 1000;

            jupiterOffsetError = dblAdcMeasJupiterPasError;


            //printf("Jupiter Offset error %g\n",jupiterOffsetError);
            // correct with earlier measured ADC error
            jupiterOffsetError = jupiterOffsetError + dblAdcOffsetError;
            // and correct the offset with this error.
            //printf("Corrected Jupiter Offset error %g\n",jupiterOffsetError);

            ulCorrectedOffset = ulCalOffset - (int)(jupiterOffsetError/3.41e-6);

            //printf("Jupiter Offset corrected from 0x%lx => 0x%lx (d: 0x%x)",ulCalOffset,ulCorrectedOffset, (int)(jupiterOffsetError/3.41e-6));

            setJupiterPasHexCalFactor(*itChan, range, ulCorrectedOffset, ulCorrectedGain);

            setOnOffStatus(grpID, CSC::DMD::HDVI_OFF);

            checkBusy(BUSY_ALL);

			// restore original register values
            VISWrite(CSCHDVI_VIS_DACCorrection      , 0x0, 0xFFFF);
            VISWrite(CSCHDVI_VIS_VoltageClamps      ,CHANNEL_PASSTATE.m_ulVoltageClamps     ,0xFFFF);
            VISWrite(CSCHDVI_VIS_MeasurementUnit    ,CHANNEL_PASSTATE.m_ulMeasurementUnit   ,0xFFFF);
            VISWrite(CSCHDVI_VIS_CMRRAdjust         ,CHANNEL_PASSTATE.m_ulIRange            ,0xFFFF);
            VISWrite(CSCHDVI_VIS_ForceVoltage       ,CHANNEL_PASSTATE.m_ulForceVoltage      ,0xFFFF);
            //VISWrite(CSCHDVI_VIS_MonitorFeedback    ,CHANNEL_PASSTATE.m_ulMonitorFeedback   ,0xFFFF);
            VISWrite(CSCHDVI_VIS_Mode               ,CHANNEL_PASSTATE.m_ulMode              ,0xFFFF);
            VISWrite(CSCHDVI_VIS_ForceSence         ,CHANNEL_PASSTATE.m_ulForceSense        ,0xFFFF);
            VISWrite(CSCHDVI_VIS_SlewRateOptions    ,CHANNEL_PASSTATE.m_ulSlewRate          ,0xFFFF);
            VISWrite(CSCHDVI_VIS_RTDACRangeSel      ,CHANNEL_PASSTATE.m_ulRTDACRange        ,0xFFFF);
            VISWrite(CSCHDVI_VIS_RTDACControl       ,CHANNEL_PASSTATE.m_ulRTDACControl      ,0xFFFF);
            VISWrite(CSCHDVI_VIS_ICLSource          ,CHANNEL_PASSTATE.m_ulIClampSource      ,0xFFFF);
            VISWrite(CSCHDVI_VIS_ICLSink            ,CHANNEL_PASSTATE.m_ulIClampSink        ,0xFFFF);
            VISWrite(CSCHDVI_VIS_VCLSource          ,CHANNEL_PASSTATE.m_ulVClampHigh        ,0xFFFF);
            VISWrite(CSCHDVI_VIS_VCLSink            ,CHANNEL_PASSTATE.m_ulVClampLow         ,0xFFFF);
//            VISWrite(CSCHDVI_VIS_StartMeasurement   ,CHANNEL_PASSTATE.m_ulStartMeasurement  ,0xFFFF);  // no need to store, because single-shot
//            VISWrite(CSCHDVI_VIS_TestCommand        ,CHANNEL_PASSTATE.m_ulTestCommand       ,0xFFFF);  // bits only

            //writeReg(CSCHDVI_VIS_ForceSence,0x8500);    // cbit, es-os, sel-es
			writeReg(CSCHDVI_VIS_ForceSence,0xC500);    // cbit, es-os, sel-es

			VISWrite(CSCHDVI_VIS_MeasBufPointer, 0x0, 0xFFFF);      // reset measure pointer
        }
    }
    restoreSelection();

	time(&rawtime);
	m_GroupInfo[grpID].m_BaselineCalTimestamp = rawtime;
    
    return true;
}

/**
  *	Measure ADC error when PAS is forcing on the calbus.  
  *  
  */
double CSCHDVICardImpl::getAdcPasValue(int iChannel, double PasRange, double forcedPasValue)
{
    int t,noSamples=1000,iPasChannel;
    double dblAdcCorrect, dblAdcMeas, dblRealForcedValue;
    csc::UINT32 Pas_Gain,Pas_Offset;
    int iRangeCounter = (PasRange < 4.0) ? 0 : 1;

    // now only connect pas to ADC
    if((iChannel&1)==0)
    {
        writeReg(CSCHDVI_IC_GangRelays, 0x0200);   // connect even Pas to ADC
        iPasChannel = 0;
    }
    else
    {
        writeReg(CSCHDVI_IC_GangRelays, 0x0400);   // connect odd Pas to ADC
        iPasChannel = 1;
    }
    checkBusy(BUSY_ALL);

    // pas is connected to the calbus, all other connections are disabled
    // set up pas voltage
    setVForce(m_CurrentSelection,PasRange,forcedPasValue);
    checkBusy(BUSY_ALL);
    getVForce(m_CurrentSelection,dblRealForcedValue);
    checkBusy(BUSY_ALL);
    
    // write gain and offset values in pas for direct forcing on calbus.
    Pas_Gain = getJupiterPasDirectCalFactor(iPasChannel, iRangeCounter, false);
    Pas_Offset = getJupiterPasDirectCalFactor(iPasChannel, iRangeCounter, true);

    if (iPasChannel==0)
    {   
        if (iRangeCounter==0)
        {   
            writeReg(CSCHDVI_PAS_A_OffsetCourse_3V , Pas_Offset);
            writeReg(CSCHDVI_PAS_A_OffsetFine_3V , 0x200);
            writeReg(CSCHDVI_PAS_A_GainCourse_3V , Pas_Gain);
            writeReg(CSCHDVI_PAS_A_GainFine_3V , 0x200);
        }
        else
        {   writeReg(CSCHDVI_PAS_A_OffsetCourse_6V , Pas_Offset);
            writeReg(CSCHDVI_PAS_A_OffsetFine_6V , 0x200);
            writeReg(CSCHDVI_PAS_A_GainCourse_6V , Pas_Gain);
            writeReg(CSCHDVI_PAS_A_GainFine_6V, 0x200);
        }
    }
    else
    {   
        if (iRangeCounter==0)
        {   writeReg(CSCHDVI_PAS_B_OffsetCourse_3V , Pas_Offset);
            writeReg(CSCHDVI_PAS_B_OffsetFine_3V , 0x200);
            writeReg(CSCHDVI_PAS_B_GainCourse_3V , Pas_Gain);
            writeReg(CSCHDVI_PAS_B_GainFine_3V , 0x200);
        }
        else
        {   writeReg(CSCHDVI_PAS_B_OffsetCourse_6V , Pas_Offset);
            writeReg(CSCHDVI_PAS_B_OffsetFine_6V , 0x200);
            writeReg(CSCHDVI_PAS_B_GainCourse_6V , Pas_Gain);
            writeReg(CSCHDVI_PAS_B_GainFine_6V , 0x200);
        }
    }    

    // set voltage again to use loaded cal values.
    setVForce(m_CurrentSelection, PasRange,forcedPasValue);
    checkBusy(BUSY_ALL);
    getVForce(m_CurrentSelection, dblRealForcedValue);
    checkBusy(BUSY_ALL);
    
    // wait until stable
    MicroSecDelay::wait(10 * 1000);
    // start ADC measurement
    dblAdcMeas=0.0;
    for(t=1;t<=noSamples;t++)
    {
        // measure with ADC in multiplier 8, on calbus, 2^7 samples.
        getRawADC(m_CurrentSelection, 3, true, false, 0x7, dblAdcCorrect);
        dblAdcMeas += dblAdcCorrect;
    }
    dblAdcMeas = dblAdcMeas / noSamples;
    
    writeReg(CSCHDVI_IC_GangRelays, 0x0000);   // disconnect pas

    // after cal the original pas factors must be restored:
    writeReg(CSCHDVI_PAS_I2C_PageAddress, 0x1);    //Load original Cal-Tables from EEPROM into PAS -> specific cal is not used anymore.
    MicroSecDelay::wait(1 * 1000 * 1000);

    return (dblRealForcedValue-dblAdcMeas); // return the offset error.

}

/**
  *	Read stored pas calfoactor when pas is in direct mode.
  *	
  *  
  *
  *	\return	csc::UINT32 hex value representing the temperature
  */
csc::UINT32 CSCHDVICardImpl::getJupiterPasDirectCalFactor(int iPasChannel, int PasRange, bool GetOffset)
{
	// read value from calibration memory 

	csc::UINT32 iTableFactor,ulHexValue;                
        
        if ((iPasChannel < 0 )||(iPasChannel >= 2))
            return 0x199;     // wrong channel number
        
        checkBusy(BUSY_ALL);
        
        writeReg( CSCHDVI_IC_MemoryBankSelect , 0x1);	// read from flash, bank 1
	
	checkBusy(BUSY_ALL);
	
        iTableFactor= 0xA00000;
        
       	switch(PasRange)
	{
		case 0:		
                        iTableFactor += (0x200+(iPasChannel*0x10));                        
			break;
		case 1:		
			iTableFactor += (0x208+(iPasChannel*0x10));                        
			break;
		default:
			break;
	}
	                
        // add channelnumber to address
        if(GetOffset==false)
            iTableFactor += 0x4;
                
        //iTableFactor = iTableFactor | ( ( ((long)iChannel) & 0x7F ) << 10);
        
        checkBusy(BUSY_ALL);
        ulHexValue = readReg(iTableFactor);   // read cal value
        checkBusy(BUSY_ALL);

        //printf("TableFactor: 0x%lx, value 0x%lx\n",iTableFactor,ulHexValue);

        //if(ulHexValue == 0xFFFF)
        //    return 0x199;
        //else
            return ulHexValue;
}

/**
  *	Save correction factor for the jupiter into HDVI ram memory.  
  *  
  */
int CSCHDVICardImpl::setJupiterPasHexCalFactor(int iChannel, int PasRange, csc::UINT32 hexOffset, csc::UINT32 hexGain)
{
	// write the adc hex value into calibration memory 

	csc::UINT32 iTableFactor;

    if ((iChannel < 0 )||(iChannel >= 72))
        return 0;     // wrong channel number

    checkBusy(BUSY_ALL);

    writeReg( CSCHDVI_IC_MemoryBankSelect , 0x88);	// select Memory Block 136dec -> use cal RAM memory

	checkBusy(BUSY_ALL);

    iTableFactor= 0xA00000 + ( ( ((signed int)iChannel) & 0x7F ) << 10);

       	switch(PasRange)
	{
		case 0:
                        iTableFactor += 0x1C0;
			break;
		case 1:
			iTableFactor += 0x1C8;
			break;
		default:
			break;
	}

	// add channelnumber to address
	iTableFactor = iTableFactor | ( ( ((signed int)iChannel) & 0x7F ) << 10);
	checkBusy(BUSY_ALL);
	writeReg(iTableFactor, hexOffset & 0xFFFF);   // write offset
	checkBusy(BUSY_ALL);
	//writeReg(iTableFactor+0x04, (hexGain & 0xFF)|0x100);     // write gain including WE bit for the gainl.

    return 1;
}

void CSCHDVICardImpl::connectCal(const CSCHDVI::calRelayOptions toBeConnected)
{
    checkBusy(BUSY_ALL);
    csc::UINT32 regval = VISRead(CSCHDVI_IC_CALRelays);
    regval |= (csc::UINT32)toBeConnected;
    VISWrite(CSCHDVI_IC_CALRelays, regval, 0xFFFF);

    // SPR 133469 -- when HDVI is installed in a Phoenix tester, the adapter
    // card relays must also be closed.
    PhxUtils::controlPhoenixAdapterRelays(getSlot(), true);
    PhxUtils::controlDVMRelays(getSlot(), true);
}

void CSCHDVICardImpl::disconnectCal(const CSCHDVI::calRelayOptions toBeDisconnected)
{
    checkBusy(BUSY_ALL);
    csc::UINT32 regval = VISRead(CSCHDVI_IC_CALRelays);
    regval &= ~((csc::UINT32)toBeDisconnected);
    VISWrite(CSCHDVI_IC_CALRelays, regval, 0xFFFF);

    // SPR 133469 -- when HDVI is installed in a Phoenix tester, the adapter
    // card relays must also be opened.
    PhxUtils::controlPhoenixAdapterRelays(getSlot(), false);
    PhxUtils::controlDVMRelays(getSlot(), false);
}

CSCHDVI::calRelayOptions CSCHDVICardImpl::getCalConnectedStatus()
{
    checkBusy(BUSY_ALL);
    return (CSCHDVI::calRelayOptions)VISRead(CSCHDVI_IC_CALRelays);
}

void CSCHDVICardImpl::connectCalLoad(const CSCHDVI::calLoadOptions toBeConnected)
{
    checkBusy(BUSY_LOADRELAY);
    csc::UINT32 regval = VISRead(CSCHDVI_IC_CALLoad);
    regval |= (csc::UINT32)toBeConnected;
    VISWrite(CSCHDVI_IC_CALLoad, regval, 0xFFFF);
}

void CSCHDVICardImpl::disconnectCalLoad(const CSCHDVI::calLoadOptions toBeDisconnected)
{
    checkBusy(BUSY_LOADRELAY);
    csc::UINT32 regval = VISRead(CSCHDVI_IC_CALLoad);
    regval &= ~((csc::UINT32)toBeDisconnected);
    VISWrite(CSCHDVI_IC_CALLoad, regval, 0xFFFF);
}

CSCHDVI::calLoadOptions CSCHDVICardImpl::getCalLoadConnectedStatus()
{
    checkBusy(BUSY_LOADRELAY);
    return (CSCHDVI::calLoadOptions)VISRead(CSCHDVI_IC_CALLoad);
}

bool CSCHDVICardImpl::DumpGroupSelection()
{
    FILE* fout = NULL;
    std::string fname;
    fname = std::string("DumpGroupSelection.slot") + (char)(getSlot() + '0');
    fout = fopen(fname.c_str(), "w");
    if (fout==NULL)
    {
        cout << "Failed to open file: " << fname.c_str() << endl;
        return false;
    }
    
    fprintf(fout, (fname + "\n\n").c_str());

    for(csc::UINT32 i = 0; i < CSCHDVI::IC_SG_GRP_MAX + 1; ++i)
    {
        fprintf(fout, "%.4d\t%.8X %.8X %.8X %.8X\t%.1d %.1d\n",
                i,
                m_GroupInfo[i].m_groupchan[0],
                m_GroupInfo[i].m_groupchan[1],
                m_GroupInfo[i].m_groupchan[2],
                m_GroupInfo[i].m_groupchan[3],
                m_GroupInfo[i].m_UsesOddChans,
                m_GroupInfo[i].m_UsesEvenChans);
    }
    return true;
}

void CSCHDVICardImpl::routeEvents(
            const std::map<const CSCEvent, csc::RouteID, CSCEvent>& mapEvents, 
            const std::set<csc::UINT32>& setEventLines, 
            std::multimap<csc::UINT32, const CSCEvent*>& mapConnections)
{
    csc::UINT32 eventLine;
    csc::UINT32 channel;
    //CSC::DMD::CSCEventType eventType;
    csc::UINT32 hexval;
	
	// added for SPR146368
	int iChannel;
	int ganged;
	
    storeSelection();
    // check if there are events available
    if(setEventLines.size() == 0)
    {
        CSCErrorEventLinesExhausted e("");
        e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);
    }
    // use the first event line available
    eventLine = *(setEventLines.begin());
    //printf("Using Event line: %ld\n", eventLine);

    //store 1st event type, VIS_ADC and VIS_STEP combinations are not allowed
    /*if(mapEvents.begin() != mapEvents.end())
        eventType = (*mapEvents.begin()).first.getEventType();*/

    // iterate over all channel/event lines
    std::map<const CSCEvent, csc::RouteID, CSCEvent>::const_iterator pos;
    for(pos = mapEvents.begin();pos != mapEvents.end();++pos) 
	{
        channel = (*pos).first.getChannel();
		
		// added for SPR146368
		ganged = 1;
		// checked if the channel is ganged
		if(channel < HDVI_NUMBEROFCHANNELS)
		{	// not ganged
			iChannel = channel;
		}
		else
		{	// ganged
			if(channel < 108)
			{	// gang 2
				iChannel = (channel - 72 ) * 2;
				ganged = 2;
			}
			else if(channel < 126)
			{	// gang 4
				iChannel = (channel - 108 ) * 4;
				ganged = 4;
			}
			else if(channel < 135)
			{	// gang 8
				iChannel = (channel - 126 ) * 8;
				ganged = 8;
			}
			else
			{	// illegal channel
				CSCErrorHDVI_Internal e("");
				char msg[1024];
				sprintf(msg, "While routeEvents: Unknown ganged channel number: %d", channel);
				e.setFormattedMessage(e.getFormat(), msg);
				THROW_FORMAT(e);  
			}
		}

        // select the channel
        selectChannel(iChannel);
		
        // write the event registration in the hardware
        switch((*pos).first.getEventType())
        {
            case CSC::DMD::EVTTYPE_HDVI_VIS_ADC_TRIG:
				// added for SPR146368
				for(int chan = iChannel; chan < iChannel + ganged; ++chan)
				{
					selectChannel(chan);
					m_ChannelInfo[chan].m_VISMeasEvents = (m_ChannelInfo[chan].m_VISMeasEvents & 0xFFF0) | (eventLine & 0xF);
					// done in selectVISMode, but should be done here aswell for the ADC trigger
					VISWrite(CSCHDVI_VIS_MeasBufControl, m_ChannelInfo[chan].m_VISMeasEvents | 0x0010, 0xFFFF);				
				}
                break;
            case CSC::DMD::EVTTYPE_HDVI_VIS_STEP_TRIG_INC:
                m_ChannelInfo[iChannel].m_VISEvents = (m_ChannelInfo[iChannel].m_VISEvents & 0xFFF0) | (eventLine & 0xF);
                // done in selectVISMode
                //VISWrite(CSCHDVI_VIS_Events, m_ChannelInfo[iChannel].m_VISEvents, 0xFFFF);
				// added for SPR146368
				for(int chan = iChannel+1; chan < iChannel + ganged; ++chan)
				{
					// if the slave events are not diabled (0xF) then update the eventline for the slave aswell
					if((m_ChannelInfo[chan].m_VISEvents & 0xF) != 0xF)
					{
						selectChannel(chan);
						m_ChannelInfo[chan].m_VISEvents = (m_ChannelInfo[chan].m_VISEvents & 0xFFF0) | (eventLine & 0xF);
					}
				}
                break;
            case CSC::DMD::EVTTYPE_HDVI_VIS_STEP_TRIG_DEC:
                m_ChannelInfo[iChannel].m_VISEvents = (m_ChannelInfo[iChannel].m_VISEvents & 0xF0FF) | ((eventLine & 0xF) << 8);
                // done in selectVISMode
                //VISWrite(CSCHDVI_VIS_Events, m_ChannelInfo[iChannel].m_VISEvents, 0xFFFF);
				// added for SPR146368
				for(int chan = iChannel+1; chan < iChannel + ganged; ++chan)
				{
					// if the slave events are not diabled (0xF) then update the eventline for the slave aswell
					if((m_ChannelInfo[chan].m_VISEvents & 0x0F00) != 0x0F00)
					{
						selectChannel(chan);
						m_ChannelInfo[chan].m_VISEvents = (m_ChannelInfo[chan].m_VISEvents & 0xF0FF) | ((eventLine & 0xF) << 8);
					}
				}
                break;
            case CSC::DMD::EVTTYPE_HDVI_PAS_TRIG:
                // trigger maps to T1 in PAS
                hexval = PASRead(CSCHDVI_PAS_TriggerMux);
                PASWrite(CSCHDVI_PAS_TriggerMux, (hexval & 0xF0) | (eventLine + 1));
                if(m_GroupInfo[m_CurrentSelection].m_UsesEvenChans)
				{
                    m_PASSettings[0].m_TriggerEvent = eventLine;
				}
				if(m_GroupInfo[m_CurrentSelection].m_UsesOddChans)
				{
                    m_PASSettings[1].m_TriggerEvent = eventLine;
				}
                break;
            default:
                //throw error
                return;
        }
	    checkBusy(BUSY_ALL);
        // add the event connection to the connection map
        mapConnections.insert(make_pair(eventLine, &((*pos).first)));

    }
    restoreSelection();

    // enable events in BI
    //csc::UINT32 bi_event_cfg;
    //bi_event_cfg = readReg(0x00D4);
    // TBD - need to remove after FPGA support read/mask register on BI_BP_EVENT_CTRL
    csc::UINT32 bi_event_cfg(m_biBpEventCtrlReg);

    bi_event_cfg |= 1 << eventLine;
    writeReg(0x00D4, bi_event_cfg);   // ------> BI_BP_EVENT_CTRL  (Pass-thru Events 1 thru 8)

    // TBD - need to remove after FPGA support read/mask register on BI_BP_EVENT_CTRL
    m_biBpEventCtrlReg = bi_event_cfg;
}

void CSCHDVICardImpl::clearRoutes()
{
    storeSelection();

    for(csc::UINT32 channel = 0; channel < CSCHDVI::HDVI_NUMBEROFCHANNELS; ++channel)
    {
        selectChannel(channel);
        // leave the loopmode intact
        m_ChannelInfo[channel].m_VISEvents     &= 0xF000;
        m_ChannelInfo[channel].m_VISEvents     |= 0x0E0D;
        m_ChannelInfo[channel].m_VISMeasEvents |= 0x000F;
		
        // set the event configuration to no events registered
        VISWrite(CSCHDVI_VIS_Events,         m_ChannelInfo[channel].m_VISEvents     | 0x9010, 0xFFFF);
        VISWrite(CSCHDVI_VIS_MeasBufControl, m_ChannelInfo[channel].m_VISMeasEvents | 0x0010, 0xFFFF);

        checkBusy(BUSY_ALL);
    }

    // set events for the PAS
    m_PASSettings[0].m_TriggerEvent = 8;
    m_PASSettings[1].m_TriggerEvent = 9;

    for(int i = 0; i <=1; ++i)
    {
        selectChannel(i);
        switch(m_PASSettings[i].m_PASRunMode)
        {
            case CSC::DMD::HDVI_SELF_CLOCKED:
            case CSC::DMD::HDVI_START_STOP:
                PASWrite(CSCHDVI_PAS_TriggerMux, m_PASSettings[i].m_TriggerEvent + 1);
                break;
            case CSC::DMD::HDVI_SINGLE_STEP:
                PASWrite(CSCHDVI_PAS_TriggerMux, (m_PASSettings[i].m_TriggerEvent + 1) | ((m_PASSettings[i].m_TriggerEvent + 1) << 4));
                break;
        }
    }
    restoreSelection();

    // disable all events
    writeReg(0x00D4, 0x0000);   // ------> BI_BP_EVENT_CTRL  (Pass-thru Events 1 thru 8)

    // TBD - need to remove after FPGA support read/mask register on BI_BP_EVENT_CTRL
    m_biBpEventCtrlReg = 0x0000;
}

bool CSCHDVICardImpl::connectSyncEvent(Channel channel, CSC::DMD::CSCEventType eventType, int syncLine)
{
    csc::UINT32 hexval;
	// added for SPR146368
	int iChannel;
	int ganged = 1;

    storeSelection();

	// added for SPR146368
	// checked if the channel is ganged
	if(channel < HDVI_NUMBEROFCHANNELS)
	{	// not ganged
		iChannel = channel;
	}
	else
	{	// ganged
		if(channel < 108)
		{	// gang 2
			iChannel = (channel - 72 ) * 2;
			ganged = 2;
		}
		else if(channel < 126)
		{	// gang 4
			iChannel = (channel - 108 ) * 4;
			ganged = 4;
		}
		else if(channel < 135)
		{	// gang 8
			iChannel = (channel - 126 ) * 8;
			ganged = 8;
		}
		else
		{	// illegal channel
			CSCErrorHDVI_Internal e("");
			char msg[1024];
			sprintf(msg, "While connecting sync lines: Unknown ganged channel number: %u", channel);
			e.setFormattedMessage(e.getFormat(), msg);
			THROW_FORMAT(e);  
		}
	}
	
    // select the channel
    selectChannel(iChannel);

    // write the event registration in the hardware
    switch(eventType)
    {
    case CSC::DMD::EVTTYPE_HDVI_VIS_ADC_TRIG:
		// added for SPR146368
		for(int chan = iChannel; chan < iChannel + ganged; ++chan)
		{
			selectChannel(chan);
			m_ChannelInfo[chan].m_VISMeasEvents = (m_ChannelInfo[chan].m_VISMeasEvents & 0xFFF0) | (syncLine & 0xF);
			// done in selectVISMode, but should be done here aswell for the ADC trigger
			VISWrite(CSCHDVI_VIS_MeasBufControl, m_ChannelInfo[chan].m_VISMeasEvents | 0x0010, 0xFFFF);				
		}
        break;
    case CSC::DMD::EVTTYPE_HDVI_VIS_STEP_TRIG_INC:
        m_ChannelInfo[iChannel].m_VISEvents = (m_ChannelInfo[iChannel].m_VISEvents & 0xFFF0) | (syncLine & 0xF);
        // done in selectVISMode
        //VISWrite(CSCHDVI_VIS_Events, m_ChannelInfo[iChannel].m_VISEvents, 0xFFFF);

// Enabled again for ERT157258
//#if 0
		// added for SPR146368
		for(int chan = iChannel+1; chan < iChannel + ganged; ++chan)
		{
			// if the slave events are not diabled (0xF) then update the syncLine for the slave aswell
			if((m_ChannelInfo[chan].m_VISEvents & 0xF) != 0xF)
			{
				selectChannel(chan);
				// ERT157258: always update slaves to 0xF
				m_ChannelInfo[chan].m_VISEvents = (m_ChannelInfo[chan].m_VISEvents & 0xFFF0) | 0xF;
			}
		}
//#endif
        break;
    case CSC::DMD::EVTTYPE_HDVI_VIS_STEP_TRIG_DEC:
        m_ChannelInfo[iChannel].m_VISEvents = (m_ChannelInfo[iChannel].m_VISEvents & 0xF0FF) | ((syncLine & 0xF) << 8);
        // done in selectVISMode
        //VISWrite(CSCHDVI_VIS_Events, m_ChannelInfo[iChannel].m_VISEvents, 0xFFFF);
#if 0
		// added for SPR146368
		for(int chan = iChannel+1; chan < iChannel + ganged; ++chan)
		{
			// if the slave events are not diabled (0xF) then update the syncLine for the slave aswell
			if((m_ChannelInfo[chan].m_VISEvents & 0x0F00) != 0x0F00)
			{
				selectChannel(chan);
				m_ChannelInfo[chan].m_VISEvents = (m_ChannelInfo[chan].m_VISEvents & 0xF0FF) | ((syncLine & 0xF) << 8);
			}
		}
#endif
        break;
    case CSC::DMD::EVTTYPE_HDVI_PAS_TRIG:
        // trigger maps to T1 in PAS
        hexval = PASRead(CSCHDVI_PAS_TriggerMux);
        PASWrite(CSCHDVI_PAS_TriggerMux, (hexval & 0xF0) | (syncLine + 1));
        if(m_GroupInfo[m_CurrentSelection].m_UsesEvenChans)
		{
            m_PASSettings[0].m_TriggerEvent = syncLine;
		}
		if(m_GroupInfo[m_CurrentSelection].m_UsesOddChans)
		{
            m_PASSettings[1].m_TriggerEvent = syncLine;
		}
		
        break;
    default:
        //throw error
        return false;
    }
    checkBusy(BUSY_ALL);

    restoreSelection();

    // enable events in BI
    //csc::UINT32 bi_event_cfg;
    //bi_event_cfg = readReg(0x00D4);
    // TBD - need to remove after FPGA support read/mask register on BI_BP_EVENT_CTRL
    csc::UINT32 bi_event_cfg(m_biBpEventCtrlReg);

    bi_event_cfg |= 1 << syncLine;
    writeReg(0x00D4, bi_event_cfg);   // ------> BI_BP_EVENT_CTRL  (Pass-thru Events 1 thru 8)

    // TBD - need to remove after FPGA support read/mask register on BI_BP_EVENT_CTRL
    m_biBpEventCtrlReg = bi_event_cfg;

    return true;
}

bool CSCHDVICardImpl::disconnectSyncEvent(Channel channel, CSC::DMD::CSCEventType eventType, int syncLine)
{
	// added for SPR146368
	int iChannel;
	int ganged = 1;

	storeSelection();

	// added for SPR146368
	// checked if the channel is ganged
	if(channel < HDVI_NUMBEROFCHANNELS)
	{	// not ganged
		iChannel = channel;
	}
	else
	{	// ganged
		if(channel < 108)
		{	// gang 2
			iChannel = (channel - 72 ) * 2;
			ganged = 2;
		}
		else if(channel < 126)
		{	// gang 4
			iChannel = (channel - 108 ) * 4;
			ganged = 4;
		}
		else if(channel < 135)
		{	// gang 8
			iChannel = (channel - 126 ) * 8;
			ganged = 8;
		}
		else
		{	// illegal channel
			CSCErrorHDVI_Internal e("");
			char msg[1024];
			sprintf(msg, "While disconnecting sync lines: Unknown ganged channel number: %u", channel);
			e.setFormattedMessage(e.getFormat(), msg);
			THROW_FORMAT(e);  
		}
	}

    // select the channel
    selectChannel(iChannel);

    // write the event registration in the hardware
    switch(eventType)
    {
    case CSC::DMD::EVTTYPE_HDVI_VIS_ADC_TRIG:
    case CSC::DMD::EVTTYPE_HDVI_VIS_STEP_TRIG_INC:
    case CSC::DMD::EVTTYPE_HDVI_VIS_STEP_TRIG_DEC:
        // leave the loopmode intact
		for(int chan = iChannel; chan < iChannel + ganged; ++chan)
		{
			selectChannel(chan);
			m_ChannelInfo[chan].m_VISEvents     &= 0xF000;
			m_ChannelInfo[chan].m_VISEvents     |= 0x0E0D;
			m_ChannelInfo[chan].m_VISMeasEvents |= 0x000F;
			
			// set the event configuration to no events registered
			VISWrite(CSCHDVI_VIS_Events,         m_ChannelInfo[chan].m_VISEvents     | 0x9010, 0xFFFF);
			VISWrite(CSCHDVI_VIS_MeasBufControl, m_ChannelInfo[chan].m_VISMeasEvents | 0x0010, 0xFFFF);
		}
        break;
    case CSC::DMD::EVTTYPE_HDVI_PAS_TRIG:
        // clear events for the PAS
        m_PASSettings[0].m_TriggerEvent = 8;
        m_PASSettings[1].m_TriggerEvent = 9;

        for(int i = 0; i <= 1; ++i)
        {
            selectChannel(i);
            switch(m_PASSettings[i].m_PASRunMode)
            {
                case CSC::DMD::HDVI_SELF_CLOCKED:
                case CSC::DMD::HDVI_START_STOP:
                    PASWrite(CSCHDVI_PAS_TriggerMux, m_PASSettings[i].m_TriggerEvent + 1);
                    break;
                case CSC::DMD::HDVI_SINGLE_STEP:
                    PASWrite(CSCHDVI_PAS_TriggerMux, (m_PASSettings[i].m_TriggerEvent + 1) | ((m_PASSettings[i].m_TriggerEvent + 1) << 4));
                    break;
            }
        }
        break;
    default:
        //throw error
        return false;
    }
    checkBusy(BUSY_ALL);

    restoreSelection();

    // enable events in BI
    //csc::UINT32 bi_event_cfg(readReg(0x00D4));
    // TBD - need to remove after FPGA support read/mask register on BI_BP_EVENT_CTRL
    csc::UINT32 bi_event_cfg(m_biBpEventCtrlReg);

    bi_event_cfg &= ~(1 << syncLine);
    writeReg(0x00D4, bi_event_cfg);   // ------> BI_BP_EVENT_CTRL  (Pass-thru Events 1 thru 8)

    // TBD - need to remove after FPGA support read/mask register on BI_BP_EVENT_CTRL
    m_biBpEventCtrlReg = bi_event_cfg;

    return true;
}

void CSCHDVICardImpl::disconnectAllSyncEvents()
{
    clearRoutes();
}

void CSCHDVICardImpl::updatePowerConsumption(powerConf cur_cfg, powerConf new_cfg, double newval, bool connecting, bool disconnecting, bool needToSubtractPowerForSlave)
{
    vector<csc::UINT32>::iterator itChan;
	double func_substract = 0;
    double func_add = 0;
/*	
	printf("updatePowerConsumption: %s -> %s :: %13.9f [%d:%d - %d]\n",
		(POWER_FI == cur_cfg) ? "POWER_FI" :
			(POWER_FI_RANGE == cur_cfg) ? "POWER_FI_RANGE" :
				(POWER_FV == cur_cfg) ? "POWER_FV" :
					(POWER_PAS == cur_cfg) ? "POWER_FV" : "UNKNOWN",
		(POWER_FI == new_cfg) ? "POWER_FI" :
			(POWER_FI_RANGE == new_cfg) ? "POWER_FI_RANGE" :
				(POWER_FV == new_cfg) ? "POWER_FV" :
					(POWER_PAS == new_cfg) ? "POWER_FV" : "UNKNOWN",
		newval, connecting, disconnecting, m_ActiveChannels.size());		
*/			
	
    for(itChan = m_ActiveChannels.begin(); itChan != m_ActiveChannels.end(); ++itChan)
    {
		// if the channel is not connected continue to the next channel
		bool connected;
		CSC::DMD::CSCHDVIMode groupmode;
		csc::UINT32 con, fmode, gmode, fvcontrol;
		csc::UINT32 fi_hex, fi_rng_hex;
		csc::UINT32 hex_src, hex_snk;
		double icl_source, icl_sink, icl_power;
		double fi_value, irange;
		bool gang_slave;
		
		double chan_substract = 0;
		double chan_add = 0;
    
		getAdminRegChannel(*itChan, CSCHDVI_VIS_Mode, con);
		getAdminRegChannel(*itChan, CSCHDVI_VIS_RTDACControl, gmode);	
		getAdminRegChannel(*itChan, CSCHDVI_VIS_ForceVoltage, fvcontrol);
		getAdminRegChannel(*itChan, CSCHDVI_VIS_RTDACForce1Value, fi_hex);
		getAdminRegChannel(*itChan, CSCHDVI_VIS_CMRRAdjust, fi_rng_hex);
		getAdminRegChannel(*itChan, CSCHDVI_VIS_ICLSource, hex_src);
		getAdminRegChannel(*itChan, CSCHDVI_VIS_ICLSink, hex_snk);
		
		switch(fi_rng_hex & 0x7)
		{
			case 0:	irange = VIS_IRANGE_15uA;		break;
			case 1:	irange = VIS_IRANGE_125uA;		break;
			case 2:	irange = VIS_IRANGE_1mA;		break;
			case 3:	irange = VIS_IRANGE_8mA;		break;
			case 4:	irange = VIS_IRANGE_128mA;		break;
			case 5:
			default:
					irange = VIS_IRANGE_256mA;		break;
		}
		
		fi_value = VIS_hex2doubleI(fi_hex, irange);
		icl_source = (((double)hex_src) / 65535) * VIS_IRANGE_1024mA;
		icl_sink =  (((double)hex_snk) / 65535) * VIS_IRANGE_1024mA;
		icl_power = fmax(fabs(icl_source),fabs(icl_sink));
		groupmode = ((gmode & 0x0300) == 0x0100) ? CSC::DMD::HDVI_VIS : CSC::DMD::HDVI_PAS;
		fmode = con & 0x1;
		gang_slave = (0x1 == (fvcontrol & 0x7));
		
		if(CSC::DMD::HDVI_PAS == groupmode)
		{
			connected = ((con & 0x4000) == 0x4000);			
		}
		else
		{
			connected = ((con & 0x40) == 0x40);
		}
		if (needToSubtractPowerForSlave && disconnecting) {
			connected = true;
		}
		
		// calculate the current power consumption of the channel
		switch(cur_cfg)
		{
			case POWER_FI:
				if(CSC::DMD::HDVI_VIS == groupmode) // VIS
				{
					if((1 == fmode) && (POWER_FI == new_cfg) && (!gang_slave)) // FI mode but not a gang slave
					{
						if((connected || connecting) && !disconnecting)
						{
							chan_add += fabs(newval);
						}
						if(connected)
						{
							chan_substract += fabs(fi_value);
						}
					}
					else // FV mode or a gang slave
					{
						if(POWER_FV == new_cfg)
						{
							if((connected || connecting) && !disconnecting)
							{
								chan_add += fabs(newval);
							}
							if(connected)
							{
								chan_substract += fabs(fi_value);
							}
						}
						else
						{
							// if we are connecting, update the power accordingly
							if(connecting)
							{
								chan_add += icl_power;
							}
							if(disconnecting)
							{
								chan_substract += icl_power;
							}
						}
					}
				}
				else
				{
					// if we are connecting, update the power accordingly
					if(connecting)
					{
						chan_add += PAS_POWER_CONSUMPTION;
					}
					if(disconnecting)
					{
						chan_substract += PAS_POWER_CONSUMPTION;
					}
				}
				break;
			case POWER_FI_RANGE:
				if(CSC::DMD::HDVI_VIS == groupmode) // VIS
				{
					if((1 == fmode) && (!gang_slave)) // FI mode but not a gang slave
					{
						if((connected || connecting) && !disconnecting)
						{
							if(connected)
							{
								chan_substract += fabs(fi_value);
							}
							
							chan_add += fabs(VIS_hex2doubleI(fi_hex, newval));
						}
					}
				}
				// nothing to do for FV mode or PAS
				break;
			case POWER_FV:
				if(CSC::DMD::HDVI_VIS == groupmode) // VIS
				{
					if((0 == fmode) || gang_slave) // FV mode or gang slave
					{
						if((connected || connecting) && !disconnecting)
						{
							chan_add += fabs(newval);
						}
						if(connected)
						{
							chan_substract += icl_power;
						}
					}
					else // FI mode
					{
						// if we are connecting, update the power accordingly
						if(connecting)
						{
							chan_add += fabs(fi_value);
						}
						if(disconnecting)
						{
							chan_substract += fabs(fi_value);
						}
					}
				}
				else
				{
					// if we are connecting, update the power accordingly
					if(connecting)
					{
						chan_add += PAS_POWER_CONSUMPTION;
					}
					if(disconnecting)
					{
						chan_substract += PAS_POWER_CONSUMPTION;
					}
				}
			break;
			case POWER_PAS:
				if(CSC::DMD::HDVI_PAS == groupmode) // VIS
				{
					if((connected || connecting) && !disconnecting)
					{
						chan_add += PAS_POWER_CONSUMPTION;
					}
					if (connected)
					{
						chan_substract += PAS_POWER_CONSUMPTION;
					}
				}
				else
				{
					if(connecting)
					{
						if((0 == fmode) || gang_slave) // FV mode or gang slave
						{
							chan_add += icl_power;
						}
						else // FI Mode
						{
							chan_add += fabs(fi_value);
						}
					}
					if(disconnecting)
					{
						if((0 == fmode) || gang_slave) // FV mode or gang slave
						{
							chan_substract += icl_power;
						}
						else // FI Mode
						{
							chan_substract += fabs(fi_value);
						}
					}
				}
			break;
			default:
			break;
		}
		
		//printf("Chan %d: sub: %13.9f  add: %13.9f [%d - %d]\n", *itChan, chan_substract, chan_add, connected, gang_slave);
		
		func_add += chan_add;
		func_substract += chan_substract;
	}
    double old = m_PowerConsumption;
	m_PowerConsumption = m_PowerConsumption - func_substract + func_add;
    
    if(SHOW_POWERCONSUMPTION)
        printf("PowerConsumption: %13.9f - %13.9f + %13.9f = %13.9f\n", old, func_substract, func_add, m_PowerConsumption);
    
    if(!m_OverridePowerConsumption && (m_PowerConsumption > MAX_POWER_CONSUMPTION))
    {
        printf("Exceeded Power Consumption: %12.9f\n", m_PowerConsumption);
        CSCErrorHardwareFailureException e("CSCHDVICardImpl => Exceeding maximum power consumption!");
        e.setFormattedMessage(e.getFormat(), "turning on the VIS channel: Exceeding the maximum power consumption!");
        THROW_FORMAT(e);
    }
}

void CSCHDVICardImpl::VISWrite(const csc::UINT32 address, const csc::UINT32 data, const csc::UINT32 mask)
{
//    if (!m_DoHardwareRead) 
//    {
//        setAdminReg(m_CurrentSelection, address, data, mask);
//    }
    
    // some registers need to be shadowed because they cant be read back
    switch(address)
    {
        case CSCHDVI_VIS_StartMeasurement:
            setAdminReg(m_CurrentSelection, address, data, mask);
            break;
        case CSCHDVI_SW_LIMITVHI:
        case CSCHDVI_SW_LIMITVLO:
        case CSCHDVI_SW_LIMITIHI:
        case CSCHDVI_SW_LIMITILO:
        case CSCHDVI_SW_VISSELECT:
//        case CSCHDVI_SW_PASBASELINE_INTERVAL:
		case CSCHDVI_SW_DIFFPAIR:
            setAdminReg(m_CurrentSelection, address, data, mask);
            // return since these addresses are SW only and not valid HW addresses
            return;
        default:
            // always update the shadows
            setAdminReg(m_CurrentSelection, address, data, mask);
            break;
    }
    
    writeReg(address, data);
}

csc::UINT32 CSCHDVICardImpl::VISRead(const csc::UINT32 address)
{
    csc::UINT32 data = 0;
    if ((!m_DoHardwareRead) && getAdminReg(m_CurrentSelection, address, data))
    {
        return data;
    }
    
    checkBusy(BUSY_ALL);
    
    // some registers just cant be read back, try the shadows
    switch(address)
    {
        case CSCHDVI_VIS_StartMeasurement:
            if(getAdminReg(m_CurrentSelection, address, data))
                return data;
            break;
        case CSCHDVI_SW_LIMITVHI:
        case CSCHDVI_SW_LIMITVLO:
        case CSCHDVI_SW_LIMITIHI:
        case CSCHDVI_SW_LIMITILO:
        case CSCHDVI_SW_VISSELECT:
//        case CSCHDVI_SW_PASBASELINE_INTERVAL:
		case CSCHDVI_SW_DIFFPAIR:
            getAdminReg(m_CurrentSelection, address, data);
            // return since these addresses are SW only and not valid HW addresses
            return data;
        default:
            break;
    }
    
    return readReg(address);
}

void CSCHDVICardImpl::setAdminReg(const csc::UINT32 grpID, const csc::UINT32 address, const csc::UINT32 value, const csc::UINT32 mask)
{
    csc::UINT32* pItem;
    csc::UINT32 myMask = mask;
	std::vector<csc::UINT32>::iterator itChan;

    for(itChan = m_ActiveChannels.begin(); itChan != m_ActiveChannels.end(); ++itChan)
    {
        if(*itChan >= HDVI_NUMBEROFCHANNELS)
        {
		    char msg[256];
            CSCErrorHDVI_Internal e("");
            sprintf(msg, "Illegal channelnumber while trying to update the shadows: %d!",*itChan);
            e.setFormattedMessage(e.getFormat(), msg);
            THROW_FORMAT(e);
        }
        switch(address)
        {
            case CSCHDVI_VIS_VoltageClamps:         pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulVoltageClamps);    break;
            case CSCHDVI_VIS_MeasurementUnit:       pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulMeasurementUnit);  break;
            case CSCHDVI_VIS_CMRRAdjust:            pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulIRange);           break;
            case CSCHDVI_VIS_ForceVoltage:          pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulForceVoltage);     break;
            case CSCHDVI_VIS_MonitorFeedback:       pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulMonitorFeedback);  break;
            case CSCHDVI_VIS_Mode:                  pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulMode);             break;
            case CSCHDVI_VIS_ForceSence:            pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulForceSense);       break;
            case CSCHDVI_VIS_SlewRateOptions:       pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulSlewRate);         break;
            case CSCHDVI_VIS_KelvinClampAlarms:     pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulKelvinClampsAlarm);break;
            case CSCHDVI_VIS_TemperatureAlarm:      pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulTemperatureAlarm); break;
            case CSCHDVI_VIS_AlarmControl:          pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulAlarmControl);     break;
            case CSCHDVI_VIS_RTDACRangeSel:         pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulRTDACRange);       break;
            case CSCHDVI_VIS_RTDACControl:          pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulRTDACControl);     break;
            case CSCHDVI_VIS_RTDACForce0Value:      pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulDACForce0Value);   break;
            case CSCHDVI_VIS_RTDACForce1Value:      pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulDACForce1Value);   break;
            case CSCHDVI_VIS_ICLSource:             pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulIClampSource);     break;
            case CSCHDVI_VIS_ICLSink:               pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulIClampSink);       break;
            case CSCHDVI_VIS_VCLSource:             pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulVClampHigh);       break;
            case CSCHDVI_VIS_VCLSink:               pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulVClampLow);        break;
            case CSCHDVI_VIS_StartMeasurement:      pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulStartMeasurement); break;
            case CSCHDVI_VIS_Measurement_Config:  	pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulMeasurementConfig);break;
			case CSCHDVI_Temp_Alarm_Control:		pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulTempAlarmControl); break;
			case CSCHDVI_VIS_TestCommand:           pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulStartMeasurement); break;
//            case CSCHDVI_VIS_TestCommand:           
//                pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulTestCommand);
//                myMask = myMask & 0x00B7;
//                break;
            case CSCHDVI_VIS_Relays:                pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulRelays);           break;
            case CSCHDVI_VIS_WaveBufStart:          pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulWaveBufferStart);  break;
            case CSCHDVI_VIS_WaveBufEnd:            pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulWaveBufferStop);   break;
            case CSCHDVI_VIS_Events:                pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulEventControl);     break;
            case CSCHDVI_VIS_MeasBufControl:        pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulMeasBufControl);   break;
            case CSCHDVI_VIS_DACCorrection:         pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulDACCorrection);    break;
            case CSCHDVI_SW_LIMITVHI:               pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulLimitVHi);         break;
            case CSCHDVI_SW_LIMITVLO:               pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulLimitVLo);         break;
            case CSCHDVI_SW_LIMITIHI:               pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulLimitIHi);         break;
            case CSCHDVI_SW_LIMITILO:               pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulLimitILo);         break;
            case CSCHDVI_SW_VISSELECT:              pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulVISSelect);        break;
//            case CSCHDVI_SW_PASBASELINE_INTERVAL:   pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulPASBaselineInterval); break;
			case CSCHDVI_SW_DIFFPAIR:				pItem = &(m_ChannelInfo[*itChan].m_RegAdminVIS.m_ulDiffPair);         break;
            default:
                    return;
        }
        if(*pItem == 0xDEADBABE)
		{
			*pItem = 0;
		}

        *pItem &= ~myMask;
        *pItem |= value;
    }
}

bool CSCHDVICardImpl::getAdminReg(const csc::UINT32 grpID, const csc::UINT32 address, csc::UINT32& value)
{
    csc::UINT32 channel;
	if(m_ActiveChannels.size() == 0)
	    return false;

    // return the value of the first channel
    channel = m_ActiveChannels[0];

	return getAdminRegChannel(channel, address, value);
}

bool CSCHDVICardImpl::getAdminRegChannel(const csc::UINT32 channel, const csc::UINT32 address, csc::UINT32& value)
{
    switch(address)
    {
        case CSCHDVI_VIS_VoltageClamps:         value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulVoltageClamps;    break;
        case CSCHDVI_VIS_MeasurementUnit:       value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulMeasurementUnit;  break;
        case CSCHDVI_VIS_CMRRAdjust:            value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulIRange;           break;
        case CSCHDVI_VIS_ForceVoltage:          value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulForceVoltage;     break;
        case CSCHDVI_VIS_MonitorFeedback:       value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulMonitorFeedback;  break;
        case CSCHDVI_VIS_Mode:                  value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulMode;             break;
        case CSCHDVI_VIS_ForceSence:            value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulForceSense;       break;
        case CSCHDVI_VIS_SlewRateOptions:       value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulSlewRate;         break;
        case CSCHDVI_VIS_KelvinClampAlarms:     value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulKelvinClampsAlarm;break;
        case CSCHDVI_VIS_TemperatureAlarm:      value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulTemperatureAlarm; break;
        case CSCHDVI_VIS_AlarmControl:          value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulAlarmControl;     break;
        case CSCHDVI_VIS_RTDACRangeSel:         value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulRTDACRange;       break;
        case CSCHDVI_VIS_RTDACControl:          value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulRTDACControl;     break;
        case CSCHDVI_VIS_RTDACForce0Value:      value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulDACForce0Value;   break;
        case CSCHDVI_VIS_RTDACForce1Value:      value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulDACForce1Value;   break;
        case CSCHDVI_VIS_ICLSource:             value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulIClampSource;     break;
        case CSCHDVI_VIS_ICLSink:               value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulIClampSink;       break;
        case CSCHDVI_VIS_VCLSource:             value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulVClampHigh;       break;
        case CSCHDVI_VIS_VCLSink:               value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulVClampLow;        break;
//        case CSCHDVI_VIS_StartMeasurement:      value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulStartMeasurement; break;
//        case CSCHDVI_VIS_TestCommand:           value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulTestCommand;      break;
        case CSCHDVI_VIS_StartMeasurement:      value = 0; break;
		case CSCHDVI_VIS_Measurement_Config:  	value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulMeasurementConfig;break;
        case CSCHDVI_Temp_Alarm_Control:		value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulTempAlarmControl; break;
        case CSCHDVI_VIS_TestCommand:           value = 0; break;
        case CSCHDVI_VIS_Relays:                value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulRelays;           break;
        case CSCHDVI_VIS_WaveBufStart:          value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulWaveBufferStart;  break;
        case CSCHDVI_VIS_WaveBufEnd:            value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulWaveBufferStop;   break;
        case CSCHDVI_VIS_Events:                value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulEventControl;     break;
        case CSCHDVI_VIS_MeasBufControl:        value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulMeasBufControl;   break;
	    case CSCHDVI_VIS_DACCorrection:         value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulDACCorrection;    break;
        case CSCHDVI_SW_LIMITVHI:               value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulLimitVHi;         break;
        case CSCHDVI_SW_LIMITVLO:               value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulLimitVLo;         break;
        case CSCHDVI_SW_LIMITIHI:               value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulLimitIHi;         break;
        case CSCHDVI_SW_LIMITILO:               value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulLimitILo;         break;
        case CSCHDVI_SW_VISSELECT:              value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulVISSelect;        break;
//        case CSCHDVI_SW_PASBASELINE_INTERVAL:   value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulPASBaselineInterval; break;
		case CSCHDVI_SW_DIFFPAIR:				value = m_ChannelInfo[channel].m_RegAdminVIS.m_ulDiffPair;	       break;
        default:
            return false;
    }
    if(value == 0xDEADBABE)
        return false;
    else
        return true;
}

