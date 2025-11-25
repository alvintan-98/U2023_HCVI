#pragma once
/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/** @file
    @brief VIPER Application Library */


#include "Unison.h"
#include "Viper.h"
#include "ViperCalObject.h"
#define VIPER_MAX_SRC_PATHS 4
/// A name space to differentiate between vendors
namespace LTXC 
{
	enum	VIPER_DDS_ENUM								//	VDDS Bus registers
	{
		VDDS_STATUS 			= 0x0,					//	Module status register
		VDDS_FPGA_REV			= 0x4,					//	FPGA Revision
		VDDS_SBUS_LFSR			= 0x8,					//	Segbus LFSR test register
		VDDS_FPGA_DIAG			= 0xC,					//	FieldNames : B0, B1, B2, B3
		VDDS_RSRC_MSK			= 0x10,					//	Resource mask hydrant
		VDDS_RSRC_MSK_P			= 0x14,					//	Resource mask hydrant pointer

		VDDS_DDS_DELAY 			= 0x20,					//	DDS Interface Delay Register

		VDDS_RX1_DDSCSR			= 0x24,					//	RX1 DDS CSR
		VDDS_RX1_DDSINST		= 0x28,					//	RX1 DDS Instruction
		VDDS_RX1_DDSDAT0		= 0x2C,					//	RX1 DDS Data0 (Byte 0)
		VDDS_RX1_DDSDAT1		= 0x30,					//	RX1 DDS Data1 (Byte 1)
		VDDS_RX1_DDSDAT2		= 0x34,					//	RX1 DDS Data2 (Byte 2)
		VDDS_RX1_DDSDAT3		= 0x38,					//	RX1 DDS Data3 (Byte 3)
		VDDS_RX1_DDSSW			= 0x3C,					//	RX1 DDS Switch Config

		VDDS_RX2_DDSCSR			= 0x40,					//	RX2 DDS CSR
		VDDS_RX2_DDSINST		= 0x44,					//	RX2 DDS Instruction
		VDDS_RX2_DDSDAT0		= 0x48,					//	RX2 DDS Data0 (Byte 0)
		VDDS_RX2_DDSDAT1		= 0x4C,					//	RX2 DDS Data1 (Byte 1)
		VDDS_RX2_DDSDAT2		= 0x50,					//	RX2 DDS Data2 (Byte 2)
		VDDS_RX2_DDSDAT3		= 0x54,					//	RX2 DDS Data3 (Byte 3)
		VDDS_RX2_DDSSW			= 0x58,					//	RX2 DDS Switch Config

		VDDS_TX1_DDSCSR			= 0x5C,					//	TX1 DDS CSR
		VDDS_TX1_DDSINST		= 0x60,					//	TX1 DDS Instruction
		VDDS_TX1_DDSDAT0		= 0x64,					//	TX1 DDS Data0 (Byte 0)
		VDDS_TX1_DDSDAT1		= 0x68,					//	TX1 DDS Data1 (Byte 1)
		VDDS_TX1_DDSDAT2		= 0x6C,					//	TX1 DDS Data2 (Byte 2)
		VDDS_TX1_DDSDAT3		= 0x70,					//	TX1 DDS Data3 (Byte 3)
		VDDS_TX1_DDSSW			= 0x74,					//	TX1 DDS Switch Config

		VDDS_TX2_DDSCSR			= 0x78,					//	TX2 DDS CSR
		VDDS_TX2_DDSINST		= 0x7C,					//	TX2 DDS Instruction
		VDDS_TX2_DDSDAT0		= 0x80,					//	TX2 DDS Data0 (Byte 0)
		VDDS_TX2_DDSDAT1		= 0x84,					//	TX2 DDS Data1 (Byte 1)
		VDDS_TX2_DDSDAT2		= 0x88,					//	TX2 DDS Data2 (Byte 2)
		VDDS_TX2_DDSDAT3		= 0x8C,					//	TX2 DDS Data3 (Byte 3)
		VDDS_TX2_DDSSW			= 0x90,					//	TX2 DDS Switch Config

