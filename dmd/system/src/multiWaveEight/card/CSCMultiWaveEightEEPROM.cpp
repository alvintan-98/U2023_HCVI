#include "CSCMultiWaveEightCard.h"
#include "CSCMultiWaveEightEEPROM.h"
#include "CSCMultiWaveDLog.h"

using namespace std;
using namespace multiwave;
using namespace multiwave::eeprom;
using namespace multiwave::extended;
using namespace multiwave::memorysimulation;
                         

/**
******************************************************************************

@brief CSCMultiWaveEightEeprom

@param CSCMultiWaveEightCard *card

@return

*****************************************************************************/

CSCMultiWaveEightEeprom::CSCMultiWaveEightEeprom(CSCMultiWaveCardPartsParamter_t *p) : CSCMultiWaveCardParts(p)
{
	MW_LOG << "CSCMultiWaveEightEeprom::CSCMultiWaveEightEeprom" << (void*) p << MW_LOG_END;

	m_writeCache = new writeCache<csc::UINT32>(this);	//
}

/**
******************************************************************************

@brief ~CSCMultiWaveEightEeprom

@param

@return

*****************************************************************************/

CSCMultiWaveEightEeprom::~CSCMultiWaveEightEeprom()
{
	MW_LOG << "CSCMultiWaveEightEeprom::~CSCMultiWaveEightEeprom" << MW_LOG_END;

	if(m_writeCache->isBufferUsed() == true)
	{
		fprintf(stderr,"CSCMultiWaveEightEeprom::~CSCMultiWaveEightEeprom: Warning there are not written bufferd datas (not terminated with flushBuffer)!!\n");
	}

	delete m_writeCache;
}

/**
******************************************************************************

@brief initRegister

@param

@return

*****************************************************************************
The EEPROM usage is reserved 512 4-byte words for each channel. All the
offsets are defineed in word(4 bytes) base.

The following table is shown the EEPROM space usage situation.

     |   0  1  2  3  4  5  6  7  8  9  
  ---+----------------------------------------------------------------
   0 |   X  X  X  X  X  X  X  X  X  X
   1 |   X  X  X  X  X  X  X  X  X  X
   2 |   X  X  X  X  X  X  X  X  X  X
   3 |   X  X  X  X  X  X  X  X  X  X
   4 |   X  X  X  X  X  X  X  X  X  X
   5 |   X  X  X  ?  ?  X
   6 |               X  X  X  X  X  X
   7 |   X  X  X  X  X  X  X  X  X  X
   8 |   X  X  X  X  X  X  X  X  X  X
   9 |   X  X  X  X  X  X  X  X  X  X
  10 |   X  X  X  X  X  X  X  X  X  X
  11 |   X  X  X  X  X  X  X  ?  ?  X
  12 |                           X  X
  13 |   X  X  X  X  X  X  X  X  X  X
  14 |   X  X  X  X  X  X  X  X  X  X
  15 |   X  X  X  X  X  X  X  X  X  X
  16 |   X  X  X  X  X  X  X  X  X  X 
  17 |   X  X  X  X  X  X  X  X  X  X
  18 |   X  X  X  X  X  X  X  X  X  X
  19 |   X  X  X  X  X  X  X  X  X  X
  20 |   X  X  X  X  X  X  X  X  X  X
  21 |   X  X  X  X  X  X  X  X  X  X
  22 |   X  X  X  X  X  X  X  X  X  X
  23 |   X  X  X  X  X  X  X  X  X  X
  24 |   X  X  X  X  X  X  X  X  X  X
  25 |   X  X  X  X  X  X  X  X  X  X
  26 |   X  X  X  X  X  X  X  X  X  X
  27 |   X  X  X  X  X  X  X  X  X  X
  28 |   X  X  X  X  X  X  X  X  X  X
  29 |   X  X  X  X        X  X  X  X
  30 |   X  X        X  X  X  X  X  X
  31 |         X  X  X  X  X  X
  32 |   X  X  X  X  X  X  X  X  X  X
  33 |   X  X  X  X  X  X  X  X  X  X
  34 |   X  X  X  X  X  X  X  X  X  X
  35 |   X  X  X  X  X  X  X  X  X  X
  36 |   X  X  X  X  X  X  X  X  X  X
  37 |   X  X  X  X  X  X  X  X  X  X
  38 |   X  X  X  X  X  X  X  X  X  X
  39 |   X  X  X  X  X  X  X  X  X  X
  40 |   X  X  X  X  X  X  X  X  X  X
  41 |   X  X  X  X  X  X  X  X  X  X
  42 |   X  X  X  X  X  X  X  X  X  X
  43 |   X  X  X  X  X  X  X  X  X  X
  44 |   X  X  X  X  X  X  X  X  X  X
  45 |   X  X  X  X
  46 |
  47 |
  48 |                     X  X  X  X
  49 |   X  X  X  X  X  X  X  X  X  X
  50 |   X  X     X    
  51 |         X
  
     space	: open space
     X		: used space
     ?		: Still usable space

*****************************************************************************/

