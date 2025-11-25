#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include "CSCMultiWaveEightGenerator.h"
#include "CSCMultiWaveEightCard.h"
#include "CSCMultiWaveEightEEPROM.h"
#include "CSCMultiWaveDLog.h"
#include "testerbus/hwaccess/HWContext.h"       // HWContet
// 32_to_64_porting
#define __STDC_FORMAT_MACROS
#include <inttypes.h>

using namespace CSC::DMD;
using namespace multiwave;
using namespace multiwave::extended;
using namespace multiwave::memorysimulation;

#define	DUMP_TRAINING_EEPROM_REGISTER	0

// Before enable the following flags, you should confirm you have only one
// MultiWave card on the system. Otherwise you might restore data to the 
// incorrect instrument. 
#define	RESET_EEPROM_ENABLE		0
#define SAVE_EEPROM_CAL_DATA_ENABLE	0
#define RESTORE_EEPROM_CAL_DATA_ENABLE	0

/**
******************************************************************************

@brief CSCMultiWaveEightCardGenerator

@param CSCMultiWaveEightCard *card

@return

*****************************************************************************/

CSCMultiWaveEightCardGenerator::CSCMultiWaveEightCardGenerator(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveCardParts(p)
{
	MW_LOG << "CSCMultiWaveEightCardGenerator::CSCMultiWaveEightCardGenerator" << (void*) p << MW_LOG_END;
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightCardGenerator

@param

@return

*****************************************************************************/

CSCMultiWaveEightCardGenerator::~CSCMultiWaveEightCardGenerator()
{
	MW_LOG << "CSCMultiWaveEightCardGenerator::~CSCMultiWaveEightCardGenerator" << MW_LOG_END;
}

/**
******************************************************************************

@brief initRegister

@param

@return

*****************************************************************************/

void CSCMultiWaveEightCardGenerator::initRegister()
{
	m_register->DAC_HF_BASE_P	= 0x348;
	m_register->DAC_HF_BASE_N	= 0x34C;
	
	m_register->DAC_LF_BASE_P	= 0x344;
	m_register->DAC_LF_BASE_N	= 0x340;
	m_register->DAC_SCALE		= 0x780;	
	
	m_register->CTRL_REG_INT_DAC	= 0x1c4;
	
	m_register->CTRL_REG_INT_DAC_BITS.DAC_CLK_PD		= 1<<0;
	m_register->CTRL_REG_INT_DAC_BITS.DAC_CLK_SEL		= 1<<1;
	m_register->CTRL_REG_INT_DAC_BITS.DAC_LF_ENA		= 1<<2;
	m_register->CTRL_REG_INT_DAC_BITS.DAC_ARM			= 1<<3;
	m_register->CTRL_REG_INT_DAC_BITS.DAC_SAMPLE_ENA	= 1<<4;
	m_register->CTRL_REG_INT_DAC_BITS.COUNTER_UP		= 1<<5;
	m_register->CTRL_REG_INT_DAC_BITS.RAM_RAMP_SEL		= 1<<6;
	m_register->CTRL_REG_INT_DAC_BITS.LF_HF_SEL			= 1<<7;
	m_register->CTRL_REG_INT_DAC_BITS.SINE_RAMP_SEL		= 1<<8;
	m_register->CTRL_REG_INT_DAC_BITS.RAM_CLK_RESET		= 1<<9;
	m_register->CTRL_REG_INT_DAC_BITS.DAC_CLK_RESET		= 1<<10;
	
	m_register->DAC_SAMPLE_START_ADDR					= 0x740;
	m_register->DAC_SAMPLE_END_ADDR						= 0x744;
	m_register->DAC_SAMPLE_INCREMENT_POS				= 0x748;
	m_register->DAC_SAMPLE_START_OFFSET					= 0x74c;
	m_register->DAC_LOOP_COUNTER_LOW					= 0x750;
	m_register->DAC_LOOP_COUNTER_HIGH					= 0x754;
	
	m_register->DAC_LOOP_COUNTER_HIGH_BITS.LOOP_COUNT	= 0x0f;
	m_register->DAC_LOOP_COUNTER_HIGH_BITS.LOOP_FOREVER	= 0x20;
	
	m_register->DAC_RAMP_START_VALUE					= 0x760;
	m_register->DAC_RAMP_END_VALUE						= 0x764;
	m_register->DAC_RAMP_INCREMENT_POS					= 0x768;
	m_register->DAC_RAMP_START_OFFSET_VALUE				= 0x76C;
	m_register->DAC_RAMP_INCREMENT_NEG					= 0x770;
	
	m_register->MEAS_DAC_PAR_CLK						= 0x38c;
	m_register->MEAS_DCM_DAC_CLK						= 0x394;
	m_register->MEAS_DAC_CLK							= 0x384;
	
	((multiwave::extended::validRegister*)m_register->MW_TOP_CTRL)->forbid();					// v1
	((multiwave::extended::validRegister*)m_register->MV_TOP_CTRL_BITS.DAC_CLK_DCM_RESET)->forbid();	// v1
	
	((multiwave::extended::validRegister*)m_register->CLK_SWITCHES_BITS.ADC_CLK_ENA_HF)->forbid();	// v2
	((multiwave::extended::validRegister*)m_register->CLK_SWITCHES_BITS.ADC_CLK_ENA_LF)->forbid();	// v2
	((multiwave::extended::validRegister*)m_register->CLK_SWITCHES_BITS.DAC_CLK_ENA_HF)->forbid();	// v2
	((multiwave::extended::validRegister*)m_register->CLK_SWITCHES_BITS.DAC_CLK_ENA_LF)->forbid();	// v2
	
	m_register->CLK_SWITCHES_BITS.ADC_CLK_ENA	 =  1<<0;
	m_register->CLK_SWITCHES_BITS.DAC_CLK_ENA	 =  1<<2;
	
	for(unsigned int i = 0;i < m_register->mc_dacCalLfRangeCount;i++) 		// i = range (4)
	{
		for(unsigned int j = 0;j < m_register->mc_dacCalLfFilterCount;j++)	// j = filter (8)
		{
			m_register->DAC_LF_CAL_GAIN_R_XX_F_XX[i][j]			= 0xb00 + (i * 0x4) + (j * 0x10);
			m_register->DAC_LF_CAL_OFFSET_R_XX_F_XX[i][j]		= 0xb80 + (i * 0x4) + (j * 0x10);	// not used
			
			// base line
			
			m_register->DAC_LF_BASE_N_OFFSET_R_XX_F_XX[i][j]	= 0xe00 + (i * 4) + (j * 0x10);
			m_register->DAC_LF_BASE_P_OFFSET_R_XX_F_XX[i][j]	= 0xe80 + (i * 4) + (j * 0x10);
		}
	}
	
	for(unsigned int i = 0;i < m_register->mc_dacCalHfRangeCount;i++) 		// i = range (4)
	{
		for(unsigned int j = 0;j < m_register->mc_dacCalHfFilterCount;j++)	// j = filter (4)
		{
			m_register->DAC_HF_CAL_GAIN_R_XX_F_XX[i][j]			= 0xc00 + (i * 0x4) + (j * 0x10);
			m_register->DAC_HF_CAL_OFFSET_R_XX_F_XX[i][j]		= 0xc40 + (i * 0x4) + (j * 0x10); 	// not used
			
			// base line
			
			m_register->DAC_HF_BASE_N_OFFSET_R_XX_F_XX[i][j]	= 0xd80 + (i * 4) + (j * 0x10);
			m_register->DAC_HF_BASE_P_OFFSET_R_XX_F_XX[i][j]	= 0xdc0 + (i * 4) + (j * 0x10);
		}
	}
	
	m_register->DAC_HF_BASE_N_GAIN = 0xf00;  
	m_register->DAC_HF_BASE_P_GAIN = 0xf04;  
	
	m_register->DAC_LF_BASE_N_GAIN = 0xf08;  
	m_register->DAC_LF_BASE_P_GAIN = 0xf0c;
	
	// awg trigger mux mux mux ...
	
	m_register->AWG_TRIGGER_CON = 0x60;
	
	m_register->AWG_TRIGGER_CON_BITS.START_BP_LB_MUX		= 1 << 0; 
	m_register->AWG_TRIGGER_CON_BITS.START_MODE_MUX_0		= 1 << 1; 
	m_register->AWG_TRIGGER_CON_BITS.START_MODE_MUX_1		= 1 << 2; 
	m_register->AWG_TRIGGER_CON_BITS.START_EDGE_MUX_0		= 1 << 3; 
	m_register->AWG_TRIGGER_CON_BITS.START_EDGE_MUX_1		= 1 << 4; 
			
	m_register->AWG_TRIGGER_CON_BITS.TRIGGER_BP_LB_MUX		= 1 << 5; 
	m_register->AWG_TRIGGER_CON_BITS.TRIGGER_EDGE_MUX_0		= 1 << 6; 
	m_register->AWG_TRIGGER_CON_BITS.TRIGGER_EDGE_MUX_1		= 1 << 7; 
			
	m_register->AWG_TRIGGER_CON_BITS.LOOP_BP_LB_MUX			= 1 << 8; 
	m_register->AWG_TRIGGER_CON_BITS.LOOP_MODE_MUX_0		= 1 << 9; 
	m_register->AWG_TRIGGER_CON_BITS.LOOP_MODE_MUX_1		= 1 << 10; 
	
	m_register->AWG_TRIGGER_CON_BITS.DAC_MODE				= 1 << 11; 
	m_register->AWG_TRIGGER_CON_BITS.START_ENABLE_TRIGGER 	= 1 << 12;
	m_register->AWG_TRIGGER_CON_BITS.SW_DO_TRIGGER		 	= 1 << 15; 
}

/**
******************************************************************************

@brief init

@param

@return

*****************************************************************************/

void CSCMultiWaveEightCardGenerator::init()
{
	if(m_card->isOnline() == false)
	{	
		unitMemoryLogic<csc::UINT32> *unitBicorLogic = m_card->getLogic()->getUnitBicor();
	
		((validRegister*)m_register->DAC_HF_BASE_P)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->DAC_HF_BASE_N)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->DAC_LF_BASE_P)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->DAC_LF_BASE_N)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->DAC_SCALE)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->CTRL_REG_INT_DAC)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->DAC_SAMPLE_START_ADDR)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->DAC_SAMPLE_END_ADDR)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->DAC_SAMPLE_INCREMENT_POS)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->DAC_SAMPLE_START_OFFSET)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->DAC_LOOP_COUNTER_LOW)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->DAC_LOOP_COUNTER_HIGH)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->DAC_RAMP_START_VALUE)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->DAC_RAMP_END_VALUE)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->DAC_RAMP_INCREMENT_POS)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->DAC_RAMP_START_OFFSET_VALUE)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->DAC_RAMP_INCREMENT_NEG)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->MEAS_DAC_PAR_CLK)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->MEAS_DAC_CLK)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->MW_TOP_CTRL)->setMemoryLogic(unitBicorLogic);
		((validRegister*)m_register->AWG_TRIGGER_CON)->setMemoryLogic(unitBicorLogic);
		
		unitMemoryLogic<csc::UINT32> *unitLogic = m_card->getLogic()->getUnit();
		
		for(unsigned int i = 0;i < m_register->mc_dacCalLfRangeCount;i++)
		{
			for(unsigned int j = 0;j < m_register->mc_dacCalLfFilterCount;j++)
			{
				((validRegister*)m_register->DAC_LF_CAL_GAIN_R_XX_F_XX[i][j])->setMemoryLogic(unitLogic);
				((validRegister*)m_register->DAC_LF_CAL_OFFSET_R_XX_F_XX[i][j])->setMemoryLogic(unitLogic);
				
				((validRegister*)m_register->DAC_LF_BASE_N_OFFSET_R_XX_F_XX[i][j])->setMemoryLogic(unitLogic);
				((validRegister*)m_register->DAC_LF_BASE_P_OFFSET_R_XX_F_XX[i][j])->setMemoryLogic(unitLogic);
			}
		}
		
		for(unsigned int i = 0;i < m_register->mc_dacCalHfRangeCount;i++)
		{
			for(unsigned int j = 0;j < m_register->mc_dacCalHfFilterCount;j++)
			{
				((validRegister*)m_register->DAC_HF_CAL_GAIN_R_XX_F_XX[i][j])->setMemoryLogic(unitLogic);
				((validRegister*)m_register->DAC_HF_CAL_OFFSET_R_XX_F_XX[i][j])->setMemoryLogic(unitLogic);
				
				((validRegister*)m_register->DAC_HF_BASE_N_OFFSET_R_XX_F_XX[i][j])->setMemoryLogic(unitLogic);
				((validRegister*)m_register->DAC_HF_BASE_P_OFFSET_R_XX_F_XX[i][j])->setMemoryLogic(unitLogic);
			}
		}
	
		((validRegister*)m_register->DAC_LF_BASE_N_GAIN)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->DAC_LF_BASE_P_GAIN)->setMemoryLogic(unitLogic);
		
		((validRegister*)m_register->DAC_HF_BASE_N_GAIN)->setMemoryLogic(unitLogic);
		((validRegister*)m_register->DAC_HF_BASE_P_GAIN)->setMemoryLogic(unitLogic);
	}
}