		VDDS_CLKREF1_DDSCSR		= 0x94,					//	CLKREF_1 DDS CSR
		VDDS_CLKREF1_DDSINST	= 0x98,					//	CLKREF_1 DDS Instruction
		VDDS_CLKREF1_DDSDAT0	= 0x9C,					//	CLKREF_1 DDS Data0 (Byte 0)
		VDDS_CLKREF1_DDSDAT1	= 0xA0,					//	CLKREF_1 DDS Data1 (Byte 1)
		VDDS_CLKREF1_DDSDAT2	= 0xA4,					//	CLKREF_1 DDS Data2 (Byte 2)
		VDDS_CLKREF1_DDSDAT3	= 0xA8,					//	CLKREF_1 DDS Data3 (Byte 3)

		VDDS_CLKREF2_DDSCSR		= 0xAC,					//	CLKREF_2 DDS CSR
		VDDS_CLKREF2_DDSINST	= 0xB0,					//	CLKREF_2 DDS Instruction
		VDDS_CLKREF2_DDSDAT0	= 0xB4,					//	CLKREF_2 DDS Data0 (Byte 0)
		VDDS_CLKREF2_DDSDAT1	= 0xB8,					//	CLKREF_2 DDS Data1 (Byte 1)
		VDDS_CLKREF2_DDSDAT2	= 0xBC,					//	CLKREF_2 DDS Data2 (Byte 2)
		VDDS_CLKREF2_DDSDAT3	= 0xC0 					//	CLKREF_2 DDS Data3 (Byte 3)
	};

	enum 	VDDS_INSTR							//	VDDS instruction word
	{
		VDDS_SER_PORT_CONFIG  = 0x10,			//	Serial Port Config 		6 bytes
		VDDS_POWER_DOWN_RESET,					//	Power Down and Reset 	4 bytes
		VDDS_SYS_CLK_CNTRL,						//	System Clock Control 	3 bytes
		VDDS_CMOS_OUTPUT_DVDR,					//	CMOS Output Divider  	3 bytes
		VDDS_FREQ_TUNING_WORD,					//	Frequency Tuning Word 	8 bytes
		VDDS_DBLR_AND_DVRS,						//	Doubler and Drivers    	2 bytes
		VDDS_DAC_CALIB,							//	DAC Calibration       	2 bytes
		VDDS_SPUR_A_CNTRL,						//	Spur A Control        	5 bytes
		VDDS_SPUR_B_CNTRL						//	Spur B Control        	5 bytes
	};

	enum	VIPER_WAVEG_ENUM					//	VTHAT Bus registers
	{
		VTHAT_STATUS 		= 0x0,				//	Module status register
		VTHAT_FPGA_REV		= 0x4,				//	FPGA Revision
		VTHAT_SBUS_LFSR		= 0x8,				//	Segbus LFSR test register
		VTHAT_FPGA_DIAG		= 0xC,				//	FieldNames : B0, B1, B2, B3
		VTHAT_RSRC_MSK		= 0x10,				//	Resource mask hydrant
		VTHAT_RSRC_MSK_P	= 0x14,				//	Resource mask hydrant pointer

		VTHAT_WAVEG_CTRL	= 0x20,				//	Waveguide control
		VTHAT_RX1_WAVEG		= 0x24,				//	RX1 Waveguide config
		VTHAT_TX1_WAVEG		= 0x28,				//	TX1 Waveguide config
		VTHAT_RX2_WAVEG		= 0x2C,				//	RX2 Waveguide config
		VTHAT_TX2_WAVEG		= 0x30,				//	TX2 Waveguide config
		VTHAT_RX1_WAVEG_RD	= 0x34,				//	RX1 Waveguide read data
		VTHAT_TX1_WAVEG_RD	= 0x38,				//	TX1 Waveguide read data
		VTHAT_RX2_WAVEG_RD	= 0x3C,				//	RX2 Waveguide read data
		VTHAT_TX2_WAVEG_RD	= 0x40,				//	TX2 Waveguide read data
		VTHAT_RX1_SW		= 0x44,				//	RX1 Switch config
		VTHAT_TX1_SW		= 0x48,				//	TX1 Switch config
		VTHAT_RX2_SW		= 0x4C,				//	RX2 Switch config
		VTHAT_TX2_SW		= 0x50				//	TX2 Switch config
	};