void CSCMultiWaveEightEeprom::initRegister()
{
	m_register->CTRL_EEPROM_STATUS_BITS.WIP 	= 1 << 0;
	m_register->CTRL_EEPROM_STATUS_BITS.WEL		= 1 << 1;
	m_register->CTRL_EEPROM_STATUS_BITS.BL0		= 1 << 2;
	m_register->CTRL_EEPROM_STATUS_BITS.BL1		= 1 << 3;
	m_register->CTRL_EEPROM_STATUS_BITS.WPEN	= 1 << 7; 

	m_register->CTRL_EEPROM_MODE_BITS.WRITE_ACCESS	= 1 << 0;
	m_register->CTRL_EEPROM_MODE_BITS.READ_ACCESS	= 1 << 1;
		
	m_register->CAL_EEPROM_MODE		= 0x240;
	m_register->CAL_EEPROM_ADDRESS	= 0x244; 
	m_register->CAL_EEPROM_DATA		= 0x248;
 	m_register->CAL_EEPROM_STATUS	= 0x24c;
	
 	m_register->TOP_CTRL_REG						= 0x44;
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
	
	m_register->EEPROM_FORCE_ADC_PMU_GAIN_2uA		= 328;
	m_register->EEPROM_FORCE_ADC_PMU_GAIN_20uA		= 329;
	m_register->EEPROM_FORCE_ADC_PMU_GAIN_200uA		= 330;
	m_register->EEPROM_FORCE_ADC_PMU_GAIN_2mA		= 331;
	m_register->EEPROM_FORCE_ADC_PMU_GAIN_25mA		= 332;
	m_register->EEPROM_FORCE_ADC_PMU_GAIN_V			= 333;

	m_register->EEPROM_FORCE_ADC_PMU_OFFSET_2uA		= 344; //376;
	m_register->EEPROM_FORCE_ADC_PMU_OFFSET_20uA		= 345; //377;
	m_register->EEPROM_FORCE_ADC_PMU_OFFSET_200uA		= 346; //378;
	m_register->EEPROM_FORCE_ADC_PMU_OFFSET_2mA		= 347; //379;
	m_register->EEPROM_FORCE_ADC_PMU_OFFSET_25mA		= 348; //380;
	m_register->EEPROM_FORCE_ADC_PMU_OFFSET_V		= 349; //381;
	
	m_register->EEPROM_FORCE_DAC_PMU_GAIN_2uA		= 320;
	m_register->EEPROM_FORCE_DAC_PMU_GAIN_20uA		= 321;
	m_register->EEPROM_FORCE_DAC_PMU_GAIN_200uA		= 322;
	m_register->EEPROM_FORCE_DAC_PMU_GAIN_2mA		= 323;
	m_register->EEPROM_FORCE_DAC_PMU_GAIN_25mA		= 324;
	m_register->EEPROM_FORCE_DAC_PMU_GAIN_V			= 325;

	m_register->EEPROM_FORCE_DAC_PMU_OFFSET_2uA		= 336;
	m_register->EEPROM_FORCE_DAC_PMU_OFFSET_20uA		= 337;
	m_register->EEPROM_FORCE_DAC_PMU_OFFSET_200uA		= 338;
	m_register->EEPROM_FORCE_DAC_PMU_OFFSET_2mA		= 339;
	m_register->EEPROM_FORCE_DAC_PMU_OFFSET_25mA		= 340;
	m_register->EEPROM_FORCE_DAC_PMU_OFFSET_V		= 341;
	
	for(unsigned int i = 0;i < m_register->mc_calResCount ;i++) // 16
	{
		 m_register->EEPROM_CAL_RES_LO_X[i] = 486 + i * 2;	
		 m_register->EEPROM_CAL_RES_HI_X[i] = 487 + i * 2;	
	}
	
	m_register->EEPROM_CAL_FLAGS				= 503;	// + 8
	m_register->EEPROM_CRC16						= 511;
	m_register->EEPROM_BOARD_INFORMATION			= 512;
	
	// dac/adc cal realregister

	// DAC FORCE GAIN
	
	m_register->GAIN_DAC_PMU_FORCE_2uA		= 0xd00;
	m_register->GAIN_DAC_PMU_FORCE_20uA		= 0xd04;
	m_register->GAIN_DAC_PMU_FORCE_200uA		= 0xd08;
	m_register->GAIN_DAC_PMU_FORCE_2mA		= 0xd0c;
	m_register->GAIN_DAC_PMU_FORCE_25mA		= 0xd10;	
	m_register->GAIN_DAC_PMU_FORCE_V		= 0xd14;
	
	m_register->GAIN_DAC_PMU_CLAMP_P		= 0xd18;
	m_register->GAIN_DAC_PMU_CLAMP_N		= 0xd1c;	
	
	
	// ADC FORCE GAIN

	m_register->GAIN_ADC_PMU_FORCE_2uA		= 0xd20;
	m_register->GAIN_ADC_PMU_FORCE_20uA		= 0xd24;
	m_register->GAIN_ADC_PMU_FORCE_200uA		= 0xd28;
    	m_register->GAIN_ADC_PMU_FORCE_2mA		= 0xd2c;
	m_register->GAIN_ADC_PMU_FORCE_25mA		= 0xd30;		
	m_register->GAIN_ADC_PMU_FORCE_V		= 0xd34;	
	
	m_register->GAIN_ADC_PMU_CLAMP_P		= 0xd38;
	m_register->GAIN_ADC_PMU_CLAMP_N		= 0xd3c;
	
	// DAC FORCE OFFSET
		
	m_register->OFFSET_DAC_PMU_FORCE_2uA		= 0xd40;
	m_register->OFFSET_DAC_PMU_FORCE_20uA		= 0xd44;	
	m_register->OFFSET_DAC_PMU_FORCE_200uA		= 0xd48;
	m_register->OFFSET_DAC_PMU_FORCE_2mA		= 0xd4C;
	m_register->OFFSET_DAC_PMU_FORCE_25mA		= 0xd50;
	m_register->OFFSET_DAC_PMU_FORCE_V		= 0xd54;

	m_register->OFFSET_DAC_PMU_CLAMP_P		= 0xd58;
	m_register->OFFSET_DAC_PMU_CLAMP_N		= 0xd5C;
	
	// ADC FORCE OFFSET

	m_register->OFFSET_ADC_PMU_FORCE_2uA		= 0xd60;
	m_register->OFFSET_ADC_PMU_FORCE_20uA		= 0xd64;
	m_register->OFFSET_ADC_PMU_FORCE_200uA		= 0xd68;
	m_register->OFFSET_ADC_PMU_FORCE_2mA		= 0xd6c;
	m_register->OFFSET_ADC_PMU_FORCE_25mA		= 0xd70;	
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
	m_register->OFFSET_DAC_PMU_MEAS_20uA		= 0xcE4;
	m_register->OFFSET_DAC_PMU_MEAS_200uA		= 0xcE8;
	m_register->OFFSET_DAC_PMU_MEAS_2mA		= 0xcEc;	
	m_register->OFFSET_DAC_PMU_MEAS_25mA		= 0xcf0;

	m_register->OFFSET_DAC_PMU_MEAS_V		= 0xcf4;

	// ADC MEAS OFFSET

	m_register->OFFSET_ADC_PMU_MEAS_2uA		= 0xcA0;
	m_register->OFFSET_ADC_PMU_MEAS_20uA		= 0xcA4;
	m_register->OFFSET_ADC_PMU_MEAS_200uA		= 0xcA8;
	m_register->OFFSET_ADC_PMU_MEAS_2mA		= 0xcAC;	
	m_register->OFFSET_ADC_PMU_MEAS_25mA		= 0xcB0;

	m_register->OFFSET_ADC_PMU_MEAS_V		= 0xcb4;
	
	// eeprom adc
	
	// ADC_LF_EEPROM_GAIN_R_XX_F_XX		==>   0    ->    39
	// ADC_LF_EEPROM_OFFSET_R_XX_F_XX 	==>  64    ->   103
	// ADC_HF_EEPROM_GAIN_R_XX_F_XX		==> 128	   ->   159
	// ADC_HF_EEPROM_OFFSET_R_XX_F_XX	==> 160    ->   191	
	for(unsigned int m = 0;m < m_register->mc_adcCalModeCount;m++)				// m = mode count (2)
	{	
		for(unsigned int i = 0;i < m_register->mc_adcCalLfRangeCount;i++)		// i = range count (4)
		{
			for(unsigned int j = 0;j < m_register->mc_adcCalLfFilterCount;j++)	// j = filter count (5)
			{
				m_register->ADC_LF_EEPROM_GAIN_R_XX_F_XX[i][j][m] 		=	0 +  (i * 2) + (j * 8) + (m); 
				m_register->ADC_LF_EEPROM_OFFSET_R_XX_F_XX[i][j][m]		=   64 + (i * 2) + (j * 8) + (m); 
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
	
	// DAC_LF_EEPROM_GAIN_R_XX_F_XX		 ==>   192  ->  223
	// DAC_LF_EEPROM_OFFSET_R_XX_F_XX	 ==>   224  ->  255
	// DAC_LF_EEPROM_BASE_N_OFFSET_R_XX_F_XX ==>   384  ->  415
	// DAC_LF_EEPROM_BASE_P_OFFSET_R_XX_F_XX ==>   416  ->  447
	for(unsigned int i = 0;i < m_register->mc_dacCalLfRangeCount;i++)  	// i = range count (4)
	{
		for(unsigned int j = 0;j < m_register->mc_dacCalLfFilterCount;j++)	// j = filter count (8)
		{
			m_register->DAC_LF_EEPROM_GAIN_R_XX_F_XX[i][j]			= 192 + (i) + (j * 4);
		    m_register->DAC_LF_EEPROM_OFFSET_R_XX_F_XX[i][j]		= 224 + (i) + (j * 4);
							
			m_register->DAC_LF_EEPROM_BASE_N_OFFSET_R_XX_F_XX[i][j]	= 384 + (i) + (j * 4);
			m_register->DAC_LF_EEPROM_BASE_P_OFFSET_R_XX_F_XX[i][j]	= 416 + (i) + (j * 4);
		}
	}
	
	// DAC_HF_EEPROM_GAIN_R_XX_F_XX			==>  256   ->  271
	// DAC_HF_EEPROM_OFFSET_R_XX_F_XX[i][j]		==>  272   ->  287
	// DAC_HF_EEPROM_BASE_N_OFFSET_R_XX_F_XX[i][j]	==>  352   ->  367
	// DAC_HF_EEPROM_BASE_P_OFFSET_R_XX_F_XX[i][j]	==>  368   ->  383 
	for(unsigned int i = 0;i < m_register->mc_dacCalHfRangeCount;i++)		// i = range count (4)
	{
		for(unsigned int j = 0;j < m_register->mc_dacCalHfFilterCount;j++)	// j = filter count (4)
		{
			m_register->DAC_HF_EEPROM_GAIN_R_XX_F_XX[i][j]			= 256 + (i) + (j * 4);
			m_register->DAC_HF_EEPROM_OFFSET_R_XX_F_XX[i][j]		= 272 + (i) + (j * 4);
			
			m_register->DAC_HF_EEPROM_BASE_N_OFFSET_R_XX_F_XX[i][j]	= 352 + (i) + (j * 4);
			m_register->DAC_HF_EEPROM_BASE_P_OFFSET_R_XX_F_XX[i][j]	= 368 + (i) + (j * 4);
		}
	}  
	
	m_register->DAC_HF_EEPROM_BASE_N_GAIN	= 448;
	m_register->DAC_HF_EEPROM_BASE_P_GAIN 	= 449;
	
	m_register->DAC_LF_EEPROM_BASE_N_GAIN	= 450;
	m_register->DAC_LF_EEPROM_BASE_P_GAIN 	= 451;
	
	//---
	
	m_register->EEPROM_GAIN_DAC_PMU_CLAMP_P			= 326;
	m_register->EEPROM_GAIN_DAC_PMU_CLAMP_N			= 327;
	m_register->EEPROM_GAIN_ADC_PMU_CLAMP_P			= 334;
	m_register->EEPROM_GAIN_ADC_PMU_CLAMP_N			= 335;
	m_register->EEPROM_OFFSET_DAC_PMU_CLAMP_P		= 342;
	m_register->EEPROM_OFFSET_DAC_PMU_CLAMP_N		= 343;
	m_register->EEPROM_OFFSET_ADC_PMU_CLAMP_P		= 350;
	m_register->EEPROM_OFFSET_ADC_PMU_CLAMP_N		= 351;
	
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

}
 
/**
******************************************************************************
 
@brief init
 
@param
 
@return
 
*****************************************************************************/
 
void CSCMultiWaveEightEeprom::init()
{
	if(m_card->isOnline() == false)
	{
		// normal
		
		normalMemoryLogic<csc::UINT32> *normalLogic = m_card->getLogic()->getNormal();
		
		((validRegister*)m_register->CAL_EEPROM_MODE)->setMemoryLogic(normalLogic);  	// not important for simulation
		((validRegister*)m_register->CAL_EEPROM_ADDRESS)->setMemoryLogic(normalLogic);  // write address
		
		// fixed
		
		fixedValueMemoryLogic<csc::UINT32> *fixedLogic = m_card->getLogic()->getFixedValue(0x0);
		
		((validRegister*)m_register->CAL_EEPROM_STATUS)->setMemoryLogic(fixedLogic);	// ever 0 at read and write
		((validRegister*)m_register->TOP_CTRL_REG)->setMemoryLogic(fixedLogic);  		// ever finished readout
		
		// port with offset
		
		portMemoryLogic<csc::UINT32> *eepromPort = m_card->getLogic()->getEepromPortLogic(m_register->CAL_EEPROM_ADDRESS);
	
		((validRegister*)m_register->CAL_EEPROM_DATA)->setMemoryLogic(eepromPort);
	}
}

/**
 * read from eeprom
 *
 * @param adr			start address
 * @param data			data (return)
 *
 */

bool CSCMultiWaveEightEeprom::hardRead(unsigned int adr,csc::UINT32 &data)
{
	if(checkAdr( adr ) == true)
	{		
		m_card->writeReg(m_register->CAL_EEPROM_ADDRESS,adr,0.0);					// set starty address
		m_card->writeReg(m_register->CAL_EEPROM_MODE,m_register->CTRL_EEPROM_MODE_BITS.READ_ACCESS,15E-6);		// set read bit
		
		m_card->wait(20E-6); 	// wait

		m_card->readReg(m_register->CAL_EEPROM_DATA,data,6.5E-6);
			
		m_card->wait(10E-6);	// wait

		m_card->writeReg(m_register->CAL_EEPROM_MODE,0,15E-6);		// reset read bit
	
		return true;
	}
	
	return false;
}

bool CSCMultiWaveEightEeprom::hardWrite(unsigned int adr,csc::UINT32 data)
{
	 return hardBlockWriteToEEPROM(adr,data);	 
}

/**
 * write to eeprom (max 16 words)
 *
 * @param adr			start address
 * @param dataVector	values
 *
 */

bool CSCMultiWaveEightEeprom::hardBlockWriteToEEPROM(unsigned int adr,unsigned int value)
{
    if(checkAdr( adr )  == true)
	{
		m_card->writeReg(m_register->CAL_EEPROM_ADDRESS,adr,0.0);					// set start address
		
		m_card->wait(1E-3); 	// wait
		
		m_card->writeReg(m_register->CAL_EEPROM_MODE,m_register->CTRL_EEPROM_MODE_BITS.WRITE_ACCESS,15E-6);		// set write bit
		
		m_card->wait(20E-6); 	// wait
	
		MW_LOG << "CSCMultiWaveEightCard::CSCMultiWaveEightCard: Start WRITE at address=" << adr << " value =" << value << MW_LOG_END;
		
		m_card->writeReg(m_register->CAL_EEPROM_DATA,value,6.5E-6);		// set value
			
		m_card->wait(10E-6); 	// wait
		
		m_card->writeReg(m_register->CAL_EEPROM_MODE,0,15E-6);					// reset write bit
		
		csc::UINT32 wip;
		do
		{
			m_card->wait(20E-6);		// wait
	
			m_card->readReg(m_register->CAL_EEPROM_STATUS,wip,10E-6);			// read status
		}
		while(wip & m_register->CTRL_EEPROM_STATUS_BITS.WIP);
		
		return true;
	}
	
	return false;
}

/**
 * write bufferd (cached)
 *
 * @param adr		address
 * @param value		values
 *
 */

void CSCMultiWaveEightEeprom::writeBufferd(csc::UINT32 signalId,csc::UINT32 adr,csc::UINT32 value)
{
	csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);
	
	if(channelMask)
	{
		m_writeCache->writeBufferd(adr,value);
	}	
}

/**
 * read (cached)
 *
 * @param channel	ignored
 * @param adr		address
 * @param value		values
 *
 */

bool CSCMultiWaveEightEeprom::read(csc::UINT32 ,csc::UINT32 adr,csc::UINT32 &value)
{
 	return m_writeCache->read(adr,value);
}

/**
 * write buffer to eeprom
 *
 * @param signalId	signalId
 *
 */

void CSCMultiWaveEightEeprom::flushBuffer(csc::UINT32 signalId)
{
	csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);
	
	if(channelMask)
	{
		m_writeCache->flushBuffer();
	}
}

/**
******************************************************************************

@brief checkAdr

@param csc::UINT32 adr

@return bool

*****************************************************************************/

bool CSCMultiWaveEightEeprom::checkAdr(csc::UINT32 adr)
{
	if(adr >= (getChannelOffset() * 4))
	{
		printf("CSCMultiWaveEightEeprom::checkAdr (write): Error Address (or Range) is out of range (0..511) you typed %u \n",adr);// 32_to_64_porting
		return false;
	}
	
	return true;
}

/**
 * getChannelOffset
 *
 * @return offset
 *
 */

csc::UINT32	CSCMultiWaveEightEeprom::getChannelOffset()
{
	return mc_channelOffset;
}

unsigned short CSCMultiWaveEightEeprom::readEEPROM_CRC16(csc::UINT32 signalId)
{
	csc::UINT32 value;
	read(signalId,m_register->EEPROM_CRC16,value);
	 
	return (unsigned short) ~value;
}

void CSCMultiWaveEightEeprom::writeEEPROM_CRC16(csc::UINT32 signalId,unsigned short crc16)
{
	csc::UINT32 value = ~crc16;
	writeBufferd(signalId,m_register->EEPROM_CRC16,value);
	flushBuffer(signalId);
}

unsigned short CSCMultiWaveEightEeprom::calculateEEPROM_CRC16(csc::UINT32 signalId)
{
	flushBuffer(signalId);	// do all pending write to make a secure calculation
	
	vector<unsigned short> eeprom_data;
	
	for(unsigned int i = 0; i < m_register->EEPROM_CRC16; i++)
	{
		csc::UINT32 value;
		read(signalId,i,value);
		eeprom_data.push_back(value);
	}
	
	string crc16String = secure::calculate( (unsigned char*) &eeprom_data[0], eeprom_data.size() * sizeof(unsigned short), secure::CRC16);

    return (unsigned short) strtoul(crc16String.c_str(),NULL,16);
}

void CSCMultiWaveEightEeprom::setCalFlags(csc::UINT32 signalId,const multiwave::eeprom::storeFlags_t &flags)
{
  	csc::UINT32 value = flags;
	csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);
 
	for(int channel = 0;channelMask;channelMask = channelMask >> 1,channel++)		
    {
		csc::UINT32 workValue = value;
	
		if(channelMask & 1)
		{  
			// filter awg/acp types before write if channel is not correct
		
			if(!m_card->isChannelAdc(channel) && (workValue & (csc::UINT32) SF_ACP) )
			{
				workValue &= ~(csc::UINT32) SF_ACP;
			}
			
			if(!m_card->isChannelDac(channel) && (workValue & (csc::UINT32) SF_AWG) )
			{
				workValue &= ~(csc::UINT32) SF_AWG;
			}
		
			//
			
			csc::UINT32 address = m_register->EEPROM_CAL_FLAGS;
			address += channel;	// 0 1 2 3 4 5 6 7 
				
			csc::UINT32 valueTemp;
			
			read(channel,address,valueTemp); 	// chanel is ignored
			
			valueTemp |= workValue; 	// or
			
			writeBufferd(signalId,address,valueTemp);
		}
	}
		
	flushBuffer(signalId);
}