/**
******************************************************************************

@brief getStatus

@param csc::UINT32 signalId,multiwave::generator::status_t &

@return

*****************************************************************************/

void CSCMultiWaveEightCardGenerator::getStatus(csc::UINT32 /*signalId*/,CSC::DMD::CSCRunStatus &status)
{
	status = CSC::DMD::UNKNOWN_STATUS;
}

/**
******************************************************************************

@brief setHfFilter

@param csc::SignalID signalId,CSC::DMD::CSCFilterSelections filter

@return

*****************************************************************************/

void CSCMultiWaveEightCardGenerator::setHfFilter(csc::SignalID signalId,CSC::DMD::CSCFilterSelections filter)
{
	if(m_card->setActiveDacGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;	
	} 
	 
	csc::UINT32 unitBaseAddress = m_card->getChannelUnit(); 
	csc::UINT32 value;	
	
	const csc::UINT32 mask = 	( 
									m_register->HF_PATH_RELAYS_BITS.DAC_HF_FILTER_1M2 |
									m_register->HF_PATH_RELAYS_BITS.DAC_HF_FILTER_12M |
									m_register->HF_PATH_RELAYS_BITS.DAC_HF_FILTER_50M |
									m_register->HF_PATH_RELAYS_BITS.DAC_HF_BYPASS
								) << 16;	// clear	
	
	switch(filter)
	{
		case BYPASS		: value = mask | m_register->HF_PATH_RELAYS_BITS.DAC_HF_BYPASS; 	break;	
		case F_1P2_MHZ	: value = mask | m_register->HF_PATH_RELAYS_BITS.DAC_HF_FILTER_1M2; break;	
		case F_12_MHZ	: value = mask | m_register->HF_PATH_RELAYS_BITS.DAC_HF_FILTER_12M; break;	
		case F_50_MHZ	: value = mask | m_register->HF_PATH_RELAYS_BITS.DAC_HF_FILTER_50M; break;	
		
		default			: 	std::ostringstream message;
					
							message << "CSCMultiWaveEightCardGenerator::setHfFilter: Error, get wrong filter!";
						
							CSCErrorMultiWaveException e(message.str());
							e.setFormattedMessage(e.getFormat(), message.str().c_str());
					
							throw e;
						  	break;
	}
	
	// write

	m_card->writeReg(unitBaseAddress + m_register->HF_PATH_RELAYS,value,0.0);	// write value
		
	
}

/**
******************************************************************************

@brief setLfFilter

@param csc::SignalID signalId,CSC::DMD::CSCFilterSelections filter

@return

*****************************************************************************/

void CSCMultiWaveEightCardGenerator::setLfFilter(csc::SignalID signalId,CSC::DMD::CSCFilterSelections filter)
{
	if(m_card->setActiveDacGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;	
	} 
	 
	csc::UINT32 unitBaseAddress = m_card->getChannelUnit(); 
	csc::UINT32 value;	

	csc::UINT32 mask = (m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A0 | m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A1) << 16;
	
	switch(filter)
	{   	
		case BYPASS	: value = mask; 											break;	
		case F_1P4_KHZ	: value = mask | m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A1; 						break;	
		case F_25_KHZ	: value = mask | m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A1 | m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A0; 	break;	
		case F_150_KHZ	: value = mask | m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A0; 						break;	
		
		default			: 	std::ostringstream message;
					
							message << "CSCMultiWaveEightCardGenerator::setLfFilter: Error, get wrong filter!";
												
							CSCErrorMultiWaveException e(message.str());
							e.setFormattedMessage(e.getFormat(), message.str().c_str());
										
							throw e;
						 	break;
	}
	
	// write
	
	m_card->writeReg(unitBaseAddress + m_register->CTRL_REG_PMU_CONVERT,value,0.0);	// write value
    LTXC::Core::Register &reg(LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister());
    reg.waitForTag(reg.getTag(0));
}

/**
******************************************************************************

@brief setHfRange

@param csc::SignalID signalId,multiwave::generator::hf::range_t range

@return

*****************************************************************************/

void CSCMultiWaveEightCardGenerator::setHfRange(csc::SignalID signalId,multiwave::generator::hf::range_t range)
{
	if(m_card->setActiveDacGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;	
	} 
	 
	csc::UINT32 unitBaseAddress = m_card->getChannelUnit(); 
	csc::UINT32 value;	
	
	const csc::UINT32 mask = ( m_register->HF_PATH_RELAYS_BITS.DAC_HF_RANGE2 | m_register->HF_PATH_RELAYS_BITS.DAC_HF_RANGE1) << 16;	
	
	switch(range)
	{
		case multiwave::generator::hf::R_0P5V:
			value = mask;
      break;
		case multiwave::generator::hf::R_1V:
			value = mask | m_register->HF_PATH_RELAYS_BITS.DAC_HF_RANGE2;
      break;
		case multiwave::generator::hf::R_2V:
			value = mask | m_register->HF_PATH_RELAYS_BITS.DAC_HF_RANGE1;
      break;
		case multiwave::generator::hf::R_3P4V:
			value = mask | m_register->HF_PATH_RELAYS_BITS.DAC_HF_RANGE1 | m_register->HF_PATH_RELAYS_BITS.DAC_HF_RANGE2;
      break;
		default:
			std::string const msg("CSCMultiWaveEightCardGenerator::setHfRange: Error, get wrong range!");
			CSCErrorMultiWaveException exc(msg);
			exc.setFormattedMessage(exc.getFormat(), msg.c_str());
			THROW_FORMAT(exc);
			break;
	}
	
	// write

	m_card->writeReg(unitBaseAddress + m_register->HF_PATH_RELAYS,value,0.0);	// write value
}

/**
******************************************************************************

@brief setLfRange

@param csc::SignalID signalId,multiwave::generator::lf::range_t range

@return

*****************************************************************************/

void CSCMultiWaveEightCardGenerator::setLfRange(csc::SignalID signalId,multiwave::generator::lf::range_t range)
{
	if(m_card->setActiveDacGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;	
	} 
	 
	csc::UINT32 unitBaseAddress = m_card->getChannelUnit(); 
	csc::UINT32 value;	
	
	csc::UINT32 mask =  (m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_RANGE_A0 | m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_RANGE_A1) << 16;
		
	 switch(range)
	{
		case	multiwave::generator::lf::R_10V	:   value = mask | m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_RANGE_A0 | m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_RANGE_A1;	break;
		case	multiwave::generator::lf::R_5V  :   value = mask | m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_RANGE_A1;						break;
		case	multiwave::generator::lf::R_2P5V:   value = mask | m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_RANGE_A0;						break;
		case	multiwave::generator::lf::R_1P25V:  value = mask;											break;
		
		default			: 	std::ostringstream message;
										
							message << "CSCMultiWaveEightCardGenerator::setLfRange: Error, get wrong range!";
																						
							CSCErrorMultiWaveException e(message.str());
							e.setFormattedMessage(e.getFormat(), message.str().c_str());
																				
							throw e;
							break; 
	}
	
	m_card->writeReg(unitBaseAddress + m_register->CTRL_REG_PMU_CONVERT,value,0.0);	// write value	
    LTXC::Core::Register &reg(LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister());
    reg.waitForTag(reg.getTag(0));
}

/**
******************************************************************************

@brief setHfBaseline

@param csc::SignalID signalId,double baseP, double baseN

@return

*****************************************************************************/

void CSCMultiWaveEightCardGenerator::setHfBaseline(csc::SignalID signalId,double baseP, double baseN )
{
	if(m_card->setActiveDacGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;
	}

	csc::UINT32 unitBaseAddress = m_card->getChannelUnit();
	csc::UINT32 pInt = (csc::UINT32) ((-baseP / 5.375 + 1.0) * 32768.0);
	csc::UINT32 nInt = (csc::UINT32) ((-baseN / 5.375 + 1.0) * 32768.0);

	// write
	m_card->writeReg(unitBaseAddress + m_register->DAC_HF_BASE_P,pInt,0.0);	// write value
	m_card->writeReg(unitBaseAddress + m_register->DAC_HF_BASE_N,nInt,0.0);	// write value
}

/**
******************************************************************************

@brief setLfBaseline

@param csc::SignalID signalId,double baseP, double baseN

@return

*****************************************************************************/

void CSCMultiWaveEightCardGenerator::setLfBaseline(csc::SignalID signalId,double baseP, double baseN )
{
	if(m_card->setActiveDacGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;
	}

	csc::UINT32 unitBaseAddress = m_card->getChannelUnit();
	csc::UINT32 pInt = (csc::UINT32) ((-baseP / 10.75 + 1.0) * 32768.0);
	csc::UINT32 nInt = (csc::UINT32) ((-baseN / 10.75 + 1.0) * 32768.0);

	// write
	m_card->writeReg(unitBaseAddress + m_register->DAC_LF_BASE_P,pInt,0.0);	// write value
	m_card->writeReg(unitBaseAddress + m_register->DAC_LF_BASE_N,nInt,0.0);	// write value
}

/**
******************************************************************************

@brief getHfRange

@param csc::UINT32 channel,multiwave::generator::hf::range_t &range

@return

*****************************************************************************/

void CSCMultiWaveEightCardGenerator::getHfRange(csc::UINT32 channel,multiwave::generator::hf::range_t &range)
{
	if(m_card->isChannelDac(channel) == false)
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightCardDigitizer::getHfRange: Error, get a ADC Channel for a DAC Command!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}

	csc::UINT32 value;
	csc::UINT32	channelBaseAddress =  m_card->getChannelAddressBy8Channel(channel);
	
	m_card->readReg(channelBaseAddress +  m_register->HF_PATH_RELAYS,value,0.0);
	
	// decode
	
	value &= (m_register->HF_PATH_RELAYS_BITS.DAC_HF_RANGE2 | m_register->HF_PATH_RELAYS_BITS.DAC_HF_RANGE1);
	
	if(value == 0)
	{
		range = multiwave::generator::hf::R_0P5V;
	}
	else if(value == m_register->HF_PATH_RELAYS_BITS.DAC_HF_RANGE1)
	{
		range = multiwave::generator::hf::R_1V;
	}
	else if(value == m_register->HF_PATH_RELAYS_BITS.DAC_HF_RANGE2)
	{
		range = multiwave::generator::hf::R_2V ;
	}
	else if(value == (m_register->HF_PATH_RELAYS_BITS.DAC_HF_RANGE1 | m_register->HF_PATH_RELAYS_BITS.DAC_HF_RANGE2))
	{
		range = multiwave::generator::hf::R_3P4V;
	}
	else
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightCardDigitizer::getHfRange: Error, cant read valid data from Hardware!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
}
   
/**
******************************************************************************

@brief getHfRange

@param csc::UINT32 channel,double &range

@return

*****************************************************************************/

void CSCMultiWaveEightCardGenerator::getHfRange(csc::UINT32 channel,double &range)
{
	multiwave::generator::hf::range_t value;
	getHfRange(channel,value);
	
	switch(value)
	{
		case generator::hf::R_0P5V:	range = 0.5; break;
		case generator::hf::R_1V:   range = 1.0; break;
		case generator::hf::R_2V:   range = 2.0; break;
		case generator::hf::R_3P4V: range = 3.4; break;
		default:                    range = 0;
	}
}

