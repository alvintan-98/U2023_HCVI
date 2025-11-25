#include "CSCMultiWaveEightCard.h"
#include "CSCMultiWaveEightEEPROMV3.h"
#include "CSCMultiWaveDLog.h"

#include <set>

using namespace std;
using namespace multiwave;
using namespace multiwave::eeprom;
using namespace multiwave::extended;
using namespace multiwave::memorysimulation;

using namespace multiwave;

/**
******************************************************************************

@brief CSCMultiWaveEightEepromV3

@param CSCMultiWaveEightCard *card

@return

*****************************************************************************/

CSCMultiWaveEightEepromV3::CSCMultiWaveEightEepromV3(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveEightEeprom(p)
{
	MW_LOG << "CSCMultiWaveEightEepromV3::CSCMultiWaveEightEepromV3" << (void*) p << MW_LOG_END;
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightEepromV3

@param

@return

*****************************************************************************/

CSCMultiWaveEightEepromV3::~CSCMultiWaveEightEepromV3()
{
}

/**
******************************************************************************

@brief initRegister

@param

@return

*****************************************************************************/

void CSCMultiWaveEightEepromV3::initRegister()
{
	m_register->CTRL_EEPROM_STATUS_BITS.WIP 	= 1 << 0;
	m_register->CTRL_EEPROM_STATUS_BITS.WEL		= 1 << 1;
	m_register->CTRL_EEPROM_STATUS_BITS.BL0		= 1 << 2;
	m_register->CTRL_EEPROM_STATUS_BITS.BL1		= 1 << 3;
	m_register->CTRL_EEPROM_STATUS_BITS.WPEN	= 1 << 7; 

	m_register->CTRL_EEPROM_MODE_BITS.WRITE_ACCESS	= 1 << 0;
	m_register->CTRL_EEPROM_MODE_BITS.READ_ACCESS	= 1 << 1;
		
	m_register->CAL_EEPROM_MODE		= 0x1240;
	m_register->CAL_EEPROM_ADDRESS	= 0x1244; 
	m_register->CAL_EEPROM_DATA		= 0x1248;
 	m_register->CAL_EEPROM_STATUS	= 0x124c;
	
 	m_register->TOP_CTRL_REG						= 0x1044;
 	m_register->TOP_CTRL_REG_BITS.INIT_CAL_DATA		= 1 << 0;
	
	// offsets
	
	// meas
	
	m_register->EEPROM_MEAS_ADC_PMU_GAIN_2uA		= 288;
	m_register->EEPROM_MEAS_ADC_PMU_GAIN_20uA		= 289;
	m_register->EEPROM_MEAS_ADC_PMU_GAIN_200uA		= 290;
	m_register->EEPROM_MEAS_ADC_PMU_GAIN_2mA		= 291;
	m_register->EEPROM_MEAS_ADC_PMU_GAIN_25mA		= 292;
	m_register->EEPROM_MEAS_ADC_PMU_GAIN_V			= 293;
	
	m_register->EEPROM_MEAS_ADC_PMU_OFFSET_2uA		= 296;
	m_register->EEPROM_MEAS_ADC_PMU_OFFSET_20uA		= 297;
	m_register->EEPROM_MEAS_ADC_PMU_OFFSET_200uA		= 298;
	m_register->EEPROM_MEAS_ADC_PMU_OFFSET_2mA		= 299;
	m_register->EEPROM_MEAS_ADC_PMU_OFFSET_25mA		= 300;
	m_register->EEPROM_MEAS_ADC_PMU_OFFSET_V		= 301;
	
	m_register->EEPROM_MEAS_DAC_PMU_GAIN_2uA		= 304;
	m_register->EEPROM_MEAS_DAC_PMU_GAIN_20uA		= 305;
	m_register->EEPROM_MEAS_DAC_PMU_GAIN_200uA		= 306;
	m_register->EEPROM_MEAS_DAC_PMU_GAIN_2mA		= 307;
	m_register->EEPROM_MEAS_DAC_PMU_GAIN_25mA		= 308;
	m_register->EEPROM_MEAS_DAC_PMU_GAIN_V			= 309;
	
	m_register->EEPROM_MEAS_DAC_PMU_OFFSET_2uA		= 312;
	m_register->EEPROM_MEAS_DAC_PMU_OFFSET_20uA		= 313;
	m_register->EEPROM_MEAS_DAC_PMU_OFFSET_200uA		= 314;
	m_register->EEPROM_MEAS_DAC_PMU_OFFSET_2mA		= 315;
	m_register->EEPROM_MEAS_DAC_PMU_OFFSET_25mA		= 316;
	m_register->EEPROM_MEAS_DAC_PMU_OFFSET_V		= 317;
	
	// force
	
	m_register->EEPROM_FORCE_DAC_PMU_GAIN_2uA		= 320;
	m_register->EEPROM_FORCE_DAC_PMU_GAIN_20uA		= 321;
	m_register->EEPROM_FORCE_DAC_PMU_GAIN_200uA		= 322;
	m_register->EEPROM_FORCE_DAC_PMU_GAIN_2mA		= 323;
	m_register->EEPROM_FORCE_DAC_PMU_GAIN_25mA		= 324;
	m_register->EEPROM_FORCE_DAC_PMU_GAIN_V			= 325;


	m_register->EEPROM_GAIN_DAC_PMU_CLAMP_P			= 326;
	m_register->EEPROM_GAIN_DAC_PMU_CLAMP_N			= 327;

	m_register->EEPROM_FORCE_ADC_PMU_GAIN_2uA		= 328;
	m_register->EEPROM_FORCE_ADC_PMU_GAIN_20uA		= 329;
	m_register->EEPROM_FORCE_ADC_PMU_GAIN_200uA		= 330;
	m_register->EEPROM_FORCE_ADC_PMU_GAIN_2mA		= 331;
	m_register->EEPROM_FORCE_ADC_PMU_GAIN_25mA		= 332;
	m_register->EEPROM_FORCE_ADC_PMU_GAIN_V			= 333;

	m_register->EEPROM_GAIN_ADC_PMU_CLAMP_P			= 334;
	m_register->EEPROM_GAIN_ADC_PMU_CLAMP_N			= 335;

	m_register->EEPROM_FORCE_DAC_PMU_OFFSET_2uA		= 336;
	m_register->EEPROM_FORCE_DAC_PMU_OFFSET_20uA		= 337;
	m_register->EEPROM_FORCE_DAC_PMU_OFFSET_200uA		= 338;
	m_register->EEPROM_FORCE_DAC_PMU_OFFSET_2mA		= 339;
	m_register->EEPROM_FORCE_DAC_PMU_OFFSET_25mA		= 340;
	m_register->EEPROM_FORCE_DAC_PMU_OFFSET_V		= 341;

	m_register->EEPROM_OFFSET_DAC_PMU_CLAMP_P		= 342;
	m_register->EEPROM_OFFSET_DAC_PMU_CLAMP_N		= 343;

	m_register->EEPROM_FORCE_ADC_PMU_OFFSET_2uA		= 344; //376;
	m_register->EEPROM_FORCE_ADC_PMU_OFFSET_20uA		= 345;	//377;
	m_register->EEPROM_FORCE_ADC_PMU_OFFSET_200uA		= 346;	//378;
	m_register->EEPROM_FORCE_ADC_PMU_OFFSET_2mA		= 347;	//379;
	m_register->EEPROM_FORCE_ADC_PMU_OFFSET_25mA		= 348;	//380;
	m_register->EEPROM_FORCE_ADC_PMU_OFFSET_V		= 349;	//381;
	
	m_register->EEPROM_OFFSET_ADC_PMU_CLAMP_P		= 350;
	m_register->EEPROM_OFFSET_ADC_PMU_CLAMP_N		= 351;

	for(unsigned int i = 0;i < m_register->mc_calResCount ;i++) // 16
	{
		 m_register->EEPROM_CAL_RES_LO_X[i] = 486 + i * 2;	
		 m_register->EEPROM_CAL_RES_HI_X[i] = 487 + i * 2;	
	}

	m_register->EEPROM_CAL_FLAGS					= 503;	// + 8
	m_register->EEPROM_CRC16						= 511;
	m_register->EEPROM_BOARD_INFORMATION			= 512;
	
	// dac/adc cal realregister
	
	// DAC FORCE GAIN
	
	m_register->GAIN_DAC_PMU_FORCE_2uA		= 0xd00;
	m_register->GAIN_DAC_PMU_FORCE_20uA		= 0xd04;
	m_register->GAIN_DAC_PMU_FORCE_200uA	= 0xd08;
	m_register->GAIN_DAC_PMU_FORCE_2mA		= 0xd0c;
	m_register->GAIN_DAC_PMU_FORCE_25mA		= 0xd10;	
	m_register->GAIN_DAC_PMU_FORCE_V		= 0xd14;
	
	m_register->GAIN_DAC_PMU_CLAMP_P		= 0xd18;
	m_register->GAIN_DAC_PMU_CLAMP_N		= 0xd1c;
	

	// ADC FORCE GAIN

	m_register->GAIN_ADC_PMU_FORCE_2uA		= 0xd20;
	m_register->GAIN_ADC_PMU_FORCE_20uA		= 0xd24;
	m_register->GAIN_ADC_PMU_FORCE_200uA	= 0xd28;
    m_register->GAIN_ADC_PMU_FORCE_2mA		= 0xd2c;
	m_register->GAIN_ADC_PMU_FORCE_25mA		= 0xd30;		
	m_register->GAIN_ADC_PMU_FORCE_V		= 0xd34;	
	
	m_register->GAIN_ADC_PMU_CLAMP_P		= 0xd38;
	m_register->GAIN_ADC_PMU_CLAMP_N		= 0xd3c;
	
	// DAC FORCE OFFSET
		
	m_register->OFFSET_DAC_PMU_FORCE_2uA	= 0xd40;
	m_register->OFFSET_DAC_PMU_FORCE_20uA	= 0xd44;	
	m_register->OFFSET_DAC_PMU_FORCE_200uA	= 0xd48;
	m_register->OFFSET_DAC_PMU_FORCE_2mA	= 0xd4C;
	m_register->OFFSET_DAC_PMU_FORCE_25mA	= 0xd50;
	m_register->OFFSET_DAC_PMU_FORCE_V		= 0xd54;

	m_register->OFFSET_DAC_PMU_CLAMP_P		= 0xd58;
	m_register->OFFSET_DAC_PMU_CLAMP_N		= 0xd5C;
	
	// ADC FORCE OFFSET

	m_register->OFFSET_ADC_PMU_FORCE_2uA	= 0xd60;
	m_register->OFFSET_ADC_PMU_FORCE_20uA	= 0xd64;
	m_register->OFFSET_ADC_PMU_FORCE_200uA	= 0xd68;
	m_register->OFFSET_ADC_PMU_FORCE_2mA	= 0xd6c;
	m_register->OFFSET_ADC_PMU_FORCE_25mA	= 0xd70;	
	m_register->OFFSET_ADC_PMU_FORCE_V		= 0xd74;
	
	m_register->OFFSET_ADC_PMU_CLAMP_P		= 0xd78;
	m_register->OFFSET_ADC_PMU_CLAMP_N		= 0xd7c;
	
	// DAC MEAS GAIN
	
	m_register->GAIN_DAC_PMU_MEAS_2uA		= 0xcC0;
	m_register->GAIN_DAC_PMU_MEAS_20uA		= 0xcC4;	
	m_register->GAIN_DAC_PMU_MEAS_200uA		= 0xcC8;
    m_register->GAIN_DAC_PMU_MEAS_2mA		= 0xcCc;
	m_register->GAIN_DAC_PMU_MEAS_25mA		= 0xcd0;
	
	m_register->GAIN_DAC_PMU_MEAS_V			= 0xcd4;
	
	// ADC MEAS GAIN
	
	m_register->GAIN_ADC_PMU_MEAS_2uA		= 0xc80;
	m_register->GAIN_ADC_PMU_MEAS_20uA		= 0xc84;
    m_register->GAIN_ADC_PMU_MEAS_200uA		= 0xc88;
	m_register->GAIN_ADC_PMU_MEAS_2mA		= 0xc8c;
	m_register->GAIN_ADC_PMU_MEAS_25mA		= 0xc90;

	m_register->GAIN_ADC_PMU_MEAS_V			= 0xc94;
	
	// DAC MEAS OFFSET

	m_register->OFFSET_DAC_PMU_MEAS_2uA		= 0xcE0;	
	m_register->OFFSET_DAC_PMU_MEAS_20uA	= 0xcE4;
	m_register->OFFSET_DAC_PMU_MEAS_200uA	= 0xcE8;
	m_register->OFFSET_DAC_PMU_MEAS_2mA		= 0xcEc;	
	m_register->OFFSET_DAC_PMU_MEAS_25mA	= 0xcf0;

	m_register->OFFSET_DAC_PMU_MEAS_V		= 0xcf4;

	// ADC MEAS OFFSET
	
	m_register->OFFSET_ADC_PMU_MEAS_2uA		= 0xcA0;
	m_register->OFFSET_ADC_PMU_MEAS_20uA	= 0xcA4;
	m_register->OFFSET_ADC_PMU_MEAS_200uA	= 0xcA8;
	m_register->OFFSET_ADC_PMU_MEAS_2mA		= 0xcAC;	
	m_register->OFFSET_ADC_PMU_MEAS_25mA	= 0xcB0;

	m_register->OFFSET_ADC_PMU_MEAS_V		= 0xcb4;
	
	// eeprom adc
	
	for(unsigned int m = 0;m < m_register->mc_adcCalModeCount;m++)				// m = mode count (2)
	{	
		for(unsigned int i = 0;i < m_register->mc_adcCalLfRangeCount;i++)		// i = range count (4)
		{
			for(unsigned int j = 0;j < m_register->mc_adcCalLfFilterCount;j++)	// j = filter count (5)
			{
				m_register->ADC_LF_EEPROM_GAIN_R_XX_F_XX[i][j][m] 		=	0 +  (i * 2) + (j * 8) + (m);
				m_register->ADC_LF_EEPROM_OFFSET_R_XX_F_XX[i][j][m]		=	64 + (i * 2) + (j * 8) + (m);
			}
		}
		
		for(unsigned int i = 0;i < m_register->mc_adcCalHfRangeCount;i++) 		// i = range count (4)
		{
			for(unsigned int j = 0;j < m_register->mc_adcCalHfFilterCount;j++)// j = filter count (4)
			{
				m_register->ADC_HF_EEPROM_GAIN_R_XX_F_XX[i][j][m]		=	128	+ (i * 2) + (j * 8) + (m);
				m_register->ADC_HF_EEPROM_OFFSET_R_XX_F_XX[i][j][m]		=	160	+ (i * 2) + (j * 8) + (m);
			} 
		} 
	}  
	
	// eeprom dac
	
	for(unsigned int i = 0;i < m_register->mc_dacCalLfRangeCount;i++)  	// i = range count (4)
	{
		for(unsigned int j = 0;j < m_register->mc_dacCalLfFilterCount;j++)	// j = filter count (8)
		{
			m_register->DAC_LF_EEPROM_GAIN_R_XX_F_XX[i][j]			= 192 + (i) + (j * 4);
		    	m_register->DAC_LF_EEPROM_OFFSET_R_XX_F_XX[i][j]		= 224 + (i) + (j * 4);
							
			m_register->DAC_LF_EEPROM_BASE_N_OFFSET_R_XX_F_XX[i][j]		= 384 + (i) + (j * 4);
			m_register->DAC_LF_EEPROM_BASE_P_OFFSET_R_XX_F_XX[i][j]		= 416 + (i) + (j * 4);
		}
	}

	for(unsigned int i = 0;i < m_register->mc_dacCalHfRangeCount;i++)		// i = range count (4)
	{
		for(unsigned int j = 0;j < m_register->mc_dacCalHfFilterCount;j++)	// j = filter count (4)
		{
			m_register->DAC_HF_EEPROM_GAIN_R_XX_F_XX[i][j]			= 256 + (i) + (j * 4);
			m_register->DAC_HF_EEPROM_OFFSET_R_XX_F_XX[i][j]		= 272 + (i) + (j * 4);
			
			m_register->DAC_HF_EEPROM_BASE_N_OFFSET_R_XX_F_XX[i][j]		= 352 + (i) + (j * 4);
			m_register->DAC_HF_EEPROM_BASE_P_OFFSET_R_XX_F_XX[i][j]		= 368 + (i) + (j * 4);
		}
	}  
	
	m_register->DAC_HF_EEPROM_BASE_N_GAIN	= 448;
	m_register->DAC_HF_EEPROM_BASE_P_GAIN 	= 449;
	
	m_register->DAC_LF_EEPROM_BASE_N_GAIN	= 450;
	m_register->DAC_LF_EEPROM_BASE_P_GAIN 	= 451;


	m_register->EEPROM_DAC_AGND_SHIFT	=452;
	m_register->EEPROM_ADC_AGND_SHIFT	=453;


	// ADC/DAC training delay
	m_register->EEPROM_DAC_BIT_00_DELAY	= 40;
	m_register->EEPROM_DAC_BIT_04_DELAY	= 41;
	m_register->EEPROM_DAC_BIT_08_DELAY	= 42;
	m_register->EEPROM_DAC_BIT_12_DELAY	= 43;
	m_register->EEPROM_DAC_BIT_16_DELAY	= 44;
	m_register->EEPROM_DAC_BIT_20_DELAY	= 45;
	m_register->EEPROM_DAC_BIT_24_DELAY	= 46;
	m_register->EEPROM_DAC_BIT_28_DELAY	= 47;
	m_register->EEPROM_DAC_BIT_32_DELAY	= 48;

	m_register->EEPROM_DAC_RAM_PIPE_SEL_00	= 49;
	m_register->EEPROM_DAC_RAM_PIPE_SEL_09	= 50;
	m_register->EEPROM_DAC_RAM_PIPE_SEL_18	= 51;
	m_register->EEPROM_DAC_RAM_PIPE_SEL_27	= 52;
	m_register->EEPROM_DAC_RESERVED_ONE	= 53;
	m_register->EEPROM_DAC_RESERVED_TWO	= 54;
	m_register->EEPROM_DAC_CAL_RAM_CSR	= 55;

	m_register->EEPROM_ADC_BIT_00_DELAY	= 104;
	m_register->EEPROM_ADC_BIT_04_DELAY	= 105;
	m_register->EEPROM_ADC_BIT_08_DELAY	= 106;
	m_register->EEPROM_ADC_BIT_12_DELAY	= 107;
	m_register->EEPROM_ADC_BIT_16_DELAY	= 108;
	m_register->EEPROM_ADC_BIT_20_DELAY	= 109;
	m_register->EEPROM_ADC_BIT_24_DELAY	= 110;
	m_register->EEPROM_ADC_BIT_28_DELAY	= 111;
	m_register->EEPROM_ADC_BIT_32_DELAY	= 112;

	m_register->EEPROM_ADC_RAM_PIPE_SEL_00	= 113;
	m_register->EEPROM_ADC_RAM_PIPE_SEL_09	= 114;
	m_register->EEPROM_ADC_RAM_PIPE_SEL_18	= 115;
	m_register->EEPROM_ADC_RAM_PIPE_SEL_27	= 116;
	m_register->EEPROM_ADC_RESERVED_ONE	= 117;
	m_register->EEPROM_ADC_RESERVED_TWO	= 118;
	m_register->EEPROM_ADC_CAL_RAM_CSR	= 119;

	checkRegisters();	
}

void CSCMultiWaveEightEepromV3::testRegister(mw_register_t	&reg)
{
	unsigned int rValue = reg;
	
	map<unsigned int,mw_register_t>::iterator it = m_checkRegisterMap.find( rValue );
		
	if(it == m_checkRegisterMap.end())
	{
		m_checkRegisterMap[ rValue ] = reg;
	}
	else
	{
		const char *regName1 = ((abstractValid*)reg)->getParameter();
		const char *regName2 = ((abstractValid*)it->second)->getParameter();
		
		fprintf(stderr,"CSCMultiWaveEightEepromV3::testRegister: Error Register '%s' and '%s' has the same address = %d\n",regName1,regName2,it->first);
	}
	
}

void CSCMultiWaveEightEepromV3::checkRegisters()
{
	// eeprom adc
	
	for(unsigned int m = 0;m < m_register->mc_adcCalModeCount;m++)				// m = mode count (2)
	{	
		for(unsigned int i = 0;i < m_register->mc_adcCalLfRangeCount;i++)		// i = range count (4)
		{
			for(unsigned int j = 0;j < m_register->mc_adcCalLfFilterCount;j++)	// j = filter count (5)
			{
				testRegister(m_register->ADC_LF_EEPROM_GAIN_R_XX_F_XX[i][j][m]);
				testRegister(m_register->ADC_LF_EEPROM_OFFSET_R_XX_F_XX[i][j][m]);
			}
		}
		
		for(unsigned int i = 0;i < m_register->mc_adcCalHfRangeCount;i++) 		// i = range count (4)
		{
			for(unsigned int j = 0;j < m_register->mc_adcCalHfFilterCount;j++)// j = filter count (4)
			{
				testRegister(m_register->ADC_HF_EEPROM_GAIN_R_XX_F_XX[i][j][m]);
				testRegister(m_register->ADC_HF_EEPROM_OFFSET_R_XX_F_XX[i][j][m]);
			} 
		} 
	}  
	
	// eeprom dac
	
	for(unsigned int i = 0;i < m_register->mc_dacCalLfRangeCount;i++)  	// i = range count (4)
	{
		for(unsigned int j = 0;j < m_register->mc_dacCalLfFilterCount;j++)	// j = filter count (8)
		{
			testRegister(m_register->DAC_LF_EEPROM_GAIN_R_XX_F_XX[i][j]);
		    testRegister(m_register->DAC_LF_EEPROM_OFFSET_R_XX_F_XX[i][j]);
							
			testRegister(m_register->DAC_LF_EEPROM_BASE_N_OFFSET_R_XX_F_XX[i][j]);
			testRegister(m_register->DAC_LF_EEPROM_BASE_P_OFFSET_R_XX_F_XX[i][j]);
		}
	}
	
	for(unsigned int i = 0;i < m_register->mc_dacCalHfRangeCount;i++)		// i = range count (4)
	{
		for(unsigned int j = 0;j < m_register->mc_dacCalHfFilterCount;j++)	// j = filter count (4)
		{
			testRegister(m_register->DAC_HF_EEPROM_GAIN_R_XX_F_XX[i][j]);
			testRegister(m_register->DAC_HF_EEPROM_OFFSET_R_XX_F_XX[i][j]);
			
			testRegister(m_register->DAC_HF_EEPROM_BASE_N_OFFSET_R_XX_F_XX[i][j]);
			testRegister(m_register->DAC_HF_EEPROM_BASE_P_OFFSET_R_XX_F_XX[i][j]);	
		}
	}  
	
	testRegister(m_register->DAC_HF_EEPROM_BASE_N_GAIN);
	testRegister(m_register->DAC_HF_EEPROM_BASE_P_GAIN);
	
	testRegister(m_register->DAC_LF_EEPROM_BASE_N_GAIN);
	testRegister(m_register->DAC_LF_EEPROM_BASE_P_GAIN);
	
}
