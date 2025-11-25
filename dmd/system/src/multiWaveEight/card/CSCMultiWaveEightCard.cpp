#include "CSCMultiWaveEightCard.h"
#include "CSCMultiWaveDLog.h"
#include "CSCMultiWaveEightAlarmV5.h"
#include "CSCMultiWaveEightCALV1.h"
#include "CSCMultiWaveEightCardClock.h"
#include "CSCMultiWaveEightCardDDSV2.h"
#include "CSCMultiWaveEightCardMuxV7.h"
#include "CSCMultiWaveEightCardPmuV8.h"
#include "CSCMultiWaveEightDigitizerV4.h"
#include "CSCMultiWaveEightDMMV5.h"
#include "CSCMultiWaveEightEEPROMV5.h"
#include "CSCMultiWaveEightEventRoute.h"
#include "CSCMultiWaveEightGeneratorV4.h"
#include "CSCMultiWaveEightMemoryV5.h"
#include "CSCMultiWaveEightPartsManager.h"
#include "CSCMultiWaveEightSupplyMonitorV5.h"
#include "CSCMultiWaveEightTempSensorV5.h"
#include "CSCTesterMode.h"
#include "iomanip"
#include "fstream"
#include "iostream"
#include "map"

#include "testerbus/hwaccess/HWContext.h"       // HWContext

#include <sstream>
#include <CSCEventTypeUtils.h>
#include "UtilImpl.h"
#include <string>

using namespace CSC::DMD;
using namespace multiwave;
using namespace multiwave::extended;
using namespace multiwave::memorysimulation;
using namespace LTXC;

CSCMultiWaveEightCard::globalOfflineBoardMemory_t *CSCMultiWaveEightCard::m_globalOfflineBoardMemory = NULL;

namespace {
	csc::UINT32 latestBoardVersion = 8;
}

#define DELETE_TC(a)	if(a)\
						{\
							 delete a;\
							 a = NULL;\
						}\
						else\
						{\
							printf("Error cant delete a NULL-Pointer! (File: " __FILE__ " Line: %d)\n",__LINE__);\
						}

/**
******************************************************************************

@brief CSCMultiWaveEightCard

@param InstrumentInfo const* instInfo, csc::UINT32 slot,string resourceName

@return

*****************************************************************************/

CSCMultiWaveEightCard::CSCMultiWaveEightCard(
  Core::InstrumentInfo const * instInfo,
  csc::UINT32 slot,
  string resourceName)
: CSCCardImpBase(instInfo, slot, csc::keInstrumentType_MULTI_WAVE, resourceName),
  abstractMemoryAccess<csc::UINT32>(NULL,NULL)
{
	// ignore mixed channels is off per default
	setIgnoreMixedChannels(false);

	// activate memorymanager
	static globalOfflineBoardMemory_t multiWaveGlobalMemoryManager;
	CSCMultiWaveEightCard::m_globalOfflineBoardMemory = &multiWaveGlobalMemoryManager;

	// store online flag
	m_isOnline = CSCTesterMode::getInstance()->getTesterMode() == csc::keOnline;

	// disable blocktransfer per default (will enabled from CSCMultiWaveEightMemory.cpp (V5 >=))
 	enableBlockTransfer(false);

	// user blocktransfer is enabled by default
	enableBlockTransferUser();

	// head
	MW_LOG << "CSCMultiWaveEightCard::CSCMultiWaveEightCard" << (void*) instInfo << slot << resourceName.c_str() << MW_LOG_END;

	// set default values
	m_siteMask			= 0xffffffff;
	m_channelMask		= 0;
	m_channelMaskStore  = ~m_channelMask;
	m_slot				= slot;
	m_resourceName		= resourceName;
	m_hardwareMask		= 0;

	disableChannelMask(false, false);

	// set absolute channel adrs

	m_channelBases[0] = 0x40000;	// c0
	m_channelBases[1] = 0x48000;	// c1
	m_channelBases[2] = 0x50000;	// c2
	m_channelBases[3] = 0x58000;	// c3

	m_channelUnit = 0x60000;  // unit

	// setup registers

	m_cardRegister.BOARD_VERSION	= "m_cardRegister.BOARD_VERSION";
	m_cardRegister.BOARD_VERSION	= 0x30;

	// get board version

	csc::UINT32 boardVersion;

	readReg(m_cardRegister.BOARD_VERSION,boardVersion,0.0);
	boardVersion &= 0xff;

	// PCB revision V50+ has new registers DAC_PMU_START_DLY and ADC_PMU_START_DLY.
	// A new boardVersion (version 8) is needed to distinguish the PCB revision V50+ from revision V30 and V42
	if (boardVersion == 7) {
		const int variation = atoi(getInstrInfo().getId().variationId().c_str());
		if (variation >= 50) {
			boardVersion = 8;
		}
	}

	if (!isOnline()) // if offline set boardversion to latest
		boardVersion = latestBoardVersion;

	// set Board Version

	setBoardVersion(boardVersion);

	// set logic

	m_predefinedLogics  = new CSCMultiWaveCardPredefinedLogics(this);

	// set no floating register

	m_cardRegister.INFORMATION		= "m_cardRegister.INFORMATION";
	m_cardRegister.INFORMATION_CH0	= "m_cardRegister.INFORMATION_CH0";
	m_cardRegister.CHANNEL_MASK		= "m_cardRegister.CHANNEL_MASK";
	m_cardRegister.TEMP_SENSOR1		= "m_cardRegister.TEMP_SENSOR1";
	m_cardRegister.TEMP_SENSOR2		= "m_cardRegister.TEMP_SENSOR2";
	m_cardRegister.TEMP_SENSOR3		= "m_cardRegister.TEMP_SENSOR3";
	m_cardRegister.TEMP_SENSOR4		= "m_cardRegister.TEMP_SENSOR4";

	if (m_boardVersion >= 3) // at version 3 the is a new interface, so all non floating register are $1000 addresses higher
	{
		m_cardRegister.INFORMATION 		= 0x1034;
		m_cardRegister.INFORMATION_CH0	= 0x40034;		// ever the same
		m_cardRegister.CHANNEL_MASK 	= 0x1040;
		m_cardRegister.TEMP_SENSOR1		= 0x1100;
		m_cardRegister.TEMP_SENSOR2 	= 0x1110;
		m_cardRegister.TEMP_SENSOR3 	= 0x1120;
		m_cardRegister.TEMP_SENSOR4 	= 0x1130;
	}
	else
	{
		m_cardRegister.INFORMATION 		= 0x34;
		m_cardRegister.INFORMATION_CH0	= 0x40034;	// ever the same
		m_cardRegister.CHANNEL_MASK 	= 0x40;
		m_cardRegister.TEMP_SENSOR1		= 0x100;
		m_cardRegister.TEMP_SENSOR2 	= 0x110;
		m_cardRegister.TEMP_SENSOR3 	= 0x120;
		m_cardRegister.TEMP_SENSOR4 	= 0x130;
	}

	// logic

	if(isOnline() == false)
	{
		normalMemoryLogic<csc::UINT32> *normalLogic = getLogic()->getNormal();

		((validRegister*)m_cardRegister.INFORMATION)->setMemoryLogic(normalLogic);
		((validRegister*)m_cardRegister.INFORMATION_CH0)->setMemoryLogic(normalLogic);
		((validRegister*)m_cardRegister.BOARD_VERSION)->setMemoryLogic(normalLogic);
		((validRegister*)m_cardRegister.CHANNEL_MASK)->setMemoryLogic(normalLogic);
		((validRegister*)m_cardRegister.TEMP_SENSOR1)->setMemoryLogic(normalLogic);
		((validRegister*)m_cardRegister.TEMP_SENSOR2)->setMemoryLogic(normalLogic);
		((validRegister*)m_cardRegister.TEMP_SENSOR3)->setMemoryLogic(normalLogic);
		((validRegister*)m_cardRegister.TEMP_SENSOR4)->setMemoryLogic(normalLogic);
	}


	// check enviroment variable override anything (boardversion, onlinemode, ...)

	externalEnvironmentCheck(true);

	// set timmings

//	if(m_boardVersion >= 4)
//	{
//		mc_writeDefaultDelay = 498E-9; // 500 nms wait for writes
//		mc_writeDefaultDelay = 1E-6; // 500 nms wait for writes
//	}
//	else
//	{
//		mc_writeDefaultDelay = 5E-6; // 5 us wait for writes
//	}
	initCardParts();

	// check enviroment variable override after init of card parts
	externalEnvironmentCheck(false);

	// if block xfer is enabled its important to init the devicedriver for block xfer
	if( isBlockTransferEnabled() == true)
	{
		// TBD: need to talk to Bill
		//if( getInstrumentInfo()->initBlockTransfer(0) == false)
		//{
		//	std::cerr << "Warning: MULTI_WAVE initBlockTransfer fails, fall back to single transfer!\n";
		//	enableBlockTransfer(false);
		//}
	}
}

