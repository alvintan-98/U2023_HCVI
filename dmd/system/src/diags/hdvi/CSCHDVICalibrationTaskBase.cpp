//Linux Style EOL
/*******************************************************************************************
 **	 _    _ _______      _______  __      __       _  __ _           _   _
 **	| |  | |  __ \ \    / /_   _| \ \    / /      (_)/ _(_)         | | (_)
 **	| |__| | |  | \ \  / /  | |    \ \  / /__ _ __ _| |_ _  ___ __ _| |_ _  ___  _ __
 **	|  __  | |  | |\ \/ /   | |     \ \/ / _ \ '__| |  _| |/ __/ _` | __| |/ _ \| '_ \
 **	| |  | | |__| | \  /   _| |_     \  /  __/ |  | | | | | (_| (_| | |_| | (_) | | | |
 **	|_|  |_|_____/   \/   |_____|     \/ \___|_|  |_|_| |_|\___\__,_|\__|_|\___/|_| |_|
 **
 **	FILE:		CSHDVICalibrationTaskBase.cpp
 **	DESCRIPTION:	Implementation of HDVI Verification TaskBase.
 **	COPYRIGHTS:	(c)2012 www.salland.com
 **
 *******************************************************************************************/
/*
 * Sep  11th 2012, NCO: Creation
*/

#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp
#else
#include <unistd.h>
#endif

#include <string>
#include "CSCHDVICalibrationTaskBase.h"
#include <cmath>
#include "PhxUtils.h"

#define	WRITE_BOARD(x,y)	inst()->writeReg(slot(),x,y)
#define	WRITE(x,y)			for(int iBoardWrite=0;iBoardWrite<boardCount();iBoardWrite++) {setBoardActive(iBoardWrite);inst()->writeReg(slot(),x,y);}; setBoardActive(0)
#define	READ(x,y)			inst()->readReg(slot(),x,y)


//Constructor
CSCHDVICalibrationTaskBase::CSCHDVICalibrationTaskBase():
	CSCHDVICalUtilities()
{
	memset(&lDacBits, 0, sizeof(lDacBits)/sizeof(csc::UINT32));
}

using namespace std;
using namespace CSC::DMD;
using namespace CSCHDVI;
using namespace CSCHDVI::REGDEF;


/**
  *	Initializes calibration factors for a particular channel.
  *	This is done when this channel is calibrated.
  *
  *	\param	int iChannel: Channelnumber
  *
  *	\return	void
  */
void CSCHDVICalibrationTaskBase::InitCalFactors(int iBoard, int iChannel)
{
	// initialize all calfactors for this channel
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ADC_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ADC_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ADC_M2_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ADC_M2_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ADC_M4_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ADC_M4_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ADC_M8_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ADC_M8_O,0.0);

	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_DIAG_MUL1_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_DIAG_MUL1_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_DIAG_MUL2_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_DIAG_MUL2_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_DIAG_MUL4_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_DIAG_MUL4_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_DIAG_MUL8_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_DIAG_MUL8_O,0.0);

	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_RES_64K,64000.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_RES_8K,8000.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_RES_1K,1000.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_RES_125E,125.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_RES_15E625,15.625);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_RES_10E,10.0);
//	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_RES_5E,5.0);
//	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_RES_2E5,2.5);
//	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_RES_1E25,1.25);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_RES_SHORT,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_PAS_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_PAS_O,0.0);
	// initialize channelwise calfactors.
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_RTDAC_BIT15,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_RTDAC_BIT14,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_RTDAC_BIT13,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_RTDAC_BIT12,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_RTDAC_BIT11,0.0);
	// ref dac segment calfactors.
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_RTDAC_GAIN_S1_VR1_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_RTDAC_GAIN_S2_VR1_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_RTDAC_GAIN_S3_VR1_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_RTDAC_GAIN_S4_VR1_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_RTDAC_GAIN_S1_VR1_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_RTDAC_GAIN_S2_VR1_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_RTDAC_GAIN_S3_VR1_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_RTDAC_GAIN_S4_VR1_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_RTDAC_OFFSET_S1_VR1_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_RTDAC_OFFSET_S2_VR1_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_RTDAC_OFFSET_S3_VR1_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_RTDAC_OFFSET_S4_VR1_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_RTDAC_OFFSET_S1_VR1_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_RTDAC_OFFSET_S2_VR1_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_RTDAC_OFFSET_S3_VR1_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_RTDAC_OFFSET_S4_VR1_G,1.0);

	// FV factors
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FV_VR0_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FV_VR0_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FV_VR1_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FV_VR1_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FV_VR2_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FV_VR2_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FV_VR3_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FV_VR3_O,0.0);

	// VclampFactors
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_VCL_VR0_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_VCL_VR0_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_VCL_VR1_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_VCL_VR1_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_VCL_VR2_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_VCL_VR2_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_VCL_VR3_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_VCL_VR3_O,0.0);

	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_VCH_VR0_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_VCH_VR0_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_VCH_VR1_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_VCH_VR1_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_VCH_VR2_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_VCH_VR2_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_VCH_VR3_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_VCH_VR3_O,0.0);

	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MV_VR0_G,0x8000);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MV_VR0_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MV_VR1_G,0x8000);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MV_VR1_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MV_VR2_G,0x8000);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MV_VR2_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MV_VR3_G,0x8000);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MV_VR3_O,0.0);

	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MV_VR0_DIFF_G,0x8000);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MV_VR0_DIFF_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MV_VR1_DIFF_G,0x8000);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MV_VR1_DIFF_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MV_VR2_DIFF_G,0x8000);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MV_VR2_DIFF_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MV_VR3_DIFF_G,0x8000);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MV_VR3_DIFF_O,0.0);

	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_CMRR_IR0,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_CMRR_IR1,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_CMRR_IR2,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_CMRR_IR3,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_CMRR_IR4,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_CMRR_IR5,0.0);

	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FI_IR0_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FI_IR0_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FI_IR1_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FI_IR1_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FI_IR2_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FI_IR2_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FI_IR3_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FI_IR3_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FI_IR4_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FI_IR4_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FI_IR5_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FI_IR5_O,0.0);

	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FI_IR0_G_HI,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FI_IR0_O_HI,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FI_IR1_G_HI,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FI_IR1_O_HI,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FI_IR2_G_HI,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FI_IR2_O_HI,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FI_IR3_G_HI,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FI_IR3_O_HI,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FI_IR4_G_HI,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FI_IR4_O_HI,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FI_IR5_G_HI,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_FI_IR5_O_HI,0.0);

	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ICSRC_IR0_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ICSRC_IR0_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ICSRC_IR1_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ICSRC_IR1_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ICSRC_IR2_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ICSRC_IR2_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ICSRC_IR3_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ICSRC_IR3_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ICSRC_IR4_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ICSRC_IR4_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ICSRC_IR5_G,65535.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ICSRC_IR5_O,65535.0);

	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ICSNK_IR0_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ICSNK_IR0_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ICSNK_IR1_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ICSNK_IR1_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ICSNK_IR2_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ICSNK_IR2_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ICSNK_IR3_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ICSNK_IR3_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ICSNK_IR4_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ICSNK_IR4_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ICSNK_IR5_G,65535.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_ICSNK_IR5_O,65535.0);

	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MI_IR0_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MI_IR0_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MI_IR1_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MI_IR1_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MI_IR2_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MI_IR2_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MI_IR3_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MI_IR3_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MI_IR4_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MI_IR4_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MI_IR5_G,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MI_IR5_O,0.0);

	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MI_IR0_G_HI,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MI_IR0_O_HI,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MI_IR1_G_HI,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MI_IR1_O_HI,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MI_IR2_G_HI,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MI_IR2_O_HI,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MI_IR3_G_HI,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MI_IR3_O_HI,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MI_IR4_G_HI,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MI_IR4_O_HI,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MI_IR5_G_HI,1.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MI_IR5_O_HI,0.0);

	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MI_OS_IR0_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MI_OS_IR1_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MI_OS_IR2_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MI_OS_IR3_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MI_OS_IR4_O,0.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_MI_OS_IR5_O,0.0);

	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_JUP_PAS_R1_G,0x100);  // gain and offset of pas though jupiter
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_JUP_PAS_R1_O,0x8000);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_JUP_PAS_R2_G,0x100);  // gain and offset of pas though jupiter
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_JUP_PAS_R2_O,0x8000);

	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_PAS_R1_GC,200.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_PAS_R1_GF,200.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_PAS_R1_OC,200.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_PAS_R1_OF,200.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_PAS_R2_GC,200.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_PAS_R2_GF,200.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_PAS_R2_OC,200.0);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_PAS_R2_OF,200.0);

	// initialize gap and dac offset multiplier
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_DACCOR_MUL,0x25);
	ActualHDVICalDataset[iBoard]->SetCalValue(iChannel,HDVI_CF_GAPOFFSET,0.0);

	// set calerror to no error
	ActualHDVICalDataset[iBoard]->SetAdditionalCalData(iChannel,HDVI_CALIBRATION_ERROR,HDVI_NO_CAL_ERROR);
}

/**
  *	Write_dac_cal: sets the given dac bit into the VI
  *
  *
  *	\param	iDacBit: bit indicator
  *	\param  long lCode: value
  *
  *	\return	void
  */
void CSCHDVICalibrationTaskBase::WriteDacCal(int iBoard, DacBits iDacBit , signed int lCode )
{
	signed int uRegValue;
	signed int rCode;

	rCode =  lCode;

	switch(iDacBit)
	{
		case DAC_D15_CAL:
			if (rCode < 0)
			{
				rCode = (rCode * -1) | 0x20;
			}
			// calculate new value for dac register
			uRegValue = (rCode & HDVI_CDAC_D15__MASK | HDVI_CDAC_D15_WE) << HDVI_CDAC_D15__SHIFT;
			lDacBits[iBoard][4]=uRegValue;
			break;
		case DAC_D14_CAL:
			if (rCode < 0)
			{
				rCode = (rCode * -1) | 0x10;
			}
			uRegValue = (rCode & HDVI_CDAC_D14__MASK | HDVI_CDAC_D14_WE) << HDVI_CDAC_D14__SHIFT;
			lDacBits[iBoard][3]=uRegValue;
			break;
		case DAC_D13_CAL:
			if (rCode < 0)
			{
				rCode = (rCode * -1) | 0x8;
			}
			uRegValue = (rCode & HDVI_CDAC_D13__MASK | HDVI_CDAC_D13_WE) << HDVI_CDAC_D13__SHIFT;
			lDacBits[iBoard][2]=uRegValue;
			break;
		case DAC_D12_CAL:
			if (rCode < 0)
			{
				rCode = (rCode * -1) | 0x4;
			}
			uRegValue = (rCode & HDVI_CDAC_D12__MASK | HDVI_CDAC_D12_WE) << HDVI_CDAC_D12__SHIFT;
			lDacBits[iBoard][1]=uRegValue;
			break;
		case DAC_D11_CAL:
			if (rCode < 0)
			{
				rCode = (rCode * -1) | 0x2;
			}
			uRegValue = (rCode & HDVI_CDAC_D11__MASK | HDVI_CDAC_D11_WE) << HDVI_CDAC_D11__SHIFT;
			lDacBits[iBoard][0]=uRegValue;
			break;
	}

	uRegValue = lDacBits[iBoard][4]|lDacBits[iBoard][3]|lDacBits[iBoard][2]|lDacBits[iBoard][1]|lDacBits[iBoard][0];
	WRITE_BOARD(REG_CAL_RTDAC_M, ((uRegValue & 0xffff0000)>>16));	// upper bits
	waitForHdviReady();
	WRITE_BOARD(REG_CAL_RTDAC_U, (uRegValue & 0xffff));	// lower bits
}