	enum	WAVEG_REGADDR						//	Waveguide register address
	{
		WAVEG_REG_00 = 0X0000,					//	bits 11:8
		WAVEG_REG_01 = 0X0100,
		WAVEG_REG_02 = 0X0200,
		WAVEG_REG_03 = 0X0300,
		WAVEG_REG_04 = 0X0400,
		WAVEG_REG_05 = 0X0500,
		WAVEG_REG_06 = 0X0600,
		WAVEG_REG_07 = 0X0700,
		WAVEG_REG_08 = 0X0800,
		WAVEG_REG_09 = 0X0900,
		WAVEG_REG_10 = 0X0A00,
		WAVEG_REG_11 = 0X0B00,
		WAVEG_REG_12 = 0X0C00,
		WAVEG_REG_13 = 0X0D00,
		WAVEG_REG_14 = 0X0E00,
		WAVEG_REG_15 = 0X0F00
	};

	enum	VIPER_BB_LP_FILTER					//	RX Baseband LP filter settings
	{
		BB_LP_1p4GHZ	= 0,					//	1.4 GHz
		BB_LP_500MHZ	= 1,					//	500 MHz
		BB_LP_300MHZ	= 2,					//	300 MHz
		BB_LP_200MHZ	= 3						//	200 MHz
	};

	enum	VIPER_BB_HP_FILTER					//	RX Baseband HP filter settings
	{
		BB_HP_30KHZ		= 0,					//	 30 kHz
		BB_HP_300KHZ	= 1,					//	300 kHz
		BB_HP_1p5MHZ	= 2						//	1.5 MHz
	};

	enum	VIPER_IF_FILTER						//	TX/RX IF filter settings
	{
		BB_HP_800MHz	= 0,					//	800 MHz
		BB_HP_900MHz	= 1,					//	900 MHz
		BB_HP_1p0GHZ	= 4,					//	1.0 GHz
		BB_HP_1p1GHZ	= 5,					//	1.1 GHz
		BB_HP_1p2GHZ	= 7						//	1.2 GHz
	};

	enum	VIPER_BB_FINE_ATTEN					//	RX BB Fine Attenuator settings
	{
		BB_FINE_0DB	= 0,						//	0 dB
		BB_FINE_1DB	= 1,						//	1 dB
		BB_FINE_2DB	= 2,						//	2 dB
		BB_FINE_3DB	= 3,						//	3 dB
		BB_FINE_4DB	= 4,						//	4 dB
		BB_FINE_5DB	= 5 						//	5 dB
	};

	enum	VIPER_BB_COARSE_ATTEN				//	RX BB Coarse Attenuator settings
	{
		BB_COARSE_0DB	= 0,					//	 0 dB
		BB_COARSE_6DB	= 1,					//	 6 dB
		BB_COARSE_12DB	= 2,					//	12 dB
		BB_COARSE_18DB	= 3 					//	18 dB
	};

	class ViperDiag
	{
	public:

	// source path settings structure
	struct SOURCE_SETTINGS
	{
		int    IFAttenuator;
		int    IFFilter;
		double AWGRange;
		double AWGFilter;
		double AWGWaveformGain;
	};
        
	//Cal settings structure
	struct Cal_SETTINGS
	{
            double   CalFF;
            double   CalDigSampleRate;
            int      CalDigNumSamples; 
            double   CalAwgSampleRate;
            int      CalAwgNumSamples;
            double   CalLOOffset;
            int      CalNumberOfAverages;
            double   CalAWGTone;
            double   CalTxLoOffset;
            int      MaxTones;
	};




                static SOURCE_SETTINGS  GetSourceSettings(const int path);
                static Cal_SETTINGS GetCalSettings();


                static FloatS1D ApplyModCalFactors(FloatS1D iArray,FloatS1D qArray, FloatS1D calToneArray, FloatS1D calPhaseArray,FloatS1D calGainArray, FloatS sampleRate );


		static void 	SetCarrierFrequency		(const PinM& pin, const double	RfFreq );
		static void 	SetLOFrequency			(const PinM& pin, const double	LOFreq );