bool CSCMultiWaveEightCard::ignoreMixedChannels()
{
	return m_ignoreMixedChannels;
}

void CSCMultiWaveEightCard::setIgnoreMixedChannels(bool imc)
{
	m_ignoreMixedChannels = imc;
}
/**
 * setBoardVersion
 *
 * @param boardVersion	boardVersion
 *
 */

void CSCMultiWaveEightCard::setBoardVersion(csc::UINT32 boardVersion)
{
	m_boardVersion = boardVersion;

	MW_LOG << "MultiWave-Instrument-Software using Boardversion = " << m_boardVersion << " at slot = " << m_slot << MW_LOG_END;

	if (m_boardVersion > latestBoardVersion) {
		std::cout << "!! Warning, there is a Multiwave with a newer Firmware (Version = "
		          << m_boardVersion << ") at slot = " << m_slot
		          << " as the Software support, using Software for Boardversion = "
		          << latestBoardVersion  << " with this Instrument !!" << std::endl;
		m_boardVersion = latestBoardVersion;
	}
}

/**
 * initCardParts (over version)
 *
 */

void CSCMultiWaveEightCard::initCardParts()
{
	//  make cardpartsmanager, init/check register

	m_cardPartsManager  = new CSCMultiWaveCardPartsManager();
	m_register 			= new CSCMultiWaveRegister( m_cardPartsManager->getValidator() );

	// parameter for cardparts

	CSCMultiWaveCardPartsParamter_t	partsArgs[] =
	{
		CSCMultiWaveCardPartsParamter_t(MW_CARD_PARAM, variant((void*)this) ), 	// add this as card
		CSCMultiWaveCardPartsParamter_t()	// terminate
	};

	//																, VERSION 0							, VERSION 1								, VERSION 2								, VERSION 3								, VERSION 4 							, VERSION 5								, VERSION 6						, VERSION 7                     , VERSION 8

	m_pmu 			= version_cast<CSCMultiWaveCardPartsParamter_t,	CSCMultiWaveEightCardPmu			,CSCMultiWaveEightCardPmuV1				,CSCMultiWaveEightCardPmuV2				,CSCMultiWaveEightCardPmuV2				,CSCMultiWaveEightCardPmuV4				,CSCMultiWaveEightCardPmuV5 			,CSCMultiWaveEightCardPmuV5		,CSCMultiWaveEightCardPmuV7		,CSCMultiWaveEightCardPmuV8				>   (m_boardVersion,partsArgs);
    m_supplyMonitor	= version_cast<CSCMultiWaveCardPartsParamter_t, CSCMultiWaveEightCardSupplyMonitor	,CSCMultiWaveEightCardSupplyMonitorV1	,CSCMultiWaveEightCardSupplyMonitorV1	,CSCMultiWaveEightCardSupplyMonitorV3	,CSCMultiWaveEightCardSupplyMonitorV4	,CSCMultiWaveEightCardSupplyMonitorV5								>   (m_boardVersion,partsArgs);
	m_acp			= version_cast<CSCMultiWaveCardPartsParamter_t, CSCMultiWaveEightCardDigitizer		,CSCMultiWaveEightCardDigitizerV1		,CSCMultiWaveEightCardDigitizerV2		,CSCMultiWaveEightCardDigitizerV3		,CSCMultiWaveEightCardDigitizerV4																			>   (m_boardVersion,partsArgs);
	m_awg 			= version_cast<CSCMultiWaveCardPartsParamter_t, CSCMultiWaveEightCardGenerator		,CSCMultiWaveEightCardGeneratorV1		,CSCMultiWaveEightCardGeneratorV2		,CSCMultiWaveEightCardGeneratorV3		,CSCMultiWaveEightCardGeneratorV4																			>   (m_boardVersion,partsArgs);
	m_cal			= version_cast<CSCMultiWaveCardPartsParamter_t, CSCMultiWaveEightCardCAL			,CSCMultiWaveEightCardCALV1				                                																																							>   (m_boardVersion,partsArgs);
	m_dds 			= version_cast<CSCMultiWaveCardPartsParamter_t, CSCMultiWaveEightCardDDS			,CSCMultiWaveEightCardDDSV1				,CSCMultiWaveEightCardDDSV2																																									>   (m_boardVersion,partsArgs);
	m_mux 			= version_cast<CSCMultiWaveCardPartsParamter_t, CSCMultiWaveEightCardMux			,CSCMultiWaveEightCardMux				,CSCMultiWaveEightCardMux				,CSCMultiWaveEightCardMux				,CSCMultiWaveEightCardMux				,CSCMultiWaveEightCardMuxV5				,CSCMultiWaveEightCardMuxV6		,CSCMultiWaveEightCardMuxV7				>   (m_boardVersion,partsArgs);
	m_clock 		= version_cast<CSCMultiWaveCardPartsParamter_t, CSCMultiWaveEightCardClock																																																												>   (m_boardVersion,partsArgs);
	m_tempSensor 	= version_cast<CSCMultiWaveCardPartsParamter_t, CSCMultiWaveEightTempSensor			,CSCMultiWaveEightTempSensor			,CSCMultiWaveEightTempSensor			,CSCMultiWaveEightTempSensorV3			,CSCMultiWaveEightTempSensorV4			,CSCMultiWaveEightTempSensorV5										>   (m_boardVersion,partsArgs);
	m_eeprom		= version_cast<CSCMultiWaveCardPartsParamter_t, CSCMultiWaveEightEeprom				,CSCMultiWaveEightEeprom				,CSCMultiWaveEightEeprom				,CSCMultiWaveEightEepromV3				,CSCMultiWaveEightEepromV4				,CSCMultiWaveEightEepromV5											>   (m_boardVersion,partsArgs);
	m_mem			= version_cast<CSCMultiWaveCardPartsParamter_t, CSCMultiWaveEightCardMemory			,CSCMultiWaveEightCardMemory			,CSCMultiWaveEightCardMemory			,CSCMultiWaveEightCardMemory			,CSCMultiWaveEightCardMemoryV4			,CSCMultiWaveEightCardMemoryV5										>   (m_boardVersion,partsArgs);
	m_dmm			= version_cast<CSCMultiWaveCardPartsParamter_t, CSCMultiWaveEightCardDMM			,CSCMultiWaveEightCardDMM				,CSCMultiWaveEightCardDMM				,CSCMultiWaveEightCardDMMV3				,CSCMultiWaveEightCardDMMV4				,CSCMultiWaveEightCardDMMV5											>   (m_boardVersion,partsArgs);
	m_alarm			= version_cast<CSCMultiWaveCardPartsParamter_t, CSCMultiWaveEightCardAlarm			,CSCMultiWaveEightCardAlarm				,CSCMultiWaveEightCardAlarm				,CSCMultiWaveEightCardAlarmV3			,CSCMultiWaveEightCardAlarmV4			,CSCMultiWaveEightCardAlarmV5										>   (m_boardVersion,partsArgs);
    m_event			= version_cast<CSCMultiWaveCardPartsParamter_t, CSCMultiWaveEightCardEventRoute																																																											>   (m_boardVersion,partsArgs);

	// init card parts

	m_cardPartsManager->initCardsParts(this);
}

/**
 * releaseCardParts (delete all cardparts)
 *
 */