/**
  *	get ADC calfactors ready to write into HDVI
  *
  *	\param	channel: input channel
  *			 eVange : voltage range (connected to multiplier)
  *
  *	\return	bool pass/fail flag.
  */
csc::UINT32 CSCHDVICalibrationTaskBase::GetAdcCalFactor(int iBoard, int iChannelNumber,JupiterVRanges eVrange)
{
	double ADCGain, ADCOffset;
	csc::UINT32 ulAdcHexValueToWrite;

	switch(eVrange)
	{
		case VR0:	// multiplier = 8
		case VIR:
			ActualHDVICalDataset[iBoard]->GetCalValue(iChannelNumber, HDVI_CF_ADC_M8_G, ADCGain);
			ActualHDVICalDataset[iBoard]->GetCalValue(iChannelNumber, HDVI_CF_ADC_M8_O, ADCOffset);
			break;
		case VR1: // multiplier = 4
			ActualHDVICalDataset[iBoard]->GetCalValue(iChannelNumber, HDVI_CF_ADC_M4_G, ADCGain);
			ActualHDVICalDataset[iBoard]->GetCalValue(iChannelNumber, HDVI_CF_ADC_M4_O, ADCOffset);
			break;
		case VR2:  // multiplier = 2
			ActualHDVICalDataset[iBoard]->GetCalValue(iChannelNumber, HDVI_CF_ADC_M2_G, ADCGain);
			ActualHDVICalDataset[iBoard]->GetCalValue(iChannelNumber, HDVI_CF_ADC_M2_O, ADCOffset);
			break;
		case VR3: // multiplier = 1
			ActualHDVICalDataset[iBoard]->GetCalValue(iChannelNumber, HDVI_CF_ADC_G, ADCGain);
			ActualHDVICalDataset[iBoard]->GetCalValue(iChannelNumber, HDVI_CF_ADC_O, ADCOffset);
			break;
	}

	ulAdcHexValueToWrite = ulCalculateAdcCalFactor(ADCGain, ADCOffset , eVrange);
	return ulAdcHexValueToWrite;
}

/**
  *	Reads all saved ADC calfactors and writes them into HDVI, for all tested boards.
  *
  *
  *	\param	channel: input channel
  *
  *	\return	bool pass/fail flag.
  */
void CSCHDVICalibrationTaskBase::LoadAllAdcCalFactors()
{
	csc::UINT32 ulAdcHexValueToWrite;

	for(int iChannel = firstChannel(); iChannel <= lastChannel(); ++iChannel)
	{
		for(int iBoard=0; iBoard < boardCount(); ++iBoard)
		{
			setBoardActive(iBoard); //Selection necessary for WriteAdcHexCalFactor

			// set ADC calibration value Multiplier on 8
			ulAdcHexValueToWrite = GetAdcCalFactor(iBoard, iChannel,VR0);
			WriteAdcHexCalFactor(iChannel, VR0 , ulAdcHexValueToWrite);

			// set ADC calibration value Multiplier on 4
			ulAdcHexValueToWrite = GetAdcCalFactor(iBoard, iChannel,VR1);
			WriteAdcHexCalFactor(iChannel, VR1 , ulAdcHexValueToWrite);

			// set ADC calibration value Multiplier on 2
			ulAdcHexValueToWrite = GetAdcCalFactor(iBoard, iChannel,VR2);
			WriteAdcHexCalFactor(iChannel, VR2 , ulAdcHexValueToWrite);

			// set ADC calibration value Multiplier on 1
			ulAdcHexValueToWrite = GetAdcCalFactor(iBoard, iChannel,VR3);
			WriteAdcHexCalFactor(iChannel, VR3 , ulAdcHexValueToWrite);
		}
	}
}

/**
  *	Write MV calibration factor into RAM memory
  *		Write to the selected board only.
  *
  *	\param	eVrange:	Number of the board which must be calibrated.
  *
  *	\return	double value
  */
void CSCHDVICalibrationTaskBase::WriteMvHexCalFactor(int iChannel, JupiterVRanges eVRange, csc::UINT32 ulHexValue)
{
	// write the mv hex value into calibration memory

	csc::UINT32 iTableFactor;

	if ((iChannel < 0 )||(iChannel >= HDVI_NUM_CHANNELS))
	{
		return;	 // wrong channel number
	}

	waitForHdviReady();

	WRITE_BOARD( REG_MEM_BANK_SELECT , 0x88);	// select Memory Block 136dec -> use cal RAM memory

	waitForHdviReady();

	iTableFactor= 0xA00000 + ( ( ((signed int)iChannel) & 0x7F ) << 10);

	switch(eVRange)
	{
		case VR0:		// ADC multiplier set to 1.0
			iTableFactor += 0x200;
			break;
		case VR1:		// ADC multiplier set to 2.0
			iTableFactor += 0x208;
			break;
		case VR2:		// ADC multiplier is set to 4.0
			iTableFactor += 0x210;
			break;
		case VR3:		// ADC multiplier is set to 8.0
			iTableFactor += 0x218;
			break;
		default:
			break;
	}

	waitForHdviReady();
	WRITE_BOARD(iTableFactor, (ulHexValue & 0xFFFF));	// write offset
	waitForHdviReady();
	WRITE_BOARD(iTableFactor+0x04, ((ulHexValue &0xFFFF0000) >> 16));	 // write gain
}

/**
  *	Write MI calibration factor into RAM memory
  *		Write to the selected board only.
  *
  *	\param	eVrange:	Number of the board which must be calibrated.
  *
  *	\return	double value
  */
void CSCHDVICalibrationTaskBase::WriteMiHexCalFactor(int iChannel, JupiterIRanges eIRange, csc::UINT32 ulHexValueLo, csc::UINT32 ulHexValueHi)
{
	// write the mv hex value into calibration memory
	csc::UINT32 iTableFactor;

	if ((iChannel < 0 )||(iChannel >= HDVI_NUM_CHANNELS))
	{
		return;	 // wrong channel number
	}

	waitForHdviReady();

	WRITE_BOARD( REG_MEM_BANK_SELECT , 0x88);	// select Memory Block 136dec -> use cal RAM memory

	waitForHdviReady();

	iTableFactor= 0xA00000 + ( ( ((signed int)iChannel) & 0x7F ) << 10);


	switch(eIRange)
	{
		case IR0:		// IR0
			iTableFactor += 0x240;
			break;
		case IR1:		// IR1
			iTableFactor += 0x248;
			break;
		case IR2:		// IR2
			iTableFactor += 0x250;
			break;
		case IR3:		// IR3
			iTableFactor += 0x258;
			break;
		case IR4:		// IR4
			iTableFactor += 0x260;
			break;
		case IR5:		// IR5
			iTableFactor += 0x268;
			break;
	}

	waitForHdviReady();
	WRITE_BOARD(iTableFactor, ulHexValueHi &0xFFFF);	// write offset
	waitForHdviReady();
	WRITE_BOARD(iTableFactor+0x4, ((ulHexValueHi &0xFFFF0000) >> 16));  // write gain

	// write high segment into memory
	waitForHdviReady();
	WRITE_BOARD(iTableFactor+0x40, ulHexValueLo &0xFFFF);	// write offset hi side
	waitForHdviReady();
	WRITE_BOARD(iTableFactor+0x44, ((ulHexValueLo &0xFFFF0000) >> 16));  // write gain of hi side.
}


// This function will write the call value only to the selected board
int CSCHDVICalibrationTaskBase::WriteFvHexCalFactor(int iChannel, JupiterVRanges eVRange, csc::UINT32 ulHexCalFactor, csc::UINT32 ulGapFactor)
{
	int iPassFail= keTR_PASSED;
	csc::UINT32 ulTableFactor;

	if((iChannel < 0)||(iChannel > HDVI_NUM_CHANNELS))
	{
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "HDVI MV Flash Write Error: Wrong channel number.");
		return keTR_FAILED;
	}

	ulTableFactor= 0xA00000 + ( ( ((signed int)iChannel) & 0x7F ) << 10);

	switch(eVRange)
	{
		case VR0:		// VR0
			ulTableFactor += 0x00;
			break;
		case VR1:		// VR1
		case VIR:
			ulTableFactor += 0x08;
			break;
		case VR2:		// VR2
			ulTableFactor += 0x10;
			break;
		case VR3:		// VR3
			ulTableFactor += 0x18;
			break;
	}

	// and write in ram.

	waitForHdviReady();
	WRITE_BOARD( REG_MEM_BANK_SELECT , 0x88);	// select Memory Block 136dec -> use cal RAM memory

	waitForHdviReady();
	WRITE_BOARD(ulTableFactor, (ulHexCalFactor & 0xFFFF));	// write offset
	waitForHdviReady();
	WRITE_BOARD(ulTableFactor+0x04, ((ulHexCalFactor & 0xFFFF0000) >> 16));	 // write gain

	// also write the given GapSetting
	ulTableFactor= 0xA00000 + ( ( ((signed int)iChannel) & 0x7F ) << 10);
	WRITE_BOARD(ulTableFactor+0x1D0, ulGapFactor);	 // write gap offset factor

	return iPassFail; // or keTR_PASSED
}

// This function will write the call value only to the selected board
int CSCHDVICalibrationTaskBase::WriteFiHexCalFactor(int iChannel, JupiterIRanges eIRange, csc::UINT32 ulHexCalFactorLo, csc::UINT32 ulHexCalFactorHi)
{
	int iPassFail= keTR_PASSED;
	csc::UINT32 ulTableFactor;

	if((iChannel < 0)||(iChannel > HDVI_NUM_CHANNELS))
	{
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "HDVI FI Flash Write Error: Wrong channel number.");
		return keTR_FAILED;
	}

	ulTableFactor= 0xA00000 + ( ( ((signed int)iChannel) & 0x7F ) << 10);

	switch(eIRange)
	{
		case IR0:
			ulTableFactor += 0x40;
			break;
		case IR1:
			ulTableFactor += 0x48;
			break;
		case IR2:
			ulTableFactor += 0x50;
			break;
		case IR3:
			ulTableFactor += 0x58;
			break;
		case IR4:
			ulTableFactor += 0x60;
			break;
		case IR5:		// IR5
			ulTableFactor += 0x68;
			break;
	}

	// write in sram.
	waitForHdviReady();
	WRITE_BOARD( REG_MEM_BANK_SELECT , 0x88);	// select Memory Block 136dec -> use cal RAM memory

	// write FI low side
	waitForHdviReady();
	WRITE_BOARD(ulTableFactor, (ulHexCalFactorLo & 0xFFFF));	// write offset
	waitForHdviReady();
	WRITE_BOARD(ulTableFactor+0x04, ((ulHexCalFactorLo &0xFFFF0000) >> 16));	 // write gain

	// write FI high side
	waitForHdviReady();
	WRITE_BOARD(ulTableFactor+0x40, (ulHexCalFactorHi & 0xFFFF));	// write offset
	waitForHdviReady();
	WRITE_BOARD(ulTableFactor+0x44, ((ulHexCalFactorHi &0xFFFF0000) >> 16));	 // write gain
	return iPassFail; // or keTR_PASSED
}

