#include "CSCMultiWaveEightCard.h"
#include "CSCMultiWaveEightCardPmuV4.h"
#include "CSCMultiWaveDLog.h"

using namespace CSC::DMD;

using namespace multiwave;
using namespace multiwave::pmu;

/**
******************************************************************************

@brief CSCMultiWaveEightCardPmuV4

@param CSCMultiWaveEightCard *card

@return 

*****************************************************************************/

CSCMultiWaveEightCardPmuV4::CSCMultiWaveEightCardPmuV4(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveEightCardPmuV2(p) 
{
	MW_LOG << "CSCMultiWaveEightCardPmuV4::CSCMultiWaveEightCardPmuV4" << (void*) p << MW_LOG_END;
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightCardPmuV4

@param 

@return 

*****************************************************************************/

CSCMultiWaveEightCardPmuV4::~CSCMultiWaveEightCardPmuV4()
{
	MW_LOG << "CSCMultiWaveEightCardPmuV4::~CSCMultiWaveEightCardPmuV4" << MW_LOG_END;
}

/**
******************************************************************************

@brief initRegister

@param 

@return 

*****************************************************************************/

void CSCMultiWaveEightCardPmuV4::initRegister()
{
	// register setup (polymorph between constructors!)
	
	m_register->DAC_VFORCE			= 0x100;
	m_register->DAC_IFORCE			= 0x104;
	m_register->DAC_PCLAMP			= 0x108;
	m_register->DAC_NCLAMP			= 0x10C;
	
	m_register->ADC_VFORCE			= 0x110;
	m_register->ADC_IFORCE			= 0x114;
	m_register->ADC_PCLAMP			= 0x118;
	m_register->ADC_NCLAMP			= 0x11C;
	
	m_register->DAC_REGISTER				= 0x120;
	
	m_register->DAC_REGISTER_BITS.DISABLE	= 1<<0;
	m_register->DAC_REGISTER_BITS.HI_ZMSR	= 1<<1;
	m_register->DAC_REGISTER_BITS.HI_ZFORCE	= 1<<2;
	m_register->DAC_REGISTER_BITS.CLENABLE	= 1<<3;
	m_register->DAC_REGISTER_BITS.RS0		= 1<<4;
	m_register->DAC_REGISTER_BITS.RS1		= 1<<5;
	m_register->DAC_REGISTER_BITS.RS2		= 1<<6;
	m_register->DAC_REGISTER_BITS.MMODE		= 1<<7;
	m_register->DAC_REGISTER_BITS.FMODE		= 1<<8;
	m_register->DAC_REGISTER_BITS.INMODE	= 1<<9;
	
	m_register->ADC_REGISTER				= 0x124;
	
	m_register->ADC_REGISTER_BITS.DISABLE	= 1<<0;
	m_register->ADC_REGISTER_BITS.HI_ZMSR	= 1<<1;
	m_register->ADC_REGISTER_BITS.HI_ZFORCE	= 1<<2;
	m_register->ADC_REGISTER_BITS.CLENABLE	= 1<<3;
	m_register->ADC_REGISTER_BITS.RS0		= 1<<4;
	m_register->ADC_REGISTER_BITS.RS1		= 1<<5;
	m_register->ADC_REGISTER_BITS.RS2		= 1<<6;
	m_register->ADC_REGISTER_BITS.MMODE		= 1<<7;
	m_register->ADC_REGISTER_BITS.FMODE		= 1<<8;
	m_register->ADC_REGISTER_BITS.INMODE	= 1<<9;

	m_register->DAC_DATA					= 0x140;
	m_register->DAC_PMU_NUM_OF_SAMPLES		= 0x148;
	m_register->DAC_STATUS					= 0x14c;

	m_register->DAC_SAMPLE_FREQ				= 0x150;
	m_register->ADC_DATA					= 0x180;
	m_register->ADC_PMU_NUM_OF_SAMPLES		= 0x188;
	m_register->ADC_STATUS					= 0x18c;
	m_register->ADC_SAMPLE_FREQ				= 0x190;
	
	m_register->MEAS_START					= 0x1b0;
	
	m_register->MEAS_START_BITS.ADC_MEAS_START	= 1 << 1;
	m_register->MEAS_START_BITS.DAC_MEAS_START	= 1 << 0;

	m_register->CTRL_REG_PMU_CONVERT		= 0x1e0;
	
	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_SENSE_SELECT	= 1 << 0;
	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_MEAS_MODE		= 1 << 1;
	m_register->CTRL_REG_PMU_CONVERT_BITS.ADC_SENSE_SELECT	= 1 << 2;
	m_register->CTRL_REG_PMU_CONVERT_BITS.ADC_MEAS_MODE		= 1 << 3;
	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_PMU_HIZA		= 1 << 4;
        
	m_register->CTRL_REG_PMU_CONVERT_BITS.ADC_PMU_HIZB		= 1 << 5;
	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_DDS_SEL		= 1 << 6;
	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_GND_S_SEL		= 1 << 7;
	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_HF_VCOM_SEL	= 1 << 8;
        
	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A0	= 1 << 9;
	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A1	= 1 << 10;
	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_FILTER_A2	= 1 << 11;
	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_RANGE_A0	= 1 << 12;
        
	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_RANGE_A1	= 1 << 13;
	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_LF_VCOM_SEL	= 1 << 14;
	m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_HF_PD			= 1 << 15;
	
	((multiwave::extended::validRegister*)m_register->CTRL_REG_PMU_CONVERT_BITS.DAC_RAM_ZZ)->forbid();	// v0
}

/**
******************************************************************************

@brief setVForce

@param csc::UINT32 signalId,csc::UINT32 voltage,multiwave::pmu::range_voltage range

@return 

*****************************************************************************/

void CSCMultiWaveEightCardPmuV4::setVForce(csc::UINT32 signalId,csc::UINT32 voltage,multiwave::pmu::range_voltage range)
{
	setVMeasRange(signalId,range);
	CSCMultiWaveEightCardPmu::setVForce(signalId, voltage, range);
}