/**
******************************************************************************

@brief getLfRange

@param csc::UINT32 channel,multiwave::generator::lf::range_t &range

@return

*****************************************************************************/

void CSCMultiWaveEightCardGenerator::getLfRange(csc::UINT32 channel,multiwave::generator::lf::range_t &range)
{
	if(m_card->isChannelDac(channel) == false)
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightCardDigitizer::getLfRange: Error, get a ADC Channel for a DAC Command!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}

	csc::UINT32	channelBaseAddress =  m_card->getChannelAddressBy8Channel(channel);
	csc::UINT32 value;
	
	m_card->readReg(channelBaseAddress +  m_register->CTRL_REG_PMU_CONVERT,value,0.0);
	
	// decode
	
	value &= (m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_RANGE_A0 | m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_RANGE_A1);
	
	if(value ==	0)
	{
		range = multiwave::generator::lf::R_1P25V;
	}
	else if(value == m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_RANGE_A0)
	{
		range = multiwave::generator::lf::R_2P5V;
	}
	else if(value == m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_RANGE_A1)
	{
		range = multiwave::generator::lf::R_5V;
	}
	else if(value == (m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_RANGE_A0 | m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_RANGE_A1))
	{
		range = multiwave::generator::lf::R_10V;	
	}
	else
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightCardDigitizer::getLfRange: Error, cant read valid data from Hardware!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
}

/**
******************************************************************************

@brief getLfRange

@param csc::UINT32 channel,double &range

@return

*****************************************************************************/

void CSCMultiWaveEightCardGenerator::getLfRange(csc::UINT32 channel,double &range)
{

	multiwave::generator::lf::range_t value;
	getLfRange(channel,value);
	
	switch(value)
	{
		case multiwave::generator::lf::R_1P25V	:	range = 1.25; 	break;
		case multiwave::generator::lf::R_2P5V	:	range = 2.5; 	break;
		case multiwave::generator::lf::R_5V		:	range = 5.0; 	break;
		case multiwave::generator::lf::R_10V		:	range = 10.0; 	break;
	}
}

/**
******************************************************************************

@brief start

@param csc::SignalID signalId

@return

*****************************************************************************/

void CSCMultiWaveEightCardGenerator::start(csc::SignalID signalId)
{
	if(m_card->setActiveDacGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;	
	} 
	 
	csc::UINT32 unitBaseAddress = m_card->getChannelUnit(); 	
	
	m_card->writeReg(unitBaseAddress + m_register->CTRL_REG_INT_DAC,m_register->CTRL_REG_INT_DAC_BITS.DAC_SAMPLE_ENA,0.0); 	// generator start
	
}

/**
******************************************************************************

@brief stop

@param csc::SignalID signalId

@return

*****************************************************************************/

void CSCMultiWaveEightCardGenerator::stop(csc::SignalID signalId)
{
	if(m_card->setActiveDacGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;	
	} 
	 
	csc::UINT32 unitBaseAddress = m_card->getChannelUnit(); 
	
	m_card->writeReg(unitBaseAddress + m_register->CTRL_REG_INT_DAC,(m_register->CTRL_REG_INT_DAC_BITS.DAC_SAMPLE_ENA << 16),0.0); 	// generator stop
	
	arm(signalId,false);	// unarm
}
  
/**
******************************************************************************

@brief apply

@param csc::SignalID signalId,CSCMultiWaveRipples *r

@return

*****************************************************************************/

void CSCMultiWaveEightCardGenerator::apply(csc::SignalID signalId,CSCMultiWaveRipples *r)
{
	CSCMultiWaveArbitraryWave 	*aWave = dynamic_cast<CSCMultiWaveArbitraryWave*>(r);
	CSCMultiWaveRampWave 		*aRamp = dynamic_cast<CSCMultiWaveRampWave*>(r);
	CSCMultiWaveSineWave 		*aSine = dynamic_cast<CSCMultiWaveSineWave*>(r);
	
	if(aWave)
	{
		apply(signalId,aWave);
	}
	else if(aRamp)
	{
		apply(signalId,aRamp);
	}
	else if(aSine)
	{
		apply(signalId,aSine);
	}
	else
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightCardGenerator::apply: Illegal Waveobject!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
}

/**
******************************************************************************

@brief apply

@param csc::SignalID signalId,CSCMultiWaveArbitraryWave *wave

@return

*****************************************************************************/

void CSCMultiWaveEightCardGenerator::apply(csc::SignalID signalId,CSCMultiWaveArbitraryWave *wave)
{
	MW_LOG << "CSCMultiWaveEightCardGenerator::apply(" << signalId << "," << (void*) wave << " // Arbitrary" << MW_LOG_END;

	csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);
 
	for(int channel = 0;channelMask;channelMask = channelMask >> 1,channel++)		// there must be one ore more channels for this board to alloc anything
    {
		if(channelMask & 1)	// valid channel ??
		{
			csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
			
			if(m_card->isChannelDac(channel)==false)
			{
				std::ostringstream message;

				message << "CSCMultiWaveEightCardDigitizer::apply: Error, get a ADC Channel for a DAC Command!";
	
				CSCErrorMultiWaveException e(message.str());
				e.setFormattedMessage(e.getFormat(), message.str().c_str());

				throw e;
			}
			
			// get Range
			
			CSC::DMD::CSCSignalPath path = wave->getPath(); 
			double fRange;
			
			if(path == LOW_FREQUENCY)
			{
				getLfRange(channel,fRange);
			}
			else
			{
				getHfRange(channel,fRange);
			}
			
			if(fRange == 0.0)
			{
				std::ostringstream message;

				message << "CSCMultiWaveEightCardDigitizer::apply: Range is 0.0!";
	
				CSCErrorMultiWaveException e(message.str());
				e.setFormattedMessage(e.getFormat(), message.str().c_str());

				throw e;
			}
			
			// calculate amplitude with range
			
			double amplitude = wave->getAmplitude();
			
			MW_LOG << "CSCMultiWaveEightCardGenerator::apply: amplitude = "<< amplitude <<" / range = "<< fRange << "  // Arbitrary" << MW_LOG_END;
			
			double amplitudeMultiply = amplitude / fRange;
			
			if(amplitudeMultiply > 1.0)
			{
				std::ostringstream message;

				message << "CSCMultiWaveEightCardDigitizer::apply: Range / Amplitude > 1.0!";
	
				CSCErrorMultiWaveException e(message.str());
				e.setFormattedMessage(e.getFormat(), message.str().c_str());

				throw e;
			}
			
			unsigned int amp17Bit = (unsigned int) (amplitudeMultiply * (65536.0));
			
			m_card->writeReg(channelBaseAddress + m_register->DAC_SCALE,amp17Bit,0.0); 	// set scalevalue
			
			// set path / clk-switches
			
			csc::UINT32 regDacData 	= 0;
			csc::UINT32 clockSwitch	= 0;
			
			regDacData = 	(
								(m_register->CTRL_REG_INT_DAC_BITS.DAC_SAMPLE_ENA << 16) 	| 
								(m_register->CTRL_REG_INT_DAC_BITS.DAC_CLK_SEL << 16)		|
								(m_register->CTRL_REG_INT_DAC_BITS.RAM_RAMP_SEL) 		|
								(m_register->CTRL_REG_INT_DAC_BITS.COUNTER_UP)
							);	
			
			
			if(path == LOW_FREQUENCY)
			{
				clockSwitch = m_register->CLK_SWITCHES_BITS.DAC_CLK_ENA << 16;	
                               
 			regDacData =   ((m_register->CTRL_REG_INT_DAC_BITS.DAC_SAMPLE_ENA << 16) 	|    // FX  
					(m_register->CTRL_REG_INT_DAC_BITS.DAC_CLK_SEL    << 16)		|
					(m_register->CTRL_REG_INT_DAC_BITS.RAM_RAMP_SEL)        	|
					(m_register->CTRL_REG_INT_DAC_BITS.COUNTER_UP)                  |
                                        (m_register->CTRL_REG_INT_DAC_BITS.LF_HF_SEL      )       |
                                        (m_register->CTRL_REG_INT_DAC_BITS.DAC_ARM        << 16 )       |
           				(m_register->CTRL_REG_INT_DAC_BITS.DAC_LF_ENA  )
                                       );	         
                              
    			}
			else
			{
				clockSwitch = m_register->CLK_SWITCHES_BITS.DAC_CLK_ENA;
 			regDacData =   ((m_register->CTRL_REG_INT_DAC_BITS.DAC_SAMPLE_ENA << 16) 	|    // FX  
					(m_register->CTRL_REG_INT_DAC_BITS.DAC_CLK_SEL    )		|
					(m_register->CTRL_REG_INT_DAC_BITS.RAM_RAMP_SEL)        	|
					(m_register->CTRL_REG_INT_DAC_BITS.COUNTER_UP)                  |
                                        (m_register->CTRL_REG_INT_DAC_BITS.LF_HF_SEL    << 16    )       |
                                        (m_register->CTRL_REG_INT_DAC_BITS.DAC_ARM        << 16 )       |
           				(m_register->CTRL_REG_INT_DAC_BITS.DAC_LF_ENA  << 16       )
                                       );	         
 			}
			
			m_card->writeReg(channelBaseAddress + m_register->CLK_SWITCHES ,clockSwitch,0.0); 	// set clock
			m_card->writeReg(channelBaseAddress + m_register->CTRL_REG_INT_DAC,regDacData,0.0); 	// set path 
			
			// start address and length
			
			void *allocatedMem = m_card->getMemoryManager(channel)->adrByName(wave->getName());
						
			//csc::UINT32 len		= wave->getDspWaveform()->getElementCount();
            csc::UINT32 len		= wave->getLength();
			            
			if(path == HIGH_FREQUENCY)
			{
					len = len / 2; 
			}

                        
			csc::UINT32 increment	= wave->getIncrement();
			csc::UINT32 offset	= wave->getOffset();
			
			// 32_to_64_porting
			/*
			allocateMem is hardware pointer which comes from adrByName member function of CSCMultiWaveMemoryManager class.
			This funcrion used custom alloc member function of the same CSCMultiWaveMemoryManager class which returns offset instead a pointer.
			*/
			m_card->writeReg(channelBaseAddress + m_register->DAC_SAMPLE_START_ADDR,reinterpret_cast<uintptr_t>(allocatedMem),0.0);		// ram start address // 32_to_64_porting
			m_card->writeReg(channelBaseAddress + m_register->DAC_SAMPLE_END_ADDR,(reinterpret_cast<uintptr_t>(allocatedMem)) + len - 1,0.0);	// ram end address // 32_to_64_porting
			m_card->writeReg(channelBaseAddress + m_register->DAC_SAMPLE_INCREMENT_POS,increment,0.0);   					// incrmenent
			m_card->writeReg(channelBaseAddress + m_register->DAC_SAMPLE_START_OFFSET,offset,0.0);							// offset
			
			// set loop count
			
			double	loop   = wave->getLoop();
			
			if(loop == LOOP_FOREVER)
			{
				m_card->writeReg(channelBaseAddress + m_register->DAC_LOOP_COUNTER_HIGH,m_register->DAC_LOOP_COUNTER_HIGH_BITS.LOOP_FOREVER,0.0);				//  loop forever
			}
			else
			{
			
				unsigned long long loop37 = (unsigned long long) (loop * ((double) len));
				
				signed int loopLow  = (loop37 & 0xffffffff);
				signed int loopHigh = (loop37 >> 32);
				
				m_card->writeReg(channelBaseAddress + m_register->DAC_LOOP_COUNTER_LOW,loopLow,0.0);				//  loop low
				m_card->writeReg(channelBaseAddress + m_register->DAC_LOOP_COUNTER_HIGH,loopHigh,0.0);				//  loop high
			}
		}
	}
}

/**
******************************************************************************

@brief apply

@param csc::SignalID signalId,CSCMultiWaveRampWave *ramp

@return

*****************************************************************************/