/**
  *	Write CMRR calibration factor into RAM memory
  *		Write to the selected board only.
  *
  *	\param	eIRange:	Current Range
  *	\param	iCmrr:		  Cmrr correction value (-15..+15)
  *
  *	\return	void
  */
void CSCHDVICalibrationTaskBase::WriteCmrrHexCalFactor(int iChannel, JupiterIRanges eIRange, double dblCmrr, double dblMiOffset)
{
	// write the mv hex value into calibration memory
	csc::UINT32 ulTableFactor;
	csc::UINT32 ulHexCalFactor;
	csc::UINT32 ulHexOsCalFactor;

	if((iChannel < 0)|| (iChannel > HDVI_NUM_CHANNELS))
	{
		return;
	}


	switch(eIRange)
	{
		case IR0:		// IR0
			ulTableFactor= 0x180;
			break;
		case IR1:		// IR1
			ulTableFactor= 0x184;
			break;
		case IR2:		// IR2
			ulTableFactor= 0x188;
			break;
		case IR3:		// IR3
			ulTableFactor= 0x18C;
			break;
		case IR4:		// IR4
			ulTableFactor= 0x190;
			break;
		case IR5:		// IR5
			ulTableFactor= 0x194;
			break;
	}

	// write in sram.
	waitForHdviReady();
	WRITE_BOARD( REG_MEM_BANK_SELECT , 0x88);	// select Memory Block 136dec -> use cal RAM memory
	waitForHdviReady();
	ulTableFactor = ulTableFactor + 0xA00000 + ( ( ((signed int)iChannel) & 0x7F ) << 10);

	ulHexOsCalFactor = (abs((int)dblMiOffset)) & 0xF;
	if(dblMiOffset<0.0)
	{
		ulHexOsCalFactor = ulHexOsCalFactor | 0x30; // add sign bit and Jupiter WE bit
	}
	else
	{
		ulHexOsCalFactor = ulHexOsCalFactor | 0x20; // add Jupiter WE bit only.
	}

	ulHexOsCalFactor =ulHexOsCalFactor << 10; // shift 10 times to get on the right position

	// calculate cmrr hex calfactor
	ulHexCalFactor = (abs((int)dblCmrr)) & 0xF;

	if (dblCmrr<0.0)
	{
		ulHexCalFactor = ulHexCalFactor | 0x30; // add sign bit and Jupiter WE bit
	}
	else
	{
		ulHexCalFactor = ulHexCalFactor | 0x20; // add Jupiter WE bit only.
	}

	ulHexCalFactor = ulHexCalFactor << 4;	// shift 4 times to get on the right position

	// write value into hdvi-memory
	waitForHdviReady();
	WRITE_BOARD(ulTableFactor, ulHexOsCalFactor|ulHexCalFactor);
	waitForHdviReady();
	// write also into jupiter memory
	WRITE_BOARD(REG_CMRR_ADJ, ulHexOsCalFactor|ulHexCalFactor);
	waitForHdviReady();
}

/**
  *	Write ADC calibration correction factor into HDVI RAM memory
  *	 (VR0: mul=8, VR1: mul=4, VR2: mul=2, VR3: mul=1)
  *	 Write only to one active board
  *
  *	\param	eVrange:	Jupiter Voltage range
  *	\param	ulHexValue:	hex correction factor
  *
  *	\return	double value
  */
void CSCHDVICalibrationTaskBase::WriteAdcHexCalFactor(int iChannel, JupiterVRanges eVRange, csc::UINT32 ulHexValue)
{
	// write the adc hex value into calibration memory

	csc::UINT32 iTableFactor;
	//char szTemp[MaxLen];

	if ((iChannel < 0 )||(iChannel >= HDVI_NUM_CHANNELS))
	{
		return;	 // wrong channel number
	}

	waitForHdviReady();

	WRITE_BOARD( REG_MEM_BANK_SELECT , 0x88);	// select Memory Block 136dec -> use cal RAM memory

	waitForHdviReady();

	iTableFactor= 0xA00000 + ( ( ((signed int)iChannel) & 0x7F ) << 10);

	switch(eVRange)
	{
		case VR0:		// VR0 -> ADC multiplier set to 8 times (input -1.25..+1.25V)
			iTableFactor += 0x2D8;
			break;
		case VR1:		// VR1 -> ADC multiplier set to 4 times (input -2.5..+2.5V)
			iTableFactor += 0x2D0;
			break;
		case VR2:		// VR2 -> ADC multiplier set to 2 times (input -5..+5V)
			iTableFactor += 0x2C8;
			break;
		case VR3:		// VR3 -> ADC multiplier set to 1 time (input -10..+10V)
			iTableFactor += 0x2C0;
			break;
		default:
			break;
	}

	// add channelnumber to address
	iTableFactor = iTableFactor | ( ( ((signed int)iChannel) & 0x7F ) << 10);

	waitForHdviReady();
	WRITE_BOARD(iTableFactor, (ulHexValue & 0xFFFF));	// write offset
	waitForHdviReady();
	WRITE_BOARD(iTableFactor+0x04, ((ulHexValue &0xFFFF0000) >> 16));	 // write gain
}

/**
  *	Write ADC calibration correction factor into HDVI RAM memory used when diagnostics output is used
  *	 This calfactor is set to a lower gain to fix the adc value in comparison with the rtdac of the jupiter
  *	 (VR0: mul=8, VR1: mul=4, VR2: mul=2, VR3: mul=1)
  *	 Write only to one active board
  *
  *	\param	eVrange:	Jupiter Voltage range
  *	\param	ulHexValue:	hex correction factor
  *
  *	\return	double value
  */
void CSCHDVICalibrationTaskBase::WriteDiagHexCalFactor(int iChannel, JupiterVRanges eVRange, csc::UINT32 ulHexValue)
{
	// write the adc hex value into calibration memory
	csc::UINT32 iTableFactor;

	if ((iChannel < 0 )||(iChannel >= HDVI_NUM_CHANNELS))
	{
		return;	 // wrong channel number
	}

	waitForHdviReady();

	WRITE_BOARD( REG_MEM_BANK_SELECT , 0x88);	// select Memory Block 136dec -> use cal RAM memory

	waitForHdviReady();

	iTableFactor= 0xA00000 + ( ( ((signed int)iChannel) & 0x7F ) << 10);

	switch(eVRange)
	{
		case VR0:		// VR0 -> ADC multiplier set to 8 times (input -1.25..+1.25V)
			iTableFactor += 0x2D8;
			break;
		case VR1:		// VR1 -> ADC multiplier set to 4 times (input -2.5..+2.5V)
			iTableFactor += 0x2D0;
			break;
		case VR2:		// VR2 -> ADC multiplier set to 2 times (input -5..+5V)
			iTableFactor += 0x2C8;
			break;
		case VR3:		// VR3 -> ADC multiplier set to 1 time (input -10..+10V)
			iTableFactor += 0x2C0;
			break;
		default:
			break;
	}

	// add channelnumber to address
	iTableFactor = iTableFactor | ( ( ((signed int)iChannel) & 0x7F ) << 10);

	waitForHdviReady();
	WRITE_BOARD(iTableFactor, (ulHexValue & 0xFFFF));	// write offset
	waitForHdviReady();
	WRITE_BOARD(iTableFactor+0x04, ((ulHexValue &0xFFFF0000) >> 16));	 // write gain
}

/**
  *	Write ADC calibration correction factor into HDVI RAM memory used when DAC correction function is used
  *	 This calfactor is set to a lower gain to fix the adc value in comparison with the rtdac of the jupiter
  *	 (VR0: mul=8, VR1: mul=4, VR2: mul=2, VR3: mul=1)
  *	 Write only to one active board
  *
  *	\param	eVrange:	Jupiter Voltage range
  *	\param	ulHexValue:	hex correction factor
  *
  *	\return	double value
  */
void CSCHDVICalibrationTaskBase::WriteDacCalMvHexCalFactor(int iChannel, JupiterVRanges eVRange, csc::UINT32 ulHexValue)
{
	// write the adc hex value into calibration memory

	csc::UINT32 iTableFactor;

	if ((iChannel < 0 )||(iChannel >= HDVI_NUM_CHANNELS))
	{
		return;	 // wrong channel number
	}

	waitForHdviReady();

	WRITE_BOARD( REG_MEM_BANK_SELECT , 0x88);	// select Memory Block 136dec -> use cal RAM memory

	waitForHdviReady();

	iTableFactor= 0xA00000 + ( ( ((signed int)iChannel) & 0x7F ) << 10);

	switch(eVRange)
	{
		case VR0:		// VR0 -> ADC multiplier set to 8 times (input -1.25..+1.25V)
			iTableFactor += 0x2F8;
			break;
		case VR1:		// VR1 -> ADC multiplier set to 4 times (input -2.5..+2.5V)
			iTableFactor += 0x2F0;
			break;
		case VR2:		// VR2 -> ADC multiplier set to 2 times (input -5..+5V)
			iTableFactor += 0x2E8;
			break;
		case VR3:		// VR3 -> ADC multiplier set to 1 time (input -10..+10V)
			iTableFactor += 0x2E0;
			break;
		default:
			break;
	}

	// add channelnumber to address
	iTableFactor = iTableFactor | ( ( ((signed int)iChannel) & 0x7F ) << 10);

	waitForHdviReady();
	WRITE_BOARD(iTableFactor, (ulHexValue & 0xFFFF));	// write offset
	waitForHdviReady();
	WRITE_BOARD(iTableFactor+0x04, ((ulHexValue &0xFFFF0000) >> 16));	 // write gain
	waitForHdviReady();
}

/**
  *	Write MV calibration factor into RAM memory
  *
  *	\param	eVrange:	Number of the board which must be calibrated.
  *
  *	\return	double value
  */
void CSCHDVICalibrationTaskBase::WriteMvDiffHexCalFactor(int iChannel, JupiterVRanges eVRange, csc::UINT32 ulHexValue)
{
	// write the mv hex value into calibration memory

	csc::UINT32 iTableFactor;

	if ((iChannel < 0 )||(iChannel >= HDVI_NUM_CHANNELS))
	{
		return;	 // wrong channel number
	}

	waitForHdviReady();

	WRITE_BOARD( REG_MEM_BANK_SELECT , 0x88);	// select Memory Block 136dec -> use cal RAM memory

	waitForHdviReady();

	iTableFactor= 0xA00000 + ( ( ((signed int)iChannel) & 0x7F ) << 10);

	switch(eVRange)
	{
		case VR0:		// ADC multiplier set to 1.0
			iTableFactor += 0x220;
			break;
		case VR1:		// ADC multiplier set to 2.0
			iTableFactor += 0x228;
			break;
		case VR2:		// ADC multiplier is set to 4.0
			iTableFactor += 0x230;
			break;
		case VR3:		// ADC multiplier is set to 8.0
			iTableFactor += 0x238;
			break;
		default:
			break;
	}

	waitForHdviReady();
	WRITE_BOARD(iTableFactor, (ulHexValue & 0xFFFF));	// write offset
	waitForHdviReady();
	WRITE_BOARD(iTableFactor+0x04, ((ulHexValue &0xFFFF0000) >> 16));	 // write gain
}

/**
  *	Write PAS calibration correction factor into HDVI RAM memory
  *	 Write only to one active board
  *
  *	\param	PasRange:	0: 3V range, 1: 6Vrange.
  *	\param	ulHexValue:	hex correction factor
  *
  *	\return	double value
  */