void CSCMultiWaveEightEeprom::clearCalFlags(csc::UINT32 signalId)
{
	csc::UINT32 channelMask = m_card->calculateChannelMask(signalId);
 
	for(int channel = 0;channelMask;channelMask = channelMask >> 1,channel++)		
    {
		if(channelMask & 1)
		{  
			csc::UINT32 address = m_register->EEPROM_CAL_FLAGS;
			address += channel;	// 0 1 2 3 4 5 6 7 
	
			writeBufferd(signalId,address,0);
		}
	}
		
	flushBuffer(signalId);
}

void CSCMultiWaveEightEeprom::getCalFlags(csc::UINT32 channel,multiwave::eeprom::storeFlags_t &flags)
{
	csc::UINT32 value;
	csc::UINT32 address = m_register->EEPROM_CAL_FLAGS;

	address += channel;	// 0 1 2 3 4 5 6 7 

	read(channel,address,value); 	// chanel is ignored
	 
	flags = (multiwave::eeprom::storeFlags_t) value;
}

void CSCMultiWaveEightEeprom::setCalResistor(csc::UINT32 signalId,csc::UINT32 pos,const csc::UINT32 &value)
{
	if(pos >= m_register->mc_calResCount)
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightEeprom::setCalResistor: Resistorposition out of Range!";

		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}

	writeBufferd(signalId,m_register->EEPROM_CAL_RES_LO_X[pos],value & 0xffff);
	writeBufferd(signalId,m_register->EEPROM_CAL_RES_HI_X[pos],value >> 16);
	flushBuffer(signalId);
}