void CSCMultiWaveEightCardGenerator::apply(csc::SignalID signalId,CSCMultiWaveRampWave *ramp)
{	
	csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);
 
	for(int channel = 0;channelMask;channelMask = channelMask >> 1,channel++)		// there must be one ore more channels for this board to alloc anything
    {
		if(channelMask & 1)	// valid channel ??
		{
			csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
			
			if(m_card->isChannelDac(channel)==false)
			{
				std::ostringstream message;

				message << "CSCMultiWaveEightCardDigitizer::apply: Error, get a ADC Channel for a DAC Command!";
	
				CSCErrorMultiWaveException e(message.str());
				e.setFormattedMessage(e.getFormat(), message.str().c_str());

				throw e;
			}
			
			CSC::DMD::CSCSignalPath path = ramp->getPath();
			
			// get Range
			
			double fRange;
			
			if(path == LOW_FREQUENCY)
			{
				getLfRange(channel,fRange);
			}
			else
			{
				getHfRange(channel,fRange);
			}
			
			if(fRange == 0.0)
			{
				std::ostringstream message;

				message << "CSCMultiWaveEightCardGenerator::apply: Range is 0.0!";
	
				CSCErrorMultiWaveException e(message.str());
				e.setFormattedMessage(e.getFormat(), message.str().c_str());

				throw e;
			}
			
			double dmin = ramp->getMin();
			double dmax = ramp->getMax();

			double midRange = (path == LOW_FREQUENCY) ? 0x800000 : 0x8000; // lf:(1 << 23) or hf:(1 << 15)
			double resolution = fRange / midRange;
			
			signed int imin = (signed int) ((dmin / resolution) + 0.5);
			signed int imax = (signed int) ((dmax / resolution) + 0.5);
			
			m_card->writeReg(channelBaseAddress + m_register->DAC_RAMP_START_VALUE,imin,0.0);
			m_card->writeReg(channelBaseAddress + m_register->DAC_RAMP_END_VALUE,imax,0.0);

                        double pSlewRate = ramp->getSlewRatePositive();
			double nSlewRate = ramp->getSlewRateNegative();
			
			double dpSlewRate = ((pSlewRate / resolution) + 0.5);
			double dnSlewRate =  ((nSlewRate / resolution) + 0.5);

            signed int ipSlewRate = (signed int)dpSlewRate;
			signed int inSlewRate = (signed int)dnSlewRate;
			
			m_card->writeReg(channelBaseAddress + m_register->DAC_RAMP_INCREMENT_POS,ipSlewRate,0.0);
			m_card->writeReg(channelBaseAddress + m_register->DAC_RAMP_INCREMENT_NEG,inSlewRate,0.0);
			
			double dStartOffset = ramp->getStartOffset();
			                                                                                                                         
			signed int iStartOffset = (signed int) ((dStartOffset / resolution) + 0.5);
			
			m_card->writeReg(channelBaseAddress + m_register->DAC_RAMP_START_OFFSET_VALUE,iStartOffset,0.0);
			
			CSCMultiWaveRampWave::rampDirection_t direction = ramp->getStartDirection();
			
			if( direction == CSCMultiWaveRampWave::DIRECTION_POSITIVE)
			{
				m_card->writeReg(channelBaseAddress + m_register->CTRL_REG_INT_DAC,m_register->CTRL_REG_INT_DAC_BITS.COUNTER_UP,0.0);
			}
			else
			{
				m_card->writeReg(channelBaseAddress + m_register->CTRL_REG_INT_DAC,m_register->CTRL_REG_INT_DAC_BITS.COUNTER_UP << 16,0.0);
			}
			
			m_card->writeReg(channelBaseAddress + m_register->DAC_SCALE,0x10000,0.0);	// full scale
			
			
			// set loop count
			
			double	loop   = ramp->getLoop();
			
			if(loop == LOOP_FOREVER)
			{
				m_card->writeReg(channelBaseAddress + m_register->DAC_LOOP_COUNTER_HIGH,m_register->DAC_LOOP_COUNTER_HIGH_BITS.LOOP_FOREVER,0.0);	//  loop forever
			}
			else
			{
				if(ipSlewRate == 0.0 || nSlewRate == 0.0)	// marten! nix eps
				{
					std::ostringstream message;

					message << "CSCMultiWaveEightCardGenerator::apply: not LOOP_FOREVER!!";
	
					CSCErrorMultiWaveException e(message.str());
					e.setFormattedMessage(e.getFormat(), message.str().c_str());

					throw e;
				}
			
				double deltaM = dmax - dmin;
				double length = deltaM / pSlewRate +  deltaM / nSlewRate;
			
				unsigned long long loop37 = (unsigned long long) (loop * ((double) length)) - 2;

				if(path == LOW_FREQUENCY)
				{
					loop37 *= 2;  
				}
				else
				{
					loop37 /= 2;   
				}
				
				signed int loopLow  = (loop37 & 0xffffffff);
				signed int loopHigh = (loop37 >> 32);  
				
				m_card->writeReg(channelBaseAddress + m_register->DAC_LOOP_COUNTER_LOW,loopLow,0.0);				//  loop low
				m_card->writeReg(channelBaseAddress + m_register->DAC_LOOP_COUNTER_HIGH,loopHigh,0.0);				//  loop high   
			}
		
			// set path / clk-switches
			
			csc::UINT32 regDacData 	= 0;
			csc::UINT32 clockSwitch	= 0;
			
			regDacData = 	(
								(m_register->CTRL_REG_INT_DAC_BITS.RAM_RAMP_SEL   << 16) 	| 
								(m_register->CTRL_REG_INT_DAC_BITS.DAC_SAMPLE_ENA << 16)	|
								(m_register->CTRL_REG_INT_DAC_BITS.SINE_RAMP_SEL << 16) 	
							);	
			
			
			if(path == LOW_FREQUENCY)
			{
				clockSwitch = m_register->CLK_SWITCHES_BITS.DAC_CLK_ENA << 16;
					
				regDacData |= 	(
									m_register->CTRL_REG_INT_DAC_BITS.LF_HF_SEL 	| 
									m_register->CTRL_REG_INT_DAC_BITS.DAC_LF_ENA	| 
									(m_register->CTRL_REG_INT_DAC_BITS.DAC_CLK_SEL << 16)
								);
			}
			else
			{
				clockSwitch = m_register->CLK_SWITCHES_BITS.DAC_CLK_ENA;
				
				regDacData |= 	(
									(m_register->CTRL_REG_INT_DAC_BITS.LF_HF_SEL << 16) 	| 
									(m_register->CTRL_REG_INT_DAC_BITS.DAC_LF_ENA << 16)	|
									m_register->CTRL_REG_INT_DAC_BITS.DAC_CLK_SEL
								);
			}
			
			m_card->writeReg(channelBaseAddress + m_register->CLK_SWITCHES ,clockSwitch,0.0); 		// set clock //////
			m_card->writeReg(channelBaseAddress + m_register->CTRL_REG_INT_DAC,regDacData,0.0); 	// set path 
			
		}
	}
			
}

/**
******************************************************************************

@brief apply

@param csc::SignalID signalId,CSCMultiWaveSineWave *wave

@return

*****************************************************************************/

void CSCMultiWaveEightCardGenerator::apply(csc::SignalID signalId,CSCMultiWaveSineWave *wave)
{
	MW_LOG << "CSCMultiWaveEightCardGenerator::apply(" << signalId << "," << (void*) wave << " // Sin" << MW_LOG_END;

	csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);
 
	for(int channel = 0;channelMask;channelMask = channelMask >> 1,channel++)		// there must be one ore more channels for this board to alloc anything
    {
		if(channelMask & 1)	// valid channel ??
		{
			csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
			
			if(m_card->isChannelDac(channel)==false)
			{
				std::ostringstream message;

				message << "CSCMultiWaveEightCardDigitizer::apply: Error, get a ADC Channel for a DAC Command!";
	
				CSCErrorMultiWaveException e(message.str());
				e.setFormattedMessage(e.getFormat(), message.str().c_str());

				throw e;
			}
			
			csc::UINT32 len					= 1024;
			csc::UINT32 increment			= wave->getIncrement();
			csc::UINT32 offset				= wave->getOffset();
			CSC::DMD::CSCSignalPath path 	= wave->getPath(); 
			
			if(path == HIGH_FREQUENCY)
			{
				increment = increment * 2;
			}
			
			// get Range
			
			double fRange;
			
			if(path == LOW_FREQUENCY)
			{
				getLfRange(channel,fRange);
			}
			else
			{
				getHfRange(channel,fRange);
			}
			
			if(fRange == 0.0)
			{
				std::ostringstream message;

				message << "CSCMultiWaveEightCardGenerator::apply: Range is 0.0!";
	
				CSCErrorMultiWaveException e(message.str());
				e.setFormattedMessage(e.getFormat(), message.str().c_str());

				throw e;
			}
			
			// calculate amplitude with range
			
			double amplitude = wave->getAmplitude();
			
			MW_LOG << "CSCMultiWaveEightCardGenerator::apply: amplitude = "<< amplitude <<" / range = "<< fRange << "  // Sin" << MW_LOG_END;
			
			double amplitudeMultiply = amplitude / fRange;

			
			if(amplitudeMultiply > 1.0)
			{
				std::ostringstream message;

				message << "CSCMultiWaveEightCardGenerator::apply: Range / Amplitude > 1.0!";
	
				CSCErrorMultiWaveException e(message.str());
				e.setFormattedMessage(e.getFormat(), message.str().c_str());

				throw e;
			}
			
			unsigned int amp17Bit = (unsigned int) (amplitudeMultiply * (65536.0));
			
			m_card->writeReg(channelBaseAddress + m_register->DAC_SCALE,amp17Bit,0.0); 	// set scalevalue
			
			// set loop count
			
			double	loop   = wave->getLoop();
			
			if(loop == LOOP_FOREVER)
			{
				m_card->writeReg(channelBaseAddress + m_register->DAC_LOOP_COUNTER_HIGH,m_register->DAC_LOOP_COUNTER_HIGH_BITS.LOOP_FOREVER,0.0);				//  loop forever
			}
			else
			{
			
				unsigned long long loop37 = (unsigned long long) (loop * ((double) len));
				
				signed int loopLow  = (loop37 & 0xffffffff);
				signed int loopHigh = (loop37 >> 32);
				
				m_card->writeReg(channelBaseAddress + m_register->DAC_LOOP_COUNTER_LOW,loopLow,0.0);				//  loop low
				m_card->writeReg(channelBaseAddress + m_register->DAC_LOOP_COUNTER_HIGH,loopHigh,0.0);				//  loop high
			}
			
			// start/end adr
			
			m_card->writeReg(channelBaseAddress + m_register->DAC_RAMP_START_VALUE,0,0.0);       	// start 0
			m_card->writeReg(channelBaseAddress + m_register->DAC_RAMP_END_VALUE,0x3ff,0.0);		// end 1023
			
			// set offset
			
			offset &= 0x3ff;	// offset mod 1024
			
			m_card->writeReg(channelBaseAddress + m_register->DAC_RAMP_START_OFFSET_VALUE,offset,0.0);    
			
			// set increment
			
			m_card->writeReg(channelBaseAddress + m_register->DAC_RAMP_INCREMENT_POS,increment,0.0); 
			
			// set path / clk-switches
			
			csc::UINT32 regDacData 	= 0;
			csc::UINT32 clockSwitch	= 0;
			
			regDacData = 	(
								(m_register->CTRL_REG_INT_DAC_BITS.RAM_RAMP_SEL   << 16) 	| 
								(m_register->CTRL_REG_INT_DAC_BITS.DAC_SAMPLE_ENA << 16)	|
								(m_register->CTRL_REG_INT_DAC_BITS.SINE_RAMP_SEL) 			|
								(m_register->CTRL_REG_INT_DAC_BITS.COUNTER_UP)
							);	
			
			
			if(path == LOW_FREQUENCY)
			{
				clockSwitch = m_register->CLK_SWITCHES_BITS.DAC_CLK_ENA << 16;
					
				regDacData |= 	(
									m_register->CTRL_REG_INT_DAC_BITS.LF_HF_SEL 	| 
									m_register->CTRL_REG_INT_DAC_BITS.DAC_LF_ENA	| 
									(m_register->CTRL_REG_INT_DAC_BITS.DAC_CLK_SEL << 16)
								);
			}
			else
			{
				clockSwitch = m_register->CLK_SWITCHES_BITS.DAC_CLK_ENA;
				
				regDacData |= 	(
									(m_register->CTRL_REG_INT_DAC_BITS.LF_HF_SEL << 16) 	| 
									(m_register->CTRL_REG_INT_DAC_BITS.DAC_LF_ENA << 16)	|
									m_register->CTRL_REG_INT_DAC_BITS.DAC_CLK_SEL
								);
			}
			
			m_card->writeReg(channelBaseAddress + m_register->CLK_SWITCHES ,clockSwitch,0.0); 		// set clock //////
			m_card->writeReg(channelBaseAddress + m_register->CTRL_REG_INT_DAC,regDacData,0.0); 	// set path 
		}
	}	
}