void CSCHDVICalibrationTaskBase::WriteJupiterPasHexCalFactor(int iChannel, int PasRange, csc::UINT32 ulHexValue)
{
	// write the adc hex value into calibration memory
	csc::UINT32 iTableFactor;

	if ((iChannel < 0 )||(iChannel >= HDVI_NUM_CHANNELS))
	{
		return;	 // wrong channel number
	}

	waitForHdviReady();

	WRITE_BOARD( REG_MEM_BANK_SELECT , 0x88);	// select Memory Block 136dec -> use cal RAM memory

	waitForHdviReady();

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
	waitForHdviReady();
	WRITE_BOARD(iTableFactor, (ulHexValue & 0xFFFF));	// write offset
	waitForHdviReady();
	WRITE_BOARD(iTableFactor+0x04, 0x100 | ((ulHexValue &0xFFFF0000) >> 16));	 // write gain
}

/**
  *	Writes Hex Pas Calfactor in Pas.
  *
  *	\param	iChannel:	Number of the channel which must be calibrated.
  *
  *	\return	bool pass/fail flag
  */
int CSCHDVICalibrationTaskBase::WritePASHexCalFactor(int iBoard, int iPASChannel, PASVRanges eRange)
{
	int iPassFail= keTR_PASSED;
	csc::UINT32 ulTableFactor;
	//csc::UINT32 ulHexCalFactorCoarse;
	double dblGainCoarse    = 512.0;    //=0x200
	double dblOffsetCoarse  = 512.0;

	switch(eRange)
	{
		case PAS_VR0:
			ulTableFactor = REG_PAS_CAL_TABLE + (iPASChannel * 0x10);
			ActualHDVICalDataset[iBoard]->GetCalValue(iPASChannel,HDVI_CF_PAS_R1_GC, dblGainCoarse);
			ActualHDVICalDataset[iBoard]->GetCalValue(iPASChannel,HDVI_CF_PAS_R1_OC, dblOffsetCoarse);
			break;
		case PAS_VR1:
			ulTableFactor = REG_PAS_CAL_TABLE + 0x20 + (iPASChannel * 0x10);
			ActualHDVICalDataset[iBoard]->GetCalValue(iPASChannel,HDVI_CF_PAS_R2_GC, dblGainCoarse);
			ActualHDVICalDataset[iBoard]->GetCalValue(iPASChannel,HDVI_CF_PAS_R2_OC, dblOffsetCoarse);
			break;
		default:
			break;
	}

	//ulHexCalFactorCoarse    = (int)dblGainCoarse;   // hex value is saved in file.
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);

	// write the cal values
	WRITE_BOARD (ulTableFactor, (int)dblOffsetCoarse); // offset coarse (set to default value)
	WRITE_BOARD ((ulTableFactor+0x4), 0x200); // offset fine (set to default value)
	WRITE_BOARD ((ulTableFactor+0x8), (int)dblGainCoarse); // gain coarse
	WRITE_BOARD ((ulTableFactor+0xC), 0x200); // gain fine
	waitForHdviReady();

	return iPassFail;
}

/**
  *	Save Calset in flash.
  */
bool CSCHDVICalibrationTaskBase::SaveCalsetInFlash(csc::UINT32 ulCalSetState)
{
	int iPassFail= keTR_PASSED;
	int currentChannel;
	char CalFileName[MaxLen];
	char szBuffer[MaxLen];
	char timestamp[64];
	time_t rawtime;
	struct tm *timeinfo;

	// try to load calibration factors from file
	sprintf(CalFileName,"%s/%s%d%s","/tmp",CALDATAFILENAME,slot(),CALDATAFILEEXT);

	// try to load file
	m_dlog->DLogTestMessage(1, CalFileName);
	if(ActualHDVICalDataset[board()]->LoadData(CalFileName)==false)
	{
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "No Calfile available -> please run general calibration first.");
		return keTR_ABORTED;
	}
	else
	{
		m_dlog->DLogTestMessage(1, "Calfile loaded.");
	}


	m_dlog->DLogTestMessage(1, "Erase Flash Cal memory");
	if(iPassFail == keTR_PASSED)
	{
		iPassFail = EraseFlash(0);
		iPassFail = EraseFlash(1);
	}

	PhxUtils::DmdBus_waitMilliSecDly(slot(), 4000); // 1500 is sutiable for 1 block only..
	m_dlog->DLogTestMessage(1, "Save calibraton into Flash");

	sprintf(szBuffer,"Save Factors for PAS ch0");
	m_dlog->DLogTestMessage(1, szBuffer);
	if(iPassFail == keTR_PASSED)
	{
		iPassFail = EEPROMWritePASHexCalFactor(0, PAS_VR0);
	}
	if(iPassFail == keTR_PASSED)
	{
		iPassFail = EEPROMWritePASHexCalFactor(0, PAS_VR1);
	}

	sprintf(szBuffer,"Save Factors for PAS ch1");
	m_dlog->DLogTestMessage(1, szBuffer);
	if(iPassFail == keTR_PASSED)
	{
		iPassFail = EEPROMWritePASHexCalFactor(1, PAS_VR0);
	}
	if(iPassFail == keTR_PASSED)
	{
		iPassFail = EEPROMWritePASHexCalFactor(1, PAS_VR1);
	}

	sprintf(szBuffer,"Save Factors for ch%d to ch%d",firstChannel(),lastChannel());
	m_dlog->DLogTestMessage(1, szBuffer);

	//for (currentChannel = firstChannel(); currentChannel <= lastChannel(); currentChannel++)
	for (currentChannel = 0; currentChannel <= 71; currentChannel++)
	{
		if(iPassFail == keTR_PASSED)
		{
			iPassFail = WriteFlash(currentChannel);
		}
	}

	// write resistorvalues and calstatus into flash
	FlashWriteResistorValues();
	FlashWritePasDirectValues();
	FlashWriteCalStatusValue(ulCalSetState);

	// dump flash to terminal -> debug purpose
	//DumpFlash(0);
	// get timestamp
	time(&rawtime);
	timeinfo = localtime(&rawtime);
	strftime(timestamp,64,"%Y%m%d_%H%M%S",timeinfo);
	// save calset with new name -> backup purposes
	sprintf(CalFileName,"%s/%s%d_%s%s","/tmp",CALDATAFILENAME,slot(),timestamp,CALDATAFILEEXT);

	if(ActualHDVICalDataset[board()]->SaveData(CalFileName)==true)
	{
		m_dlog->DLogTestMessage(1, "Calfile backup not saved.");
	}
	// reset board
	for (currentChannel = firstChannel(); currentChannel <= lastChannel(); currentChannel++)
	{
		setChannel(currentChannel);	// select 1st available channel
		// reset channel
		inst()->reset(sig(),RESET_SETTINGS);
		inst()->reset(sig(),RESET_CONNECTIONS);
	}

	m_dlog->DLogTestMessage(1, "Finished");

	return iPassFail;
}
/**
  *	Erase Flach block which is used for calibration.
  *	When fail, this function returns
  *
  *	\param	iBoardNumber:	Number of the board must be used.
  *	\param	iblock:	Number of the bloakc which must be erased.
  *
  *	\return	bool pass/fail flag
  */
int CSCHDVICalibrationTaskBase::EraseFlash(int block)
{
	int iPassFail= keTR_PASSED;
	csc::UINT32 ulReadValue;
	int iTimeout;
	int global_slot = slot();

	if((block<0)||(block>1))
	{
		return keTR_FAILED; // only block 0 and 1 are for calibration
	}

	WRITE_BOARD(0x800008, 0x100+(csc::UINT32)block);
	READ(0x800014, ulReadValue);

	iTimeout = 5000;
	while(((ulReadValue & 0x1) != 0x0)&&(iTimeout>0))
	{
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 10); // wait 10ms
		iTimeout--;
		READ(0x800014, ulReadValue);
	}

	if(iTimeout<=0)
	{
		m_dlog->DLogFailMessage(global_slot, 0, 0, getCurrentTaskName(), "HDVI Flash Error");
		return keTR_FAILED;
	}

	// flash is now in command mode.
	WRITE_BOARD(0xA00000, 0x20);  // Block Erase
	WRITE_BOARD(0xA00000, 0xD0);  // confirm erase
	READ(0xA00000, ulReadValue);

	iTimeout = 5000;
	while(((ulReadValue & 0x80) == 0x0)&&(iTimeout>0))
	{
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 10); // wait 10ms
		iTimeout--;
		READ(0xA00000, ulReadValue);
	}

	if((iTimeout<=0) || ((ulReadValue & 0x7F) != 0x00))
	{
		m_dlog->DLogFailMessage(global_slot, 0, 0, getCurrentTaskName(), "HDVI Flash Erase Error");
		iPassFail = keTR_FAILED;
	}

	WRITE_BOARD(0x800008, (csc::UINT32)block);  // Disable Flash command mode

	return iPassFail; // or keTR_PASSED
}

/**
  *	Writes calibration factor for one channel into Flash memory.
  *
  *	\param	iBoardNumber:	Number of the board must be used.
  *	\param	iblock:	Number of the block which must be used.
  *	\param	ichannel:	Number of the channel. which must be used.
  *
  *	\return	bool pass/fail flag
  */
int CSCHDVICalibrationTaskBase::WriteFlash(int iChannel)
{
	int iPassFail= keTR_PASSED;
	int subChannelCounter;

	setChannel(iChannel);	// select 1st available channel

	// reset channel
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);

	// first determine and write DAC cal factor.
	iPassFail = FlashWriteDacCal(iChannel);

	// now determine and write FV calfactors
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteFvHexCalFactor(iChannel,VR0);
	}
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteFvHexCalFactor(iChannel,VR1);
	}
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteFvHexCalFactor(iChannel,VR2);
	}
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteFvHexCalFactor(iChannel,VR3);
	}

	// now determine and write ADC calfactors
	if((iChannel%8)==0)
	{
		for(subChannelCounter=0;subChannelCounter<8;subChannelCounter++)
		{
			if(iPassFail==keTR_PASSED)
			{
				iPassFail = FlashWriteAdcHexCalFactor(iChannel+subChannelCounter,VR0);
			}
			if(iPassFail==keTR_PASSED)
			{
				iPassFail = FlashWriteAdcHexCalFactor(iChannel+subChannelCounter,VR1);
			}
			if(iPassFail==keTR_PASSED)
			{
				iPassFail = FlashWriteAdcHexCalFactor(iChannel+subChannelCounter,VR2);
			}
			if(iPassFail==keTR_PASSED)
			{
				iPassFail = FlashWriteAdcHexCalFactor(iChannel+subChannelCounter,VR3);
			}
		}
	}

	// determine and wrtie FI calfactors.
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteFiHexCalFactor(iChannel,IR0);
	}
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteFiHexCalFactor(iChannel,IR1);
	}
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteFiHexCalFactor(iChannel,IR2);
	}
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteFiHexCalFactor(iChannel,IR3);
	}
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteFiHexCalFactor(iChannel,IR4);
	}
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteFiHexCalFactor(iChannel,IR5);
	}

	// determine and write CMRR calfactors
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteCmrrHexCalFactor(iChannel,IR0);
	}
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteCmrrHexCalFactor(iChannel,IR1);
	}
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteCmrrHexCalFactor(iChannel,IR2);
	}
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteCmrrHexCalFactor(iChannel,IR3);
	}
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteCmrrHexCalFactor(iChannel,IR4);
	}
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteCmrrHexCalFactor(iChannel,IR5);
	}

	// now determine and write FV Clamps calfactors
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteFvClampsHexCalFactor(iChannel,VR0);
	}
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteFvClampsHexCalFactor(iChannel,VR1);
	}
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteFvClampsHexCalFactor(iChannel,VR2);
	}
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteFvClampsHexCalFactor(iChannel,VR3);
	}

	// determine and wrtie FI Clamps calfactors.
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteFiClampsHexCalFactor(iChannel,IR5);
	}

	// determine and write MV calfactors
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteMvHexCalFactor(iChannel,VR0);
	}
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteMvHexCalFactor(iChannel,VR1);
	}
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteMvHexCalFactor(iChannel,VR2);
	}
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteMvHexCalFactor(iChannel,VR3);
	}

	// determine and write MI calfactors.
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteMiHexCalFactor(iChannel,IR0);
	}
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteMiHexCalFactor(iChannel,IR1);
	}
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteMiHexCalFactor(iChannel,IR2);
	}
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteMiHexCalFactor(iChannel,IR3);
	}
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteMiHexCalFactor(iChannel,IR4);
	}
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteMiHexCalFactor(iChannel,IR5);
	}

	// determine and write Jupiter PAS calfactors
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteJupiterPASHexCalFactor(iChannel, PAS_VR0);
	}
	if(iPassFail==keTR_PASSED)
	{
		iPassFail = FlashWriteJupiterPASHexCalFactor(iChannel, PAS_VR1);
	}

	return iPassFail;
}

