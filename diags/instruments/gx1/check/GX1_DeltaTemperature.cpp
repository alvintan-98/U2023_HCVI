
/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: GX1_DeltaTemperature.cpp
//
// History:
//		04/22/2015		Create
//
//////////////////////////////////////////////////////////////////////////

#include "GX1_Checker.h"                                        // class definition.
#include "PinSupport.h"
#include "map"
#include "vector"
#include "core/testerbus/manager/ThreadInfo.h"
#include "genericDlog.h"                                        // DCV::GenericDlog::
#include "libdiags/DcvUtils/DcvUtils.h"
#include "../common/GX1_DiagUtil.h"
#include "GX1_Check_TestID_Registry.h"

#include <math.h>

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCVAPI;
using namespace UTL;
using namespace	LTXC::PHX_GX1::SEG1::PE;
using LTXC::Cosmos::MicroSecDelay;

static int MAX_CHANNELS_PER_BOARD	= 192;

static int map[24][3] =
						{ 	{ 1,  2,  3}, { 0,  2,  3}, { 0,  1,  3}, { 0,  1,  2},
							{ 5,  6,  7}, { 4,  6,  7}, { 4,  5,  7}, { 4,  5,  6},
							{10, 12, 14}, {11, 13, 15}, { 8, 12, 14}, { 9, 13, 14},
							{ 8, 10, 14}, { 9, 11, 15}, { 8, 10, 12}, { 9, 11, 13},
							{19, 21, 23}, {18, 20, 22}, {17, 20, 22}, {16, 21, 23},
							{17, 18, 22}, {16, 19, 23}, {17, 18, 20}, {16, 19, 21}
						};

static char chip_name[24][16] =
						{
							"UA0", "UA1", "UA2", "UA3", "UA4", "UA5", "UA6", "UA7",
							"UB0", "UB1", "UB2", "UB3", "UB4", "UB5", "UB6", "UB7",
							"UC0", "UC1", "UC2", "UC3", "UC4", "UC5", "UC6", "UC7"
						};

//******************************************************************************
//	ch		Spear		PCB ID		Air flow row neighbors
// ====`	=====		======		======================
//	0		0			UA0			UA1, UA2, UA3
//	8		1			UA1			UA0, UA2, UA3
//	16		2			UA2			UA0, UA1, UA3
//	24		3			UA3			UA0, UA1, UA2
//	32		4			UA4			UA5, UA6, UA7
//	40		5			UA5			UA4, UA6, UA7
//	48		6			UA6			UA4, UA5, UA7
//	56		7			UA7			UA4, UA5, UA6
//	64		8			UB0			UB2, UB4, UB6
//	72		9			UB1			UB3, UB5, UB7
//	80		10			UB2			UB0, UB4, UB6
//	88		11			UB3			UB1, UB5, UB7
//	96		12			UB4			UB0, UB2, UB6
//	104		13			UB5			UB1, UB3, UB7
//	112		14			UB6			UB0, UB2, UB4
//	120		15			UB7			UB1, UB3, UB5
//	128		16			UC0			UC3, UC5, UC7
//	136		17			UC1			UC2, UC4, UC6
//	144		18			UC2			UC1, UC4, UC6
//	152		19			UC3			UC0, UC5, UC7
//	160		20			UC4			UC1, UC2, UC6
//	168		21			UC5			UC0, UC3, UC7
//	176		22			UC6			UC1, UC2, UC4
//	184		23			UC7			UC0, UC3, UC5
//******************************************************************************