/**
******************************************************************************

@brief arm

@param csc::SignalID signalId,CSCMultiWaveRipples *r

@return

*****************************************************************************/

void CSCMultiWaveEightCardGenerator::arm(csc::SignalID signalId,CSCMultiWaveRipples *r)
{
	apply(signalId,r);
	//m_card->wait(200E-6); //eFX just for testing if generators than always start
	arm(signalId);
}

/**
******************************************************************************

@brief arm

@param csc::SignalID signalId

@return

*****************************************************************************/

void CSCMultiWaveEightCardGenerator::arm(csc::SignalID signalId)
{
	arm(signalId,true);
}

/**
******************************************************************************

@brief arm

@param csc::SignalID signalId,bool setIt

@return

*****************************************************************************/

void CSCMultiWaveEightCardGenerator::arm(csc::SignalID signalId,bool setIt)
{
	if(m_card->setActiveDacGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;	
	} 
	 
	csc::UINT32 unitBaseAddress = m_card->getChannelUnit(); 
	csc::UINT32 value 			= m_register->CTRL_REG_INT_DAC_BITS.DAC_ARM;
	
	if(setIt == false)
	{
		value = value << 16;// clear
		m_card->writeReg(unitBaseAddress + m_register->CTRL_REG_INT_DAC,value,0.0); 	// arm

	}
	else
	{
	
		m_card->writeReg(unitBaseAddress + m_register->CTRL_REG_INT_DAC,value,0.0); 	// arm
	}
}

/**
 * measDacParClk
 *
 * @param channel  	channel
 * @param f			frequency
 *
 */

void CSCMultiWaveEightCardGenerator::measDacParClk(csc::UINT32 channel,double &f)
{
	if(m_card->isChannelDac(channel) == false)
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightCardDigitizer::measDacParClk: Error, get a ADC Channel for a DAC Command!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}

	csc::UINT32	channelBaseAddress =  m_card->getChannelAddressBy8Channel(channel);
	csc::UINT32 value;
	
	m_card->readReg(channelBaseAddress +  m_register->MEAS_DAC_PAR_CLK,value,0.0);
	
	f = value;
}

/**
 * measDcmDacClk
 *
 * @param channel  	channel
 * @param f			frequency
 *
 */

void CSCMultiWaveEightCardGenerator::measDcmDacClk(csc::UINT32 channel,double &f)
{
	if(m_card->isChannelDac(channel) == false)
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightCardDigitizer::measDcmDacClk: Error, get a ADC Channel for a DAC Command!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}

	csc::UINT32	channelBaseAddress =  m_card->getChannelAddressBy8Channel(channel);
	csc::UINT32 value;
	
	m_card->readReg(channelBaseAddress +  m_register->MEAS_DCM_DAC_CLK,value,0.0);
	
	f = value;
}

/**
 * measDacClk
 *
 * @param channel  	channel
 * @param f			frequency
 *
 */

void CSCMultiWaveEightCardGenerator::measDacClk(csc::UINT32 channel,double &f)
{
	if(m_card->isChannelDac(channel) == false)
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightCardDigitizer::measDacClk: Error, get a ADC Channel for a DAC Command!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}

	csc::UINT32	channelBaseAddress =  m_card->getChannelAddressBy8Channel(channel);
	csc::UINT32 value;
	
	m_card->readReg(channelBaseAddress +  m_register->MEAS_DAC_CLK,value,0.0);
	
	f = value;
}

/**
 * setMeasDacParClk
 *
 * @param signalId  	signalId
 * @param f				frequency
 *
 */

void CSCMultiWaveEightCardGenerator::setMeasDacParClk(csc::UINT32 signalId,double f)
{
	if(m_card->setActiveDacGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;	
	} 
	 
	csc::UINT32 unitBaseAddress = m_card->getChannelUnit(); 
	csc::UINT32 value = (csc::UINT32) (f * 1E+8);
	m_card->writeReg(unitBaseAddress +  m_register->MEAS_DAC_PAR_CLK,value,0.0);
	
}

/**
 * setMeasDcmDacClk
 *
 * @param signalId  	signalId
 * @param f				frequency
 *
 */

void CSCMultiWaveEightCardGenerator::setMeasDcmDacClk(csc::UINT32 signalId,double f)
{
	if(m_card->setActiveDacGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;	
	} 
	 
	csc::UINT32 unitBaseAddress = m_card->getChannelUnit(); 
	csc::UINT32 value = (csc::UINT32) (f * 1E+8);
	m_card->writeReg(unitBaseAddress +  m_register->MEAS_DCM_DAC_CLK,value,0.0);
	
}

/**
 * setMeasDacClk
 *
 * @param signalId  	signalId
 * @param f				frequency
 *
 */

void CSCMultiWaveEightCardGenerator::setMeasDacClk(csc::UINT32 signalId,double f)
{
	if(m_card->setActiveDacGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;	
	} 
	 
	csc::UINT32 unitBaseAddress = m_card->getChannelUnit(); 
	csc::UINT32 value = (csc::UINT32) (f * 1E+8);
	m_card->writeReg(unitBaseAddress +  m_register->MEAS_DAC_CLK,value,0.0);
	
}

/**
******************************************************************************

@brief setHfClock

@param csc::SignalID signalId

@return

*****************************************************************************/

void CSCMultiWaveEightCardGenerator::setHfClock(csc::SignalID  ,bool )
{
   fprintf(stderr,"CSCMultiWaveEightGenerator::setHfClock: NOT IMPLEMENTED in this Boardversion\n");
	
}


/**
******************************************************************************

@brief setLFClock

@param csc::SignalID signalId

@return

*****************************************************************************/

void CSCMultiWaveEightCardGenerator::setLfClock(csc::SignalID  ,bool )
{
   fprintf(stderr,"CSCMultiWaveEightGenerator::setLfClock: NOT IMPLEMENTED in this Boardversion\n");
	
}

/**
 * getHfFilter
 *
 * @param channel	channel
 * @param filter	hf filter
 *
 */

void CSCMultiWaveEightCardGenerator::getHfFilter(csc::UINT32 channel,CSC::DMD::CSCFilterSelections &filter)
{
	if(m_card->isChannelDac(channel) == false)
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightCardDigitizer::getHfFilter: Error, get a ADC Channel for a DAC Command!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}

	csc::UINT32 value;
	csc::UINT32	channelBaseAddress =  m_card->getChannelAddressBy8Channel(channel);
	
	m_card->readReg(channelBaseAddress +  m_register->HF_PATH_RELAYS,value,0.0);
	
	if(value & m_register->HF_PATH_RELAYS_BITS.DAC_HF_FILTER_1M2)
	{
		filter = F_1P2_MHZ;
	}
	else if (value & m_register->HF_PATH_RELAYS_BITS.DAC_HF_FILTER_12M)
	{
		 filter = F_12_MHZ;
	}
	else if (value & m_register->HF_PATH_RELAYS_BITS.DAC_HF_FILTER_50M)
	{
		 filter = F_50_MHZ;
	}
	else if (value & m_register->HF_PATH_RELAYS_BITS.DAC_HF_BYPASS)
	{
		 filter = BYPASS;
	}
	else
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightCardDigitizer::getHfFilter: Error, cant read valid data from Hardware!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
}

/**
 * getLfFilter
 *
 * @param channel	channel
 * @param filter	lf filter
 *
 */

void CSCMultiWaveEightCardGenerator::getLfFilter(csc::UINT32 channel,CSC::DMD::CSCFilterSelections &filter)
{
	if(m_card->isChannelDac(channel) == false)
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightCardDigitizer::getLfFilter: Error, get a ADC Channel for a DAC Command!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}

	csc::UINT32 value;
	csc::UINT32	channelBaseAddress =  m_card->getChannelAddressBy8Channel(channel);
	
	m_card->readReg(channelBaseAddress +  m_register->CTRL_REG_PMU_CONVERT,value,0.0);
	
	if(!(value & m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A1) && !(m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A0))
	{
		filter = BYPASS;
	}
	else if((value & m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A1) && !(m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A0))
	{
		filter = BYPASS;
	}
	else if((value & m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A1) && (m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A0))
	{
		filter = BYPASS;
	}
	else if(!(value & m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A1) && (m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A0))
	{
		filter = BYPASS;
	}
	else
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightCardDigitizer::getLfFilter: Error, cant read valid data from Hardware!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
}

/**
 * not implemented in this boardversion
 *
 */

void CSCMultiWaveEightCardGenerator::setCalibrationGain(csc::UINT32 signalId,CSC::DMD::CSCSignalPath ,int )
{
	 fprintf(stderr,"CSCMultiWaveEightCardGenerator::setCalibrationGain: Not implemented in this board version\n");
}

/**
 * not implemented in this boardversion
 *
 */

void CSCMultiWaveEightCardGenerator::setCalibrationOffset(csc::UINT32 signalId,CSC::DMD::CSCSignalPath ,int )
{
	 fprintf(stderr,"CSCMultiWaveEightCardGenerator::setCalibrationGain: Not implemented in this board version\n");
}

/**
 * not implemented in this boardversion
 *
 */

void CSCMultiWaveEightCardGenerator::getCalibrationGain(csc::UINT32 ,CSC::DMD::CSCSignalPath ,int &value)
{
	value = 0;
	fprintf(stderr,"CSCMultiWaveEightCardGenerator::getCalibrationGain: Not implemented in this board version\n");
}

/**
 * not implemented in this boardversion
 *
 */

void CSCMultiWaveEightCardGenerator::getCalibrationOffset(csc::UINT32 ,CSC::DMD::CSCSignalPath ,int &value)
{
	value = 0;
	fprintf(stderr,"CSCMultiWaveEightCardGenerator::getCalibrationGain: Not implemented in this board version\n");
}

/**
 * not implemented in this boardversion
 *
 */

void CSCMultiWaveEightCardGenerator::setCalibrationBaseLineGain(csc::UINT32 ,CSC::DMD::CSCSignalPath ,bool ,int value)
{
	value = 0;
	fprintf(stderr,"CSCMultiWaveEightCardGenerator::setCalibrationBaseLineGain: Not implemented in this board version\n");
}

/**
 * not implemented in this boardversion
 *
 */

void CSCMultiWaveEightCardGenerator::setCalibrationBaseLineOffset(csc::UINT32 ,CSC::DMD::CSCSignalPath ,bool ,int value)
{
	value = 0;
	fprintf(stderr,"CSCMultiWaveEightCardGenerator::setCalibrationBaseLineOffset: Not implemented in this board version\n");
}

/**
 * not implemented in this boardversion
 *
 */

void CSCMultiWaveEightCardGenerator::getCalibrationBaseLineGain(csc::UINT32 ,CSC::DMD::CSCSignalPath ,bool ,int &value)
{
	value = 0;
	fprintf(stderr,"CSCMultiWaveEightCardGenerator::getCalibrationBaseLineGain: Not implemented in this board version\n");
}

/**
 * not implemented in this boardversion
 *
 */

void CSCMultiWaveEightCardGenerator::getCalibrationBaseLineOffset(csc::UINT32 ,CSC::DMD::CSCSignalPath ,bool ,int &value)
{
	value = 0;
	fprintf(stderr,"CSCMultiWaveEightCardGenerator::getCalibrationBaseLineOffset: Not implemented in this board version\n");
}