int CSCHDVICalibrationTaskBase::FlashReadCalStatusValue(signed int& lStatusValue, time_t& rawtime)
{
	int iPassFail= keTR_PASSED;
	csc::UINT32 rtime_low, rtime_high;
	csc::UINT32 status;

	// read in flash (into block 1!)
	iPassFail = ReadFlashFactor(1, 0, 0x0, status);

	// here we also want to read a timestamp into position 0x4 !!!
	iPassFail = ReadFlashFactor(1, 0, 0x4, rtime_low);

	iPassFail = ReadFlashFactor(1, 0, 0x8, rtime_high);

	rawtime = rtime_low & 0xFFFF;
	rawtime |= (rtime_high << 16) & 0xFFFF0000;
	lStatusValue = status;

	return iPassFail;
}

int CSCHDVICalibrationTaskBase::ReadFlashFactor(int iBlock, int iChannel, csc::UINT32 ulHexCalPos, csc::UINT32& ulHexCalVal)
{
	csc::UINT32 ulBaseAddr,ulReadValue;
	int iTimeout;

	if((iBlock<0)||(iBlock>1))
	{
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "HDVI Flash Write Error: Wrong memory block.");
		return keTR_FAILED;
	}

	waitForHdviReady();
	// select right block in flash
	WRITE_BOARD(REG_MEM_BANK_SELECT,(unsigned int)iBlock);

	iTimeout = 5000;
	READ(0x800014, ulReadValue);
	while(((ulReadValue & 0x1) != 0x0)&&(iTimeout>0))
	{
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 5); // wait 10ms
		iTimeout--;
		READ(0x800014, ulReadValue);
	}

	if((iChannel<0)||(iChannel>127)) // 127 is the physical end of the memory block, so not the mas number of channel is used here..
	{
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "HDVI Flash Write Error: Wrong channel number.");
		return keTR_FAILED;
	}

	// calculate right memory position
	ulBaseAddr = 0xA00000 |(iChannel<<10) | ulHexCalPos;	// create address of flash memory position
	waitForHdviReady();

	// and write value.
	READ(ulBaseAddr ,ulHexCalVal);

	return keTR_PASSED;	// done.
}

/**
  *	Dumps the contents of the flash file into a file.
  *
  *	\param	iBoardNumber:	Number of the board must be used.
  *	\param	iblock:		Number of the block which must be used.
  *	\param	szFileName:	file name which is used.
  *
  *	\return	bool pass/fail flag
  */
int CSCHDVICalibrationTaskBase::DumpFlash(int iBlock)
{

	csc::UINT32 ulBaseAddr,ulReadValue,ulHexCalPos;
	int iChannel;

	if((iBlock<0)||(iBlock>1))
	{
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "HDVI Flash Write Error: Wrong memory block.");
		return keTR_FAILED;
	}
	waitForHdviReady();

	// select right block in flash
	WRITE_BOARD(REG_MEM_BANK_SELECT,(unsigned int)iBlock);

	for(iChannel = 0; iChannel < 2; iChannel++)
	{
		// calculate right memory position
		for(ulHexCalPos = 0x0; ulHexCalPos < 0x26C ; ulHexCalPos+=4)
		{
			ulBaseAddr = 0xA00000 |(iChannel<<10) | ulHexCalPos;	// create address of flash memory position
			waitForHdviReady();
			// and write value.
			READ(ulBaseAddr ,ulReadValue);
			printf("Flash Read %d:0x%x:0x%x", iChannel,ulBaseAddr ,ulReadValue);
			waitForHdviReady();
		}
	}

	return keTR_PASSED;
}

/**
  *	Write calfactor to the flash memory
  *
  *	\param	iBlock:		Number of the block which must be used.
  *	\param	iChannel:	Number of the channel which is used
  *	\param	ulHexCalPos:	Position in flash memory
  *	\param	ulHexCalVal:	Value which must be written
  *
  *	\return	bool pass/fail flag
  */
int CSCHDVICalibrationTaskBase::WriteFlashFactor(int iBlock, int iChannel, csc::UINT32 ulHexCalPos, csc::UINT32 ulHexCalVal)
{
	csc::UINT32 ulBaseAddr,ulReadValue;
	int iTimeout;
	char szBuf[MaxLen];

	if((iBlock<0)||(iBlock>1))
	{
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "HDVI Flash Write Error: Wrong memory block.");
		return keTR_FAILED;
	}
	waitForHdviReady();
	// select right block in flash
	WRITE_BOARD(REG_MEM_BANK_SELECT,(unsigned int)iBlock);

	iTimeout = 5000;
	READ(0x800014, ulReadValue);
	while(((ulReadValue & 0x1) != 0x0)&&(iTimeout>0))
	{
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 5); // wait 10ms
		iTimeout--;
		READ(0x800014, ulReadValue);
	}

	if((iChannel<0)||(iChannel>127)) // 127 is the physical end of the memory block, so not the mas number of channel is used here..
	{
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "HDVI Flash Write Error: Wrong channel number.");
		return keTR_FAILED;
	}

	// calculate right memory position
	ulBaseAddr = 0xA00000 |(iChannel<<10) | ulHexCalPos;	// create address of flash memory position
	waitForHdviReady();

	// and write value.
	WRITE_BOARD(ulBaseAddr ,ulHexCalVal);
	// for debug purpose printf("Write: 0x%lx:0x%lx ", ulBaseAddr ,ulHexCalVal);
	iTimeout = 5000;
	READ(0x800014, ulReadValue);
	while(((ulReadValue & 0x1) != 0x0)&&(iTimeout>0))
	{
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);
		iTimeout--;
		READ(0x800014, ulReadValue);
	}

	if(iTimeout<=0)
	{
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "HDVI Flash Write Timeout Error");
		return keTR_FAILED;
	}
	waitForHdviReady();
	// verify if it is arrived by reading the information
	READ(ulBaseAddr ,ulReadValue);
	waitForHdviReady();
	if(ulReadValue!=ulHexCalVal)
	{
		sprintf(szBuf,"Flash Verify error on addr 0x%x, wanted:0x%x read:0x%x (ch %d pos ox%x)", ulBaseAddr ,ulHexCalVal, ulReadValue,iChannel,ulHexCalPos);
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), szBuf);
	}

	return keTR_PASSED;
}

/**
  *	Write Resistor values into the flash memory
  *
  *
  *	\return	bool pass/fail flag
  */
int CSCHDVICalibrationTaskBase::FlashWriteResistorValues(void)
{
	int iPassFail= keTR_PASSED;
	int iResistorCounter;
	csc::UINT32 ulTableFactor;
	double dblResistorValue=0.0;
	double dblCalcResValue;

	for(iResistorCounter = HDVI_CF_RES_64K; iResistorCounter <= HDVI_CF_RES_10E; iResistorCounter++)
	{
		ActualHDVICalDataset[board()]->GetCalValue(0,(HDVICalFactors)(iResistorCounter), dblResistorValue);

		switch(iResistorCounter)
		{
			case HDVI_CF_RES_64K:
				ulTableFactor = 0x100;
				break;
			case HDVI_CF_RES_8K:
				ulTableFactor = 0x108;
				break;
			case HDVI_CF_RES_1K:
				ulTableFactor = 0x110;
				break;
			case HDVI_CF_RES_125E:
				ulTableFactor = 0x118;
				break;
			case HDVI_CF_RES_15E625:
				ulTableFactor = 0x120;
				break;
			case HDVI_CF_RES_10E:
				ulTableFactor = 0x128;
				break;
/*
			case HDVI_CF_RES_10E_B:
				ulTableFactor = 0x130;
				break;
			case HDVI_CF_RES_10E_C:
				ulTableFactor = 0x138;
				break;
			case HDVI_CF_RES_10E_D:
				ulTableFactor = 0x140;
				break;
			case HDVI_CF_RES_10E_E:
				ulTableFactor = 0x148;
				break;
			case HDVI_CF_RES_10E_F:
				ulTableFactor = 0x150;
				break;
			case HDVI_CF_RES_10E_G:
				ulTableFactor = 0x158;
				break;
			case HDVI_CF_RES_10E_H:
				ulTableFactor = 0x160;
				break;
*/
			default:
				return keTR_FAILED;
				break;
		}


		// calculate value we want to write
		// and write in flash (into block 1!)
		iPassFail = WriteFlashFactor(1, 0, ulTableFactor, ((signed int)(dblResistorValue)));	// write resistor value
		// calculate value for 2nd filed (value below zero)
		dblCalcResValue = (dblResistorValue - (signed int)dblResistorValue)*65535;
		iPassFail = WriteFlashFactor(1, 0, ulTableFactor+0x4, ((signed int)(dblCalcResValue)));	// write resistor value lower decimals
	}

	return iPassFail;
}

/**
  *	Write Resistor values into the flash memory
  *
  *
  *	\return	bool pass/fail flag
  */
int CSCHDVICalibrationTaskBase::FlashWritePasDirectValues(void)
{
	int iPassFail= keTR_PASSED;
	int iChannelCounter;
	csc::UINT32 ulTableFactor;
	double dblPasCalGain=0.0, dblPasCalOffset=0.0;

	for(iChannelCounter = 0; iChannelCounter <= 1; iChannelCounter++)
	{
		ActualHDVICalDataset[board()]->GetCalValue(iChannelCounter+2,HDVI_CF_PAS_R1_GC, dblPasCalGain);
		ActualHDVICalDataset[board()]->GetCalValue(iChannelCounter+2,HDVI_CF_PAS_R1_OC, dblPasCalOffset);
		ulTableFactor = 0x200+(iChannelCounter*0x10);
		// and write in flash (into block 1!)
		iPassFail = WriteFlashFactor(1, 0, ulTableFactor, ((signed int)(dblPasCalOffset)));	// write pas Offset value
		iPassFail = WriteFlashFactor(1, 0, ulTableFactor+0x04, ((signed int)(dblPasCalGain)));	// write pas Gain value

		ActualHDVICalDataset[board()]->GetCalValue(iChannelCounter+2,HDVI_CF_PAS_R2_GC, dblPasCalGain);
		ActualHDVICalDataset[board()]->GetCalValue(iChannelCounter+2,HDVI_CF_PAS_R2_OC, dblPasCalOffset);
		// and write in flash (into block 1!)
		iPassFail = WriteFlashFactor(1, 0, ulTableFactor+0x08, ((signed int)(dblPasCalOffset)));	// write pas Offset value
		iPassFail = WriteFlashFactor(1, 0, ulTableFactor+0x0C, ((signed int)(dblPasCalGain)));	// write pas Gain value
	}

	return iPassFail;
}

