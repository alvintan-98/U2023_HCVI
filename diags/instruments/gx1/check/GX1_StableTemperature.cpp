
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
// Module: GX1_StableTemperature.cpp
//
// History:
//		20150414 Lew Mullen
//			Waiting task until the PE temperature is stabled.
//
//////////////////////////////////////////////////////////////////////////

#include "utl_PinML.h"               							// for utl_IPinML
																// for tr_sp->reset_flag

#include "GX1_Checker.h"                                        // class definition.
#include "dev/PinGroupFilter.h"                                 // PinGroupFilter
#include "core/testerbus/resource/RsrcItemIter.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // DCV::GenericDlog::
#include "DcvDlogControl.h"
#include "../common/GX1_DiagUtil.h"
#include "dev/UTLDriverManager.h"
#include "GX1_Check_TestID_Registry.h"

#include <math.h>
#include <map>                                                  // for std::map

#define	DATALOG_TEMP_CHANGE		0

static	const int	TEMPERATURE_DIFF_ALLOWANCE = 1.0;

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCVAPI;
using namespace UTL;
using namespace	LTXC::PHX_GX1::SEG1::PE;
using LTXC::Cosmos::MicroSecDelay;

//****************************************************************************************
//*
//****************************************************************************************
static void measureTemp(utl_IPinML& pin, FloatS1D& temperature)
{
	int			pin_count = pin.GetNumPins();

	FloatS1D	meas0(pin_count, 5000.0);
	FloatS1D	meas1(pin_count, 5000.0);

	GX1DcvUtil::selectAdcMeasTarget(pin, PpmuToAdc, PMU_MH_GND_REF, PpmuToAdc, PMU_GND_REF);
	MicroSecDelay::wait(500);
	GX1DcvUtil::readADCVoltageMeasure(pin, 100, meas0, 0, false);

	GX1DcvUtil::selectAdcMeasTarget(pin,  DriverToAdc, 4,		// Drive Temp_Vb
										   DriverToAdc, 4);		// Drive Temp_Va;
	MicroSecDelay::wait(500);
	GX1DcvUtil::readADCVoltageMeasure(pin, 100, meas1, 0, false);

	temperature = (meas1 - meas0) * 1987 - 273;
}

//****************************************************************************************
//*
//****************************************************************************************
static double measureAndAverageTemp(utl_IPinML& pin, IntS1D& valid, FloatS1D &temperature)
{
	int			pin_count = pin.GetNumPins();

	FloatS1D	meas0(pin_count, 5000.0);
	FloatS1D	meas1(pin_count, 5000.0);

	GX1DcvUtil::selectAdcMeasTarget(pin, PpmuToAdc, PMU_MH_GND_REF, PpmuToAdc, PMU_GND_REF);
	MicroSecDelay::wait(500);
	GX1DcvUtil::readADCVoltageMeasure(pin, 100, meas0, 0, false);

	GX1DcvUtil::selectAdcMeasTarget(pin,  DriverToAdc, 4,		// Drive Temp_Vb
										  DriverToAdc, 4);		// Drive Temp_Va;
	MicroSecDelay::wait(500);
	GX1DcvUtil::readADCVoltageMeasure(pin, 100, meas1, 0, false);

	temperature = (meas1 - meas0) * 1987 - 273;
	
	const Core::Resource rsrc(pin.GetFilteredTesterBusResource());

	double	average	= 0.0;
	double	sum		= 0.0;
	int		index	= 0;
	int		counter = 0;

	for (RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		if (valid[index] == 1)
		{
			sum += temperature[index];
			counter++;
		}
		index++;
	}
	average = sum / counter;

	return(average);
}