void CSCMultiWaveEightCardGenerator::refresh(csc::UINT32)
{
	fprintf(stderr,"CSCMultiWaveEightCardGenerator::refresh: Not implemented in this board version\n");
}

/**
 * write calibration data to eeprom (ALL)
 *
 * @param signalId signalId
 *
 */

void CSCMultiWaveEightCardGenerator::dumpEeprom()
{

   csc::UINT32			data;
   csc::UINT32			addr;
   CSCMultiWaveEightEeprom *	eeprom = m_card->eeprom();
   csc::UINT32 			eepromOffset;

   for (int channel = 0; channel < 4; channel++) {
      eepromOffset = channel * eeprom->getChannelOffset();
      printf("Channel = %d\n", channel);
      for (unsigned int i = 0; i < 512; i++) {
	 addr = eepromOffset + i;
         eeprom->read(channel, addr, data);
         if ((i % 4) == 0) {
	    printf("\n%u:  %u ", addr, data); // 32_to_64_porting
         }
	 else {
	    printf("%u ", data); // 32_to_64_porting
 	 }
      }
      printf("\n");
   }

} // end CSCMultiWaveEightCardGenerator::dumpEeprom

void CSCMultiWaveEightCardGenerator::resetAdcDacCalData()
{

   int				n;
   int				channel;
   csc::UINT32			addr;
   CSCMultiWaveEightEeprom *	eeprom = m_card->eeprom();
   csc::UINT32 			eepromOffset;

   for (channel = 1; channel < 8; channel += 2) {
      eepromOffset = (channel / 2) * eeprom->getChannelOffset();
      addr = eepromOffset + m_register->EEPROM_ADC_RAM_PIPE_SEL_00;
      for (n = 0; n < 4; n++) {
	 eeprom->writeBufferd(channel, addr, 0);
         addr += 1;
      }
      addr = eepromOffset + m_register->EEPROM_DAC_RAM_PIPE_SEL_00;
      for (n = 0; n < 4; n++) {
	 eeprom->writeBufferd(channel, addr, 0);
         addr += 1;
      }
      addr = eepromOffset + m_register->EEPROM_ADC_BIT_00_DELAY;
      for (n = 0; n < 9; n++) {
         eeprom->writeBufferd(channel, addr, 0);
	 addr += 1;
      }
      addr = eepromOffset + m_register->EEPROM_DAC_BIT_00_DELAY;
      for (n = 0; n < 9; n++) {
         eeprom->writeBufferd(channel, addr, 0);
	 addr += 1;
      }
   }

} // end CSCMultiWaveEightCardGenerator::resetAdcDacCalData

void CSCMultiWaveEightCardGenerator::writeCalDataToEeprom(csc::UINT32 signalId)
{
	csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);
 
	for(int channel = 0;channelMask;channelMask = channelMask>>1,channel++)		
    	{
		CSCMultiWaveEightEeprom *eeprom = m_card->eeprom();
		csc::UINT32 eepromOffset = (channel>>1) * eeprom->getChannelOffset();   
		
		if(channelMask & 1)
		{
			csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
		
			if(m_card->isChannelAdc(channel)==false)	// is a dac
			{
			 	
				csc::UINT32 v1,v2;
				
#				if (1) // Added due to ADC/DAC delay calibration
				csc::UINT32	data;
				csc::UINT32	addr;

#			  	if (DUMP_TRAINING_EEPROM_REGISTER)
				printf("ADC PIPE SEL(CAL)\n");
#				endif
				addr = eepromOffset +
					m_register->EEPROM_ADC_RAM_PIPE_SEL_00;
			        for (csc::UINT32 i = 0; i < 4; i++) {
			           m_card->readReg(
					channelBaseAddress + 0xFE4 + i * 4,
						data, 0.0);
				   data &= 0x036DB6DB;
				   data |= 0x04924924;
#				   if (DUMP_TRAINING_EEPROM_REGISTER)
				   printf("%lX ", data);
#				   endif
				   eeprom->writeBufferd(signalId, addr, data);
				   addr += 1;
				}
#			  	if (DUMP_TRAINING_EEPROM_REGISTER)
				printf("\nDAC PIPE SEL(CAL)\n");
#				endif
				addr = eepromOffset +
					m_register->EEPROM_DAC_RAM_PIPE_SEL_00;
			        for (csc::UINT32 i = 0; i < 4; i++) {
			           m_card->readReg(
					channelBaseAddress + 0xFA4 + i * 4,
						data, 0.0);
				   data &= 0x036DB6DB;
				   data |= 0x04924924;
#				   if (DUMP_TRAINING_EEPROM_REGISTER)
				   printf("%lX ", data);
#				   endif
				   eeprom->writeBufferd(signalId, addr, data);
				   addr += 1;
				}

#			  	if (DUMP_TRAINING_EEPROM_REGISTER)
				printf("\nADC DELAY(CAL)\n");
#				endif
				addr = eepromOffset +
					m_register->EEPROM_ADC_BIT_00_DELAY;
			        for (csc::UINT32 i = 0; i < 9; i++) {
			           m_card->readReg(
					channelBaseAddress + 0xFC0 + i * 4,
						data, 0.0);
				   data &= 0x7F7F7F7F;
				   data |= 0x80808080;
#				   if (DUMP_TRAINING_EEPROM_REGISTER)
				   printf("%lX ", data);
#				   endif
				   eeprom->writeBufferd(signalId, addr, data);
				   addr += 1;
				}

#			  	if (DUMP_TRAINING_EEPROM_REGISTER)
				printf("\nDAC DELAY(CAL)\n");
#				endif
				addr = eepromOffset +
					m_register->EEPROM_DAC_BIT_00_DELAY;
			        for (csc::UINT32 i = 0; i < 9; i++) {
			           m_card->readReg(
					channelBaseAddress + 0xF80 + i * 4,
						data, 0.0);
				   data &= 0x7F7F7F7F;
				   data |= 0x80808080;
#				   if (DUMP_TRAINING_EEPROM_REGISTER)
				   printf("%lX ", data);
#				   endif
				   eeprom->writeBufferd(signalId, addr, data);
				   addr += 1;
				}
				eeprom->writeBufferd(signalId,
					eepromOffset + 
					m_register->EEPROM_DAC_RESERVED_ONE, 0);
				eeprom->writeBufferd(signalId,
					eepromOffset + 
					m_register->EEPROM_DAC_RESERVED_TWO, 0);
				eeprom->writeBufferd(signalId,
					eepromOffset + 
					m_register->EEPROM_DAC_CAL_RAM_CSR, 3);
				eeprom->writeBufferd(signalId,
					eepromOffset + 
					m_register->EEPROM_ADC_RESERVED_ONE, 0);
				eeprom->writeBufferd(signalId,
					eepromOffset + 
					m_register->EEPROM_ADC_RESERVED_TWO, 0);
				eeprom->writeBufferd(signalId,
					eepromOffset + 
					m_register->EEPROM_ADC_CAL_RAM_CSR, 3);

#				if (0) // Testing usage 
                                dumpEeprom();
				resetAdcDacCalData();
#				endif  // Testing usage
#				endif  // Added due to ADC/DAC delay calibration

				for(unsigned int i = 0;i < m_register->mc_dacCalLfRangeCount;i++)
				{
					for(unsigned int j = 0;j < m_register->mc_dacCalLfFilterCount;j++)
					{
						m_card->readReg(channelBaseAddress  + m_register->DAC_LF_CAL_GAIN_R_XX_F_XX[i][j],v1,0.0);
						m_card->readReg(channelBaseAddress  + m_register->DAC_LF_CAL_OFFSET_R_XX_F_XX[i][j],v2,0.0);
						
						eeprom->writeBufferd(signalId,eepromOffset + m_register->DAC_LF_EEPROM_GAIN_R_XX_F_XX[i][j],v1);
						eeprom->writeBufferd(signalId,eepromOffset + m_register->DAC_LF_EEPROM_OFFSET_R_XX_F_XX[i][j],v2);
						
						m_card->readReg(channelBaseAddress  + m_register->DAC_LF_BASE_N_OFFSET_R_XX_F_XX[i][j],v1,0.0);
						m_card->readReg(channelBaseAddress  + m_register->DAC_LF_BASE_P_OFFSET_R_XX_F_XX[i][j],v2,0.0);
						
						eeprom->writeBufferd(signalId,eepromOffset + m_register->DAC_LF_EEPROM_BASE_N_OFFSET_R_XX_F_XX[i][j],v1);
						eeprom->writeBufferd(signalId,eepromOffset + m_register->DAC_LF_EEPROM_BASE_P_OFFSET_R_XX_F_XX[i][j],v2);
					}
				}
				
				for(unsigned int i = 0;i < m_register->mc_dacCalHfRangeCount;i++)
				{
					for(unsigned int j = 0;j < m_register->mc_dacCalHfFilterCount;j++)
					{
						m_card->readReg(channelBaseAddress  + m_register->DAC_HF_CAL_GAIN_R_XX_F_XX[i][j],v1,0.0);
						m_card->readReg(channelBaseAddress  + m_register->DAC_HF_CAL_OFFSET_R_XX_F_XX[i][j],v2,0.0);
						
						eeprom->writeBufferd(signalId,eepromOffset + m_register->DAC_HF_EEPROM_GAIN_R_XX_F_XX[i][j],v1);
						eeprom->writeBufferd(signalId,eepromOffset + m_register->DAC_HF_EEPROM_OFFSET_R_XX_F_XX[i][j],v2);
						
						m_card->readReg(channelBaseAddress  + m_register->DAC_HF_BASE_N_OFFSET_R_XX_F_XX[i][j],v1,0.0);
						m_card->readReg(channelBaseAddress  + m_register->DAC_HF_BASE_P_OFFSET_R_XX_F_XX[i][j],v2,0.0);
						
						eeprom->writeBufferd(signalId,eepromOffset + m_register->DAC_HF_EEPROM_BASE_N_OFFSET_R_XX_F_XX[i][j],v1);
						eeprom->writeBufferd(signalId,eepromOffset + m_register->DAC_HF_EEPROM_BASE_P_OFFSET_R_XX_F_XX[i][j],v2);
					}
				}
				
				//
					
				m_card->readReg(channelBaseAddress  + m_register->DAC_LF_BASE_N_GAIN,v1,0.0);
				m_card->readReg(channelBaseAddress  + m_register->DAC_LF_BASE_P_GAIN,v2,0.0);
				
				eeprom->writeBufferd(signalId,eepromOffset + m_register->DAC_LF_EEPROM_BASE_N_GAIN,v1);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->DAC_LF_EEPROM_BASE_P_GAIN,v2);
				
				m_card->readReg(channelBaseAddress  + m_register->DAC_HF_BASE_N_GAIN,v1,0.0);
				m_card->readReg(channelBaseAddress  + m_register->DAC_HF_BASE_P_GAIN,v2,0.0);
				
				eeprom->writeBufferd(signalId,eepromOffset + m_register->DAC_HF_EEPROM_BASE_N_GAIN,v1);
				eeprom->writeBufferd(signalId,eepromOffset + m_register->DAC_HF_EEPROM_BASE_P_GAIN,v2);

				// flush
				
				eeprom->flushBuffer(signalId);
			}
		}
	}
}

bool CSCMultiWaveEightCardGenerator::restoreEepromCalData(csc::UINT32 signalId)
{

   int				fd;
   csc::UINT32			data;
   CSCMultiWaveEightEeprom *	eeprom = m_card->eeprom();

   if ((fd=open("./mwave_eeprom.bin", O_RDONLY, 0744)) == -1)
   {
      printf("Failed to open file to restore cal data.\n");
      return false;
   }
   else 
   {
      printf("File ./mwave_eeprom.bin is opened to restore cal data.\n");
   }

   for (csc::UINT32 eepromOffset = 0; eepromOffset < 0x800; eepromOffset++)
   {
      read(fd, &data, 4);
      eeprom->writeBufferd(signalId, eepromOffset, data);
   }
   eeprom->flushBuffer(signalId);
   close(fd);
   return true;

} // end restoreEepromCalData