/**
  *	Write Calibration statusinto the flash memory
  *
  *
  *	\return	bool pass/fail flag
  */

int CSCHDVICalibrationTaskBase::FlashWriteCalStatusValue(signed int lStatusValue)
{
	int iPassFail= keTR_PASSED;
	csc::UINT32 ulTableFactor = 0x0;
	time_t rawtime;
	//struct tm * timeinfo;

	// write in flash (into block 1!)
	iPassFail = WriteFlashFactor(1, 0, ulTableFactor, ((signed int)(lStatusValue)));	// write resistor value

	// here we also want to write a timestamp into position 0x4 !!!
	time(&rawtime);
	//timeinfo = localtime(&rawtime);
	iPassFail = WriteFlashFactor(1, 0, ulTableFactor+0x04, ((signed int)(rawtime&0xFFFF)));	// write lower part of timestamp of this calibration.
	iPassFail = WriteFlashFactor(1, 0, ulTableFactor+0x08, ((signed int)((rawtime & 0xFFFF0000)>>16)));	// write higher part of timestamp of this calibration.
	return iPassFail;
}

/**
  *	Calculate Write DAC calfactor to the flash memory
  *
  *	\param	iChannel:	Number of the channel which is used
  *
  *	\return	bool pass/fail flag
  */
int CSCHDVICalibrationTaskBase::FlashWriteDacCal(int iChannel)
{
	int iPassFail= keTR_PASSED;
	csc::UINT32 ulHexCalFactor;
	double dblDacBit15,dblDacBit14,dblDacBit13,dblDacBit12,dblDacBit11;
	int iDacBit15, iDacBit14, iDacBit13, iDacBit12, iDacBit11;

	if((iChannel < 0)||(iChannel > HDVI_NUM_CHANNELS))
	{
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "HDVI DAC Flash Write Error: Wrong channel number.");
		return keTR_FAILED;
	}

	// get calfactors from database.
	ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_RTDAC_BIT15, dblDacBit15);
	ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_RTDAC_BIT14, dblDacBit14);
	ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_RTDAC_BIT13, dblDacBit13);
	ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_RTDAC_BIT12, dblDacBit12);
	ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_RTDAC_BIT11, dblDacBit11);

	if(dblDacBit15 < 0)
	{
		iDacBit15 = ( ((int)-dblDacBit15) & 0x1F ) | 0x20;
	}
	else
	{
		iDacBit15 = ( ((int)dblDacBit15) & 0x1F );
	}

	if(dblDacBit14 < 0)
	{
		iDacBit14 = ( ((int)-dblDacBit14) & 0xF ) | 0x10;
	}
	else
	{
		iDacBit14 = ( ((int)dblDacBit14) & 0xF );
	}

	if(dblDacBit13 < 0)
	{
		iDacBit13 = ( ((int)-dblDacBit13) & 0x7 ) | 0x8;
	}
	else
	{
		iDacBit13 = ( ((int)dblDacBit13) & 0x7 );
	}

	if(dblDacBit12 < 0)
	{
		iDacBit12 = ( ((int)-dblDacBit12) & 0x3 ) | 0x4;
	}
	else
	{
		iDacBit12 = ( ((int)dblDacBit12) & 0x3 );
	}

	if(dblDacBit11 < 0)
	{
		iDacBit11 = ( ((int)-dblDacBit11) & 0x1 ) | 0x2;
	}
	else
	{
		iDacBit11 = ( ((int)dblDacBit11) & 0x1 );
	}

		// calculate the right hex value including the right bit mask
	ulHexCalFactor = ((iDacBit15 & HDVI_CDAC_D15__MASK | HDVI_CDAC_D15_WE) << HDVI_CDAC_D15__SHIFT)
				|((iDacBit14 & HDVI_CDAC_D14__MASK | HDVI_CDAC_D14_WE) << HDVI_CDAC_D14__SHIFT)
				|((iDacBit13 & HDVI_CDAC_D13__MASK | HDVI_CDAC_D13_WE) << HDVI_CDAC_D13__SHIFT)
				|((iDacBit12 & HDVI_CDAC_D12__MASK | HDVI_CDAC_D12_WE) << HDVI_CDAC_D12__SHIFT)
				|((iDacBit11 & HDVI_CDAC_D11__MASK | HDVI_CDAC_D11_WE) << HDVI_CDAC_D11__SHIFT);

	iPassFail = WriteFlashFactor(0, iChannel, 0x1AC, ((ulHexCalFactor & 0xffff0000)>>16));	// write lower dac cal bits
	iPassFail = WriteFlashFactor(0, iChannel, 0x1A8, (ulHexCalFactor & 0xffff));	// write mid dac cal bits

	iPassFail = WriteFlashFactor(0, iChannel, 0x1A4, 0x910);	// write static dac cal bits
	iPassFail = WriteFlashFactor(0, iChannel, 0x1A0, 0x1040);	// static dac cal bits

	return iPassFail;
}

int CSCHDVICalibrationTaskBase::FlashWriteMvHexCalFactor(int iChannel, JupiterVRanges eVRange)
{
	int iPassFail= keTR_PASSED;
	csc::UINT32 ulTableFactor;
	double dblMvGain=1.0,dblMvOffset=0.0;
	double dblMvDiffGain=1.0,dblMvDiffOffset=0.0;

	if((iChannel < 0)||(iChannel > HDVI_NUM_CHANNELS))
	{
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "HDVI MV Flash Write Error: Wrong channel number.");
		return keTR_FAILED;
	}

	switch(eVRange)
	{
		case VR0:		// Multiplier is set to 1.0 -> calibrated during FVMV in VR2
			ulTableFactor = 0x210;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MV_VR0_G, dblMvGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MV_VR0_O, dblMvOffset);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MV_VR0_DIFF_G, dblMvDiffGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MV_VR0_DIFF_O, dblMvDiffOffset);
			break;
		case VR1:		// Multiplier is set to 2.0 -> calibrated during FVMV in VR1
			ulTableFactor = 0x208;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MV_VR1_G, dblMvGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MV_VR1_O, dblMvOffset);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MV_VR1_DIFF_G, dblMvDiffGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MV_VR1_DIFF_O, dblMvDiffOffset);
			break;
		case VR2:		// Multiplier is set to 4.0 -> now set to default value
			ulTableFactor = 0x200;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MV_VR2_G, dblMvGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MV_VR2_O, dblMvOffset);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MV_VR2_DIFF_G, dblMvDiffGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MV_VR2_DIFF_O, dblMvDiffOffset);

			break;
		case VR3:		// use same value as in VR2.
			ulTableFactor = 0x218;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MV_VR3_G, dblMvGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MV_VR3_O, dblMvOffset);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MV_VR3_DIFF_G, dblMvDiffGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MV_VR3_DIFF_O, dblMvDiffOffset);
			break;
		default:
			break;
	}

	iPassFail = WriteFlashFactor(0, iChannel, ulTableFactor, ((signed int)(dblMvOffset)));	// write offset
	iPassFail = WriteFlashFactor(0, iChannel, ulTableFactor+0x4, ((signed int)(dblMvGain)));	// write gain

		// calfactors for differential MV measurements
	iPassFail = WriteFlashFactor(0, iChannel, ulTableFactor+0x20, ((signed int)(dblMvDiffOffset)));	// write offset
	iPassFail = WriteFlashFactor(0, iChannel, ulTableFactor+0x24, ((signed int)(dblMvDiffGain)));	// write gain

	return iPassFail;
}

int CSCHDVICalibrationTaskBase::FlashWriteAdcHexCalFactor(int iChannel, JupiterVRanges eVRange)
{
	int iPassFail= keTR_PASSED;
	csc::UINT32 ulTableFactor;
	csc::UINT32 ulHexCalFactor;
	double dblMvGain=1.0,dblMvOffset=0.0;
	double dblMvDiagGain=1.0,dblMvDiagOffset=0.0;
	double dblMultiplierFactor = 4.0/10.8;

	if((iChannel < 0)||(iChannel > HDVI_NUM_CHANNELS))
	{
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "HDVI MV Flash Write Error: Wrong channel number.");
		return keTR_FAILED;
	}

	switch(eVRange)
	{
		case VR0:		// VR0
			ulTableFactor = 0x2D8;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_ADC_M8_G, dblMvGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_ADC_M8_O, dblMvOffset);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_DIAG_MUL8_G, dblMvDiagGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_DIAG_MUL8_O, dblMvDiagOffset);
			break;
		case VR1:		// VR1
			ulTableFactor = 0x2D0;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_ADC_M4_G, dblMvGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_ADC_M4_O, dblMvOffset);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_DIAG_MUL4_G, dblMvDiagGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_DIAG_MUL4_O, dblMvDiagOffset);
			break;
		case VR2:		// VR2
			ulTableFactor = 0x2C8;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_ADC_M2_G, dblMvGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_ADC_M2_O, dblMvOffset);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_DIAG_MUL2_G, dblMvDiagGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_DIAG_MUL2_O, dblMvDiagOffset);
			break;
		case VR3:		// VR3
			ulTableFactor = 0x2C0;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_ADC_G, dblMvGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_ADC_O, dblMvOffset);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_DIAG_MUL1_G, dblMvDiagGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_DIAG_MUL1_O, dblMvDiagOffset);
			break;
		default:
			break;
	}

	// calculate mv hex calfactor
	ulHexCalFactor = ulCalculateAdcCalFactor(dblMvGain, dblMvOffset , eVRange);
	// and write in flash.
	iPassFail = WriteFlashFactor(0, iChannel, ulTableFactor, (ulHexCalFactor & 0xffff));	// write offset
	iPassFail = WriteFlashFactor(0, iChannel, ulTableFactor+0x4, ((ulHexCalFactor & 0xffff0000)>>16));	// write gain

	// write in flash for the diagnostics output
	ulHexCalFactor = ulCalculateAdcCalFactor(dblMvDiagGain, dblMvDiagOffset , eVRange);
	iPassFail = WriteFlashFactor(0, iChannel, ulTableFactor+0x20, (ulHexCalFactor & 0xffff));	// write offset
	iPassFail = WriteFlashFactor(0, iChannel, ulTableFactor+0x24, ((ulHexCalFactor & 0xffff0000)>>16));	// write gain

	// write the multiplier factor needed for the DAC correction into 0x2B0.
	// This is the factor used for calculating the correction of the dac.
	if(eVRange == VR0)
	{
		ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_DACCOR_MUL, dblMultiplierFactor);
		iPassFail = WriteFlashFactor(0, iChannel, 0x2B0, int(dblMultiplierFactor));	// write 0x25 = 37dec => div by 4.0 => 9.25) -> multiplier is 9.25
	}

	return iPassFail;
}