//=======================================================================
// GX1_StableTemperature::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus GX1_StableTemperature::Execute(const utl_IPinML& iPins)
{
	int				test_id = 0;
    int             verbose = 0;

    bool            is_sim(false);
	bool			skip(false);
    bool			testPassed(true);
	//bool			data_check;
    
   	PinML 			allPinlist = UTL_GetPinMLFromPgid(iPins.GetPgid());

	PinGroupFilter	filtGrpBy4_0(iPins, 4); 			// Grab the channels 0, 4, 8, 12, ...
	utl_IPinML 		pin4(filtGrpBy4_0.PinMLGroup());
	int				pin4_count = pin4.GetNumPins();
	
	IntS1D			valid(pin4_count, 1);

	FloatS1D		meas0(pin4_count, 5000.0);
	FloatS1D		meas1(pin4_count, 5000.0);
	FloatS1D		temp0(pin4_count, 5000.0);

    // Log test title
    GenericDlog::useRegistry(GX1_ck_Registry);
    GenericDlog::DLogTestTitle("Stabilize Temperature"); 

	const Core::Resource rsrc(pin4.GetFilteredTesterBusResource());

    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    is_sim = dvrMgr->isSimulator();
	if (is_sim)
	{
        // Set the SMC+ test status of each selected slot
		for (RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
		{
			int 	slot = rItr.getSlotId();

            DCV::GenericDlog::DLogPassMessage(slot, -1, 0, NULL, NULL);
        }
   		return DCVAPI::DIAGSTATUS_PASS;
	}

    DiagSupportLib::GetCharParameter("Skip", skip);
    DiagSupportLib::GetCharParameter("Verbose", verbose);

	if (skip)
	{
		DCV::GenericDlog::DLogTestMessage (1, "Warming up process is skipped.");

        // Set the SMC+ test status of each selected slot
		for (RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
		{
			int 	slot = rItr.getSlotId();

            DCV::GenericDlog::DLogPassMessage(slot, -1, 0, NULL, NULL);
        }
   		return DCVAPI::DIAGSTATUS_PASS;
	}
	
	// Warming up system to stableize the board temperature before chk/cal/vrf
	DIGITAL.SetInstrumentMode(allPinlist, "GX1:PWRMODE:HISPEED");
	DIGITAL.SetDriveMode(allPinlist, DIGITAL_DRV_MODE_HIGH);
	DIGITAL.SetVih(allPinlist, 0.0);
	VI.SetBandwidthV(allPinlist, VI_COMP_MIN_OVERSHOOT, 100.0e-12);
	VI.ForceV(allPinlist, 1.0);
	VI.SetMeasureIRange(allPinlist, 50.0e-3);
	VI.Connect(allPinlist, VI_TO_DUT, VI_MODE_LOCAL);
	DIGITAL.Connect(allPinlist, DIGITAL_DCL_TO_DUT);

	GX1DcvUtil::setMvMi(pin4, 0);		// MV

	// Disconnect from cal bus
	GX1DcvUtil::connectPeCalBusSenseToAdc(pin4,  false);
	GX1DcvUtil::connectPpmuToPeCalBusSense(pin4, false);

   	// Check CPI temperature sensors
   	// testPassed &= CheckBoardTemp(iPins);

	// Set driver off
	// DIGITAL.SetDriveMode(allPinlist, DIGITAL_DRV_MODE_OFF);

	measureTemp(pin4, temp0);

	float	sum		= 0.0;
	int 	index 	= 0;
	int		counter = 0;

	for (utl_IPinMLIter  pinItr = pin4.Begin(); !pinItr.End(); ++pinItr) 
	{
		if ((temp0[index] >= 160.0) || (temp0[index] <= 0.0))
		{
            if (verbose)
            {

		        int		chan = (*pinItr).GetBoardChannel();
		        int		slot = (*pinItr).GetBoardSlot();

                printf("Slot=%d Chan=%d : Temperature sensor is out, temp=%f\n", slot, chan, temp0[index]);
            }
			valid[index] = 0;
		}
		else {
			sum += temp0[index];
			counter++;
		}

		index++;
	}
	float average = sum / counter;

	// Drop any temperature offset greater than 20 degree, and recalcuate average
	sum		= 0.0;
	index	= 0;
	counter = 0;

	for (utl_IPinMLIter  pinItr = pin4.Begin(); !pinItr.End(); ++pinItr) 
	{
		if (valid[index] == 1)
		{
			if (fabs(average - temp0[index]) >= 20.0)
			{
                if (verbose)
                {

		            int		chan = (*pinItr).GetBoardChannel();
		            int		slot = (*pinItr).GetBoardSlot();

                    printf("Slot=%d Chan=%d : Sensor reading is too high against average,diff=%f\n", slot, chan, fabs(average - temp0[index]));
                }
				valid[index] = 0;
			}
			else
			{
				sum += temp0[index];
				counter++;
			}
		}
		index++;
	}

	DcvDlogControl::SetStdfEnable(false);

	average = sum / counter;

	GenericDlog::DLog(test_id + 0, "Average temperature of selected channels", average, 10.0, 130.0, U_deg_C, "", TR_NO_INT, TR_NO_INT);

	double		temp_averages[6];
	FloatS1D	a0(pin4_count, 0.0);
	FloatS1D	a1(pin4_count, 0.0);
	FloatS1D	a2(pin4_count, 0.0);
	FloatS1D	a3(pin4_count, 0.0);
	FloatS1D	a4(pin4_count, 0.0);
	FloatS1D	a5(pin4_count, 0.0);
	FloatS1D	temp_readings[6] = {a0, a1, a2, a3, a4, a5};

	int			new_index	= 0;
	int			old_index	= 0;;
	bool		timeout		= true;

#	if (!DATALOG_TEMP_CHANGE)
	printf("Warming up ");
#	endif
	for (int n = 0; n < 60; n++)
	{
		if (tr_sp->reset_flag!= EVs_RUN_MODE)
		{
			DCV::GenericDlog::DLogTestMessage (1, "Warming up process is interrupted.");
			break;
		}

		new_index = n % 6;

		Cosmos::MicroSecDelay::wait(3000000);	// Wait for 3 seconds
		temp_averages[new_index] = measureAndAverageTemp(pin4, valid, temp_readings[new_index]);
#		if (DATALOG_TEMP_CHANGE)
		{
			int idx	= 0;

	        for (utl_IPinMLIter  pinItr = pin4.Begin(); !pinItr.End(); ++pinItr) 
	        {
		        int		chan = (*pinItr).GetBoardChannel();
		        int		slot = (*pinItr).GetBoardSlot();

				GenericDlog::DLog(test_id + 10 + n, "Temperature readings", temp_readings[new_index][idx], 10.0, 130.0, U_deg_C, "", slot, chan);
				idx++;
			}
		}
#		endif // DATALOG_TEMP_CHANGE

		// The first 15 seconds will not check the temperature differences.
		if (n >= 5)
		{
			old_index = (new_index + 1) % 6;

			if ((temp_averages[new_index] - temp_averages[old_index]) <= TEMPERATURE_DIFF_ALLOWANCE)
			{
				break;
			}
		}

#		if (!DATALOG_TEMP_CHANGE)
		printf(".");
#		endif
	}
#	if (!DATALOG_TEMP_CHANGE)
	printf("\n");
#	endif

#	if (!DATALOG_TEMP_CHANGE)
	// Datalog last three temperature readings
	int		idx0;
	int		idx1;
	int		idx2;

	idx2 = new_index;
	
	if (idx2 >= 2)
	{
		idx1 = idx2 - 1;
		idx0 = idx2 - 2;
	}
	else if (idx2 == 1)
	{
		idx1 = idx2 - 1;
		idx0 = 5;
	}
	else
	{
		idx1 = 5;
		idx0 = 4;
	}

	index 	= 0;
	for (utl_IPinMLIter  pinItr = pin4.Begin(); !pinItr.End(); ++pinItr) 
	{
		int		chan = (*pinItr).GetBoardChannel();
		int		slot = (*pinItr).GetBoardSlot();
		bool	data_check;

		data_check = GenericDlog::DLog(test_id + 1, "T - 2 Temperature", temp_readings[idx0][index], 10.0, 130.0, U_deg_C, "", slot, chan);
		testPassed &= data_check;
		data_check = GenericDlog::DLog(test_id + 2, "T - 1 Temperature", temp_readings[idx1][index], 10.0, 130.0, U_deg_C, "", slot, chan);
		testPassed &= data_check;
		data_check = GenericDlog::DLog(test_id + 3, "T - 0 Temperature", temp_readings[idx2][index], 10.0, 130.0, U_deg_C, "", slot, chan);
		testPassed &= data_check;

		index++;
	}
#	endif  // DATALOG_TEMP_CHANGE

	DcvDlogControl::SetStdfEnable(true);

	// Stop the warming up process
	DIGITAL.SetDriveMode(allPinlist, DIGITAL_DRV_MODE_OFF);
	VI.ForceV(allPinlist, 0.1);
	VI.Disconnect(allPinlist);
	DIGITAL.Disconnect(allPinlist, DIGITAL_DCL_TO_DUT);
	GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);

   	return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}


void GX1_StableTemperature::TaskCleanup(const utl_IPinML& iPins)
{

   	PinML 	allPinlist = UTL_GetPinMLFromPgid(iPins.GetPgid());

	DcvDlogControl::SetStdfEnable(true);

	// Stop the warming up process
	DIGITAL.SetDriveMode(allPinlist, DIGITAL_DRV_MODE_OFF);
	VI.ForceV(allPinlist, 0.1);
	VI.Disconnect(allPinlist);
	DIGITAL.Disconnect(allPinlist, DIGITAL_DCL_TO_DUT);
	GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);

	return;
}
