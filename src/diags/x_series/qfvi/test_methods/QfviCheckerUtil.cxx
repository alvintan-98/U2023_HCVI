////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
//  Module : QfviCheckerUtil.cxx
//  Purpose: Source file for QfviCheckerUtil
//
// Purpose: TestMethod file for QFVI checker
//
// Revision History:
//   20110707 - SPR 136087 vkurkchi
//      ovi->g_pmu and meterMan->g_dcv_meter conversion
//   20110622 SPR 135749 vkurkchi
//      test_method to testscape refactor
//   20110623 SPR 134812 Armen Khachatryan
//      Qfvi convert from DiagCriteria to tester->DLog
//
//
////////////////////////////////////////////////////////////////////////////////////
#include "QfviCk.h"
#include "UDSDiagSupport.h"

/* Define OP Variables*/
bool    FactoryTestMode;
bool    FactoryGuardBand;
bool    FactoryBenchTest;
bool    FactoryCalNominal;

/*******************************/
/* GuardBand Functions         */
/*******************************/

double Get_GuardBandValue(double GuardBandChecker, double GuardBandCheckerCal)
{
    double GuardBand;
    /* Guardband initialization/definition */
    if (FactoryTestMode && FactoryGuardBand && !FactoryCalNominal)
      {
        GuardBand = GuardBandCheckerCal;
      }
    else if (FactoryTestMode && FactoryGuardBand)
      {
        GuardBand = GuardBandChecker;
      }
   else
      {
       GuardBand = 1.0; //100%
       }
   return(GuardBand);
}

/* GaurdBand Initalization/definition */
void GetGuardBand (bool FactoryGuardBand, int GuardBand, double* pGuardBandMin, double* pGuardBandMax, double* pGuardBandOffset)
{

  /* Guardband initialization/definition */
  if (FactoryGuardBand)
      {
        *pGuardBandMin = (((100.0 - (double)GuardBand)) + 100.0) / 100.0;
        *pGuardBandMax = ((double)GuardBand) / 100.0;
        if(GuardBand < 100)
            *pGuardBandOffset = *pGuardBandMin;
        else
            *pGuardBandOffset = *pGuardBandMax;

      }
  else
     {
        *pGuardBandMin = 1.0;
        *pGuardBandMax = 1.0;
        *pGuardBandOffset = 1.0;
     }

  return;
}

/*******************************/
/* System DVM Functions        */
/*******************************/

/* System DVM Inventory and Initialize */

// InitializeDcvMeter() is called often, because it is possible
// for someone to use it for something else (e.g. at a breakpoint)
// and they may forget to restore it to the rear terminals.
//
int InitializeDcvMeter (void)
{
    int meterInitialized = 0;

	if (g_dcv_meter->meter_reset() == true)
	{
		meterInitialized = (g_dcv_meter->rear_terminals_connected()) ? 1 : -1;
	}
	return meterInitialized;
}

void Set_Meter_Config(DcvMeter::Measure_Type type, double range)
{
	if(type == DcvMeter::DCVM_VOLTS_DC)
	{
		if (range > 10.0)
		{
			g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_100_V, DcvMeter::DCVM_FAST_RATE, 0.001);
		}
		else if(range > 1.0)
		{
			g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_FAST_RATE, 0.0001);
		}
		else
		{
			g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_1_V, DcvMeter::DCVM_FAST_RATE, 0.00001);
		}
	}
	else if(type == DcvMeter::DCVM_CURRENT_DC)
	{
		if (range <= 0.0005)
		{
			/* 10mA Rng High Res 6.5 */
			g_dcv_meter->set_meter_config(DcvMeter::DCVM_CURRENT_DC, DcvMeter::DCVM_10_MILLI_I, DcvMeter::DCVM_FAST_RATE, 1e-7);
		}
		else if(range <= 0.01)
		{
			/* 10mA Rng Mid Res 5.5 */
			g_dcv_meter->set_meter_config(DcvMeter::DCVM_CURRENT_DC, DcvMeter::DCVM_10_MILLI_I, DcvMeter::DCVM_FAST_RATE, 1e-7);
		}
		else if(range <= 0.1)
		{
			/* 100mA Rng Mid Res 5.5 */
			g_dcv_meter->set_meter_config(DcvMeter::DCVM_CURRENT_DC, DcvMeter::DCVM_100_MILLI_I, DcvMeter::DCVM_FAST_RATE, 1e-6);
		}
		else
		{
			/* 1A Rng Mid Res 5.5 */
			g_dcv_meter->set_meter_config(DcvMeter::DCVM_CURRENT_DC, DcvMeter::DCVM_1_I, DcvMeter::DCVM_FAST_RATE, 1e-5);
		}
	}
	tester->WaitmSec(10);
}

