/*************************************************************************\
* (c) Copyright 2013, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
// Module:  GX1CalSupport.cpp
//
// Purpose: support functions for GX1 ppmu/level cal
//
// History:
//          20130620   Created.
//
//////////////////////////////////////////////////////////////////////////

#include "GX1_CalSupport.h"
#include "PinSupport.h"
#include "map"
#include "vector"
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"
#include "libdiags/polyFitCal/polyFitCal.h"
#include "core/testerbus/manager/InstrumentTable.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "../common/GX1PpmuTestSupport.h"  //DC specs and global vars
#include <gsl/gsl_multifit.h>
#include <gsl/gsl_fit.h>
//not needed
#include <math.h>

#define ALPHA_CHIP_ENABLE	0
#define	DISPLAY_WARNING		0
#define SS_ENABLE           1

const static int		MINUS_ONE_CHECK_POINT	= 50;

// Temporarily to use the wider gap size, change back it later.  -- CWLEE
#if (0)
const static  double	V_GAP_ALLOWANCE			= 25;
const static  double	I_GAP_ALLOWANCE 		= 50;
#else
const static  double	V_GAP_ALLOWANCE 		= 25;
const static  double	I_GAP_ALLOWANCE 		= 400;
// 200uA FI using 400 LSB gap
#endif

using namespace LTXC;

namespace DCV{

const double FV_LSB             =  112.9e-6;
const double FI_R0_LSB			=  6.25e-9;
const double FI_R1_LSB			=  62.5e-9;
const double FI_R2_LSB			=  1.563e-6;
const double HV_DRVH_LSB        =  112.9e-6;
const double HV_DRVL_LSB        =  112.9e-6;
const double HV_VTT_LSB         =  112.9e-6;
const double HS_DRVH_LSB        =  112.9e-6;
const double HS_DRVL_LSB        =  112.9e-6;
const double HS_VTT_LSB         =  112.9e-6;
const double SS_DRVH_LSB        =  112.9e-6;
const double SS_DRVL_LSB        =  112.9e-6;
const double SS_VTT_LSB         =  112.9e-6;
const double CMPH_LSB           =  112.9e-6;
const double CMPL_LSB           =  112.9e-6;
const double VCLAMP_LSB			=  23.48e-3;

#if (ALPHA_CHIP_ENABLE)
const double FV_LOW_VALUE		= -0.6;
const double FV_HIGH_VALUE		=  5.5;
const double FI_R0_LOW_VALUE	= -204.8e-6;
const double FI_R0_HIGH_VALUE	=  204.8e-6 - FI_R0_LSB;
const double FI_R1_LOW_VALUE	= -2.048e-3;
const double FI_R1_HIGH_VALUE	=  2.048e-3 - FI_R1_LSB;
const double FI_R2_LOW_VALUE	= -25.0e-3;
const double FI_R2_HIGH_VALUE	=  25.0e-3 - FI_R2_LSB;

const double HV_DRVH_LOW_VALUE	= -0.6;
const double HV_DRVH_HIGH_VALUE	=  5.3;
const double HV_DRVL_LOW_VALUE	= -0.6;
const double HV_DRVL_HIGH_VALUE	=  5.3;
const double HV_VTT_LOW_VALUE	= -0.6;
const double HV_VTT_HIGH_VALUE	=  5.3;

const double HS_DRVH_LOW_VALUE	=  0.0;
const double HS_DRVH_HIGH_VALUE	=  3.0;
const double HS_DRVL_LOW_VALUE	=  0.0;
const double HS_DRVL_HIGH_VALUE	=  3.0;
const double HS_VTT_LOW_VALUE	=  0.0;
const double HS_VTT_HIGH_VALUE	=  3.0;

const double SS_DRVH_LOW_VALUE	=  0.0;
const double SS_DRVH_HIGH_VALUE	=  2.6;
const double SS_DRVL_LOW_VALUE	=  0.0;
const double SS_DRVL_HIGH_VALUE	=  2.6;
const double SS_VTT_LOW_VALUE	=  0.0;
const double SS_VTT_HIGH_VALUE	=  2.6;

const double CMPH_LOW_VALUE		= -0.4;
const double CMPH_HIGH_VALUE	=  5.5;
const double CMPL_LOW_VALUE		= -0.4;
const double CMPL_HIGH_VALUE	=  5.5;

#else	// BETA chip

const double FV_LOW_VALUE		= -1.0;
const double FV_HIGH_VALUE		=  5.7;
const double FI_R0_LOW_VALUE	= -180.0e-6; // -204.8e-6; Changed to pass Cal on Rev4 chips per howard
const double FI_R0_HIGH_VALUE	=  204.8e-6 - FI_R0_LSB;
const double FI_R1_LOW_VALUE	= -1.8e-3; //-2.048e-3; Changed to pass Cal on Rev4 chips per howard
const double FI_R1_HIGH_VALUE	=  2.048e-3 - FI_R1_LSB;
const double FI_R2_LOW_VALUE	= -25.0e-3;
const double FI_R2_HIGH_VALUE	=  35.0e-3 - FI_R2_LSB;

const double HV_DRVH_LOW_VALUE	= -1.0;
const double HV_DRVH_HIGH_VALUE	=  5.7;
const double HV_DRVL_LOW_VALUE	= -1.0;
const double HV_DRVL_HIGH_VALUE	=  5.7;
const double HV_VTT_LOW_VALUE	= -1.0;
const double HV_VTT_HIGH_VALUE	=  5.7;

const double HS_DRVH_LOW_VALUE	=  0.0;
const double HS_DRVH_HIGH_VALUE	=  3.0;
const double HS_DRVL_LOW_VALUE	=  0.0;
const double HS_DRVL_HIGH_VALUE	=  3.0;
const double HS_VTT_LOW_VALUE	=  0.0;
const double HS_VTT_HIGH_VALUE	=  3.0;

const double SS_DRVH_LOW_VALUE	=  0.0;
const double SS_DRVH_HIGH_VALUE	=  2.6;
const double SS_DRVL_LOW_VALUE	=  0.0;
const double SS_DRVL_HIGH_VALUE	=  2.6;
const double SS_VTT_LOW_VALUE	=  0.0;
const double SS_VTT_HIGH_VALUE	=  2.6;

const double CMPH_LOW_VALUE		= -1.2;
const double CMPH_HIGH_VALUE	=  5.7;
const double CMPL_LOW_VALUE	    = -1.2;
const double CMPL_HIGH_VALUE	=  5.7;

#endif


typedef std::vector<LTXC::PHX_GX1::GX1BoardCalData *> CalDataList;

static void
DatalogErrorMessage(int ret, int test_id, int slot, int chan, char *str)
{
	switch (ret)
	{
		case 1:
			GenericDlog::DLogFailMessage(slot, chan, test_id + chan * 2,
									"Gap existing between cal segment", str);
			break;
		case 2:
			GenericDlog::DLogFailMessage(slot, chan, test_id + chan * 2,
									"No source can cover low force point", str);
			break;
		case 3:
			GenericDlog::DLogFailMessage(slot, chan, test_id + chan * 2,
									"No source can cover high force point", str);
			break;
		case -1:
		default:
			GenericDlog::DLogFailMessage(slot, chan, test_id + chan * 2,
									"Missing a test point for the cal segment", str);
			break;
 	}
}


//***************************************************************
// The special processings for GX1 Clamp voltage gain and offset
//***************************************************************
static int CalculateVClampGainAndOffset(
	const std::vector<double> &expect1D,
	const std::vector<double> &meas1D,
	std::vector<double> &calfactors) // [1] = gain, [0] = offset
{
    int 	numPts		= meas1D.size();//number of data points
	double	calc_offset;
	double	calc_gain;

	if (numPts > 2)
	{
		const double *y		= &expect1D[0];
		const double *x 	= &meas1D[0];
		double	cov00;
		double	cov01;
		double	cov11;
		double	sumsq;

		gsl_fit_linear(x, 1, y, 1, numPts, &calc_offset, &calc_gain,
							&cov00, &cov01, &cov11, &sumsq);

		// for (int n = 0; n < numPts; n++)
		// {
		// 		printf("CWLEE X[%d]=%f Y[%d]=%f\n", n, *(x + n), n, *(y + n));
		// }
		// printf("CWLEE gain=%f offset=%f\n", calc_gain, calc_offset);

	}
	else
	{
   		const int numCoef = 2;
   		int ii = 0, xx = 0;
   		double expect1, expect2;
   		double x[2], y[2];
   		double meas1, meas2;
   		const int numPts = meas1D.size();//number of data points

	  	 if (numPts < numCoef) return 1;

 	 	 calfactors.clear();
	  	 for (ii = 0; ii < 2; ii++){//loop through samples
	  	    x[ii] = expect1D[ii];
   		    y[ii] = meas1D[ii];
   		}
	//	for (int n = 0; n < numPts; n++)
	//	{
	//		printf("X[%d]=%f Y[%d]=%f\n", n, *(x + n), n, *(y + n));
	//	}

 	 	 calc_gain =  (x[0]-x[1])/ (y[0]-y[1]);  // gain
 	 	 calc_offset = ((y[0] * x[1]) - (y[1] * x[0])) / (y[0] - y[1]);

	}

  	calfactors.push_back(calc_offset);
   	calfactors.push_back(calc_gain);
   
   return 0;
}

//*****************************************************************************************************
//*****************************************************************************************************
// This routine is used to process the data of the measurements of the calibration test points 
// and generate cal factors for the H/W correction usage. It converts 128 data (2 per segment)
// to generate 64 data in cal register data format which contains the information of segemnt
// base measurement and gain.
// 
// Parameter : meas1D - It is an 1-D vector contains 128 measurements from the calibration results
//             calfactors1D - The return 1-D vector of cal factors
//             lsb - the LSB value of the cal target.
//             floor - the low limit of the calibration range.
//             ceiling - the high limit of the calibration range.
// Return value:
//             0 : Pass
//             1 : Gap existing between the segments
//             2.: Fail to locate the segment to cover the lowest voltage/current
//             3 : Fail to locate the segment to cover the higest voltage/current
//            -1 : Either there is no data or odd number of data in the data vector.
//
//         Checking case 2                                  Checking case 3
//         ===============                                  ===============
//
//    |        |        |        |        |          |        |        |        |        |
//    |        |        |        |        |          |        |        |        |        |
//    |        |        |        |        |          |        |        |        |        |
//    |        |        |        |        |          |        |        |        |        |
//    |        |        |        |        |          |        |        |        |        |
//    |        |        |        |        |          |        |        |        |        |
//    |        |        |        |        |          |        |        |        |        |
//    |        |        |        |        |          |        |        |        |        |
//    |        |        |        |        |          |        |    ----|--------|--------|
//    |        |        |        |        |          |        |   /    |        |        |
//    |        |        |        |        |          |   <<----------------------------------Ceiling
//    |        |        |        |        |          |        | /      |        |        |    voltage/
//    |        |        |        |        /          |        |/       |        |        |    current
//    |        |        |        |       /|          |        |        |        |        |
//    |        |        |        |      / |          |       /|        |        |        |
//    |        |        |        |     /  |          |      / |        |        |        |
//    |        |        |        |    /   |          |     /  |        |        |        |
//    |        |        |        |   /    |          |    /   |        |        |        |
//    |        |        |        |  /     |          |   /    |        |        |        |
//    |        |        |        | /      |          |  /     |        |        |        |
//    |        |        |        |/       |          | /      |        |        |        |
//    |        |        |        |        |          |/       |        |        |        |
//    |        |        |       /|        |          |        |        |        |        |
//  <<---------------------------------------floor   |        |        |        |        |
//    |        |        |     /  |        | voltage/ |        |        |        |        |
//    |        |        |    /   |        | current  |        |        |        |        |
//    | ---------------------    |        |          |        |        |        |        |
//    |        |        |        |        |          |        |        |        |        |
//       seg 0    seg 1    seg2     seg3                seg60    seg61    seg62    seg63
//
// The integrity checkings of the cal data.
// (1) The gap checking between segment - If the DAC value of the segment sets to 1024 and the 
//     measurement is not able to reach the measurement of the base measurement of the next
//     segemnt, that means some of the voltage/current can never be corrected, error code
//     should be returned.
//
// (2) Find the first valid segemnt and provide the reasonable gain value.
//     (See the case 2 picture)
//     If the measurements in the meas1D are shown like the case in case 2 picture, the data 
//     seg 0 and seg 1 are completely useless. The data of seg 2 can cover the lowest 
//     voltage/current of the target range well, the seg 2 is no doubt to be the first valid
//     segemnt for calibration process. Since we are not able to the measurement curve is
//     non-linear in seg 2 from the two point measurements, it will introduce quite amount of
//     errors to the gain value if we treat it as regular segment. In order to minimize the
//     error of the , we should use the gain value of seg 3 to be the gain value of seg 2.
//
// (3) Find the last valid segemnt and provide the reasonable gain value.
//     (See the case 3 picture)
//     If the measurements in the meas1D are shown like the case in case 3 picture, the data 
//     seg 62 and seg 63 are completely useless. The data of seg 61 can cover the lowest 
//     voltage/current of the target range well, the seg 61 is no doubt to be the last valid
//     segemnt for calibration process. Since we are not able to the measurement curve is
//     non-linear in seg 61 from the two point measurements, it will introduce quite amount of
//     errors to the gain value if we treat it as regular segment. In order to minimize the
//     error of the , we should use the gain value of seg 60 to be the gain value of seg 61.
//
//*****************************************************************************************************
//*****************************************************************************************************
static unsigned int 
ReadingToDacCount(double reading, double lsb)
{
	unsigned int	data	= 0;
	double			correct	= reading + 1.4;

	if (correct >= 0)
	{
		data = correct / lsb  + 0.5;

        if (data > 0xFFFF) // for overflow, do the best we can.
		{
          data=0xFFFF;  // Set to max
		}
	}
	else
	{
		data = correct / lsb  - 0.5;
	}

	return data;
}

static double
CalculateGain(double m0, double m1, double lsb)
{
	  double gain = (lsb * 1023) / (m1 - m0);

	  // Gain should never be zero. If it happens, it should be casued by noise and set gain to one.
	  if (gain < 0)
	  {
	      gain = 1.0;
	  }
	  return gain;
}

static int CalculateDrvBaseAndGain(std::vector<double> &meas1D,
                         std::vector<int>    &calfactors1D,
                         double              lsb,
						 double              floor,
						 double              ceiling)
{
	 
   int       	data1;
   int       	data2;
   double    	gain;
   double		new_ceiling   = ceiling + 20 * lsb;
   double		new_floor     = floor   - 20 * lsb;
   int       	found_floor   = -1;
   int       	found_ceiling = -1;
   const int 	numPts        = meas1D.size();//number of data points

   // The count of data in the measurement vector should be even number.
   if ((numPts == 0) || (numPts % 2)) return -1;	

   calfactors1D.clear();

   // Check the gap and clean up tiny gap
   for (int n = 0; n < numPts; n+=2)
   {
	  if (n + 2 < numPts)
	  {
		 // We only care those segments between ceiling and floor
		 if ((meas1D[n + 1] <= new_ceiling) && (meas1D[n + 1] >= new_floor))
		 {
         	if ((meas1D[n+1] + V_GAP_ALLOWANCE * lsb) < meas1D[n+2])
		 	{
			 	printf("seg=%d lsb=%e m1=%e m2=%e\n", n/2, lsb, meas1D[n+1], meas1D[n+2]); // CWLEE
			 	return 1;
		 	}
		 	else if (meas1D[n+1] <  (meas1D[n+2] - 0.5 * lsb))
		 	{
		 		meas1D[n+1] = meas1D[n+2] - 0.5 * lsb;
		 	}
		 }
	  }
   }

   // Searching the segment contains 1.0 V, we will use that segemnt as the base to serach the
   // floor segment and ceiling segment
   int		search_start	= 0;

   for (int n = 0; n < numPts; n++)
   {
		if ((meas1D[n] <= 1.0) && (meas1D[n + 1] >= 1.0))
		{
			search_start = n / 2;
			break;
		}
   }

   // Search for the valid segment to cover the lowest boundary of the cal range,
   // and also check whether there is any gap between the segments to cause the 
   // some force values are not correctable.
   for (int n = search_start * 2; n >= 0; n-=2)
   {
	  if (found_floor == -1)
	  {
		 // If the lowest valid segment is found, its gain will use the gain 
		 // of the next lowest valid segemnt.
         if ((meas1D[n+0] != meas1D[n+1]) &&
			 (meas1D[n+0] <= floor) 		&&
			 (meas1D[n+1] >= floor)
			)
		 {
            found_floor = n / 2;
			break;
		 }
		 else
		 {
			if (( meas1D[n + 0] != meas1D[n + 1])						&& 
			    ( meas1D[n + 2] != meas1D[n + 3])						&& 
				((meas1D[n + 2] >= floor) && (meas1D[n + 3] >= floor))	&&
			    ((meas1D[n + 0] <= floor) && (meas1D[n + 1] <= floor))
			   )
			{
            	found_floor = n / 2;
				break;
			}
		 }
	  }
   }

   // There is no qualified segment exist to cover the low voltage/current
   if (found_floor == -1)
   {
	   return 2;
   }

   // Search for the valid segment to cover the highest boundary of the cal range.
   for (int n = (search_start + 1) * 2; n < numPts; n+=2)
   {
	  if (found_ceiling == -1)
	  {
		 // If the highest valid segment is found, its gain will use the gain 
		 // of the next highest valid segemnt.
         if ((meas1D[n + 1] != meas1D[n + 0])	&&
			 (meas1D[n + 0] <= ceiling)			&&
			 (meas1D[n + 1] >= ceiling)
			)
		 {
            found_ceiling = n / 2;
			break;
		 }
		 else
		 {
			if (
				( meas1D[n - 1] != meas1D[n - 2])							&&
				( meas1D[n + 0] != meas1D[n + 1])							&&
				((meas1D[n + 0] >= ceiling) && (meas1D[n + 1] >= ceiling))	&&
			    ((meas1D[n - 1] <= ceiling) && (meas1D[n - 2] <= ceiling))
			   )
			{
            	found_ceiling = (n - 2) / 2;
				break;
			}
		 }
	  }
   }
   // There is no qualified segment to cover the high voltage/current
   if (found_ceiling == -1)
   {
	   return 3;
   }


   for (int n = 0; n < found_floor * 2; n+=2)
   {
	  data1 = ReadingToDacCount(meas1D[n], lsb);
	  gain	= CalculateGain(meas1D[n], meas1D[n+1], lsb);

	  data2 = gain * 0x0400;	// Gain=1.0  ==> 0x0400; Gain=2-LSB ==> 0x07FF

	  data1 = ((data1 & 0x1FFFF) | (data2 << 17)) & 0x0FFFFFFF;
      calfactors1D.push_back(data1);
   }

	//*************************************************************
	// Special take care the floor segemnt
	//*************************************************************
	unsigned int floor_point = ReadingToDacCount(-1.0, lsb) & 0x01FFFF;

	if (floor_point > (1023 - MINUS_ONE_CHECK_POINT))
	{
		// Using the gain of the segment next to floor segment to be the gain of floor segment.
		gain = CalculateGain(meas1D[(found_floor + 1) * 2], meas1D[(found_floor + 1) * 2 + 1], lsb);
		double new_p0 = meas1D[found_floor * 2 + 1] - ((lsb * 1023) / gain);
		data1 = ReadingToDacCount(new_p0, lsb);
	}
	else if (floor_point > MINUS_ONE_CHECK_POINT)
	{
		// Using -1.0V as the p0 to recalculate the gain of the segment
		gain = CalculateGain(-1.0, meas1D[(found_floor + 1) * 2 + 1], lsb);
		double new_p0 = meas1D[found_floor * 2 + 1] - ((lsb * 1023) / gain);
		data1 = ReadingToDacCount(new_p0, lsb);
	}
	else
	{
		gain = CalculateGain(meas1D[found_floor * 2], meas1D[found_floor * 2 + 1], lsb);
		data1 = ReadingToDacCount(meas1D[found_floor * 2], lsb);
	}
	data2 = gain * 0x400;
    data1 = ((data1 & 0x1FFFF) | (data2 << 17)) & 0x0FFFFFFF;
    calfactors1D.push_back(data1);

    for (int n = (found_floor + 1) * 2; n <= found_ceiling * 2; n+=2)
    {
        data1 = ReadingToDacCount(meas1D[n], lsb);
        gain  = CalculateGain(meas1D[n], meas1D[n+1], lsb);

        data2 = gain * 0x0400;	// Gain=1.0  ==> 0x0400; Gain=2-LSB ==> 0x07FF

        data1 = ((data1 & 0x1FFFF) | (data2 << 17)) & 0x0FFFFFFF;
        calfactors1D.push_back(data1);
    }

    // Take care the segment (found_ceiling + 1)
    // Set gain = 0;
    {
        data1 = ReadingToDacCount(meas1D[(found_ceiling + 1)*2], lsb);
        data2 = 0 * 0x0400;	// Gain=1.0  ==> 0x0400; Gain=2-LSB ==> 0x07FF

        data1 = ((data1 & 0x1FFFF) | (data2 << 17)) & 0x0FFFFFFF;
        calfactors1D.push_back(data1);
    }

	// Fill with gain = 0 and offset = 0xFFFFFF
    for (int n = (found_ceiling + 2) * 2; n < numPts; n+=2)
    {
	  data1 = 0x0FFFF;
      calfactors1D.push_back(data1);
    }

   return 0;
}

static int CalculateVBaseAndGain(std::vector<double> &meas1D,
                         std::vector<int>    &calfactors1D,
                         double              lsb,
						 double              floor,
						 double              ceiling)
{
	 
   int       	data1;
   int       	data2;
   double    	gain;
   double		new_ceiling   = ceiling + 20 * lsb;
   double		new_floor     = floor   - 20 * lsb;
   int       	found_floor   = -1;
   int       	found_ceiling = -1;
   const int 	numPts        = meas1D.size();//number of data points

   // The count of data in the measurement vector should be even number.
   if ((numPts == 0) || (numPts % 2)) return -1;	

   calfactors1D.clear();

   // Check the gap and clean up tiny gap
   for (int n = 0; n < numPts; n+=2)
   {
	  if (n + 2 < numPts)
	  {
		 // We only care those segments between ceiling and floor
		 if ((meas1D[n + 1] <= new_ceiling) && (meas1D[n + 1] >= new_floor))
		 {
         	if ((meas1D[n+1] + V_GAP_ALLOWANCE * lsb) < meas1D[n+2])
		 	{
			 	printf("seg=%d lsb=%e m1=%e m2=%e\n", n/2, lsb, meas1D[n+1], meas1D[n+2]); // CWLEE
			 	return 1;
		 	}
		 	else if (meas1D[n+1] <  (meas1D[n+2] - 0.5 * lsb))
		 	{
		 		meas1D[n+1] = meas1D[n+2] - 0.5 * lsb;
		 	}
		 }
	  }
   }

   // Searching the segment contains 1.0 V, we will use that segemnt as the base to serach the
   // floor segment and ceiling segment
   int		search_start	= 0;

   for (int n = 0; n < numPts; n++)
   {
		if ((meas1D[n] <= 1.0) && (meas1D[n + 1] >= 1.0))
		{
			search_start = n / 2;
			break;
		}
   }

   // Search for the valid segment to cover the lowest boundary of the cal range,
   // and also check whether there is any gap between the segments to cause the 
   // some force values are not correctable.
   for (int n = search_start * 2; n >= 0; n-=2)
   {
	  if (found_floor == -1)
	  {
		 // If the lowest valid segment is found, its gain will use the gain 
		 // of the next lowest valid segemnt.
         if ((meas1D[n+0] != meas1D[n+1]) &&
			 (meas1D[n+0] <= floor) 		&&
			 (meas1D[n+1] >= floor)
			)
		 {
            found_floor = n / 2;
			break;
		 }
		 else
		 {
			if (( meas1D[n + 0] != meas1D[n + 1])						&& 
			    ( meas1D[n + 2] != meas1D[n + 3])						&& 
				((meas1D[n + 2] >= floor) && (meas1D[n + 3] >= floor))	&&
			    ((meas1D[n + 0] <= floor) && (meas1D[n + 1] <= floor))
			   )
			{
            	found_floor = n / 2;
				break;
			}
		 }
	  }
   }

   // There is no qualified segment exist to cover the low voltage/current
   if (found_floor == -1)
   {
	   return 2;
   }

   // Search for the valid segment to cover the highest boundary of the cal range.
   for (int n = (search_start + 1) * 2; n < numPts; n+=2)
   {
	  if (found_ceiling == -1)
	  {
		 // If the highest valid segment is found, its gain will use the gain 
		 // of the next highest valid segemnt.
         if ((meas1D[n + 1] != meas1D[n + 0])	&&
			 (meas1D[n + 0] <= ceiling)			&&
			 (meas1D[n + 1] >= ceiling)
			)
		 {
            found_ceiling = n / 2;
			break;
		 }
		 else
		 {
			if (
				( meas1D[n - 1] != meas1D[n - 2])							&&
				( meas1D[n + 0] != meas1D[n + 1])							&&
				((meas1D[n + 0] >= ceiling) && (meas1D[n + 1] >= ceiling))	&&
			    ((meas1D[n - 1] <= ceiling) && (meas1D[n - 2] <= ceiling))
			   )
			{
            	found_ceiling = (n - 2) / 2;
				break;
			}
		 }
	  }
   }
   // There is no qualified segment to cover the high voltage/current
   if (found_ceiling == -1)
   {
	   return 3;
   }


   for (int n = 0; n < found_floor * 2; n+=2)
   {
	  data1 = ReadingToDacCount(meas1D[n], lsb);
	  gain	= CalculateGain(meas1D[n], meas1D[n+1], lsb);

	  data2 = gain * 0x0400;	// Gain=1.0  ==> 0x0400; Gain=2-LSB ==> 0x07FF

	  data1 = ((data1 & 0x1FFFF) | (data2 << 17)) & 0x0FFFFFFF;
      calfactors1D.push_back(data1);
   }

	//*************************************************************
	// Special take care the floor segemnt
	//*************************************************************
	unsigned int floor_point = ReadingToDacCount(-1.0, lsb) & 0x01FFFF;

	if (floor_point > (1023 - MINUS_ONE_CHECK_POINT))
	{
		// Using the gain of the segment next to floor segment to be the gain of floor segment.
		gain = CalculateGain(meas1D[(found_floor + 1) * 2], meas1D[(found_floor + 1) * 2 + 1], lsb);
		double new_p0 = meas1D[found_floor * 2 + 1] - ((lsb * 1023) / gain);
		data1 = ReadingToDacCount(new_p0, lsb);
	}
	else if (floor_point > MINUS_ONE_CHECK_POINT)
	{
		// Using -1.0V as the p0 to recalculate the gain of the segment
		gain = CalculateGain(-1.0, meas1D[(found_floor + 1) * 2 + 1], lsb);
		double new_p0 = meas1D[found_floor * 2 + 1] - ((lsb * 1023) / gain);
		data1 = ReadingToDacCount(new_p0, lsb);
	}
	else
	{
		gain = CalculateGain(meas1D[found_floor * 2], meas1D[found_floor * 2 + 1], lsb);
		data1 = ReadingToDacCount(meas1D[found_floor * 2], lsb);
	}
	data2 = gain * 0x400;
    data1 = ((data1 & 0x1FFFF) | (data2 << 17)) & 0x0FFFFFFF;
    calfactors1D.push_back(data1);

	
	// There is no special caring for ceiling segment
    for (int n = (found_floor + 1) * 2; n < numPts; n+=2)
    {
	  data1 = ReadingToDacCount(meas1D[n], lsb);
	  gain	= CalculateGain(meas1D[n], meas1D[n+1], lsb);

	  data2 = gain * 0x0400;	// Gain=1.0  ==> 0x0400; Gain=2-LSB ==> 0x07FF

	  data1 = ((data1 & 0x1FFFF) | (data2 << 17)) & 0x0FFFFFFF;
      calfactors1D.push_back(data1);
    }

   return 0;
}


static int CalculateIBaseAndGain(std::vector<double> &meas1D,
                         std::vector<int>    &calfactors1D,
                         double              lsb,
						 double              floor,
						 double              ceiling)
{
	 
   int       	data1;
   int       	data2;
   int 			floor_gain;
   int			ceiling_gain;

   double		floor_range;
   double		floor_base;
   double		ceiling_range;
   double		ceiling_base;
   double    	gain;
   double		new_ceiling   = ceiling + 20 * lsb;
   double		new_floor     = floor   - 20 * lsb;
   double		top;
   int			floor_start	  = 0;
   int       	found_floor   = -1;
   int       	found_ceiling = -1;
   const int 	numPts        = meas1D.size();//number of data points

   // printf("CWLEE V=%f I=%f\n", V_GAP_ALLOWANCE, I_GAP_ALLOWANCE);

   // The count of data in the measurement vector should be even number.
   if ((numPts == 0) || (numPts % 2)) return -1;	

   calfactors1D.clear();

   bool	negative = true;

   for (int n = 0; n < numPts; n+=2)
   {
	   // Search the turning point of the segment
	   if (negative == true)
	   {
			if (meas1D[n] >= 0.0)
			{
				floor_start = n / 2;
				negative = false;
			}
	   }

      // Check gap existance between the segments
	  if (n + 2 < numPts)
	  {
		  double	gap_size = 0;

		 // Provide allowance -- CWLEE
		 if ((meas1D[n + 1] <= new_ceiling) && (meas1D[n + 1] >= new_floor))
		 {
			if ((meas1D[n] < 0.0) && (meas1D[n+2] > 0.0))
			{
				gap_size = I_GAP_ALLOWANCE * 3;
			}
			else
			{
				gap_size = I_GAP_ALLOWANCE;
			}
         	if ((meas1D[n+1] + gap_size * lsb) < meas1D[n+2])
		 	{
			 	printf("seg=%d lsb=%e (current_seg point 1)=%e (next_seg point 0)=%e\n", n / 2, lsb, meas1D[n+1], meas1D[n+2]); // CWLEE
			 	return 1;
		 	}
		 	else if (meas1D[n+1] <  (meas1D[n+2] - 0.5 * lsb))
		 	{
		 		meas1D[n+1] = meas1D[n+2] - 0.5 * lsb;
		 	}
		 }
	  }
   }

	if (floor == FI_R2_LOW_VALUE)
	{
		top = 51.2164e-3;
	}
	else if (floor == FI_R1_LOW_VALUE)
	{
		top = 2.048e-3;
	}
	else
	{
		top = 204.8e-6;
	}
		
   // Search for the valid segment to cover the lowest boundary of the cal range,
   // and also check whether there is any gap between the segments to cause the 
   // some force values are not correctable.
   for (int n = floor_start * 2; n >= 0; n-=2)
   {
	  if (found_floor == -1)
	  {
		 // If the lowest valid segment is found, its gain will use the gain 
		 // of the next lowest valid segemnt.
         if ((meas1D[n+0] != meas1D[n+1])	&&
			 (meas1D[n+0] <= floor)       &&
			 (meas1D[n+1] >= floor)
			 )
		 {
			floor_range = meas1D[n+4] - meas1D[n+2];
			floor_base  = meas1D[n+0];

	   	    double gain = (lsb * 1023) / (meas1D[n+3] - meas1D[n+2]);

	  		// Gain should never be zero. If it happens, it should be casued by noise and set gain to one.
	  		if (gain < 0)
	  		{
	      		gain = 1.0;
	  		}
	  		floor_gain = gain * 0x0400;	// Gain=1.0  ==> 0x0400; Gain=2-LSB ==> 0x07FF

            found_floor = n / 2;
			break;
		 }
		 else
		 {
			if ( (meas1D[n + 0] != meas1D[n + 1]) &&
				 (meas1D[n + 2] != meas1D[n + 3]) &&
				((meas1D[n + 2] >= floor) && (meas1D[n + 3] >= floor)) &&
			    ((meas1D[n + 0] <= floor) && (meas1D[n + 1] <= floor))
				)
			{
			floor_range = meas1D[n+4] - meas1D[n+2];
			floor_base = meas1D[n];

	   	    double gain = (lsb * 1023) / (meas1D[n+3] - meas1D[n+2]);

		  		// Gain should never be zero. If it happens, it should be casued by noise and set gain to one.
	  			if (gain < 0)
	  			{
	   	   			gain = 1.0;
	  			}
	  			floor_gain = gain * 0x0400;	// Gain=1.0  ==> 0x0400; Gain=2-LSB ==> 0x07FF

            	found_floor = (n - 2)/ 2;
				break;
			}
		 }
	  }
   }

   // There is no qualified segment exist to cover the low voltage/current
   if (found_floor == -1)
   {
	   return 2;
   }

   // Search for the valid segment to cover the highest boundary of the cal range.
   for (int n = (floor_start + 1) * 2; n < numPts; n+=2)
   {
	  if (found_ceiling == -1)
	  {
		 // If the highest valid segment is found, its gain will use the gain 
		 // of the next highest valid segemnt.
         if ((meas1D[n + 1] != meas1D[n + 0]) &&
			 (meas1D[n + 0] <= ceiling)  &&
			 (meas1D[n + 1] >= ceiling)
			)
		 {
			ceiling_range = meas1D[n+0] - meas1D[n-2];
			ceiling_base  = meas1D[n+0];

	   	    double gain = (lsb * 1023) / (meas1D[n-1] - meas1D[n-2]);

	  		if (gain < 0)
	  		{
	      		gain = 1.0;
	  		}
	  		ceiling_gain = gain * 0x0400;	// Gain=1.0  ==> 0x0400; Gain=2-LSB ==> 0x07FF

            found_ceiling = n / 2;
			break;
		 }
		 else
		 {
			if ( (meas1D[n + 0] != meas1D[n + 1]) &&
				 (meas1D[n - 1] != meas1D[n - 2]) &&
				((meas1D[n + 0] >= ceiling) && (meas1D[n + 1] >= ceiling)) &&
			    ((meas1D[n - 1] <= ceiling) && (meas1D[n - 2] <= ceiling))
			   )
			{
				ceiling_range = meas1D[n+0] - meas1D[n-2];
				ceiling_base  = meas1D[n];

		   	    double gain = (lsb * 1023) / (meas1D[n-1] - meas1D[n-2]);

		  		// Gain should never be zero. If it happens, it should be casued by noise and set gain to one.
		  		if (gain < 0)
		  		{
		      		gain = 1.0;
		  		}
		  		ceiling_gain = gain * 0x0400;	// Gain=1.0  ==> 0x0400; Gain=2-LSB ==> 0x07FF

            	found_ceiling = n / 2;
				break;
			}
		 }
	  }
   }
   // There is no qualified segment to cover the high voltage/current
   if (found_ceiling == -1)
   {
	   return 3;
   }

   for (int n = 0; n < found_floor * 2; n+=2)
   {
		double correct = floor_base - floor_range * (found_floor - (n/2));

		// Give more head room for top
		if (correct < (top * -1.2)) correct = top * -1.2;
		correct = correct + (32768 * lsb);

      	data1 = correct / lsb - 1;
		data2 = floor_gain;

	    data1 = ((data1 & 0x1FFFF) | (data2 << 17)) & 0x0FFFFFFF;
        calfactors1D.push_back(data1);
   }

   for (int n = found_floor * 2; n < found_ceiling * 2 + 1; n +=2)
   {
	  double correct= meas1D[n] + (32768 * lsb);
      data1 = correct / lsb;
      if (correct >= 0)
      {
          if (data1 > 0xFFFF) // for overflow, do the best we can.
		  {
            data1=0xFFFF;  // Set to max
		  }
      }

	  gain = (lsb * 1023) / (meas1D[n+1] - meas1D[n]);

	  // Gain should never be zero. If it happens, it should be casued by noise and set gain to one.
	  if (gain < 0)
	  {
	      gain = 1.0;
	  }
	  data2 = gain * 0x0400;	// Gain=1.0  ==> 0x0400; Gain=2-LSB ==> 0x07FF
	  if (n == found_floor * 2)
	  {
		  data2 = floor_gain;
	  }
	  else if (n == found_ceiling * 2)
	  {
		  data2 = ceiling_gain;
	  }

	  data1 = ((data1 & 0x1FFFF) | (data2 << 17)) & 0x0FFFFFFF;
      calfactors1D.push_back(data1);
   }

   int m = 1;
   for (int n = (found_ceiling + 1) * 2; n < numPts; n+=2)
   {
		double correct = ceiling_base + ceiling_range * m;
		if (correct > top) correct = top;
		correct = correct + (32768 * lsb);

      	data1 = correct / lsb - 1;

      if (correct >= 0)
        {
          if (data1 > 0xFFFF) // for overflow, do the best we can.
            data1=0xFFFF;  // Set to max
        }

		data2 = ceiling_gain;

	    data1 = ((data1 & 0x1FFFF) | (data2 << 17)) & 0x0FFFFFFF;
        calfactors1D.push_back(data1);
		m++;
   }

   return 0;
}

//***********************************************************************************************
//
//***********************************************************************************************
static int CalculateCmpBaseAndGain(std::vector<double> &meas1D,
							std::vector<double> &expect1D,
                         	std::vector<int>    &calfactors1D,
                         	double              lsb,
						 	double              floor,
						 	double              ceiling)
{
	 
   int       	data1;
   int       	data2;
   int       	data_save;
   double    	gain;
   double		new_ceiling   = ceiling + 20 * lsb;
   double		new_floor     = floor   - 20 * lsb;
   int       	found_floor   = -1;
   int       	found_ceiling = -1;
   const int 	numPts        = meas1D.size();//number of data points
   double		offset;

	offset = expect1D[0];

   // The count of data in the measurement vector should be even number.
   if ((numPts == 0) || (numPts % 2)) return -1;	

   calfactors1D.clear();

   // Check gap existance between the segments
   for (int n = 0; n < numPts; n+=2)
   {
	  if (n + 2 < numPts)
	  {
		 // Provide allowance -- CWLEE
		 if ((meas1D[n + 1] <= new_ceiling) && (meas1D[n + 1] >= new_floor))
		 {
         	if ((meas1D[n+1] + V_GAP_ALLOWANCE * lsb) < meas1D[n+2])
		 	{
			 	printf("seg=%d lsb=%e (current_seg point 1)=%e (next_seg point 0)=%e\n", n / 2, lsb, meas1D[n+1], meas1D[n+2]); // CWLEE
			 	return 1;
		 	}
		 	else if (meas1D[n+1] <  (meas1D[n+2] - 0.5 * lsb))
		 	{
		 		meas1D[n+1] = meas1D[n+2] - 0.5 * lsb;
		 	}
		 }
	  }
   }

   // Search for the valid segment to cover the lowest boundary of the cal range,
   // and also check whether there is any gap between the segments to cause the 
   // some force values are not correctable.
   for (int n = 0; n < numPts; n+=2)
   {
	  if (found_floor == -1)
	  {
		 // If the lowest valid segment is found, its gain will use the gain 
		 // of the next lowest valid segemnt.
         if ((meas1D[n+0] != meas1D[n+1])     &&
			 (meas1D[n+0] + offset  <= floor) &&
			 (meas1D[n+1] + offset  >= floor)
			)
		 {
            found_floor = n / 2;
			break;
		 }

		 if (n >=2)
		 {
			if ( (meas1D[n + 0] != meas1D[n + 1]) &&
				 (meas1D[n - 1] != meas1D[n - 2]) &&
				((meas1D[n + 0] + offset >= floor) && (meas1D[n + 1] + offset >= floor)) &&
			    ((meas1D[n - 1] + offset <= floor) && (meas1D[n - 2] + offset <= floor))
			   )
			{
            	found_floor = (n - 2)/ 2;
				break;
			}
		 }
	  }
   }

   // There is no qualified segment exist to cover the low voltage/current
   if (found_floor == -1)
   {
	   return 2;
   }

   // Search for the valid segment to cover the highest boundary of the cal range.
   for (int n = numPts - 1; n > 0; n-=2)
   {
	  if (found_ceiling == -1)
	  {
		 // If the highest valid segment is found, its gain will use the gain 
		 // of the next highest valid segemnt.
         if ((meas1D[n - 1] + offset <= ceiling) && (meas1D[n] + offset >= ceiling))
		 {
            found_ceiling = n / 2;
			break;
		 }
		 if (n >=3)
		 {
			if (((meas1D[n - 0] + offset >= ceiling) && (meas1D[n - 1]  + offset>= ceiling)) &&
			    ((meas1D[n - 2] + offset <= ceiling) && (meas1D[n - 3] + offset <= ceiling)))
			{
            	found_ceiling = n / 2;
				break;
			}
		 }
	  }
   }
   // There is no qualified segment to cover the high voltage/current
   if (found_ceiling == -1)
   {
	   return 3;
   }

   // Convert the base measurement and gain to the HW register format and save it.
   for (int n = 0; n < numPts; n+=2)
   {
	  double gain_save;

	  double correct= meas1D[n] + offset + 1.4;
      if (correct >0)
	  {
      	data1 = correct / lsb  + 0.5;
        if (data1 > 0xFFFF) // for overflow, do the best we can.
		{
#         if (DISPLAY_WARNING)
		  printf("CMP: data=%e ==> %X ==> set to 0xFFFF\n", correct, data1);
#         endif
          data1 = 0xFFFF;  // Set to max
		}
	  }
	  else
	  {
      	data1 = correct / lsb  - 0.5;
	  }

	  gain = (lsb * 1023) / (meas1D[n+1] - meas1D[n]);

	  // Gain should never be zero. If it happens, it should be casued by noise and set gain to one.
	  if (gain < 0)
	  {
	      gain = 1.0;
	  }

	  data2 = gain * 0x0400;	// Gain=1.0  ==> 0x0400; Gain=2-LSB ==> 0x07FF

      if (found_floor == n/2)
	  {
         data_save = data1;
	  }
	  else if (found_ceiling == n/2)
	  {
	     data1 = ((data1 & 0x1FFFF) | ((int)(gain_save * 0x400) << 17)) & 0x0FFFFFFF;
         calfactors1D.push_back(data1);
	  }	 
	  else
	  {
		 // Use the gain of (floor+1) segemnt to be the gain of floor segment
		 if (found_floor == (n/2 - 1))
		 {
	        data_save = ((data_save & 0x1FFFF) | data2 << 17) & 0x0FFFFFFF;
            calfactors1D.push_back(data_save);
		 }
	     data1 = ((data1 & 0x1FFFF) | (data2 << 17)) & 0x0FFFFFFF;
         calfactors1D.push_back(data1);
	  }

	  // Preserve the gain for the current loop
	  gain_save = gain;
   }

   return 0;
}


GX1CalfactorBase::GX1CalfactorBase(){
   slotFlag.assign(MAX_NUM_GX1, false);
   passSlot.assign(MAX_NUM_GX1, true);
}


// Save the cal factors to the cal file for each tested slot
void
GX1CalfactorBase::GX1SaveCalToFile()
{
   int	prev = -1;
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	   int slot = (*it).slot;

       if (prev != slot)
	   {
		   prev = slot;

	       if ((passSlot[slot] == true) && (slotFlag[slot] == true))
	       {
	          Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	          PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo()));
		      caldata.save();
	       }
       }
	}
}
 
//----------------------------------------------------
GX1PpmuMICalfactors::GX1PpmuMICalfactors(int range){
   SetRange(range);
}
GX1PpmuFICalfactors::GX1PpmuFICalfactors(int range){
   SetRange(range);
}

//----------------------------------------------------
//----------------------------------------------------

void 
GX1PpmuMICalfactors::SetRange(int irange){
#  if (FULL_IRANGE_ENABLE)
   range = irange;
#  else
   range = irange - 3;
#  endif
}
void 
GX1PpmuFICalfactors::SetRange(int irange){
#  if (FULL_IRANGE_ENABLE)
   range = irange;
#  else
   range = irange - 1;
#  endif
}
//----------------------------------------------------
//----------------------------------------------------
void
GX1PpmuMVCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_PpmuMV_Cal);
}
void
GX1PpmuFVCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_PpmuFV_Cal);
}
void
GX1PpmuMICalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_PpmuMI_Cal, range);
}
void
GX1PpmuFICalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_PpmuFI_Cal, range);
}
// Voltage Clamp High
void
GX1PpmuCVHCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_PpmuCVH_Cal);
}
// Voltage Clamp Low
void
GX1PpmuCVLCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_PpmuCVL_Cal);
}

// Current Clamp
void
GX1PpmuCICalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_PpmuCI_Cal);
}

// DAC Control
void
GX1LevelDACCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_LevelsDAC_CTL_Cal);
}

// Drive high (HV)
void
GX1LevelHvDVHCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_LevelsDVH_HV_Cal);
}
// Drive high (HS)
void
GX1LevelHsDVHCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_LevelsDVH_HS_Cal);
}
// Drive high (SS)
void
GX1LevelSsDVHCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_LevelsDVH_SS_Cal);
}

// Drive low (HV)
void
GX1LevelHvDVLCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_LevelsDVL_HV_Cal);
}
// Drive low (HS)
void
GX1LevelHsDVLCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_LevelsDVL_HS_Cal);
}
// Drive low (SS)
void
GX1LevelSsDVLCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_LevelsDVL_SS_Cal);
}

// Drive VTT (HV)
void
GX1LevelHvVTTCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_LevelsVTT_HV_Cal);
}
// Drive VTT (HS)
void
GX1LevelHsVTTCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_LevelsVTT_HS_Cal);
}
// Drive VTT (SS)
void
GX1LevelSsVTTCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_LevelsVTT_SS_Cal);
}

// Compare high
void
GX1LevelCMPHCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_LevelsCMPH_Cal);
}
// Compare low
void
GX1LevelCMPLCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_LevelsCMPL_Cal);
}
// Pre-ROUT
void
GX1LevelPREROUTCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_LevelsPREROUT_Cal);
}
// Pre-ROUT (SS)
void
GX1LevelSsPREROUTCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_LevelsPREROUT_SS_Cal);
}

// ROUT
void
GX1LevelDIMPCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_LevelsDIMP_Cal);
}
// ROUT (SS)
void
GX1LevelSsDIMPCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_LevelsDIMP_SS_Cal);
}

// RLOAD
void
GX1LevelRLOADCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_LevelsRLOAD_Cal);
}

// RLOAD (SS)
void
GX1LevelSsRLOADCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_LevelsRLOAD_SS_Cal);
}

// ADC
void
GX1ADCTransferCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_ADCTransfer_Cal);
}
// Cal Resistor
void
GX1ResistorCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_Resistor_Cal);
}
// Vernier Span Cal
void
GX1SpanCalfactors::GX1InitTypeCal(utl_IPinML iPins, GX1_CalSelect type){
   GX1InitCalfactors(iPins, type);
}

void
GX1SpanCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_VernierSpanDh_Cal);
}
#if (0)
void
GX1SpanDlCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_VernierSpanDl_Cal);
}
void
GX1SpanIohCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_VernierSpanIoh_Cal);
}
void
GX1SpanIolCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_VernierSpanIol_Cal);
}
void
GX1SpanSt1aCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_VernierSpanSt1a_Cal);
}
void
GX1SpanSt0aCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_VernierSpanSt0a_Cal);
}
void
GX1SpanSt1bCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_VernierSpanSt1b_Cal);
}
void
GX1SpanSt0bCalfactors::GX1InitCal(utl_IPinML iPins){
   GX1InitCalfactors(iPins, GX1_VernierSpanSt0b_Cal);
}
#endif

//----------------------------------------------------   
//----------------------------------------------------
int
GX1PpmuMVCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<double> coeffs1D;
   CalDataList         caldatas;
   int                 slot;

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
	     if (!DCV::CalculatePolyCoef((*it).expect1D,(*it).meas1D, coeffs1D) ) return 1; // two point calibration

	     //store coefficients to SW cal struct
	     Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	     Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	     PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

		 // if ((*it).chNum < 3)
		 // {
		 //  	printf("CWLEE_2 slot=%d chan=%d a=%e b=%e c=%e d=%e\n", slot,(*it).chNum, coeffs[0], coeffs[1], coeffs[2], coeffs[3]);
		 //  }
	     caldata.ppmu.mv.accessElement()[(*it).chNum].setDArray(coeffs); //write calfactor to SW cal struct per channel

	     if(slotFlag[slot] == false)
		 {
             slotFlag[slot] = true;
   	     }
         caldatas.push_back(&caldata);
      }
	  else
	  {
             passSlot[slot] = false;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->ppmu.mv.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->ppmu.mv.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }
   return 0;
}	

int
GX1PpmuFVCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<int>    coeffs1D;
   CalDataList         caldatas;
   int                 slot;
   int                 chan;
   int				   rval = 0;

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;
	  chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
         bool status = true;
         int ret = CalculateVBaseAndGain((*it).meas1D, coeffs1D, FV_LSB, FV_LOW_VALUE, FV_HIGH_VALUE);
         if (ret != 0)
		 {
			status = false;
            passSlot[slot] = false;
			(*it).isPass = false;
			rval = 1;

			char	message[128];

			if (ret == 2)	// missing floor
			{
				sprintf(message, "Floor=%f Lowest data=%f", FV_LOW_VALUE, ((*it).meas1D)[0]);
			}
			else if (ret == 3) // missing ceiling
			{
				sprintf(message, "Ceiling=%f Highest data=%f", FV_HIGH_VALUE, ((*it).meas1D)[127]);
			}
			else
			{
				*message = '\0';
			}
			DatalogErrorMessage(ret, test_id, slot, chan, message);
		 }

	     //store coefficients to SW cal struct
		 if (status)
		 {
	        Cosmos::ConstArrayOfInt coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	        PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

	        caldata.ppmu.fv.accessElement()[chan].setIArray(coeffs); //write calfactor to SW cal struct per channel

	     	if(slotFlag[slot] == false)
		 	{
             	slotFlag[slot] = true;
		 	}
         	caldatas.push_back(&caldata);
		 }
      }
	  else
	  {
             passSlot[slot] = false;
			 rval = 1;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
	 PHX_GX1::GX1BoardCalData *datap(*itr);
	 int slot(datap->getInstrInfo().getSlotId());

	 // If the process of cal factor calculation has any thing wrong, the entire cal factors of the corresponding board should
	 // be trashed completely.
#	if (0)
	 if ( !passSlot[slot]) {
		 continue; // to next itr
	 }
#	endif

     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->ppmu.fv.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->ppmu.fv.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }
   return rval;
}	

int
GX1PpmuMICalfactors::GX1CalcAndStoreCal(int test_id, int irange)
{
   std::vector<double> coeffs1D;
   CalDataList         caldatas;
   int                 slot;

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
	     if (!DCV::CalculatePolyCoef((*it).expect1D,(*it).meas1D, coeffs1D) ) return 1; // two point calibration

	     //store coefficients to SW cal struct
	     Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	     Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	     PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

	     caldata.ppmu.mi.accessElement()[range][(*it).chNum].setDArray(coeffs); //write calfactor to SW cal struct per channel

	     if(slotFlag[slot] == false)
		 {
             slotFlag[slot] = true;
   	     }
         caldatas.push_back(&caldata);
      }
	  else
	  {
             passSlot[slot] = false;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->ppmu.mi.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->ppmu.mi.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }
   return 0;
}	

int
GX1PpmuFICalfactors::GX1CalcAndStoreCal(int test_id, int irange)
{
   std::vector<int>    coeffs1D;
   CalDataList         caldatas;
   int                 slot;
   int                 chan;
   int                 rval = 0;
   double              u_lim;			 
   double              l_lim;			 
   double              lsb;			 

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;
	  chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
         bool status = true;

		 switch (irange)
		 {
			 case 0:
			 default:
			 	l_lim = FI_R0_LOW_VALUE;
				u_lim = FI_R0_HIGH_VALUE;
				lsb   = FI_R0_LSB;
				break;
			 case 1:
			 	l_lim = FI_R1_LOW_VALUE;
				u_lim = FI_R1_HIGH_VALUE;
				lsb   = FI_R1_LSB;
				break;
			 case 2:
			 	l_lim = FI_R2_LOW_VALUE;
				u_lim = FI_R2_HIGH_VALUE;
				lsb   = FI_R2_LSB;
				break;
		 }

		int ret = CalculateIBaseAndGain((*it).meas1D, coeffs1D, lsb, l_lim, u_lim);

         if (ret != 0)
		 {
			status = false;
            passSlot[slot] = false;
			(*it).isPass = false;
			rval = 1;

			char message[128] = "";

			DatalogErrorMessage(ret, test_id, slot, chan, message);
		 }

	     //store coefficients to SW cal struct
		 if (status)
		 {
	        Cosmos::ConstArrayOfInt coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	        PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

	        caldata.ppmu.fi.accessElement()[range][chan].setIArray(coeffs); //write calfactor to SW cal struct per channel

	     	if(slotFlag[slot] == false)
		 	{
             	slotFlag[slot] = true;
		 	}
         	caldatas.push_back(&caldata);
		 }
      }
	  else
	  {
             passSlot[slot] = false;
			 rval = 1;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
	 PHX_GX1::GX1BoardCalData *datap(*itr);
	 int slot(datap->getInstrInfo().getSlotId());

	 // If the process of cal factor calculation has any thing wrong, the entire cal factors of the corresponding board should
	 // be trashed completely.
#	if (0)
	 if ( !passSlot[slot]) {
		 continue; // to next itr
	 }
#	endif

     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->ppmu.fi.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->ppmu.fi.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }

   return rval;
}	

// CWLEE
static void  clamp_factor_convert(const std::vector<double> &factor, int adj, int &reg_val)
{
	int		temp1;
	int		temp2;

	reg_val = 0;
	temp1 = (((factor[1] - 1.0)/ 0.00098) + 0x400);

	temp2 = (factor[0] / VCLAMP_LSB) - adj;
	if (factor[0] >0) // if positive
		if (temp2>0xffff) // for overflow, do the best we can.
			temp2=0xffff; // Set to max

	reg_val = (temp1 << 17) | (temp2 & 0x1FFFF);

	// printf("CWLEE temp1=%X temp2=%X reg=(temp1 << 17)|temp2=%X\n", temp1, temp2, reg_val);
}

int
GX1LevelDACCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<double>	coeffs1D;
   std::vector<int>		new_coeffs1D;
   int					temp;
   CalDataList			caldatas;
   int					slot;
   int					chan;

   // new_coeffs1D.clear();

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;
	  chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
   		 new_coeffs1D.clear();

		 new_coeffs1D.push_back((*it).meas1D[0]);

	     //store coefficients to SW cal struct
	     Cosmos::ConstArrayOfInt coeffs(&new_coeffs1D[0], new_coeffs1D.size(), false); //take ownership of existing array.
	     Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	     PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

	     caldata.levels.dacctl.accessElement()[chan].setIArray(coeffs); //write calfactor to SW cal struct per channel

	     if(slotFlag[slot] == false)
		 {
             slotFlag[slot] = true;
   	     }
         caldatas.push_back(&caldata);
      }
	  else
	  {
             passSlot[slot] = false;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->ppmu.cvh.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->levels.dacctl.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }
   return 0;



}

int
GX1PpmuCVHCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<double> coeffs1D;
   std::vector<int>    new_coeffs1D;
   int                 temp;
   CalDataList         caldatas;
   int                 slot;
   //int                 chan;	

   // new_coeffs1D.clear();

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;
	  //chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
         coeffs1D.clear();

         // coeffs1D[1] = gain, coeffs1D[0] = offset
		  if (DCV::CalculateVClampGainAndOffset((*it).expect1D, (*it).meas1D, coeffs1D)) return 1;

		 // printf("CWLEE CVH slot=%d  chan=%d gain=%f offset=%f\n", slot, chan, coeffs1D[1], coeffs1D[0]);
   		 new_coeffs1D.clear();

		 clamp_factor_convert(coeffs1D, 0, temp);
		 new_coeffs1D.push_back(temp);
	     //store coefficients to SW cal struct
	     Cosmos::ConstArrayOfInt coeffs(&new_coeffs1D[0], new_coeffs1D.size(), false); //take ownership of existing array.
	     Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	     PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

	     caldata.ppmu.cvh.accessElement()[(*it).chNum].setIArray(coeffs); //write calfactor to SW cal struct per channel

	     if(slotFlag[slot] == false)
		 {
             slotFlag[slot] = true;
   	     }
         caldatas.push_back(&caldata);
      }
	  else
	  {
             passSlot[slot] = false;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->ppmu.cvh.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->ppmu.cvh.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }
   return 0;
}	

int
GX1PpmuCVLCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<double> coeffs1D;
   std::vector<int>    new_coeffs1D;
   int         		   temp;
   CalDataList         caldatas;
   int                 slot;
   //int                 chan;

   // new_coeffs1D.clear();

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;
	  //chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
         coeffs1D.clear();

         // coeffs1D[1] = gain, coeffs1D[0] = offset
		  if (DCV::CalculateVClampGainAndOffset((*it).expect1D, (*it).meas1D, coeffs1D)) return 1;
		  // printf("CWLEE CVL slot=%d  chan=%d gain=%f offset=%f\n", slot, chan, coeffs1D[1], coeffs1D[0]);

         new_coeffs1D.clear();

		 clamp_factor_convert(coeffs1D, 0, temp);
		 new_coeffs1D.push_back(temp);
	     //store coefficients to SW cal struct
	     Cosmos::ConstArrayOfInt coeffs(&new_coeffs1D[0], new_coeffs1D.size(), false); //take ownership of existing array.
	     Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	     PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

	     caldata.ppmu.cvl.accessElement()[(*it).chNum].setIArray(coeffs); //write calfactor to SW cal struct per channel

	     if(slotFlag[slot] == false)
		 {
             slotFlag[slot] = true;
   	     }
         caldatas.push_back(&caldata);
      }
	  else
	  {
             passSlot[slot] = false;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->ppmu.cvh.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->ppmu.cvh.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }
   return 0;
}	

int
GX1PpmuCICalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<int> coeffs1D;
   CalDataList         caldatas;
   int                 slot;
   int                 chan;
   int                 rval = 0;

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;
	  chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
		    coeffs1D = (*it).fixData1D;
	        Cosmos::ConstArrayOfInt coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	        PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

	        caldata.ppmu.ci.accessElement()[chan].setIArray(coeffs); //write calfactor to SW cal struct per channel

	     	if(slotFlag[slot] == false)
		 	{
             	slotFlag[slot] = true;
		 	}
         	caldatas.push_back(&caldata);
      }
	  else
	  {
             passSlot[slot] = false;
			 rval = 1;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
	 PHX_GX1::GX1BoardCalData *datap(*itr);
	 int slot(datap->getInstrInfo().getSlotId());

	 // If the process of cal factor calculation has any thing wrong, the entire cal factors of the corresponding board should
	 // be trashed completely.
#	if (0)
	 if ( !passSlot[slot]) {
		 continue; // to next itr
	 }
#	endif

     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->ppmu.ci.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->ppmu.ci.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }

   return rval;
}	


// Level cal data starts from here
int
GX1LevelHvDVHCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<int> coeffs1D;
   CalDataList         caldatas;
   int                 slot;
   int                 chan;
   int                 rval = 0;

   fslot.clear();
   fchan.clear();

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;
	  chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
         bool status = true;
         int ret = CalculateVBaseAndGain((*it).meas1D, coeffs1D, HV_DRVH_LSB, HV_DRVH_LOW_VALUE, HV_DRVH_HIGH_VALUE);

		 // Ceiling is not covered.
		 if (ret == 3)
		 {
			fslot.push_back(slot);
			fchan.push_back(chan);
		 }

         if (ret != 0)
		 {
			status = false;
            passSlot[slot] = false;
			(*it).isPass = false;
			rval = 1;

			char	message[128];

			if (ret == 2)	// missing floor
			{
				sprintf(message, "Floor=%f Lowest data=%f", HV_DRVH_LOW_VALUE, ((*it).meas1D)[0]);
			}
			else if (ret == 3) // missing ceiling
			{
				sprintf(message, "Ceiling=%f Highest data=%f", HV_DRVH_HIGH_VALUE, ((*it).meas1D)[127]);
			}
			else
			{
				*message = '\0';
			}
			DatalogErrorMessage(ret, test_id, slot, chan, message);
		 }

	     //store coefficients to SW cal struct
		 if (status)
		 {
	        Cosmos::ConstArrayOfInt coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	        PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

	        caldata.levels.dvhhv.accessElement()[chan].setIArray(coeffs); //write calfactor to SW cal struct per channel

	     	if(slotFlag[slot] == false)
		 	{
             	slotFlag[slot] = true;
		 	}
         	caldatas.push_back(&caldata);
		 }
      }
	  else
	  {
             passSlot[slot] = false;
			 rval = 1;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
	 PHX_GX1::GX1BoardCalData *datap(*itr);
	 int slot(datap->getInstrInfo().getSlotId());

	 // If the process of cal factor calculation has any thing wrong, the entire cal factors of the corresponding board should
	 // be trashed completely.
#	if (0)
	 if ( !passSlot[slot]) {
		 continue; // to next itr
	 }
#	endif

     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->levels.dvhhv.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->levels.dvhhv.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }

   return rval;
}	

int
GX1LevelHsDVHCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<int> coeffs1D;
   CalDataList         caldatas;
   int                 slot;
   int                 chan;

   int                 rval = 0;

   fslot.clear();
   fchan.clear();

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;
	  chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
         bool status = true;
         int ret = CalculateDrvBaseAndGain((*it).meas1D, coeffs1D, HS_DRVH_LSB, HS_DRVH_LOW_VALUE, HS_DRVH_HIGH_VALUE);
	
         if (ret != 0)
		 {
			status = false;
            passSlot[slot] = false;
			(*it).isPass = false;
			rval = 1;

			char	message[128];

			if (ret == 2)	// missing floor
			{
				sprintf(message, "Floor=%f Lowest data=%f", HS_DRVH_LOW_VALUE, ((*it).meas1D)[0]);
			}
			else if (ret == 3) // missing ceiling
			{
				sprintf(message, "Ceiling=%f Highest data=%f", HS_DRVH_HIGH_VALUE, ((*it).meas1D)[127]);
			}
			else
			{
				*message = '\0';
			}
			DatalogErrorMessage(ret, test_id, slot, chan, message);

		 }

	     //store coefficients to SW cal struct
		 if (status)
		 {
	        Cosmos::ConstArrayOfInt coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	        PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

	        caldata.levels.dvhhs.accessElement()[chan].setIArray(coeffs); //write calfactor to SW cal struct per channel

	     	if(slotFlag[slot] == false)
		 	{
             	slotFlag[slot] = true;
		 	}
         	caldatas.push_back(&caldata);
		 }
      }
	  else
	  {
             passSlot[slot] = false;
			 rval = 1;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
	 PHX_GX1::GX1BoardCalData *datap(*itr);
	 int slot(datap->getInstrInfo().getSlotId());

	 // If the process of cal factor calculation has any thing wrong, the entire cal factors of the corresponding board should
	 // be trashed completely.
#	if (0)
	 if ( !passSlot[slot]) {
		 continue; // to next itr
	 }
#	endif

     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->levels.dvhhs.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->levels.dvhhs.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }

   return rval;
}	

// range == 1 : software super speed
// range == 0 : DCV super speed
int
GX1LevelSsDVHCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<int> coeffs1D;
   CalDataList         caldatas;
   int                 slot;
   int                 chan;

   int                 rval = 0;

   fslot.clear();
   fchan.clear();

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;
	  chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
         int    ret = 0;
         bool status = true;
         if (range == 1)
            ret = CalculateDrvBaseAndGain((*it).meas1D, coeffs1D, SS_DRVH_LSB, SS_DRVH_LOW_VALUE, SS_DRVH_HIGH_VALUE);
         else
            ret = CalculateDrvBaseAndGain((*it).meas1D, coeffs1D, HS_DRVH_LSB, HS_DRVH_LOW_VALUE, HS_DRVH_HIGH_VALUE);
	
         if (ret != 0)
		 {
			status = false;
            passSlot[slot] = false;
			(*it).isPass = false;
			rval = 1;

			char	message[128];

			if (ret == 2)	// missing floor
			{
                if (range == 1)
			        sprintf(message, "Floor=%f Lowest data=%f", SS_DRVH_LOW_VALUE, ((*it).meas1D)[0]);
                else
				    sprintf(message, "Floor=%f Lowest data=%f", HS_DRVH_LOW_VALUE, ((*it).meas1D)[0]);
			}
			else if (ret == 3) // missing ceiling
			{
                if (range == 1)
				    sprintf(message, "Ceiling=%f Highest data=%f", SS_DRVH_HIGH_VALUE, ((*it).meas1D)[127]);
                else
				    sprintf(message, "Ceiling=%f Highest data=%f", HS_DRVH_HIGH_VALUE, ((*it).meas1D)[127]);
			}
			else
			{
				*message = '\0';
			}
			DatalogErrorMessage(ret, test_id, slot, chan, message);

		 }

	     //store coefficients to SW cal struct
		 if (status)
		 {
	        Cosmos::ConstArrayOfInt coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	        PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

            if (range == 1)
            {
	            caldata.levels.dvhssu.accessElement()[chan].setIArray(coeffs); //write calfactor to SW cal struct per channel
            }
            else
            {
	            caldata.levels.dvhss.accessElement()[chan].setIArray(coeffs); //write calfactor to SW cal struct per channel
            }

	     	if(slotFlag[slot] == false)
		 	{
             	slotFlag[slot] = true;
		 	}
         	caldatas.push_back(&caldata);
		 }
      }
	  else
	  {
             passSlot[slot] = false;
			 rval = 1;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
	 PHX_GX1::GX1BoardCalData *datap(*itr);
	 int slot(datap->getInstrInfo().getSlotId());

	 // If the process of cal factor calculation has any thing wrong, the entire cal factors of the corresponding board should
	 // be trashed completely.
#	if (0)
	 if ( !passSlot[slot]) {
		 continue; // to next itr
	 }
#	endif

     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->levels.dvhss.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->levels.dvhss.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }

   return rval;
}	

int
GX1LevelHvDVLCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<int> coeffs1D;
   CalDataList         caldatas;
   int                 slot;
   int                 chan;
   int                 rval = 0;

   fslot.clear();
   fchan.clear();

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;
	  chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
         bool status = true;
         int ret = CalculateVBaseAndGain((*it).meas1D, coeffs1D, HV_DRVL_LSB, HV_DRVL_LOW_VALUE, HV_DRVL_HIGH_VALUE);

		 // Ceiling is not covered.
		 if (ret == 3)
		 {
			fslot.push_back(slot);
			fchan.push_back(chan);
		 }

         if (ret != 0)
		 {
			status = false;
            passSlot[slot] = false;
			(*it).isPass = false;
			rval = 1;

			char	message[128];

			if (ret == 2)	// missing floor
			{
				sprintf(message, "Floor=%f Lowest data=%f", HV_DRVL_LOW_VALUE, ((*it).meas1D)[0]);
			}
			else if (ret == 3) // missing ceiling
			{
				sprintf(message, "Ceiling=%f Highest data=%f", HV_DRVL_HIGH_VALUE, ((*it).meas1D)[127]);
			}
			else
			{
				*message = '\0';
			}
			DatalogErrorMessage(ret, test_id, slot, chan, message);

		 }

	     //store coefficients to SW cal struct
		 if (status)
		 {
	        Cosmos::ConstArrayOfInt coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	        PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

	        caldata.levels.dvlhv.accessElement()[chan].setIArray(coeffs); //write calfactor to SW cal struct per channel

	     	if(slotFlag[slot] == false)
		 	{
             	slotFlag[slot] = true;
		 	}
         	caldatas.push_back(&caldata);
		 }
      }
	  else
	  {
             passSlot[slot] = false;
			 rval = 1;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
	 PHX_GX1::GX1BoardCalData *datap(*itr);
	 int slot(datap->getInstrInfo().getSlotId());

	 // If the process of cal factor calculation has any thing wrong, the entire cal factors of the corresponding board should
	 // be trashed completely.
#	if (0)
	 if ( !passSlot[slot]) {
		 continue; // to next itr
	 }
#	endif

     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->levels.dvlhv.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->levels.dvlhv.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }

   return rval;
}	

int
GX1LevelHsDVLCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<int> coeffs1D;
   CalDataList         caldatas;
   int                 slot;
   int                 chan;
   int                 rval = 0;

   fslot.clear();
   fchan.clear();

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;
	  chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
         bool status = true;
         int ret = CalculateDrvBaseAndGain((*it).meas1D, coeffs1D, HS_DRVL_LSB, HS_DRVL_LOW_VALUE, HS_DRVL_HIGH_VALUE);
	
         if (ret != 0)
		 {
			status = false;
            passSlot[slot] = false;
			(*it).isPass = false;
			rval = 1;

			char	message[128];

			if (ret == 2)	// missing floor
			{
				sprintf(message, "Floor=%f Lowest data=%f", HS_DRVL_LOW_VALUE, ((*it).meas1D)[0]);
			}
			else if (ret == 3) // missing ceiling
			{
				sprintf(message, "Ceiling=%f Highest data=%f", HS_DRVL_HIGH_VALUE, ((*it).meas1D)[127]);
			}
			else
			{
				*message = '\0';
			}
			DatalogErrorMessage(ret, test_id, slot, chan, message);

		 }

	     //store coefficients to SW cal struct
		 if (status)
		 {
	        Cosmos::ConstArrayOfInt coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	        PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

	        caldata.levels.dvlhs.accessElement()[chan].setIArray(coeffs); //write calfactor to SW cal struct per channel

	     	if(slotFlag[slot] == false)
		 	{
             	slotFlag[slot] = true;
		 	}
         	caldatas.push_back(&caldata);
		 }
      }
	  else
	  {
             passSlot[slot] = false;
			 rval = 1;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
	 PHX_GX1::GX1BoardCalData *datap(*itr);
	 int slot(datap->getInstrInfo().getSlotId());

	 // If the process of cal factor calculation has any thing wrong, the entire cal factors of the corresponding board should
	 // be trashed completely.
#	if (0)
	 if ( !passSlot[slot]) {
		 continue; // to next itr
	 }
#	endif

     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->levels.dvlhs.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->levels.dvlhs.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }

   return rval;
}	

int
GX1LevelSsDVLCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<int> coeffs1D;
   CalDataList         caldatas;
   int                 slot;
   int                 chan;
   int                 rval = 0;

   fslot.clear();
   fchan.clear();

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;
	  chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
         int    ret = 0;
         bool status = true;
         if (range == 1)
            ret = CalculateDrvBaseAndGain((*it).meas1D, coeffs1D, SS_DRVL_LSB, SS_DRVL_LOW_VALUE, SS_DRVL_HIGH_VALUE);
         else
            ret = CalculateDrvBaseAndGain((*it).meas1D, coeffs1D, HS_DRVL_LSB, HS_DRVL_LOW_VALUE, HS_DRVL_HIGH_VALUE);
	
         if (ret != 0)
		 {
			status = false;
            passSlot[slot] = false;
			(*it).isPass = false;
			rval = 1;

			char	message[128];

			if (ret == 2)	// missing floor
			{
               if (range == 1)
			        sprintf(message, "Floor=%f Lowest data=%f", SS_DRVL_LOW_VALUE, ((*it).meas1D)[0]);
               else
			        sprintf(message, "Floor=%f Lowest data=%f", HS_DRVL_LOW_VALUE, ((*it).meas1D)[0]);
			}
			else if (ret == 3) // missing ceiling
			{
                if (range == 1)
				    sprintf(message, "Ceiling=%f Highest data=%f", SS_DRVL_HIGH_VALUE, ((*it).meas1D)[127]);
                else
				    sprintf(message, "Ceiling=%f Highest data=%f", HS_DRVL_HIGH_VALUE, ((*it).meas1D)[127]);
			}
			else
			{
				*message = '\0';
			}
			DatalogErrorMessage(ret, test_id, slot, chan, message);

		 }

	     //store coefficients to SW cal struct
		 if (status)
		 {
	        Cosmos::ConstArrayOfInt coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	        PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

            if (range == 1)
            {
	            caldata.levels.dvlssu.accessElement()[chan].setIArray(coeffs); //write calfactor to SW cal struct per channel
            }
            else
            {
	            caldata.levels.dvlss.accessElement()[chan].setIArray(coeffs); //write calfactor to SW cal struct per channel
            }

	     	if(slotFlag[slot] == false)
		 	{
             	slotFlag[slot] = true;
		 	}
         	caldatas.push_back(&caldata);
		 }
      }
	  else
	  {
             passSlot[slot] = false;
			 rval = 1;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
	 PHX_GX1::GX1BoardCalData *datap(*itr);
	 int slot(datap->getInstrInfo().getSlotId());

	 // If the process of cal factor calculation has any thing wrong, the entire cal factors of the corresponding board should
	 // be trashed completely.
#	if (0)
	 if ( !passSlot[slot]) {
		 continue; // to next itr
	 }
#	endif

     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->levels.dvlss.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->levels.dvlss.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }

   return rval;
}	

int
GX1LevelHvVTTCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<int> coeffs1D;
   CalDataList         caldatas;
   int                 slot;
   int                 chan;
   int                 rval = 0;

   fslot.clear();
   fchan.clear();

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;
	  chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
         bool status = true;
         int ret = CalculateVBaseAndGain((*it).meas1D, coeffs1D, HV_VTT_LSB, HV_VTT_LOW_VALUE, HV_VTT_HIGH_VALUE);
		
		 // Ceiling is not covered.
		 if (ret == 3)
		 {
			fslot.push_back(slot);
			fchan.push_back(chan);
		 }

         if (ret != 0)
		 {
			status = false;
            passSlot[slot] = false;
			(*it).isPass = false;
			rval = 1;

			char	message[128];

			if (ret == 2)	// missing floor
			{
				sprintf(message, "Floor=%f Lowest data=%f", HV_VTT_LOW_VALUE, ((*it).meas1D)[0]);
			}
			else if (ret == 3) // missing ceiling
			{
				sprintf(message, "Ceiling=%f Highest data=%f", HV_VTT_HIGH_VALUE, ((*it).meas1D)[127]);
			}
			else
			{
				*message = '\0';
			}
			DatalogErrorMessage(ret, test_id, slot, chan, message);

		 }

	     //store coefficients to SW cal struct
		 if (status)
		 {
	        Cosmos::ConstArrayOfInt coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	        PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

	        caldata.levels.vtthv.accessElement()[chan].setIArray(coeffs); //write calfactor to SW cal struct per channel

	     	if(slotFlag[slot] == false)
		 	{
             	slotFlag[slot] = true;
		 	}
         	caldatas.push_back(&caldata);
		 }
      }
	  else
	  {
             passSlot[slot] = false;
			 rval = 1;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
	 PHX_GX1::GX1BoardCalData *datap(*itr);
	 int slot(datap->getInstrInfo().getSlotId());

	 // If the process of cal factor calculation has any thing wrong, the entire cal factors of the corresponding board should
	 // be trashed completely.
#	if (0)
	 if ( !passSlot[slot]) {
		 continue; // to next itr
	 }
#	endif

     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->levels.vtthv.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->levels.vtthv.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }

   return rval;
}	

int
GX1LevelHsVTTCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<int> coeffs1D;
   CalDataList         caldatas;
   int                 slot;
   int                 chan;
   int                 rval = 0;

   fslot.clear();
   fchan.clear();

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;
	  chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
         bool status = true;
         int ret = CalculateDrvBaseAndGain((*it).meas1D, coeffs1D, HS_VTT_LSB, HS_VTT_LOW_VALUE, HS_VTT_HIGH_VALUE);

         if (ret != 0)
		 {
			status = false;
            passSlot[slot] = false;
			(*it).isPass = false;
			rval = 1;

			char	message[128];

			if (ret == 2)	// missing floor
			{
				sprintf(message, "Floor=%f Lowest data=%f", HS_VTT_LOW_VALUE, ((*it).meas1D)[0]);
			}
			else if (ret == 3) // missing ceiling
			{
				sprintf(message, "Ceiling=%f Highest data=%f", HS_VTT_HIGH_VALUE, ((*it).meas1D)[127]);
			}
			else
			{
				*message = '\0';
			}
			DatalogErrorMessage(ret, test_id, slot, chan, message);

		 }

	     //store coefficients to SW cal struct
		 if (status)
		 {
	        Cosmos::ConstArrayOfInt coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	        PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

	        caldata.levels.vtths.accessElement()[chan].setIArray(coeffs); //write calfactor to SW cal struct per channel

	     	if(slotFlag[slot] == false)
		 	{
             	slotFlag[slot] = true;
		 	}
         	caldatas.push_back(&caldata);
		 }
      }
	  else
	  {
             passSlot[slot] = false;
			 rval = 1;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
	 PHX_GX1::GX1BoardCalData *datap(*itr);
	 int slot(datap->getInstrInfo().getSlotId());

	 // If the process of cal factor calculation has any thing wrong, the entire cal factors of the corresponding board should
	 // be trashed completely.
#	if (0)
	 if ( !passSlot[slot]) {
		 continue; // to next itr
	 }
#	endif

     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->levels.vtths.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->levels.vtths.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }

   return rval;
}	

int
GX1LevelSsVTTCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<int> coeffs1D;
   CalDataList         caldatas;
   int                 slot;
   int                 chan;
   int                 rval = 0;

   fslot.clear();
   fchan.clear();

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;
	  chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
         int    ret = 0;
         bool status = true;
         if (range == 1)
            ret = CalculateDrvBaseAndGain((*it).meas1D, coeffs1D, SS_VTT_LSB, SS_VTT_LOW_VALUE, SS_VTT_HIGH_VALUE);
         else
            ret = CalculateDrvBaseAndGain((*it).meas1D, coeffs1D, HS_VTT_LSB, HS_VTT_LOW_VALUE, HS_VTT_HIGH_VALUE);

         if (ret != 0)
		 {
			status = false;
            passSlot[slot] = false;
			(*it).isPass = false;
			rval = 1;

			char	message[128];

			if (ret == 2)	// missing floor
			{
               if (range == 1)
			        sprintf(message, "Floor=%f Lowest data=%f", SS_VTT_LOW_VALUE, ((*it).meas1D)[0]);
               else
				    sprintf(message, "Floor=%f Lowest data=%f", HS_VTT_LOW_VALUE, ((*it).meas1D)[0]);
			}
			else if (ret == 3) // missing ceiling
			{
               if (range == 1)
				    sprintf(message, "Ceiling=%f Highest data=%f", SS_VTT_HIGH_VALUE, ((*it).meas1D)[127]);
               else
				    sprintf(message, "Ceiling=%f Highest data=%f", HS_VTT_HIGH_VALUE, ((*it).meas1D)[127]);
			}
			else
			{
				*message = '\0';
			}
			DatalogErrorMessage(ret, test_id, slot, chan, message);

		 }

	     //store coefficients to SW cal struct
		 if (status)
		 {
	        Cosmos::ConstArrayOfInt coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	        PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

            if (range == 1)
            {
	            caldata.levels.vttssu.accessElement()[chan].setIArray(coeffs); //write calfactor to SW cal struct per channel
            }
            else
            {
	            caldata.levels.vttss.accessElement()[chan].setIArray(coeffs); //write calfactor to SW cal struct per channel
            }

	     	if(slotFlag[slot] == false)
		 	{
               slotFlag[slot] = true;
		 	}
         	caldatas.push_back(&caldata);
		 }

      }
	  else
	  {
             passSlot[slot] = false;
			 rval = 1;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
	 PHX_GX1::GX1BoardCalData *datap(*itr);
	 int slot(datap->getInstrInfo().getSlotId());

	 // If the process of cal factor calculation has any thing wrong, the entire cal factors of the corresponding board should
	 // be trashed completely.
#	if (0)
	 if ( !passSlot[slot]) {
		 continue; // to next itr
	 }
#	endif

     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->levels.vttss.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->levels.vttss.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }

   return rval;
}	

int
GX1LevelCMPHCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<int> coeffs1D;
   CalDataList         caldatas;
   int                 slot;
   int                 chan;
   int                 rval = 0;

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;
	  chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
		 int  ret;
         bool status = true;

		 if (range == 0)
		 {
         	ret = CalculateVBaseAndGain((*it).meas1D, coeffs1D, CMPH_LSB, CMPH_LOW_VALUE, CMPH_HIGH_VALUE);
		 }
		 else
		 {
         	ret = CalculateCmpBaseAndGain((*it).meas1D, (*it).expect1D, coeffs1D, CMPH_LSB, CMPH_LOW_VALUE, CMPH_HIGH_VALUE);
		 }

         if (ret != 0)
		 {
			status = false;
            passSlot[slot] = false;
			(*it).isPass = false;
			rval = 1;

			char message[128] = "";
			DatalogErrorMessage(ret, test_id, slot, chan, message);
		 }

	     //store coefficients to SW cal struct
		 if (status)
		 {
	        Cosmos::ConstArrayOfInt coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	        PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

	        caldata.levels.cmph.accessElement()[chan].setIArray(coeffs); //write calfactor to SW cal struct per channel

	     	if(slotFlag[slot] == false)
		 	{
             	slotFlag[slot] = true;
		 	}
         	caldatas.push_back(&caldata);
		 }
      }
	  else
	  {
             passSlot[slot] = false;
			 rval = 1;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
	 PHX_GX1::GX1BoardCalData *datap(*itr);
	 int slot(datap->getInstrInfo().getSlotId());

	 // If the process of cal factor calculation has any thing wrong, the entire cal factors of the corresponding board should
	 // be trashed completely.
#	if (0)
	 if ( !passSlot[slot]) {
		 continue; // to next itr
	 }
#	endif

     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->levels.cmph.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->levels.cmph.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }

   return rval;
}	

int
GX1LevelCMPLCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<int> coeffs1D;
   CalDataList         caldatas;
   int                 slot;
   int                 chan;
   int                 rval = 0;

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;
	  chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
		 int  ret;
         bool status = true;

		 if (range == 0)
		 {
         	ret = CalculateVBaseAndGain((*it).meas1D, coeffs1D, CMPL_LSB, CMPL_LOW_VALUE, CMPL_HIGH_VALUE);
		 }
		 else
		 {
         	ret = CalculateCmpBaseAndGain((*it).meas1D, (*it).expect1D, coeffs1D, CMPL_LSB, CMPL_LOW_VALUE, CMPL_HIGH_VALUE);
		 }

         if (ret != 0)
		 {
			status = false;
            passSlot[slot] = false;
			(*it).isPass = false;
			rval = 1;

			char message[128] = "";
			DatalogErrorMessage(ret, test_id, slot, chan, message);
		 }

	     //store coefficients to SW cal struct
		 if (status)
		 {
	        Cosmos::ConstArrayOfInt coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	        PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

	        caldata.levels.cmpl.accessElement()[chan].setIArray(coeffs); //write calfactor to SW cal struct per channel

	     	if(slotFlag[slot] == false)
		 	{
             	slotFlag[slot] = true;
		 	}
         	caldatas.push_back(&caldata);
		 }
      }
	  else
	  {
             passSlot[slot] = false;
			 rval = 1;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
	 PHX_GX1::GX1BoardCalData *datap(*itr);
	 int slot(datap->getInstrInfo().getSlotId());

	 // If the process of cal factor calculation has any thing wrong, the entire cal factors of the corresponding board should
	 // be trashed completely.
#	if (0)
	 if ( !passSlot[slot]) {
		 continue; // to next itr
	 }
#	endif

     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->levels.cmpl.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->levels.cmpl.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }

   return rval;
}	

int
GX1LevelPREROUTCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<int> coeffs1D;
   CalDataList         caldatas;
   int                 slot;
   int                 chan;
   int                 rval = 0;

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;
	  chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
		    coeffs1D = (*it).fixData1D;
	        Cosmos::ConstArrayOfInt coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	        PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

	        caldata.levels.prerout.accessElement()[chan].setIArray(coeffs); //write calfactor to SW cal struct per channel

	     	if(slotFlag[slot] == false)
		 	{
             	slotFlag[slot] = true;
		 	}
         	caldatas.push_back(&caldata);
      }
	  else
	  {
             passSlot[slot] = false;
			 rval = 1;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
	 PHX_GX1::GX1BoardCalData *datap(*itr);
	 int slot(datap->getInstrInfo().getSlotId());

	 // If the process of cal factor calculation has any thing wrong, the entire cal factors of the corresponding board should
	 // be trashed completely.
#	if (0)
	 if ( !passSlot[slot]) {
		 continue; // to next itr
	 }
#	endif

     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->levels.prerout.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->levels.prerout.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }

   return rval;
}	

int
GX1LevelSsPREROUTCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<int> coeffs1D;
   CalDataList         caldatas;
   int                 slot;
   int                 chan;
   int                 rval = 0;

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;
	  chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
		    coeffs1D = (*it).fixData1D;
	        Cosmos::ConstArrayOfInt coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	        PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

	        caldata.levels.preroutss.accessElement()[chan].setIArray(coeffs); //write calfactor to SW cal struct per channel

	     	if(slotFlag[slot] == false)
		 	{
             	slotFlag[slot] = true;
		 	}
         	caldatas.push_back(&caldata);
      }
	  else
	  {
             passSlot[slot] = false;
			 rval = 1;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
	 PHX_GX1::GX1BoardCalData *datap(*itr);
	 int slot(datap->getInstrInfo().getSlotId());

	 // If the process of cal factor calculation has any thing wrong, the entire cal factors of the corresponding board should
	 // be trashed completely.
#	if (0)
	 if ( !passSlot[slot]) {
		 continue; // to next itr
	 }
#	endif

     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->levels.preroutss.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->levels.preroutss.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }

   return rval;
}	

int
GX1LevelDIMPCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<int> coeffs1D;
   CalDataList         caldatas;
   int                 slot;
   int                 chan;
   int                 rval = 0;

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;
	  chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
		    coeffs1D = (*it).fixData1D;
	        Cosmos::ConstArrayOfInt coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	        PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

	        caldata.levels.dimp.accessElement()[chan].setIArray(coeffs); //write calfactor to SW cal struct per channel

	     	if(slotFlag[slot] == false)
		 	{
             	slotFlag[slot] = true;
		 	}
         	caldatas.push_back(&caldata);
      }
	  else
	  {
             passSlot[slot] = false;
			 rval = 1;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
	 PHX_GX1::GX1BoardCalData *datap(*itr);
	 int slot(datap->getInstrInfo().getSlotId());

	 // If the process of cal factor calculation has any thing wrong, the entire cal factors of the corresponding board should
	 // be trashed completely.
#	if (0)
	 if ( !passSlot[slot]) {
		 continue; // to next itr
	 }
#	endif

     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->levels.dimp.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->levels.dimp.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }

   return rval;
}	

int
GX1LevelSsDIMPCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<int> coeffs1D;
   CalDataList         caldatas;
   int                 slot;
   int                 chan;
   int                 rval = 0;

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;
	  chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
		    coeffs1D = (*it).fixData1D;
	        Cosmos::ConstArrayOfInt coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	        PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

	        caldata.levels.dimpss.accessElement()[chan].setIArray(coeffs); //write calfactor to SW cal struct per channel

	     	if(slotFlag[slot] == false)
		 	{
             	slotFlag[slot] = true;
		 	}
         	caldatas.push_back(&caldata);
      }
	  else
	  {
             passSlot[slot] = false;
			 rval = 1;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
	 PHX_GX1::GX1BoardCalData *datap(*itr);
	 int slot(datap->getInstrInfo().getSlotId());

	 // If the process of cal factor calculation has any thing wrong, the entire cal factors of the corresponding board should
	 // be trashed completely.
#	if (0)
	 if ( !passSlot[slot]) {
		 continue; // to next itr
	 }
#	endif

     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->levels.dimpss.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->levels.dimpss.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }

   return rval;
}	

int
GX1LevelRLOADCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<int> coeffs1D;
   CalDataList         caldatas;
   int                 slot;
   int                 chan;
   int                 rval = 0;

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;
	  chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
		    coeffs1D = (*it).fixData1D;
	        Cosmos::ConstArrayOfInt coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	        PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

	        caldata.levels.rload.accessElement()[chan].setIArray(coeffs); //write calfactor to SW cal struct per channel

	     	if(slotFlag[slot] == false)
		 	{
             	slotFlag[slot] = true;
		 	}
         	caldatas.push_back(&caldata);
      }
	  else
	  {
             passSlot[slot] = false;
			 rval = 1;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
	 PHX_GX1::GX1BoardCalData *datap(*itr);
	 int slot(datap->getInstrInfo().getSlotId());

	 // If the process of cal factor calculation has any thing wrong, the entire cal factors of the corresponding board should
	 // be trashed completely.
#	if (0)
	 if ( !passSlot[slot]) {
		 continue; // to next itr
	 }
#	endif

     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->levels.rload.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->levels.rload.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }

   return rval;
}	

int
GX1LevelSsRLOADCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<int> coeffs1D;
   CalDataList         caldatas;
   int                 slot;
   int                 chan;
   int                 rval = 0;

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;
	  chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
		    coeffs1D = (*it).fixData1D;
	        Cosmos::ConstArrayOfInt coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	        PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

	        caldata.levels.rloadss.accessElement()[chan].setIArray(coeffs); //write calfactor to SW cal struct per channel

	     	if(slotFlag[slot] == false)
		 	{
             	slotFlag[slot] = true;
		 	}
         	caldatas.push_back(&caldata);
      }
	  else
	  {
             passSlot[slot] = false;
			 rval = 1;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
	 PHX_GX1::GX1BoardCalData *datap(*itr);
	 int slot(datap->getInstrInfo().getSlotId());

	 // If the process of cal factor calculation has any thing wrong, the entire cal factors of the corresponding board should
	 // be trashed completely.
#	if (0)
	 if ( !passSlot[slot]) {
		 continue; // to next itr
	 }
#	endif

     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->levels.rload.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->levels.rloadss.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }

   return rval;
}	

int
GX1ADCTransferCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<double> coeffs1D;
   CalDataList         caldatas;
   int                 slot;

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
	     if (DCV::CalculateGainAndOffset((*it).expect1D,(*it).meas1D, coeffs1D) ) return 1; // two point calibration

	     //store coefficients to SW cal struct
	     Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	     Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	     PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo()));

	     caldata.adcTransfer.adc.accessElement()[(*it).chNum].setDArray(coeffs); //write calfactor to SW cal struct per channel

	     if(slotFlag[slot] == false)
		 {
             slotFlag[slot] = true;
             caldatas.push_back(&caldata);
   	     }
      }
	  else
	  {
             passSlot[slot] = false;
	  }
   }

   return 0;
}

int
GX1ResistorCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
#  if (0) // CWLEE
   std::vector<double> coeffs1D;
   CalDataList caldatas;
   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	 Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
	 PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo()));


	 if(slotFlag[(*it).slot] == false) 
	 {
        slotFlag[(*it).slot] = true;
        caldatas.push_back(&caldata);
   	 }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->adcTransfer.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->adcTransfer.adc.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }
#  endif // CWLEE
   return 0;
}

//  Argument range is used to handle the data for 
//  0 : Drive High
//  1 : Drive Low
//  2 : IOE High
//  3 : IOE Low
//  4 : Strobe 1A
//  5 : Strobe 0A
//  6 : Strobe 1B
//  7 : Strobe 0B
int
GX1SpanCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<double> coeffs1D;
   CalDataList         caldatas;
   int                 slot;
   int                 chan;
   int                 rval = 0;

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;
	  chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
		    coeffs1D = (*it).meas1D;
	        Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	        PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

			switch (range)
			{
				case 0:
	        		caldata.timing.span.dh.accessElement()[chan].setDArray(coeffs); //write calfactor to SW cal struct per channel
					break;
				case 1:
	        		caldata.timing.span.dl.accessElement()[chan].setDArray(coeffs); //write calfactor to SW cal struct per channel
					break;
				case 2:
	        		caldata.timing.span.ioh.accessElement()[chan].setDArray(coeffs); //write calfactor to SW cal struct per channel
					break;
				case 3:
	        		caldata.timing.span.iol.accessElement()[chan].setDArray(coeffs); //write calfactor to SW cal struct per channel
					break;
				case 4:
	        		caldata.timing.span.st1a.accessElement()[chan].setDArray(coeffs); //write calfactor to SW cal struct per channel
					break;
				case 5:
	        		caldata.timing.span.st0a.accessElement()[chan].setDArray(coeffs); //write calfactor to SW cal struct per channel
					break;
				case 6:
	        		// CWLEE caldata.timing.span.st1b.accessElement()[chan].setDArray(coeffs); //write calfactor to SW cal struct per channel
	        		caldata.timing.span.st0b.accessElement()[chan].setDArray(coeffs); //write calfactor to SW cal struct per channel
					break;
				case 7:
	        		// CWLEE caldata.timing.span.st0b.accessElement()[chan].setDArray(coeffs); //write calfactor to SW cal struct per channel
	        		caldata.timing.span.st1b.accessElement()[chan].setDArray(coeffs); //write calfactor to SW cal struct per channel
					break;
				default:
					break;
			}

	     	if(slotFlag[slot] == false)
		 	{
             	slotFlag[slot] = true;
		 	}
         	caldatas.push_back(&caldata);
      }
	  else
	  {
             passSlot[slot] = false;
			 rval = 1;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
	 PHX_GX1::GX1BoardCalData *datap(*itr);
	 int slot(datap->getInstrInfo().getSlotId());

	 // If the process of cal factor calculation has any thing wrong, the entire cal factors of the corresponding board should
	 // be trashed completely.
	 if ( !passSlot[slot]) {
		 continue; // to next itr
	 }

     Core::HWContext hwc;
	 switch (range)
	 {
	 case 0: {
     		LTXC::Core::Resource myRsrcsToTest((*itr)->timing.span.dh.getManagedRsrcs()); 
     		LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     		(*itr)->timing.span.dh.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
			break;
	 }
	 case 1: {
     		LTXC::Core::Resource myRsrcsToTest((*itr)->timing.span.dl.getManagedRsrcs()); 
     		LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
    		(*itr)->timing.span.dl.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
			break;
	 }
	 case 2: {
     		LTXC::Core::Resource myRsrcsToTest((*itr)->timing.span.ioh.getManagedRsrcs()); 
     		LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     		(*itr)->timing.span.ioh.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
			break;
	 }
	 case 3: {
     		LTXC::Core::Resource myRsrcsToTest((*itr)->timing.span.iol.getManagedRsrcs()); 
     		LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     		(*itr)->timing.span.iol.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
			break;
	 }
	 case 4: {
     		LTXC::Core::Resource myRsrcsToTest((*itr)->timing.span.st1a.getManagedRsrcs()); 
     		LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     		(*itr)->timing.span.st1a.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
			break;
	 }
	 case 5: {
     		LTXC::Core::Resource myRsrcsToTest((*itr)->timing.span.st0a.getManagedRsrcs()); 
     		LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     		(*itr)->timing.span.st0a.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
			break;
	 }
	 case 6: {
     		LTXC::Core::Resource myRsrcsToTest((*itr)->timing.span.st0b.getManagedRsrcs()); 
     		LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     		(*itr)->timing.span.st0b.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
			break;
	 }
	 case 7: {
     		LTXC::Core::Resource myRsrcsToTest((*itr)->timing.span.st1b.getManagedRsrcs()); 
     		LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     		(*itr)->timing.span.st1b.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
			break;
	 }
		 default:
		 	break;
	 }
   }

   return rval;
}	

#if (0)
int
GX1SpanDlCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<double> coeffs1D;
   CalDataList         caldatas;
   int                 slot;
   int                 chan;
   int                 rval = 0;

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;
	  chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
		    coeffs1D = (*it).meas1D;
	        Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	        PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

	        caldata.timing.span.dl.accessElement()[chan].setDArray(coeffs); //write calfactor to SW cal struct per channel

	     	if(slotFlag[slot] == false)
		 	{
             	slotFlag[slot] = true;
		 	}
         	caldatas.push_back(&caldata);
      }
	  else
	  {
             passSlot[slot] = false;
			 rval = 1;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
	 PHX_GX1::GX1BoardCalData *datap(*itr);
	 int slot(datap->getInstrInfo().getSlotId());

	 // If the process of cal factor calculation has any thing wrong, the entire cal factors of the corresponding board should
	 // be trashed completely.
	 if ( !passSlot[slot]) {
		 continue; // to next itr
	 }

     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->levels.dimp.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->levels.dimp.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }

   return rval;
}	

int
GX1SpanIohCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<double> coeffs1D;
   CalDataList         caldatas;
   int                 slot;
   int                 chan;
   int                 rval = 0;

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;
	  chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
		    coeffs1D = (*it).meas1D;
	        Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	        PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

	        caldata.timing.span.ioh.accessElement()[chan].setDArray(coeffs); //write calfactor to SW cal struct per channel

	     	if(slotFlag[slot] == false)
		 	{
             	slotFlag[slot] = true;
		 	}
         	caldatas.push_back(&caldata);
      }
	  else
	  {
             passSlot[slot] = false;
			 rval = 1;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
	 PHX_GX1::GX1BoardCalData *datap(*itr);
	 int slot(datap->getInstrInfo().getSlotId());

	 // If the process of cal factor calculation has any thing wrong, the entire cal factors of the corresponding board should
	 // be trashed completely.
	 if ( !passSlot[slot]) {
		 continue; // to next itr
	 }

     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->levels.dimp.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->levels.dimp.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }

   return rval;
}	

int
GX1SpanIolCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<double> coeffs1D;
   CalDataList         caldatas;
   int                 slot;
   int                 chan;
   int                 rval = 0;

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;
	  chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
		    coeffs1D = (*it).meas1D;
	        Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	        PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

	        caldata.timing.span.iol.accessElement()[chan].setDArray(coeffs); //write calfactor to SW cal struct per channel

	     	if(slotFlag[slot] == false)
		 	{
             	slotFlag[slot] = true;
		 	}
         	caldatas.push_back(&caldata);
      }
	  else
	  {
             passSlot[slot] = false;
			 rval = 1;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
	 PHX_GX1::GX1BoardCalData *datap(*itr);
	 int slot(datap->getInstrInfo().getSlotId());

	 // If the process of cal factor calculation has any thing wrong, the entire cal factors of the corresponding board should
	 // be trashed completely.
	 if ( !passSlot[slot]) {
		 continue; // to next itr
	 }

     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->levels.dimp.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->levels.dimp.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }

   return rval;
}	

int
GX1SpanSt1aCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<double> coeffs1D;
   CalDataList         caldatas;
   int                 slot;
   int                 chan;
   int                 rval = 0;

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;
	  chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
		    coeffs1D = (*it).meas1D;
	        Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	        PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

	        caldata.timing.span.st1a.accessElement()[chan].setDArray(coeffs); //write calfactor to SW cal struct per channel

	     	if(slotFlag[slot] == false)
		 	{
             	slotFlag[slot] = true;
		 	}
         	caldatas.push_back(&caldata);
      }
	  else
	  {
             passSlot[slot] = false;
			 rval = 1;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
	 PHX_GX1::GX1BoardCalData *datap(*itr);
	 int slot(datap->getInstrInfo().getSlotId());

	 // If the process of cal factor calculation has any thing wrong, the entire cal factors of the corresponding board should
	 // be trashed completely.
	 if ( !passSlot[slot]) {
		 continue; // to next itr
	 }

     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->levels.dimp.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->levels.dimp.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }

   return rval;
}	

int
GX1SpanSt0aCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<double> coeffs1D;
   CalDataList         caldatas;
   int                 slot;
   int                 chan;
   int                 rval = 0;

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;
	  chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
		    coeffs1D = (*it).meas1D;
	        Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	        PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

	        caldata.timing.span.st0a.accessElement()[chan].setDArray(coeffs); //write calfactor to SW cal struct per channel

	     	if(slotFlag[slot] == false)
		 	{
             	slotFlag[slot] = true;
		 	}
         	caldatas.push_back(&caldata);
      }
	  else
	  {
             passSlot[slot] = false;
			 rval = 1;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
	 PHX_GX1::GX1BoardCalData *datap(*itr);
	 int slot(datap->getInstrInfo().getSlotId());

	 // If the process of cal factor calculation has any thing wrong, the entire cal factors of the corresponding board should
	 // be trashed completely.
	 if ( !passSlot[slot]) {
		 continue; // to next itr
	 }

     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->levels.dimp.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->levels.dimp.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }

   return rval;
}	

int
GX1SpanSt1bCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<double> coeffs1D;
   CalDataList         caldatas;
   int                 slot;
   int                 chan;
   int                 rval = 0;

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;
	  chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
		    coeffs1D = (*it).meas1D;
	        Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	        PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

	        caldata.timing.span.st1b.accessElement()[chan].setDArray(coeffs); //write calfactor to SW cal struct per channel

	     	if(slotFlag[slot] == false)
		 	{
             	slotFlag[slot] = true;
		 	}
         	caldatas.push_back(&caldata);
      }
	  else
	  {
             passSlot[slot] = false;
			 rval = 1;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
	 PHX_GX1::GX1BoardCalData *datap(*itr);
	 int slot(datap->getInstrInfo().getSlotId());

	 // If the process of cal factor calculation has any thing wrong, the entire cal factors of the corresponding board should
	 // be trashed completely.
	 if ( !passSlot[slot]) {
		 continue; // to next itr
	 }

     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->levels.dimp.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->levels.dimp.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }

   return rval;
}	

int
GX1SpanSt0bCalfactors::GX1CalcAndStoreCal(int test_id, int range)
{
   std::vector<double> coeffs1D;
   CalDataList         caldatas;
   int                 slot;
   int                 chan;
   int                 rval = 0;

   //iterate through each pin stored in vector 
   for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it)
   {
	  slot = (*it).slot;
	  chan = (*it).chNum;

      if ((*it).isPass) //if pin passed then calculate coefficients 
	  {
		    coeffs1D = (*it).meas1D;
	        Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
	        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	        PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), LTXC::Core::InstrCal::FIELD_CAL));

	        caldata.timing.span.st0b.accessElement()[chan].setDArray(coeffs); //write calfactor to SW cal struct per channel

	     	if(slotFlag[slot] == false)
		 	{
             	slotFlag[slot] = true;
		 	}
         	caldatas.push_back(&caldata);
      }
	  else
	  {
             passSlot[slot] = false;
			 rval = 1;
	  }
   }
   //loop slots and load calstruct to hw
   for (CalDataList::const_iterator itr(caldatas.begin()), iEnd(caldatas.end()); itr != iEnd; ++itr) 
   {
	 PHX_GX1::GX1BoardCalData *datap(*itr);
	 int slot(datap->getInstrInfo().getSlotId());

	 // If the process of cal factor calculation has any thing wrong, the entire cal factors of the corresponding board should
	 // be trashed completely.
	 if ( !passSlot[slot]) {
		 continue; // to next itr
	 }

     Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
     LTXC::Core::Resource myRsrcsToTest((*itr)->levels.dimp.getManagedRsrcs()); 
     LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
     (*itr)->levels.dimp.writeDataToHw(hwc); //Write sw struct to hw. Highest granularity is by section. This will write all channels.
   }

   return rval;
}	

#endif

//----------------------------------------------------   
//--------- Calibration Structure Initialization -----

void
GX1InitCalfactors(utl_IPinML iPins, GX1_CalSelect cal_select, int iRange)
{

   Cosmos::ConstArrayOfDouble valDefaultArrD;
   Cosmos::ConstArrayOfInt    valDefaultArrI;
   Core::HWContext hwc;
   const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
   bool gotDefault = false;

   for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) // this will loop on all slots
   {
      PHX_GX1::GX1BoardCalData &calData(PHX_GX1::GX1BoardCalData::reference(*(slotItr.currInstrInfo()),
	  										Core::InstrCal::FIELD_CAL));
      if(!gotDefault)
	  {
	     switch (cal_select) //get default calfactors
	     {
	        case GX1_PpmuMV_Cal:
               valDefaultArrD = calData.ppmu.mv.getDefault(); //get default calfactor value
               break;
            case GX1_PpmuFV_Cal:
               valDefaultArrI = calData.ppmu.fv.getDefault(); //get default calfactor value
               break;
            case GX1_PpmuMI_Cal:
               calData.ppmu.mi.selectDefault(iRange);
               valDefaultArrD = calData.ppmu.mi.getDefault(); //get default calfactor value
               break;
            case GX1_PpmuFI_Cal:
               calData.ppmu.fi.selectDefault(iRange);
               valDefaultArrI = calData.ppmu.fi.getDefault(); //get default calfactor value
               break;
            case GX1_PpmuCVH_Cal:
               valDefaultArrI = calData.ppmu.cvh.getDefault(); //get default calfactor value
               break;
            case GX1_PpmuCVL_Cal:
               valDefaultArrI = calData.ppmu.cvl.getDefault(); //get default calfactor value
               break;
            case GX1_LevelsDAC_CTL_Cal:
               valDefaultArrI = calData.levels.dacctl.getDefault(); //get default calfactor value
               break;
            case GX1_LevelsDVH_HV_Cal:
               valDefaultArrI = calData.levels.dvhhv.getDefault(); //get default calfactor value
               break;
            case GX1_LevelsDVH_HS_Cal:
               valDefaultArrI = calData.levels.dvhhs.getDefault(); //get default calfactor value
               break;
            case GX1_LevelsDVH_SS_Cal:
               valDefaultArrI = calData.levels.dvhss.getDefault(); //get default calfactor value
               break;
            case GX1_LevelsDVL_HV_Cal:
               valDefaultArrI = calData.levels.dvlhv.getDefault(); //get default calfactor value
               break;
            case GX1_LevelsDVL_HS_Cal:
               valDefaultArrI = calData.levels.dvlhs.getDefault(); //get default calfactor value
               break;
            case GX1_LevelsDVL_SS_Cal:
               valDefaultArrI = calData.levels.dvlss.getDefault(); //get default calfactor value
               break;
            case GX1_LevelsVTT_HV_Cal:
               valDefaultArrI = calData.levels.vtthv.getDefault(); //get default calfactor value
               break;
            case GX1_LevelsVTT_HS_Cal:
               valDefaultArrI = calData.levels.vtths.getDefault(); //get default calfactor value
               break;
            case GX1_LevelsVTT_SS_Cal:
               valDefaultArrI = calData.levels.vttss.getDefault(); //get default calfactor value
               break;
            case GX1_LevelsCMPH_Cal:
               valDefaultArrI = calData.levels.cmph.getDefault(); //get default calfactor value
               break;
            case GX1_LevelsCMPL_Cal:
               valDefaultArrI = calData.levels.cmpl.getDefault(); //get default calfactor value
               break;
            case GX1_LevelsPREROUT_Cal:
               valDefaultArrI = calData.levels.prerout.getDefault(); //get default calfactor value
               break;
            case GX1_LevelsPREROUT_SS_Cal:
               valDefaultArrI = calData.levels.preroutss.getDefault(); //get default calfactor value
               break;
            case GX1_LevelsDIMP_Cal:
               valDefaultArrI = calData.levels.dimp.getDefault(); //get default calfactor value
               break;
            case GX1_LevelsDIMP_SS_Cal:
               valDefaultArrI = calData.levels.dimpss.getDefault(); //get default calfactor value
               break;
      		case GX1_ADCTransfer_Cal:
               valDefaultArrD = calData.adcTransfer.adc.getDefault(); //get default calfactor value
				break;
      		case GX1_VernierSpanDh_Cal:
               valDefaultArrD = calData.timing.span.dh.getDefault(); //get default calfactor value
				break;
      		case GX1_VernierSpanDl_Cal:
               valDefaultArrD = calData.timing.span.dl.getDefault(); //get default calfactor value
				break;
      		case GX1_VernierSpanIoh_Cal:
               valDefaultArrD = calData.timing.span.ioh.getDefault(); //get default calfactor value
				break;
      		case GX1_VernierSpanIol_Cal:
               valDefaultArrD = calData.timing.span.iol.getDefault(); //get default calfactor value
				break;
      		case GX1_VernierSpanSt1a_Cal:
               valDefaultArrD = calData.timing.span.st1a.getDefault(); //get default calfactor value
				break;
      		case GX1_VernierSpanSt0a_Cal:
               valDefaultArrD = calData.timing.span.st0a.getDefault(); //get default calfactor value
				break;
      		case GX1_VernierSpanSt1b_Cal:
               valDefaultArrD = calData.timing.span.st1b.getDefault(); //get default calfactor value
				break;
      		case GX1_VernierSpanSt0b_Cal:
               valDefaultArrD = calData.timing.span.st0b.getDefault(); //get default calfactor value
				break;
      		case GX1_LevelsRLOAD_Cal:
               valDefaultArrI = calData.levels.rload.getDefault(); //get default calfactor value
			    break;
      		case GX1_LevelsRLOAD_SS_Cal:
               valDefaultArrI = calData.levels.rloadss.getDefault(); //get default calfactor value
			    break;
#			if (0) // CWLEE: I do not believe we need these
      		case GX1_Resistor_Cal:
				break;
#			endif // CWLEE
         }  //switch(cal_select)
         gotDefault = true;
      }
      for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
         int channel = rItr.getInstrRelativeId();
         switch (cal_select) { //per pin
         case GX1_PpmuMV_Cal:
            calData.ppmu.mv.accessElement()[channel].setDArray(valDefaultArrD); //write default calfactor to SW cal struct per channel
            break;
         case GX1_PpmuFV_Cal:
            calData.ppmu.fv.accessElement()[channel].setIArray(valDefaultArrI); //write default calfactor to SW cal struct per channel
            break;
         case GX1_PpmuMI_Cal:
            calData.ppmu.mi.accessElement()[iRange][channel].setDArray(valDefaultArrD); //write to struct
            break;
         case GX1_PpmuFI_Cal:
            calData.ppmu.fi.accessElement()[iRange][channel].setIArray(valDefaultArrI); //write to struct
            break;
         case GX1_PpmuCVH_Cal:
            calData.ppmu.cvh.accessElement()[channel].setIArray(valDefaultArrI); //write to struct
            break;
	     case GX1_PpmuCVL_Cal:
            calData.ppmu.cvl.accessElement()[channel].setIArray(valDefaultArrI); //write to struct
            break;
         case GX1_LevelsDAC_CTL_Cal:
            calData.levels.dacctl.accessElement()[channel].setIArray(valDefaultArrI); //write to struct
            break;
         case GX1_LevelsDVH_HV_Cal:
            calData.levels.dvhhv.accessElement()[channel].setIArray(valDefaultArrI); //write to struct
            break;
         case GX1_LevelsDVH_HS_Cal:
            calData.levels.dvhhs.accessElement()[channel].setIArray(valDefaultArrI); //write to struct
            break;
         case GX1_LevelsDVH_SS_Cal:
            calData.levels.dvhss.accessElement()[channel].setIArray(valDefaultArrI); //write to struct
            break;
         case GX1_LevelsDVL_HV_Cal:
            calData.levels.dvlhv.accessElement()[channel].setIArray(valDefaultArrI); //write to struct
            break;
         case GX1_LevelsDVL_HS_Cal:
            calData.levels.dvlhs.accessElement()[channel].setIArray(valDefaultArrI); //write to struct
            break;
         case GX1_LevelsDVL_SS_Cal:
            calData.levels.dvlss.accessElement()[channel].setIArray(valDefaultArrI); //write to struct
            break;
         case GX1_LevelsVTT_HV_Cal:
            calData.levels.vtthv.accessElement()[channel].setIArray(valDefaultArrI); //write to struct
            break;
         case GX1_LevelsVTT_HS_Cal:
            calData.levels.vtths.accessElement()[channel].setIArray(valDefaultArrI); //write to struct
            break;
         case GX1_LevelsVTT_SS_Cal:
            calData.levels.vttss.accessElement()[channel].setIArray(valDefaultArrI); //write to struct
            break;
         case GX1_LevelsCMPH_Cal:
            calData.levels.cmph.accessElement()[channel].setIArray(valDefaultArrI); //write to struct
            break;
         case GX1_LevelsCMPL_Cal:
            calData.levels.cmpl.accessElement()[channel].setIArray(valDefaultArrI); //write to struct
            break;
         case GX1_LevelsPREROUT_Cal:
            calData.levels.prerout.accessElement()[channel].setIArray(valDefaultArrI); //write to struct
            break;
         case GX1_LevelsPREROUT_SS_Cal:
            calData.levels.preroutss.accessElement()[channel].setIArray(valDefaultArrI); //write to struct
            break;
         case GX1_LevelsDIMP_SS_Cal:
            calData.levels.dimpss.accessElement()[channel].setIArray(valDefaultArrI); //write to struct
            break;
   		 case GX1_LevelsRLOAD_Cal:
           	calData.levels.rload.accessElement()[channel].setIArray(valDefaultArrI); //write to struct
			break;
   		 case GX1_LevelsRLOAD_SS_Cal:
           	calData.levels.rloadss.accessElement()[channel].setIArray(valDefaultArrI); //write to struct
			break;
         case GX1_ADCTransfer_Cal:
		 	int		index;
			// Convert channel number to corresponding ADC number
			index = (channel / 8 * 2) + ((channel % 2)? 1 : 0);
            calData.adcTransfer.adc.accessElement()[index].setDArray(valDefaultArrD); //write to struct
            break;
	     default:
	        break;
         }//end switch    
      } //end for(rItr)

      Core::HWContext::ResourcePusher pushit(hwc, *slotItr);
      switch (cal_select) //write SW cal struct to HW(per slot)
      {
         case GX1_PpmuMV_Cal:
	        calData.ppmu.mv.writeDataToHw(hwc);
	        break;
         case GX1_PpmuFV_Cal:
	        calData.ppmu.fv.writeDataToHw(hwc);
	        break;
         case GX1_PpmuMI_Cal:
	        calData.ppmu.mi.writeDataToHw(hwc);
	        break;
         case GX1_PpmuFI_Cal:
	        calData.ppmu.fi.writeDataToHw(hwc);
	        break;
         case GX1_PpmuCVH_Cal:
             calData.ppmu.cvh.writeDataToHw(hwc);
             break;
         case GX1_PpmuCVL_Cal:
             calData.ppmu.cvl.writeDataToHw(hwc);
             break;
         case GX1_LevelsDAC_CTL_Cal:
             calData.levels.dacctl.writeDataToHw(hwc);
             break;
         case GX1_LevelsDVH_HV_Cal:
             calData.levels.dvhhv.writeDataToHw(hwc);
             break;
         case GX1_LevelsDVH_HS_Cal:
             calData.levels.dvhhs.writeDataToHw(hwc);
             break;
         case GX1_LevelsDVH_SS_Cal:
             calData.levels.dvhss.writeDataToHw(hwc);
             break;
         case GX1_LevelsDVL_HV_Cal:
             calData.levels.dvlhv.writeDataToHw(hwc);
             break;
         case GX1_LevelsDVL_HS_Cal:
             calData.levels.dvlhs.writeDataToHw(hwc);
             break;
         case GX1_LevelsDVL_SS_Cal:
             calData.levels.dvlss.writeDataToHw(hwc);
             break;
         case GX1_LevelsVTT_HV_Cal:
             calData.levels.vtthv.writeDataToHw(hwc);
             break;
         case GX1_LevelsVTT_HS_Cal:
             calData.levels.vtths.writeDataToHw(hwc);
             break;
         case GX1_LevelsVTT_SS_Cal:
             calData.levels.vttss.writeDataToHw(hwc);
             break;
         case GX1_LevelsCMPH_Cal:
             calData.levels.cmph.writeDataToHw(hwc);
             break;
         case GX1_LevelsCMPL_Cal:
             calData.levels.cmpl.writeDataToHw(hwc); 
             break;
         case GX1_LevelsPREROUT_Cal:
             calData.levels.prerout.writeDataToHw(hwc); 
             break;
         case GX1_LevelsPREROUT_SS_Cal:
             calData.levels.preroutss.writeDataToHw(hwc); 
             break;
         case GX1_LevelsDIMP_Cal:
             calData.levels.dimp.writeDataToHw(hwc); 
             break;
         case GX1_LevelsDIMP_SS_Cal:
             calData.levels.dimpss.writeDataToHw(hwc); 
             break;
   		 case GX1_LevelsRLOAD_Cal:
            calData.levels.rload.writeDataToHw(hwc); 
			break;
   		 case GX1_LevelsRLOAD_SS_Cal:
            calData.levels.rloadss.writeDataToHw(hwc); 
			break;
      }//end switch

   } //slotItr
   // **************************** END Calibration Structure Initialization *****************************
}  //GX1InitCalfactors
}//end DCV namespace