//=======================================================================
// GX1_DeltaTemperature::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus GX1_DeltaTemperature::Execute(const utl_IPinML& iPins)
{
    bool		testPassed(true);
    
	int			pin_count 	= iPins.GetNumPins();
	int			spear_count = 0;
	int			test_id		= 0;

	FloatS1D	meas0(pin_count, 0.0);
	FloatS1D	meas1(pin_count, 0.0);
	FloatS1D	pin_temp(pin_count, 0.0);
	FloatS1D	spear_temp(pin_count, 0.0);
	IntS1D		spear_id(pin_count, 0.0);
	IntS1D		slot_id(pin_count, 0.0);
	IntS1D		seg_id(pin_count, 0.0);
	IntS1D		chan_id(pin_count, 0.0);

	char		message[128];

	//**************************************************************************************************************
	// The algorithm from Mr. Ben Brown
	//
	// 1. Measure every Spear temp sensor (8 per Spear)
	// 2. For each Spear, calculate an average temperature of 8 sensors
	// 3. For each Segment, calculate a segment average temperature
	// 4. For each Spear, calculate temperature over segment average using the following method
	//    a. Remove the temperature of the test Spear from the segment average
	//    b. Determine the difference between the test Spear and the (Segment average-test spear)
	//    c. If the test spear is below the segment average, then datalog 0
	//    d. If the test spear is above the segment average, then datalog the amount above the segment average
	//    e. Use a single sided test: Max limit = 30C, min = no limit (say -100C or so)
	//
	// Using this algorithm, the Broadcom system (3 Stingers run 3 times each for a total of 9 runs) yielded:
	// Mean 1.3C
	// Min 0.0C
	// Max 6.6C
	// Stdev 1.8C
	// Cpk=2 12.4C 
	//**************************************************************************************************************

    // Log test title
    GenericDlog::useRegistry(GX1_ck_Registry);
    GenericDlog::DLogTestTitle("GX1 Delta Temperature Chk"); 

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());

   	PinML allPin = UTL_GetPinMLFromPgid(iPins.GetPgid());

	GX1DcvUtil::setMvMi(iPins, 0);		// MV

	// Disconnect from cal bus
	GX1DcvUtil::connectPeCalBusSenseToAdc(iPins, false);
	GX1DcvUtil::connectPpmuToPeCalBusSense(iPins, false);

	// Set driver off
	DIGITAL.SetDriveMode(allPin, DIGITAL_DRV_MODE_OFF);

	// Turn on PMU power
	DcvUtils::RegWrite(iPins, PWRCTL, PWRCTL_PMU_ENA_WE | PWRCTL_PMU_ENA, 0, 100);

	// Start to measure temperatures of each channel
	GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, PMU_MH_GND_REF,
     		             		           PpmuToAdc, PMU_GND_REF);
	hwc.usDelay().wait(reg.getTag(500).get());
	GX1DcvUtil::readADCVoltageMeasure(iPins, 100, meas0, 0, false);
	GX1DcvUtil::selectAdcMeasTarget(iPins, DriverToAdc, 4,		// Drive Temp_Vb
										   DriverToAdc, 4);		// Drive Temp_Va;
	hwc.usDelay().wait(reg.getTag(500).get());
	GX1DcvUtil::readADCVoltageMeasure(iPins, 100, meas1, 0, false);
	pin_temp = (meas1 - meas0) * 1987 - 273;

	int		slot;
	int		chan;
	int		spear;
	int		segment;
	int		counter		= 0;
	int		index1		= 0;
	int		index2		= 0;
	int		prev_chan   = -1;
	int		prev_slot	= -1;
	int		prev_seg	= -1;
	int		prev_spear	= -1;
	double	sum			= 0.0;
	for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
	{
		slot    = pinIter->GetBoardSlot();
		chan    = pinIter->GetBoardChannel();
		spear   = chan / 8;
		segment = spear / 8;

		if ((prev_slot != slot) || (prev_spear != spear))
		{
			if (prev_slot != -1)
			{
				chan_id[index2]	   = prev_chan;
				slot_id[index2]    = prev_slot;
				spear_id[index2]   = prev_spear;
				seg_id[index2]     = prev_seg;
				spear_temp[index2] = sum / counter;
				// printf("index=%d slot=%d spear=%d seg=%d temp=%f\n", index2, slot_id[index2],
				//  									spear_id[index2], seg_id[index2], spear_temp[index2]);
				index2++;
			}
			prev_chan  = chan;
			prev_slot  = slot;
			prev_spear = spear;
			prev_seg   = segment;
			sum     = 0.0;
			counter = 0;
		}
		sum += pin_temp[index1];				
		// printf("slot=%d pin=%d temp= %f\n", slot, chan, pin_temp[index1]);
		counter++;
		index1++;
	}
	chan_id[index2]	   = prev_chan;
	slot_id[index2]    = slot;
	spear_id[index2]   = spear;
	seg_id[index2]     = segment;
	spear_temp[index2] = sum / counter;
	// printf("index=%d slot=%d spear=%d seg=%d temp=%f\n", index2, slot_id[index2],
	//												spear_id[index2], seg_id[index2], spear_temp[index2]);
	index2++;

	for (int n = 0; n < index2; n++)
	{
		double diff;
		double seg_value = 0.0;
		int    count     = 0;
		// printf("spear=%d temp=%f ", n, spear_temp[n]);
	 	for (int m = 0; m < index2; m++)
		{
			if (m != n)
			{
				if ((slot_id[m] == slot_id[n]) && (seg_id[m] == seg_id[n]))
				{
					seg_value += spear_temp[m];
					count++;
					// printf("%d:%f ", m, spear_temp[m]);
				}
			}
		}
		// printf("Sum=%f count=%d ", seg_value, count);
		seg_value /= count;
		// printf("Aver=%f\n", seg_value);
		
		if (seg_value == 0.0)
		{	
			diff = 0.0;
		}
		else
		{
			if (spear_temp[n] < seg_value)
			{
				diff = 0.0;
			}
			else
			{
				diff = spear_temp[n] - seg_value;
			}
		}

		sprintf(message, "Delta temperature of Spear %s", chip_name[spear_id[n]]);
		bool check =	GenericDlog::DLog(test_id, slot_id[n], chan_id[n], 
											diff, 0.0, TR_NO_FLOAT, 30.0,
   				 							DCV::DLOG_SCALE_NONE,
											DCV::DLOG_UNIT_DEGREE, message);
		testPassed &= check;
	}

	DcvUtils::RegWrite(iPins, PWRCTL, PWRCTL_PMU_ENA_WE, 0, 100);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