void CSCMultiWaveEightCard::releaseCardParts()
{
	DELETE_TC( m_pmu );
	DELETE_TC( m_dds);
	DELETE_TC( m_mux);
	DELETE_TC( m_clock);
	DELETE_TC( m_supplyMonitor);
	DELETE_TC( m_tempSensor);
	DELETE_TC( m_eeprom);
	DELETE_TC( m_acp);
	DELETE_TC( m_awg);
	DELETE_TC( m_mem);
	DELETE_TC( m_dmm);
	DELETE_TC( m_cal);
	DELETE_TC( m_alarm);
	DELETE_TC( m_event);

	DELETE_TC( m_cardPartsManager);
	DELETE_TC( m_register);
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightCard

@param

@return

*****************************************************************************/

CSCMultiWaveEightCard::~CSCMultiWaveEightCard()
{
	MW_LOG << "CSCMultiWaveEightCard::~CSCMultiWaveEightCard" << MW_LOG_END;

	DELETE_TC( m_predefinedLogics );

	// release card parts

	releaseCardParts();

	// release block xfer mems in device driver

	if( isBlockTransferEnabled() == true)
	{
                // TBD: need to talk to Bill
		//getInstrumentInfo()->releaseBlockTransfer();
	}
}

/**
******************************************************************************

@brief disableChannelMask

@param bool disableAdc,bool disableDac

@return

*****************************************************************************/

void CSCMultiWaveEightCard::disableChannelMask(bool disableAdc,bool disableDac)
{
	m_disableChannelMaskAdc = disableAdc;
	m_disableChannelMaskDac = disableDac;
}

/**
******************************************************************************

@brief isAdcChannelMaskDisabled

@param

@return bool

*****************************************************************************/

bool CSCMultiWaveEightCard::isAdcChannelMaskDisabled()
{
	return m_disableChannelMaskAdc;
}

/**
******************************************************************************

@brief isDacChannelMaskDisabled

@param

@return bool

*****************************************************************************/

bool CSCMultiWaveEightCard::isDacChannelMaskDisabled()
{
	return m_disableChannelMaskDac;
}

/**
******************************************************************************

@brief hardReset

@param

@return true

*****************************************************************************/

bool CSCMultiWaveEightCard::hardReset()
{
	MW_LOG << "CSCMultiWaveEightCard::hardReset" << MW_LOG_END;

	writeReg(m_cardRegister.CHANNEL_MASK , 0xf,0.0);	// all channels

	disableChannelMask(true,true);  	// disable 0x40

	csc::UINT32 signalId = 0xff; // all

	double voltage,vRange,clamp;

	// clear trigger lines
	m_event->clear();

	//---------------------------------------------------------------------------------------------
	//--------------------------------------- DMM and cal -----------------------------------------
	//---------------------------------------------------------------------------------------------
         dmm()->connect(dmm::OPEN);
         cal()->connectRes(cal::ROPEN );
         cal()->connectSense(cal::CAL_OPEN);

    //       connectDMM(slot() , dmm::OPEN);
//        connectCALRes(slot(),cal::ROPEN );
	//---------------------------------------------------------------------------------------------
	//--------------------------------------- pmu (all 8) -----------------------------------------
	//---------------------------------------------------------------------------------------------

	pmu()->setForceMode(signalId,CSC::DMD::VFIM);

	voltage = 0.0;
	vRange	= 10.0;
	pmu()->setVForce(signalId,pmu()->voltageDoubleTo32(voltage,vRange),multiwave::pmu::PMU_V15v);
	pmu()->setMultiple(signalId,1);

	double iforce = 0;
	double irange = 25E-3;
	pmu()->setIRange(signalId,multiwave::pmu::PMU_I25m);
	pmu()->setIForce(signalId, pmu()->forceDoubleTo32(iforce, irange), multiwave::pmu::PMU_I25m);

	clamp = 15.0;
	pmu()->setVClampPositive(signalId,pmu()->pclampDoubleTo32(clamp));

	clamp = -5.0;
	pmu()->setVClampNegative(signalId,pmu()->nclampDoubleTo32(clamp));
	pmu()->linkFS(signalId,true);
	pmu()->turnOff(signalId);

	//---------------------------------------------------------------------------------------------
	//------------------------------------------- dds ---------------------------------------------
	//---------------------------------------------------------------------------------------------

	double defaultDdsFreq = /*(getBoardVersion() >= 2) ? */375E6/* : 580E6*/;

	dds()->setRefFrequency(signalId,CSC::DMD::CLOCK_1,defaultDdsFreq);
	dds()->setRefFrequency(signalId,CSC::DMD::CLOCK_2,defaultDdsFreq);

	dds()->powerUpRefClock(signalId,CSC::DMD::CLOCK_1,true);
	dds()->powerUpRefClock(signalId,CSC::DMD::CLOCK_2,true);
	dds()->enableRefClock(signalId,CSC::DMD::CLOCK_1,true);
	dds()->enableRefClock(signalId,CSC::DMD::CLOCK_2,true);

	disableChannelMask(true,false);


	//---------------------------------------------------------------------------------------------
	//--------------------------------------- acp (ADC) -------------------------------------------
	//---------------------------------------------------------------------------------------------

	// comparators

	acp()->setHystEnable(signalId,CS_COMP_1,false);
	acp()->setHystEnable(signalId,CS_COMP_2,false);

	// acp mux

	mux()->connect(signalId, SIGNAL_PATH_LF,	 MUX_DISCONNECT);
	mux()->connect(signalId, SIGNAL_PATH_HF,	 MUX_DISCONNECT);
	mux()->connect(signalId, PMU_PATH,			 MUX_DISCONNECT);
	mux()->connect(signalId, CAL_BUS,			 MUX_DISCONNECT);
	mux()->connect(signalId, GND_SENSE,			 MUX_INTERN);

	// acp clock
	// To ensure that clock properly switch to LF (from HF), both HF and LF ADC clock must be running, switch should be done at 20MHz (max for LF ADC clock) and LF ADC reseted as it may have been in an unknown state.
	// Notice that LF ADC registers (OSR and LF reset) are responding only if LF ADC clock is active and valid.
	// Notice that LF ADC clock can never be turned off, (writing registers may affect something in FPGA but LF ADC is always running, feeded with programmed clock). Thus when using HF ADC with HF clock, LF AC gets same clock (may be invalid for its range) and may end up in unknown invalid state.
	double const defaultPllFreq(defaultDdsFreq * 10.0);
	unsigned const divider(static_cast<unsigned>(defaultPllFreq / 20e6 + 0.5));
	clock()->setClockDivider(signalId, CSC::DMD::CLOCK_1, divider);
	clock()->setClockEnable(signalId, true);
	clock()->enableOutputClock(signalId, false);
	wait(2e-6); // give time for enable to propogate to IC; replace by blocking read (wait(reg tag is not the same))
	acp()->setHfClock(signalId, true); // make sure HF clock is enabled
	acp()->clockPath(signalId, LOW_FREQUENCY, false); // must be called prior to setLfClock(true)
	acp()->setLfClock(signalId, true);

	acp()->resetLf(signalId); // LF ADC may have been in an unknown state, thus reset it
	wait(1e-3); // replace by blocking read (wait(reg tag is not the same))
	// after reset, reinit LF ADC registers (LF ADC clock being active and valid)
	acp()->powerUpLf(signalId, true);
	acp()->setLfOSRMode(signalId, 4, 1, 2); // osr=8, fully
	wait(10e-3); // blocking read (wait(reg tag is not the same)) + wait

	// acp filter/...
	acp()->clearSampleCount(signalId);
	acp()->setLfRange(signalId, multiwave::digitizer::lf::R_10V,CSC::DMD::DIFFERENTIAL );
	acp()->setLfLowPassFilter(signalId,CSC::DMD::BYPASS);

	acp()->setHfRange(signalId, multiwave::digitizer::hf::R_3P33V, CSC::DMD::DIFFERENTIAL);
	acp()->setHfTermPlus(signalId,  DIG_HF_TERMINATION_50);
	acp()->setHfTermMinus(signalId, DIG_HF_TERMINATION_50);
	acp()->setHfInputTermination(signalId,CSC::DMD::SINGLE_ENDED);
	acp()->setHfLowPassFilter(signalId, CSC::DMD::BYPASS);

	acp()->clockPath(signalId, LOW_FREQUENCY, true); // clear adc lf path for noise performance
	acp()->setLfClock(signalId, false);
	acp()->setHfClock(signalId, false);

	// trigger setup
	acp()->selectStartInput(signalId, TQ_SOFTWARE);
	acp()->selectStepTrigger(signalId, TQ_DISABLE);

	//---------------------------------------------------------------------------------------------
	//--------------------------------------- awg (DAC) -------------------------------------------
	//---------------------------------------------------------------------------------------------

	disableChannelMask(false,true);

	// awg mux
	mux()->connect(signalId, SIGNAL_PATH_LF,	MUX_DISCONNECT);
	mux()->connect(signalId, SIGNAL_PATH_HF,	MUX_DISCONNECT);
	mux()->connect(signalId, PMU_PATH,		MUX_DISCONNECT);
	mux()->connect(signalId, CAL_BUS,			MUX_DISCONNECT);
	mux()->connect(signalId, GND_SENSE,			MUX_INTERN);

	// trigger setup
	awg()->selectStartInput(signalId, TQ_SOFTWARE);
	awg()->selectStepTrigger(signalId, TQ_DISABLE);
	awg()->selectRampCtrl(signalId, TQ_SOFTWARE);

	// awg clock
	clock()->setClockDivider(signalId, CSC::DMD::CLOCK_2,0xff);
	clock()->setClockEnable(signalId,true);

	// awg filter/...
	awg()->setHfFilter(signalId,CSC::DMD::BYPASS);
	awg()->setHfBaseline(signalId,0,0);
	awg()->setHfRange(signalId,multiwave::generator::hf::R_0P5V);

	awg()->setLfFilter(signalId, CSC::DMD::BYPASS);
	awg()->setLfBaseline(signalId,0,0);
	awg()->setLfRange(signalId, multiwave::generator::lf::R_1P25V);

	// Force 0V at output of DAC
	CSCMultiWaveSineWave wave("_DMD_ZeroVoltDC_");
	wave.setPath(LOW_FREQUENCY);
	wave.setAmplitude(0.0);
	csc::UINT32 signalIdAwg = 0x55; // all awgs
	awg()->setLfClock(signalId, true);
	awg()->arm(signalIdAwg, &wave);
	awg()->stop(signalId);
	awg()->setLfClock(signalId, false);

	awg()->setHfClock(signalId, true);
	wave.setPath(HIGH_FREQUENCY);
	awg()->arm(signalIdAwg, &wave);
	awg()->stop(signalId);
	awg()->setHfClock(signalId, false);

	// readout eeprom caldata
	//eeprom()->readout(signalId, 2000); // fix later
	awg()->readCalDataFromEeprom(signalId);
	acp()->readCalDataFromEeprom(signalId);
	pmu()->readCalDataFromEeprom(signalId);

	// enable all
	writeReg(m_cardRegister.CHANNEL_MASK , 0,0.0);	// no channel
	disableChannelMask(false,false);
        m_hardwareMask = 0;

	return true;
}
/**
******************************************************************************

@brief getBoardVersion

@param

@return boardVersion

*****************************************************************************/

csc::UINT32 CSCMultiWaveEightCard::getBoardVersion()
{
	MW_LOG << "CSCMultiWaveEightCard::getBoardVersion" << MW_LOG_END;

	return m_boardVersion;
}

interfaceInformations_t CSCMultiWaveEightCard::getInterfaceInformations(bool floatSite)
{
	interfaceInformations_t	rInfo;
	csc::UINT32 value;
	csc::UINT32 base = floatSite==false?m_cardRegister.INFORMATION:m_cardRegister.INFORMATION_CH0; // use 0 because all other have the same values
	// revision, version

	writeReg(base, 0, 0.0);
	readReg(base, value, 0.0);

	rInfo.revision = value>>8;		//
	rInfo.version  = value & 0xff;	//

	// build

	writeReg(base, 1, 0.0);
	readReg(base, value, 0.0);

	rInfo.build = value;

	// svnVersion

	writeReg(base, 2, 0.0);
	readReg(base, value, 0.0);

	rInfo.svnVersion = value & 0x7fff;

	// svnVersionYear

	writeReg(base, 3, 0.0);
	readReg(base, value, 0.0);

	rInfo.svnVersionYear = value;

	// svnVersionDate

	writeReg(base, 4, 0.0);
	readReg(base, value, 0.0);

	rInfo.svnVersionDate = value;

	// svnVersionTime

	writeReg(base, 5, 0.0);
	readReg(base, value, 0.0);

	rInfo.svnVersionTime = value;

	// buildVersionYear

	writeReg(base, 6, 0.0);
	readReg(base, value, 0.0);

	rInfo.buildVersionYear = value;

	// buildVersionDate

	writeReg(base, 7, 0.0);
	readReg(base, value, 0.0);

	rInfo.buildVersionDate = value;

	// buildVersionTime

	writeReg(base, 8, 0.0);
	readReg(base, value, 0.0);

	rInfo.buildVersionTime = value;

	return rInfo;
}
/**
******************************************************************************

@brief setActiveDacGroup

@param csc::SignalID signalGroupId,CSCMultiWaveCardParts *part

@return bool

*****************************************************************************/

bool CSCMultiWaveEightCard::setActiveDacGroup(csc::SignalID signalGroupId,CSCMultiWaveCardParts *part)
{
	if(isDacChannelMaskDisabled() == true)
		return true;

	if(isAdcChannelMaskDisabled() == true)
		return false;

//	MW_LOG << "CSCMultiWaveEightCard::setActiveDacGroup" << (void*)signalGroupId << (void*)part << MW_LOG_END;

	m_signalId = signalGroupId;
	csc::UINT32 groupIndex = signalGroupId & 0xfffU; 	// only 12 bit valid

	if( groupIndex >= mc_MultiwaveMaxSignals)
	{
		char const message[] = "CSCMultiWaveEightCard::calculateChannelMask: Grouptableindex out of range!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	m_channelMask = m_siteMask & m_groupTable[groupIndex];

	csc::UINT32 hardwareMask = m_channelMask & 0x55;
	hardwareMask = (hardwareMask & 1) | ((hardwareMask >> 1) & 2) | ((hardwareMask >> 2) & 4)  | ((hardwareMask >> 3) & 8);

	if(!hardwareMask)
	{
		return false;
	}
	else
	{
		if ((m_channelMask & 0xaa) && part) {
		  if (!ignoreMixedChannels()) {
				std::string msg("Invalid signal (ADC Channels in a DAC Command) in Method: ");
				msg.append(part->className());
				CSCErrorMultiWaveException exc(msg);
				exc.setFormattedMessage(exc.getFormat(), msg.c_str());
				THROW_FORMAT(exc);
			}
		}

		if(m_hardwareMask != hardwareMask)
		{
	 		m_hardwareMask = hardwareMask;
			writeReg(m_cardRegister.CHANNEL_MASK , hardwareMask,0.0);
		}
		return true;
	}
}

/**
******************************************************************************

@brief setActiveAdcGroup

@param csc::SignalID signalGroupId,CSCMultiWaveCardParts *part

@return bool

*****************************************************************************/

bool CSCMultiWaveEightCard::setActiveAdcGroup(csc::SignalID signalGroupId,CSCMultiWaveCardParts *part)
{
//	MW_LOG << "CSCMultiWaveEightCard::setActiveAdcGroup" << (void*)signalGroupId << (void*)part << MW_LOG_END;

	if(isAdcChannelMaskDisabled() == true)
		return true;

	if(isDacChannelMaskDisabled() == true)
		return false;

	m_signalId = signalGroupId;
	csc::UINT32 groupIndex = signalGroupId & 0xfffU; 	// only 12 bit valid

	if( groupIndex >= mc_MultiwaveMaxSignals)
	{
		char const message[] = "CSCMultiWaveEightCard::calculateChannelMask: Grouptableindex out of range!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	m_channelMask = m_siteMask & m_groupTable[groupIndex];

	csc::UINT32 hardwareMask = (m_channelMask >> 1) & 0x55;
	hardwareMask = (hardwareMask & 1) | ((hardwareMask >> 1) & 2) | ((hardwareMask >> 2) & 4)  | ((hardwareMask >> 3) & 8);

	if(!hardwareMask)
	{
		return false;
	}
	else
	{
		if ((m_channelMask & 0x55) && part) {
		  if (!ignoreMixedChannels()) {
				std::string msg("Invalid signal (DAC Channels in a ADC Command) in Method: ");
				msg.append(part->className());
				CSCErrorMultiWaveException exc(msg);
				exc.setFormattedMessage(exc.getFormat(), msg.c_str());
				THROW_FORMAT(exc);
			}
		}

		if(m_hardwareMask != hardwareMask)
		{
	 		m_hardwareMask = hardwareMask;
			writeReg(m_cardRegister.CHANNEL_MASK , hardwareMask,0.0);
		}
		return true;
	}
}

/**
******************************************************************************

@brief calculateChannelMask

@param csc::SignalID signalGroupId

@return csc::UINT32

*****************************************************************************/

csc::UINT32 CSCMultiWaveEightCard::calculateChannelMask(csc::SignalID signalGroupId)
{
	// MW_LOG << "CSCMultiWaveEightCard::calculateChannelMask" << (void*)signalGroupId << MW_LOG_END;

	if(isAdcChannelMaskDisabled() == true || isDacChannelMaskDisabled() == true)
		return signalGroupId;

	csc::UINT32 gTableIndex = signalGroupId & 0xfff;

	if( gTableIndex >= mc_MultiwaveMaxSignals)
	{
		char const message[] = "CSCMultiWaveEightCard::calculateChannelMask: Grouptableindex out of range!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	return  m_siteMask & m_groupTable[gTableIndex];
}

/**
******************************************************************************

@brief setActiveGroup

@param csc::SignalID signalGroupId

@return

*****************************************************************************/

void CSCMultiWaveEightCard::setActiveGroup(csc::SignalID signalGroupId)
{
	if(isAdcChannelMaskDisabled() == true || isDacChannelMaskDisabled() == true)
		return;

//	MW_LOG << "CSCMultiWaveEightCard::setActiveGroup" << (void*)signalGroupId << MW_LOG_END;

	m_signalId = signalGroupId;
	csc::UINT32 groupIndex = signalGroupId & 0xfff; 	// only 8 bit valid

	if( groupIndex >= mc_MultiwaveMaxSignals)
	{
		char const message[] = "CSCMultiWaveEightCard::setActiveGroup: Grouptableindex out of range!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	m_channelMask = m_siteMask & m_groupTable[groupIndex];

	if(m_channelMaskStore != m_channelMask)
	{
	    m_channelMaskStore = m_channelMask;

		// calculate DADADADA -> 0000NNNN (N = D | A)

		csc::UINT32 hardwareMask = (m_channelMask >> 1) | m_channelMask;
		hardwareMask = (hardwareMask & 1) | ((hardwareMask >> 1) & 2) | ((hardwareMask >> 2) & 4)  | ((hardwareMask >> 3) & 8);
		m_hardwareMask = hardwareMask;
		writeReg(m_cardRegister.CHANNEL_MASK , hardwareMask,0.0);
	}
}




/**
******************************************************************************

@brief eotReset

@param

@return true

*****************************************************************************/

bool CSCMultiWaveEightCard::eotReset()
{
	MW_LOG << "CSCMultiWaveEightCard::eotReset" << MW_LOG_END;

	writeReg(m_cardRegister.CHANNEL_MASK , 0xf,0.0);	// all channels
	disableChannelMask(true,true);  	// disable 0x40
	csc::UINT32 signalId = 0xff; // all


	//---------------------------------------------------------------------------------------------
	//--------------------------------------- pmu (all 8) -----------------------------------------
	//---------------------------------------------------------------------------------------------

	pmu()->linkFS(signalId,true);
	pmu()->turnOff(signalId);

	//---------------------------------------------------------------------------------------------
	//--------------------------------------- acp (ADC) -------------------------------------------
	//---------------------------------------------------------------------------------------------
	acp()->stop(signalId);
	acp()->clearSampleCount(signalId);
    	acp()->setLfClock(signalId ,false);
    	acp()->setHfClock(signalId ,false);


	//---------------------------------------------------------------------------------------------
	//--------------------------------------- awg (DAC) -------------------------------------------
	//---------------------------------------------------------------------------------------------

	disableChannelMask(false,true);
	awg()->setHfBaseline(signalId,0,0);
	awg()->setLfBaseline(signalId,0,0);
	awg()->stop(signalId);
	awg()->setLfClock(signalId ,false);
	awg()->setHfClock(signalId ,false);

	// comparators

	acp()->setHystEnable(signalId,CS_COMP_1,false);
	acp()->setHystEnable(signalId,CS_COMP_2,false);


	//---------------------------------------------------------------------------------------------
	//------------------------------------------- mux ---------------------------------------------
	//---------------------------------------------------------------------------------------------

	mux()->connect(signalId, SIGNAL_PATH_LF,	 MUX_DISCONNECT);
	mux()->connect(signalId, SIGNAL_PATH_HF,	 MUX_DISCONNECT);
	mux()->connect(signalId, PMU_PATH,		 MUX_DISCONNECT);
	mux()->connect(signalId, CAL_BUS,		 MUX_DISCONNECT);
	mux()->connect(signalId, GND_SENSE,		 MUX_INTERN);

	mux()->connect(signalId, SIGNAL_PATH_LF,	MUX_DISCONNECT);
	mux()->connect(signalId, SIGNAL_PATH_HF,	MUX_DISCONNECT);
	mux()->connect(signalId, PMU_PATH,		MUX_DISCONNECT);
	mux()->connect(signalId, CAL_BUS,		MUX_DISCONNECT);
	mux()->connect(signalId, GND_SENSE,		MUX_INTERN);

	// enable all

	writeReg(m_cardRegister.CHANNEL_MASK , 0,0.0);	// no channel
	disableChannelMask(false,false);
    m_hardwareMask = 0;

	return true;
}



/**
******************************************************************************

@brief eot

@param

@return

*****************************************************************************/

void CSCMultiWaveEightCard::eot()
{
	MW_LOG << "CSCMultiWaveEightCard::eot" << MW_LOG_END;

	eotReset();
}

void CSCMultiWaveEightCard::eos()
{
	MW_LOG << "CSCMultiWaveEightCard::eos" << MW_LOG_END;


}

/**
******************************************************************************

@brief sot

@param

@return

*****************************************************************************/

void CSCMultiWaveEightCard::sot()
{
	MW_LOG << "CSCMultiWaveEightCard::sot" << MW_LOG_END;
}

/**
******************************************************************************

@brief loadInit

@param

@return

*****************************************************************************/

void CSCMultiWaveEightCard::loadInit()
{
	MW_LOG << "CSCMultiWaveEightCard::loadInit" << MW_LOG_END;

	// cleanup memory manager
	/*for (unsigned int cdx = 0; cdx < mc_virtualChannelCount ; ++cdx) {
		CSCMultiWaveMemoryManager *mm = getMemoryManager(cdx);
		vector<CSCMultiWaveMemoryInfo> mInfoVector = mm->getMemoryInformations();
		for (unsigned int idx = 0, ilen(mInfoVector.size()); idx < ilen; ++idx) {
			CSCMultiWaveMemoryInfo mInfo = mInfoVector[idx];
			std::string waveName = mInfo.getName();

			cout << "CSCMultiWaveEightCard::hardReset: Free wave " << waveName << endl;

			mm->free(waveName);
		}
	}*/
}

/**
******************************************************************************

@brief getChannelAddress

@param unsigned int i

@return csc::UINT32

*****************************************************************************/

csc::UINT32 CSCMultiWaveEightCard::getChannelAddress(unsigned int i)
{
	MW_LOG << "CSCMultiWaveEightCard::getChannelAddress" << i << MW_LOG_END;

	if(i>=mc_realChannelCount)
	{
		char const message[] = "CSCMultiWaveEightCard::getChannelAddress: Invalid index!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	return m_channelBases[i];
}

/**
******************************************************************************

@brief getChannelUnit

@param

@return csc::UINT32

*****************************************************************************/

csc::UINT32 CSCMultiWaveEightCard::getChannelUnit()
{
	MW_LOG << "CSCMultiWaveEightCard::getChannelUnit" << MW_LOG_END;

	return m_channelUnit;
}

/**
******************************************************************************

@brief getChannelAddressBy8Channel

@param csc::UINT32 channel8

@return csc::UINT32

*****************************************************************************/

csc::UINT32 CSCMultiWaveEightCard::getChannelAddressBy8Channel(csc::UINT32 channel8)
{
	MW_LOG << "CSCMultiWaveEightCard::getChannelAddressBy8Channel" << channel8 << MW_LOG_END;

	return getChannelAddress(channel8 >> 1);
}

/**
******************************************************************************

@brief isChannelAdc

@param csc::UINT32 channel8

@return bool

*****************************************************************************/

bool CSCMultiWaveEightCard::isChannelAdc(csc::UINT32 channel8)
{
	MW_LOG << "CSCMultiWaveEightCard::isChannelAdc" << channel8 << MW_LOG_END;

	if(channel8 >= mc_virtualChannelCount)
	{
		char const message[] = "CSCMultiWaveEightCard::isChannelAdc: Channel to high!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	return ((channel8 & 1))?true:false;
}

/**
******************************************************************************

@brief isChannelDac

@param csc::UINT32 channel8

@return bool

*****************************************************************************/

bool CSCMultiWaveEightCard::isChannelDac(csc::UINT32 channel8)
{
	MW_LOG << "CSCMultiWaveEightCard::isChannelDac" << channel8 << MW_LOG_END;

	return !isChannelAdc(channel8);
}

/**
******************************************************************************

@brief bitString

@param csc::UINT32 value

@return std::string

*****************************************************************************/

std::string CSCMultiWaveEightCard::bitString(csc::UINT32 value)
{
	std::ostringstream oss;
	oss << "(" << value << ")b'";
	for (int i = 31; i >= 0; --i)
	{
		if (!((i + 1) & 0x7))
			oss << " ";
		oss << ((value >> i) & 1);
	}

	return oss.str();
}

/**
******************************************************************************

@brief loadSignalMap

@param char *&data, csc::UINT32 width,csc::UINT32 depth

@return bool

*****************************************************************************/

bool CSCMultiWaveEightCard::loadSignalMap(char *&data, csc::UINT32 width,csc::UINT32 depth)
{
	MW_LOG  << "CSCMultiWaveEightCard::loadSignalMap for "  << (void*)this <<  " at slot= " << m_slot << " (" << (void*)data << "," << width <<  "," << depth <<  ");" << MW_LOG_END;

	m_signalId = 0xffffffff;	// clear

	if(depth > mc_MultiwaveMaxSignals)	// to much ?
	{
		std::cerr << "CSCMultiWaveEightCard::loadSignalMap fails, depth to high " << depth << " (max. " << mc_MultiwaveMaxSignals << ")!" << std::endl;
		return false;
	}

	if(width != mc_MultiWaveMaxSignalWidth)
	{
		std::cerr << "CSCMultiWaveEightCard::loadSignalMap fails, width wrong " << width << " (max. " << mc_MultiWaveMaxSignalWidth << ")!" << std::endl;
		return false;
	}

	unsigned char* src  = (unsigned char*) data;

	for (csc::UINT32 i = 0; i < depth; ++i)
	{
		csc::UINT32 value = 0;

		memcpy(&value,src,width);	// copy
		src+=width;					// increment

		if (value)
		{
			MW_LOG  << i << "	-> " << bitString(value) << "\n" << MW_LOG_END;
			// printf("%4.4ld -> %s\n",i,bitString(value).c_str());
		}

		//m_groupTable.push_back(value);
		m_groupTable[i] = value;
	}

	return true;
}

/**
******************************************************************************

@brief updateHWPinGrp 

@param char *&data, csc::UINT32 width,csc::UINT32 depth, csc::UINT32 grpID

@return bool

*****************************************************************************/

bool CSCMultiWaveEightCard::updateHWPinGrp(char *&data, csc::UINT32 width,csc::UINT32 depth, csc::UINT32 grpID )
{
	MW_LOG  << "CSCMultiWaveEightCard::updateHWPinGrp for "  << (void*)this <<  " at slot= " << m_slot << " (" << (void*)data << "," << width <<  "," << depth <<  ");" << MW_LOG_END;

	//m_signalId = 0xffffffff;	// clear

	if(depth > mc_MultiwaveMaxSignals)	// to much ?
	{
		std::cerr << "CSCMultiWaveEightCard::updateHWPinGrp fails, depth to high " << depth << " (max. " << mc_MultiwaveMaxSignals << ")!" << std::endl;
		return false;
	}

	if(width != mc_MultiWaveMaxSignalWidth)
	{
		std::cerr << "CSCMultiWaveEightCard::updateHWPinGrp fails, width wrong " << width << " (max. " << mc_MultiWaveMaxSignalWidth << ")!" << std::endl;
		return false;
	}

    grpID = grpID & 0xfff;
	unsigned char* pSrc  = (unsigned char*) data;
    pSrc = pSrc + (width * grpID );
    csc::UINT32 value = 0;
    memcpy(&value,pSrc,width);	
    m_groupTable[grpID] = value;

    if (value)
    {
			MW_LOG  << grpID << "	-> " << bitString(value) << "\n" << MW_LOG_END;
			// printf("%4.4ld -> %s\n",i,bitString(value).c_str());
    }

	return true;
}


/**
******************************************************************************

@brief loadSiteMap

@param char *data, csc::UINT32 width,csc::UINT32 depth

@return bool

*****************************************************************************/

bool CSCMultiWaveEightCard::loadSiteMap(char *data, csc::UINT32 width,csc::UINT32 depth)
{
	MW_LOG << "CSCMultiWaveEightCard::loadSiteMap" << (void*)data << width << depth << MW_LOG_END;

	 m_signalId = 0xffffffff;	// clear

	 if(depth > mc_MultiwaveMaxSiteData)	// to much ?
	 {
	 	std::cerr << "CSCMultiWaveEightCard::loadSiteMap fails, depth to high " << depth << " (max. " << mc_MultiwaveMaxSiteData << ")!" << std::endl;
	 	return false;
	 }

	 if(width != mc_MultiWaveMaxSignalWidth)
	 {
	 	std::cerr << "CSCMultiWaveEightCard::loadSiteMap fails, width wrong " << width << " (max. " << mc_MultiWaveMaxSiteWidth << ")!" << std::endl;
	 	return false;
	 }

	 unsigned char* src  = (unsigned char*) data;

	  for (csc::UINT32 i = 0; i < depth; ++i)
	 {
	 	csc::UINT32 value = 0;

		memcpy(&value,src,width);	// copy
		src+=width;					// increment

		m_siteTable[i] = value;
		MW_LOG << "  m_siteTable[" << i << "]=" << bitString(m_siteTable[i]) << MW_LOG_END;
	 }

	 return true;
}

/**
******************************************************************************

@brief setQualifySite

@param int siteCount,  csc::UINT32 *qualifiedSiteBits

@return bool

*****************************************************************************/

bool CSCMultiWaveEightCard::setQualifySite(int siteCount,  csc::UINT32 *qualifiedSiteBits)
{
	MW_LOG << "CSCMultiWaveEightCard::setQualifySite" << siteCount << " sites=" << bitString(*qualifiedSiteBits) << MW_LOG_END;

	 m_signalId  = 0xffffffff;	// clear
	 m_siteCount = siteCount;	// set site Count
	 m_siteMask  = 0;

	 memcpy(m_qualSites,qualifiedSiteBits,8 * sizeof(csc::UINT32));

 	int actualCount = 0;
	// there is a maximum of 8 sites per each card
	for (int ii = 0; (ii < siteCount) && (actualCount < 8); ++ii) {
		// (ii >> 5) (same as ii/32) and (ii & 0x1F) (same as ii%32) are for checking by 32 bits words
		// m_siteTable[ii] == 0 means this site is not loaded on this card
		// skip sites that are already accounted for
		if ((qualifiedSiteBits[ii >> 5] & (1 << (ii & 0x1F))) && m_siteTable[ii] &&
		    (m_siteMask & m_siteTable[ii]) != m_siteTable[ii]) {
			m_siteMask |= m_siteTable[ii];
			++actualCount;
		}
	}

	MW_LOG << "  actualCount=" << actualCount << " siteMask=" << bitString(m_siteMask) << MW_LOG_END;
	 return true;
}

bool CSCMultiWaveEightCard::updateQualifySite(int siteCount,  int wordOffset, int wordCount, csc::UINT32 *qualifiedSiteBits)
{
	MW_LOG << "CSCMultiWaveEightCard::updateQualifySite" << siteCount << " wordOffset=" << wordOffset << " wordCount=" << wordCount << " sites=" << bitString(*qualifiedSiteBits) << MW_LOG_END;

	 m_signalId  = 0xffffffff;	// clear
	 m_siteCount = siteCount;	// set site Count
	 m_siteMask  = 0;

	 memcpy(&m_qualSites[wordOffset], &qualifiedSiteBits[wordOffset], wordCount  * sizeof(csc::UINT32));

 	int actualCount = 0;
	// there is a maximum of 8 sites per each card
	for (int ii = 0; (ii < siteCount) && (actualCount < 8); ++ii) {
		// (ii >> 5) (same as ii/32) and (ii & 0x1F) (same as ii%32) are for checking by 32 bits words
		// m_siteTable[ii] == 0 means this site is not loaded on this card
		// skip sites that are already accounted for
		if ((qualifiedSiteBits[ii >> 5] & (1 << (ii & 0x1F))) && m_siteTable[ii] &&
		    (m_siteMask & m_siteTable[ii]) != m_siteTable[ii]) {
			m_siteMask |= m_siteTable[ii];
			++actualCount;
		}
	}

	MW_LOG << "  actualCount=" << actualCount << " siteMask=" << bitString(m_siteMask) << MW_LOG_END;
	 return true;
}

/**
******************************************************************************

@brief getSlot

@param csc::UINT32 &slot

@return

*****************************************************************************/

void CSCMultiWaveEightCard::getSlot(csc::UINT32 &slot)
{
	slot = m_slot; // initialize prior to read
	MW_LOG << "CSCMultiWaveEightCard::getSlot" << slot << MW_LOG_END;
}
/**
******************************************************************************

@brief getMemoryManager

@param unsigned int p

@return CSCMultiWaveMemoryManager

*****************************************************************************/

CSCMultiWaveMemoryManager *CSCMultiWaveEightCard::getMemoryManager(unsigned int p)
{
	MW_LOG << "CSCMultiWaveEightCard::getMemoryManager" << p << MW_LOG_END;

	if(p>=mc_virtualChannelCount)
	{
		char const message[] = "CSCMultiWaveEightCard::getMemoryManager: Invalid Memorymanager index!";
		CSCErrorMultiWaveException e(message);
		e.setFormattedMessage(e.getFormat(), message);
		THROW_FORMAT(e);
	}

	return  &m_memoryManagers[p];
}

void CSCMultiWaveEightCard::routeEvents(

const std::map<const CSCEvent, csc::RouteID, CSCEvent> &mapEvents ,	// events to set
const std::set<csc::UINT32> &setEventLines , 						// enventlines to set
std::multimap<csc::UINT32, const CSCEvent*>	&mapConnections 		// connections (return)

										)
{
	// lines

	MW_LOG << "CSCMultiWaveEightCard::routeEvents: Lines: " << MW_LOG_END;

	for (std::set<csc::UINT32>::const_iterator lineItr(setEventLines.begin()), lineEnd(setEventLines.end()); lineItr != lineEnd; ++lineItr)
	{
		csc::UINT32 line = *lineItr;
		MW_LOG << " " << line << MW_LOG_END;
	}

	csc::UINT32 routeLine = *setEventLines.begin();	// user ever the first

	// route

	MW_LOG << "CSCMultiWaveEightCard::routeEvents: Route Events: " << MW_LOG_END;

	std::map<const CSCEvent, csc::RouteID, CSCEvent>::const_iterator evtItr(mapEvents.begin());
	std::map<const CSCEvent, csc::RouteID, CSCEvent>::const_iterator const evtEnd(mapEvents.end());
	for (; evtItr != evtEnd; ++evtItr)
	{
		const CSCEvent &event 	= evtItr->first;
		csc::RouteID   routeId  = evtItr->second;

		MW_LOG << 	" Event = " << CSCEventTypeUtils::getEventTypeName(event.getEventType()) <<
					" Source = " << CSCEventTypeUtils::isSrcEventType(event.getEventType()) <<
					" Channel = " << (int)event.getChannel() <<
					" RouteID=" << routeId <<  MW_LOG_END;


		if(CSCEventTypeUtils::isSrcEventType( event.getEventType()) == true) // its a source
		{
			m_event->setSource((unsigned int) event.getChannel(),routeLine,event.getEventType());
		}
		else // its a destination
		{
		    m_event->setDestination((unsigned int) event.getChannel(),routeLine,event.getEventType());
		}
	}

	// make connections / return lines

	if (!mapEvents.empty())
	{
	    // is source or destination route

		//bool isSource = CSCEventTypeUtils::isSrcEventType( mapEvents.begin()->first.getEventType() );

		for (evtItr = mapEvents.begin(); evtItr != evtEnd; ++evtItr)
		{
			const CSCEvent &event 	= evtItr->first;
			//csc::RouteID   routeId  = evtItr->second;

			// connect line to event

			mapConnections.insert(std::make_pair(routeLine, &event));
		}
	}
}

void CSCMultiWaveEightCard::clearRoutes()
{
	m_event->clear();
}

void CSCMultiWaveEightCard::connectSyncEvent(csc::Channel channel, CSC::DMD::CSCEventType eventType, int syncLine)
{
	MW_LOG << "CSCMultiWaveEightCard::connectSyncEvent: " << MW_LOG_END;

  // copied section from routeEvents()
  if (CSCEventTypeUtils::isSrcEventType(eventType)) {
    char const message[] = "CSCMultiWaveEightCard::connectSyncEvent: Error, source event not supported!";
    CSCErrorMultiWaveException exc(message);
    exc.setFormattedMessage(exc.getFormat(), message);
    THROW_FORMAT(exc);
    //m_event->setSource(static_cast<unsigned int>(channel), syncLine, eventType);
  }
  else
    m_event->setDestination(static_cast<unsigned int>(channel), syncLine, eventType);
}

void CSCMultiWaveEightCard::disconnectSyncEvent(csc::Channel channel, CSC::DMD::CSCEventType eventType, int syncLine)
{
	MW_LOG << "CSCMultiWaveEightCard::disconnectSyncEvent: " << MW_LOG_END;

  if (CSCEventTypeUtils::isSrcEventType(eventType)) {
    char const message[] = "CSCMultiWaveEightCard::disconnectSyncEvent: Error, source event not supported!";
    CSCErrorMultiWaveException exc(message);
    exc.setFormattedMessage(exc.getFormat(), message);
    THROW_FORMAT(exc);
    //m_event->setSource(static_cast<unsigned int>(channel), syncLine, eventType, true);
  }
  else
    m_event->setDestination(static_cast<unsigned int>(channel), syncLine, eventType, true);
}

void CSCMultiWaveEightCard::disconnectAllSyncEvents()
{
  clearRoutes();
}


/**
******************************************************************************

@brief writeReg

@param mw_register_t reg,unsigned int value,double time

@return

*****************************************************************************/

void CSCMultiWaveEightCard::writeReg(mw_register_t reg,csc::UINT32 value,double time)
{
	abstractMemoryAccess<csc::UINT32> *memoryLogic = (static_cast<validRegister *>(reg))->getMemoryLogic();
	if(memoryLogic)
	{
		MW_LOG << "CSCMultiWaveEightCard::writeReg: MemoryLogic '" << ((validRegister*)reg)->getMemoryLogic()->getMemoryAccessClassName() << "' to Register " << ((validRegister*)reg)->getParameter()  << MW_LOG_END;
		memoryLogic->write(reg,value);
	}
	else // direct write is bad , throw in fututre
	{
		MW_LOG << "CSCMultiWaveEightCard::writeReg: No MemoryLogic for Register " << ((validRegister*)reg)->getParameter()  << MW_LOG_END;
		write(reg,value);
	}

    if (time != 0.0) {
        Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
        reg.waitForTag(reg.getTag(static_cast<unsigned int>(time * 1.0e6)));
    }
//  else
//    wait(mc_writeDefaultDelay);
}

/**
******************************************************************************

@brief readReg

@param mw_register_t reg,unsigned int &value,double time

@return

*****************************************************************************/

void CSCMultiWaveEightCard::readReg(mw_register_t reg,csc::UINT32 &value,double time)
{

	abstractMemoryAccess<csc::UINT32> *memoryLogic = ((validRegister*)reg)->getMemoryLogic();
	if(memoryLogic)
	{
		MW_LOG << "CSCMultiWaveEightCard::readReg: MemoryLogic '" << ((validRegister*)reg)->getMemoryLogic()->getMemoryAccessClassName() << "' from Register " << ((validRegister*)reg)->getParameter()  << MW_LOG_END;
		memoryLogic->read(reg,value);
	}
	else // direct read is bad  , throw in fututre
	{
		MW_LOG << "CSCMultiWaveEightCard::readReg: No MemoryLogic for Register " << ((validRegister*)reg)->getParameter()  << MW_LOG_END;
		read(reg,value);
	}

	wait(time);
}

void CSCMultiWaveEightCard::readBlock(multiwave::mw_register_t regAddr, csc::UINT32 *dataOut, csc::UINT32 dataCount, double time)
{
	unsigned int startAdr  = (unsigned int) regAddr;
	if(isOnline() == true) {
		Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
		reg.setRegisterBus( m_dmdBus );
		Cosmos::ArrayOfInt data((int*) dataOut, dataCount, false);
		reg.postDmaRead(startAdr, data);
	} else {
		for (unsigned int i = 0; i < dataCount; ++i)
		  read(startAdr + (i << 2), dataOut[i]);
        }
	wait(time);
}

void CSCMultiWaveEightCard::readBlock(multiwave::mw_register_t reg,std::vector<csc::UINT32> &data,double time)
{
	readBlock(reg,&data[0],data.size(),time);
}

void CSCMultiWaveEightCard::writeBlock(multiwave::mw_register_t regAddr, unsigned int *dataOut, unsigned int dataCount, double time)
{
// DLAM: need CSC161173 with merge from Amerang svn
/*	unsigned int startAdr  = (unsigned int) reg;
	if (isOnline()) {
		Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
		reg.setRegisterBus( m_dmdBus );
        	Cosmos::ArrayOfInt data((int*) dataOut, dataCount, false);
		reg.postDmaWrite(startAdr, data);
	} else {
		// simulation would be complex
	}
*/
}

/**
******************************************************************************

@brief read

@param unsigned int adr,unsigned int &value

@return

*****************************************************************************/

void CSCMultiWaveEightCard::read(unsigned int adr,csc::UINT32 &value)
{
	if(isOnline() == true)
	{
		Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
		reg.setRegisterBus( m_dmdBus );
		value = reg.read(adr);
	} else {
		offlineBoardMemory_t &offlineMemory = (*m_globalOfflineBoardMemory)[m_slot];
		offlineBoardMemoryIt_t memIt = offlineMemory.find(adr);
		if(memIt == offlineMemory.end())
		{
			value = 0;
		}
		else
		{
	 		value = memIt->second;
		}
	}
	MW_LOG << "_CSCMultiWaveEightCard::read(" << adr << value << " (DEC)" << value << ")" << MW_LOG_END;

}

/**
******************************************************************************

@brief write

@param unsigned int adr,unsigned int value

@return

*****************************************************************************/

void CSCMultiWaveEightCard::write(unsigned int adr,const csc::UINT32 &value)
{
 	MW_LOG << "_CSCMultiWaveEightCard::write(" << adr <<  value << " (DEC)" << value <<  ")" << MW_LOG_END;
	if(isOnline() == true)
	{
		Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
		reg.setRegisterBus( m_dmdBus );
		reg.write(adr, value);
	} else {
		(*m_globalOfflineBoardMemory)[m_slot][adr] = value;
	}
}

/**
******************************************************************************

@brief isOnline

@param

@return m_isOnline

*****************************************************************************/

bool CSCMultiWaveEightCard::isOnline()
{
	return m_isOnline;
}

/**
******************************************************************************

@brief getLogic

@param

@return m_predefinedLogics

*****************************************************************************/

CSCMultiWaveCardPredefinedLogics *CSCMultiWaveEightCard::getLogic()
{
	return m_predefinedLogics;
}

/**
******************************************************************************

@brief wait

@param double time

@return

*****************************************************************************/

void CSCMultiWaveEightCard::wait(double time)
{
	if(isOnline() == true)
	{
		CSCUtilImpl::DMD_wait(time);
	}
}

/**
******************************************************************************

@brief getCardPartsManager

@param

@return m_cardPartsManager

*****************************************************************************/

CSCMultiWaveCardPartsManager *CSCMultiWaveEightCard::getCardPartsManager()
{
	return m_cardPartsManager;
}

/**
 * enableBlockTransfer
 *
 * @param enable	enable
 *
 */

void CSCMultiWaveEightCard::enableBlockTransfer(bool enable)
{
  // temporary work arround till CSC161173 (InstrumentInfo IPR) is fixed
  if (!isOnline() && enable)
    return;
	m_blockTransferEnabled = enable;
}

/**
 * isBlockTransferEnabled
 *
 */

bool CSCMultiWaveEightCard::isBlockTransferEnabled()
{
	return m_blockTransferEnabled;
}

/**
 * enableBlockTransferUser
 *
 * @param enable	enable
 *
 */

void CSCMultiWaveEightCard::enableBlockTransferUser(bool enable)
{
	m_blockTransferEnabledUser = enable;
}
/**
 * isBlockTransferEnabledUser
 *
 */

bool CSCMultiWaveEightCard::isBlockTransferEnabledUser()
{
	return m_blockTransferEnabledUser;
}

/**
 * externalEnvironmentCheck
 *
 * @param signalId	signalId
 *
 */

void CSCMultiWaveEightCard::externalEnvironmentCheck(bool preinit,bool printEnvironment)
{
	struct mwEnvSetup
	{
		const char*	envVariable;
		const char*	description;
	};

	static mwEnvSetup envSetups[] = {
		{"DMD_DEBUG",             "If true, enable Debuglog (do not works in release version"},
		{"MW_FAKE_TO_ONLINE",     "If true, multiwave software will ever be run in online mode"},
		{"MW_FAKE_BOARD_VERSION", "The Boardversion will overide with this value (unsigned int)"}
	};

	if(printEnvironment == true)
	{
		for (unsigned int i = 0, len = sizeof(envSetups) / sizeof(mwEnvSetup); i < len; ++i)
		{
			std::cout << "Environment key = '" << envSetups[i].envVariable << "' Description = '" << envSetups[i].description << "'" << std::endl;
		}
	}

	if(preinit == true)	// before init card parts
	{
		// dmd_debug

		char *dmdDebugEnv = ::getenv("DMD_DEBUG");
		if (dmdDebugEnv && dmdDebugEnv[0] != '0')
		{
			CSCMWDLogManager::getInstance()->permit();
		}

		// MW_FAKE_TO_ONLINE

		char *fakeOnlineEnv = ::getenv("MW_FAKE_TO_ONLINE");
		if (fakeOnlineEnv && fakeOnlineEnv[0] != '0')
		{
			m_isOnline = true;
		}

		// MW_FAKE_BOARD_VERSION
		char *fakeBoardVersionEnv = ::getenv("MW_FAKE_BOARD_VERSION");
		if(fakeBoardVersionEnv)
		{
			setBoardVersion( atoi(fakeBoardVersionEnv) );
		}
	}
	else // after init card parts
	{
		// MW_DISABLE_BLOCK_XFER
		char *disableBlockXferEnv = ::getenv("MW_DISABLE_BLOCK_XFER");
		if(disableBlockXferEnv)
		{
			enableBlockTransfer(false);
		}
	}
}