/* System DVM Measure Voltage */

double MeterMeasureVoltage ()
{
	double value = INVALID_FLOAT;
	g_dcv_meter->make_meter_measurement(value);

	return value;
}

/* System DVM Measure Current */

double MeterMeasureCurrent ()
{
	double value = INVALID_FLOAT;
	g_dcv_meter->make_meter_measurement(value);

	return value;
}

/************************************/
/* Get OPERATOR Variable Functions  */
/************************************/

/* FactoryTestMode*/
bool Get_FactoryTestMode(void)
{
	bool VSteps = DiagSupportLib::GetFactoryMode();

	if (!VSteps)
	{
		if(tester->GParmExists("FactoryTestMode")){
			VSteps = tester->GetGParmBool("FactoryTestMode");
		}
	}

    return VSteps;
}

/* FactoryBenchTestMode*/
bool Get_FactoryBenchTestMode(void)
{
	bool VSteps = DiagSupportLib::GetFactoryMode();

	if (!VSteps)
	{
		if(tester->GParmExists("FactoryBenchTestMode")){
			VSteps = tester->GetGParmBool("FactoryBenchTestMode");
		}
	}

	return VSteps;
}

/* FactoryGuardBand*/
bool Get_FactoryGuardBand(void)
{
	bool VSteps = DiagSupportLib::GetFactoryMode();

	if (!VSteps)
	{
		if(tester->GParmExists("FactoryGuardBand")){
			VSteps = tester->GetGParmBool("FactoryGuardBand");
		}
	}

	return VSteps;
}
/* FactoryCalNominal*/
bool Get_FactoryCalNominal(void)
{
	bool VSteps = false;

	if(tester->GParmExists("FactoryCalNominal")){
		VSteps = tester->GetGParmBool("FactoryCalNominal");
	}

	return VSteps;
}

void Get_OptoolModVars(void)
{
    FactoryTestMode = Get_FactoryTestMode();
    FactoryGuardBand = Get_FactoryGuardBand();
    FactoryBenchTest = Get_FactoryBenchTestMode();
    FactoryCalNominal = Get_FactoryCalNominal();
}


/*******************************/
/* Test Limits Functions         */
/*******************************/

double Get_FvmvTolerance(double forceV, double vrange, double GuardBand)
{
    double tolerance;

    forceV = fabs (forceV);
    vrange = fabs (vrange);
    GuardBand = fabs (GuardBand);

    tolerance = ((forceV * (PERCENT_VVALUE * GuardBand))
                 + (vrange * (PERCENT_VRANGE * GuardBand))
                 + (vrange * (PERCENT_VRMS_NOISE * GuardBand))
                 + VNOISE);

    return(tolerance);
}