void CSCMultiWaveEightEeprom::getCalResistor(csc::UINT32 channel,csc::UINT32 pos,csc::UINT32 &value)
{
	if(pos >= m_register->mc_calResCount)
	{
		std::ostringstream message;

		message << "CSCMultiWaveEightEeprom::getCalResistor: Resistorposition out of Range!";

		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}

	csc::UINT32 lo,hi;

	read(channel,m_register->EEPROM_CAL_RES_LO_X[pos],lo); 	// chanel is ignored
	read(channel,m_register->EEPROM_CAL_RES_HI_X[pos],hi); 	// chanel is ignored

	value = (lo & 0xffff) | (hi << 16);
}

void CSCMultiWaveEightEeprom::setBoardInformation(csc::UINT32 signalId,multiwave::eeprom::boardInformations_t bInfo)
{
	writeBufferd(signalId,m_register->EEPROM_BOARD_INFORMATION,(csc::UINT32) bInfo);
	flushBuffer(signalId);
}

void CSCMultiWaveEightEeprom::getBoardInformation(csc::UINT32 channel,multiwave::eeprom::boardInformations_t &bInfo)
{
	read(channel,m_register->EEPROM_BOARD_INFORMATION,(csc::UINT32 &) bInfo); 	// chanel is ignored
}