		static BoolM 	IsSourceLocked			(const PinM& pin );
		static BoolM 	IsMeasureLocked			(const PinM& pin );

		static void 	SetTxRefFrequency		(const PinM& pin, const double	refFreq );
		static void 	SetRxRefFrequency		(const PinM& pin, const double	refFreq );

		static void 	SetTxIfAttenIndex		(const PinM& pin, const int	index );
		static void 	SetTxIfFilterIndex		(const PinM& pin, const int	index );

		static void 	SetRxIfAttenIndex		(const PinM& pin, const int	index );
		static void 	SetRxIfFilterIndex		(const PinM& pin, const int	index );
		static void 	SetRxBBFilterIndex		(const PinM& pin, const int	HPindex, const int LPindex );
		static void 	SetRxBBAttenCoarseIndex	(const PinM& pin, const int	coarseAtten1, const int coarseAtten2 );
		static void 	SetRxBBAttenFineIndex	(const PinM& pin, const int	fineAttenI,   const int fineAttenQ   );

		//	Sets source reference clock, vco, divider, and output level (divider currently fixed at 64)
		static void 	SetSource	(const PinM& pin, const FloatM RF_Freq, const FloatM Level ); 

		//	Sets measure reference clock, vco, divider, and input range (divider currently fixed at 64)
		static void 	SetMeasure	(const PinM& pin, const FloatM RF_Freq, const FloatM loOffset, const FloatM level );

		static void	SetCompensationDacs( const PinML& pin, const double pDacValue, const double nDacValue  );
		static void	GetCompensationDacs( const PinML& pin, FloatS1D &pDacValue, FloatS1D &nDacValue  );


                static void	GetCompDacCalFactors (const int slot,const int chan, const double range, float &compDacValueP, float &compDacValueN);

		static void 	SetDDSDelay	(const PinM& Pin, const FloatM Delay);
		static FloatM 	GetDDSDelay	(const PinM& Pin);

		static void 	SetSWGRange		(const PinM& Pin, const FloatM swgRange);
		static FloatM 	GetSWGRange			(const PinM& Pin );
		static void 	SetSWGAnalogGain	(const PinM& Pin, const FloatM swgAnalogGain);
		static FloatM 	GetSWGAnalogGain	(const PinM& Pin );
		static void 	SetSWGDigitalGain	(const PinM& Pin, const FloatM swgDigitalGain);
		static FloatM 	GetSWGDigitalGain	(const PinM& Pin );

		static void 	SetDIGRange		(const PinM& Pin, const FloatM digRange);
		static FloatM 	GetDIGRange		(const PinM& Pin );

		static	void 	ShowWaveguideConnections(const PinM& pin);
		static	PinML	GetSrcDspPinI	( void );
		static	PinML	GetSrcDspPinQ	( void );
		static	PinML	GetMsrDspPinI	( void );
		static	PinML	GetMsrDspPinQ	( void );

		////////////////////////////////////////////////////////////////////////////
		////////////////////////////////////////////////////////////////////////////
		/////
		/////	Register access
		/////
		////////////////////////////////////////////////////////////////////////////
		////////////////////////////////////////////////////////////////////////////
		/////
		static	void			WriteRegVDDS( PinM	pin, VIPER_DDS_ENUM reg, unsigned short data );
		static	UnsignedM		ReadRegVDDS ( PinM	pin, VIPER_DDS_ENUM reg );

		static	void			WriteRegVTHAT( PinM	pin, VIPER_WAVEG_ENUM reg, unsigned short data );
		static	UnsignedM		ReadRegVTHAT ( PinM	pin, VIPER_WAVEG_ENUM reg );

		static	void			DumpVDDSRegisters ( PinM	pin, bool txRegs );
		static	void			DumpVTHATRegisters( PinM	pin, bool txRegs );

		static VIPER_CAL_OBJECT* GetCalObject();
		static double* GetCalFactor(int mode, int k1, int k2, int k3, int k4, int k5, int k6, int k7, int k8, double frequency);
	};

	extern ViperDiag VIPERDIAG;
}