double Get_FimiTolerance(double forceI, double irange, double GuardBand)
{
    double tolerance;

    forceI = fabs (forceI);
    irange = fabs (irange);
    GuardBand = fabs (GuardBand);

    if(irange > 50.0e-3)
        {
            tolerance = ((forceI * (PERCENT_IVALUE_5A_500MA * GuardBand))
                         + (irange * (PERCENT_IRANGE * GuardBand))
                         + (irange * (PERCENT_IRMS_NOISE * GuardBand))
                         + INOISE);
        }
    else if(irange > 500.0e-6)
        {
            tolerance = ((forceI * (PERCENT_IVALUE_50MA_5MA * GuardBand))
                         + (irange * (PERCENT_IRANGE * GuardBand))
                         + (irange * (PERCENT_IRMS_NOISE * GuardBand))
                         + INOISE);
        }
    else
        {
            tolerance = ((forceI * (PERCENT_IVALUE_500UA_5UA * GuardBand))
                         + (irange * (PERCENT_IRANGE * GuardBand))
                         + (irange * (PERCENT_IRMS_NOISE * GuardBand))
                         + INOISE);
        }


    return(tolerance);
}

double Get_RailTolerance(double forceV, double vrange, double GuardBand)
{
    double tolerance;

    forceV = fabs (forceV);
    vrange = fabs (vrange);
    GuardBand = fabs (GuardBand);


    tolerance = ((forceV * (PERCENT_RAILVALUE * GuardBand))
                 + (vrange * (PERCENT_RAILRANGE * GuardBand))
                 + (vrange * (PERCENT_RAILRMS_NOISE * GuardBand))
                 + RAILNOISE);

    return(tolerance);
}

// Get_DutTolerance() - moved to QfviDutIOTest.cpp

double Get_VclampTolerance(double forceV, double GuardBand, bool isQFVIx)
{
    double tolerance;

    forceV = fabs (forceV);
    GuardBand = fabs (GuardBand);

    double vClampOffset = VCLAMP_OFFSET_VALUE;
    if (isQFVIx)
    	vClampOffset = VCLAMP_OFFSET_VALUE_QFVIx;
    tolerance = (forceV * (PERCENT_VCLAMP_VALUE * GuardBand)) + vClampOffset;

    return(tolerance);
}

double Get_IclampToleranceLower(double irange)
{
	return 0.0;
//  return irange * 0.024;  // 2.4% of range
}

double Get_IclampToleranceUpper(double forceI, double irange)
{
    return forceI * 0.045 + irange * 0.02452; // 4.5% of value plus 2.452% of range
//  return forceI * 0.05 + irange * 0.024;  // 5% of value plus 2.4% of range
}

double Get_IclampTolerance(double forceI, double irange, double GuardBand)
{
    double tolerance;

    forceI = fabs (forceI);
    irange = fabs (irange);
    GuardBand = fabs (GuardBand);

    tolerance = (forceI * (PERCENT_ICLAMP_VALUE * GuardBand)) + ICLAMP_OFFSET_VALUE_5A;

    if(irange > 500.0e-3)
        {
            tolerance = (forceI * (PERCENT_ICLAMP_VALUE * GuardBand)) + ICLAMP_OFFSET_VALUE_5A;
        }
    else if(irange > 50.0e-3)
        {
            tolerance = (forceI * (PERCENT_ICLAMP_VALUE * GuardBand)) + ICLAMP_OFFSET_VALUE_500MA;
        }
    else if(irange > 5.0e-3)
        {
            tolerance = (forceI * (PERCENT_ICLAMP_VALUE * GuardBand)) + ICLAMP_OFFSET_VALUE_50MA;
        }
    else if(irange > 500.0e-6)
        {
            tolerance = (forceI * (PERCENT_ICLAMP_VALUE * GuardBand)) + ICLAMP_OFFSET_VALUE_5MA;
        }
    else if(irange > 50.0e-6)
        {
            tolerance = (forceI * (PERCENT_ICLAMP_VALUE * GuardBand)) + ICLAMP_OFFSET_VALUE_500UA;
        }
    else if(irange > 5.0e-6)
        {
            tolerance = (forceI * (PERCENT_ICLAMP_VALUE * GuardBand)) + ICLAMP_OFFSET_VALUE_50UA;
        }
    else
        {
            tolerance = (forceI * (PERCENT_ICLAMP_VALUE * GuardBand)) + ICLAMP_OFFSET_VALUE_5UA;
        }


    return(tolerance);
}