int CSCHDVICalibrationTaskBase::FlashWriteMiHexCalFactor(int iChannel, JupiterIRanges eIRange)
{
	int iPassFail= keTR_PASSED;
	csc::UINT32 ulTableFactor;
	csc::UINT32 ulHexCalFactor,ulHexCalFactorHi;
	double dblMiGain=1.0,dblMiOffset=0.0;
	double dblMiGainHi=1.0,dblMiOffsetHi=0.0;

	if((iChannel < 0)||(iChannel > HDVI_NUM_CHANNELS))
	{
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "HDVI FI Flash Write Error: Wrong channel number.");
		return keTR_FAILED;
	}

	switch(eIRange)
	{
		case IR0:
			ulTableFactor = 0x240;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MI_IR0_G, dblMiGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MI_IR0_O, dblMiOffset);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MI_IR0_G_HI, dblMiGainHi);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MI_IR0_O_HI, dblMiOffsetHi);
			break;
		case IR1:
			ulTableFactor = 0x248;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MI_IR1_G, dblMiGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MI_IR1_O, dblMiOffset);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MI_IR1_G_HI, dblMiGainHi);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MI_IR1_O_HI, dblMiOffsetHi);
			break;
		case IR2:
			ulTableFactor = 0x250;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MI_IR2_G, dblMiGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MI_IR2_O, dblMiOffset);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MI_IR2_G_HI, dblMiGainHi);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MI_IR2_O_HI, dblMiOffsetHi);
			break;
		case IR3:
			ulTableFactor = 0x258;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MI_IR3_G, dblMiGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MI_IR3_O, dblMiOffset);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MI_IR3_G_HI, dblMiGainHi);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MI_IR3_O_HI, dblMiOffsetHi);
			break;
		case IR4:
			ulTableFactor = 0x260;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MI_IR4_G, dblMiGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MI_IR4_O, dblMiOffset);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MI_IR4_G_HI, dblMiGainHi);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MI_IR4_O_HI, dblMiOffsetHi);
			break;
		case IR5:		// IR5
			ulTableFactor = 0x268;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MI_IR5_G, dblMiGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MI_IR5_O, dblMiOffset);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MI_IR5_G_HI, dblMiGainHi);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MI_IR5_O_HI, dblMiOffsetHi);
			break;
		default:
			break;
	}

	// calculate mv hex calfactor

	ulHexCalFactor = ulCalculateMiCalFactor(dblMiGain, dblMiOffset , JupiterIHi[eIRange]);
	ulHexCalFactorHi = ulCalculateMiCalFactor(dblMiGainHi, dblMiOffsetHi , JupiterIHi[eIRange]);

	// and write in flash.
	iPassFail = WriteFlashFactor(0, iChannel, ulTableFactor, (ulHexCalFactorHi & 0xffff));	// write offset
	iPassFail = WriteFlashFactor(0, iChannel, ulTableFactor+0x4, ((ulHexCalFactorHi & 0xffff0000)>>16));	// write gain

	// enable after mi segmentation
	iPassFail = WriteFlashFactor(0, iChannel, ulTableFactor+0x40, (ulHexCalFactor & 0xffff));	// write offset
	iPassFail = WriteFlashFactor(0, iChannel, ulTableFactor+0x44, ((ulHexCalFactor & 0xffff0000)>>16));	// write gain

	// write MI temperature correction factor for the gain
	// this temperature factor is set to 0x160 ( = 11dec multiplied by 0x20)
	if(eIRange==IR0)
	{
		ulTableFactor = 0x1E0;
		iPassFail = WriteFlashFactor(0, iChannel, ulTableFactor, 0x160);	// write temperature compensation factor -> 0x58
	}

	return iPassFail;
}

int CSCHDVICalibrationTaskBase::FlashWriteFvHexCalFactor(int iChannel, JupiterVRanges eVRange)
{
	int iPassFail= keTR_PASSED;
	csc::UINT32 ulTableFactor;
	csc::UINT32 ulHexCalFactor;
	double dblFvGain=1.0,dblFvOffset=0.0;

	if((iChannel < 0)||(iChannel > HDVI_NUM_CHANNELS))
	{
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "HDVI MV Flash Write Error: Wrong channel number.");
		return keTR_FAILED;
	}

	switch(eVRange)
	{
		case VR0:		// VR0
			ulTableFactor = 0x00;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FV_VR0_G, dblFvGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FV_VR0_O, dblFvOffset);
			break;
		case VR1:		// VR1
			ulTableFactor = 0x08;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FV_VR1_G, dblFvGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FV_VR1_O, dblFvOffset);
			break;
		case VR2:		// VR2
			ulTableFactor = 0x10;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FV_VR2_G, dblFvGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FV_VR2_O, dblFvOffset);
			break;
		case VR3:		// VR3
			ulTableFactor = 0x18;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FV_VR3_G, dblFvGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FV_VR3_O, dblFvOffset);
			break;
		default:
			break;
	}

	// calculate mv hex calfactor
	ulHexCalFactor = ulCalculateFvCalFactor(ActualHDVICalDataset[board()],iChannel,dblFvGain, dblFvOffset,eVRange);
	// and write in flash.
	iPassFail = WriteFlashFactor(0, iChannel, ulTableFactor, (ulHexCalFactor & 0xffff));	// write offset
	iPassFail = WriteFlashFactor(0, iChannel, ulTableFactor+0x4, ((ulHexCalFactor & 0xffff0000)>>16));	// write gain

	if(eVRange==VR0)
	{
		// write gap offset
		ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_GAPOFFSET, dblFvOffset);
		iPassFail = WriteFlashFactor(0, iChannel, 0x1D0, int(dblFvOffset));	// write offset jump to prevent falling into a gap
	}

	return iPassFail;
}

int CSCHDVICalibrationTaskBase::FlashWriteFiHexCalFactor(int iChannel, JupiterIRanges eIRange)
{
	int iPassFail= keTR_PASSED;
	csc::UINT32 ulTableFactor;
	csc::UINT32 ulHexCalFactor,ulHexCalFactorHi;
	double dblFiGain=1.0,dblFiOffset=0.0;
	double dblFiGainHi=1.0,dblFiOffsetHi=0.0;

	if((iChannel < 0)||(iChannel > HDVI_NUM_CHANNELS))
	{
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "HDVI FI Flash Write Error: Wrong channel number.");
		return keTR_FAILED;
	}

	switch(eIRange)
	{
		case IR0:
			ulTableFactor = 0x40;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FI_IR0_G, dblFiGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FI_IR0_O, dblFiOffset);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FI_IR0_G_HI, dblFiGainHi);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FI_IR0_O_HI, dblFiOffsetHi);
			break;
		case IR1:
			ulTableFactor = 0x48;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FI_IR1_G, dblFiGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FI_IR1_O, dblFiOffset);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FI_IR1_G_HI, dblFiGainHi);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FI_IR1_O_HI, dblFiOffsetHi);
			break;
		case IR2:
			ulTableFactor = 0x50;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FI_IR2_G, dblFiGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FI_IR2_O, dblFiOffset);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FI_IR2_G_HI, dblFiGainHi);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FI_IR2_O_HI, dblFiOffsetHi);
			break;
		case IR3:
			ulTableFactor = 0x58;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FI_IR3_G, dblFiGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FI_IR3_O, dblFiOffset);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FI_IR3_G_HI, dblFiGainHi);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FI_IR3_O_HI, dblFiOffsetHi);
			break;
		case IR4:
			ulTableFactor = 0x60;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FI_IR4_G, dblFiGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FI_IR4_O, dblFiOffset);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FI_IR4_G_HI, dblFiGainHi);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FI_IR4_O_HI, dblFiOffsetHi);
			break;
		case IR5:		// IR5
			ulTableFactor = 0x68;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FI_IR5_G, dblFiGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FI_IR5_O, dblFiOffset);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FI_IR5_G_HI, dblFiGainHi);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_FI_IR5_O_HI, dblFiOffsetHi);
			break;
		default:
			break;
	}

	// calculate mv hex calfactor

	ulHexCalFactor = ulCalculateFiCalFactor(ActualHDVICalDataset[board()],iChannel,dblFiGain, dblFiOffset , JupiterIHi[eIRange]);
	ulHexCalFactorHi = ulCalculateFiCalFactor(ActualHDVICalDataset[board()],iChannel,dblFiGainHi, dblFiOffsetHi, JupiterIHi[eIRange]);

	// and write in flash.
	// write the FI for the low side
	iPassFail = WriteFlashFactor(0, iChannel, ulTableFactor, (ulHexCalFactor & 0xffff));	// write offset
	iPassFail = WriteFlashFactor(0, iChannel, ulTableFactor+0x4, ((ulHexCalFactor & 0xffff0000)>>16));	// write gain

	// write the FI for the high side
	iPassFail = WriteFlashFactor(0, iChannel, ulTableFactor+0x40, (ulHexCalFactorHi & 0xffff));	// write offset
	iPassFail = WriteFlashFactor(0, iChannel, ulTableFactor+0x44, ((ulHexCalFactorHi & 0xffff0000)>>16));	// write gain

	if(eIRange==IR0)
	{
		iPassFail = WriteFlashFactor(0, iChannel, 0x1D4, 0x0);	// write offset jump to prevent falling into a gap
	}

	return iPassFail;
}

int CSCHDVICalibrationTaskBase::FlashWriteCmrrHexCalFactor(int iChannel, JupiterIRanges eIRange)
{
	int iPassFail= keTR_PASSED;
	csc::UINT32 ulTableFactor;
	csc::UINT32 ulHexCalFactor;
	csc::UINT32 ulHexMiCalFactor;
	double dblCmrr=0.0;
	double dblMiOs = 0.0;

	if((iChannel < 0)||(iChannel > HDVI_NUM_CHANNELS))
	{
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "HDVI FI Flash Write Error: Wrong channel number.");
		return keTR_FAILED;
	}

	switch(eIRange)
	{
		case IR0:
			ulTableFactor = 0x180;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_CMRR_IR0, dblCmrr);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MI_OS_IR0_O, dblMiOs);
			break;
		case IR1:
			ulTableFactor = 0x184;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_CMRR_IR1, dblCmrr);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MI_OS_IR1_O, dblMiOs);
			break;
		case IR2:
			ulTableFactor = 0x188;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_CMRR_IR2, dblCmrr);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MI_OS_IR2_O, dblMiOs);
			break;
		case IR3:
			ulTableFactor = 0x18C;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_CMRR_IR3, dblCmrr);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MI_OS_IR3_O, dblMiOs);
			break;
		case IR4:
			ulTableFactor = 0x190;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_CMRR_IR4, dblCmrr);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MI_OS_IR4_O, dblMiOs);
			break;
		case IR5:		// IR5
			ulTableFactor = 0x194;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_CMRR_IR5, dblCmrr);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_MI_OS_IR5_O, dblMiOs);
			break;
		default:
			break;
	}

	ulHexMiCalFactor =  (abs((int)dblMiOs)) & 0xF;
	if (dblMiOs<0.0)
	{
		ulHexMiCalFactor = (ulHexMiCalFactor | 0x30) << 10; // add sign bit and Jupiter WE bit
	}
	else
	{
		ulHexMiCalFactor = (ulHexMiCalFactor | 0x20) << 10; // add Jupiter WE bit only.
	}

	// calculate cmrr hex calfactor
	ulHexCalFactor = (abs((int)dblCmrr)) & 0xF;

	if (dblCmrr<0.0)
	{
		ulHexCalFactor = ulHexCalFactor | 0x30; // add sign bit and Jupiter WE bit
	}
	else
	{
		ulHexCalFactor = ulHexCalFactor | 0x20; // add Jupiter WE bit only.
	}

	ulHexCalFactor = ulHexCalFactor << 4;
	// combine MI and Cmrr
	ulHexCalFactor  = ulHexCalFactor | ulHexMiCalFactor;

	// and write in flash.
	iPassFail = WriteFlashFactor(0, iChannel,ulTableFactor, (ulHexCalFactor & 0xffff));	// write cmrr

	return iPassFail;
}