void CSCMultiWaveEightCardGenerator::resetEeprom(csc::UINT32 signalId)
{

  
   csc::UINT32			data;
   CSCMultiWaveEightEeprom *	eeprom = m_card->eeprom();

   data = 0;
   for (csc::UINT32 eepromOffset = 0; eepromOffset < 0x800; eepromOffset++)
   {
      eeprom->writeBufferd(signalId, eepromOffset, data);
   }
   eeprom->flushBuffer(signalId);

} // end resetEeprom


/**
 * read calibration data from eeprom (ALL)
 *
 * @param signalId signalId
 *
 */

void CSCMultiWaveEightCardGenerator::readCalDataFromEeprom(csc::UINT32 signalId)
{
    LTXC::Core::Register &reg(LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister());
	csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);

#	if (RESET_EEPROM_ENABLE)
	resetEeprom(signalId);
#	endif
#	if (RESTORE_EEPROM_CAL_DATA_ENABLE)
        restoreEepromCalData(signalId);
#	endif
#       if (SAVE_EEPROM_CAL_DATA_ENABLE)
        saveEepromCalData();
#	endif

	for(int channel = 0;channelMask;channelMask = channelMask >> 1,channel++)		
    {
		CSCMultiWaveEightEeprom *eeprom = m_card->eeprom();
		csc::UINT32 eepromOffset = (channel>>1) * eeprom->getChannelOffset();   
		
	
		if(channelMask & 1)
		{
			csc::UINT32 channelBaseAddress = m_card->getChannelAddressBy8Channel(channel);
		
			if(m_card->isChannelAdc(channel)==false)	// is a dac
			{
			 	
				csc::UINT32 v1,v2;
				
#				if (1) // Added due to ADC/DAC delay calibration
				csc::UINT32	data;
				csc::UINT32	addr;
#				if (DUMP_TRAINING_EEPROM_REGISTER)
				csc::UINT32	value;
#				endif

				addr = eepromOffset +
					m_register->EEPROM_ADC_RAM_PIPE_SEL_00;
#				if (DUMP_TRAINING_EEPROM_REGISTER)
				printf("ADC PIPE SEL:\n");
#				endif
			        for (csc::UINT32 i = 0; i < 4; i++) {
				   eeprom->read(channel, addr, data);
#				   if (DUMP_TRAINING_EEPROM_REGISTER)
				   printf("EEPROM=%lX:", data);
				   m_card->readReg(channelBaseAddress +
						0xFE4 + i * 4,value,0.0);
				   printf("Reg before write=%lX:", value);
#				   endif
			           m_card->writeReg(
					channelBaseAddress + 0xFE4 + i * 4,
					data, 0.0);
#				   if (DUMP_TRAINING_EEPROM_REGISTER)
				   m_card->readReg(channelBaseAddress +
						0xFE4 + i * 4,value,0.0);
				   printf("Reg after write=%lX\n", value);
#				   endif
				   addr += 1;
				}

				addr = eepromOffset +
					m_register->EEPROM_DAC_RAM_PIPE_SEL_00;
#				if (DUMP_TRAINING_EEPROM_REGISTER)
				printf("DAC PIPE SEL:\n");
#				endif
			        for (csc::UINT32 i = 0; i < 4; i++) {
				   eeprom->read(channel, addr, data);
#				   if (DUMP_TRAINING_EEPROM_REGISTER)
				   printf("EEPROM=%lX:", data);
				   m_card->readReg(channelBaseAddress +
						0xFA4 + i * 4,value,0.0);
				   printf("Reg before write=%lX:", value);
#				   endif
			           m_card->writeReg(
					channelBaseAddress + 0xFA4 + i * 4,
					data, 0.0);
#				   if (DUMP_TRAINING_EEPROM_REGISTER)
				   m_card->readReg(channelBaseAddress +
						0xFA4 + i * 4,value,0.0);
				   printf("Reg after write=%lX\n", value);
#				   endif
				   addr += 1;
				}
			        
				addr = eepromOffset +
					m_register->EEPROM_ADC_BIT_00_DELAY;
#				if (DUMP_TRAINING_EEPROM_REGISTER)
				printf("ADC DELAY:\n");
#				endif
			        for (csc::UINT32 i = 0; i < 9; i++) {
				   eeprom->read(channel, addr, data);
#				   if (DUMP_TRAINING_EEPROM_REGISTER)
				   printf("EEPROM=%lX:", data);
				   m_card->readReg(channelBaseAddress +
						0xFC0 + i * 4,value,0.0);
				   printf("Reg before write=%lX:", value);
#				   endif
			           m_card->writeReg(
					channelBaseAddress + 0xFC0 + i * 4,
					data, 0.0);
#				   if (DUMP_TRAINING_EEPROM_REGISTER)
				   m_card->readReg(channelBaseAddress +
						0xFC0 + i * 4,value,0.0);
				   printf("Reg after write=%lX\n", value);
#				   endif
				   addr += 1;
				}

				addr = eepromOffset +
					m_register->EEPROM_DAC_BIT_00_DELAY;
#				if (DUMP_TRAINING_EEPROM_REGISTER)
				printf("DAC DELAY:\n");
#				endif
			        for (csc::UINT32 i = 0; i < 9; i++) {
				   eeprom->read(channel, addr, data);
#				   if (DUMP_TRAINING_EEPROM_REGISTER)
				   printf("EEPROM=%lX:", data);
				   m_card->readReg(channelBaseAddress +
						0xF80 + i * 4,value,0.0);
				   printf("Reg before write=%lX:", value);
#				   endif
			           m_card->writeReg(
					channelBaseAddress + 0xF80 + i * 4,
						data, 0.0);
#				   if (DUMP_TRAINING_EEPROM_REGISTER)
				   m_card->readReg(channelBaseAddress +
						0xF80 + i * 4,value,0.0);
				   printf("Reg after write=%lX\n", value);
#				   endif

				   addr += 1;
				}

				// These two registers must be written at the 
				// last to activate all previous register 
				// writings.
			        m_card->writeReg(
					channelBaseAddress + 0xFFC, 3, 0.0);
			        m_card->writeReg(
					channelBaseAddress + 0xFBC, 3, 0.0);

#				if (0) // Testing usage
                                dumpEeprom();
				resetAdcDacCalData();
#				endif  // Testing usage
#				endif  // Added due to ADC/DAC delay calibration

				for(unsigned int i = 0;i < m_register->mc_dacCalLfRangeCount;i++)
				{
					for(unsigned int j = 0;j < m_register->mc_dacCalLfFilterCount;j++)
					{
						eeprom->read(channel,eepromOffset + m_register->DAC_LF_EEPROM_GAIN_R_XX_F_XX[i][j],v1);
						eeprom->read(channel,eepromOffset + m_register->DAC_LF_EEPROM_OFFSET_R_XX_F_XX[i][j],v2);
						
						m_card->writeReg(channelBaseAddress  + m_register->DAC_LF_CAL_GAIN_R_XX_F_XX[i][j],v1,0.0);
                        reg.waitForTag(reg.getTag(0));
						m_card->writeReg(channelBaseAddress  + m_register->DAC_LF_CAL_OFFSET_R_XX_F_XX[i][j],v2,0.0);
						
						eeprom->read(channel,eepromOffset + m_register->DAC_LF_EEPROM_BASE_N_OFFSET_R_XX_F_XX[i][j],v1);
						eeprom->read(channel,eepromOffset + m_register->DAC_LF_EEPROM_BASE_P_OFFSET_R_XX_F_XX[i][j],v2);
						
						m_card->writeReg(channelBaseAddress  + m_register->DAC_LF_BASE_N_OFFSET_R_XX_F_XX[i][j],v1,0.0);
                        reg.waitForTag(reg.getTag(0));
						m_card->writeReg(channelBaseAddress  + m_register->DAC_LF_BASE_P_OFFSET_R_XX_F_XX[i][j],v2,0.0);
                        reg.waitForTag(reg.getTag(0));
					}
				}
				
				for(unsigned int i = 0;i < m_register->mc_dacCalHfRangeCount;i++)
				{
					for(unsigned int j = 0;j < m_register->mc_dacCalHfFilterCount;j++)
					{
						eeprom->read(channel,eepromOffset + m_register->DAC_HF_EEPROM_GAIN_R_XX_F_XX[i][j],v1);
						eeprom->read(channel,eepromOffset + m_register->DAC_HF_EEPROM_OFFSET_R_XX_F_XX[i][j],v2);
						
						m_card->writeReg(channelBaseAddress  + m_register->DAC_HF_CAL_GAIN_R_XX_F_XX[i][j],v1,0.0);
                        reg.waitForTag(reg.getTag(0));
						m_card->writeReg(channelBaseAddress  + m_register->DAC_HF_CAL_OFFSET_R_XX_F_XX[i][j],v2,0.0);

						eeprom->read(channel,eepromOffset + m_register->DAC_HF_EEPROM_BASE_N_OFFSET_R_XX_F_XX[i][j],v1);
						eeprom->read(channel,eepromOffset + m_register->DAC_HF_EEPROM_BASE_P_OFFSET_R_XX_F_XX[i][j],v2);
						
						m_card->writeReg(channelBaseAddress  + m_register->DAC_HF_BASE_N_OFFSET_R_XX_F_XX[i][j],v1,0.0);
                        reg.waitForTag(reg.getTag(0));
						m_card->writeReg(channelBaseAddress  + m_register->DAC_HF_BASE_P_OFFSET_R_XX_F_XX[i][j],v2,0.0);
                        reg.waitForTag(reg.getTag(0));
					}
				}
				
				//
				eeprom->read(channel,eepromOffset + m_register->DAC_LF_EEPROM_BASE_N_GAIN,v1);
				eeprom->read(channel,eepromOffset + m_register->DAC_LF_EEPROM_BASE_P_GAIN,v2);
				
				m_card->writeReg(channelBaseAddress  + m_register->DAC_LF_BASE_N_GAIN,v1,0.0);
                reg.waitForTag(reg.getTag(0));
				m_card->writeReg(channelBaseAddress  + m_register->DAC_LF_BASE_P_GAIN,v2,0.0);
				
				eeprom->read(channel,eepromOffset + m_register->DAC_HF_EEPROM_BASE_N_GAIN,v1);
				eeprom->read(channel,eepromOffset + m_register->DAC_HF_EEPROM_BASE_P_GAIN,v2);
				
				m_card->writeReg(channelBaseAddress  + m_register->DAC_HF_BASE_N_GAIN,v1,0.0);
                reg.waitForTag(reg.getTag(0));
				m_card->writeReg(channelBaseAddress  + m_register->DAC_HF_BASE_P_GAIN,v2,0.0);
                reg.waitForTag(reg.getTag(0));
			}
		}
	}
}

/**
 * linkLfFSPositive
 *
 * @param signalId 	signalId
 * @param on 		true if on
 *
 */

void CSCMultiWaveEightCardGenerator::linkLfFSPositive(csc::UINT32 signalId,bool on)
{
	if(m_card->setActiveDacGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;	
	} 
	 	
	csc::UINT32 unitBaseAddress = m_card->getChannelUnit();
	csc::UINT32 value=0; 
	
	if(on == true)
	{
		value =  m_register->CTRL_REG_ADC_BITS.DAC_LF_FS_LINK_P << 16;	// low active
	}
	else
	{
		value =  m_register->CTRL_REG_ADC_BITS.DAC_LF_FS_LINK_P;
	}
	
	
	m_card->writeReg(unitBaseAddress + m_register->CTRL_REG_ADC,value,0.0);	// write value	
}

/**
 * linkHfFSPositive
 *
 * @param signalId 	signalId
 * @param on 		true if on
 *
 */

void CSCMultiWaveEightCardGenerator::linkLfFSNegative(csc::UINT32 signalId,bool on)
{
	if(m_card->setActiveDacGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;	
	} 
	 	
	csc::UINT32 unitBaseAddress = m_card->getChannelUnit(); 
	csc::UINT32 value=0;
	
	if(on == true)
	{
		value =  m_register->CTRL_REG_ADC_BITS.DAC_LF_FS_LINK_N << 16;	// low active
	}
	else
	{
		value =  m_register->CTRL_REG_ADC_BITS.DAC_LF_FS_LINK_N;
	}
	
	
	m_card->writeReg(unitBaseAddress + m_register->CTRL_REG_ADC,value,0.0);	// write value	
}

