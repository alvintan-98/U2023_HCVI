//******************************************************************************
//
//  Module : LimiterResistanceTest.cpp
//  Purpose: Source file for LimiterResistanceTest
//
//******************************************************************************

#include "StdAfx.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"

using namespace LTXC;

namespace
{
   LTXC::Core::TesterBusIf testerBusIf;  //to check tester type
};

extern bool g_sysPhx;
// File global variables
static int  StartChannel = 1;
static int  EndChannel = 4;
static int  EndChannel_QFVIx = 8;

void loadCurrentLimiterTestParams()
{
	if(tester->GParmExists("StartChannel")){
		StartChannel = tester->GetGParmInt("StartChannel");
	}
	if (!g_sysPhx)
	{
		if(tester->GParmExists("EndChannel"))
			EndChannel = tester->GetGParmInt("EndChannel");
	}
	else
	{
		if(tester->GParmExists("EndChannel_QFVIx"))
			EndChannel = tester->GetGParmInt("EndChannel_QFVIx");
		else
			EndChannel = EndChannel_QFVIx;
	}
}

#define TESTID(point, range, isCurrentClamp, isNegative) \
	(100000*(range) + 10000*(point) + 1000*(isNegative) + 100*(isCurrentClamp))

//------------------------------------------------------------------------------
CCV_STATE CurrentLimiterTest( UINT slot )
{
	int test_channel, load_channel;
	int irange;
//	int points;
	double imax;
	double forceI;

	double GuardBand;
	double GuardBandChecker = 0.95; //95%
	double GuardBandCal = 0.04166667;
	double tolerance;

	double measured_tt_ch = 0.0;
	double measured_ld_ch = 0.0;
	double measured_tt_ch_lim = 0.0;

	double Rcl[7]       = {4.0,   4.0,   4.0,   4.0,   2.425, 0.640, 0.075}; // Actual resistor values
	double FET_Rdson_QFVIp[7] = {0.450, 0.450, 0.450, 0.450, 0.220, 0.220, 0.065 }; // empirical measurements for QFVIp
	double FET_Rdson_FPVIx[7] = {0.450, 0.450, 0.450, 0.450, 0.220, 0.220, 0.0525 }; // empirical measurements for FPVIx
//	double hi_tol = 1.15;
//	double lo_tol = 0.85;
	double hi_tol = 1.2;
	double lo_tol = 0.8;

	int meas_time = 5;

	double sign = 1.0;
	double results[200];
//    const double r500mA_Icl_hi_lim = 1.3;
//    const double r500mA_Icl_lo_lim = 0.6;
//    const double r50mA_Icl_hi_lim  = 0.4;
//    const double r50mA_Icl_lo_lim  = 0.09;
    const double r500mA_Icl_hi_lim = 1.45;
    const double r500mA_Icl_lo_lim = 0.5;
    const double r50mA_Icl_hi_lim  = 0.45;
    const double r50mA_Icl_lo_lim  = 0.07;

    int curLimSampStart = 15;
    int curLimSampEnd   = 30;
    int clampSampStart = 150;
    int clampSampEnd   = 200;

	char msg[256];

	bool overall_result = true;
	int testID;
  double testRes = 0.0;

	loadCurrentLimiterTestParams();

	/* Get the OP variables */
	Get_OptoolModVars();

	const char *eeString = "Unable to read QFVI EEPROM";
	if (!g_sysPhx)
	{
		if (EVt_CONNECTED_TO_TESTER)
		{
			StiFlashHeader  eeprom;
			if (qfvi->ReadEEPromHeader(slot, eeprom) == STISTATUS_OK)
				eeString = eeprom.GetPartNumber();
			if (strcmp(eeString, QFVI2_PART_NUMBER_STRING) != 0)
				return CCV_NOT_RUN;
		}
	}

	tester->DLogTestTitle("qfvi_ck: Current_Limiter_Test");

	/* Guardband initialization/definition */
	GuardBand = Get_GuardBandValue(GuardBandChecker, GuardBandCal);

	StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

	// Initialize board
	qfvi-> BoardInit(slot);
	qfvi-> UseCalibrationBus(slot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot); // Let Power supply rails settle

	// Connect LF to GND
	if (!g_sysPhx)
		qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND); //K1
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

	tester->DLogTestSubtitle("qfvi_ck: Current_Limiter_Resistance_Test");

	for ( test_channel = StartChannel ; test_channel <= EndChannel ; test_channel++)
	{

		if (RESET_PUSHED())
			break;

		/* Setup test_channel FV mode, load_channel FI mode 1A */
		if (test_channel % 4 == 1)
			load_channel = 2;
		else
			load_channel = 1;
		if (test_channel > 4)
			load_channel += 4;


		/* Connect the Test channel and the load channels together */
		qfvi->SetRelays(slot, test_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
		qfvi->SetRelays(slot, test_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->SetRelays(slot, load_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
		qfvi->SetRelays(slot, load_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

		// Set Band Width (BW) and Cap Compensation (CC) gain
		qfvi-> SetBandWidth(slot, test_channel, 40000.0, 0.0); // Set BW to 5K, CC to 0
		qfvi-> SetBandWidth(slot, load_channel, 40000.0, 0.0); // Set BW to 5K, CC to 0

        qfvi-> SetVClamps(slot, load_channel, 5.0, -5.0, (VrngeMax[QFVI_VRNGE_25V]));
        qfvi-> SetVClamps(slot, test_channel, 5.0, -5.0, (VrngeMax[QFVI_VRNGE_25V]));

		// Set the Rail supply voltage to +/-5V
		qfvi-> SetPowerRails(slot, test_channel, -10.0, 10.0);
		qfvi-> SetPowerRails(slot, load_channel, -10.0, 10.0);
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
		qfvi -> WaitForRailsReady(slot, test_channel);
		qfvi -> WaitForRailsReady(slot, load_channel);

        for (irange = QFVI_IRNGE_50MA ; irange <= QFVI_IRNGE_5A ; irange++)
		{
			if (RESET_PUSHED())
				break;

			imax = IrngeMax[irange];

			qfvi-> SetIClamps(slot, test_channel, imax, -imax, imax);

            forceI = imax * 0.4;
            if (!g_sysPhx && irange == QFVI_IRNGE_5A)
                forceI = 1.0;

            qfvi-> SetMeasure(slot, load_channel, QFVI_MODE_VOLTAGE, 25.0);
            qfvi-> SetMeasure(slot, test_channel, QFVI_MODE_CURRENT, imax);

            qfvi-> SetVoltage(slot, test_channel, 5.0, 10.0, QFVI_AMP_METER_COMP_OFF);
            qfvi-> SetCurrent(slot, load_channel, forceI, imax, QFVI_AMP_METER_COMP_OFF);

            qfvi-> WaitForPulseReady(slot, test_channel);
            qfvi-> WaitForPulseReady(slot, load_channel);

            qfvi-> GateOn(slot, load_channel);
            qfvi-> GateOn(slot, test_channel);

			qfvi->WaitWithSlotWrite(1000 * meas_time, slot);
           if (EVt_CONNECTED_TO_TESTER)
                {
                    qfvi->Measure(slot, load_channel, &measured_ld_ch, 1, 10e-6);
                    qfvi->Measure(slot, test_channel, &measured_tt_ch, 1, 10e-6);
            }
            else
            {
                   measured_ld_ch =  5.0;
                   measured_tt_ch = -forceI;
            }

			qfvi-> GateOff(slot, test_channel, QFVI_GATEOFF_HIGH_Z);
			qfvi-> GateOff(slot, load_channel, QFVI_GATEOFF_LOW_Z);

			qfvi-> WaitForPulseReady(slot, test_channel);
			qfvi-> WaitForPulseReady(slot, load_channel);
			qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

			WORD addr = QFVI_CSR1_1 + ((test_channel - 1)%4)*0x10 + ((test_channel - 1)/4)*0x100;
			qfvi->WriteRegister (slot, addr, 0xC00);

            qfvi-> GateOn(slot, load_channel);
            qfvi-> GateOn(slot, test_channel);

			qfvi->WaitWithSlotWrite(1000 * meas_time, slot);

           if (EVt_CONNECTED_TO_TESTER)
                {
                    qfvi->Measure(slot, load_channel, &measured_ld_ch, 1, 10e-6);
                    qfvi->Measure(slot, test_channel, &measured_tt_ch_lim, 1, 10e-6);
            }
            else
            {
                   measured_ld_ch =  5.0;
                   measured_tt_ch = -forceI;
            }

           const std::string &systemConfig(testerBusIf.getSystemConfiguratorName());
           if(systemConfig == "Xseries") {
                  testRes = ((measured_tt_ch_lim/measured_tt_ch)-1.0)*0.5/imax - FET_Rdson_QFVIp[irange];
           } else {
                  testRes = ((measured_tt_ch_lim/measured_tt_ch)-1.0)*0.5/imax - FET_Rdson_FPVIx[irange];
           }

			snprintf(msg, sizeof(msg), "Current Limiter Resistance %f IRange", imax);
			testID = TESTID(0/*points*/, irange, 0/*isCurrentClamp*/, 0/*isNegative*/);
			overall_result &= tester->DLog(testID, msg, testRes,
					Rcl[irange]*lo_tol, Rcl[irange]*hi_tol, U_Ohms, "", slot, test_channel);

			qfvi-> GateOff(slot, test_channel, QFVI_GATEOFF_HIGH_Z);
			qfvi-> GateOff(slot, load_channel, QFVI_GATEOFF_LOW_Z);

			qfvi-> WaitForPulseReady(slot, test_channel);
			qfvi-> WaitForPulseReady(slot, load_channel);

			qfvi->WriteRegister (slot, addr, 0x800);
			qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);
		}

        /* disconnect the channel from the CAL bus and let it float. */
        qfvi->SetRelays(slot, test_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        qfvi->SetRelays(slot, test_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
        qfvi->SetRelays(slot, load_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        qfvi->SetRelays(slot, load_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);
	} // channel

	tester->DLogTestSubtitle("qfvi_ck: Current_Limiter_Dynamic_Test");

	for ( test_channel = StartChannel ; test_channel <= EndChannel ; test_channel++)
	{

		if (RESET_PUSHED())
			break;

		/* Setup test_channel FV mode, load_channel FI mode 1A */
		if (test_channel % 4 == 1)
			load_channel = 2;
		else
			load_channel = 1;
		if (test_channel > 4)
			load_channel += 4;


		/* Connect the Test channel and the load channels together */
		qfvi->SetRelays(slot, test_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
		qfvi->SetRelays(slot, test_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->SetRelays(slot, load_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
		qfvi->SetRelays(slot, load_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

		for (int p = 1; p <=2; p++) {                                           // loop through current polarity under test (positive & negative)
			if (p == 1) {
				sign = 1.0;
				qfvi-> SetPowerRails(slot, test_channel, 0.0, 50.0);
				qfvi-> SetPowerRails(slot, load_channel, 0.0, 50.0);
				qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
				qfvi -> WaitForRailsReady(slot, test_channel);
				qfvi -> WaitForRailsReady(slot, load_channel);

				qfvi-> SetVClamps(slot, load_channel, 50.0, 0.0, (VrngeMax[QFVI_VRNGE_60V]));
			}
			else {
				sign = -1.0;
				qfvi-> SetPowerRails(slot, test_channel, -50.0, 0.0);
				qfvi-> SetPowerRails(slot, load_channel, -50.0, 0.0);
				qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
				qfvi -> WaitForRailsReady(slot, test_channel);
				qfvi -> WaitForRailsReady(slot, load_channel);

				qfvi-> SetVClamps(slot, load_channel, 0.0, -50.0, (VrngeMax[QFVI_VRNGE_60V]));
			}

			// Set Band Width (BW) and Cap Compensation (CC) gain
			qfvi-> SetBandWidth(slot, test_channel, 20000.0, 0.0); // Set BW to 5K, CC to 0
			qfvi-> SetBandWidth(slot, load_channel, 80000.0, 0.0); // Set BW to 5K, CC to 0


			for (irange = QFVI_IRNGE_50MA ; irange <= QFVI_IRNGE_500MA ; irange++)
			{
				if (RESET_PUSHED())
					break;

				double hi_lim = (irange == QFVI_IRNGE_50MA) ? r50mA_Icl_hi_lim : r500mA_Icl_hi_lim;
				double lo_lim = (irange == QFVI_IRNGE_50MA) ? r50mA_Icl_lo_lim : r500mA_Icl_lo_lim;
				double expLim = -((hi_lim + lo_lim)/2)*sign;

				imax = IrngeMax[irange];

                qfvi-> SetIClamps(slot, test_channel, imax, -imax, imax);
				qfvi-> SetMeasure(slot, test_channel, QFVI_MODE_CURRENT, imax);
				qfvi-> SetVoltage(slot, test_channel, 50.0*sign, 60.0, QFVI_AMP_METER_COMP_OFF);

				qfvi-> SetMeasure(slot, load_channel, QFVI_MODE_CURRENT, imax*10);
				qfvi-> SetCurrent(slot, load_channel, 0.0, imax*10, QFVI_AMP_METER_COMP_OFF);

				qfvi-> WaitForPulseReady(slot, test_channel);
				qfvi-> WaitForPulseReady(slot, load_channel);

				qfvi-> GateOn(slot, load_channel);
				qfvi-> GateOn(slot, test_channel);

				qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

				double avgLim = 0;
				double avgRes = 0;

				if (EVt_CONNECTED_TO_TESTER)
				{
					qfvi-> SetCurrent(slot, load_channel, -imax*10.0*sign, imax*10.0, QFVI_AMP_METER_COMP_OFF);
					qfvi->Measure(slot, load_channel, results, 200, 10e-6);
					for (int i=curLimSampStart; i<curLimSampEnd; i++)
						avgLim += results[i];
					for (int i=clampSampStart; i<clampSampEnd; i++)
						avgRes += results[i];

					avgLim /= (curLimSampEnd - curLimSampStart);
					avgRes /= (clampSampEnd - clampSampStart);
				}
				else
				{
					avgLim = expLim;
					avgRes = -imax * sign;
				}

				snprintf(msg, sizeof(msg), "Current limiter response, %f IRange", imax);
				testID = TESTID(0/*points*/, irange, 0/*isCurrentClamp*/, p-1/*isNegative*/);
//				tolerance = Get_FimiTolerance(expLim, imax*10, GuardBand);
				tolerance = (hi_lim -lo_lim)/2;
				overall_result &= tester->DLog(testID, msg, avgLim,
						expLim - tolerance, expLim + tolerance, U_A, "", slot, test_channel);

				snprintf(msg, sizeof(msg), "Current clamp response, %f IRange", imax);
				testID = TESTID(0/*points*/, irange, 1/*isCurrentClamp*/, p-1/*isNegative*/);
				tolerance = Get_FimiTolerance(imax, imax*10, GuardBand);
				overall_result &= tester->DLog(testID, msg, avgRes,
						-imax*sign - tolerance, -imax*sign + tolerance, U_A, "", slot, test_channel);

				qfvi-> GateOff(slot, test_channel, QFVI_GATEOFF_HIGH_Z);
				qfvi-> GateOff(slot, load_channel, QFVI_GATEOFF_LOW_Z);

				qfvi-> WaitForPulseReady(slot, test_channel);
				qfvi-> WaitForPulseReady(slot, load_channel);
				qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);
			}
		}

        /* disconnect the channel from the CAL bus and let it float. */
        qfvi->SetRelays(slot, test_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        qfvi->SetRelays(slot, test_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
        qfvi->SetRelays(slot, load_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
        qfvi->SetRelays(slot, load_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);
	} // channel

	for ( test_channel = StartChannel ; test_channel <= EndChannel ; test_channel++)
	{
		qfvi-> GateOff(slot, test_channel, QFVI_GATEOFF_LOW_Z);
	}

	// Disconnect LF to GND
	if (!g_sysPhx)
		qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

	// Initialize board
	qfvi-> BoardInit(slot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);

	return overall_result ? CCV_PASSED : CCV_FAILED;
}