int CSCHDVICalibrationTaskBase::FlashWriteFiClampsHexCalFactor(int iChannel, JupiterIRanges eIRange)
{
	int iPassFail= keTR_PASSED;
	csc::UINT32 ulTableFactor_source;
	csc::UINT32 ulTableFactor_sink;
	double dblISrcGain=1.0,dblISrcOffset=0.0;
	double dblISnkGain=1.0,dblISnkOffset=0.0;

	if((iChannel < 0)||(iChannel > HDVI_NUM_CHANNELS))
	{
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "HDVI FI Flash Write Error: Wrong channel number.");
		return keTR_FAILED;
	}

	switch(eIRange)
	{
		case IR0:
		case IR1:
		case IR2:
		case IR3:
		case IR4:
			break;
		case IR5:		// IR5
			ulTableFactor_source = 0x1B0;
			ulTableFactor_sink = 0x1B8;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_ICSRC_IR5_G, dblISrcGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_ICSRC_IR5_O, dblISrcOffset);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_ICSNK_IR5_G, dblISnkGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_ICSNK_IR5_O, dblISnkOffset);
			break;
		default:
			break;
	}

	// use default (Planet ATE) calvalues for Iclamps.
	iPassFail = WriteFlashFactor(0, iChannel, ulTableFactor_source, 0xffff);	// write offset
	iPassFail = WriteFlashFactor(0, iChannel, ulTableFactor_source+0x4, 0xffff);	// write gain

	iPassFail = WriteFlashFactor(0, iChannel, ulTableFactor_sink, 0xffff);	// write offset
	iPassFail = WriteFlashFactor(0, iChannel, ulTableFactor_sink+0x4, 0xffff);	// write gain

	return iPassFail; // or keTR_PASSED
}

int CSCHDVICalibrationTaskBase::FlashWriteFvClampsHexCalFactor(int iChannel, JupiterVRanges eVRange)
{
	int iPassFail= keTR_PASSED;
	csc::UINT32 ulTableFactor_hi;
	csc::UINT32 ulTableFactor_lo;
	csc::UINT32 ulHexCalFactor;
	double dblVCHiGain=1.0,dblVCHiOffset=0.0;
	double dblVCLoGain=1.0,dblVCLoOffset=0.0;

	if((iChannel < 0)||(iChannel > HDVI_NUM_CHANNELS))
	{
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "HDVI MV Flash Write Error: Wrong channel number.");
		return keTR_FAILED;
	}

	switch(eVRange)
	{
		case VR0:		// VR0
			ulTableFactor_hi = 0x100;
			ulTableFactor_lo = 0x140;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_VCH_VR0_G, dblVCHiGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_VCH_VR0_O, dblVCHiOffset);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_VCL_VR0_G, dblVCLoGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_VCL_VR0_O, dblVCLoOffset);
			break;
		case VR1:		// VR1
			ulTableFactor_hi = 0x108;
			ulTableFactor_lo = 0x148;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_VCH_VR1_G, dblVCHiGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_VCH_VR1_O, dblVCHiOffset);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_VCL_VR1_G, dblVCLoGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_VCL_VR1_O, dblVCLoOffset);
			break;
		case VR2:		// VR2
			ulTableFactor_hi = 0x110;
			ulTableFactor_lo = 0x150;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_VCH_VR2_G, dblVCHiGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_VCH_VR2_O, dblVCHiOffset);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_VCL_VR2_G, dblVCLoGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_VCL_VR2_O, dblVCLoOffset);
			break;
		case VR3:		// VR3
			ulTableFactor_hi = 0x118;
			ulTableFactor_lo = 0x158;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_VCH_VR3_G, dblVCHiGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_VCH_VR3_O, dblVCHiOffset);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_VCL_VR3_G, dblVCLoGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_VCL_VR3_O, dblVCLoOffset);
			break;
		default:
			break;
	}

	// calculate hex calfactor for vhi clamps
	ulHexCalFactor = ulCalculateFvCalFactor(ActualHDVICalDataset[board()],iChannel,dblVCHiGain, dblVCHiOffset,eVRange);
	// and write in flash.
	iPassFail = WriteFlashFactor(0, iChannel, ulTableFactor_hi, (ulHexCalFactor & 0xffff));	// write offset
	iPassFail = WriteFlashFactor(0, iChannel, ulTableFactor_hi+0x4, ((ulHexCalFactor & 0xffff0000)>>16));	// write gain

	// and to the same for the v low clamps
	ulHexCalFactor = ulCalculateFvCalFactor(ActualHDVICalDataset[board()],iChannel,dblVCLoGain, dblVCLoOffset,eVRange);

	iPassFail = WriteFlashFactor(0, iChannel, ulTableFactor_lo, (ulHexCalFactor & 0xffff));	// write offset
	iPassFail = WriteFlashFactor(0, iChannel, ulTableFactor_lo+0x4, ((ulHexCalFactor & 0xffff0000)>>16));	// write gain

	return iPassFail;
}

int CSCHDVICalibrationTaskBase::FlashWriteJupiterPASHexCalFactor(int iChannel, PASVRanges eRange)
{
	int iPassFail= keTR_PASSED;
	csc::UINT32 ulTableFactor;
	double dblGain=1.0, dblOffset=0.0, dblCalTemperature=0.0; //, dblCalTempCompensationFactor = 4.0;

	if((iChannel < 0)||(iChannel > HDVI_NUM_CHANNELS))
	{
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "HDVI Jupiter PAS Flash Write Error: Wrong channel number.");
		return keTR_FAILED;
	}

	switch(eRange)
	{
		case PAS_VR0:
			ulTableFactor = 0x1C0;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_JUP_PAS_R1_O, dblOffset);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_JUP_PAS_R1_G, dblGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_PAS_CALTEMP_R1, dblCalTemperature);
			break;
		case PAS_VR1:
			ulTableFactor = 0x1C8;
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_JUP_PAS_R2_O, dblOffset);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_JUP_PAS_R2_G, dblGain);
			ActualHDVICalDataset[board()]->GetCalValue(iChannel,HDVI_CF_PAS_CALTEMP_R2, dblCalTemperature);
			break;
		default:
			break;
	}

	// hexvalues are stored in the data set
	iPassFail = WriteFlashFactor(0, iChannel, ulTableFactor	  , (csc::UINT32) dblOffset);  // offset
	iPassFail = WriteFlashFactor(0, iChannel, ulTableFactor + 0x4, (csc::UINT32) dblGain);	// gain

	if(eRange == PAS_VR1)
	{
		ulTableFactor = 0x1D8;
		// write temperature correction in flash
		iPassFail = WriteFlashFactor(0, iChannel, ulTableFactor	  , (csc::UINT32) dblCalTemperature  );  // temperature
		iPassFail = WriteFlashFactor(0, iChannel, ulTableFactor + 0x4, 0x18);	// compensation factor (0x18 = 0.75)
	}

	return iPassFail;
}

int CSCHDVICalibrationTaskBase::EEPROMWritePASHexCalFactor(int iPASChannel, PASVRanges eRange)
{
	double dblGainCoarse	= 1.0;
	double dblOffsetCoarse  = 0.0;
	csc::UINT32 ulGainCoarse 	= 0x0;
	csc::UINT32 ulOffsetCoarse 	= 0x0;
	const csc::UINT32 ulGainFine 		= 0x0200;
	const csc::UINT32 ulOffsetFine 	= 0x0200;

	switch(eRange)
	{
		case PAS_VR0:
			ActualHDVICalDataset[board()]->GetCalValue(iPASChannel,HDVI_CF_PAS_R1_GC, dblGainCoarse);
			ActualHDVICalDataset[board()]->GetCalValue(iPASChannel,HDVI_CF_PAS_R1_OC, dblOffsetCoarse);
			break;
		case PAS_VR1:
			ActualHDVICalDataset[board()]->GetCalValue(iPASChannel,HDVI_CF_PAS_R2_GC, dblGainCoarse);
			ActualHDVICalDataset[board()]->GetCalValue(iPASChannel,HDVI_CF_PAS_R2_OC, dblOffsetCoarse);
			break;
		default:
			return keTR_FAILED;
	}

	ulGainCoarse = ((csc::UINT32)dblGainCoarse) & 0xFFFF;
	ulOffsetCoarse = ((csc::UINT32)dblOffsetCoarse) & 0xFFFF;

	return EEPROMWritePASHexCalFactor(iPASChannel, eRange, ulOffsetCoarse, ulOffsetFine, ulGainCoarse, ulGainFine);
}

int CSCHDVICalibrationTaskBase::EEPROMWritePASHexCalFactor(int iPASChannel, PASVRanges eRange,
												csc::UINT32 offset_course, csc::UINT32 offset_fine,
												csc::UINT32 gain_course, csc::UINT32 gain_fine)
{
	int iPassFail= keTR_PASSED;
	csc::UINT32 ulTableFactor;

	switch(eRange)
	{
		case PAS_VR0:
			ulTableFactor = 0x100 + (iPASChannel * 0x10);
			break;
		case PAS_VR1:
			ulTableFactor = 0x120 + (iPASChannel * 0x10);
			break;
		default:
			break;
	}

	WRITE_BOARD(0x802540 , 0x1);
	waitForHdviReady();

	// write the cal values
	WRITE_BOARD(CSCHDVI_PAS_I2C_Data + ulTableFactor, offset_course);    // offset coarse
	waitForHdviReady();
	WRITE_BOARD(CSCHDVI_PAS_I2C_Data + ulTableFactor + 0x4, offset_fine);// offset fine
	waitForHdviReady();
	WRITE_BOARD(CSCHDVI_PAS_I2C_Data + ulTableFactor + 0x8, gain_course);// gain coarse
	waitForHdviReady();
	WRITE_BOARD(CSCHDVI_PAS_I2C_Data + ulTableFactor + 0xC, gain_fine);  // gain fine
	waitForHdviReady();

	WRITE_BOARD(0x802540 , 0x1);
	waitForHdviReady();

	return iPassFail;
}

void CSCHDVICalibrationTaskBase::startMeasure_Calbus(csc::SignalID sigid)
{
	// make sure the correct channel is selected!
	inst()->select(sigid);

	WRITE(CSCHDVI_VIS_Measurement_Config, 0x4000);             // measure on CALbus
	waitForHdviReady();

	inst()->startMeasure(sigid);
	waitForHdviReady();

	WRITE(CSCHDVI_VIS_Measurement_Config, 0x5000);             // measure on Single ended
	waitForHdviReady();
}

void CSCHDVICalibrationTaskBase::startMeasure_Calbus(csc::SignalID sigid, unsigned int uCpuTrigDelay)
{
	// make sure the correct channel is selected!
	inst()->select(sigid);

	WRITE(CSCHDVI_VIS_Measurement_Config, 0x4000);             // measure on CALbus
	waitForHdviReady();

	inst()->startMeasure(sigid, uCpuTrigDelay);
	waitForHdviReady();

	WRITE(CSCHDVI_VIS_Measurement_Config, 0x5000);             // measure on Single ended
	waitForHdviReady();
}