void CSCMultiWaveEightCardGenerator::forceEvent(csc::UINT32 signalId,CSC::DMD::CSCTriggerForceEvent fe)
{
	if(m_card->setActiveDacGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;	
	} 
	
	csc::UINT32 unitBaseAddress = m_card->getChannelUnit(); 
	
	switch(fe)
	{
		case	FE_STEP_TRIGGER:	m_card->writeReg(unitBaseAddress + m_register->AWG_TRIGGER_CON,m_register->AWG_TRIGGER_CON_BITS.SW_DO_TRIGGER,0.0);
									break;
		case	FE_START		:	start(signalId);
									break;
									
		case	FE_RAMP_UP:         break;
		case	FE_RAMP_DOWN:		break;
				
		default:	std::ostringstream message;

					message << "CSCMultiWaveEightCardGenerator::forceEvent: Undefined or not supported CSC::DMD::CSCTriggerForceEvent";
	
					CSCErrorMultiWaveException e(message.str());
					e.setFormattedMessage(e.getFormat(), message.str().c_str());

					throw e;
	}
}

// new triggers

void CSCMultiWaveEightCardGenerator::selectStartInput(csc::SignalID signalId,const CSC::DMD::CSCTriggerQualification &qual)
{
	if(m_card->setActiveDacGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;	
	} 
	
	csc::UINT32 unitBaseAddress = m_card->getChannelUnit(); 
	
	csc::UINT32 value = 0;  
		
	// clear source and conditions
		
	value |= m_register->AWG_TRIGGER_CON_BITS.START_BP_LB_MUX 	<< 16;
	value |= m_register->AWG_TRIGGER_CON_BITS.START_MODE_MUX_0  << 16;
	value |= m_register->AWG_TRIGGER_CON_BITS.START_MODE_MUX_1	<< 16;
	value |= m_register->AWG_TRIGGER_CON_BITS.START_EDGE_MUX_0	<< 16;
	value |= m_register->AWG_TRIGGER_CON_BITS.START_EDGE_MUX_1	<< 16;
	value |= m_register->AWG_TRIGGER_CON_BITS.START_ENABLE_TRIGGER  << 16;

	switch(qual)
	{
		case TQ_SOFTWARE		:	break;	// all disable
		
		case TQ_GATE_LB         :	value |= m_register->AWG_TRIGGER_CON_BITS.START_MODE_MUX_0;	// normal
									value |= m_register->AWG_TRIGGER_CON_BITS.START_ENABLE_TRIGGER;	// direct
									value |= m_register->AWG_TRIGGER_CON_BITS.START_BP_LB_MUX;	// LB
		                            break;
									
		case TQ_GATE_BP         :   value |= m_register->AWG_TRIGGER_CON_BITS.START_MODE_MUX_0;	// normal
									value |= m_register->AWG_TRIGGER_CON_BITS.START_ENABLE_TRIGGER;	// direct
									break;
		
		case TQ_GATE_INVERTED_LB:	value |= m_register->AWG_TRIGGER_CON_BITS.START_MODE_MUX_0;	// inv-
									value |= m_register->AWG_TRIGGER_CON_BITS.START_MODE_MUX_1;	// verted
									value |= m_register->AWG_TRIGGER_CON_BITS.START_ENABLE_TRIGGER;	// direct
									value |= m_register->AWG_TRIGGER_CON_BITS.START_BP_LB_MUX;	// LB
									break;
		
		case TQ_GATE_INVERTED_BP:   value |= m_register->AWG_TRIGGER_CON_BITS.START_MODE_MUX_0;	// inv-
									value |= m_register->AWG_TRIGGER_CON_BITS.START_MODE_MUX_1;	// verted
									value |= m_register->AWG_TRIGGER_CON_BITS.START_ENABLE_TRIGGER;	// direct
									break;
		
		case TQ_RISING_EDGE_LB  :   value |= m_register->AWG_TRIGGER_CON_BITS.START_EDGE_MUX_0; // RISING EDGE 
									value |= m_register->AWG_TRIGGER_CON_BITS.START_BP_LB_MUX;	// LB
									break;
									
		case TQ_RISING_EDGE_BP  :	value |= m_register->AWG_TRIGGER_CON_BITS.START_EDGE_MUX_0; // RISING EDGE 
		                          	break;
								   
		case TQ_FALLING_EDGE_LB :   value |= m_register->AWG_TRIGGER_CON_BITS.START_EDGE_MUX_1;	// FALING EDGE
									value |= m_register->AWG_TRIGGER_CON_BITS.START_BP_LB_MUX;	// LB
									break;
	
		case TQ_FALLING_EDGE_BP :   value |= m_register->AWG_TRIGGER_CON_BITS.START_EDGE_MUX_1;	// FALING EDGE
									break;
		
		case TQ_ANY_EDGE_LB     :   value |= m_register->AWG_TRIGGER_CON_BITS.START_EDGE_MUX_0;	// ANY  
									value |= m_register->AWG_TRIGGER_CON_BITS.START_EDGE_MUX_1;	// EDGE
									value |= m_register->AWG_TRIGGER_CON_BITS.START_BP_LB_MUX;	// LB
									break;
		
		case TQ_ANY_EDGE_BP     :   value |= m_register->AWG_TRIGGER_CON_BITS.START_EDGE_MUX_0;	// ANY  
									value |= m_register->AWG_TRIGGER_CON_BITS.START_EDGE_MUX_1;	// EDGE
									break;
									
		default:					std::ostringstream message;

									message << "CSCMultiWaveEightCardGenerator::selectStartInput: Undefined or not supported CSC::DMD::CSCTriggerQualification.";
	
									CSCErrorMultiWaveException e(message.str());
									e.setFormattedMessage(e.getFormat(), message.str().c_str());

									throw e;
}
	
	m_card->writeReg(unitBaseAddress + m_register->AWG_TRIGGER_CON,value,0.0);	// write value	
}

void CSCMultiWaveEightCardGenerator::selectStepTrigger(csc::SignalID signalId,const CSC::DMD::CSCTriggerQualification &qual)
{
	if(m_card->setActiveDacGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;	
	} 
	
	csc::UINT32 unitBaseAddress = m_card->getChannelUnit(); 
	
	csc::UINT32 value = 0;  
	
	// clear source and conditions
 
	value |= m_register->AWG_TRIGGER_CON_BITS.TRIGGER_BP_LB_MUX	<< 16; 
	value |= m_register->AWG_TRIGGER_CON_BITS.TRIGGER_EDGE_MUX_0	<< 16; 
	value |= m_register->AWG_TRIGGER_CON_BITS.TRIGGER_EDGE_MUX_1	<< 16; 
	
	switch(qual)
	{
		case TQ_SOFTWARE		:	break;
		
		case TQ_RISING_EDGE_LB	:	value |= m_register->AWG_TRIGGER_CON_BITS.TRIGGER_EDGE_MUX_0; // RISING EDGE 
									value |= m_register->AWG_TRIGGER_CON_BITS.TRIGGER_BP_LB_MUX;	// LB
									break;
									
		case TQ_RISING_EDGE_BP	:   value |= m_register->AWG_TRIGGER_CON_BITS.TRIGGER_EDGE_MUX_0; // RISING EDGE 
		                            break;
									
		case TQ_FALLING_EDGE_LB	:	value |= m_register->AWG_TRIGGER_CON_BITS.TRIGGER_EDGE_MUX_1;	// FALING EDGE
									value |= m_register->AWG_TRIGGER_CON_BITS.TRIGGER_BP_LB_MUX;	// LB
									break;
									
		case TQ_FALLING_EDGE_BP	:   value |= m_register->AWG_TRIGGER_CON_BITS.TRIGGER_EDGE_MUX_1;	// FALING EDGE
									break;
									
		case TQ_ANY_EDGE_LB		:	value |= m_register->AWG_TRIGGER_CON_BITS.TRIGGER_EDGE_MUX_0;	// ANY  
									value |= m_register->AWG_TRIGGER_CON_BITS.TRIGGER_EDGE_MUX_1;	// EDGE
									value |= m_register->AWG_TRIGGER_CON_BITS.TRIGGER_BP_LB_MUX;	// LB
									break;
									
		case TQ_ANY_EDGE_BP		:  	value |= m_register->AWG_TRIGGER_CON_BITS.TRIGGER_EDGE_MUX_0;	// ANY  
									value |= m_register->AWG_TRIGGER_CON_BITS.TRIGGER_EDGE_MUX_1;	// EDGE
									break;
					
		case TQ_DISABLE			:	break;	// will checked later again
		
		default:
									std::ostringstream message;
						
									message << "CSCMultiWaveEightCardGenerator::selectStepTrigger: Undefined or not supported CSC::DMD::CSCTriggerQualification.";
							
									CSCErrorMultiWaveException e(message.str());
									e.setFormattedMessage(e.getFormat(), message.str().c_str());
						
									throw e;
	}
	
	// disable check
	
	if(qual == TQ_DISABLE)
	{
		value |= m_register->AWG_TRIGGER_CON_BITS.DAC_MODE << 16;	// disable
	}
	else
	{
		value |= m_register->AWG_TRIGGER_CON_BITS.DAC_MODE;	// enable
	}
	
	m_card->writeReg(unitBaseAddress + m_register->AWG_TRIGGER_CON,value,0.0);	// write value	
}

void CSCMultiWaveEightCardGenerator::selectRampCtrl(csc::SignalID signalId,const CSC::DMD::CSCTriggerQualification &qual)
{
	if(m_card->setActiveDacGroup(signalId,this) == false)	// check and do nothig if no channel for this board is selected
	{
		return;	
	} 
	
	csc::UINT32 unitBaseAddress = m_card->getChannelUnit(); 
	
	csc::UINT32 value = 0; 
	
	// clear source and conditions

	value |= m_register->AWG_TRIGGER_CON_BITS.LOOP_BP_LB_MUX	<< 16;                                                                
	value |= m_register->AWG_TRIGGER_CON_BITS.LOOP_MODE_MUX_0	<< 16; 
	value |= m_register->AWG_TRIGGER_CON_BITS.LOOP_MODE_MUX_1	<< 16; 
	
	switch(qual)
	{
		case TQ_SOFTWARE		:	break;
		
		case TQ_DIRECT_LB		:	value |= m_register->AWG_TRIGGER_CON_BITS.LOOP_MODE_MUX_1;	// direct
									value |= m_register->AWG_TRIGGER_CON_BITS.LOOP_BP_LB_MUX;	// LB
									break;
									
		case TQ_DIRECT_BP		:	value |= m_register->AWG_TRIGGER_CON_BITS.LOOP_MODE_MUX_1;	// direct
									break;
		
		case TQ_INVERTED_LB		:	value |= m_register->AWG_TRIGGER_CON_BITS.LOOP_MODE_MUX_0;	// inv-
									value |= m_register->AWG_TRIGGER_CON_BITS.LOOP_MODE_MUX_1;	// erted
									value |= m_register->AWG_TRIGGER_CON_BITS.LOOP_BP_LB_MUX;	// LB
									break;
									
		case TQ_INVERTED_BP		:	value |= m_register->AWG_TRIGGER_CON_BITS.LOOP_MODE_MUX_0;	// inv-
									value |= m_register->AWG_TRIGGER_CON_BITS.LOOP_MODE_MUX_1;	// erted
									break;
		
		case TQ_DISABLE			:	break;	// not supported yet
		
		default:
									std::ostringstream message;
												
									message << "CSCMultiWaveEightCardGenerator::selectRampCtrl: Undefined or not supported CSC::DMD::CSCTriggerQualification.";
													
									CSCErrorMultiWaveException e(message.str());
									e.setFormattedMessage(e.getFormat(), message.str().c_str());
												
									throw e;
	}
	
	m_card->writeReg(unitBaseAddress + m_register->AWG_TRIGGER_CON,value,0.0);	// write value	
	
}

