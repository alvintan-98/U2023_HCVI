#ifndef __CSCHDVICalUtilities__H__
#define __CSCHDVICalUtilities__H__
/***************************************************************************************
 **	 _    _ _______      _______    _____      _ _ _               _   _
 **	| |  | |  __ \ \    / /_   _|  / ____|    | (_) |             | | (_)
 **	| |__| | |  | \ \  / /  | |   | |     __ _| |_| |__  _ __ __ _| |_ _  ___  _ __
 **	|  __  | |  | |\ \/ /   | |   | |    / _` | | | '_ \| '__/ _` | __| |/ _ \| '_ \
 **	| |  | | |__| | \  /   _| |_  | |___| (_| | | | |_) | | | (_| | |_| | (_) | | | |
 **	|_|  |_|_____/   \/   |_____|  \_____\__,_|_|_|_.__/|_|  \__,_|\__|_|\___/|_| |_|
 **
 **
 **	FILE:		CSCHDVICalUtilities.h
 **	DESCRIPTION:	Declaration of HDVI Calibration Dataset
 **	COPYRIGHTS:	(c)2007 www.salland.com
 **
 ***************************************************************************************/

/* Revision History
 *
 * May 1st 2007, DJS: Created
 *
 * Revision: $Rev: 855 $
 * End revision history */

#include "CSCHDVICalDataset.h"

static const double JupiterVLo[5]={ -1.8 , -3.6 , -7.0, -15.0, -1.0};
static const double JupiterVHi[5]={ 1.8 , 3.6 , 7.0, 17.0, 1.0};
static const double JupiterIHi[6]={ 15.625e-6 , 125.0e-6 , 1.0e-3 , 8.0e-3 ,  128.0e-3 , 256.0e-3};
static const double AdcVLo[4]={ -1.25 , -2.5 , -5.0, -10.0}; // -10 volt cannot be reached because of the limits of the HDVI
static const double AdcVHi[4]={ 1.25 , 2.5 , 5.0, 10.0};

/**
  * 	\brief	Class for holding utilities related to the HDVI calibration
  *
  *	This class holds routines and utilities who are used during calibration
  *	The utilities are used, for example, to do calculations and conversions
  *	of calibration values.
  */
class CSCHDVICalUtilities // class for calibration utilities
{
public:
// Construction/destruction
	CSCHDVICalUtilities()
	{
	   CurrentHDVICalDataset=0;
	}
	~CSCHDVICalUtilities()
	{
	}

	void SetDataset(HDVICalDataset *pHDVICalDataset) { *CurrentHDVICalDataset=*pHDVICalDataset; };
	unsigned int ulCalculateMvCalFactor(double dblGain, double dblOffset, JupiterVRanges eVrange);
	unsigned int ulCalculateAdcCalFactor(double dblGain, double dblOffset, JupiterVRanges eVrange);
	unsigned int ulCalculateFvCalFactor(HDVICalDataset *pHDVICalDataset, int iChannel, double dblGain, double dblOffset, JupiterVRanges eVrange);
	unsigned int ulCalculateFiCalFactor(HDVICalDataset *pHDVICalDataset, int iChannel, double dblGain, double dblOffset, double dblIrange);
	unsigned int ulCalculateMiCalFactor(double dblGain, double dblOffset, double dblIrange);
	unsigned int ulCalculateJupiterPasCalFactor(double dblGain, double dblOffset, double gainLSB = (0.002/255.0), double offsetLSB = (0.2/65535.0));
	double GetDacCalFactor(HDVICalDataset *pHDVICalDataset, int iChannel, HDVIDACCALTYPE FactorType, double SetValue);
	unsigned int ulGetDacOffsetRegValue4Segment(HDVICalDataset *pHDVICalDataset, int Channel, double dblUncorrectedValue,JupiterVRanges eVrange);

private:
	HDVICalDataset *CurrentHDVICalDataset;

	double dac_convert_hex_to_value(HDVICalDataset *pHDVICalDataset, int Channel,int hex_value, HDVIDACCALTYPE FactorType);
	double dac_convert_value_to_cal(HDVICalDataset *pHDVICalDataset, int Channel, double uncorrected_value, HDVIDACCALTYPE FactorType, int section_to_use);
	double get_corrected_dac_value(HDVICalDataset *pHDVICalDataset, int Channel, HDVIDACCALTYPE FactorType, double uncorrected_value);
};


#endif //      __CSCHDVICalUtilities__H__


